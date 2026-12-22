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
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
} WinEntry;


extern void cmd_code_poll_pads(void);
extern void cmd_code_combine_mask(u16 mask, WinEntry *state);
extern u32 cmd_code_find_match(void);

WinEntry lbl_1_bss_8F8E0[4];
WinEntry lbl_1_bss_8F900[16];
u16 lbl_1_bss_8F980[16];
u16 lbl_1_bss_8F9A0[15][32];
ItemList *lbl_1_bss_8FD60;
u16 lbl_1_bss_8FD64;
u16 lbl_1_bss_8FD66;

void cmd_code_init(void *value) {
    u16 unk_484;
    u16 unk_486;

    fn_80008BEC(lbl_1_bss_8F8E0, 0, 0x20);
    fn_80008BEC(lbl_1_bss_8F900, 0, 0x20);
    fn_80008BEC(lbl_1_bss_8F980, 0, 0x20);
    fn_80008BEC(lbl_1_bss_8F9A0, 0, 0x3c0);

    unk_484 = 0xffff;
    unk_486 = 0;
    lbl_1_bss_8FD60 = value;
    lbl_1_bss_8FD64 = unk_484;
    lbl_1_bss_8FD66 = unk_486;
}

u16 cmd_code_update(void) {
    s32 i;
    u16 pos;
    u16 *row;
    WinEntry *e;

    if (lbl_1_bss_8FD66 != 0) {
        lbl_1_bss_8FD66--;
        return lbl_1_bss_8FD64;
    }
    cmd_code_poll_pads();
    for (i = 1; i < 16; i++) {
        e = &lbl_1_bss_8F900[i];
        row = lbl_1_bss_8F9A0[i - 1];
        pos = lbl_1_bss_8F980[i];
        cmd_code_combine_mask(i, e);
        if (row[pos] == 0) {
            row[pos] = e->unk_4;
        } else if (e->unk_4 != row[pos]) {
            pos = (pos + 1) % 32;
            lbl_1_bss_8F980[i] = pos;
            row[pos] = e->unk_4;
        }
    }
    lbl_1_bss_8FD64 = cmd_code_find_match();
    if (lbl_1_bss_8FD64 != 0xFFFF) {
        lbl_1_bss_8FD66 = 120;
        fn_80008BEC(lbl_1_bss_8F9A0, 0, sizeof(lbl_1_bss_8F9A0));
    }
    return lbl_1_bss_8FD64;
}

s32 cmd_code_match(u32 *commands) {
    s32 command_index;
    s32 history_index;
    s32 command_count;
    u16 *history;
    u16 held_buttons;
    u16 controller;
    s32 history_end;
    u32 *scan;

    controller = 0;
    scan = commands;
    held_buttons = 0;
    command_count = 0;
    while (*scan != 0xFFFFFFFF) {
        u32 event = *scan;
        if (controller == 0) {
            controller = (event & 0xf);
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
    /* Each controller owns a 32-entry ring; preserve signed remainder semantics. */
    history_end = lbl_1_bss_8F980[controller];
    history = lbl_1_bss_8F9A0[controller - 1];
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
    while (index < lbl_1_bss_8FD60->count) {
        if (cmd_code_match(lbl_1_bss_8FD60->items[offset >> 2]) != 0) {
            return index & 0xffff;
        }
        offset += 4;
        index++;
    }
    return 0xffff;
}

void cmd_code_combine_mask(u16 mask, WinEntry *state) {
    WinEntry *p;
    u32 max;
    u32 sel;
    u32 cnt;
    WinEntry *first;
    u32 i;

    p = lbl_1_bss_8F8E0;
    max = 0;
    sel = 0;
    cnt = 0;
    first = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & mask) {
            if (first == 0) {
                first = p;
            }
            if (p->unk_4 == 0) {
                cnt++;
            } else {
                if (sel == 0) {
                    sel = p->unk_4;
                } else if (sel != p->unk_4) {
                    sel = 0x8000;
                    break;
                }
                if (max < p->unk_1) {
                    max = p->unk_1;
                }
            }
        }
        p++;
    }

    if (sel != 0x8000) {
        if (sel == 0) {
            state->unk_3 = 0;
        } else if (cnt != 0) {
            u32 cur = state->unk_3;
            if (cur < 10) {
                sel = 0;
            } else {
                sel = 0x8000;
            }
            if (cur == 0) {
                state->unk_3 = 1;
            } else {
                state->unk_3 = cur + ((cur - 0x78) >> 31);
            }
        } else if (max < 10) {
            state->unk_3 = 0;
        } else {
            if (state->unk_4 == 0x8000) {
                sel = 0x8000;
            }
            if (state->unk_3 != 0) {
                u32 v = state->unk_3;
                state->unk_3 = v + ((v - 0x78) >> 31);
            }
        }
    }

    if (sel != state->unk_4) {
        state->unk_6 = state->unk_4;
        state->unk_4 = sel;
        state->unk_1 = 0;
        state->unk_2 = 0;
    } else {
        u32 t = state->unk_1;
        state->unk_1 = t + 1;
        t = state->unk_2;
        state->unk_2 = t + 1;
    }
}

void cmd_code_poll_pads(void) {
    u16 a;
    u16 b;
    u32 i;
    WinEntry *e;

    for (i = 0; i < 4; i++) {
        e = &lbl_1_bss_8F8E0[i];
        a = 0;
        b = 0;
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 4)) {
            a |= 1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 10)) {
            a |= 2;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 11)) {
            a |= 4;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 0)) {
            a |= 8;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 1)) {
            a |= 0x10;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 8)) {
            a |= 0x20;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.analog, 7)) {
            a |= 0x100;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.analog, 6)) {
            a |= 0x200;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.analog, 4)) {
            a |= 0x400;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.analog, 5)) {
            a |= 0x800;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 6)) {
            a |= 0x40;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].pressed.buttons, 5)) {
            a |= 0x80;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 4)) {
            b |= 1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 10)) {
            b |= 2;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 11)) {
            b |= 4;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 0)) {
            b |= 8;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 1)) {
            b |= 0x10;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 8)) {
            b |= 0x20;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.analog, 7)) {
            b |= 0x100;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.analog, 6)) {
            b |= 0x200;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.analog, 4)) {
            b |= 0x400;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.analog, 5)) {
            b |= 0x800;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 6)) {
            b |= 0x40;
        }
        if (PAD_BIT(lbl_1_bss_9F8[i].held.buttons, 5)) {
            b |= 0x80;
        }
        if ((a ^ b) != 0 && ((a & e->unk_4) == 0 || e->unk_1 >= 0xa)) {
            a = 0;
        }
        if (a != 0) {
            e->unk_0 = e->unk_2;
            e->unk_2 = 0;
            e->unk_1 = 0;
        } else {
            u8 t = e->unk_2;
            e->unk_2 = t + (((u32)t - 0x78) >> 31);
            if (b != 0) {
                u8 t2 = e->unk_1;
                e->unk_1 = t2 + (((u32)t2 - 0x78) >> 31);
            } else {
                e->unk_1 = 0;
            }
        }
        {
            u16 t3 = e->unk_4;
            if (t3 != b) {
                e->unk_6 = t3;
                e->unk_4 = b;
            }
        }
    }
}

s32 calc_linear_offset(s32 a, s32 b, s32 c, s32 d) {
    return a * b - c + d;
}

