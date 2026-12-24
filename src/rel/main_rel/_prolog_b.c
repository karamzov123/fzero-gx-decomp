/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way) */
#include "types.h"
#include "game/save_data.h"
#include "game/pad_state.h"
#include "dol/mem_util.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/heap.h"
#include "game/flag_bit.h"




typedef struct PADStatusRawView {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} PADStatusRawView;

struct PadAxesView {
    s8 stickX; s8 stickY; s8 substickX; s8 substickY;
    u8 triggerLeft; u8 triggerRight; u8 analogA; u8 analogB;
};

extern void force_effect_init_wheel(s32 id, s32 index);
extern void force_effect_remove_wheel(s32 index);
extern void reset_check(void *);
extern void PADRead(void *);
extern u32 SIProbe(s32 chan);
extern s32 LGOpen(s32 index, u32 *out);
extern void LGRead(void *);
extern BOOL PADRecalibrate(u32 mask);
extern int PADReset(u32 mask);
extern s32 game_is_paused(void);
extern u8 pad_get_controller_kind(u32 port);
extern u32 pad_calc_pressure(u16 *state, s8 *values, u32 flags);
extern s8 pad_calc_signed_axis(u16 *state, struct PadAxesView *axes, u32 binding, s8 previous);
extern void force_effect_init();
extern void pad_poll_raw(PADStatusRawView *pads);
extern void PADClamp(PADStatus *pads);
extern void pad_update_analog_bits(u8 *values, u32 flags, u16 *result);
extern s32 game_is_replay_enabled(void);
extern void pad_update_controls(PadAxes *axes);
extern void replay_update_input(PadControl *controls, u8 *newly, u8 *previous);
extern void pad_update_repeat(void);
extern s32 reset_is_requested(void);


/* Owned .rodata, .data, .bss for _prolog_b.c */
const StickPoint pad_default_stick_gate[8] = {
    { 108, 0 }, { 108, 108 }, { 0, 108 }, { -108, 108 },
    { -108, 0 }, { -108, -108 }, { 0, -108 }, { 108, -108 },
};

const PadConfig pad_default_config = {
    0x0010, 0x0004, 0x0020, 0x8000, 0x00200000, 0x00100000, 0x80000000, 0x80000000, 0x00000800,
};

u8 main_replay_event_str_overtake[12] __attribute__((aligned(8))) = {
    0x4FU, 0x56U, 0x45U, 0x52U, 0x54U, 0x41U, 0x4BU, 0x45U, 0x00U, 0x00U, 0x00U, 0x00U
};
char main_replay_event_str_jump[5] __attribute__((aligned(4))) = "JUMP";
char main_replay_event_str_enemyhit[9] __attribute__((aligned(4))) = "ENEMYHIT";
char main_replay_event_str_wallhit[8] __attribute__((aligned(8))) = "WALLHIT";
char main_replay_event_str_sidebyside[11] __attribute__((aligned(8))) = "SIDEBYSIDE";
char main_replay_event_str_start[6] __attribute__((aligned(4))) = "START";
char main_replay_event_str_goal[5] __attribute__((aligned(4))) = "GOAL";
struct {
    u8 *names[8];
    u32 pad[6];
} main_replay_event_names __attribute__((aligned(8))) = {
    {
    (u8 *)&main_replay_event_str_overtake,
    (u8 *)&main_replay_event_str_jump,
    (u8 *)&main_replay_event_str_enemyhit,
    (u8 *)&main_replay_event_str_wallhit,
    (u8 *)&main_replay_event_str_sidebyside,
    (u8 *)&main_replay_event_str_start,
    (u8 *)&main_replay_event_str_goal,
    (u8 *)"LAP",
    },
    {0},
};

StickPoint pad_main_stick_gates[4][8] __attribute__((aligned(8))) = {
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
};
StickPoint pad_sub_stick_gates[4][8] = {
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
    { { 75, 0 }, { 53, 53 }, { 0, 75 }, { -53, 53 }, { -75, 0 }, { -53, -53 }, { 0, -75 }, { 53, -53 } },
};
StickRange pad_main_stick_dead_zones[4] __attribute__((aligned(8))) = { { 8, 8 }, { 8, 8 }, { 8, 8 }, { 8, 8 } };
StickRange pad_sub_stick_dead_zones[4] = { { 8, 8 }, { 8, 8 }, { 8, 8 }, { 8, 8 } };
StickRange pad_axis_max_ranges[4] __attribute__((aligned(8))) = { { 0x78, 0x78 }, { 0x78, 0x78 }, { 0x78, 0x78 }, { 0x78, 0x78 } };
StickRange pad_axis_dead_zones[4] __attribute__((aligned(8))) = { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } };
u8 pad_wheel_steering_settings[4] __attribute__((aligned(8))) = { 1, 1, 1, 1 };
u8 pad_polled_since_retrace __attribute__((aligned(4))) = 1;
u32 pad_wheel_handles[4] __attribute__((aligned(8))) = { 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU };
u8 pad_controller_kinds[8] __attribute__((aligned(8))) = { 1, 1, 1, 1, 0, 0, 0, 0 };


