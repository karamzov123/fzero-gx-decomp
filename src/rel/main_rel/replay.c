#include "version.h"
#include "game/mode.h"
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
#include "rel/main_rel/screen_effect_api.h"
#include "rel/main_rel/enemy_ctrl_api.h"
#include "rel/main_rel/game_api.h"

u16 replay_unused_u16 = 0;
u8 replay_flags __attribute__((aligned(4))) = 0;
ReplayState replay_state;
u16 replay_input_end;
u32 replay_random_seed;

void replay_alloc(void) {
    ReplayBuffer *buffer;
    ReplayState *state;

    buffer = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(ReplayBuffer), "replay.c", VERSION_SELECT(0x75, 0x75, 0x76));
    state = &replay_state;
    state->buffer = buffer;
    replay_input_end = 0;
    buffer->index = 0;
    replay_flags = 0x29;
    state->was_paused = 0;
    state->at_first_input = 1;
    state->repeat[0] = 0;
    state->buttons[0] = 0;
    state->repeat[1] = 0;
    state->buttons[1] = 0;
    state->repeat[2] = 0;
    state->buttons[2] = 0;
    state->repeat[3] = 0;
    state->buttons[3] = 0;
    state->catch_up_frames = 0;
    state->desynced = 0;
}

extern u32 car_get_flags(int);
extern s8 car_get_count(void);
extern u8 car_get_port(int);
extern u8 replay_find_next_input(ReplayInput *, ReplayInput **, u8);
extern void replay_find_prev_input(ReplayInput *, ReplayInput **, u8);

void replay_update_input(PadControl *inputs, u8 *out, u8 *mask) {
    ReplayInput *entry;
    s32 n;
    u16 flags;
    u8 i;
    u32 port;
    u8 buttons;
    u8 new_frame;
    ReplayInput *base;

    entry = NULL;
    flags = replay_flags;
    base = replay_state.buffer->inputs;

    if (((flags >> 0) & 1) && !((flags >> 3) & 1) && !((flags >> 4) & 1)) {
        if ((flags >> 1) & 1) {
            new_frame = 0;
            for (i = 0; i < 4; i++) {
                if (i >= car_get_count()) {
                    break;
                }
                port = car_get_port(i);
                if (port == 0xFF) {
                    continue;
                }
                replay_find_prev_input(&base[replay_state.buffer->index], &entry, i);
                if (replay_state.was_paused) {
                    if (entry->count == 0) {
                        if (&base[replay_state.buffer->index] == entry) {
                            replay_state.buffer->index--;
                        }
                        replay_find_prev_input(entry - 1, &entry, i);
                    } else {
                        entry->count--;
                    }
                } else {
                    new_frame = 1;
                }
                buttons = (i & 3) | 4 | (inputs[port].requests & 0xF8);
                if (!replay_state.at_first_input && entry->requests == buttons && entry->steer == inputs[port].steer &&
                    entry->pitch == inputs[port].pitch && entry->slide == inputs[port].slide &&
                    entry->accel == inputs[port].accel && entry->brake == inputs[port].brake &&
                    entry->count < 0xFF) {
                    entry->count++;
                } else {
                    replay_find_next_input(entry, &entry, i);
                    if (entry - base >= replay_state.capacity) {
                        replay_flags |= 0x10;
                    } else {
                        entry->count = 0;
                        entry->requests = buttons;
                        entry->steer = inputs[port].steer;
                        entry->pitch = inputs[port].pitch;
                        entry->slide = inputs[port].slide;
                        entry->accel = inputs[port].accel;
                        entry->brake = inputs[port].brake;
                        replay_state.buffer->index = entry - base;
                    }
                }
            }
            if (new_frame) {
                replay_state.total_frames++;
            }
            replay_input_end = replay_state.buffer->end = replay_state.buffer->index;
        } else if ((flags >> 2) & 1) {
            for (i = 0; i < 4; i++) {
                if (replay_state.active[i] == 0 || (car_get_flags(i) & 0x04000000)) {
                    continue;
                }
                replay_find_prev_input(&base[replay_state.buffer->index], &entry, i);
                if (replay_state.was_paused) {
                    if (replay_state.repeat[i] == 0) {
                        if (&base[replay_state.buffer->index] == entry) {
                            replay_state.buffer->index--;
                        }
                        replay_find_prev_input(entry - 1, &entry, i);
                        replay_state.repeat[i] = entry->count;
                    } else {
                        replay_state.repeat[i]--;
                    }
                }
                inputs[i].requests = entry->requests & 0xF8;
                inputs[i].steer = entry->steer;
                inputs[i].pitch = entry->pitch;
                inputs[i].slide = entry->slide;
                inputs[i].accel = entry->accel;
                inputs[i].brake = entry->brake;
                if (replay_state.repeat[i] >= entry->count) {
                    replay_find_next_input(&base[replay_state.buffer->index], &entry, i);
                    n = entry - base;
                    if (n <= replay_input_end) {
                        replay_state.buffer->index = n;
                        replay_state.repeat[i] = 0;
                    }
                } else {
                    replay_state.repeat[i]++;
                }
                out[i] = inputs[i].requests & ~mask[i];
            }
            if (replay_state.buffer->index > replay_input_end) {
                replay_flags |= 0x10;
            }
        }
    }
}

