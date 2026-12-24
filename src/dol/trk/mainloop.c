#include "dol/trk/nub_event.h"
#include "dol/trk.h"
#include "types.h"


/* --- dol/TRKNubMainLoop.c --- */
typedef int DSError;


typedef int MessageBufferID;

#include "dol/trk/trk_buffer.h"

typedef struct TRKBuffer TRKBuffer;

typedef u32 NubEventID;



extern void *gTRKInputPendingPtr;





BOOL TRKGetNextEvent(TRKEvent *event);

void TRKDestructEvent(TRKEvent *);

s32 TRKTargetInterrupt(TRKEvent *event);



static inline void TRKHandleRequestEvent(TRKEvent *event) {
    TRKBuffer *buffer = TRKGetBuffer(event->msgBufID);
    TRKDispatchMessage(buffer);
}

static inline void TRKHandleSupportEvent(TRKEvent *event) { TRKTargetSupportRequest(); }

static inline void TRKIdle() {
    if (TRKTargetStopped() == 0) {
        TRKTargetContinue();
    }
}

void TRKNubMainLoop(void) {
    TRKEvent event;
    BOOL isShutdownRequested;
    BOOL isNewInput;
    isShutdownRequested = 0;
    isNewInput = 0;
    while (isShutdownRequested == 0) {
        if (TRKGetNextEvent(&event) != 0) {
            isNewInput = 0;
            switch (event.eventType) {
            case NUBEVENT_Null:
                break;
            case NUBEVENT_Request:
                TRKHandleRequestEvent(&event);
                break;
            case NUBEVENT_Shutdown:
                isShutdownRequested = 1;
                break;
            case NUBEVENT_Breakpoint:
            case NUBEVENT_Exception:
                TRKTargetInterrupt(&event);
                break;
            case NUBEVENT_Support:
                TRKHandleSupportEvent(&event);
                break;
            }
            TRKDestructEvent(&event);
            continue;
        }
        if ((isNewInput == 0) || (*(u8 *)gTRKInputPendingPtr != '\0')) {
            isNewInput = 1;
            TRKGetInput();
            continue;
        }
        TRKIdle();
        isNewInput = 0;
    }
}
