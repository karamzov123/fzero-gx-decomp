#include "version.h"
#include "game/pad_state.h"
#include "dolphin/os/OSTime.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "game/machine_record.h"
#include "game/replay_state.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/replay.h"

u16 lbl_1_bss_7EFD0 = 0;
u8 lbl_1_bss_7EFD4 __attribute__((aligned(4))) = 0;
ReplayState lbl_1_bss_7EFD8;
u16 lbl_1_bss_7F01C;
u32 lbl_1_bss_7F020;

void fn_1_F2780(void) {
    ReplayBuffer *buffer;
    ReplayState *state;

    buffer = fn_1_4630(__OSCurrHeap, sizeof(ReplayBuffer), "replay.c", VERSION_SELECT(0x75, 0x75, 0x76));
    state = &lbl_1_bss_7EFD8;
    state->buffer = buffer;
    lbl_1_bss_7F01C = 0;
    buffer->index = 0;
    lbl_1_bss_7EFD4 = 0x29;
    state->playing = 0;
    state->record_all = 1;
    state->repeat[0] = 0;
    state->buttons[0] = 0;
    state->repeat[1] = 0;
    state->buttons[1] = 0;
    state->repeat[2] = 0;
    state->buttons[2] = 0;
    state->repeat[3] = 0;
    state->buttons[3] = 0;
    state->unk_C = 0;
    state->desynced = 0;
}

extern u32 fn_1_864E8(int);
extern s8 fn_1_86624(void);
extern u8 fn_1_86678(int);
extern u8 fn_1_F2D30(ReplayInput *, ReplayInput **, u8);
extern void fn_1_F2CD8(ReplayInput *, ReplayInput **, u8);

void fn_1_F2820(PadControl *inputs, u8 *out, u8 *mask) {
    ReplayInput *entry;
    s32 n;
    u16 flags;
    u8 i;
    u32 port;
    u8 buttons;
    u8 missed;
    ReplayInput *base;

    entry = NULL;
    flags = lbl_1_bss_7EFD4;
    base = lbl_1_bss_7EFD8.buffer->inputs;

    if (((flags >> 0) & 1) && !((flags >> 3) & 1) && !((flags >> 4) & 1)) {
        if ((flags >> 1) & 1) {
            missed = 0;
            for (i = 0; i < 4; i++) {
                if (i >= fn_1_86624()) {
                    break;
                }
                port = fn_1_86678(i);
                if (port == 0xFF) {
                    continue;
                }
                fn_1_F2CD8(&base[lbl_1_bss_7EFD8.buffer->index], &entry, i);
                if (lbl_1_bss_7EFD8.playing) {
                    if (entry->count == 0) {
                        if (&base[lbl_1_bss_7EFD8.buffer->index] == entry) {
                            lbl_1_bss_7EFD8.buffer->index--;
                        }
                        fn_1_F2CD8(entry - 1, &entry, i);
                    } else {
                        entry->count--;
                    }
                } else {
                    missed = 1;
                }
                buttons = (i & 3) | 4 | (inputs[port].requests & 0xF8);
                if (!lbl_1_bss_7EFD8.record_all && entry->requests == buttons && entry->steer == inputs[port].steer &&
                    entry->accel == inputs[port].accel && entry->brake == inputs[port].brake &&
                    entry->pitch == inputs[port].pitch && entry->side == inputs[port].side &&
                    entry->count < 0xFF) {
                    entry->count++;
                } else {
                    fn_1_F2D30(entry, &entry, i);
                    if (entry - base >= lbl_1_bss_7EFD8.capacity) {
                        lbl_1_bss_7EFD4 |= 0x10;
                    } else {
                        entry->count = 0;
                        entry->requests = buttons;
                        entry->steer = inputs[port].steer;
                        entry->accel = inputs[port].accel;
                        entry->brake = inputs[port].brake;
                        entry->pitch = inputs[port].pitch;
                        entry->side = inputs[port].side;
                        lbl_1_bss_7EFD8.buffer->index = entry - base;
                    }
                }
            }
            if (missed) {
                lbl_1_bss_7EFD8.missed++;
            }
            lbl_1_bss_7F01C = lbl_1_bss_7EFD8.buffer->end = lbl_1_bss_7EFD8.buffer->index;
        } else if ((flags >> 2) & 1) {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_7EFD8.active[i] == 0 || (fn_1_864E8(i) & 0x04000000)) {
                    continue;
                }
                fn_1_F2CD8(&base[lbl_1_bss_7EFD8.buffer->index], &entry, i);
                if (lbl_1_bss_7EFD8.playing) {
                    if (lbl_1_bss_7EFD8.repeat[i] == 0) {
                        if (&base[lbl_1_bss_7EFD8.buffer->index] == entry) {
                            lbl_1_bss_7EFD8.buffer->index--;
                        }
                        fn_1_F2CD8(entry - 1, &entry, i);
                        lbl_1_bss_7EFD8.repeat[i] = entry->count;
                    } else {
                        lbl_1_bss_7EFD8.repeat[i]--;
                    }
                }
                inputs[i].requests = entry->requests & 0xF8;
                inputs[i].steer = entry->steer;
                inputs[i].accel = entry->accel;
                inputs[i].brake = entry->brake;
                inputs[i].pitch = entry->pitch;
                inputs[i].side = entry->side;
                if (lbl_1_bss_7EFD8.repeat[i] >= entry->count) {
                    fn_1_F2D30(&base[lbl_1_bss_7EFD8.buffer->index], &entry, i);
                    n = entry - base;
                    if (n <= lbl_1_bss_7F01C) {
                        lbl_1_bss_7EFD8.buffer->index = n;
                        lbl_1_bss_7EFD8.repeat[i] = 0;
                    }
                } else {
                    lbl_1_bss_7EFD8.repeat[i]++;
                }
                out[i] = inputs[i].requests & ~mask[i];
            }
            if (lbl_1_bss_7EFD8.buffer->index > lbl_1_bss_7F01C) {
                lbl_1_bss_7EFD4 |= 0x10;
            }
        }
    }
}