void replay_find_prev_input(ReplayInput *value, ReplayInput **cursor, u8 index) {
    s32 target;
    ReplayInput *inputs;
    ReplayInput *entry;

    // Move backward through replay entries until the requested flag or boundary is found.
    target = (s32)((u8)(index | 4));
    inputs = replay_state.buffer->inputs;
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

u8 replay_find_next_input(ReplayInput *value, ReplayInput **cursor, u8 index_u8) {
    u32 index = index_u8;
    u8 target;
    u32 step;
    ReplayInput *inputs;
    u8 raw;
    u8 flags;

    target = (s32)((u8)(index | 4));
    inputs = replay_state.buffer->inputs;

    if (replay_state.at_first_input != 0) {
        replay_state.at_first_input = 0;
        step = 0;
    } else {
        step = 1;
    }
    *cursor = value + step;

    while (*cursor < inputs + replay_state.input_bytes) {
        raw = (*cursor)->requests;
        flags = raw & 7;
        if ((raw & 4) == 0 || flags == target) {
            break;
        }
        (*cursor)++;
    }

    return *cursor != inputs + replay_state.input_bytes;
}

void replay_free(void) {
    if ((replay_flags & 1) != 0) {
        alloc_free_to_heap(__OSCurrHeap, replay_state.buffer, "replay.c", VERSION_SELECT(0x19d, 0x19d, 0x19e));
        replay_state.buffer = NULL;
        replay_input_end = 0;
        replay_flags = 0;
    }
}

void replay_set_mode(u32 mode) {
    if ((replay_flags & 1) == 0) {
        return;
    }
    replay_flags = 1;
    if (mode == 0) {
        replay_flags |= 0x2A;
        replay_state.buffer->index = 0;
        replay_input_end = 0;
    } else if (mode == 1) {
        replay_flags |= 0x2C;
        replay_state.buffer->index = 0;
    }
}

void replay_start(void) {
    if ((replay_flags & 1) == 0) {
        return;
    }
    replay_flags &= ~0x28;
}

void replay_pause(void) {
    if ((replay_flags & 1) == 0) {
        return;
    }
    replay_flags |= 8;
}

// Clears the paused flag; the next recorded frame follows a pause.
void replay_resume(void) {
    u8 flags = replay_flags;

    if ((flags & 1) == 0) {
        return;
    }
    if (((flags >> 5) & 1) != 0) {
        return;
    }

    replay_flags = flags & ~8;
    replay_state.was_paused = 1;
}

u32 replay_is_playing(void) {
    u8 *flags = &replay_flags;

    if ((*flags & 1) == 0) {
        return 0;
    }
    return (*flags >> 2) & 1;
}

u32 replay_is_recording(void) {
    u8 flags = replay_flags;

    if ((flags & 1) == 0) {
        return 0;
    }
    return (u32)PPC_CNTLZW(((flags >> 2) & 1)) >> 5;
}

extern u32 game_rand_seed;
extern u8 car_get_rank(s32);
extern void game_get_race_state(RaceState *);
void replay_init_recording(void) {
    ReplayState *state;
    ReplayInput *inputs;
    s32 i;
    ReplayDriver *driver;
    s32 bit;
    RaceState race;

    state = &replay_state;
    inputs = state->buffer->inputs;
    game_get_race_state(&race);
    state->buffer->event_count = 0;
    i = 0;
    while (i < car_get_count()) {
        state->buffer->drivers[i].start_rank_order = race.rank_order[i];
        state->buffer->ranks[i] = car_get_rank(i);
        state->buffer->slots[i] = 0xffff;
        i++;
    }
    replay_state.player_count = race.player_count;
    replay_state.capacity = REPLAY_INPUT_MAX;
    replay_state.input_bytes = REPLAY_INPUT_MAX * 6;
    mem_util_set(inputs, 0, REPLAY_INPUT_MAX * 6);
    replay_input_end = 0;
    state->buffer->index = 0;
    replay_state.total_frames = 0;
    replay_state.frame = 0;
    replay_state.was_paused = 0;
    replay_state.at_first_input = 1;
    replay_state.repeat[0] = 0;
    replay_state.buttons[0] = 0;
    replay_state.done[0] = 0;
    replay_state.repeat[1] = 0;
    replay_state.buttons[1] = 0;
    replay_state.done[1] = 0;
    replay_state.repeat[2] = 0;
    replay_state.buttons[2] = 0;
    replay_state.done[2] = 0;
    replay_state.repeat[3] = 0;
    replay_state.buttons[3] = 0;
    replay_state.done[3] = 0;
    state->buffer->cpu_random_seed = enemy_ctrl_get_random_seed();
    state->buffer->random_seed = game_rand_seed;
    i = 0;
    while (i < race.racer_count) {
        driver = &state->buffer->drivers[i];
        if (i < race.player_count) driver->human = 1;
        else driver->human = 0;
        driver->car = game_get_racer_car(i);
        if (driver->human != 0) {
            driver->color = game_get_racer_color(i);
            for (bit = 0; bit < 8; bit++) {
                if ((u8)(1 << bit) == driver->color) {
                    driver->color = bit;
                    break;
                }
            }
            driver->balance = game_get_racer_balance(i);
        } else driver->balance = 50;
        i++;
    }
    replay_state.desynced = 0;
}

extern void replay_add_event(ReplayState *state, u8 index, u8 other_car_index, u8 kind, u8 rank);


typedef struct {
u16 event_count;
u8 ranks[4];
} ReplayRankTrack;
/* The bits of replay_flags by name. The most significant bit comes first on the console, last on a little-endian host. */
typedef struct {
#if defined(__MWERKS__) || __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
u8 unused_bit_80 : 1;
u8 unused_bit_40 : 1;
u8 not_started : 1;
u8 input_finished : 1;
u8 paused : 1;
u8 playback : 1;
u8 recording : 1;
u8 active : 1;
#else
u8 active : 1;
u8 recording : 1;
u8 playback : 1;
u8 paused : 1;
u8 input_finished : 1;
u8 not_started : 1;
u8 unused_bit_40 : 1;
u8 unused_bit_80 : 1;
#endif
} ReplayFlagBits;
extern s8 car_get_count(void);
extern u8 car_get_rank(s32);
extern u32 car_get_flags(int);
extern u8 car_get_port(int);
extern void car_get_pos(int, void *);
extern f32 car_get_course_gap(u32, s32);
static inline int replay_is_recording_inline(void) {
    if (!(*(ReplayFlagBits *)&replay_flags) .active) {
        return 0;
    }
    if ((*(ReplayFlagBits *)&replay_flags) .playback) {
        return 0;
    }
    return 1;
}
static inline int replay_is_paused(void) {
    return (*(ReplayFlagBits *)&replay_flags) .paused;
}
static inline void replay_update_rank(ReplayState *state, ReplayRankTrack *track, s8 count, s32 i, u8 value) {
    s32 j;
    u32 offset = i + 2;
    if (value != ((u8 *)track)[offset]) {
        for (j = 0; j < count; j++) {
            if (((u8 *)track)[offset] == car_get_rank(j)) {
                break;
            }
        }
        if (j != count && j != i) {
            replay_add_event(state, i, j, 0, value);
        }
        ((u8 *)track)[offset] = value;
    }
}


void ReplayInfoEncode(ReplayState *state) {
    ReplayRankTrack *track;
    s32 count;
    u32 k;
    s32 j;
    s32 i;
    u32 car_flags;
    u8 value;
    u8 has_port;
    u8 is_leader;
    u8 active;
    s8 slot;
    Vec3 pos;
    Vec3 other;
    f32 dz;
    f32 dy;
    f32 dx;
    track = (ReplayRankTrack *)&state->buffer->event_count;
    if (!replay_is_recording_inline() || replay_is_paused()) {
        return;
    }
    state->frame++;
    if (track->event_count >= 4) {
        return;
    }
    count = car_get_count();
    for (i = 0; i < count; i++) {
        value = car_get_rank(i);
        if (state->done[i] != 0) {
            continue;
        }
        car_flags = car_get_flags(i);
        is_leader = value == 0;
        slot = car_get_port(i);
        has_port = slot != -1;
        active = is_leader | has_port;
        if (is_leader && game_get_submode() == SMD_GAME_RACE && track->event_count == 0) {
            replay_add_event(state, i, i, 5, value);
            continue;
        }
        if (!active) {
            continue;
        }
        if (car_flags & 0x10000) {
            state->done[i] = 1;
            replay_add_event(state, i, i, 6, value);
        } else if (car_flags & 0x40000) {
            replay_add_event(state, i, i, 7, value);
        } else if (has_port) {
            if (car_flags & 0x2000000) {
                car_get_pos(i, &pos);
                k = i;
                for (j = i + 1; j < count; j++) {
                    car_get_pos(j, &other);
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
                        if (car_get_course_gap(k, j) < 5.0f) {
                            replay_add_event(state, i, j, 2, value);
                            break;
                        }
                    }
                }
            } else if (car_flags & 0x800000) {
                replay_add_event(state, i, i, 3, value);
            } else {
                replay_update_rank(state, track, count, i, value);
            }
        }
    }
}

