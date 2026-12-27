/* Fixed entries for ign_angle_main_calc. */
#include "../abi.h"

#define flag_FDFA_0 BIT(0xFDFA, 0)
#define flag_FDFA_1 BIT(0xFDFA, 1)
#define fn_5114a() call(0x5114A)
#define ram_403C0 MEM8(0x83C0)
#define ram_403C1 MEM8(0x83C1)

BLOCK(0x360EA, ign_angle_main_calc_360ea)
{
    if (flags.at_most) goto loc_360f6;
    flag_FDFA_1 = 1;
    r12 = r7;
    r13 = (u16)ram_403C1;
    goto loc_360fe;
loc_360f6:
    flag_FDFA_0 = 1;
    r12 = r7;
    r13 = (u16)ram_403C0;
loc_360fe:
    fn_5114a();
    r7 = r4;
    return resume(0x36152);
}

BLOCK(0x36106, ign_angle_main_calc_36106)
{
    idle_slots(1);
}
