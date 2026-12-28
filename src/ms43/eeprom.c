/* eeprom.c - Microwire EEPROM driver: command routines and block read/write */
#include "ms43.h"
#include "fmemrec.h"
#include "adc.h"
#include "bankst.h"
#include "c167.h"
#include "calobj.h"
#include "crcchk.h"
#include "ds2.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "lookup404d0.h"
#include "protos.h"
#include "sess.h"

extern uint16 i_F9C0;
extern uint16 *ee_transfer_ptr; /* 430069: 0xE356 */
extern volatile bit b_FDE8_3, b_FDE8_11;

/* The polled path starts verifying after the delay. Both write paths
   time out if the device still fails to respond at the timeout tick. */
#define EE_WRITE_VERIFY_DELAY    3
#define EE_WRITE_TIMEOUT         0x0B
#define EE_READ_WORDS_PER_STEP   3

/* A query checks whether the reservation is free. Shutdown stores leave
   the record owner set. The shutdown caller ignores the return value. */
extern void ee_store_ambient_pressure(void), ee_store_knk_ad(void), ee_store_pvs_h_r_flags(void), ee_store_tps_ad_bol(void),
    ee_store_rec_xe2bb(void), ee_store_ti_ad(void), ee_store_dly_ad(void), ee_store_idle_pwm_adaptation(void),
    ee_store_rec_v4046d(void), ee_store_rec_v410da(void), ee_store_rec_v40706(void), ee_store_rec_v40f5c(void),
    ee_store_rec_v400f7(void), ee_store_rec_v406b2(void), ee_store_sa_diag(void), ee_store_rec_v40c0c(void),
    ee_store_fsd_stop_counter(void), ee_store_rec_bfd9c(void), ee_store_rec_xe238(void), ee_store_rec_v40588(void),
    ee_store_rec_v40508(void), ee_store_rec_v405a4(void), ee_store_ds2_command_triplet(void), ee_store_rec_xe092(void),
    ee_store_rec_xe1d4(void), ee_store_rec_xe2a0(void), ee_store_rec_adapt(void), ee_store_rec_v40766(void),
    ee_store_rec_v41fe2(void), ee_store_battery_charge_condition(void), ee_store_rec_v40492(void), ee_store_rec_v40164(void),
    ee_store_fac_gr_mmv_av(void), ee_store_rec_v401d8(void), ee_store_rec_v404c1(void), ee_store_idle_heat_request(void),
    ee_store_fault_store(void), fmem_ee_save(void);
/* Store all adaptation and fault records to EEPROM for given shutdown mode. */
uint8 ee_store_all_records(uint8 mode) /* 430069: 0x3D6EC */
{
    uint8 r;
    if (mode == EE_STORE_QUERY) {
        if (ee_access_owner == EE_OWNER_NONE)
            r = EE_RESULT_OK;
        else
            r = EE_RESULT_UNAVAILABLE;
    } else {
        ee_store_ambient_pressure();
        ee_store_knk_ad();
        ee_store_pvs_h_r_flags();
        ee_store_tps_ad_bol();
        ee_store_rec_xe2bb();
        ee_store_ti_ad();
        ee_store_dly_ad();
        ee_store_idle_pwm_adaptation();
        ee_store_rec_v4046d();
        ee_store_rec_v410da();
        ee_store_rec_v40706();
#if SW_GEN >= 430055
        ee_store_rec_v40f5c();
#else
        ee_store_rec_v405a4();
#endif
        ee_store_rec_v400f7();
        ee_store_rec_v406b2();
        ee_store_sa_diag();
        ee_store_rec_v40c0c();
        ee_store_fsd_stop_counter();
        ee_store_rec_bfd9c();
        ee_store_rec_xe238();
        ee_store_rec_v40588();
        ee_store_rec_v40508();
#if SW_GEN >= 430055
        ee_store_rec_v405a4();
#endif
        ee_store_ds2_command_triplet();
        ee_store_rec_xe092();
        ee_store_rec_xe1d4();
        ee_store_rec_xe2a0();
        ee_store_rec_adapt();
        ee_store_rec_v40766();
        ee_store_rec_v41fe2();
        ee_store_battery_charge_condition();
#if MS43X != 2
        ee_store_rec_v40492();
#endif
        ee_store_rec_v40164();
        ee_store_fac_gr_mmv_av();
#if SW_GEN >= 430055
        ee_store_rec_v401d8();
#endif
#if SW_GEN >= 430066
        ee_store_rec_v404c1();
#endif
#if SW_GEN >= 430055
        if (c_conf_cru_main_swi)
            ee_store_idle_heat_request();
#endif
        ee_store_fault_store();
        fmem_ee_save();
        ee_access_owner = EE_OWNER_RECORDS;
    }
    return r;
}

