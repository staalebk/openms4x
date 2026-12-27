/* Scheduler, diagnostics and call sites in the stock program. */
#include "../abi.h"

#define ac_load_delay_tmr MEM16(0xE3B0)
#define blend() call(0x51850)
#define build_log_packet() call(0x4467E)
#define c_conf_n_max MEM8(0x131E)
#define c_lc_n_max MEM8(0x132F)
#define cam_blend MEM8(0x8486)
#define cfg_cat_2bank_4o2 BIT(0xFD1A, 9)
#define cfg_trans_auto BIT(0xFD9C, 0)
#define check_airflow() call(0x3BB62)
#define ds2_adapt_init_and_reset() call(0x407AA)
#define ds2_reply_nak() call(0x1FFB6)
#define flag_FD2A_12 BIT(0xFD2A, 12)
#define flag_FD34_0 BIT(0xFD34, 0)
#define flag_FD34_2 BIT(0xFD34, 2)
#define flag_FD4A_7 BIT(0xFD4A, 7)
#define flag_FD50_0 BIT(0xFD50, 0)
#define flag_FD6E_1 BIT(0xFD6E, 1)
#define flag_FD80_13 BIT(0xFD80, 13)
#define launch_active BIT(0xFDF8, 0)
#define no_lift_shift_active BIT(0xFDF8, 1)
#define rolling_antilag_active BIT(0xFDF8, 2)
#define flag_FDFA_0 BIT(0xFDFA, 0)
#define flag_FDFA_1 BIT(0xFDFA, 1)
#define flex_fuel() call(0x441EC)
#define fn_1f41a() call(0x1F41A)
#define fn_2a1ea() call(0x2A1EA)
#define fn_2a3a8() call(0x2A3A8)
#define fn_2d442() call(0x2D442)
#define fn_3d650() call(0x3D650)
#define fn_4b31a() call(0x4B31A)
#define fn_4b394() call(0x4B394)
#define fn_4b4b8() call(0x4B4B8)
#define axis_x_byte(a, b, c) invoke(0x50060, a, b, c)
#define fn_5114a() call(0x5114A)
#define fn_53bf8() call(0x53BF8)
#define fn_5f8a0() call(0x5F8A0)
#define fsd_stop_max() call(0x5ADA2)
#define ignition_blend MEM8(0x8484)
#define immo_cutout_flags_update() call(0x2FCE4)
#define lv_er_delay_st BIT(0xFD2A, 13)
#define lv_ign_coil BIT(0xFD32, 3)
#define lv_n_lim_etc_mon BIT(0xFD0A, 12)
#define lv_n_max BIT(0xFD9A, 15)
#define lv_wup BIT(0xFD9A, 4)
#define map_sched_rr() call(0x433D8)
#define n_32 MEM8(0x807F)
#define n_max MEM8(0x83ED)
#define n_max_av MEM8(0x83EA)
#define n_max_max MEM8(0x83EE)
#define opst_puc BIT(0xFD2C, 12)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)
#define pressure_sample MEM16(0xE312)
#define ram_400BE MEM8(0x80BE)
#define ram_40120 MEM8(0x8120)
#define ram_403C0 MEM8(0x83C0)
#define ram_403C1 MEM8(0x83C1)
#define ram_403F1 MEM8(0x83F1)
#define ram_E402 MEM16(0xE402)
#define ram_F910 MEM16(0xF910)
#define ram_FC10 MEM8(0xFC10)
#define ram_td MEM16(0xE4B8)
#define rpm_crank_vars_reset() call(0x1279C)
#define sa_diag() call(0x3DEB6)
#define sa_pump_relay_cmd BIT(0xFDCE, 12)
#define sample_average() call(0x16B3A)
#define select_lambda_variant() call(0x16D8A)
#define select_load_reference() call(0x16B94)
#define tia MEM8(0x8432)
#define torque_control() call(0x3FCCC)
#define update_boost() call(0x4430C)
#define update_mil() call(0x4B476)

