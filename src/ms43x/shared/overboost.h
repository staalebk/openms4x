#include "runtime.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u16;

extern s8 v_40485;
extern u8 v_40FD7, v_40FDF;
extern u8 v_401D9, v_4045D, v_4045C, v_40474, v_40477, v_40478, v_40475, v_40473;
extern volatile u8 v_40479;
extern u8 i_FB9A;
extern bit b_FDFA_3;
extern const u8 c_71343, c_71344, c_71345, c_71346;
#define limit_e85 c_71343
#define limit_gas c_71344
#define hysteresis_e85 c_71345
#define hysteresis_gas c_71346
#define boost_blend v_40485
#define map_hi v_40FD7
#define previous_map_hi v_40FDF
#define overboost_active b_FDFA_3
#define boost_cut v_40479
#define cut_mask i_FB9A
#define coil v_401D9
#define misfire v_4045D
#define actuator_test v_4045C
#define throttle_cut v_40474
#define monitor_b v_40477
#define monitor_a v_40478
#define torque_cut v_40475
#define knock_cut v_40473

/* Both MAP samples must exceed the limit to set the cut. The release
 * includes the actuator test only on the activation path. */
void overboost_protection(void)
{
    u16 hysteresis;
    u8 limit;
    hysteresis = (u8)lerp_u8_q5(hysteresis_e85, hysteresis_gas, boost_blend);
    limit = lerp_u8_q5(limit_e85, limit_gas, boost_blend);
    if (limit < map_hi) goto high;
    if (!overboost_active) goto done;
    if (sub_u8_sat(limit, hysteresis) < map_hi) goto done;
    boost_cut = 0;
    cut_mask = coil | misfire | throttle_cut | monitor_b | monitor_a
             | torque_cut | boost_cut | knock_cut;
    overboost_active = 0;
    goto done;
high:
    if (limit >= previous_map_hi) goto done;
    boost_cut = 0x3f;
    cut_mask = coil | misfire | actuator_test | throttle_cut | monitor_b | monitor_a
             | torque_cut | boost_cut | knock_cut;
    overboost_active = 1;
done:
    return;
}
