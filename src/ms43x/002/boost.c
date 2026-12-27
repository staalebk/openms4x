/* The release schedules load calculation, overboost protection, target
 * selection and the PWM controller in that order. */
extern void f_3B50A(void);
extern void f_444D6(void);
extern void f_44576(void);
extern void f_4431E(void);
#define calculate_load f_3B50A
#define protect_overboost f_444D6
#define select_boost_target f_44576
#define update_boost_pwm f_4431E

void boost_tick(void) /* 430069: 0x4430C */
{
    calculate_load();
    protect_overboost();
    select_boost_target();
    update_boost_pwm();
}

typedef signed int sint16;
extern const sint16 c_71322, c_71324;
#define pwm_min c_71322
#define pwm_max c_71324

/* X002 uses signed comparisons, including overflow correction. */
sint16 clamp_pwm(sint16 pwm) /* 430069: 0x4466C */
{
    if (pwm >= pwm_max) pwm = pwm_max;
    else if (pwm < pwm_min) pwm = pwm_min;
    return pwm;
}
