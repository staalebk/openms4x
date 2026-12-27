typedef unsigned char u8;
typedef unsigned int u16;
extern const u8 c_70DF8, max_voltage, min_voltage, fault_increment, fault_limit;
extern const u8 sub_injection, sub_ignition, sub_boost, sub_cam, filter_gain;
extern bit b_FD78_6, b_FDFA_2, b_FDA0_6;
extern u16 x_E546;
extern u8 v_40482, v_40483, v_40484, v_40485, v_40486, v_40487, v_401BD;
extern void f_2B27C(u16 state, u16 descriptor, u16 on, u16 off);
extern void f_50060(u16 offset, u16 page, u16 value);
extern u8 f_50262(u16 offset, u16 page);
extern u8 f_51604(u16 sample, u16 previous, u16 factor);
extern void f_4B434(void);
#define flex_enabled c_70DF8
#define raw x_E546
#define voltage v_40482
#define fault v_401BD
#define failed b_FDFA_2
#define ethanol v_40487
#define injection_blend v_40483
#define ignition_blend v_40484
#define boost_blend v_40485
#define cam_blend v_40486
#define axis f_50060
#define curve f_50262
#define filter f_51604
#define update_diagnostic f_2B27C
#define update_fuel f_4B434

/* Mask the ADC to its ten data bits. An in-range sample leaves the
 * diagnostic latch alone. The four blend curves share the ethanol axis. */
void flex_fuel(void)
{
    if (!flex_enabled) goto substitute;
    voltage = (raw & 1023) >> 2;
    if (voltage > max_voltage) fault = 2;
    else if (voltage < min_voltage) fault = 1;
    if (b_FD78_6) {
        update_diagnostic(0x9852, 0x5c6a, fault_increment, fault_limit);
        failed = b_FDA0_6;
    } else fault = 0;
    if (failed) goto substitute;
    axis(0x1250, 0x1d, voltage);
    ethanol = filter(curve(0x3ee4, 0x1e), ethanol, filter_gain);
    axis(0x37aa, 0x1d, ethanol);
    injection_blend = curve(0x1654, 0x1f) - 128;
    ignition_blend = curve(0x1664, 0x1f) - 128;
    boost_blend = curve(0x1674, 0x1f) - 128;
    cam_blend = curve(0x1684, 0x1f) - 128;
    goto done;
substitute:
    ethanol = 0;
    injection_blend = sub_injection - 128;
    ignition_blend = sub_ignition - 128;
    boost_blend = sub_boost - 128;
    cam_blend = sub_cam - 128;
done:
    update_fuel();
}
