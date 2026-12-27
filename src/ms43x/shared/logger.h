/* DS2 reply begins at F74E. ADX payload offsets exclude the two
 * header bytes. Word fields follow the C166 little-endian layout. */
typedef unsigned char u8;
typedef unsigned int u16;
typedef union {
    u16 word;
    u8 low;
    struct {
        u16 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1;
        u16 b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, b15:1;
    } bits;
} packed_word;

struct log_reply {
    u8 service;
    u8 subcommand;
    u16 status;
    u16 modes;
    u16 rpm_gear;
    u8 vehicle_speed;
    u8 amb_press_hi;
    u16 map_calc;
    u16 tia_tco;
    u8 toil;
    u8 tco_raw;
    u16 torque_mode;
    u16 nr_ip_maf;
    u16 maf;
    u16 ram_maf_iga;
    u16 maf_ivvt;
    u16 load_airmass_filt;
    u16 eng_load;
    u16 maf_flow;
    u8 lam_1_hi;
    u8 lam_2_hi;
    u8 ti_ad_fac_1_hi;
    u8 ti_ad_fac_2_hi;
    u16 ti_ad_add_2;
    u16 ti_ad_add_1;
    u16 ti_bank_1;
    u16 ti_bank_2;
    u8 pvs_av_hi;
    u8 tps_av_hi;
    u8 iga_cyl_1;
    u8 iga_cyl_2;
    u8 iga_cyl_3;
    u8 iga_cyl_4;
    u8 iga_cyl_5;
    u8 iga_cyl_6;
    u8 iga_knk_1;
    u8 iga_knk_2;
    u8 iga_knk_3;
    u8 iga_knk_4;
    u8 iga_knk_5;
    u8 iga_knk_6;
    u8 cam_av_in;
    u8 cam_av_ex;
    u8 isapwm_is_hi;
    u8 isapwm_cor_isa_hi;
#if MS43X == 1
    u16 boost_pwm_ticks;
#else
    u8 idle_load, boost_duty_hi;
#endif
    u8 boost_target_hi;
    u8 vb_adc_raw;
    u8 fac_ron;
    u8 ethanol;
    u8 afr_target;
    u8 adc_v_ls_down_1;
    u8 adc_v_ls_down_2;
    u8 adc_v_dtml;
    u8 adc_v_fuc;
    u8 adc_v_teg_up_2;
    u8 adc_v_teg_down_2;
};
extern volatile struct log_reply reply; /* 430069: 0xF74E */

