/* CC29 is active low. Sample the requested width on the first edge
 * and use that same width for the remainder of the period. */
extern volatile bit P7_FFD0_5;
extern volatile unsigned int CC29_FE7A, CC29IC_F184, T8_F052;
extern unsigned int x_E4BE, x_E394;
#define boost_pwm_ticks x_E4BE
#if MS43X == 1
#define boost_period_ticks 6250
#else
#define boost_period_ticks x_E394
#endif

_interrupt(0x44) _using(0xF978) void compare_29_isr(void) /* 430069: 0x5F842 */
{
    unsigned int elapsed;
    static unsigned int interval;
    if (P7_FFD0_5) {
        interval = boost_pwm_ticks;
        elapsed = CC29_FE7A;
        CC29_FE7A += interval;
        elapsed = T8_F052 - elapsed;
        if (elapsed < interval) return;
        P7_FFD0_5 = 0;
        _bfld(CC29IC_F184, 0x80, 0x80);
    } else {
        interval = boost_period_ticks - interval;
        elapsed = CC29_FE7A;
        CC29_FE7A += interval;
        elapsed = T8_F052 - elapsed;
        if (elapsed < interval) return;
        P7_FFD0_5 = 1;
        _bfld(CC29IC_F184, 0x80, 0x80);
    }
}
