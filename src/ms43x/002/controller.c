#include "cal.h"
#include "../shared/runtime.h"
#include "boost.h"

/* MS43X002 closed-loop boost controller. The 16-bit arithmetic helpers
 * are existing far calls. Axis calls set up the following table reads. */
typedef signed int s16;
typedef unsigned int u16;
typedef unsigned char u8;
extern bit b_FD42_6, b_FDFA_3, b_FDF8_15;
extern const u8 c_7131D;
extern const u16 c_71328, c_71320, c_71322;
extern const s16 c_71326;
extern u16 v_41B8A, v_41B8C, v_41B8E, x_E394;
extern s16 v_41B92;
extern u16 v_40FD6, v_41B90, x_E0E4, v_41B7A, v_41B7E;
extern s16 v_41B7C, v_41B80, v_41B82, v_41B86, v_41B88, x_E4BE;
extern volatile s16 v_41B84;
#define map_fault b_FD42_6
#define overboost b_FDFA_3
#define dynamic b_FDF8_15
#define mode c_7131D
#define min_map c_71328
#define min_target c_71320
#define min_pwm c_71322
#define dynamic_threshold c_71326
#define map_now v_40FD6
#define sample0 v_41B8A
#define sample1 v_41B8C
#define sample2 v_41B8E
#define sample3 v_41B90
#define pwm_factor x_E394
#define duty v_41B92
#define rpm x_E0E4
#define target v_41B7A
#define error v_41B7C
#define magnitude v_41B7E
#define proportional v_41B80
#define integral v_41B82
#define derivative v_41B84
#define last_pilot v_41B86
#define gradient v_41B88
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
    pwm = tab_curve_u16(ip_bc_pwm_fixed__n);
    goto clamp;
closed:
    if (target >= min_target) goto control;
    /* Seed the four-sample history before entering closed loop. */
    sample3 = sample2 = sample1 = sample0 = map_now;
minimum:
    pwm = min_pwm;
    goto clamp;
control:
    error = sub_u16_s16_sat(target, map_now);
    magnitude = error < 0 ? -error : error;
    if (error < 0) goto steady;
    if (error < dynamic_threshold) goto steady;
    dynamic = 1;
    goto pilot_read;
steady:
    dynamic = 0;
pilot_read:
    tab_axis_x_u16(ldpm_bc_n, rpm);
    tab_axis_y_u16(ldp_bc_map_req, target);
    pilot = tab_map_u16(ip_bc_pwm_pilot__map_req__n);
    if (!dynamic) goto accumulate;
    integral = pilot;
    last_pilot = pilot;
    goto p_term;
accumulate:
    delta = sub_u16_s16_sat(pilot, last_pilot);
    last_pilot = pilot;
    pwm = boost_scale(tab_curve_u16(ip_bc_pwm_i__n), error);
    integral = clamp_pwm(boost_add(boost_add(pwm, delta), integral));
p_term:
    proportional = boost_scale(tab_curve_u16(ip_bc_pwm_p__n), error);
    gradient = sub_u16_s16_sat(sample3, map_now);
    tab_axis_y_u16(ldp_bc_map_err, magnitude);
    derivative = boost_scale(tab_map_u16(ip_bc_pwm_d__map_err__n), gradient);
    sample3 = sample2;
    sample2 = sample1;
    sample1 = sample0;
    sample0 = map_now;
    pwm = boost_add(boost_add(derivative, proportional), integral);
clamp:
    duty = clamp_pwm(pwm);
    pwm = mul_u16_q15_sat(pwm_factor, duty);
write:
    output = pwm;
done:
    return;
}