void fn_1_F2CD8(ReplayInput *value, ReplayInput **cursor, u8 index) {
    s32 target;
    ReplayInput *inputs;
    ReplayInput *entry;

    // Move backward through replay entries until the requested flag or boundary is found.
    target = (s32)((u8)(index | 4));
    inputs = lbl_1_bss_7EFD8.buffer->inputs;
    *cursor = value;

    while (*cursor >= inputs) {
        entry = *cursor;
        if ((entry->requests & 7) == target) {
            break;
        }
        (*cursor)--;
    }

    if (*cursor < inputs) {
        *cursor = value;
    }
}

u8 fn_1_F2D30(ReplayInput *value, ReplayInput **cursor, u8 index_u8) {
    u32 index = index_u8;
    u8 target;
    u32 step;
    ReplayInput *inputs;
    u8 raw;
    u8 flags;

    target = (s32)((u8)(index | 4));
    inputs = lbl_1_bss_7EFD8.buffer->inputs;

    if (lbl_1_bss_7EFD8.record_all != 0) {
        lbl_1_bss_7EFD8.record_all = 0;
        step = 0;
    } else {
        step = 1;
    }
    *cursor = value + step;

    while (*cursor < inputs + lbl_1_bss_7EFD8.unk_14) {
        raw = (*cursor)->requests;
        flags = raw & 7;
        if ((raw & 4) == 0 || flags == target) {
            break;
        }
        (*cursor)++;
    }

    return *cursor != inputs + lbl_1_bss_7EFD8.unk_14;
}

void fn_1_F2DDC(void) {
    if ((lbl_1_bss_7EFD4 & 1) != 0) {
        fn_1_46B4(__OSCurrHeap, lbl_1_bss_7EFD8.buffer, "replay.c", VERSION_SELECT(0x19d, 0x19d, 0x19e));
        lbl_1_bss_7EFD8.buffer = NULL;
        lbl_1_bss_7F01C = 0;
        lbl_1_bss_7EFD4 = 0;
    }
}

void fn_1_F2E50(u32 arg0) {
    if ((lbl_1_bss_7EFD4 & 1) == 0) {
        return;
    }
    lbl_1_bss_7EFD4 = 1;
    if (arg0 == 0) {
        lbl_1_bss_7EFD4 |= 0x2A;
        lbl_1_bss_7EFD8.buffer->index = 0;
        lbl_1_bss_7F01C = 0;
    } else if (arg0 == 1) {
        lbl_1_bss_7EFD4 |= 0x2C;
        lbl_1_bss_7EFD8.buffer->index = 0;
    }
}

void fn_1_F2EB8(void) {
    if ((lbl_1_bss_7EFD4 & 1) == 0) {
        return;
    }
    lbl_1_bss_7EFD4 &= ~0x28;
}

void fn_1_F2EDC(void) {
    if ((lbl_1_bss_7EFD4 & 1) == 0) {
        return;
    }
    lbl_1_bss_7EFD4 |= 8;
}