u32 pad_reset_bits __attribute__((aligned(8))) = 0;
u32 pad_recalibrate_bits = 0;
u32 pad_si_types[4] __attribute__((aligned(8)));
u16 pad_retrace_pending_buttons[4] __attribute__((aligned(8)));
PADStatus pad_raw_status[4];
PADStatus pad_status[4] __attribute__((aligned(8)));
GamePad pad_buttons[4];
PadPortAxes pad_axes[4];
PadControl pad_controls[4];
PadConfig pad_configs[4][3] __attribute__((aligned(8)));
PadAxisValues pad_axis_values[4];
PadAnalog pad_analog[4];
u8 pad_new_requests[4] __attribute__((aligned(8)));
static u8 pad_button_repeat_timers[4][13];
static u8 pad_axis_repeat_timers[4][12];
static u8 pad_axis_repeat_levels[4][12];
GamePad pad_any_buttons __attribute__((aligned(8)));
static u8 pad_reset_skip_polls;
u8 pad_wheel_steering_on[8] __attribute__((aligned(8)));


extern const struct PrologUnusedFloatView {
    f32 unused_float;
} prolog_unused_float;


typedef struct PadSrc {
    u16 button;
    u8 flags;
    u8 wheel;
    u8 accel;
    u8 brake;
    u8 combined;
    u8 left_paddle;
    u8 right_paddle;
    s8 err;
} PadSrc;


#define resetBits pad_reset_bits
#define recalBits pad_recalibrate_bits
#define siType pad_si_types
#define pending_buttons pad_retrace_pending_buttons
#define padPolledSinceRetrace pad_polled_since_retrace

/* layout primer: touches the .bss objects in retail order */

void pad_poll_raw(PADStatusRawView *pads) {
    s32 i;
    u32 r;
    u32 chan;
    u32 bits;
    u32 t;
    PADStatusRawView old[4];
    PadSrc src[4];
    u32 lab_t2;

    mem_util_copy(old, pads, sizeof(old));
    PADRead(pads);

    for (i = 0; i < 4; i++) {
        siType[i] = SIProbe(i);
        switch (siType[i]) {
        case 0x08000000:
            if (pad_wheel_handles[i] == -1) {
                LGOpen(i, &pad_wheel_handles[i]);
                force_effect_init_wheel(pad_wheel_handles[i], i);
                pad_controller_kinds[i] = 0;
            }
            break;
        case 0x09000000:
        case 0x88000000:
        case 0x8B100000:
            if (pad_controller_kinds[i] != 1) {
                pad_controller_kinds[i] = 1;
            }
            break;
        case 0x80:
        case 0x8:
        default:
            if (pad_controller_kinds[i] != 0) {
                if (pad_wheel_handles[i] != -1) {
                    force_effect_remove_wheel(i);
                    pad_wheel_handles[i] = -1;
                }
                pad_controller_kinds[i] = 0;
            }
            break;
        }
    }

    if (pad_wheel_handles[0] != -1 || pad_wheel_handles[1] != -1 || pad_wheel_handles[2] != -1 || pad_wheel_handles[3] != -1) {
        LGRead(src);
        for (i = 0; i < 4; i++) {
            if (src[i].err != -1) {
                if (src[i].flags & 8) {
                    pad_controller_kinds[i] = 3;
                } else {
                    pad_controller_kinds[i] = 2;
                }
                pads[i].button = src[i].button;
                pads[i].stickX = src[i].wheel;
                pads[i].stickY = 0;
                pads[i].substickX = 0;
                pads[i].substickY = 0;
                pads[i].triggerLeft = src[i].left_paddle;
                pads[i].triggerRight = src[i].right_paddle;
                if (src[i].flags & 8) {
                    pads[i].analogA = 0.392156869f * src[i].accel;
                    pads[i].analogB = 0.392156869f * src[i].brake;
                } else {
                    pads[i].analogA = 0;
                    pads[i].analogB = 0;
                }
                pads[i].err = 0;
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (pads[i].err == -3) {
            if (old[i].err) {
                mem_util_set(&pads[i], 0, 12);
            } else {
                lab_t2 = 12;
                mem_util_copy(&pads[i], &old[i], lab_t2);
            }
        }
    }

    padPolledSinceRetrace = 1;
    for (i = 0; i < 4; i++) {
        pads[i].button |= pending_buttons[i];
        pending_buttons[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (pads[i].err == -1) {
            resetBits |= 0x80000000 >> i;
        }
    }

    if (recalBits != 0) {
        bits = recalBits;
        while (bits != 0) {
            chan = PPC_CNTLZW(bits);
            if (pads[chan].err) {
                recalBits &= ~(0x80000000 >> chan);
            }
            bits &= ~(0x80000000 >> chan);
        }
        if (recalBits != 0) {
            r = PADRecalibrate(recalBits);
            t = (s32)(-r | r) >> 31;
            r = resetBits | recalBits;
            recalBits = 0;
            resetBits = r & ~t;
        }
    }

    if (resetBits != 0) {
        if (PADReset(resetBits)) {
            recalBits = resetBits;
        }
        resetBits = 0;
    }

    reset_check(pads);
}

/* Ideal octagonal gate of the control stick. */

void pad_clamp_stick_gate(s8 *outX, s8 *outY, StickPoint *gate, StickRange *dz) {
    s32 i;
    for (i = 0; i < 8; i++) {
        f32 inv;
        f32 s;
        f32 t;
        s32 j = (i == 7) ? 0 : i + 1;
        f32 x0 = gate[i].x;
        f32 y0 = gate[i].y;
        f32 x1 = gate[j].x;
        f32 y1 = gate[j].y;
        f32 det = x0 * y1 - x1 * y0;
        s32 n;
        s32 neg;
        s32 q;
        s32 c;
        s32 sign;
        if (PPC_FABS(det) < 1.1920928955078125e-07) {
            continue;
        }
        inv = 1.0f / det;
        s = inv * (y1 * *outX - x1 * *outY);
        t = inv * (-y0 * *outX + x0 * *outY);
        if (s < 0.0f || t < 0.0f) {
            continue;
        }
        n = s * pad_default_stick_gate[i].x + t * pad_default_stick_gate[j].x;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz->x) * 100) / (100 - dz->x);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outX = sign * c;
        n = s * pad_default_stick_gate[i].y + t * pad_default_stick_gate[j].y;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz->y) * 100) / (100 - dz->y);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outY = sign * c;
        return;
    }
}