BLOCK(0x1029A, dispatch_1029a)
{
    r14 = (s8)ignition_blend;
    blend();
}

BLOCK(0x10B32, dispatch_10b32)
{
    return resume_long(0x10C48);
}

BLOCK(0x127D2, dispatch_127d2)
{
    pressure_sample = ZEROS;
    return;
}

BLOCK(0x17622, dispatch_17622)
{
    if (!sa_pump_relay_cmd) return resume(0x17666);
}

BLOCK(0x1762E, dispatch_1762e)
{
    r14 = 0;
}

BLOCK(0x17F2E, dispatch_17f2e)
{
    if (flags.below) return resume_long(0x18868);
}

BLOCK(0x1DB3E, dispatch_1db3e)
{
    select_lambda_variant();
}

BLOCK(0x1F0B8, dispatch_1f0b8)
{
    return resume_long(0x1F3C6);
}

BLOCK(0x1F0C0, dispatch_1f0c0)
{
    return resume_long(0x1F3C6);
}

BLOCK(0x1F0C8, dispatch_1f0c8)
{
    if (flags.unequal) return resume_long(0x1F3C2);
}

BLOCK(0x1F13A, dispatch_1f13a)
{
    axis_x_byte(0x2673, 0x001D, (u16)tia);
    r12 = 0x3EF4;
    r13 = 0x001E;
}

BLOCK(0x1F3B0, dispatch_1f3b0)
{
    if (flags.at_most) return resume(0x1F412);
    rl4 = ram_FC10;
    if (rl4 > 2) return resume(0x1F412);
    rl5 = 2;
    ram_FC10 = rl5;
    return resume(0x1F412);
}

BLOCK(0x1F3C2, dispatch_1f3c2)
{
    ram_40120 += ONES;
}

BLOCK(0x1F41A, dispatch_1f41a)
{
    ram_E402 = ZEROS;
    flag_FD80_13 = 0;
    flag_FD34_0 = 0;
    immo_cutout_flags_update();
    flag_FD34_2 = 1;
    return;
}

BLOCK(0x1FB7C, dispatch_1fb7c)
{
    if (rl4 == 0x0B) return resume(0x1FC36);
    if (rl4 == 6) return resume(0x1FC24);
    if (rl4 == 5) return resume(0x1FC18);
    if (rl4 == 4) return resume(0x1FC1E);
    if (rl4 == 0x14) return resume(0x1FC1E);
    if (rl4 == 0x24) return resume(0x1FC1E);
    if (rl4 == 7) return resume(0x1FC2A);
    if (rl4 == 0x0A) return resume(0x1FC30);
}

BLOCK(0x1FC84, dispatch_1fc84)
{
    ds2_reply_nak();
}

BLOCK(0x1FC8A, dispatch_1fc8a)
{
    ds2_reply_nak();
}

BLOCK(0x25B84, dispatch_25b84)
{
    r4 = 1;
    ram_F910 = r4;
}

BLOCK(0x25C2E, dispatch_25c2e)
{
    if (rl4 == 0xB0) return resume_long(0x26A10);
}

BLOCK(0x25CC0, dispatch_25cc0)
{
    if (flags.equal) return resume_long(0x26A28);
}

BLOCK(0x265C8, dispatch_265c8)
{
    idle_slots(4);
}

BLOCK(0x26A10, dispatch_26a10)
{
    build_log_packet();
}

BLOCK(0x26A16, dispatch_26a16)
{
    idle_slots(3);
}

BLOCK(0x27F16, dispatch_27f16)
{
    if (flags.equal) return resume_long(0x280A2);
}

BLOCK(0x2862E, dispatch_2862e)
{
    if (flags.equal) return resume_long(0x28944);
}

BLOCK(0x2864E, dispatch_2864e)
{
    if (flags.equal) return resume_long(0x28CA8);
}

