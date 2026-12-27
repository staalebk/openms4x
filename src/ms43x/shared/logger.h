/* Logger fields are offsets into the DS2 reply starting at F74E. */
#include "../blocks/abi.h"

#define packet_00 MEM8(0xF74E)
#define packet_01 MEM8(0xF74F)
#define x_FD2D MEM8(0xFD2D)
#define b_FD42_13 BIT(0xFD42, 13)
#define b_FD2E_3 BIT(0xFD2E, 3)
#define b_FD2E_4 BIT(0xFD2E, 4)
#define b_FD2E_6 BIT(0xFD2E, 6)
#define b_FD9C_7 BIT(0xFD9C, 7)
#define b_FD9C_8 BIT(0xFD9C, 8)
#define b_FD9A_4 BIT(0xFD9A, 4)
#define b_FD9A_5 BIT(0xFD9A, 5)
#define b_FD9E_3 BIT(0xFD9E, 3)
#define b_FD9E_4 BIT(0xFD9E, 4)
#define cruise_on BIT(0xFD18, 1)
#define b_FD1C_9 BIT(0xFD1C, 9)
#define b_FD26_10 BIT(0xFD26, 10)
#define b_FD26_11 BIT(0xFD26, 11)
#define b_FD1E_3 BIT(0xFD1E, 3)
#define packet_02 MEM16(0xF750)
#define vanos_bank_a_state MEM8(0x820D)
#define v_40C6E MEM8(0x8C6E)
#define v_40DDC MEM8(0x8DDC)
#define b_FD2A_3 BIT(0xFD2A, 3)
#define b_FD2A_8 BIT(0xFD2A, 8)
#define b_FDCE_5 BIT(0xFDCE, 5)
#define b_FDCE_6 BIT(0xFDCE, 6)
#define b_FDCE_13 BIT(0xFDCE, 13)
#define flex_fault BIT(0xFDFA, 2)
#define overboost BIT(0xFDFA, 3)
#if MS43X == 2
#define b_FD84_6 BIT(0xFD84, 6)
#define b_FD84_7 BIT(0xFD84, 7)
#define b_FD84_8 BIT(0xFD84, 8)
#endif
#define packet_04 MEM16(0xF752)
#define rpm MEM16(0xE0E4)
#define gear MEM8(0x81AC)
#define packet_06 MEM16(0xF754)
#define log_4047F MEM8(0x847F)
#define packet_08 MEM8(0xF756)
#define v_404C9 MEM8(0x84C9)
#define packet_09 MEM8(0xF757)
#define map_calc MEM16(0x8FD6)
#define packet_0A MEM16(0xF758)
#define v_40432 MEM16(0x8432)
#define packet_0C MEM16(0xF75A)
#define toil MEM8(0x842F)
#define packet_0E MEM8(0xF75C)
#define tco_raw MEM8(0x8439)
#define packet_0F MEM8(0xF75D)
#define tqi_tqr MEM16(0xE038)
#define tq_limit_mode MEM8(0x8023)
#define packet_10 MEM16(0xF75E)
#define nr_ip_maf MEM16(0xE31C)
#define packet_12 MEM16(0xF760)
#define maf MEM16(0xE33A)
#define packet_14 MEM16(0xF762)
#define ram_maf_iga MEM16(0xE32C)
#define packet_16 MEM16(0xF764)
#define maf_ivvt MEM16(0xE328)
#define packet_18 MEM16(0xF766)
#define load_airmass_filt MEM16(0xE320)
#define packet_1A MEM16(0xF768)
#define eng_load MEM16(0xE330)
#define packet_1C MEM16(0xF76A)
#define maf_flow MEM16(0xE32E)
#define packet_1E MEM16(0xF76C)
#define v_40C73 MEM8(0x8C73)
#define packet_20 MEM8(0xF76E)
#define v_40DE1 MEM8(0x8DE1)
#define packet_21 MEM8(0xF76F)
#define v_40C83 MEM8(0x8C83)
#define packet_22 MEM8(0xF770)
#define v_40DF1 MEM8(0x8DF1)
#define packet_23 MEM8(0xF771)
#define ti_ad_add_2 MEM16(0x8DEA)
#define packet_24 MEM16(0xF772)
#define ti_ad_add_1 MEM16(0x8C7C)
#define packet_26 MEM16(0xF774)
#define ti_bank_1 MEM16(0x8DAA)
#define packet_28 MEM16(0xF776)
#define ti_bank_2 MEM16(0x8F18)
#define packet_2A MEM16(0xF778)
#define x_E0FF MEM8(0xE0FF)
#define packet_2C MEM8(0xF77A)
#define x_E15F MEM8(0xE15F)
#define packet_2D MEM8(0xF77B)
#define iga_cyl_1 MEM8(0xFBAB)
#define packet_2E MEM8(0xF77C)
#define x_FBAF MEM8(0xFBAF)
#define packet_2F MEM8(0xF77D)
#define x_FBAD MEM8(0xFBAD)
#define packet_30 MEM8(0xF77E)
#define x_FBB0 MEM8(0xFBB0)
#define packet_31 MEM8(0xF77F)
#define x_FBAC MEM8(0xFBAC)
#define packet_32 MEM8(0xF780)
#define x_FBAE MEM8(0xFBAE)
#define packet_33 MEM8(0xF781)
#define v_403A2 MEM8(0x83A2)
#define packet_34 MEM8(0xF782)
#define iga_knk_2 MEM8(0x83A6)
#define packet_35 MEM8(0xF783)
#define iga_knk_3 MEM8(0x83A4)
#define packet_36 MEM8(0xF784)
#define iga_knk_4 MEM8(0x83A7)
#define packet_37 MEM8(0xF785)
#define iga_knk_5 MEM8(0x83A3)
#define packet_38 MEM8(0xF786)
#define iga_knk_6 MEM8(0x83A5)
#define packet_39 MEM8(0xF787)
#define cam_av_in MEM8(0x8972)
#define packet_3A MEM8(0xF788)
#define cam_av_ex MEM8(0x8AE0)
#define packet_3B MEM8(0xF789)
#define v_40889 MEM8(0x8889)
#define packet_3C MEM8(0xF78A)
#define v_40863 MEM8(0x8863)
#define packet_3D MEM8(0xF78B)
#if MS43X == 1
#define x_E4BE MEM16(0xE4BE)
#define packet_3E MEM16(0xF78C)
#define v_41CF1 MEM8(0x9CF1)
#else
#define x_E651 MEM8(0xE651)
#define packet_3E MEM8(0xF78C)
#define v_41B93 MEM8(0x9B93)
#define packet_3F MEM8(0xF78D)
#define v_41B7B MEM8(0x9B7B)
#endif
#define packet_40 MEM8(0xF78E)
#define vb_adc_raw MEM8(0xFBD5)
#define packet_41 MEM8(0xF78F)
#define fac_ron MEM8(0xE305)
#define packet_42 MEM8(0xF790)
#define ethanol MEM8(0x8487)
#define packet_43 MEM8(0xF791)
#define v_411B9 MEM8(0x91B9)
#define packet_44 MEM8(0xF792)
#define x_E52E MEM16(0xE52E)
#define packet_45 MEM8(0xF793)
#define x_E52C MEM16(0xE52C)
#define packet_46 MEM8(0xF794)
#define adc_v_dtml MEM16(0xE556)
#define packet_47 MEM8(0xF795)
#define adc_v_fuc MEM16(0xE558)
#define packet_48 MEM8(0xF796)
#define adc_v_teg_up_2 MEM16(0xE548)
#define packet_49 MEM8(0xF797)
#define adc_v_teg_down_2 MEM16(0xE54C)
#define packet_4A MEM8(0xF798)