extern void replay_add_event(ReplayState *state, u8 index, u8 other_car_index, u8 kind, u8 rank);


extern void car_get_pos(int, void *);
extern u8 car_get_index_at_rank(int index);


void replay_add_event(ReplayState *state, u8 index, u8 other_car_index, u8 kind, u8 rank) {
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
                if (event->other_car_index == other_car_index) {
                    hit = 1;
                } else {
                    event->other_car_index = other_car_index;
                    hit = 1;
                    event->rank = rank;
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
                car_get_pos(event->leader, &event->stage_end);
                for (i = 0; i < state->player_count; i++) {
                    car_get_pos(i, &event->end[i]);
                }
                return;
            }
        }
    }
    event = &state->buffer->events[state->buffer->event_count];
    state->buffer->slots[index] = state->buffer->event_count;
    state->buffer->event_count++;
    event->first_frame = event->last_frame = state->frame;
    event->car_index = index;
    event->other_car_index = other_car_index;
    event->kind = kind;
    if (kind == 0) {
        event->start_rank = rank - 1;
    } else {
        event->start_rank = rank;
    }
    event->rank = rank;
    event->leader = car_get_index_at_rank(0);
    car_get_pos(event->leader, &event->stage_begin);
    event->stage_end = event->stage_begin;
    for (i = 0; i < state->player_count; i++) {
        car_get_pos(i, &event->begin[i]);
        event->end[i] = event->begin[i];
    }
}

