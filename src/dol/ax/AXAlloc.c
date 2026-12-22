#include "types.h"
#include "dolphin/os/OSInterrupt.h"

typedef struct AXVPBNode AXVPBNode;
struct AXVPBNode {
    AXVPBNode *next;
    AXVPBNode *prev;
    u32 unk_8;
    u32 index;
    u32 unk_10;
    u32 unk_14;
    u8 pad_18[0x8];
    u32 unk_20;
    u8 pad_24[0x122];
    u16 unk_146;
};

struct AXAllocBlock {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;
};

static AXVPBNode *__AXStackHead[32];
static AXVPBNode *__AXStackTail[32];
uintptr_t lbl_801A6AB8;
extern void __AXSetPBDefault(AXVPBNode *);

uintptr_t __AXPopCallbackStack(void);
uintptr_t __AXRemoveFromStack(AXVPBNode *arg0);
void __AXPushFreeStack(AXVPBNode *arg0);

uintptr_t __AXGetStackHead(u32 index) {
    return (uintptr_t)__AXStackHead[index];
}

void __AXServiceCallbackStack(void) {
    AXVPBNode *node;

    node = (AXVPBNode *)__AXPopCallbackStack();
    while (node != 0) {
        if (node->index != 0) {
            if (node->unk_10 != 0) {
                ((void (*)(AXVPBNode *))node->unk_10)(node);
            }
            __AXRemoveFromStack(node);
            __AXPushFreeStack(node);
        }
        node = (AXVPBNode *)__AXPopCallbackStack();
    }
}

void __AXAllocInit(void) {
    struct AXAllocBlock *tail = (struct AXAllocBlock *)__AXStackTail;
    struct AXAllocBlock *head = (struct AXAllocBlock *)__AXStackHead;
    u32 i;

    lbl_801A6AB8 = 0;
    for (i = 0; i < 2; i++) {
        tail[i].unk_0 = 0;
        head[i].unk_0 = 0;
        tail[i].unk_4 = 0;
        head[i].unk_4 = 0;
        tail[i].unk_8 = 0;
        head[i].unk_8 = 0;
        tail[i].unk_C = 0;
        head[i].unk_C = 0;
        tail[i].unk_10 = 0;
        head[i].unk_10 = 0;
        tail[i].unk_14 = 0;
        head[i].unk_14 = 0;
        tail[i].unk_18 = 0;
        head[i].unk_18 = 0;
        tail[i].unk_1C = 0;
        head[i].unk_1C = 0;
        tail[i].unk_20 = 0;
        head[i].unk_20 = 0;
        tail[i].unk_24 = 0;
        head[i].unk_24 = 0;
        tail[i].unk_28 = 0;
        head[i].unk_28 = 0;
        tail[i].unk_2C = 0;
        head[i].unk_2C = 0;
        tail[i].unk_30 = 0;
        head[i].unk_30 = 0;
        tail[i].unk_34 = 0;
        head[i].unk_34 = 0;
        tail[i].unk_38 = 0;
        head[i].unk_38 = 0;
        tail[i].unk_3C = 0;
        head[i].unk_3C = 0;
    }
}

void __AXAllocQuit(void) {
    struct AXAllocBlock *tail = (struct AXAllocBlock *)__AXStackTail;
    struct AXAllocBlock *head = (struct AXAllocBlock *)__AXStackHead;
    u32 i;

    lbl_801A6AB8 = 0;
    for (i = 0; i < 2; i++) {
        tail[i].unk_0 = 0;
        head[i].unk_0 = 0;
        tail[i].unk_4 = 0;
        head[i].unk_4 = 0;
        tail[i].unk_8 = 0;
        head[i].unk_8 = 0;
        tail[i].unk_C = 0;
        head[i].unk_C = 0;
        tail[i].unk_10 = 0;
        head[i].unk_10 = 0;
        tail[i].unk_14 = 0;
        head[i].unk_14 = 0;
        tail[i].unk_18 = 0;
        head[i].unk_18 = 0;
        tail[i].unk_1C = 0;
        head[i].unk_1C = 0;
        tail[i].unk_20 = 0;
        head[i].unk_20 = 0;
        tail[i].unk_24 = 0;
        head[i].unk_24 = 0;
        tail[i].unk_28 = 0;
        head[i].unk_28 = 0;
        tail[i].unk_2C = 0;
        head[i].unk_2C = 0;
        tail[i].unk_30 = 0;
        head[i].unk_30 = 0;
        tail[i].unk_34 = 0;
        head[i].unk_34 = 0;
        tail[i].unk_38 = 0;
        head[i].unk_38 = 0;
        tail[i].unk_3C = 0;
        head[i].unk_3C = 0;
    }
}

void __AXPushFreeStack(AXVPBNode *arg0) {
    arg0->next = __AXStackHead[0];
    __AXStackHead[0] = arg0;
    arg0->index = 0;
}

