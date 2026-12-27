/* Fixed entries for ms43x_rev_limiter. */
#include "../abi.h"

#define ac_load_delay_tmr MEM16(0xE3B0)
#define c_conf_n_max MEM8(0x131C)
#define flag_FD2A_12 BIT(0xFD2A, 12)
#define flag_FD50_0 BIT(0xFD50, 0)
#define lv_n_lim_etc_mon BIT(0xFD0A, 12)
#define lv_n_max BIT(0xFD9A, 15)
#define n_32 MEM8(0x807F)
#define n_max_av MEM8(0x83EA)
#define ram_403F1 MEM8(0x83F1)

BLOCK(0x2A3A8, ms43x_rev_limiter)
{
    if (lv_n_lim_etc_mon) goto loc_2a3b2;
    rl4 = c_conf_n_max;
    if (rl4) goto loc_2a3b6;
loc_2a3b2:
    return resume_far(0x3A296);
loc_2a3b6:
    if (lv_n_max) goto loc_2a3ca;
    rl4 = n_32;
    if (rl4 < n_max_av) goto loc_2a3e4;
    lv_n_max = 1;
    flag_FD50_0 = 1;
    goto loc_2a3da;
loc_2a3ca:
    rl4 = n_32;
    if (rl4 >= ram_403F1) goto loc_2a3da;
    lv_n_max = 0;
    flag_FD50_0 = 0;
    goto loc_2a3e4;
loc_2a3da:
    r6 = 0x0064;
    ac_load_delay_tmr = r6;
    flag_FD2A_12 = 1;
loc_2a3e4:
    return;
}
