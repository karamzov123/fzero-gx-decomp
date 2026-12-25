#ifndef GAME_BUTTON_GUIDE_H
#define GAME_BUTTON_GUIDE_H

#include "version.h"

/* sels_disp_button_guide(): the buttons that are explained; PAL has one more in front of GUIDE_ENTER */
#define GUIDE_BIT(n) VERSION_SELECT(0x80000000 >> (n), 0x80000000 >> ((n) >= 4 ? (n) + 1 : (n)), 0x80000000 >> (n))
#define GUIDE_CHANGE_COLOR GUIDE_BIT(0)
#define GUIDE_CANCEL GUIDE_BIT(1)
#define GUIDE_RETURN GUIDE_BIT(2)
#define GUIDE_DELETE GUIDE_BIT(3)
#define GUIDE_ENTER GUIDE_BIT(4)
#define GUIDE_PEN_SIZE GUIDE_BIT(5)
#define GUIDE_ROTATE GUIDE_BIT(6)
#define GUIDE_INVERT GUIDE_BIT(7)
#define GUIDE_LOAD_GHOST GUIDE_BIT(8)
#define GUIDE_SELECT_GHOST GUIDE_BIT(9)
#define GUIDE_HELP GUIDE_BIT(10)
#define GUIDE_SAVE GUIDE_BIT(11)
#define GUIDE_LOAD_GARAGE GUIDE_BIT(12)
#define GUIDE_SELECT_SLOT GUIDE_BIT(13)
#define GUIDE_PEEL_OFF GUIDE_BIT(14)
#if VERSION == VERSION_PAL
#define GUIDE_SAVE_CHANGES 0x8000000
#endif

#endif
