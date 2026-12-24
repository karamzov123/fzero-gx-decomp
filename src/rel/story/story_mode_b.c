#include "game/machine_parameters.h"
#include "types.h"
#include "game/hud_source.h"
#include "game/pad_state.h"
#include "game/race_select.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/heap.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "font.h"


typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* the course of the current scenario (scenario_race_state) */
typedef struct StoryRaceState {
    u32 flags;
    u8 pad_4[0x8];
    u8 goal_player_count;
    u8 active_player_count;
} StoryRaceState;

/* one scenario trigger: type 0..3 are conditions, 4 is an action, 5 ends the list */
typedef struct StoryTrigger {
    u16 type;
    u16 opcode;
    intptr_t first_operand;
    intptr_t second_operand;
    s32 third_operand;
    intptr_t fourth_operand;
    f32 float_operand;
} StoryTrigger;

/* scenario state passed in by story_mode.c: 0x200 bytes of trigger flags, then counters */
typedef struct StoryContext {
    u32 done[0x80];
    s32 timers[8];
    s32 counters[8];
    u32 flags240;
    u32 flags244;
    s16 difficulty;
} StoryContext;


typedef struct StoryVehicle {
    u32 flags;
    u8 pad_4[0x78];
    Vec pos;
    u8 pad_88[0xF4];
    f32 speed;
    u8 pad_180[4];
    f32 energy;
    u8 pad_188[0x2FA];
    u8 destroy_count;
} StoryVehicle;

typedef struct StoryEventObject {
    u8 pad_0[0xE];
    s16 placed_object_index;
    u8 pad_10[0x44];
    Vec pos;
    u8 pad_60[0xD8];
    u64 flags;
} StoryEventObject;

typedef struct StoryTime {
    u8 pad_0[0x1EC];
    u8 race_min;
    u8 race_sec;
    u16 race_ms;
} StoryTime;

typedef struct StoryPlayer {
    u8 pad_0[0x115];
    u8 rank;
    u8 pad_116[2];
    s32 lap;
} StoryPlayer;


typedef struct StoryPlayerList {
    u8 pad_0[0x2C];
    StoryPlayer *records[4];
} StoryPlayerList;



extern s16 game_get_submode(void);
extern u8 car_get_rank(int);
extern StoryVehicle *car_get_body(int);
extern StoryTime *car_get_progress(s32);
extern s16 phys_count_remaining_objs(s16);
extern StoryEventObject *phys_get_obj(s16, s16);
extern u32 phys_get_obj_hit_car_mask(void *);
extern s16 phys_get_obj_count(s16);
extern s32 car_get_sect(u32);
extern f32 car_get_sect_ratio(u32);
extern u32 ghost_get_result(void);

s32 Scenario_EvalTrigger(StoryContext *context, StoryTrigger *trigger);
void Scenario_RunAction(StoryContext *context, StoryTrigger *trigger);
s32 Scenario_CompareS32(s32 op, s32 a, s32 b);
s32 Scenario_CompareF32(u32 op, f32 a, f32 b);


typedef struct { f32 x,y,z; } ActionVec;
typedef struct { u32 flags; u8 pad4[0x2e]; u8 mode; } CarControl;
typedef struct {
    u32 flags; s16 index; s16 kind; f32 mass,grip_limit,grip_factor,steer_torque;
    u8 pad18[0x7c]; ActionVec momentum,angular_momentum; u8 padac[0xd0];
    f32 speed; f32 air_pitch; f32 energy; u8 pad188[0x98];
    f32 accel_power,engine_speed,boost_thrust,top_speed_factor; u8 pad230[0xc]; f32 engine_speed_loss;
    u8 pad240[0x244]; CarControl *cpu_driver; u8 pad488[0x14]; void *progress;
    u8 pad4a0[0x13a]; u16 max_energy;
} ActionCar;
typedef struct { u8 pad[0x390]; u32 flags390; } Racer;

extern int fade_is_fade_in(void);
extern int game_is_restart_pending(void);
extern void game_init_race_state(void *setup, u8 first_operand, u8 time_limit_laps, u8 course, u8 show_rank_tags, u8 racers, u32 flags);
extern void game_set_time_limits(s32 context, s32 trigger, s32 gate1_seconds, s32 gate2_seconds, s32 gate3_seconds, u8 decrease_seconds);
extern void game_set_player_cars(u8 count, u8 *names, u8 *codes, u32 *values);
extern void game_set_rival_cars(u8 count, u8 *name_src, u8 *code_src, u32 *value_src);
extern void car_place_on_start_grid_at_speed(f32);
extern int car_phys_take_damage(void *,f32);
extern void *car_get_data(s8);
extern void car_set_override_color(void *,u32);
extern u32 car_get_flags(int);
extern void car_place_on_course(void *, f32, f32, f32, f32, int);
extern void car_init_ranking_without_race(void);
extern s32 coli_find_sect_at_distance(f32 *, s32, f32);
extern void coli_calc_road_frames(s32, f32, void *);
extern u8 *coli_get_state(void);
extern void coli_get_road_point(void *,f32,void *);
extern void car_phys_crash(void *);
extern void car_set_all_cpu_control(void);
extern void car_restore_all_player_control(void);
extern void camera_set_view_state(u8,s16);
extern s32 game_is_pause_flag_set(void);
extern void sound_bgm_play(void *, u8);
extern u32 sound_pending_flags;
#include "game/story_progress.h"
// sound_streams: .bss size 0x708, 6 refs from game.c (its first word is used here)
#include "game/sound_streams.h"

