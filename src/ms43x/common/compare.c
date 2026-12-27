/* The compare ISR owns two words in its private bank. The static
 * interval carries the pulse width over to the opposite edge. */
extern volatile bit P8_FFD4_7;
extern volatile unsigned int CC23_FE6E, CC23IC_F16E, T8_F052;
extern unsigned int x_E638;
#define cc23_pulse_ticks x_E638

_interrupt(0x37) _using(0xF96E) void compare_23_isr(void) /* 430069: 0x5F7F6 */
{
    unsigned int elapsed;
    static unsigned int interval;
    if (!P8_FFD4_7) {
        interval = cc23_pulse_ticks;
        elapsed = CC23_FE6E;
        CC23_FE6E += interval;
        elapsed = T8_F052 - elapsed;
        if (elapsed < interval) return;
        P8_FFD4_7 = 1;
        _bfld(CC23IC_F16E, 0x80, 0x80);
    } else {
        interval = 18750 - interval;
        elapsed = CC23_FE6E;
        CC23_FE6E += interval;
        elapsed = T8_F052 - elapsed;
        if (elapsed < interval) return;
        P8_FFD4_7 = 0;
        _bfld(CC23IC_F16E, 0x80, 0x80);
    }
}
