/* Injection blending, correction and record I/O. */
#include "../abi.h"

#define c_lam_mv_dif_cp_fl MEM16(0x0712)
#define c_n_max_cp_fl MEM8(0x0BF4)
#define c_n_min_fl MEM8(0x0C12)
#define ee_read_block(a, b, c) invoke(0x3D7B0, a, b, c)
#define ee_u16_seq_check(a, b) invoke(0x3DD3C, a, b)
#define ee_write_block(a, b, c) invoke(0x3D918, a, b, c)
#define eng_run_time_ee MEM16(0x8824)
#define flag_FD34_10 BIT(0xFD34, 10)
#define fn_5194c() call(0x5194C)
#define lam_mv_dif_cp MEM16(0x8C5E)
#define lv_fl BIT(0xFD9A, 10)
#define n_32 MEM8(0x807F)
#define pvs_at_full_load_threshold BIT(0xFD42, 13)
#define stoich_afr MEM8(0x91B8)
#define afr_target MEM8(0x91B9)
#define store_engine_runtime() call(0x3D67E)
#define ti_fl MEM16(0x91A0)

BLOCK(0x3D3E2, fuel_3d3e2)
{
    r12 = 0x17C6;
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
    r12 = (u16)stoich_afr;
    r13 = 0x1000;
    r13 -= ti_fl;
    fn_5194c();
    afr_target = rl4;
}

BLOCK(0x3D650, read_engine_runtime)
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

BLOCK(0x3D67E, write_engine_runtime)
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
    store_engine_runtime();
}
