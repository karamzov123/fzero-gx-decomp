/* Ghost files in the memory card manager. */
#include "game/memcard_request.h"
#include "types.h"
#include "version.h"
#include "game/memcard_menu.h"

#include "game/game_main.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/sel_static_disp_api.h"

void option_card_files_menu_update(void);
void option_card_files_start_update(void);
void option_card_files_wait_update(void);
void option_card_files_menu_draw(void);
void option_card_files_start_draw(void);
void option_card_files_wait_draw(void);

/* per state: the update handlers (option_card_files_update) and the draw handlers (OptionGhostDisp) */
void (*option_card_files_update_funcs[3])(void) = {
    option_card_files_menu_update, option_card_files_start_update, option_card_files_wait_update
};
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
MemcardFileMenu option_card_files_menu;
s32 option_card_files_frame_result;  /* result of the frame */

// Prepares the file lists and the file menu and starts in state 0.
void option_card_files_init(void) {
    memcard_init_file_lists();
    memcard_init_file_menu(&option_card_files_menu);
    option_card_files_menu.flags = MEMCARD_LIST_GHOSTS;
    option_card_files_menu.flags |= MEMCARD_LIST_EMBLEMS;
    option_card_files_menu.flags |= MEMCARD_LIST_REPLAYS;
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

void OptionGhostDisp(void *context) {
    sels_disp_message_bar(option_card_files_state_captions[main_language]);
#if VERSION == VERSION_JPN
    sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER);
#else
    if (memcard_get_busy_slots() || option_card_files_menu.state == FILE_MENU_SPACE_WARNING) {
        sels_disp_button_guide(0);
    } else {
#if VERSION == VERSION_PAL
        sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER);
#else
        sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER);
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

void option_card_files_start_draw(void) {
}

void option_card_files_wait_update(void) {
    if (memcard_get_busy_slots() == 0) {
        option_card_files_next_state = 0;
        memcard_finish_file_action(&option_card_files_menu);
    }
}

void option_card_files_wait_draw(void) {
}
