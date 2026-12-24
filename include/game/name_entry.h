#ifndef GAME_NAME_ENTRY_H
#define GAME_NAME_ENTRY_H

/* Types of the name entry screen, built into the sel, option and title modules. Hand-owned. */
#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/task_manager.h"

/* one screen's work area */
typedef struct {
    u32 flags;
    TaskManager *main_manager;
    TaskManager *disp_manager;
    u8 port;
    u8 page; /* alphabet index */
    u8 letter_index; /* index of the next letter */
    u8 row; /* letter case */
    s8 dial_speed;
    u8 dial_angle; /* strip rotation */
    u16 cursor_x; /* selection x */
    u8 up_arrow_timer; /* up arrow timer */
    u8 down_arrow_timer; /* down arrow timer */
    u8 left_arrow_timer; /* left pulse */
    u8 right_arrow_timer; /* right pulse */
    u32 main_task;
    u32 disp_task;
    u32 erase_bits;
    u8 pad_24[0x4];
    u8 name[0xE];
    u8 last_char; /* first byte of the eighth letter */
    u8 last_char_trail;
    u8 pad_38[0x2];
    u8 dial_pulse_timer; /* letter pulse ticks */
    u8 page_count;
    void *pages; /* NameEntryPage table */
} NameEntryWork;

/* One page of the character table: the cursor, the character count, up to three character rows and the page name. */
typedef struct {
    u16 cursor;
    u16 count;
    const char *rows[3];
    const char *label;
} NameEntryPage;

/* one letter fixed into the name */
struct NameEntryLetter {
u8 state;
u8 timer;
char letter[2];
u16 x;
u16 y;
u16 target_x;
u16 target_y;
u8 index;
GXColor color;
};

/* One line of letters on the screen, one per character page. */
typedef struct NameEntryLine {
    u8 page;
    s8 offset_x;
    u8 cursor;
    u8 pad_3;
    u16 y;
    f32 glyph_size;
} NameEntryLine;


#endif
