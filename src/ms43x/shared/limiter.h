/* Use the original RPM window when the throttle monitor requests it
 * or the alternative limiter is disabled. */
extern void opstate_rpm_window_fsm(void); /* 430069: 0x3A296 */
extern bit b_FD0A_12, b_FD9A_15, b_FD50_0, b_FD2A_12;
extern unsigned char v_4007F, v_403EA, v_403F1;
extern unsigned int x_E3B0;
#define lv_n_lim_etc_mon b_FD0A_12
#define lv_n_max b_FD9A_15
#define ms43x_ignition_cut b_FD50_0
#define delay_active b_FD2A_12
#define ac_load_delay_tmr x_E3B0
#define n_32 v_4007F
#define n_max_av v_403EA
#define limiter_release_rpm v_403F1

void ms43x_rev_limiter(void) /* 430069: 0x2A3A8 */
{
    if (lv_n_lim_etc_mon || !c_conf_n_max) {
        opstate_rpm_window_fsm();
        return;
    }
    if (!lv_n_max) {
        if (n_32 < n_max_av) return;
        lv_n_max = 1;
        ms43x_ignition_cut = 1;
    } else if (n_32 < limiter_release_rpm) {
        lv_n_max = 0;
        ms43x_ignition_cut = 0;
        return;
    }
    ac_load_delay_tmr = 100;
    delay_active = 1;
}
