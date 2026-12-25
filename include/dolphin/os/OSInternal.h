#ifndef DOLPHIN_OS_OSINTERNAL_H
#define DOLPHIN_OS_OSINTERNAL_H

#include "dolphin/os/OSError.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSContext.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/os/OSThread.h"
#include "dolphin/os/OSModule.h"
#include "types.h"

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
    long size;
    u8 pad_C[0x14];
} Cell;
typedef struct HeapDesc {
    long size;
    Cell *free;
    Cell *allocated;
} HeapDesc;

/* dol/os/OS.c */
void __OSFPRInit(void);
void OSInit(void);
void __OSPSInit(void);
u32 __OSGetDIConfig(void);
void OSRegisterVersion(const char *id);
/* dol/os/OSFont.c */
u16 OSGetFontEncode(void);
char *OSGetFontTexel(char *string, void *image, s32 pos, s32 stride, s32 *width);
/* dol/os/OSLink.c */
void OSSetStringTable(const void *table);
BOOL OSLink(OSModuleInfo *newModule, void *bss);
BOOL OSLinkFixed(OSModuleInfo *newModule, void *bss);
/* dol/os/OSMemory.c */
u32 OSGetPhysicalMemSize(void);
u32 OSGetConsoleSimulatedMemSize(void);
/* dol/os/OSMutex.c */
void __OSUnlockAllMutex(OSThread *thread);
/* dol/os/OSReboot.c */
void __OSReboot(u32 resetCode, u32 bootDol);
void OSSetSaveRegion(void *start, void *end);
void OSGetSavedRegion(void **start, void **end);
/* dol/os/OSResetSW.c */
void __OSResetSWInterruptHandler(__OSInterrupt interrupt, OSContext *context);
s32 OSGetResetSwitchState(void);
/* dol/os/heap.c */
int OSCreateSubHeap(void *start, void *end);
void *OSAllocFromHeapFileLine(int heap, u32 size, const char *file, int line);
void OSFreeToHeapFileLine(int heap, void *ptr, const char *file, int line);
long OSResizeAlloc(void *ptr, u32 size);
long OSGetHeapSize(int heap);
long OSGetAllocCellSize(void *ptr);

/* dol/os/OS.c */
extern BOOL __OSInIPL;
extern OSTime __OSStartTime;
extern BOOL __OSIsGcam;
extern void *__OSSavedRegionEnd;
extern void *__OSSavedRegionStart;

/* dol/os/OS.c */
__OSExceptionHandler __OSGetExceptionHandler(__OSException exception);
__OSExceptionHandler __OSSetExceptionHandler(__OSException exception, __OSExceptionHandler handler);

/* dol/os/heap.c */
HeapDesc *OSGetHeapDesc(int heap);

/* dol/os/OS.c */
u32 OSGetConsoleType(void);

#endif
