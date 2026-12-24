#ifndef GAME_GAME_PROGRESS_H
#define GAME_GAME_PROGRESS_H

#include "types.h"

/* The progress a save file holds (game_progress, main_rel .bss, defined in spline_d.c; 0x5360 bytes). The file keeps
 * it scrambled in SaveData.scrambled (game/save_data.h). The shop and ownership members are named after the labels of
 * spline_d.c's stripped debug print. */

/* A ranked time. Times are packed as minutes << 20 | seconds << 12 | milliseconds. */
typedef struct TimeRecord {
    u32 time;       /* 0x00 */
    u32 lap;        /* 0x04 */
    char name[16];  /* 0x08: Shift-JIS */
    u16 speed;      /* 0x18 */
    u8 car;
    u8 stock_car;
    u8 balance;
    u8 body;
    u8 cockpit;
    u8 booster;
} TimeRecord;       /* 0x20 */

/* What ranking_get_course_records's callers reserve for each of its results. It only fills the record. The size and the 8-byte
 * alignment come from the callers' stack frames (enemy_ctrl_b.c, hud_draw_course_view_record), so the type has a 64-bit member; which
 * of the last 0x18 bytes it takes is not known. */
typedef struct RankedTime {
    TimeRecord record;
    u8 pad_20[0x10];
    s64 unread_wide;
} RankedTime;       /* 0x38 */

typedef struct CourseRecords {
    TimeRecord ranking[10];  /* 0x000 */
    TimeRecord best_lap;     /* 0x140 */
    u16 max_speed;           /* 0x160 */
    u8 max_speed_car;
    u8 unread_cup_course_flag;
    u8 max_speed_stock_car;
    u8 max_speed_balance;
    u8 max_speed_body;
    u8 max_speed_cockpit;
    u8 max_speed_booster;
    u8 pad_169[0x17];
} CourseRecords;             /* 0x180 */

typedef struct StoryTime {
    u8 min;
    u8 sec;
    u16 ms;
} StoryTime;

/* One story mode difficulty. In the four masks, bit 15 - n stands for entry n. chapters_in_shop and chapters_new are only used in the
 * first element. */
typedef struct StoryRecord {
    u16 chapters_owned;
    u16 chapters_cleared;
    u16 chapters_in_shop;
    u16 chapters_new;
    StoryTime times[10];
} StoryRecord;     /* 0x30 */

typedef struct ProgressExtra {
    u8 unread_byte;
    u8 master_class_flags;        /* bit 0 and bit 1 are set together the first time, then bit 1 is cleared */
    u8 diamond_cup_flags;        /* the same */
    u8 cups_won[5];
    u8 view_preset;
    u8 pad_9;
    u16 questions_asked[41];   /* 0x0A: one mask per machine */
    u8 ending_movies_unlocked[41];   /* 0x5C: one flag per machine */
    u8 subtitle_flags;       /* bit 0: PAL starts with it set */
    u8 language;     /* 0x86 */
    u8 pad_87[0x77D];
} ProgressExtra;     /* 0x804 */

/* Machine masks use bit n for machine n; the part masks span two words, parts 0 to 63 and 64 to 74. */
typedef struct GameProgress {
    u64 cars_owned;            /* 0x0000 */
    u64 parts_owned_0;         /* 0x0008 */
    u64 parts_owned_64;        /* 0x0010 */
    u64 cars_in_shop;          /* 0x0018 */
    u64 parts_in_shop_0;       /* 0x0020 */
    u64 parts_in_shop_64;      /* 0x0028 */
    u8 pad_30[0x18];
    u64 cars_new;              /* 0x0048: put in the shop and not yet bought */
    u64 parts_new_0;           /* 0x0050 */
    u64 parts_new_64;          /* 0x0058 */
    u32 scramble_key;          /* 0x0060: stored as is by game_progress_scramble */
    StoryRecord story[3];    /* 0x0064 */
    u32 cleared_word;
    CourseRecords courses[8][6]; /* 0x00F8 */
    u32 tickets;               /* 0x48F8: at most 99999 */
    u32 unused_after_tickets;
    u32 courses_owned;         /* 0x4900 */
    u32 courses_in_shop;       /* 0x4904 */
    u32 unused_after_courses_in_shop;
    u32 unused_before_music_in_shop;
    u32 music_in_shop;         /* 0x4910: two bits per item */
    u32 music_owned;           /* 0x4914 */
    u8 pad_4918[0x20];
    u8 ghost_flags[0x1E];      /* 0x4938 */
    u8 gp_races_finished[0x206];        /* 0x4956: bit (machine * 100 + b * 20 + c * 4 + d) */
    ProgressExtra extra;       /* 0x4B5C */
} GameProgress;                /* 0x5360 */

extern GameProgress game_progress;
extern ProgressExtra *game_progress_extra;  /* &game_progress.extra */
extern CourseRecords *game_course_records;  /* the current course's records */

#endif