#if MS43X == 1
ROUTINE(0x4467E, build_log_packet)
#else
ROUTINE(0x44686, build_log_packet)
#endif
{
    packet_00 = 0x4D;
    packet_01 = 0xA0;
    {
        reg16 status;
        status.word = (u16)x_FD2D;
        status.b1 |= b_FD42_13;
        status.b2 |= b_FD42_13;
        status.b5 = b_FD2E_3;
        status.b6 = b_FD2E_4;
        status.b7 = b_FD2E_6;
        status.b8 = b_FD9C_7;
        status.b9 = b_FD9C_8;
        status.b10 = b_FD9A_4;
        status.b11 = b_FD9A_5;
        status.b11 |= b_FD9E_3;
        status.b11 |= b_FD9E_4;
        status.b12 = cruise_on;
        status.b13 = b_FD1C_9;
        status.b14 = b_FD26_10;
        status.b14 |= b_FD26_11;
        status.b15 = b_FD1E_3;
        packet_02 = status.word;
    }
    {
        reg16 modes;
        reg16 bank1;
        reg16 bank2;
        modes.word = (u16)vanos_bank_a_state;
        bank1.word = (u16)v_40C6E;
        modes.b2 = bank1.b3;
        bank2.word = (u16)v_40DDC;
        modes.b3 = bank2.b3;
        modes.b4 = b_FD2A_3;
        modes.b5 = b_FD2A_8;
        modes.b6 = b_FDCE_5;
        modes.b7 = b_FDCE_6;
        modes.b8 = b_FDCE_13;
        modes.b9 = flex_fault;
        modes.b10 = overboost;
#if MS43X == 2
        modes.b13 = b_FD84_6;
        modes.b14 = b_FD84_7;
        modes.b15 = b_FD84_8;
#endif
        packet_04 = modes.word;
    }
    {
        reg16 speed;
        reg16 selected;
        speed.word = rpm;
        selected.low = gear;
        speed.b13 = selected.b0;
        speed.b14 = selected.b1;
        speed.b15 = selected.b2;
        packet_06 = speed.word;
    }
    packet_08 = log_4047F;
    packet_09 = v_404C9;
    packet_0A = map_calc;
    packet_0C = v_40432;
    packet_0E = toil;
    packet_0F = tco_raw;
    {
        reg16 torque;
        reg16 mode;
        torque.word = tqi_tqr;
        mode.word = (u16)tq_limit_mode;
        torque.b13 = mode.b0;
        torque.b14 = mode.b1;
        torque.b15 = mode.b2;
        packet_10 = torque.word;
    }
    packet_12 = nr_ip_maf;
    packet_14 = maf;
    packet_16 = ram_maf_iga;
    packet_18 = maf_ivvt;
    packet_1A = load_airmass_filt;
    packet_1C = eng_load;
    packet_1E = maf_flow;
    packet_20 = v_40C73;
    packet_21 = v_40DE1;
    packet_22 = v_40C83;
    packet_23 = v_40DF1;
    packet_24 = ti_ad_add_2;
    packet_26 = ti_ad_add_1;
    packet_28 = ti_bank_1;
    packet_2A = ti_bank_2;
    packet_2C = x_E0FF;
    packet_2D = x_E15F;
    packet_2E = iga_cyl_1;
    packet_2F = x_FBAF;
    packet_30 = x_FBAD;
    packet_31 = x_FBB0;
    packet_32 = x_FBAC;
    packet_33 = x_FBAE;
    packet_34 = v_403A2;
    packet_35 = iga_knk_2;
    packet_36 = iga_knk_3;
    packet_37 = iga_knk_4;
    packet_38 = iga_knk_5;
    packet_39 = iga_knk_6;
    packet_3A = cam_av_in;
    packet_3B = cam_av_ex;
    packet_3C = v_40889;
    packet_3D = v_40863;
    prefer_next(4);
#if MS43X == 1
    packet_3E = x_E4BE;
    packet_40 = v_41CF1;
#else
    packet_3E = x_E651;
    packet_3F = v_41B93;
    packet_40 = v_41B7B;
#endif
    packet_41 = vb_adc_raw;
    packet_42 = fac_ron;
    packet_43 = ethanol;
    packet_44 = v_411B9;
    packet_45 = x_E52E >> 2;
    packet_46 = x_E52C >> 2;
    packet_47 = adc_v_dtml >> 2;
    packet_48 = adc_v_fuc >> 2;
    packet_49 = adc_v_teg_up_2 >> 2;
    packet_4A = adc_v_teg_down_2 >> 2;
    return;
}
