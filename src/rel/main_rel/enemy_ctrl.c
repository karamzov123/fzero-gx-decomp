/* Computer drivers: setup and choice of a line. */
#include "game/cup.h"
#include "game/car_id.h"
#include "game/main_rel/car_flags.h"
#include "game/race_state.h"
#include "game/course_id.h"
#include "game/flag_bit.h"
#include "game/replay_event_names.h"
#include "game/float_constants.h"
#include "dol/av.h"
#include "rel/main_rel/coli_api.h"
#include "rel/main_rel/car_api.h"
#include "game/mtx34.h"
#include "dol/mathutil_angle.h"
#include "msl/file_io.h"
#include "rel/main_rel/stcoli_api.h"
#include "rel/main_rel/enemy_ctrl_d_api.h"
#include "dol/mathutil.h"
#include "minmax.h"
#include "game/scene_work.h"
#include "game/main_rel/car_types.h"
#include "game/main_rel/cpu_driver.h"
#include "game/main_rel/car_progress.h"
#include "types.h"
#include "game/mode.h"
#include "game/load_handle.h"
#include "rel/main_rel/load_api.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "lc_mtx.h"
#include "mathutil.h"
#include "rel/main_rel/globals.h"
#include "dol/avfile.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/replay_api.h"

/* CpuZone.type, CpuDriver.zone_type */
enum {
    CPU_ZONE_RECHARGE = 1,
    CPU_ZONE_DASH_PLATE = 3,
    CPU_ZONE_NONE = 255,
};

#include "game/main_rel/enemy_ctrl_types.h"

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

extern CarProgress *car_get_progress(s32 index);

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

const char *enemy_ctrl_replay_event_names[8] __attribute__((aligned(8))) = REPLAY_EVENT_NAMES;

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
Vec3 *enemy_ctrl_line_points = NULL;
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

void enemy_ctrl_setup_cars(CarBody *racer);
void enemy_ctrl_reset_ai(CarBody *body);

static inline u32 cpu_rand(void) {
    enemy_ctrl_random_seed = enemy_ctrl_random_seed * 0x41C64E6D + 0x3039;
    return (enemy_ctrl_random_seed >> 16) & 0x7FFF;
}

