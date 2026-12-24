#include "types.h"
#include "dolphin/vi.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/reset.h"

extern s32 memcard_is_writing(void);
extern void LGExit(void);
extern void (*av_frame_set_timeout_callback(void (*callback)(void)))(void);
extern void av_frame_wait_draw_done(void);
extern void av_frame_show_buffer(void);
extern void OSSetSaveRegion(void *start, void *end);
extern void memcard_recover_tmp_file(void);
extern void RumbleStopAll(void);
extern void sound_scene_end(void);
extern void sound_system_shutdown(void);
extern void OSResetSystem(int reset, u32 reset_code, int force);
extern u8 game_reset_saved_data[4];
extern int OSGetResetSwitchState(void);
extern int prog_is_question_open(void);
extern int disc_error_is_in_poll_callback(void);
extern int prog_is_question_restarting(void);
extern void prog_restart_question(void);

ResetState reset_state;

u8 mdlload_model_count;

/* fzgx:begin reset_exec */
#define RESET_AREA ((u8 *)((u32)0x8070 << 16))

// Completes an accepted reset request and transfers control to the reset system.
void reset_exec(void) {
    ResetState *state = &reset_state;
    int result;
    void *callback;

    if (state->requested != 0 || state->other_reset_request != 0) {
        result = memcard_is_writing();
        if (result == 0 && state->started == 0) {
            state->started = 1;
            VIWaitForRetrace();
            VISetBlack(1);
            callback = state->callback;
            if (callback != 0) {
                result = ((int (*)(void))callback)();
                if (result == 0) {
                    return;
                }
            }
            memcard_recover_tmp_file();
            RumbleStopAll();
            LGExit();
            sound_scene_end();
            sound_system_shutdown();
            av_frame_set_timeout_callback(0);
            av_frame_wait_draw_done();
            av_frame_show_buffer();
            OSSetSaveRegion(RESET_AREA, RESET_AREA + 0x20);
            memset(RESET_AREA, 0, 0x20);
            memcpy(RESET_AREA, game_reset_saved_data, 4);
            state->requested = 0;
            OSResetSystem(0, state->reset_code, 0);
            OSPanic("reset.c", VERSION_SELECT(0x76, 0x76, 0xAC), "NANDEYANEN!\077\n");
        }
    }
}
/* fzgx:end reset_exec */

/* fzgx:begin reset_check */
void reset_check(u16 *data) {
    u16 *entry;
    ResetState *state = &reset_state;
    int i;

    if (state->switch_pressed == 1 && OSGetResetSwitchState() == 0) {
        state->hold_frames = 0xff;
        state->reset_code = 2;
    } else {
        state->reset_code = 1;
    }

    if (OSGetResetSwitchState() != 0) {
        state->switch_pressed = 1;
    }

    if (state->hold_frames > 30.0) {
        state->requested = 1;
    }

    entry = data;
    for (i = 0; i < 4; i++) {
        if ((*entry & 0x1600) == 0x1600) {
            state->hold_frames++;
            break;
        }
        entry += 6;
    }

    if (i == 4) {
        state->hold_frames = 0;
    }

#if VERSION != VERSION_JPN
    if (state->requested != 0 &&
        prog_is_question_open() != 0 &&
        disc_error_is_in_poll_callback() == 0) {
        state->requested = 0;
        state->switch_pressed = 0;
        state->hold_frames = 0;
        if (prog_is_question_restarting() == 0) {
            prog_restart_question();
        }
    }
#endif
}
/* fzgx:end reset_check */

/* fzgx:begin reset_force */
#define RESET_AREA ((u8 *)((u32)0x8070 << 16))

void reset_force(void) {
    ResetState *state = &reset_state;
    int result;
    void *callback;

    state->requested = 1;
    result = memcard_is_writing();
    if (result == 0 && state->started == 0) {
        state->started = 1;
        VIWaitForRetrace();
        VISetBlack(1);
        callback = state->callback;
        if (callback != 0) {
            result = ((int (*)(void))callback)();
            if (result == 0) {
                return;
            }
        }
        memcard_recover_tmp_file();
        RumbleStopAll();
        LGExit();
        sound_scene_end();
        sound_system_shutdown();
        av_frame_set_timeout_callback(0);
        av_frame_wait_draw_done();
        av_frame_show_buffer();
        OSSetSaveRegion(RESET_AREA, RESET_AREA + 0x20);
        memset(RESET_AREA, 0, 0x20);
        memcpy(RESET_AREA, game_reset_saved_data, 4);
        state->requested = 0;
        OSResetSystem(0, state->reset_code, 0);
        OSPanic("reset.c", VERSION_SELECT(0x76, 0x76, 0xAC), "NANDEYANEN!\077\n");
    }
}
/* fzgx:end reset_force */

/* fzgx:begin reset_is_requested */
s32 reset_is_requested(void) {
    return reset_state.requested;
}
/* fzgx:end reset_is_requested */
