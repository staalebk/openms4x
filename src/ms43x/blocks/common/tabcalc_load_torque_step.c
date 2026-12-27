/* Fixed entries for tabcalc_load_torque_step. */
#include "../abi.h"

#define sa_pump_relay_cmd BIT(0xFDCE, 12)

BLOCK(0x17622, tabcalc_load_torque_step_17622)
{
    if (!sa_pump_relay_cmd) return resume(0x17666);
}

BLOCK(0x1762E, tabcalc_load_torque_step_1762e)
{
    r14 = 0;
}

BLOCK(0x17F2E, tabcalc_load_torque_step_17f2e)
{
    if (flags.below) return resume_long(0x18868);
}
