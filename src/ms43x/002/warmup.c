typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u16;
extern u8 v_40433, v_4045F, v_40460, v_40461, v_40462;
extern s8 v_40483;
extern u16 v_40C08, v_40860, x_E31C;
extern void f_50060(u16 offset, u16 page, u16 value);
extern void f_500B6(u16 offset, u16 page, u16 value);
extern void f_50114(u16 offset, u16 page, u16 value);
extern u8 f_5029A(u16 offset, u16 page);
extern u8 f_50262(u16 offset, u16 page);
extern u16 f_5022A(u16 offset, u16 page);
extern u16 f_50168(u16 offset, u16 page);
extern u16 f_51850(u16 a, u16 b, s8 factor);
#define tco v_40433
#define vo v_40C08
#define injection_blend v_40483
#define ti_vo_wup v_40462
#define ti_vo_fast_wf v_40461
#define ti_vo_slow_wf v_40460
#define ti_pvs_vo_fac v_4045F
#define nr_ip_maf x_E31C
#define isapwm_vo_add v_40860
#define coolant_axis f_50060
#define volume_axis f_500B6
#define curve_axis f_50114
#define table8 f_5029A
#define curve8 f_50262
#define curve16 f_5022A
#define table16 f_50168
#define blend f_51850

/* Blend warm-up and wall-film corrections independently. The final
 * airflow index and additional idle duty still use individual maps. */
void update_warmup(void) /* 430069: 0x3E162 */
{
    u16 first;
    coolant_axis(0x05f7, 0x1d, tco);
    volume_axis(0x117c, 0x1d, vo);
    first = table8(0x0f2e, 0x1e);
    ti_vo_wup = blend(table8(0x02a9, 0x1e), first, injection_blend);

    curve_axis(0x17a6, 0x1d, vo);
    first = curve8(0x0f1e, 0x1e);
    ti_vo_fast_wf = blend(curve8(0x2220, 0x1e), first, injection_blend);
    first = curve8(0x0f26, 0x1e);
    ti_vo_slow_wf = blend(curve8(0x2228, 0x1e), first, injection_blend);
    first = curve8(0x0d3e, 0x1e);
    ti_pvs_vo_fac = blend(curve8(0x2218, 0x1e), first, injection_blend);

    curve_axis(0x137e, 0x1d, vo);
    nr_ip_maf = curve16(0x3690, 0x1e);
    coolant_axis(0x05f7, 0x1d, tco);
    volume_axis(0x117c, 0x1d, vo);
    isapwm_vo_add = table16(0x285c, 0x1e);
}