#define CLAMP(x, l, h) (((x) < (l)) ? (l) : (((x) > (h)) ? (h) : (x)))

s8 pad_clamp_axis(s8 axis, u8 *max, u8 *dead) {
    s32 val;
    s32 diff;
    BOOL is_neg;
    u32 total;
    s32 res;

    if (axis == 0) {
        return 0;
    }

    if (axis < 0) {
        val = CLAMP(axis, -max[1], 0);
        if (val >= -dead[1]) {
            return 0;
        }
        diff = PPC_ABS(val) - dead[1];
        is_neg = TRUE;
        total = max[1] - dead[1];
    } else {
        val = CLAMP(axis, 0, max[0]);
        if (val <= dead[0]) {
            return 0;
        }
        diff = val - dead[0];
        is_neg = FALSE;
        total = max[0] - dead[0];
    }

    res = (s8)((diff * 100.0f) / total);
    if (is_neg) {
        res = -res;
    }
    return res;
}

void pad_update_analog_bits(u8 *values, u32 flags, u16 *result) {
    u8 stick_x;
    u8 stick_y;
    s32 analog_first;
    s32 analog_second;
    u32 mask;
    s32 limit;

    *result = 0;
    mask = flags & 0xffff;

    stick_x = values[2];
    stick_y = values[3];
    limit = (flags & 1) ? -15 : -20;
    if ((s8)stick_x < limit) {
        *result |= 1;
    }

    limit = ((mask >> 1) & 1) ? 15 : 20;
    if ((s8)stick_x > limit) {
        *result |= 2;
    }

    limit = ((mask >> 2) & 1) ? -15 : -20;
    if ((s8)stick_y < limit) {
        *result |= 4;
    }

    limit = ((mask >> 3) & 1) ? 15 : 20;
    if ((s8)stick_y > limit) {
        *result |= 8;
    }

    stick_x = values[4];
    stick_y = values[5];
    limit = ((mask >> 4) & 1) ? -15 : -20;
    if ((s8)stick_x < limit) {
        *result |= 16;
    }

    limit = ((mask >> 5) & 1) ? 15 : 20;
    if ((s8)stick_x > limit) {
        *result |= 32;
    }

    limit = ((mask >> 6) & 1) ? -15 : -20;
    if ((s8)stick_y < limit) {
        *result |= 64;
    }

    limit = ((mask >> 7) & 1) ? 15 : 20;
    if ((s8)stick_y > limit) {
        *result |= 128;
    }

    analog_first = values[6];
    analog_second = values[7];
    limit = ((mask >> 8) & 1) ? 40 : 80;
    if (analog_first > limit) {
        *result |= 256;
    }

    limit = ((mask >> 9) & 1) ? 40 : 80;
    if (analog_second > limit) {
        *result |= 512;
    }

    analog_first = values[8];
    analog_second = values[9];
    limit = ((mask >> 10) & 1) ? 70 : 90;
    if (analog_first > limit) {
        *result |= 1024;
    }

    limit = ((mask >> 11) & 1) ? 70 : 90;
    if (analog_second > limit) {
        *result |= 2048;
    }
}

