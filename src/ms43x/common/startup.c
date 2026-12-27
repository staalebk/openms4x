extern unsigned int x_E402;
extern bit b_FD80_13, b_FD34_0, b_FD34_2;
extern void immo_cutout_flags_update(void); /* 430069: 0x2FCE4 */

void ms43x_startup_flags(void) /* 430069: 0x1F41A */
{
    x_E402 = 0;
    b_FD80_13 = 0;
    b_FD34_0 = 0;
    immo_cutout_flags_update();
    b_FD34_2 = 1;
}
