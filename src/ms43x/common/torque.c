/* Transient torque control, in MS43X execution order. The 430069 comments
 * bind C166 entry points in the existing openms4x compiler. */
typedef unsigned char uint8;
typedef unsigned int uint16;

extern bit b_FDF8_0, b_FDF8_1, b_FDF8_2, b_FD9C_0;
extern bit b_FD2A_12, b_FD18_1, b_FD2E_6;
extern uint8 v_4047F, x_E0FF, v_4007F, v_400BE, v_400B6;
extern uint16 x_E3B0;
extern const uint8 c_7132C, c_7132D, c_7132E;
extern const uint8 c_71334, c_71335, c_71336, c_71337;
extern const uint8 c_7133C, c_7133D, c_7133E;

#define launch_active b_FDF8_0
#define shift_active b_FDF8_1
#define rolling_active b_FDF8_2
#define automatic b_FD9C_0
#define cruise_on b_FD18_1
#define clutch_pressed b_FD2E_6
#define speed v_4047F
#define pedal_hi x_E0FF
#define rpm_32 v_4007F
#define cruise_command v_400B6
#define override_rpm v_400BE
#define delay_ticks x_E3B0
#define delay_active b_FD2A_12

#define launch_mode c_7132C
#define launch_max_speed c_7132D
#define launch_min_pedal c_7132E
#define shift_mode c_71334
#define shift_min_speed c_71335
#define shift_min_pedal c_71336
#define shift_offset c_71337
#define rolling_mode c_7133C
#define rolling_min_pedal c_7133D
#define rolling_offset c_7133E

extern uint8 f_3BCEC(uint16 rpm, uint16 biased_offset);
#define rpm_with_offset f_3BCEC

void launch_control(void) /* 430069: 0x3FCF2 */
{
    if (!launch_mode) goto done;
    if (launch_active) goto active;
    if (launch_mode == 1) goto check;
    if (launch_mode != 2) goto done;
    if (!cruise_on) goto done;
check:
    if (speed) goto done;
    if (!clutch_pressed) goto done;
    if (pedal_hi < launch_min_pedal) goto done;
    launch_active = 1;
    goto delay;
active:
    if (speed >= launch_max_speed) goto clear;
    if (pedal_hi < launch_min_pedal) goto clear;
delay:
    delay_ticks = 100;
    delay_active = 1;
    goto done;
clear:
    launch_active = 0;
done:
    return;
}

void no_lift_shift(void) /* 430069: 0x3FD44 */
{
    if (!shift_mode) goto done;
    if (shift_active) goto active;
    if (shift_mode == 1) goto check;
    /* The release branches to the delay for other nonzero modes. */
    if (shift_mode != 2) goto delay;
    if (!cruise_on) goto done;
check:
    if (!clutch_pressed) goto done;
    if (speed < shift_min_speed) goto done;
    if (pedal_hi < shift_min_pedal) goto done;
    override_rpm = rpm_with_offset(rpm_32, shift_offset);
    shift_active = 1;
    goto delay;
active:
    if (!clutch_pressed) goto clear;
    if (pedal_hi < shift_min_pedal) goto clear;
delay:
    delay_ticks = 100;
    delay_active = 1;
    goto done;
clear:
    shift_active = 0;
done:
    return;
}

void rolling_anti_lag(void) /* 430069: 0x3FDA4 */
{
    if (!rolling_mode) goto done;
    if (rolling_active) goto active;
    if (cruise_on) goto done;
    if (cruise_command != 6) goto done;
    if (pedal_hi < rolling_min_pedal) goto done;
    override_rpm = rpm_with_offset(rpm_32, rolling_offset);
    rolling_active = 1;
    goto delay;
active:
    if (cruise_on) goto clear;
    if (cruise_command != 6) goto clear;
    if (pedal_hi < rolling_min_pedal) goto clear;
delay:
    delay_ticks = 100;
    delay_active = 1;
    goto done;
clear:
    rolling_active = 0;
done:
    return;
}

/* An active mode gets first refusal. If it disengages, continue down
 * the priority list in the same tick. Automatics skip the clutch modes. */
void select_torque_mode(void) /* 430069: 0x3FCCC */
{
    if (launch_active) goto launch;
    if (shift_active) goto shift;
    if (rolling_active) goto rolling;
    if (automatic) goto rolling;
launch:
    launch_control();
    if (launch_active) goto done;
shift:
    no_lift_shift();
    if (shift_active) goto done;
rolling:
    rolling_anti_lag();
done:
    return;
}
