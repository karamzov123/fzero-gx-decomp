#ifndef DOLPHIN_OS_OSARENA_H
#define DOLPHIN_OS_OSARENA_H
#include "types.h"

/* Dolphin SDK arena bounds API (dol/os/OSArena.c). */

void *OSGetArenaHi(void);
void *OSGetArenaLo(void);
void OSSetArenaHi(void *newHi);
void OSSetArenaLo(void *newLo);
/* dol/os/OSArena.c */
void *OSAllocFromArenaHi(u32 size, u32 align);

/* dol/os/OSArena.c */
void *OSAllocFromArenaLo(u32 size, u32 align);

#endif
