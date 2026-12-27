/* MS43X002 boost functions shared by the scheduler and controller. */
extern void boost_control(void);                 /* 430069: 0x4431E */
extern void overboost_protection(void);          /* 430069: 0x444D6 */
extern void select_boost_target(void);           /* 430069: 0x44576 */
extern signed int boost_add(signed int a, signed int b);     /* 430069: 0x44622 */
extern unsigned int boost_scale(signed int a, signed int b); /* 430069: 0x44638 */
extern signed int clamp_pwm(signed int pwm); /* 430069: 0x4466C */
