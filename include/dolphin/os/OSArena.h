#ifndef DOLPHIN_OS_OSARENA_H
#define DOLPHIN_OS_OSARENA_H

/* Dolphin SDK arena bounds API (dol/os/OSArena.c). */

void *OSGetArenaHi(void);
void *OSGetArenaLo(void);
void OSSetArenaHi(void *newHi);
void OSSetArenaLo(void *newLo);

#endif
