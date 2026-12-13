#include "types.h"

extern s32 TRKGetFreeBuffer(void *out_a, void *out_b);
extern void TRKTargetAddStopInfo(void *value);
extern void TRKTargetAddExceptionInfo(void *value);
extern s32 TRKRequestSend(void *value, void *out_a, s32 arg2, s32 arg3, s32 arg4);
extern void TRKReleaseBuffer(void *value);

s32 TRKDoNotifyStopped(s32 arg) {
    s32 result;
    void *value_b;
    void *value_c;
    void *value_a;

    result = TRKGetFreeBuffer(&value_c, &value_a);
    if (result == 0) {
        if (result == 0) {
            if (arg == 0x90) {
                TRKTargetAddStopInfo(value_a);
            } else {
                TRKTargetAddExceptionInfo(value_a);
            }
        }
        result = TRKRequestSend(value_a, &value_b, 2, 3, 1);
        if (result == 0) {
            TRKReleaseBuffer(value_b);
        }
        TRKReleaseBuffer(value_c);
    }
    return result;
}
