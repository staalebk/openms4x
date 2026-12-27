/* Fixed entries for task_dispatcher_loop. */
#include "../abi.h"

#define flag_FD6E_1 BIT(0xFD6E, 1)

BLOCK(0x6060C, task_dispatcher_loop_6060c)
{
    if (!flag_FD6E_1) return resume(0x6061A);
}

BLOCK(0x60614, task_dispatcher_loop_60614)
{
    return resume(0x60622);
}

BLOCK(0x60616, task_dispatcher_loop_60616)
{
    idle_slots(2);
}
