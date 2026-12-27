/* Compare outputs. R1 retains the previous pulse width in the private register bank. */
#include "../abi.h"

#define cc23_compare MEM16(0xFE6E)
#define cc29_compare MEM16(0xFE7A)
#define ram_E4BE MEM16(0xE4BE)
#define ram_E638 MEM16(0xE638)
#define timer_value MEM16(0xF052)

BLOCK(0x5F3CE, outputs_5f3ce)
{
    idle_slots(1);
}

BLOCK(0x5F3E4, outputs_5f3e4)
{
    idle_slots(1);
}

BLOCK(0x5F51A, outputs_5f51a)
{
    update_low(&P7, 0x80, 0x80);
}

BLOCK(0x5F7F6, compare_23_isr)
{
    save_context(0xF96E);
    if (port8.b7) goto loc_5f81e;
    r1 = ram_E638;
    r0 = cc23_compare;
    cc23_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto loc_5f83e;
    port8.b7 = 1;
    update_low(&CC23IC, 0x80, 0x80);
    goto loc_5f83e;
loc_5f81e:
    r1 = 0x493E - r1;
    r0 = cc23_compare;
    cc23_compare += r1;
    r0 = timer_value - r0;
    if (r0 < r1) goto loc_5f83e;
    port8.b7 = 0;
    update_low(&CC23IC, 0x80, 0x80);
loc_5f83e:
    restore_context();
    interrupt_return();
}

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
    r1 = 0x186A - r1;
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

BLOCK(0x5F91C, outputs_5f91c)
{
    update_low(&CCM7, 0xF0, 0x00);
}

BLOCK(0x5F922, outputs_5f922)
{
    cc6ic.b6 = 0;
    port7.b5 = 0;
}
