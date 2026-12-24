#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <dolphin/os/OSInterrupt.h>

#define MAX_QUEUES 4

typedef struct {
    DVDCommandBlock *next;
    DVDCommandBlock *prev;
} DVDQueue;

static DVDQueue WaitingQueue[MAX_QUEUES];

void __DVDClearWaitingQueue(void) {
    u32 i;
    for (i = 0; i < MAX_QUEUES; i++) {
        DVDCommandBlock *q = (DVDCommandBlock *)&WaitingQueue[i];
        q->next = q;
        q->prev = q;
    }
}

BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock *block) {
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    q = (DVDCommandBlock *)&WaitingQueue[prio];
    q->prev->next = block;
    block->prev = q->prev;
    block->next = q;
    q->prev = block;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

static inline DVDCommandBlock *PopWaitingQueuePrio(s32 prio) {
    DVDCommandBlock *block;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    q = (DVDCommandBlock *)&WaitingQueue[prio];
    block = q->next;
    q->next = block->next;
    block->next->prev = q;
    OSRestoreInterrupts(enabled);
    block->next = NULL;
    block->prev = NULL;
    return block;
}

DVDCommandBlock *__DVDPopWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    for (i = 0; i < MAX_QUEUES; i++) {
        q = (DVDCommandBlock *)&WaitingQueue[i];
        if (q->next != q) {
            OSRestoreInterrupts(enabled);
            return PopWaitingQueuePrio(i);
        }
    }
    OSRestoreInterrupts(enabled);
    return NULL;
}

BOOL __DVDCheckWaitingQueue(void) {
    u32 i;
    BOOL enabled;
    DVDCommandBlock *q;

    enabled = OSDisableInterrupts();
    for (i = 0; i < MAX_QUEUES; i++) {
        q = (DVDCommandBlock *)&WaitingQueue[i];
        if (q->next != q) {
            OSRestoreInterrupts(enabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(enabled);
    return FALSE;
}

BOOL __DVDDequeueWaitingQueue(DVDCommandBlock *block) {
    BOOL enabled;
    DVDCommandBlock *prev;
    DVDCommandBlock *next;

    enabled = OSDisableInterrupts();
    prev = block->prev;
    next = block->next;
    if (prev == NULL || next == NULL) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    prev->next = next;
    next->prev = prev;
    OSRestoreInterrupts(enabled);
    return TRUE;
}
