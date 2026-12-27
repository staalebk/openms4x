/* Fixed entries for opstate_full_load_and_ac_step. */
#include "../abi.h"
#include "../cal.h"

#define c_lam_mv_dif_cp_fl MEM16(0x0712)
#define c_n_max_cp_fl MEM8(0x0BF4)
#define c_n_min_fl MEM8(0x0C12)
#define flag_FD34_10 BIT(0xFD34, 10)
#define fn_5194c() call(0x5194C)
#define lam_mv_dif_cp MEM16(0x8C5E)
#define lv_fl BIT(0xFD9A, 10)
#define n_32 MEM8(0x807F)
#define pvs_at_full_load_threshold BIT(0xFD42, 13)
#define stoich_afr MEM8(0x91B8)
#define afr_target MEM8(0x91B9)
#define ti_fl MEM16(0x91A0)

BLOCK(0x3D3E2, opstate_full_load_and_ac_step_3d3e2)
{
    r12 = CAL_OFFSET(ldpm_maf_8);
}

BLOCK(0x3D490, apply_injection_correction)
{
    if (flag_FD34_10) goto loc_3d4c8;
    if (!pvs_at_full_load_threshold) goto loc_3d4ca;
    rl4 = n_32;
    if (rl4 < c_n_min_fl) goto loc_3d4c8;
    if (lv_fl) goto loc_3d4bc;
    r4 = lam_mv_dif_cp;
    if (r4 >= c_lam_mv_dif_cp_fl) goto loc_3d4ba;
    rl4 = n_32;
    if (rl4 < c_n_max_cp_fl) goto loc_3d4c8;
loc_3d4ba:
    lv_fl = 1;
loc_3d4bc:
    r6 -= 0x0080;
    r6 <<= 4;
    ti_fl = r6;
    goto loc_3d4d4;
loc_3d4c8:
    pvs_at_full_load_threshold = 0;
loc_3d4ca:
    if (!lv_fl) goto loc_3d4d4;
    lv_fl = 0;
    ti_fl = ZEROS;
loc_3d4d4:
    r12 = (u16)stoich_afr;
    r13 = 0x1000;
    r13 -= ti_fl;
    fn_5194c();
    afr_target = rl4;
}
