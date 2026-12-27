/* Fixed entries for load_model_airmass_calc. */
#include "../abi.h"

/* Near descriptors for the manifold volume maps and their axes. */
#define desc_ip_vol_im_neg_is__n__maf_mes  0x4C78
#define desc_ip_vol_im__n__maf_mes         0x4C84
#define desc_ip_vol_im_is__n__maf_mes      0x4C90

#define c_conf_load MEM8(0x0DF3)
#define calculate_airflow() call(0x3B8D2)
#define flt_maf_sensor BIT(0xFD42, 6)
#define fn_5114a() call(0x5114A)
#define fn_51380() call(0x51380)
#define maf MEM16(0xE33A)
#define maf_kgh MEM16(0xE324)
#define maf_mes MEM16(0xE31E)
#define map_calc MEM16(0x8FD6)
#define modeled_flow MEM16(0xE340)
#define opst_overrun BIT(0xFD2C, 11)
#define pressure_sample MEM16(0xE312)
#define map_grd MEM16(0x8FD8)
#define map_delta MEM16(0x8FDA)
#define rpm MEM16(0xE0E4)

BLOCK(0x3B50A, load_model_airmass_calc)
{
    save(r9);
    save(r8);
    save(r7);
    save(r6);
    r8 = maf;
    if (flt_maf_sensor) goto loc_3b524;
    rl4 = c_conf_load;
    if (!rl4) return resume(0x3B528);
    if (rl4 == 1) return resume(0x3B568);
loc_3b524:
    return resume_long(0x3B63A);
}

BLOCK(0x3B548, store_pressure_sample)
{
    r4 = pressure_sample;
    map_calc = r4;
    calculate_airflow();
    r4 = maf;
    maf_mes = r4;
    r5 = modeled_flow;
    maf_kgh = r5;
    return resume_long(0x3B726);
}

BLOCK(0x3B580, load_model_airmass_calc_3b580)
{
    r14 = 0x4000;
}

BLOCK(0x3B59C, load_model_airmass_calc_3b59c)
{
    if (!opst_overrun) goto loc_3b5b4;
    r4 = map_grd;
    if ((s16)r4 < 0) goto loc_3b5ae;
    r12 = desc_ip_vol_im_is__n__maf_mes;
    return resume(0x3B5C6);
loc_3b5ae:
    r12 = desc_ip_vol_im_neg_is__n__maf_mes;
    return resume(0x3B5C6);
loc_3b5b4:
    r4 = map_grd;
    if ((s16)r4 < 0) return resume(0x3B5C2);
    r12 = desc_ip_vol_im__n__maf_mes;
    return resume(0x3B5C6);
}

BLOCK(0x3B626, load_model_airmass_calc_3b626)
{
    r13 = map_delta;
    fn_5114a();
    map_calc = r4;
    calculate_airflow();
    return resume_long(0x3B726);
}

BLOCK(0x3B64A, load_model_airmass_calc_3b64a)
{
    r14 = 0x4000;
    fn_51380();
    r4 >>= 1;
    r12 = maf;
    r13 = rpm;
    r14 = 0x4000;
}

BLOCK(0x3B678, load_model_airmass_calc_3b678)
{
    if (!opst_overrun) goto loc_3b690;
    r4 = map_grd;
    if ((s16)r4 < 0) goto loc_3b68a;
    r12 = desc_ip_vol_im_is__n__maf_mes;
    return resume(0x3B6A2);
loc_3b68a:
    r12 = desc_ip_vol_im_neg_is__n__maf_mes;
    return resume(0x3B6A2);
loc_3b690:
    r4 = map_grd;
    if ((s16)r4 < 0) return resume(0x3B69E);
    r12 = desc_ip_vol_im__n__maf_mes;
    return resume(0x3B6A2);
}

BLOCK(0x3B702, load_model_airmass_calc_3b702)
{
    r13 = map_delta;
    fn_5114a();
    map_calc = r4;
    calculate_airflow();
    r12 = r4;
    r13 = rpm;
    r14 = 0x4000;
}

BLOCK(0x3B8C8, load_model_airmass_calc_3b8c8)
{
    r6 = restore();
    r7 = restore();
    r8 = restore();
    r9 = restore();
    return;
}
