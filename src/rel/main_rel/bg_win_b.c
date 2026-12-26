/* Button codes: recognises secret sequences on the controllers. */
#include "types.h"
#include "dol/mem_util.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"

/* The recognisable command sequences: each item is a 0xFFFFFFFF-terminated event list. */
typedef struct {
    u32 count;
    void **items;
} ItemList;

#include "game/main_rel/bg_win_b_types.h"

extern void cmd_code_poll_pads(void);
extern void cmd_code_combine_mask(u16 mask, CmdCodePad *state);
extern u32 cmd_code_find_match(void);

CmdCodePad cmd_code_pads[4];
CmdCodePad cmd_code_combined[16];
u16 cmd_code_history_pos[16];
u16 cmd_code_history[15][32];
ItemList *cmd_code_list;
u16 cmd_code_match_index;
u16 cmd_code_hold_timer;

void cmd_code_init(void *value) {
    u16 no_match;
    u16 zero_timer;

    mem_util_set(cmd_code_pads, 0, 0x20);
    mem_util_set(cmd_code_combined, 0, 0x20);
    mem_util_set(cmd_code_history_pos, 0, 0x20);
    mem_util_set(cmd_code_history, 0, 0x3c0);

    no_match = 0xffff;
    zero_timer = 0;
    cmd_code_list = value;
    cmd_code_match_index = no_match;
    cmd_code_hold_timer = zero_timer;
}

u32 cmd_code_update(void) {
    s32 i;
    u16 pos;
    u16 *row;
    CmdCodePad *pad;

    if (cmd_code_hold_timer != 0) {
        cmd_code_hold_timer--;
        return cmd_code_match_index;
    }
    cmd_code_poll_pads();
    for (i = 1; i < 16; i++) {
        pad = &cmd_code_combined[i];
        row = cmd_code_history[i - 1];
        pos = cmd_code_history_pos[i];
        cmd_code_combine_mask(i, pad);
        if (row[pos] == 0) {
            row[pos] = pad->buttons;
        } else if (pad->buttons != row[pos]) {
            pos = (pos + 1) % 32;
            cmd_code_history_pos[i] = pos;
            row[pos] = pad->buttons;
        }
    }
    cmd_code_match_index = cmd_code_find_match();
    if (cmd_code_match_index != 0xFFFF) {
        cmd_code_hold_timer = 120;
        mem_util_set(cmd_code_history, 0, sizeof(cmd_code_history));
    }
    return cmd_code_match_index;
}

s32 cmd_code_match(u32 *commands) {
    s32 command_index;
    s32 history_index;
    s32 command_count;
    u16 *history;
    u16 held_buttons;
    u16 pad_mask;
    s32 history_end;
    u32 *scan;

    pad_mask = 0;
    held_buttons = 0;
    command_count = 0;
    for (scan = commands; *scan != 0xFFFFFFFF; scan++, command_count++) {
        u32 event = *scan;
        if (pad_mask == 0) {
            pad_mask = event & 0xf;
        }
        if ((event >> 24) == 2) {
            held_buttons = (u16)held_buttons | (u16)(event >> 4);
        }
    }
    if (command_count == 0) {
        return 0;
    }
    /* Each combination of controllers owns a 32-entry ring; preserve signed remainder semantics. */
    history_end = cmd_code_history_pos[pad_mask];
    history = cmd_code_history[pad_mask - 1];
    history_end += 0x20;
    history_index = 0;
    for (command_index = 0; command_index < command_count; command_index++) {
        uintptr_t command = commands[(u16)(command_count - command_index - 1)];
        /* Buttons occupy bits 4..19, below the command-type byte. */
        u16 buttons = command >> 4;
        u16 recorded = history[(u16)((history_end - history_index) % 32)];
        if ((command >> 24) == 2) {
            continue;
        }
        if (held_buttons != 0 && recorded == held_buttons) {
            history_index++;
            recorded = history[(u16)((history_end - history_index) % 32)];
        }
        if (recorded != (buttons | held_buttons)) {
            return 0;
        }
        history_index++;
    }
    return 1;
}

u32 cmd_code_find_match(void) {
    u32 offset;
    u32 index;

    offset = 0;
    for (index = 0; index < cmd_code_list->count; offset += 4, index++) {
        if (cmd_code_match(cmd_code_list->items[offset >> 2]) != 0) {
            return index & 0xffff;
        }
    }
    return 0xffff;
}

