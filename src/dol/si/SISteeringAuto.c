#include "types.h"
#include "dolphin/os/OSInterrupt.h"

/* --- dol/SIReadSteering.c --- */
#include "dolphin/SISteering.h"
extern s32 SIIsChanBusy(u32);
extern u32 SIGetStatus(u32);
extern s32 SIGetResponse(u32, void *);
extern u32 SIDisablePolling(u32);

struct SIResponse {
    u32 input_high;
    u32 input_low;
};

struct SIOutput {
    u16 buttons;
    u8 data[6];
    s8 status;
};

u32 si_steering_enabled_bits;
uintptr_t si_steering_sampling_callback;

u32 SIReadSteering(u32 channel, struct SIOutput *response) {
    u32 interrupts;
    u32 mask;
    SISteeringControl *entry;
    struct SIResponse si_response;
    s32 status;

    interrupts = OSDisableInterrupts();
    entry = &si_steering_control[channel];
    mask = 0x80000000 >> channel;

    if (SIIsChanBusy(channel) != 0) {
        entry->status = -2;
    } else if ((si_steering_enabled_bits & mask) == 0) {
        entry->status = -1;
    } else if ((SIGetStatus(channel) & 8) != 0) {
        SIGetResponse(channel, &si_response);
        SIDisablePolling(mask);
        si_steering_enabled_bits &= ~mask;
        entry->status = -1;
    } else if (SIGetResponse(channel, &si_response) == 0 ||
               (si_response.input_high & 0x80000000) != 0) {
        entry->status = -3;
    } else {
        entry->status = 0;
        if (response != 0) {
            response->buttons = (si_response.input_high >> 16);
            response->data[0] = (si_response.input_high >> 8);
            response->data[1] = (u8)si_response.input_high - 0x80;
            response->data[2] = (si_response.input_low >> 24);
            response->data[3] = (si_response.input_low >> 16);
            response->data[4] = (si_response.input_low >> 8);
            response->data[5] = si_response.input_low;
        }
    }

    if (response != 0) {
        response->status = entry->status;
    }
    status = entry->status;
    OSRestoreInterrupts(interrupts);
    return status;
}

/* --- dol/SamplingHandler.c --- */
/* --- dol/SamplingHandler.c --- */
extern void OSClearContext(void *);

void SamplingHandler(u32 unused, void *context) {
    u8 local_context[0x2c8];

    if (si_steering_sampling_callback != 0) {
        OSClearContext(local_context);
        OSSetCurrentContext((OSContext *)local_context);
        ((void (*)(void))si_steering_sampling_callback)();
        OSClearContext(local_context);
        OSSetCurrentContext(context);
    }
}

/* --- dol/PADSetSamplingCallback.c --- */
/* --- dol/PADSetSamplingCallback.c --- */
extern BOOL SIRegisterPollingHandler(void (*)(s16, void *));
extern BOOL SIUnregisterPollingHandler(void (*)(s16, void *));

uintptr_t SISetSteeringSamplingCallback(uintptr_t callback) {
    uintptr_t previous;
    previous = si_steering_sampling_callback;
    si_steering_sampling_callback = callback;
    if (callback != 0) {
    SIRegisterPollingHandler((void (*)(s16, void *))SamplingHandler);
    } else {
    SIUnregisterPollingHandler((void (*)(s16, void *))SamplingHandler);
    }
    return previous;
}

/* --- dol/SIControlSteering.c --- */
extern void SISetCommand(u32 channel, u32 command);
extern void SITransferCommands(void);

void SIControlSteering(u32 channel, u32 command, s32 repeat) {
    u32 state;
    u32 value;
    u32 mask;

    mask = command & 0x600;
    if (repeat <= -0x80) {
        value = 0;
    } else if (repeat >= 0x80) {
        value = 0x100;
    } else {
        value = repeat + 0x80;
    }
    value |= mask;
    value &= 0x7ff;

    state = OSDisableInterrupts();
    if (si_steering_enabled_bits & (0x80000000u >> channel)) {
        value |= 0x300000;
        SISetCommand(channel, value);
        SITransferCommands();
    }
    OSRestoreInterrupts(state);
}
