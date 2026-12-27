/* Adaptation flags and diagnostic gating. */
#include "../abi.h"

#define flag_sa_diag_done BIT(0xFDAA, 12)
#define sa_diag_active BIT(0xFDAA, 11)

BLOCK(0x3E39A, adaptation_3e39a)
{
    if (flags.unequal) return resume_long(0x3E3C8);
    if (flag_sa_diag_done) goto loc_3e3a6;
    return resume_long(0x3E3C8);
loc_3e3a6:
    if (!sa_diag_active) return resume(0x3E3C8);
}

BLOCK(0x3E3C8, adaptation_3e3c8)
{
    r6 = restore();
    return;
}
