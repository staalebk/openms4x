#include "../shared/runtime.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u16;

extern const u8 c_70DF9, c_70E11;
extern const u16 c_70DFA, c_70E12, c_70E14;
extern s8 v_40483;
extern u8 v_411B8;
extern u16 v_411B6;
extern u16 mul_div(u16 flow, u16 ratio, u16 divisor); /* 430069: 0x3FCBA */
#define afr_e85 c_70DF9
#define afr_gas c_70E11
#define density_e85 c_70DFA
#define density_gas c_70E12
#define injector_flow c_70E14
#define blend_factor v_40483
#define stoich_afr v_411B8
#define fuel_constant v_411B6

void calculate_fuel_constant(void) /* 430069: 0x4B434 */
{
    u16 ratio, flow;
    ratio = lerp_u16_q5(afr_e85, afr_gas, blend_factor);
    stoich_afr = (u8)ratio;
    flow = mul_div(injector_flow, ratio, 10);
    fuel_constant = mul_u16_q15_sat(flow, lerp_u16_q5(density_e85, density_gas, blend_factor));
}
