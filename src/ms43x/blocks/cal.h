#ifndef MS43X_BLOCK_CAL_H
#define MS43X_BLOCK_CAL_H
#include "../shared/cal.h"

/* Fixed entries sometimes set up only one register of a far argument.
 * Keep the page and offset tied to the same descriptor as the C calls. */
#define CAL_OFFSET(p) ((p) & 0xFFFFUL)
#define CAL_PAGE(p)   ((p) >> 16)
#define tab_axis_x_u16(p, value) invoke(0x50114, CAL_OFFSET(p), CAL_PAGE(p), value)
#define tab_axis_y_u16(p, value) invoke(0x500B6, CAL_OFFSET(p), CAL_PAGE(p), value)
#define tab_map_u8(p)            invoke(0x5029A, CAL_OFFSET(p), CAL_PAGE(p))
#define tab_curve_u8(p)          invoke(0x50262, CAL_OFFSET(p), CAL_PAGE(p))
#define tab_curve_u16(p)         invoke(0x5022A, CAL_OFFSET(p), CAL_PAGE(p))
#endif
