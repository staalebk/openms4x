/* Scheduler, diagnostics and call sites in the stock program. */
#include "../abi.h"

#define ac_load_delay_tmr MEM16(0xE3B0)
#define blend() call(0x51850)
#define build_log_packet() call(0x44686)
#define c_conf_n_max MEM8(0x131C)
#define c_t_cp_3 MEM16(0x0854)
#define c_t_ti_ad_1 MEM16(0x090E)
#define c_tco_min_ch_3 MEM8(0x0CF8)
#define cam_blend MEM8(0x8486)
#define can_i_f8dc_status_check() call(0x45C80)
#define cps_flow_map_lookup() call(0x20944)
#define curve_byte() call(0x50262)
#define ee_load_rec_bfd9c() call(0x55F58)
#define ee_load_rec_v406b2() call(0x1BDBE)
#define flag_FD06_6 BIT(0xFD06, 6)
#define flag_FD1A_12 BIT(0xFD1A, 12)
#define flag_FD2A_12 BIT(0xFD2A, 12)
#define flag_FD34_9 BIT(0xFD34, 9)
#define flag_FD4A_7 BIT(0xFD4A, 7)
#define flag_FD4C_13 BIT(0xFD4C, 13)
#define flag_FD50_0 BIT(0xFD50, 0)
#define flag_FD94_15 BIT(0xFD94, 15)
#define flag_FD94_7 BIT(0xFD94, 7)
#define flag_at_in_gear BIT(0xFD9C, 8)
#define flag_iga_overrun_act BIT(0xFD9E, 4)
#define fmem_immo_codeword_program() call(0x54146)
#define fn_4b544() call(0x4B544)
#define fn_4b792() call(0x4B792)
#define fn_4b80c() call(0x4B80C)
#define fn_5022a() call(0x5022A)
#define fn_51a64() call(0x51A64)
#define fn_53bf8() call(0x53BF8)
#define fuel_wallfilm_start_init() call(0x45434)
#define iga_lgrd_ramp_dir BIT(0xFD52, 15)
#define iga_lgrd_ramp_done BIT(0xFD54, 0)
#define injection_blend MEM8(0x8483)
#define lv_n_lim_etc_mon BIT(0xFD0A, 12)
#define lv_n_max BIT(0xFD9A, 15)
#define lv_wup BIT(0xFD9A, 4)
#define n_32 MEM8(0x807F)
#define n_max_av MEM8(0x83EA)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)
#define pvs_above_ivvt_full_load_threshold BIT(0xFD38, 14)
#define ram_403F1 MEM8(0x83F1)
#define ram_4071E MEM16(0x871E)
#define lam_state_2_bank_1 MEM16(0x8C70)
#define lam_state_2_bank_2 MEM16(0x8DDE)
#define ram_E3C8 MEM16(0xE3C8)
#define sched_div_1s MEM16(0xE652)
#define ram_F8DC MEM16(0xF8DC)
#define report_faults BIT(0xFD78, 6)
#define sa_diag_release_ctrl() call(0x3E352)
#define select_threshold() call(0x2A3A8)
#define sfr_cc28_p74_reset() call(0x5E240)
#define state_t_sdl_cp MEM8(0x8136)
#define sys_powerup_state_init() call(0x30030)
#define t_iga_ch MEM16(0xE3CE)
#define tco MEM8(0x8433)
#define update_boost() call(0x4430C)
#define update_warmup() call(0x3E162)

BLOCK(0x1DB6A, dispatch_1db6a)
{
    ee_load_rec_bfd9c();
    ee_load_rec_v406b2();
    return;
}

BLOCK(0x1DCC8, dispatch_1dcc8)
{
    return;
}

BLOCK(0x20226, dispatch_20226)
{
    if (report_faults) return resume(0x20254);
}

BLOCK(0x20254, dispatch_20254)
{
    flag_FD94_15 = 0;
    cps_flow_map_lookup();
    ram_4071E = r4;
    r12 = 0x169C;
}

BLOCK(0x20756, dispatch_20756)
{
    if (!flag_FD94_7) return resume(0x20782);
}

BLOCK(0x2076A, dispatch_2076a)
{
    r5 = c_t_ti_ad_1;
    ram_E3C8 = r5;
}