u32 pad_calc_pressure(u16 *state, s8 *values, u32 flags) {
    u32 result;
    u32 selected;

    if (flags >> 31) {
        return 0;
    }
    if ((*state & flags & 0xf7f) != 0) {
        return 100;
    }
    selected = flags & 0x00fff000;
    if (selected == 0) {
        return 0;
    }

    result = 0;
    if ((selected >> 12) & 1) {
        if (values[0] < 0 && (u8)result < -values[0]) {
            result = (u8)-values[0];
        }
    }
    if ((selected >> 13) & 1) {
        if (values[0] > 0 && (u8)result < values[0]) {
            result = (u8)values[0];
        }
    }
    if ((selected >> 14) & 1) {
        if (values[1] < 0 && (u8)result < -values[1]) {
            result = (u8)-values[1];
        }
    }
    if ((selected >> 15) & 1) {
        if (values[1] > 0 && (u8)result < values[1]) {
            result = (u8)values[1];
        }
    }
    if ((selected >> 16) & 1) {
        if (values[2] < 0 && (u8)result < -values[2]) {
            result = (u8)-values[2];
        }
    }
    if ((selected >> 17) & 1) {
        if (values[2] > 0 && (u8)result < values[2]) {
            result = (u8)values[2];
        }
    }
    if ((selected >> 18) & 1) {
        if (values[3] < 0 && (u8)result < -values[3]) {
            result = (u8)-values[3];
        }
    }
    if ((selected >> 19) & 1) {
        if (values[3] > 0 && (u8)result < values[3]) {
            result = (u8)values[3];
        }
    }
    if ((selected >> 20) & 1) {
        u32 value = (u8)values[4];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 21) & 1) {
        u32 value = (u8)values[5];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 22) & 1) {
        u32 value = (u8)values[6];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 23) & 1) {
        u32 value = (u8)values[7];
        if ((u8)result < value) {
            result = value;
        }
    }
    return result;
}

#ifndef GAME_MAIN_REL__PROLOG_TYPES_H
#define GAME_MAIN_REL__PROLOG_TYPES_H

#endif  // GAME_MAIN_REL__PROLOG_TYPES_H


const u8 pad_signed_axis_button_bits[8] = { 0x1F, 0x1E, 0x1D, 0x1C, 0x16, 0x17, 0x14, 0x15 };

s8 pad_calc_signed_axis(u16 *state, struct PadAxesView *axes, u32 binding, s8 previous) {
    u32 binding_bits = (u16)binding;
    s8 result = 0;
    u8 *bit_pair;
    u16 buttons;
    u32 button_bits;
    u32 bit_index;
    s32 sum;
    if ((binding >> 15) & 1) return 0;
    button_bits = binding_bits & 15;
    if (button_bits) {
        buttons = *state;
        bit_index = PPC_CNTLZW(button_bits);
        while (button_bits != 0) {
            bit_pair = (u8 *)&pad_signed_axis_button_bits[(31-bit_index)*2];
            if (BIT_TEST_MSB(buttons, bit_pair[0])) result -= 25;
            if (BIT_TEST_MSB(buttons, bit_pair[1])) result += 25;
            button_bits &= ~(0x80000000U >> bit_index);
            bit_index = PPC_CNTLZW(button_bits);
        }
    }
    if (result != 0) {
        sum = previous + result;
        result = (sum < -100) ? -100 : ((sum > 100) ? 100 : sum);
    }
    binding_bits = binding & 0x3f0;
    if (!binding_bits) return result;
    if ((binding_bits >> 4) & 1) { if (result < PPC_ABS(axes->stickX)) result = axes->stickX; }
    if ((binding_bits >> 5) & 1) { if (result < PPC_ABS(axes->stickY)) result = axes->stickY; }
    if ((binding_bits >> 6) & 1) { if (result < PPC_ABS(axes->substickX)) result = axes->substickX; }
    if ((binding_bits >> 7) & 1) { if (result < PPC_ABS(axes->substickY)) result = axes->substickY; }
    if ((binding_bits >> 8) & 1) { if (result < PPC_ABS(axes->triggerRight - axes->triggerLeft)) result = axes->triggerRight - axes->triggerLeft; }
    if ((binding_bits >> 9) & 1) { s32 diff = axes->analogA - axes->analogB; if (result < PPC_ABS(diff)) result = diff; }
    return result;
}


#define CLAMP(x, l, h) (((x) < (l)) ? (l) : (((x) > (h)) ? (h) : (x)))

struct PadAxesView;

/* Buttons per action: kind, then the bits of the rlwnm shift. */

static const u8 pad_action_buttons[10][3] = {
    { 1, 0x1F, 0x1E }, { 1, 0x1D, 0x1C }, { 1, 0x16, 0x17 }, { 1, 0x14, 0x15 }, { 0, 0x1F, 0x1E },
    { 0, 0x1D, 0x1C }, { 0, 0x1B, 0x1A }, { 0, 0x19, 0x18 }, { 0, 0x17, 0x16 }, { 0, 0x14, 0x15 },
};


/* REVIEW NOTE: pad_update_buttons, is_pressed, pad_update_analog and pad_update_replay are inferred. Retail inlines
   them, so only their code and the order in which they first use the .bss arrays and the 0.1 constant survive. */

/* per port: the button words and the stick bytes */
static void pad_update_buttons(void) {
    PADStatus *pad;
    GamePad *buttons;
    PadPortAxes *stick;
    u32 port;

    pad_poll_raw((PADStatusRawView *)pad_raw_status);
    mem_util_copy(pad_status, pad_raw_status, sizeof(pad_status));
    PADClamp(pad_raw_status);

    pad = pad_raw_status;
    buttons = pad_buttons;
    stick = pad_axes;
    for (port = 0; port < 4; port++) {
        buttons->prev = buttons->held;
        buttons->held.buttons = pad->button;
        buttons->pressed.buttons = buttons->held.buttons & ~buttons->prev.buttons;
        buttons->released.buttons = buttons->prev.buttons & ~buttons->held.buttons;
        pad_update_analog_bits((u8 *)pad, buttons->prev.analog, &buttons->held.analog);
        stick->prev = stick->held;
        buttons->pressed.analog = buttons->held.analog & ~buttons->prev.analog;
        buttons->released.analog = buttons->prev.analog & ~buttons->held.analog;
        stick->held.stickX = pad->stickX;
        stick->held.stickY = pad->stickY;
        stick->held.substickX = pad->substickX;
        stick->held.substickY = pad->substickY;
        stick->held.triggerLeft = pad->triggerLeft;
        stick->held.triggerRight = pad->triggerRight;
        stick->held.analogA = pad->analogA;
        stick->held.analogB = pad->analogB;
        pad++;
        buttons++;
        stick++;
    }
}

