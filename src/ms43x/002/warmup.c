#include "cal.h"
#include "../shared/runtime.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u16;
extern u8 v_40433, v_4045F, v_40460, v_40461, v_40462;
extern s8 v_40483;
extern u16 v_40C08, v_40860, x_E31C;
#define tco v_40433
#define vo v_40C08
#define injection_blend v_40483
#define ti_vo_wup v_40462
#define ti_vo_fast_wf v_40461
#define ti_vo_slow_wf v_40460
#define ti_pvs_vo_fac v_4045F
#define nr_ip_maf x_E31C
#define isapwm_vo_add v_40860

/* Blend warm-up and wall-film corrections independently. The final
 * airflow index and additional idle duty still use individual maps. */
void update_warmup(void) /* 430069: 0x3E162 */
{
    u16 first;
    tab_axis_x_u8(ldpm_tco_16, tco);
    tab_axis_y_u16(ldpm_vo_2, vo);
    first = tab_map_u8(ip_ti_vo_wup_ron98__tco__vo);
    ti_vo_wup = lerp_u8_q5(tab_map_u8(ip_ti_vo_wup_e85__tco__vo), first, injection_blend);

    tab_axis_x_u16(ldpm_vo_1, vo);
    first = tab_curve_u8(ip_ti_vo_fast_wf_ron98__vo);
    ti_vo_fast_wf = lerp_u8_q5(tab_curve_u8(ip_ti_vo_fast_wf_e85__vo), first, injection_blend);
    first = tab_curve_u8(ip_ti_vo_slow_wf_ron98__vo);
    ti_vo_slow_wf = lerp_u8_q5(tab_curve_u8(ip_ti_vo_slow_wf_e85__vo), first, injection_blend);
    first = tab_curve_u8(ip_ti_pvs_vo_fac_ron98__vo);
    ti_pvs_vo_fac = lerp_u8_q5(tab_curve_u8(ip_ti_pvs_vo_fac_e85__vo), first, injection_blend);

    tab_axis_x_u16(ldp_ve__nr_ip_sd, vo);
    nr_ip_maf = tab_curve_u16(ip_nr_ip_ve__vo);
    tab_axis_x_u8(ldpm_tco_16, tco);
    tab_axis_y_u16(ldpm_vo_2, vo);
    isapwm_vo_add = tab_map_u16(ip_isapwm_vo_add__tco__vo);
}
