/* Optional register allocation and instruction scheduling for reproducing
 * hand-scheduled code. All layout choices live in an external plan. The
 * normal development compiler never opens that file. Work on operands,
 * never addresses in the image or the encoded instruction stream. */
#include "c166cc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const char *op, *a, *b; } Ins;
typedef struct { char symbol[64], options[512]; } Policy;
static Policy policies[128];
static int count;
#define eq(a,b) (strcmp((a),(b)) == 0)
#define is(i,o,d,s) (eq((i).op,o) && eq((i).a,d) && eq((i).b,s))
#define ins(op,a,b) ((Ins){op,a,b})
#define none ins("","","")

void cc_match_plan(const char *path) {
    FILE *f = fopen(path,"r");
    if (!f) cc_raise("cannot open register plan %s",path);
    char buf[640];
    while (fgets(buf,sizeof buf,f)) {
        char *text = strtok(buf," \t\r\n");
        if (!text || text[0]=='#') continue;
        if (count >= 128 || strlen(text)>=64) cc_raise("invalid plan entry");
        Policy *p = policies + count++;
        strcpy(p->symbol,text);
        for (char *opt; (opt=strtok(NULL," \t\r\n")); ) {
            if (*opt=='#') break;
            if (strlen(opt)+strlen(p->options)+3 >= sizeof p->options)
                cc_raise("schedule too long");
            strcat(p->options," ");
            strcat(p->options,opt);
        }
        strcat(p->options," ");
    }
    fclose(f);
}

static int has(const char *options, const char *key) {
    return strstr(options,cc_strf(" %s ",key)) != NULL;
}

static const char *options_for(const char *name) {
    for (int i=0; i<count; i++)
        if (eq(policies[i].symbol,name)) return policies[i].options;
    return NULL;
}

int cc_match_option(int org, const char *key) {
    if (!count) return 0;
    const char *opts = options_for(cc_strf("f_%05X", org));
    return opts && has(opts,key);
}

const char *cc_match_value(const char *name, const char *key) {
    if (!count || !name) return NULL;
    const char *opts = options_for(name);
    const char *value = opts ? strstr(opts, cc_strf(" %s=", key)) : NULL;
    if (!value) return NULL;
    value += strlen(key) + 2;
    return cc_strndup(value, strcspn(value, " "));
}

static Ins parse(const char *s) {
    s += strspn(s," \t");
    if (*s==';' || !*s) return none;
    const char *sep = strchr(s,' ');
    if (!sep) return ins(s,"","");
    const char *a = sep+1, *comma = strstr(a,", ");
    return ins(cc_strndup(s,sep-s),comma ? cc_strndup(a,comma-a) : a, comma ? comma+2 : "");
}

static void write_ins(Strs *out, Ins i) {
    if (*i.op) strs_add(out,cc_strf("%s%s%s%s%s",i.op,*i.a?" ":"",i.a,*i.b?", ":"",i.b));
}

static int label(Ins i) {
    return *i.op && i.op[strlen(i.op)-1]==':';
}

static int targets(Ins jump, Ins dest) {
    return label(dest) && eq(cc_strf("%s:",jump.b),dest.op);
}

static void bind(Ins *p, int n, const char *from, const char *to) {
    for (int j=0;j<n;j++) {
        if (eq(p[j].a,from)) p[j].a=to;
        if (eq(p[j].b,from)) p[j].b=to;
    }
}

/* Bind a register lifetime or a single memory transfer. Word and byte
 * bindings are intentionally distinct (e.g. a live R6 versus RL6). */
