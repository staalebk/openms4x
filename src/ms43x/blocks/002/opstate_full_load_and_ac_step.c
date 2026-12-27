/* Fixed entries for opstate_full_load_and_ac_step. */
#include "../abi.h"
#include "../cal.h"
#include "../../002/cal.h"

#define load_maf_axis() call(0x50114)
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
#define no_lift_shift_active BIT(0xFDF8, 1)
#define pvs_at_full_load_threshold BIT(0xFD42, 13)
#define rolling_antilag_active BIT(0xFDF8, 2)
#define rpm MEM16(0xE0E4)

BLOCK(0x3D3B6, opstate_full_load_and_ac_step_3d3b6)
{
    return resume_long(0x3D4C8);
}

BLOCK(0x3D3EA, blend_injection)
{
    r14 = maf;
    load_maf_axis();
    tab_axis_y_u16(ldpm_n_11, rpm);
    tab_map_u8(ip_af_tar_ron98__maf__n);
    r4 = (u16)rl4;
    save(r4);
    tab_map_u8(ip_af_tar_e85__maf__n);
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
    if (rl6 == 0x80) return resume(0x3D476);
    if (pvs_at_full_load_threshold) return resume(0x3D478);
}
