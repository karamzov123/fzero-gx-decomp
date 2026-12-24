#ifndef DOL_AI_H
#define DOL_AI_H

#include "types.h"

/* dol/ai/ai.c */
void AIInitDMA(uintptr_t addr, u32 length);
void AIStartDMA(void);
void AIStopDMA(void);
void AISetStreamPlayState(u32 state);
void AISetStreamVolLeft(u8 volume);
void AISetStreamVolRight(u8 volume);
void AIInit(u8 *stack);

#endif