// Clears the active replay flag and marks the replay entry as ready.
void fn_1_F2EFC(void) {
    u8 flags = lbl_1_bss_7EFD4;

    if ((flags & 1) == 0) {
        return;
    }
    if (((flags >> 5) & 1) != 0) {
        return;
    }

    lbl_1_bss_7EFD4 = flags & ~8;
    lbl_1_bss_7EFD8.playing = 1;
}

u32 fn_1_F2F34(void) {
    u8 *flags = &lbl_1_bss_7EFD4;

    if ((*flags & 1) == 0) {
        return 0;
    }
    return (*flags >> 2) & 1;
}

u32 fn_1_F2F58(void) {
    u8 flags = lbl_1_bss_7EFD4;

    if ((flags & 1) == 0) {
        return 0;
    }
    return (u32)PPC_CNTLZW(((flags >> 2) & 1)) >> 5;
}

extern u32 enemy_ctrl_get_unk_3d230(void);
extern u32 lbl_801A63C0;
extern u8 fn_1_3F23C(u8);
extern u8 fn_1_3F250(u8);
extern u8 fn_1_3F264(u8);
extern u8 fn_1_86810(s32);
extern void fn_1_3EF14(u32 *);
void fn_1_F2F84(void) {
    ReplayState *state;
    ReplayInput *inputs;
    s32 i;
    ReplayDriver *driver;
    s32 bit;
    struct { u8 a[0x14ac]; } loc_8;

    state = &lbl_1_bss_7EFD8;
    inputs = state->buffer->inputs;
    fn_1_3EF14((u32 *)&loc_8);
    state->buffer->event_count = 0;
    i = 0;
    while (i < fn_1_86624()) {
        state->buffer->drivers[i].unk_4 = loc_8.a[i + 14];
        state->buffer->last[i] = fn_1_86810(i);
        state->buffer->slots[i] = 0xffff;
        i++;
    }
    lbl_1_bss_7EFD8.player_count = loc_8.a[8];
    lbl_1_bss_7EFD8.capacity = REPLAY_INPUT_MAX;
    lbl_1_bss_7EFD8.unk_14 = REPLAY_INPUT_MAX * 6;
    fn_80008BEC(inputs, 0, REPLAY_INPUT_MAX * 6);
    lbl_1_bss_7F01C = 0;
    state->buffer->index = 0;
    lbl_1_bss_7EFD8.missed = 0;
    lbl_1_bss_7EFD8.frame = 0;
    lbl_1_bss_7EFD8.playing = 0;
    lbl_1_bss_7EFD8.record_all = 1;
    lbl_1_bss_7EFD8.repeat[0] = 0;
    lbl_1_bss_7EFD8.buttons[0] = 0;
    lbl_1_bss_7EFD8.done[0] = 0;
    lbl_1_bss_7EFD8.repeat[1] = 0;
    lbl_1_bss_7EFD8.buttons[1] = 0;
    lbl_1_bss_7EFD8.done[1] = 0;
    lbl_1_bss_7EFD8.repeat[2] = 0;
    lbl_1_bss_7EFD8.buttons[2] = 0;
    lbl_1_bss_7EFD8.done[2] = 0;
    lbl_1_bss_7EFD8.repeat[3] = 0;
    lbl_1_bss_7EFD8.buttons[3] = 0;
    lbl_1_bss_7EFD8.done[3] = 0;
    state->buffer->unk_98 = enemy_ctrl_get_unk_3d230();
    state->buffer->unk_9C = lbl_801A63C0;
    i = 0;
    while (i < loc_8.a[9]) {
        driver = &state->buffer->drivers[i];
        if (i < loc_8.a[8]) driver->human = 1;
        else driver->human = 0;
        driver->machine = fn_1_3F23C(i);
        if (driver->human != 0) {
            driver->color = fn_1_3F250(i);
            for (bit = 0; bit < 8; bit++) {
                if ((u8)(1 << bit) == driver->color) {
                    driver->color = bit;
                    break;
                }
            }
            driver->level = fn_1_3F264(i);
        } else driver->level = 50;
        i++;
    }
    lbl_1_bss_7EFD8.desynced = 0;
}

extern void fn_1_F3574(ReplayState *state, u8 index, u8 value, u8 kind, u8 result);


