/* Compare outputs. R1 retains the previous pulse width in the private register bank. */
#include "../abi.h"

#define cc23_compare MEM16(0xFE6E)
#define cc23_pulse_ticks MEM16(0xE638)
#define timer_value MEM16(0xF052)

BLOCK(0x5F7F6, compare_23_isr)
{
    save_context(0xF96E);
    if (port8.b7) goto remaining_period;
    r1 = cc23_pulse_ticks;
    r0 = cc23_compare;
    cc23_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto done;
    port8.b7 = 1;
    update_low(&CC23IC, 0x80, 0x80);
    goto done;
remaining_period:
    r1 = 0x493E - r1;
    r0 = cc23_compare;
    cc23_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto done;
    port8.b7 = 0;
    update_low(&CC23IC, 0x80, 0x80);
done:
    restore_context();
    interrupt_return();
}
