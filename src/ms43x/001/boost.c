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