static void allocate(Ins *p, int n, const char *options) {
    char *copy = cc_strdup(options);
    for (char *opt=strtok(copy," "); opt; opt=strtok(NULL," ")) {
        char *sep=strchr(opt,'=');
        if (!sep) continue;
        *sep++=0;
        if (*opt=='r') { bind(p,n,opt,sep); continue; }
        for (int j=0;j<n;j++) {
            Ins *t=p+j;
            if (eq(t->op,"movb") && eq(t->b,opt)) {
                int span = eq(t[1].op,"cmpb") ? 2 : 1;
                bind(t,span,t->a,sep);
            } else if (j && eq(t->op,"mov") && eq(t->a,opt) && eq(t[-1].op,"mov")
                       && eq(t[-1].a,t->b) && t[-1].b[0]=='#') {
                bind(t-1,2,t->b,sep);
            }
        }
    }
}

static void schedule_args(Ins *t, const char *opts) {
    /* Independent argument loads may be issued in different orders. */
    if (!strncmp(t[0].op,"mov",3) && !strncmp(t[1].op,"mov",3) &&
        eq(t[0].a,"r12") && eq(t[1].a,"r13") && eq(t[2].op,"movbs") &&
        eq(t[2].a,"r14") && eq(t[3].op,"calls")) {
        if (has(opts,"args231")) {
            Ins first=t[0]; t[0]=t[1]; t[1]=t[2]; t[2]=first;
        } else if (has(opts,"args132")) {
            Ins second=t[1]; t[1]=t[2]; t[2]=second;
        }
    }
    if (has(opts,"signed-first") && eq(t[0].op,"mov") && eq(t[0].b,"r6") &&
        eq(t[1].op,"movbs") && eq(t[1].a,"r14")) {
        Ins saved=t[0]; t[0]=t[1]; t[1]=saved;
    }
    if (has(opts,"arg-order") && is(t[0],"mov","r13","r4") &&
        is(t[1],"mov","r12","r6") && eq(t[2].op,"calls")) {
        Ins first=t[0]; t[0]=t[1]; t[1]=first;
    }
}

/* Coalesce the result of a nested call until it actually needs to be
 * preserved. Both bypass branches still have the original R4 available. */
static void sink_save(Ins *t) {
    if (is(t[0],"mov","r6","r4") && eq(t[1].op,"jb") &&
        eq(t[2].op,"movb") && eq(t[3].op,"cmpb") &&
        eq(t[4].op,"jmpr") && eq(t[4].b,t[1].b)) {
        bind(t+2,2,t[2].a,"rl5");
        Ins save=t[0];
        memmove(t,t+1,4*sizeof *t);
        t[4]=save;
    }
    if (is(t[0],"mov","r13","r4") && eq(t[1].op,"shl") &&
        eq(t[1].a,"r13") && is(t[2],"mov","r12","r6")) {
        Ins shift=t[1]; shift.a="r4";
        t[2]=t[0]; t[0]=shift; t[1]=ins("mov","r12","r6");
    }
    if (is(t[0],"mov","r6","r4") && label(t[1]) &&
        eq(t[2].op,"mov") && eq(t[2].b,"r6")) {
        t[0]=none;
        t[2].b="r4";
    }
}

/* Use the live N flag for an explicit sign-bit test. A signed relation
 * that depends on overflow (SLT) must stay a signed relation. */
static void fold_sign(Ins *t) {
    if (is(t[0],"mov","r4","r12") && eq(t[1].op,"sub") &&
        is(t[2],"and","r4","#0x8000") && eq(t[3].op,"jmpr")) {
        t[0]=none; t[1].a=t[2].a="r12";
    }
    if (eq(t[0].op,"sub") && is(t[1],"and",t[0].a,"#0x8000") &&
        eq(t[2].op,"jmpr") && (eq(t[2].a,"cc_NE") || eq(t[2].a,"cc_EQ"))) {
        t[0].op="cmp";
        t[1]=none;
        t[2].a=eq(t[2].a,"cc_NE")?"cc_N":"cc_NN";
    }
}

