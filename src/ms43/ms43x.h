/* MS43X entry points called by the original program. The compiler uses
 * the address comments as symbol identities. Entries that move in X002
 * use their X001 identity here and their new location in 002.variants. */
#ifdef MS43X
extern void sample_average(void);        /* 430069: 0x16B3A */
extern void select_load_reference(void); /* 430069: 0x16B94 */
extern void select_lambda_variant(void); /* 430069: 0x16D8A */
extern void ms43x_startup_flags(void);   /* 430069: 0x1F41A */
extern void ms43x_rev_limiter(void);     /* 430069: 0x2A3A8 */
extern void sample_flex_fuel(void);      /* 430069: 0x441EC */
extern void boost_tick(void);            /* 430069: 0x4430C */
extern void build_log_packet(void);      /* 430069: 0x4467E */
extern uint8 ms43x_warmup_tables(void);   /* 430069: 0x4B31A */
extern void ms43x_wallfilm_init(void);   /* 430069: 0x4B394 */
extern uint8 mil_warning(void);          /* 430069: 0x4B476 */
extern uint8 ms43x_can_status(void);     /* 430069: 0x4B4B8 */
extern void ms43x_pwm_init(void);        /* 430069: 0x53BF8 */

#if MS43X == 2
extern void update_warmup(void);         /* 430069: 0x3E162 */
extern void ms43x_tipr_calc(void);       /* 430069: 0x4B544 */
#endif
#endif
