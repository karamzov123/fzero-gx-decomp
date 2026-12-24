#include <dolphin/os/OSInterrupt.h>
#include "types.h"

extern void OSRegisterVersion(const char *id);
extern void ARRegisterDMACallback(void (*)(void));
#ifdef VERSION_GFZP01
const char *__ARQVersion = "<< Dolphin SDK - ARQ\trelease build: Apr 17 2003 12:33:56 (0x2301) >>";
#else
const char *__ARQVersion = "<< Dolphin SDK - ARQ\trelease build: Sep  5 2002 05:34:29 (0x2301) >>";
#endif
struct ARQRequest;

typedef void (*ARQCallback)(uintptr_t pointerToARQRequest);

typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    ARQCallback callback;
} ARQRequest;

void ARStartDMA(u32 type, uintptr_t mainmem_addr, u32 aram_addr, u32 length);

s32 __ARQ_init_flag;
u32 __ARQChunkSize;
ARQCallback __ARQCallbackLo;
ARQCallback __ARQCallbackHi;
ARQRequest *__ARQRequestPendingLo;
ARQRequest *__ARQRequestPendingHi;
struct ARQRequest *__ARQRequestTailLo;
ARQRequest *__ARQRequestQueueLo;
struct ARQRequest *__ARQRequestTailHi;
ARQRequest *__ARQRequestQueueHi;

void __ARQServiceQueueLo(void) {
    if ((__ARQRequestPendingLo == 0) && (__ARQRequestQueueLo)) {
        __ARQRequestPendingLo = __ARQRequestQueueLo;
        __ARQRequestQueueLo = __ARQRequestQueueLo->next;
    }
    if (__ARQRequestPendingLo) {
        if (__ARQRequestPendingLo->length <= __ARQChunkSize) {
            if (__ARQRequestPendingLo->type == 0x00)
                ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->source, __ARQRequestPendingLo->dest,
                           __ARQRequestPendingLo->length);
            else
                ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->dest, __ARQRequestPendingLo->source,
                           __ARQRequestPendingLo->length);
            __ARQCallbackLo = __ARQRequestPendingLo->callback;
        } else {
            if (__ARQRequestPendingLo->type == 0x00)
                ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->source, __ARQRequestPendingLo->dest,
                           __ARQChunkSize);
            else
                ARStartDMA(__ARQRequestPendingLo->type, __ARQRequestPendingLo->dest, __ARQRequestPendingLo->source,
                           __ARQChunkSize);
        }
        __ARQRequestPendingLo->length -= __ARQChunkSize;
        __ARQRequestPendingLo->source += __ARQChunkSize;
        __ARQRequestPendingLo->dest += __ARQChunkSize;
    }
}

// __ARQCallbackHack: empty in retail (single blr).
void __ARQCallbackHack(void) {
}

void ARStartDMA(u32 type, uintptr_t mainmem_addr, u32 aram_addr, u32 length);

static inline void __ARQPopTaskQueueHi(void);

void __ARQServiceQueueLo(void);

static inline void __ARQPopTaskQueueHi(void) {
    if (__ARQRequestQueueHi) {
        if (__ARQRequestQueueHi->type == 0x00) {
            ARStartDMA(__ARQRequestQueueHi->type, __ARQRequestQueueHi->source, __ARQRequestQueueHi->dest,
                       __ARQRequestQueueHi->length);
        } else {
            ARStartDMA(__ARQRequestQueueHi->type, __ARQRequestQueueHi->dest, __ARQRequestQueueHi->source,
                       __ARQRequestQueueHi->length);
        }
        __ARQCallbackHi = __ARQRequestQueueHi->callback;
        __ARQRequestPendingHi = __ARQRequestQueueHi;
        __ARQRequestQueueHi = __ARQRequestQueueHi->next;
    }
}

void __ARQInterruptServiceRoutine(void) {
    if (__ARQCallbackHi) {
        (*__ARQCallbackHi)((uintptr_t)__ARQRequestPendingHi);
        __ARQRequestPendingHi = 0;
        __ARQCallbackHi = 0;
    } else if (__ARQCallbackLo) {
        (*__ARQCallbackLo)((uintptr_t)__ARQRequestPendingLo);
        __ARQRequestPendingLo = 0;
        __ARQCallbackLo = 0;
    }
    __ARQPopTaskQueueHi();
    if (__ARQRequestPendingHi == 0)
        __ARQServiceQueueLo();
}

void ARQInit(void) {
    if (__ARQ_init_flag != 1) {
        OSRegisterVersion(__ARQVersion);
        __ARQRequestQueueLo = 0;
        __ARQRequestQueueHi = 0;
        __ARQChunkSize = 4096;
        ARRegisterDMACallback(__ARQInterruptServiceRoutine);
        __ARQRequestPendingHi = 0;
        __ARQRequestPendingLo = 0;
        __ARQCallbackHi = 0;
        __ARQCallbackLo = 0;
        __ARQ_init_flag = 1;
    }
}
void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, uintptr_t source, uintptr_t dest,
                 u32 length, ARQCallback callback) {
    BOOL enabled;
    request->next = 0;
    request->owner = owner;
    request->type = type;
    request->source = source;
    request->dest = dest;
    request->length = length;
    if (callback) {
        request->callback = callback;
    } else {
        request->callback = (ARQCallback)&__ARQCallbackHack;
    }
    enabled = OSDisableInterrupts();
    switch (priority) {
    case 0:
        if (__ARQRequestQueueLo) {
            __ARQRequestTailLo->next = request;
        } else {
            __ARQRequestQueueLo = request;
        }
        __ARQRequestTailLo = request;
        break;
    case 1:
        if (__ARQRequestQueueHi) {
            __ARQRequestTailHi->next = request;
        } else {
            __ARQRequestQueueHi = request;
        }
        __ARQRequestTailHi = request;
        break;
    }
    if ((__ARQRequestPendingHi == 0) && (__ARQRequestPendingLo == 0)) {
        __ARQPopTaskQueueHi();
        if (__ARQRequestPendingHi == 0) {
            __ARQServiceQueueLo();
        }
    }
    OSRestoreInterrupts(enabled);
}

void ARQSetChunkSize(u32 size) {
    if ((size & 0x1F) != 0) {
        __ARQChunkSize = size + (32 - (size & 0x1F));
        return;
    }
    __ARQChunkSize = size;
}

u32 ARQGetChunkSize(void) {
    return __ARQChunkSize;
}