static int keep_result(Ins *t, int remaining) {
    /* The destination of an absolute-value diamond already holds the
     * input on the nonnegative edge. A store sets N and clears V. */
    if (is(t[0],"cmp","r4","#0") && eq(t[1].a,"cc_SGE") && eq(t[2].op,"neg") &&
        targets(t[1],t[4]) && targets(t[3],t[6]) && eq(t[5].b,t[-1].a)) {
        t[0]=none; t[1].a="cc_NN"; t[1].b=t[3].b;
        t[3]=t[4]=t[5]=none;
    }
    if (eq(t[0].op,"mov") && eq(t[0].a,"r5") && is(t[1],"cmp","r5","#0") &&
        eq(t[2].a,"cc_SLT")) {
        bind(t,5,"r5","r4"); t[1]=none; t[2].a="cc_N";
    }
    /* The pre-call store must follow the load from the same address.
     * Retain the difference in a register across subsequent table calls. */
    if (is(t[0],"mov","r12","r4") && eq(t[1].a,"r13") && eq(t[2].op,"calls") &&
        is(t[3],"mov","r6","r4") && is(t[4],"mov",t[1].b,"r4")) {
        Ins arg=t[0], saved=t[4];
        t[0]=t[1]; t[1]=arg; t[4]=t[3]; t[3]=t[2]; t[2]=saved;
    }
    /* Keep the stored value live across calls instead of reloading it.
     * The plan opts in only when the intervening callees preserve R6. */
    if (eq(t->op,"mov") && t->a[0]=='[' && eq(t->b,"r4") && eq(t[1].a,"r12") &&
        t[1].b[0]=='#') {
        for (int k=1; k<remaining; k++) {
            if (is(t[k],"mov","r13",t->a)) {
                t[k].b="r6";
                return 1;
            }
            if (label(t[k]) || eq(t[k].a,"r6") || eq(t[k].a,t->a) ||
                t[k].op[0]=='j' || eq(t[k].b,t->a)) break;
        }
    }
    return 0;
}

static void mask_cache(Ins *t, int j, Ins *first) {
    if (j==0 && eq(t->op,"mov")) t->a="r5";
    if (eq(t->op,"and") && eq(t->b,first->b) && eq(t[1].op,"jmpr")) {
        t->b="r5";
        for (int k=2; k<=5; k++) {
            if (label(t[k]) && is(t[k+1],"jmpr","cc_UC",t[1].b)) {
                t[1].b=cc_strndup(t[k].op,strlen(t[k].op)-1);
                break;
            }
        }
    }
    if (eq(t->op,"mov") && t->b[0]=='#' && eq(t[1].op,"and") && eq(t[1].b,t->a))
        bind(t,2,t->a,"r5");
}

static void spills(Ins *t, const char *opts) {
    if (has(opts,"spill-byte")) {
        if (is(t[0],"movbz","r9","rl4")) t[0].a="r4";
        if (is(t[0],"mov","r13","r9") && eq(t[1].op,"movbs")) {
            t[0]=t[1];
            t[1]=ins("mov","r13","[r0+]");
        }
    }
    if (has(opts,"spill-word")) {
        if (is(t[0],"mov","r8","r4")) t[0].a="[-r0]";
        if (is(t[0],"mov","r12","r8")) t[0].b="[r0+]";
        if (eq(t[0].op,"mov") && eq(t[0].a,"r12") && is(t[1],"mov","r13","r4")) {
            Ins first=t[0]; t[0]=t[1]; t[1]=first;
        }
        if (eq(t->a,"r14") && t->b[0]=='#') t->b=cc_strf("#0x%04X",(unsigned)strtoul(t->b+1,NULL,0));
    }
}

/* The caller has already placed the first input in the result register.
 * Use a different scratch register for the intervening memory copy. */
static void live_input(Ins *p,int n) {
    if (n<4 || !eq(p[0].op,"mov") || !eq(p[0].a,"r4") ||
        !eq(p[1].op,"mov") || !eq(p[1].b,"r4") || !eq(p[2].op,"jb") ||
        !eq(p[3].op,"mov") || !eq(p[3].a,"r12")) cc_raise("expected live input");
    bind(p,2,"r4","r5");
    p[3].b="r4";
}

