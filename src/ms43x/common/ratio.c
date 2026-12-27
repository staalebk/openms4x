typedef unsigned int u16;

/* Saturating ratio. DIVLU also signals overflow on a zero divisor. */
u16 scale_ratio(u16 a, u16 b, u16 divisor) /* 430069: 0x16B82 */
{
    return __builtin_muldiv_u16_sat(a, b, divisor);
}
