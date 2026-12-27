/* Load source selection, pressure filtering and modeled airflow. */
#include "../abi.h"

#define apply_factor() call(0x51900)
#define axis_x_word(a, b, c) invoke(0x500B6, a, b, c)
#define axis_y_word(a, b, c) invoke(0x50114, a, b, c)
#define c_conf_load MEM8(0x0DF3)
#define c_eng_disp MEM16(0x0756)
#define c_maf_kgh_diag_ini MEM16(0x075A)
#define c_map_diag_ini MEM16(0x0758)
#define c_map_max_diag MEM16(0x0DF4)
#define c_map_min_diag MEM16(0x0DF6)
#define calculate_airflow() call(0x3B8D2)
#define divide_long() call(0x5D73E)
#define divide_long_args(a, b, c) invoke(0x5D73E, a, b, c)
#define fault_type MEM8(0x81BD)
#define flt_maf_sensor BIT(0xFD42, 6)
#define flt_tps_ch2_latch BIT(0xFD14, 10)
#define fn_5114a() call(0x5114A)
#define fn_511b6() call(0x511B6)
#define fn_51380() call(0x51380)
#define load_per_rev(a, b) invoke(0x5135C, a, b)
#define maf MEM16(0xE33A)
#define maf_adc MEM16(0xE530)
#define maf_kgh MEM16(0xE324)
#define maf_kgh_diag MEM16(0xE326)
#define maf_mes MEM16(0xE31E)
#define maf_tco_cor MEM8(0x8403)
#define map_calc MEM16(0x8FD6)
#define modeled_flow MEM16(0xE340)
#define opst_overrun BIT(0xFD2C, 11)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)
#define pressure_sample MEM16(0xE312)
#define product_high MEM16(0xFE0C)
#define product_low MEM16(0xFE0E)
#define maf_adc_8bit MEM8(0x8408)
#define map_grd MEM16(0x8FD8)
#define map_delta MEM16(0x8FDA)
#define nr_ip_maf_fraction MEM8(0xE31C)
#define nr_ip_maf_index MEM8(0xE31D)
#define ram_FF1C MEM16(0xFF1C)
#define report_faults BIT(0xFD78, 6)
#define rpm MEM16(0xE0E4)
#define scale_ratio(a, b, c) invoke(0x16B82, a, b, c)
#define table_word(a, b) invoke(0x50168, a, b)
#define tia MEM8(0x8432)

BLOCK(0x16B94, select_load_reference)
{
    rl4 = c_conf_load;
    if (!rl4) goto loc_16ba0;
    r4 = c_maf_kgh_diag_ini;
    goto loc_16ba4;
loc_16ba0:
    r4 = c_map_diag_ini;
loc_16ba4:
    maf_kgh_diag = r4;
}

BLOCK(0x16C20, airflow_16c20)
{
    if (flags.unequal) return resume_long(0x16D68);
}

BLOCK(0x16C4C, airflow_16c4c)
{
    r14 = 0x4000;
}

BLOCK(0x3B50A, calculate_load)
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

BLOCK(0x3B580, airflow_3b580)
{
    r14 = 0x4000;
}

BLOCK(0x3B59C, airflow_3b59c)
{
    if (!opst_overrun) goto loc_3b5b4;
    r4 = map_grd;
    if ((s16)r4 < 0) goto loc_3b5ae;
    r12 = 0x4C90;
    return resume(0x3B5C6);
loc_3b5ae:
    r12 = 0x4C78;
    return resume(0x3B5C6);
loc_3b5b4:
    r4 = map_grd;
    if ((s16)r4 < 0) return resume(0x3B5C2);
    r12 = 0x4C84;
    return resume(0x3B5C6);
}

BLOCK(0x3B626, airflow_3b626)
{
    r13 = map_delta;
    fn_5114a();
    map_calc = r4;
    calculate_airflow();
    return resume_long(0x3B726);
}

BLOCK(0x3B64A, airflow_3b64a)
{
    r14 = 0x4000;
    fn_51380();
    r4 >>= 1;
    r12 = maf;
    r13 = rpm;
    r14 = 0x4000;
}

