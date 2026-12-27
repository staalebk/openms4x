/* C166 fixed-entry blocks. Use the normal C parser and target assembler.
 * A block may have callers in the middle of another function. Register
 * arguments, flags and fall-through here belong to that surrounding code. */
#include "c166cc.h"
#include "asm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern Node *cc_parse_string(const char *, const char *);
static Strs code;
static Map types, locals;
static int cursor, busy, automatic;
extern int cc_match_registers;

/* With no compatibility hints the lowest free temporary wins. A binding
 * ends at the closing brace, including the low byte and all bit aliases. */
static int scratch(int narrow) {
    int last = narrow ? 7 : 9;
    if (!cc_match_registers) cursor = 4;
    for (int i = 4; i <= last; i++) {
        if (cursor > last) cursor = 4;
        int r = cursor++;
        if (!(busy & (1 << r))) return r;
    }
    cc_raise("no free scratch register");
    return -1;
}

static int local(Node *n) {
    return nk(n, NK_StructRef) && nk(n->name_n,NK_ID) ?
        map_int(&locals,n->name_n->name,-1) : -1;
}
static const char *zero_of;
static const char *entry;
#define eq(a,b) (strcmp((a),(b)) == 0)
#define emit(...) strs_add(&code, cc_strf(__VA_ARGS__))

static const char *id(Node *n) {
    if (!nk(n, NK_ID)) cc_raise("expected identifier");
    return n->name;
}

static int call(Node *n, const char *name) {
    return nk(n, NK_FuncCall) && eq(id(n->name_n), name);
}

static int binary(Node *n, const char *op) {
    return nk(n, NK_BinaryOp) && eq(n->op, op);
}

static Node *args(Node *n, int count) {
    Node *head = n->args ? n->args->exprs : NULL;
    int i = 0;
    for (Node *a = head; a; a = a->next) i++;
    if (i != count) cc_raise("expected %d arguments to %s", count, id(n->name_n));
    return head;
}

static const char *literal(Node *n) {
    if (!nk(n, NK_Constant)) cc_raise("expected integer constant");
    return n->value;
}

static unsigned number(Node *n) {
    char *end;
    unsigned long v = strtoul(literal(n), &end, 0);
    if (*end || v > 0x7ffff) cc_raise("invalid target constant");
    return (unsigned)v;
}

static const char *far_target(Node *n) {
    unsigned a = number(n);
    return cc_strf("0x%02X:0x%04X", 8 + (a >> 16), a & 65535);
}

static int byte(Node *n) {
    if (local(n)>=0) return eq(id(n->field),"low");
    return call(n, "MEM8") || (nk(n, NK_ID) && !strncmp(n->name, "rl", 2));
}

static const char *operand(Node *n) {
    int r = local(n);
    if (r>=0) return cc_strf("r%s%d", byte(n) ? "l" : "", r);
    if (nk(n, NK_ID)) return id(n);
    if (nk(n, NK_Constant)) return cc_strf("#%s", literal(n));
    /* Split constant far pointers before narrowing the result to a word. */
    if (binary(n, "&") || binary(n, ">>")) {
        long long v;
        if (g_lcval(n, &v) && v >= 0 && v <= 0xFFFF)
            return cc_strf("#0x%04X", (unsigned)v);
    }
    if (call(n, "MEM8") || call(n, "MEM16")) {
        Node *a = args(n, 1);
        if (binary(a, "+")) return cc_strf("[%s+#%s]", id(a->left), literal(a->right));
        return cc_strf("[%s]", nk(a, NK_ID) ? id(a) : literal(a));
    }
    cc_raise("invalid fixed operand");
    return NULL;
}

static const char *field(Node *n) {
    if (call(n, "BIT")) {
        Node *a = args(n, 2);
        return cc_strf("%s.%u", literal(a), number(a->next));
    }
    if (nk(n, NK_StructRef)) {
        const char *p = id(n->name_n), *b = id(n->field);
        if (local(n)>=0) {
            if (b[0] == 'b') return cc_strf("r%d.%s",local(n),b+1);
            if (eq(b,"word") || eq(b,"low")) return NULL;
            cc_raise("invalid register field");
        }
        const char *port = eq(p,"port7") ? "P7" : eq(p,"port8") ? "P8" : eq(p,"cc6ic") ? "CC6IC" : NULL;
        if (!port || b[0] != 'b') cc_raise("invalid peripheral field");
        return cc_strf("%s.%s", port, b+1);
    }
    return NULL;
}

