/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "dol/mem_util.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"

/* The recognisable command sequences: each item is a 0xFFFFFFFF-terminated event list. */
typedef struct {
    u32 count;
    void **items;
} ItemList;

/* Button state of one controller (entries 0..3) or one recogniser input (16 entries). */
typedef struct {
    u8 press_gap_frames;
    u8 held_frames;
    u8 gap_frames;
    u8 wait_frames;
    u16 buttons;
    u16 prev_buttons;
} CmdCodePad;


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
    CmdCodePad *e;

    if (cmd_code_hold_timer != 0) {
        cmd_code_hold_timer--;
        return cmd_code_match_index;
    }
    cmd_code_poll_pads();
    for (i = 1; i < 16; i++) {
        e = &cmd_code_combined[i];
        row = cmd_code_history[i - 1];
        pos = cmd_code_history_pos[i];
        cmd_code_combine_mask(i, e);
        if (row[pos] == 0) {
            row[pos] = e->buttons;
        } else if (e->buttons != row[pos]) {
            pos = (pos + 1) % 32;
            cmd_code_history_pos[i] = pos;
            row[pos] = e->buttons;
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
    scan = commands;
    held_buttons = 0;
    command_count = 0;
    while (*scan != 0xFFFFFFFF) {
        u32 event = *scan;
        if (pad_mask == 0) {
            pad_mask = (event & 0xf);
        }
        if ((event >> 24) == 2) {
            held_buttons = ((u16)held_buttons | (u16)(event >> 4));
        }
        scan++;
        command_count++;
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
        u16 buttons = (command >> 4);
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
    index = 0;
    while (index < cmd_code_list->count) {
        if (cmd_code_match(cmd_code_list->items[offset >> 2]) != 0) {
            return index & 0xffff;
        }
        offset += 4;
        index++;
    }
    return 0xffff;
}

void cmd_code_combine_mask(u16 mask, CmdCodePad *state) {
    CmdCodePad *p;
    u32 max;
    u32 buttons;
    u32 idle_count;
    CmdCodePad *first;
    u32 i;

    p = cmd_code_pads;
    max = 0;
    buttons = 0;
    idle_count = 0;
    first = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & mask) {
            if (first == 0) {
                first = p;
            }
            if (p->buttons == 0) {
                idle_count++;
            } else {
                if (buttons == 0) {
                    buttons = p->buttons;
                } else if (buttons != p->buttons) {
                    buttons = 0x8000;
                    break;
                }
                if (max < p->held_frames) {
                    max = p->held_frames;
                }
            }
        }
        p++;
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

void cmd_code_poll_pads(void) {
    u16 a;
    u16 b;
    u32 i;
    CmdCodePad *e;

    for (i = 0; i < 4; i++) {
        e = &cmd_code_pads[i];
        a = 0;
        b = 0;
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 4)) {
            a |= 1;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 10)) {
            a |= 2;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 11)) {
            a |= 4;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 0)) {
            a |= 8;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 1)) {
            a |= 0x10;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 8)) {
            a |= 0x20;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, 7)) {
            a |= 0x100;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, 6)) {
            a |= 0x200;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, 4)) {
            a |= 0x400;
        }
        if (PAD_BIT(pad_buttons[i].pressed.analog, 5)) {
            a |= 0x800;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 6)) {
            a |= 0x40;
        }
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 5)) {
            a |= 0x80;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 4)) {
            b |= 1;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 10)) {
            b |= 2;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 11)) {
            b |= 4;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 0)) {
            b |= 8;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 1)) {
            b |= 0x10;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 8)) {
            b |= 0x20;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, 7)) {
            b |= 0x100;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, 6)) {
            b |= 0x200;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, 4)) {
            b |= 0x400;
        }
        if (PAD_BIT(pad_buttons[i].held.analog, 5)) {
            b |= 0x800;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 6)) {
            b |= 0x40;
        }
        if (PAD_BIT(pad_buttons[i].held.buttons, 5)) {
            b |= 0x80;
        }
        if ((a ^ b) != 0 && ((a & e->buttons) == 0 || e->held_frames >= 0xa)) {
            a = 0;
        }
        if (a != 0) {
            e->press_gap_frames = e->gap_frames;
            e->gap_frames = 0;
            e->held_frames = 0;
        } else {
            u8 t = e->gap_frames;
            e->gap_frames = t + (((u32)t - 0x78) >> 31);
            if (b != 0) {
                u8 held_count = e->held_frames;
                e->held_frames = held_count + (((u32)held_count - 0x78) >> 31);
            } else {
                e->held_frames = 0;
            }
        }
        {
            u16 old_buttons = e->buttons;
            if (old_buttons != b) {
                e->prev_buttons = old_buttons;
                e->buttons = b;
            }
        }
    }
}

s32 calc_mul_sub_add(s32 a, s32 b, s32 c, s32 d) {
    return a * b - c + d;
}

