/* The release schedules load calculation, overboost protection, target
 * selection and the PWM controller in that order. */
extern void f_3B50A(void);
extern void f_444CC(void);
extern void f_4456C(void);
extern void f_4431E(void);
#define calculate_load f_3B50A
#define protect_overboost f_444CC
#define select_boost_target f_4456C
#define update_boost_pwm f_4431E

void boost_tick(void) /* 430069: 0x4430C */
{
    calculate_load();
    protect_overboost();
    select_boost_target();
    update_boost_pwm();
}

typedef unsigned int uint16;
extern const uint16 c_71322, c_71324;
#define pwm_min c_71322
#define pwm_max c_71324

/* X001 tests the sign of the 16-bit difference, even on overflow. */
uint16 clamp_pwm(uint16 pwm) /* 430069: 0x44664 */
{
    if (!((pwm - pwm_max) & 0x8000)) pwm = pwm_max;
    else if ((pwm - pwm_min) & 0x8000) pwm = pwm_min;
    return pwm;
}
