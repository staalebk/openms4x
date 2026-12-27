/* Scheduler, diagnostics and call sites in the stock program. */
#include "../abi.h"

#define axis_x_byte(a, b, c) invoke(0x50060, a, b, c)
#define blend() call(0x51850)
#define cam_blend MEM8(0x8486)
#define ds2_adapt_init_and_reset() call(0x407AA)
#define ds2_reply_nak() call(0x1FFB6)
#define flag_FD34_0 BIT(0xFD34, 0)
#define flag_FD34_2 BIT(0xFD34, 2)
#define flag_FD80_13 BIT(0xFD80, 13)
#define flag_FDFA_0 BIT(0xFDFA, 0)
#define flag_FDFA_1 BIT(0xFDFA, 1)
#define flex_fuel() call(0x441EC)
#define fn_1f41a() call(0x1F41A)
#define fn_5114a() call(0x5114A)
#define fsd_stop_max() call(0x5ADA2)
#define ignition_blend MEM8(0x8484)
#define immo_cutout_flags_update() call(0x2FCE4)
#define lv_er_delay_st BIT(0xFD2A, 13)
#define map_sched_rr() call(0x433D8)
#define opst_puc BIT(0xFD2C, 12)
#define ram_40120 MEM8(0x8120)
#define ram_403C0 MEM8(0x83C0)
#define ram_403C1 MEM8(0x83C1)
#define ram_E402 MEM16(0xE402)
#define ram_F910 MEM16(0xF910)
#define ram_FC10 MEM8(0xFC10)
#define reset_ignition_flags() call(0x2D442)
#define rpm_crank_vars_reset() call(0x1279C)
#define sa_diag() call(0x3DEB6)
#define sa_pump_relay_cmd BIT(0xFDCE, 12)
#define select_lambda_variant() call(0x16D8A)
#define select_load_reference() call(0x16B94)
#define tia MEM8(0x8432)
#define torque_control() call(0x3FCCC)

BLOCK(0x1029A, dispatch_1029a)
{
    r14 = (s8)ignition_blend;
    blend();
}

BLOCK(0x10B32, dispatch_10b32)
{
    return resume_long(0x10C48);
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
    reset_ignition_flags();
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

BLOCK(0x4367A, dispatch_4367a)
{
    flex_fuel();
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

BLOCK(0x600D8, dispatch_600d8)
{
    fn_1f41a();
}
