#ifndef GAME_NAME_ENTRY_H
#define GAME_NAME_ENTRY_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/task_types.h"

/* One page of the character table: the cursor, the character count, up to three character rows and the page name. */
typedef struct NameEntryPage {
    u16 cursor;
    u16 count;
    const char *rows[3];
    const char *label;
} NameEntryPage;

/* The work area of a name-entry screen (option, title and sel each hold one). */
/* NameEntryWork.flags */
#define NAME_ENTRY_CONFIRMED 0x10000000  /* name_entry_confirm was called */
#define NAME_ENTRY_END_CHOSEN 0x20000000  /* A or Start on the last key */
#define NAME_ENTRY_REFUSED 0x40000000  /* the name was censored: its letters are erased */
#define NAME_ENTRY_DONE 0x80000000

/* NameEntryLetter.state */
enum {
    LETTER_FLIES = 1, /* from the strip to its place */
    LETTER_LANDS = 2,
    LETTER_RESTS = 3,
    LETTER_ERASED = 4,
};

#define NAME_ENTRY_MAX_LETTERS 8

typedef struct NameEntryWork {
    u32 flags;
    TaskManager *main_manager;
    TaskManager *disp_manager;
    u8 port;
    u8 page;
    u8 letter_index;
    u8 row;
    s8 dial_speed;
    u8 dial_angle;
    u16 cursor_x;
    u8 up_arrow_timer;
    u8 down_arrow_timer;
    u8 left_arrow_timer;
    u8 right_arrow_timer;
    u32 main_task;
    u32 disp_task;
    u32 erase_bits;
    u8 pad_24[0x4];
    u8 name[NAME_ENTRY_MAX_LETTERS * 2]; /* two bytes for each letter */
    u8 pad_38[0x2];
    u8 dial_pulse_timer;
    u8 page_count;
    NameEntryPage *pages;
} NameEntryWork;

/* One letter fixed into the name */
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
