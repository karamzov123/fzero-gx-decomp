#include "types.h"

typedef struct TRKBuffer TRKBuffer;

extern int TRKGetFreeBuffer(int *id, TRKBuffer **buffer);
extern void TRKTargetAddStopInfo(TRKBuffer *buffer);
extern void TRKTargetAddExceptionInfo(TRKBuffer *buffer);
extern u32 TRKRequestSend(void *request, void *reply_id, int timeout, int retries, BOOL useTimeout);
extern uintptr_t TRKReleaseBuffer(u32 id);

s32 TRKDoNotifyStopped(s32 command) {
    s32 result;
    u32 reply_id;
    int id;
    TRKBuffer *buffer;

    result = TRKGetFreeBuffer(&id, &buffer);
    if (result == 0) {
        if (result == 0) {
            if (command == 0x90) {
                TRKTargetAddStopInfo(buffer);
            } else {
                TRKTargetAddExceptionInfo(buffer);
            }
        }
        result = TRKRequestSend(buffer, &reply_id, 2, 3, 1);
        if (result == 0) {
            TRKReleaseBuffer(reply_id);
        }
        TRKReleaseBuffer(id);
    }
    return result;
}