BLOCK(0x2078A, dispatch_2078a)
{
    if (flags.below) return resume(0x207B8);
    r4 = lam_state_2_bank_1;
    r4 &= 0x00C0;
    if (r4 != 0x00C0) return resume(0x207B8);
    r4 = lam_state_2_bank_2;
}

BLOCK(0x207A6, dispatch_207a6)
{
    if (flags.unequal) return resume(0x207B8);
    rl4 = 3;
    state_t_sdl_cp = rl4;
    r4 = c_t_cp_3;
}

BLOCK(0x26A10, dispatch_26a10)
{
    build_log_packet();
}

BLOCK(0x29DEA, dispatch_29dea)
{
    update_warmup();
}

BLOCK(0x2A244, dispatch_2a244)
{
    fn_4b792();
}

BLOCK(0x2A3A8, select_threshold)
{
    if (lv_n_lim_etc_mon) goto loc_2a3b2;
    rl4 = c_conf_n_max;
    if (rl4) goto loc_2a3b6;
loc_2a3b2:
    return resume_far(0x3A296);
loc_2a3b6:
    if (lv_n_max) goto loc_2a3ca;
    rl4 = n_32;
    if (rl4 < n_max_av) goto loc_2a3e4;
    lv_n_max = 1;
    flag_FD50_0 = 1;
    goto loc_2a3da;
loc_2a3ca:
    rl4 = n_32;
    if (rl4 >= ram_403F1) goto loc_2a3da;
    lv_n_max = 0;
    flag_FD50_0 = 0;
    goto loc_2a3e4;
loc_2a3da:
    r6 = 0x0064;
    ac_load_delay_tmr = r6;
    flag_FD2A_12 = 1;
loc_2a3e4:
    return;
}

BLOCK(0x2AA5A, dispatch_2aa5a)
{
    fuel_wallfilm_start_init();
}

BLOCK(0x2AB46, dispatch_2ab46)
{
    fuel_wallfilm_start_init();
}

BLOCK(0x2AE12, dispatch_2ae12)
{
    fn_4b80c();
}

BLOCK(0x30022, dispatch_30022)
{
    if (!flag_FD1A_12) goto loc_3002a;
    sys_powerup_state_init();
loc_3002a:
    return;
}

BLOCK(0x302E8, dispatch_302e8)
{
    fn_4b544();
}

BLOCK(0x30438, dispatch_30438)
{
    if (!flag_FD1A_12) return resume(0x304BC);
}

BLOCK(0x32ECC, dispatch_32ecc)
{
    update_warmup();
}

BLOCK(0x33ACC, dispatch_33acc)
{
    if (!pvs_above_ivvt_full_load_threshold) return resume(0x33BC2);
}

BLOCK(0x33BF0, dispatch_33bf0)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x33C1C, dispatch_33c1c)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x3487C, dispatch_3487c)
{
    update_warmup();
}

BLOCK(0x3D702, dispatch_3d702)
{
    return resume(0x3D7A4);
}

BLOCK(0x3F218, dispatch_3f218)
{
    return;
}

BLOCK(0x3F39E, dispatch_3f39e)
{
    update_boost();
    can_i_f8dc_status_check();
}

BLOCK(0x433DE, dispatch_433de)
{
    if (flags.above) return resume_long(0x43CEC);
}

BLOCK(0x43576, dispatch_43576)
{
    return resume_long(0x43CEC);
}

BLOCK(0x43586, dispatch_43586)
{
    return resume_long(0x43CEC);
}

BLOCK(0x43676, dispatch_43676)
{
    return resume_long(0x43CEC);
}

BLOCK(0x4382A, dispatch_4382a)
{
    return resume_long(0x43CEC);
}

BLOCK(0x4382E, dispatch_4382e)
{
    if (lv_wup) goto loc_4383a;
    if (opst_start) goto loc_4383a;
    if (!opst_stop) return resume(0x4385A);
loc_4383a:
    fn_4b792();
}

BLOCK(0x43988, dispatch_43988)
{
    r4 = (u16)rl4;
    save(r4);
    r12 = 0x2200;
    r13 = 0x001E;
    curve_byte();
    r12 = (u16)rl4;
    r14 = (s8)injection_blend;
    r13 = restore();
    blend();
}

