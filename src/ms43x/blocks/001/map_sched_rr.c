/* Fixed entries for map_sched_rr. */
#include "../abi.h"

#define flag_FD4A_7 BIT(0xFD4A, 7)
#define fn_4b31a() call(0x4B31A)
#define lv_wup BIT(0xFD9A, 4)
#define opst_start BIT(0xFD2C, 8)
#define opst_stop BIT(0xFD2C, 7)

BLOCK(0x433DE, map_sched_rr_433de)
{
    if (flags.above) return resume_long(0x43CBC);
}

BLOCK(0x43576, map_sched_rr_43576)
{
    return resume_long(0x43CBC);
}

BLOCK(0x43586, map_sched_rr_43586)
{
    return resume_long(0x43CBC);
}

BLOCK(0x43676, map_sched_rr_43676)
{
    return resume_long(0x43CBC);
}

BLOCK(0x4382A, map_sched_rr_4382a)
{
    return resume_long(0x43CBC);
}

BLOCK(0x4382E, map_sched_rr_4382e)
{
    if (lv_wup) goto loc_4383a;
    if (opst_start) goto loc_4383a;
    if (!opst_stop) return resume(0x4385A);
loc_4383a:
    fn_4b31a();
}

BLOCK(0x43A38, map_sched_rr_43a38)
{
    return resume_long(0x43CBC);
}

BLOCK(0x43A4C, map_sched_rr_43a4c)
{
    if (flags.at_most) return resume_long(0x43CBC);
    flag_FD4A_7 = 0;
    return resume_long(0x43CBC);
}
