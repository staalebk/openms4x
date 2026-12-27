/* Timing selection, correction and state transitions. */
#include "../abi.h"

#define blend() call(0x51850)
#define c_iga_ofs_supp_st MEM8(0x0BA3)
#define c_lc_iga_ofs_e85 MEM8(0x1330)
#define c_lc_iga_ofs_ron98 MEM8(0x1331)
#define c_nls_iga_ofs_e85 MEM8(0x1338)
#define c_nls_iga_ofs_ron98 MEM8(0x1339)
#define c_ral_iga_ofs_e85 MEM8(0x133F)
#define c_ral_iga_ofs_ron98 MEM8(0x1340)
#define cfg_trans_auto BIT(0xFD9C, 0)
#define cfg_trans_smg BIT(0xFD20, 8)
#define fault_type MEM8(0x81BD)
#define flag_FD2C_3 BIT(0xFD2C, 3)
#define flag_FD2C_4 BIT(0xFD2C, 4)
#define flag_FD2C_5 BIT(0xFD2C, 5)
#define flag_FD2C_6 BIT(0xFD2C, 6)
#define flag_FD2E_12 BIT(0xFD2E, 12)
#define flag_FD30_2 BIT(0xFD30, 2)
#define flag_FD30_3 BIT(0xFD30, 3)
#define flag_FD32_10 BIT(0xFD32, 10)
#define flag_FD32_11 BIT(0xFD32, 11)
#define flag_FD36_8 BIT(0xFD36, 8)
#define flag_FD50_0 BIT(0xFD50, 0)
#define flag_FD76_13 BIT(0xFD76, 13)
#define flag_FD98_13 BIT(0xFD98, 13)
#define launch_active BIT(0xFDF8, 0)
#define no_lift_shift_active BIT(0xFDF8, 1)
#define rolling_antilag_active BIT(0xFDF8, 2)
#define flt_crank_cam_sync BIT(0xFDB2, 2)
#define iga_cat MEM8(0xE2A9)
#define iga_ch MEM8(0x849C)
#define iga_ch_2 MEM8(0x849D)
#define iga_cs_is MEM16(0x883E)
#define iga_mv_knk MEM8(0x821F)
#define iga_ofs_max_is_lgrd MEM8(0xE2AB)
#define iga_ramp_decay_tmr MEM16(0xE2C4)
#define iga_ramp_lim_active BIT(0xFD1A, 0)
#define iga_tra_knk MEM8(0x8220)
#define iga_trim_blend MEM16(0xE2A8)
#define igab_ivvt MEM8(0x81D3)
#define ign_ramp_hold_flag BIT(0xFD2E, 15)
#define ign_ramp_init_flag BIT(0xFD2C, 2)
#define ign_tq_red_req_a BIT(0xFD32, 12)
#define ign_tq_red_req_b BIT(0xFD32, 13)
#define ignition_blend MEM8(0x8484)
#define lv_ign_coil BIT(0xFD32, 3)
#define lv_tra_iga BIT(0xFD30, 4)
#define maf_high MEM8(0xE33B)
#define opst_part_load BIT(0xFD2C, 10)
#define opst_puc BIT(0xFD2C, 12)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)
#define ram_401CF MEM8(0x81CF)
#define ram_40840 MEM16(0x8840)
#define ram_40848 MEM16(0x8848)
#define ram_410E6 MEM16(0x90E6)
#define ram_E2A8 MEM8(0xE2A8)
#define ram_E2AA MEM8(0xE2AA)
#define ram_E2B7 MEM8(0xE2B7)
#define ram_E2C6 MEM16(0xE2C6)
#define ram_E382 MEM16(0xE382)
#define ram_td MEM16(0xE4B8)
#define report_faults BIT(0xFD78, 6)

BLOCK(0x2BBB6, ignition_2bbb6)
{
    if (!flag_FD50_0) goto loc_2bbc0;
    ram_td = ZEROS;
    return resume(0x2BBDA);
loc_2bbc0:
    if (!lv_ign_coil) return resume(0x2BBCA);
    r12 = 0x4724;
    return resume(0x2BBCE);
}

BLOCK(0x2BEBC, ignition_2bebc)
{
    if (flags.unequal) return resume_long(0x2C278);
}