static inline s8 clamp_wheel_axis(s8 axis, StickRange *max, StickRange *dead) {
    s32 val;
    s32 diff;
    BOOL is_neg;
    u32 total;
    s32 res;

    if (axis == 0) {
        return 0;
    }

    if (axis < 0) {
        val = CLAMP(axis, -max->y, 0);
        if (val >= -dead->y) {
            return 0;
        }
        diff = PPC_ABS(val) - dead->y;
        is_neg = TRUE;
        total = max->y - dead->y;
    } else {
        val = CLAMP(axis, 0, max->x);
        if (val <= dead->x) {
            return 0;
        }
        diff = val - dead->x;
        is_neg = FALSE;
        total = max->x - dead->x;
    }

    res = (s8)((diff * 100.0f) / total);
    if (is_neg) {
        res = -res;
    }
    return res;
}

static inline void stick_to_gate(s8 *outX, s8 *outY, StickPoint *gate, StickRange *dz) {
    s32 i;
    for (i = 0; i < 8; i++) {
        f32 inv;
        f32 s;
        f32 t;
        s32 j = (i == 7) ? 0 : i + 1;
        f32 x0 = gate[i].x;
        f32 y0 = gate[i].y;
        f32 x1 = gate[j].x;
        f32 y1 = gate[j].y;
        f32 det = x0 * y1 - x1 * y0;
        s32 n;
        s32 neg;
        s32 q;
        s32 c;
        s32 sign;
        if (PPC_FABS(det) < 1.1920928955078125e-07) {
            continue;
        }
        inv = 1.0f / det;
        s = inv * (y1 * *outX - x1 * *outY);
        t = inv * (-y0 * *outX + x0 * *outY);
        if (s < 0.0f || t < 0.0f) {
            continue;
        }
        n = s * pad_default_stick_gate[i].x + t * pad_default_stick_gate[j].x;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz->x) * 100) / (100 - dz->x);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outX = sign * c;
        n = s * pad_default_stick_gate[i].y + t * pad_default_stick_gate[j].y;
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz->y) * 100) / (100 - dz->y);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outY = sign * c;
        return;
    }
}

static inline BOOL button_held(u16 *state, u32 flags) {
    u32 selected;
    u16 analog;
    BOOL held;

    if (flags >> 31) {
        return FALSE;
    }
    if ((state[0] & flags & 0xf7f) != 0) {
        held = TRUE;
    } else {
        selected = flags & 0x00fff000;
        analog = state[1];
        if (selected == 0) {
            held = FALSE;
        } else if (analog & (selected >> 12)) {
            held = TRUE;
        } else {
            held = FALSE;
        }
    }
    return held;
}

static inline s32 button_direction(u16 *state, u16 flags) {
    const u8 *e;
    u16 v;
    u32 bits;
    u32 n;
    s32 dir = 0;

    if ((flags >> 15) & 1) {
        return 0;
    }
    bits = flags;
    n = PPC_CNTLZW(bits);
    while (bits != 0) {
        e = pad_action_buttons[31 - n];
        if (e[0] == 0) {
            v = state[1];
        } else {
            v = state[0];
        }
        if (BIT_TEST_MSB(v, e[1])) {
            dir--;
        }
        if (BIT_TEST_MSB(v, e[2])) {
            dir++;
        }
        bits &= ~(0x80000000 >> n);
        n = PPC_CNTLZW(bits);
    }
    if (dir < 0) {
        return -1;
    }
    if (dir > 0) {
        return 1;
    }
    return 0;
}

static BOOL is_pressed(u8 a) {
    return a > 0.1;
}

static inline BOOL button_combo(u16 *state, PadAxes *axes, u16 flags) {
    u16 v;
    u32 bits;
    u32 n;
    const u8 *e;

    if ((flags >> 15) & 1) {
        return FALSE;
    }
    bits = flags & 0xf;
    if (bits != 0) {
        v = state[0];
        n = PPC_CNTLZW(bits);
        while (bits != 0) {
            e = &pad_signed_axis_button_bits[(31 - n) * 2];
            if (BIT_TEST_MSB(v, e[0]) && BIT_TEST_MSB(v, e[1])) {
                return TRUE;
            }
            bits &= ~(0x80000000 >> n);
            n = PPC_CNTLZW(bits);
        }
    }
    bits = flags & 0x3f0;
    if (bits == 0) {
        return FALSE;
    }
    if (((bits >> 4) & 1) || ((bits >> 5) & 1) || ((bits >> 6) & 1) || ((bits >> 7) & 1)) {
        return FALSE;
    }
    if ((bits >> 8) & 1) {
        if (is_pressed(axes->triggerRight) && is_pressed(axes->triggerLeft)) {
            return TRUE;
        }
    }
    if ((bits >> 9) & 1) {
        if (is_pressed(axes->analogA) && is_pressed(axes->analogB)) {
            return TRUE;
        }
    }
    return FALSE;
}

