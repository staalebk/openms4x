typedef unsigned int u16;
extern bit b_FD78_11;
extern u16 x_E512, x_E514, x_E516, x_E518, x_E51A, x_E51C, x_E312;
extern u16 f_51480(u16 low, u16 high, u16 count);
#define average f_51480
#define sample x_E312

/* Consume only the selected accumulator. The other bank remains live. */
void sample_average(void) /* 430069: 0x16B3A */
{
    if (b_FD78_11) {
        sample = average(x_E512, x_E514, x_E51A);
        x_E512 = 0;
        x_E514 = 0;
        x_E51A = 0;
    } else {
        sample = average(x_E516, x_E518, x_E51C);
        x_E516 = 0;
        x_E518 = 0;
        x_E51C = 0;
    }
}
