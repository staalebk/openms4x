/* Adaptation flags and diagnostic gating. */
#include "../abi.h"

#define c_conf_sav_diag MEM8(0x0B26)
#define c_sum_p_sa_diag MEM8(0x0C67)
#define flag_FDAA_14 BIT(0xFDAA, 14)
#define flag_sa_diag_done BIT(0xFDAA, 12)
#define flt_sa_pump_stage BIT(0xFDBC, 13)
#define flt_sa_valve_stage BIT(0xFDBC, 12)
#define lv_sav_diag_cnl BIT(0xFDAA, 15)
#define ram_E35E MEM16(0xE35E)
#define report_faults BIT(0xFD78, 6)
#define sa_diag_active BIT(0xFDAA, 11)
#define sa_diag_ee_ready BIT(0xFD1C, 7)
#define sa_diag_state MEM8(0x8177)
#define sum_p_diag_sav MEM8(0x8422)

BLOCK(0x3E0D4, adaptation_3e0d4)
{
    if (flags.unequal) return resume_long(0x3E15C);
}

BLOCK(0x3E12C, adaptation_3e12c)
{
    return resume_long(0x3E15C);
}

BLOCK(0x3E146, adaptation_3e146)
{
    return resume_long(0x3E15C);
}

BLOCK(0x3E14A, adaptation_3e14a)
{
    r4 = 0x8DD8;
    ram_E35E = r4;
    return resume_long(0x3E15C);
}

BLOCK(0x3E156, adaptation_3e156)
{
    sa_diag_active = 1;
    flag_sa_diag_done = 1;
    lv_sav_diag_cnl = 1;
    r8 = restore();
    r9 = restore();
    return;
}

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

BLOCK(0x3EBC0, adaptation_3ebc0)
{
    if (!report_faults) return resume(0x3EBDA);
    rl4 = sa_diag_state;
    if (rl4 == 1) return resume(0x3EBDA);
    if (sa_diag_active) return resume(0x3EC22);
    if (!flag_sa_diag_done) return resume(0x3EBDA);
    rl5 = c_conf_sav_diag;
    if (rl5) return resume(0x3EC22);
}

BLOCK(0x3ECCC, adaptation_3eccc)
{
    if (flt_sa_pump_stage) return resume(0x3ECE8);
    if (flt_sa_valve_stage) return resume(0x3ECE8);
    if (!sa_diag_ee_ready) return resume(0x3ECE8);
}

BLOCK(0x3ECEE, adaptation_3ecee)
{
    if (flag_FDAA_14) goto loc_3ed00;
    rl4 = sum_p_diag_sav;
    if (rl4 >= c_sum_p_sa_diag) goto loc_3ed00;
    flag_sa_diag_done = 1;
    lv_sav_diag_cnl = 1;
loc_3ed00:
    return;
}

BLOCK(0x3EDDE, adaptation_3edde)
{
    if (flag_sa_diag_done) return resume(0x3EDF4);
}

BLOCK(0x3EEEE, adaptation_3eeee)
{
    idle_slots(1);
}

BLOCK(0x3EFEC, adaptation_3efec)
{
    if (!sa_diag_ee_ready) return resume(0x3F03E);
}