BLOCK(0x286BE, dispatch_286be)
{
    if (flags.equal) return resume_long(0x29012);
}

BLOCK(0x29BA8, dispatch_29ba8)
{
    rpm_crank_vars_reset();
}

BLOCK(0x2A244, dispatch_2a244)
{
    fn_4b31a();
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

BLOCK(0x2AE12, dispatch_2ae12)
{
    fn_4b394();
}

BLOCK(0x2AF8A, dispatch_2af8a)
{
    if (flags.unequal) return resume(0x2AF9C);
}

BLOCK(0x2AF8E, dispatch_2af8e)
{
    goto loc_2af9e;
    idle_slots(6);
    lv_er_delay_st = 1;
loc_2af9e:
    sa_diag();
    fsd_stop_max();
    ds2_adapt_init_and_reset();
    select_load_reference();
}

BLOCK(0x30086, dispatch_30086)
{
    flex_fuel();
    map_sched_rr();
}

BLOCK(0x30224, dispatch_30224)
{
    fn_2d442();
}

BLOCK(0x30444, dispatch_30444)
{
    fn_3d650();
}

BLOCK(0x339EA, dispatch_339ea)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x33A16, dispatch_33a16)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x33AEE, dispatch_33aee)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x33B1A, dispatch_33b1a)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x33B5E, dispatch_33b5e)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x33B8A, dispatch_33b8a)
{
    r14 = (s8)cam_blend;
}

BLOCK(0x33BB8, dispatch_33bb8)
{
    r14 = (s8)cam_blend;
    r13 = restore();
    blend();
}

BLOCK(0x33C00, dispatch_33c00)
{
    r14 = (s8)cam_blend;
    r13 = restore();
    blend();
}

BLOCK(0x360EA, dispatch_360ea)
{
    if (flags.at_most) goto loc_360f6;
    flag_FDFA_1 = 1;
    r12 = r7;
    r13 = (u16)ram_403C1;
    goto loc_360fe;
loc_360f6:
    flag_FDFA_0 = 1;
    r12 = r7;
    r13 = (u16)ram_403C0;
loc_360fe:
    fn_5114a();
    r7 = r4;
    return resume(0x36152);
}

BLOCK(0x36106, dispatch_36106)
{
    idle_slots(1);
}

BLOCK(0x3DEBE, dispatch_3debe)
{
    return resume_long(0x3E156);
}

BLOCK(0x3DED2, dispatch_3ded2)
{
    return resume_long(0x3E09E);
}

BLOCK(0x3DF5A, dispatch_3df5a)
{
    if (flags.equal) return resume_long(0x3E090);
}

BLOCK(0x3F31A, dispatch_3f31a)
{
    fn_2a3a8();
}

BLOCK(0x3F39E, dispatch_3f39e)
{
    update_boost();
}

BLOCK(0x3F41C, dispatch_3f41c)
{
    return;
}

BLOCK(0x40C24, dispatch_40c24)
{
    return resume_long(0x40D08);
}

BLOCK(0x40DB2, dispatch_40db2)
{
    if (!cfg_cat_2bank_4o2) return resume(0x40E60);
}

BLOCK(0x40E84, dispatch_40e84)
{
    return resume_long(0x40F4A);
}

BLOCK(0x433DE, dispatch_433de)
{
    if (flags.above) return resume_long(0x43CBC);
}

BLOCK(0x43576, dispatch_43576)
{
    return resume_long(0x43CBC);
}

BLOCK(0x43586, dispatch_43586)
{
    return resume_long(0x43CBC);
}

BLOCK(0x43676, dispatch_43676)
{
    return resume_long(0x43CBC);
}

BLOCK(0x4367A, dispatch_4367a)
{
    flex_fuel();
}

BLOCK(0x4382A, dispatch_4382a)
{
    return resume_long(0x43CBC);
}

