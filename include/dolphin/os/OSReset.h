#ifndef DOLPHIN_OS_OSRESET_H
#define DOLPHIN_OS_OSRESET_H
#include "types.h"
#include <dolphin/types.h>

typedef BOOL (*OSResetFunction)(BOOL final);

typedef struct OSResetFunctionInfo OSResetFunctionInfo;

struct OSResetFunctionInfo {
    OSResetFunction func;
    u32 priority;
    OSResetFunctionInfo *next;
    OSResetFunctionInfo *prev;
};

void OSRegisterResetFunction(OSResetFunctionInfo *func);
/* dol/os/OSReset.c */
void OSResetSystem(int reset, u32 resetCode, int force_menu);

/* dol/os/OSReset.c */
void __OSDoHotReset(s32 reset_code);

#endif
