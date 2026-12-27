#ifndef MS43X002_CAL_H
#define MS43X002_CAL_H
#include "../shared/cal.h"

/* Boost control */
#define ip_bc_pwm_fixed__n                 (0x001F1994UL)
#define ip_bc_pwm_d__map_err__n            (0x001F1A9CUL)

/* Warm-up, wall film and air charge */
#define ldpm_tco_16                        (0x001D05F7UL)
#define ldpm_vo_2                          (0x001D117CUL)
#define ldpm_vo_1                          (0x001D17A6UL)
#define ldp_ve__nr_ip_sd                   (0x001D137EUL)
#define ip_ti_vo_wup_ron98__tco__vo        (0x001E0F2EUL)
#define ip_ti_vo_wup_e85__tco__vo          (0x001E02A9UL)
#define ip_ti_vo_fast_wf_ron98__vo         (0x001E0F1EUL)
#define ip_ti_vo_fast_wf_e85__vo           (0x001E2220UL)
#define ip_ti_vo_slow_wf_ron98__vo         (0x001E0F26UL)
#define ip_ti_vo_slow_wf_e85__vo           (0x001E2228UL)
#define ip_ti_pvs_vo_fac_ron98__vo         (0x001E0D3EUL)
#define ip_ti_pvs_vo_fac_e85__vo           (0x001E2218UL)
#define ip_nr_ip_ve__vo                    (0x001E3690UL)
#define ip_isapwm_vo_add__tco__vo          (0x001E285CUL)

/* Full-load targets */
#define ip_af_tar_ron98__maf__n            (0x001F169CUL)
#define ip_af_tar_e85__maf__n              (0x001F175CUL)

/* Purge and fuel corrections */
#define ip_cppwm_min__n__maf               (0x001E169CUL)
#define ip_ti_pvs_tco_fac_e85__tco         (0x001E2200UL)
#define ip_ti_fast_wf_thd_min_e85__tco     (0x001E2208UL)
#define ip_ti_slow_wf_thd_min_e85__tco     (0x001E2210UL)

#endif