#if VERSION != VERSION_JPN
const GXColor black = {0, 0, 0, 0};

u8 scenario_fade_slot = 0;
#endif
StoryRaceState *scenario_race_state = NULL;
u8 scenario_time_limit = 0;
u32 scenario_stopped_timers = 0;
/* screen fade: color, state (0 is off), alpha and alpha step; Japan has a single black one */
#if VERSION == VERSION_JPN
u8 scenario_fade_modes;
f32 scenario_fade_alphas;
f32 scenario_fade_speeds;
#else
GXColor scenario_fade_colors[2];
u8 scenario_fade_modes[2];
f32 scenario_fade_alphas[2];
f32 scenario_fade_speeds[2];
u8 scenario_sounds_muted;
#endif
StoryTrigger *scenario_triggers;
u8 scenario_player_car;
u8 scenario_controller_port;
u8 scenario_course;
u8 scenario_lap_count;
u8 scenario_racer_count;
u8 scenario_next_game_mode;
u8 scenario_time_extension;
u32 scenario_race_flags;
/* slot tables: 4 player slots, 30 object slots */
u8 scenario_player_cars[4];
u8 scenario_player_colors[4];
u32 scenario_player_load_flags[4];
u8 scenario_rival_cars[30];
u8 scenario_rival_colors[30];
u32 scenario_rival_load_flags[30];
/* Unknown retail object: .bss 0x1A70, 1 bytes. No code or data in any REL refers to it. */
u8 story_unused_u8;

void Scenario_Init(StoryContext *context, StoryTrigger *triggers, StoryRaceState *race) {
#if VERSION != VERSION_JPN
    GXColor colors[2];
#endif
    u32 *p;
    u8 i;

    p = context->done;
    for (i = 0; i < 128; i++, p++) {
        *p = 0;
    }
    {
        s32 *q = context->counters;
        for (i = 0; i < 8; i++, q++) {
            *q = 0;
        }
    }
    {
        s32 *q = context->timers;
        for (i = 0; i < 8; i++, q++) {
            *q = -1;
        }
    }
    scenario_race_state = race;
    scenario_time_limit = 0;
    scenario_stopped_timers = 0;
#if VERSION == VERSION_JPN
    scenario_fade_modes = 0;
    scenario_fade_alphas = scenario_fade_speeds = 0.0f;
#else
    scenario_fade_slot = 0;
    colors[1] = colors[0] = black;
    for (i = 0; i < 2; i++) {
        scenario_fade_colors[i] = colors[i];
        scenario_fade_modes[i] = 0;
        scenario_fade_alphas[i] = scenario_fade_speeds[i] = 0.0f;
    }
    scenario_sounds_muted = 0;
#endif
    scenario_triggers = triggers;
}

