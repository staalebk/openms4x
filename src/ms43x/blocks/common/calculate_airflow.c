/* Fixed entries for calculate_airflow. */
#include "../abi.h"

#define apply_factor() call(0x51900)
#define axis_x_word(a, b, c) invoke(0x500B6, a, b, c)
#define axis_y_word(a, b, c) invoke(0x50114, a, b, c)
#define c_eng_disp MEM16(0x0756)
#define divide_long() call(0x5D73E)
#define divide_long_args(a, b, c) invoke(0x5D73E, a, b, c)
#define flt_tps_ch2_latch BIT(0xFD14, 10)
#define load_per_rev(a, b) invoke(0x5135C, a, b)
#define maf MEM16(0xE33A)
#define maf_tco_cor MEM8(0x8403)
#define map_calc MEM16(0x8FD6)
#define modeled_flow MEM16(0xE340)
#define product_high MEM16(0xFE0C)
#define product_low MEM16(0xFE0E)
#define nr_ip_maf_fraction MEM8(0xE31C)
#define nr_ip_maf_index MEM8(0xE31D)
#define ram_FF1C MEM16(0xFF1C)
#define rpm MEM16(0xE0E4)
#define scale_ratio(a, b, c) invoke(0x16B82, a, b, c)
#define table_word(a, b) invoke(0x50168, a, b)
#define tia MEM8(0x8432)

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

BLOCK(0x3BA08, calculate_airflow_3ba08)
{
    r4 = 0x0080;
}

BLOCK(0x3BA16, calculate_airflow_3ba16)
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

BLOCK(0x3BB1C, calculate_airflow_3bb1c)
{
    if (flt_tps_ch2_latch) return resume(0x3BB34);
}

BLOCK(0x3BB32, calculate_airflow_3bb32)
{
    return resume(0x3BB44);
}

BLOCK(0x3BB60, calculate_airflow_3bb60)
{
    return;
}