typedef struct {
u16 count;
u8 last[4];
} ReplayTrack_F326C;
typedef struct {
u8 b7 : 1;
u8 b6 : 1;
u8 b5 : 1;
u8 b4 : 1;
u8 paused : 1;
u8 stopped : 1;
u8 b1 : 1;
u8 active : 1;
} ReplayFlags_F326C;
extern s8 fn_1_86624(void);
extern u8 fn_1_86810(s32);
extern u32 fn_1_864E8(int);
extern u8 fn_1_86678(int);
extern s16 fn_1_3F0C8(void);
extern void fn_1_862D4(int, void *);
extern f32 fn_1_8CAF4(u32, s32);
static inline int replay_is_recording(void) {
    if (!(*(ReplayFlags_F326C *)&lbl_1_bss_7EFD4) .active) {
        return 0;
    }
    if ((*(ReplayFlags_F326C *)&lbl_1_bss_7EFD4) .stopped) {
        return 0;
    }
    return 1;
}
static inline int replay_is_paused(void) {
    return (*(ReplayFlags_F326C *)&lbl_1_bss_7EFD4) .paused;
}
static inline void replay_update_last(ReplayState *state, ReplayTrack_F326C *track, s8 count, s32 i, u8 value) {
    s32 j;
    u32 offset = i + 2;
    if (value != ((u8 *)track)[offset]) {
        for (j = 0; j < count; j++) {
            if (((u8 *)track)[offset] == fn_1_86810(j)) {
                break;
            }
        }
        if (j != count && j != i) {
            fn_1_F3574(state, i, j, 0, value);
        }
        ((u8 *)track)[offset] = value;
    }
}


void ReplayInfoEncode(ReplayState *state) {
    ReplayTrack_F326C *track;
    s32 count;
    u32 k;
    s32 j;
    s32 i;
    u32 buttons;
    u8 value;
    u8 valid;
    u8 idle;
    u8 active;
    s8 slot;
    Vec3 pos;
    Vec3 other;
    f32 dz;
    f32 dy;
    f32 dx;
    track = (ReplayTrack_F326C *)&state->buffer->event_count;
    if (!replay_is_recording() || replay_is_paused()) {
        return;
    }
    state->frame++;
    if (track->count >= 4) {
        return;
    }
    count = fn_1_86624();
    for (i = 0; i < count; i++) {
        value = fn_1_86810(i);
        if (state->done[i] != 0) {
            continue;
        }
        buttons = fn_1_864E8(i);
        idle = value == 0;
        slot = fn_1_86678(i);
        valid = slot != -1;
        active = idle | valid;
        if (idle && fn_1_3F0C8() == 0x29 && track->count == 0) {
            fn_1_F3574(state, i, i, 5, value);
            continue;
        }
        if (!active) {
            continue;
        }
        if (buttons & 0x10000) {
            state->done[i] = 1;
            fn_1_F3574(state, i, i, 6, value);
        } else if (buttons & 0x40000) {
            fn_1_F3574(state, i, i, 7, value);
        } else if (valid) {
            if (buttons & 0x2000000) {
                fn_1_862D4(i, &pos);
                k = i;
                for (j = i + 1; j < count; j++) {
                    fn_1_862D4(j, &other);
                    dx = other.x;
                    dx = dx - pos.x;
                    dy = other.y;
                    dy = dy - pos.y;
                    dz = other.z;
                    dz = dz - pos.z;
                    dx = dx * dx;
                    dx = dy * dy + dx;
                    dx = dz * dz + dx;
                    if (dx < 25.0f) {
                        if (fn_1_8CAF4(k, j) < 5.0f) {
                            fn_1_F3574(state, i, j, 2, value);
                            break;
                        }
                    }
                }
            } else if (buttons & 0x800000) {
                fn_1_F3574(state, i, i, 3, value);
            } else {
                replay_update_last(state, track, count, i, value);
            }
        }
    }
}

extern void fn_1_F3574(ReplayState *state, u8 index, u8 value, u8 kind, u8 result);


extern void fn_1_862D4(int, void *);
extern u8 fn_1_8682C(int index);


