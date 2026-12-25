#include "version.h"
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/types.h>
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSInternal.h"

typedef void (*OSResetCallback)(void);

AT_EXTERN u32 __OSBusClock AT_ADDRESS(FZGX_ADDR___OSBusClock);


OSTime os_reset_hold_down;
OSTime os_reset_hold_up;
BOOL os_reset_last_state;
BOOL os_reset_down;
OSResetCallback os_reset_callback;

void __OSResetSWInterruptHandler(__OSInterrupt interrupt, OSContext *context) {
    OSResetCallback callback;
    os_reset_hold_down = __OSGetSystemTime();
    while (__OSGetSystemTime() - os_reset_hold_down <
               (((100) * (((u32)__OSBusClock / 4) / 125000)) / 8) &&
           !(__PIRegs[0] & 0x00010000)) {
        ;
    }
    if (!(__PIRegs[0] & 0x00010000)) {
        os_reset_last_state = os_reset_down = 1;
        __OSMaskInterrupts((0x80000000u >> 22));
        if (os_reset_callback) {
            callback = os_reset_callback;
            os_reset_callback = ((void *)0);
            callback();
        }
    }
    __PIRegs[0] = 2;
}


/* The PAL SDK reads one bit less of the game choice as the reset delay in minutes. */
#define GAME_CHOICE_MASK VERSION_SELECT(0x3F, 0x1F, 0x3F)

AT_EXTERN u8 GameChoice AT_ADDRESS(FZGX_ADDR_GameChoice);


BOOL OSGetResetButtonState(void) {
    BOOL enabled = OSDisableInterrupts();
    BOOL state;
    OSTime now = __OSGetSystemTime();
    u32 reg = __PIRegs[0];
    if (!(reg & 0x00010000)) {
        if (!os_reset_down) {
            os_reset_down = 1;
            state = os_reset_hold_up ? 1 : 0;
            os_reset_hold_down = now;
        } else {
            state = os_reset_hold_up ||
                            ((((100) * (((__OSBusClock) / 4) / 125000)) / 8) < now - os_reset_hold_down)
                        ? 1
                        : 0;
        }
    } else if (os_reset_down) {
        os_reset_down = 0;
        state = os_reset_last_state;
        if (state) {
            os_reset_hold_up = now;
        } else {
            os_reset_hold_up = 0;
        }
    } else if (os_reset_hold_up && (now - os_reset_hold_up < ((40) * (((__OSBusClock) / 4) / 1000)))) {
        state = 1;
    } else {
        state = 0;
        os_reset_hold_up = 0;
    }
    os_reset_last_state = state;
    if (GameChoice & GAME_CHOICE_MASK) {
        OSTime fire = (GameChoice & GAME_CHOICE_MASK) * 60;
        fire = __OSStartTime + ((fire) * ((__OSBusClock) / 4));
        if (fire < now) {
            now -= fire;
            now = ((now) / ((__OSBusClock) / 4)) / 2;
            if ((now & 1) == 0) {
                state = 1;
            } else {
                state = 0;
            }
        }
    }
    OSRestoreInterrupts(enabled);
    return state;
}

s32 OSGetResetSwitchState(void) {
    return OSGetResetButtonState();
}