static const char *lookup(const char *key, const char *const options[][2]) {
    for (int i = 0; options[i][0]; i++)
        if (eq(key, options[i][0])) return options[i][1];
    cc_raise("unsupported operator or condition: %s", key);
    return NULL;
}

static void branch(Node *test, Node *action) {
    static const char *const flags[][2] = {
        {"equal","EQ"},{"unequal","NE"},{"below","ULT"},{"above","UGT"},
        {"at_most","ULE"},{"at_least","UGE"},{"negative","SLT"},
        {"nonnegative","SGE"},{"overflow","V"},{NULL,NULL}
    };
    static const char *const cmp[][2] = {
        {"==","EQ"},{"!=","NE"},{"<","ULT"},{">","UGT"},{"<=","ULE"},{">=","UGE"},{NULL,NULL}
    };
    const char *op = "jmpr", *dest = NULL, *cond = "UC";
    if (nk(action, NK_Goto)) dest = action->name;
    else if (nk(action, NK_Return)) {
        Node *n = action->expr;
        if (!test && !n) { emit("rets"); return; }
        if (!test && call(n,"resume_far")) { emit("jmps %s", far_target(args(n,1))); return; }
        if (call(n, "resume_long")) op = "jmpa";
        else if (!call(n, "resume")) cc_raise("expected tail transfer");
        dest = literal(args(n, 1));
    } else cc_raise("expected goto or return");
    if (nk(test, NK_StructRef) && eq(id(test->name_n),"flags")) {
        cond = lookup(id(test->field), flags);
    } else if (nk(test, NK_BinaryOp)) {
        Node *a = test->left;
        cond = lookup(test->op, cmp);
        if (nk(a, NK_Cast)) {
            Type *t = cc_type(a->to_type, &types);
            if (t->size != 2 || !t->sign) cc_raise("expected signed word comparison");
            if (cond[0]=='U') cond = cc_strf("S%s", cond+1);
            a = a->expr;
        }
        emit("cmp%s %s, %s", byte(a) ? "b" : "", operand(a), operand(test->right));
    } else if (test) {
        int inv = nk(test, NK_UnaryOp) && eq(test->op, "!");
        Node *n = inv ? test->expr : test;
        const char *bit = field(n);
        if (bit) {
            if (!eq(op,"jmpr")) cc_raise("bit branch must be relative");
            emit("%s %s, %s", inv ? "jnb" : "jb", bit, dest);
            return;
        }
        if (!zero_of || !eq(id(n), zero_of)) cc_raise("zero test requires a matching load");
        cond = inv ? "EQ" : "NE";
    }
    emit("%s cc_%s, %s", op, cond, dest);
}

static void load(const char *dest, Node *value, int narrow) {
    const char *op = narrow ? "movb" : "mov";
    if (nk(value, NK_Cast)) {
        Type *t = cc_type(value->to_type, &types);
        if (narrow || !byte(value->expr)) cc_raise("expected byte extension");
        if (t->size == 1 && t->sign) op = "movbs";
        else if (t->size == 2 && !t->sign) op = "movbz";
        else cc_raise("unsupported conversion");
        value = value->expr;
    }
    emit("%s %s, %s", op, dest, operand(value));
}

static void invoke(Node *n) {
    Node *fn = n->args ? n->args->exprs : NULL;
    int reg = 12;
    if (!fn) cc_raise("missing call target");
    for (Node *p = fn->next; p; p = p->next) {
        if (reg > 15) cc_raise("too many register arguments");
        load(cc_strf("r%d",reg++), p, 0);
    }
    emit("calls %s", far_target(fn));
}

/* Evaluate paired lookups right to left. A call destroys R4, so the
 * first result must survive the next lookup on the software stack. */
