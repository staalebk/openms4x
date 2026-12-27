/* Fixed entries for sched_task_100ms_engine. */
#include "../abi.h"

#define opst_puc BIT(0xFD2C, 12)
#define torque_control() call(0x3FCCC)

BLOCK(0x58754, sched_task_100ms_engine_58754)
{
    torque_control();
}

BLOCK(0x588EE, sched_task_100ms_engine_588ee)
{
    if (opst_puc) return resume(0x58918);
}

BLOCK(0x58908, sched_task_100ms_engine_58908)
{
    if (flags.at_most) return resume(0x58938);
}
