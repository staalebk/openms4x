typedef unsigned char u8;
typedef unsigned int u16;
extern const u16 c_707D0;
extern const u8 c_707D2;
extern u16 i_FDFA;
extern u8 MIL_TIMER, i_FDAE;
extern bit b_FDAE_1;

#define warning_mask c_707D0
#define duration c_707D2
#define warning_flags i_FDFA
#define ticks MIL_TIMER
#define lamp b_FDAE_1
#define lamp_status i_FDAE

u8 mil_warning(void) /* 430069: 0x4B476 */
{
    if (!warning_mask) goto done;
    if (ticks) goto blink;
    if (warning_flags & warning_mask) {
        ticks = duration;
        lamp = 1;
    }
    goto done;
blink:
    if ((u8)(ticks & 8)) lamp = 0;
    else lamp = 1;
    /* SUBB with the C167 ONES register increments to wraparound. */
    ++ticks;
    warning_flags &= 0xfffc;
done:
    return lamp_status;
}