/* Narrow index, word-vector address and two adjacent reads. The index
 * stays in RL4 until the bounds test and R6 then holds the address. */
static void word_vector(Ins *p,int n) {
    for (int i=0;i+4<n;i++) {
        Ins *t=p+i;
        if (eq(t->op,"movb") && eq(t->a,"rl4") && t->b[0]=='[' &&
            eq(t[1].op,"subb") && eq(t[1].a,"rl4"))
            *t=ins("movbz","r4",t->b);
        if (is(t[0],"movbz","r4","rl4") && is(t[1],"shl","r4","#1") &&
            eq(t[2].op,"mov") && eq(t[2].a,"r5") && t[2].b[0]=='#' &&
            is(t[3],"add","r5","r4") && is(t[4],"mov","r9","r5")) {
            t[0].a=t[1].a="r6";
            t[2]=ins("add","r6",t[2].b);
            t[3]=t[4]=none;
            for (int k=i+5;k<n;k++)
                if (!strncmp(p[k].b,"[r9",3)) p[k].b=cc_strf("[r6%s",p[k].b+3);
            return;
        }
    }
    cc_raise("expected word vector address");
}

/* Branch arms that leave a word in R4 can pass it straight to the
 * common call. Save the result in the now-free address register. */
static void join_argument(Ins *p,int n) {
    for (int i=0;i+5<n;i++) {
        Ins *t=p+i;
        if (!is(t[0],"mov","r8","r4") || !label(t[1]) || !eq(t[2].op,"mov") ||
            !eq(t[2].a,"r12") || !is(t[3],"mov","r13","r8")) continue;
        for (int k=i-1;k>=0;k--) {
            if (is(p[k],"mov","r8","r4") && targets(p[k+1],t[1])) {
                p[k]=t[0]=none;
                t[3].b="r4";
                bind(t+4,n-i-4,"r8","r6");
                return;
            }
        }
    }
    cc_raise("expected common argument");
}

/* Keep the second half of a long return in R5 through the store and
 * shift. A following call consumes it as the first parameter. */
static void wide_result(Ins *t) {
    if (is(t[0],"mov","r13","#0") && eq(t[1].op,"mov") &&
        eq(t[1].a,"r14") && t[1].b[0]=='#' && eq(t[2].op,"calls")) {
        t[0].b="[0xFF1C]";
        t[1].b=cc_strf("#0x%04X",(unsigned)strtoul(t[1].b+1,NULL,0));
    }
    if (is(t[0],"mov","r4","r5") && is(t[1],"mov","r5","[0xFF1C]") &&
        eq(t[2].op,"mov") && t[2].a[0]=='[' && eq(t[2].b,"r4") &&
        is(t[3],"mov","r12","r4") && eq(t[4].op,"shr") && eq(t[4].a,"r12")) {
        t[0]=t[1]=none;
        t[2].b="r5";
        t[3]=ins("shr","r5",t[4].b);
        t[4]=ins("mov","r12","r5");
    }
}

