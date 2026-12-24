#ifndef GAME_ROB_MOTION_H
#define GAME_ROB_MOTION_H

#include "game/rob.h"

/* Starts a motion of one slot. Retail's callers outside rob.c convert the number to u16 at the call; rob.c's own
 * calls pass it as an int, and the function truncates it itself. rob.c therefore did not see this prototype and
 * declares its own; do not include this header there. */
#ifdef __MWERKS__
void rob_set_motion(Rob *rob, RobSlot *slot, u16 motion);
#else
void rob_set_motion(Rob *rob, RobSlot *slot, s32 motion);
#endif

#endif  // GAME_ROB_MOTION_H
