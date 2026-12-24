#include "types.h"
#include "version.h"

typedef struct {
    u32 flags;
    u8 options;
    u8 pad_5[0x1D];
    s8 state;
    u8 pad_23[0x25];
} OptionCardFilesMenu;

extern void memcard_init_file_lists(void);
extern void memcard_init_file_menu(OptionCardFilesMenu *);
extern void memcard_free_file_lists(void);
extern void sels_disp_message_bar(void* message);
extern void sels_disp_button_guide(u32 buttons);
extern u8 memcard_get_busy_slots(void);
extern s32 memcard_update_file_menu(OptionCardFilesMenu *);
extern void memcard_draw_file_menu(OptionCardFilesMenu *);
extern void memcard_start_file_action(OptionCardFilesMenu *);
extern void memcard_finish_file_action(OptionCardFilesMenu *);
#include "game/game_main.h"

void option_card_files_menu_update(void);
void option_card_files_start_update(void);
void option_card_files_wait_update(void);
void option_card_files_menu_draw(void);
void option_card_files_start_draw(void);
void option_card_files_wait_draw(void);

/* per state: the update handlers (option_card_files_update) and the draw handlers (OptionGhostDisp) */
void (*option_card_files_update_funcs[3])(void) = {option_card_files_menu_update, option_card_files_start_update, option_card_files_wait_update};
void (*option_card_files_draw_funcs[3])(void) = {option_card_files_menu_draw, option_card_files_start_draw, option_card_files_wait_draw};
s32 option_card_files_current_state = -1;  /* current state */
s32 option_card_files_next_state = -1;  /* next state */
char *option_card_files_state_captions[6] = {
#if VERSION == VERSION_JPN
    "Please choice. ", "", "", "", "",
#else
    "Use \x83\xad or \x83\xb5 to choose. ", "", "", "", "",
#endif
    "\x83\xad\x82\xa9\x83\xb5\x82\xc5\x8d\x80\x96\xda\x82\xf0\x91I\x82\xf1\x82\xc5\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B",
};

u32 option_card_files_state_frames_left = 0;  /* frames left in the current state */
u32 option_card_files_next_state_frames = 0;  /* frames of the next state */
OptionCardFilesMenu option_card_files_menu;
s32 option_card_files_frame_result;  /* result of the frame */

// Prepares the file lists and the file menu and starts in state 0.
void option_card_files_init(void) {
    memcard_init_file_lists();
    memcard_init_file_menu(&option_card_files_menu);
    option_card_files_menu.flags = 4;
    option_card_files_menu.flags |= 0x10;
    option_card_files_menu.flags |= 0x20;
    option_card_files_menu.options = 0xc;
    option_card_files_next_state = 0;
}

void option_card_files_exit(void) {
    memcard_free_file_lists();
}

u32 option_card_files_update(void) {
    option_card_files_frame_result = 0;
    if (option_card_files_next_state >= 0 && option_card_files_state_frames_left == 0) {
        option_card_files_current_state = option_card_files_next_state;
        option_card_files_next_state = -1;
        option_card_files_state_frames_left = option_card_files_next_state_frames;
        option_card_files_next_state_frames = 0;
    }
    if (option_card_files_current_state >= 0) {
        if (option_card_files_state_frames_left != 0) {
            option_card_files_state_frames_left--;
        }
        option_card_files_update_funcs[option_card_files_current_state]();
    }
    return option_card_files_frame_result;
}

void OptionGhostDisp(void) {
    sels_disp_message_bar(option_card_files_state_captions[main_language]);
#if VERSION == VERSION_JPN
    sels_disp_button_guide(0x28000000);
#else
    if (memcard_get_busy_slots() || option_card_files_menu.state == 2) {
        sels_disp_button_guide(0);
    } else {
#if VERSION == VERSION_PAL
        sels_disp_button_guide(0x24000000);
#else
        sels_disp_button_guide(0x28000000);
#endif
    }
#endif
    if (option_card_files_current_state >= 0) {
        option_card_files_draw_funcs[option_card_files_current_state]();
    }
}

void option_card_files_menu_update(void) {
    s8 result = memcard_update_file_menu(&option_card_files_menu);

    if (result == 0) {
        option_card_files_next_state = 1;
    } else if (result == 1) {
        option_card_files_frame_result = 78;
    }
}

void option_card_files_menu_draw(void) {
    if (memcard_get_busy_slots() == 0) {
        memcard_draw_file_menu(&option_card_files_menu);
    }
}

void option_card_files_start_update(void) {
    memcard_start_file_action(&option_card_files_menu);
    option_card_files_next_state = 2;
}

// option_card_files_start_draw: empty in retail (single blr).
void option_card_files_start_draw(void) {
}

void option_card_files_wait_update(void) {
    if (memcard_get_busy_slots() == 0) {
        option_card_files_next_state = 0;
        memcard_finish_file_action(&option_card_files_menu);
    }
}

// option_card_files_wait_draw: empty in retail (single blr).
void option_card_files_wait_draw(void) {
}
