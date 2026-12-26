/* Runs the script of a story mission: conditions and actions. */
#include "game/sprite_flags.h"
#include "game/main_rel/car_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
#include "game/inline_math.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/alloc_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/coli_b_api.h"
#include "game/race_state.h"
#include "game/vec3.h"
#include "game/main_rel/cpu_driver.h"
#include "game/main_rel/car_types.h"
#include "game/story/story_mode_types.h"
#include "game/mode.h"
#include "game/main_rel/car_progress.h"
#include "game/machine_parameters.h"
#include "types.h"
#include "game/hud_source.h"
#include "game/pad_state.h"
#include "game/race_select.h"
#include "game/scene_work.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/heap.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "mathutil.h"
#include "game/pad.h"
#include "font.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/coli_api.h"
#include "rel/main_rel/phys_api.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/ghost_api.h"

extern CarProgress *car_get_progress(s32 index);

s32 Scenario_EvalTrigger(StoryContext *context, StoryTrigger *trigger);
void Scenario_RunAction(StoryContext *context, StoryTrigger *trigger);
s32 Scenario_CompareS32(s32 op, s32 a, s32 b);
s32 Scenario_CompareF32(u32 op, f32 a, f32 b);

extern void game_init_race_state(
    RaceState *setup, u8 lap_count, u8 time_limit_laps, u8 course_or_cup, u8 next_game_mode, u8 racers, u32 flags);
#include "game/story_progress.h"
#include "game/sound_streams.h"
#include "game/main_rel/phys_types.h"

#if VERSION != VERSION_JPN
const GXColor black = {0, 0, 0, 0};

u8 scenario_fade_slot = 0;
#endif
RaceState *scenario_race_state = NULL;
u8 scenario_time_limit = 0;
u32 scenario_stopped_timers = 0;
/* screen fade: color, state (0 is off), alpha and alpha step; Japan has a single black one */
/* scenario_fade_modes */
enum {
    SCENARIO_FADE_NONE = 0,
    SCENARIO_FADE_IN = 1, /* the coloured cover clears */
    SCENARIO_FADE_OUT = 2,
};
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

void Scenario_Init(StoryContext *context, StoryTrigger *triggers, RaceState *race) {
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
    scenario_fade_modes = SCENARIO_FADE_NONE;
    scenario_fade_alphas = scenario_fade_speeds = 0.0f;
#else
    scenario_fade_slot = 0;
    colors[1] = colors[0] = black;
    for (i = 0; i < 2; i++) {
        scenario_fade_colors[i] = colors[i];
        scenario_fade_modes[i] = SCENARIO_FADE_NONE;
        scenario_fade_alphas[i] = scenario_fade_speeds[i] = 0.0f;
    }
    scenario_sounds_muted = 0;
#endif
    scenario_triggers = triggers;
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
        if (!BIT_TEST_MSB(scenario_stopped_timers, i) && *timer >= 0) {
            (*timer)--;
        }
    }
    n = 0;
    while (t->type != SCRIPT_END) {
        ok = 1;
        while (t->type <= SCRIPT_WHILE_NOT) {
            if (n >= 0x1000) {
                OSReport("Too Many Scenario Trigger\n\n");
                return;
            }
            if (BIT_TEST_MSB(context->done[n >> 5], n & 31)) {
                ok = 0;
                break;
            }
            if (t->type == SCRIPT_ONCE_NOT || t->type == SCRIPT_WHILE_NOT) {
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

            while (p->type <= SCRIPT_WHILE_NOT && j != -1) {
                if (p->type == SCRIPT_ONCE || p->type == SCRIPT_ONCE_NOT) {
                    context->done[j >> 5] |= 0x80000000 >> (j & 31);
                }
                p--;
                j--;
            }
            while (t->type == SCRIPT_DO) {
                Scenario_RunAction(context, t);
                t++;
            }
        } else {
            while (t->type <= SCRIPT_WHILE_NOT) {
                t++;
                n++;
            }
            while (t->type == SCRIPT_DO) {
                t++;
            }
        }
    }
#if VERSION == VERSION_JPN
    if (scenario_fade_modes) {
        scenario_fade_alphas += scenario_fade_speeds;
        scenario_fade_alphas = clamp_unit(scenario_fade_alphas);
    }
#else
    for (k = 0; k < 2; k++) {
        if (scenario_fade_modes[k]) {
            scenario_fade_alphas[k] += scenario_fade_speeds[k];
            scenario_fade_alphas[k] = clamp_unit(scenario_fade_alphas[k]);
        }
    }
#endif
}

