/* Injection blending, correction and record I/O. */
#include "../abi.h"

#define ac_delay() call(0x1D254)
#define blend() call(0x51850)
#define c_lam_mv_dif_cp_fl MEM16(0x0712)
#define c_lc_af_target_e85 MEM8(0x1332)
#define c_lc_af_target_ron98 MEM8(0x1333)
#define c_n_max_cp_fl MEM8(0x0BF4)
#define c_n_min_fl MEM8(0x0C12)
#define c_nls_af_target_e85 MEM8(0x133A)
#define c_nls_af_target_ron98 MEM8(0x133B)
#define c_ral_af_target_e85 MEM8(0x1341)
#define c_ral_af_target_ron98 MEM8(0x1342)
#define ee_read_block(a, b, c) invoke(0x3D7B0, a, b, c)
#define ee_u16_seq_check(a, b) invoke(0x3DD3C, a, b)
#define ee_write_block(a, b, c) invoke(0x3D918, a, b, c)
#define eng_run_time_ee MEM16(0x8824)
#define flag_FD34_10 BIT(0xFD34, 10)
#define launch_active BIT(0xFDF8, 0)
#define no_lift_shift_active BIT(0xFDF8, 1)
#define rolling_antilag_active BIT(0xFDF8, 2)
#define store_record() call(0x3D67E)
#define axis_x_word(a, b, c) invoke(0x500B6, a, b, c)
#define axis_y_word() call(0x50114)
#define table_byte(a, b) invoke(0x5029A, a, b)
#define fn_5194c() call(0x5194C)
#define injection_blend MEM8(0x8483)
#define lam_mv_dif_cp MEM16(0x8C5E)
#define lv_fl BIT(0xFD9A, 10)
#define maf MEM16(0xE33A)
#define maf_high MEM8(0xE33B)
#define n_32 MEM8(0x807F)
#define pvs_at_full_load_threshold BIT(0xFD42, 13)
#define ram_411B8 MEM8(0x91B8)
#define ram_411B9 MEM8(0x91B9)
#define rpm MEM16(0xE0E4)
#define ti_fl MEM16(0x91A0)

BLOCK(0x3D3B6, fuel_3d3b6)
{
    return resume_long(0x3D476);
}

BLOCK(0x3D3D6, fuel_3d3d6)
{
    compare8(rl4, maf_high);
}

BLOCK(0x3D3E2, fuel_3d3e2)
{
    r12 = 0x17C6;
}

BLOCK(0x3D3EA, blend_injection)
{
    r14 = maf;
    axis_y_word();
    axis_x_word(0x0B6C, 0x001D, rpm);
    table_byte(0x169C, 0x001F);
    r4 = (u16)rl4;
    save(r4);
    table_byte(0x175C, 0x001F);
    r12 = (u16)rl4;
    r14 = (s8)injection_blend;
    r13 = restore();
    blend();
    r6 = (u16)rl4;
    if (launch_active) goto loc_3d43a;
    if (no_lift_shift_active) goto loc_3d444;
    if (rolling_antilag_active) goto loc_3d44e;
    goto loc_3d464;
loc_3d43a:
    r12 = (u16)c_lc_af_target_e85;
    r13 = (u16)c_lc_af_target_ron98;
    goto loc_3d456;
loc_3d444:
    r12 = (u16)c_nls_af_target_e85;
    r13 = (u16)c_nls_af_target_ron98;
    goto loc_3d456;
loc_3d44e:
    r12 = (u16)c_ral_af_target_e85;
    r13 = (u16)c_ral_af_target_ron98;
loc_3d456:
    r14 = (u16)injection_blend;
    blend();
    if (rl6 >= rl4) goto loc_3d464;
    r6 = (u16)rl4;
loc_3d464:
    if (rl6 == 0x80) goto loc_3d476;
    if (pvs_at_full_load_threshold) goto loc_3d478;
    ac_delay();
    pvs_at_full_load_threshold = 1;
    goto loc_3d478;
loc_3d476:
    pvs_at_full_load_threshold = 0;
loc_3d478:
    rl4 = maf_high;
}

BLOCK(0x3D490, apply_injection_correction)
{
    if (flag_FD34_10) goto loc_3d4c8;
    if (!pvs_at_full_load_threshold) goto loc_3d4ca;
    rl4 = n_32;
    if (rl4 < c_n_min_fl) goto loc_3d4c8;
    if (lv_fl) goto loc_3d4bc;
    r4 = lam_mv_dif_cp;
    if (r4 >= c_lam_mv_dif_cp_fl) goto loc_3d4ba;
    rl4 = n_32;
    if (rl4 < c_n_max_cp_fl) goto loc_3d4c8;
loc_3d4ba:
    lv_fl = 1;
loc_3d4bc:
    r6 -= 0x0080;
    r6 <<= 4;
    ti_fl = r6;
    goto loc_3d4d4;
loc_3d4c8:
    pvs_at_full_load_threshold = 0;
loc_3d4ca:
    if (!lv_fl) goto loc_3d4d4;
    lv_fl = 0;
    ti_fl = ZEROS;
loc_3d4d4:
    r12 = (u16)ram_411B8;
    r13 = 0x1000;
    r13 -= ti_fl;
    fn_5194c();
    ram_411B9 = rl4;
}

BLOCK(0x3D650, read_record)
{
    save(r9);
    r9 = 0xF9C0;
    ee_read_block(0, 6, 1);
    if (rl4 != 1) goto loc_3d676;
    ee_u16_seq_check(r9, 1);
    if (rl4 != 1) goto loc_3d676;
    eng_run_time_ee = MEM16(r9);
    goto loc_3d67a;
loc_3d676:
    eng_run_time_ee = ZEROS;
loc_3d67a:
    r9 = restore();
    return;
}

BLOCK(0x3D67E, write_record)
{
    save(r9);
    r9 = 0xF9C0;
    r4 = r9;
    MEM16(r4) = eng_run_time_ee;
    r4 = eng_run_time_ee + 1;
    MEM16(r9 + 0x0002) = r4;
    r4 = eng_run_time_ee + 2;
    MEM16(r9 + 0x0004) = r4;
    ee_write_block(0, 6, 1);
    r9 = restore();
}

BLOCK(0x3D6C4, fuel_3d6c4)
{
    return resume(0x3D6D8);
}

BLOCK(0x3D6C8, fuel_3d6c8)
{
    return resume(0x3D6D8);
}

BLOCK(0x3D6CA, fuel_3d6ca)
{
    store_record();
}
