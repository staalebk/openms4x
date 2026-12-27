typedef unsigned int u16;
typedef unsigned long u32;

/* Saturating ratio. DIVLU also signals overflow on a zero divisor. */
u16 scale_ratio(u16 a, u16 b, u16 divisor) /* 430069: 0x16B82 */
{
    u32 product = (u32)a * b;
    if ((product >> 16) >= divisor) return 65535;
    return product / divisor;
}