extern u8 log_operating_state; /* 430069: 0xFD2D */
extern bit b_FD42_13;
#define pvs_at_full_load_threshold b_FD42_13
extern bit b_FD2E_3;
extern bit b_FD2E_4;
extern bit b_FD2E_6;
#define flag_clutch_pressed b_FD2E_6
extern bit b_FD9C_7;
#define lv_accin b_FD9C_7
extern bit b_FD9C_8;
#define flag_at_in_gear b_FD9C_8
extern bit b_FD9A_4;
#define lv_wup b_FD9A_4
extern bit b_FD9A_5;
extern bit b_FD9E_3;
extern bit b_FD9E_4;
extern bit b_FD18_1;
#define cruise_on b_FD18_1
extern bit b_FD1C_9;
#define lv_mil_on b_FD1C_9
extern bit b_FD26_10;
extern bit b_FD26_11;
extern bit b_FD1E_3;
#define lv_teng_state b_FD1E_3
extern u8 log_vanos_bank_a_state; /* 430069: 0x4020D */
extern u8 log_lam_state_1_bank_1; /* 430069: 0x40C6E */
extern u8 log_lam_state_1_bank_2; /* 430069: 0x40DDC */
extern bit b_FD2A_3;
#define lv_mis_state b_FD2A_3
extern bit b_FD2A_8;
#define lv_mis_state_off_iv b_FD2A_8
extern bit b_FDCE_5;
extern bit b_FDCE_6;
#define lv_im_ef b_FDCE_6
extern bit b_FDCE_13;
#define lv_vim b_FDCE_13
extern bit b_FDFA_2;
#define flex_fault b_FDFA_2
extern bit b_FDFA_3;
#define overboost b_FDFA_3
#if MS43X == 2
extern bit b_FD84_6;
#define flag_task_q_hi_ovf b_FD84_6
extern bit b_FD84_7;
#define flag_task_q_med_ovf b_FD84_7
extern bit b_FD84_8;
#define flag_task_q_lo_ovf b_FD84_8
#endif
extern u16 log_rpm; /* 430069: 0xE0E4 */
extern u8 log_gear; /* 430069: 0x401AC */
extern u8 log_vehicle_speed; /* 430069: 0x4047F */
extern u8 log_amb_press_hi; /* 430069: 0x404C9 */
extern u16 log_map_calc; /* 430069: 0x40FD6 */
extern u16 log_tia_tco; /* 430069: 0x40432 */
extern u8 log_toil; /* 430069: 0x4042F */
extern u8 log_tco_raw; /* 430069: 0x40439 */
extern u16 log_tqi_tqr; /* 430069: 0xE038 */
extern u8 log_tq_limit_mode; /* 430069: 0x40023 */
extern u16 log_nr_ip_maf; /* 430069: 0xE31C */
extern u16 log_maf; /* 430069: 0xE33A */
extern u16 log_ram_maf_iga; /* 430069: 0xE32C */
extern u16 log_maf_ivvt; /* 430069: 0xE328 */
extern u16 log_load_airmass_filt; /* 430069: 0xE320 */
extern u16 log_eng_load; /* 430069: 0xE330 */
extern u16 log_maf_flow; /* 430069: 0xE32E */
extern u8 log_lam_1_hi; /* 430069: 0x40C73 */
extern u8 log_lam_2_hi; /* 430069: 0x40DE1 */
extern u8 log_ti_ad_fac_1_hi; /* 430069: 0x40C83 */
extern u8 log_ti_ad_fac_2_hi; /* 430069: 0x40DF1 */
extern u16 log_ti_ad_add_2; /* 430069: 0x40DEA */
extern u16 log_ti_ad_add_1; /* 430069: 0x40C7C */
extern u16 log_ti_bank_1; /* 430069: 0x40DAA */
extern u16 log_ti_bank_2; /* 430069: 0x40F18 */
extern u8 log_pvs_av_hi; /* 430069: 0xE0FF */
extern u8 log_tps_av_hi; /* 430069: 0xE15F */
extern u8 log_iga_cyl_1; /* 430069: 0xFBAB */
extern u8 log_iga_cyl_2; /* 430069: 0xFBAF */
extern u8 log_iga_cyl_3; /* 430069: 0xFBAD */
extern u8 log_iga_cyl_4; /* 430069: 0xFBB0 */
extern u8 log_iga_cyl_5; /* 430069: 0xFBAC */
extern u8 log_iga_cyl_6; /* 430069: 0xFBAE */
extern u8 log_iga_knk_1; /* 430069: 0x403A2 */
extern u8 log_iga_knk_2; /* 430069: 0x403A6 */
extern u8 log_iga_knk_3; /* 430069: 0x403A4 */
extern u8 log_iga_knk_4; /* 430069: 0x403A7 */
extern u8 log_iga_knk_5; /* 430069: 0x403A3 */
extern u8 log_iga_knk_6; /* 430069: 0x403A5 */
extern u8 log_cam_av_in; /* 430069: 0x40972 */
extern u8 log_cam_av_ex; /* 430069: 0x40AE0 */
extern u8 log_isapwm_is_hi; /* 430069: 0x40889 */
extern u8 log_isapwm_cor_isa_hi; /* 430069: 0x40863 */
#if MS43X == 1
extern u16 log_boost_pwm_ticks; /* 430069: 0xE4BE */
extern u8 v_41CF1;
#define log_boost_target_hi v_41CF1
#else
extern u8 log_sched_idle_scaled_neg_hi; /* 430069: 0xE651 */
extern u8 log_boost_duty_hi; /* 430069: 0x41B93 */
extern u8 v_41B7B;
#define log_boost_target_hi v_41B7B
#endif
extern u8 log_vb_adc_raw; /* 430069: 0xFBD5 */
extern u8 log_fac_ron; /* 430069: 0xE305 */
extern u8 log_ethanol; /* 430069: 0x40487 */
extern u8 log_afr_target; /* 430069: 0x411B9 */
extern u16 log_adc_v_ls_down_1; /* 430069: 0xE52E */
extern u16 log_adc_v_ls_down_2; /* 430069: 0xE52C */
extern u16 log_adc_v_dtml; /* 430069: 0xE556 */
extern u16 log_adc_v_fuc; /* 430069: 0xE558 */
extern u16 log_adc_v_teg_up_2; /* 430069: 0xE548 */
extern u16 log_adc_v_teg_down_2; /* 430069: 0xE54C */

