#include "cal.h"
#include "runtime.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u16;
extern const u8 MODE_CAL, c_7132A, c_7132B;
extern u16 x_E0E4, x_E0FE, TARGET_RAM;
extern u8 v_401AC, v_400B6;
extern s8 v_40485;
extern bit b_FDFA_3, b_FD18_1;
#define mode MODE_CAL
#define overboost b_FDFA_3
#define rpm x_E0E4
#define pedal x_E0FE
#define gear v_401AC
#define cruise_on b_FD18_1
#define cruise_command v_400B6
#define blend_factor v_40485
#define target TARGET_RAM

/* RPM and gear select the two fuel-specific targets. Apply the pedal
 * factor before the optional cruise-switch pressure offset. */
void select_boost_target(void)
{
    u16 first, pressure;
    if (mode != 2) goto clear;
    if (overboost) goto clear;
    tab_axis_x_u16(ldpm_bc_n, rpm);
    tab_axis_y_u8(ldpm_gear_1, gear);
#if MS43X == 1
    first = tab_map_u16(ip_bc_map_req_e85__gear__n);
    pressure = lerp_u8_q5(first, tab_map_u16(ip_bc_map_req_ron98__gear__n), blend_factor);
#else
    first = tab_map_u16(ip_bc_map_req_ron98__gear__n);
    pressure = lerp_u8_q5(tab_map_u16(ip_bc_map_req_e85__gear__n), first, blend_factor);
#endif
    tab_axis_x_u16(ldp_bc_pvs_av, pedal);
    pressure = mul_u16_q15_sat(pressure, tab_curve_u16(ip_bc_map_req_fac__pvs_av));
    if (cruise_on) goto store;
    if (cruise_command != 4) goto store;
    pressure = add_u16_sat(pressure, lerp_u8_q5(c_7132A, c_7132B, blend_factor) << 8);
store:
    target = pressure;
    goto done;
clear:
    target = 0;
done:
    return;
}
