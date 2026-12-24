#include "types.h"
#include "dolphin/os/OSContext.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/si.h"

#include "dolphin/SISteering.h"

SISteeringControl si_steering_control[4];
extern u32 si_steering_enabled_bits;

extern OSContext *OSGetCurrentContext(void);
extern void OSClearContext(OSContext *);
extern void OSSetCurrentContext(OSContext *);
extern void __OSReschedule(void);
extern void SISetCommand(s32 chan, u32 command);

u32 __SISteeringTransfer(u32 channel, u32 outputBytes, u32 inputBytes, void (*proc)(s32));
void __SISteeringEnable(u32 channel);

s32 si_steering_disabled;

void DefaultCallback(void) {
}

void ResetProc(s32 chan) {
    SISteeringControl *entry = &si_steering_control[chan];
    if (entry->status == 0 && si_steering_disabled == 0) {
        __SISteeringEnable(chan);
    }
}

static inline s32 SISetCallback(s32 channel, void (*callback)(s32, s32)) {
    SISteeringControl *entry;
    BOOL interrupts;
    s32 result;

    entry = &si_steering_control[channel];
    callback = callback != 0 ? callback : (void (*)(s32, s32))DefaultCallback;
    interrupts = OSDisableInterrupts();
    if (entry->callback != 0) {
        result = -2;
    } else {
        entry->callback = callback;
        result = 0;
    }
    OSRestoreInterrupts(interrupts);
    return result;
}

s32 SIResetSteeringAsync(u32 channel, void (*callback)(s32, s32)) {
    s32 result;
    SISteeringControl *entry;

    entry = &si_steering_control[channel];
    result = SISetCallback(channel, callback);
    if (result != 0) {
        return result;
    }
    entry->output[0] = 0xff;
    return __SISteeringTransfer(channel, 1, 3, ResetProc);
}

void __SISteeringHandler(s32 channel, u32 status, OSContext *interruptedContext) {
    SISteeringControl *entry;
    void (*proc)(s32);
    void (*callback)(s32, s32);
    OSContext context;

    entry = &si_steering_control[channel];
    if (si_steering_disabled == 0) {
        if ((status & 0x8) != 0) {
            entry->status = -1;
        } else if ((status & 0x7) != 0) {
            entry->status = -3;
        } else {
            entry->status = 0;
        }
        if (entry->proc != 0) {
            proc = entry->proc;
            entry->proc = 0;
            proc(channel);
        }
        if (entry->callback != 0) {
            OSClearContext(&context);
            OSSetCurrentContext(&context);
            callback = entry->callback;
            entry->callback = 0;
            callback(channel, entry->status);
            OSClearContext(&context);
            OSSetCurrentContext(interruptedContext);
        }
    }
}

void TypeAndStatusCallback(s32 chan, u32 type) {
    SISteeringControl *entry;

    entry = &si_steering_control[chan];
    if (si_steering_disabled != 0) {
        return;
    }
    if ((type & 0xFFFF0000) == 0x08000000) {
        if (SITransfer(chan, entry->output, entry->outputBytes, entry->input, entry->inputBytes,
                       (SICallback)__SISteeringHandler, 0) != 0) {
            return;
        }
        entry->status = -2;
    } else {
        entry->status = -1;
    }
    if (entry->proc != 0) {
        void (*cb)(s32) = entry->proc;
        entry->proc = 0;
        cb(chan);
    }
    if (entry->callback != 0) {
        OSContext *saved = OSGetCurrentContext();
        void (*cb2)(s32, s32);
        {
            OSContext context;
            OSClearContext(&context);
            OSSetCurrentContext(&context);
            cb2 = entry->callback;
            entry->callback = 0;
            cb2(chan, entry->status);
            OSClearContext(&context);
        }
        OSSetCurrentContext(saved);
        __OSReschedule();
    }
}

u32 __SISteeringTransfer(u32 channel, u32 outputBytes, u32 inputBytes, void (*proc)(s32)) {
    BOOL interrupts;
    SISteeringControl *entry;

    entry = &si_steering_control[channel];
    interrupts = OSDisableInterrupts();
    entry->proc = proc;
    entry->outputBytes = outputBytes;
    entry->inputBytes = inputBytes;
    SIGetTypeAsync(channel, (SITypeAndStatusCallback)TypeAndStatusCallback);
    OSRestoreInterrupts(interrupts);
    return 0;
}

void __SISteeringEnable(u32 channel) {
    u32 bits;
    u32 command;
    u32 response;

    bits = ((u32)0x8000 << 16) >> channel;
    if ((si_steering_enabled_bits & bits) == 0) {
        si_steering_enabled_bits |= bits;
        SIGetResponse(channel, &response);
        command = 0x300000;
        bits = command + 0x680;
        SISetCommand(channel, bits);
        SIEnablePolling(si_steering_enabled_bits);
    }
}
