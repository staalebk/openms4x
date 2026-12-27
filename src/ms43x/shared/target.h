typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u16;
extern const u8 MODE_CAL, c_7132A, c_7132B;
extern u16 x_E0E4, x_E0FE, TARGET_RAM;
extern u8 v_401AC, v_400B6;
extern s8 v_40485;
extern bit b_FDFA_3, b_FD18_1;
extern void f_50114(u16 offset, u16 page, u16 value);
extern void f_50002(u16 offset, u16 page, u16 value);
extern u16 f_50168(u16 offset, u16 page);
extern u16 f_5022A(u16 offset, u16 page);
extern u16 f_51850(u16 first, u16 second, s8 blend);
extern u16 f_51900(u16 value, u16 factor);
extern u16 f_51184(u16 a, u16 b);
#define mode MODE_CAL
#define overboost b_FDFA_3
#define rpm x_E0E4
#define pedal x_E0FE
#define gear v_401AC
#define cruise_on b_FD18_1
#define cruise_command v_400B6
#define blend_factor v_40485
#define target TARGET_RAM
#define y_axis f_50114
#define x_axis f_50002
#define table f_50168
#define curve f_5022A
#define blend f_51850
#define apply_factor f_51900
#define add_sat f_51184

/* RPM and gear select the two fuel-specific targets. Apply the pedal
 * factor before the optional cruise-switch pressure offset. */
void select_boost_target(void)
{
    u16 first, pressure;
    if (mode != 2) goto clear;
    if (overboost) goto clear;
    y_axis(0x3ea4, 0x1d, rpm);
    x_axis(0x00f1, 0x1d, gear);
#if MS43X == 1
    first = table(0x1b98, 0x1f);
    pressure = blend(first, table(0x1afc, 0x1f), blend_factor);
#else
    first = table(0x1afc, 0x1f);
    pressure = blend(table(0x1b98, 0x1f), first, blend_factor);
#endif
    y_axis(0x3eda, 0x1d, pedal);
    pressure = apply_factor(pressure, curve(0x1b8c, 0x1f));
    if (cruise_on) goto store;
    if (cruise_command != 4) goto store;
    pressure = add_sat(pressure, blend(c_7132A, c_7132B, blend_factor) << 8);
store:
    target = pressure;
    goto done;
clear:
    target = 0;
done:
    return;
}
