/* Scheduler, diagnostics and call sites in the stock program. */
#include "../abi.h"

#define blend() call(0x51850)
#define flag_FD34_0 BIT(0xFD34, 0)
#define flag_FD34_2 BIT(0xFD34, 2)
#define flag_FD80_13 BIT(0xFD80, 13)
#define flag_FDFA_0 BIT(0xFDFA, 0)
#define flag_FDFA_1 BIT(0xFDFA, 1)
#define flex_fuel() call(0x441EC)
#define fn_1f41a() call(0x1F41A)
#define fn_5114a() call(0x5114A)
#define ignition_blend MEM8(0x8484)
#define immo_cutout_flags_update() call(0x2FCE4)
#define map_sched_rr() call(0x433D8)
#define opst_puc BIT(0xFD2C, 12)
#define ram_403C0 MEM8(0x83C0)
#define ram_403C1 MEM8(0x83C1)
#define ram_E402 MEM16(0xE402)
#define reset_ignition_flags() call(0x2D442)
#define sa_pump_relay_cmd BIT(0xFDCE, 12)
#define select_lambda_variant() call(0x16D8A)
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

BLOCK(0x1F41A, dispatch_1f41a)
{
    ram_E402 = ZEROS;
    flag_FD80_13 = 0;
    flag_FD34_0 = 0;
    immo_cutout_flags_update();
    flag_FD34_2 = 1;
    return;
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