void pad_update_controls(PadAxes *axes) {
    u32 i;
    GamePad *buttons;
    PadAxes *out;
    PadControl *control;
    PADStatus *pad;
    const PadConfig *cfg;
    s32 dir;

    if (game_is_paused() != 0) {
        return;
    }
    out = axes;
    pad = pad_status;
    buttons = pad_buttons;
    control = pad_controls;
    for (i = 0; i < 4; i++, pad++, buttons++, control++, out++) {
        if (pad->err == -1) {
            mem_util_set(control, 0, sizeof(PadControl));
            mem_util_set(out, 0, sizeof(PadAxes));
            continue;
        }
        out->triggerLeft = CLAMP(pad->triggerLeft - 16, 0, 184) * 0.54347825f;
        out->triggerRight = CLAMP(pad->triggerRight - 16, 0, 184) * 0.54347825f;
        if (pad_controller_kinds[i] == 2 || pad_controller_kinds[i] == 3) {
            out->stickX = clamp_wheel_axis(pad->stickX, &pad_axis_max_ranges[i], &pad_axis_dead_zones[i]);
            out->stickY = 0;
            out->substickX = 0;
            out->substickY = 0;
        } else {
            out->stickX = pad->stickX;
            out->stickY = pad->stickY;
            out->substickX = pad->substickX;
            out->substickY = pad->substickY;
            stick_to_gate(&out->stickX, &out->stickY, pad_main_stick_gates[i], &pad_main_stick_dead_zones[i]);
            stick_to_gate(&out->substickX, &out->substickY, pad_sub_stick_gates[i], &pad_sub_stick_dead_zones[i]);
        }
        out->analogA = pad->analogA;
        out->analogB = pad->analogB;
        switch (pad_get_controller_kind(i)) {
        default:
            cfg = &pad_configs[i][0];
            break;
        case 2:
            cfg = &pad_configs[i][1];
            break;
        case 3:
            cfg = &pad_configs[i][2];
            break;
        case 4:
            cfg = &pad_default_config;
            break;
        }
        control->accel = pad_calc_pressure(&buttons->held.buttons, (s8 *)out, cfg->button_bindings[0]);
        control->brake = pad_calc_pressure(&buttons->held.buttons, (s8 *)out, cfg->button_bindings[1]);
        control->steer = pad_calc_signed_axis(&buttons->held.buttons, (struct PadAxesView *)out, cfg->axis_bindings[0], control->steer);
        control->slide = pad_calc_signed_axis(&buttons->held.buttons, (struct PadAxesView *)out, cfg->axis_bindings[1], control->slide);
        control->pitch = pad_calc_signed_axis(&buttons->held.buttons, (struct PadAxesView *)out, cfg->axis_bindings[2], control->pitch);
        control->requests = 0;
        if (button_held(&buttons->held.buttons, cfg->button_bindings[2])) {
            control->requests |= 0x80;
        }
        if (button_held(&buttons->held.buttons, cfg->button_bindings[3])) {
            control->requests |= 0x20;
        }
        if (button_held(&buttons->held.buttons, cfg->button_bindings[4])) {
            control->requests |= 0x40;
        }
        dir = button_direction(&buttons->held.buttons, cfg->axis_bindings[3]);
        if (dir > 0) {
            control->requests |= 0x01;
        }
        if (dir < 0) {
            control->requests |= 0x02;
        }
        if (button_combo(&buttons->held.buttons, out, cfg->axis_bindings[1])) {
            control->requests |= 0x10;
        }
    }
}

typedef signed char s8;


typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
u16 held_buttons;
u16 held_analog;
u16 pad4;
u16 pad6;
u16 pressed_buttons;
u16 pressed_analog;
u16 padC;
u16 padE;
u16 repeat_buttons;
u16 repeat_analog;
} GamePadRepeatView;

/* per port: the record bytes and the stick values as floats */
static void pad_update_analog(PadAxes *src, PADStatus *pad) {
    PadControl *control;
    PadAxisValues *axis;
    PadAnalog *value;
    u32 port;

    control = pad_controls;
    axis = pad_axis_values;
    value = pad_analog;
    for (port = 0; port < 4; port++) {
        value->steer = control->steer / 100.0f;
        value->pitch = control->pitch / 100.0f;
        value->slide = control->slide / 100.0f;
        value->accel = control->accel / 100.0f;
        value->brake = control->brake / 100.0f;
        if (pad->err == -1) {
            mem_util_set(axis, 0, sizeof(PadAxisValues));
        } else {
            axis->stickX = src->stickX / 100.0f;
            axis->stickY = src->stickY / 100.0f;
            axis->substickX = src->substickX / 100.0f;
            axis->substickY = src->substickY / 100.0f;
            axis->triggerLeft = src->triggerLeft / 100.0f;
            axis->triggerRight = src->triggerRight / 100.0f;
            axis->analogA = src->analogA / 100.0f;
            axis->analogB = src->analogB / 100.0f;
        }
        pad++;
        src++;
        control++;
        axis++;
        value++;
    }
}