/* Reads include the end word. Writes stop just before it. */
uint8 ee_read_block(uint16 a, uint16 n, uint8 mode) /* 430069: 0x3D7B0 */
{
    uint16 res;
    if (ee_access_owner == EE_OWNER_NONE)
        ee_access_owner = EE_OWNER_RECORDS;
    if (ee_access_owner == EE_OWNER_RECORDS) {
        if (!ee_transfer_active) {
            ee_transfer_active = 1;
            ee_read_error = 0;
            ee_read_complete = 0;
            ee_transfer_ptr = &ee_record_scratch;
            ee_word_addr = a >> 1;
            ee_word_addr_end = add_u16_sat(a >> 1, n >> 1);
            if (mode == EE_MODE_POLL) {
                while (ee_word_addr <= ee_word_addr_end && !ee_read_error) {
                    ee_cmd_read(ee_word_addr);
                    while (b_FDE8_11)
                        ;
                    if (!b_FDE8_3) {
                        *ee_transfer_ptr++ = x_E62E;
                        ee_word_addr++;
                    } else
                        ee_read_error = 1;
                }
                ee_transfer_active = 0;
                if (ee_read_error)
                    res = EE_RESULT_ERROR;
                else
                    res = EE_RESULT_OK;
            } else {
                ee_read_word();
                if (ee_read_error) {
                    res = EE_RESULT_ERROR;
                    ee_transfer_active = 0;
                } else if (ee_read_complete) {
                    res = EE_RESULT_OK;
                    ee_transfer_active = 0;
                } else
                    res = EE_RESULT_PENDING;
            }
        } else if (ee_read_error) {
            res = EE_RESULT_ERROR;
            ee_transfer_active = 0;
        } else if (ee_read_complete) {
            res = EE_RESULT_OK;
            ee_transfer_active = 0;
        } else
            res = EE_RESULT_PENDING;
        if (res != EE_RESULT_PENDING)
            ee_access_owner = EE_OWNER_NONE;
    } else
        res = EE_RESULT_UNAVAILABLE;
    return res;
}

void ee_read_word(void) /* 430069: 0x3D88E; name inferred */
{
    uint8 n;
    x_E39A = 1;
    n = 0;
    while (n < EE_READ_WORDS_PER_STEP && !ee_read_error && !ee_read_complete) {
        if (ee_word_addr <= ee_word_addr_end) {
            ee_cmd_read(ee_word_addr);
            while (b_FDE8_11)
                ;
            if (!b_FDE8_3) {
                *ee_transfer_ptr++ = x_E62E;
                ee_word_addr++;
                n++;
            } else {
                ee_read_error = 1;
                x_E39A = 0;
            }
        } else {
            ee_read_complete = 1;
            x_E39A = 0;
        }
    }
}

/* ee_event_3e_enqueue (037 f37_3F4E2): queues event code 0x3E/0x3F in the task_q_lo_buf ring (head task_q_lo_wr, tail task_q_lo_rd, flag_task_q_lo_ovf = overrun) */
void ee_event_3e_enqueue(void) /* 430069: 0x3D8E6 */
{
    task_q_lo_buf[task_q_lo_wr] = TASKQ_CODE_3E;
    task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
    if (task_q_lo_wr == task_q_lo_rd) {
        flag_task_q_lo_ovf = 1;
        task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
    }
}

