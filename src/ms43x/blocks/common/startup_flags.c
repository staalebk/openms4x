/* Fixed entries for startup_flags. */
#include "../abi.h"

#define flag_FD34_0 BIT(0xFD34, 0)
#define flag_FD34_2 BIT(0xFD34, 2)
#define flag_FD80_13 BIT(0xFD80, 13)
#define immo_cutout_flags_update() call(0x2FCE4)
#define ram_E402 MEM16(0xE402)

BLOCK(0x1F41A, startup_flags_1f41a)
{
    ram_E402 = ZEROS;
    flag_FD80_13 = 0;
    flag_FD34_0 = 0;
    immo_cutout_flags_update();
    flag_FD34_2 = 1;
    return;
}