BLOCK(0x2BEC8, ignition_2bec8)
{
    if (flags.unequal) return resume_long(0x2C278);
    if (!flag_FD50_0) goto loc_2bed4;
    return resume_long(0x2C278);
loc_2bed4:
    if (!opst_stop) goto loc_2bedc;
    return resume_long(0x2C278);
loc_2bedc:
    if (!opst_start) goto loc_2bee4;
    return resume_long(0x2C278);
loc_2bee4:
    if (report_faults) goto loc_2beec;
    return resume_long(0x2C278);
loc_2beec:
    if (!flt_crank_cam_sync) goto loc_2bef4;
    return resume_long(0x2C278);
loc_2bef4:
    if (!flag_FD76_13) goto loc_2befc;
    return resume_long(0x2C278);
loc_2befc:
    rl4 = ram_401CF;
    if (rl4) return resume_long(0x2C272);
}

BLOCK(0x2BFD6, ignition_2bfd6)
{
    if (flags.below) return resume_long(0x2C280);
}

BLOCK(0x2C088, ignition_2c088)
{
    if (flags.above) return resume_long(0x2C1E6);
}

BLOCK(0x2C0BA, ignition_2c0ba)
{
    if (flags.equal) return resume_long(0x2C1E6);
}

BLOCK(0x2C0C2, ignition_2c0c2)
{
    fault_type = ZEROS;
    return resume_long(0x2C1E6);
}

BLOCK(0x2C0EE, ignition_2c0ee)
{
    if (flags.equal) return resume_long(0x2C1E6);
    r4 = 0xFFDF;
    ram_410E6 &= r4;
    return resume_long(0x2C1E6);
}

BLOCK(0x2C0FE, ignition_2c0fe)
{
    fault_type = ZEROS;
    return resume_long(0x2C1E6);
}

BLOCK(0x2C2E8, ignition_2c2e8)
{
    return resume_long(0x2D04C);
}

BLOCK(0x2C2FA, ignition_2c2fa)
{
    return resume_long(0x2C608);
}

BLOCK(0x2C368, ignition_2c368)
{
    return resume_long(0x2C944);
}

BLOCK(0x2C36C, ignition_2c36c)
{
    rl4 = c_iga_ofs_supp_st;
    r4 = (u16)rl4;
    r4 -= 0x0080;
    r6 += r4;
    return resume_long(0x2C944);
}

BLOCK(0x2C3BA, ignition_2c3ba)
{
    r14 = (s8)ignition_blend;
}

BLOCK(0x2C3F8, ignition_2c3f8)
{
    return resume_long(0x2C568);
}

BLOCK(0x2C3FC, ignition_2c3fc)
{
    if (!cfg_trans_smg) goto loc_2c404;
    return resume_long(0x2C508);
loc_2c404:
    if (!cfg_trans_auto) return resume(0x2C40C);
    return resume_long(0x2C508);
}

BLOCK(0x2C480, ignition_2c480)
{
    return resume_long(0x2C584);
}

BLOCK(0x2C596, ignition_2c596)
{
    return resume_long(0x2C944);
}

BLOCK(0x2C604, ignition_2c604)
{
    return resume_long(0x2C944);
}

BLOCK(0x2C608, ignition_2c608)
{
    if (opst_part_load) goto loc_2c620;
    if (ign_ramp_init_flag) goto loc_2c620;
    if (flag_FD2C_4) goto loc_2c618;
    return resume_long(0x2C8F0);
loc_2c618:
    if (!flag_FD30_3) goto loc_2c620;
    return resume_long(0x2C8F0);
loc_2c620:
    if (!flag_FD2C_4) return resume(0x2C628);
    if (!opst_puc) return resume(0x2C69A);
}

BLOCK(0x2C68E, ignition_2c68e)
{
    r14 = (s8)ignition_blend;
    blend();
    igab_ivvt = rl4;
    if (launch_active) return resume(0x2C6C2);
    if (no_lift_shift_active) return resume(0x2C6CC);
    if (rolling_antilag_active) return resume(0x2C6D6);
}

BLOCK(0x2C6C0, ignition_2c6c0)
{
    return resume(0x2C6E6);
}

BLOCK(0x2C6C2, ignition_2c6c2)
{
    r12 = (u16)c_lc_iga_ofs_e85;
    r13 = (u16)c_lc_iga_ofs_ron98;
    goto loc_2c6de;
    r12 = (u16)c_nls_iga_ofs_e85;
    r13 = (u16)c_nls_iga_ofs_ron98;
    goto loc_2c6de;
    r12 = (u16)c_ral_iga_ofs_e85;
    r13 = (u16)c_ral_iga_ofs_ron98;
loc_2c6de:
    r14 = (u16)ignition_blend;
    blend();
}

