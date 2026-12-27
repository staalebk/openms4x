/* Straight-line packing of register unions into a near structure.
 * Use the ordinary C type layout for both bit positions and byte offsets.
 * A union lives only within its declaring scope. No stack frame is needed. */
#include "c166cc.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    Gen *g;
    Map locals;
    int busy, cursor, restart;
} Pack;

static int temp(Pack *p, int narrow) {
    int last = narrow ? 7 : 9;
    if (p->restart < 0) p->cursor = 4;
    for (int i=4; i<=last; i++) {
        if (p->cursor > last) p->cursor = 4;
        int r = p->cursor++;
        if (!(p->busy & (1 << r))) return r;
    }
    cc_raise("no free register for packed value");
    return -1;
}

typedef struct { Type *ty; int addr, reg, bit; } Part;

static Part part(Pack *p, Node *n) {
    if (nk(n,NK_ID)) {
        Var *v = map_get(&p->locals,n->name);
        if (!v) v = g_lookup(p->g,n->name);
        if (v->has_page || (!v->has_reg && !v->has_addr))
            cc_raise("expected near object or register");
        return (Part){v->ty,v->addr,v->has_reg?v->reg:-1,v->has_bit?v->bit:-1};
    }
    if (!nk(n,NK_StructRef) || !nk(n->field,NK_ID)) cc_raise("expected packed member");
    Part a=part(p,n->name_n);
    Field *f=type_field(a.ty,n->field->name);
    if (!f || (a.reg>=0 && f->off) || (f->is_bit && f->bwidth!=1))
        cc_raise("invalid packed member %s",n->field->name);
    a.ty=f->ty;
    a.addr+=f->off;
    if (f->is_bit) a.bit=f->bpos;
    return a;
}

static const char *operand(Part a) {
    if (a.bit>=0) return a.reg<0 ? cc_strf("0x%04X.%d",a.addr,a.bit) : cc_strf("r%d.%d",a.reg,a.bit);
    if (a.ty->size!=1 && a.ty->size!=2) cc_raise("expected packed byte or word");
    if (a.reg<0) return cc_strf("[0x%04X]",a.addr);
    if (a.ty->size==1 && a.reg>7) cc_raise("register has no byte view");
    return cc_strf("r%s%d",a.ty->size==1?"l":"",a.reg);
}

static void transfer(Pack *p, Node *s) {
    Gen *g=p->g;
    Part a=part(p,s->lvalue);
    const char *dst=operand(a);
    Node *n=s->rvalue;
    int shift=0;
    if (is_binop(n,">>")) {
        if (!cval(n->right,&shift) || shift<1 || shift>15) cc_raise("invalid shift");
        n=n->left;
    }
    int value;
    if (cval(n,&value)) {
        if (a.reg>=0 || a.bit>=0 || a.ty->size!=1 || value<0 || value>255 ||
            strcmp(s->op,"=") || shift) cc_raise("expected byte initializer");
        int r=temp(p,1);
        g_emitf(g,"movb rl%d, #0x%02X",r,value);
        g_emitf(g,"movb %s, rl%d",dst,r);
        return;
    }
    Part b=part(p,n);
    const char *src=operand(b);
    if (a.bit>=0 || b.bit>=0) {
        if (a.bit<0 || b.bit<0 || shift || (strcmp(s->op,"=") && strcmp(s->op,"|=")))
            cc_raise("expected bit copy or bit union");
        g_emitf(g,"%s %s, %s",s->op[0]=='|'?"bor":"bmov",dst,src);
        return;
    }
    if (strcmp(s->op,"=")) cc_raise("expected assignment");
    int narrow=a.ty->size==1;
    if (a.reg>=0 || b.reg>=0) {
        if (shift || a.ty->size < b.ty->size) cc_raise("invalid register transfer");
        g_emitf(g,"%s %s, %s",narrow?"movb":b.ty->size==1?(b.ty->sign?"movbs":"movbz"):"mov",dst,src);
    } else {
        if (a.addr==p->restart) p->cursor=4;
        if (shift ? b.ty->size!=2 || b.ty->sign : a.ty->size!=b.ty->size)
            cc_raise("invalid memory transfer");
        int r=temp(p,narrow);
        g_emitf(g,"mov%s %s%d, %s",b.ty->size==1?"b":"",b.ty->size==1?"rl":"r",r,src);
        if (shift) g_emitf(g,"shr r%d, #%d",r,shift);
        g_emitf(g,"mov%s %s, %s%d",narrow?"b":"",dst,narrow?"rl":"r",r);
    }
}

static void pack_scope(Pack *p, Node *scope) {
    int saved=p->busy;
    for (Node *s=scope->block; s; s=s->next) {
        if (nk(s,NK_Compound)) pack_scope(p,s);
        else if (nk(s,NK_Assignment)) transfer(p,s);
        else if (nk(s,NK_Decl)) {
            Type *ty=cc_type(s->type,p->g->typedefs);
            if (s->nstorage!=1 || strcmp(s->storage[0],"register") || s->init ||
                ty->size!=2 || !ty->nfields || map_has(&p->locals,s->name))
                cc_raise("expected fresh register word");
            Var *v=var_new(s->name,ty,"reg");
            v->has_reg=1;
            v->reg=temp(p,0);
            p->busy |= 1 << v->reg;
            map_put(&p->locals,s->name,v);
        } else cc_raise("unsupported statement in packed leaf");
    }
    for (Node *s=scope->block; s; s=s->next)
        if (nk(s,NK_Decl)) map_del(&p->locals,s->name);
    p->busy=saved;
}

char **cc_pack_leaf(Gen *g, Node *fd, int *count) {
    NVec decls;
    nvec_init(&decls);
    finder_collect(fd->body,NK_Decl,&decls);
    for (int i=0; i<decls.n; i++) {
        Node *d=decls.p[i];
        if (d->nstorage!=1 || strcmp(d->storage[0],"register")) continue;
        if (!cc_type(d->type,g->typedefs)->nfields) continue;
        Pack p={.g=g,.cursor=4,.restart=-1};
        map_init(&p.locals);
        const char *hint=cc_match_value(fd->decl->name,"rotate-at");
        if (hint) {
            char *end;
            p.restart=(int)strtol(hint,&end,0);
            if (*end || p.restart<0 || p.restart>65535) cc_raise("invalid rotation address");
        }
        pack_scope(&p,fd->body);
        g_emit(g,"rets");
        *count=g->nout;
        return g->out;
    }
    return NULL;
}