static void interpolate(Node *n) {
    Node *fn = args(n,4), *a = fn->next, *b = a->next, *factor = b->next;
    int tables = call(a,"lookup8");
    if (tables) {
        if (!call(b,"lookup8")) cc_raise("expected paired lookups");
        args(a,3); args(b,3);
        invoke(b);
        emit("movbz r4, rl4");
        emit("mov [-r0], r4");
        invoke(a);
        emit("movbz r12, rl4");
    } else emit("movbz r12, %s", operand(a));
    load("r14", factor, 0);
    if (tables) emit("mov r13, [r0+]");
    else emit("movbz r13, %s", operand(b));
    emit("calls %s", far_target(fn));
}

static void assign(Node *n) {
    static const char *const update[][2] = {
        {"+=","add"},{"-=","sub"},{"&=","and"},{"|=","or"},{"<<=","shl"},{">>=","shr"},{NULL,NULL}
    };
    Node *a = n->lvalue, *b = n->rvalue;
    const char *bit = field(a);
    if (bit) {
        const char *src = field(b);
        if (src && (eq(n->op,"=") || eq(n->op,"|="))) {
            emit("%s %s, %s",eq(n->op,"=") ? "bmov" : "bor",bit,src);
            return;
        }
        if (!eq(n->op,"=") || number(b)>1) cc_raise("expected bit assignment");
        emit("%s %s", number(b) ? "bset" : "bclr", bit);
        return;
    }
    const char *dst = operand(a);
    if (automatic && eq(n->op,"=") && (call(a,"MEM8") || call(a,"MEM16")) && local(b)<0) {
        int shift = binary(b,">>");
        int r = scratch(byte(a));
        Node *input = shift ? b->left : b;
        load(cc_strf("r%s%d", !shift && byte(a) ? "l" : "", r),input,!shift && byte(a));
        if (shift) emit("shr r%d, %s", r, operand(b->right));
        emit("mov%s %s, r%s%d",byte(a)?"b":"",dst,byte(a)?"l":"",r);
    } else if (!eq(n->op, "=")) {
        emit("%s%s %s, %s", lookup(n->op, update), byte(a) ? "b" : "", dst, operand(b));
    } else if (call(b,"restore")) {
        args(b,0);
        emit("mov %s, [r0+]", dst);
    } else if (call(b,"interpolate") && eq(dst,"rl4")) {
        interpolate(b);
    } else if (binary(b,"*") && eq(dst,"product") && nk(b->left,NK_Cast)) {
        Type *t = cc_type(b->left->to_type, &types);
        Node *x = b->left->expr, *y = b->right;
        if (t->size != 4) cc_raise("expected long product");
        if (t->sign) {
            if (!nk(x,NK_Cast) || !nk(y,NK_Cast) || !cc_type(x->to_type,&types)->sign ||
                !cc_type(y->to_type,&types)->sign) cc_raise("expected signed factors");
            x = x->expr; y = y->expr;
        }
        emit("%s %s, %s", t->sign ? "mul" : "mulu", id(x), id(y));
    } else if (binary(b,"-") && eq(id(b->right),dst)) {
        emit("neg %s",dst);
        emit("add %s, %s",dst,operand(b->left));
    } else if (binary(b,"+") && binary(b->right,"<<")) {
        load(dst, b->right->left, 0);
        emit("shl %s, %s",dst, operand(b->right->right));
        emit("add %s, %s",dst, operand(b->left));
    } else if (binary(b,"+")) {
        load(dst, b->left, byte(a));
        emit("add %s, %s",dst,operand(b->right));
    } else {
        load(dst, b, byte(a));
        if (nk(a,NK_ID) && !nk(b,NK_Cast)) zero_of = dst;
    }
}

