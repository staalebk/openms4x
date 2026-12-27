/* Compare outputs. R1 retains the previous pulse width in the private register bank. */
#include "../blocks/abi.h"

#define cc29_compare MEM16(0xFE7A)
#define boost_pwm_ticks MEM16(0xE4BE)
#if MS43X == 1
#define boost_period_ticks 6250
#else
#define boost_period_ticks MEM16(0xE394)
#endif
#define timer_value MEM16(0xF052)

BLOCK(0x5F842, compare_29_isr)
{
    save_context(0xF978);
    if (!port7.b5) goto remaining_period;
    r1 = boost_pwm_ticks;
    r0 = cc29_compare;
    cc29_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto done;
    port7.b5 = 0;
    update_low(&CC29IC, 0x80, 0x80);
    goto done;
remaining_period:
    r1 = boost_period_ticks - r1;
    r0 = cc29_compare;
    cc29_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto done;
    port7.b5 = 1;
    update_low(&CC29IC, 0x80, 0x80);
done:
    restore_context();
    interrupt_return();
}
