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
#define maf_sum_a x_E562
#define maf_sum_b x_E566
#define maf_count_a x_E56A
#define maf_count_b x_E56C
#define maf_read_buffer_a b_FD78_11

/* MS43X uses four counts per sample, then halves the mean flow
 * for the load calculation. Keep the unhalved mean for diagnostics. */
void eng_load_calc(void) /* 430069: 0x3B4B2 */
{
    u16 flow;
    if (maf_read_buffer_a) {
        flow = average(maf_sum_a, maf_count_a << 2);
        maf_sum_a = 0;
        maf_count_a = 0;
    } else {
        flow = average(maf_sum_b, maf_count_b << 2);
        maf_sum_b = 0;
        maf_count_b = 0;
    }
    maf_flow = flow;
    eng_load = load_per_rev(flow >> 1, rpm);
}

/* Seed the diagnostic filter in the units used by the selected sensor. */
extern const unsigned char c_70DF3;
extern const u16 c_70758, c_7075A;
extern u16 x_E326;
#define c_conf_load c_70DF3
#define c_map_diag_ini c_70758
#define c_maf_kgh_diag_ini c_7075A
#define maf_kgh_diag x_E326
#define select_load_reference f_16B94

void select_load_reference(void)
{
    maf_kgh_diag = c_conf_load ? c_maf_kgh_diag_ini : c_map_diag_ini;
}
