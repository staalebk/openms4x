#include "cal.h"
#include "runtime.h"

typedef unsigned char u8;
typedef unsigned int u16;
extern const u8 c_70DF8, max_voltage, min_voltage, fault_increment, fault_limit;
extern const u8 sub_injection, sub_ignition, sub_boost, sub_cam, filter_gain;
extern bit b_FD78_6, b_FDFA_2, b_FDA0_6;
extern u16 x_E546;
extern u8 v_40482, v_40483, v_40484, v_40485, v_40486, v_40487, v_401BD;
extern void fmon_report_tstinit(u16 state, u16 descriptor, u16 on, u16 off); /* 430069: 0x2B27C */
extern void calculate_fuel_constant(void); /* 430069: 0x4B434 */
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

/* Mask the ADC to its ten data bits. An in-range sample leaves the
 * diagnostic latch alone. The four blend curves share the ethanol axis. */
void sample_flex_fuel(void) /* 430069: 0x441EC */
{
    if (!flex_enabled) goto substitute;
    voltage = (raw & 1023) >> 2;
    if (voltage > max_voltage) fault = 2;
    else if (voltage < min_voltage) fault = 1;
    if (b_FD78_6) {
        fmon_report_tstinit(0x9852, 0x5c6a, fault_increment, fault_limit);
        failed = b_FDA0_6;
    } else fault = 0;
    if (failed) goto substitute;
    tab_axis_x_u8(ldp_ff__v_ff, voltage);
    ethanol = slew_u16(tab_curve_u8(ip_ff__v_ff), ethanol, filter_gain);
    tab_axis_x_u8(ldpm_ff_fac__ff, ethanol);
    injection_blend = tab_curve_u8(ip_ff_fac_ti__ff) - 128;
    ignition_blend = tab_curve_u8(ip_ff_fac_iga__ff) - 128;
    boost_blend = tab_curve_u8(ip_ff_fac_bc__ff) - 128;
    cam_blend = tab_curve_u8(ip_ff_fac_cam__ff) - 128;
    goto done;
substitute:
    ethanol = 0;
    injection_blend = sub_injection - 128;
    ignition_blend = sub_ignition - 128;
    boost_blend = sub_boost - 128;
    cam_blend = sub_cam - 128;
done:
    calculate_fuel_constant();
}
