#include "dol/trk/ds_error.h"
#include "dol/trk/nub_event.h"
#include "dol/trk.h"
#include "dol/trk_memory.h"



typedef int MessageBufferID;
typedef u32 NubEventID;


typedef struct TRKEventQueue {
    int mutex;
    int count;
    int next;
    TRKEvent events[2];
    NubEventID eventID;
} TRKEventQueue;

TRKEventQueue gTRKEventQueue __attribute__((aligned(8)));


static inline void TRKCopyEvent(TRKEvent *dstEvent, const TRKEvent *srcEvent) {
    TRK_memcpy(dstEvent, srcEvent, sizeof(TRKEvent));
}

DSError TRKInitializeEventQueue(void) {
    TRKInitializeMutex(&gTRKEventQueue);
    TRKAcquireMutex(&gTRKEventQueue);
    gTRKEventQueue.count = 0;
    gTRKEventQueue.next = 0;
    gTRKEventQueue.eventID = 0x100;
    TRKReleaseMutex(&gTRKEventQueue);
    return DS_NoError;
}

BOOL TRKGetNextEvent(TRKEvent *event) {
    BOOL status = 0;
    TRKAcquireMutex(&gTRKEventQueue);
    if (0 < gTRKEventQueue.count) {
        TRKCopyEvent(event, &gTRKEventQueue.events[gTRKEventQueue.next]);
        gTRKEventQueue.count--;
        gTRKEventQueue.next++;
        if (gTRKEventQueue.next == 2)
            gTRKEventQueue.next = 0;
        status = 1;
    }
    TRKReleaseMutex(&gTRKEventQueue);
    return status;
}

DSError TRKPostEvent(TRKEvent *event) {
    DSError ret = DS_NoError;
    int nextEventID;
    TRKAcquireMutex(&gTRKEventQueue);
    if (gTRKEventQueue.count == 2) {
        ret = DS_EventQueueFull;
    } else {
        nextEventID = (gTRKEventQueue.next + gTRKEventQueue.count) % 2;
        TRKCopyEvent(&gTRKEventQueue.events[nextEventID], event);
        gTRKEventQueue.events[nextEventID].eventID = gTRKEventQueue.eventID;
        gTRKEventQueue.eventID++;
        if (gTRKEventQueue.eventID < 0x100)
            gTRKEventQueue.eventID = 0x100;
        gTRKEventQueue.count++;
    }
    TRKReleaseMutex(&gTRKEventQueue);
    return ret;
}

void TRKConstructEvent(TRKEvent *event, NubEventType type) {
    event->eventType = type;
    event->eventID = 0;
    event->msgBufID = -1;
}

void TRKDestructEvent(TRKEvent *event) {
    TRKReleaseBuffer(event->msgBufID);
}
