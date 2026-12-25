#ifndef GAME_STORY_STORY_SCRIPT_H
#define GAME_STORY_STORY_SCRIPT_H

/* The script language of the story chapters (StoryTrigger, story_mode_types.h). A script is a list of groups: one or
 * more conditions, then the actions to run when all of them hold. Scenario_Main walks the list every frame,
 * Scenario_EvalTrigger tests a condition and Scenario_RunAction runs an action.
 *
 * REVIEW NOTE: the names are ours, taken from what those three functions do with each number. */

/* StoryTrigger.type */
enum {
    SCRIPT_ONCE,        /* condition; its group runs one time only */
    SCRIPT_WHILE,       /* condition; its group runs in every frame it holds */
    SCRIPT_ONCE_NOT,    /* the same two, for a condition that must not hold */
    SCRIPT_WHILE_NOT,
    SCRIPT_DO,          /* action */
    SCRIPT_END,
};

/* StoryTrigger.opcode of a condition, with its operands */
enum {
    IF_FLAG,            /* SCRIPT_FLAGS_x or an address, 1 set or 0 clear, mask; SCRIPT_ALWAYS holds always */
    IF_COUNTER,         /* counter, COMPARE_x, value */
    IF_RACING,
    IF_PLAYER_GOAL,
    IF_PLAYER_FIRST,
    IF_WRECKED,         /* WRECKED_CAR, car or WRECKED_BY_PLAYER, how many */
    IF_NO_ACTIVE_PLAYER,
    IF_TIMER,           /* timer or SCRIPT_RACE_TIME, COMPARE_x, frames */
    IF_OBJECT,          /* OBJECT_x, group, object or -1 for any, value */
    IF_CAR_SPEED,       /* car, COMPARE_x; speed */
    IF_CAR_NEAR,        /* car, position or 0 for the player, COMPARE_x; distance */
    IF_CAR_SECT,        /* car, SECT_x, COMPARE_x, course section; ratio inside it */
    IF_CAR_STATE,       /* car, CAR_STATE_x, COMPARE_x; value */
    IF_CAR_FLAG,        /* car, 1 set or 0 clear, mask of CarBody.flags */
    IF_BUTTON,          /* BUTTON_x */
    IF_LAP,             /* car, COMPARE_x, lap */
    IF_DIFFICULTY,      /* COMPARE_x, DIFFICULTY_x */
    IF_GHOST_RESULT,    /* result */
};

/* StoryTrigger.opcode of an action, with its operands */
enum {
    DO_TIMER,           /* TIMER_x, timer or SCRIPT_ALL_TIMERS, frames */
    DO_RACE_RULE,       /* RULE_x, value; kept for DO_INIT_RACE */
    DO_INIT_RACE,
    DO_CLEAR_CARS,
    DO_CONTROLLER,      /* address of the port number */
    DO_ADD_CAR,         /* ADD_x, car, color */
    DO_SET_CARS,        /* gives the added cars to the race */
    DO_OBJECT_FLAGS,    /* OBJECT_FLAGS_x, group, object or -1 for all, mask */
    DO_CAR_SPEC,        /* car, SPEC_x, SPEC_SET.. ; value or SCRIPT_DEFAULT_SPEC */
    DO_CAR_FLAGS,       /* car, FLAGS_x, mask of CarBody.flags */
    DO_CAR_MODEL_FLAGS, /* car, FLAGS_x, mask of Car.flags */
    DO_CAR_COLOR,       /* car, RGBA */
    DO_PLACE_CAR,       /* car, z, speed; x */
    DO_PLACE_CAR_ON_ROAD, /* car, distance along the course, speed; position across the road */
    DO_CPU,             /* car, driving mode, or CPU_SET_FLAGS / CPU_CLEAR_FLAGS and a mask */
    DO_PROGRESS,        /* PROGRESS_x, value */
    DO_CRASH_CAR,       /* car */
    DO_HUD_SOURCE,      /* HUD_SOURCE_x, value */
    DO_CPU_TAKES_OVER,  /* 1 every car, 0 gives the players their cars back */
    DO_CAMERA,          /* 0, view state */
    DO_COUNTER,         /* COUNTER_x, counter or SCRIPT_ALL_COUNTERS, value */
    DO_FLAGS,           /* FLAGS_x, SCRIPT_FLAGS_x or an address, mask */
    DO_SOUND,           /* SOUND_x, sound, 0 music or 1 voice stream */
    DO_FADE,            /* FADE_x; step per frame */
    DO_CLASS,           /* race_select.class_id */
};