/* the replay hook records the records or, during playback, overwrites them */
static void pad_update_replay(void) {
    if (game_is_replay_enabled()) {
        replay_update_input(pad_controls, pad_new_requests, replay_state.buttons);
    }
}

/* bit n of a mask word, as a rotate-and-mask */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void pad_update_repeat(void) {
    GamePadRepeatView *bits;
    s8 *axes;
    u32 i;
    u8 *t;
    s32 j;
    u32 sh;
    s32 pressed;
    u8 *repeat_timer;
    u8 *lv;
    u32 mask;
    s32 k;
    s32 analog_pressed;
    u8 cur;
    s32 sh2;
    u8 old;
    u8 level;
    bits = (GamePadRepeatView *)(pad_buttons);
    axes = (s8 *)(&pad_axes);
    for (i = 0; i < 4; i++, bits++, axes += 16) {
        if (pad_status[i].err == -1) {
            mem_util_set(bits, 0, 20);
        } else {
            t = pad_button_repeat_timers[i];
            for (j = 0; j < 13; t++, j++) {
                sh = 31 - j;
                if (sh == 24) {
                    continue;
                }
                if (BIT_TEST(bits->pressed_buttons, j) ) {
                    *t = 0;
                    pressed = 1;
                } else {
                    pressed = 0;
                    if (*t != 0) {
                        (*t)--;
                    }
                }
                if (*t != 0 || !BIT_TEST(bits->held_buttons, j) ) {
                    bits->repeat_buttons &= ~(0x80000000 >> sh);
                } else {
                    if (pressed) {
                        *t = 20;
                    } else {
                        *t = 4;
                    }
                    bits->repeat_buttons |= 0x80000000 >> sh;
                }
            }
            repeat_timer = pad_axis_repeat_timers[i];
            lv = pad_axis_repeat_levels[i];
            for (k = 0; k < 12; repeat_timer++, lv++, k++) {
                if (BIT_TEST(bits->pressed_analog, k) ) {
                    *repeat_timer = 0;
                    analog_pressed = 1;
                } else {
                    analog_pressed = 0;
                    if (*repeat_timer != 0) {
                        (*repeat_timer)--;
                    }
                }
                sh2 = 31 - k;
                mask = 0x80000000 >> sh2;
                bits->repeat_analog &= ~mask;
                cur = *repeat_timer;
                if (cur == 0 && BIT_TEST(bits->held_analog, k) ) {
                    old = *lv;
                    switch (sh2) {
                    case 31:
                    case 30:
                        level = PPC_ABS(axes[0]);
                        break;
                    case 29:
                    case 28:
                        level = PPC_ABS(axes[1]);
                        break;
                    case 27:
                    case 26:
                        level = PPC_ABS(axes[2]);
                        break;
                    case 25:
                    case 24:
                        level = PPC_ABS(axes[3]);
                        break;
                    default:
                        level = 72;
                        break;
                    }
                    *lv = level;
                    if (analog_pressed) {
                        *repeat_timer = 20;
                    } else if (level >= 30 && level >= old) {
                        if (pad_controller_kinds[i] == 1) {
                            *repeat_timer = (level * -4 + 340) / 13;
                        } else {
                            *repeat_timer = (level * -17 + 1350) / 42;
                        }
                    } else {
                        continue;
                    }
                    bits->repeat_analog |= mask;
                }
            }
        }
    }
}


void pad_init(void) {
    mem_util_set(pad_status, 0, sizeof(pad_status));
    mem_util_set(pad_raw_status, 0, sizeof(pad_raw_status));
    mem_util_set(pad_buttons, 0, sizeof(pad_buttons));
    mem_util_set(pad_axes, 0, sizeof(pad_axes));
    mem_util_set(pad_controls, 0, sizeof(pad_controls));
    mem_util_set(pad_new_requests, 0, sizeof(pad_new_requests));
    mem_util_set(pad_button_repeat_timers, 0, sizeof(pad_button_repeat_timers));
    mem_util_set(pad_axis_repeat_timers, 0, sizeof(pad_axis_repeat_timers));
    mem_util_set(pad_axis_repeat_levels, 0, sizeof(pad_axis_repeat_levels));
    mem_util_set(pad_retrace_pending_buttons, 0, sizeof(pad_retrace_pending_buttons));
    force_effect_init();
}


/* one pad as PADRead returns it (PADStatus) */

/* one button word pair: the pad's buttons and the word pad_update_analog_bits derives from the pad */

/* .bss 0x9F8[port]: held, previous, pressed (held & ~previous), released (previous & ~held) */

/* the pad's stick, trigger and analog bytes */

/* .bss 0xA48[port] */

/* .bss 0xA88[port]: the 6-byte control record */

/* .bss 0xBF0[port]: the eight stick and trigger values as floats */


/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one section base */


