/* Fuel-dependent transient and temperature corrections. */
#include "../abi.h"

#define blend(a, b, f) interpolate(0x51850, a, b, f)
#define c_fac_cor_pu_wf_e85 MEM8(0x0BDF)
#define c_fac_cor_pu_wf_ron98 MEM8(0x0B56)
#define c_fac_cor_puc_wf_e85 MEM8(0x0BE0)
#define c_fac_cor_puc_wf_ron98 MEM8(0x0B57)
#define c_ti_cr_fast_wf_is_e85 MEM8(0x0D2F)
#define c_ti_cr_fast_wf_is_ron98 MEM8(0x0D36)
#define c_ti_cr_neg_slow_wf_e85 MEM8(0x0D31)
#define c_ti_cr_neg_slow_wf_ron98 MEM8(0x0D37)
#define c_ti_cr_slow_wf_e85 MEM8(0x0D30)
#define c_ti_cr_slow_wf_ron98 MEM8(0x0D38)
#define curve_byte(a, b) lookup8(0x50262, a, b)
#define axis_x_byte(a, b, c) invoke(0x50060, a, b, c)
#define table_byte(a, b) lookup8(0x5029A, a, b)
#define injection_blend MEM8(0x8483)
#define lv_lam_slow BIT(0xFDA8, 1)
#define opst_idle BIT(0xFD2C, 9)
#define opst_overrun BIT(0xFD2C, 11)
#define opst_puc BIT(0xFD2C, 12)
#define ram_E372 MEM16(0xE372)
#define set_x_byte() call(0x50002)
#define tco MEM8(0x8433)
#define thr MEM8(0x840B)
#define ti_slow_wf MEM16(0x918C)
#define tia MEM8(0x8432)

#define ip_ti_cr_neg_fast_wf_e85__n 0x0329
#define ip_ti_cr_neg_fast_wf_ron98__n 0x0B23
#define ip_ti_cr_pos_fast_wf_e85__n 0x0331
#define ip_ti_cr_pos_fast_wf_ron98__n 0x0B2B
#define ip_ti_fac_fast_wf_e85__maf__n 0x2DD6
#define ip_ti_fac_fast_wf_ron98__maf__n 0x0B39
#define ip_ti_fac_neg_fast_wf_e85__maf__n 0x2E16
#define ip_ti_fac_neg_fast_wf_ron98__maf__n 0x0BB9
#define ip_ti_fac_neg_slow_wf_e85__maf__n 0x2E96
#define ip_ti_fac_neg_slow_wf_ron98__maf__n 0x0BF9
#define ip_ti_fac_slow_wf_e85__maf__n 0x2E56
#define ip_ti_fac_slow_wf_ron98__maf__n 0x0C39
#define ip_ti_pvs_cr_ae_e85__n 0x1384
#define ip_ti_pvs_cr_ae_ron98__n 0x0D26
#define ip_ti_pvs_cr_pur_e85__n 0x138C
#define ip_ti_pvs_cr_pur_ron98__n 0x0D2E
#define ip_ti_pvs_e85__pvs__n 0x2D76
#define ip_ti_pvs_ron98__pvs__n 0x0CC6
#define ip_ti_tco_neg_fast_wf_e85__n__tco 0x1304
#define ip_ti_tco_neg_fast_wf_ron98__n__tco 0x0D9E
#define ip_ti_tco_neg_wf_e85__n__tco 0x27FC
#define ip_ti_tco_neg_wf_ron98__n__tco 0x0DDE
#define ip_ti_tco_pos_fast_wf_e85__n__tco 0x1344
#define ip_ti_tco_pos_fast_wf_ron98__n__tco 0x0E1E
#define ip_ti_tco_pos_wf_e85__n__tco 0x02E9
#define ip_ti_tco_pos_wf_ron98__n__tco 0x0E5E
#define ip_ti_tra_fac_e85__tco__tia 0x1394
#define ip_ti_tra_fac_ron98__tco__tia 0x0F0E

BLOCK(0x45CB8, enrichment_45cb8)
{
    return resume_long(0x4653A);
}

BLOCK(0x45CE2, enrichment_45ce2)
{
    if (flags.negative) goto loc_45d10;
    rl4 = blend(table_byte(ip_ti_tco_pos_wf_e85__n__tco, 0x001E), table_byte(ip_ti_tco_pos_wf_ron98__n__tco, 0x001E), (s8)injection_blend);
    r9 = (u16)rl4;
    return resume(0x45D3A);
loc_45d10:
    rl4 = blend(table_byte(ip_ti_tco_neg_wf_e85__n__tco, 0x001E), table_byte(ip_ti_tco_neg_wf_ron98__n__tco, 0x001E), (s8)injection_blend);
}

BLOCK(0x45D64, enrichment_45d64)
{
    if (flags.nonnegative) goto loc_45d92;
    rl4 = blend(table_byte(ip_ti_tco_neg_fast_wf_e85__n__tco, 0x001F), table_byte(ip_ti_tco_neg_fast_wf_ron98__n__tco, 0x001E), (s8)injection_blend);
    r9 = (u16)rl4;
    return resume(0x45DBC);
loc_45d92:
    rl4 = blend(table_byte(ip_ti_tco_pos_fast_wf_e85__n__tco, 0x001F), table_byte(ip_ti_tco_pos_fast_wf_ron98__n__tco, 0x001E), (s8)injection_blend);
}

