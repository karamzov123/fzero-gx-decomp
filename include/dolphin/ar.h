#ifndef DOLPHIN_AR_H
#define DOLPHIN_AR_H

#include "types.h"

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

#endif
