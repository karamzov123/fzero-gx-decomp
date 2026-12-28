/* The tables of modes and submodes, and the change from one to the next. */
#include "rel/main_rel/_prolog_c_api.h"
#include "rel/main_rel/window_loader_api.h"
#include "rel/main_rel/rel_loader_api.h"
#include "rel/main_rel/_prolog_api.h"
#include "types.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "game/system_cursor.h"
#include "game/mode.h"
#ifndef __MWERKS__
#include "game/race_select.h"
#include "rel/main_rel/heap.h"
#endif

/* One game mode: its retail name for error messages, and what runs while it is current. */
typedef struct ModeTableEntry {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*draw)(void);
    void (*exit)(void);
} ModeTableEntry;

#include "game/game_main.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/ranking_api.h"

extern void mode_submode_error_init(void);
extern void mode_submode_noop_main(void);
extern void mode_submode_noop_exit(void);

void mode_reset_camera_window(void);

s16 mode_current = 0;
s16 mode_current_submode = 0;
s16 mode_prev = 0;
s16 mode_prev_submode = 0;
s16 mode_next = 0;
s16 mode_next_submode = 0;
s32 mode_draw_before_exit = 0;

ModeTableEntry mode_table[18] = {
    {"MD_ADV", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_SEL", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_GAME", game_init, game_mode_main, game_mode_draw, game_exit},
    {"MD_OPTION", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_TEST", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_CUSTOMIZE", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_CARCOLCHG", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_ACSETUP", ac_setup_init, ac_setup_main, ac_setup_draw, ac_setup_exit},
    {"MD_MOVIE", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_STORY", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_TITLE", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_TESTMODE", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_REPLAY", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_PILOTPOINT", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_WINNING", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_PROFILE", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_INTERVIEW", rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload},
    {"MD_ERRORDISP", error_disp_init, error_disp_main, error_disp_draw, error_disp_exit},
};