void __AXPushCallbackStack(AXVPBNode *arg0) {
    arg0->unk_8 = lbl_801A6AB8;
    lbl_801A6AB8 = (uintptr_t)arg0;
}

uintptr_t __AXPopCallbackStack(void) {
    uintptr_t ptr;

    ptr = lbl_801A6AB8;
    if (ptr == 0) {
        return ptr;
    }
    lbl_801A6AB8 = *(u32 *)(ptr + 8);
    return ptr;
}

uintptr_t __AXRemoveFromStack(AXVPBNode *arg0) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;

    v0 = arg0->index;
    v1 = *(u32 *)(((u8 *)&__AXStackHead + (v0 << 2)));
    v2 = *(u32 *)(((u8 *)&__AXStackTail + (v0 << 2)));
    if (v1 == v2) {
        *(u32 *)((u8 *)((u8 *)&__AXStackTail + (v0 << 2)) + 0) = 0;
        *(u32 *)((u8 *)((u8 *)&__AXStackHead + (v0 << 2)) + 0) = 0;
        return (uintptr_t)arg0;
    }
    if ((uintptr_t)arg0 == v1) {
        v3 = *(u32 *)(arg0);
        *(u32 *)((u8 *)((u8 *)&__AXStackHead + (v0 << 2)) + 0) = v3;
        v3 = *(u32 *)(((u8 *)&__AXStackHead + (v0 << 2)));
        *(u32 *)((u8 *)v3 + 4) = 0;
        return v3;
    }
    if ((uintptr_t)arg0 == v2) {
        v3 = *(u32 *)((u8 *)arg0 + 4);
        *(u32 *)((u8 *)((u8 *)&__AXStackTail + (v0 << 2)) + 0) = v3;
        v3 = *(u32 *)(((u8 *)&__AXStackTail + (v0 << 2)));
        *(u32 *)((u8 *)v3 + 0) = 0;
        return v3;
    }
    v4 = *(u32 *)((u8 *)arg0 + 4);
    arg0 = (AXVPBNode *)*(u32 *)(arg0);
    *(u32 *)((u8 *)v4 + 0) = (u32)arg0;
    *(u32 *)((u8 *)arg0 + 4) = v4;
    return (uintptr_t)arg0;
}

void AXFreeVoice(AXVPBNode *arg0) {
    BOOL v0;
    AXVPBNode *v1;
    v0 = OSDisableInterrupts();
    __AXRemoveFromStack(arg0);
    if (arg0->unk_146 == 1) {
        arg0->unk_20 = 1;
    }
    __AXSetPBDefault(arg0);
    v1 = __AXStackHead[0];
    arg0->next = v1;
    __AXStackHead[0] = arg0;
    arg0->index = 0;
    OSRestoreInterrupts(v0);
}

static inline AXVPBNode *__AXPopFreeStack(void) {
    AXVPBNode *voice;

    voice = __AXStackHead[0];
    if (voice) {
        __AXStackHead[0] = voice->next;
    }
    return voice;
}

static inline void __AXPushStackHead(AXVPBNode *voice, u32 priority) {
    voice->next = __AXStackHead[priority];
    voice->prev = 0;
    if (voice->next) {
        __AXStackHead[priority]->prev = voice;
        __AXStackHead[priority] = voice;
    } else {
        __AXStackTail[priority] = voice;
        __AXStackHead[priority] = voice;
    }
    voice->index = priority;
}

static inline AXVPBNode *__AXPopStackFromBottom(u32 priority) {
    AXVPBNode *voice = 0;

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

uintptr_t AXAcquireVoice(u32 priority, u32 callback, u32 user_context) {
    u32 interrupts;
    AXVPBNode *voice;
    u32 i;

    interrupts = OSDisableInterrupts();
    voice = __AXPopFreeStack();
    if (voice == 0) {
        for (i = 1; i < priority; i++) {
            voice = __AXPopStackFromBottom(i);
            if (voice) {
                if (voice->unk_146 == 1) {
                    voice->unk_20 = 1;
                }
                if (voice->unk_10 != 0) {
                    ((void (*)(AXVPBNode *))voice->unk_10)(voice);
                }
                break;
            }
        }
    }
    if (voice) {
        __AXPushStackHead(voice, priority);
        voice->unk_10 = callback;
        voice->unk_14 = user_context;
        __AXSetPBDefault(voice);
    }
    OSRestoreInterrupts(interrupts);
    return (uintptr_t)voice;
}

void AXSetVoicePriority(AXVPBNode *arg0, u32 arg1) {
    BOOL v0;
    AXVPBNode **slot;

    v0 = OSDisableInterrupts();
    __AXRemoveFromStack(arg0);
    slot = &__AXStackHead[arg1];
    arg0->next = *slot;
    arg0->prev = 0;
    if (arg0->next != 0) {
        (*slot)->prev = arg0;
        *slot = arg0;
    } else {
        __AXStackTail[arg1] = arg0;
        *slot = arg0;
    }
    arg0->index = arg1;
    OSRestoreInterrupts(v0);
}
