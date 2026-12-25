#ifndef GAME_MEMCARD_MENU_H
#define GAME_MEMCARD_MENU_H

#include "types.h"
#include "layout_check.h"
#include "game/memcard_request.h"

/* MemcardFileMenu.action; options has the ones on offer */
#define MEMCARD_ACTION_SAVE 0x1
#define MEMCARD_ACTION_LOAD 0x2
#define MEMCARD_ACTION_COPY 0x4
#define MEMCARD_ACTION_DELETE 0x8

/* MemcardFileMenu.state */
#define FILE_MENU_LISTING 1  /* the card is being read */
#define FILE_MENU_SPACE_WARNING 2
#define FILE_MENU_READ_REPLAYS 3  /* unpacks the replay headers */
#define FILE_MENU_CHOOSE_FILE 4
#define FILE_MENU_CHOOSE_TARGET 5  /* of a copy */
#define FILE_MENU_CHOOSE_ACTION 6
#define FILE_MENU_CONFIRM_DELETE 7

/* The file list screen for the two memory cards (memcard.c). The caller fills flags, options, buffer, size and
 * file_type, then runs memcard_update_file_menu until it returns a choice. */
typedef struct MemcardFileMenu {
    u32 flags;               /* MEMCARD_LIST_x */
    s8 options;
    s8 listed_cards;         /* a bit per card */
    u8 pad_6[2];
    void *buffer;            /* 0x08: the file to save or load */
    u32 size;
    s32 file_type;           /* 0x10 */
    s8 action;               /* 0x14 */
    u8 pad_15;
    s16 card;                /* 0x16 */
    s16 cursor;
    s16 mark_card;
    s16 mark_index;
    u8 card_present[2];      /* 0x1E */
    u8 prev_card_present[2];
    s8 state;                /* 0x22 */
    u8 pad_23[9];
    s16 top[2];              /* 0x2C */
    s16 count[2];
    s32 option_cursor;       /* 0x34 */
    u8 pad_38[4];
    u8 sort;                 /* 0x3C */
    u8 sort_request;
    u8 hidden;
    u8 pad_3F;
    s32 result[2];           /* 0x40 */
} MemcardFileMenu;

CHECK_SIZE(MemcardFileMenu, 0x48);

void memcard_init_file_menu(MemcardFileMenu *menu);
s32 memcard_update_file_menu(MemcardFileMenu *menu);
void memcard_draw_file_menu(MemcardFileMenu *menu);
void memcard_free_file_menu(MemcardFileMenu *menu);
void memcard_start_file_action(MemcardFileMenu *menu);
void memcard_finish_file_action(MemcardFileMenu *menu);

#endif
