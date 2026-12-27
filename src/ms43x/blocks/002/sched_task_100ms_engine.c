/* Fixed entries for sched_task_100ms_engine. */
#include "../abi.h"

#define sa_diag_release_ctrl() call(0x3E352)

BLOCK(0x58844, sched_task_100ms_engine_58844)
{
    sa_diag_release_ctrl();
}