uint8 ee_write_block(uint16 a, uint16 n, uint8 mode) /* 430069: 0x3D918 */
{
    uint8 res;
    if (!ee_transfer_active) {
        ee_transfer_active = 1;
        ee_write_error = 0;
        b_FD46_2 = 0;
        ee_write_complete = 0;
        ee_transfer_ptr = &ee_record_scratch;
        ee_word_addr = a >> 1;
        ee_word_addr_end = add_u16_sat(a >> 1, n >> 1);
        ee_cmd_ewen();
        if (mode == EE_MODE_POLL) {
            res = EE_RESULT_OK;
            while (b_FDE8_11)
                ;
            while (ee_word_addr < ee_word_addr_end) {
                if (!b_FD46_3) {
                    if (ee_word_addr < ee_word_addr_end) {
                        ee_cmd_read(ee_word_addr);
                        while (b_FDE8_11)
                            ;
                        if (*ee_transfer_ptr != x_E62E || b_FDE8_3) {
                            ee_cmd_write(ee_word_addr, *ee_transfer_ptr);
                            b_FD46_3 = 1;
                            ee_write_delay_timer = 0;
                            WDTCON_FFAE = 0x9201;
                            _srvwdt();
                        } else {
                            ee_transfer_ptr++;
                            ee_word_addr++;
                        }
                    } else {
                        ee_transfer_active = 0;
                        ee_write_error = 0;
                    }
                } else if (ee_write_delay_timer > EE_WRITE_VERIFY_DELAY) {
                    ee_cmd_read(ee_word_addr);
                    while (b_FDE8_11)
                        ;
                    if (!b_FDE8_3) {
                        if (*ee_transfer_ptr != x_E62E) {
                            if (!b_FD46_4) {
                                ee_cmd_write(ee_word_addr, *ee_transfer_ptr);
                                ee_write_delay_timer = 0;
                                b_FD46_4 = 1;
                            } else {
                                b_FD46_4 = 0;
                                b_FD46_3 = 0;
                                res = EE_RESULT_ERROR;
                                ee_transfer_ptr++;
                                ee_word_addr++;
                                sys_ee_fault_flags &= 0x0800;
                                if (sys_ee_fault_flags == 0)
                                    sys_ee_fault_flags |= 0x0040;
                            }
                        } else {
                            b_FD46_4 = 0;
                            b_FD46_3 = 0;
                            ee_transfer_ptr++;
                            ee_word_addr++;
                            sys_ee_fault_flags &= 0xFFBF;
                        }
                    } else if (ee_write_delay_timer >= EE_WRITE_TIMEOUT) {
                        res = EE_RESULT_ERROR;
                        ee_transfer_ptr++;
                        ee_word_addr++;
                        sys_ee_fault_flags &= 0x0800;
                        if (sys_ee_fault_flags == 0)
                            sys_ee_fault_flags |= 0x0040;
                    }
                }
            }
            ee_cmd_ewds();
            while (b_FDE8_11)
                ;
            ee_transfer_active = 0;
            if (res == EE_RESULT_OK)
                ee_write_complete = 1;
            fmon_report_ee(0x0040);
            b_FDBA_10 = fmon_fault_active;
            if (FMON(FLT_074).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_074);
        } else {
            x_E39C = 1;
            res = EE_RESULT_PENDING;
        }
    } else if (ee_write_error) {
        res = EE_RESULT_ERROR;
        ee_transfer_active = 0;
        sys_ee_fault_flags &= 0x0800;
        if (sys_ee_fault_flags == 0) {
            sys_ee_fault_flags |= 0x0040;
            fmon_report_ee(0x0040);
            b_FDBA_10 = fmon_fault_active;
            if (FMON(FLT_074).st & FMON_ST_TESTED)
                FLT_CLR(fault_bits_1, FLT_074);
        }
    } else if (ee_write_complete) {
        res = EE_RESULT_OK;
        ee_transfer_active = 0;
        sys_ee_fault_flags &= 0xFFBF;
        fmon_report_ee(0x0040);
        b_FDBA_10 = fmon_fault_active;
        if (FMON(FLT_074).st & FMON_ST_TESTED)
            FLT_CLR(fault_bits_1, FLT_074);
    } else
        res = EE_RESULT_PENDING;
    return res;
}

/* ee_event_3f_enqueue (037 f37_3F7F6): queues event code 0x3F/0x40 in the task_q_lo_buf ring, as ee_event_3e_enqueue */
void ee_event_3f_enqueue(void) /* 430069: 0x3DBFA */
{
    task_q_lo_buf[task_q_lo_wr] = TASKQ_CODE_3F;
    task_q_lo_wr = (task_q_lo_wr + 1) & 0x1F;
    if (task_q_lo_wr == task_q_lo_rd) {
        flag_task_q_lo_ovf = 1;
        task_q_lo_rd = (task_q_lo_rd + 1) & 0x1F;
    }
}

/* Verify n consecutive 16-bit words in p satisfy monotonic step sequence. */
uint8 ee_u16_seq_check(uint16 *p, uint8 n) /* 430069: 0x3DD3C */
{
    uint8 r;
    r = 1;
    while (n != 0) {
        if (p[0] != p[1] - 1 && p[0] != p[2] - 2) {
            if (p[1] == p[2] - 1)
                p[0] = p[1] - 1;
            else
                r = 2;
        }
        p += 3;
        n--;
    }
    return r;
}