extern u8 car_get_port(int);
extern u32 car_get_flags(int);
extern u8 car_get_rank(s32 index);
extern void replay_add_event(ReplayState *state, u8 index, u8 other_car_index, u8 kind, u8 rank);

void replay_add_goal_events(void) {
    s32 index;

    if (replay_state.buffer->event_count == 0) {
        return;
    }

    for (index = 0; index < 4; index++) {
        if (index < game_race_state.racer_count &&
            (s8)car_get_port(index) != -1 &&
            replay_state.done[index] == 0 &&
            (car_get_flags(index) & 0x10000) != 0) {
            replay_add_event(&replay_state, index, index, 6, car_get_rank(index));
        }
    }
}

extern void *car_get_body(int);
typedef struct ReplayRacer {
    u8 pad_0[0x474];
    s8 port;
} ReplayRacer;
void replay_init_playback(void) {
    ReplayState *state;
    ReplayInput *start;
    ReplayInput *end;
    ReplayInput *input;
    s32 i;

    state = &replay_state;
    start = state->buffer->inputs;
    state->capacity = REPLAY_INPUT_MAX;
    state->input_bytes = REPLAY_INPUT_MAX * 6;
    mem_util_set(state->active, 0, sizeof(state->active));
    i = car_get_count();
    if (car_get_count() > 4) {
        i = 4;
    }
    end = start + i;
    for (input = start; input < end; input++) {
        replay_state.active[input->requests & 3] = 1;
    }
    for (i = 0; i < 4; i++) {
        if (replay_state.active[i] != 0) {
            ((ReplayRacer *)car_get_body(i))->port = state->buffer->index;
            state->buffer->index++;
        }
        replay_state.repeat[i] = 0;
        replay_state.buttons[i] = 0;
    }
    state->buffer->index--;
    replay_state.at_first_input = 0;
    replay_state.desynced = 0;
}

