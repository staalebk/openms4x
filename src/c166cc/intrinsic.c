/* Native C166 arithmetic for leaf wrappers. The operands already occupy
 * argument registers. No hidden scratch RAM or run-time library is needed. */
#include "c166cc.h"
#include <string.h>
#include <stdlib.h>

#define emit(...) strs_add(&out,cc_strf(__VA_ARGS__))

static int shift_count(Node *arg) {
    if (!nk(arg,NK_Constant)) cc_raise("expected constant shift count");
    char *end;
    long count = strtol(arg->value,&end,0);
    if (*end || count < 1 || count > 15) cc_raise("invalid shift count");
    return (int)count;
}

char **cc_leaf_intrinsic(Gen *g, Node *fd, int *count) {
    Node *ret = fd->body->block;
    if (!nk(ret,NK_Return) || ret->next || !nk(ret->expr,NK_FuncCall)) return NULL;
    Node *fn = ret->expr;
    if (!nk(fn->name_n,NK_ID)) return NULL;
    const char *name = fn->name_n->name;
    int add = !strcmp(name,"__builtin_add_sat16");
    int ratio = !strcmp(name,"__builtin_muldiv_u16_sat");
    int left = !strcmp(name,"__builtin_product_shl");
    if (!add && !ratio && !left && strcmp(name,"__builtin_product_shr")) return NULL;
    Node *p = fd->decl->type->args ? fd->decl->type->args->params : NULL;
    Node *a = fn->args ? fn->args->exprs : NULL;
    for (int i=0; i<(ratio ? 3 : 2); i++) {
        if (!p || !p->name || !nk(a,NK_ID) || strcmp(p->name,a->name) ||
            cc_type(p->type,g->typedefs)->size != 2)
            cc_raise("%s requires word parameters in declaration order",name);
        p = p->next;
        a = a->next;
    }
    if (p || ((add || ratio) ? a != NULL : (!a || !a->next || a->next->next)))
        cc_raise("%s: wrong argument count",name);
    Strs out = {0};
    if (add) {
        emit("add r12, r13");
        emit("jmpr cc_V, overflow");
        emit("mov r4, r12");
        emit("rets");
        emit("overflow:");
        emit("jmpr cc_N, positive");
        emit("mov r4, #0x8000");
        emit("rets");
        emit("positive:");
        emit("mov r4, #0x7FFF");
    } else if (ratio) {
        emit("mulu r12, r13");
        emit("divlu r14");
        emit("jmpr cc_V, overflow");
        emit("mov r4, [0xFE0E]");
        emit("rets");
        emit("overflow:");
        emit("mov r4, #0xFFFF");
    } else {
        /* Keep both halves in MDH:MDL until the sign and magnitude
         * checks finish. The two shifts are independent on this target. */
        int hi = shift_count(a), lo = shift_count(a->next);
        emit("mul r12, r13");
        emit("mov r12, [0xFE0C]");
        emit("jmpr cc_NN, magnitude");
        emit("neg r12");
        emit("magnitude:");
        emit("and r12, #0x%04X", (0xffffu << (15-hi)) & 0xffffu);
        emit("jmpr cc_EQ, combine");
        emit("mov r12, [0xFE0C]");
        emit("jmpr cc_NN, positive");
        emit("mov r12, #0x8000");
        emit("jmpr cc_UC, done");
        emit("positive:");
        emit("mov r12, #0x7FFF");
        emit("jmpr cc_UC, done");
        emit("combine:");
        emit("mov r12, [0xFE0C]");
        emit("mov r13, [0xFE0E]");
        emit("shl r12, #%d",hi);
        emit("%s r13, #%d",left ? "shl" : "shr",lo);
        emit("or r12, r13");
        emit("done:");
        emit("mov r4, r12");
    }
    emit("rets");
    *count = out.n;
    return out.s;
}
