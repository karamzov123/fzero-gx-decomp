#ifndef GAME_RACE_SELECT_H
#define GAME_RACE_SELECT_H

/* The race setup the selection screens build and the race, menus, ghosts and memory card read
   (race_select, main_rel .bss, defined in sel_static.c; 0x14C bytes). Hand-owned. */
#include "game/player_wait.h"
#include "types.h"

/* one player's choice; the card stores the four of them as one 0x80-byte block */
typedef struct RaceSelectPlayer {
    /* +0x00 */ s16 copied_halfword;
    /* +0x02 */ s16 car; /* -1 while nothing is chosen */
    /* +0x04 */ u8 pad_4[0x4];
    /* +0x08 */ u8 color_bit;
    /* +0x09 */ u8 pad_9[0x17];
} RaceSelectPlayer;

/* a place in the machine grid */
/* RaceSelect.decision_step: what a player decided last; decision_ok is 0 when it was taken back. The screens also
 * write 0 to 4, which nothing reads. */
#define DECISION_CUP 5
#define DECISION_COURSE 6
#define DECISION_MACHINE 7
#define DECISION_MACHINE_BACK 8
#define DECISION_SETTINGS 9

typedef struct RaceSelectCell {
    s16 row;
    s16 col;
} RaceSelectCell;

typedef struct RaceSelectSlot {
    s16 value;
    u8 pad_2[0x2];
} RaceSelectSlot;

/* one entry (0x94 bytes) of the table RaceSelect.screen_states points to */
typedef struct RaceSelectScreen {
    /* +0x00 */ RaceSelectSlot cursors[5];
    /* +0x14 */ s16 step; /* the active one of cursors */
    /* +0x16 */ u8 confirmed;
    /* +0x17 */ u8 alt_next_screen;
    /* +0x18 */ u8 pad_18;
    /* +0x19 */ u8 opponent_waiting;
    /* +0x1A */ u8 se_played;
    /* +0x1B */ u8 pad_1B[0x5];
    /* +0x20 */ u16 sound_delay;
    /* +0x22 */ u8 show_password;
    /* +0x23 */ u8 pad_23;
    /* +0x24 */ PlayerWait player_states[4];
} RaceSelectScreen;

typedef struct RaceSelect {
    /* +0x000 */ s16 mode;
    /* +0x002 */ s16 prev_mode;
    /* +0x004 */ s16 player_num;
    /* +0x006 */ s16 car_num;
    /* +0x008 */ s16 class_id;
    /* +0x00A */ s16 chosen_class_id;
    /* +0x00C */ RaceSelectPlayer players[4];
    /* +0x08C */ s16 cup;
    /* +0x08E */ s16 index_in_cup;
    /* +0x090 */ s16 course;
    /* +0x092 */ s16 setting_cursor;
    /* +0x094 */ u32 flags;
    /* +0x098 */ u32 player_bits; /* bit 31 - player */
    /* +0x09C */ s16 ghost_choice;
    /* +0x09E */ u8 port; /* controller in charge */
    /* +0x09F */ u8 balance[4]; /* per player, 0..100 */
    /* +0x0A3 */ u8 pad_A3;
    /* +0x0A4 */ RaceSelectScreen *screen_states; /* indexed by screen id - 14 */
    /* +0x0A8 */ u8 pad_A8[0x8];
    /* +0x0B0 */ RaceSelectCell cursor[4];
    /* +0x0C0 */ RaceSelectCell repeat[4];
    /* +0x0D0 */ RaceSelectCell anchor[4];
    /* +0x0E0 */ u32 cursor_move_time[4]; /* frame counts taken from game_frame_count */
    /* +0x0F0 */ u32 decision_time[4];
    /* +0x100 */ s32 decision_step[4];
    /* +0x110 */ s32 decision_ok[4];
    /* +0x120 */ u32 screen_change_time;
    /* +0x124 */ u32 time_left;
    /* +0x128 */ u8 time_stopped;
    /* +0x129 */ u8 show_button_guide;
    /* +0x12A */ u8 unread_set_one;
    /* +0x12B */ u8 unread_set_zero;
    /* +0x12C */ s16 cpu_num;
    /* +0x12E */ s16 layout_3p;
    /* +0x130 */ s16 cpu_on;
    /* +0x132 */ s16 handicap_on;
    /* +0x134 */ s16 split_type;
    /* +0x136 */ s16 practice_restore_on;
    /* +0x138 */ s16 vs_restore_on;
    /* +0x13A */ s16 practice_lap_num;
    /* +0x13C */ s16 vs_lap_num;
    /* +0x13E */ u8 pad_13E[0x2];
    /* +0x140 */ u32 slide_flags;
    /* +0x144 */ s16 slide_step;
    /* +0x146 */ s16 slide_value;
    /* +0x148 */ s16 slide_end;
    /* +0x14A */ u8 pad_14A[0x2];
} RaceSelect;

