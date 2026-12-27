/* Compare outputs. R1 retains the previous pulse width in the private register bank. */
#include "../abi.h"

#define cc29_compare MEM16(0xFE7A)
#define ram_E394 MEM16(0xE394)
#define ram_E4BE MEM16(0xE4BE)
#define timer_value MEM16(0xF052)

BLOCK(0x5F842, compare_29_isr)
{
    save_context(0xF978);
    if (!port7.b5) goto loc_5f86a;
    r1 = ram_E4BE;
    r0 = cc29_compare;
    cc29_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto loc_5f88a;
    port7.b5 = 0;
    update_low(&CC29IC, 0x80, 0x80);
    goto loc_5f88a;
loc_5f86a:
    r1 = ram_E394 - r1;
    r0 = cc29_compare;
    cc29_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto loc_5f88a;
    port7.b5 = 1;
    update_low(&CC29IC, 0x80, 0x80);
loc_5f88a:
    restore_context();
    interrupt_return();
}