void fn_1_F3574(ReplayState *state, u8 index, u8 value, u8 kind, u8 result) {
    ReplayEvent *event;
    s32 i;
    s8 hit;
    u16 slot;
    if (state->buffer->event_count >= 4) {
        return;
    }
    if (state->frame > 0x7fff) {
        return;
    }
    slot = state->buffer->slots[index];
    if (slot != 0xffff) {
        event = &state->buffer->events[slot];
        if (state->frame - event->last_frame < 60 && event->kind == kind) {
            hit = 0;
            switch (event->kind) {
                case 0:
                if (event->value == value) {
                    hit = 1;
                } else {
                    event->value = value;
                    hit = 1;
                    event->result = result;
                }
                break;
                case 7:
                break;
                default:
                hit = 1;
                break;
            }
            if (hit) {
                event->last_frame = state->frame;
                fn_1_862D4(event->stage, &event->stage_end);
                for (i = 0; i < state->player_count; i++) {
                    fn_1_862D4(i, &event->end[i]);
                }
                return;
            }
        }
    }
    event = &state->buffer->events[state->buffer->event_count];
    state->buffer->slots[index] = state->buffer->event_count;
    state->buffer->event_count++;
    event->first_frame = event->last_frame = state->frame;
    event->index = index;
    event->value = value;
    event->kind = kind;
    if (kind == 0) {
        event->count = result - 1;
    } else {
        event->count = result;
    }
    event->result = result;
    event->stage = fn_1_8682C(0);
    fn_1_862D4(event->stage, &event->stage_begin);
    event->stage_end = event->stage_begin;
    for (i = 0; i < state->player_count; i++) {
        fn_1_862D4(i, &event->begin[i]);
        event->end[i] = event->begin[i];
    }
}

extern u8 fn_1_86678(int);
extern u32 fn_1_864E8(int);
extern u8 fn_1_86810(s32 index);
extern void fn_1_F3574(ReplayState *state, u8 index, u8 value, u8 kind, u8 result);

void fn_1_F37F4(void) {
    s32 index;

    if (lbl_1_bss_7EFD8.buffer->event_count == 0) {
        return;
    }

    for (index = 0; index < 4; index++) {
        if (index < lbl_1_bss_3C30.unk_9 &&
            (s8)fn_1_86678(index) != -1 &&
            lbl_1_bss_7EFD8.done[index] == 0 &&
            (fn_1_864E8(index) & 0x10000) != 0) {
            fn_1_F3574(&lbl_1_bss_7EFD8, index, index, 6, fn_1_86810(index));
        }
    }
}

extern void *fn_1_86254(int);
typedef struct ReplayRacer {
    u8 pad_0[0x474];
    s8 unk_474;
} ReplayRacer;
static inline void fn_1_F38C0_finish(ReplayState *state, u8 z0, u8 z1) {
    s32 i;
    ReplayState *bytes;
    ReplayState *words;

    words = &lbl_1_bss_7EFD8;
    bytes = words;
    for (i = 0; i < 4; i++) {
        if (words->active[0] != 0) {
            s8 v = state->buffer->index;
            ((ReplayRacer *)fn_1_86254(i))->unk_474 = v;
            state->buffer->index++;
        }
        bytes->repeat[0] = z0;
        bytes->buttons[0] = z1;
        words = (ReplayState *)((u8 *)words + sizeof(words->active[0]));
        bytes = (ReplayState *)((u8 *)bytes + 1);
    }
    state->buffer->index--;
    lbl_1_bss_7EFD8.record_all = 0;
    lbl_1_bss_7EFD8.desynced = 0;
}

void fn_1_F38C0(void) {
    ReplayState *state;
    ReplayInput *start;
    ReplayInput *end;
    ReplayInput *input;
    s32 n;

    state = &lbl_1_bss_7EFD8;
    start = state->buffer->inputs;
    state->capacity = REPLAY_INPUT_MAX;
    state->unk_14 = REPLAY_INPUT_MAX * 6;
    fn_80008BEC(state->active, 0, sizeof(state->active));
    n = fn_1_86624();
    if (fn_1_86624() > 4) {
        n = 4;
    }
    end = start + n;
    for (input = start; input < end; input++) {
        lbl_1_bss_7EFD8.active[input->requests & 3] = 1;
    }
    fn_1_F38C0_finish(state, 0, 0);
}

extern s32 fn_1_F45CC(u32 key, ReplayEventInfo *out);
extern void fn_1_862D4(int, void *);

void ReplayInfoDecode(ReplayState *state) {
    Vec3 pos;
    ReplayEventInfo events[30];
    ReplayEventInfo *event;
    s32 count;
    s32 i;
    u8 flags;
    s32 ok;

    flags = lbl_1_bss_7EFD4;
    if ((flags & 1) == 0) {
        ok = 0;
    } else if (((flags >> 2) & 1) == 0) {
        ok = 0;
    } else if (((flags >> 3) & 1) != 0) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok == 0) {
        return;
    }

    state->frame++;
    count = fn_1_F45CC((u16)state->frame, events);
    if (count <= 0) {
        return;
    }

    fn_1_862D4(0, &pos);
    event = events;
    for (i = 0; i < count; i++) {
        if (state->frame == event->first_frame &&
            (pos.x != event->begin[0].x ||
             pos.y != event->begin[0].y ||
             pos.z != event->begin[0].z)) {
            lbl_1_bss_7EFD8.desynced = 1;
        }
        event++;
    }
}