enum { COMPARE_EQ, COMPARE_NE, COMPARE_GE, COMPARE_GT, COMPARE_LE, COMPARE_LT };

/* in place of a car number */
enum { SCRIPT_ALL_RIVALS = 98, SCRIPT_ALL_CARS = 99 };

enum { DIFFICULTY_NORMAL, DIFFICULTY_HARD, DIFFICULTY_VERY_HARD };

#define SCRIPT_ALWAYS (-1)
#define SCRIPT_RACE_TIME 8
#define SCRIPT_ALL_TIMERS 9
#define SCRIPT_ALL_COUNTERS 8
#define SCRIPT_DEFAULT_SPEC (-10000000.0f)

/* which flag word: two of the script's own (StoryContext), and the race's */
enum { SCRIPT_FLAGS_RESULT, SCRIPT_FLAGS_EVENTS, SCRIPT_FLAGS_RACE };
/* what to do with it; the _BIT forms count from the most significant bit */
enum { FLAGS_ASSIGN, FLAGS_SET_BIT, FLAGS_CLEAR_BIT, FLAGS_SET, FLAGS_CLEAR };

enum { WRECKED_CAR, WRECKED_BY_PLAYER };
enum { SECT_NUMBER, SECT_AT_ADDRESS, SECT_RATIO };
enum { CAR_STATE_ENERGY, CAR_STATE_RANK };
enum { BUTTON_A_OR_B, BUTTON_A, BUTTON_B };
enum { OBJECT_COUNT_LEFT, OBJECT_HIT_BY_CAR, OBJECT_HIT_BY_MASK, OBJECT_HAS_FLAGS, OBJECT_HAS_HIGH_FLAGS, OBJECT_NEAR_CAR };

enum { TIMER_SET, TIMER_ADD, TIMER_STOP };
enum { COUNTER_SET, COUNTER_ADD };
enum { RULE_NEXT_MODE, RULE_COURSE, RULE_LAPS, RULE_RACERS, RULE_TIME_LIMIT, RULE_TIME_EXTENSION, RULE_RACE_FLAGS };
/* the _COMMON forms load the car with CAR_FLAG_COMMON_FILES */
enum { ADD_PLAYER, ADD_RIVAL, ADD_PLAYER_COMMON, ADD_RIVAL_COMMON };
/* "low" and "high" are the two halves of PhysObj.flags; the last clears one high flag of a placed object */
enum { OBJECT_FLAGS_SET_LOW, OBJECT_FLAGS_SET_HIGH, OBJECT_FLAGS_CLEAR_LOW, OBJECT_FLAGS_CLEAR_HIGH, OBJECT_FLAGS_PLACED };
enum {
    SPEC_WEIGHT,
    SPEC_ACCEL,
    SPEC_TOP_SPEED,
    SPEC_GRID_SPEED,
    SPEC_GRIP,
    SPEC_DRIFT_GRIP,
    SPEC_DAMAGE,
    SPEC_STEER,
    SPEC_SPEED_LOSS,
    SPEC_ENERGY,
};
enum { SPEC_SET = 1, SPEC_ADD, SPEC_SUBTRACT };
enum { CPU_SET_FLAGS = -99, CPU_CLEAR_FLAGS = -98, CPU_OFF = 0 };
enum { PROGRESS_RIVAL_CAR, PROGRESS_RANK_TAGS };
enum { HUD_SOURCE_TIMER, HUD_SOURCE_SPEED, HUD_SOURCE_PROGRESS, HUD_SOURCE_RACE, HUD_SOURCE_TARGET, HUD_SOURCE_ANIM_TIME };
enum { SOUND_EFFECT, SOUND_MUSIC, SOUND_FADE_OUT };
/* the red ones exist outside Japan only */
enum { FADE_OFF, FADE_TO_BLACK, FADE_FROM_BLACK, FADE_TO_RED, FADE_FROM_RED };

#endif