BLOCK(0x45E26, enrichment_45e26)
{
    if (!opst_puc) return resume(0x45EAA);
    if (!opst_overrun) goto loc_45e42;
    rl4 = blend(c_fac_cor_pu_wf_e85, c_fac_cor_pu_wf_ron98, (s8)injection_blend);
    r9 = (u16)rl4;
    return resume(0x45E54);
loc_45e42:
    rl4 = blend(c_fac_cor_puc_wf_e85, c_fac_cor_puc_wf_ron98, (s8)injection_blend);
    r9 = (u16)rl4;
}

BLOCK(0x45EB6, enrichment_45eb6)
{
    if (flags.nonnegative) goto loc_45ee4;
    rl4 = blend(curve_byte(ip_ti_cr_neg_fast_wf_e85__n, 0x001E), curve_byte(ip_ti_cr_neg_fast_wf_ron98__n, 0x001E), (s8)injection_blend);
    r9 = (u16)rl4;
    goto loc_45f0e;
loc_45ee4:
    rl4 = blend(curve_byte(ip_ti_cr_pos_fast_wf_e85__n, 0x001E), curve_byte(ip_ti_cr_pos_fast_wf_ron98__n, 0x001E), (s8)injection_blend);
    r9 = (u16)rl4;
loc_45f0e:
    if (!opst_idle) return resume(0x45F2C);
    rl4 = blend(c_ti_cr_fast_wf_is_e85, c_ti_cr_fast_wf_is_ron98, (s8)injection_blend);
    r13 = (u16)rl4;
    r12 = r9;
}

BLOCK(0x45F98, enrichment_45f98)
{
    if (flags.negative) return resume(0x45FD4);
    r4 = 0x0800;
    save(r4);
    rl4 = blend(c_ti_cr_slow_wf_e85, c_ti_cr_slow_wf_ron98, (s8)injection_blend);
    r4 = (u16)rl4;
}

BLOCK(0x45FD2, enrichment_45fd2)
{
    return resume(0x4600C);
}

BLOCK(0x45FD4, enrichment_45fd4)
{
    r4 = 0x0800;
    save(r4);
    rl4 = blend(c_ti_cr_neg_slow_wf_e85, c_ti_cr_neg_slow_wf_ron98, (s8)injection_blend);
    r4 = (u16)rl4;
}

BLOCK(0x46046, enrichment_46046)
{
    r12 = 0x095E;
    r13 = 0x001D;
    r14 = (u16)thr;
}

BLOCK(0x46066, enrichment_46066)
{
    rl4 = blend(table_byte(ip_ti_pvs_e85__pvs__n, 0x001E), table_byte(ip_ti_pvs_ron98__pvs__n, 0x001E), (s8)injection_blend);
}

BLOCK(0x460D6, enrichment_460d6)
{
    if (flags.at_most) return resume(0x4611C);
}

BLOCK(0x460E8, enrichment_460e8)
{
    rl4 = blend(curve_byte(ip_ti_pvs_cr_ae_e85__n, 0x001F), curve_byte(ip_ti_pvs_cr_ae_ron98__n, 0x001E), (s8)injection_blend);
    r4 = (u16)rl4;
    r4 <<= 8;
    ram_E372 = r4;
    lv_lam_slow = 0;
    return resume(0x46172);
}

BLOCK(0x46130, enrichment_46130)
{
    if (flags.at_least) return resume(0x46172);
}

BLOCK(0x46142, enrichment_46142)
{
    rl4 = blend(curve_byte(ip_ti_pvs_cr_pur_e85__n, 0x001F), curve_byte(ip_ti_pvs_cr_pur_ron98__n, 0x001E), (s8)injection_blend);
}

BLOCK(0x461BA, enrichment_461ba)
{
    if (flags.negative) return resume(0x46208);
    rl4 = blend(table_byte(ip_ti_fac_fast_wf_e85__maf__n, 0x001E), table_byte(ip_ti_fac_fast_wf_ron98__maf__n, 0x001E), (s8)injection_blend);
}

BLOCK(0x46206, enrichment_46206)
{
    return resume(0x46252);
}

BLOCK(0x46208, enrichment_46208)
{
    rl4 = blend(table_byte(ip_ti_fac_neg_fast_wf_e85__maf__n, 0x001E), table_byte(ip_ti_fac_neg_fast_wf_ron98__maf__n, 0x001E), (s8)injection_blend);
}

BLOCK(0x4625E, enrichment_4625e)
{
    if (flags.negative) return resume(0x462AC);
    rl4 = blend(table_byte(ip_ti_fac_slow_wf_e85__maf__n, 0x001E), table_byte(ip_ti_fac_slow_wf_ron98__maf__n, 0x001E), (s8)injection_blend);
}

BLOCK(0x462AA, enrichment_462aa)
{
    return resume(0x462F6);
}

BLOCK(0x462AC, enrichment_462ac)
{
    rl4 = blend(table_byte(ip_ti_fac_neg_slow_wf_e85__maf__n, 0x001E), table_byte(ip_ti_fac_neg_slow_wf_ron98__maf__n, 0x001E), (s8)injection_blend);
}

BLOCK(0x463B0, enrichment_463b0)
{
    if (flags.equal) return resume_long(0x464C0);
}

BLOCK(0x464C4, enrichment_464c4)
{
    return resume(0x4653A);
}

BLOCK(0x464C6, enrichment_464c6)
{
    ti_slow_wf = ZEROS;
    axis_x_byte(0x098A, 0x001D, (u16)tco);
    r12 = 0x098F;
    r13 = 0x001D;
    r14 = (u16)tia;
    set_x_byte();
    rl4 = blend(table_byte(ip_ti_tra_fac_e85__tco__tia, 0x001F), table_byte(ip_ti_tra_fac_ron98__tco__tia, 0x001E), (s8)injection_blend);
}