NamedSubmodeEntry submode_table[VERSION_SELECT(200, 201, 200)] = {
    {"SMD_ADV_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_PROG", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_ADV_LOGO", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_ADV_DEMO", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_ADV_MEMCARD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_ADV_DMY2", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_DMY3", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_DMY4", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_DMY5", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_DMY6", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_DMY7", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_DMY8", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ADV_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_SEL_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_SEL_MODE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_COURSE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_MACHINE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_COM", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_CONFIG", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_MAGCARD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_CUST_LOAD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_CHALLENGER_STANDBY", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_CHALLENGER_WAIT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_MAGCARD_BUY", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_MAG_NAME_INPUT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_MAGCARD_DATA", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_CAUTION", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_MEMCARD_CHECK", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_GAMEDATA_LOAD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_CUSTDATA_LOAD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_MAGCARD_SUCCEED", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_CARD_ALL", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_SINGLECHECK", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_RECORD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_START_YOUR_ENGINE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_SEL_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_GAME_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_GAME_COURSE_INTRO", game_course_intro_init, game_course_intro_main, game_course_intro_exit},
    {"SMD_GAME_CUSTOMIZE", game_customize_init, game_customize_main, game_customize_exit},
    {"SMD_GAME_COURSE_VIEW", game_course_view_init, game_course_view_main, game_course_view_exit},
    {"SMD_GAME_RACE_START", game_race_start_init, game_race_start_main, game_race_start_exit},
    {"SMD_GAME_RACE", game_race_init, game_race_main, game_race_exit},
    {"SMD_GAME_RACE_RESULT", game_race_result_init, game_race_result_main, game_race_result_exit},
    {"SMD_GAME_FAIL_RESULT", game_fail_result_init, game_fail_result_main, game_fail_result_exit},
    {"SMD_GAME_PILOTPOINT", game_pilotpoint_init, game_pilotpoint_main, game_pilotpoint_exit},
    {"SMD_GAME_OVER", game_over_init, game_over_main, game_over_exit},
    {"SMD_GAME_TICKET", game_ticket_init, game_ticket_main, game_ticket_exit},
    {"SMD_GAME_DMY2", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_GAME_DMY3", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_GAME_DMY4", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_GAME_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_INPUT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_DIP", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_MOTION", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_BITMAP", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_ARAMFONT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_STGCHK", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_CARCHK", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_MODEL", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_SOUND", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_PHYS", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_CLOTH", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_PARTS", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_NAME_ENTRY", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_RUN", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TEST_DMY2", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_DMY3", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_DMY4", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_DMY5", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_DMY6", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_DMY7", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TEST_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_OPTION_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_OPTION_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_SAVE_WAIT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_CTRL_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_CARD_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_WIDE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
#if VERSION == VERSION_PAL
    {"SMD_OPTION_LANGUAGE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
#endif
    {"SMD_OPTION_CALIB", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_RUMBLE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_PCUST", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_CARD_MANAGE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_OPTION_CARD_GDATA", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
#if VERSION != VERSION_PAL
    {"SMD_OPTION_DMY1", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
#endif
    {"SMD_OPTION_DMY2", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_OPTION_DMY3", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_OPTION_DMY4", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_OPTION_DMY5", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_OPTION_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_CUST_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_CUST_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_MEMCARD_SAVE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_MEMCARD_LOAD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_GARAGE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_FZCAR_SEL", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_GARAGE_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_EMB_TOPMENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_EMB_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_EMB_MAKER", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_EMB_PRO", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_EMB_MEM", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_SHOP_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_PASTE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_MACHINE_NAME", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_PILOT_SEL", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_PARTS_CUST", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_COLCH_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_CAR_SHOP_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_SHOP_TOP", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_ITEM_SHOP", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CUST_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_CARCOLCHG_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_CARCOLCHG_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CARCOLCHG_SELCAR", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CARCOLCHG_LOAD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CARCOLCHG_SAVE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CARCOLCHG_SELMATE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CARCOLCHG_CHGCOL", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CARCOLCHG_EZSEL", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_CARCOLCHG_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ACSETUP_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_ACSETUP_MOTOR", ac_setup_motor_init, ac_setup_motor_main, ac_setup_motor_exit},
    {"SMD_ACSETUP_COM", ac_setup_com_init, ac_setup_com_main, ac_setup_com_exit},
    {"SMD_ACSETUP_MAGCARD", ac_setup_magcard_init, ac_setup_magcard_main, ac_setup_magcard_exit},
    {"SMD_ACSETUP_DIMMCLEAR", ac_setup_dimmclear_init, ac_setup_dimmclear_main, ac_setup_dimmclear_exit},
    {"SMD_ACSETUP_CALIBRATION", ac_setup_calibration_init, ac_setup_calibration_main, ac_setup_calibration_exit},
    {"SMD_ACSETUP_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_MOVIE_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_MOVIE_TEST", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_MOVIE_MPEG", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_MOVIE_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_START", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_SEL_SCN", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_OPENING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_MISSION", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_CAR_SETTING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_RACE_START", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_RACE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_RACE_RESULT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_RACE_FALLOUT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_RACE_BROKEN", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_NEXT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_FAIL", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_MOVIE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_ENDING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_AFT_ENDING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_GAMEOVER", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_STORY_DMY1", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TITLE_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_TITLE_PROG", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_MEMCARD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_MAIN", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_DEMO", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_LOGO", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_WARNING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_OPERATION", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_RATING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_CARD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_RANKING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_TITLE_MOVIE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
#if VERSION == VERSION_PAL
    {"SMD_TITLE_SEL50_60", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
#endif
    {"SMD_TITLE_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_REPLAY_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_REPLAY_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_REPLAY_WATCH", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_REPLAY_WAIT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_REPLAY_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_PP_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_PP_PREPARE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_RESULT_POINT", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_GARAGE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_PASSWORD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_MACHINE_GET", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_MEMCARD", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_GAMEOVER", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_DEST", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PP_DMY4", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_PP_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_WIN_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_WIN_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_WIN_WINNING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_WIN_INTERVIEW", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_WIN_RUNNING", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_WIN_PODIUM", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_WIN_DEST", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_WIN_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_PROFILE_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_PROFILE_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_DRIVER_PROFILE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_MACHINE_PROFILE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_MOVIE_PROFILE", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_PROFILE_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_INT_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_INT_MENU", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_INT_INTERVIEW", rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit},
    {"SMD_INT_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
};

SystemCursor system_cursor;

void mode_init(void) {
    mode_current = -1;
    mode_current_submode = -1;
    mode_prev = -1;
    mode_prev_submode = -1;
    mode_next = 0;
    mode_next_submode = -1;
    mode_draw_before_exit = 0;
}

static inline void mode_exit_submode(void) {
    s16 x;

    if (mode_current_submode != -1) {
        submode_table[mode_current_submode].exit();
        mode_prev_submode = mode_current_submode;
    }
    x = mode_next_submode;
    mode_current_submode = x;
    mode_next_submode = -1;
    game_mode_frame_count = 0;
    sels_clear_screen_times();
    submode_table[mode_current_submode].init();
}

static inline void mode_exit_current(void) {
    if (mode_current_submode != -1) {
        submode_table[mode_current_submode].exit();
        mode_prev_submode = mode_current_submode;
    }
    if (mode_current != -1) {
        mode_table[mode_current].exit();
        mode_prev = mode_current;
    }
}

#ifndef __MWERKS__
/* From TheMrIron2/fzgx-ps3: start F-Zero AX from the title screen or main menu by setting SELECT_AX. */
static s32 ax_mode_wanted;

int mode_ax_ready(void) {
    return mode_next == -1 && mode_next_submode == -1 && fade_is_active() == 0 &&
           ((mode_current == MD_SEL && mode_current_submode == SMD_SEL_MODE) ||
            (mode_current == MD_TITLE &&
             (mode_current_submode == SMD_TITLE_MAIN || mode_current_submode == SMD_TITLE_DEMO ||
              mode_current_submode == SMD_TITLE_LOGO) &&
             game_data_initialized != 0 && game_first_boot == 0));
}

void mode_ax_request(int on) {
    ax_mode_wanted = on;
}

static void mode_begin_arcade(void) {
    if (ax_mode_wanted && mode_ax_ready()) {
        ax_mode_wanted = 0;
        race_select.flags = SELECT_AX;
        mode_next = MD_SEL;
    }
}
#endif

void mode_update(void) {

    s16 x;

#ifndef __MWERKS__
    mode_begin_arcade();
#endif
    if (mode_next != -1) {
        mode_exit_current();
        x = mode_next;
        mode_current = x;
        mode_current_submode = -1;
        mode_next = -1;
        mode_draw_before_exit = 0;
        mode_reset_camera_window();
        mode_table[mode_current].init();
    } else if (mode_next_submode != -1) {
        mode_exit_submode();
    }

    if (mode_current != -1) {
        mode_table[mode_current].main();
    }

    if (mode_next != -1) {
        mode_exit_current();
        timer_set_main_done();
        timer_set_main_events_done();
        mode_current = -1;
        mode_current_submode = -1;
        return;
    } else if (mode_next_submode != -1) {
        mode_exit_submode();
    }

    if (mode_current_submode != -1) {
        submode_table[mode_current_submode].main();
    }
    if (mode_draw_before_exit != 0) {
        timer_set_main_done();
        mode_table[mode_current].draw();
    }

    if (mode_current_submode != -1 && (mode_next_submode != -1 || mode_next != -1)) {
        submode_table[mode_current_submode].exit();
        x = mode_next;
        mode_prev_submode = mode_current_submode;
        mode_current_submode = -1;
        if (x != -1 && mode_current != -1) {
            mode_table[mode_current].exit();
            mode_prev = mode_current;
            mode_current = -1;
        }
        if (mode_draw_before_exit == 0) {
            timer_set_main_done();
            timer_set_main_events_done();
            return;
        }
    }
    if (mode_draw_before_exit == 0) {
        timer_set_main_done();
        mode_table[mode_current].draw();
    }
}

void mode_set_draw_before_exit(u32 enable) {
    mode_draw_before_exit = enable;
}

void mode_reset_camera_window(void) {
    camera_set_wide_pers_level(0);
    window_call_hook_3();
}

void mode_submode_error_init(void) {
    s16 submode;
    submode = mode_current_submode;
    OSReport("sub  mode: error %d:%s.\n", submode, submode_table[submode].name);
}

void mode_submode_noop_main(void) {
}

void mode_submode_noop_exit(void) {
}

#if VERSION == VERSION_PAL
/* Unknown retail object: 0x18 zero bytes between the error string and _prolog_b's first string in GFZP01. */
u8 mode_unused_pal_zero_block[0x18] = { 0 };
#endif
