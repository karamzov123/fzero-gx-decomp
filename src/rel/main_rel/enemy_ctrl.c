/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "rel/main_rel/load_api.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "game/pad.h"
extern GamePad pad_buttons[4];
extern void mathutil_mtxA_rigid_inv_tf_point(void *, void *);
extern void mathutil_mtxA_rigid_inv_tf_vec(void *, void *);
#include "ppc_intrinsics.h"
#include "lc_mtx.h"
#include "mathutil_distance_2d.h"
#include "rel/main_rel/globals.h"

typedef struct EnemyFile EnemyFile;

struct EnemyRoadProbe {
    u8 pad_0[0x30];
    f32 scale_x;
    f32 scale_y;
    u8 pad_38[4];
    f32 capsule_flat_width;
    u8 pad_40[0x28];
    f32 road_flat_width;
    f32 hcylin;
    u8 pad_70[0xC];
    u32 m_search;
};

typedef struct {
    u32 zone;
    f32 pos[3];
    u32 mask;
} CpuSlot;

typedef struct {
    f32 start;
    f32 end;
    f32 left;
    f32 right;
    u8 type;
    u8 group;
    u8 pad_12[2];
} CpuZone;

typedef struct {
    u32 close_ahead[30];
    u32 close_behind[30];
    u32 close_left[30];
    u32 close_right[30];
    u8 branch[30];
    u8 frames_off_line[30];
} CpuPairs;

typedef struct {
    u8 class_id;
    u8 course_id;
    u8 ignore_dash_plates;
    u8 ignore_recharge;
    f32 max_accel;
    f32 base_accel;
    f32 min_accel;
    f32 precision_rate;
    f32 max_steer;
    f32 max_slide;
    f32 boost_rate;
    f32 attack_rate;
} CpuLevel;

typedef struct {
    u8 lane;
    u8 boost;
    u8 dash_plate_rate;
    u8 precision;
    u8 attack;
    u8 min_energy;
    u8 unread_always_100;
    u8 unread_always_zero;
    u32 flags;
} CpuParams;

typedef struct {
    u32 flags;
    f32 steer;
    f32 pitch;
    f32 accel;
    f32 brake;
    f32 slide;
    f32 target;
    f32 lateral; /* present position */
    f32 prev_lateral;
    f32 line_slack;
    u8 state;
    u8 next_state;
    u8 target_car;
    u8 zone;
    u8 state_timer;
    u8 wall_hit_frames;
    u8 start_hold_timer;
    u8 timer;
    u8 blink;
    u8 lane;
    u8 pad_32;
    u8 saved_lane;
    u8 next_lane;
    u8 recover_timer;
    u8 zone_type;
    u8 start_delay;
    u8 param;
    u8 cooldown;
    u8 boost_wait_timer;
    u8 pad_3B;
    u32 sect_index;
    u32 heap;
    f32 last_pos;
} CpuBlock;

typedef struct {
    u32 flags;
    s16 id;
    s16 kind;
    u8 pad_8[0x14];
    f32 slide_yaw_scale;
    u8 pad_20[0xC];
    f32 slip_scale;
    u8 pad_30[0x4C];
    f32 pos[3];
    u8 pad_88[0x64];
    f32 body_mtx[3][4];
    u8 pad_11C[0x60];
    f32 speed;
    u8 pad_180[4];
    f32 energy;
    u8 pad_188[2];
    u8 boost_timer;
    u8 pad_18B[0x31];
    f32 ground_normal[3];
    u8 pad_1C8[0x68];
    f32 boost_strength;
    u8 pad_234[0x250];
    CpuBlock *cpu_driver;
    u8 pad_488[0x86];
    u8 cpu_takeover;
    u8 pad_50F[0x620 - 0x50F];
} Machine;

typedef struct {
    u8 pad_0[0x7C];
    u32 m_search;
    u8 pad_80[4];
    f32 road_width;
    s32 branch_record_count;
    s32 branch;
    u8 pad_90[0x68];
    f32 race_distance;
    u8 pad_FC[4];
    f32 lap_distance;
    u16 yaw_on_road;
    u8 pad_106[2];
    f32 rel_xpos;
    u8 pad_10C[9];
    u8 rank;
    u8 pad_116[2];
    s32 lap;
} Progress;



typedef struct {
    u8 pad_0[0x1C];
    s32 laneCount;
    u8 pad_20[0x3E0];
    struct EnemyRoadProbe lanes[1];
} EnemyTrack;

typedef struct {
    u8 pad_0[0x60];
} EnemyLineLoadHandle;

typedef struct CpuOutput {
    u32 flags;
    f32 steer;
    f32 pitch;
    f32 accel;
    f32 brake;
    f32 slide;
} CpuOutput;

typedef struct CpuOutputCar {
    u32 flags;
    u8 pad_4[0x1f0];
    f32 pitch;
    f32 slide;
    f32 steer;
    f32 accel;
    f32 brake;
    u8 pad_208[0x27c];
    CpuOutput *cpu_driver;
} CpuOutputCar;


extern void coli_calc_road_frames(s32 index, f32 t, void *fill_byte);
extern void *stcoli_get_cpu_zones(void);
extern void *coli_get_state(void);
extern void coli_get_road_point(struct EnemyRoadProbe *lane, f32 t, f32 *dst);
#ifdef __MWERKS__
extern u32 coli_find_sect_at_distance(f32 *out, f32 pos, u32 prev);
#else
extern s32 coli_find_sect_at_distance(f32 *out, s32 start, f32 x);
#define coli_find_sect_at_distance(out, pos, prev) (coli_find_sect_at_distance)((out), (s32)(prev), (pos))
#endif
extern s32 game_is_paused2(void);
extern u8 game_get_course_id(void);
extern Machine *car_get_body(s32 index);
extern Progress *car_get_progress(s32 index);
extern f32 car_get_speed(s32 index);
extern u8 car_get_count(void);
extern u32 car_has_drifting_corner(u32 index);
extern u8 car_get_best_player_rank(void);
extern u8 car_get_worst_player_rank(void);
extern f32 car_get_best_player_race_distance(void);
extern f32 car_get_worst_player_race_distance(void);
extern f32 car_get_side_gap(u32 a, s32 b);
extern f32 car_get_course_gap(s32 a, s32 b);
extern s32 car_is_debug_enabled(void);
extern u32 replay_pick_random_seed(void);
extern void enemy_ctrl_update_scripted_mode(Machine *m);
extern void enemy_ctrl_update_formation(Machine *car);
extern void av_file_change_dir(const char *path);
extern s32 mathutil_atan2(f32 y, f32 x);
extern void *av_copy_memset_lc(void *dest, u32 fill_byte, u32 size);
extern size_t fread(void *dst, size_t size, size_t count, void *file);
extern EnemyFile *fopen(const char *name, const char *mode);
extern size_t fwrite(const void *data, size_t size, size_t count, void *file);
extern int fflush(void *file);
extern int fclose(void *file);