void pad_update(void) {
    u8 previous[4];
    PadAxes axes[4];
    u8 *prev;
    PADStatus *raw;

    pad_update_buttons();

    /* replay mode (rule flag 0x00800000), not paused: the replay keeps last frame's request bits */
    if (game_is_replay_enabled() && !game_is_paused()) {
        PadControl *control;
        u32 port;

        control = pad_controls;
        for (port = 0; port < 4; port++) {
            replay_state.buttons[port] = control->requests;
            control++;
        }
    }
    /* each record's request bits before pad_update_controls rebuilds the records */
    prev = previous;
    previous[0] = pad_controls[0].requests;
    previous[1] = pad_controls[1].requests;
    previous[2] = pad_controls[2].requests;
    previous[3] = pad_controls[3].requests;
    pad_update_controls(axes);
    pad_update_replay();

    raw = pad_status;
    pad_update_analog(axes, raw);

    /* request bits 0x04/0x08: final two control channels past 0.97; .bss 0xCC0[port]: bits newly set */
    {
        u32 port;
        u8 *newly;
        PadControl *control;
        PadAnalog *value;

        control = pad_controls;
        newly = pad_new_requests;
        value = pad_analog;
        for (port = 0; port < 4; port++, control++) {
            if (value->accel > 0.97) {
                control->requests |= 0x04;
            } else {
                control->requests &= ~0x04;
            }
            if (value->brake > 0.97) {
                control->requests |= 0x08;
            } else {
                control->requests &= ~0x08;
            }
            *newly = control->requests & ~*prev;
            value++;
            prev++;
            newly++;
        }
    }

    pad_update_repeat();

    /* .bss 0xD58: every connected port's button words ORed */
    mem_util_set((&pad_any_buttons), 0, sizeof(GamePad));
    {
        GamePad *buttons;
        u32 port;
        u32 k;

        buttons = pad_buttons;
        for (port = 0; port < 4; port++) {
            if (raw->err != -1) {
                /* held, previous, pressed, released, unk_10 */
                for (k = 0; k < 5; k++) {
                    ((&pad_any_buttons.held))[k].buttons |= (&buttons->held)[k].buttons;
                    ((&pad_any_buttons.held))[k].analog |= (&buttons->held)[k].analog;
                }
            }
            raw++;
            buttons++;
        }
    }
}



struct LGStatusPollView {
    u16 val;
    u8 pad[7];
    u8 flag;
};

struct PADStatusPollView {
    u16 val;
    u8 pad[8];
    u8 flag;
};


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void pad_poll_in_retrace(void) {
    u8 flag;
    u32 *q;
    u32 i;
    struct PADStatusPollView out[4];
    struct LGStatusPollView in[4];

    
    flag = pad_polled_since_retrace;
    if (reset_is_requested() == 0) {
        pad_polled_since_retrace = 0;
        if (flag != 0) {
            pad_reset_skip_polls = 0;
        } else if (pad_reset_skip_polls < 4) {
            pad_reset_skip_polls += 1;
        } else {
            PADRead(out);
            i = 0;
            q = pad_si_types;
            do {
                *q = SIProbe(i);
                i++;
                q++;
            } while (i < 4);
            if (pad_wheel_handles[0] + 0x10000 != 0xffff
                    || pad_wheel_handles[1] + 0x10000 != 0xffff
                    || pad_wheel_handles[2] + 0x10000 != 0xffff
                    || pad_wheel_handles[3] + 0x10000 != 0xffff) {
                LGRead(in);
                for (i = 0; i < 4; i++) {
                    if ((s8)in[i].flag != -1) {
                        out[i].val = in[i].val;
                        out[i].flag = 0;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if ((s8)out[i].flag == -3) {
                    out[i].val = 0;
                }
            }
            {
                u16 *m = pad_retrace_pending_buttons;
                m[0] |= out[0].val;
                m[1] |= out[1].val;
                m[2] |= out[2].val;
                m[3] |= out[3].val;
            }
            reset_check((u16 *)out);
        }
    }
}

/* Default bindings of the three controller kinds. */
const PadConfig pad_default_config_block[3] __attribute__((aligned(8))) = {
    {{0x0010, 0x0100, 0x0020, 0x0002}, {0x100, 0x200, 0x400, 0x10, 0x800}},
#if VERSION == VERSION_JPN
    {{0x0010, 0x0100, 0x0002, 0x0008}, {0x100, 0x200, 0x80000000, 0x80000000, 0x800}},
#else
    {{0x0010, 0x0100, 0x0002, 0x0001}, {0x100, 0x200, 0x80000000, 0x80000000, 0x800}},
#endif
    {{0x0010, 0x0100, 0x0002, 0x0008}, {0x400000, 0x800000, 0x80000000, 0x80000000, 0x100}},
};

void pad_reset_configs(void) {
    u32 i;

    mem_util_set(pad_configs, 0, sizeof(pad_configs));
    i = 0;
    do {
        mem_util_copy(pad_configs[i], (void *)pad_default_config_block, sizeof(pad_default_config_block));
        i++;
    } while (i < 4);
}

u8 pad_get_controller_kind(u32 port) {
    return *((u8 *)&pad_controller_kinds + port);
}

void pad_clear_pending_buttons(void) {
    pad_retrace_pending_buttons[0] = 0;
    pad_retrace_pending_buttons[1] = 0;
    pad_retrace_pending_buttons[2] = 0;
    pad_retrace_pending_buttons[3] = 0;
}
