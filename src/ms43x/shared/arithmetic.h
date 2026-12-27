typedef unsigned int u16;
typedef signed int s16;
extern volatile u16 ONES_FF1E, ZEROS_FF1C;

/* The calibration has a bias of 128. Both inputs arrive zero-extended. */
u16 rpm_with_offset(u16 rpm, u16 offset) /* 430069: 0x3BCEC */
{
    u16 result = rpm;
    offset -= 128;
    result += offset;
    if (result >= 0x8000) goto negative;
    if (result <= 255) goto done;
    result = (unsigned char)ONES_FF1E;
    goto done;
negative:
    result = (unsigned char)ZEROS_FF1C;
done:
    return result;
}

/* ADD exposes signed overflow and the direction of saturation. */
s16 boost_add(s16 a, s16 b)
{
    return __builtin_add_sat16(a, b);
}

/* Saturate if abs(high product) >= 4096. Otherwise combine high << 3
 * with the shifted low word. Preserve X001's unusual left shift. */
u16 boost_scale(s16 a, s16 b)
{
#if MS43X == 1
    return __builtin_product_shl(a, b, 3, 15);
#else
    return __builtin_product_shr(a, b, 3, 13);
#endif
}
