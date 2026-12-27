#include "../shared/runtime.h"

typedef unsigned int u16;
extern unsigned long x_E562, x_E566;
extern u16 x_E56A, x_E56C, x_E32E, x_E330, x_E0E4;
extern bit b_FD78_11;
#define maf_flow x_E32E
#define eng_load x_E330
#define rpm x_E0E4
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
        flow = div_u32_u16_sat(maf_sum_a, maf_count_a << 2);
        maf_sum_a = 0;
        maf_count_a = 0;
    } else {
        flow = div_u32_u16_sat(maf_sum_b, maf_count_b << 2);
        maf_sum_b = 0;
        maf_count_b = 0;
    }
    maf_flow = flow;
    eng_load = div_frac_u16_sat(flow >> 1, rpm);
}

/* Seed the diagnostic filter in the units used by the selected sensor. */
extern const unsigned char c_70DF3;
extern const u16 c_70758, c_7075A;
extern u16 x_E326;
#define c_conf_load c_70DF3
#define c_map_diag_ini c_70758
#define c_maf_kgh_diag_ini c_7075A
#define maf_kgh_diag x_E326

void select_load_reference(void) /* 430069: 0x16B94 */
{
    maf_kgh_diag = c_conf_load ? c_maf_kgh_diag_ini : c_map_diag_ini;
}