#if VERSION == VERSION_JPN
void Scenario_Disp(void *context) {
    FontDrawPacket packet;

    if (scenario_fade_modes != SCENARIO_FADE_NONE) {
        static const GXColor black = {0, 0, 0, 0};

        packet = sprite_default_packet;
        packet.image = BMP_WHITE_MASK8X8;
        packet.x = 0.0f;
        packet.y = 0.0f;
        packet.z = 300.0f;
        packet.flags = SPRITE_TOP_LEFT;
        packet.scale_x *= 640.0f / bitmap_get_image_width(BMP_WHITE_MASK8X8);
        packet.scale_y *= 480.0f / bitmap_get_image_width(BMP_WHITE_MASK8X8);
        packet.color = black;
        packet.alpha = scenario_fade_alphas;
        SprToBuf(&packet);
    }
}
#else
void Scenario_Disp(void *context) {
    FontDrawPacket packet;
    u8 i;

    for (i = 0; i < 2; i++) {
        if (scenario_fade_modes[i] != SCENARIO_FADE_NONE) {
            packet = sprite_default_packet;
            packet.image = BMP_WHITE_MASK8X8;
            packet.x = 0.0f;
            packet.y = 0.0f;
            packet.z = 300.0f - i;
            packet.flags = SPRITE_TOP_LEFT;
            packet.scale_x *= 640.0f / bitmap_get_image_width(BMP_WHITE_MASK8X8);
            packet.scale_y *= 480.0f / bitmap_get_image_width(BMP_WHITE_MASK8X8);
            packet.color = scenario_fade_colors[i];
            packet.alpha = scenario_fade_alphas[i];
            SprToBuf(&packet);
        }
    }
}
#endif

/* Evaluates the condition of a story script line, such as a flag, timer, place or position on the course. Returns
 * whether it holds. */
