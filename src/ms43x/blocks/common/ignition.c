/* Timing selection, correction and state transitions. */
#include "../abi.h"

#define blend() call(0x51850)
#define c_iga_ofs_supp_st MEM8(0x0BA3)
#define c_lc_iga_ofs_e85 MEM8(0x1330)
#define c_lc_iga_ofs_ron98 MEM8(0x1331)
#define c_nls_iga_ofs_e85 MEM8(0x1338)
#define c_nls_iga_ofs_ron98 MEM8(0x1339)
#define c_ral_iga_ofs_e85 MEM8(0x133F)
#define c_ral_iga_ofs_ron98 MEM8(0x1340)
#define cfg_trans_auto BIT(0xFD9C, 0)
#define cfg_trans_smg BIT(0xFD20, 8)
#define flag_FD2C_4 BIT(0xFD2C, 4)
#define flag_FD2E_12 BIT(0xFD2E, 12)
#define flag_FD30_2 BIT(0xFD30, 2)
#define flag_FD30_3 BIT(0xFD30, 3)
#define flag_FD98_13 BIT(0xFD98, 13)
#define iga_cat MEM8(0xE2A9)
#define iga_ofs_max_is_lgrd MEM8(0xE2AB)
#define iga_ramp_decay_tmr MEM16(0xE2C4)
#define iga_ramp_lim_active BIT(0xFD1A, 0)
#define igab_ivvt MEM8(0x81D3)
#define ign_ramp_init_flag BIT(0xFD2C, 2)
#define ignition_blend MEM8(0x8484)
#define launch_active BIT(0xFDF8, 0)
#define no_lift_shift_active BIT(0xFDF8, 1)
#define opst_part_load BIT(0xFD2C, 10)
#define opst_puc BIT(0xFD2C, 12)
#define ram_E2A8 MEM8(0xE2A8)
#define ram_E2AA MEM8(0xE2AA)
#define ram_E2B7 MEM8(0xE2B7)
#define rolling_antilag_active BIT(0xFDF8, 2)

BLOCK(0x2C2E8, ignition_2c2e8)
{
    return resume_long(0x2D04C);
}

BLOCK(0x2C2FA, ignition_2c2fa)
{
    return resume_long(0x2C608);
}

BLOCK(0x2C368, ignition_2c368)
{
    return resume_long(0x2C944);
}

BLOCK(0x2C36C, ignition_2c36c)
{
    rl4 = c_iga_ofs_supp_st;
    r4 = (u16)rl4;
    r4 -= 0x0080;
    r6 += r4;
    return resume_long(0x2C944);
}

BLOCK(0x2C3BA, ignition_2c3ba)
{
    r14 = (s8)ignition_blend;
}

BLOCK(0x2C3F8, ignition_2c3f8)
{
    return resume_long(0x2C568);
}

BLOCK(0x2C3FC, ignition_2c3fc)
{
    if (!cfg_trans_smg) goto loc_2c404;
    return resume_long(0x2C508);
loc_2c404:
    if (!cfg_trans_auto) return resume(0x2C40C);
    return resume_long(0x2C508);
}

BLOCK(0x2C480, ignition_2c480)
{
    return resume_long(0x2C584);
}

BLOCK(0x2C596, ignition_2c596)
{
    return resume_long(0x2C944);
}

BLOCK(0x2C604, ignition_2c604)
{
    return resume_long(0x2C944);
}

BLOCK(0x2C608, ignition_2c608)
{
    if (opst_part_load) goto loc_2c620;
    if (ign_ramp_init_flag) goto loc_2c620;
    if (flag_FD2C_4) goto loc_2c618;
    return resume_long(0x2C8F0);
loc_2c618:
    if (!flag_FD30_3) goto loc_2c620;
    return resume_long(0x2C8F0);
loc_2c620:
    if (!flag_FD2C_4) return resume(0x2C628);
    if (!opst_puc) return resume(0x2C69A);
}