static s32 cpu_line_scan(CpuDriver *ai, s32 from, f32 *t) {
    s32 k;
    s32 j;
    s32 found;

    found = 0;
    for (k = 1; k < 30; k++) {
        j = k + from;
        if (j >= 512) {
            j -= 512;
        }
        if (enemy_ctrl_line_data[(ai->lane << 9) + j] != -128) {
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
    f32 *range = enemy_ctrl_current_ranges;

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

static void cpu_deal_slots(CarBody *car, CpuDriver *ai) {
    CpuSlot *slot = enemy_ctrl_cpu_slots;
    u32 threshold = 32767.0f * enemy_ctrl_cpu_level.boost_rate * (0.01 * enemy_ctrl_params[ai->param].dash_plate_rate);
    u32 i;

    for (i = 0; i < enemy_ctrl_cpu_slot_count; i++, slot++) {
        if (threshold < cpu_rand()) {
            slot->mask &= ~((u32)0x80000000 >> car->index);
        } else {
            slot->mask |= 0x80000000 >> car->index;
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

static inline f32 *CourseData(u8 course) {
    if (course <= 35) {
        return (void *)enemy_ctrl_course_ranges[course];
    }
    return 0;
}

static inline void SetFlags(CpuLevel *level, f32 *v) {
    enemy_ctrl_current_ranges = v;
    level->ignore_dash_plates = 0;
    level->ignore_recharge = 0;
    switch (level->course_id) {
    case COURSE_CYLINDER_WAVE:
        level->ignore_dash_plates = 1;
    case COURSE_LATERAL_SHIFT:
    case COURSE_ORDEAL:
    case COURSE_SLIM_LINE_SLITS:
        level->ignore_recharge = 1;
    }
}

static inline void SetCourse(CpuLevel *level, u32 course) {
    f32 *v;
    level->course_id = course;
    v = CourseData(course);
    SetFlags(&enemy_ctrl_cpu_level, v);
}

static inline void cpu_init_slots(s32 index) {
    CpuZone *zone;
    s32 k;
    f32 left;
    f32 right;
    f32 mid;
    Vec3 *dest;
    u32 sublane;
    ColiState *t;
    f32 sect_param;
    s32 sect;
    k = index;
    for (zone = enemy_ctrl_cpu_zones; zone->end > -1.0; index++, zone++) {
        if (zone->type == CPU_ZONE_RECHARGE) {
            continue;
        }
        left = zone->left;
        right = zone->right;
        if (left > right) {
            right = 1.0 + right;
            mid = 0.5 * (left + right);
            if (mid > 0.5) {
                mid -= 1.0;
            }
        } else {
            mid = 0.5 * (left + right);
        }
        dest = &((CpuSlot *)((u8 *)enemy_ctrl_cpu_slots + k))->pos;
        sublane = zone->group;
        sect = coli_find_sect_at_distance(&sect_param, zone->start, 0);
        coli_calc_road_frames(sect_param, sect, 0);
        t = coli_get_state();
        if (sublane == 0 && t->branch_record_count > 1) {
            sublane = 1;
        }
        coli_get_road_point(&t->probes[sublane], mid, dest);
        ((CpuSlot *)((u8 *)enemy_ctrl_cpu_slots + k))->zone = index;
        ((CpuSlot *)((u8 *)enemy_ctrl_cpu_slots + k))->mask = 0;
        k += sizeof(CpuSlot);
    }
}

void enemy_ctrl_init(CarBody *cars) {
    ColiState *track;
    s32 loaded;
    FILE *file;
    s32 i;
    s32 j;
    u32 prev;
    s32 lane;
    u32 count;
    LoadHandle res;
    char name[32];
    f32 sect_ratio;

    loaded = 0;
    enemy_ctrl_cpu_pairs = alloc_from_heap(__OSCurrHeap, 540, "enemy_ctrl.c", 0x297);
    enemy_ctrl_line_data = alloc_from_heap(__OSCurrHeap, 0x800, "enemy_ctrl.c", 0x298);
    enemy_ctrl_line_points = alloc_from_heap(__OSCurrHeap, 4 * 512 * sizeof(Vec3), "enemy_ctrl.c", 0x299);
    sprintf(name, "line%02d.bin", game_get_course_id());
    file = fopen(name, "rb");
    if (file != NULL) {
        fread(enemy_ctrl_line_data, 0x800, 1, file);
        fflush(file);
        fclose(file);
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
            s8 *next = enemy_ctrl_line_data;
            for (m = 0; m < 4; m++) {
                for (n = 0; n < 512; n++) {
                    *next++ = m * 50 - 75;
                }
            }
        }
        av_file_change_dir("..");
    }

    track = coli_get_state();
    prev = 0;
    for (i = 0; i < 512; i++) {
        prev = coli_find_sect_at_distance(&sect_ratio, i * enemy_ctrl_line_step, prev);
        coli_calc_road_frames(sect_ratio, prev, 0);
        for (j = 0; j < 4; j++) {
            if (track->branch_record_count == 1) {
                lane = 0;
            } else {
                lane = j % (track->branch_record_count - 1) + 1;
            }
            coli_get_road_point(&track->probes[lane], enemy_ctrl_line_data[j * 512 + i] / 256.0, &enemy_ctrl_line_points[j * 512 + i]);
        }
    }

    enemy_ctrl_cpu_zones = stcoli_get_cpu_zones();
    {
        s32 mode = mode_current;
        if (mode == MD_STORY) {
            if (race_select.class_id < 5 || race_select.class_id > 7) {
                race_select.class_id = 5;
            }
            enemy_ctrl_cpu_level.class_id = race_select.class_id;
        } else {
            if (race_select.class_id < 0 || race_select.class_id > CLASS_MASTER) {
                race_select.class_id = CLASS_STANDARD;
            }
            enemy_ctrl_cpu_level.class_id = race_select.class_id;
            if (mode == MD_TITLE) {
                enemy_ctrl_cpu_level.class_id = CLASS_EXPERT;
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
        CpuSlot *slots = alloc_from_heap(__OSCurrHeap, count * sizeof(CpuSlot), "enemy_ctrl.c", 0x369);
        enemy_ctrl_cpu_slots = slots;
        cpu_init_slots(0);
    }
    enemy_ctrl_setup_cars(cars);
}

void enemy_ctrl_setup_cars(CarBody *racer) {
    CpuDriver *sub;
    s32 offset;
    u32 i;
    u8 class_id;
    s32 count;

    enemy_ctrl_random_seed = replay_pick_random_seed();
    av_copy_memset_lc(enemy_ctrl_cpu_pairs, 0, 0x21C);
    if (mode_current == MD_STORY) {
        return;
    }
    count = (s8)car_get_count();
    offset = enemy_ctrl_cpu_level.course_id % 4;
    for (i = 0; i < count; i++) {
        if (racer->flags & BODY_CPU_CONTROL) {
            sub = racer->cpu_driver;
            if (FLAG_BIT(enemy_ctrl_params[sub->param].flags, 30)) {
                sub->lane = enemy_ctrl_params[sub->param].lane;
            } else {
                sub->lane = (offset + enemy_ctrl_params[sub->param].lane) & 3;
            }
        }
        racer++;
    }
    switch (enemy_ctrl_cpu_level.course_id) {
    case COURSE_TWIST_ROAD:
        class_id = enemy_ctrl_cpu_level.class_id;
        if (class_id == CLASS_EXPERT || class_id == CLASS_MASTER) {
            enemy_ctrl_cpu_level.boost_rate = 1.2 * (0.01 * enemy_ctrl_level_rates[class_id * 8 + 6]);
            enemy_ctrl_cpu_level.max_accel = 1.1 * (0.01 * enemy_ctrl_level_rates[enemy_ctrl_cpu_level.class_id * 8 + 0]);
            enemy_ctrl_cpu_level.base_accel = 1.05 * (0.01 * enemy_ctrl_level_rates[enemy_ctrl_cpu_level.class_id * 8 + 1]);
            enemy_ctrl_cpu_level.min_accel = 1.025 * (0.01 * enemy_ctrl_level_rates[enemy_ctrl_cpu_level.class_id * 8 + 2]);
        }
        break;
    case COURSE_SPLIT_OVAL:
        class_id = enemy_ctrl_cpu_level.class_id;
        if (class_id == CLASS_EXPERT || class_id == CLASS_MASTER) {
            enemy_ctrl_cpu_level.boost_rate = 1.1 * (0.01 * enemy_ctrl_level_rates[class_id * 8 + 6]);
        }
        break;
    }
}

/* Compares every pair of machines once a frame, keeps the gaps for the CPU drivers, updates their lanes, and notes
 * how the players are placed. */
void EnemyTotalControlMain(CarBody *cars) {
    CarProgress *progress;
    u32 i;
    u32 j;
    CpuDriver *cpu;
    CarBody *car;
    FILE *file;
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
            gap = car_get_course_gap((s32)i, j);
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
        if (!(cars[i].flags & BODY_CPU_CONTROL)) {
            continue;
        }
        cpu = cars[i].cpu_driver;
        if ((cpu->flags / CPU_WAITS_FOR_START) & 1) {
            cpu->start_hold_timer--;
            if (cpu->start_hold_timer == 0 ||
                (cpu->start_hold_timer < 120 &&
                    cpu_rand() < 273)) {
                cpu->flags &= ~CPU_WAITS_FOR_START;
                cpu->start_hold_timer = 0;
            }
        }
        if (cpu->boost_wait_timer != 0) {
            cpu->boost_wait_timer--;
        }
        progress = car_get_progress(i);
        if (cpu->next_lane != 0xFF) {
            enemy_ctrl_cpu_pairs->frames_off_line[i] = 0;
            cpu->flags &= ~CPU_ON_OTHER_BRANCH;
            if (cpu->saved_lane == 0xFF) {
                cpu->saved_lane = cpu->lane;
            }
            cpu->lane = cpu->next_lane;
            cpu->next_lane = 0xFF;
        } else if (progress->branch_record_count > 1 && progress->branch != cpu->lane % (progress->branch_record_count - 1) + 1) {
            car = car_get_body(i);
            enemy_ctrl_cpu_pairs->frames_off_line[i]++;
            cpu->flags |= CPU_ON_OTHER_BRANCH;
            if (enemy_ctrl_cpu_pairs->frames_off_line[i] > 60 || (car->flags & BODY_AIRBORNE) || (car->flags & BODY_HIT_WALL)) {
                enemy_ctrl_cpu_pairs->frames_off_line[i] = 0;
                cpu->flags &= ~CPU_ON_OTHER_BRANCH;
                if (cpu->saved_lane == 0xFF) {
                    cpu->saved_lane = cpu->lane;
                } else if (cpu->saved_lane == progress->branch - 1) {
                    cpu->saved_lane = 0xFF;
                }
                cpu->lane = progress->branch - 1;
            }
        } else if (!((cpu->flags / CPU_TO_RECHARGE) & 1)) {
            enemy_ctrl_cpu_pairs->frames_off_line[i] = 0;
            cpu->flags &= ~CPU_ON_OTHER_BRANCH;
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
    if (car_is_debug_enabled() != 0 && ((pad_buttons[1].pressed.buttons >> PAD_A) & 1)) {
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

void enemy_ctrl_reset_ai_wrapper(CarBody *body) {
    enemy_ctrl_reset_ai(body);
}

static inline f64 clamp_value(f32 x) {
    if (x < 0.0) return 0.0;
    if (x > 20.0) return 20.0;
    return x;
}

void enemy_ctrl_reset_ai(CarBody *body) {
    CarBody *car = body;
    CpuDriver *ai;
    u32 saved_heap;
    s16 id;
    f64 clamped;
    f32 slack;
    ai = car->cpu_driver;
    saved_heap = ai->heap;
    av_copy_memset_lc(ai, 0, 136);
    ai->heap = saved_heap;
    id = car->kind;
    if (id >= CAR_GARAGE) {
        ai->param = id % 4;
    } else {
        ai->param = id;
    }
    if (car->cpu_takeover == 0) {
        ai->flags |= CPU_NEW_RACE;
    } else {
        car->cpu_takeover = 0;
    }
    ai->state = CPU_STATE_NORMAL;
    ai->target_car = 99;
    ai->start_delay = 255;
    ai->line_slack = 0.2 * (100.0 - (enemy_ctrl_cpu_level.precision_rate * (f32)(u32)enemy_ctrl_params[ai->param].precision));
    slack = ai->line_slack;
    clamped = clamp_value(slack);
    ai->line_slack = (f32)clamped;
    if (car->slip_scale > 1.0)
        ai->flags |= CPU_SLIPPERY;
    if (car->slip_scale > 1.6)
        ai->flags |= CPU_VERY_SLIPPERY;
    if (car->slide_yaw_scale < 21.0)
        ai->flags |= CPU_TIGHT_SLIDE;
    if (car->boost_power > 15.0)
        ai->flags |= CPU_STRONG_BOOST;
    ai->flags = (ai->flags & ~CPU_FASTER) | ((enemy_ctrl_params[ai->param].flags >> 14) & CPU_FASTER);
    ai->flags = (ai->flags & ~CPU_SLOWER) | ((enemy_ctrl_params[ai->param].flags >> 14) & CPU_SLOWER);
    ai->zone = 255;
    ai->zone_type = CPU_ZONE_NONE;
    ai->lane = enemy_ctrl_params[ai->param].lane;
    ai->saved_lane = 255;
    ai->next_lane = 255;
}

#define abs(x) PPC_ABS(x)

#define fabs(x) PPC_FABS(x)

static inline f64 enemy_ctrl_sign(f64 x) {
    return x > 0.0 ? 1.0 : (x < 0.0 ? -1.0 : 0.0);
}

static inline s32 cpu_bit(u32 mask, s32 n) {
    return BIT_TEST_MSB(mask, n);
}

static inline s16 cpu_find_slot(u32 zone) {
    s16 found = -1;
    u32 i;

    for (i = 0; i < enemy_ctrl_cpu_slot_count; i++) {
        if (zone == enemy_ctrl_cpu_slots[i].zone) {
            found = i;
            break;
        }
    }
    return found;
}

/* the state the race position asks for */

static inline u8 cpu_wanted_state(CarProgress *prog) {
    if (enemy_ctrl_best_player_rank >= prog->rank) {
        return CPU_STATE_AHEAD;
    } else if (enemy_ctrl_worst_player_rank > prog->rank) {
        return CPU_STATE_NORMAL;
    } else {
        return CPU_STATE_BEHIND;
    }
}

/* Drives one CPU machine for a frame: chooses its state from the race position, then the lateral position,
 * steering, pedals, attacks and boost. */
void EnemyControlMain(CarBody *car) {
    f32 boost;
    Vec3 here;
    Vec3 ahead_point;
    Vec3 next_point;
    Vec3 previous_point;
    s32 slot;
    Vec3 local_normal;
    f32 distance;
    CarProgress *prog;
    CarProgress *other;
    CpuZone *zone;
    f32 road_width;
    u32 zone_index;
    s16 abs_angle;
    CpuZone *candidate;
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
    f32 zone_left;
    f32 lim;
    f32 side;
    CpuDriver *ai;
    s16 dir;
    f32 zone_right;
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
    if (enemy_ctrl_enabled == 0) {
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
    if ((*(u32 *)ai / CPU_NEW_RACE) & 1 && (car->flags & BODY_START_HOLD)) {
        if (ai->start_delay == 0xFF) {
            ai->start_delay = (s32)(cpu_rand() * 120) / 32767;
            cpu_deal_slots(car, car->cpu_driver);
        }
        if (ai->start_delay != 0) {
            ai->accel = 0.0f;
            if (game_race_state.flags & RACE_FLAG_COUNTDOWN) {
                ai->start_delay--;
            }
        } else {
            ai->accel = 1.0f;
        }
        return;
    }
    if (ai->flags & CPU_SCRIPTED) {
        enemy_ctrl_update_scripted_mode(car);
        return;
    }
    if ((ai->flags / CPU_IN_FORMATION) & 1) {
        enemy_ctrl_update_formation(car);
        return;
    }

    {
        extern void mathutil_mtxA_set_3x3(Mtx);
        mathutil_mtxA_set_3x3(car->body_mtx);
    }
    {
        f32 x;

        x = car->pos.x;
        base = car->pos.y;
        dist = car->pos.z;
        mtx_set_translate(LC_MTXA, x, base, dist);
    }
    prog = car_get_progress(car->index);
    road_width = prog->road_width;
    scale = 1.0f / road_width;
    ai->prev_lateral = ai->lateral;
    ai->lateral = prog->rel_xpos * scale;
    ai->sect_index = coli_find_sect_at_distance(&distance, prog->lap_distance, ai->sect_index);
    if (car->flags & BODY_LAP_DONE) {
        cpu_deal_slots(car, ai);
    }

    angle = prog->yaw_on_road;
    dir = angle > 0 ? 1 : (angle < 0 ? -1 : 0);
    if ((prog->road.m_search & 0x1400000) && fabs(ai->lateral) > 0.25) {
        dir *= -1;
    }
    abs_angle = abs(angle);

    switch (ai->state) {
    case CPU_STATE_HIT_WALL:
        ai->timer--;
        if (car->flags & BODY_HIT_WALL) {
            ai->timer = 4;
            if (ai->wall_hit_frames < 10) {
                ai->wall_hit_frames++;
            }
        }
        if (ai->timer == 0) {
            ai->flags |= CPU_CHOOSE_STATE;
            ai->state = CPU_STATE_NORMAL;
            ai->wall_hit_frames = 0;
        }
        break;
    case CPU_STATE_TURN_BACK:
        if (abs_angle < 0x3000 && ai->recover_timer == 0) {
            ai->target = CLAMP_LOW_FIRST(ai->lateral, -0.42, 0.42);
            ai->recover_timer = 120;
        }
        if (ai->recover_timer != 0) {
            ai->recover_timer--;
            if (ai->recover_timer == 0) {
                ai->state = CPU_STATE_NORMAL;
            }
        }
        break;
    case CPU_STATE_PASS:
    case CPU_STATE_ATTACK:
        if (!cpu_outside_ranges(prog->lap_distance)) {
            ai->timer = 0;
            ai->flags |= CPU_CHOOSE_STATE;
            ai->state = CPU_STATE_NORMAL;
            ai->target_car = 99;
        } else {
            ai->timer--;
            if (ai->timer == 0) {
                ai->flags |= CPU_CHOOSE_STATE;
                ai->state = CPU_STATE_NORMAL;
                ai->target_car = 99;
            }
        }
        break;
    }

    /* pick &a distance car to attack */
    switch (ai->state) {
    case CPU_STATE_TURN_BACK:
    case CPU_STATE_HIT_WALL:
        break;
    default:
        if (car->flags & BODY_HIT_WALL) {
            if (((ai->flags / CPU_IN_ZONE) & 1) && ai->zone_type != CPU_ZONE_RECHARGE) {
                ai->flags &= ~CPU_IN_ZONE;
                ai->zone = 0xFF;
                ai->zone_type = CPU_ZONE_NONE;
            }
            ai->timer = 4;
            ai->wall_hit_frames = 1;
            ai->state = CPU_STATE_HIT_WALL;
            ai->state_timer = 0;
        } else {
            if (abs_angle > 0x3800 && !((ai->flags / CPU_ON_OTHER_BRANCH) & 1)) {
                if (ai->lateral < 0.0) {
                    ai->target = 0.4f;
                } else {
                    ai->target = -0.4f;
                }
                ai->state = CPU_STATE_TURN_BACK;
                ai->state_timer = 0;
            }
            if (ai->state != CPU_STATE_ATTACK && !((ai->flags / CPU_IN_ZONE) & 1) && !(car->flags & BODY_AIRBORNE) &&
                cpu_outside_ranges(prog->lap_distance)) {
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
                    if (car->index == i) {
                        continue;
                    }
                    if (ai->target_car == i && ai->timer != 0) {
                        continue;
                    }
                    if (enemy_ctrl_cpu_pairs->branch[car->index] != enemy_ctrl_cpu_pairs->branch[i]) {
                        continue;
                    }
                    gap = car_get_course_gap(car->index, i);
                    if (fabs(best_dist) < fabs(gap)) {
                        continue;
                    }
                    side_gap = car_get_side_gap(car->index, i);
                    if (cpu_bit(enemy_ctrl_cpu_pairs->close_ahead[car->index], i) && fabs(side_gap) < 4.0) {
                        if (car->speed > car_get_speed(i)) {
                            kind = 1;
                        }
                    }
                    if ((cpu_bit(enemy_ctrl_cpu_pairs->close_ahead[car->index], i) ||
                            cpu_bit(enemy_ctrl_cpu_pairs->close_behind[car->index], i)) &&
                        fabs(side_gap) < 10.0) {
                        u32 random = enemy_ctrl_random_seed * 0x41C64E6D + 0x3039;

                        enemy_ctrl_random_seed = random;
                        random = (random >> 16) & 0x7FFF;
                        if (32767.0f * (enemy_ctrl_cpu_level.attack_rate * enemy_ctrl_params[ai->param].attack) / 6000.0f > random) {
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
                if (best_index != 99 && !((ai->flags / CPU_NO_ATTACKS) & 1)) {
                    ai->state_timer = 0;
                    ai->timer = 60;
                    if (best_kind == 1) {
                        ai->state = CPU_STATE_PASS;
                    } else {
                        ai->state = CPU_STATE_ATTACK;
                    }
                    ai->target_car = best_index;
                    other = car_get_progress(best_index);
                    {
                        f32 lat = other->rel_xpos;

                        rival_lat = fabs(lat) < 1e-5 ? 1e-5 : lat;
                    }
                    rival_side = fabs(best_side) < 1e-5 ? 1e-5 : best_side;
                }
            }
        }
        break;
    }

    /* settle on the state the race position asks for */
    switch (ai->state) {
    case CPU_STATE_AHEAD:
    case CPU_STATE_NORMAL:
    case CPU_STATE_BEHIND:
        want = cpu_wanted_state(prog);
        if ((ai->flags / CPU_CHOOSE_STATE) & 1) {
            ai->flags &= ~CPU_CHOOSE_STATE;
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
    case CPU_STATE_TURN_BACK:
    case CPU_STATE_HIT_WALL:
    case CPU_STATE_PASS:
    case CPU_STATE_ATTACK:
        break;
    }

    /* choose the lateral distance */
    if ((ai->flags / CPU_NEW_RACE) & 1) {
        ai->target = ai->lateral;
        done = 1;
        ai->flags &= ~CPU_NEW_RACE;
        ai->start_hold_timer = 180;
        ai->boost_wait_timer = 0xFF;
        ai->flags |= CPU_WAITS_FOR_START;
    }
    if (!done && ai->state == CPU_STATE_TURN_BACK) {
        done = 1;
    }
    if (!done && ai->state == CPU_STATE_ATTACK) {
        ai->target = scale * car_get_progress(ai->target_car)->rel_xpos;
        done = 1;
    }
    if (!done && rival_lat != 0.0) {
        inside = 0;
        if (fabs(rival_side) > 2.0) {
            f32 away = rival_side < 0.0 ? 1.0 : -1.0;

            aim = 5.0 * away + rival_lat;
            if (fabs(aim) < 0.5 * road_width - 5.0) {
                inside = 1;
            }
        }
        if (!inside) {
            f32 away = rival_lat < 0.0 ? -1.0 : 1.0;

            aim = away * (fabs(rival_lat) - 5.0);
        }
        done = 1;
        ai->target = aim * scale;
    }
    if (!done && ((ai->flags / CPU_WAITS_FOR_START) & 1)) {
        done = 1;
    }
    if (ai->cooldown != 0) {
        ai->cooldown--;
    }
    if (!done && ai->cooldown == 0) {
        if (car->energy < enemy_ctrl_params[ai->param].min_energy && !cpu_bit(ai->flags, 28) &&
            enemy_ctrl_cpu_level.ignore_recharge == 0 && !(ai->flags & (CPU_IN_ZONE | CPU_TO_RECHARGE))) {
            for (zone = enemy_ctrl_cpu_zones; zone->end > -1.0; zone++) {
                if (zone->type != CPU_ZONE_RECHARGE || zone->end < prog->lap_distance) {
                    continue;
                }
#ifdef __MWERKS__
                if (zone->group == ai->lane % (prog->branch_record_count - 1) + 1)
#else
                /* A course without branches divides by zero here. The console computes a - a / 0 * 0, so the rest is a. */
                if (zone->group == (prog->branch_record_count == 1 ? ai->lane : ai->lane % (prog->branch_record_count - 1)) + 1)
#endif
                {
                    ai->flags |= CPU_TO_RECHARGE;
                } else if (prog->branch_record_count <= 1) {
                    ai->next_lane = zone->group - 1;
                    ai->flags |= CPU_TO_RECHARGE;
                    break;
                }
            }
        }
        if (car->energy > 95.0 && ((ai->flags / CPU_TO_RECHARGE) & 1)) {
            ai->flags &= ~CPU_TO_RECHARGE;
        }

        best = ai->target;
        zone_index = 0;
        for (candidate = enemy_ctrl_cpu_zones; candidate->end > -1.0; zone_index++, candidate++) {
            if (ai->zone == zone_index) {
                continue;
            }
            if (prog->branch != 0 && candidate->group != prog->branch) {
                continue;
            }
            if (((*(u32 *)ai / CPU_SPIN_REQUEST) & 1) && candidate->type != CPU_ZONE_RECHARGE) {
                continue;
            }
            if (candidate->start - 150.0 > prog->lap_distance) {
                continue;
            }
            if (candidate->type == CPU_ZONE_RECHARGE && !cpu_bit(ai->flags, 28)) {
                if (enemy_ctrl_cpu_level.ignore_recharge != 0) {
                    continue;
                }
                if (candidate->end < prog->lap_distance) {
                    continue;
                }
                if (car->energy > 95.0) {
                    continue;
                }
                if ((prog->road.m_search & 0x400000) && fabs(ai->lateral) > 0.25) {
                    continue;
                }
                if (ai->lateral > candidate->left && ai->lateral < candidate->right) {
                    distance = ai->lateral;
                } else {
                    if (!(prog->road.m_search & 0x1400000)) {
                        lim = 0.5 - 10.0 * scale;
                        zone_left = CLAMP_LOW_FIRST(candidate->left, -lim, lim);
                        zone_right = CLAMP_LOW_FIRST(candidate->right, -lim, lim);
                    } else {
                        zone_left = candidate->left;
                        zone_right = candidate->right;
                    }
                    if (ai->lateral < zone_left) {
                        zone_right = zone_left + 0.5 * (zone_right - zone_left);
                    }
                    if (ai->lateral > zone_right) {
                        zone_left = zone_left + 0.5 * (zone_right - zone_left);
                    }
                    distance = zone_left + (zone_right - zone_left) * (cpu_rand() / 32767.0f);
                }
                if ((ai->flags / CPU_IN_ZONE) & 1) {
                    if (ai->zone_type == CPU_ZONE_DASH_PLATE || fabs(ai->lateral - distance) < fabs(ai->lateral - best)) {
                        best = distance;
                        ai->zone = zone_index;
                        ai->zone_type = candidate->type;
                    }
                    continue;
                }
            } else {
                if (candidate->type != CPU_ZONE_DASH_PLATE) {
                    continue;
                }
                if (ai->zone_type == CPU_ZONE_RECHARGE) {
                    continue;
                }
                if (enemy_ctrl_cpu_level.ignore_dash_plates != 0) {
                    continue;
                }
                if (candidate->start < prog->lap_distance) {
                    continue;
                }
                if (car->flags & BODY_AIRBORNE) {
                    continue;
                }
                slot = cpu_find_slot(zone_index);
                if (slot == -1) {
                    mask = 0;
                } else {
                    mask = enemy_ctrl_cpu_slots[slot].mask;
                }
                if (!cpu_bit(mask, car->index)) {
                    continue;
                }
                distance = road_width * (0.5 * (candidate->left + candidate->right));
                if (prog->road.m_search & 0x1400000) {
                    f32 alt;

                    if (distance < 0.0) {
                        alt = distance + road_width;
                    } else {
                        alt = distance - road_width;
                    }
                    distance -= prog->rel_xpos;
                    alt -= prog->rel_xpos;
                    distance = fabs(distance) < fabs(alt) ? distance : alt;
                    if (fabs(distance) > 0.4 * road_width) {
                        continue;
                    }
                } else {
                    distance -= prog->rel_xpos;
                }
                if (abs((s16)mathutil_atan2(distance, candidate->end - prog->lap_distance)) > 0x1000) {
                    continue;
                }
                distance = 0.5 * (candidate->right + candidate->left);
                if ((ai->flags / CPU_IN_ZONE) & 1) {
                    if (ai->zone_type == CPU_ZONE_RECHARGE) {
                        continue;
                    }
                    if (fabs(ai->lateral - distance) < fabs(ai->lateral - best)) {
                        best = distance;
                        ai->zone = zone_index;
                        ai->zone_type = candidate->type;
                    }
                    continue;
                }
            }
            best = distance;
            ai->zone = zone_index;
            ai->zone_type = candidate->type;
            ai->flags |= CPU_IN_ZONE;
            if (candidate->type == CPU_ZONE_RECHARGE) {
                ai->flags &= ~CPU_TO_RECHARGE;
            }
            if (ai->state == CPU_STATE_PASS || ai->state == CPU_STATE_ATTACK) {
                ai->timer = 0;
                ai->state = CPU_STATE_NORMAL;
                ai->target_car = 99;
            }
        }
        if (ai->state != CPU_STATE_PASS) {
            ai->target = best;
        }
    }
    if (!done && ai->state == CPU_STATE_PASS) {
        done = 1;
    }
    if (!done && ((ai->flags / CPU_IN_ZONE) & 1) && ai->zone_type == CPU_ZONE_RECHARGE) {
        done = 1;
        zone = &enemy_ctrl_cpu_zones[ai->zone];
        if ((prog->branch != 0 && zone->group != prog->branch) || car->energy > 99.0 || zone->end < prog->lap_distance ||
            ((prog->road.m_search & 0x400000) && fabs(ai->lateral) > 0.25)) {
            ai->flags &= ~CPU_IN_ZONE;
            ai->zone = 0xFF;
            ai->zone_type = CPU_ZONE_NONE;
            done = 0;
        }
    }

    /* steer along the course line */
    if (!done) {
        use_line = 1;
        if (((ai->flags / CPU_IN_ZONE) & 1) && ai->zone_type == CPU_ZONE_DASH_PLATE) {
            slot = cpu_find_slot(ai->zone);
            zone = &enemy_ctrl_cpu_zones[ai->zone];
            if (!(prog->road.m_search & 0x1400000) && fabs(ai->lateral) > fabs(ai->prev_lateral) && fabs(ai->lateral) > 0.4 &&
                !(car->flags & BODY_AIRBORNE)) {
                ai->flags &= ~CPU_IN_ZONE;
                ai->zone = 0xFF;
                ai->zone_type = CPU_ZONE_NONE;
                ai->cooldown = 5;
            } else if ((prog->branch != 0 && zone->group != prog->branch) || zone->start < prog->lap_distance) {
                ai->flags &= ~CPU_IN_ZONE;
                ai->zone = 0xFF;
                ai->zone_type = CPU_ZONE_NONE;
            } else {
                mathutil_mtxA_rigid_inv_tf_point(&car->pos, &here);
                mathutil_mtxA_rigid_inv_tf_point(&enemy_ctrl_cpu_slots[slot].pos, &ahead_point);
                use_line = 0;
            }
        }
        if (use_line) {
            s32 next;
            s32 prev;
            s32 far;
            s32 idx;
            s32 n;

            idx = prog->lap_distance * enemy_ctrl_line_scale;
            n = 0;
            while (enemy_ctrl_line_data[(ai->lane << 9) + idx] == -128) {
                n++;
                if (--idx < 0) {
                    idx += 512;
                }
            }
            t = enemy_ctrl_line_scale * (prog->lap_distance - enemy_ctrl_line_step * (idx + n));
            next = idx;
            do {
                if (++next >= 512) {
                    next -= 512;
                }
            } while (enemy_ctrl_line_data[(ai->lane << 9) + next] == -128);
            far = cpu_line_scan(ai, next, &t);
            prev = far;
            do {
                if (--prev < 0) {
                    prev += 512;
                }
            } while (enemy_ctrl_line_data[(ai->lane << 9) + prev] == -128);
            mathutil_mtxA_rigid_inv_tf_point(&enemy_ctrl_line_points[idx + (ai->lane << 9)], &here);
            mathutil_mtxA_rigid_inv_tf_point(&enemy_ctrl_line_points[next + (ai->lane << 9)], &next_point);
            mathutil_mtxA_rigid_inv_tf_point(&enemy_ctrl_line_points[prev + (ai->lane << 9)], &previous_point);
            mathutil_mtxA_rigid_inv_tf_point(&enemy_ctrl_line_points[far + (ai->lane << 9)], &ahead_point);
            here.x = here.x * (1.0 - t) + next_point.x * t;
            here.y = here.y * (1.0 - t) + next_point.y * t;
            here.z = here.z * (1.0 - t) + next_point.z * t;
            ahead_point.x = previous_point.x * (1.0 - t) + ahead_point.x * t;
            ahead_point.y = previous_point.y * (1.0 - t) + ahead_point.y * t;
            ahead_point.z = previous_point.z * (1.0 - t) + ahead_point.z * t;
        }
        dist = ahead_point.x;
        side = enemy_ctrl_sign(dist);
        dist = fabs(dist);
        angle = -mathutil_atan2(here.x - ahead_point.x, mathutil_distance_2d(here.y, here.z, ahead_point.y, ahead_point.z));
        dir = angle > 0 ? 1 : (angle < 0 ? -1 : 0);
        abs_angle = abs(angle);
        ai->target = ai->lateral + ahead_point.x * scale;
        ahead = -ahead_point.z;
    } else {
        f32 want_lat = ai->target * road_width;
        f32 off = want_lat - prog->rel_xpos;

        if (prog->road.m_search & 0x1400000) {
            f32 off_r = want_lat - (prog->rel_xpos + road_width);
            f32 off_l = want_lat - (prog->rel_xpos - road_width);

            if (fabs(off) > fabs(off_r)) {
                off = off_r;
            }
            if (fabs(off) > fabs(off_l)) {
                off = off_l;
            }
        }
        side = enemy_ctrl_sign(off);
        dist = fabs(off);
        ahead = 0.0f;
    }

    /* boost */
    if (ai->state == CPU_STATE_HIT_WALL || (ai->state == CPU_STATE_TURN_BACK && ai->recover_timer == 0) ||
        (ai->state == CPU_STATE_ATTACK && car_get_course_gap(car->index, ai->target_car) < 0.0) || ai->boost_wait_timer != 0 ||
        ((ai->flags / CPU_NO_BOOST) & 1)) {
        boost = 0.0f;
    } else {
        none = 1;
        first = 1;
        distance = 10000000.0f;
        for (zone = enemy_ctrl_cpu_zones; zone->end > -1.0; zone++) {
            if (zone->type != CPU_ZONE_RECHARGE) {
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
                distance = 0.0f;
                none = 0;
                break;
            }
            if (zone->start - prog->lap_distance < distance) {
                distance = zone->start - prog->lap_distance;
                none = 0;
            }
        }
        if (none) {
            if (prog->lap == game_race_state.lap_count - 1 && enemy_ctrl_cpu_level.class_id > CLASS_STANDARD &&
                enemy_ctrl_cpu_level.class_id < 5) {
                distance = *stcoli_data->length - prog->lap_distance;
            } else if (!first) {
                distance = *stcoli_data->length + first_start - prog->lap_distance;
            } else {
                distance = 10000.0f;
            }
        }
        if (enemy_ctrl_cpu_level.class_id == CLASS_NOVICE) {
            distance = distance > 3000.0 ? distance : 3000.0;
        } else if (enemy_ctrl_cpu_level.class_id == CLASS_STANDARD) {
            distance = distance > 1000.0 ? distance : 1000.0;
        } else if (enemy_ctrl_cpu_level.class_id == CLASS_EXPERT) {
            distance = distance > 500.0 ? distance : 500.0;
        }
        boost = enemy_ctrl_params[ai->param].boost / 100.0;
        if (distance > 0.0) {
            boost = boost * ((car->energy / 20.0f) / (distance / (50.0 / 9.0)));
        }
        switch (ai->state) {
        case CPU_STATE_AHEAD:
            boost *= 0.8;
        case CPU_STATE_NORMAL:
            boost *= 0.8;
        case CPU_STATE_BEHIND:
        case CPU_STATE_PASS:
        case CPU_STATE_ATTACK:
            if (car->speed < 200.0) {
                boost *= 2.0;
            } else if (car->speed < 400.0) {
                boost *= 1.5;
            } else if (car->speed < 800.0) {
                boost *= 1.25;
            }
            boost *= enemy_ctrl_cpu_level.boost_rate;
            if ((ai->flags / CPU_STRONG_BOOST) & 1) {
                boost *= 1.5;
            }
            break;
        }
    }

    /* throttle */
    if (ai->state == CPU_STATE_TURN_BACK && ai->recover_timer == 0) {
        ai->brake = 1.0f;
    } else {
        ai->brake = 0.0f;
    }
    switch (ai->state) {
    case CPU_STATE_AHEAD:
        distance = prog->race_distance - enemy_ctrl_best_player_distance - 50.0;
        distance = CLAMP_LOW_FIRST(distance, 0.0, 300.0);
        if (enemy_ctrl_best_player_rank == prog->rank) {
            ai->accel = 1.0f;
        } else {
            ai->accel = enemy_ctrl_cpu_level.base_accel +
                distance / 300.0 * (enemy_ctrl_cpu_level.min_accel - enemy_ctrl_cpu_level.base_accel);
        }
        break;
    default:
    case CPU_STATE_NORMAL:
        ai->accel = enemy_ctrl_cpu_level.base_accel;
        break;
    case CPU_STATE_BEHIND:
        distance = enemy_ctrl_worst_player_distance - prog->race_distance - 50.0;
        distance = CLAMP_LOW_FIRST(distance, 0.0, 300.0);
        ai->accel = enemy_ctrl_cpu_level.base_accel + distance / 300.0 * (enemy_ctrl_cpu_level.max_accel - enemy_ctrl_cpu_level.base_accel);
        break;
    case CPU_STATE_HIT_WALL:
        ai->accel = 0.5f;
        break;
    case CPU_STATE_TURN_BACK:
        if (abs_angle < 0x4000) {
            ai->accel = enemy_ctrl_cpu_level.max_accel;
        } else {
            ai->accel = 0.0f;
        }
        break;
    case CPU_STATE_PASS:
        if (ai->accel < enemy_ctrl_cpu_level.min_accel) {
            ai->accel = enemy_ctrl_cpu_level.min_accel;
        }
        break;
    case CPU_STATE_ATTACK:
        if (car_get_course_gap(car->index, ai->target_car) > 0.0f) {
            ai->accel = enemy_ctrl_cpu_level.max_accel;
        } else {
            ai->accel = 0.0f;
        }
        break;
    }
    switch (ai->state) {
    case CPU_STATE_AHEAD:
    case CPU_STATE_NORMAL:
    case CPU_STATE_BEHIND:
        if ((ai->flags / CPU_FASTER) & 1) {
            ai->accel *= 1.1;
        } else if ((ai->flags / CPU_SLOWER) & 1) {
            ai->accel *= 0.9;
        }
        break;
    }
    if (!((ai->flags / CPU_SLIPPERY) & 1) || (car->flags & (BODY_HIT_WALL | BODY_PUSHED | BODY_HIT_CAR))) {
        if (((s32)car_has_drifting_corner(car->index)) != 0) {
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
    if ((ai->flags / CPU_VERY_SLIPPERY) & 1) {
        ai->flags |= CPU_COMBO_REQUEST;
    }
    if (boost < FLT_EPSILON) {
        ai->flags &= ~CPU_BOOST_AGAIN;
    } else if (car->energy > enemy_ctrl_params[ai->param].min_energy) {
        if (car->boost_timer == 0 && ((ai->flags / CPU_BOOST_AGAIN) & 1)) {
            ai->flags |= CPU_BOOST_REQUEST;
            ai->flags &= ~CPU_BOOST_AGAIN;
        } else if (cpu_rand() / 32767.0f < boost) {
            if (car->boost_timer != 0) {
                ai->flags |= CPU_BOOST_AGAIN;
            } else {
                ai->flags |= CPU_BOOST_REQUEST;
            }
        }
    }

    /* steering */
    base = 0.0f;
    zone_left = 8.0f;
    zone_right = 20.0f;
    if ((*(u32 *)ai / CPU_TIGHT_SLIDE) & 1) {
        zone_left = zone_left * (0.8 * car->slide_yaw_scale / 20.0);
    }
    if ((ai->flags / CPU_FAR_OFF_LINE) & 1) {
        if (dist < zone_left) {
            ai->flags &= ~CPU_FAR_OFF_LINE;
        }
    } else if (dist > 20.0f) {
        ai->flags |= CPU_FAR_OFF_LINE;
    }
    if ((ai->flags / CPU_SHARP_TURN) & 1) {
        if (abs_angle < 0x600) {
            ai->flags &= ~CPU_SHARP_TURN;
        }
    } else if (abs_angle > 0x2000) {
        ai->flags |= CPU_SHARP_TURN;
    }
    if (!((ai->flags / CPU_IN_ZONE) & 1)) {
        base = ai->line_slack;
        if (!(prog->road.m_search & 0x1400000)) {
            f64 used = road_width * fabs(ai->lateral);
            f64 limit = 0.5 * road_width - 10.0;

            if (base + used > limit) {
                room = limit - used;
                base = MAX(room, 0.0f);
            }
        }
        zone_left += base;
        zone_right += base;
    }
    switch (ai->state) {
    case CPU_STATE_HIT_WALL:
        if (abs_angle < 0x2000) {
            ai->steer = 0.025 * enemy_ctrl_cpu_level.max_steer + fabs(ai->steer);
        } else {
            ai->steer = fabs(ai->steer) - 0.1 * enemy_ctrl_cpu_level.max_steer;
        }
        dir = side;
        break;
    case CPU_STATE_TURN_BACK:
    default:
        if (ai->state == CPU_STATE_TURN_BACK && ai->recover_timer == 0) {
            if (car->speed < 400.0) {
                ai->steer = enemy_ctrl_cpu_level.max_steer;
                dir = -side;
            } else {
                ai->steer = 0.0f;
            }
        } else if ((ai->flags / CPU_FAR_OFF_LINE) & 1) {
            if (dist > zone_right) {
                ai->steer = enemy_ctrl_cpu_level.max_steer;
                dir = side;
            } else if (dist > zone_left) {
                ai->steer = enemy_ctrl_cpu_level.max_steer * ((dist - zone_left) / (zone_right - zone_left));
                dir = side;
            } else {
                ai->steer = 0.0f;
            }
        } else if (abs_angle > 0x1000) {
            ai->steer = enemy_ctrl_cpu_level.max_steer;
        } else {
            ai->steer = abs_angle / 4096.0f * enemy_ctrl_cpu_level.max_steer;
        }
        break;
    }
    switch (ai->state) {
    case CPU_STATE_HIT_WALL:
        ai->slide = enemy_ctrl_cpu_level.max_slide;
        break;
    case CPU_STATE_TURN_BACK:
    default:
        if (ai->state == CPU_STATE_TURN_BACK && ai->recover_timer == 0) {
            if (car->speed < 400.0) {
                ai->slide = -enemy_ctrl_cpu_level.max_slide;
            } else {
                ai->slide = 0.0f;
            }
            break;
        }
        if ((ai->flags / CPU_SHARP_TURN) & 1) {
            if (abs_angle > 0x1000) {
                ai->slide = enemy_ctrl_cpu_level.max_slide;
            } else {
                ai->slide = abs_angle / 4096.0f * enemy_ctrl_cpu_level.max_slide;
            }
            side = dir;
        } else if (dist < base) {
            ai->slide = 0.0f;
        } else if (dist < zone_left) {
            ai->slide = enemy_ctrl_cpu_level.max_slide * ((dist - base) / (zone_left - base));
        } else {
            ai->slide = enemy_ctrl_cpu_level.max_slide;
        }
        if (!((ai->flags / CPU_SHARP_TURN) & 1) && ahead > 50.0) {
            f32 fade = 1.3 + -0.006 * ahead;

            ai->slide *= CLAMP_LOW_FIRST(fade, 0.1, 1.0);
        }
        break;
    }
    if (car->flags & BODY_AIRBORNE) {
        if (ai->last_pos != prog->lap_distance && fabs(ai->lateral) < 0.45) {
            ai->pitch = 1.0f;
        } else {
            f32 tilt;

            mathutil_mtxA_rigid_inv_tf_vec(&car->ground_normal, &local_normal);
            tilt = (s16)mathutil_atan2(-local_normal.z, local_normal.y) / 2048.0f;
            ai->pitch = CLAMP_LOW_FIRST(tilt, -1.0, 1.0);
            ai->accel = enemy_ctrl_cpu_level.max_accel;
        }
    } else {
        ai->pitch = 0.0f;
    }
    if (ai->state == CPU_STATE_ATTACK) {
        ai->flags |= CPU_SPIN_REQUEST;
    }
    ai->steer = CLAMP_LOW_FIRST(ai->steer, -enemy_ctrl_cpu_level.max_steer, enemy_ctrl_cpu_level.max_steer);
    ai->pitch = CLAMP_LOW_FIRST(ai->pitch, -1.0, 1.0);
    ai->slide = CLAMP_LOW_FIRST(ai->slide, -enemy_ctrl_cpu_level.max_slide, enemy_ctrl_cpu_level.max_slide);
    ai->accel = CLAMP_LOW_FIRST(ai->accel, 0.0, enemy_ctrl_cpu_level.max_accel);
    ai->brake = CLAMP_LOW_FIRST(ai->brake, 0.0, 1.0);
    ai->steer *= dir;
    ai->slide *= side;
    ai->last_pos = prog->lap_distance;
}

void enemy_ctrl_apply_ai_output(CarBody *self) {
    CpuDriver *driver = self->cpu_driver;

    self->steer = driver->steer;
    self->pitch = driver->pitch;
    self->accel = driver->accel;
    self->brake = driver->brake;
    self->slide = driver->slide;

    if (driver->flags >> 31) {
        self->flags |= BODY_BOOST_PRESSED;
        driver->flags &= ~CPU_BOOST_REQUEST;
    }
    if ((driver->flags / CPU_COMBO_REQUEST) & 1) {
        self->flags |= BODY_COMBO_PRESSED;
        driver->flags &= ~CPU_COMBO_REQUEST;
    }
    if ((driver->flags / CPU_SPIN_REQUEST) & 1) {
        self->flags |= BODY_SPIN_ATTACK;
        driver->flags &= ~CPU_SPIN_REQUEST;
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