void build_log_packet(void)
{
    reply.service = 0x4D;
    reply.subcommand = 0xA0;
    {
        register packed_word status;
        status.word = log_operating_state;
        status.bits.b1 |= pvs_at_full_load_threshold;
        status.bits.b2 |= pvs_at_full_load_threshold;
        status.bits.b5 = b_FD2E_3;
        status.bits.b6 = b_FD2E_4;
        status.bits.b7 = flag_clutch_pressed;
        status.bits.b8 = lv_accin;
        status.bits.b9 = flag_at_in_gear;
        status.bits.b10 = lv_wup;
        status.bits.b11 = b_FD9A_5;
        status.bits.b11 |= b_FD9E_3;
        status.bits.b11 |= b_FD9E_4;
        status.bits.b12 = cruise_on;
        status.bits.b13 = lv_mil_on;
        status.bits.b14 = b_FD26_10;
        status.bits.b14 |= b_FD26_11;
        status.bits.b15 = lv_teng_state;
        reply.status = status.word;
    }
    {
        register packed_word modes;
        register packed_word bank1;
        register packed_word bank2;
        modes.word = log_vanos_bank_a_state;
        bank1.word = log_lam_state_1_bank_1;
        modes.bits.b2 = bank1.bits.b3;
        bank2.word = log_lam_state_1_bank_2;
        modes.bits.b3 = bank2.bits.b3;
        modes.bits.b4 = lv_mis_state;
        modes.bits.b5 = lv_mis_state_off_iv;
        modes.bits.b6 = b_FDCE_5;
        modes.bits.b7 = lv_im_ef;
        modes.bits.b8 = lv_vim;
        modes.bits.b9 = flex_fault;
        modes.bits.b10 = overboost;
#if MS43X == 2
        modes.bits.b13 = flag_task_q_hi_ovf;
        modes.bits.b14 = flag_task_q_med_ovf;
        modes.bits.b15 = flag_task_q_lo_ovf;
#endif
        reply.modes = modes.word;
    }
    {
        register packed_word speed;
        register packed_word selected;
        speed.word = log_rpm;
        selected.low = log_gear;
        speed.bits.b13 = selected.bits.b0;
        speed.bits.b14 = selected.bits.b1;
        speed.bits.b15 = selected.bits.b2;
        reply.rpm_gear = speed.word;
    }
    reply.vehicle_speed = log_vehicle_speed;
    reply.amb_press_hi = log_amb_press_hi;
    reply.map_calc = log_map_calc;
    reply.tia_tco = log_tia_tco;
    reply.toil = log_toil;
    reply.tco_raw = log_tco_raw;
    {
        register packed_word torque;
        register packed_word mode;
        torque.word = log_tqi_tqr;
        mode.word = log_tq_limit_mode;
        torque.bits.b13 = mode.bits.b0;
        torque.bits.b14 = mode.bits.b1;
        torque.bits.b15 = mode.bits.b2;
        reply.torque_mode = torque.word;
    }
    reply.nr_ip_maf = log_nr_ip_maf;
    reply.maf = log_maf;
    reply.ram_maf_iga = log_ram_maf_iga;
    reply.maf_ivvt = log_maf_ivvt;
    reply.load_airmass_filt = log_load_airmass_filt;
    reply.eng_load = log_eng_load;
    reply.maf_flow = log_maf_flow;
    reply.lam_1_hi = log_lam_1_hi;
    reply.lam_2_hi = log_lam_2_hi;
    reply.ti_ad_fac_1_hi = log_ti_ad_fac_1_hi;
    reply.ti_ad_fac_2_hi = log_ti_ad_fac_2_hi;
    /* The published logger sends additive trims in reverse bank order
     * relative to the X001 ADX labels. Preserve the on-wire order. */
    reply.ti_ad_add_2 = log_ti_ad_add_2;
    reply.ti_ad_add_1 = log_ti_ad_add_1;
    reply.ti_bank_1 = log_ti_bank_1;
    reply.ti_bank_2 = log_ti_bank_2;
    reply.pvs_av_hi = log_pvs_av_hi;
    reply.tps_av_hi = log_tps_av_hi;
    reply.iga_cyl_1 = log_iga_cyl_1;
    reply.iga_cyl_2 = log_iga_cyl_2;
    reply.iga_cyl_3 = log_iga_cyl_3;
    reply.iga_cyl_4 = log_iga_cyl_4;
    reply.iga_cyl_5 = log_iga_cyl_5;
    reply.iga_cyl_6 = log_iga_cyl_6;
    reply.iga_knk_1 = log_iga_knk_1;
    reply.iga_knk_2 = log_iga_knk_2;
    reply.iga_knk_3 = log_iga_knk_3;
    reply.iga_knk_4 = log_iga_knk_4;
    reply.iga_knk_5 = log_iga_knk_5;
    reply.iga_knk_6 = log_iga_knk_6;
    reply.cam_av_in = log_cam_av_in;
    reply.cam_av_ex = log_cam_av_ex;
    reply.isapwm_is_hi = log_isapwm_is_hi;
    reply.isapwm_cor_isa_hi = log_isapwm_cor_isa_hi;
#if MS43X == 1
    reply.boost_pwm_ticks = log_boost_pwm_ticks;
    reply.boost_target_hi = log_boost_target_hi;
#else
    reply.idle_load = log_sched_idle_scaled_neg_hi;
    reply.boost_duty_hi = log_boost_duty_hi;
    reply.boost_target_hi = log_boost_target_hi;
#endif
    reply.vb_adc_raw = log_vb_adc_raw;
    reply.fac_ron = log_fac_ron;
    reply.ethanol = log_ethanol;
    reply.afr_target = log_afr_target;
    reply.adc_v_ls_down_1 = log_adc_v_ls_down_1 >> 2;
    reply.adc_v_ls_down_2 = log_adc_v_ls_down_2 >> 2;
    reply.adc_v_dtml = log_adc_v_dtml >> 2;
    reply.adc_v_fuc = log_adc_v_fuc >> 2;
    reply.adc_v_teg_up_2 = log_adc_v_teg_up_2 >> 2;
    reply.adc_v_teg_down_2 = log_adc_v_teg_down_2 >> 2;
}
