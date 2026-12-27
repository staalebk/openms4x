/* Fixed entries for cp_lam_diff_latch. */
#include "../abi.h"

#define c_t_cp_3 MEM16(0x0854)
#define c_t_ti_ad_1 MEM16(0x090E)
#define flag_FD94_7 BIT(0xFD94, 7)
#define lam_state_2_bank_1 MEM16(0x8C70)
#define lam_state_2_bank_2 MEM16(0x8DDE)
#define ram_E3C8 MEM16(0xE3C8)
#define state_t_sdl_cp MEM8(0x8136)

BLOCK(0x20756, cp_lam_diff_latch_20756)
{
    if (!flag_FD94_7) return resume(0x20782);
}

BLOCK(0x2076A, cp_lam_diff_latch_2076a)
{
    r5 = c_t_ti_ad_1;
    ram_E3C8 = r5;
}

BLOCK(0x2078A, cp_lam_diff_latch_2078a)
{
    if (flags.below) return resume(0x207B8);
    r4 = lam_state_2_bank_1;
    r4 &= 0x00C0;
    if (r4 != 0x00C0) return resume(0x207B8);
    r4 = lam_state_2_bank_2;
}

BLOCK(0x207A6, cp_lam_diff_latch_207a6)
{
    if (flags.unequal) return resume(0x207B8);
    rl4 = 3;
    state_t_sdl_cp = rl4;
    r4 = c_t_cp_3;
}
