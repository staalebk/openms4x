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
    tab_axis_x_u8(0x05f7, 0x1d, tco);
    tab_axis_y_u16(0x117c, 0x1d, vo);
    first = tab_map_u8(0x0f2e, 0x1e);
    ti_vo_wup = lerp_u8_q5(tab_map_u8(0x02a9, 0x1e), first, injection_blend);

    tab_axis_x_u16(0x17a6, 0x1d, vo);
    first = tab_curve_u8(0x0f1e, 0x1e);
    ti_vo_fast_wf = lerp_u8_q5(tab_curve_u8(0x2220, 0x1e), first, injection_blend);
    first = tab_curve_u8(0x0f26, 0x1e);
    ti_vo_slow_wf = lerp_u8_q5(tab_curve_u8(0x2228, 0x1e), first, injection_blend);
    first = tab_curve_u8(0x0d3e, 0x1e);
    ti_pvs_vo_fac = lerp_u8_q5(tab_curve_u8(0x2218, 0x1e), first, injection_blend);

    tab_axis_x_u16(0x137e, 0x1d, vo);
    nr_ip_maf = tab_curve_u16(0x3690, 0x1e);
    tab_axis_x_u8(0x05f7, 0x1d, tco);
    tab_axis_y_u16(0x117c, 0x1d, vo);
    isapwm_vo_add = tab_map_u16(0x285c, 0x1e);
}