/* Verify the pending word and retry a mismatch once. A second mismatch
   marks the block as failed but lets the remaining words run. A read
   timeout ends the block immediately. */
void ee_block_write_step(void) /* 430069: 0x3DB28 */
{
    x_E39C = 1;
    if (!b_FD46_3) {
        if (ee_word_addr < ee_word_addr_end) {
            ee_cmd_read(ee_word_addr);
            while (b_FDE8_11)
                ;
            if (*ee_transfer_ptr != x_E62E || b_FDE8_3) {
                ee_cmd_write(ee_word_addr, *ee_transfer_ptr);
                b_FD46_3 = 1;
                ee_write_delay_timer = 0;
            } else {
                ee_transfer_ptr++;
                ee_word_addr++;
            }
        } else {
            x_E39C = 0;
            ee_cmd_ewds();
            while (b_FDE8_11)
                ;
            if (b_FD46_2)
                ee_write_error = 1;
            else
                ee_write_complete = 1;
        }
    } else {
        while (b_FDE8_11)
            ;
        ee_cmd_read(ee_word_addr);
        while (b_FDE8_11)
            ;
        if (!b_FDE8_3) {
            if (*ee_transfer_ptr != x_E62E) {
                if (!b_FD46_4) {
                    ee_cmd_write(ee_word_addr, *ee_transfer_ptr);
                    ee_write_delay_timer = 0;
                    b_FD46_4 = 1;
                } else {
                    b_FD46_4 = 0;
                    b_FD46_2 = 1;
                    b_FD46_3 = 0;
                    ee_transfer_ptr++;
                    ee_word_addr++;
                }
            } else {
                b_FD46_4 = 0;
                b_FD46_3 = 0;
                ee_transfer_ptr++;
                ee_word_addr++;
            }
        } else if (ee_write_delay_timer >= EE_WRITE_TIMEOUT) {
            x_E39C = 0;
            ee_write_error = 1;
        }
    }
}

