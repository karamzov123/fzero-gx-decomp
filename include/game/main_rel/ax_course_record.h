#ifndef GAME_MAIN_REL_AX_COURSE_RECORD_H
#define GAME_MAIN_REL_AX_COURSE_RECORD_H

#include "types.h"
#include "layout_check.h"

/* The record of an F-Zero AX course: the best time with its machine, the top speed and the best lap. The GameCube game only has
 * ax_get_dummy_course_record, which fills in fixed numbers. */
typedef struct AxCourseRecord {
    /* 0x00 */ u8 minutes;
    /* 0x01 */ u8 seconds;
    /* 0x02 */ u16 milliseconds;
    /* 0x04 */ u8 car;
    /* 0x05 */ u8 parts[3];       /* of a custom machine: body, cockpit, booster */
    /* 0x08 */ u8 balance;        /* 0-100, the bar position */
    /* 0x09 */ u8 stock_car;      /* cell of the 6x7 sheet at 0xA000 */
    /* 0x0A */ u16 max_speed;
    /* 0x0C */ u8 unused_bytes[3];
    /* 0x0F */ u8 max_speed_car;
    /* 0x10 */ u8 best_lap_car;
    /* 0x11 */ u8 best_lap_minutes;
    /* 0x12 */ u8 best_lap_seconds;
    /* 0x13 */ u8 pad_13;
    /* 0x14 */ u16 best_lap_milliseconds;
    /* 0x16 */ u8 pad_16[2];
    /* 0x18 */ u16 run_count;     /* 0: the course has no record */
} AxCourseRecord;

CHECK_SIZE(AxCourseRecord, 0x1A);

void ax_get_dummy_course_record(u8 course, AxCourseRecord *record);

#endif