char **cc_schedule(const char *name, char **lines, int *size) {
    const char *opts = options_for(name);
    if (!opts) return lines;
    /* Layout-only policies must preserve labels and switch metadata. */
    if (eq(opts," shared-return ") || eq(opts," local-returns ") ||
        eq(opts," wide-exit ") || !strncmp(opts," bit-limit=",11) ||
        eq(opts," wide-chain ") || eq(opts," guard-result ") || (strstr(opts," gap=") && !has(opts,"caller-frame")) ||
        strstr(opts," cases=")) return lines;

    /* Pad lookahead with empty instructions. Never inspect another function. */
    Ins *p=cc_alloc((*size+10)*sizeof *p);
    for (int i=0;i<*size+10;i++) p[i]=none;
    int n=0;
    p++;
    for (int j=0;j<*size;j++) {
        Ins t=parse(lines[j]);
        if (!*t.op) continue;
        if (has(opts,"caller-frame") && eq(t.op,"mov") &&
            (eq(t.a,"[-r0]") || eq(t.b,"[r0+]"))) {
            const char *reg = eq(t.a,"[-r0]") ? t.b : t.a;
            if (reg[0]=='r' && reg[1]>='6' && reg[1]<='9' && !reg[2]) continue;
        }
        p[n++]=t;
    }
    allocate(p,n,opts);
    if (has(opts,"live-input")) live_input(p,n);
    if (has(opts,"word-vector")) word_vector(p,n);
    if (has(opts,"join-arg")) join_argument(p,n);

    /* Select a call argument directly in the branches leading to a
     * shared call. Only substitute immediate definitions of the local. */
    if (has(opts,"select-arg")) {
        for (int j=0;j<n;j++) {
            if (eq(p[j].op,"mov") && eq(p[j].a,"r9") && p[j].b[0]=='#')
                p[j].a="r12";
            if (is(p[j],"mov","r12","r9")) p[j]=none;
        }
    }
    /* A copy sequence can start at a different point in the temporary
     * register rotation. Each load is used by exactly one store. */
    if (has(opts,"rotate-copies")) {
        const char *regs[]={"r4","r5","r2","r3","r1"};
        for (int j=0;j+9<n;j++) {
            int k=0;
            for (;k<5;k++) {
                Ins *t=p+j+2*k;
                if (!eq(t->op,"mov") || !eq(t->a,regs[k]) || strncmp(t->b,"[0x",3) ||
                    !eq(t[1].op,"mov") || !eq(t[1].b,regs[k]) || strncmp(t[1].a,"[0x",3)) break;
            }
            if (k!=5) continue;
            for (k=0;k<5;k++) bind(p+j+2*k,2,regs[k],regs[(k+1)%5]);
        }
    }
    Strs out={0};
    for (int j=0;j<n;j++) {
        Ins *t=p+j;
        int preserve=0;
        if (has(opts,"wide-result")) wide_result(t);
        if (has(opts,"pair-product") && eq(t->op,"mulu") && eq(t->a,"r12") &&
            is(t[1],"mov","r13","[0xFE0C]") && is(t[2],"mov","r12","[0xFE0E]")) {
            write_ins(&out,ins("mov","r13",t->b));
            t->b="r13";
            Ins swap=t[1]; t[1]=t[2]; t[2]=swap;
        }
        if (has(opts,"mul-scale")) {
            if (eq(t->op,"movbz") && eq(t->a,"r13") && is(t[1],"shl","r13","#8"))
                write_ins(&out,ins("mov","r4","#0x0100"));
            if (is(*t,"shl","r13","#7") || is(*t,"shl","r13","#8")) {
                if (eq(t->b,"#7")) write_ins(&out,ins("mov","r4","#0x0080"));
                write_ins(&out,ins("mul","r13","r4"));
                *t=ins("mov","r13","[0xFE0E]");
            }
        }
        if (has(opts,"split-arg") && is(*t,"movbz","r4","rl4") &&
            eq(t[1].op,"shl") && eq(t[1].a,"r4") && label(t[2]) &&
            is(t[3],"mov","r12","r4")) {
            bind(t,2,"r4","r12");
            t[3]=none;
        }
        if (has(opts,"split-arg") && eq(t->op,"calls") && eq(t[1].op,"jmpr") &&
            eq(t[1].a,"cc_UC") && label(t[2]) && is(t[6],"movbz","r4","rl4") &&
            targets(t[1],t[8])) {
            write_ins(&out,*t);
            *t=ins("mov","r12","r4");
        }
        if (has(opts,"reload-first") && is(*t,"mov","r12","r4") &&
            eq(t[-1].op,"mov") && eq(t[-1].b,"r4") && t[-1].a[0]=='[')
            t->b=t[-1].a;
        /* A leaf called inside this frame may borrow the next two
         * callee-saved registers in the published calling convention. */
        if (has(opts,"save-pair")) {
            if (is(*t,"mov","[-r0]","r8")) {
                write_ins(&out,*t);
                write_ins(&out,ins("mov","[-r0]","r7"));
                write_ins(&out,ins("mov","[-r0]","r6"));
                continue;
            }
            if (is(*t,"mov","r8","[r0+]")) {
                write_ins(&out,ins("mov","r6","[r0+]"));
                write_ins(&out,ins("mov","r7","[r0+]"));
            }
        }
        if (has(opts,"reload-arg") && is(*t,"mov","r13","r4") && eq(t[1].op,"calls")) {
            for (int k=j-1;k>=0 && eq(p[k].op,"mov");k--) {
                if (eq(p[k].a,"r4")) break;
                if (eq(p[k].b,"r4") && !strncmp(p[k].a,"[0x",3)) {
                    t->b=p[k].a;
                    break;
                }
            }
        }
        if (has(opts,"live-result")) {
            /* Reuse the byte load across a direct jump to a comparison. */
            if (eq(t->op,"movb") && label(t[-1]) && eq(t[1].op,"cmpb"))
                for (int k=1;k<j;k++)
                    if (targets(p[k],t[-1]) && is(p[k-1],"movb",t->a,t->b)) *t=none;
            if (eq(t->op,"mov") && eq(t->b,"#0")) t->b="#0x0000";
            if (eq(t->a,"r5") && eq(t[1].b,"r5") && eq(t[2].b,"r5") && eq(t[3].b,"r5"))
                bind(t,5,"r5","r4");
            preserve=keep_result(t,n-j);
        }
        if (has(opts,"fold-sign")) fold_sign(t);
        if (has(opts,"cache-mask")) mask_cache(t,j,p);
        if (has(opts,"sink-save")) sink_save(t);
        /* A direct far call immediately followed by a far return can
         * pass the caller's return address on to the callee. */
        if (has(opts,"tail-call") && eq(t->op,"calls") && eq(t[1].op,"rets")) {
            t->op="jmps";
            t[1]=none;
        }
        /* Removing the save/restore frame exposes a direct return. */
        if (has(opts,"local-returns") && eq(t->op,"jmpr") && eq(t->a,"cc_UC") &&
            eq(p[n-1].op,"rets")) {
            for (int k=n-2; k>j && label(p[k]); --k)
                if (targets(*t,p[k])) *t=ins("rets","","");
        }
        if (has(opts,"join-return") && eq(t->op,"rets") && label(t[1]) && label(p[n-2]))
            *t=ins("jmpr","cc_UC",cc_strndup(p[n-2].op,strlen(p[n-2].op)-1));
        /* Compare the low byte in place, keeping the return register
         * free for the other operand. The word dies at the final store. */
        if (has(opts,"direct-word") && is(*t,"mov","r4","r6")) {
            if (eq(t[1].op,"cmpb") && eq(t[1].a,"rl4")) {
                t[1].a="rl6";
                continue;
            }
            if (eq(t[1].op,"sub") && eq(t[1].a,"r4") && t[1].b[0]=='#' &&
                eq(t[2].op,"shl") && eq(t[2].a,"r4") && t[2].b[0]=='#' &&
                eq(t[3].op,"mov") && eq(t[3].b,"r4") && !strncmp(t[3].a,"[0x",3)) {
                bind(t+1,3,"r4","r6");
                continue;
            }
        }
        if (has(opts,"shift-first") && is(t[0],"mov","r12","r4") &&
            eq(t[1].op,"shr") && eq(t[1].a,"r12")) {
            t[0]=t[1]; t[0].a="r4"; t[1]=ins("mov","r12","r4");
        }
        if (has(opts,"short-store") && eq(t->op,"movb") && t->b[0]=='#' &&
            eq(t[1].op,"movb") && eq(t[1].b,t->a) &&
            label(t[2])) bind(t,2,t->a,"rl4");
        if (has(opts,"alt-store") && eq(t->op,"movb") && t->b[0]=='#' &&
            eq(t[1].op,"movb") && eq(t[1].b,t->a)) bind(t,2,t->a,"rl5");
        /* Widen the stored byte directly from memory at a former join. */
        if (has(opts,"reload-byte") && eq(t->op,"movbz") && eq(t[-1].op,"movb") &&
            !strncmp(t[-1].a,"[0x",3) && eq(t[-1].b,t->b) && !strncmp(t->b,"rl",2))
            t->b=t[-1].a;
        /* Recover the reload at a former control-flow join. */
        if (has(opts,"reload-test") && eq(t->op,"cmp") && eq(t->b,"#0") &&
            eq(t[-1].op,"mov") && eq(t[-1].b,t->a) && !strncmp(t[-1].a,"[0x",3) &&
            eq(t[1].op,"jmpr") && (eq(t[1].a,"cc_EQ") || eq(t[1].a,"cc_NE")))
            *t=ins("mov",t->a,t[-1].a);
        if (has(opts,"push-result") && is(*t,"movbz","r5","rl4") &&
            is(t[1],"mov","[-r0]","r5")) bind(t,2,"r5","r4");
        schedule_args(t,opts);
        spills(t,opts);
        if ((eq(t->op,"mov") || eq(t->op,"movb")) && eq(t->a,t->b)) continue;
        write_ins(&out,*t);
        if (preserve) write_ins(&out,ins("mov","r6","r4"));
        if (has(opts,"spill-byte") && is(*t,"movbz","r4","rl4"))
            write_ins(&out,ins("mov","[-r0]","r4"));
    }
    *size=out.n;
    return out.s;
}

