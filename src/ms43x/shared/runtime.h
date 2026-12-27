#ifndef MS43X_RUNTIME_H
#define MS43X_RUNTIME_H
/* C166 far table pointers arrive as an offset and a page. */
extern void tab_axis_y_u8(unsigned int offset, unsigned int page, unsigned int value);  /* 430069: 0x50002 */
extern void tab_axis_x_u8(unsigned int offset, unsigned int page, unsigned int value);  /* 430069: 0x50060 */
extern void tab_axis_y_u16(unsigned int offset, unsigned int page, unsigned int value); /* 430069: 0x500B6 */
extern void tab_axis_x_u16(unsigned int offset, unsigned int page, unsigned int value); /* 430069: 0x50114 */

extern unsigned int tab_map_u16(unsigned int offset, unsigned int page); /* 430069: 0x50168 */
extern unsigned int tab_curve_u16(unsigned int offset, unsigned int page); /* 430069: 0x5022A */
extern unsigned char tab_curve_u8(unsigned int offset, unsigned int page); /* 430069: 0x50262 */
extern unsigned char tab_map_u8(unsigned int offset, unsigned int page); /* 430069: 0x5029A */

/* Arithmetic helpers. The sample accumulator also passes the two words
 * of the dividend separately in the same register pair. */
extern unsigned int add_u16_sat(unsigned int a, unsigned int b); /* 430069: 0x51184 */
extern unsigned int div_frac_u16_sat(unsigned int flow, unsigned int rpm); /* 430069: 0x5135C */
extern unsigned int div_u32_u16_sat(unsigned long sum, unsigned int divisor); /* 430069: 0x51480 */
extern unsigned int slew_u16(unsigned int sample, unsigned int previous, unsigned int factor); /* 430069: 0x51604 */
extern unsigned int lerp_u8_q5(unsigned int first, unsigned int second, signed char factor); /* 430069: 0x51850 */
extern unsigned int mul_u16_q15_sat(unsigned int value, unsigned int factor); /* 430069: 0x51900 */
extern unsigned int lerp_u16_q5(unsigned int first, unsigned int second, signed char factor); /* 430069: 0x51A64 */
extern signed int sub_u16_s16_sat(unsigned int a, unsigned int b); /* 430069: 0x51B8E */
extern unsigned char sub_u8_sat(unsigned int value, unsigned int hysteresis); /* 430069: 0x51BC4 */
#endif
