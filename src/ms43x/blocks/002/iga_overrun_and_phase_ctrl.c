/* Fixed entries for iga_overrun_and_phase_ctrl. */
#include "../abi.h"

#define c_tco_min_ch_3 MEM8(0x0CF8)
#define flag_at_in_gear BIT(0xFD9C, 8)
#define flag_iga_overrun_act BIT(0xFD9E, 4)
#define iga_lgrd_ramp_dir BIT(0xFD52, 15)
#define iga_lgrd_ramp_done BIT(0xFD54, 0)
#define tco MEM8(0x8433)

BLOCK(0x5DDAA, iga_overrun_and_phase_ctrl_5ddaa)
{
    rl6 = c_tco_min_ch_3;
    if (rl6 >= tco) return resume(0x5DDD4);
    if (flag_at_in_gear) return resume(0x5DDD4);
    if (!flag_iga_overrun_act) return resume(0x5DDCA);
    return resume_long(0x5DF10);
}

BLOCK(0x5DE9A, iga_overrun_and_phase_ctrl_5de9a)
{
    rl6 = c_tco_min_ch_3;
    if (rl6 >= tco) return resume(0x5DEBA);
    if (flag_iga_overrun_act) return resume(0x5DF10);
    iga_lgrd_ramp_dir = 1;
    iga_lgrd_ramp_done = 0;
    flag_iga_overrun_act = 1;
    return resume(0x5DF10);
}