BLOCK(0x2C718, ignition_2c718)
{
    return resume_long(0x2C944);
}

BLOCK(0x2CBA6, ignition_2cba6)
{
    return resume_long(0x2CDC8);
}

BLOCK(0x2CBAA, ignition_2cbaa)
{
    if (!flag_FD2C_4) goto loc_2cbb6;
    if (flag_FD30_3) goto loc_2cbb6;
    return resume_long(0x2CD7E);
loc_2cbb6:
    if (!ign_ramp_init_flag) return resume(0x2CBBE);
    return resume_long(0x2CD34);
}

BLOCK(0x2CD16, ignition_2cd16)
{
    return resume_long(0x2CE72);
}

BLOCK(0x2CD1A, ignition_2cd1a)
{
    rl4 = ram_E2B7;
    if (rl4 > igab_ivvt) return resume_long(0x2CE72);
    r4 = iga_ramp_decay_tmr;
    if (r4) return resume_long(0x2CE72);
    flag_FD30_2 = 1;
    return resume_long(0x2CE72);
}

BLOCK(0x2CD5A, ignition_2cd5a)
{
    return resume_long(0x2CE72);
}

BLOCK(0x2CD6C, ignition_2cd6c)
{
    return resume_long(0x2CE72);
}

BLOCK(0x2CD70, ignition_2cd70)
{
    r4 = r7;
    iga_cat = rl4;
    ram_E2A8 = ZEROS;
    return resume_long(0x2CE72);
}

BLOCK(0x2CE76, ignition_2ce76)
{
    return resume_long(0x2CF6E);
}

BLOCK(0x2CEE0, ignition_2cee0)
{
    if (flags.below) return resume_long(0x2D032);
    r4 = r9;
    iga_ofs_max_is_lgrd = rl4;
    ram_E2AA = ZEROS;
    flag_FD2E_12 = 0;
    return resume_long(0x2D032);
}

BLOCK(0x2CF34, ignition_2cf34)
{
    if (flags.above) return resume_long(0x2D032);
    r4 = r9;
    iga_ofs_max_is_lgrd = rl4;
    ram_E2AA = ZEROS;
    flag_FD2E_12 = 0;
    return resume_long(0x2D032);
}

BLOCK(0x2D0F0, ignition_2d0f0)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D16C, ignition_2d16c)
{
    if (flags.below) return resume_long(0x2D32C);
    r7 = r6;
    iga_ramp_lim_active = 0;
    return resume_long(0x2D32C);
}

BLOCK(0x2D1A6, ignition_2d1a6)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D1CE, ignition_2d1ce)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D1E4, ignition_2d1e4)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D1FE, ignition_2d1fe)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D23C, ignition_2d23c)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D240, ignition_2d240)
{
    if (!flag_FD98_13) return resume(0x2D24C);
    r7 = r6;
    iga_ramp_lim_active = 0;
    return resume_long(0x2D32C);
}

BLOCK(0x2D442, reset_ignition_flags)
{
    ign_tq_red_req_b = 0;
    ign_tq_red_req_a = 0;
    ign_ramp_hold_flag = 0;
    flag_FD30_2 = 0;
    flag_FD30_3 = 0;
    lv_tra_iga = 0;
    flag_FD2C_3 = 0;
    flag_FD2C_4 = 0;
    flag_FD2C_5 = 0;
    flag_FD32_10 = 0;
    flag_FD2C_6 = 0;
    flag_FD32_11 = 0;
    flag_FD36_8 = 0;
    r4 = 0x8000;
    iga_trim_blend = r4;
    rl4 = 0x80;
    iga_tra_knk = rl4;
    r4 = 0x8000;
    iga_cs_is = r4;
    ram_40840 = r4;
}

BLOCK(0x2D47C, ignition_2d47c)
{
    rl4 = 0x80;
    iga_mv_knk = rl4;
    rl5 = 0x80;
    iga_ch = rl5;
    rl3 = 0x80;
    iga_ch_2 = rl3;
    r4 = 0x8000;
    ram_E382 = r4;
    ram_40848 = r4;
    ram_E2C6 = r4;
}

BLOCK(0x2DD6C, ignition_2dd6c)
{
    return;
}

BLOCK(0x2DD6E, ignition_2dd6e)
{
    return;
}

BLOCK(0x2FF6C, ignition_2ff6c)
{
    compare8(rl4, maf_high);
}