extern s32 replay_get_events_at_frame(u32 key, ReplayEventInfo *out);
extern void car_get_pos(int, void *);

void ReplayInfoDecode(ReplayState *state) {
    Vec3 pos;
    ReplayEventInfo events[30];
    ReplayEventInfo *event;
    s32 count;
    s32 i;
    u8 flags;
    s32 ok;

    flags = replay_flags;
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
    count = replay_get_events_at_frame((u16)state->frame, events);
    if (count <= 0) {
        return;
    }

    car_get_pos(0, &pos);
    event = events;
    for (i = 0; i < count; i++) {
        if (state->frame == event->first_frame &&
            (pos.x != event->begin[0].x ||
             pos.y != event->begin[0].y ||
             pos.z != event->begin[0].z)) {
            replay_state.desynced = 1;
        }
        event++;
    }
}

#include "dol/boot_picture.h"
extern MachineRecord *game_get_machine_records_ptr(void);
extern void rep_memcard_set_data(void *data, u32 size);
extern void game_get_race_state(RaceState *);
extern void replay_write_bits(u8 *, u32 *, u32, u32, u32);
extern void replay_write_f32(u8 *, u32 *, u32, f32);
void replay_pack(void) {
    u32 i;
    u32 human_count;
    u8 has_record;
    u32 flags_or_index;
    ReplayBuffer *buffer;
    u32 record_offset;
    u64 ghostOffset;
    RaceState race;
    u32 bit_pos[2];
    /* frame */
    u8 * records;
    u8 * records_again;
    u8 *stream;
    ReplayDriver *drv;
    screen_effect_suspend();
    stream = boot_picture_image_ptr;
    mem_util_set(stream, 0, 0x8C000);
    bit_pos[0] = 0;
    game_get_race_state(&race);
    replay_write_bits(stream, bit_pos, (OSGetTick() & 0xFF), 8, 0x8C000);
    replay_write_bits(stream, bit_pos, 5, 7, 0x8C000);
    replay_write_bits(stream, bit_pos, stage_get_course_id(), 6, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->cpu_random_seed, 32, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->random_seed, 32, 0x8C000);
    replay_write_bits(stream, bit_pos, race.racer_count, 5, 0x8C000);
    replay_write_bits(stream, bit_pos, race_select.class_id, 3, 0x8C000);
    replay_write_bits(stream, bit_pos, race.mode, 2, 0x8C000);
    replay_write_bits(stream, bit_pos, ((race.flags & 0x20000) != 0), 1, 0x8C000);
    replay_write_bits(stream, bit_pos, race.lap_count, 7, 0x8C000);
    human_count = 0;
    i = 0;
    while (i < race.racer_count) {
    drv = &replay_state.buffer->drivers[i];
    replay_write_bits(stream, bit_pos, drv->human, 1, 0x8C000);
    replay_write_bits(stream, bit_pos, drv->car, 6, 0x8C000);
    replay_write_bits(stream, bit_pos, drv->start_rank_order, 5, 0x8C000);
    replay_write_bits(stream, bit_pos, drv->balance, 7, 0x8C000);
    if (drv->human != 0) {
    replay_write_bits(stream, bit_pos, drv->color, 2, 0x8C000);
    record_offset = i * sizeof(MachineRecord);
    records = (u8 *)(game_get_machine_records_ptr());
    flags_or_index = ((MachineRecord *)(records + record_offset))->flags;
    records_again = (u8 *)(game_get_machine_records_ptr());
    OSReport("%x %x %d\n", ((MachineRecord *)(records_again + record_offset))->flags, 0x80000000, flags_or_index);
    has_record = (flags_or_index & 0x80000000) != 0;
    replay_write_bits(stream, bit_pos, has_record, 1, 0x8C000);
    if (has_record != 0) {
    flags_or_index = 0;
    do {
    records = (u8 *)game_get_machine_records_ptr();
    ghostOffset = record_offset + flags_or_index;
    replay_write_bits(stream, bit_pos, records[ghostOffset], 8, 0x8C000);
    } while (++flags_or_index < sizeof(MachineRecord));
    }
    human_count++;
    }
    i++;
    }
    human_count = (human_count & 0xFF);
    i = 0;
    while (i < human_count) {
    replay_write_bits(stream, bit_pos, replay_state.wheel_steering[i], 1, 0x8C000);
    i++;
    }
    i = 0;
    while (i < human_count) {
    replay_write_bits(stream, bit_pos, (replay_state.controller_kinds[i] - 1), 2, 0x8C000);
    i++;
    }
    replay_write_bits(stream, bit_pos, replay_state.total_frames, 20, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->event_count, 8, 0x8C000);
    i = 0;
    while (i < (buffer = replay_state.buffer)->event_count) {
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].first_frame, 14, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].last_frame, 14, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].kind, 4, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].car_index, 5, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].other_car_index, 5, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].start_rank, 5, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].rank, 5, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->events[i].leader, 5, 0x8C000);
    flags_or_index = 0;
    while (flags_or_index < replay_state.player_count) {
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].begin[flags_or_index].x);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].begin[flags_or_index].y);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].begin[flags_or_index].z);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].end[flags_or_index].x);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].end[flags_or_index].y);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].end[flags_or_index].z);
    flags_or_index++;
    }
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].stage_begin.x);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].stage_begin.y);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].stage_begin.z);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].stage_end.x);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].stage_end.y);
    replay_write_f32(stream, bit_pos, 0x8C000, replay_state.buffer->events[i].stage_end.z);
    i++;
    }
    buffer->index = buffer->end;
    replay_write_bits(stream, bit_pos, replay_state.buffer->index, VERSION_SELECT(14, 14, 13), 0x8C000);
    i = 0;
    while (i <= (buffer = replay_state.buffer)->index) {
    replay_write_bits(stream, bit_pos, buffer->inputs[i].requests, 8, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->inputs[i].slide, 8, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->inputs[i].accel, 7, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->inputs[i].brake, 7, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->inputs[i].count, 8, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->inputs[i].steer, 8, 0x8C000);
    replay_write_bits(stream, bit_pos, replay_state.buffer->inputs[i].pitch, 8, 0x8C000);
    i++;
    }
    rep_memcard_set_data(stream, ((((bit_pos[0] + 7) >> 3) + 31) & ~0x1F));
    screen_effect_resume();
}

