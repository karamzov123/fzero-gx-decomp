#include "types.h"
#include "dolphin/os/OSInterrupt.h"

typedef struct AXVPB AXVPB;
struct AXVPB {
    AXVPB *next;
    AXVPB *prev;
    AXVPB *next_callback;
    u32 priority;
    void (*callback)(void *);
    u32 userContext;
    u8 pad_18[0x8];
    u32 depop;
    u8 pad_24[0x122];
    u16 pbState;
};

static AXVPB *__AXStackHead[32];
static AXVPB *__AXStackTail[32];
AXVPB *__AXCallbackStack;
extern void __AXSetPBDefault(AXVPB *);

AXVPB *__AXPopCallbackStack(void);
void __AXRemoveFromStack(AXVPB *voice);
void __AXPushFreeStack(AXVPB *voice);

AXVPB *__AXGetStackHead(u32 priority) {
    return __AXStackHead[priority];
}

void __AXServiceCallbackStack(void) {
    AXVPB *node;

    node = __AXPopCallbackStack();
    while (node != 0) {
        if (node->priority != 0) {
            if (node->callback != 0) {
                node->callback(node);
            }
            __AXRemoveFromStack(node);
            __AXPushFreeStack(node);
        }
        node = __AXPopCallbackStack();
    }
}

void __AXAllocInit(void) {
    u32 i;

    __AXCallbackStack = 0;
    for (i = 0; i < 32; i++) {
        __AXStackHead[i] = __AXStackTail[i] = 0;
    }
}

void __AXAllocQuit(void) {
    u32 i;

    __AXCallbackStack = 0;
    for (i = 0; i < 32; i++) {
        __AXStackHead[i] = __AXStackTail[i] = 0;
    }
}

void __AXPushFreeStack(AXVPB *voice) {
    voice->next = __AXStackHead[0];
    __AXStackHead[0] = voice;
    voice->priority = 0;
}

void __AXPushCallbackStack(AXVPB *voice) {
    voice->next_callback = __AXCallbackStack;
    __AXCallbackStack = voice;
}

AXVPB *__AXPopCallbackStack(void) {
    AXVPB *voice = __AXCallbackStack;

    if (voice != 0) {
        __AXCallbackStack = voice->next_callback;
    }
    return voice;
}

void __AXRemoveFromStack(AXVPB *voice) {
    u32 i = voice->priority;
    AXVPB *head = __AXStackHead[i];
    AXVPB *tail = __AXStackTail[i];

    if (head == tail) {
        __AXStackHead[i] = __AXStackTail[i] = 0;
    } else if (voice == head) {
        __AXStackHead[i] = voice->next;
        __AXStackHead[i]->prev = 0;
    } else if (voice == tail) {
        __AXStackTail[i] = voice->prev;
        __AXStackTail[i]->next = 0;
    } else {
        head = voice->prev;
        tail = voice->next;
        head->next = tail;
        tail->prev = head;
    }
}

void AXFreeVoice(AXVPB *voice) {
    BOOL interrupts;
    AXVPB *head;
    interrupts = OSDisableInterrupts();
    __AXRemoveFromStack(voice);
    if (voice->pbState == 1) {
        voice->depop = 1;
    }
    __AXSetPBDefault(voice);
    head = __AXStackHead[0];
    voice->next = head;
    __AXStackHead[0] = voice;
    voice->priority = 0;
    OSRestoreInterrupts(interrupts);
}

static inline AXVPB *__AXPopFreeStack(void) {
    AXVPB *voice;

    voice = __AXStackHead[0];
    if (voice) {
        __AXStackHead[0] = voice->next;
    }
    return voice;
}

static inline void __AXPushStackHead(AXVPB *voice, u32 priority) {
    voice->next = __AXStackHead[priority];
    voice->prev = 0;
    if (voice->next) {
        __AXStackHead[priority]->prev = voice;
        __AXStackHead[priority] = voice;
    } else {
        __AXStackTail[priority] = voice;
        __AXStackHead[priority] = voice;
    }
    voice->priority = priority;
}

static inline AXVPB *__AXPopStackFromBottom(u32 priority) {
    AXVPB *voice = 0;

    if (__AXStackHead[priority]) {
        if (__AXStackHead[priority] == __AXStackTail[priority]) {
            voice = __AXStackHead[priority];
            __AXStackHead[priority] = __AXStackTail[priority] = 0;
        } else if (__AXStackTail[priority]) {
            voice = __AXStackTail[priority];
            __AXStackTail[priority] = voice->prev;
            __AXStackTail[priority]->next = 0;
        }
    }
    return voice;
}

void *AXAcquireVoice(u32 priority, void (*callback)(void *), u32 user_context) {
    u32 interrupts;
    AXVPB *voice;
    u32 i;

    interrupts = OSDisableInterrupts();
    voice = __AXPopFreeStack();
    if (voice == 0) {
        for (i = 1; i < priority; i++) {
            voice = __AXPopStackFromBottom(i);
            if (voice) {
                if (voice->pbState == 1) {
                    voice->depop = 1;
                }
                if (voice->callback != 0) {
                    voice->callback(voice);
                }
                break;
            }
        }
    }
    if (voice) {
        __AXPushStackHead(voice, priority);
        voice->callback = callback;
        voice->userContext = user_context;
        __AXSetPBDefault(voice);
    }
    OSRestoreInterrupts(interrupts);
    return voice;
}

void AXSetVoicePriority(AXVPB *voice, u32 priority) {
    BOOL interrupts;
    AXVPB **slot;

    interrupts = OSDisableInterrupts();
    __AXRemoveFromStack(voice);
    slot = &__AXStackHead[priority];
    voice->next = *slot;
    voice->prev = 0;
    if (voice->next != 0) {
        (*slot)->prev = voice;
        *slot = voice;
    } else {
        __AXStackTail[priority] = voice;
        *slot = voice;
    }
    voice->priority = priority;
    OSRestoreInterrupts(interrupts);
}