#include "dol/boot_picture.h"
extern s16 fn_1_7B054(void);
extern MachineRecord *fn_1_36AD0(void);
extern void fn_1_154CD0(uintptr_t, u32);
extern void fn_1_3EF14(u32 *);
extern void fn_1_78950(void);
extern void fn_1_7899C(void);
extern void fn_1_F43F0(u8 *, u32 *, u32, u32, u32);
extern void fn_1_F444C(u8 *, u32 *, u32, f32);
static inline void ReplayWriteGhostByte_F3BC0(u32 value, u8 *buffer, u32 *bits) {
    fn_1_F43F0(buffer, bits, value, 8, 0x8C000);
}

void fn_1_F3BC0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 v2;
    u32 v3;
    u8 v8;
    u32 v9;
    ReplayBuffer *v28;
    u32 v12;
    u64 ghostOffset;
    struct { u8 a[0x14ac]; } loc_10;
    u32 loc_8[2];
    /* frame */
    u8 * t20;
    u8 * t21;
    u8 *v0;
    ReplayDriver *drv;
    fn_1_78950();
    v0 = lbl_801A63D0;
    fn_80008BEC(v0, 0, 0x8C000);
    loc_8[0] = 0;
    fn_1_3EF14((u32 *)&loc_10);
    fn_1_F43F0(v0, loc_8, (OSGetTick() & 0xFF), 8, 0x8C000);
    fn_1_F43F0(v0, loc_8, 5, 7, 0x8C000);
    fn_1_F43F0(v0, loc_8, fn_1_7B054(), 6, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->unk_98, 32, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->unk_9C, 32, 0x8C000);
    fn_1_F43F0(v0, loc_8, loc_10.a[9], 5, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_8B3A0.unk_8, 3, 0x8C000);
    fn_1_F43F0(v0, loc_8, loc_10.a[5], 2, 0x8C000);
    fn_1_F43F0(v0, loc_8, ((*(u32 *)&loc_10 & 0x20000) != 0), 1, 0x8C000);
    fn_1_F43F0(v0, loc_8, loc_10.a[4], 7, 0x8C000);
    v3 = 0;
    v2 = 0;
    while (v2 < loc_10.a[9]) {
    drv = &lbl_1_bss_7EFD8.buffer->drivers[v2];
    fn_1_F43F0(v0, loc_8, drv->human, 1, 0x8C000);
    fn_1_F43F0(v0, loc_8, drv->machine, 6, 0x8C000);
    fn_1_F43F0(v0, loc_8, drv->unk_4, 5, 0x8C000);
    fn_1_F43F0(v0, loc_8, drv->level, 7, 0x8C000);
    if (drv->human != 0) {
    fn_1_F43F0(v0, loc_8, drv->color, 2, 0x8C000);
    v12 = v2 * sizeof(MachineRecord);
    t20 = (u8 *)(fn_1_36AD0());
    v9 = ((MachineRecord *)(t20 + v12))->flags;
    t21 = (u8 *)(fn_1_36AD0());
    OSReport("%x %x %d\n", ((MachineRecord *)(t21 + v12))->flags, 0x80000000, v9);
    v8 = (v9 & 0x80000000) != 0;
    fn_1_F43F0(v0, loc_8, v8, 1, 0x8C000);
    if (v8 != 0) {
    v9 = 0;
    do {
    t20 = (u8 *)fn_1_36AD0();
    ghostOffset = v12 + v9;
    ReplayWriteGhostByte_F3BC0(t20[ghostOffset], v0, loc_8);
    } while (++v9 < sizeof(MachineRecord));
    }
    v3++;
    }
    v2++;
    }
    v3 = (v3 & 0xFF);
    v2 = 0;
    while (v2 < v3) {
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.unk_3C[v2], 1, 0x8C000);
    v2++;
    }
    v2 = 0;
    while (v2 < v3) {
    fn_1_F43F0(v0, loc_8, (lbl_1_bss_7EFD8.unk_38[v2] - 1), 2, 0x8C000);
    v2++;
    }
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.missed, 20, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->event_count, 8, 0x8C000);
    v2 = 0;
    while (v2 < (v28 = lbl_1_bss_7EFD8.buffer)->event_count) {
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].first_frame, 14, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].last_frame, 14, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].kind, 4, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].index, 5, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].value, 5, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].count, 5, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].result, 5, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->events[v2].stage, 5, 0x8C000);
    v9 = 0;
    while (v9 < lbl_1_bss_7EFD8.player_count) {
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].begin[v9].x);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].begin[v9].y);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].begin[v9].z);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].end[v9].x);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].end[v9].y);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].end[v9].z);
    v9++;
    }
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].stage_begin.x);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].stage_begin.y);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].stage_begin.z);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].stage_end.x);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].stage_end.y);
    fn_1_F444C(v0, loc_8, 0x8C000, lbl_1_bss_7EFD8.buffer->events[v2].stage_end.z);
    v2++;
    }
    v28->index = v28->end;
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->index, VERSION_SELECT(14, 14, 13), 0x8C000);
    v2 = 0;
    while (v2 <= (v28 = lbl_1_bss_7EFD8.buffer)->index) {
    fn_1_F43F0(v0, loc_8, v28->inputs[v2].requests, 8, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->inputs[v2].brake, 8, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->inputs[v2].pitch, 7, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->inputs[v2].side, 7, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->inputs[v2].count, 8, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->inputs[v2].steer, 8, 0x8C000);
    fn_1_F43F0(v0, loc_8, lbl_1_bss_7EFD8.buffer->inputs[v2].accel, 8, 0x8C000);
    v2++;
    }
    fn_1_154CD0((uintptr_t)v0, ((((loc_8[0] + 7) >> 3) + 31) & ~0x1F));
    fn_1_7899C();
}