BLOCK(0x2C68E, ignition_2c68e)
{
    r14 = (s8)ignition_blend;
    blend();
    igab_ivvt = rl4;
    if (launch_active) return resume(0x2C6C2);
    if (no_lift_shift_active) return resume(0x2C6CC);
    if (rolling_antilag_active) return resume(0x2C6D6);
}

BLOCK(0x2C6C0, ignition_2c6c0)
{
    return resume(0x2C6E6);
}

BLOCK(0x2C6C2, ignition_2c6c2)
{
    r12 = (u16)c_lc_iga_ofs_e85;
    r13 = (u16)c_lc_iga_ofs_ron98;
    goto loc_2c6de;
    r12 = (u16)c_nls_iga_ofs_e85;
    r13 = (u16)c_nls_iga_ofs_ron98;
    goto loc_2c6de;
    r12 = (u16)c_ral_iga_ofs_e85;
    r13 = (u16)c_ral_iga_ofs_ron98;
loc_2c6de:
    r14 = (u16)ignition_blend;
    blend();
}

BLOCK(0x2C718, ignition_2c718)
{
    return resume_long(0x2C944);
}

BLOCK(0x2CBA6, ignition_2cba6)
{
    return resume_long(0x2CDC8);
}

BLOCK(0x2CBAA, ignition_2cbaa)
{
    if (!flag_FD2C_4) goto loc_2cbb6;
    if (flag_FD30_3) goto loc_2cbb6;
    return resume_long(0x2CD7E);
loc_2cbb6:
    if (!ign_ramp_init_flag) return resume(0x2CBBE);
    return resume_long(0x2CD34);
}

BLOCK(0x2CD16, ignition_2cd16)
{
    return resume_long(0x2CE72);
}

BLOCK(0x2CD1A, ignition_2cd1a)
{
    rl4 = ram_E2B7;
    if (rl4 > igab_ivvt) return resume_long(0x2CE72);
    r4 = iga_ramp_decay_tmr;
    if (r4) return resume_long(0x2CE72);
    flag_FD30_2 = 1;
    return resume_long(0x2CE72);
}

BLOCK(0x2CD5A, ignition_2cd5a)
{
    return resume_long(0x2CE72);
}

BLOCK(0x2CD6C, ignition_2cd6c)
{
    return resume_long(0x2CE72);
}

BLOCK(0x2CD70, ignition_2cd70)
{
    r4 = r7;
    iga_cat = rl4;
    ram_E2A8 = ZEROS;
    return resume_long(0x2CE72);
}

BLOCK(0x2CE76, ignition_2ce76)
{
    return resume_long(0x2CF6E);
}

BLOCK(0x2CEE0, ignition_2cee0)
{
    if (flags.below) return resume_long(0x2D032);
    r4 = r9;
    iga_ofs_max_is_lgrd = rl4;
    ram_E2AA = ZEROS;
    flag_FD2E_12 = 0;
    return resume_long(0x2D032);
}

BLOCK(0x2CF34, ignition_2cf34)
{
    if (flags.above) return resume_long(0x2D032);
    r4 = r9;
    iga_ofs_max_is_lgrd = rl4;
    ram_E2AA = ZEROS;
    flag_FD2E_12 = 0;
    return resume_long(0x2D032);
}

BLOCK(0x2D0F0, ignition_2d0f0)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D16C, ignition_2d16c)
{
    if (flags.below) return resume_long(0x2D32C);
    r7 = r6;
    iga_ramp_lim_active = 0;
    return resume_long(0x2D32C);
}

BLOCK(0x2D1A6, ignition_2d1a6)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D1CE, ignition_2d1ce)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D1E4, ignition_2d1e4)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D1FE, ignition_2d1fe)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D23C, ignition_2d23c)
{
    return resume_long(0x2D32C);
}

BLOCK(0x2D240, ignition_2d240)
{
    if (!flag_FD98_13) return resume(0x2D24C);
    r7 = r6;
    iga_ramp_lim_active = 0;
    return resume_long(0x2D32C);
}

BLOCK(0x2DD6C, ignition_2dd6c)
{
    return;
}

BLOCK(0x2DD6E, ignition_2dd6e)
{
    return;
}
