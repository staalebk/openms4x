/* Fixed entries for task_dispatcher_loop. */
#include "../abi.h"

#define fn_1f41a() call(0x1F41A)

BLOCK(0x600D8, task_dispatcher_loop_600d8)
{
    fn_1f41a();
}