BLOCK(0x439E4, dispatch_439e4)
{
    save(r4);
    r12 = 0x2208;
    r13 = 0x001E;
    fn_5022a();
    r12 = r4;
    r14 = (s8)injection_blend;
    r13 = restore();
    fn_51a64();
}

BLOCK(0x43A0E, dispatch_43a0e)
{
    save(r4);
    r12 = 0x2210;
    r13 = 0x001E;
    fn_5022a();
    r12 = r4;
    r14 = (s8)injection_blend;
    r13 = restore();
    fn_51a64();
}

BLOCK(0x43A68, dispatch_43a68)
{
    return resume_long(0x43CEC);
}

BLOCK(0x43A7C, dispatch_43a7c)
{
    if (flags.at_most) return resume_long(0x43CEC);
    flag_FD4A_7 = 0;
    return resume_long(0x43CEC);
}

BLOCK(0x45434, dispatch_45434)
{
    flag_FD4C_13 = 1;
    return;
}

BLOCK(0x582E4, dispatch_582e4)
{
    return resume_long(0x58434);
}

BLOCK(0x582EC, dispatch_582ec)
{
    return resume_long(0x58434);
}

BLOCK(0x582F4, dispatch_582f4)
{
    return resume_long(0x58434);
}

BLOCK(0x582FC, dispatch_582fc)
{
    return resume_long(0x58434);
}

BLOCK(0x5837A, dispatch_5837a)
{
    if (flags.unequal) return resume(0x58420);
}

BLOCK(0x583C0, dispatch_583c0)
{
    fmem_immo_codeword_program();
}

BLOCK(0x58844, dispatch_58844)
{
    sa_diag_release_ctrl();
}

BLOCK(0x5D7A6, dispatch_5d7a6)
{
    r4 = t_iga_ch;
    if (!r4) return resume(0x5D7F0);
}

BLOCK(0x5D8DC, dispatch_5d8dc)
{
    if (flags.above) return resume(0x5D95C);
}

BLOCK(0x5DDAA, dispatch_5ddaa)
{
    rl6 = c_tco_min_ch_3;
    if (rl6 >= tco) return resume(0x5DDD4);
    if (flag_at_in_gear) return resume(0x5DDD4);
    if (!flag_iga_overrun_act) return resume(0x5DDCA);
    return resume_long(0x5DF10);
}

BLOCK(0x5DE9A, dispatch_5de9a)
{
    rl6 = c_tco_min_ch_3;
    if (rl6 >= tco) return resume(0x5DEBA);
    if (flag_iga_overrun_act) return resume(0x5DF10);
    iga_lgrd_ramp_dir = 1;
    iga_lgrd_ramp_done = 0;
    flag_iga_overrun_act = 1;
    return resume(0x5DF10);
}

BLOCK(0x60098, dispatch_60098)
{
    return resume_long(0x60874);
}

BLOCK(0x60132, dispatch_60132)
{
    if (flags.unequal) return resume_long(0x60550);
}

BLOCK(0x60304, dispatch_60304)
{
    return resume_long(0x60504);
}

BLOCK(0x60558, dispatch_60558)
{
    if (flags.unequal) return resume_long(0x606D0);
}

BLOCK(0x6057E, dispatch_6057e)
{
    return resume_long(0x60684);
}

BLOCK(0x606D8, dispatch_606d8)
{
    if (flags.unequal) return resume_long(0x60874);
    r5 = 0x00C8;
    sched_div_1s = r5;
    if (flag_FD34_9) return resume(0x606EC);
    return resume_long(0x60804);
}

BLOCK(0x6366A, dispatch_6366a)
{
    r4 = ram_F8DC;
    r4 &= 0x4000;
    if (flags.unequal) return resume(0x63680);
    if (flag_FD06_6) return resume(0x63680);
    update_high(&BUSCON4, 0xFF, 0x06);
    update_low(&BUSCON4, 0xFF, 0x48);
}

BLOCK(0x6373E, dispatch_6373e)
{
    fn_53bf8();
    sfr_cc28_p74_reset();
}

BLOCK(0x638EE, dispatch_638ee)
{
    r9 = restore();
    return;
}
