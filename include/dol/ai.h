#ifndef DOL_AI_H
#define DOL_AI_H

#include "types.h"

typedef void (*AISCallback)(u32 count);
typedef void (*AIDCallback)();

/* dol/ai/ai.c */
void AIInitDMA(uintptr_t addr, u32 length);
void AIStartDMA(void);
void AIStopDMA(void);
void AISetStreamPlayState(u32 state);
void AISetStreamVolLeft(u8 volume);
void AISetStreamVolRight(u8 volume);
void AIInit(u8 *stack);

/* dol/ai/ai.c */
extern AISCallback __AIS_Callback;
extern AIDCallback __AID_Callback;

#endif
