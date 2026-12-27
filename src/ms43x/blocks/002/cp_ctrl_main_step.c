/* Fixed entries for cp_ctrl_main_step. */
#include "../abi.h"
#include "../cal.h"
#include "../../002/cal.h"

#define cps_flow_map_lookup() call(0x20944)
#define flag_FD94_15 BIT(0xFD94, 15)
#define ram_4071E MEM16(0x871E)
#define report_faults BIT(0xFD78, 6)

BLOCK(0x20226, cp_ctrl_main_step_20226)
{
    if (report_faults) return resume(0x20254);
}

BLOCK(0x20254, cp_ctrl_main_step_20254)
{
    flag_FD94_15 = 0;
    cps_flow_map_lookup();
    ram_4071E = r4;
    r12 = CAL_OFFSET(ip_cppwm_min__n__maf);
}
