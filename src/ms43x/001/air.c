typedef unsigned int u16;
extern unsigned long x_E562, x_E566;
extern u16 x_E56A, x_E56C, x_E32E, x_E330, x_E0E4;
extern bit b_FD78_11;
extern u16 f_51480(unsigned long sum, u16 divisor);
extern u16 f_5135C(u16 flow, u16 rpm);
#define maf_flow x_E32E
#define eng_load x_E330
#define rpm x_E0E4
#define average f_51480
#define load_per_rev f_5135C

/* MS43X uses four counts per sample, then halves the mean flow
 * for the load calculation. Keep the unhalved mean for diagnostics. */
void eng_load_calc(void) /* 430069: 0x3B4B2 */
{
    u16 flow;
    if (b_FD78_11) {
        flow = average(x_E562, x_E56A << 2);
        x_E562 = 0;
        x_E56A = 0;
    } else {
        flow = average(x_E566, x_E56C << 2);
        x_E566 = 0;
        x_E56C = 0;
    }
    maf_flow = flow;
    eng_load = load_per_rev(flow >> 1, rpm);
}
