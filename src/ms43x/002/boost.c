#include "boost.h"

/* The release schedules load calculation, overboost protection, target
 * selection and the PWM controller in that order. */
extern void load_model_airmass_calc(void); /* 430069: 0x3B50A */

void boost_tick(void) /* 430069: 0x4430C */
{
    load_model_airmass_calc();
    overboost_protection();
    select_boost_target();
    boost_control();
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
