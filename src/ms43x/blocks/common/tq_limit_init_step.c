/* Fixed entries for tq_limit_init_step. */
#include "../abi.h"

#define blend() call(0x51850)
#define ignition_blend MEM8(0x8484)

BLOCK(0x1029A, tq_limit_init_step_1029a)
{
    r14 = (s8)ignition_blend;
    blend();
}

BLOCK(0x10B32, tq_limit_init_step_10b32)
{
    return resume_long(0x10C48);
}
