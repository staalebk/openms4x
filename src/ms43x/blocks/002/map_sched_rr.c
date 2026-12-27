/* Fixed entries for map_sched_rr. */
#include "../abi.h"

#define blend() call(0x51850)
#define curve_byte() call(0x50262)
#define flag_FD4A_7 BIT(0xFD4A, 7)
#define fn_4b792() call(0x4B792)
#define fn_5022a() call(0x5022A)
#define fn_51a64() call(0x51A64)
#define injection_blend MEM8(0x8483)
#define lv_wup BIT(0xFD9A, 4)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)

BLOCK(0x433DE, map_sched_rr_433de)
{
    if (flags.above) return resume_long(0x43CEC);
}

BLOCK(0x43576, map_sched_rr_43576)
{
    return resume_long(0x43CEC);
}

BLOCK(0x43586, map_sched_rr_43586)
{
    return resume_long(0x43CEC);
}

BLOCK(0x43676, map_sched_rr_43676)
{
    return resume_long(0x43CEC);
}

BLOCK(0x4382A, map_sched_rr_4382a)
{
    return resume_long(0x43CEC);
}

BLOCK(0x4382E, map_sched_rr_4382e)
{
    if (lv_wup) goto loc_4383a;
    if (opst_start) goto loc_4383a;
    if (!opst_stop) return resume(0x4385A);
loc_4383a:
    fn_4b792();
}

BLOCK(0x43988, map_sched_rr_43988)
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

BLOCK(0x439E4, map_sched_rr_439e4)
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

BLOCK(0x43A0E, map_sched_rr_43a0e)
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

BLOCK(0x43A68, map_sched_rr_43a68)
{
    return resume_long(0x43CEC);
}

BLOCK(0x43A7C, map_sched_rr_43a7c)
{
    if (flags.at_most) return resume_long(0x43CEC);
    flag_FD4A_7 = 0;
    return resume_long(0x43CEC);
}