void cmd_code_combine_mask(u16 mask, CmdCodePad *state) {
    CmdCodePad *pad;
    u32 max;
    u32 buttons;
    u32 idle_count;
    CmdCodePad *first;
    u32 i;

    pad = cmd_code_pads;
    max = 0;
    buttons = 0;
    idle_count = 0;
    first = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & mask) {
            if (first == 0) {
                first = pad;
            }
            if (pad->buttons == 0) {
                idle_count++;
            } else {
                if (buttons == 0) {
                    buttons = pad->buttons;
                } else if (buttons != pad->buttons) {
                    buttons = 0x8000;
                    break;
                }
                if (max < pad->held_frames) {
                    max = pad->held_frames;
                }
            }
        }
        pad++;
    }

    if (buttons != 0x8000) {
        if (buttons == 0) {
            state->wait_frames = 0;
        } else if (idle_count != 0) {
            u32 cur = state->wait_frames;
            if (cur < 10) {
                buttons = 0;
            } else {
                buttons = 0x8000;
            }
            if (cur == 0) {
                state->wait_frames = 1;
            } else {
                state->wait_frames = cur + ((cur - 0x78) >> 31);
            }
        } else if (max < 10) {
            state->wait_frames = 0;
        } else {
            if (state->buttons == 0x8000) {
                buttons = 0x8000;
            }
            if (state->wait_frames != 0) {
                u32 v = state->wait_frames;
                state->wait_frames = v + ((v - 0x78) >> 31);
            }
        }
    }

    if (buttons != state->buttons) {
        state->prev_buttons = state->buttons;
        state->buttons = buttons;
        state->held_frames = 0;
        state->gap_frames = 0;
    } else {
        u32 t = state->held_frames;
        state->held_frames = t + 1;
        t = state->gap_frames;
        state->gap_frames = t + 1;
    }
}

/* Translates the buttons of the four pads into the bits the command codes are written in, both pressed and held. */
void cmd_code_poll_pads(void) {
    u16 a;
    u16 b;
    u32 i;
    CmdCodePad *pad;

    for (i = 0; i < 4; i++) {
        u16 old_buttons;
        pad = &cmd_code_pads[i];
        a = 0;
        b = 0;
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_Z)) {
            a |= 1;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_X)) {
            a |= 2;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_Y)) {
            a |= 4;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_LEFT)) {
            a |= 8;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_RIGHT)) {
            a |= 0x10;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_A)) {
            a |= 0x20;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, PAD_CSTICK_UP)) {
            a |= 0x100;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, PAD_CSTICK_DOWN)) {
            a |= 0x200;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, PAD_CSTICK_LEFT)) {
            a |= 0x400;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, PAD_CSTICK_RIGHT)) {
            a |= 0x800;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_L)) {
            a |= 0x40;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_R)) {
            a |= 0x80;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_Z)) {
            b |= 1;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_X)) {
            b |= 2;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_Y)) {
            b |= 4;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_LEFT)) {
            b |= 8;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_RIGHT)) {
            b |= 0x10;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_A)) {
            b |= 0x20;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, PAD_CSTICK_UP)) {
            b |= 0x100;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, PAD_CSTICK_DOWN)) {
            b |= 0x200;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, PAD_CSTICK_LEFT)) {
            b |= 0x400;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, PAD_CSTICK_RIGHT)) {
            b |= 0x800;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_L)) {
            b |= 0x40;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, PAD_R)) {
            b |= 0x80;
        }
        if ((a ^ b) != 0 && ((a & pad->buttons) == 0 || pad->held_frames >= 0xa)) {
            a = 0;
        }
        if (a != 0) {
            pad->press_gap_frames = pad->gap_frames;
            pad->gap_frames = 0;
            pad->held_frames = 0;
        } else {
            u8 t = pad->gap_frames;
            pad->gap_frames = t + (((u32)t - 0x78) >> 31);
            if (b != 0) {
                u8 held_count = pad->held_frames;
                pad->held_frames = held_count + (((u32)held_count - 0x78) >> 31);
            } else {
                pad->held_frames = 0;
            }
        }
        old_buttons = pad->buttons;
        if (old_buttons != b) {
            pad->prev_buttons = old_buttons;
            pad->buttons = b;
        }
    }
}

s32 calc_mul_sub_add(s32 a, s32 b, s32 c, s32 d) {
    return a * b - c + d;
}
