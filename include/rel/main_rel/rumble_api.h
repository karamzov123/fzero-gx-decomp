#ifndef REL_MAIN_REL_RUMBLE_API_H
#define REL_MAIN_REL_RUMBLE_API_H

#include "types.h"

/* rel/main_rel/rumble.c */
void RumbleInit(void);
void RumbleMain(void *context);
void RumbleEnd(void);
void RumbleSetUnlessRetired(int port, void *kind, void *frames);
void RumbleSet(s32 idx, intptr_t kind, intptr_t val);
void RumbleSetEnableMask(u8 value);
u8 RumbleGetEnableMask(void);
void RumbleStopAll(void);

#endif