void ee_cmd_write(uint16 a, uint16 b) /* 430069: 0x5F616 */
{
    if (a >= 0x0400)
        for (;;)
            ;
    x_E630 = 0x1400 | a;
    x_E632 = b;
    b_FDE8_3 = 0;
    b_FD82_7 = 1;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

void ee_cmd_read(uint16 a) /* 430069: 0x5F63A */
{
    if (a >= 0x0400)
        for (;;)
            ;
    x_E630 = 0x1800 | a;
    x_E632 = 0;
    b_FD82_6 = 1;
    b_FD82_7 = 1;
    b_FDE8_3 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

/* ee_cmd_eral: 93C46 ERAL (erase all) command, as ee_cmd_ewen */
void ee_cmd_eral(void) /* 430069: 0x5F660 */
{
    x_E630 = 0x1200;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

/* ee_cmd_wral: 93C46 WRAL (write all) command with the data word b */
void ee_cmd_wral(uint16 b) /* 430069: 0x5F67A */
{
    x_E630 = 0x1100;
    x_E632 = b;
    b_FDE8_3 = 0;
    b_FD82_7 = 1;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

/* ee_cmd_erase: 93C46 ERASE command for word address a (hangs on an address beyond the part, as ee_cmd_write) */
void ee_cmd_erase(uint16 a) /* 430069: 0x5F694 */
{
    if (a >= 0x0400)
        for (;;)
            ;
    x_E630 = 0x1C00 | a;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

void ee_cmd_ewen(void) /* 430069: 0x5F6B8 */
{
    x_E630 = 0x1300;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

void ee_cmd_ewds(void) /* 430069: 0x5F6D2 */
{
    x_E630 = 0x1000;
    x_E632 = 0;
    b_FDE8_3 = 0;
    b_FD82_7 = 0;
    b_FDE8_11 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);
}

extern void ee_load_rec_c6ffb2(void), ee_load_fault_store(void), rom_cal_ident_check(void), conf_init(void), ee_load_engine_run_time(void), ee_load_ambient_pressure(void), ee_load_rec_v40c0c(void), ee_load_knk_ad(void), ee_load_pvs_h_r_flags(void), ee_load_tps_ad_bol(void), ee_load_rec_xe2bb(void), ee_load_ti_ad(void), ee_load_dly_ad(void), ee_load_idle_pwm_adaptation(void), ee_load_rec_v4046d(void), ee_load_rec_v410da(void), ee_load_km_ctr(void), km_ctr_supp_check(void), ee_load_er(void), ee_load_fsd_stop_counter(void), ee_load_rpm_limit_counters(void), ee_load_rec_v40588(void), ee_load_rec_v40508(void), ee_load_rec_v405a4(void), ee_load_rec_v41fe2(void), ee_load_ds2_command_triplet(void), ee_load_rec_xe092(void), ee_load_rec_v40492(void), flash_tail_restore_call(void), ee_load_rec_xe1d4(void), ee_load_coding_block(void), ee_load_sa_diag(void), ee_load_rec_v40164(void), ee_load_fac_gr_mmv_av(void), ee_load_rec_v404c1(void), fmem_ee_restore(void), vlim_brake_switch_read(void);

/* ee_startup_restore_all (037 0x2F2EE): start-up restore. Loads the EEPROM records (the full set only when b_FD1A_12
   is set), marks a missing 0xA8 ROM tag in sys_ee_fault_flags, latches the coolant ADC and runs the start checks.
   037 has no n_lim / tam_latched_ee records or km_ctr_supp_check here, and loads v_405A4 earlier. */
void ee_startup_restore_all(void) /* 430069: 0x30418; name inferred */
{
	ee_load_rec_c6ffb2();
	ee_load_fault_store();
	sys_ee_fault_flags &= 0xFFE0;
	sys_ee_fault_flags |= i_F8DC & 0x1F;
	rom_cal_ident_check();
	if (b_FD1A_12) {
		conf_init();
		vanos_ti_as_timer_init();
		ee_load_engine_run_time();
		ee_load_ambient_pressure();
		ee_load_rec_v40c0c();
		ee_load_knk_ad();
		ee_load_pvs_h_r_flags();
		ee_load_tps_ad_bol();
		ee_load_rec_xe2bb();
		ee_load_ti_ad();
		ee_load_dly_ad();
		ee_load_idle_pwm_adaptation();
		ee_load_rec_v4046d();
		ee_load_rec_v410da();
		ee_load_km_ctr();
#if SW_GEN >= 430055
		km_ctr_supp_check();
#endif
		ee_load_er();
		ee_load_fsd_stop_counter();
#if SW_GEN >= 430055
		ee_load_rpm_limit_counters();
#else
		ee_load_rec_v405a4();
#endif
		ee_load_rec_v40588();
		ee_load_rec_v40508();
#if SW_GEN >= 430055
		ee_load_rec_v405a4();
#endif
		ee_load_rec_v41fe2();
		ee_load_ds2_command_triplet();
		ee_load_rec_xe092();
#if MS43X != 2
		ee_load_rec_v40492();
		flash_tail_restore_call();
#endif
		ee_load_rec_xe1d4();
		ee_load_coding_block();
		ee_load_sa_diag();
		ee_load_rec_v40164();
		ee_load_fac_gr_mmv_av();
#if SW_GEN >= 430066
		ee_load_rec_v404c1();
#endif
		fmem_ee_restore();
	}
	if (c_6FFB0 != 0xA8)
		sys_ee_fault_flags &= 0xFFFE;
	sys_flags_fd9a = 0;
	opst_stop = 1;
	v_tco = adc_v_tco & 0x3FF;
	v_40456 = v_tco >> 2;
	fmon_report_ee(0x3F);
	b_FDBA_10 = fmon_fault_active;
	if (v_4155C & 0x20)
		v_410E8 &= FLT_W410E8_KEEP_MASK;
	rom_crc_status |= 0x1084;
	vlim_brake_switch_read();
	fcut_pattern();
}

uint8 ee_store_critical_recs(uint8 mode) /* 430069: 0x3D6B2; name inferred */
{
    uint8 r;
    if (mode == EE_STORE_QUERY) {
        if (ee_access_owner == EE_OWNER_NONE)
            r = EE_RESULT_OK;
        else
            r = EE_RESULT_UNAVAILABLE;
    } else {
        ee_store_engine_run_time();
#if !defined(MS43X)
        ee_store_rec_v401df();
        immo_ee_write_a();
        ee_store_rec_xe2dc();
#endif
        ee_store_rec_c6ffb2();
        ee_access_owner = EE_OWNER_RECORDS;
    }
    return r;
}