void replay_write_bits(u8 *bits, u32 *position, u32 value, u32 count, u32 limit) {
    u32 pos;
    u32 index;
    u32 bit;

    while (count != 0) {
        pos = *position;
        index = pos >> 3;
        if (index >= limit) {
            return;
        }
        bit = pos & 7;
        if ((value & (1 << (count - 1))) != 0) {
            bits[index] |= 1 << bit;
        }
        pos = *position;
        count--;
        *position = pos + 1;
    }
}

void replay_write_f32(u8 *out, u32 *pos, u32 limit, f32 value) {
    u32 bits;
    f32 input;
    u32 v;
    u32 bit;
    u32 index;
    u32 m;
    u32 count;

    input = value;
    mem_util_copy(&bits, &input, 4);
    m = bits;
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

struct ReplayBitStream {
    u8 bytes[1];
};
struct ReplayBitCursor {
    u32 pos;
};

u32 replay_read_bits(struct ReplayBitStream *stream, struct ReplayBitCursor *bit_pos, u32 count) {
    u32 remaining;
    s32 result;
    u32 bit_index;

    remaining = count;
    result = 0;
    while (remaining != 0) {
        bit_index = bit_pos->pos;
        if (((1 << (bit_index & 0x7)) & stream->bytes[(bit_index >> 3)]) != 0) {
            result = result | (1 << (remaining - 1));
        }
        remaining--;
        bit_pos->pos++;
    }
    return result;
}

u32 replay_get_frame(void) {
    return replay_state.frame;
}

u32 replay_get_total_frames(void) {
    return replay_state.total_frames;
}

u8 replay_can_be_saved(void) {
    return ((PPC_CNTLZW(((replay_flags >> 4) & 0x1)) >> 5) & 0xFF);
}

s32 replay_get_events_at_frame(u32 key, ReplayEventInfo *out) {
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
    state = &replay_state;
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
                dst->car_index = event->car_index;
                dst->start_rank = event->start_rank;
                dst->rank = event->rank;
                dst->leader = event->leader;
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

void replay_set_input_end(u16 value) {
    replay_input_end = value;
}

void replay_set_random_seed(u32 value) {
    replay_random_seed = value;
}

u32 replay_pick_random_seed(void) {
    u32 tick;
    u8 flags;

    tick = OSGetTick();
    flags = replay_flags;
    if ((flags & 1) == 0) {
        return tick;
    }
    if (((flags >> 1) & 1) != 0) {
        replay_random_seed = tick;
    } else if (((flags >> 2) & 1) != 0) {
        tick = replay_random_seed;
    }
    return tick;
}

struct ReplayHeaderStream { u8 bytes[1]; };
struct ReplayCourseId { u8 course_id; };
struct ReplayHumanCount { u8 human_count; };
struct ReplayRaceMode { u8 race_mode; };
struct ReplayClassId { u8 class_id; };
struct ReplayRacerCount { u8 racer_count; };

static inline s32 read_bits(struct ReplayHeaderStream *src, u32 *pos, s32 count) {
    s32 value = 0;
    while (count > 0) {
        if (src->bytes[*pos >> 3] & (1 << (*pos & 7)))
            value |= 1 << (count - 1);
        count--;
        (*pos)++;
    }
    return value;
}

static inline s32 read_version_bits(struct ReplayHeaderStream *src, u32 *pos, s32 count) {
    s32 i;
    s32 n;
    s32 value;

    n = i = count;
    value = 0;
    for (; i > 0; i--) {
        if (src->bytes[*pos >> 3] & (1 << (*pos & 7)))
            value |= 1 << (n - 1);
        n--;
        (*pos)++;
    }
    return value;
}

/* Three bytes of a read 0x81C0-byte record. The record arrives untyped, so MWCC recomputes its
 * address after the read loop instead of hoisting it out of the outer loop (retail). */
static inline void replay_get_part_ids(u8 *out, void *machine_record) {
    MachineRecord *record = machine_record;

    out[0] = record->parts[0].id;
    out[1] = record->parts[1].id;
    out[2] = record->parts[2].id;
}

void replay_unpack_header(struct ReplayHeaderStream *stream, struct ReplayCourseId *course_id, u8 *cars, struct ReplayHumanCount *human_count, struct ReplayRaceMode *race_mode, struct ReplayClassId *class_id, struct ReplayRacerCount *racer_count, u8 *has_records, u8 *part_ids) {
    u32 pos = 8;
    u8 version;
    u8 id;
    u8 *out;
    s32 total;
    s32 index;
    u32 j;
    u8 human;
    version = read_version_bits(stream, &pos, 7);
    course_id->course_id = read_bits(stream, &pos, 6);
    read_bits(stream, &pos, 32);
    read_bits(stream, &pos, 32);
    racer_count->racer_count = read_bits(stream, &pos, 5);
    class_id->class_id = read_bits(stream, &pos, 3);
    race_mode->race_mode = read_bits(stream, &pos, 2);
    pos += 8;
    out = part_ids;
    total = 0;
    for (index = 0; index < racer_count->racer_count; index++) {
        human = read_bits(stream, &pos, 1);
        id = read_bits(stream, &pos, 6);
        if (version >= 3) pos += 5;
        if (version >= 2) pos += 7;
        if (human) {
            *cars = id;
            pos += 2;
            if (version < 2) pos += 7;
            *has_records = read_bits(stream, &pos, 1);
            if (*has_records) {
                u8 buffer[sizeof(MachineRecord)];
                for (j = 0; j < sizeof(MachineRecord); j++) {
                    buffer[j] = read_bits(stream, &pos, 8);
                }
                replay_get_part_ids(out, buffer);
            }
            out += 3;
            total++;
            has_records++;
            cars++;
        }
    }
    human_count->human_count = total;
}