static inline f32 clamp01(f32 x) {
    if (x < 0.0f) {
        return 0.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

void Scenario_Main(StoryContext *context) {
    StoryTrigger *t;
    s32 *timer;
    u32 i;
    u32 n;
    s32 ok;
#if VERSION != VERSION_JPN
    u8 k;
#endif

    t = scenario_triggers;
    timer = context->timers;
    for (i = 0; i < 8; i++, timer++) {
        if (!PPC_RLWNM(scenario_stopped_timers, (i + 1) & 31, 31, 31) && *timer >= 0) {
            (*timer)--;
        }
    }
    n = 0;
    while (t->type != 5) {
        ok = 1;
        while (t->type <= 3) {
            if (n >= 0x1000) {
                OSReport("Too Many Scenario Trigger\n\n");
                return;
            }
            if (PPC_RLWNM(context->done[n >> 5], ((n & 31) + 1) & 31, 31, 31)) {
                ok = 0;
                break;
            }
            if (t->type == 2 || t->type == 3) {
                if (Scenario_EvalTrigger(context, t)) {
                    ok = 0;
                    break;
                }
            } else if (!Scenario_EvalTrigger(context, t)) {
                ok = 0;
                break;
            }
            t++;
            n++;
        }
        if (ok) {
            StoryTrigger *p = t - 1;
            u32 j = n - 1;

            while (p->type <= 3 && j != -1) {
                if (p->type == 0 || p->type == 2) {
                    context->done[j >> 5] |= 0x80000000 >> (j & 31);
                }
                p--;
                j--;
            }
            while (t->type == 4) {
                Scenario_RunAction(context, t);
                t++;
            }
        } else {
            while (t->type <= 3) {
                t++;
                n++;
            }
            while (t->type == 4) {
                t++;
            }
        }
    }
#if VERSION == VERSION_JPN
    if (scenario_fade_modes) {
        scenario_fade_alphas += scenario_fade_speeds;
        scenario_fade_alphas = clamp01(scenario_fade_alphas);
    }
#else
    for (k = 0; k < 2; k++) {
        if (scenario_fade_modes[k]) {
            scenario_fade_alphas[k] += scenario_fade_speeds[k];
            scenario_fade_alphas[k] = clamp01(scenario_fade_alphas[k]);
        }
    }
#endif
}

#if VERSION == VERSION_JPN
void Scenario_Disp(void) {
    FontDrawPacket packet;

    if (scenario_fade_modes != 0) {
        static const GXColor black = {0, 0, 0, 0};

        packet = sprite_default_packet;
        packet.image = 18;
        packet.x = 0.0f;
        packet.y = 0.0f;
        packet.z = 300.0f;
        packet.flags = 5;
        packet.scale_x *= 640.0f / bitmap_get_image_width(18);
        packet.scale_y *= 480.0f / bitmap_get_image_width(18);
        packet.color = black;
        packet.alpha = scenario_fade_alphas;
        SprToBuf(&packet);
    }
}
#else
void Scenario_Disp(void) {
    FontDrawPacket packet;
    u8 i;

    for (i = 0; i < 2; i++) {
        if (scenario_fade_modes[i] != 0) {
            packet = sprite_default_packet;
            packet.image = 18;
            packet.x = 0.0f;
            packet.y = 0.0f;
            packet.z = 300.0f - i;
            packet.flags = 5;
            packet.scale_x *= 640.0f / bitmap_get_image_width(18);
            packet.scale_y *= 480.0f / bitmap_get_image_width(18);
            packet.color = scenario_fade_colors[i];
            packet.alpha = scenario_fade_alphas[i];
            SprToBuf(&packet);
        }
    }
}
#endif

static inline f32 storyDistanceSquared(const Vec *a, const Vec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    f32 result;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    result = x*x;
    result += y*y;
    result += z*z;
    return result;
}

s32 Scenario_EvalTrigger(StoryContext *context, StoryTrigger *trigger_arg) {
    u16 opcode;
    s32 result;
    StoryTrigger *trigger;
    trigger = trigger_arg;
    opcode = trigger_arg->opcode;
    result = 0;
    switch (opcode) {
    case 0: {
        u32 *flags = (u32 *)trigger->first_operand;
        s32 truth;
        switch ((intptr_t)flags) {
        case 0: flags = &context->flags244; break;
        case 1: flags = &context->flags240; break;
        }
        if (flags == (void *)-1) {
            result = 1;
            break;
        }
        truth = (s32)trigger->second_operand;
        if (*flags & trigger->third_operand) result = truth;
        else result = !truth;
        break;
    }
    case 1:
        result = Scenario_CompareS32((s32)trigger->second_operand, context->counters[trigger->first_operand], trigger->third_operand);
        break;
    case 6:
        if (scenario_race_state->active_player_count == 0) result = 1;
        break;
    case 2:
        if (game_get_submode() == 0x29) result = 1;
        break;
    case 3:
        if (scenario_race_state->goal_player_count != 0) result = 1;
        break;
    case 4: {
        StoryPlayerList *slot = (StoryPlayerList *)((u8 *)scenario_race_state + car_get_rank(scenario_player_car) * 4);
        if (slot->records[0]->rank == 0) result = 1;
        break;
    }
    case 5: {
        s32 value = (s32)trigger->second_operand;
        switch (trigger->first_operand) {
        case 0:
            if (car_get_body(value)->flags & 0x80) result = 1;
            break;
        case 1:
            if (car_get_body(scenario_player_car)->destroy_count >= value) result = 1;
            break;
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case 7: {
        s32 kind = (s32)trigger->first_operand;
        s32 op = (s32)trigger->second_operand;
        s32 value = trigger->third_operand;
        s32 current;
        if (kind == 8) {
            StoryTime *time = car_get_progress(scenario_player_car);
            current = time->race_sec * 1000 + time->race_min * 60000 + time->race_ms;
            value = value * 1000 / 60;
        } else {
            current = context->timers[kind];
        }
        result = Scenario_CompareS32(op, current, value);
        break;
    }
    case 8: {
        s32 b;
        s32 a;
        s32 c;
        s32 i;
        f32 radius;
        a = (s32)trigger->second_operand;
        b = trigger->third_operand;
        c = (s32)trigger->fourth_operand;
        radius = trigger->float_operand;
        switch (trigger->first_operand) {
        case 0:
            result = Scenario_CompareS32(b, phys_count_remaining_objs(a), c);
            break;
        case 1:
            if (b == -1) {
                b = (32 - c) & 31;
                for (i = 0; i < phys_get_obj_count(a); i++) {
                    if (PPC_RLWNM(phys_get_obj_hit_car_mask(phys_get_obj(a, i)), b, 31, 31)) {
                        result = 1;
                        break;
                    }
                }
            } else {
                result = PPC_RLWNM(phys_get_obj_hit_car_mask(phys_get_obj(a, b)), (32 - c) & 31, 31, 31) ? 1 : 0;
            }
            break;
        case 2:
            if (b == -1) {
                for (i = 0; i < phys_get_obj_count(a); i++) {
                    u32 flags = phys_get_obj_hit_car_mask(phys_get_obj(a, i));
                    if (flags & c) {
                        result = 1;
                        break;
                    }
                }
            } else {
                u32 flags = phys_get_obj_hit_car_mask(phys_get_obj(a, b));
                result = (flags & c) != 0;
            }
            break;
        case 3: {
            u64 flags = phys_get_obj(a, b)->flags;
            if (flags & (s64)c) result = 1;
            break;
        }
        case 4: {
            u64 flags = phys_get_obj(a, b)->flags;
            if (flags & ((s64)c << 32)) result = 1;
            break;
        }
        case 5: {
            StoryEventObject *object = phys_get_obj(a, b);
            StoryVehicle *vehicle = car_get_body(c);
            result = Scenario_CompareF32(4, storyDistanceSquared(&object->pos, &vehicle->pos), radius*radius);
            break;
        }
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case 9: {
        s32 op = (s32)trigger->second_operand;
        f32 value = trigger->float_operand;
        StoryVehicle *vehicle = car_get_body((s32)trigger->first_operand);
        result = Scenario_CompareF32(op, vehicle->speed, value);
        break;
    }
    case 10: {
        s32 id = (s32)trigger->first_operand;
        Vec *pos = (Vec *)trigger->second_operand;
        s32 op = trigger->third_operand;
        f32 radius = trigger->float_operand;
        StoryVehicle *vehicle;
        if ((intptr_t)pos == 0) pos = &car_get_body(scenario_player_car)->pos;
        vehicle = car_get_body(id);
        result = Scenario_CompareF32(op, storyDistanceSquared(pos, &vehicle->pos), radius*radius);
        break;
    }
    case 11: {
        u32 id;
        s32 op;
        s32 other;
        f32 value;
        id = (u32)trigger->first_operand;
        op = trigger->third_operand;
        value = trigger->float_operand;
        switch (trigger->second_operand) {
        case 0:
            result = Scenario_CompareS32(op, car_get_sect(id), (s32)trigger->fourth_operand);
            break;
        case 1:
            result = Scenario_CompareS32(op, car_get_sect(id), *(s32 *)trigger->fourth_operand);
            break;
        case 2:
            other = (s32)trigger->fourth_operand;
            if (other == car_get_sect(id)) {
                result = Scenario_CompareF32(op, car_get_sect_ratio(id), value);
            }
            break;
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case 12: {
        s32 kind;
        s32 op;
        s32 id;
        f32 value;
        f32 current;
        StoryVehicle *vehicle;
        id = (s32)trigger->first_operand;
        kind = (s32)trigger->second_operand;
        op = trigger->third_operand;
        value = trigger->float_operand;
        vehicle = car_get_body(id);
        switch (kind) {
        case 0: current = vehicle->energy; break;
        case 1: current = car_get_rank(id); break;
        default: OSReport("Trigger Error\n"); break;
        }
        result = Scenario_CompareF32(op, current, value);
        break;
    }
    case 13: {
        s32 truth = (s32)trigger->second_operand;
        s32 mask = trigger->third_operand;
        u32 flags = car_get_body((s32)trigger->first_operand)->flags;
        if (flags & mask) result = truth;
        else result = !truth;
        break;
    }
    case 14:
        switch (trigger->first_operand) {
        case 0: {
            result = (PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, 8) | PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, 9)) ? 1 : 0;
            break;
        }
        case 1: {
            u32 pressed = PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, 8);
            result = pressed;
            break;
        }
        case 2: {
            u32 pressed = PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, 9);
            result = pressed;
            break;
        }
        }
        break;
    case 15: {
        s32 op = (s32)trigger->second_operand;
        s32 value = trigger->third_operand;
        StoryPlayerList *slot = (StoryPlayerList *)((u8 *)scenario_race_state + car_get_rank((s32)trigger->first_operand) * 4);
        StoryPlayer *player = slot->records[0];
        result = Scenario_CompareS32(op, player->lap, value);
        break;
    }
    case 16:
        result = Scenario_CompareS32((s32)trigger->first_operand, context->difficulty, (s32)trigger->second_operand);
        break;
    case 17: {
        s32 id = (s32)trigger->first_operand;
        result = (ghost_get_result() == id) ? 1 : 0;
        break;
    }
    }
    return result;
}


s32 Scenario_CompareS32(s32 op, s32 a, s32 b) {
    s32 result = 0;

    switch (op) {
    case 0:
        if (a == b) {
            result = 1;
        }
        break;
    case 1:
        if (a != b) {
            result = 1;
        }
        break;
    case 2:
        if (a >= b) {
            result = 1;
        }
        break;
    case 3:
        if (a > b) {
            result = 1;
        }
        break;
    case 4:
        if (a <= b) {
            result = 1;
        }
        break;
    case 5:
        if (a < b) {
            result = 1;
        }
        break;
    default:
        OSReport("Trigger Error\n");
        break;
    }
    return result;
}

s32 Scenario_CompareF32(u32 op, f32 a, f32 b) {
    s32 result = 0;

    switch (op) {
    case 0:
        if (a == b) {
            result = 1;
        }
        break;
    case 1:
        if (a != b) {
            result = 1;
        }
        break;
    case 2:
        if (a >= b) {
            result = 1;
        }
        break;
    case 3:
        if (a > b) {
            result = 1;
        }
        break;
    case 4:
        if (a <= b) {
            result = 1;
        }
        break;
    case 5:
        if (a < b) {
            result = 1;
        }
        break;
    default:
        OSReport("Trigger Error\n");
        break;
    }
    return result;
}

static inline void set_slot(u8 *a,u8 *b,u32 *c,s32 slot,u32 car,u32 color,u32 flags) {
    a[slot]=car;
    b[slot]=color;
    c[slot]=flags;
}
static inline void clear_object_flags(StoryEventObject *obj,u32 high,u32 low) {
    obj->flags &= ~(((u64)high << 32) | low);
}
void Scenario_RunAction(StoryContext *context,StoryTrigger *trigger) {
    s32 i;
    s32 j;
    s32 end;
    s32 first;
    s32 op;
    s32 index;
    s32 value;
    s32 extra;
#if VERSION != VERSION_JPN
    if ((fade_is_active()!=0 && fade_is_fade_in()==0) || game_is_restart_pending()!=0)
        scenario_sounds_muted=1;
#endif
    switch (trigger->opcode) {
    case 0:
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand; value=trigger->third_operand;
        switch(op) {
        case 0:
            if(index<8) context->timers[index]=value;
            else if(index==9) for(i=0;i<8;i++) context->timers[i]=value;
            break;
        case 1:
            if(index<8) context->timers[index]+=value;
            else if(index==9) for(i=0;i<8;i++) context->timers[i]+=value;
            break;
        case 2:
            if(index<8) {
                if(value) scenario_stopped_timers |= 0x80000000U >> index;
                else scenario_stopped_timers &= ~(0x80000000U >> index);
            } else if(index==9) {
                for(i=0;i<8;i++) {
                    if(value) scenario_stopped_timers |= 0x80000000U >> index;
                    else scenario_stopped_timers &= ~(0x80000000U >> index);
                }
            }
            break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 20:
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand; value=trigger->third_operand;
        switch(op) {
        case 0:
            if(index<8) context->counters[index]=value;
            else if(index==8) for(i=0;i<8;i++) context->counters[i]=value;
            break;
        case 1:
            if(index<8) context->counters[index]+=value;
            else if(index==8) for(i=0;i<8;i++) context->counters[i]+=value;
            break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 1:
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand;
        switch(op) {
        case 1: scenario_course=index; break;
        case 2: scenario_lap_count=index; break;
        case 3: scenario_racer_count=index; break;
        case 0: scenario_next_game_mode=index; break;
        case 4: scenario_time_limit=index; break;
        case 5: scenario_time_extension=index; break;
        case 6: scenario_race_flags=index; break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 2:
        game_init_race_state(0,scenario_lap_count,1,scenario_course,
            scenario_next_game_mode,scenario_racer_count,scenario_race_flags);
        if(scenario_time_limit)
            game_set_time_limits(scenario_time_limit,scenario_time_extension,0,0,0,0);
        break;
    case 3:
        for(i=0;i<4;i++) {
            scenario_player_cars[i]=255;
            scenario_player_colors[i]=255;
            scenario_player_load_flags[i]=0;
        }
        for(j=0;j<30;j++) {
            scenario_rival_cars[j]=255;
            scenario_rival_colors[j]=255;
            scenario_rival_load_flags[j]=0;
        }
        break;
    case 4:
        scenario_controller_port=*(u8 *)trigger->first_operand;
        break;
    case 5: {
        s32 op,index,value;
        u8 *scan;
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand; value=trigger->third_operand;
        switch(op) {
        case 0:
            scenario_player_car=0;
            set_slot(scenario_player_cars,scenario_player_colors,scenario_player_load_flags,scenario_controller_port,index,value,0);
            break;
        case 1:
            for(i=0,scan=scenario_rival_cars;i<30 && *scan!=255;scan++,i++) {}
            if(i==30) OSReport("enemy car set error\n");
            set_slot(scenario_rival_cars,scenario_rival_colors,scenario_rival_load_flags,i,index,value,0);
            break;
        case 2:
            scenario_player_car=0;
            set_slot(scenario_player_cars,scenario_player_colors,scenario_player_load_flags,scenario_controller_port,index,value,0x100000);
            break;
        case 3:
            for(i=0,scan=scenario_rival_cars;i<30 && *scan!=255;scan++,i++) {}
            if(i==30) OSReport("enemy car set error\n");
            set_slot(scenario_rival_cars,scenario_rival_colors,scenario_rival_load_flags,i,index,value,0x100000);
            break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    }
    case 6:
        game_set_player_cars(1,scenario_player_cars,scenario_player_colors,scenario_player_load_flags);
        game_set_rival_cars((u8)(scenario_racer_count-1),scenario_rival_cars,scenario_rival_colors,scenario_rival_load_flags);
        break;
    case 7: {
        s32 op,index;
        u32 value,extra;
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand; value=trigger->third_operand; extra=(s32)trigger->fourth_operand;
        switch(op) {
        case 0:
            if(value!=-1) {
                s32 group=(s16)index;
                StoryEventObject *obj=(StoryEventObject *)phys_get_obj(group,value);
                obj->flags |= (u32)extra;
            } else {
    s16 k;
for(k=0;k<phys_get_obj_count(index);k++) {
                StoryEventObject *obj=(StoryEventObject *)phys_get_obj(index,k); obj->flags |= (u32)extra;
            }
}
            break;
        case 1:
            if(value!=-1) {
                s32 group=(s16)index;
                StoryEventObject *obj=(StoryEventObject *)phys_get_obj(group,value);
                obj->flags |= (u64)extra << 32;
            } else {
    s16 k;
for(k=0;k<phys_get_obj_count(index);k++) {
                StoryEventObject *obj=(StoryEventObject *)phys_get_obj(index,k); obj->flags |= (u64)extra << 32;
            }
}
            break;
        case 2:
            if(value!=-1) {
                s32 group=(s16)index;
                clear_object_flags((StoryEventObject *)phys_get_obj(group,value),0,extra);
            }
            else {
                s16 k;
                for(k=0;k<phys_get_obj_count(index);k++)
                    clear_object_flags((StoryEventObject *)phys_get_obj(index,k),0,extra);
            }
            break;
        case 3:
            if(value!=-1) {
                s32 group=(s16)index;
                clear_object_flags((StoryEventObject *)phys_get_obj(group,value),extra,0);
            }
            else {
                s16 k;
                for(k=0;k<phys_get_obj_count(index);k++)
                    clear_object_flags((StoryEventObject *)phys_get_obj(index,k),extra,0);
            }
            break;
        case 4: {
            u32 id=(value<<4)|extra;
            s32 j;
for(j=0;j<phys_get_obj_count(index);j++) {
                StoryEventObject *obj=(StoryEventObject *)phys_get_obj(index,j);
                if(obj->placed_object_index==id) clear_object_flags(obj,0,0x2000);
            }
            break;
        }
        default: OSReport("Action Error\n"); break;
        }
        break;
    }
    case 8: {
        s32 first, op, index;
        f32 *fp=0;
        u16 *sp=0;
        s32 end;
        f32 amount;
        f32 base;
        first=(s32)trigger->first_operand; index=(s32)trigger->second_operand; op=trigger->third_operand; amount=trigger->float_operand;
        if(first==99) {end=scenario_racer_count-1;first=0;}
        else if(first==98) {end=scenario_racer_count-1;first=1;}
        else end=first;
        {
for(i=first;i<=end;i++) {
            ActionCar *car=(ActionCar *)car_get_body(i);
            MachineParameterRecord *spec=&machine_parameters.entries[car->kind];
            switch(index) {
            case 9:
                if(op==1) {base=100.0f;sp=&car->max_energy;fp=&car->energy;}
                else {
                    base=car->max_energy; fp=&car->energy; sp=0;
                    if(op==2 && car->energy+amount>car->max_energy)
                        amount=car->max_energy-car->energy;
                }
                break;
            case 0: base=spec->weight; fp=&car->mass; break;
            case 1: base=spec->accel_power; fp=&car->accel_power; break;
            case 2: base=spec->top_speed_factor; fp=&car->top_speed_factor; break;
            case 3: op=0; car_place_on_start_grid_at_speed(amount); break;
            case 4: base=spec->grip_limit; fp=&car->grip_limit; break;
            case 5: base=spec->drift_grip_limit; fp=&car->grip_factor; break;
            case 6: op=0; car_phys_take_damage(car,amount); break;
            case 7: base=spec->steer_torque; fp=&car->steer_torque; break;
            case 8: base=spec->engine_speed_loss; fp=&car->engine_speed_loss; break;
            default: op=0; break;
            }
            if(amount==-10000000.0f) amount=base;
            if(sp) switch(op) {
            case 0: break;
            case 1: *sp=amount; break;
            case 2: *sp+=(s32)amount; break;
            case 3: *sp-=(s32)amount; break;
            default: OSReport("Action Error\n"); break;
            }
            if(fp) switch(op) {
            case 0: break;
            case 1: *fp=amount; break;
            case 2: *fp+=amount; break;
            case 3: *fp-=amount; break;
            default: OSReport("Action Error\n"); break;
            }
        }
}
        break;
    }
    case 9: {
        s32 selector, first, op, value, end;
        selector=(s32)trigger->first_operand; op=(s32)trigger->second_operand; value=trigger->third_operand;
        if(selector==99) {end=scenario_racer_count-1;first=0;}
        else if(selector==98) {end=scenario_racer_count-1;first=1;}
        else {end=selector;first=selector;}
        for(j=first;j<=end;j++) {
            ActionCar *car=(ActionCar *)car_get_body(j);
            switch(op) {
            case 0: car->flags=value; break;
            case 1: car->flags|=0x80000000U>>value; break;
            case 2: car->flags&=~(0x80000000U>>value); break;
            case 3: car->flags|=value; break;
            case 4: car->flags&=~value; break;
            default: OSReport("Action Error\n"); break;
            }
        }
        break;
    }
    case 10: {
        s32 selector, first, op, value, end;
        selector=(s32)trigger->first_operand; op=(s32)trigger->second_operand; value=trigger->third_operand;
        if(selector==99) {end=scenario_racer_count-1;first=0;}
        else if(selector==98) {end=scenario_racer_count-1;first=1;}
        else {end=selector;first=selector;}
        for(j=first;j<=end;j++) {
            Racer *racer=(Racer *)car_get_data(j);
            switch(op) {
            case 0: racer->flags390=value; break;
            case 1: racer->flags390|=0x80000000U>>value; break;
            case 2: racer->flags390&=~(0x80000000U>>value); break;
            case 3: racer->flags390|=value; break;
            case 4: racer->flags390&=~value; break;
            default: OSReport("Action Error\n"); break;
            }
        }
        break;
    }
    case 11: {
        u32 value;
        s32 first, end;
        first=(s32)trigger->first_operand; value=(u32)trigger->second_operand;
        if(first==99) {end=scenario_racer_count-1;first=0;}
        else if(first==98) {end=scenario_racer_count-1;first=1;}
        else end=first;
        for(i=first;i<=end;i++) {
            void *racer=car_get_data(i);
            car_set_override_color(racer,value);
        }
        break;
    }
    case 12: {
        f32 x=trigger->second_operand;
        f32 z=trigger->float_operand;
        f32 y=trigger->third_operand;
        ActionCar *car;
        u32 flags;
        index=(s32)trigger->first_operand;
        car=(ActionCar *)car_get_body(index);
        car_get_progress(index);
        flags=car_get_flags(index);
        car_place_on_course(car,y,z,1.0f,x,-1);
        car_init_ranking_without_race();
        car->flags=flags|(car->flags&0x400);
        break;
    }
    case 13: {
        f32 x=trigger->second_operand;
        f32 z=trigger->float_operand;
        f32 y=trigger->third_operand;
        ActionCar *car;
        u32 flags;
        f32 result;
        ActionVec pos;
        s32 entry;
        index=(s32)trigger->first_operand;
        car=(ActionCar *)car_get_body(index);
        car_get_progress(index);
        flags=car_get_flags(index);
        entry=coli_find_sect_at_distance(&result,0,x);
        coli_calc_road_frames(entry,result,0);
        coli_get_road_point((coli_get_state()+0x400),z,&pos);
        car_place_on_course(car,y,pos.x,pos.y,pos.z,entry);
        car_init_ranking_without_race();
        car->flags=flags|(car->flags&0x400);
        break;
    }
    case 14: {
        s32 first, i, op, value, end;
        first=(s32)trigger->first_operand; op=(s32)trigger->second_operand; value=trigger->third_operand;
        if(first==99) {end=scenario_racer_count-1;first=0;}
        else if(first==98) {end=scenario_racer_count-1;first=1;}
        else end=first;
        {
for(i=first;i<=end;i++) {
            CarControl *control=((ActionCar *)car_get_body(i))->cpu_driver;
            switch(op) {
            case -99: control->flags|=value; break;
            case -98: control->flags&=~value; break;
            case 0: control->flags&=~1;control->mode=0;break;
            default: control->flags|=1;control->mode=op;break;
            }
        }
}
        break;
    }
    case 15:
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand;
        switch(op) {
        case 0: story_progress.rival_car=index;break;
        case 1: story_progress.show_rank_tags=index;break;
        default: OSReport("Action Error\n");break;
        }
        break;
    case 16: {
        ActionCar *car=(ActionCar *)car_get_body((s32)trigger->first_operand);
        ActionVec a=car->momentum;
        ActionVec b=car->angular_momentum;
        f32 x=car->engine_speed;
        f32 y=car->speed;
        car_phys_crash(car);
        car->engine_speed=x;car->speed=y;
        car->momentum=a;car->angular_momentum=b;
        break;
    }
    case 17:
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand;
        switch(op) {
        case 0:
            if(index<8) hud_story_source.timer=(s32 *)&context->timers[index];
            else OSReport("Action Error\n");
            break;
        case 1: hud_story_source.speed=&((ActionCar *)car_get_body(index))->speed;break;
        case 2: hud_story_source.progress=((ActionCar *)car_get_body(index))->progress;break;
        case 3: hud_story_source.race_state=(u8 *)scenario_race_state;break;
        case 4: hud_story_source.speed_target_or_slot=index;break;
        case 5: hud_story_source.anim_time_offset=(f32 *)trigger->second_operand;break;
        default: OSReport("Action Error\n");break;
        }
        break;
    case 18:
        if(trigger->first_operand) car_set_all_cpu_control();
        else car_restore_all_player_control();
        break;
    case 19:
        op=(s32)trigger->first_operand; index=(s32)trigger->second_operand;
        switch(op) {
        case 0: camera_set_view_state(0,index);break;
        default: OSReport("Action Error\n");break;
        }
        break;
    case 21: {
        u32 *flags;
        s32 op,value;
        flags=(u32 *)trigger->second_operand; op=(s32)trigger->first_operand; value=trigger->third_operand;
        switch((intptr_t)flags) {
        case 0: flags=&context->flags244;break;
        case 1: flags=&context->flags240;break;
        case 2: flags=(u32 *)scenario_race_state;break;
        }
        switch(op) {
        case 0: *flags=value;break;
        case 1: *flags|=0x80000000U>>value;break;
        case 2: *flags&=~(0x80000000U>>value);break;
        case 3: *flags|=value;break;
        case 4: *flags&=~value;break;
        default: OSReport("Action Error\n");break;
        }
        break;
    }
    case 22: {
        void *handle;
        s32 op, extra, value;
        extra=trigger->third_operand;op=(s32)trigger->first_operand;value=(s32)trigger->second_operand;
        if(extra==0) handle=sound_streams->bgm;
        else handle=sound_streams->voice;
        switch(op) {
        case 0:
#if VERSION != VERSION_JPN
            if(!scenario_sounds_muted && !game_is_pause_flag_set())
#endif
                sound_se_play(value);
            break;
        case 1:
#if VERSION != VERSION_JPN
            if(!scenario_sounds_muted && !game_is_pause_flag_set())
#endif
                sound_bgm_play(handle, (u32)((u8)value));
            break;
        case 2: sound_fade_flags|=value;break;
        }
        break;
    }
    case 23: {
        s32 op;
        f32 amount;
        op=(s32)trigger->first_operand;amount=trigger->float_operand;
#if VERSION == VERSION_JPN
        switch(op) {
        case 0:
            scenario_fade_modes=0;
            scenario_fade_alphas=scenario_fade_speeds=0.0f;
            break;
        case 1:
            scenario_fade_modes=2;
            scenario_fade_alphas=0.0f;
            scenario_fade_speeds=amount;
            break;
        case 2:
            scenario_fade_modes=1;
            scenario_fade_alphas=1.0f;
            scenario_fade_speeds=-amount;
            break;
        }
#else
        switch(op) {
        case 0: {
            static const GXColor color={0, 0, 0, 0};
            u32 slot=(u8)(scenario_fade_slot);
            scenario_fade_colors[slot]=color;
            scenario_fade_modes[slot]=0;
            scenario_fade_speeds[slot]=0.0f;
            scenario_fade_alphas[slot]=0.0f;
            break;
        }
        case 1: {
            static const GXColor color={0, 0, 0, 0};
            u32 slot=(u8)(scenario_fade_slot);
            scenario_fade_colors[slot]=color;
            scenario_fade_modes[slot]=2;
            scenario_fade_alphas[slot]=0.0f;
            scenario_fade_speeds[slot]=amount;
            break;
        }
        case 2: {
            static const GXColor color={0, 0, 0, 0};
            u32 slot=(u8)(scenario_fade_slot);
            scenario_fade_colors[slot]=color;
            scenario_fade_modes[slot]=1;
            scenario_fade_alphas[slot]=1.0f;
            scenario_fade_speeds[slot]=-amount;
            break;
        }
        case 4: {
            static const GXColor color={0x40, 0, 0, 0};
            u32 slot=(u8)(scenario_fade_slot);
            scenario_fade_colors[slot]=color;
            scenario_fade_modes[slot]=1;
            scenario_fade_alphas[slot]=1.0f;
            scenario_fade_speeds[slot]=-amount;
            break;
        }
        case 3: {
            static const GXColor color={0x40, 0, 0, 0};
            u32 slot=(u8)(scenario_fade_slot);
            scenario_fade_colors[slot]=color;
            scenario_fade_modes[slot]=2;
            scenario_fade_alphas[slot]=0.0f;
            scenario_fade_speeds[slot]=amount;
            break;
        }
        }
        scenario_fade_slot++;
        if(scenario_fade_slot>=2) scenario_fade_slot--;
#endif
        break;
    }
    case 24: race_select.class_id=trigger->first_operand;break;
    }
#if VERSION != VERSION_JPN
    if(scenario_sounds_muted) sound_pending_flags&=~1;
#endif
}