/* The MS43X compare handlers have a private two-word register bank.
 * R0 is scratch and R1 is static across interrupts. There is no stack
 * pointer in this bank, and even R2 may belong to a different handler. */
char **cc_private_pair(Gen *g, Node *fd, int *size) {
    const char *word[2] = {NULL, NULL};
    for (Node *d=fd->body->block; nk(d,NK_Decl); d=d->next) {
        int persistent = d->nstorage == 1 && eq(d->storage[0],"static");
        Var *v = map_get(&g->vars, d->name);
        if (!v || !v->has_reg || !v->ty || v->ty->size != 2 || d->init || word[persistent])
            cc_raise("expected one scratch and one persistent interrupt word");
        word[persistent] = cc_strf("r%d",v->reg);
    }
    if (!word[0] || !word[1]) cc_raise("incomplete private interrupt bank");
    Ins *p=cc_alloc((g->nout+2)*sizeof *p);
    int n=0;
    for (int i=0;i<g->nout;i++) {
        Ins t=parse(g->out[i]);
        if (*t.op) p[n++]=t;
    }
    p[n]=p[n+1]=none;
    bind(p,n,word[0],"r0");
    bind(p,n,word[1],"r1");
    Strs out={0};
    for (int i=0;i<n;i++) {
        Ins *t=p+i;
        /* A = B - A, with no third register available. */
        if (eq(t->op,"mov") && eq(t->a,"r4") && eq(t[1].op,"sub") &&
            eq(t[1].a,"r4") && is(t[2],"mov",t[1].b,"r4") &&
            (eq(t[1].b,"r0") || eq(t[1].b,"r1")) &&
            (t->b[0]=='#' || !strncmp(t->b,"[0x",3))) {
            write_ins(&out,ins("neg",t[1].b,""));
            write_ins(&out,ins("add",t[1].b,t->b));
            i+=2;
            continue;
        }
        for (int j=0;j<2;j++) {
            const char *s=j ? t->b : t->a;
            if ((*s=='r' && !eq(s,"r0") && !eq(s,"r1")) || strstr(s,"[r") || strstr(s,"[-r"))
                cc_raise("operand outside private interrupt bank: %s",s);
        }
        write_ins(&out,*t);
    }
    *size=out.n;
    return out.s;
}