BLOCK(0x4382E, dispatch_4382e)
{
    if (lv_wup) goto loc_4383a;
    if (opst_start) goto loc_4383a;
    if (!opst_stop) return resume(0x4385A);
loc_4383a:
    fn_4b31a();
}

BLOCK(0x43A38, dispatch_43a38)
{
    return resume_long(0x43CBC);
}

BLOCK(0x43A4C, dispatch_43a4c)
{
    if (flags.at_most) return resume_long(0x43CBC);
    flag_FD4A_7 = 0;
    return resume_long(0x43CBC);
}

BLOCK(0x49712, dispatch_49712)
{
    fn_2a1ea();
}

BLOCK(0x55830, dispatch_55830)
{
    update_mil();
}

BLOCK(0x55924, dispatch_55924)
{
    fn_4b4b8();
}

BLOCK(0x580B4, dispatch_580b4)
{
    sample_average();
    return;
}

BLOCK(0x582E4, dispatch_582e4)
{
    return resume_long(0x58438);
}

BLOCK(0x582EC, dispatch_582ec)
{
    return resume_long(0x58438);
}

BLOCK(0x582F4, dispatch_582f4)
{
    return resume_long(0x58438);
}

BLOCK(0x582FC, dispatch_582fc)
{
    return resume_long(0x58438);
}

BLOCK(0x5837A, dispatch_5837a)
{
    if (flags.unequal) return resume(0x58424);
}

BLOCK(0x58528, dispatch_58528)
{
    if (!flag_FD50_0) goto loc_58532;
    ram_td = ZEROS;
    return resume(0x5855A);
loc_58532:
    if (!lv_ign_coil) return resume(0x5853C);
    r12 = 0x0924;
    return resume(0x58540);
}

BLOCK(0x586F6, dispatch_586f6)
{
    check_airflow();
}

BLOCK(0x58754, dispatch_58754)
{
    torque_control();
}

BLOCK(0x588EE, dispatch_588ee)
{
    if (opst_puc) return resume(0x58918);
}

BLOCK(0x58908, dispatch_58908)
{
    if (flags.at_most) return resume(0x58938);
}

BLOCK(0x58C14, dispatch_58c14)
{
    if (!cfg_trans_auto) return resume(0x58C64);
}

BLOCK(0x58C2C, dispatch_58c2c)
{
    return resume(0x58CB4);
}

BLOCK(0x58C2E, dispatch_58c2e)
{
    if (rolling_antilag_active) return resume(0x58CA8);
}

BLOCK(0x58C62, dispatch_58c62)
{
    return resume(0x58CB4);
}

BLOCK(0x58C64, dispatch_58c64)
{
    if (launch_active) return resume(0x58CA2);
    if (no_lift_shift_active) return resume(0x58CA8);
    if (rolling_antilag_active) return resume(0x58CA8);
}

BLOCK(0x58CA0, dispatch_58ca0)
{
    return resume(0x58CB4);
}

BLOCK(0x58CA2, dispatch_58ca2)
{
    rl4 = c_lc_n_max;
    goto loc_58cac;
    rl4 = ram_400BE;
loc_58cac:
    n_max_max = rl4;
    n_max = rl4;
}

BLOCK(0x600D8, dispatch_600d8)
{
    fn_1f41a();
}

BLOCK(0x6060C, dispatch_6060c)
{
    if (!flag_FD6E_1) return resume(0x6061A);
}

BLOCK(0x60614, dispatch_60614)
{
    return resume(0x60622);
}

BLOCK(0x60616, dispatch_60616)
{
    idle_slots(2);
}

BLOCK(0x63746, dispatch_63746)
{
    fn_53bf8();
}

BLOCK(0x638CE, dispatch_638ce)
{
    fn_5f8a0();
}

BLOCK(0x638F4, dispatch_638f4)
{
    r9 = restore();
    return;
}
