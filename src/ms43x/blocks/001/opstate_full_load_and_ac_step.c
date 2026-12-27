/* Fixed entries for opstate_full_load_and_ac_step. */
#include "../abi.h"

#define ac_delay() call(0x1D254)
#define axis_x_word(a, b, c) invoke(0x500B6, a, b, c)
#define axis_y_word() call(0x50114)
#define blend() call(0x51850)
#define c_lc_af_target_e85 MEM8(0x1332)
#define c_lc_af_target_ron98 MEM8(0x1333)
#define c_nls_af_target_e85 MEM8(0x133A)
#define c_nls_af_target_ron98 MEM8(0x133B)
#define c_ral_af_target_e85 MEM8(0x1341)
#define c_ral_af_target_ron98 MEM8(0x1342)
#define injection_blend MEM8(0x8483)
#define launch_active BIT(0xFDF8, 0)
#define maf MEM16(0xE33A)
#define maf_high MEM8(0xE33B)
#define no_lift_shift_active BIT(0xFDF8, 1)
#define pvs_at_full_load_threshold BIT(0xFD42, 13)
#define rolling_antilag_active BIT(0xFDF8, 2)
#define rpm MEM16(0xE0E4)
#define table_byte(a, b) invoke(0x5029A, a, b)

BLOCK(0x3D3B6, opstate_full_load_and_ac_step_3d3b6)
{
    return resume_long(0x3D476);
}

BLOCK(0x3D3D6, opstate_full_load_and_ac_step_3d3d6)
{
    compare8(rl4, maf_high);
}

BLOCK(0x3D3EA, blend_injection)
{
    r14 = maf;
    axis_y_word();
    axis_x_word(0x0B6C, 0x001D, rpm);
    table_byte(0x169C, 0x001F);
    r4 = (u16)rl4;
    save(r4);
    table_byte(0x175C, 0x001F);
    r12 = (u16)rl4;
    r14 = (s8)injection_blend;
    r13 = restore();
    blend();
    r6 = (u16)rl4;
    if (launch_active) goto loc_3d43a;
    if (no_lift_shift_active) goto loc_3d444;
    if (rolling_antilag_active) goto loc_3d44e;
    goto loc_3d464;
loc_3d43a:
    r12 = (u16)c_lc_af_target_e85;
    r13 = (u16)c_lc_af_target_ron98;
    goto loc_3d456;
loc_3d444:
    r12 = (u16)c_nls_af_target_e85;
    r13 = (u16)c_nls_af_target_ron98;
    goto loc_3d456;
loc_3d44e:
    r12 = (u16)c_ral_af_target_e85;
    r13 = (u16)c_ral_af_target_ron98;
loc_3d456:
    r14 = (u16)injection_blend;
    blend();
    if (rl6 >= rl4) goto loc_3d464;
    r6 = (u16)rl4;
loc_3d464:
    if (rl6 == 0x80) goto loc_3d476;
    if (pvs_at_full_load_threshold) goto loc_3d478;
    ac_delay();
    pvs_at_full_load_threshold = 1;
    goto loc_3d478;
loc_3d476:
    pvs_at_full_load_threshold = 0;
loc_3d478:
    rl4 = maf_high;
}
