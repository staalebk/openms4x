/* Scheduler, diagnostics and call sites in the stock program. */
#include "../abi.h"

#define ac_load_delay_tmr MEM16(0xE3B0)
#define blend() call(0x51850)
#define build_log_packet() call(0x4467E)
#define c_conf_n_max MEM8(0x131E)
#define cam_blend MEM8(0x8486)
#define flag_FD2A_12 BIT(0xFD2A, 12)
#define flag_FD4A_7 BIT(0xFD4A, 7)
#define flag_FD50_0 BIT(0xFD50, 0)
#define flag_FD6E_1 BIT(0xFD6E, 1)
#define fn_4b31a() call(0x4B31A)
#define fn_4b394() call(0x4B394)
#define fn_53bf8() call(0x53BF8)
#define lv_n_lim_etc_mon BIT(0xFD0A, 12)
#define lv_n_max BIT(0xFD9A, 15)
#define lv_wup BIT(0xFD9A, 4)
#define n_32 MEM8(0x807F)
#define n_max_av MEM8(0x83EA)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)
#define ram_403F1 MEM8(0x83F1)
#define select_threshold() call(0x2A3A8)
#define update_boost() call(0x4430C)

BLOCK(0x26A10, dispatch_26a10)
{
    build_log_packet();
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

BLOCK(0x3F39E, dispatch_3f39e)
{
    update_boost();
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

BLOCK(0x638F4, dispatch_638f4)
{
    r9 = restore();
    return;
}
