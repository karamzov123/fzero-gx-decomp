#ifndef GAME_MAIN_REL_GHOST_TYPES_H
#define GAME_MAIN_REL_GHOST_TYPES_H

#include "types.h"

typedef struct {
	u32 before_time[9];
	u8 min;
	u8 sec;
	u16 ms;
} Entry_28;

typedef struct {
    u8 car;          /* 0x00 */
    u8 pad_1[0x3];
    u8 has_parts;            /* 0x04 */
    u8 body_part;            /* 0x05 */
    u8 cockpit_part;            /* 0x06 */
    u8 booster_part;            /* 0x07 */
    u32 copied_words_before_frame_num[4];        /* 0x08 */
    u16 frame_num;        /* 0x18 */
    u16 pad_1A;
    u32 copied_words_with_time[3];       /* 0x1C */
} GhostRecord;

typedef struct {
    u32 time[3];
} GhostTimeWords;

typedef struct {
    u8 car;
    u8 course;
    u8 shifted_balance;
    u8 is_used;
    u8 has_parts;
    u8 body;
    u8 cockpit;
    u8 booster;
    u8 name;
    u8 name_second_char;
    u8 name_terminator;
    u8 pad_B[0xD];
    s16 frame_num;
    u8 pad_1A[0x2];
    GhostTimeWords total_time;
} GhostSlotInit;

typedef struct {
    u8 car;
    u8 course;
    u8 unread_byte;
    u8 present;
    u8 rest[36];
} GhostRow;

/* One 0x28-byte saved-ghost slot of ghost_list (127 of them). The functions of this TU read and write
   different fields of the same record: the best-time sort (time), the ghost save (rec), the new-ghost
   initialiser (init) and the course scans (row). */
typedef union GhostSlot {
    Entry_28 time;
    GhostRecord rec;
    GhostSlotInit init;
    GhostRow row;
} GhostSlot;

#endif