s32 Scenario_EvalTrigger(StoryContext *context, StoryTrigger *trigger_arg) {
    u16 opcode;
    s32 result;
    StoryTrigger *trigger;
    trigger = trigger_arg;
    opcode = trigger_arg->opcode;
    result = 0;
    switch (opcode) {
    case IF_FLAG: {
        u32 *flags = (u32 *)trigger->first_operand;
        s32 truth;
        switch ((intptr_t)flags) {
        case SCRIPT_FLAGS_RESULT: flags = &context->result_flags; break;
        case SCRIPT_FLAGS_EVENTS: flags = &context->event_flags; break;
        }
        if (flags == (void *)SCRIPT_ALWAYS) {
            result = 1;
            break;
        }
        truth = (s32)trigger->second_operand;
        if (*flags & trigger->third_operand) result = truth;
        else result = !truth;
        break;
    }
    case IF_COUNTER:
        result = Scenario_CompareS32((s32)trigger->second_operand, context->counters[trigger->first_operand], trigger->third_operand);
        break;
    case IF_NO_ACTIVE_PLAYER:
        if (scenario_race_state->active_player_count == 0) result = 1;
        break;
    case IF_RACING:
        if (game_get_submode() == SMD_GAME_RACE) result = 1;
        break;
    case IF_PLAYER_GOAL:
        if (scenario_race_state->goal_player_count != 0) result = 1;
        break;
    case IF_PLAYER_FIRST: {
        CarProgress *racer = scenario_race_state->records[car_get_rank(scenario_player_car)];
        if (racer->rank == 0) result = 1;
        break;
    }
    case IF_WRECKED: {
        s32 value = (s32)trigger->second_operand;
        switch (trigger->first_operand) {
        case WRECKED_CAR:
            if (car_get_body(value)->flags & BODY_ENERGY_OUT) result = 1;
            break;
        case WRECKED_BY_PLAYER:
            if (car_get_body(scenario_player_car)->destroy_count >= value) result = 1;
            break;
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case IF_TIMER: {
        s32 kind = (s32)trigger->first_operand;
        s32 op = (s32)trigger->second_operand;
        s32 value = trigger->third_operand;
        s32 current;
        if (kind == SCRIPT_RACE_TIME) {
            CarProgress *progress = car_get_progress(scenario_player_car);
            current = progress->race_time.sec * 1000 + progress->race_time.min * 60000 + progress->race_time.ms;
            value = value * 1000 / 60;
        } else {
            current = context->timers[kind];
        }
        result = Scenario_CompareS32(op, current, value);
        break;
    }
    case IF_OBJECT: {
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
        case OBJECT_COUNT_LEFT:
            result = Scenario_CompareS32(b, phys_count_remaining_objs(a), c);
            break;
        case OBJECT_HIT_BY_CAR:
            if (b == -1) {
                b = (32 - c) & 31;
                for (i = 0; i < phys_get_obj_count(a); i++) {
                    if (PPC_RLWNM(phys_get_obj_hit_car_mask(phys_get_obj(a, i)), b, 31, 31)) {
                        result = 1;
                        break;
                    }
                }
            } else {
                result = BIT_TEST(phys_get_obj_hit_car_mask(phys_get_obj(a, b)), c) ? 1 : 0;
            }
            break;
        case OBJECT_HIT_BY_MASK:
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
        case OBJECT_HAS_FLAGS: {
            u64 flags = phys_get_obj(a, b)->flags;
            if (flags & (s64)c) result = 1;
            break;
        }
        case OBJECT_HAS_HIGH_FLAGS: {
            u64 flags = phys_get_obj(a, b)->flags;
            if (flags & ((s64)c << 32)) result = 1;
            break;
        }
        case OBJECT_NEAR_CAR: {
            PhysObj *object = phys_get_obj(a, b);
            CarBody *vehicle = car_get_body(c);
            result = Scenario_CompareF32(COMPARE_LE, vec3_distance_sq(&object->pos, &vehicle->pos), radius*radius);
            break;
        }
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case IF_CAR_SPEED: {
        s32 op = (s32)trigger->second_operand;
        f32 value = trigger->float_operand;
        CarBody *vehicle = car_get_body((s32)trigger->first_operand);
        result = Scenario_CompareF32(op, vehicle->speed, value);
        break;
    }
    case IF_CAR_NEAR: {
        s32 id = (s32)trigger->first_operand;
        Vec3 *pos = (Vec3 *)trigger->second_operand;
        s32 op = trigger->third_operand;
        f32 radius = trigger->float_operand;
        CarBody *vehicle;
        if ((intptr_t)pos == 0) pos = &car_get_body(scenario_player_car)->pos;
        vehicle = car_get_body(id);
        result = Scenario_CompareF32(op, vec3_distance_sq(pos, &vehicle->pos), radius*radius);
        break;
    }
    case IF_CAR_SECT: {
        u32 id;
        s32 op;
        s32 other;
        f32 value;
        id = (u32)trigger->first_operand;
        op = trigger->third_operand;
        value = trigger->float_operand;
        switch (trigger->second_operand) {
        case SECT_NUMBER:
            result = Scenario_CompareS32(op, car_get_sect(id), (s32)trigger->fourth_operand);
            break;
        case SECT_AT_ADDRESS:
            result = Scenario_CompareS32(op, car_get_sect(id), *(s32 *)trigger->fourth_operand);
            break;
        case SECT_RATIO:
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
    case IF_CAR_STATE: {
        s32 kind;
        s32 op;
        s32 id;
        f32 value;
        f32 current;
        CarBody *vehicle;
        id = (s32)trigger->first_operand;
        kind = (s32)trigger->second_operand;
        op = trigger->third_operand;
        value = trigger->float_operand;
        vehicle = car_get_body(id);
        switch (kind) {
        case CAR_STATE_ENERGY: current = vehicle->energy; break;
        case CAR_STATE_RANK: current = car_get_rank(id); break;
        default: OSReport("Trigger Error\n"); break;
        }
        result = Scenario_CompareF32(op, current, value);
        break;
    }
    case IF_CAR_FLAG: {
        s32 truth = (s32)trigger->second_operand;
        s32 mask = trigger->third_operand;
        u32 flags = car_get_body((s32)trigger->first_operand)->flags;
        if (flags & mask) result = truth;
        else result = !truth;
        break;
    }
    case IF_BUTTON:
        switch (trigger->first_operand) {
        case BUTTON_A_OR_B: {
            result = (PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, PAD_A) |
                         PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, PAD_B))
                ? 1
                : 0;
            break;
        }
        case BUTTON_A: {
            u32 pressed = PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, PAD_A);
            result = pressed;
            break;
        }
        case BUTTON_B: {
            u32 pressed = PAD_BIT(pad_buttons[scenario_controller_port].pressed.buttons, PAD_B);
            result = pressed;
            break;
        }
        }
        break;
    case IF_LAP: {
        s32 op = (s32)trigger->second_operand;
        s32 value = trigger->third_operand;
        CarProgress *racer = scenario_race_state->records[car_get_rank((s32)trigger->first_operand)];
        result = Scenario_CompareS32(op, racer->lap, value);
        break;
    }
    case IF_DIFFICULTY:
        result = Scenario_CompareS32((s32)trigger->first_operand, context->difficulty, (s32)trigger->second_operand);
        break;
    case IF_GHOST_RESULT: {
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
    case COMPARE_EQ:
        if (a == b) {
            result = 1;
        }
        break;
    case COMPARE_NE:
        if (a != b) {
            result = 1;
        }
        break;
    case COMPARE_GE:
        if (a >= b) {
            result = 1;
        }
        break;
    case COMPARE_GT:
        if (a > b) {
            result = 1;
        }
        break;
    case COMPARE_LE:
        if (a <= b) {
            result = 1;
        }
        break;
    case COMPARE_LT:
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
    case COMPARE_EQ:
        if (a == b) {
            result = 1;
        }
        break;
    case COMPARE_NE:
        if (a != b) {
            result = 1;
        }
        break;
    case COMPARE_GE:
        if (a >= b) {
            result = 1;
        }
        break;
    case COMPARE_GT:
        if (a > b) {
            result = 1;
        }
        break;
    case COMPARE_LE:
        if (a <= b) {
            result = 1;
        }
        break;
    case COMPARE_LT:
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

static inline void set_slot(u8 *a, u8 *b, u32 *c, s32 slot, u32 car, u32 color, u32 flags) {
    a[slot] = car;
    b[slot] = color;
    c[slot] = flags;
}
static inline void clear_object_flags(PhysObj *obj,u32 high,u32 low) {
    obj->flags &= ~(((u64)high << 32) | low);
}
/* Carries out the action of a story script line: timers, counters, race rules, machines, objects and messages. */
void Scenario_RunAction(StoryContext *context, StoryTrigger *trigger) {
    s32 i;
    s32 j;
    s32 op;
    s32 index;
    s32 value;
#if VERSION != VERSION_JPN
    if ((fade_is_active() != 0 && fade_is_fade_in() == 0) || game_is_restart_pending() != 0)
        scenario_sounds_muted = 1;
#endif
    switch (trigger->opcode) {
    case DO_TIMER:
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        value = trigger->third_operand;
        switch (op) {
        case TIMER_SET:
            if (index < 8)
                context->timers[index] = value;
            else if (index == SCRIPT_ALL_TIMERS)
                for (i = 0; i < 8; i++)
                    context->timers[i] = value;
            break;
        case TIMER_ADD:
            if (index < 8)
                context->timers[index] += value;
            else if (index == SCRIPT_ALL_TIMERS)
                for (i = 0; i < 8; i++)
                    context->timers[i] += value;
            break;
        case TIMER_STOP:
            if (index < 8) {
                if (value)
                    scenario_stopped_timers |= 0x80000000U >> index;
                else
                    scenario_stopped_timers &= ~(0x80000000U >> index);
            } else if (index == SCRIPT_ALL_TIMERS) {
                for (i = 0; i < 8; i++) {
                    if (value)
                        scenario_stopped_timers |= 0x80000000U >> index;
                    else
                        scenario_stopped_timers &= ~(0x80000000U >> index);
                }
            }
            break;
        default:
            OSReport("Action Error\n");
            break;
        }
        break;
    case DO_COUNTER:
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        value = trigger->third_operand;
        switch (op) {
        case COUNTER_SET:
            if (index < 8)
                context->counters[index] = value;
            else if (index == SCRIPT_ALL_COUNTERS)
                for (i = 0; i < 8; i++)
                    context->counters[i] = value;
            break;
        case COUNTER_ADD:
            if (index < 8)
                context->counters[index] += value;
            else if (index == SCRIPT_ALL_COUNTERS)
                for (i = 0; i < 8; i++)
                    context->counters[i] += value;
            break;
        default:
            OSReport("Action Error\n");
            break;
        }
        break;
    case DO_RACE_RULE:
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        switch (op) {
        case RULE_COURSE:
            scenario_course = index;
            break;
        case RULE_LAPS:
            scenario_lap_count = index;
            break;
        case RULE_RACERS:
            scenario_racer_count = index;
            break;
        case RULE_NEXT_MODE:
            scenario_next_game_mode = index;
            break;
        case RULE_TIME_LIMIT:
            scenario_time_limit = index;
            break;
        case RULE_TIME_EXTENSION:
            scenario_time_extension = index;
            break;
        case RULE_RACE_FLAGS:
            scenario_race_flags = index;
            break;
        default:
            OSReport("Action Error\n");
            break;
        }
        break;
    case DO_INIT_RACE:
        game_init_race_state(0, scenario_lap_count, 1, scenario_course, scenario_next_game_mode, scenario_racer_count,
            scenario_race_flags);
        if (scenario_time_limit)
            game_set_time_limits(scenario_time_limit, scenario_time_extension, 0, 0, 0, 0);
        break;
    case DO_CLEAR_CARS:
        for (i = 0; i < 4; i++) {
            scenario_player_cars[i] = 255;
            scenario_player_colors[i] = 255;
            scenario_player_load_flags[i] = 0;
        }
        for (j = 0; j < 30; j++) {
            scenario_rival_cars[j] = 255;
            scenario_rival_colors[j] = 255;
            scenario_rival_load_flags[j] = 0;
        }
        break;
    case DO_CONTROLLER:
        scenario_controller_port = *(u8 *)trigger->first_operand;
        break;
    case DO_ADD_CAR: {
        s32 op, index, value;
        u8 *scan;
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        value = trigger->third_operand;
        switch (op) {
        case ADD_PLAYER:
            scenario_player_car = 0;
            set_slot(scenario_player_cars, scenario_player_colors, scenario_player_load_flags, scenario_controller_port,
                index, value, 0);
            break;
        case ADD_RIVAL:
            for (i = 0, scan = scenario_rival_cars; i < 30 && *scan != 255; scan++, i++) {
            }
            if (i == 30)
                OSReport("enemy car set error\n");
            set_slot(scenario_rival_cars, scenario_rival_colors, scenario_rival_load_flags, i, index, value, 0);
            break;
        case ADD_PLAYER_COMMON:
            scenario_player_car = 0;
            set_slot(scenario_player_cars, scenario_player_colors, scenario_player_load_flags, scenario_controller_port,
                index, value, CAR_FLAG_COMMON_FILES);
            break;
        case ADD_RIVAL_COMMON:
            for (i = 0, scan = scenario_rival_cars; i < 30 && *scan != 255; scan++, i++) {
            }
            if (i == 30)
                OSReport("enemy car set error\n");
            set_slot(scenario_rival_cars, scenario_rival_colors, scenario_rival_load_flags, i, index, value, CAR_FLAG_COMMON_FILES);
            break;
        default:
            OSReport("Action Error\n");
            break;
        }
        break;
    }
    case DO_SET_CARS:
        game_set_player_cars(1, scenario_player_cars, scenario_player_colors, scenario_player_load_flags);
        game_set_rival_cars((scenario_racer_count - 1), scenario_rival_cars, scenario_rival_colors,
            scenario_rival_load_flags);
        break;
    case DO_OBJECT_FLAGS: {
        s32 op, index;
        u32 value, extra;
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        value = trigger->third_operand;
        extra = (s32)trigger->fourth_operand;
        switch (op) {
        case OBJECT_FLAGS_SET_LOW:
            if (value != -1) {
                s32 group = index;
                PhysObj *obj = phys_get_obj(group, value);
                obj->flags |= extra;
            } else {
                s16 k;
                for (k = 0; k < phys_get_obj_count(index); k++) {
                    PhysObj *obj = phys_get_obj(index, k);
                    obj->flags |= extra;
                }
            }
            break;
        case OBJECT_FLAGS_SET_HIGH:
            if (value != -1) {
                s32 group = index;
                PhysObj *obj = phys_get_obj(group, value);
                obj->flags |= (u64)extra << 32;
            } else {
                s16 k;
                for (k = 0; k < phys_get_obj_count(index); k++) {
                    PhysObj *obj = phys_get_obj(index, k);
                    obj->flags |= (u64)extra << 32;
                }
            }
            break;
        case 2:
            if (value != -1) {
                s32 group = index;
                clear_object_flags(phys_get_obj(group, value), 0, extra);
            } else {
                s16 k;
                for (k = 0; k < phys_get_obj_count(index); k++)
                    clear_object_flags(phys_get_obj(index, k), 0, extra);
            }
            break;
        case 3:
            if (value != -1) {
                s32 group = index;
                clear_object_flags(phys_get_obj(group, value), extra, 0);
            } else {
                s16 k;
                for (k = 0; k < phys_get_obj_count(index); k++)
                    clear_object_flags(phys_get_obj(index, k), extra, 0);
            }
            break;
        case 4: {
            u32 id = (value << 4) | extra;
            s32 j;
            for (j = 0; j < phys_get_obj_count(index); j++) {
                PhysObj *obj = phys_get_obj(index, j);
                if (obj->placed_object_index == id) clear_object_flags(obj, 0, 0x2000);
            }
            break;
        }
        default: OSReport("Action Error\n"); break;
        }
        break;
    }
    case 8: {
        s32 first, op, index;
        f32 *fp = 0;
        u16 *sp = 0;
        s32 end;
        f32 amount;
        f32 base;
        first = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        op = trigger->third_operand;
        amount = trigger->float_operand;
        if (first == 99) {
            end = scenario_racer_count - 1;
            first = 0;
        } else if (first == 98) {
            end = scenario_racer_count - 1;
            first = 1;
        } else end = first;
        {
            for (i = first; i <= end; i++) {
                CarBody *car = car_get_body(i);
                MachineParameterRecord *spec = &machine_parameters.entries[car->kind];
                switch (index) {
                case 9:
                    if (op == 1) {
                        base = 100.0f;
                        sp = &car->max_energy;
                        fp = &car->energy;
                    } else {
                        base = car->max_energy;
                        fp = &car->energy;
                        sp = 0;
                        if (op == 2 && car->energy + amount > car->max_energy)
                            amount = car->max_energy - car->energy;
                    }
                    break;
                case 0:
                    base = spec->weight;
                    fp = &car->mass;
                    break;
                case 1:
                    base = spec->accel_power;
                    fp = &car->accel_power;
                    break;
                case 2:
                    base = spec->top_speed_factor;
                    fp = &car->top_speed_factor;
                    break;
                case 3:
                    op = 0;
                    car_place_on_start_grid_at_speed(amount);
                    break;
                case 4:
                    base = spec->grip_limit;
                    fp = &car->grip_limit;
                    break;
                case 5:
                    base = spec->drift_grip_limit;
                    fp = &car->grip_factor;
                    break;
                case 6:
                    op = 0;
                    car_phys_take_damage(car, amount);
                    break;
                case 7:
                    base = spec->steer_torque;
                    fp = &car->steer_torque;
                    break;
                case 8:
                    base = spec->engine_speed_loss;
                    fp = &car->engine_speed_loss;
                    break;
                default: op = 0; break;
                }
                if (amount == -10000000.0f) amount = base;
                if (sp) switch (op) {
                    case 0: break;
                    case 1: *sp = amount; break;
                    case 2: *sp += (s32)amount; break;
                    case 3: *sp -= (s32)amount; break;
                    default: OSReport("Action Error\n"); break;
                    }
                if (fp) switch (op) {
                    case 0: break;
                    case 1: *fp = amount; break;
                    case 2: *fp += amount; break;
                    case 3: *fp -= amount; break;
                    default: OSReport("Action Error\n"); break;
                    }
            }
        }
        break;
    }
    case 9: {
        s32 selector, first, op, value, end;
        selector = (s32)trigger->first_operand;
        op = (s32)trigger->second_operand;
        value = trigger->third_operand;
        if (selector == 99) {
            end = scenario_racer_count - 1;
            first = 0;
        } else if (selector == 98) {
            end = scenario_racer_count - 1;
            first = 1;
        } else {
            end = selector;
            first = selector;
        }
        for (j = first; j <= end; j++) {
            CarBody *car = car_get_body(j);
            switch (op) {
            case 0: car->flags = value; break;
            case 1: car->flags |= 0x80000000U >> value; break;
            case 2: car->flags &= ~(0x80000000U >> value); break;
            case 3: car->flags |= value; break;
            case 4: car->flags &= ~value; break;
            default: OSReport("Action Error\n"); break;
            }
        }
        break;
    }
    case 10: {
        s32 selector, first, op, value, end;
        selector = (s32)trigger->first_operand;
        op = (s32)trigger->second_operand;
        value = trigger->third_operand;
        if (selector == 99) {
            end = scenario_racer_count - 1;
            first = 0;
        } else if (selector == 98) {
            end = scenario_racer_count - 1;
            first = 1;
        } else {
            end = selector;
            first = selector;
        }
        for (j = first; j <= end; j++) {
            Car *racer = car_get_data(j);
            switch (op) {
            case 0: racer->flags = value; break;
            case 1: racer->flags |= 0x80000000U >> value; break;
            case 2: racer->flags &= ~(0x80000000U >> value); break;
            case 3: racer->flags |= value; break;
            case 4: racer->flags &= ~value; break;
            default: OSReport("Action Error\n"); break;
            }
        }
        break;
    }
    case 11: {
        u32 value;
        s32 first, end;
        first = (s32)trigger->first_operand;
        value = (u32)trigger->second_operand;
        if (first == 99) {
            end = scenario_racer_count - 1;
            first = 0;
        } else if (first == 98) {
            end = scenario_racer_count - 1;
            first = 1;
        } else end = first;
        for (i = first; i <= end; i++) {
            void *racer = car_get_data(i);
            car_set_override_color(racer, value);
        }
        break;
    }
    case 12: {
        f32 x = trigger->second_operand;
        f32 z = trigger->float_operand;
        f32 y = trigger->third_operand;
        CarBody *car;
        u32 flags;
        index = (s32)trigger->first_operand;
        car = car_get_body(index);
        car_get_progress(index);
        flags = car_get_flags(index);
        car_place_on_course(car, y, z, 1.0f, x, -1);
        car_init_ranking_without_race();
        car->flags = flags | (car->flags & BODY_RUNNING);
        break;
    }
    case 13: {
        f32 x = trigger->second_operand;
        f32 z = trigger->float_operand;
        f32 y = trigger->third_operand;
        CarBody *car;
        u32 flags;
        f32 result;
        Vec3 pos;
        s32 entry;
        index = (s32)trigger->first_operand;
        car = car_get_body(index);
        car_get_progress(index);
        flags = car_get_flags(index);
        entry = coli_find_sect_at_distance(&result, x, 0);
        coli_calc_road_frames(result, entry, 0);
        coli_get_road_point(coli_get_state()->probes, z, &pos);
        car_place_on_course(car, y, pos.x, pos.y, pos.z, entry);
        car_init_ranking_without_race();
        car->flags = flags | (car->flags & BODY_RUNNING);
        break;
    }
    case 14: {
        s32 first, i, op, value, end;
        first = (s32)trigger->first_operand;
        op = (s32)trigger->second_operand;
        value = trigger->third_operand;
        if (first == 99) {
            end = scenario_racer_count - 1;
            first = 0;
        } else if (first == 98) {
            end = scenario_racer_count - 1;
            first = 1;
        } else end = first;
        {
            for (i = first; i <= end; i++) {
                CpuDriver *control = car_get_body(i)->cpu_driver;
                switch (op) {
                case -99: control->flags |= value; break;
                case -98: control->flags &= ~value; break;
                case 0:
                    control->flags &= ~1;
                    control->mode = 0;
                    break;
                default:
                    control->flags |= 1;
                    control->mode = op;
                    break;
                }
            }
        }
        break;
    }
    case 15:
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        switch (op) {
        case 0: story_progress.rival_car = index; break;
        case 1: story_progress.show_rank_tags = index; break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 16: {
        CarBody *car = car_get_body((s32)trigger->first_operand);
        Vec3 a = car->momentum;
        Vec3 b = car->angular_momentum;
        f32 x = car->engine_speed;
        f32 y = car->speed;
        car_phys_crash(car);
        car->engine_speed = x;
        car->speed = y;
        car->momentum = a;
        car->angular_momentum = b;
        break;
    }
    case 17:
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        switch (op) {
        case 0:
            if (index < 8) hud_story_source.timer = &context->timers[index];
            else OSReport("Action Error\n");
            break;
        case 1: hud_story_source.speed = &(car_get_body(index))->speed; break;
        case 2: hud_story_source.progress = car_get_body(index)->progress; break;
        case 3: hud_story_source.race_state = scenario_race_state; break;
        case 4: hud_story_source.speed_target_or_slot = index; break;
        case 5: hud_story_source.anim_time_offset = (f32 *)trigger->second_operand; break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 18:
        if (trigger->first_operand) car_set_all_cpu_control();
        else car_restore_all_player_control();
        break;
    case 19:
        op = (s32)trigger->first_operand;
        index = (s32)trigger->second_operand;
        switch (op) {
        case 0: camera_set_view_state(0, index); break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 21: {
        u32 *flags;
        s32 op, value;
        flags = (u32 *)trigger->second_operand;
        op = (s32)trigger->first_operand;
        value = trigger->third_operand;
        switch ((intptr_t)flags) {
        case 0: flags = &context->result_flags; break;
        case 1: flags = &context->event_flags; break;
        case 2: flags = &scenario_race_state->flags; break;
        }
        switch (op) {
        case 0: *flags = value; break;
        case 1: *flags |= 0x80000000U >> value; break;
        case 2: *flags &= ~(0x80000000U >> value); break;
        case 3: *flags |= value; break;
        case 4: *flags &= ~value; break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    }
    case 22: {
        struct ADXTHandle *handle;
        s32 op, extra, value;
        extra = trigger->third_operand;
        op = (s32)trigger->first_operand;
        value = (s32)trigger->second_operand;
        if (extra == 0) handle = sound_streams->bgm;
        else handle = sound_streams->voice;
        switch (op) {
        case 0:
#if VERSION != VERSION_JPN
            if (!scenario_sounds_muted && !game_is_pause_flag_set())
#endif
                sound_se_play(value);
            break;
        case 1:
#if VERSION != VERSION_JPN
            if (!scenario_sounds_muted && !game_is_pause_flag_set())
#endif
                sound_bgm_play(handle, (u32)((u8)value));
            break;
        case 2: sound_fade_flags |= value; break;
        }
        break;
    }
    case 23: {
        s32 op;
        f32 amount;
        op = (s32)trigger->first_operand;
        amount = trigger->float_operand;
#if VERSION == VERSION_JPN
        switch (op) {
        case 0:
            scenario_fade_modes = SCENARIO_FADE_NONE;
            scenario_fade_alphas = scenario_fade_speeds = 0.0f;
            break;
        case 1:
            scenario_fade_modes = SCENARIO_FADE_OUT;
            scenario_fade_alphas = 0.0f;
            scenario_fade_speeds = amount;
            break;
        case 2:
            scenario_fade_modes = SCENARIO_FADE_IN;
            scenario_fade_alphas = 1.0f;
            scenario_fade_speeds = -amount;
            break;
        }
#else
        switch (op) {
        case 0: {
            static const GXColor color = {0, 0, 0, 0};
            u32 slot = (u8)(scenario_fade_slot);
            scenario_fade_colors[slot] = color;
            scenario_fade_modes[slot] = SCENARIO_FADE_NONE;
            scenario_fade_speeds[slot] = 0.0f;
            scenario_fade_alphas[slot] = 0.0f;
            break;
        }
        case 1: {
            static const GXColor color = {0, 0, 0, 0};
            u32 slot = (u8)(scenario_fade_slot);
            scenario_fade_colors[slot] = color;
            scenario_fade_modes[slot] = SCENARIO_FADE_OUT;
            scenario_fade_alphas[slot] = 0.0f;
            scenario_fade_speeds[slot] = amount;
            break;
        }
        case 2: {
            static const GXColor color = {0, 0, 0, 0};
            u32 slot = (u8)(scenario_fade_slot);
            scenario_fade_colors[slot] = color;
            scenario_fade_modes[slot] = SCENARIO_FADE_IN;
            scenario_fade_alphas[slot] = 1.0f;
            scenario_fade_speeds[slot] = -amount;
            break;
        }
        case 4: {
            static const GXColor color = {0x40, 0, 0, 0};
            u32 slot = (u8)(scenario_fade_slot);
            scenario_fade_colors[slot] = color;
            scenario_fade_modes[slot] = SCENARIO_FADE_IN;
            scenario_fade_alphas[slot] = 1.0f;
            scenario_fade_speeds[slot] = -amount;
            break;
        }
        case 3: {
            static const GXColor color = {0x40, 0, 0, 0};
            u32 slot = (u8)(scenario_fade_slot);
            scenario_fade_colors[slot] = color;
            scenario_fade_modes[slot] = SCENARIO_FADE_OUT;
            scenario_fade_alphas[slot] = 0.0f;
            scenario_fade_speeds[slot] = amount;
            break;
        }
        }
        scenario_fade_slot++;
        if (scenario_fade_slot >= 2) scenario_fade_slot--;
#endif
        break;
    }
    case 24: race_select.class_id = trigger->first_operand; break;
    }
#if VERSION != VERSION_JPN
    if (scenario_sounds_muted) sound_pending_flags &= ~SOUND_PENDING_RETIRE;
#endif
}
