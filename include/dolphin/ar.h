#ifndef DOLPHIN_AR_H
#define DOLPHIN_AR_H

#include "types.h"
#include "version.h"

typedef void (*ARCallback)(void);

/* ARAM DMA request queue (ARQ), Dolphin SDK names. */
#ifndef FZGX_TYPEDEF_ARQRequest
#define FZGX_TYPEDEF_ARQRequest
typedef void (*ARQCallback)(uintptr_t pointerToARQRequest);

typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    uintptr_t source;
    uintptr_t dest;
    u32 length;
    ARQCallback callback;
} ARQRequest;
#endif
/* dol/ar/ar.c */
u32 ARGetDMAStatus(void);
void ARStartDMA(u32 type, uintptr_t mainmem_addr, u32 aram_addr, u32 length);
u32 ARAlloc(u32 value);
u32 ARFree(u32 *length);
u32 ARInit(u32 *stack_index_addr, u32 num_entries);
#if VERSION == VERSION_PAL
void __ARClearInterrupt(void);
#endif
u16 __ARGetInterruptStatus(void);
/* dol/ar/arq.c */
void ARQInit(void);
void ARQPostRequest(
    ARQRequest *request, u32 owner, u32 type, u32 priority, uintptr_t source, uintptr_t dest, u32 length, ARQCallback callback);
void ARQSetChunkSize(u32 size);
u32 ARQGetChunkSize(void);

/* dol/ar/ar.c */
ARCallback ARRegisterDMACallback(ARCallback callback);

#endif
