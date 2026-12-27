#ifndef MS43X_SHARED_CAL_H
#define MS43X_SHARED_CAL_H
/* C166 far addresses use the page in the high word and the offset in
 * the low word. Axis addresses include the count before the breakpoints. */

/* Boost control */
#define ldpm_bc_n                          (0x001D3EA4UL)
#define ldp_bc_map_req                     (0x001D3EBEUL)
#define ldp_bc_map_err                     (0x001D3ED0UL)
#define ldp_bc_pvs_av                      (0x001D3EDAUL)
#define ldpm_gear_1                        (0x001D00F1UL)
#define ip_bc_pwm_pilot__map_req__n        (0x001F19ACUL)
#define ip_bc_pwm_p__n                     (0x001F1A6CUL)
#define ip_bc_pwm_i__n                     (0x001F1A84UL)
#define ip_bc_map_req_ron98__gear__n       (0x001F1AFCUL)
#define ip_bc_map_req_e85__gear__n         (0x001F1B98UL)
#define ip_bc_map_req_fac__pvs_av          (0x001F1B8CUL)

/* Flex fuel */
#define ldp_ff__v_ff                       (0x001D1250UL)
#define ip_ff__v_ff                        (0x001E3EE4UL)
#define ldpm_ff_fac__ff                    (0x001D37AAUL)
#define ip_ff_fac_ti__ff                   (0x001F1654UL)
#define ip_ff_fac_iga__ff                  (0x001F1664UL)
#define ip_ff_fac_bc__ff                   (0x001F1674UL)
#define ip_ff_fac_cam__ff                  (0x001F1684UL)

/* Air charge and full-load fueling */
#define ldpm_ve_map                        (0x001D3E60UL)
#define ldpm_ve_n                          (0x001D3E82UL)
#define ldpm_maf_8                         (0x001D17C6UL)
#define ldpm_n_11                          (0x001D0B6CUL)

#endif
