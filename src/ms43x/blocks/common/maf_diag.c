/* Fixed entries for maf_diag. */
#include "../abi.h"

#define c_conf_load MEM8(0x0DF3)
#define c_map_max_diag MEM16(0x0DF4)
#define c_map_min_diag MEM16(0x0DF6)
#define fault_type MEM8(0x81BD)
#define fn_511b6() call(0x511B6)
#define maf_adc MEM16(0xE530)
#define maf_kgh_diag MEM16(0xE326)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)
#define pressure_sample MEM16(0xE312)
#define maf_adc_8bit MEM8(0x8408)
#define report_faults BIT(0xFD78, 6)

BLOCK(0x3BB62, maf_diag)
{
    rl4 = c_conf_load;
    if (!rl4) goto loc_3bb6e;
    if (rl4 == 1) return resume(0x3BBFC);
    return resume(0x3BBFA);
loc_3bb6e:
    r4 = maf_adc;
    r4 &= 0x03FF;
    r4 >>= 2;
    maf_adc_8bit = rl4;
    if (!report_faults) return resume(0x3BBFA);
    if (opst_stop) return resume(0x3BBFA);
    if (opst_start) return resume(0x3BBFA);
}

BLOCK(0x3BBA8, maf_diag_3bba8)
{
    if (flags.at_most) return resume(0x3BBFA);
}

BLOCK(0x3BBCE, maf_diag_3bbce)
{
    r13 = pressure_sample;
    fn_511b6();
    maf_kgh_diag = r4;
    compare16(r4, c_map_min_diag);
}

BLOCK(0x3BBEC, maf_diag_3bbec)
{
    if (r4 <= c_map_max_diag) goto loc_3bbf8;
    rl4 = 1;
    fault_type = rl4;
loc_3bbf8:
    return resume(0x3BC86);
}

BLOCK(0x3BBFA, maf_diag_3bbfa)
{
    return resume(0x3BCBC);
}