void fn_1_F43F0(u8 *bits, u32 *position, u32 mask, u32 count, u32 limit) {
    u32 value;
    u32 index;
    u32 bit;

    while (count != 0) {
        value = *position;
        index = value >> 3;
        if (index >= limit) {
            return;
        }
        bit = value & 7;
        if ((mask & (1 << (count - 1))) != 0) {
            bits[index] |= 1 << bit;
        }
        value = *position;
        count--;
        *position = value + 1;
    }
}

void fn_1_F444C(u8 *out, u32 *pos, u32 limit, f32 value) {
    u32 mask;
    f32 input;
    u32 v;
    u32 bit;
    u32 index;
    u32 m;
    u32 count;

    input = value;
    fn_80008BA8(&mask, &input, 4);
    m = mask;
    count = 32;
    while (count != 0) {
        v = *pos;
        index = v >> 3;
        if (index >= limit) {
            return;
        }
        bit = v & 7;
        if ((m & (1u << (count - 1))) != 0) {
            out[index] |= 1u << bit;
        }
        v = *pos;
        count--;
        *pos = v + 1;
    }
}

struct fn_1_F453C_Arg0 {
    u8 unk_0[1];
};
struct fn_1_F453C_Arg1 {
    u32 unk_0;
};

u32 fn_1_F453C(struct fn_1_F453C_Arg0 *arg0, struct fn_1_F453C_Arg1 *arg1, u32 arg2) {
    u32 v1;
    s32 v2;
    u32 v3;

    v1 = arg2;
    v2 = 0;
    while (v1 != 0) {
        v3 = arg1->unk_0;
        if (((1 << (v3 & 0x7)) & arg0->unk_0[(v3 >> 3)]) != 0) {
            v2 = v2 | (1 << (v1 - 1));
        }
        v1--;
        arg1->unk_0++;
    }
    return v2;
}

u32 fn_1_F4594(void) {
    return lbl_1_bss_7EFD8.frame;
}

u32 fn_1_F45A4(void) {
    return lbl_1_bss_7EFD8.missed;
}

u32 fn_1_F45B4(void) {
    return ((PPC_CNTLZW(((lbl_1_bss_7EFD4 >> 4) & 0x1)) >> 5) & 0xFF);
}

s32 fn_1_F45CC(u32 key, ReplayEventInfo *out) {
    s32 out_count;
    ReplayState *state;
    ReplayEventInfo *dst;
    s32 i;
    ReplayEvent *event;

    key &= 0xffff;
    if (key > 0x7fff) {
        return 0;
    }
    out_count = 0;
    state = &lbl_1_bss_7EFD8;
    i = 0;
    event = state->buffer->events;
    while (i < state->buffer->event_count) {
        u16 first;
        u16 last;

        first = event->first_frame;
        if (key >= first) {
            last = event->last_frame;
            if (key <= last) {
                if (out_count < 30) {
                } else {
                    out_count = 29;
                }
                dst = &out[out_count];
                out_count++;
                dst->first_frame = first;
                dst->last_frame = event->last_frame;
                dst->kind = event->kind;
                dst->index = event->index;
                dst->count = event->count;
                dst->result = event->result;
                dst->stage = event->stage;
                dst->begin[0] = event->begin[0];
                dst->end[0] = event->end[0];
                dst->begin[1] = event->begin[1];
                dst->end[1] = event->end[1];
                dst->begin[2] = event->begin[2];
                dst->end[2] = event->end[2];
                dst->begin[3] = event->begin[3];
                dst->end[3] = event->end[3];
                dst->stage_begin = event->stage_begin;
                dst->stage_end = event->stage_end;
            }
        }
        i++;
        event++;
    }
    return out_count;
}

