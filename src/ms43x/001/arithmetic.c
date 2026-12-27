typedef unsigned int u16;
typedef signed int s16;
typedef signed long s32;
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

/* Detect signed overflow before interpreting the wrapped result. */
s16 boost_add(s16 a, s16 b) /* 430069: 0x4461A */
{
    s16 sum = (u16)a + (u16)b;
    if (((a ^ sum) & (b ^ sum)) < 0) {
        if (sum < 0) return 32767;
        return -32768;
    }
    return sum;
}

/* Preserve the X001 low-word shift exactly, including its direction. */
u16 boost_scale(s16 a, s16 b) /* 430069: 0x44630 */
{
    s32 product = (s32)a * b;
    s16 hi = (s16)(product >> 16);
    u16 lo = (u16)product;
    u16 magnitude = hi < 0 ? -hi : hi;
    if (magnitude & 0xf000) {
        if (hi < 0) return 0x8000;
        return 0x7fff;
    }
    return ((u16)hi << 3) | (lo << 15);
}
