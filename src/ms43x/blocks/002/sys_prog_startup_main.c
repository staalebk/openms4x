/* Fixed entries for sys_prog_startup_main. */
#include "../abi.h"

#define flag_FD06_6 BIT(0xFD06, 6)
#define fn_53bf8() call(0x53BF8)
#define ram_F8DC MEM16(0xF8DC)
#define sfr_cc28_p74_reset() call(0x5E240)

BLOCK(0x6366A, sys_prog_startup_main_6366a)
{
    r4 = ram_F8DC;
    r4 &= 0x4000;
    if (flags.unequal) return resume(0x63680);
    if (flag_FD06_6) return resume(0x63680);
    update_high(&BUSCON4, 0xFF, 0x06);
    update_low(&BUSCON4, 0xFF, 0x48);
}

BLOCK(0x6373E, sys_prog_startup_main_6373e)
{
    fn_53bf8();
    sfr_cc28_p74_reset();
}