void fn_1_F4794(u16 value) {
    lbl_1_bss_7F01C = value;
}

void fn_1_F47A0(u32 value) {
    lbl_1_bss_7F020 = value;
}

u32 fn_1_F47AC(void) {
    u32 tick;
    u8 flags;

    tick = OSGetTick();
    flags = lbl_1_bss_7EFD4;
    if ((flags & 1) == 0) {
        return tick;
    }
    if (((flags >> 1) & 1) != 0) {
        lbl_1_bss_7F020 = tick;
    } else if (((flags >> 2) & 1) != 0) {
        tick = lbl_1_bss_7F020;
    }
    return tick;
}

struct fn_1_F4810_Arg0 { u8 unk_0[1]; };
struct fn_1_F4810_Arg1 { u8 unk_0; };
struct fn_1_F4810_Arg3 { u8 unk_0; };
struct fn_1_F4810_Arg4 { u8 unk_0; };
struct fn_1_F4810_Arg5 { u8 unk_0; };
struct fn_1_F4810_Arg6 { u8 unk_0; };

static inline s32 read_bits(struct fn_1_F4810_Arg0 *src, u32 *pos, s32 count) {
    s32 value = 0;
    while (count > 0) {
        if (src->unk_0[*pos >> 3] & (1 << (*pos & 7)))
            value |= 1 << (count - 1);
        count--;
        (*pos)++;
    }
    return value;
}

static inline s32 read_version_bits(struct fn_1_F4810_Arg0 *src, u32 *pos, s32 count) {
    s32 i;
    s32 n;
    s32 value;

    n = i = count;
    value = 0;
    for (; i > 0; i--) {
        if (src->unk_0[*pos >> 3] & (1 << (*pos & 7)))
            value |= 1 << (n - 1);
        n--;
        (*pos)++;
    }
    return value;
}

/* Three bytes of a read 0x81C0-byte record. The record arrives untyped, so MWCC recomputes its
 * address after the read loop instead of hoisting it out of the outer loop (retail). */
static inline void replay_copy_record_bytes(u8 *out, void *arg) {
    MachineRecord *record = arg;

    out[0] = record->parts[0].id;
    out[1] = record->parts[1].id;
    out[2] = record->parts[2].id;
}

void fn_1_F4810(struct fn_1_F4810_Arg0 *arg0, struct fn_1_F4810_Arg1 *arg1, u8 *arg2, struct fn_1_F4810_Arg3 *arg3, struct fn_1_F4810_Arg4 *arg4, struct fn_1_F4810_Arg5 *arg5, struct fn_1_F4810_Arg6 *arg6, u8 *arg7, u8 *arg8) {
    u32 pos = 8;
    u8 version;
    u8 id;
    u8 *out;
    s32 total;
    s32 index;
    u32 j;
    u8 present;
    version = read_version_bits(arg0, &pos, 7);
    arg1->unk_0 = read_bits(arg0, &pos, 6);
    read_bits(arg0, &pos, 32);
    read_bits(arg0, &pos, 32);
    arg6->unk_0 = read_bits(arg0, &pos, 5);
    arg5->unk_0 = read_bits(arg0, &pos, 3);
    arg4->unk_0 = read_bits(arg0, &pos, 2);
    pos += 8;
    out = arg8;
    total = 0;
    for (index = 0; index < arg6->unk_0; index++) {
        present = read_bits(arg0, &pos, 1);
        id = read_bits(arg0, &pos, 6);
        if (version >= 3) pos += 5;
        if (version >= 2) pos += 7;
        if (present) {
            *arg2 = id;
            pos += 2;
            if (version < 2) pos += 7;
            *arg7 = read_bits(arg0, &pos, 1);
            if (*arg7) {
                u8 buffer[sizeof(MachineRecord)];
                for (j = 0; j < sizeof(MachineRecord); j++) {
                    buffer[j] = read_bits(arg0, &pos, 8);
                }
                replay_copy_record_bytes(out, buffer);
            }
            out += 3;
            total++;
            arg7++;
            arg2++;
        }
    }
    arg3->unk_0 = total;
}