#ifdef __MWERKS__
typedef char RaceSelectCourseSizeCheck[sizeof(RaceSelectScreen) == 0x94 ? 1 : -1];
typedef char RaceSelectSizeCheck[sizeof(RaceSelect) == 0x14C ? 1 : -1];
#endif

/* RaceSelect.flags */
#define SELECT_ONLY_UNLOCKED 0x2      /* the cursor skips closed courses, and only unlocked machines are rivals */
#define SELECT_RECORDS 0x4              /* the records screen follows the course */
#define SELECT_INPUT_IN_SLIDE 0x8       /* nothing sets it */
#define SELECT_START_AT_MACHINE 0x10    /* where the scene begins */
#define SELECT_START_AT_COURSE 0x20
#define SELECT_TO_PROFILE 0x40          /* where SELECT_LEAVE goes, if not to the race */
#define SELECT_TO_REPLAY 0x80
#define SELECT_PILOT_IMAGES 0x100       /* the pilots are pictures, not models */
#define SELECT_DEBUG 0x200              /* every cup is open, debug texts */
#define SELECT_LOAD_CARDS 0x400         /* asks for custom machines on the memory cards */
#define SELECT_NO_TIME_WARNING 0x800
#define SELECT_AX_PILOT_MODELS 0x1000
#define SELECT_AX_CHALLENGER 0x2000     /* begins by waiting for a challenger */
#define SELECT_AX_CAN_GO_BACK 0x4000
#define SELECT_NEAREST_CELL 0x18000     /* either bit: the cursor jumps to the nearest machine */
#define SELECT_ONLY_AVAILABLE 0x20000   /* the cursor skips machines that are taken; nothing sets it */
#define SELECT_TWO_VIEWS 0x40000
#define SELECT_TO_CUSTOMIZE 0x80000
#define SELECT_TO_OPTION 0x100000
#define SELECT_TO_STORY 0x200000
#define SELECT_GRAND_PRIX 0x400000      /* no config screen after the machine */
#define SELECT_UNIQUE_COLORS 0x800000
#define SELECT_BACK_TO_STORY 0x1000000
#define SELECT_FOR_STORY 0x2000000      /* the machine settings between two chapters */
#define SELECT_TO_TITLE 0x4000000
#define SELECT_LEAVE 0x8000000
#define SELECT_UNIQUE_CARS 0x10000000
#define SELECT_ONE_VIEW 0x20000000
#define SELECT_AX 0x40000000            /* the F-Zero AX screens */
#define SELECT_NO_MODELS 0x80000000

/* RaceSelect.slide_flags, for sel_start_slide(): the windows that move when a choice opens the next list. */
#define SLIDE_FORWARD 0x1
#define SLIDE_BACK 0x2
#define SLIDE_GRAND_PRIX 0x4
#define SLIDE_VS_BATTLE 0x8
#define SLIDE_TIME_ATTACK 0x10
#define SLIDE_CONFIG 0x20
#define SLIDE_TAKES_INPUT 0x40000000
#define SLIDE_ACTIVE 0x80000000

extern RaceSelect race_select;

#endif
