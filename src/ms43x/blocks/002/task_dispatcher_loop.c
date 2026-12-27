/* Fixed entries for task_dispatcher_loop. */
#include "../abi.h"

#define flag_FD34_9 BIT(0xFD34, 9)
#define sched_div_1s MEM16(0xE652)

BLOCK(0x60098, task_dispatcher_loop_60098)
{
    return resume_long(0x60874);
}

BLOCK(0x60132, task_dispatcher_loop_60132)
{
    if (flags.unequal) return resume_long(0x60550);
}

BLOCK(0x60304, task_dispatcher_loop_60304)
{
    return resume_long(0x60504);
}

BLOCK(0x60558, task_dispatcher_loop_60558)
{
    if (flags.unequal) return resume_long(0x606D0);
}

BLOCK(0x6057E, task_dispatcher_loop_6057e)
{
    return resume_long(0x60684);
}

BLOCK(0x606D8, task_dispatcher_loop_606d8)
{
    if (flags.unequal) return resume_long(0x60874);
    r5 = 0x00C8;
    sched_div_1s = r5;
    if (flag_FD34_9) return resume(0x606EC);
    return resume_long(0x60804);
}