BLOCK(0x3B678, airflow_3b678)
{
    if (!opst_overrun) goto loc_3b690;
    r4 = map_grd;
    if ((s16)r4 < 0) goto loc_3b68a;
    r12 = 0x4C90;
    return resume(0x3B6A2);
loc_3b68a:
    r12 = 0x4C78;
    return resume(0x3B6A2);
loc_3b690:
    r4 = map_grd;
    if ((s16)r4 < 0) return resume(0x3B69E);
    r12 = 0x4C84;
    return resume(0x3B6A2);
}

BLOCK(0x3B702, airflow_3b702)
{
    r13 = map_delta;
    fn_5114a();
    map_calc = r4;
    calculate_airflow();
    r12 = r4;
    r13 = rpm;
    r14 = 0x4000;
}

BLOCK(0x3B8C8, airflow_3b8c8)
{
    r6 = restore();
    r7 = restore();
    r8 = restore();
    r9 = restore();
    return;
}

BLOCK(0x3B9BA, select_airflow_table)
{
    axis_y_word(0x3E60, 0x001D, map_calc);
    axis_x_word(0x3E82, 0x001D, rpm);
    r4 = (u16)nr_ip_maf_index;
    rl4 -= 1;
    if (rl4 <= 7) goto loc_3b9e6;
    rl4 = 7;
loc_3b9e6:
    r6 = 0x4CE4 + ((u16)rl4 << 1);
    if (rl4 >= 7) return resume(0x3BA42);
    r12 = MEM16(r6);
    r13 = 0x001F;
}

BLOCK(0x3BA08, airflow_3ba08)
{
    r4 = 0x0080;
}

BLOCK(0x3BA16, airflow_3ba16)
{
    save(r4);
    table_word(MEM16(r6 + 0x0002), 0x001F);
    r12 = r4;
    r13 = (u16)nr_ip_maf_fraction;
    r4 = 0x0080;
}

BLOCK(0x3BA40, compute_modeled_flow)
{
    goto loc_3ba4c;
    /* Separate entry for the last table, with no following cell to blend. */
    table_word(MEM16(r6), 0x001F);
loc_3ba4c:
    scale_ratio(c_eng_disp, r4, 0x0400);
    r6 = r4;
    scale_ratio(rpm, 0x05EB, 0x8000);
    r7 = r4;
    divide_long_args(map_calc, ram_FF1C, 0x000A);
    scale_ratio(r5, r6, 0x0400);
    r12 = r4;
    r13 = r7;
    product = (u32)r12 * r13;
    r12 = product_low;
    r13 = product_high;
    r14 = (u16)tia + 0x012C;
    divide_long();
    modeled_flow = r5;
    r5 >>= 1;
    load_per_rev(r5, rpm);
    r12 = r4;
    r4 = 0x0100;
    r13 = (u16)maf_tco_cor;
    product = (s32)(s16)r13 * (s16)r4;
    r13 = product_low;
    apply_factor();
    maf = r4;
}

BLOCK(0x3BB1C, airflow_3bb1c)
{
    if (flt_tps_ch2_latch) return resume(0x3BB34);
}

BLOCK(0x3BB32, airflow_3bb32)
{
    return resume(0x3BB44);
}

BLOCK(0x3BB60, airflow_3bb60)
{
    return;
}

BLOCK(0x3BB62, check_airflow)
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

BLOCK(0x3BBA8, airflow_3bba8)
{
    if (flags.at_most) return resume(0x3BBFA);
}

BLOCK(0x3BBCE, airflow_3bbce)
{
    r13 = pressure_sample;
    fn_511b6();
    maf_kgh_diag = r4;
    compare16(r4, c_map_min_diag);
}

BLOCK(0x3BBEC, airflow_3bbec)
{
    if (r4 <= c_map_max_diag) goto loc_3bbf8;
    rl4 = 1;
    fault_type = rl4;
loc_3bbf8:
    return resume(0x3BC86);
}

BLOCK(0x3BBFA, airflow_3bbfa)
{
    return resume(0x3BCBC);
}
