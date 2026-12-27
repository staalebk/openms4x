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
extern void f_50114(u16 base, u16 page, u16 y);
extern void f_500B6(u16 base, u16 page, u16 x);
extern s16 f_5022A(u16 base, u16 page);
extern s16 f_50168(u16 base, u16 page);
extern s16 f_51B8E(s16 a, s16 b);
extern s16 f_44630(s16 a, s16 b);
extern s16 f_4461A(s16 a, s16 b);
extern s16 f_44664(s16 pwm);
#define rpm_axis() f_50114(0x3ea4, 0x1d, rpm)
#define x_axis f_500B6
#define curve f_5022A
#define table f_50168
#define subtract f_51B8E
#define scale f_44630
#define add f_4461A
#define limit f_44664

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
    rpm_axis();
    pwm = curve(0x1994, 0x1f);
    goto clamp;
closed:
    if (target >= min_target) goto control;
minimum:
    pwm = min_pwm;
    goto write;
control:
    error = subtract(target, map_now);
    magnitude = error < 0 ? -error : error;
    if (error < 0) goto steady;
    if ((error - dynamic_threshold) & 0x8000) goto steady;
    dynamic = 1;
    goto pilot_read;
steady:
    dynamic = 0;
pilot_read:
    rpm_axis();
    x_axis(0x3ebe, 0x1d, target);
    pilot = table(0x19ac, 0x1f);
    if (dynamic) goto accumulate;
    integral = pilot;
    last_pilot = pilot;
    goto p_term;
accumulate:
    delta = subtract(pilot, last_pilot);
    last_pilot = pilot;
    rpm_axis();
    pwm = scale(curve(0x1a84, 0x1f), error);
    integral = limit(add(add(pwm, delta), integral));
p_term:
    rpm_axis();
    proportional = scale(curve(0x1a6c, 0x1f), error);
    gradient = subtract(map_now, map_old);
    rpm_axis();
    x_axis(0x3ed0, 0x1d, magnitude);
    derivative = scale(table(0x1a9c, 0x1f), gradient);
    pwm = add(add(add(0, derivative), proportional), integral);
clamp:
    pwm = limit(pwm);
write:
    output = pwm;
done:
    return;
}
