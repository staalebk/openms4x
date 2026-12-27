typedef unsigned int u16;
extern bit b_FD78_11;
extern u16 x_E512, x_E514, x_E516, x_E518, x_E51A, x_E51C, x_E312;
extern unsigned int div_u32_u16_sat_words(unsigned int low, unsigned int high, unsigned int count); /* 430069: 0x51480 */
#define sample x_E312

/* Consume only the selected accumulator. The other bank remains live. */
void sample_average(void) /* 430069: 0x16B3A */
{
    if (b_FD78_11) {
        sample = div_u32_u16_sat_words(x_E512, x_E514, x_E51A);
        x_E512 = 0;
        x_E514 = 0;
        x_E51A = 0;
    } else {
        sample = div_u32_u16_sat_words(x_E516, x_E518, x_E51C);
        x_E516 = 0;
        x_E518 = 0;
        x_E51C = 0;
    }
}
