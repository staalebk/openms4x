/* MS43X001 boost functions shared by the scheduler and controller. */
extern void boost_control(void);                 /* 430069: 0x4431E */
extern void overboost_protection(void);          /* 430069: 0x444CC */
extern void select_boost_target(void);           /* 430069: 0x4456C */
extern signed int boost_add(signed int a, signed int b);     /* 430069: 0x4461A */
extern unsigned int boost_scale(signed int a, signed int b); /* 430069: 0x44630 */
extern unsigned int clamp_pwm(unsigned int pwm); /* 430069: 0x44664 */
