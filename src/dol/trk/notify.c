#include "dol/trk/ds_error.h"
#include "dol/trk/nub_event.h"
#include "dol/trk/trk_buffer.h"
#include "dol/trk.h"
#include "types.h"

typedef struct TRKBuffer TRKBuffer;


s32 TRKDoNotifyStopped(s32 command) {
    s32 result;
    MessageBufferID reply_id;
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
