/* Adaptation flags and diagnostic gating. */
#include "../abi.h"

#define sa_diag_active BIT(0xFDAA, 11)

BLOCK(0x3E43E, adaptation_3e43e)
{
    if (!sa_diag_active) return resume(0x3E460);
}