static void intrinsic(Node *n) {
    if (call(n,"prefer_next")) {
        int reg = number(args(n,1));
        if (!automatic || reg < 4 || reg > 9) cc_raise("invalid scratch preference");
        if (cc_match_registers) cursor = reg;
    } else if (call(n,"invoke")) invoke(n);
    else if (call(n,"call")) emit("calls %s", far_target(args(n,1)));
    else if (call(n,"idle_slots")) {
        unsigned count = number(args(n,1));
        if (!count || count > 128) cc_raise("invalid padding");
        while (count--) emit("nop");
    } else if (call(n,"save")) emit("mov [-r0], %s", id(args(n,1)));
    else if (call(n,"save_context")) emit("scxt CP, %s", operand(args(n,1)));
    else if (call(n,"restore_context")) { args(n,0); emit("pop CP"); }
    else if (call(n,"interrupt_return")) { args(n,0); emit("reti"); }
    else if (call(n,"compare8") || call(n,"compare16")) {
        Node *a = args(n,2);
        emit("cmp%s %s, %s",call(n,"compare8")?"b":"", id(a), operand(a->next));
    } else if (call(n,"update_low") || call(n,"update_high")) {
        Node *a = args(n,3);
        if (!nk(a,NK_UnaryOp) || !eq(a->op,"&")) cc_raise("expected SFR address");
        const char *reg = id(a->expr);
        long address;
        if (!c166_sfr_addr(reg,&address)) cc_raise("unknown SFR %s",reg);
        if ((address & 0xfe00) == 0xf000) emit("extr #1");
        emit("bfld%s %s, %s, %s", call(n,"update_low")?"l":"h", reg, operand(a->next), operand(a->next->next));
    } else cc_raise("unsupported intrinsic: %s", id(n->name_n));
}

static void statement(Node *n) {
    if (nk(n,NK_If)) {
        if (n->iffalse) cc_raise("conditional transfer cannot have else");
        branch(n->cond,n->iftrue);
        zero_of = NULL;
        return;
    }
    zero_of = NULL;
    switch (n->kind) {
    case NK_Label: emit("%s:", n->name); statement(n->stmt); break;
    case NK_Compound: {
        int saved = busy;
        for (Node *p=n->block; p; p=p->next) statement(p);
        for (Node *p=n->block; p; p=p->next)
            if (nk(p,NK_Decl)) map_del(&locals,p->name);
        busy = saved;
        break;
    }
    case NK_Decl: {
        if (!automatic || n->init || !n->name || map_has(&locals,n->name))
            cc_raise("expected a fresh register local");
        int r = scratch(0);
        map_put_int(&locals,n->name,r);
        busy |= 1 << r;
        break;
    }
    case NK_Goto: case NK_Return: branch(NULL,n); break;
    case NK_FuncCall: intrinsic(n); break;
    case NK_Assignment: assign(n); break;
    default: cc_raise("unsupported block statement: %s", nk_name(n->kind));
    }
}

static void compile(Node *fn) {
    char *end;
    entry = fn->decl->name;
    const char *suffix = strrchr(entry, '_');
    if (!suffix || strncmp(suffix,"_0x",3)) cc_raise("expected BLOCK entry");
    long addr = strtol(suffix+1,&end,0);
    if (*end || addr < 0 || addr >= 0x70000 || (addr & 1)) cc_raise("invalid entry");
    map_init(&locals);
    busy = 0;
    cursor = 4;
    automatic = !strncmp(entry,"routine_",8);
    strs_init(&code);
    statement(fn->body);
    size_t size = 1;
    for (int i=0; i<code.n; i++) size += strlen(code.s[i])+1;
    char *src = cc_alloc(size), *p = src;
    for (int i=0; i<code.n; i++) p += sprintf(p,"%s\n",code.s[i]);
    *p = 0;
    unsigned char *bytes = NULL;
    int len;
    char error[256];
    if (!code.n) cc_raise("empty block");
    if (c166_assemble(src, (int)addr, &bytes, &len, error, sizeof error))
        cc_raise("%s",error);
    printf("%05lX ",addr);
    for (int i=0; i<len; i++) printf("%02X",bytes[i]);
    puts("");
    free(bytes);
}

int cc_blocks(void) {
    size_t size = 1 << 20;
    char *src = cc_alloc(size+1);
    size_t len = fread(src,1,size,stdin);
    if (len == size || ferror(stdin)) return 1;
    src[len] = 0;
    CC_TRY(frame) {
        Node *file = cc_parse_string(src,"<blocks>");
        map_init(&types);
        for (Node *n=file->decls; n; n=n->next) {
            if (nk(n,NK_Typedef)) map_put(&types,n->name,cc_type(n->type,&types));
            else if (nk(n,NK_FuncDef)) compile(n);
            else cc_raise("expected fixed-entry function");
        }
    } CC_CATCH(frame) {
        fprintf(stderr,"c166cc: %s: %s\n",entry ? entry : "blocks",cc_errmsg);
        return 1;
    } CC_END;
    return 0;
}
