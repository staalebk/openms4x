#include "cal.h"
#include "../shared/runtime.h"
#include "boost.h"

/* MS43X001 closed-loop boost controller. The 16-bit arithmetic helpers
 * are existing far calls. Axis calls set up the following table reads. */
typedef signed int s16;
typedef unsigned int u16;
typedef unsigned char u8;
extern bit b_FD42_6, b_FDFA_3, b_FDF8_15;
extern const u8 c_7131F;
extern const u16 c_71328, c_71320, c_71322, c_71326;
extern u16 v_40FD6, v_40FE2, x_E0E4, v_41CF0, v_41CF4;
extern s16 v_41CF2, v_41CF6, v_41CF8, v_41CFA, v_41CFC, v_41CFE, x_E4BE;
#define map_fault b_FD42_6
#define overboost b_FDFA_3
#define dynamic b_FDF8_15
#define mode c_7131F
#define min_map c_71328
#define min_target c_71320
#define min_pwm c_71322
#define dynamic_threshold c_71326
#define map_now v_40FD6
#define map_old v_40FE2
#define rpm x_E0E4
#define target v_41CF0
#define error v_41CF2
#define magnitude v_41CF4
#define proportional v_41CF6
#define integral v_41CF8
#define derivative v_41CFA
#define last_pilot v_41CFC
#define gradient v_41CFE
#define output x_E4BE

void boost_control(void) /* 430069: 0x4431E */
{
    s16 pwm, delta, pilot;
    if (map_fault) goto disable;
    if (overboost) goto disable;
    if (mode) goto enabled;
    goto done;
disable:
    pwm = 0;
    goto write;
enabled:
    if (mode != 1) goto closed;
    if (map_now < min_map) goto minimum;
    tab_axis_x_u16(ldpm_bc_n, rpm);
    pwm = tab_curve_u16(ip_bc_fixed_pwm__n);
    goto clamp;
closed:
    if (target >= min_target) goto control;
minimum:
    pwm = min_pwm;
    goto write;
control:
    error = sub_u16_s16_sat(target, map_now);
    magnitude = error < 0 ? -error : error;
    if (error < 0) goto steady;
    if ((error - dynamic_threshold) & 0x8000) goto steady;
    dynamic = 1;
    goto pilot_read;
steady:
    dynamic = 0;
pilot_read:
    tab_axis_x_u16(ldpm_bc_n, rpm);
    tab_axis_y_u16(ldp_bc_map_req, target);
    pilot = tab_map_u16(ip_bc_pwm_pilot__map_req__n);
    if (dynamic) goto accumulate;
    integral = pilot;
    last_pilot = pilot;
    goto p_term;
accumulate:
    delta = sub_u16_s16_sat(pilot, last_pilot);
    last_pilot = pilot;
    tab_axis_x_u16(ldpm_bc_n, rpm);
    pwm = boost_scale(tab_curve_u16(ip_bc_pwm_i__n), error);
    integral = clamp_pwm(boost_add(boost_add(pwm, delta), integral));
p_term:
    tab_axis_x_u16(ldpm_bc_n, rpm);
    proportional = boost_scale(tab_curve_u16(ip_bc_pwm_p__n), error);
    gradient = sub_u16_s16_sat(map_now, map_old);
    tab_axis_x_u16(ldpm_bc_n, rpm);
    tab_axis_y_u16(ldp_bc_map_err, magnitude);
    derivative = boost_scale(tab_map_u16(ip_bc_pwm_d__n__map_err), gradient);
    pwm = boost_add(boost_add(boost_add(0, derivative), proportional), integral);
clamp:
    pwm = clamp_pwm(pwm);
write:
    output = pwm;
done:
    return;
}