const u8 enemy_ctrl_level_rates[64] = {
        0x62, 0x55, 0x2d, 0x46, 0x64, 0x64, 0x0a, 0x00, 0x64, 0x5a, 0x32, 0x50, 0x6e, 0x6e, 0x14, 0x05,
        0x66, 0x5e, 0x3c, 0x5a, 0x7d, 0x7d, 0x23, 0x14, 0x67, 0x60, 0x46, 0x64, 0x87, 0x87, 0x37, 0x1e,
        0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x64, 0x66, 0x5f, 0x32, 0x50, 0x82, 0x82, 0x1e, 0x0a,
        0x69, 0x64, 0x41, 0x5a, 0x8c, 0x8c, 0x28, 0x14, 0x6c, 0x66, 0x4b, 0x64, 0x96, 0x96, 0x32, 0x28,
};
const CpuParams enemy_ctrl_params[41] = {
    { 2, 75, 70, 75, 0, 25, 100, 0, 0x80000000 },
    { 1, 80, 90, 75, 0, 30, 100, 0, 0x80000000 },
    { 2, 70, 100, 80, 0, 30, 100, 0, 0x80000000 },
    { 3, 80, 95, 85, 20, 25, 100, 0, 0x80000000 },
    { 0, 85, 90, 90, 80, 25, 100, 0, 0x20000000 },
    { 1, 100, 85, 95, 80, 10, 100, 0, 0x80000000 },
    { 0, 100, 100, 100, 0, 25, 100, 0, 0x40000000 },
    { 3, 70, 90, 95, 0, 30, 100, 0, 0x80000000 },
    { 2, 90, 90, 95, 0, 20, 100, 0, 0x20000000 },
    { 3, 75, 85, 80, 0, 30, 100, 0, 0x80000000 },
    { 1, 80, 80, 70, 0, 30, 100, 0, 0x80000000 },
    { 3, 90, 95, 75, 0, 30, 100, 0, 0x80000000 },
    { 1, 70, 100, 80, 0, 25, 100, 0, 0x80000000 },
    { 2, 80, 95, 85, 0, 30, 100, 0, 0x80000000 },
    { 1, 75, 90, 90, 20, 35, 100, 0, 0x80000000 },
    { 0, 100, 85, 95, 0, 30, 100, 0, 0x80000000 },
    { 2, 90, 100, 90, 0, 30, 100, 0, 0x80000000 },
    { 3, 75, 80, 95, 0, 30, 100, 0, 0x10000000 },
    { 0, 80, 80, 90, 0, 25, 100, 0, 0x80000000 },
    { 2, 75, 85, 80, 0, 30, 100, 0, 0x80000000 },
    { 0, 90, 95, 75, 0, 30, 100, 0, 0x80000000 },
    { 3, 100, 100, 70, 0, 20, 100, 0, 0x80000000 },
    { 2, 70, 80, 80, 0, 30, 100, 0, 0x80000000 },
    { 0, 80, 95, 85, 50, 30, 100, 0, 0x80000000 },
    { 1, 75, 90, 90, 80, 30, 100, 0, 0x80000000 },
    { 1, 90, 85, 95, 0, 30, 100, 0, 0x80000000 },
    { 2, 80, 80, 90, 0, 30, 100, 0, 0x80000000 },
    { 2, 70, 80, 95, 0, 30, 100, 0, 0x80000000 },
    { 3, 80, 80, 90, 0, 30, 100, 0, 0x80000000 },
    { 0, 80, 70, 95, 80, 15, 100, 0, 0x40000000 },
    { 0, 100, 100, 80, 80, 15, 100, 0, 0x40000000 },
    { 0, 100, 100, 90, 80, 20, 100, 0, 0x80000000 },
    { 1, 70, 100, 80, 0, 30, 100, 0, 0x80000000 },
    { 0, 80, 85, 85, 0, 30, 100, 0, 0x80000000 },
    { 3, 75, 90, 90, 0, 30, 100, 0, 0x80000000 },
    { 0, 100, 95, 95, 0, 30, 100, 0, 0x80000000 },
    { 1, 80, 80, 90, 0, 30, 100, 0, 0x80000000 },
    { 1, 70, 90, 95, 0, 30, 100, 0, 0x80000000 },
    { 3, 80, 80, 90, 0, 30, 100, 0, 0x80000000 },
    { 0, 75, 85, 80, 0, 30, 100, 0, 0x80000000 },
    { 2, 95, 100, 95, 0, 30, 100, 0, 0x80000000 },
};
const f32 enemy_ctrl_course_3_ranges[14] = {
    1800.0f, 1900.0f,  2800.0f, 3260.0f,  3700.0f, 3800.0f,  4200.0f, 4280.0f,  4700.0f, 5400.0f,  6000.0f, 7980.0f,
    -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_5_ranges[16] = {
    580.0f, 800.0f,  2200.0f, 2900.0f,  4000.0f, 4500.0f,  5800.0f, 6700.0f,  8000.0f, 8700.0f,  13200.0f, 14900.0f,
    15200.0f, 15450.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_7_ranges[6] = {
    5700.0f, 6500.0f,  11700.0f, 12300.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_8_ranges[6] = {
    5050.0f, 5150.0f,  5800.0f, 5900.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_9_ranges[14] = {
    1.0f, 400.0f,  3700.0f, 4900.0f,  6700.0f, 7700.0f,  8200.0f, 8700.0f,  9000.0f, 9300.0f,  16200.0f, 17700.0f,
    -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_10_ranges[8] = {
    1900.0f, 2850.0f,  10600.0f, 11600.0f,  12600.0f, 14400.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_13_ranges[14] = {
    1.0f, 670.0f,  6200.0f, 6500.0f,  7000.0f, 7300.0f,  7800.0f, 8100.0f,  12500.0f, 14200.0f,  14400.0f, 15250.0f,
    -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_14_ranges[10] = {
    1500.0f, 1900.0f,  2800.0f, 3300.0f,  5200.0f, 5550.0f,  6700.0f, 6800.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_15_ranges[6] = {
    50.0f, 500.0f,  15900.0f, 17200.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_16_ranges[4] = {
    3600.0f, 3900.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_17_ranges[4] = {
    13220.0f, 13630.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_21_ranges[16] = {
    440.0f, 810.0f,  1720.0f, 2170.0f,  3090.0f, 6770.0f,  8900.0f, 10800.0f,  11890.0f, 12470.0f,  16560.0f, 16800.0f,
    17600.0f, 18400.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_24_ranges[14] = {
    175.0f, 430.0f,  5200.0f, 5400.0f,  10100.0f, 10300.0f,  12830.0f, 15000.0f,  16400.0f, 16600.0f,  20300.0f, 20500.0f,
    -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_25_ranges[32] = {
    530.0f, 821.0f,  2300.0f, 2500.0f,  3290.0f, 3500.0f,  5210.0f, 5450.0f,  5210.0f, 5550.0f,  5900.0f, 6130.0f,
    6630.0f, 6860.0f,  7710.0f, 7870.0f,  8120.0f, 8400.0f,  8660.0f, 8850.0f,  9640.0f, 9830.0f,  10240.0f, 10430.0f,
    10840.0f, 11030.0f,  12600.0f, 14000.0f,  15200.0f, 15830.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_26_ranges[4] = {
    1500.0f, 1700.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_27_ranges[20] = {
    320.0f, 1980.0f,  2200.0f, 3170.0f,  3960.0f, 4140.0f,  4540.0f, 5580.0f,  6740.0f, 6900.0f,  7390.0f, 8570.0f,
    11350.0f, 12360.0f,  14450.0f, 15280.0f,  17950.0f, 18130.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_28_ranges[22] = {
    4100.0f, 4270.0f,  5100.0f, 5200.0f,  5800.0f, 6000.0f,  6850.0f, 6950.0f,  8300.0f, 8490.0f,  8900.0f, 9000.0f,
    9300.0f, 9400.0f,  10450.0f, 10580.0f,  10990.0f, 11120.0f,  11790.0f, 11890.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_29_ranges[12] = {
    930.0f, 1200.0f,  3600.0f, 6600.0f,  8200.0f, 9300.0f,  11700.0f, 12000.0f,  19050.0f, 20100.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_32_ranges[6] = {
    200.0f, 500.0f,  7000.0f, 7200.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_33_ranges[12] = {
    0.01f, 50.0f,  7500.0f, 8000.0f,  8900.0f, 9600.0f,  13900.0f, 14100.0f,  14600.0f, 15000.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_34_ranges[18] = {
    1200.0f, 1850.0f,  3500.0f, 4000.0f,  6400.0f, 7120.0f,  7700.0f, 8100.0f,  9400.0f, 10560.0f,  12100.0f, 12500.0f,
    12900.0f, 13600.0f,  15000.0f, 15300.0f,  -1.0f, -1.0f,
};
const f32 enemy_ctrl_course_35_ranges[18] = {
    4400.0f, 4700.0f,  7300.0f, 7700.0f,  8400.0f, 8500.0f,  8400.0f, 8500.0f,  12100.0f, 12600.0f,  14500.0f, 15500.0f,
    17600.0f, 18100.0f,  20800.0f, 21100.0f,  -1.0f, -1.0f,
};

const char *enemy_ctrl_replay_event_names[8] __attribute__((aligned(8))) = {
    "OVERTAKE",
    "JUMP",
    "ENEMYHIT",
    "WALLHIT",
    "SIDEBYSIDE",
    "START",
    "GOAL",
    "LAP",
};

/* Per course: [start, end) distance ranges, ended by a pair of -1. */
const f32 *enemy_ctrl_course_ranges[36] = {
    NULL,
    NULL,
    NULL,
    enemy_ctrl_course_3_ranges,
    NULL,
    enemy_ctrl_course_5_ranges,
    NULL,
    enemy_ctrl_course_7_ranges,
    enemy_ctrl_course_8_ranges,
    enemy_ctrl_course_9_ranges,
    enemy_ctrl_course_10_ranges,
    NULL,
    NULL,
    enemy_ctrl_course_13_ranges,
    enemy_ctrl_course_14_ranges,
    enemy_ctrl_course_15_ranges,
    enemy_ctrl_course_16_ranges,
    enemy_ctrl_course_17_ranges,
    NULL,
    NULL,
    NULL,
    enemy_ctrl_course_21_ranges,
    NULL,
    NULL,
    enemy_ctrl_course_24_ranges,
    enemy_ctrl_course_25_ranges,
    enemy_ctrl_course_26_ranges,
    enemy_ctrl_course_27_ranges,
    enemy_ctrl_course_28_ranges,
    enemy_ctrl_course_29_ranges,
    NULL,
    NULL,
    enemy_ctrl_course_32_ranges,
    enemy_ctrl_course_33_ranges,
    enemy_ctrl_course_34_ranges,
    enemy_ctrl_course_35_ranges,
};

u32 enemy_ctrl_random_seed = 1;

CpuSlot *enemy_ctrl_cpu_slots = NULL;
u16 enemy_ctrl_cpu_slot_count = 0;
CpuPairs *enemy_ctrl_cpu_pairs = NULL;
s8 *enemy_ctrl_line_data = NULL;
f32 (*enemy_ctrl_line_points)[3] = NULL;
u32 enemy_ctrl_pad_0 = 0;
f32 *enemy_ctrl_current_ranges = NULL;
CpuLevel enemy_ctrl_cpu_level;
f32 enemy_ctrl_line_step;
CpuZone *enemy_ctrl_cpu_zones;
u8 enemy_ctrl_enabled;
u8 enemy_ctrl_best_player_rank;
u8 enemy_ctrl_worst_player_rank;
f32 enemy_ctrl_best_player_distance;
f32 enemy_ctrl_worst_player_distance;
f32 enemy_ctrl_line_scale;

#define cpu_slots enemy_ctrl_cpu_slots
#define cpu_slot_count enemy_ctrl_cpu_slot_count
#define cpu_pairs enemy_ctrl_cpu_pairs
#define cpu_lines enemy_ctrl_line_data
#define cpu_points enemy_ctrl_line_points
#define cpu_ranges enemy_ctrl_current_ranges
#define cpu_level enemy_ctrl_cpu_level
#define cpu_line_step enemy_ctrl_line_step
#define cpu_zones enemy_ctrl_cpu_zones
#define cpu_enabled enemy_ctrl_enabled
#define cpu_best_player_rank enemy_ctrl_best_player_rank
#define cpu_worst_player_rank enemy_ctrl_worst_player_rank
#define cpu_best_player_distance enemy_ctrl_best_player_distance
#define cpu_worst_player_distance enemy_ctrl_worst_player_distance
#define cpu_line_scale enemy_ctrl_line_scale
#define cpu_seed enemy_ctrl_random_seed
#define cpu_params enemy_ctrl_params

void enemy_ctrl_setup_cars(Machine *racer);
void enemy_ctrl_reset_ai(void *body);

#define LINE(lane, i) cpu_lines[((lane) << 9) + (i)]

static inline u32 cpu_rand(void) {
    cpu_seed = cpu_seed * 0x41C64E6D + 0x3039;
    return (cpu_seed >> 16) & 0x7FFF;
}

static s32 cpu_line_scan(CpuBlock *ai, s32 from, f32 *t) {
    s32 k;
    s32 j;
    s32 found;

    found = 0;
    for (k = 1; k < 30; k++) {
        j = k + from;
        if (j >= 512) {
            j -= 512;
        }
        if (LINE(ai->lane, j) != -128) {
            found = j;
            break;
        }
    }
    if (k > 2) {
        *t = 0.0f;
    }
    return found;
}

static s32 cpu_outside_ranges(f32 pos) {
    f32 *range = cpu_ranges;

    if (range == NULL) {
        return 1;
    }
    do {
        if (pos > range[0] && pos < range[1]) {
            return 0;
        }
        range += 2;
    } while (range[0] > 0.0);
    return 1;
}

static void cpu_deal_slots(Machine *car, CpuBlock *ai) {
    CpuSlot *slot = cpu_slots;
    u32 threshold = 32767.0f * cpu_level.boost_rate * (0.01 * cpu_params[ai->param].dash_plate_rate);
    u32 i;

    for (i = 0; i < cpu_slot_count; i++, slot++) {
        if (threshold < cpu_rand()) {
            slot->mask &= ~((u32)0x80000000 >> car->id);
        } else {
            slot->mask |= (u32)0x80000000 >> car->id;
        }
    }
}

u32 enemy_ctrl_get_random_seed(void) {
    return enemy_ctrl_random_seed;
}

static inline void SetRates(CpuLevel *p, u32 level) {
    p->max_accel = 0.01 * enemy_ctrl_level_rates[level * 8 + 0];
    p->base_accel = 0.01 * enemy_ctrl_level_rates[level * 8 + 1];
    p->min_accel = 0.01 * enemy_ctrl_level_rates[level * 8 + 2];
    p->precision_rate = 0.01 * enemy_ctrl_level_rates[level * 8 + 3];
    p->max_steer = 0.01 * enemy_ctrl_level_rates[level * 8 + 4];
    p->max_slide = 0.01 * enemy_ctrl_level_rates[level * 8 + 5];
    p->boost_rate = 0.01 * enemy_ctrl_level_rates[level * 8 + 6];
    p->attack_rate = 0.01 * enemy_ctrl_level_rates[level * 8 + 7];
}

static inline void *CourseData(u8 course) {
    if (course <= 35) {
        return (void *)enemy_ctrl_course_ranges[course];
    }
    return 0;
}

static inline void SetFlags(CpuLevel *p, void *v) {
    enemy_ctrl_current_ranges = (f32 *)v;
    p->ignore_dash_plates = 0;
    p->ignore_recharge = 0;
    switch (p->course_id) {
    case 33:
        p->ignore_dash_plates = 1;
    case 25:
    case 27:
    case 28:
        p->ignore_recharge = 1;
    }
}

static inline void SetCourse(CpuLevel *p, u32 course) {
    void *v;
    p->course_id = course;
    v = CourseData(course);
    SetFlags(&enemy_ctrl_cpu_level, v);
}

static inline void cpu_init_slots(s32 index) {
    CpuZone *e;
    s32 k;
    f32 left;
    f32 right;
    f32 mid;
    f32 *dest;
    u32 sublane;
    EnemyTrack *t;
    f32 sect_param;
    k = index;
    for (e = enemy_ctrl_cpu_zones; e->end > -1.0; index++, e++) {
        if (e->type == 1) {
            continue;
        }
        left = e->left;
        right = e->right;
        if (left > right) {
            right = 1.0 + right;
            mid = 0.5 * (left + right);
            if (mid > 0.5) {
                mid -= 1.0;
            }
        } else {
            mid = 0.5 * (left + right);
        }
        dest = ((CpuSlot *)((u8 *)enemy_ctrl_cpu_slots + k))->pos;
        sublane = e->group;
        coli_calc_road_frames(coli_find_sect_at_distance(&sect_param, e->start, 0), sect_param, 0);
        t = (EnemyTrack *)coli_get_state();
        if (sublane == 0 && t->laneCount > 1) {
            sublane = 1;
        }
        coli_get_road_point(&t->lanes[sublane], mid, dest);
        ((CpuSlot *)((u8 *)enemy_ctrl_cpu_slots + k))->zone = index;
        ((CpuSlot *)((u8 *)enemy_ctrl_cpu_slots + k))->mask = 0;
        k += sizeof(CpuSlot);
    }
}

void enemy_ctrl_init(Machine *cars) {
    EnemyTrack *track;
    s32 loaded;
    EnemyFile *fp;
    s32 i;
    s32 j;
    u32 prev;
    s32 lane;
    u32 count;
    EnemyLineLoadHandle res;
    char name[32];
    f32 sect_ratio;

    loaded = 0;
    enemy_ctrl_cpu_pairs = (CpuPairs *)alloc_from_heap(__OSCurrHeap, 540, "enemy_ctrl.c", 0x297);
    enemy_ctrl_line_data = (s8 *)alloc_from_heap(__OSCurrHeap, 0x800, "enemy_ctrl.c", 0x298);
    enemy_ctrl_line_points = (f32 (*)[3])alloc_from_heap(__OSCurrHeap, 0x6000, "enemy_ctrl.c", 0x299);
    sprintf(name, "line%02d.bin", game_get_course_id());
    fp = fopen(name, "rb");
    if (fp != NULL) {
        fread(enemy_ctrl_line_data, 0x800, 1, (void *)fp);
        fflush(fp);
        fclose(fp);
        loaded = 1;
    }
    if (loaded == 0) {
        av_file_change_dir("enemy_line");
        if (load_open(name, &res)) {
            load_read(&res, enemy_ctrl_line_data, 0x800, 0);
            load_close(&res);
        } else {
            u32 m;
            u32 n;
            s8 *p = enemy_ctrl_line_data;
            for (m = 0; m < 4; m++) {
                for (n = 0; n < 512; n++) {
                    *p++ = m * 50 - 75;
                }
            }
        }
        av_file_change_dir("..");
    }

    track = (EnemyTrack *)coli_get_state();
    prev = 0;
    for (i = 0; i < 512; i++) {
        prev = coli_find_sect_at_distance(&sect_ratio, i * enemy_ctrl_line_step, prev);
        coli_calc_road_frames(prev, sect_ratio, 0);
        for (j = 0; j < 4; j++) {
            if (track->laneCount == 1) {
                lane = 0;
            } else {
                lane = j % (track->laneCount - 1) + 1;
            }
            coli_get_road_point(&track->lanes[lane], enemy_ctrl_line_data[j * 512 + i] / 256.0, enemy_ctrl_line_points[j * 512 + i]);
        }
    }

    enemy_ctrl_cpu_zones = (CpuZone *)stcoli_get_cpu_zones();
    {
        s32 mode = mode_current;
        if (mode == 9) {
            if (race_select.class_id < 5 || race_select.class_id > 7) {
                race_select.class_id = 5;
            }
            enemy_ctrl_cpu_level.class_id = race_select.class_id;
        } else {
            if (race_select.class_id < 0 || race_select.class_id > 3) {
                race_select.class_id = 1;
            }
            enemy_ctrl_cpu_level.class_id = race_select.class_id;
            if (mode == 10) {
                enemy_ctrl_cpu_level.class_id = 2;
            }
        }
    }
    SetRates(&enemy_ctrl_cpu_level, enemy_ctrl_cpu_level.class_id);
    SetCourse(&enemy_ctrl_cpu_level, game_get_course_id());

    count = 0;
    {
        CpuZone *scan;
        for (scan = enemy_ctrl_cpu_zones; scan->end > -1.0; scan++) {
            if (scan->type != 1) {
                count++;
            }
        }
    }
    enemy_ctrl_cpu_slot_count = count;
    if (count != 0) {
        CpuSlot *slots = (CpuSlot *)alloc_from_heap(__OSCurrHeap, count * sizeof(CpuSlot), "enemy_ctrl.c", 0x369);
        enemy_ctrl_cpu_slots = slots;
        cpu_init_slots(0);
    }
    enemy_ctrl_setup_cars(cars);
}

void enemy_ctrl_setup_cars(Machine *racer) {
    CpuBlock *sub;
    s32 offset;
    u32 i;
    u8 class_id;
    s32 count;

    enemy_ctrl_random_seed = replay_pick_random_seed();
    av_copy_memset_lc(enemy_ctrl_cpu_pairs, 0, 0x21C);
    if (mode_current == 9) {
        return;
    }
    count = (s8)car_get_count();
    offset = enemy_ctrl_cpu_level.course_id % 4;
    for (i = 0; i < count; i++) {
        if (racer->flags & 0x04000000) {
            sub = racer->cpu_driver;
            if ((((const u32 *)cpu_params)[sub->param * 3 + 2] >> 30) & 1) {
                sub->lane = *((const u8 *)cpu_params + sub->param * sizeof(CpuParams));
            } else {
                sub->lane = (offset + *((const u8 *)cpu_params + sub->param * sizeof(CpuParams))) & 3;
            }
        }
        racer++;
    }
    switch (enemy_ctrl_cpu_level.course_id) {
    case 1:
        class_id = enemy_ctrl_cpu_level.class_id;
        if (class_id == 2 || class_id == 3) {
            enemy_ctrl_cpu_level.boost_rate = 1.2 * (0.01 * enemy_ctrl_level_rates[class_id * 8 + 6]);
            enemy_ctrl_cpu_level.max_accel = 1.1 * (0.01 * enemy_ctrl_level_rates[enemy_ctrl_cpu_level.class_id * 8 + 0]);
            enemy_ctrl_cpu_level.base_accel = 1.05 * (0.01 * enemy_ctrl_level_rates[enemy_ctrl_cpu_level.class_id * 8 + 1]);
            enemy_ctrl_cpu_level.min_accel = 1.025 * (0.01 * enemy_ctrl_level_rates[enemy_ctrl_cpu_level.class_id * 8 + 2]);
        }
        break;
    case 0x10:
        class_id = enemy_ctrl_cpu_level.class_id;
        if (class_id == 2 || class_id == 3) {
            enemy_ctrl_cpu_level.boost_rate = 1.1 * (0.01 * enemy_ctrl_level_rates[class_id * 8 + 6]);
        }
        break;
    }
}

void EnemyTotalControlMain(Machine *cars) {
    Progress *progress;
    u32 i;
    u32 j;
    CpuBlock *cpu;
    Machine *car;
    EnemyFile *file;
    s8 count;
    f32 gap;
    f32 side;
    char path[32];

    if (enemy_ctrl_enabled == 0) {
        return;
    }
    if (game_is_paused2() != 0) {
        return;
    }
    count = car_get_count();
    mem_util_set(enemy_ctrl_cpu_pairs, 0, 0x1E0);
    for (i = 0; i < count; i++) {
        enemy_ctrl_cpu_pairs->branch[i] = car_get_progress(i)->branch;
        for (j = i + 1; j < count; j++) {
            gap = car_get_course_gap(i, j);
            side = car_get_side_gap(i, j);
            if (PPC_FABS(gap) < 10.0) {
                if (gap < 0.0) {
                    enemy_ctrl_cpu_pairs->close_behind[i] |= 0x80000000 >> j;
                    enemy_ctrl_cpu_pairs->close_ahead[j] |= 0x80000000 >> i;
                } else {
                    enemy_ctrl_cpu_pairs->close_behind[j] |= 0x80000000 >> i;
                    enemy_ctrl_cpu_pairs->close_ahead[i] |= 0x80000000 >> j;
                }
            }
            if (PPC_FABS(side) < 5.0) {
                if (side < 0.0f) {
                    enemy_ctrl_cpu_pairs->close_left[i] |= 0x80000000 >> j;
                    enemy_ctrl_cpu_pairs->close_right[j] |= 0x80000000 >> i;
                } else {
                    enemy_ctrl_cpu_pairs->close_left[j] |= 0x80000000 >> i;
                    enemy_ctrl_cpu_pairs->close_right[i] |= 0x80000000 >> j;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        if (!(cars[i].flags & 0x04000000)) {
            continue;
        }
        cpu = cars[i].cpu_driver;
        if ((cpu->flags >> 27) & 1) {
            cpu->start_hold_timer--;
            if (cpu->start_hold_timer == 0 ||
                (cpu->start_hold_timer < 120 &&
                 (enemy_ctrl_random_seed = enemy_ctrl_random_seed * 0x41C64E6D + 0x3039,
                  ((enemy_ctrl_random_seed >> 16) & 0x7FFF) < 273))) {
                cpu->flags &= ~0x08000000;
                cpu->start_hold_timer = 0;
            }
        }
        if (cpu->boost_wait_timer != 0) {
            cpu->boost_wait_timer--;
        }
        progress = car_get_progress(i);
        if (cpu->next_lane != 0xFF) {
            enemy_ctrl_cpu_pairs->frames_off_line[i] = 0;
            cpu->flags &= ~0x10000;
            if (cpu->saved_lane == 0xFF) {
                cpu->saved_lane = cpu->lane;
            }
            cpu->lane = cpu->next_lane;
            cpu->next_lane = 0xFF;
        } else if (progress->branch_record_count > 1 && progress->branch != cpu->lane % (progress->branch_record_count - 1) + 1) {
            car = car_get_body(i);
            enemy_ctrl_cpu_pairs->frames_off_line[i]++;
            cpu->flags |= 0x10000;
            if (enemy_ctrl_cpu_pairs->frames_off_line[i] > 60 || (car->flags & 0x2) || (car->flags & 0x800000)) {
                enemy_ctrl_cpu_pairs->frames_off_line[i] = 0;
                cpu->flags &= ~0x10000;
                if (cpu->saved_lane == 0xFF) {
                    cpu->saved_lane = cpu->lane;
                } else if (cpu->saved_lane == progress->branch - 1) {
                    cpu->saved_lane = 0xFF;
                }
                cpu->lane = progress->branch - 1;
            }
        } else if (!((cpu->flags >> 26) & 1)) {
            enemy_ctrl_cpu_pairs->frames_off_line[i] = 0;
            cpu->flags &= ~0x10000;
            if (cpu->saved_lane != 0xFF && progress->branch_record_count == 1) {
                cpu->lane = cpu->saved_lane;
                cpu->saved_lane = 0xFF;
            }
        }
    }

    enemy_ctrl_best_player_rank = car_get_best_player_rank();
    enemy_ctrl_worst_player_rank = car_get_worst_player_rank();
    enemy_ctrl_best_player_distance = car_get_best_player_race_distance();
    enemy_ctrl_worst_player_distance = car_get_worst_player_race_distance();
    if (car_is_debug_enabled() != 0 && ((pad_buttons[1].pressed.buttons >> 8) & 1)) {
        sprintf(path, "line%02d.bin", enemy_ctrl_cpu_level.course_id);
        file = fopen(path, "wb");
        if (file != NULL) {
            fwrite(enemy_ctrl_line_data, 0x800, 1, file);
            fflush(file);
            fclose(file);
        }
    }
}

void enemy_ctrl_free(void) {
    if (enemy_ctrl_cpu_slots != NULL) {
        alloc_free_to_heap(__OSCurrHeap, enemy_ctrl_cpu_slots, "enemy_ctrl.c", 0x4af);
    }
    alloc_free_to_heap(__OSCurrHeap, enemy_ctrl_line_points, "enemy_ctrl.c", 0x4b0);
    alloc_free_to_heap(__OSCurrHeap, enemy_ctrl_line_data, "enemy_ctrl.c", 0x4b1);
    alloc_free_to_heap(__OSCurrHeap, enemy_ctrl_cpu_pairs, "enemy_ctrl.c", 0x4b2);
    enemy_ctrl_cpu_slots = NULL;
    enemy_ctrl_line_points = NULL;
    enemy_ctrl_line_data = NULL;
    enemy_ctrl_cpu_pairs = NULL;
}

void enemy_ctrl_reset_ai_wrapper(void *body) {
    enemy_ctrl_reset_ai(body);
}

static inline f64 clamp_value(f32 x) {
    if (x < 0.0) return 0.0;
    if (x > 20.0) return 20.0;
    return x;
}

void enemy_ctrl_reset_ai(void *body) {
    Machine *car = (Machine *)body;
    CpuBlock *ai;
    u32 saved_heap;
    s16 id;
    f64 clamped;
    f32 slack;
    ai = car->cpu_driver;
    saved_heap = ai->heap;
    av_copy_memset_lc(ai, 0, 136);
    ai->heap = saved_heap;
    id = car->kind;
    if (id >= 41) {
        ai->param = id % 4;
    } else {
        ai->param = id;
    }
    if (car->cpu_takeover == 0) {
        ai->flags |= 0x20000000;
    } else {
        car->cpu_takeover = 0;
    }
    ai->state = 1;
    ai->target_car = 99;
    ai->start_delay = 255;
    ai->line_slack = 0.2 * (100.0 - (f32)(enemy_ctrl_cpu_level.precision_rate * (f32)(u32)cpu_params[ai->param].precision));
    slack = ai->line_slack;
    clamped = clamp_value(slack);
    ai->line_slack = (f32)clamped;
    if (car->slip_scale > 1.0)
        ai->flags |= 0x1000000;
    if (car->slip_scale > 1.6)
        ai->flags |= 0x800000;
    if (car->slide_yaw_scale < 21.0)
        ai->flags |= 0x400000;
    if (car->boost_strength > 15.0)
        ai->flags |= 0x200000;
    ai->flags = (ai->flags & ~0x8000) | ((cpu_params[ai->param].flags >> 14) & 0x8000);
    ai->flags = (ai->flags & ~0x4000) | ((cpu_params[ai->param].flags >> 14) & 0x4000);
    ai->zone = 255;
    ai->zone_type = 255;
    ai->lane = cpu_params[ai->param].lane;
    ai->saved_lane = 255;
    ai->next_lane = 255;
}

#define abs(x) PPC_ABS(x)

#define fabs(x) PPC_FABS(x)

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

#define SIGN(x) ((x) > 0.0 ? 1.0 : ((x) < 0.0 ? -1.0 : 0.0))

#define POINT(lane, i) cpu_points[(i) + ((lane) << 9)]

static inline s32 cpu_bit(u32 mask, s32 n) {
    return PPC_RLWNM(mask, (n + 1) & 31, 31, 31);
}

static inline s16 cpu_find_slot(u32 zone) {
    s16 found = -1;
    u32 i;

    for (i = 0; i < cpu_slot_count; i++) {
        if (zone == cpu_slots[i].zone) {
            found = i;
            break;
        }
    }
    return found;
}

/* the state the race position asks for */

static inline u8 cpu_wanted_state(Progress *prog) {
    if (cpu_best_player_rank >= prog->rank) {
        return 0;
    } else if (cpu_worst_player_rank > prog->rank) {
        return 1;
    } else {
        return 2;
    }
}

void EnemyControlMain(Machine *car) {
    f32 boost;
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 d[3];
    s32 slot;
    f32 v[3];
    f32 scratch_value;
    Progress *prog;
    Progress *other;
    CpuZone *zone;
    f32 road_width;
    u32 zi;
    s16 abs_angle;
    CpuZone *z;
    f32 scale;
    f32 rival_lat;
    f32 ahead;
    f32 rival_side;
    f32 best_dist;
    f32 best_side;
    f32 gap;
    f32 side_gap;
    f32 aim;
    f32 best;
    f32 lo;
    f32 lim;
    f32 side;
    CpuBlock *ai;
    s16 dir;
    f32 hi;
    f32 dist;
    f32 base;
    f32 first_start;
    f32 room;
    s32 inside;
    s32 done;
    s32 none;
    s32 first;
    s32 use_line;
    s16 angle;
    f32 t;
    u32 i;
    u32 mask;
    u8 want;

    rival_lat = 0.0f;
    rival_side = rival_lat;
    done = 0;
    if (cpu_enabled == 0) {
        return;
    }
    if (game_is_paused2() != 0) {
        return;
    }
    ai = car->cpu_driver;
    if (ai == NULL) {
        return;
    }

    /* waiting on the grid */
    if ((*(u32 *)ai >> 29) & 1 && (car->flags & 0x8000)) {
        if (ai->start_delay == 0xFF) {
            ai->start_delay = (s32)(cpu_rand() * 120) / 32767;
            cpu_deal_slots(car, car->cpu_driver);
        }
        if (ai->start_delay != 0) {
            ai->accel = 0.0f;
            if (game_race_state.flags & 0x4000) {
                ai->start_delay--;
            }
        } else {
            ai->accel = 1.0f;
        }
        return;
    }
    if (ai->flags & 1) {
        enemy_ctrl_update_scripted_mode(car);
        return;
    }
    if ((ai->flags >> 1) & 1) {
        enemy_ctrl_update_formation(car);
        return;
    }

    {
        extern void mathutil_mtxA_set_3x3(void *);
        mathutil_mtxA_set_3x3(car->body_mtx);
    }
    {
        f32 x;

        x = car->pos[0];
        base = car->pos[1];
        dist = car->pos[2];
        mtx_set_translate((void *)LC_BASE, x, base, dist);
    }
    prog = car_get_progress(car->id);
    road_width = prog->road_width;
    scale = 1.0f / road_width;
    ai->prev_lateral = ai->lateral;
    ai->lateral = prog->rel_xpos * scale;
    ai->sect_index = coli_find_sect_at_distance(&scratch_value, prog->lap_distance, ai->sect_index);
    if (car->flags & 0x40000) {
        cpu_deal_slots(car, ai);
    }

    angle = prog->yaw_on_road;
    dir = angle > 0 ? 1 : (angle < 0 ? -1 : 0);
    if ((prog->m_search & 0x1400000) && fabs(ai->lateral) > 0.25) {
        dir *= -1;
    }
    abs_angle = abs(angle);

    switch (ai->state) {
    case 4:
        ai->timer--;
        if (car->flags & 0x800000) {
            ai->timer = 4;
            if (ai->wall_hit_frames < 10) {
                ai->wall_hit_frames++;
            }
        }
        if (ai->timer == 0) {
            ai->flags |= 0x2000000;
            ai->state = 1;
            ai->wall_hit_frames = 0;
        }
        break;
    case 3:
        if (abs_angle < 0x3000 && ai->recover_timer == 0) {
            ai->target = CLAMP(ai->lateral, -0.42, 0.42);
            ai->recover_timer = 120;
        }
        if (ai->recover_timer != 0) {
            ai->recover_timer--;
            if (ai->recover_timer == 0) {
                ai->state = 1;
            }
        }
        break;
    case 5:
    case 6:
        if (!cpu_outside_ranges(prog->lap_distance)) {
            ai->timer = 0;
            ai->flags |= 0x2000000;
            ai->state = 1;
            ai->target_car = 99;
        } else {
            ai->timer--;
            if (ai->timer == 0) {
                ai->flags |= 0x2000000;
                ai->state = 1;
                ai->target_car = 99;
            }
        }
        break;
    }

    /* pick a target car to attack */
    switch (ai->state) {
    case 3:
    case 4:
        break;
    default:
        if (car->flags & 0x800000) {
            if (((ai->flags >> 28) & 1) && ai->zone_type != 1) {
                ai->flags &= ~0x10000000;
                ai->zone = 0xFF;
                ai->zone_type = 0xFF;
            }
            ai->timer = 4;
            ai->wall_hit_frames = 1;
            ai->state = 4;
            ai->state_timer = 0;
        } else {
            if (abs_angle > 0x3800 && !((ai->flags >> 16) & 1)) {
                if (ai->lateral < 0.0) {
                    ai->target = 0.4f;
                } else {
                    ai->target = -0.4f;
                }
                ai->state = 3;
                ai->state_timer = 0;
            }
            if (ai->state != 6 && !((ai->flags >> 28) & 1) && !(car->flags & 2) && cpu_outside_ranges(prog->lap_distance)) {
                s8 count;
                u32 best_index;
                u32 best_kind;
                u32 kind;

                count = car_get_count();
                best_dist = 100000.0f;
                best_index = 99;
                best_kind = 0;
                for (i = 0; i < count; i++) {
                    kind = 0;
                    if (car->id == i) {
                        continue;
                    }
                    if (ai->target_car == i && ai->timer != 0) {
                        continue;
                    }
                    if (cpu_pairs->branch[car->id] != cpu_pairs->branch[i]) {
                        continue;
                    }
                    gap = car_get_course_gap(car->id, i);
                    if (fabs(best_dist) < fabs(gap)) {
                        continue;
                    }
                    side_gap = car_get_side_gap(car->id, i);
                    if (cpu_bit(cpu_pairs->close_ahead[car->id], i) && fabs(side_gap) < 4.0) {
                        if (car->speed > car_get_speed(i)) {
                            kind = 1;
                        }
                    }
                    if ((cpu_bit(cpu_pairs->close_ahead[car->id], i) || cpu_bit(cpu_pairs->close_behind[car->id], i)) && fabs(side_gap) < 10.0) {
                        u32 r = cpu_seed * 0x41C64E6D + 0x3039;

                        cpu_seed = r;
                        r = (r >> 16) & 0x7FFF;
                        if (32767.0f * (cpu_level.attack_rate * cpu_params[ai->param].attack) / 6000.0f > r) {
                            kind = 2;
                        }
                    }
                    if (kind != 0) {
                        best_dist = gap;
                        best_index = i;
                        best_side = side_gap;
                        best_kind = kind;
                    }
                }
                if (best_index != 99 && !((ai->flags >> 2) & 1)) {
                    ai->state_timer = 0;
                    ai->timer = 60;
                    if (best_kind == 1) {
                        ai->state = 5;
                    } else {
                        ai->state = 6;
                    }
                    ai->target_car = best_index;
                    other = car_get_progress(best_index);
                    {
                        f32 lat = other->rel_xpos;

                        rival_lat = fabs(lat) < 1e-05 ? 1e-05 : lat;
                    }
                    rival_side = fabs(best_side) < 1e-05 ? 1e-05 : best_side;
                }
            }
        }
        break;
    }

    /* settle on the state the race position asks for */
    switch (ai->state) {
    case 0:
    case 1:
    case 2:
        want = cpu_wanted_state(prog);
        if ((ai->flags >> 25) & 1) {
            ai->flags &= ~0x2000000;
            ai->state = want;
            ai->state_timer = 0;
        } else if (want != *(u8 *)&ai->state) {
            if (ai->state_timer == 0) {
                ai->next_state = want;
                ai->state_timer = 60;
            } else {
                ai->state_timer--;
                if (ai->state_timer == 0) {
                    ai->state = ai->next_state;
                }
            }
        } else {
            ai->state_timer = 0;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }

    /* choose the lateral target */
    if ((ai->flags >> 29) & 1) {
        ai->target = ai->lateral;
        done = 1;
        ai->flags &= ~0x20000000;
        ai->start_hold_timer = 180;
        ai->boost_wait_timer = 0xFF;
        ai->flags |= 0x8000000;
    }
    if (!done && ai->state == 3) {
        done = 1;
    }
    if (!done && ai->state == 6) {
        ai->target = scale * car_get_progress(ai->target_car)->rel_xpos;
        done = 1;
    }
    if (!done && rival_lat != 0.0) {
        inside = 0;
        if (fabs(rival_side) > 2.0) {
            f32 s = rival_side < 0.0 ? 1.0 : -1.0;

            aim = 5.0 * s + rival_lat;
            if (fabs(aim) < 0.5 * road_width - 5.0) {
                inside = 1;
            }
        }
        if (!inside) {
            f32 s = rival_lat < 0.0 ? -1.0 : 1.0;

            aim = s * (fabs(rival_lat) - 5.0);
        }
        done = 1;
        ai->target = aim * scale;
    }
    if (!done && ((ai->flags >> 27) & 1)) {
        done = 1;
    }
    if (ai->cooldown != 0) {
        ai->cooldown--;
    }
    if (!done && ai->cooldown == 0) {
        if (car->energy < cpu_params[ai->param].min_energy && !cpu_bit(ai->flags, 28) && cpu_level.ignore_recharge == 0 && !(ai->flags & 0x14000000)) {
            for (zone = cpu_zones; zone->end > -1.0; zone++) {
                if (zone->type != 1 || zone->end < prog->lap_distance) {
                    continue;
                }
                if (zone->group == ai->lane % (prog->branch_record_count - 1) + 1) {
                    ai->flags |= 0x4000000;
                } else if (prog->branch_record_count <= 1) {
                    ai->next_lane = zone->group - 1;
                    ai->flags |= 0x4000000;
                    break;
                }
            }
        }
        if (car->energy > 95.0 && ((ai->flags >> 26) & 1)) {
            ai->flags &= ~0x4000000;
        }

        best = ai->target;
        zi = 0;
        for (z = cpu_zones; z->end > -1.0; zi++, z++) {
            if (ai->zone == zi) {
                continue;
            }
            if (prog->branch != 0 && z->group != prog->branch) {
                continue;
            }
            if (((*(u32 *)ai >> 20) & 1) && z->type != 1) {
                continue;
            }
            if (z->start - 150.0 > prog->lap_distance) {
                continue;
            }
            if (z->type == 1 && !cpu_bit(ai->flags, 28)) {
                if (cpu_level.ignore_recharge != 0) {
                    continue;
                }
                if (z->end < prog->lap_distance) {
                    continue;
                }
                if (car->energy > 95.0) {
                    continue;
                }
                if ((prog->m_search & 0x400000) && fabs(ai->lateral) > 0.25) {
                    continue;
                }
                if (ai->lateral > z->left && ai->lateral < z->right) {
                    scratch_value = ai->lateral;
                } else {
                    if (!(prog->m_search & 0x1400000)) {
                        lim = 0.5 - 10.0 * scale;
                        lo = CLAMP(z->left, -lim, lim);
                        hi = CLAMP(z->right, -lim, lim);
                    } else {
                        lo = z->left;
                        hi = z->right;
                    }
                    if (ai->lateral < lo) {
                        hi = lo + 0.5 * (hi - lo);
                    }
                    if (ai->lateral > hi) {
                        lo = lo + 0.5 * (hi - lo);
                    }
                    scratch_value = lo + (hi - lo) * (cpu_rand() / 32767.0f);
                }
                if ((ai->flags >> 28) & 1) {
                    if (ai->zone_type == 3 || fabs(ai->lateral - scratch_value) < fabs(ai->lateral - best)) {
                        best = scratch_value;
                        ai->zone = zi;
                        ai->zone_type = z->type;
                    }
                    continue;
                }
            } else {
                if (z->type != 3) {
                    continue;
                }
                if (ai->zone_type == 1) {
                    continue;
                }
                if (cpu_level.ignore_dash_plates != 0) {
                    continue;
                }
                if (z->start < prog->lap_distance) {
                    continue;
                }
                if (car->flags & 2) {
                    continue;
                }
                slot = cpu_find_slot(zi);
                if (slot == -1) {
                    mask = 0;
                } else {
                    mask = cpu_slots[slot].mask;
                }
                if (!cpu_bit(mask, car->id)) {
                    continue;
                }
                scratch_value = road_width * (0.5 * (z->left + z->right));
                if (prog->m_search & 0x1400000) {
                    f32 alt;

                    if (scratch_value < 0.0) {
                        alt = scratch_value + road_width;
                    } else {
                        alt = scratch_value - road_width;
                    }
                    scratch_value = scratch_value - prog->rel_xpos;
                    alt = alt - prog->rel_xpos;
                    scratch_value = fabs(scratch_value) < fabs(alt) ? scratch_value : alt;
                    if (fabs(scratch_value) > 0.4 * road_width) {
                        continue;
                    }
                } else {
                    scratch_value = scratch_value - prog->rel_xpos;
                }
                if (abs((s16)mathutil_atan2(scratch_value, z->end - prog->lap_distance)) > 0x1000) {
                    continue;
                }
                scratch_value = 0.5 * (z->right + z->left);
                if ((ai->flags >> 28) & 1) {
                    if (ai->zone_type == 1) {
                        continue;
                    }
                    if (fabs(ai->lateral - scratch_value) < fabs(ai->lateral - best)) {
                        best = scratch_value;
                        ai->zone = zi;
                        ai->zone_type = z->type;
                    }
                    continue;
                }
            }
            best = scratch_value;
            ai->zone = zi;
            ai->zone_type = z->type;
            ai->flags |= 0x10000000;
            if (z->type == 1) {
                ai->flags &= ~0x4000000;
            }
            if (ai->state == 5 || ai->state == 6) {
                ai->timer = 0;
                ai->state = 1;
                ai->target_car = 99;
            }
        }
        if (ai->state != 5) {
            ai->target = best;
        }
    }
    if (!done && ai->state == 5) {
        done = 1;
    }
    if (!done && ((ai->flags >> 28) & 1) && ai->zone_type == 1) {
        done = 1;
        zone = &cpu_zones[ai->zone];
        if ((prog->branch != 0 && zone->group != prog->branch) || car->energy > 99.0 || zone->end < prog->lap_distance ||
            ((prog->m_search & 0x400000) && fabs(ai->lateral) > 0.25)) {
            ai->flags &= ~0x10000000;
            ai->zone = 0xFF;
            ai->zone_type = 0xFF;
            done = 0;
        }
    }

    /* steer along the course line */
    if (!done) {
        use_line = 1;
        if (((ai->flags >> 28) & 1) && ai->zone_type == 3) {
            slot = cpu_find_slot(ai->zone);
            zone = &cpu_zones[ai->zone];
            if (!(prog->m_search & 0x1400000) && fabs(ai->lateral) > fabs(ai->prev_lateral) && fabs(ai->lateral) > 0.4 && !(car->flags & 2)) {
                ai->flags &= ~0x10000000;
                ai->zone = 0xFF;
                ai->zone_type = 0xFF;
                ai->cooldown = 5;
            } else if ((prog->branch != 0 && zone->group != prog->branch) || zone->start < prog->lap_distance) {
                ai->flags &= ~0x10000000;
                ai->zone = 0xFF;
                ai->zone_type = 0xFF;
            } else {
                mathutil_mtxA_rigid_inv_tf_point(car->pos, a);
                mathutil_mtxA_rigid_inv_tf_point(cpu_slots[slot].pos, b);
                use_line = 0;
            }
        }
        if (use_line) {
            s32 next;
            s32 prev;
            s32 far;
            s32 idx;
            s32 n;

            idx = prog->lap_distance * cpu_line_scale;
            n = 0;
            while (LINE(ai->lane, idx) == -128) {
                n++;
                if (--idx < 0) {
                    idx += 512;
                }
            }
            t = cpu_line_scale * (prog->lap_distance - cpu_line_step * (idx + n));
            next = idx;
            do {
                if (++next >= 512) {
                    next -= 512;
                }
            } while (LINE(ai->lane, next) == -128);
            far = cpu_line_scan(ai, next, &t);
            prev = far;
            do {
                if (--prev < 0) {
                    prev += 512;
                }
            } while (LINE(ai->lane, prev) == -128);
            mathutil_mtxA_rigid_inv_tf_point(POINT(ai->lane, idx), a);
            mathutil_mtxA_rigid_inv_tf_point(POINT(ai->lane, next), c);
            mathutil_mtxA_rigid_inv_tf_point(POINT(ai->lane, prev), d);
            mathutil_mtxA_rigid_inv_tf_point(POINT(ai->lane, far), b);
            a[0] = a[0] * (1.0 - t) + c[0] * t;
            a[1] = a[1] * (1.0 - t) + c[1] * t;
            a[2] = a[2] * (1.0 - t) + c[2] * t;
            b[0] = d[0] * (1.0 - t) + b[0] * t;
            b[1] = d[1] * (1.0 - t) + b[1] * t;
            b[2] = d[2] * (1.0 - t) + b[2] * t;
        }
        dist = b[0];
        side = SIGN(dist);
        dist = fabs(dist);
        angle = -mathutil_atan2(a[0] - b[0], mathutil_distance_2d(a[1], a[2], b[1], b[2]));
        dir = angle > 0 ? 1 : (angle < 0 ? -1 : 0);
        abs_angle = abs(angle);
        ai->target = ai->lateral + b[0] * scale;
        ahead = -b[2];
    } else {
        f32 want_lat = ai->target * road_width;
        f32 off = want_lat - prog->rel_xpos;

        if (prog->m_search & 0x1400000) {
            f32 off_r = want_lat - (prog->rel_xpos + road_width);
            f32 off_l = want_lat - (prog->rel_xpos - road_width);

            if (fabs(off) > fabs(off_r)) {
                off = off_r;
            }
            if (fabs(off) > fabs(off_l)) {
                off = off_l;
            }
        }
        side = SIGN(off);
        dist = fabs(off);
        ahead = 0.0f;
    }

    /* boost */
    if (ai->state == 4 || (ai->state == 3 && ai->recover_timer == 0) ||
        (ai->state == 6 && car_get_course_gap(car->id, ai->target_car) < 0.0) || ai->boost_wait_timer != 0 || ((ai->flags >> 4) & 1)) {
        boost = 0.0f;
    } else {
        none = 1;
        first = 1;
        scratch_value = 10000000.0f;
        for (zone = cpu_zones; zone->end > -1.0; zone++) {
            if (zone->type != 1) {
                continue;
            }
            if (zone->group != 0 && prog->branch != 0 && zone->group != prog->branch) {
                continue;
            }
            if (first) {
                first_start = zone->start;
                first = 0;
            }
            if (zone->end < prog->lap_distance) {
                continue;
            }
            if (zone->start < prog->lap_distance && zone->end > prog->lap_distance && (zone->group == 0 || zone->group == prog->branch)) {
                scratch_value = 0.0f;
                none = 0;
                break;
            }
            if (zone->start - prog->lap_distance < scratch_value) {
                scratch_value = zone->start - prog->lap_distance;
                none = 0;
            }
        }
        if (none) {
            if (prog->lap == game_race_state.lap_count - 1 && cpu_level.class_id > 1 && cpu_level.class_id < 5) {
                scratch_value = *stcoli_data->length - prog->lap_distance;
            } else if (!first) {
                scratch_value = *stcoli_data->length + first_start - prog->lap_distance;
            } else {
                scratch_value = 10000.0f;
            }
        }
        if (cpu_level.class_id == 0) {
            scratch_value = scratch_value > 3000.0 ? scratch_value : 3000.0;
        } else if (cpu_level.class_id == 1) {
            scratch_value = scratch_value > 1000.0 ? scratch_value : 1000.0;
        } else if (cpu_level.class_id == 2) {
            scratch_value = scratch_value > 500.0 ? scratch_value : 500.0;
        }
        boost = cpu_params[ai->param].boost / 100.0;
        if (scratch_value > 0.0) {
            boost = boost * ((car->energy / 20.0f) / (scratch_value / (50.0 / 9.0)));
        }
        switch (ai->state) {
        case 0:
            boost *= 0.8;
        case 1:
            boost *= 0.8;
        case 2:
        case 5:
        case 6:
            if (car->speed < 200.0) {
                boost *= 2.0;
            } else if (car->speed < 400.0) {
                boost *= 1.5;
            } else if (car->speed < 800.0) {
                boost *= 1.25;
            }
            boost *= cpu_level.boost_rate;
            if ((ai->flags >> 21) & 1) {
                boost *= 1.5;
            }
            break;
        }
    }

    /* throttle */
    if (ai->state == 3 && ai->recover_timer == 0) {
        ai->brake = 1.0f;
    } else {
        ai->brake = 0.0f;
    }
    switch (ai->state) {
    case 0:
        scratch_value = prog->race_distance - cpu_best_player_distance - 50.0;
        scratch_value = CLAMP(scratch_value, 0.0, 300.0);
        if (cpu_best_player_rank == prog->rank) {
            ai->accel = 1.0f;
        } else {
            ai->accel = cpu_level.base_accel + scratch_value / 300.0 * (cpu_level.min_accel - cpu_level.base_accel);
        }
        break;
    default:
    case 1:
        ai->accel = cpu_level.base_accel;
        break;
    case 2:
        scratch_value = cpu_worst_player_distance - prog->race_distance - 50.0;
        scratch_value = CLAMP(scratch_value, 0.0, 300.0);
        ai->accel = cpu_level.base_accel + scratch_value / 300.0 * (cpu_level.max_accel - cpu_level.base_accel);
        break;
    case 4:
        ai->accel = 0.5f;
        break;
    case 3:
        if (abs_angle < 0x4000) {
            ai->accel = cpu_level.max_accel;
        } else {
            ai->accel = 0.0f;
        }
        break;
    case 5:
        if (ai->accel < cpu_level.min_accel) {
            ai->accel = cpu_level.min_accel;
        }
        break;
    case 6:
        if (car_get_course_gap(car->id, ai->target_car) > 0.0f) {
            ai->accel = cpu_level.max_accel;
        } else {
            ai->accel = 0.0f;
        }
        break;
    }
    switch (ai->state) {
    case 0:
    case 1:
    case 2:
        if ((ai->flags >> 15) & 1) {
            ai->accel *= 1.1;
        } else if ((ai->flags >> 14) & 1) {
            ai->accel *= 0.9;
        }
        break;
    }
    if (!((ai->flags >> 24) & 1) || (car->flags & 0x3800000)) {
        if (((s32)car_has_drifting_corner(car->id)) != 0) {
            if (ai->blink > 254) {
                ai->blink = 253;
            }
            ai->blink++;
            if (ai->blink & 1) {
                ai->accel = 0.0f;
            }
            boost = 0.0f;
        }
    }
    if ((ai->flags >> 23) & 1) {
        ai->flags |= 0x40000000;
    }
    if (boost < 1.1920929e-07f) {
        ai->flags &= ~0x20000;
    } else if (car->energy > cpu_params[ai->param].min_energy) {
        if (car->boost_timer == 0 && ((ai->flags >> 17) & 1)) {
            ai->flags |= 0x80000000;
            ai->flags &= ~0x20000;
        } else if (cpu_rand() / 32767.0f < boost) {
            if (car->boost_timer != 0) {
                ai->flags |= 0x20000;
            } else {
                ai->flags |= 0x80000000;
            }
        }
    }

    /* steering */
    base = 0.0f;
    lo = 8.0f;
    hi = 20.0f;
    if ((*(u32 *)ai >> 22) & 1) {
        lo = lo * (0.8 * car->slide_yaw_scale / 20.0);
    }
    if ((ai->flags >> 18) & 1) {
        if (dist < lo) {
            ai->flags &= ~0x40000;
        }
    } else if (dist > 20.0f) {
        ai->flags |= 0x40000;
    }
    if ((ai->flags >> 19) & 1) {
        if (abs_angle < 0x600) {
            ai->flags &= ~0x80000;
        }
    } else if (abs_angle > 0x2000) {
        ai->flags |= 0x80000;
    }
    if (!((ai->flags >> 28) & 1)) {
        base = ai->line_slack;
        if (!(prog->m_search & 0x1400000)) {
            f64 used = road_width * fabs(ai->lateral);
            f64 limit = 0.5 * road_width - 10.0;

            if (base + used > limit) {
                room = limit - used;
                base = room > 0.0f ? room : 0.0f;
            }
        }
        lo += base;
        hi += base;
    }
    switch (ai->state) {
    case 4:
        if (abs_angle < 0x2000) {
            ai->steer = 0.025 * cpu_level.max_steer + fabs(ai->steer);
        } else {
            ai->steer = fabs(ai->steer) - 0.1 * cpu_level.max_steer;
        }
        dir = side;
        break;
    case 3:
    default:
        if (ai->state == 3 && ai->recover_timer == 0) {
            if (car->speed < 400.0) {
                ai->steer = cpu_level.max_steer;
                dir = -side;
            } else {
                ai->steer = 0.0f;
            }
        } else if ((ai->flags >> 18) & 1) {
            if (dist > hi) {
                ai->steer = cpu_level.max_steer;
                dir = side;
            } else if (dist > lo) {
                ai->steer = cpu_level.max_steer * ((dist - lo) / (hi - lo));
                dir = side;
            } else {
                ai->steer = 0.0f;
            }
        } else if (abs_angle > 0x1000) {
            ai->steer = cpu_level.max_steer;
        } else {
            ai->steer = abs_angle / 4096.0f * cpu_level.max_steer;
        }
        break;
    }
    switch (ai->state) {
    case 4:
        ai->slide = cpu_level.max_slide;
        break;
    case 3:
    default:
        if (ai->state == 3 && ai->recover_timer == 0) {
            if (car->speed < 400.0) {
                ai->slide = -cpu_level.max_slide;
            } else {
                ai->slide = 0.0f;
            }
            break;
        }
        if ((ai->flags >> 19) & 1) {
            if (abs_angle > 0x1000) {
                ai->slide = cpu_level.max_slide;
            } else {
                ai->slide = abs_angle / 4096.0f * cpu_level.max_slide;
            }
            side = dir;
        } else if (dist < base) {
            ai->slide = 0.0f;
        } else if (dist < lo) {
            ai->slide = cpu_level.max_slide * ((dist - base) / (lo - base));
        } else {
            ai->slide = cpu_level.max_slide;
        }
        if (!((ai->flags >> 19) & 1) && ahead > 50.0) {
            f32 fade = 1.3 + -0.006 * ahead;

            ai->slide *= CLAMP(fade, 0.1, 1.0);
        }
        break;
    }
    if (car->flags & 2) {
        if (ai->last_pos != prog->lap_distance && fabs(ai->lateral) < 0.45) {
            ai->pitch = 1.0f;
        } else {
            f32 tilt;

            mathutil_mtxA_rigid_inv_tf_vec(car->ground_normal, v);
            tilt = (s16)mathutil_atan2(-v[2], v[1]) / 2048.0f;
            ai->pitch = CLAMP(tilt, -1.0, 1.0);
            ai->accel = cpu_level.max_accel;
        }
    } else {
        ai->pitch = 0.0f;
    }
    if (ai->state == 6) {
        ai->flags |= 0x100000;
    }
    ai->steer = CLAMP(ai->steer, -cpu_level.max_steer, cpu_level.max_steer);
    ai->pitch = CLAMP(ai->pitch, -1.0, 1.0);
    ai->slide = CLAMP(ai->slide, -cpu_level.max_slide, cpu_level.max_slide);
    ai->accel = CLAMP(ai->accel, 0.0, cpu_level.max_accel);
    ai->brake = CLAMP(ai->brake, 0.0, 1.0);
    ai->steer = ai->steer * dir;
    ai->slide = ai->slide * side;
    ai->last_pos = prog->lap_distance;
}

void enemy_ctrl_apply_ai_output(CpuOutputCar *self) {
    CpuOutput *data = self->cpu_driver;

    self->steer = data->steer;
    self->pitch = data->pitch;
    self->accel = data->accel;
    self->brake = data->brake;
    self->slide = data->slide;

    if (data->flags >> 31) {
        self->flags |= 0x40;
        data->flags &= ~((u32)1 << 31);
    }
    if ((data->flags >> 30) & 1) {
        self->flags |= 0x1000;
        data->flags &= ~((u32)1 << 30);
    }
    if ((data->flags >> 20) & 1) {
        self->flags |= 0x8;
        data->flags &= ~((u32)1 << 20);
    }
}

u8 *enemy_ctrl_get_line_data(void) {
    return (u8 *)enemy_ctrl_line_data;
}

void enemy_ctrl_set_enabled(u8 value) {
    enemy_ctrl_enabled = value;
}

u8 enemy_ctrl_unused_bytes_9_to_13[8] __attribute__((aligned(8))) = {
    0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x00U, 0x00U, 0x00U
};

