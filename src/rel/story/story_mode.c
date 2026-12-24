#include "types.h"
#include "game/race_state.h"
#include "game/game_progress.h"
#include "game/pad_state.h"
#include "game/movie_display.h"
#include "game/scene_models.h"
#include "game/rel_module.h"
#include "game/race_select.h"
#include "rel/main_rel/camera_view.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
#include "dolphin/vi.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "font.h"
#include "game/pad.h"
#include "rel/main_rel/task_manager.h"

/* one scenario trigger: type 0..3 are conditions, 4 is an action, 5 ends the list */
typedef struct StoryTrigger {
    u16 type;
    u16 opcode;
    intptr_t first_operand;
    intptr_t second_operand;
    s32 third_operand;
    intptr_t fourth_operand;
    f32 float_operand;
} StoryTrigger;

/* one chapter of the story mode (0x84 bytes, .rodata 0) */
/* the Japanese version has no translated texts */
#define STORY_LANGUAGES VERSION_SELECT(5, 5, 1)
#define STORY_LANGUAGE VERSION_SELECT(main_language, main_language, 0)

typedef struct StoryChapter {
    u8 id;
    s8 course;
    u8 unread_byte_02;
    u8 unread_byte_03;
    char *title[STORY_LANGUAGES];
    char *movie[2];
    StoryTrigger *triggers[4];
    char *course_name;
    char *mission[STORY_LANGUAGES][3];
    char *story[STORY_LANGUAGES];
} StoryChapter;

/* the story progress in main_rel (story_progress) */











/* scenario state for the trigger functions (.bss 0x48) */
typedef struct StoryContext {
    u32 done[0x80];
    s32 timers[8];
    s32 counters[8];
    u32 flags240;
    u32 flags244;
    s16 difficulty;
    u32 unused_word;
} StoryContext;

/* one entry of the submode table: name, then the init, main and exit functions */
typedef struct StoryModeEntry {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} StoryModeEntry;

typedef struct Vec {
    f32 x, y, z;
} Vec;




#include "game/main_rel/car_progress.h"

#include "game/race_result.h"







#include "game/story_progress.h"
#include "game/system_cursor.h"
extern u8 sels_music_0_on;
extern u8 sels_music_1_on;
#include "game/sound_streams.h"
extern u16 story_seen_chapters;
extern u32 hud_flags[4];
#include "game/game_main.h"

#include "game/mode.h"




extern void SelS_DispSpriteBG(void);
extern void sels_disp_button_guide(u32);
extern void sels_disp_message_bar(const char *);
extern void SelS_DispPolygonBG(void *);
extern void mathutil_mtxA_from_view_look_at_roll(Vec *, Vec *, s16);
extern void av_material_set_light_mask(u32);
extern void sprite_save_wide_anchor(void);
extern void sprite_clear_wide_anchor(void);
extern void sprite_restore_wide_anchor(void);
extern u16 bitmap_get_image_height(u32);
extern void sprite_draw_now(FontDrawPacket *);
extern void save_perspective(void);
extern s8 screen_is_wide(void);
extern void set_perspective(f32, f32, f32, f32);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void objput_load_or_clear_tex_mtxs(s32);
extern void objput_set_tex_mtx(s32, void *);
extern void objput_set_alpha(f32);
extern void restore_perspective(void);
extern void font_set_color(GXColor value);
extern void font_printf_fit_width(f32, const char *, ...);
extern void sprite_draw_nine_slice_tiled(FontDrawPacket *, u32, u32, u32, u32);
extern void sprite_set_image_rect(FontDrawPacket *, u32, s16, s16, s16, s16);

extern void av_file_change_dir(const char *);
extern void screen_fade_set_alpha(f32);
extern f32 mathutil_sin(s32);
extern void sels_init_mini_stage(TaskManager *manager, s32 *result, u32 priority, u8 *course);
extern void sels_exit_mini_stage(TaskManager *manager, s32 *race);
extern void sels_set_machine_records(MachineRecord *value);
extern char *sels_get_rob_arc_path(s32, u32);
extern void timer_set_main_events_done(void);
extern void timer_clear_unread_flag(void);
extern void event_exit(void);
extern void event_exec(void);
extern u32 alloc_switch_to_main_heap(void);
extern void fade_clear_active(void);
extern void sprite_exit_objects(void);
extern s8 camera_set_type(s8, s32);
extern void camera_reset_viewport(u32);
extern void game_set_race_mode(u8);
extern void game_request_start(void (*)(RaceState *), u8);
extern s32 game_run_frame(void);
extern s16 game_get_submode(void);
extern CarProgress *game_get_goal_record(u8 index, f32 *value, u8 *flag);
extern void game_start_prize_message(TaskManager *, TaskManager *);
extern u8 *game_get_mission_display_state_ptr(void);
extern void scene_models_preload(s32);
extern void scene_models_load(s32);
extern void scene_models_free(s32);
extern void load_update(void);
extern s32 load_is_busy(void);
extern void load_queue_reset_aram_cursor(void);
extern u32 load_queue_call(void *callback, volatile void *callback_arg); /* fzgx-allow: S2 queued callback writes its argument */
extern void load_queue_set_stream_buffer(uintptr_t, s32);
extern void load_queue_reset_stream_buffer(void);
extern void load_free_all_slots(void);
extern void bitmap_preload(u32);
extern s32 som_is_thread_running(void);
extern void light_init_buf(void *);
extern void LightMain(u8 *buf);
extern u32 light_calc_buf_size(u16, u16, u16);
extern void car_preload(void *);
extern s32 car_get_own_player_index(void);
extern void background_call_view_hook(void);
extern void sound_scene_begin(void);
extern void sound_scene_end(void);
extern void sound_bgm_play(void *, u8);
extern void debug_text_clear(void);
extern void memcard_init_game_save(void);
extern s32 memcard_update_game_save(void);
extern u8 memcard_get_busy_slots(void);
extern void hud_draw_screen(void);
extern void hud_draw_view(void);
extern s32 camera_get_mode(void);
extern void reset_exec(void);
extern void ghost_set_story_ghost(s32);
extern s32 game_progress_is_car_owned_or_in_shop(s16);
extern s32 game_progress_is_car_owned(s16);
extern s32 game_progress_is_part_in_shop(s16);
extern s32 game_progress_is_part_owned(s16);
extern s32 game_progress_is_chapter_owned(u8, u8);
extern void game_progress_set_chapter_owned(u8, u8);
extern s32 game_progress_is_chapter_cleared(u8, u8);
extern void game_progress_set_chapter_cleared(u8, u8);
extern void mode_submode_error_init(void);
extern void mode_submode_noop_main(void);
extern void mode_submode_noop_exit(void);

void Scenario_Init(StoryContext *context, StoryTrigger *triggers, RaceState *race);
void Scenario_Main(StoryContext *context);
void Scenario_Disp(void);
void story_mode_main(void);
void story_mode_draw(void);
void story_mode_submode_init(void);
void story_mode_start_init(void);
void story_mode_start_main(void);
void story_mode_start_exit(void);
void story_mode_sel_scn_init(void);
void story_mode_sel_scn_main(void);
void story_mode_sel_scn_exit(void);
void story_mode_opening_init(void);
void story_mode_opening_main(void);
void story_mode_opening_exit(void);
void story_mode_mission_init(void);
void story_mode_mission_main(void);
void story_mode_mission_exit(void);
void story_mode_car_setting_init(void);
void story_mode_car_setting_main(void);
void story_mode_car_setting_exit(void);
void story_mode_race_start_init(void);
void story_mode_race_start_main(void);
void story_mode_race_start_exit(void);
void story_mode_race_init(void);
void story_mode_race_main(void);
void story_mode_race_exit(void);
void story_mode_race_result_init(void);
void story_mode_race_result_main(void);
void story_mode_race_result_exit(void);
void story_mode_next_init(void);
void story_mode_next_main(void);
void story_mode_next_exit(void);
void story_mode_movie_init(void);
void story_mode_movie_main(void);
void story_mode_movie_exit(void);
void story_mode_ending_init(void);
void story_mode_ending_main(void);
void story_mode_ending_exit(void);
void story_mode_aft_ending_init(void);
void story_mode_aft_ending_main(void);
void story_mode_aft_ending_exit(void);
void story_mode_gameover_init(void);
void story_mode_gameover_main(void);
void story_mode_gameover_exit(void);
void story_mode_game_set_steps(RaceState *race);
s32 story_mode_game_setup(RaceState *race);
s32 story_mode_game_race_start_init(RaceState *race);
s32 story_mode_game_race_start_main(void);
s32 story_mode_game_update(u32 *race);
s32 story_mode_game_check_result(void);
s32 story_mode_game_fail_result_main(RaceState *race);
s32 story_mode_game_pause(void);
s32 story_mode_game_race_result_main(void);
s32 story_mode_game_exit(void);
void story_mode_disp_chapter_select(void);
void story_mode_disp_difficulty_button(u32 image, const char *text, u8 active, f32 x, f32 y);
void story_mode_disp_mission(void);
void disp_pause_menu(s32 *timer);
void story_mode_remove_scenario_events(void);
void story_mode_wait_for_loads(void);
void story_mode_free_stream_buffer(uintptr_t *handle);
StoryTrigger story_mode_chapter1_config_triggers[28] = {
    {0, 16, 2, 0, 0, 0, 0.0f},
    {4, 1, 4, 0x50, 0, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {4, 1, 4, 0x3C, 0, 0, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {4, 1, 4, 0x3C, 0, 0, 0.0f},
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x25, 0, 0, 0.0f},
    {4, 1, 2, 3, 0, 0, 0.0f},
    {4, 1, 5, 0, 0, 0, 0.0f},
    {4, 1, 6, 0x40000, 0, 0, 0.0f},
    {4, 1, 3, 1, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, -1, 0, 0, 0.0f},
    {4, 15, 1, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter1_setup_triggers[3] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0xF, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter1_start_triggers[4] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter1_race_triggers[VERSION_SELECT(78, 78, 75)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x200000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x4000, 0, 0.0f},
    {1, 8, 1, 1, -1, 0, 0.0f},
    {4, 0, 0, 1, 0x16, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x800, 0, 0.0f},
    {4, 22, 0, -1458961408, 0, 0, 0.0f},
    {4, 17, 0, 1, 0, 0, 0.0f},
    {4, 17, 4, 0, 0, 0, 0.0f},
    {1, 7, 1, 0, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x800, 0, 0.0f},
    {0, 16, 2, 0, 0, 0, 0.0f},
    {0, 7, 8, 3, 0x12C0, 0, 0.0f},
    {4, 21, 3, 1, 0x20000000, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 8, 3, 0xE10, 0, 0.0f},
    {4, 21, 3, 1, 0x20000000, 0, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 8, 3, 0xE10, 0, 0.0f},
    {4, 21, 3, 1, 0x20000000, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {0, 0, 1, 0, 0x20000000, 0, 0.0f},
    {0, 8, 0, 1, 0, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {4, 19, 0, 2, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 18, 1, 0, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 0, 1, 1, 0x20000000, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x80, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 14, 0, 0, 0, 0, 0.0f},
    {0, 7, 7, 5, 0xB4, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x80, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter2_config_triggers[21] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x26, 0, 0, 0.0f},
    {4, 1, 2, 1, 0, 0, 0.0f},
    {4, 1, 3, 2, 0, 0, 0.0f},
    {4, 1, 6, 0x10, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 5, 1, 4, 0x10, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, 1, 0, 0, 0.0f},
    {4, 15, 1, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter2_setup_triggers[4] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0xA, 0, 0, -2e+01f},
    {4, 12, 1, 0xB, 0, 0, 2e+01f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter2_start_triggers[9] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {4, 8, 1, 1, 1, 0, -1e+07f},
    {4, 8, 1, 2, 1, 0, -1e+07f},
    {4, 8, 1, 1, 2, 0, 0.5f},
    {4, 8, 1, 2, 2, 0, 0.5f},
    {4, 8, 1, 9, 1, 0, 1e+04f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter2_race_triggers[VERSION_SELECT(194, 194, 191)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x4000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x1000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x200000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x1000, 0, 0.0f},
    {4, 17, 2, 0, 0, 0, 0.0f},
    {4, 17, 3, 0, 0, 0, 0.0f},
    {4, 14, 1, 5, 0, 0, 0.0f},
    {0, 11, 1, 2, 2, 0x10, 0.5f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 1, 6, 0, 0, 0.0f},
    {0, 11, 1, 2, 2, 0x12, 0.5f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 1, 6, 0, 0, 0.0f},
    {0, 11, 1, 2, 2, 0x14, 0.5f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 1, 6, 0, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 11, 1, 0, 2, 0x25, 0.0f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {4, 14, 1, 7, 0, 0, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 11, 1, 0, 2, 0x24, 0.0f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {4, 14, 1, 7, 0, 0, 0.0f},
    {0, 11, 1, 2, 3, 0x27, 1.0f},
    {4, 14, 1, 1, 0, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {4, 0, 0, 2, 0xB4, 0, 0.0f},
    {0, 7, 2, 0, 0xB4, 0, 0.0f},
    {4, 7, 4, 2, 1, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xB4, 0, 0.0f},
    {4, 7, 4, 2, 1, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xB4, 0, 0.0f},
    {4, 7, 4, 2, 1, 2, 0.0f},
    {0, 11, 0, 2, 2, 0, 0.8f},
    {4, 0, 0, 2, 0x30C, 0, 0.0f},
    {0, 7, 2, 0, 0x30C, 0, 0.0f},
    {4, 7, 4, 2, 2, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x30C, 0, 0.0f},
    {4, 7, 4, 2, 2, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x30C, 0, 0.0f},
    {4, 7, 4, 2, 2, 2, 0.0f},
    {0, 11, 0, 2, 2, 6, 0.0f},
    {4, 0, 0, 2, 0x564, 0, 0.0f},
    {0, 7, 2, 0, 0x564, 0, 0.0f},
    {4, 7, 4, 2, 3, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x564, 0, 0.0f},
    {4, 7, 4, 2, 3, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x564, 0, 0.0f},
    {4, 7, 4, 2, 3, 2, 0.0f},
    {0, 11, 0, 2, 2, 0xA, 0.3f},
    {4, 0, 0, 2, 0x7BC, 0, 0.0f},
    {0, 7, 2, 0, 0x7BC, 0, 0.0f},
    {4, 7, 4, 2, 4, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x7BC, 0, 0.0f},
    {4, 7, 4, 2, 4, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x7BC, 0, 0.0f},
    {4, 7, 4, 2, 4, 2, 0.0f},
    {0, 11, 0, 2, 2, 0x10, 0.5f},
    {4, 0, 0, 2, 0xA14, 0, 0.0f},
    {0, 7, 2, 0, 0xA14, 0, 0.0f},
    {4, 7, 4, 2, 5, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xA14, 0, 0.0f},
    {4, 7, 4, 2, 5, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xA14, 0, 0.0f},
    {4, 7, 4, 2, 5, 2, 0.0f},
    {0, 11, 0, 2, 2, 0x13, 0.0f},
    {4, 0, 0, 2, 0xC6C, 0, 0.0f},
    {0, 7, 2, 0, 0xC6C, 0, 0.0f},
    {4, 7, 4, 2, 6, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xC6C, 0, 0.0f},
    {4, 7, 4, 2, 6, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xC6C, 0, 0.0f},
    {4, 7, 4, 2, 6, 2, 0.0f},
    {0, 11, 0, 2, 2, 0x17, 0.5f},
    {4, 0, 0, 2, 0xEC4, 0, 0.0f},
    {0, 7, 2, 0, 0xEC4, 0, 0.0f},
    {4, 7, 4, 2, 7, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xEC4, 0, 0.0f},
    {4, 7, 4, 2, 7, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xEC4, 0, 0.0f},
    {4, 7, 4, 2, 7, 2, 0.0f},
    {0, 11, 0, 2, 2, 0x1C, 0.0f},
    {4, 0, 0, 2, 0x111C, 0, 0.0f},
    {0, 7, 2, 0, 0x111C, 0, 0.0f},
    {4, 7, 4, 2, 8, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x111C, 0, 0.0f},
    {4, 7, 4, 2, 8, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x111C, 0, 0.0f},
    {4, 7, 4, 2, 8, 2, 0.0f},
    {0, 11, 0, 2, 2, 0x1E, 0.5f},
    {4, 0, 0, 2, 0x1374, 0, 0.0f},
    {0, 7, 2, 0, 0x1374, 0, 0.0f},
    {4, 7, 4, 2, 9, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x1374, 0, 0.0f},
    {4, 7, 4, 2, 9, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x1374, 0, 0.0f},
    {4, 7, 4, 2, 9, 2, 0.0f},
    {0, 11, 0, 2, 2, 0x20, 0.0f},
    {4, 0, 0, 2, 0x15CC, 0, 0.0f},
    {0, 7, 2, 0, 0x15CC, 0, 0.0f},
    {4, 7, 4, 2, 0xA, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x15CC, 0, 0.0f},
    {4, 7, 4, 2, 0xA, 1, 0.0f},
    {0, 16, 2, 2, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x15CC, 0, 0.0f},
    {4, 7, 4, 2, 0xA, 2, 0.0f},
    {1, 7, 1, 0, 0x3C, 0, 0.0f},
    {1, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {4, 22, 0, -1459218176, 0, 0, 0.0f},
    {1, 7, 1, 0, 0x36, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {1, 7, 1, 0, 0x30, 0, 0.0f},
    {1, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {1, 7, 1, 0, 0x2A, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {1, 7, 1, 0, 0x24, 0, 0.0f},
    {1, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {1, 7, 1, 0, 0x1E, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {0, 4, 0, 0, 0, 0, 0.0f},
    {4, 14, 0, -99, 1, 0, 0.0f},
    {4, 14, 0, 2, 0, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {4, 19, 0, 4, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 14, 0, -99, 1, 0, 0.0f},
    {4, 14, 0, 1, 0, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 7, 8, 2, 0x1A5E0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter3_config_triggers[30] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x27, 0, 0, 0.0f},
    {4, 1, 2, 3, 0, 0, 0.0f},
    {4, 1, 3, 0xC, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 5, 1, 0x1C, 0x10, 0, 0.0f},
    {4, 5, 1, 9, 0x10, 0, 0.0f},
    {4, 5, 1, 3, 0x10, 0, 0.0f},
    {4, 5, 1, 8, 0x10, 0, 0.0f},
    {4, 5, 1, 0xD, 0x10, 0, 0.0f},
    {4, 5, 1, 0x13, 0x10, 0, 0.0f},
    {4, 5, 1, 0xC, 0x10, 0, 0.0f},
    {4, 5, 1, 0xE, 0x10, 0, 0.0f},
    {4, 5, 1, 0x10, 0x10, 0, 0.0f},
    {4, 5, 1, 0x11, 0x10, 0, 0.0f},
    {4, 5, 1, 0xA, 0x10, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, -1, 0, 0, 0.0f},
    {4, 15, 1, 1, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter3_setup_triggers[14] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0x20, 0, 0, -7.5f},
    {4, 12, 1, 0x13, 0, 0, -22.5f},
    {4, 12, 2, 0x2D, 0, 0, 7.5f},
    {4, 12, 3, 0x3A, 0, 0, 22.5f},
    {4, 12, 4, 0x47, 0, 0, -22.5f},
    {4, 12, 5, 0x54, 0, 0, -7.5f},
    {4, 12, 6, 0x61, 0, 0, 7.5f},
    {4, 12, 7, 0x6E, 0, 0, 22.5f},
    {4, 12, 8, 0x7B, 0, 0, -22.5f},
    {4, 12, 9, 0x88, 0, 0, -7.5f},
    {4, 12, 0xA, 0x95, 0, 0, 7.5f},
    {4, 12, 0xB, 0xA2, 0, 0, 22.5f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter3_start_triggers[17] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {4, 8, 0x62, 2, 1, 0, -1e+07f},
    {4, 8, 0x62, 1, 1, 0, -1e+07f},
    {4, 8, 0x62, 2, 2, 0, 0.3f},
    {4, 8, 0x62, 1, 2, 0, 0.4f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 8, 0xB, 2, 3, 0, 0.5f},
    {4, 8, 0xB, 1, 3, 0, 0.4f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 8, 0xB, 2, 3, 0, 0.4f},
    {4, 8, 0xB, 1, 3, 0, 0.3f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 8, 0xB, 2, 3, 0, 0.3f},
    {4, 8, 0xB, 1, 3, 0, 0.2f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter3_race_triggers[VERSION_SELECT(687, 687, 684)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10000000, 0, 0.0f},
    {4, 14, 0x62, 9, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 1, 9, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 1, 0xA, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 1, 0xB, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 5, 0.5f},
    {1, 12, 1, 0, 2, 0, 5e+01f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xD, 0.5f},
    {1, 12, 1, 0, 2, 0, 5e+01f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x14, 0.5f},
    {1, 12, 1, 0, 2, 0, 5e+01f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x16, 0.0f},
    {4, 14, 1, 0xE, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x20, 0.2f},
    {4, 14, 1, 0xC, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x21, 0.0f},
    {1, 12, 1, 0, 2, 0, 4e+01f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 1, 9, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 1, 0xA, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 1, 0xB, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x24, 0.0f},
    {1, 12, 1, 0, 2, 0, 4e+01f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {4, 14, 1, 0xC, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x25, 0.0f},
    {1, 12, 1, 0, 2, 0, 3e+01f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x27, 0.0f},
    {1, 12, 1, 0, 2, 0, 3e+01f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x34, 0.0f},
    {4, 14, 1, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x39, 0.0f},
    {4, 14, 1, 9, 0, 0, 0.0f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x38, 0.5f},
    {4, 14, 1, 0xA, 0, 0, 0.0f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x38, 0.0f},
    {4, 14, 1, 0xB, 0, 0, 0.0f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
    {1, 11, 2, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 2, 9, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 2, 0xA, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 2, 0xB, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 5, 0.5f},
    {1, 12, 2, 0, 2, 0, 5e+01f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 11, 2, 2, 2, 0xD, 0.5f},
    {1, 12, 2, 0, 2, 0, 5e+01f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x14, 0.5f},
    {1, 12, 2, 0, 2, 0, 5e+01f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x16, 0.0f},
    {4, 14, 2, 0xE, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x20, 0.2f},
    {4, 14, 2, 0xC, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x21, 0.0f},
    {1, 12, 2, 0, 2, 0, 4e+01f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 2, 9, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 2, 0xA, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 2, 0xB, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x24, 0.0f},
    {1, 12, 2, 0, 2, 0, 4e+01f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {4, 14, 2, 0xC, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x25, 0.0f},
    {1, 12, 2, 0, 2, 0, 3e+01f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x27, 0.0f},
    {1, 12, 2, 0, 2, 0, 3e+01f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x34, 0.0f},
    {4, 14, 2, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x39, 0.0f},
    {4, 14, 2, 9, 0, 0, 0.0f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x38, 0.5f},
    {4, 14, 2, 0xA, 0, 0, 0.0f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 2, 2, 2, 0x38, 0.0f},
    {4, 14, 2, 0xB, 0, 0, 0.0f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {1, 11, 3, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 3, 9, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 3, 0xA, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 3, 0xB, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 5, 0.5f},
    {1, 12, 3, 0, 2, 0, 5e+01f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 11, 3, 2, 2, 0xD, 0.5f},
    {1, 12, 3, 0, 2, 0, 5e+01f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x14, 0.5f},
    {1, 12, 3, 0, 2, 0, 5e+01f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x16, 0.0f},
    {4, 14, 3, 0xE, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x20, 0.2f},
    {4, 14, 3, 0xC, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x21, 0.0f},
    {1, 12, 3, 0, 2, 0, 4e+01f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 3, 9, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 3, 0xA, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 3, 0xB, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x24, 0.0f},
    {1, 12, 3, 0, 2, 0, 4e+01f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {4, 14, 3, 0xC, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x25, 0.0f},
    {1, 12, 3, 0, 2, 0, 3e+01f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x27, 0.0f},
    {1, 12, 3, 0, 2, 0, 3e+01f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x34, 0.0f},
    {4, 14, 3, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x39, 0.0f},
    {4, 14, 3, 9, 0, 0, 0.0f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x38, 0.5f},
    {4, 14, 3, 0xA, 0, 0, 0.0f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 3, 2, 2, 0x38, 0.0f},
    {4, 14, 3, 0xB, 0, 0, 0.0f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {1, 11, 4, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 4, 9, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 4, 0xA, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 4, 0xB, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 5, 0.5f},
    {1, 12, 4, 0, 2, 0, 5e+01f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 11, 4, 2, 2, 0xD, 0.5f},
    {1, 12, 4, 0, 2, 0, 5e+01f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x14, 0.5f},
    {1, 12, 4, 0, 2, 0, 5e+01f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x16, 0.0f},
    {4, 14, 4, 0xE, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x20, 0.2f},
    {4, 14, 4, 0xC, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x21, 0.0f},
    {1, 12, 4, 0, 2, 0, 4e+01f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 4, 9, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 4, 0xA, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 4, 0xB, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x24, 0.0f},
    {1, 12, 4, 0, 2, 0, 4e+01f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {4, 14, 4, 0xC, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x25, 0.0f},
    {1, 12, 4, 0, 2, 0, 3e+01f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x27, 0.0f},
    {1, 12, 4, 0, 2, 0, 3e+01f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x34, 0.0f},
    {4, 14, 4, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x39, 0.0f},
    {4, 14, 4, 9, 0, 0, 0.0f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x38, 0.5f},
    {4, 14, 4, 0xA, 0, 0, 0.0f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 4, 2, 2, 0x38, 0.0f},
    {4, 14, 4, 0xB, 0, 0, 0.0f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {1, 11, 5, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 5, 9, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 5, 0xA, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 5, 0xB, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 5, 0.5f},
    {1, 12, 5, 0, 2, 0, 5e+01f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 11, 5, 2, 2, 0xD, 0.5f},
    {1, 12, 5, 0, 2, 0, 5e+01f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x14, 0.5f},
    {1, 12, 5, 0, 2, 0, 5e+01f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x16, 0.0f},
    {4, 14, 5, 0xE, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x20, 0.2f},
    {4, 14, 5, 0xC, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x21, 0.0f},
    {1, 12, 5, 0, 2, 0, 4e+01f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 5, 9, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 5, 0xA, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 5, 0xB, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x24, 0.0f},
    {1, 12, 5, 0, 2, 0, 4e+01f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {4, 14, 5, 0xC, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x25, 0.0f},
    {1, 12, 5, 0, 2, 0, 3e+01f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x27, 0.0f},
    {1, 12, 5, 0, 2, 0, 3e+01f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x34, 0.0f},
    {4, 14, 5, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x39, 0.0f},
    {4, 14, 5, 9, 0, 0, 0.0f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x38, 0.5f},
    {4, 14, 5, 0xA, 0, 0, 0.0f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 5, 2, 2, 0x38, 0.0f},
    {4, 14, 5, 0xB, 0, 0, 0.0f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {1, 11, 6, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 6, 9, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 6, 0xA, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 6, 0xB, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 5, 0.5f},
    {1, 12, 6, 0, 2, 0, 5e+01f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 11, 6, 2, 2, 0xD, 0.5f},
    {1, 12, 6, 0, 2, 0, 5e+01f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x14, 0.5f},
    {1, 12, 6, 0, 2, 0, 5e+01f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x16, 0.0f},
    {4, 14, 6, 0xE, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x20, 0.2f},
    {4, 14, 6, 0xC, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x21, 0.0f},
    {1, 12, 6, 0, 2, 0, 4e+01f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 6, 9, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 6, 0xA, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 6, 0xB, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x24, 0.0f},
    {1, 12, 6, 0, 2, 0, 4e+01f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {4, 14, 6, 0xC, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x25, 0.0f},
    {1, 12, 6, 0, 2, 0, 3e+01f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x27, 0.0f},
    {1, 12, 6, 0, 2, 0, 3e+01f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x34, 0.0f},
    {4, 14, 6, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x39, 0.0f},
    {4, 14, 6, 9, 0, 0, 0.0f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x38, 0.5f},
    {4, 14, 6, 0xA, 0, 0, 0.0f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 6, 2, 2, 0x38, 0.0f},
    {4, 14, 6, 0xB, 0, 0, 0.0f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {1, 11, 7, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 7, 9, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 7, 0xA, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 7, 0xB, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 5, 0.5f},
    {1, 12, 7, 0, 2, 0, 5e+01f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 11, 7, 2, 2, 0xD, 0.5f},
    {1, 12, 7, 0, 2, 0, 5e+01f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x14, 0.5f},
    {1, 12, 7, 0, 2, 0, 5e+01f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x16, 0.0f},
    {4, 14, 7, 0xE, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x20, 0.2f},
    {4, 14, 7, 0xC, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x21, 0.0f},
    {1, 12, 7, 0, 2, 0, 4e+01f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 7, 9, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 7, 0xA, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 7, 0xB, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x24, 0.0f},
    {1, 12, 7, 0, 2, 0, 4e+01f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {4, 14, 7, 0xC, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x25, 0.0f},
    {1, 12, 7, 0, 2, 0, 3e+01f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x27, 0.0f},
    {1, 12, 7, 0, 2, 0, 3e+01f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x34, 0.0f},
    {4, 14, 7, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x39, 0.0f},
    {4, 14, 7, 9, 0, 0, 0.0f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x38, 0.5f},
    {4, 14, 7, 0xA, 0, 0, 0.0f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 7, 2, 2, 0x38, 0.0f},
    {4, 14, 7, 0xB, 0, 0, 0.0f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {1, 11, 8, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 8, 9, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 8, 0xA, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 8, 0xB, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 5, 0.5f},
    {1, 12, 8, 0, 2, 0, 5e+01f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 11, 8, 2, 2, 0xD, 0.5f},
    {1, 12, 8, 0, 2, 0, 5e+01f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x14, 0.5f},
    {1, 12, 8, 0, 2, 0, 5e+01f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x16, 0.0f},
    {4, 14, 8, 0xE, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x20, 0.2f},
    {4, 14, 8, 0xC, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x21, 0.0f},
    {1, 12, 8, 0, 2, 0, 4e+01f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 8, 9, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 8, 0xA, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 8, 0xB, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x24, 0.0f},
    {1, 12, 8, 0, 2, 0, 4e+01f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {4, 14, 8, 0xC, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x25, 0.0f},
    {1, 12, 8, 0, 2, 0, 3e+01f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x27, 0.0f},
    {1, 12, 8, 0, 2, 0, 3e+01f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x34, 0.0f},
    {4, 14, 8, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x39, 0.0f},
    {4, 14, 8, 9, 0, 0, 0.0f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x38, 0.5f},
    {4, 14, 8, 0xA, 0, 0, 0.0f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 8, 2, 2, 0x38, 0.0f},
    {4, 14, 8, 0xB, 0, 0, 0.0f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {1, 11, 9, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 9, 9, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 9, 0xA, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 9, 0xB, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 5, 0.5f},
    {1, 12, 9, 0, 2, 0, 5e+01f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 11, 9, 2, 2, 0xD, 0.5f},
    {1, 12, 9, 0, 2, 0, 5e+01f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x14, 0.5f},
    {1, 12, 9, 0, 2, 0, 5e+01f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x16, 0.0f},
    {4, 14, 9, 0xE, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x20, 0.2f},
    {4, 14, 9, 0xC, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x21, 0.0f},
    {1, 12, 9, 0, 2, 0, 4e+01f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 9, 9, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 9, 0xA, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 9, 0xB, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x24, 0.0f},
    {1, 12, 9, 0, 2, 0, 4e+01f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {4, 14, 9, 0xC, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x25, 0.0f},
    {1, 12, 9, 0, 2, 0, 3e+01f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x27, 0.0f},
    {1, 12, 9, 0, 2, 0, 3e+01f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x34, 0.0f},
    {4, 14, 9, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x39, 0.0f},
    {4, 14, 9, 9, 0, 0, 0.0f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x38, 0.5f},
    {4, 14, 9, 0xA, 0, 0, 0.0f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 9, 2, 2, 0x38, 0.0f},
    {4, 14, 9, 0xB, 0, 0, 0.0f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 0xA, 9, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 0xA, 0xA, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 0xA, 0xB, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 5, 0.5f},
    {1, 12, 0xA, 0, 2, 0, 5e+01f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0xD, 0.5f},
    {1, 12, 0xA, 0, 2, 0, 5e+01f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x14, 0.5f},
    {1, 12, 0xA, 0, 2, 0, 5e+01f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x16, 0.0f},
    {4, 14, 0xA, 0xE, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x20, 0.2f},
    {4, 14, 0xA, 0xC, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x21, 0.0f},
    {1, 12, 0xA, 0, 2, 0, 4e+01f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 0xA, 9, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 0xA, 0xA, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 0xA, 0xB, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x24, 0.0f},
    {1, 12, 0xA, 0, 2, 0, 4e+01f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {4, 14, 0xA, 0xC, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x25, 0.0f},
    {1, 12, 0xA, 0, 2, 0, 3e+01f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x27, 0.0f},
    {1, 12, 0xA, 0, 2, 0, 3e+01f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x34, 0.0f},
    {4, 14, 0xA, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x39, 0.0f},
    {4, 14, 0xA, 9, 0, 0, 0.0f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x38, 0.5f},
    {4, 14, 0xA, 0xA, 0, 0, 0.0f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 0xA, 2, 2, 0x38, 0.0f},
    {4, 14, 0xA, 0xB, 0, 0, 0.0f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 0xB, 9, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 0xB, 0xA, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 0xB, 0xB, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 5, 0.5f},
    {1, 12, 0xB, 0, 2, 0, 5e+01f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0xD, 0.5f},
    {1, 12, 0xB, 0, 2, 0, 5e+01f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x14, 0.5f},
    {1, 12, 0xB, 0, 2, 0, 5e+01f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x16, 0.0f},
    {4, 14, 0xB, 0xE, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x20, 0.2f},
    {4, 14, 0xB, 0xC, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x21, 0.0f},
    {1, 12, 0xB, 0, 2, 0, 4e+01f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 0xB, 9, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {4, 14, 0xB, 0xA, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x23, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {4, 14, 0xB, 0xB, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x24, 0.0f},
    {1, 12, 0xB, 0, 2, 0, 4e+01f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {4, 14, 0xB, 0xC, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x25, 0.0f},
    {1, 12, 0xB, 0, 2, 0, 3e+01f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x27, 0.0f},
    {1, 12, 0xB, 0, 2, 0, 3e+01f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x34, 0.0f},
    {4, 14, 0xB, 0xE, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x39, 0.0f},
    {4, 14, 0xB, 9, 0, 0, 0.0f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x38, 0.5f},
    {4, 14, 0xB, 0xA, 0, 0, 0.0f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 11, 0xB, 2, 2, 0x38, 0.0f},
    {4, 14, 0xB, 0xB, 0, 0, 0.0f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {0, 4, 0, 0, 0, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 18, 1, 0, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {4, 19, 0, 2, 0, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 7, 8, 2, 0x1A5E0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter4_config_triggers[49] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x28, 0, 0, 0.0f},
    {4, 1, 2, 1, 0, 0, 0.0f},
    {4, 1, 3, 0x1E, 0, 0, 0.0f},
    {4, 1, 6, 0x110, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 5, 1, 0x17, 0x10, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x40, 0, 0.0f},
    {4, 5, 1, 0x17, 0x40, 0, 0.0f},
    {4, 5, 1, 0x17, 0x40, 0, 0.0f},
    {4, 5, 1, 0x17, 0x40, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x40, 0, 0.0f},
    {4, 5, 1, 0x17, 0x40, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x80, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 5, 1, 0x17, 0x20, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, 1, 0, 0, 0.0f},
    {4, 15, 1, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter4_setup_triggers[32] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0x320, 0x320, 0, 0.0f},
    {4, 12, 1, 0x1FE, 0x320, 0, 0.0f},
    {4, 12, 2, 0x208, 0x320, 0, 0.0f},
    {4, 12, 3, 0x20D, 0x320, 0, -5.0f},
    {4, 12, 4, 0x20D, 0x320, 0, 5.0f},
    {4, 12, 5, 0x212, 0x320, 0, -1e+01f},
    {4, 12, 6, 0x212, 0x320, 0, 1e+01f},
    {4, 12, 7, 0x217, 0x320, 0, -15.0f},
    {4, 12, 8, 0x217, 0x320, 0, 15.0f},
    {4, 12, 9, 0x244, 0x320, 0, -8.0f},
    {4, 12, 0xA, 0x244, 0x320, 0, 8.0f},
    {4, 12, 0xB, 0x244, 0x320, 0, -12.0f},
    {4, 12, 0xC, 0x244, 0x320, 0, 12.0f},
    {4, 12, 0xD, 0x26C, 0x320, 0, -5.0f},
    {4, 12, 0xE, 0x26C, 0x320, 0, 5.0f},
    {4, 12, 0xF, 0x276, 0x320, 0, -12.0f},
    {4, 12, 0x10, 0x276, 0x320, 0, 12.0f},
    {4, 12, 0x11, 0x276, 0x320, 0, -5.0f},
    {4, 12, 0x12, 0x276, 0x320, 0, 5.0f},
    {4, 12, 0x13, 0x27B, 0x320, 0, -12.0f},
    {4, 12, 0x14, 0x27B, 0x320, 0, 12.0f},
    {4, 12, 0x15, 0x27B, 0x320, 0, 0.0f},
    {4, 12, 0x16, 0x285, 0x320, 0, 0.0f},
    {4, 12, 0x17, 0x2B2, 0x320, 0, -1e+01f},
    {4, 12, 0x18, 0x2B2, 0x320, 0, 1e+01f},
    {4, 12, 0x19, 0x2B2, 0x320, 0, -5.0f},
    {4, 12, 0x1A, 0x2B2, 0x320, 0, 5.0f},
    {4, 12, 0x1B, 0x2DA, 0x320, 0, -5.0f},
    {4, 12, 0x1C, 0x2DA, 0x320, 0, 0.0f},
    {4, 12, 0x1D, 0x2DA, 0x320, 0, 5.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter4_start_triggers[6] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {4, 20, 0, 8, 0, 0, 0.0f},
    {4, 9, 0, 4, 0x8000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter4_race_triggers[VERSION_SELECT(830, 827, 827)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x10, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x11000000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x1010, 0, 0.0f},
    {4, 0, 0, 1, 0x1E, 0, 0.0f},
    {4, 17, 2, 0, 0, 0, 0.0f},
    {4, 17, 3, 0, 0, 0, 0.0f},
    {4, 14, 0x62, 0xF, 0, 0, 0.0f},
    {1, 7, 1, 0, 0xA, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10, 0, 0.0f},
    {1, 7, 1, 0, 1, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x10, 0, 0.0f},
    {4, 0, 0, 1, 0x1E, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10, 0, 0.0f},
    {4, 0, 0, 1, 0, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 8, 0x62, 9, 1, 0, 8e+01f},
    {4, 8, 1, 9, 1, 0, 1e+04f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 8, 0x62, 9, 1, 0, 1e+02f},
    {4, 8, 1, 9, 1, 0, 1e+04f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 8, 0x62, 9, 1, 0, 1.2e+02f},
    {4, 8, 1, 9, 1, 0, 1e+04f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x20000000, 0, 0.0f},
    {1, 10, 2, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 2, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x20000000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 2, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x20000000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 2, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x10000000, 0, 0.0f},
    {1, 10, 3, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 3, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x10000000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 3, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x10000000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 3, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x8000000, 0, 0.0f},
    {1, 10, 4, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 4, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x8000000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 4, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x8000000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 4, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x4000000, 0, 0.0f},
    {1, 10, 5, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 5, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x4000000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 5, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x4000000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 5, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x2000000, 0, 0.0f},
    {1, 10, 6, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 6, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x2000000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 6, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x2000000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 6, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x1000000, 0, 0.0f},
    {1, 10, 7, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 7, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x1000000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x1000000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 7, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x800000, 0, 0.0f},
    {1, 10, 8, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 8, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x800000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 8, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x800000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 8, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x400000, 0, 0.0f},
    {1, 10, 9, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 9, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x400000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 9, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x400000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 9, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x200000, 0, 0.0f},
    {1, 10, 0xA, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0xA, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x200000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0xA, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x200000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0xA, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x100000, 0, 0.0f},
    {1, 10, 0xB, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0xB, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x100000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0xB, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x100000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0xB, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x80000, 0, 0.0f},
    {1, 10, 0xC, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0xC, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x80000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0xC, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x80000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0xC, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x40000, 0, 0.0f},
    {1, 10, 0xD, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0xD, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x40000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0xD, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x40000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0xD, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x20000, 0, 0.0f},
    {1, 10, 0xE, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0xE, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x20000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0xE, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x20000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0xE, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x10000, 0, 0.0f},
    {1, 10, 0xF, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0xF, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x10000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0xF, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x10000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0xF, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x8000, 0, 0.0f},
    {1, 10, 0x10, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x10, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x8000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x10, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x8000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x10, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x4000, 0, 0.0f},
    {1, 10, 0x11, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x11, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x4000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x11, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x4000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x11, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x2000, 0, 0.0f},
    {1, 10, 0x12, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x12, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x2000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x12, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x2000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x12, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x1000, 0, 0.0f},
    {1, 10, 0x13, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x13, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x1000, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x13, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x1000, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x13, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x800, 0, 0.0f},
    {1, 10, 0x14, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x14, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x800, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x14, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x800, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x14, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x400, 0, 0.0f},
    {1, 10, 0x15, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x15, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x400, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x15, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x400, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x15, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x200, 0, 0.0f},
    {1, 10, 0x16, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x16, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x200, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x16, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x200, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x16, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x100, 0, 0.0f},
    {1, 10, 0x17, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x17, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x100, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x17, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x100, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x17, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x80, 0, 0.0f},
    {1, 10, 0x18, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x18, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x80, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x18, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x80, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x18, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x40, 0, 0.0f},
    {1, 10, 0x19, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x19, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x40, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x19, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x40, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x19, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x20, 0, 0.0f},
    {1, 10, 0x1A, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x1A, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x20, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x1A, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x20, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x1A, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 0x10, 0, 0.0f},
    {1, 10, 0x1B, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x1B, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x10, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x1B, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x10, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x1B, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 8, 0, 0.0f},
    {1, 10, 0x1C, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x1C, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 8, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x1C, 0, 0, 0.0f},
    {0, 0, 1, 1, 8, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x1C, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 4, 0, 0.0f},
    {1, 10, 0x1D, 0, 4, 0, 1e+01f},
    {1, 1, 0, 5, 3, 0, 0.0f},
    {4, 14, 0x1D, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 4, 0, 0.0f},
    {4, 20, 1, 0, 1, 0, 0.0f},
    {0, 5, 0, 0x1D, 0, 0, 0.0f},
    {0, 0, 1, 1, 4, 0, 0.0f},
    {4, 20, 1, 0, -1, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 0x1D, 0, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x1B, 0, 2, 3, 0.0f},
    {0, 0, 1, 0, 0x10, 0, 0.0f},
    {4, 14, 0x1B, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x10, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x1C, 0, 2, 3, 0.0f},
    {0, 0, 1, 0, 8, 0, 0.0f},
    {4, 14, 0x1C, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 8, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x1D, 0, 2, 3, 0.0f},
    {0, 0, 1, 0, 4, 0, 0.0f},
    {4, 14, 0x1D, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 4, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x17, 0, 2, 9, 0.0f},
    {0, 0, 1, 0, 0x100, 0, 0.0f},
    {4, 14, 0x17, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x100, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x18, 0, 2, 9, 0.0f},
    {0, 0, 1, 0, 0x80, 0, 0.0f},
    {4, 14, 0x18, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x80, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x19, 0, 2, 9, 0.0f},
    {0, 0, 1, 0, 0x40, 0, 0.0f},
    {4, 14, 0x19, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x40, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x1A, 0, 2, 9, 0.0f},
    {0, 0, 1, 0, 0x20, 0, 0.0f},
    {4, 14, 0x1A, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x20, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x13, 0, 2, 0xF, 0.0f},
    {0, 0, 1, 0, 0x1000, 0, 0.0f},
    {4, 14, 0x13, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x1000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x14, 0, 2, 0xF, 0.0f},
    {0, 0, 1, 0, 0x800, 0, 0.0f},
    {4, 14, 0x14, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x800, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x15, 0, 2, 0xF, 0.0f},
    {0, 0, 1, 0, 0x400, 0, 0.0f},
    {4, 14, 0x15, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x400, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x16, 0, 2, 0xF, 0.0f},
    {0, 0, 1, 0, 0x200, 0, 0.0f},
    {4, 14, 0x16, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x200, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0xF, 0, 2, 0x15, 0.0f},
    {0, 0, 1, 0, 0x10000, 0, 0.0f},
    {4, 14, 0xF, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x10000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x10, 0, 2, 0x15, 0.0f},
    {0, 0, 1, 0, 0x8000, 0, 0.0f},
    {4, 14, 0x10, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x8000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x11, 0, 2, 0x15, 0.0f},
    {0, 0, 1, 0, 0x4000, 0, 0.0f},
    {4, 14, 0x11, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x4000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0x12, 0, 2, 0x15, 0.0f},
    {0, 0, 1, 0, 0x2000, 0, 0.0f},
    {4, 14, 0x12, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x2000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0xD, 0, 2, 0x1B, 0.0f},
    {0, 0, 1, 0, 0x40000, 0, 0.0f},
    {4, 14, 0xD, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x40000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0xE, 0, 2, 0x1B, 0.0f},
    {0, 0, 1, 0, 0x20000, 0, 0.0f},
    {4, 14, 0xE, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x20000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 9, 0, 2, 0x21, 0.0f},
    {0, 0, 1, 0, 0x400000, 0, 0.0f},
    {4, 14, 9, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x400000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0xA, 0, 2, 0x21, 0.0f},
    {0, 0, 1, 0, 0x200000, 0, 0.0f},
    {4, 14, 0xA, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x200000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0xB, 0, 2, 0x21, 0.0f},
    {0, 0, 1, 0, 0x100000, 0, 0.0f},
    {4, 14, 0xB, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x100000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 0xC, 0, 2, 0x21, 0.0f},
    {0, 0, 1, 0, 0x80000, 0, 0.0f},
    {4, 14, 0xC, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x80000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 7, 0, 2, 0x2B, 0.0f},
    {0, 0, 1, 0, 0x1000000, 0, 0.0f},
    {4, 14, 7, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x1000000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 8, 0, 2, 0x2B, 0.0f},
    {0, 0, 1, 0, 0x800000, 0, 0.0f},
    {4, 14, 8, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x800000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 5, 0, 2, 0x34, 0.0f},
    {0, 0, 1, 0, 0x4000000, 0, 0.0f},
    {4, 14, 5, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x4000000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 6, 0, 2, 0x34, 0.0f},
    {0, 0, 1, 0, 0x2000000, 0, 0.0f},
    {4, 14, 6, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x2000000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 2, 0, 2, 0x37, 0.0f},
    {0, 0, 1, 0, 0x20000000, 0, 0.0f},
    {4, 14, 2, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x20000000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 3, 0, 2, 0x37, 0.0f},
    {0, 0, 1, 0, 0x10000000, 0, 0.0f},
    {4, 14, 3, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x10000000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {0, 11, 4, 0, 2, 0x37, 0.0f},
    {0, 0, 1, 0, 0x8000000, 0, 0.0f},
    {4, 14, 4, 0x12, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x8000000, 0, 0.0f},
    {4, 20, 1, 0, 5, 0, 0.0f},
    {0, 11, 1, 0, 2, 0x31, 0.0f},
    {4, 9, 1, 3, 0x40, 0, 0.0f},
#if VERSION != VERSION_PAL
    {1, 11, 1, 0, 2, 0x31, 0.0f},
    {1, 11, 1, 0, 4, 0x33, 0.1f},
    {4, 8, 1, 9, 1, 0, 1e+04f},
#endif
    {0, 11, 2, 0, 2, 4, 0.0f},
    {4, 9, 2, 3, 0x40, 0, 0.0f},
    {0, 11, 3, 0, 2, 4, 0.0f},
    {4, 9, 3, 3, 0x40, 0, 0.0f},
    {0, 11, 4, 0, 2, 4, 0.0f},
    {4, 9, 4, 3, 0x40, 0, 0.0f},
    {0, 11, 5, 0, 2, 4, 0.0f},
    {4, 9, 5, 3, 0x40, 0, 0.0f},
    {0, 11, 6, 0, 2, 4, 0.0f},
    {4, 9, 6, 3, 0x40, 0, 0.0f},
    {0, 11, 7, 0, 2, 4, 0.0f},
    {4, 9, 7, 3, 0x40, 0, 0.0f},
    {0, 11, 8, 0, 2, 4, 0.0f},
    {4, 9, 8, 3, 0x40, 0, 0.0f},
    {0, 11, 9, 0, 2, 4, 0.0f},
    {4, 9, 9, 3, 0x40, 0, 0.0f},
    {0, 11, 0xA, 0, 2, 4, 0.0f},
    {4, 9, 0xA, 3, 0x40, 0, 0.0f},
    {0, 11, 0xB, 0, 2, 4, 0.0f},
    {4, 9, 0xB, 3, 0x40, 0, 0.0f},
    {0, 11, 0xC, 0, 2, 4, 0.0f},
    {4, 9, 0xC, 3, 0x40, 0, 0.0f},
    {0, 11, 0xD, 0, 2, 4, 0.0f},
    {4, 9, 0xD, 3, 0x40, 0, 0.0f},
    {0, 11, 0xE, 0, 2, 4, 0.0f},
    {4, 9, 0xE, 3, 0x40, 0, 0.0f},
    {0, 11, 0xF, 0, 2, 4, 0.0f},
    {4, 9, 0xF, 3, 0x40, 0, 0.0f},
    {0, 11, 0x10, 0, 2, 4, 0.0f},
    {4, 9, 0x10, 3, 0x40, 0, 0.0f},
    {0, 11, 0x11, 0, 2, 4, 0.0f},
    {4, 9, 0x11, 3, 0x40, 0, 0.0f},
    {0, 11, 0x12, 0, 2, 4, 0.0f},
    {4, 9, 0x12, 3, 0x40, 0, 0.0f},
    {0, 11, 0x13, 0, 2, 4, 0.0f},
    {4, 9, 0x13, 3, 0x40, 0, 0.0f},
    {0, 11, 0x14, 0, 2, 4, 0.0f},
    {4, 9, 0x14, 3, 0x40, 0, 0.0f},
    {0, 11, 0x15, 0, 2, 4, 0.0f},
    {4, 9, 0x15, 3, 0x40, 0, 0.0f},
    {0, 11, 0x16, 0, 2, 4, 0.0f},
    {4, 9, 0x16, 3, 0x40, 0, 0.0f},
    {0, 11, 0x17, 0, 2, 4, 0.0f},
    {4, 9, 0x17, 3, 0x40, 0, 0.0f},
    {0, 11, 0x18, 0, 2, 4, 0.0f},
    {4, 9, 0x18, 3, 0x40, 0, 0.0f},
    {0, 11, 0x19, 0, 2, 4, 0.0f},
    {4, 9, 0x19, 3, 0x40, 0, 0.0f},
    {0, 11, 0x1A, 0, 2, 4, 0.0f},
    {4, 9, 0x1A, 3, 0x40, 0, 0.0f},
    {0, 11, 0x1B, 0, 2, 4, 0.0f},
    {4, 9, 0x1B, 3, 0x40, 0, 0.0f},
    {0, 11, 0x1C, 0, 2, 4, 0.0f},
    {4, 9, 0x1C, 3, 0x40, 0, 0.0f},
    {0, 11, 0x1D, 0, 2, 4, 0.0f},
    {4, 9, 0x1D, 3, 0x40, 0, 0.0f},
    {0, 13, 2, 1, 0x80, 0, 0.0f},
    {4, 9, 2, 3, 0x8000000, 0, 0.0f},
    {0, 13, 3, 1, 0x80, 0, 0.0f},
    {4, 9, 3, 3, 0x8000000, 0, 0.0f},
    {0, 13, 4, 1, 0x80, 0, 0.0f},
    {4, 9, 4, 3, 0x8000000, 0, 0.0f},
    {0, 13, 5, 1, 0x80, 0, 0.0f},
    {4, 9, 5, 3, 0x8000000, 0, 0.0f},
    {0, 13, 6, 1, 0x80, 0, 0.0f},
    {4, 9, 6, 3, 0x8000000, 0, 0.0f},
    {0, 13, 7, 1, 0x80, 0, 0.0f},
    {4, 9, 7, 3, 0x8000000, 0, 0.0f},
    {0, 13, 8, 1, 0x80, 0, 0.0f},
    {4, 9, 8, 3, 0x8000000, 0, 0.0f},
    {0, 13, 9, 1, 0x80, 0, 0.0f},
    {4, 9, 9, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0xA, 1, 0x80, 0, 0.0f},
    {4, 9, 0xA, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0xB, 1, 0x80, 0, 0.0f},
    {4, 9, 0xB, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0xC, 1, 0x80, 0, 0.0f},
    {4, 9, 0xC, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0xD, 1, 0x80, 0, 0.0f},
    {4, 9, 0xD, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0xE, 1, 0x80, 0, 0.0f},
    {4, 9, 0xE, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0xF, 1, 0x80, 0, 0.0f},
    {4, 9, 0xF, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x10, 1, 0x80, 0, 0.0f},
    {4, 9, 0x10, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x11, 1, 0x80, 0, 0.0f},
    {4, 9, 0x11, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x12, 1, 0x80, 0, 0.0f},
    {4, 9, 0x12, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x13, 1, 0x80, 0, 0.0f},
    {4, 9, 0x13, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x14, 1, 0x80, 0, 0.0f},
    {4, 9, 0x14, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x15, 1, 0x80, 0, 0.0f},
    {4, 9, 0x15, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x16, 1, 0x80, 0, 0.0f},
    {4, 9, 0x16, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x17, 1, 0x80, 0, 0.0f},
    {4, 9, 0x17, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x18, 1, 0x80, 0, 0.0f},
    {4, 9, 0x18, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x19, 1, 0x80, 0, 0.0f},
    {4, 9, 0x19, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x1A, 1, 0x80, 0, 0.0f},
    {4, 9, 0x1A, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x1B, 1, 0x80, 0, 0.0f},
    {4, 9, 0x1B, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x1C, 1, 0x80, 0, 0.0f},
    {4, 9, 0x1C, 3, 0x8000000, 0, 0.0f},
    {0, 13, 0x1D, 1, 0x80, 0, 0.0f},
    {4, 9, 0x1D, 3, 0x8000000, 0, 0.0f},
    {0, 5, 0, 2, 0, 0, 0.0f},
    {0, 5, 0, 3, 0, 0, 0.0f},
    {0, 5, 0, 4, 0, 0, 0.0f},
    {0, 5, 0, 5, 0, 0, 0.0f},
    {0, 5, 0, 6, 0, 0, 0.0f},
    {0, 5, 0, 7, 0, 0, 0.0f},
    {0, 5, 0, 8, 0, 0, 0.0f},
    {0, 5, 0, 9, 0, 0, 0.0f},
    {0, 5, 0, 0xA, 0, 0, 0.0f},
    {0, 5, 0, 0xB, 0, 0, 0.0f},
    {0, 5, 0, 0xC, 0, 0, 0.0f},
    {0, 5, 0, 0xD, 0, 0, 0.0f},
    {0, 5, 0, 0xE, 0, 0, 0.0f},
    {0, 5, 0, 0xF, 0, 0, 0.0f},
    {0, 5, 0, 0x10, 0, 0, 0.0f},
    {0, 5, 0, 0x11, 0, 0, 0.0f},
    {0, 5, 0, 0x12, 0, 0, 0.0f},
    {0, 5, 0, 0x13, 0, 0, 0.0f},
    {0, 5, 0, 0x14, 0, 0, 0.0f},
    {0, 5, 0, 0x15, 0, 0, 0.0f},
    {0, 5, 0, 0x16, 0, 0, 0.0f},
    {0, 5, 0, 0x17, 0, 0, 0.0f},
    {0, 5, 0, 0x18, 0, 0, 0.0f},
    {0, 5, 0, 0x19, 0, 0, 0.0f},
    {0, 5, 0, 0x1A, 0, 0, 0.0f},
    {0, 5, 0, 0x1B, 0, 0, 0.0f},
    {0, 5, 0, 0x1C, 0, 0, 0.0f},
    {0, 5, 0, 0x1D, 0, 0, 0.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 14, 1, 0x13, 0, 0, 0.0f},
    {0, 11, 1, 0, 2, 0x58, 0.0f},
    {0, 12, 1, 1, 4, 0, 2.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 14, 0x62, 0x12, 0, 0, 0.0f},
    {4, 14, 1, 0x13, 0, 0, 0.0f},
    {0, 0, 1, 1, 0x40000000, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 8, 1, 9, 1, 0, 3e+02f},
    {0, 0, 1, 1, 0x40000000, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 8, 1, 9, 1, 0, 4.5e+02f},
    {0, 0, 1, 1, 0x40000000, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 8, 1, 9, 1, 0, 6e+02f},
    {0, 5, 0, 1, 0, 0, 0.0f},
    {4, 14, 0x62, 0x13, 0, 0, 0.0f},
    {0, 11, 1, 2, 3, 0x64, 1.0f},
    {4, 14, 1, 1, 0, 0, 0.0f},
    {0, 11, 2, 2, 3, 0x64, 1.0f},
    {4, 14, 2, 1, 0, 0, 0.0f},
    {0, 11, 3, 2, 3, 0x64, 1.0f},
    {4, 14, 3, 1, 0, 0, 0.0f},
    {0, 11, 4, 2, 3, 0x64, 1.0f},
    {4, 14, 4, 1, 0, 0, 0.0f},
    {0, 11, 5, 2, 3, 0x64, 1.0f},
    {4, 14, 5, 1, 0, 0, 0.0f},
    {0, 11, 6, 2, 3, 0x64, 1.0f},
    {4, 14, 6, 1, 0, 0, 0.0f},
    {0, 11, 7, 2, 3, 0x64, 1.0f},
    {4, 14, 7, 1, 0, 0, 0.0f},
    {0, 11, 8, 2, 3, 0x64, 1.0f},
    {4, 14, 8, 1, 0, 0, 0.0f},
    {0, 11, 9, 2, 3, 0x64, 1.0f},
    {4, 14, 9, 1, 0, 0, 0.0f},
    {0, 11, 0xA, 2, 3, 0x64, 1.0f},
    {4, 14, 0xA, 1, 0, 0, 0.0f},
    {0, 11, 0xB, 2, 3, 0x64, 1.0f},
    {4, 14, 0xB, 1, 0, 0, 0.0f},
    {0, 11, 0xC, 2, 3, 0x64, 1.0f},
    {4, 14, 0xC, 1, 0, 0, 0.0f},
    {0, 11, 0xD, 2, 3, 0x64, 1.0f},
    {4, 14, 0xD, 1, 0, 0, 0.0f},
    {0, 11, 0xE, 2, 3, 0x64, 1.0f},
    {4, 14, 0xE, 1, 0, 0, 0.0f},
    {0, 11, 0xF, 2, 3, 0x64, 1.0f},
    {4, 14, 0xF, 1, 0, 0, 0.0f},
    {0, 11, 0x10, 2, 3, 0x64, 1.0f},
    {4, 14, 0x10, 1, 0, 0, 0.0f},
    {0, 11, 0x11, 2, 3, 0x64, 1.0f},
    {4, 14, 0x11, 1, 0, 0, 0.0f},
    {0, 11, 0x12, 2, 3, 0x64, 1.0f},
    {4, 14, 0x12, 1, 0, 0, 0.0f},
    {0, 11, 0x13, 2, 3, 0x64, 1.0f},
    {4, 14, 0x13, 1, 0, 0, 0.0f},
    {0, 11, 0x14, 2, 3, 0x64, 1.0f},
    {4, 14, 0x14, 1, 0, 0, 0.0f},
    {0, 11, 0x15, 2, 3, 0x64, 1.0f},
    {4, 14, 0x15, 1, 0, 0, 0.0f},
    {0, 11, 0x16, 2, 3, 0x64, 1.0f},
    {4, 14, 0x16, 1, 0, 0, 0.0f},
    {0, 11, 0x17, 2, 3, 0x64, 1.0f},
    {4, 14, 0x17, 1, 0, 0, 0.0f},
    {0, 11, 0x18, 2, 3, 0x64, 1.0f},
    {4, 14, 0x18, 1, 0, 0, 0.0f},
    {0, 11, 0x19, 2, 3, 0x64, 1.0f},
    {4, 14, 0x19, 1, 0, 0, 0.0f},
    {0, 11, 0x1A, 2, 3, 0x64, 1.0f},
    {4, 14, 0x1A, 1, 0, 0, 0.0f},
    {0, 11, 0x1B, 2, 3, 0x64, 1.0f},
    {4, 14, 0x1B, 1, 0, 0, 0.0f},
    {0, 11, 0x1C, 2, 3, 0x64, 1.0f},
    {4, 14, 0x1C, 1, 0, 0, 0.0f},
    {0, 11, 0x1D, 2, 3, 0x64, 1.0f},
    {4, 14, 0x1D, 1, 0, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 4, 0, 0, 0, 0, 0.0f},
    {0, 5, 0, 1, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 14, 0, -99, 1, 0, 0.0f},
    {4, 14, 0, 2, 0, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {4, 19, 0, 4, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 14, 0, -99, 1, 0, 0.0f},
    {4, 14, 0, 1, 0, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 7, 8, 2, 0x1A5E0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

/* three positions and a speed for the triggers below, passed by address */
#if VERSION == VERSION_JPN
f32 story_mode_chapter5_anim_time_offsets[4] = {5.0f, 0.0f, -5.0f, 0.2f};
#else
f32 story_mode_chapter5_anim_time_offsets[4] = {4.25f, -0.75f, -5.75f, 0.2f};
#endif

StoryTrigger story_mode_chapter5_config_triggers[27] = {
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 1, 4, 0x32, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 1, 4, 0x2D, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 1, 4, 0x28, 0, 0, 0.0f},
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x29, 0, 0, 0.0f},
    {4, 1, 2, 1, 0, 0, 0.0f},
    {4, 1, 3, 1, 0, 0, 0.0f},
    {4, 1, 5, 0, 0, 0, 0.0f},
    {4, 1, 6, 0x40110, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, -1, 0, 0, 0.0f},
    {4, 15, 1, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter5_setup_triggers[9] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0x622, 0x320, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 17, 5, (intptr_t)&story_mode_chapter5_anim_time_offsets[0], 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 17, 5, (intptr_t)&story_mode_chapter5_anim_time_offsets[1], 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 17, 5, (intptr_t)&story_mode_chapter5_anim_time_offsets[2], 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter5_start_triggers[6] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {4, 8, 0, 1, 1, 0, -1e+07f},
    {4, 8, 0, 2, 1, 0, -1e+07f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter5_race_triggers[VERSION_SELECT(99, 99, 93)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x4000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x1000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x200000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x1000, 0, 0.0f},
    {4, 17, 2, 0, 0, 0, 0.0f},
    {4, 17, 3, 0, 0, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {4, 0, 0, 2, 0x96, 0, 0.0f},
    {1, 8, 1, 5, -1, 0, 0.0f},
    {4, 0, 0, 1, 0x16, 0, 0.0f},
    {4, 0, 0, 2, 0x96, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x800, 0, 0.0f},
    {4, 22, 0, -1458961152, 0, 0, 0.0f},
    {4, 17, 0, 1, 0, 0, 0.0f},
    {4, 17, 4, 1, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 8, 1, 5, -1, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 3e+01f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 8, 1, 5, -1, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 25.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 8, 1, 5, -1, 0, 0.0f},
    {4, 8, 0, 9, 2, 0, 2e+01f},
    {1, 7, 1, 0, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x800, 0, 0.0f},
    {0, 0, 1, 0, 2, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 7, 8, 3, 0xBB8, 0, 0.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 0, 0, 3, 0x3C, 0, 0.0f},
    {0, 0, 1, 0, 2, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {0, 7, 8, 3, 0xA8C, 0, 0.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 0, 0, 3, 0x3C, 0, 0.0f},
    {0, 0, 1, 0, 2, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {0, 7, 8, 3, 0x960, 0, 0.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 0, 0, 3, 0x3C, 0, 0.0f},
    {0, 7, 3, 0, 0x3C, 0, 0.0f},
    {4, 8, 0, 1, 1, 0, 0.0f},
    {4, 8, 0, 2, 1, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 8, 0, 9, 2, 0, -999.0f},
    {4, 23, 3, 0, 0, 0, 0.0055555557f},
#endif
    {1, 0, 1, 1, 0x40000000, 0, 0.0f},
    {4, 17, 5, (intptr_t)&story_mode_chapter5_anim_time_offsets[3], 0, 0, 0.0f},
    {0, 7, 3, 0, VERSION_SELECT(0, 0, 0x3C), 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x80, 0, 0.0f},
    {4, 16, 0, 0, 0, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 2, 0, 0.0f},
    {4, 21, 4, 1, 1, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {4, 14, 0, -99, 1, 0, 0.0f},
    {4, 14, 0, 2, 0, 0, 0.0f},
    {4, 19, 0, 4, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.05f},
#if VERSION != VERSION_JPN
    {4, 0, 2, 3, 1, 0, 0.0f},
#endif
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {1, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x80, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter6_config_triggers[55] = {
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 17, 4, 0x2BC, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 17, 4, 0x2EE, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 17, 4, 0x320, 0, 0, 0.0f},
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x2A, 0, 0, 0.0f},
    {4, 1, 2, 1, 0, 0, 0.0f},
    {4, 1, 3, 0x1E, 0, 0, 0.0f},
    {4, 1, 6, 0x110, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 0, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 5, 3, 1, 0x10, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, -1, 0, 0, 0.0f},
    {4, 15, 1, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter6_setup_triggers[62] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0x1C2, 0x384, 0, 0.0f},
    {4, 9, 0x62, 3, 0x20000000, 0, 0.0f},
    {4, 13, 1, 0xC1C, 0, 0, -0.4f},
    {4, 13, 2, 0xC4E, 0, 0, 0.0f},
    {4, 13, 3, 0xC80, 0, 0, 0.0f},
    {4, 13, 4, 0xCB2, 0, 0, 0.0f},
    {4, 13, 5, 0xCE4, 0, 0, 0.0f},
    {4, 13, 6, 0x1018, 0, 0, -0.4f},
    {4, 13, 7, 0x1018, 0, 0, 0.0f},
    {4, 13, 8, 0x1018, 0, 0, 0.4f},
    {4, 13, 9, 0x1022, 0, 0, -0.2f},
    {4, 13, 0xA, 0x1022, 0, 0, 0.2f},
    {4, 13, 0xB, 0x14B4, 0, 0, 0.0f},
    {4, 13, 0xC, 0x14DC, 0, 0, 0.0f},
    {4, 13, 0xD, 0x1504, 0, 0, 0.0f},
    {4, 13, 0xE, 0x157C, 0, 0, 0.0f},
    {4, 13, 0xF, 0x15A4, 0, 0, 0.0f},
    {4, 13, 0x10, 0x15CC, 0, 0, 0.0f},
    {4, 13, 0x11, 0x1031, 0, 0, -0.4f},
    {4, 13, 0x12, 0x102C, 0, 0, 0.0f},
    {4, 13, 0x13, 0x1031, 0, 0, 0.4f},
    {4, 13, 0x14, 0x1036, 0, 0, -0.4f},
    {4, 13, 0x15, 0x103B, 0, 0, 0.0f},
    {4, 13, 0x16, 0x1036, 0, 0, 0.4f},
    {4, 13, 0x17, 0x1978, 0, 0, 0.0f},
    {4, 13, 0x18, 0x19A0, 0, 0, 0.0f},
    {4, 13, 0x19, 0x19C8, 0, 0, 0.0f},
    {4, 13, 0x1A, 0x1040, 0, 0, -0.3f},
    {4, 13, 0x1B, 0x1045, 0, 0, -0.1f},
    {4, 13, 0x1C, 0x1040, 0, 0, 0.1f},
    {4, 13, 0x1D, 0x1045, 0, 0, 0.3f},
    {4, 11, 1, -255, 0, 0, 0.0f},
    {4, 11, 2, -255, 0, 0, 0.0f},
    {4, 11, 3, -16711935, 0, 0, 0.0f},
    {4, 11, 4, -16711935, 0, 0, 0.0f},
    {4, 11, 5, -16711935, 0, 0, 0.0f},
    {4, 11, 6, 0xFF01, 0, 0, 0.0f},
    {4, 11, 7, 0xFF0001, 0, 0, 0.0f},
    {4, 11, 8, -16777215, 0, 0, 0.0f},
    {4, 11, 9, -16711935, 0, 0, 0.0f},
    {4, 11, 0xA, -65535, 0, 0, 0.0f},
    {4, 11, 0xB, -65535, 0, 0, 0.0f},
    {4, 11, 0xC, -65535, 0, 0, 0.0f},
    {4, 11, 0xD, -65535, 0, 0, 0.0f},
    {4, 11, 0xE, 0xFFFF01, 0, 0, 0.0f},
    {4, 11, 0xF, 0xFFFF01, 0, 0, 0.0f},
    {4, 11, 0x10, 0xFFFF01, 0, 0, 0.0f},
    {4, 11, 0x11, -16711935, 0, 0, 0.0f},
    {4, 11, 0x12, 0xFF0001, 0, 0, 0.0f},
    {4, 11, 0x13, -16777215, 0, 0, 0.0f},
    {4, 11, 0x14, 0xFF01, 0, 0, 0.0f},
    {4, 11, 0x15, -65535, 0, 0, 0.0f},
    {4, 11, 0x16, 0xFFFF01, 0, 0, 0.0f},
    {4, 11, 0x17, -255, 0, 0, 0.0f},
    {4, 11, 0x18, -255, 0, 0, 0.0f},
    {4, 11, 0x19, -255, 0, 0, 0.0f},
    {4, 11, 0x1A, 0xFFFF01, 0, 0, 0.0f},
    {4, 11, 0x1B, -16711935, 0, 0, 0.0f},
    {4, 11, 0x1C, -65535, 0, 0, 0.0f},
    {4, 11, 0x1D, -16711935, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter6_start_triggers[5] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {4, 9, 0, 4, 0x8000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter6_race_triggers[VERSION_SELECT(468, 468, 465)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x3D620000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x3010, 0, 0.0f},
    {4, 0, 0, 1, 0x1E, 0, 0.0f},
    {4, 17, 1, 0, 0, 0, 0.0f},
    {4, 17, 2, 0, 0, 0, 0.0f},
    {4, 17, 3, 0, 0, 0, 0.0f},
    {4, 14, 0x62, 0x18, 0, 0, 0.0f},
    {4, 8, 0x62, 2, 1, 0, 0.01f},
    {4, 8, 0x62, 1, 1, 0, 0.4f},
    {4, 8, 0x62, 8, 1, 0, 0.03f},
    {4, 8, 0x62, 7, 1, 0, 1.8e+02f},
    {4, 8, 0x62, 0, 1, 0, 2e+03f},
    {4, 8, 0x62, 9, 1, 0, 1e+04f},
    {4, 0, 0, 3, 0x1E, 0, 0.0f},
    {4, 14, 1, 0x18, 0, 0, 0.0f},
    {4, 14, 2, 0x14, 0, 0, 0.0f},
    {4, 14, 3, 0x14, 0, 0, 0.0f},
    {4, 14, 4, 0x14, 0, 0, 0.0f},
    {4, 14, 5, 0x14, 0, 0, 0.0f},
    {4, 14, 0xB, 0x14, 0, 0, 0.0f},
    {4, 14, 0xC, 0x14, 0, 0, 0.0f},
    {4, 14, 0xD, 0x14, 0, 0, 0.0f},
    {4, 14, 0xE, 0x14, 0, 0, 0.0f},
    {4, 14, 0xF, 0x14, 0, 0, 0.0f},
    {4, 14, 0x10, 0x14, 0, 0, 0.0f},
    {4, 14, 0x17, 0x14, 0, 0, 0.0f},
    {4, 14, 0x18, 0x14, 0, 0, 0.0f},
    {4, 14, 0x19, 0x14, 0, 0, 0.0f},
    {4, 14, 6, 0x15, 0, 0, 0.0f},
    {4, 14, 7, 0x15, 0, 0, 0.0f},
    {4, 14, 8, 0x15, 0, 0, 0.0f},
    {4, 14, 9, 0x15, 0, 0, 0.0f},
    {4, 14, 0xA, 0x15, 0, 0, 0.0f},
    {4, 14, 0x11, 0x15, 0, 0, 0.0f},
    {4, 14, 0x12, 0x15, 0, 0, 0.0f},
    {4, 14, 0x13, 0x15, 0, 0, 0.0f},
    {4, 14, 0x14, 0x15, 0, 0, 0.0f},
    {4, 14, 0x15, 0x15, 0, 0, 0.0f},
    {4, 14, 0x16, 0x15, 0, 0, 0.0f},
    {4, 14, 0x1A, 0x15, 0, 0, 0.0f},
    {4, 14, 0x1B, 0x15, 0, 0, 0.0f},
    {4, 14, 0x1C, 0x15, 0, 0, 0.0f},
    {4, 14, 0x1D, 0x15, 0, 0, 0.0f},
    {1, 7, 1, 0, 0xA, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10, 0, 0.0f},
    {1, 7, 1, 0, 1, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x10, 0, 0.0f},
    {4, 0, 0, 1, 0x1E, 0, 0.0f},
    {0, 2, 0, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x10, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10, 0, 0.0f},
    {4, 0, 0, 1, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 14, 6, 0x18, 0, 0, 0.0f},
    {4, 14, 8, 0x18, 0, 0, 0.0f},
    {4, 14, 0x11, 0x18, 0, 0, 0.0f},
    {4, 14, 0x14, 0x18, 0, 0, 0.0f},
    {0, 11, 1, 2, 2, 0xDC, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 1, 0x18, 0, 0, 0.0f},
    {0, 11, 2, 2, 2, 0xDE, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 2, 0x18, 0, 0, 0.0f},
    {0, 11, 3, 2, 2, 0xE0, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 3, 0x18, 0, 0, 0.0f},
    {0, 11, 4, 2, 2, 0xE2, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 4, 0x18, 0, 0, 0.0f},
    {0, 11, 5, 2, 2, 0xE4, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 5, 0x18, 0, 0, 0.0f},
    {0, 11, 6, 2, 2, 0xFA, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 6, 0x18, 0, 0, 0.0f},
    {0, 11, 7, 2, 2, 0xFA, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 7, 0x18, 0, 0, 0.0f},
    {0, 11, 8, 2, 2, 0xFB, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 8, 0x18, 0, 0, 0.0f},
    {0, 11, 9, 2, 2, 0xFB, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 9, 0x18, 0, 0, 0.0f},
    {0, 11, 0xA, 2, 2, 0xFC, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0xA, 0x18, 0, 0, 0.0f},
    {0, 11, 0x11, 2, 2, 0xFC, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x11, 0x18, 0, 0, 0.0f},
    {0, 11, 0x12, 2, 2, 0xFD, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x12, 0x18, 0, 0, 0.0f},
    {0, 11, 0x13, 2, 2, 0xFD, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x13, 0x18, 0, 0, 0.0f},
    {0, 11, 0x14, 2, 2, 0xFE, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x14, 0x18, 0, 0, 0.0f},
    {0, 11, 0x15, 2, 2, 0xFE, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x15, 0x18, 0, 0, 0.0f},
    {0, 11, 0x16, 2, 2, 0xFF, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x16, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1A, 2, 2, 0xFF, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x1A, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1B, 2, 2, 0x100, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x1B, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1C, 2, 2, 0x100, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x1C, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1D, 2, 2, 0x101, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x1D, 0x18, 0, 0, 0.0f},
    {0, 11, 0xB, 2, 2, 0xE6, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0xB, 0x18, 0, 0, 0.0f},
    {0, 11, 0xC, 2, 2, 0xE8, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0xC, 0x18, 0, 0, 0.0f},
    {0, 11, 0xD, 2, 2, 0xEA, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0xD, 0x18, 0, 0, 0.0f},
    {0, 11, 0xE, 2, 2, 0xEC, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0xE, 0x18, 0, 0, 0.0f},
    {0, 11, 0xF, 2, 2, 0xEE, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0xF, 0x18, 0, 0, 0.0f},
    {0, 11, 0x10, 2, 2, 0xF0, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x10, 0x18, 0, 0, 0.0f},
    {0, 11, 0x17, 2, 2, 0xF2, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x17, 0x18, 0, 0, 0.0f},
    {0, 11, 0x18, 2, 2, 0xF4, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x18, 0x18, 0, 0, 0.0f},
    {0, 11, 0x19, 2, 2, 0xF6, 0.0f},
    {0, 11, 0, 0, 5, 0x118, 0.0f},
    {4, 14, 0x19, 0x18, 0, 0, 0.0f},
    {0, 11, 1, 2, 2, 0x190, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 1, 0x18, 0, 0, 0.0f},
    {0, 11, 2, 2, 2, 0x190, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 2, 0x18, 0, 0, 0.0f},
    {0, 11, 3, 2, 2, 0x191, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 3, 0x18, 0, 0, 0.0f},
    {0, 11, 4, 2, 2, 0x191, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 4, 0x18, 0, 0, 0.0f},
    {0, 11, 5, 2, 2, 0x192, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 5, 0x18, 0, 0, 0.0f},
    {0, 11, 0xB, 2, 2, 0x192, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0xB, 0x18, 0, 0, 0.0f},
    {0, 11, 0xC, 2, 2, 0x193, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0xC, 0x18, 0, 0, 0.0f},
    {0, 11, 0xD, 2, 2, 0x193, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0xD, 0x18, 0, 0, 0.0f},
    {0, 11, 0xE, 2, 2, 0x194, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0xE, 0x18, 0, 0, 0.0f},
    {0, 11, 0xF, 2, 2, 0x194, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0xF, 0x18, 0, 0, 0.0f},
    {0, 11, 0x10, 2, 2, 0x195, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0x10, 0x18, 0, 0, 0.0f},
    {0, 11, 0x17, 2, 2, 0x195, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0x17, 0x18, 0, 0, 0.0f},
    {0, 11, 0x18, 2, 2, 0x196, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0x18, 0x18, 0, 0, 0.0f},
    {0, 11, 0x19, 2, 2, 0x196, 0.0f},
    {0, 11, 0, 0, 5, 0x1B8, 0.0f},
    {4, 14, 0x19, 0x18, 0, 0, 0.0f},
    {0, 11, 1, 2, 2, 0x23B, 0.0f},
    {4, 14, 1, 0x18, 0, 0, 0.0f},
    {0, 11, 2, 2, 2, 0x23B, 0.0f},
    {4, 14, 2, 0x18, 0, 0, 0.0f},
    {0, 11, 3, 2, 2, 0x23B, 0.0f},
    {4, 14, 3, 0x18, 0, 0, 0.0f},
    {0, 11, 4, 2, 2, 0x23B, 0.0f},
    {4, 14, 4, 0x18, 0, 0, 0.0f},
    {0, 11, 5, 2, 2, 0x23B, 0.0f},
    {4, 14, 5, 0x18, 0, 0, 0.0f},
    {0, 11, 6, 2, 2, 0x23B, 0.0f},
    {4, 14, 6, 0x18, 0, 0, 0.0f},
    {0, 11, 7, 2, 2, 0x23B, 0.0f},
    {4, 14, 7, 0x18, 0, 0, 0.0f},
    {0, 11, 8, 2, 2, 0x23B, 0.0f},
    {4, 14, 8, 0x18, 0, 0, 0.0f},
    {0, 11, 9, 2, 2, 0x23B, 0.0f},
    {4, 14, 9, 0x18, 0, 0, 0.0f},
    {0, 11, 0xA, 2, 2, 0x23B, 0.0f},
    {4, 14, 0xA, 0x18, 0, 0, 0.0f},
    {0, 11, 0xB, 2, 2, 0x23B, 0.0f},
    {4, 14, 0xB, 0x18, 0, 0, 0.0f},
    {0, 11, 0xC, 2, 2, 0x23B, 0.0f},
    {4, 14, 0xC, 0x18, 0, 0, 0.0f},
    {0, 11, 0xD, 2, 2, 0x23B, 0.0f},
    {4, 14, 0xD, 0x18, 0, 0, 0.0f},
    {0, 11, 0xE, 2, 2, 0x23B, 0.0f},
    {4, 14, 0xE, 0x18, 0, 0, 0.0f},
    {0, 11, 0xF, 2, 2, 0x23B, 0.0f},
    {4, 14, 0xF, 0x18, 0, 0, 0.0f},
    {0, 11, 0x10, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x10, 0x18, 0, 0, 0.0f},
    {0, 11, 0x11, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x11, 0x18, 0, 0, 0.0f},
    {0, 11, 0x12, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x12, 0x18, 0, 0, 0.0f},
    {0, 11, 0x13, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x13, 0x18, 0, 0, 0.0f},
    {0, 11, 0x14, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x14, 0x18, 0, 0, 0.0f},
    {0, 11, 0x15, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x15, 0x18, 0, 0, 0.0f},
    {0, 11, 0x16, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x16, 0x18, 0, 0, 0.0f},
    {0, 11, 0x17, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x17, 0x18, 0, 0, 0.0f},
    {0, 11, 0x18, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x18, 0x18, 0, 0, 0.0f},
    {0, 11, 0x19, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x19, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1A, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x1A, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1B, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x1B, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1C, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x1C, 0x18, 0, 0, 0.0f},
    {0, 11, 0x1D, 2, 2, 0x23B, 0.0f},
    {4, 14, 0x1D, 0x18, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 11, 0, 2, 2, 0x118, 0.0f},
    {4, 13, 1, 0x620C, 0, 0, -0.4f},
    {4, 14, 1, 0x14, 0, 0, 0.0f},
    {4, 13, 2, 0x623E, 0, 0, 0.0f},
    {4, 14, 2, 0x14, 0, 0, 0.0f},
    {4, 13, 3, 0x6270, 0, 0, 0.0f},
    {4, 14, 3, 0x14, 0, 0, 0.0f},
    {4, 13, 4, 0x62A2, 0, 0, 0.0f},
    {4, 14, 4, 0x14, 0, 0, 0.0f},
    {4, 13, 5, 0x62D4, 0, 0, 0.0f},
    {4, 14, 5, 0x14, 0, 0, 0.0f},
    {4, 13, 0xB, 0x66BC, 0, 0, 0.0f},
    {4, 14, 0xB, 0x14, 0, 0, 0.0f},
    {4, 13, 0xC, 0x66E4, 0, 0, 0.0f},
    {4, 14, 0xC, 0x14, 0, 0, 0.0f},
    {4, 13, 0xD, 0x670C, 0, 0, 0.0f},
    {4, 14, 0xD, 0x14, 0, 0, 0.0f},
    {4, 13, 0xE, 0x6784, 0, 0, 0.0f},
    {4, 14, 0xE, 0x14, 0, 0, 0.0f},
    {4, 13, 0xF, 0x67AC, 0, 0, 0.0f},
    {4, 14, 0xF, 0x14, 0, 0, 0.0f},
    {4, 13, 0x10, 0x67D4, 0, 0, 0.0f},
    {4, 14, 0x10, 0x14, 0, 0, 0.0f},
    {4, 13, 0x17, 0x6B80, 0, 0, 0.0f},
    {4, 14, 0x17, 0x14, 0, 0, 0.0f},
    {4, 13, 0x18, 0x6BA8, 0, 0, 0.0f},
    {4, 14, 0x18, 0x14, 0, 0, 0.0f},
    {4, 13, 0x19, 0x6BD0, 0, 0, 0.0f},
    {4, 14, 0x19, 0x14, 0, 0, 0.0f},
    {0, 16, 2, 1, 0, 0, 0.0f},
    {0, 11, 0, 2, 2, 0x118, 0.0f},
    {4, 13, 1, 0x620C, 0, 0, -0.4f},
    {4, 14, 1, 0x14, 0, 0, 0.0f},
    {4, 13, 2, 0x623E, 0, 0, 0.0f},
    {4, 14, 2, 0x14, 0, 0, 0.0f},
    {4, 13, 3, 0x6270, 0, 0, 0.0f},
    {4, 14, 3, 0x14, 0, 0, 0.0f},
    {4, 13, 4, 0x62A2, 0, 0, 0.0f},
    {4, 14, 4, 0x14, 0, 0, 0.0f},
    {4, 13, 5, 0x62D4, 0, 0, 0.0f},
    {4, 14, 5, 0x14, 0, 0, 0.0f},
    {4, 13, 6, 0x6220, 0, 0, -0.4f},
    {4, 14, 6, 0x15, 0, 0, 0.0f},
    {4, 13, 7, 0x6220, 0, 0, 0.0f},
    {4, 14, 7, 0x15, 0, 0, 0.0f},
    {4, 13, 8, 0x6220, 0, 0, 0.4f},
    {4, 14, 8, 0x15, 0, 0, 0.0f},
    {4, 13, 9, 0x622A, 0, 0, -0.2f},
    {4, 14, 9, 0x15, 0, 0, 0.0f},
    {4, 13, 0xA, 0x622A, 0, 0, 0.2f},
    {4, 14, 0xA, 0x15, 0, 0, 0.0f},
    {4, 13, 0xB, 0x66BC, 0, 0, 0.0f},
    {4, 14, 0xB, 0x14, 0, 0, 0.0f},
    {4, 13, 0xC, 0x66E4, 0, 0, 0.0f},
    {4, 14, 0xC, 0x14, 0, 0, 0.0f},
    {4, 13, 0xD, 0x670C, 0, 0, 0.0f},
    {4, 14, 0xD, 0x14, 0, 0, 0.0f},
    {4, 13, 0xE, 0x6784, 0, 0, 0.0f},
    {4, 14, 0xE, 0x14, 0, 0, 0.0f},
    {4, 13, 0xF, 0x67AC, 0, 0, 0.0f},
    {4, 14, 0xF, 0x14, 0, 0, 0.0f},
    {4, 13, 0x10, 0x67D4, 0, 0, 0.0f},
    {4, 14, 0x10, 0x14, 0, 0, 0.0f},
    {4, 13, 0x11, 0x6621, 0, 0, -0.4f},
    {4, 14, 0x11, 0x15, 0, 0, 0.0f},
    {4, 13, 0x12, 0x661C, 0, 0, 0.0f},
    {4, 14, 0x12, 0x15, 0, 0, 0.0f},
    {4, 13, 0x13, 0x6621, 0, 0, 0.4f},
    {4, 14, 0x13, 0x15, 0, 0, 0.0f},
    {4, 13, 0x14, 0x6626, 0, 0, -0.4f},
    {4, 14, 0x14, 0x15, 0, 0, 0.0f},
    {4, 13, 0x15, 0x662B, 0, 0, 0.0f},
    {4, 14, 0x15, 0x15, 0, 0, 0.0f},
    {4, 13, 0x16, 0x6626, 0, 0, 0.4f},
    {4, 14, 0x16, 0x15, 0, 0, 0.0f},
    {4, 13, 0x17, 0x6B80, 0, 0, 0.0f},
    {4, 14, 0x17, 0x14, 0, 0, 0.0f},
    {4, 13, 0x18, 0x6BA8, 0, 0, 0.0f},
    {4, 14, 0x18, 0x14, 0, 0, 0.0f},
    {4, 13, 0x19, 0x6BD0, 0, 0, 0.0f},
    {4, 14, 0x19, 0x14, 0, 0, 0.0f},
    {4, 13, 0x1A, 0x6E00, 0, 0, -0.3f},
    {4, 14, 0x1A, 0x15, 0, 0, 0.0f},
    {4, 13, 0x1B, 0x6E05, 0, 0, -0.1f},
    {4, 14, 0x1B, 0x15, 0, 0, 0.0f},
    {4, 13, 0x1C, 0x6E00, 0, 0, 0.1f},
    {4, 14, 0x1C, 0x15, 0, 0, 0.0f},
    {4, 13, 0x1D, 0x6E05, 0, 0, 0.3f},
    {4, 14, 0x1D, 0x15, 0, 0, 0.0f},
    {0, 11, 0, 2, 2, 0x1A4, 0.0f},
    {4, 13, 1, 0xA08C, 0, 0, 0.0f},
    {4, 14, 1, 0x14, 0, 0, 0.0f},
    {4, 13, 2, 0xA0BE, 0, 0, 0.0f},
    {4, 14, 2, 0x14, 0, 0, 0.0f},
    {4, 13, 3, 0xA0F0, 0, 0, 0.0f},
    {4, 14, 3, 0x14, 0, 0, 0.0f},
    {4, 13, 4, 0xA122, 0, 0, 0.0f},
    {4, 14, 4, 0x14, 0, 0, 0.0f},
    {4, 13, 5, 0xA154, 0, 0, 0.0f},
    {4, 14, 5, 0x14, 0, 0, 0.0f},
    {4, 13, 0xB, 0x9664, 0, 0, 0.3f},
    {4, 14, 0xB, 0x14, 0, 0, 0.0f},
    {4, 13, 0xC, 0x968C, 0, 0, -0.2f},
    {4, 14, 0xC, 0x14, 0, 0, 0.0f},
    {4, 13, 0xD, 0x96B4, 0, 0, -0.3f},
    {4, 14, 0xD, 0x14, 0, 0, 0.0f},
    {4, 13, 0xE, 0x96C8, 0, 0, 0.2f},
    {4, 14, 0xE, 0x14, 0, 0, 0.0f},
    {4, 13, 0xF, 0x96F0, 0, 0, -0.2f},
    {4, 14, 0xF, 0x14, 0, 0, 0.0f},
    {4, 13, 0x10, 0x9718, 0, 0, 0.2f},
    {4, 14, 0x10, 0x14, 0, 0, 0.0f},
    {4, 13, 0x17, 0x9484, 0, 0, 0.25f},
    {4, 14, 0x17, 0x14, 0, 0, 0.0f},
    {4, 13, 0x18, 0x94AC, 0, 0, -0.25f},
    {4, 14, 0x18, 0x14, 0, 0, 0.0f},
    {4, 13, 0x19, 0x94D4, 0, 0, 0.25f},
    {4, 14, 0x19, 0x14, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 9, 0, 2, 0, 0, 7e+02f},
    {4, 21, 3, 1, -2147483648, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {0, 9, 0, 2, 0, 0, 7.5e+02f},
    {4, 21, 3, 1, -2147483648, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {0, 9, 0, 2, 0, 0, 8e+02f},
    {4, 21, 3, 1, -2147483648, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {4, 14, 0, -99, 1, 0, 0.0f},
    {4, 14, 0, 2, 0, 0, 0.0f},
    {4, 19, 0, 4, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x2000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 1, -2147483648, 0, 0.0f},
    {0, 9, 0, 5, 0, 0, 7e+02f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 0, 0, 2, 0xF0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {0, 0, 1, 1, -2147483648, 0, 0.0f},
    {0, 9, 0, 5, 0, 0, 7.5e+02f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 0, 0, 2, 0xF0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {0, 0, 1, 1, -2147483648, 0, 0.0f},
    {0, 9, 0, 5, 0, 0, 8e+02f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 0x40000000, 0, 0.0f},
    {4, 0, 0, 2, 0xF0, 0, 0.0f},
    {0, 7, 2, 0, 0xF0, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {4, 22, 0, -1459017984, 0, 0, 0.0f},
    {4, 17, 0, 2, 0, 0, 0.0f},
    {4, 0, 0, 4, 0, 0, 0.0f},
    {0, 7, 2, 0, 0xC0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {0, 7, 2, 0, 0xB4, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {4, 22, 0, -1459017984, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x84, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {0, 7, 2, 0, 0x78, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {4, 22, 0, -1459017984, 0, 0, 0.0f},
    {0, 7, 2, 0, 0x48, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x400, 0, 0.0f},
    {1, 7, 3, 0, 0, 0, 0.0f},
    {1, 7, 2, 5, 0, 0, 0.0f},
    {4, 0, 0, 3, 0x1E, 0, 0.0f},
    {4, 22, 0, -1458960896, 0, 0, 0.0f},
    {1, 7, 4, 0, 0, 0, 0.0f},
    {1, 7, 2, 3, 0xB4, 0, 0.0f},
    {4, 0, 0, 4, 0xF, 0, 0.0f},
    {4, 22, 0, -1458960896, 0, 0, 0.0f},
    {1, 7, 4, 0, 0, 0, 0.0f},
    {1, 7, 2, 3, 0x78, 0, 0.0f},
    {4, 0, 0, 4, 0xA, 0, 0.0f},
    {4, 22, 0, -1458960896, 0, 0, 0.0f},
    {1, 7, 4, 0, 0, 0, 0.0f},
    {1, 7, 2, 3, 0x3C, 0, 0.0f},
    {4, 0, 0, 4, 6, 0, 0.0f},
    {4, 22, 0, -1458960896, 0, 0, 0.0f},
    {0, 7, 2, 2, 0, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 8, 0, 0.0f},
    {0, 7, 2, 0, 0x3C, 0, 0.0f},
    {4, 16, 0, 0, 0, 0, 0.0f},
    {0, 7, 2, 0, 0, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter7_config_triggers[53] = {
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 1, 2, 3, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 1, 2, 4, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 1, 2, 5, 0, 0, 0.0f},
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x2B, 0, 0, 0.0f},
    {4, 1, 3, 0x1E, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 5, 1, 0x17, 0x10, 0, 0.0f},
    {4, 5, 1, 0x18, 0x10, 0, 0.0f},
    {4, 5, 1, 9, 0x10, 0, 0.0f},
    {4, 5, 1, 0x1B, 0x10, 0, 0.0f},
    {4, 5, 1, 0x1C, 0x10, 0, 0.0f},
    {4, 5, 1, 0x1A, 0x10, 0, 0.0f},
    {4, 5, 1, 0x13, 0x10, 0, 0.0f},
    {4, 5, 1, 0xA, 0x10, 0, 0.0f},
    {4, 5, 1, 0, 0x10, 0, 0.0f},
    {4, 5, 1, 4, 0x10, 0, 0.0f},
    {4, 5, 1, 5, 0x10, 0, 0.0f},
    {4, 5, 1, 2, 0x10, 0, 0.0f},
    {4, 5, 1, 0x16, 0x10, 0, 0.0f},
    {4, 5, 1, 8, 0x10, 0, 0.0f},
    {4, 5, 1, 7, 0x10, 0, 0.0f},
    {4, 5, 1, 3, 0x10, 0, 0.0f},
    {4, 5, 1, 1, 0x10, 0, 0.0f},
    {4, 5, 1, 0xB, 0x10, 0, 0.0f},
    {4, 5, 1, 0x10, 0x10, 0, 0.0f},
    {4, 5, 1, 0xF, 0x10, 0, 0.0f},
    {4, 5, 1, 0xE, 0x10, 0, 0.0f},
    {4, 5, 1, 0xD, 0x10, 0, 0.0f},
    {4, 5, 1, 0xC, 0x10, 0, 0.0f},
    {4, 5, 1, 0x11, 0x10, 0, 0.0f},
    {4, 5, 1, 0x19, 0x10, 0, 0.0f},
    {4, 5, 1, 0x15, 0x10, 0, 0.0f},
    {4, 5, 1, 0x14, 0x10, 0, 0.0f},
    {4, 5, 1, 0x1D, 0x10, 0, 0.0f},
    {4, 5, 1, 0x12, 0x10, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, -1, 0, 0, 0.0f},
    {4, 15, 1, 1, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter7_setup_triggers[32] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0x172, 0, 0, 5.476f},
    {4, 12, 1, 0x13, 0, 0, -22.497f},
    {4, 12, 2, 0x20, 0, 0, -13.492f},
    {4, 12, 3, 0x2D, 0, 0, -4.483f},
    {4, 12, 4, 0x3A, 0, 0, 4.527f},
    {4, 12, 5, 0x47, 0, 0, 13.541f},
    {4, 12, 6, 0x54, 0, 0, 22.557f},
    {4, 12, 7, 0x61, 0, 0, -22.427f},
    {4, 12, 8, 0x6E, 0, 0, -13.403f},
    {4, 12, 9, 0x7B, 0, 0, -4.38f},
    {4, 12, 0xA, 0x88, 0, 0, 4.646f},
    {4, 12, 0xB, 0x95, 0, 0, 13.675f},
    {4, 12, 0xC, 0xA2, 0, 0, 22.705f},
    {4, 12, 0xD, 0xAF, 0, 0, -22.262f},
    {4, 12, 0xE, 0xBC, 0, 0, -13.227f},
    {4, 12, 0xF, 0xC9, 0, 0, -4.189f},
    {4, 12, 0x10, 0xD6, 0, 0, 4.85f},
    {4, 12, 0x11, 0xE3, 0, 0, 13.892f},
    {4, 12, 0x12, 0xF0, 0, 0, 22.935f},
    {4, 12, 0x13, 0xFD, 0, 0, -22.019f},
    {4, 12, 0x14, 0x10A, 0, 0, -12.971f},
    {4, 12, 0x15, 0x117, 0, 0, -3.922f},
    {4, 12, 0x16, 0x124, 0, 0, 5.13f},
    {4, 12, 0x17, 0x131, 0, 0, 14.183f},
    {4, 12, 0x18, 0x13E, 0, 0, 23.238f},
    {4, 12, 0x19, 0x14B, 0, 0, -21.705f},
    {4, 12, 0x1A, 0x158, 0, 0, -12.646f},
    {4, 12, 0x1B, 0x165, 0, 0, -3.586f},
    {4, 12, 0x1C, 0x17F, 0, 0, 14.539f},
    {4, 12, 0x1D, 0x18C, 0, 0, 23.604f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter7_start_triggers[12] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {4, 8, 0x62, 1, 1, 0, -1e+07f},
    {4, 8, 0x62, 2, 1, 0, -1e+07f},
    {4, 8, 6, 1, 2, 0, -0.1f},
    {4, 8, 6, 2, 2, 0, -0.1f},
    {4, 8, 0x11, 1, 2, 0, -0.1f},
    {4, 8, 0x11, 2, 2, 0, -0.1f},
    {4, 8, 0x1C, 1, 2, 0, -0.25f},
    {4, 8, 0x1C, 2, 2, 0, -0.25f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter7_race_triggers[VERSION_SELECT(114, 114, 111)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10000000, 0, 0.0f},
    {4, 14, 0x62, 0x19, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 8, 0x1C, 9, 1, 0, 1.8e+02f},
    {4, 8, 2, 9, 1, 0, 1.5e+02f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 8, 0x1C, 9, 1, 0, 1.8e+02f},
    {4, 8, 2, 9, 1, 0, 1.5e+02f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 8, 0x1C, 9, 1, 0, 1.8e+02f},
    {4, 8, 2, 9, 1, 0, 1.5e+02f},
    {1, 11, 2, 0, 0, 0x1E, 0.0f},
    {4, 14, 2, -99, 4, 0, 0.0f},
    {1, 11, 2, 0, 0, 0x36, 0.0f},
    {4, 14, 2, -98, 4, 0, 0.0f},
    {1, 11, 2, 0, 0, 0x55, 0.0f},
    {4, 14, 2, -99, 4, 0, 0.0f},
    {1, 11, 2, 0, 0, 0x6B, 0.0f},
    {4, 14, 2, -98, 4, 0, 0.0f},
    {1, 15, 2, 4, 2, 0, 0.0f},
    {1, 12, 2, 1, 2, 0, 2.0f},
    {4, 8, 2, 1, 1, 0, -1e+07f},
    {4, 8, 2, 2, 1, 0, -1e+07f},
    {4, 8, 2, 1, 2, 0, 0.2f},
    {4, 8, 2, 2, 2, 0, 0.2f},
    {4, 14, 2, 0x1C, 0, 0, 0.0f},
    {1, 15, 2, 4, 2, 0, 0.0f},
    {1, 12, 2, 1, 4, 0, 1.0f},
    {4, 8, 2, 1, 1, 0, -1e+07f},
    {4, 8, 2, 2, 1, 0, -1e+07f},
    {4, 14, 2, 0x1B, 0, 0, 0.0f},
    {0, 15, 2, 0, 3, 0, 0.0f},
    {4, 8, 2, 1, 2, 0, -0.1f},
    {4, 8, 2, 2, 2, 0, -0.1f},
    {4, 14, 2, 0x1D, 0, 0, 0.0f},
    {1, 15, 2, 0, 4, 0, 0.0f},
    {4, 8, 2, 1, 1, 0, -1e+07f},
    {4, 8, 2, 2, 1, 0, -1e+07f},
    {4, 14, 2, 0x1C, 0, 0, 0.0f},
    {1, 11, 0x1C, 0, 0, 0x1E, 0.0f},
    {4, 14, 0x1C, -99, 4, 0, 0.0f},
    {1, 11, 0x1C, 0, 0, 0x36, 0.0f},
    {4, 14, 0x1C, -98, 4, 0, 0.0f},
    {1, 11, 0x1C, 0, 0, 0x55, 0.0f},
    {4, 14, 0x1C, -99, 4, 0, 0.0f},
    {1, 11, 0x1C, 0, 0, 0x6B, 0.0f},
    {4, 14, 0x1C, -98, 4, 0, 0.0f},
    {1, 15, 0x1C, 4, 2, 0, 0.0f},
    {1, 12, 0x1C, 1, 2, 0, 2.0f},
    {4, 8, 0x1C, 1, 1, 0, -1e+07f},
    {4, 8, 0x1C, 2, 1, 0, -1e+07f},
    {4, 8, 0x1C, 1, 2, 0, 0.2f},
    {4, 8, 0x1C, 2, 2, 0, 0.2f},
    {4, 14, 0x1C, 0x1C, 0, 0, 0.0f},
    {1, 15, 0x1C, 4, 2, 0, 0.0f},
    {1, 12, 0x1C, 1, 4, 0, 1.0f},
    {4, 8, 0x1C, 1, 1, 0, -1e+07f},
    {4, 8, 0x1C, 2, 1, 0, -1e+07f},
    {4, 14, 0x1C, 0x1B, 0, 0, 0.0f},
    {0, 15, 0x1C, 0, 3, 0, 0.0f},
    {4, 8, 0x1C, 1, 2, 0, -0.1f},
    {4, 8, 0x1C, 2, 2, 0, -0.1f},
    {4, 14, 0x1C, 0x1D, 0, 0, 0.0f},
    {1, 15, 0x1C, 0, 4, 0, 0.0f},
    {4, 8, 0x1C, 1, 1, 0, -1e+07f},
    {4, 8, 0x1C, 2, 1, 0, -1e+07f},
    {4, 14, 0x1C, 0x1C, 0, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 4, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 18, 1, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 7, 8, 2, 0x1A5E0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x20000, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter8_config_triggers[26] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 1, 2, 3, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 1, 2, 4, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 1, 2, 5, 0, 0, 0.0f},
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x2C, 0, 0, 0.0f},
    {4, 1, 3, 2, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 5, 1, 0x1E, 0x10, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, 1, 0, 0, 0.0f},
    {4, 15, 1, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter8_start_triggers[9] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {4, 8, 1, 9, 1, 0, 5e+02f},
    {4, 8, 1, 4, 1, 0, -1e+07f},
    {4, 8, 1, 4, 2, 0, 0.2f},
    {4, 8, 1, 2, 1, 0, -1e+07f},
    {4, 9, 1, 3, 1, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter8_race_triggers[VERSION_SELECT(169, 169, 166)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10000000, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x3C, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x50, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xA0, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xBE, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xF0, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x104, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 15, 1, 4, 1, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {4, 14, 1, 0x21, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 15, 1, 4, 1, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x3C, 0.0f},
    {4, 14, 1, 0x20, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 15, 1, 4, 1, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x50, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 15, 1, 4, 1, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xA0, 0.0f},
    {4, 14, 1, 0x20, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 15, 1, 4, 1, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xBE, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 15, 1, 4, 1, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xF0, 0.0f},
    {4, 14, 1, 0x20, 0, 0, 0.0f},
    {1, 16, 0, 0, 0, 0, 0.0f},
    {1, 15, 1, 4, 1, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x104, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 15, 1, 4, 2, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {4, 14, 1, 0x21, 0, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 15, 1, 4, 2, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x3C, 0.0f},
    {4, 14, 1, 0x20, 0, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 15, 1, 4, 2, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x50, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 15, 1, 4, 2, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xA0, 0.0f},
    {4, 14, 1, 0x20, 0, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 15, 1, 4, 2, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xBE, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 15, 1, 4, 2, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xF0, 0.0f},
    {4, 14, 1, 0x20, 0, 0, 0.0f},
    {1, 16, 0, 1, 0, 0, 0.0f},
    {1, 15, 1, 4, 2, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x104, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 15, 1, 4, 3, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {4, 14, 1, 0x21, 0, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 15, 1, 4, 3, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x3C, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 15, 1, 4, 3, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x50, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 15, 1, 4, 3, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xA0, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 15, 1, 4, 3, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xBE, 0.0f},
    {4, 14, 1, 0x1E, 0, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 15, 1, 4, 3, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xF0, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 16, 0, 2, 0, 0, 0.0f},
    {1, 15, 1, 4, 3, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x104, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 15, 1, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0, 0.0f},
    {4, 14, 1, 0x21, 0, 0, 0.0f},
    {1, 15, 1, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x3C, 0.0f},
    {4, 14, 1, 0x21, 0, 0, 0.0f},
    {1, 15, 1, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x50, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 15, 1, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xA0, 0.0f},
    {4, 14, 1, 0x21, 0, 0, 0.0f},
    {1, 15, 1, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xBE, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 15, 1, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0xF0, 0.0f},
    {4, 14, 1, 0x21, 0, 0, 0.0f},
    {1, 15, 1, 0, 0, 0, 0.0f},
    {1, 11, 1, 2, 2, 0x104, 0.0f},
    {4, 14, 1, 0x1F, 0, 0, 0.0f},
    {1, 12, 1, 1, 2, 0, 1.0f},
    {4, 8, 1, 2, 2, 0, 0.01f},
    {1, 12, 0, 1, 2, 0, 0.0f},
    {4, 8, 1, 2, 1, 0, -1e+07f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 4, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 18, 1, 0, 0, 0, 0.0f},
    {4, 19, 0, 2, 0, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 7, 8, 2, 0x1A5E0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter9_config_triggers[19] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 1, 0, 9, 0, 0, 0.0f},
    {4, 1, 1, 0x2D, 0, 0, 0.0f},
    {4, 1, 2, 3, 0, 0, 0.0f},
    {4, 1, 3, 1, 0, 0, 0.0f},
    {4, 2, 0, 0, 0, 0, 0.0f},
    {4, 3, 0, 0, 0, 0, 0.0f},
    {4, 4, (intptr_t)&story_progress.port, 0, 0, 0, 0.0f},
    {4, 5, 0, 6, 1, 0, 0.0f},
    {4, 6, 0, 0, 0, 0, 0.0f},
    {4, 15, 0, -2, 0, 0, 0.0f},
    {4, 15, 1, 0, 0, 0, 0.0f},
    {0, 16, 0, 0, 0, 0, 0.0f},
    {4, 24, 5, 0, 0, 0, 0.0f},
    {0, 16, 0, 1, 0, 0, 0.0f},
    {4, 24, 6, 0, 0, 0, 0.0f},
    {0, 16, 0, 2, 0, 0, 0.0f},
    {4, 24, 7, 0, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter9_setup_triggers[3] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 12, 0, 0x1E, 0, 0, 8.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter9_start_triggers[4] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 0, 0, 0, 0, 0.0f},
    {4, 21, 0, 1, 0, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

StoryTrigger story_mode_chapter9_race_triggers[VERSION_SELECT(47, 47, 44)] = {
    {0, 0, -1, 1, 0, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x10000000, 0, 0.0f},
    {4, 21, 4, (intptr_t)(hud_flags), 0x200000, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 17, 1, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 2, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 18, 1, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x200, 0, 0.0f},
#if VERSION != VERSION_JPN
    {4, 21, 3, (intptr_t)(hud_flags), 2, 0, 0.0f},
#endif
    {4, 22, 0, -1459546624, 0, 0, 0.0f},
    {0, 0, 1, 1, 2, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, -2147483648, 0, 0.0f},
    {0, 6, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0x78, 0, 0.0f},
    {0, 3, 0, 0, 0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 7, 8, 2, 0x1A5E0, 0, 0.0f},
    {0, 0, 1, 0, 3, 0, 0.0f},
    {4, 21, 3, 1, 1, 0, 0.0f},
    {4, 0, 0, 7, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 2, 0x80080, 0, 0.0f},
    {4, 21, 3, (intptr_t)(hud_flags), 0x100, 0, 0.0f},
    {4, 0, 0, 6, 0x78, 0, 0.0f},
    {4, 17, 0, 6, 0, 0, 0.0f},
    {4, 23, 1, 0, 0, 0, 0.016666668f},
#if VERSION != VERSION_JPN
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 6, 0, 0x76, 0, 0.0f},
#endif
    {4, 22, 2, 0xA0, 0, 0, 0.0f},
    {4, 22, 1, 0x27, 0, 0, 0.0f},
    {4, 22, 0, -1459546880, 0, 0, 0.0f},
    {0, 0, 1, 1, 1, 0, 0.0f},
    {0, 7, 7, 0, 0, 0, 0.0f},
    {4, 21, 3, 0, 0x40000000, 0, 0.0f},
    {5, 0, 0, 0, 0, 0, 0.0f},
};

s32 story_mode_scenario_main_event = -1;

s32 story_mode_scenario_disp_event = -1;

u32 story_mode_pause_menu_event = -1;
/* heap handle: story_mode_free_stream_buffer, queued through load_queue_call, frees the heap and writes -1 here */
volatile uintptr_t story_mode_stream_buffer = -1;

s32 story_mode_next_select_step = -1;

/* story course table: first object of the TU's .rodata */
const StoryChapter story_mode_chapters[10] = {
    {
        0, 0, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Prologue/bcffffff/   Black Shadow's Disgrace",
         "/bc7fffff/Prolog/bcffffff/   Black Shadows Schande",
         "/bc7fffff/Prologue/bcffffff/   La disgr\342ce de Black Shadow",
         "/bc7fffff/Pr\363logo/bcffffff/   La ca\355da en desgracia de Black Shadow",
         "/bc7fffff/Prologo/bcffffff/   La vergogna di Black Shadow"},
#elif VERSION == VERSION_JPN
        {"\203v\203\215\203\215\201[\203O\201@\213\374[\202\255\202\302 ]\220J[\202\266\202\345\202\255]\202\314\203u\203\211\203b\203N\203V\203\203\203h\201["},
#else
        {"/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace",
         "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace",
         "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace",
         "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace",
         "/bc7fffff/Prologue/bcffffff/     Black Shadow's Disgrace"},
#endif
        {NULL, "movie/story00"},
        {NULL, NULL, NULL, NULL},
        "",
#if VERSION == VERSION_JPN
        {
            {"\203X\203^\201[\203g",
             "\203X\203^\201[\203g",
             "\203X\203^\201[\203g"},
        },
#else
        {
            {"start",
             "start",
             "start"},
            {"start",
             "start",
             "start"},
            {"start",
             "start",
             "start"},
            {"start",
             "start",
             "start"},
            {"start",
             "start",
             "start"},
        },
#endif
#if VERSION == VERSION_PAL
        {"/bc3f7fff/Black Shadow/bcffffff/ failed in his last bid to win the Grand Prix,\nand has now incurred the wrath of an evil villain...",
         "/bc3f7fff/Black Shadow/bcffffff/ versagte bei seinem letzten Versuch, den Grand Prix zu gewinnen.\nDadurch hat er den Zorn eines b\366sartigen Wesens auf sich gezogen...",
         "/bc3f7fff/Black Shadow/bcffffff/ a \351chou\351 dans sa derni\350re tentative de gagner le Grand Prix,\nil doit maintenant affronter la col\350re du mal personnifi\351...",
         "/bc3f7fff/Black Shadow/bcffffff/ fracas\363 en su intento de ganar el \372ltimo Grand Prix,\nprovocando as\355 la ira de un malvado villano...",
         "Il tentativo di /bc3f7fff/Black Shadow/bcffffff/ di vincere il Gran Premio \350 fallito.\nPer questo si \350 attirato le ire di un malvagio criminale..."},
#elif VERSION == VERSION_JPN
        {"\203O\203\211\203\223\203v\203\212\227D[\202\344\202\244 ]\217\237[\202\265\202\345\202\244]\202\360\223\246[\202\314\202\252]\202\265\202\275/bc3f7fff/\203u\203\211\203b\203N\203V\203\203\203h\201[/bcffffff/\202\315\n\213\260[\202\250\202\273]\202\353\202\265\202\242\221\212[\202\240\202\242]\216\350[\202\304]\202\251\202\347\224\261[\202\316\202\302]\202\360\216\363[\202\244]\202\257\202\346\202\244\202\306\202\265\202\304\202\242\202\275\201c"},
#else
        {"/bc3f7fff/Black Shadow/bcffffff/ failed in his last bid to win the Grand Prix,\nand has now incurred the wrath of an evil villain...",
         "/bc3f7fff/Black Shadow/bcffffff/ failed in his last bid to win the Grand Prix,\nand has now incurred the wrath of an evil villain...",
         "/bc3f7fff/Black Shadow/bcffffff/ failed in his last bid to win the Grand Prix,\nand has now incurred the wrath of an evil villain...",
         "/bc3f7fff/Black Shadow/bcffffff/ failed in his last bid to win the Grand Prix,\nand has now incurred the wrath of an evil villain...",
         "/bc3f7fff/Black Shadow/bcffffff/ failed in his last bid to win the Grand Prix,\nand has now incurred the wrath of an evil villain..."},
#endif
    },
    {
        1, 37, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 1/bcffffff/   Captain Falcon Trains",
         "/bc7fffff/Kapitel 1/bcffffff/   Captain Falcons Training",
         "/bc7fffff/Chapitre 1/bcffffff/   L'entra\356nement de Captain Falcon",
         "/bc7fffff/Cap\355tulo 1/bcffffff/   El entrenamiento de Captain Falcon",
         "/bc7fffff/Capitolo 1/bcffffff/   Captain Falcon si allena"},
#elif VERSION == VERSION_JPN
        {"\221\3461\230b\201@\203L\203\203\203v\203e\203\223\203t\203@\203\213\203R\203\223\202\314\223\301[\202\306\202\301]\214P[\202\255\202\361]"},
#else
        {"/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains",
         "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains",
         "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains",
         "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains",
         "/bc7fffff/Chapter 1/bcffffff/     Captain Falcon Trains"},
#endif
        {"movie/story01A", "movie/story01B"},
        {story_mode_chapter1_config_triggers, story_mode_chapter1_setup_triggers, story_mode_chapter1_start_triggers, story_mode_chapter1_race_triggers},
        "MUTE CITY\nVIRTUAL CIRCUIT",
#if VERSION == VERSION_PAL
        {
            {"Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/80 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!"},
            {"Sammle alle /bc00ffff/Kapseln/bcffffff/ ein und \nbeende das Rennen in /bc00ffff/80 Sekunden/bcffffff/!",
             "Sammle alle /bc00ffff/Kapseln/bcffffff/ ein und \nbeende das Rennen in /bc00ffff/60 Sekunden/bcffffff/!",
             "Sammle alle /bc00ffff/Kapseln/bcffffff/ ein und \nbeende das Rennen in /bc00ffff/60 Sekunden/bcffffff/!"},
            {"Ramassez toutes les /bc00ffff/capsules/bcffffff/ et terminez \nen moins de /bc00ffff/80 secondes/bcffffff/!",
             "Ramassez toutes les /bc00ffff/capsules/bcffffff/ et terminez \nen moins de /bc00ffff/60 secondes/bcffffff/!",
             "Ramassez toutes les /bc00ffff/capsules/bcffffff/ et terminez \nen moins de /bc00ffff/60 secondes/bcffffff/!"},
            {"\241Consigue todas las /bc00ffff/c\341psulas/bcffffff/ del circuito y \nllega a la meta en menos de /bc00ffff/80 segundos/bcffffff/!",
             "\241Consigue todas las /bc00ffff/c\341psulas/bcffffff/ del circuito y \nllega a la meta en menos de /bc00ffff/60 segundos/bcffffff/!",
             "\241Consigue todas las /bc00ffff/c\341psulas/bcffffff/ del circuito y \nllega a la meta en menos de /bc00ffff/60 segundos/bcffffff/!"},
            {"Raccogli tutte le /bc00ffff/capsule/bcffffff/ in pista e \narriva entro /bc00ffff/80 secondi/bcffffff/!",
             "Raccogli tutte le /bc00ffff/capsule/bcffffff/ in pista e \narriva entro /bc00ffff/60 secondi/bcffffff/!",
             "Raccogli tutte le /bc00ffff/capsule/bcffffff/ in pista e \narriva entro /bc00ffff/60 secondi/bcffffff/!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"\203R\201[\203X\217\343[\202\266\202\345\202\244]\202\314/bcffcc00/\203J\203v\203Z\203\213/bcffffff/\202\360 \202\267\202\327\202\304\203Q\203b\203g\202\265\202\304\n/bc00ffff/80\225b[\202\321\202\345\202\244]/bcffffff/ \210\310[\202\242]\223\340[\202\310\202\242]\202\311 \203S\201[\203\213\202\271\202\346\201I",
             "\203R\201[\203X\217\343[\202\266\202\345\202\244]\202\314/bcffcc00/\203J\203v\203Z\203\213/bcffffff/\202\360 \202\267\202\327\202\304\203Q\203b\203g\202\265\202\304\n/bc00ffff/60\225b[\202\321\202\345\202\244]/bcffffff/ \210\310[\202\242]\223\340[\202\310\202\242]\202\311 \203S\201[\203\213\202\271\202\346\201I",
             "\203R\201[\203X\217\343[\202\266\202\345\202\244]\202\314/bcffcc00/\203J\203v\203Z\203\213/bcffffff/\202\360 \202\267\202\327\202\304\203Q\203b\203g\202\265\202\304\n/bc00ffff/60\225b[\202\321\202\345\202\244]/bcffffff/ \210\310[\202\242]\223\340[\202\310\202\242]\202\311 \203S\201[\203\213\202\271\202\346\201I"},
        },
#else
        {
            {"Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/80 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!"},
            {"Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/80 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!"},
            {"Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/80 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!"},
            {"Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/80 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!"},
            {"Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/80 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!",
             "Get all the /bcffcc00/capsules/bcffffff/ on the track and\nfinish within /bc00ffff/60 seconds/bcffffff/!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"Craving another title, /bcffff00/Falcon/bcffffff/ has\ntrained tirelessly at his base...",
         "/bcffff00/Falcon/bcffffff/ hat unerm\374dlich trainiert, um einen \nweiteren Titel gewinnen zu k\366nnen.",
         "R\352vant d'un autre titre, /bcffff00/Falcon/bcffffff/ s'entra\356ne \nsans r\351pit dans sa base secr\350te...",
         "So\361ando con ganar otro t\355tulo, /bcffff00/Falcon/bcffffff/ \nentrena incansablemente en su base...",
         "/bcffff00/Falcon/bcffffff/, alla ricerca di un'altra vittoria, si \350 \nallenato costantemente nella sua base..."},
#elif VERSION == VERSION_JPN
        {"\203O\203\211\203\223\203v\203\212\230A[\202\352\202\361 ]\221\261[\202\274\202\255 ]\227D[\202\344\202\244 ]\217\237[\202\265\202\345\202\244]\202\360\221_[\202\313\202\347]\202\244/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\315\n\224\351[\202\320]\226\247[\202\335\202\302]\212\356[\202\253]\222n[\202\277]\202\305\227\373[\202\352\202\361 ]\217K[\202\265\202\343\202\244]\202\360\220\317[\202\302]\202\335\217d[\202\251\202\263]\202\313\202\304\202\242\202\275\201c"},
#else
        {"Craving another title, /bcffff00/Falcon/bcffffff/ has\ntrained tirelessly at his base...",
         "Craving another title, /bcffff00/Falcon/bcffffff/ has\ntrained tirelessly at his base...",
         "Craving another title, /bcffff00/Falcon/bcffffff/ has\ntrained tirelessly at his base...",
         "Craving another title, /bcffff00/Falcon/bcffffff/ has\ntrained tirelessly at his base...",
         "Craving another title, /bcffff00/Falcon/bcffffff/ has\ntrained tirelessly at his base..."},
#endif
    },
    {
        2, 38, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 2/bcffffff/   Goroh: The Vengeful Samurai",
         "/bc7fffff/Kapitel 2/bcffffff/   Goroh: Der rachs\374chtige Samurai",
         "/bc7fffff/Chapitre 2/bcffffff/   Goroh: le samoura\357 vindicatif",
         "/bc7fffff/Cap\355tulo 2/bcffffff/   Goroh: el samurai rencoroso",
         "/bc7fffff/Capitolo 2/bcffffff/   Goroh: il Samurai Vendicativo"},
#elif VERSION == VERSION_JPN
        {"\221\3462\230b\201@\225\234[\202\323\202\255 ]\217Q[\202\265\202\343\202\244]\202\314\203T\203\200\203\211\203C\203S\203\215\201["},
#else
        {"/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai",
         "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai",
         "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai",
         "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai",
         "/bc7fffff/Chapter 2/bcffffff/     Goroh: The Vengeful Samurai"},
#endif
        {"movie/story02A", "movie/story02B"},
        {story_mode_chapter2_config_triggers, story_mode_chapter2_setup_triggers, story_mode_chapter2_start_triggers, story_mode_chapter2_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!"},
            {"H\344nge /bcff7fff/Samurai Goroh/bcffffff/ ab und gewinne das Rennen!",
             "H\344nge /bcff7fff/Samurai Goroh/bcffffff/ ab und gewinne das Rennen!",
             "H\344nge /bcff7fff/Samurai Goroh/bcffffff/ ab und gewinne das Rennen!"},
            {"Passez la ligne avant /bcff7fff/Samurai Goroh/bcffffff/!",
             "Passez la ligne avant /bcff7fff/Samurai Goroh/bcffffff/!",
             "Passez la ligne avant /bcff7fff/Samurai Goroh/bcffffff/!"},
            {"\241Vence a /bcff7fff/Samurai Goroh/bcffffff/!",
             "\241Vence a /bcff7fff/Samurai Goroh/bcffffff/!",
             "\241Vence a /bcff7fff/Samurai Goroh/bcffffff/!"},
            {"Batti /bcff7fff/Samurai Goroh/bcffffff/!",
             "Batti /bcff7fff/Samurai Goroh/bcffffff/!",
             "Batti /bcff7fff/Samurai Goroh/bcffffff/!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"/bcff7fff/\203T\203\200\203\211\203C\203S\203\215\201[/bcffffff/\202\346\202\350\220\346[\202\263\202\253]\202\311\n\203S\201[\203\213\202\311\202\275\202\307\202\350\222\205[\202\302]\202\257\201I",
             "/bcff7fff/\203T\203\200\203\211\203C\203S\203\215\201[/bcffffff/\202\346\202\350\220\346[\202\263\202\253]\202\311\n\203S\201[\203\213\202\311\202\275\202\307\202\350\222\205[\202\302]\202\257\201I",
             "/bcff7fff/\203T\203\200\203\211\203C\203S\203\215\201[/bcffffff/\202\346\202\350\220\346[\202\263\202\253]\202\311\n\203S\201[\203\213\202\311\202\275\202\307\202\350\222\205[\202\302]\202\257\201I"},
        },
#else
        {
            {"Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!"},
            {"Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!"},
            {"Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!"},
            {"Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!"},
            {"Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!",
             "Beat /bcff7fff/Samurai Goroh/bcffffff/ to the goal!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"/bcffff00/Falcon/bcffffff/ chases a bounty into the\nwastes and lands in an ambush...",
         "/bcffff00/Falcon/bcffffff/ jagt einer Kopfgeldpr\344mie nach \nund ger\344t in einen Hinterhalt...",
         "/bcffff00/Falcon/bcffffff/ est dans le d\351sert \340 la poursuite \nd'une prime et tombe dans une embuscade...",
         "/bcffff00/Falcon/bcffffff/ persigue a un bandido por el \ndesierto y cae en una emboscada...",
         "/bcffff00/Falcon/bcffffff/ insegue un ricercato nel \ndeserto e cade in un agguato..."},
#elif VERSION == VERSION_JPN
        {"\217\334[\202\265\202\345\202\244]\213\340[ \202\253\202\361]\216\361[ \202\255\202\321]\202\360\222\307[\202\250]\202\301\202\304\215r[\202\261\202\244]\226\354[\202\342]\202\326\214\374[\202\336]\202\251\202\301\202\275/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\315\n\210\253[\202\240\202\255 ]\226\274[\202\335\202\345\202\244]\215\202[ \202\275\202\251]\202\242\211F[\202\244\202\277]\222\210[\202\343\202\244]\223\220[\202\306\202\244]\221\257[\202\274\202\255]\222c[\202\276\202\361]\202\311\210\315[\202\251\202\261]\202\334\202\352\202\304\202\265\202\334\202\244\201c"},
#else
        {"/bcffff00/Falcon/bcffffff/ chases a bounty into the\nwastes and lands in an ambush...",
         "/bcffff00/Falcon/bcffffff/ chases a bounty into the\nwastes and lands in an ambush...",
         "/bcffff00/Falcon/bcffffff/ chases a bounty into the\nwastes and lands in an ambush...",
         "/bcffff00/Falcon/bcffffff/ chases a bounty into the\nwastes and lands in an ambush...",
         "/bcffff00/Falcon/bcffffff/ chases a bounty into the\nwastes and lands in an ambush..."},
#endif
    },
    {
        3, 39, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 3/bcffffff/   High Stakes in Mute City",
         "/bc7fffff/Kapitel 3/bcffffff/   Hohe Ziele in Mute City",
         "/bc7fffff/Chapitre 3/bcffffff/   Rien ne va plus \340 Mute City",
         "/bc7fffff/Cap\355tulo 3/bcffffff/   Doble o nada en Mute City",
         "/bc7fffff/Capitolo 3/bcffffff/   Posta alta a Mute City"},
#elif VERSION == VERSION_JPN
        {"\221\3463\230b\201@\203~\203\205\201[\203g\203V\203e\203B\202\305\221\345[\202\250\202\250]\217\237[\202\265\202\345]\225\211[\202\244\202\324]"},
#else
        {"/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City",
         "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City",
         "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City",
         "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City",
         "/bc7fffff/Chapter 3/bcffffff/     High Stakes in Mute City"},
#endif
        {"movie/story03A", "movie/story03B"},
        {story_mode_chapter3_config_triggers, story_mode_chapter3_setup_triggers, story_mode_chapter3_start_triggers, story_mode_chapter3_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"Reach the goal first!",
             "Reach the goal first!",
             "Reach the goal first!"},
            {"Fahre als Erster durchs Ziel!",
             "Fahre als Erster durchs Ziel!",
             "Fahre als Erster durchs Ziel!"},
            {"Passez la ligne le premier!",
             "Passez la ligne le premier!",
             "Passez la ligne le premier!"},
            {"\241Llega a la meta en primer lugar!",
             "\241Llega a la meta en primer lugar!",
             "\241Llega a la meta en primer lugar!"},
            {"Raggiungi per primo l'obiettivo!",
             "Raggiungi per primo l'obiettivo!",
             "Raggiungi per primo l'obiettivo!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"/bc00ffff/\202P\210\312/bcffffff/\202\305\203S\201[\203\213\202\271\202\346\201I",
             "/bc00ffff/\202P\210\312/bcffffff/\202\305\203S\201[\203\213\202\271\202\346\201I",
             "/bc00ffff/\202P\210\312/bcffffff/\202\305\203S\201[\203\213\202\271\202\346\201I"},
        },
#else
        {
            {"Reach the goal first!",
             "Reach the goal first!",
             "Reach the goal first!"},
            {"Reach the goal first!",
             "Reach the goal first!",
             "Reach the goal first!"},
            {"Reach the goal first!",
             "Reach the goal first!",
             "Reach the goal first!"},
            {"Reach the goal first!",
             "Reach the goal first!",
             "Reach the goal first!"},
            {"Reach the goal first!",
             "Reach the goal first!",
             "Reach the goal first!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"After dealing with /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/\nvisits a club to try to relax...",
         "Nach der Auseinandersetzung mit /bcff7fff/Goroh/bcffffff/ \nsucht /bcffff00/Falcon/bcffffff/ in einem Club Entspannung...",
         "Apr\350s son accrochage avec /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/ se \nrend dans un bar pour tenter de se d\351tendre...",
         "Despu\351s de ocuparse de /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/ \nva a un bar a relajarse un poco...",
         "/bcffff00/Falcon/bcffffff/, dopo aver sistemato /bcff7fff/Goroh/bcffffff/, \nprova a rilassarsi in un club..."},
#elif VERSION == VERSION_JPN
        {"/bcff7fff/\203T\203\200\203\211\203C\203S\203\215\201[/bcffffff/\202\314\216\327[\202\266\202\341]\226\202[\202\334]\202\305\217\334[\202\265\202\345\202\244]\213\340[ \202\253\202\361]\216\361[ \202\255\202\321]\202\360\223\246[\202\311]\202\252\202\265\202\275\n/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\315 \213C[\202\253]\225\252[\202\324\202\361]\223][\202\304\202\361]\212\267[\202\251\202\361]\202\311 \202\240\202\351\223X[\202\335\202\271]\202\311\223\374[\202\315\202\242]\202\301\202\275\201c"},
#else
        {"After dealing with /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/\nvisits a club to try to relax...",
         "After dealing with /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/\nvisits a club to try to relax...",
         "After dealing with /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/\nvisits a club to try to relax...",
         "After dealing with /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/\nvisits a club to try to relax...",
         "After dealing with /bcff7fff/Goroh/bcffffff/, /bcffff00/Falcon/bcffffff/\nvisits a club to try to relax..."},
#endif
    },
    {
        4, 40, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 4/bcffffff/   Challenge of the Bloody Chain",
         "/bc7fffff/Kapitel 4/bcffffff/   Herausforderung der Bloody Chain",
         "/bc7fffff/Chapitre 4/bcffffff/   Le d\351fi de Bloody Chain",
         "/bc7fffff/Cap\355tulo 4/bcffffff/   El desaf\355o de Bloody Chain",
         "/bc7fffff/Capitolo 4/bcffffff/   La sfida dei Bloody Chain"},
#elif VERSION == VERSION_JPN
        {"\221\3464\230b\201@\211F[\202\244\202\277]\222\210[\202\343\202\244]\226\\[\202\332\202\244]\221\226[\202\273\202\244]\221\260[\202\274\202\255]\202\314\222\247[\202\277\202\345\202\244]\220\355[ \202\271\202\361]"},
#else
        {"/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain",
         "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain",
         "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain",
         "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain",
         "/bc7fffff/Chapter 4/bcffffff/     Challenge of the Bloody Chain"},
#endif
        {"movie/story04A", "movie/story04B"},
        {story_mode_chapter4_config_triggers, story_mode_chapter4_setup_triggers, story_mode_chapter4_start_triggers, story_mode_chapter4_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!"},
            {"Zerschmettere /bcffbf00/Michael Chain/bcffffff/s Gleiter \nund sei als Erster am Checkpoint!",
             "Zerschmettere /bcffbf00/Michael Chain/bcffffff/s Gleiter \nund sei als Erster am Checkpoint!",
             "Zerschmettere /bcffbf00/Michael Chain/bcffffff/s Gleiter \nund sei als Erster am Checkpoint!"},
            {"Endommagez la machine de /bcffbf00/Michael Chain/bcffffff/ \net franchissez la ligne le premier!",
             "Endommagez la machine de /bcffbf00/Michael Chain/bcffffff/ \net franchissez la ligne le premier!",
             "Endommagez la machine de /bcffbf00/Michael Chain/bcffffff/ \net franchissez la ligne le premier!"},
            {"\241Destroza la nave de /bcffbf00/Michael Chain/bcffffff/ \ny llega primero al punto de control!",
             "\241Destroza la nave de /bcffbf00/Michael Chain/bcffffff/ \ny llega primero al punto de control!",
             "\241Destroza la nave de /bcffbf00/Michael Chain/bcffffff/ \ny llega primero al punto de control!"},
            {"Distruggi la vettura di /bcffbf00/Micheal Chain/bcffffff/ \ne arriva primo!",
             "Distruggi la vettura di /bcffbf00/Micheal Chain/bcffffff/ \ne arriva primo!",
             "Distruggi la vettura di /bcffbf00/Micheal Chain/bcffffff/ \ne arriva primo!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"/bcffbf00/\203}\203C\203P\203\213\203`\203F\201[\203\223/bcffffff/\202\314\203}\203V\203\223\202\360/bc00ffff/\214\202[\202\260\202\253]\224j[\202\315]/bcffffff/\202\265\202\304\n/bc00ffff/\203g\203b\203v/bcffffff/\202\305\203`\203F\203b\203N\203|\203C\203\223\203g\202\311\202\275\202\307\202\350\222\205[\202\302]\202\257\201I",
             "/bcffbf00/\203}\203C\203P\203\213\203`\203F\201[\203\223/bcffffff/\202\314\203}\203V\203\223\202\360/bc00ffff/\214\202[\202\260\202\253]\224j[\202\315]/bcffffff/\202\265\202\304\n/bc00ffff/\203g\203b\203v/bcffffff/\202\305\203`\203F\203b\203N\203|\203C\203\223\203g\202\311\202\275\202\307\202\350\222\205[\202\302]\202\257\201I",
             "/bcffbf00/\203}\203C\203P\203\213\203`\203F\201[\203\223/bcffffff/\202\314\203}\203V\203\223\202\360/bc00ffff/\214\202[\202\260\202\253]\224j[\202\315]/bcffffff/\202\265\202\304\n/bc00ffff/\203g\203b\203v/bcffffff/\202\305\203`\203F\203b\203N\203|\203C\203\223\203g\202\311\202\275\202\307\202\350\222\205[\202\302]\202\257\201I"},
        },
#else
        {
            {"Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!"},
            {"Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!"},
            {"Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!"},
            {"Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!"},
            {"Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!",
             "Crush /bcffbf00/Michael Chain/bcffffff/'s machine\nand hit the checkpoint first!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"A nasty crew stalls /bcffff00/Falcon/bcffffff/ in his\nquest to stop /bc3f7fff/Black Shadow/bcffffff/...",
         "Eine gef\344hrliche Bande h\344lt /bcffff00/Falcon/bcffffff/ bei \nseiner Suche nach /bc3f7fff/Black Shadow/bcffffff/ auf...",
         "Une bande de truands vient ralentir /bcffff00/Falcon/bcffffff/ dans \nsa tentative de stopper /bc3f7fff/Black Shadow/bcffffff/...",
         "Una banda molesta a /bcffff00/Falcon/bcffffff/ mientras \npersigue a /bc3f7fff/Black Shadow/bcffffff/...",
         "Una banda di criminali frena /bcffff00/Falcon/bcffffff/ mentre \ncerca di bloccare /bc3f7fff/Black Shadow/bcffffff/..."},
#elif VERSION == VERSION_JPN
        {"/bc3f7fff/\203u\203\211\203b\203N\203V\203\203\203h\201[/bcffffff/\202\314\224j[\202\315]\211\363[\202\251\202\242]\212\210[\202\251\202\302]\223\256[\202\307\202\244]\202\360\216~[\202\306]\202\337\202\346\202\244\202\306\213}[\202\242\202\273]\202\256\n/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\360\216\327[\202\266\202\341]\226\202[\202\334]\202\267\202\351\216\322[\202\340\202\314]\202\275\202\277\202\252\214\273[\202\240\202\347\202\355]\202\352\202\351\201c"},
#else
        {"A nasty crew stalls /bcffff00/Falcon/bcffffff/ in his\nquest to stop /bc3f7fff/Black Shadow/bcffffff/...",
         "A nasty crew stalls /bcffff00/Falcon/bcffffff/ in his\nquest to stop /bc3f7fff/Black Shadow/bcffffff/...",
         "A nasty crew stalls /bcffff00/Falcon/bcffffff/ in his\nquest to stop /bc3f7fff/Black Shadow/bcffffff/...",
         "A nasty crew stalls /bcffff00/Falcon/bcffffff/ in his\nquest to stop /bc3f7fff/Black Shadow/bcffffff/...",
         "A nasty crew stalls /bcffff00/Falcon/bcffffff/ in his\nquest to stop /bc3f7fff/Black Shadow/bcffffff/..."},
#endif
    },
    {
        5, 41, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 5/bcffffff/   Save Jody!",
         "/bc7fffff/Kapitel 5/bcffffff/   Rette Jody!",
         "/bc7fffff/Chapitre 5/bcffffff/   Sauvez Jody!",
         "/bc7fffff/Cap\355tulo 5/bcffffff/   Falcon salva a Jody",
         "/bc7fffff/Capitolo 5/bcffffff/   Salva Jody!"},
#elif VERSION == VERSION_JPN
        {"\221\3465\230b\201@\203W\203\207\203f\203B\202\360\213~[\202\267\202\255]\202\246\201I"},
#else
        {"/bc7fffff/Chapter 5/bcffffff/     Save Jody!",
         "/bc7fffff/Chapter 5/bcffffff/     Save Jody!",
         "/bc7fffff/Chapter 5/bcffffff/     Save Jody!",
         "/bc7fffff/Chapter 5/bcffffff/     Save Jody!",
         "/bc7fffff/Chapter 5/bcffffff/     Save Jody!"},
#endif
        {"movie/story05A", "movie/story05B"},
        {story_mode_chapter5_config_triggers, story_mode_chapter5_setup_triggers, story_mode_chapter5_start_triggers, story_mode_chapter5_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"The power plant is going to blow!\nEscape within /bc00ffff/50 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/45 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/40 seconds/bcffffff/!"},
            {"Das Kraftwerk wird explodieren! \nDu hast /bc00ffff/50 Sekunden/bcffffff/ zur Flucht.",
             "Das Kraftwerk wird explodieren! \nDu hast /bc00ffff/45 Sekunden/bcffffff/ zur Flucht.",
             "Das Kraftwerk wird explodieren! \nDu hast /bc00ffff/40 Sekunden/bcffffff/ zur Flucht."},
            {"Le r\351acteur va exploser! \nSauvez-vous en moins de /bc00ffff/50 secondes/bcffffff/!",
             "Le r\351acteur va exploser! \nSauvez-vous en moins de /bc00ffff/45 secondes/bcffffff/!",
             "Le r\351acteur va exploser! \nSauvez-vous en moins de /bc00ffff/40 secondes/bcffffff/!"},
            {"\241La central de energ\355a est\341 a punto de explotar! \n\241Escapa en /bc00ffff/50 segundos/bcffffff/!",
             "\241La central de energ\355a est\341 a punto de explotar! \n\241Escapa en /bc00ffff/45 segundos/bcffffff/!",
             "\241La central de energ\355a est\341 a punto de explotar! \n\241Escapa en /bc00ffff/40 segundos/bcffffff/!"},
            {"La centrale elettrica sta per esplodere! \nFuggi entro /bc00ffff/50 secondi/bcffffff/.",
             "La centrale elettrica sta per esplodere! \nFuggi entro /bc00ffff/45 secondi/bcffffff/.",
             "La centrale elettrica sta per esplodere! \nFuggi entro /bc00ffff/40 secondi/bcffffff/."},
        },
#elif VERSION == VERSION_JPN
        {
            {"\224\255[\202\315\202\302]\223d[\202\305\202\361]\217\212[\202\265\202\345]\202\252\224\232[\202\316\202\255]\224\255[\202\315\202\302]\202\265\202\304\202\265\202\334\202\244\201I\n/bc00ffff/50\225b[\202\321\202\345\202\244]/bcffffff/ \210\310[\202\242]\223\340[\202\310\202\242]\202\311/bcffff7f/\222E[\202\276\202\301 ]\217o[\202\265\202\343\202\302]/bcffffff/\202\271\202\346\201I",
             "\224\255[\202\315\202\302]\223d[\202\305\202\361]\217\212[\202\265\202\345]\202\252\224\232[\202\316\202\255]\224\255[\202\315\202\302]\202\265\202\304\202\265\202\334\202\244\201I\n/bc00ffff/45\225b[\202\321\202\345\202\244]/bcffffff/ \210\310[\202\242]\223\340[\202\310\202\242]\202\311/bcffff7f/\222E[\202\276\202\301 ]\217o[\202\265\202\343\202\302]/bcffffff/\202\271\202\346\201I",
             "\224\255[\202\315\202\302]\223d[\202\305\202\361]\217\212[\202\265\202\345]\202\252\224\232[\202\316\202\255]\224\255[\202\315\202\302]\202\265\202\304\202\265\202\334\202\244\201I\n/bc00ffff/40\225b[\202\321\202\345\202\244]/bcffffff/ \210\310[\202\242]\223\340[\202\310\202\242]\202\311/bcffff7f/\222E[\202\276\202\301 ]\217o[\202\265\202\343\202\302]/bcffffff/\202\271\202\346\201I"},
        },
#else
        {
            {"The power plant is going to blow!\nEscape within /bc00ffff/50 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/45 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/40 seconds/bcffffff/!"},
            {"The power plant is going to blow!\nEscape within /bc00ffff/50 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/45 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/40 seconds/bcffffff/!"},
            {"The power plant is going to blow!\nEscape within /bc00ffff/50 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/45 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/40 seconds/bcffffff/!"},
            {"The power plant is going to blow!\nEscape within /bc00ffff/50 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/45 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/40 seconds/bcffffff/!"},
            {"The power plant is going to blow!\nEscape within /bc00ffff/50 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/45 seconds/bcffffff/!",
             "The power plant is going to blow!\nEscape within /bc00ffff/40 seconds/bcffffff/!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"The Federation arrived to help out,\nonly to fall prey to the villain...",
         "Die F\366deration trifft zur Unterst\374tzung ein \nund wird Opfer des B\366sewichts...",
         "La F\351d\351ration vient porter secours, juste \340 temps \npour tomber dans le pi\350ge de /bc3f7fff/Black Shadow/bcffffff/...",
         "La Federaci\363n llega para echar una mano, \npero cae en manos del villano...",
         "La Federazione prova a dare una mano, \nsolo per cadere in una trappola..."},
#elif VERSION == VERSION_JPN
        {"\217P[\202\250\202\273]\202\355\202\352\202\275\222n[\202\277]\210\346[\202\242\202\253]\202\311\223\236[\202\306\202\244 ]\222\205[\202\277\202\341\202\255]\202\265\202\275/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\276\202\301\202\275\202\252\n\213~[\202\253\202\343\202\244]\217\225[ \202\266\202\345]\202\311\227\210[\202\253]\202\304\202\242\202\275\213\342[\202\254\202\361]\211\315[\202\252]\211F[\202\244\202\277]\222\210[\202\343\202\244]\230A[\202\352\202\361]\226M[\202\333\202\244]\202\315\221S[\202\272\202\361]\226\305[\202\337\202\302]\202\265\202\304\202\242\202\275\201c"},
#else
        {"The Federation arrived to help out,\nonly to fall prey to the villain...",
         "The Federation arrived to help out,\nonly to fall prey to the villain...",
         "The Federation arrived to help out,\nonly to fall prey to the villain...",
         "The Federation arrived to help out,\nonly to fall prey to the villain...",
         "The Federation arrived to help out,\nonly to fall prey to the villain..."},
#endif
    },
    {
        6, 42, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 6/bcffffff/   Black Shadow's Trap",
         "/bc7fffff/Kapitel 6/bcffffff/   Black Shadows Falle",
         "/bc7fffff/Chapitre 6/bcffffff/   Le pi\350ge de Black Shadow",
         "/bc7fffff/Cap\355tulo 6/bcffffff/   La trampa de Black Shadow",
         "/bc7fffff/Capitolo 6/bcffffff/   La trappola di Black Shadow"},
#elif VERSION == VERSION_JPN
        {"\221\3466\230b\201@\203u\203\211\203b\203N\203V\203\203\203h\201[\202\314\343\251[\202\355\202\310]"},
#else
        {"/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap",
         "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap",
         "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap",
         "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap",
         "/bc7fffff/Chapter 6/bcffffff/     Black Shadow's Trap"},
#endif
        {"movie/story06A", "movie/story06B"},
        {story_mode_chapter6_config_triggers, story_mode_chapter6_setup_triggers, story_mode_chapter6_start_triggers, story_mode_chapter6_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"The bomb is speed sensitive!\nKeep your speed over /bc00ffff/700 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/750 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/800 km/h/bcffffff/!"},
            {"Die Bombe reagiert auf Geschwindigkeit! \nDu musst schneller als /bc00ffff/700 km/h/bcffffff/ fahren!",
             "Die Bombe reagiert auf Geschwindigkeit! \nDu musst schneller als /bc00ffff/750 km/h/bcffffff/ fahren!",
             "Die Bombe reagiert auf Geschwindigkeit! \nDu musst schneller als /bc00ffff/800 km/h/bcffffff/ fahren!"},
            {"La bombe r\351agit \340 la vitesse! \nRestez au-dessus de /bc00ffff/700 km/h/bcffffff/!",
             "La bombe r\351agit \340 la vitesse! \nRestez au-dessus de /bc00ffff/750 km/h/bcffffff/!",
             "La bombe r\351agit \340 la vitesse! \nRestez au-dessus de /bc00ffff/800 km/h/bcffffff/!"},
            {"\241La bomba es sensible a la velocidad! \n\241No bajes de /bc00ffff/700 km/h/bcffffff/!",
             "\241La bomba es sensible a la velocidad! \n\241No bajes de /bc00ffff/750 km/h/bcffffff/!",
             "\241La bomba es sensible a la velocidad! \n\241No bajes de /bc00ffff/800 km/h/bcffffff/!"},
            {"La bomba \350 sensibile alla velocit\340! \nMantieniti sopra i /bc00ffff/700 km/h/bcffffff/!",
             "La bomba \350 sensibile alla velocit\340! \nMantieniti sopra i /bc00ffff/750 km/h/bcffffff/!",
             "La bomba \350 sensibile alla velocit\340! \nMantieniti sopra i /bc00ffff/800 km/h/bcffffff/!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"\221\254[\202\273\202\255]\223x[\202\307]\202\252\227\216[\202\250]\202\277\202\351\202\306\224\232[\202\316\202\255]\224\255[\202\315\202\302]\202\267\202\351\224\232[\202\316\202\255]\222e[\202\276\202\361]\202\360\216d[\202\265]\212|[\202\251]\202\257\202\347\202\352\202\275\201I\n\216\236[\202\266]\221\254[\202\273\202\255] /bc00ffff/700\203L\203\215/bcffffff/ \210\310[\202\242]\217\343[\202\266\202\345\202\244]\202\305\221\226[\202\315\202\265]\202\350\221\261[\202\302\202\303]\202\257\202\353\201I",
             "\221\254[\202\273\202\255]\223x[\202\307]\202\252\227\216[\202\250]\202\277\202\351\202\306\224\232[\202\316\202\255]\224\255[\202\315\202\302]\202\267\202\351\224\232[\202\316\202\255]\222e[\202\276\202\361]\202\360\216d[\202\265]\212|[\202\251]\202\257\202\347\202\352\202\275\201I\n\216\236[\202\266]\221\254[\202\273\202\255] /bc00ffff/750\203L\203\215/bcffffff/ \210\310[\202\242]\217\343[\202\266\202\345\202\244]\202\305\221\226[\202\315\202\265]\202\350\221\261[\202\302\202\303]\202\257\202\353\201I",
             "\221\254[\202\273\202\255]\223x[\202\307]\202\252\227\216[\202\250]\202\277\202\351\202\306\224\232[\202\316\202\255]\224\255[\202\315\202\302]\202\267\202\351\224\232[\202\316\202\255]\222e[\202\276\202\361]\202\360\216d[\202\265]\212|[\202\251]\202\257\202\347\202\352\202\275\201I\n\216\236[\202\266]\221\254[\202\273\202\255] /bc00ffff/800\203L\203\215/bcffffff/ \210\310[\202\242]\217\343[\202\266\202\345\202\244]\202\305\221\226[\202\315\202\265]\202\350\221\261[\202\302\202\303]\202\257\202\353\201I"},
        },
#else
        {
            {"The bomb is speed sensitive!\nKeep your speed over /bc00ffff/700 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/750 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/800 km/h/bcffffff/!"},
            {"The bomb is speed sensitive!\nKeep your speed over /bc00ffff/700 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/750 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/800 km/h/bcffffff/!"},
            {"The bomb is speed sensitive!\nKeep your speed over /bc00ffff/700 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/750 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/800 km/h/bcffffff/!"},
            {"The bomb is speed sensitive!\nKeep your speed over /bc00ffff/700 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/750 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/800 km/h/bcffffff/!"},
            {"The bomb is speed sensitive!\nKeep your speed over /bc00ffff/700 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/750 km/h/bcffffff/!",
             "The bomb is speed sensitive!\nKeep your speed over /bc00ffff/800 km/h/bcffffff/!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"After saving /bcff7f3f/Jody/bcffffff/, /bcffff00/Falcon/bcffffff/ finally\ncatches up to /bc3f7fff/Black Shadow/bcffffff/...",
         "Nachdem er /bcff7f3f/Jody/bcffffff/ retten konnte, trifft \n/bcffff00/Falcon/bcffffff/ endlich auf /bc3f7fff/Black Shadow/bcffffff/...",
         "Apr\350s avoir sauv\351 /bcff7f3f/Jody/bcffffff/, /bcffff00/Falcon/bcffffff/ se \nretrouve face \340 /bc3f7fff/Black Shadow/bcffffff/.",
         "/bcffff00/Falcon/bcffffff/ salva a /bcff7f3f/Jody/bcffffff/ y por fin \nse enfrenta a /bc3f7fff/Black Shadow/bcffffff/...",
         "Dopo aver salvato /bcff7f3f/Jody/bcffffff/, /bcffff00/Falcon/bcffffff/ riesce \nfinalmente a riprendere /bc3f7fff/Black Shadow/bcffffff/..."},
#elif VERSION == VERSION_JPN
        {"\203W\203\207\203f\203B\202\314\226\275[\202\242\202\314\202\277]\202\360\217\225[\202\275\202\267]\202\257\202\275/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\315\n/bc3f7fff/\203u\203\211\203b\203N\203V\203\203\203h\201[/bcffffff/\202\360\202\302\202\242\202\311\222\307[\202\250]\202\242\202\302\202\337\202\275\201I"},
#else
        {"After saving Jody, /bcffff00/Falcon/bcffffff/ finally\ncatches up to /bc3f7fff/Black Shadow/bcffffff/...",
         "After saving Jody, /bcffff00/Falcon/bcffffff/ finally\ncatches up to /bc3f7fff/Black Shadow/bcffffff/...",
         "After saving Jody, /bcffff00/Falcon/bcffffff/ finally\ncatches up to /bc3f7fff/Black Shadow/bcffffff/...",
         "After saving Jody, /bcffff00/Falcon/bcffffff/ finally\ncatches up to /bc3f7fff/Black Shadow/bcffffff/...",
         "After saving Jody, /bcffff00/Falcon/bcffffff/ finally\ncatches up to /bc3f7fff/Black Shadow/bcffffff/..."},
#endif
    },
    {
        7, 43, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 7/bcffffff/   The F-ZERO Grand Prix",
         "/bc7fffff/Kapitel 7/bcffffff/   Der F-ZERO Grand Prix",
         "/bc7fffff/Chapitre 7/bcffffff/   Le Grand Prix F-ZERO",
         "/bc7fffff/Cap\355tulo 7/bcffffff/   El Grand Prix de F-ZERO",
         "/bc7fffff/Capitolo 7/bcffffff/   Il Gran Premio F-ZERO"},
#elif VERSION == VERSION_JPN
        {"\221\3467\230b\201@F-ZERO\203O\203\211\203\223\203v\203\212"},
#else
        {"/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix",
         "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix",
         "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix",
         "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix",
         "/bc7fffff/Chapter 7/bcffffff/     The F-ZERO Grand Prix"},
#endif
        {"movie/story07A", "movie/story07B"},
        {story_mode_chapter7_config_triggers, story_mode_chapter7_setup_triggers, story_mode_chapter7_start_triggers, story_mode_chapter7_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"Become the Grand Prix champion!",
             "Become the Grand Prix champion!",
             "Become the Grand Prix champion!"},
            {"Werde der Grand Prix Champion!",
             "Werde der Grand Prix Champion!",
             "Werde der Grand Prix Champion!"},
            {"Devenez le champion du Grand Prix!",
             "Devenez le champion du Grand Prix!",
             "Devenez le champion du Grand Prix!"},
            {"\241Convi\351rtete en el campe\363n del Grand Prix!",
             "\241Convi\351rtete en el campe\363n del Grand Prix!",
             "\241Convi\351rtete en el campe\363n del Grand Prix!"},
            {"Diventa il campione del Gran Premio!",
             "Diventa il campione del Gran Premio!",
             "Diventa il campione del Gran Premio!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"\203O\203\211\203\223\203v\203\212/bc00ffff/\227D[\202\344\202\244 ]\217\237[\202\265\202\345\202\244]/bcffffff/\202\360\211\312[\202\315]\202\275\202\271\201I",
             "\203O\203\211\203\223\203v\203\212/bc00ffff/\227D[\202\344\202\244 ]\217\237[\202\265\202\345\202\244]/bcffffff/\202\360\211\312[\202\315]\202\275\202\271\201I",
             "\203O\203\211\203\223\203v\203\212/bc00ffff/\227D[\202\344\202\244 ]\217\237[\202\265\202\345\202\244]/bcffffff/\202\360\211\312[\202\315]\202\275\202\271\201I"},
        },
#else
        {
            {"Become the Grand Prix champion!",
             "Become the Grand Prix champion!",
             "Become the Grand Prix champion!"},
            {"Become the Grand Prix champion!",
             "Become the Grand Prix champion!",
             "Become the Grand Prix champion!"},
            {"Become the Grand Prix champion!",
             "Become the Grand Prix champion!",
             "Become the Grand Prix champion!"},
            {"Become the Grand Prix champion!",
             "Become the Grand Prix champion!",
             "Become the Grand Prix champion!"},
            {"Become the Grand Prix champion!",
             "Become the Grand Prix champion!",
             "Become the Grand Prix champion!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"His death averted, /bcffff00/Falcon/bcffffff/ visits\nthe F-ZERO competition grounds...",
         "Gerade dem Tod entronnen, besucht \n/bcffff00/Falcon/bcffffff/ die F-ZERO Rennstrecken...",
         "Ayant \351chapp\351 \340 la mort, /bcffff00/Falcon/bcffffff/ \nse rend sur le circuit F-ZERO...",
         "Habiendo esquivado a la muerte, /bcffff00/Falcon/bcffffff/ acude \nal recinto de competici\363n de F-ZERO... ",
         "/bcffff00/Falcon/bcffffff/, scampato il pericolo, visita \ni tracciati di gara di F-ZERO..."},
#elif VERSION == VERSION_JPN
        {"\213\343[\202\253\202\343\202\244]\216\200[\202\265]\202\311\210\352[\202\242\202\301 ]\220\266[\202\265\202\345\202\244]\202\360\223\276[\202\246]\202\275/bcffff00/\203L\203\203\203v\203e\203\223\203t\203@\203\213\203R\203\223/bcffffff/\202\315\nF-ZERO\203O\203\211\203\223\203v\203\212\202\306\202\242\202\244\220\355[\202\271\202\361 ]\217\352[\202\266\202\345\202\244]\202\326\225\213[\202\250\202\340\202\336]\202\255\201c"},
#else
        {"His death averted, /bcffff00/Falcon/bcffffff/ visits\nthe F-ZERO competition grounds...",
         "His death averted, /bcffff00/Falcon/bcffffff/ visits\nthe F-ZERO competition grounds...",
         "His death averted, /bcffff00/Falcon/bcffffff/ visits\nthe F-ZERO competition grounds...",
         "His death averted, /bcffff00/Falcon/bcffffff/ visits\nthe F-ZERO competition grounds...",
         "His death averted, /bcffff00/Falcon/bcffffff/ visits\nthe F-ZERO competition grounds..."},
#endif
    },
    {
        8, 44, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 8/bcffffff/   Secrets of the Champion Belt",
         "/bc7fffff/Kapitel 8/bcffffff/   Die Geheimnisse des Siegerg\374rtels",
         "/bc7fffff/Chapitre 8/bcffffff/   Le secret des ceintures",
         "/bc7fffff/Cap\355tulo 8/bcffffff/   El secreto de los cinturones",
         "/bc7fffff/Capitolo 8/bcffffff/   I segreti della cintura del campione"},
#elif VERSION == VERSION_JPN
        {"\221\3468\230b\201@\203`\203\203\203\223\203s\203I\203\223\203x\203\213\203g\202\314\224\351[\202\320]\226\247[\202\335\202\302]"},
#else
        {"/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt",
         "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt",
         "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt",
         "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt",
         "/bc7fffff/Chapter 8/bcffffff/     Secrets of the Champion Belt"},
#endif
        {"movie/story08A", "movie/story08B"},
        {story_mode_chapter8_config_triggers, NULL, story_mode_chapter8_start_triggers, story_mode_chapter8_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!"},
            {"Gewinne den Kampf gegen /bc00ff00/Deathborn/bcffffff/! \nFahre als Erster durch das Ziel!",
             "Gewinne den Kampf gegen /bc00ff00/Deathborn/bcffffff/! \nFahre als Erster durch das Ziel!",
             "Gewinne den Kampf gegen /bc00ff00/Deathborn/bcffffff/! \nFahre als Erster durch das Ziel!"},
            {"Remportez le duel contre /bc00ff00/Deathborn/bcffffff/! \nPassez la ligne le premier pour gagner!",
             "Remportez le duel contre /bc00ff00/Deathborn/bcffffff/! \nPassez la ligne le premier pour gagner!",
             "Remportez le duel contre /bc00ff00/Deathborn/bcffffff/! \nPassez la ligne le premier pour gagner!"},
            {"\241Derrota a /bc00ff00/Deathborn/bcffffff/! \n\241Llega primero a la meta!",
             "\241Derrota a /bc00ff00/Deathborn/bcffffff/! \n\241Llega primero a la meta!",
             "\241Derrota a /bc00ff00/Deathborn/bcffffff/! \n\241Llega primero a la meta!"},
            {"Vinci la sfida con /bc00ff00/Deathborn/bcffffff/! \nArriva primo per vincere!",
             "Vinci la sfida con /bc00ff00/Deathborn/bcffffff/! \nArriva primo per vincere!",
             "Vinci la sfida con /bc00ff00/Deathborn/bcffffff/! \nArriva primo per vincere!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"/bc00ff00/\203f\203X\203{\201[\203\223/bcffffff/\202\306\202\314\203o\203g\203\213\202\311\217\237[\202\265\202\345\202\244]\227\230[\202\350]\202\271\202\346\201I\n\221\212[\202\240\202\242]\216\350[\202\304]\202\346\202\350\220\346[\202\263\202\253]\202\311/bc00ffff/\203S\201[\203\213/bcffffff/\202\267\202\352\202\316\217\237[\202\251]\202\277\202\276\201I",
             "/bc00ff00/\203f\203X\203{\201[\203\223/bcffffff/\202\306\202\314\203o\203g\203\213\202\311\217\237[\202\265\202\345\202\244]\227\230[\202\350]\202\271\202\346\201I\n\221\212[\202\240\202\242]\216\350[\202\304]\202\346\202\350\220\346[\202\263\202\253]\202\311/bc00ffff/\203S\201[\203\213/bcffffff/\202\267\202\352\202\316\217\237[\202\251]\202\277\202\276\201I",
             "/bc00ff00/\203f\203X\203{\201[\203\223/bcffffff/\202\306\202\314\203o\203g\203\213\202\311\217\237[\202\265\202\345\202\244]\227\230[\202\350]\202\271\202\346\201I\n\221\212[\202\240\202\242]\216\350[\202\304]\202\346\202\350\220\346[\202\263\202\253]\202\311/bc00ffff/\203S\201[\203\213/bcffffff/\202\267\202\352\202\316\217\237[\202\251]\202\277\202\276\201I"},
        },
#else
        {
            {"Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!"},
            {"Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!"},
            {"Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!"},
            {"Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!"},
            {"Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!",
             "Win the battle with /bc00ff00/Deathborn/bcffffff/!\nReach the goal first to win!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"/bcffff00/Falcon/bcffffff/ sets out to meet /bc00ff00/Deathborn/bcffffff/,\nknowing he must not lose...",
         "/bcffff00/Falcon/bcffffff/ macht sich bereit, /bc00ff00/Deathborn/bcffffff/ zu \ntreffen - wissend, dass er nicht verlieren darf...",
         "/bcffff00/Falcon/bcffffff/ part rencontrer /bc00ff00/Deathborn/bcffffff/, \nsachant qu'il ne doit pas perdre...",
         "/bcffff00/Falcon/bcffffff/ parte al encuentro de /bc00ff00/Deathborn/bcffffff/. \nSabe que no puede perder...",
         "/bcffff00/Falcon/bcffffff/ si prepara ad incontrare /bc00ff00/Deathborn/bcffffff/, \nsapendo che non pu\362 perdere..."},
#elif VERSION == VERSION_JPN
        {"/bc00ff00/\203f\203X\203{\201[\203\223/bcffffff/\202\251\202\347\217\237[\202\265\202\345\202\244]\225\211[\202\324]\202\360\222\247[\202\242\202\307]\202\334\202\352\202\275/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\315\n\225K[\202\320\202\301 ]\217\237[\202\265\202\345\202\244]\202\360\213\271[\202\336\202\313]\202\311\224\351[\202\320]\202\337\202\304 \221\316[\202\275\202\242]\214\210[\202\257\202\302]\202\314\217\352[\202\316]\202\326\202\306\214\374[\202\336]\202\251\202\301\202\275\201c"},
#else
        {"/bcffff00/Falcon/bcffffff/ sets out to meet /bc00ff00/Deathborn/bcffffff/,\nknowing he must not lose...",
         "/bcffff00/Falcon/bcffffff/ sets out to meet /bc00ff00/Deathborn/bcffffff/,\nknowing he must not lose...",
         "/bcffff00/Falcon/bcffffff/ sets out to meet /bc00ff00/Deathborn/bcffffff/,\nknowing he must not lose...",
         "/bcffff00/Falcon/bcffffff/ sets out to meet /bc00ff00/Deathborn/bcffffff/,\nknowing he must not lose...",
         "/bcffff00/Falcon/bcffffff/ sets out to meet /bc00ff00/Deathborn/bcffffff/,\nknowing he must not lose..."},
#endif
    },
    {
        9, 45, 0, 0,
#if VERSION == VERSION_PAL
        {"/bc7fffff/Chapter 9/bcffffff/   Finale: Enter the Creators",
         "/bc7fffff/Kapitel 9/bcffffff/   Finale: Die Sch\366pfer warten auf dich",
         "/bc7fffff/Chapitre 9/bcffffff/   Finale: l'arriv\351e des cr\351ateurs",
         "/bc7fffff/Cap\355tulo 9/bcffffff/   Desenlace: los Creadores",
         "/bc7fffff/Capitolo 9/bcffffff/   Finale: arrivano i creatori"},
#elif VERSION == VERSION_JPN
        {"\221\3469\230b\201@\221n[\203N\203\212]\221\242[\203G\203C]\216\345[\203^\201[]\202\306\202\314\215\305[\202\263\202\242 ]\217I[\202\265\202\343\202\244]\214\210[ \202\257\202\301]\220\355[ \202\271\202\361]"},
#else
        {"/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators",
         "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators",
         "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators",
         "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators",
         "/bc7fffff/Chapter 9/bcffffff/     Finale: Enter the Creators"},
#endif
        {"movie/story09A", "movie/story09B"},
        {story_mode_chapter9_config_triggers, story_mode_chapter9_setup_triggers, story_mode_chapter9_start_triggers, story_mode_chapter9_race_triggers},
        "UNDER\nCONSTRUCTION",
#if VERSION == VERSION_PAL
        {
            {"Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!"},
            {"Bezwinge die /bcffff7f/Top-Geister/bcffffff/!\nFahre als Erster durch das Ziel!",
             "Bezwinge die /bcffff7f/Top-Geister/bcffffff/!\nFahre als Erster durch das Ziel!",
             "Bezwinge die /bcffff7f/Top-Geister/bcffffff/!\nFahre als Erster durch das Ziel!"},
            {"Affrontez le fant\364me des /bcffff7f/cr\351ateurs/bcffffff/ \net passez la ligne le premier!",
             "Affrontez le fant\364me des /bcffff7f/cr\351ateurs/bcffffff/ \net passez la ligne le premier!",
             "Affrontez le fant\364me des /bcffff7f/cr\351ateurs/bcffffff/ \net passez la ligne le premier!"},
            {"\241Consigue vencer al /bcffff7f/Creador/bcffffff/! \n\241Llega primero a la meta y gana!",
             "\241Consigue vencer al /bcffff7f/Creador/bcffffff/! \n\241Llega primero a la meta y gana!",
             "\241Consigue vencer al /bcffff7f/Creador/bcffffff/! \n\241Llega primero a la meta y gana!"},
            {"Ottieni lo /bcffff7f/Staff Fantasma/bcffffff/! \nArriva primo e vinci!",
             "Ottieni lo /bcffff7f/Staff Fantasma/bcffffff/! \nArriva primo e vinci!",
             "Ottieni lo /bcffff7f/Staff Fantasma/bcffffff/! \nArriva primo e vinci!"},
        },
#elif VERSION == VERSION_JPN
        {
            {"/bcffff7f/\203X\203^\203b\203t\203S\201[\203X\203g/bcffffff/\202\306\202\314\203o\203g\203\213\202\311\217\237[\202\265\202\345\202\244]\227\230[\202\350]\202\271\202\346\201I\n\220\346[\202\263\202\253]\202\311/bc00ffff/\203S\201[\203\213/bcffffff/\202\267\202\352\202\316\217\237[\202\251]\202\277\202\276\201I",
             "/bcffff7f/\203X\203^\203b\203t\203S\201[\203X\203g/bcffffff/\202\306\202\314\203o\203g\203\213\202\311\217\237[\202\265\202\345\202\244]\227\230[\202\350]\202\271\202\346\201I\n\220\346[\202\263\202\253]\202\311/bc00ffff/\203S\201[\203\213/bcffffff/\202\267\202\352\202\316\217\237[\202\251]\202\277\202\276\201I",
             "/bcffff7f/\203X\203^\203b\203t\203S\201[\203X\203g/bcffffff/\202\306\202\314\203o\203g\203\213\202\311\217\237[\202\265\202\345\202\244]\227\230[\202\350]\202\271\202\346\201I\n\220\346[\202\263\202\253]\202\311/bc00ffff/\203S\201[\203\213/bcffffff/\202\267\202\352\202\316\217\237[\202\251]\202\277\202\276\201I"},
        },
#else
        {
            {"Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!"},
            {"Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!"},
            {"Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!"},
            {"Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!"},
            {"Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!",
             "Conquer the /bcffff7f/Staff Ghost/bcffffff/!\nMake it to the goal first and win!"},
        },
#endif
#if VERSION == VERSION_PAL
        {"With the Ultimate Champion's Belt\nin hand, /bcffff00/Falcon/bcffffff/ can relax. But...",
         "/bcffff00/Falcon/bcffffff/ k\366nnte sich entspannen, hat er doch den \nultimativen G\374rtel des Champions in H\344nden, aber...",
         "Avec l'ultime ceinture de champion en sa possession, \n/bcffff00/Falcon/bcffffff/ peut enfin se reposer. Mais...",
         "Ahora que tiene el cintur\363n de ganador absoluto, \n/bcffff00/Falcon/bcffffff/ puede respirar tranquilo. Y sin embargo...",
         "Ottenuta la Cintura di Campione Assoluto, \n/bcffff00/Falcon/bcffffff/ potrebbe rilassarsi, ma... "},
#elif VERSION == VERSION_JPN
        {"\213\206[\202\253\202\343\202\244 ]\213\311[ \202\253\202\345\202\255]\202\314\203`\203\203\203\223\203s\203I\203\223\203x\203\213\203g\202\360\216\350[\202\304]\202\311\223\374[\202\242]\202\352\202\275\n/bcffff00/\203t\203@\203\213\203R\203\223/bcffffff/\202\315\225\275[\202\326\202\242]\211\270[\202\250\202\361]\202\310\223\372[\202\320]\201X[\202\321]\202\360\221\227[\202\250\202\255]\202\301\202\304\202\242\202\275\202\252\201c"},
#else
        {"With the Ultimate Champion's Belt\nin hand, /bcffff00/Falcon/bcffffff/ can relax. But...",
         "With the Ultimate Champion's Belt\nin hand, /bcffff00/Falcon/bcffffff/ can relax. But...",
         "With the Ultimate Champion's Belt\nin hand, /bcffff00/Falcon/bcffffff/ can relax. But...",
         "With the Ultimate Champion's Belt\nin hand, /bcffff00/Falcon/bcffffff/ can relax. But...",
         "With the Ultimate Champion's Belt\nin hand, /bcffff00/Falcon/bcffffff/ can relax. But..."},
#endif
    },
};

u32 story_mode_mini_stage_bitmaps[10] = {0xA4, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC};
void *story_mode_light_buffer = 0;
s32 story_mode_wait_timer = 0;
s32 story_mode_pause_menu_timer = 0;
s32 story_mode_frame_count = 0;
StoryProgress *story_mode_progress;
const StoryChapter *story_mode_chapter;
TaskManager *story_mode_main_event_manager;
TaskManager *story_mode_draw_event_manager;
s32 story_mode_first_race_start;
s32 story_mode_is_paused;
s32 story_mode_window_open;
s32 story_mode_window_open_speed;
s32 story_mode_select_step;
s32 story_mode_select_arrow_timers[2];
s32 story_mode_mission_scroll_y;
s32 story_mode_mission_scroll_speed;
s32 story_mode_mini_stage;
StoryContext story_mode_scenario_context;
s32 story_mode_quit_request;
s32 story_mode_scenario_ended;
u32 story_mode_race_flags;
/* Unknown retail object: .bss 0x2A4, 0x16BC bytes. No code or data in any REL refers to it. */
u32 story_mode_unused_5820_bytes[0x5AF];

/* fzgx:begin _prolog */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
void _prolog(void) {
    story_mode_progress = &story_progress;
    story_mode_chapter = &story_mode_chapters[story_mode_progress->chapter];
    story_mode_progress->car = 6;
    debug_text_clear();
    story_mode_main_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(4), "story_mode.c", VERSION_SELECT(333, 333, 313));
    story_mode_draw_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(4), "story_mode.c", VERSION_SELECT(334, 334, 314));
    event_init(story_mode_main_event_manager, 4);
    event_init(story_mode_draw_event_manager, 4);
    story_mode_first_race_start = 1;
    system_cursor.countdown = 0;
    system_cursor.selected = 0;
    if (mode_prev == 1 && story_mode_progress->return_submode == 0x86) {
        story_progress.save_state = 0;
    }
    if (mode_prev == 8 && story_mode_progress->chapter == 0) {
        game_progress_set_chapter_cleared(0, 0);
    }
    if (mode_prev == 8 && story_mode_progress->return_submode == 0x89) {
        if (movie_display.skipped & 2) {
            mode_next_submode = 0x87;
        } else {
            mode_next_submode = 0x89;
        }
    } else {
        mode_next_submode = story_mode_progress->return_submode;
    }
    if (story_seen_chapters == 0xFFFF) {
        story_seen_chapters = game_progress.story[0].chapters_owned;
        mode_next_submode = 0x86;
    }
    story_mode_light_buffer = alloc_from_heap(__OSCurrHeap, light_calc_buf_size(0x20, 0x20, 0x40), "story_mode.c", VERSION_SELECT(390, 390, 370));
    light_init_buf(story_mode_light_buffer);
    event_set("LightMain", (TaskCallback)LightMain, story_mode_light_buffer, 2);
    rel_loader_mode_main = story_mode_main;
    rel_loader_mode_draw = story_mode_draw;
    rel_loader_submode_init = story_mode_submode_init;
}
/* fzgx:end _prolog */

/* fzgx:begin story_mode_main */
void story_mode_main(void) {
    story_mode_frame_count++;
}
/* fzgx:end story_mode_main */

/* fzgx:begin story_mode_draw */
void story_mode_draw(void) {
    if (story_mode_is_paused == 0 && memcard_get_busy_slots() == 0) {
        event_set_manager(story_mode_main_event_manager);
        event_exec();
        if (story_mode_wait_timer > 0) {
            story_mode_wait_timer--;
        }
    }
    if (story_mode_pause_menu_timer > 0) {
        story_mode_pause_menu_timer--;
    }
    timer_set_main_events_done();
    event_set_manager(story_mode_draw_event_manager);
    if ((s8)camera_get_mode() == -1) {
        event_exec();
    } else {
        camera_setup_view(0);
        background_call_view_hook();
        hud_draw_view();
        event_exec();
        camera_reset_viewport(0);
        hud_draw_screen();
    }
}
/* fzgx:end story_mode_draw */

/* fzgx:begin _epilog */
void _epilog(void) {
    timer_clear_unread_flag();
    debug_text_clear();
    alloc_free_to_heap(__OSCurrHeap, story_mode_light_buffer, "story_mode.c", VERSION_SELECT(478, 478, 458));
    event_set_manager(story_mode_main_event_manager);
    event_exit();
    event_set_manager(story_mode_draw_event_manager);
    event_exit();
    sprite_exit_objects();
}
/* fzgx:end _epilog */

/* fzgx:begin story_mode_submode_init */
StoryModeEntry story_mode_submode_table[19] = {
    {"SMD_STORY_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_START", story_mode_start_init, story_mode_start_main, story_mode_start_exit},
    {"SMD_STORY_SEL_SCN", story_mode_sel_scn_init, story_mode_sel_scn_main, story_mode_sel_scn_exit},
    {"SMD_STORY_OPENING", story_mode_opening_init, story_mode_opening_main, story_mode_opening_exit},
    {"SMD_STORY_MISSION", story_mode_mission_init, story_mode_mission_main, story_mode_mission_exit},
    {"SMD_STORY_CAR_SETTING", story_mode_car_setting_init, story_mode_car_setting_main, story_mode_car_setting_exit},
    {"SMD_STORY_RACE_START", story_mode_race_start_init, story_mode_race_start_main, story_mode_race_start_exit},
    {"SMD_STORY_RACE", story_mode_race_init, story_mode_race_main, story_mode_race_exit},
    {"SMD_STORY_RACE_RESULT", story_mode_race_result_init, story_mode_race_result_main, story_mode_race_result_exit},
    {"SMD_STORY_RACE_FALLOUT", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_RACE_BROKEN", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_NEXT", story_mode_next_init, story_mode_next_main, story_mode_next_exit},
    {"SMD_STORY_FAIL", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_MOVIE", story_mode_movie_init, story_mode_movie_main, story_mode_movie_exit},
    {"SMD_STORY_ENDING", story_mode_ending_init, story_mode_ending_main, story_mode_ending_exit},
    {"SMD_STORY_AFT_ENDING", story_mode_aft_ending_init, story_mode_aft_ending_main, story_mode_aft_ending_exit},
    {"SMD_STORY_GAMEOVER", story_mode_gameover_init, story_mode_gameover_main, story_mode_gameover_exit},
    {"SMD_STORY_DMY1", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_STORY_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
};

void story_mode_submode_init(void) {
    StoryModeEntry *entry = story_mode_submode_table;

    entry += mode_current_submode - 133;

    rel_loader_submode_main = entry->main;
    rel_loader_submode_exit = entry->exit;
    entry->init();
}
/* fzgx:end story_mode_submode_init */

/* fzgx:begin story_mode_start_init */
void story_mode_start_init(void) {
    story_mode_wait_for_loads();
    fade_clear_active();
    screen_fade_set_alpha(0.0f);
    story_mode_progress->chapter = 0;
    story_mode_progress->car = 6;
    story_mode_progress->difficulty = 0;
    story_mode_progress->rival_car = -1;
    story_mode_progress->show_rank_tags = 0;
    story_mode_progress->chapter = 0;
    while (story_mode_progress->chapter <= 10 && game_progress_is_chapter_cleared(0, story_mode_progress->chapter) != 0 &&
           game_progress_is_chapter_owned(0, story_mode_progress->chapter + 1) != 0) {
        story_mode_progress->chapter++;
    }
    if (story_mode_progress->chapter >= 10) {
        story_mode_progress->chapter = 9;
    }
    if (game_progress_is_chapter_owned(0, 0) == 0) {
        game_progress_set_chapter_owned(0, 0);
        story_progress.save_state = 1;
    }
}
/* fzgx:end story_mode_start_init */

/* fzgx:begin story_mode_start_main */
void story_mode_start_main(void) {
    mode_next_submode = 135;
}
/* fzgx:end story_mode_start_main */

/* fzgx:begin story_mode_start_exit */
// story_mode_start_exit: empty in retail (single blr).
void story_mode_start_exit(void) {
}
/* fzgx:end story_mode_start_exit */

/* fzgx:begin story_mode_sel_scn_init */
void story_mode_sel_scn_init(void) {
    char buf[56];
    u8 i;

    story_mode_wait_for_loads();
    fade_clear_active();
    screen_fade_set_alpha(0.0f);
    sound_scene_begin();
    bitmap_load(0xBA);
    bitmap_load(0x9A);
    bitmap_load(0x9B);
    scene_models_load(1);
    scene_models_load(6);
    load_free_all_slots();
    load_queue_reset_aram_cursor();
    {
        u32 heap = alloc_switch_to_main_heap();

        if (story_progress.save_state != 1) {
            s32 size = OSCheckHeap(__OSCurrHeap) - 0x10000;

#if VERSION == VERSION_PAL
            if (size > 0x1E000) {
                story_mode_stream_buffer = (uintptr_t)alloc_from_heap(__OSCurrHeap, size, "story_mode.c", 608);
                load_queue_set_stream_buffer(story_mode_stream_buffer, size);
            }
#else
            story_mode_stream_buffer = (uintptr_t)alloc_from_heap(__OSCurrHeap, size, "story_mode.c", VERSION_SELECT(607, 607, 587));
            load_queue_set_stream_buffer(story_mode_stream_buffer, size);
#endif
        }
        bitmap_preload(0xBA);
        bitmap_preload(0x9A);
        bitmap_preload(0x9B);
        scene_models_preload(1);
        scene_models_preload(6);
        if (story_mode_stream_buffer != -1) {
            load_queue_reset_stream_buffer();
            load_queue_call(story_mode_free_stream_buffer, &story_mode_stream_buffer);
        }
        OSSetCurrentHeap(heap);
    }
    sprintf(buf, "movie/story00.txt");
    load_queue_file(buf, 1);
    for (i = 1; i < 10; i++) {
        sprintf(buf, "movie/story%02dA.txt", i);
        load_queue_file(buf, 1);
        sprintf(buf, "movie/story%02dB.txt", i);
        load_queue_file(buf, 1);
    }
    story_mode_window_open = 0;
    story_mode_window_open_speed = 10;
    story_mode_select_step = 1;
    story_mode_next_select_step = -1;
    story_mode_wait_timer = 0;
    fade_begin(1, 0x1E, story_mode_draw_event_manager);
    sound_bgm_play(sound_streams->bgm, 0x2E);
}
/* fzgx:end story_mode_sel_scn_init */

/* fzgx:begin story_mode_sel_scn_main */
void story_mode_sel_scn_main(void) {
    s32 delta = 0;

    story_mode_disp_chapter_select();
    if (story_progress.save_state == 1) {
        memcard_init_game_save();
        story_progress.save_state = 2;
    }
    if (story_progress.save_state == 2) {
        if (memcard_update_game_save() == 0 && memcard_get_busy_slots() == 0) {
            story_progress.save_state = 0;
        } else {
            return;
        }
    }
    if (story_mode_select_arrow_timers[0] > 0) {
        story_mode_select_arrow_timers[0]--;
    }
    if (story_mode_select_arrow_timers[1] > 0) {
        story_mode_select_arrow_timers[1]--;
    }
    if (story_mode_window_open_speed != 0) {
        story_mode_window_open += story_mode_window_open_speed;
        if (story_mode_window_open > 200) {
            story_mode_window_open = 200;
            story_mode_window_open_speed = 0;
        } else if (story_mode_window_open < 0) {
            story_mode_window_open = 0;
            if (story_mode_next_select_step != -1) {
                story_mode_window_open_speed *= -1;
            } else {
                story_mode_window_open_speed = 0;
            }
        } else {
            return;
        }
    }
    if (story_mode_next_select_step != -1) {
        story_mode_select_step = story_mode_next_select_step;
        story_mode_next_select_step = -1;
    }
    if (fade_is_active() != 0) {
        return;
    }
    if (story_mode_wait_timer == 1) {
        switch (story_mode_select_step) {
        case 4:
            mode_next = 1;
            break;
        case 3:
            mode_next_submode = 0x88;
            break;
        }
    } else if (story_mode_wait_timer == 0) {
        switch (story_mode_select_step) {
        case 1:
            if (PAD_BIT(pad_buttons[story_mode_progress->port].repeat.buttons, 1) || PAD_BIT(pad_buttons[story_mode_progress->port].repeat.analog, 1)) {
                story_mode_select_arrow_timers[1] = 15;
                delta = 1;
                story_mode_select_arrow_timers[0] = 0;
            } else if (PAD_BIT(pad_buttons[story_mode_progress->port].repeat.buttons, 0) || PAD_BIT(pad_buttons[story_mode_progress->port].repeat.analog, 0)) {
                story_mode_select_arrow_timers[0] = 15;
                delta = -1;
                story_mode_select_arrow_timers[1] = 0;
            }
            if (story_mode_progress->chapter + delta < 0 || story_mode_progress->chapter + delta > 9) {
                story_mode_select_arrow_timers[0] = 0;
                delta = 0;
                story_mode_select_arrow_timers[1] = 0;
            }
            if (!(game_progress.story[0].chapters_owned & (0x8000 >> (story_mode_progress->chapter + delta)))) {
                story_mode_select_arrow_timers[0] = 0;
                delta = 0;
                story_mode_select_arrow_timers[1] = 0;
            }
            if (delta != 0) {
                sound_se_play(0xA9010000);
            }
            story_mode_progress->chapter += delta;
            if (PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 8) && game_progress_is_chapter_owned(0, story_mode_progress->chapter) != 0) {
                if (story_mode_progress->chapter > 0 && game_progress_is_chapter_owned(1, story_mode_progress->chapter) != 0) {
                    story_mode_next_select_step = 2;
                    story_mode_window_open_speed = -10;
                    for (story_mode_progress->difficulty = 0; story_mode_progress->difficulty < 2 && game_progress_is_chapter_cleared(story_mode_progress->difficulty, story_mode_progress->chapter) != 0;
                         story_mode_progress->difficulty++) {
                    }
                    sound_se_play(0xA9010100);
                } else {
                    story_mode_progress->difficulty = 0;
                    story_mode_select_step = 3;
                    story_mode_wait_timer = 0x20;
                    story_mode_window_open_speed = -10;
                    fade_begin(0, 0x1E, story_mode_draw_event_manager);
                    sound_se_play(0xA9010100);
                    sound_fade_flags |= 0x24;
                }
#if VERSION == VERSION_JPN
            }
            if (PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 9)) {
#else
            } else if (PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 9)) {
#endif
                race_select.flags = 0;
                story_mode_wait_timer = 0x20;
                fade_begin(0, 0x1E, story_mode_draw_event_manager);
                story_mode_next_select_step = 4;
                sound_se_play(0xA9010200);
                sound_fade_flags |= 0x24;
            }
            break;
        case 2:
            if ((PAD_BIT(pad_buttons[story_mode_progress->port].repeat.buttons, 1) || PAD_BIT(pad_buttons[story_mode_progress->port].repeat.analog, 1)) &&
                story_mode_progress->difficulty < 2 && game_progress_is_chapter_owned(story_mode_progress->difficulty + 1, story_mode_progress->chapter) != 0) {
                story_mode_progress->difficulty++;
                story_mode_frame_count = 0;
                sound_se_play(0xA9010000);
            } else if ((PAD_BIT(pad_buttons[story_mode_progress->port].repeat.buttons, 0) || PAD_BIT(pad_buttons[story_mode_progress->port].repeat.analog, 0)) &&
                       story_mode_progress->difficulty > 0 && game_progress_is_chapter_owned(story_mode_progress->difficulty - 1, story_mode_progress->chapter) != 0) {
                story_mode_progress->difficulty--;
                story_mode_frame_count = 0;
                sound_se_play(0xA9010000);
            }
            if (PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 8)) {
                story_mode_select_step = 3;
                story_mode_wait_timer = 0x20;
                story_mode_window_open_speed = -10;
                fade_begin(0, 0x1E, story_mode_draw_event_manager);
                sound_se_play(0xA9010100);
                story_mode_frame_count = 0;
                sound_fade_flags |= 0x24;
#if VERSION == VERSION_JPN
            }
            if (PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 9)) {
#else
            } else if (PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 9)) {
#endif
                story_mode_window_open_speed = -10;
                story_mode_next_select_step = 1;
                sound_se_play(0xA9010200);
            }
            break;
        }
    }
}
/* fzgx:end story_mode_sel_scn_main */

/* fzgx:begin story_mode_sel_scn_exit */
void story_mode_sel_scn_exit(void) {
    char buf[40];
    s32 n;
    u32 index;

    scene_models_free(6);
    scene_models_free(1);
    bitmap_free(100);
    bitmap_free(155);
    bitmap_free(154);
    bitmap_free(186);
    story_mode_chapter = &story_mode_chapters[story_mode_progress->chapter];
    story_mode_wait_for_loads();
    sprintf(buf, "stage/selst%02d.tpl.lz", story_mode_chapter->course);
    load_queue_file(buf, 1);
    sprintf(buf, "stage/selst%02d.gma.lz", story_mode_chapter->course);
    load_queue_file(buf, 1);
    n = story_mode_chapter->course - 0x24;
    index = n < 0 ? 0 : (n > 9 ? 9 : n);
    bitmap_preload(story_mode_mini_stage_bitmaps[index]);
    sound_scene_end();
}
/* fzgx:end story_mode_sel_scn_exit */

/* fzgx:begin story_mode_opening_init */
void story_mode_opening_init(void) {
    fade_begin(1, 30, story_mode_draw_event_manager);
}
/* fzgx:end story_mode_opening_init */

/* fzgx:begin story_mode_opening_main */
static inline void movie_params_init(void) {
    movie_display.language = main_language;
    movie_display.skip_mask = 7;
    movie_display.furigana = 1;
    movie_display.background = 0;
    movie_display.kind = 0;
    movie_display.width = 640;
    movie_display.height = 336;
    movie_display.x = 0;
    movie_display.y = 0;
    movie_display.scale_x = 1.0f;
    movie_display.scale_y = 1.0f;
    movie_display.logo = 0;
    movie_display.pad_port = -1;
    movie_display.volume = -1;
    movie_display.skipped = 0;
}

void story_mode_opening_main(void) {
    if (story_mode_chapter->movie[0] != NULL) {
        strcpy(movie_script_commands[0], story_mode_chapter->movie[0]);
        strcpy(movie_script_commands[1], "end");
        movie_params_init();
        movie_display.skip_mask = 6;
        if (story_seen_chapters & (0x8000 >> story_mode_progress->chapter)) {
            movie_display.skip_mask |= 1;
        }
        mode_next = 8;
        story_mode_progress->return_submode = 137;
    } else {
        mode_next_submode = 144;
    }
}
/* fzgx:end story_mode_opening_main */

/* fzgx:begin story_mode_opening_exit */
// story_mode_opening_exit: empty in retail (single blr).
void story_mode_opening_exit(void) {
}
/* fzgx:end story_mode_opening_exit */

/* fzgx:begin story_mode_mission_init */
typedef struct CarLoadEntry {
    u8 pad_0[2];
    s16 car;
    u32 lod_mask;
    u8 color_mask;
    u8 pad_9[0x17];
} CarLoadEntry;

void story_mode_mission_init(void) {
    CarLoadEntry load_entry;
    s32 n;
    s32 index;

    story_mode_wait_timer = 0;
    story_mode_window_open = 0;
    story_mode_window_open_speed = 10;
    story_mode_mission_scroll_y = 0;
    story_mode_mission_scroll_speed = 0;
    story_mode_select_step = 0;
    story_mode_wait_for_loads();
    bitmap_load(0xBA);
    bitmap_load(0x9A);
    bitmap_load(0x9B);
    n = story_mode_chapter->course - 0x24;
    index = n < 0 ? 0 : (n > 9 ? 9 : n);
    bitmap_load(story_mode_mini_stage_bitmaps[index]);
    load_queue_file("vehicle/vehicle_sel.arc.lz", 1);
    scene_models_load(1);
    sels_init_mini_stage(story_mode_draw_event_manager, &story_mode_mini_stage, 7, (u8 *)&story_mode_chapter->course);
    fade_begin(1, 0x1E, story_mode_draw_event_manager);
    load_entry.car = story_mode_progress->car;
    load_entry.lod_mask = 2;
    load_entry.color_mask = 0x10;
    bitmap_preload(0x30);
    av_file_change_dir("vehicle");
    load_queue_file("carcmntex.tpl", 1);
    car_preload(&load_entry);
    av_file_change_dir("../");
    load_queue_file(sels_get_rob_arc_path(load_entry.car, load_entry.lod_mask), 1);
    sound_scene_begin();
    sound_bgm_play(sound_streams->bgm, 0x2E);
    sels_music_0_on = 0;
    sels_music_1_on = 0;
}
/* fzgx:end story_mode_mission_init */

/* fzgx:begin story_mode_mission_main */
void story_mode_mission_main(void) {
    story_mode_disp_mission();
    if (story_mode_window_open_speed != 0) {
        story_mode_window_open += story_mode_window_open_speed;
        if (story_mode_window_open > 200) {
            story_mode_window_open = 200;
            story_mode_window_open_speed = 0;
            story_mode_mission_scroll_y = 360;
            story_mode_mission_scroll_speed = -4;
        } else if (story_mode_window_open < 0) {
            story_mode_window_open = 0;
            story_mode_window_open_speed = 0;
        } else {
            return;
        }
    }
    if (story_mode_mission_scroll_speed != 0) {
        story_mode_mission_scroll_y += story_mode_mission_scroll_speed;
        if (story_mode_mission_scroll_y < -101) {
            story_mode_mission_scroll_y = -101;
            story_mode_mission_scroll_speed = 0;
        }
    }
    if (fade_is_active() != 0) {
        return;
    }
    if (story_mode_wait_timer == 1) {
        mode_next_submode = story_mode_select_step == 4 ? 0x87 : 0x8A;
    } else if (story_mode_wait_timer == 0) {
        if (story_mode_mission_scroll_y == -101 && ((pad_buttons[story_mode_progress->port].pressed.buttons >> 8) & 1)) {
            story_mode_wait_timer = 0x20;
            story_mode_window_open_speed = -10;
            story_mode_select_step = 3;
            fade_begin(0, 0x1E, story_mode_draw_event_manager);
            sound_se_play(0xA9010100);
#if VERSION != VERSION_JPN
            return;
#endif
        }
        if ((pad_buttons[story_mode_progress->port].pressed.buttons >> 9) & 1) {
            story_mode_wait_timer = 0x20;
            story_mode_window_open_speed = -10;
            story_mode_select_step = 4;
            fade_begin(0, 0x1E, story_mode_draw_event_manager);
            sound_se_play(0xA9010200);
        }
    }
}
/* fzgx:end story_mode_mission_main */

/* fzgx:begin story_mode_mission_exit */
void story_mode_mission_exit(void) {
    s32 n;
    u32 index;

    story_mode_wait_for_loads();
    sels_exit_mini_stage(story_mode_draw_event_manager, &story_mode_mini_stage);
    scene_models_free(1);
    n = story_mode_chapter->course - 0x24;
    index = n < 0 ? 0 : (n > 9 ? 9 : n);
    bitmap_free(story_mode_mini_stage_bitmaps[index]);
    bitmap_free(0x9B);
    bitmap_free(0x9A);
    bitmap_free(0xBA);
}
/* fzgx:end story_mode_mission_exit */

/* fzgx:begin story_mode_car_setting_init */
void story_mode_car_setting_init(void) {
    story_mode_wait_for_loads();
    sels_set_machine_records(0);
    story_mode_wait_timer = 0;
}
/* fzgx:end story_mode_car_setting_init */

/* fzgx:begin story_mode_car_setting_main */
void story_mode_car_setting_main(void) {
    race_select.flags = 0x2000000;
    story_mode_progress->return_submode = 139;
    mode_next = 1;
}
/* fzgx:end story_mode_car_setting_main */

/* fzgx:begin story_mode_car_setting_exit */
// story_mode_car_setting_exit: empty in retail (single blr).
void story_mode_car_setting_exit(void) {
}
/* fzgx:end story_mode_car_setting_exit */

/* fzgx:begin story_mode_race_start_init */
void story_mode_race_start_init(void) {
    bitmap_load(186);
    if (story_mode_chapter->id == 9) {
        switch (story_mode_progress->difficulty) {
        case 0:
        default:
            ghost_set_story_ghost(0);
            break;
        case 1:
            ghost_set_story_ghost(1);
            break;
        case 2:
            ghost_set_story_ghost(2);
            break;
        }
    } else {
        ghost_set_story_ghost(-1);
    }
    story_mode_chapter = &story_mode_chapters[story_mode_progress->chapter];
    story_seen_chapters |= 0x8000 >> story_mode_progress->chapter;
    game_set_race_mode(5);
    game_request_start(story_mode_game_set_steps, 1);
    story_mode_is_paused = 0;
    story_mode_scenario_context.difficulty = story_mode_progress->difficulty;
    Scenario_Init(&story_mode_scenario_context, story_mode_chapter->triggers[0], NULL);
    Scenario_Main(&story_mode_scenario_context);
    mode_next_submode = 140;
}
/* fzgx:end story_mode_race_start_init */

/* fzgx:begin story_mode_race_start_main */
// story_mode_race_start_main: empty in retail (single blr).
void story_mode_race_start_main(void) {
}
/* fzgx:end story_mode_race_start_main */

/* fzgx:begin story_mode_race_start_exit */
// story_mode_race_start_exit: empty in retail (single blr).
void story_mode_race_start_exit(void) {
}
/* fzgx:end story_mode_race_start_exit */

/* fzgx:begin story_mode_race_init */
// story_mode_race_init: empty in retail (single blr).
void story_mode_race_init(void) {
}
/* fzgx:end story_mode_race_init */

/* fzgx:begin story_mode_race_main */
void story_mode_race_main(void) {
    if (game_run_frame() != 0) {
        switch (game_get_submode()) {
        case 42:
            mode_next_submode = 141;
            break;
        case 43:
            mode_next_submode = 149;
            break;
        default:
            mode_next_submode = 135;
            break;
        }
    }
}
/* fzgx:end story_mode_race_main */

/* fzgx:begin story_mode_race_exit */
// story_mode_race_exit: empty in retail (single blr).
void story_mode_race_exit(void) {
}
/* fzgx:end story_mode_race_exit */

/* fzgx:begin story_mode_race_result_init */
void story_mode_race_result_init(void) {
    f32 value;
    u8 flag;
    CarProgress *clock;
    s8 chapter;

    clock = game_get_goal_record(car_get_own_player_index(), &value, &flag);
    chapter = story_mode_progress->chapter;
#define REC game_progress.story[story_mode_progress->difficulty].times[chapter]
    if (REC.min || REC.sec || REC.ms) {
        if (clock->total_time.sec * 1000 + clock->total_time.min * 60000 + clock->total_time.ms >= REC.sec * 1000 + REC.min * 60000 + REC.ms) {
            return;
        }
    }
    REC.min = clock->total_time.min;
    REC.sec = clock->total_time.sec;
    REC.ms = clock->total_time.ms;
#undef REC
    story_progress.save_state = 1;
}
/* fzgx:end story_mode_race_result_init */

/* fzgx:begin story_mode_race_result_main */
void story_mode_race_result_main(void) {
    mode_next_submode = 144;
}
/* fzgx:end story_mode_race_result_main */

/* fzgx:begin story_mode_race_result_exit */
// story_mode_race_result_exit: empty in retail (single blr).
void story_mode_race_result_exit(void) {
}
/* fzgx:end story_mode_race_result_exit */

/* fzgx:begin story_mode_next_init */
void story_mode_next_init(void) {
    s16 ticket_prizes[9][3] = {
#if VERSION == VERSION_JPN
        {20, 25, 35}, {20, 25, 35}, {20, 25, 35},
#else
        {15, 25, 35}, {15, 25, 35}, {15, 25, 35},
#endif
        {20, 25, 35}, {20, 25, 35}, {25, 30, 40},
        {25, 30, 40}, {30, 35, 45}, {30, 35, 45},
    };
    s16 part_prizes[9][3] = {
        {31, 16, 71}, {29, 10, 72}, {30, 3, 66},
        {35, 2, 59}, {42, 7, 55}, {33, 21, 63},
        {27, 5, 51}, {40, 15, 68}, {43, 4, 56},
    };
    s16 car_prizes[9] = {40, 36, 39, 31, 32, 35, 33, 37, 38};
    TicketMessage *st;
    s16 i;
    s32 ok;
    int first_clear;
    StoryProgress *progress;

    fade_clear_active();
    screen_fade_set_alpha(0.0f);
    progress = story_mode_progress;
    if (progress->chapter == 0) {
        if (game_progress_is_chapter_owned(0, 1) == 0) {
            story_progress.save_state = 1;
        }
        game_progress_set_chapter_owned(0, 1);
        mode_next_submode = 0x92;
        return;
    }
    first_clear = game_progress_is_chapter_cleared(progress->difficulty, progress->chapter) == 0;
    game_prize_message.x = 320;
    game_prize_message.y = 200;
    st = &game_prize_message;
    if (!first_clear) {
        return;
    }
    st->car_count = 0;
    st->part_count = 0;
    st->tickets += ticket_prizes[story_mode_progress->chapter - 1][story_mode_progress->difficulty];
    game_progress_set_chapter_cleared(story_mode_progress->difficulty, story_mode_progress->chapter);
    if (story_mode_progress->difficulty < 2) {
        game_progress_set_chapter_owned(story_mode_progress->difficulty + 1, story_mode_progress->chapter);
    }
    switch (story_mode_progress->difficulty) {
    case 0:
        if (story_mode_progress->chapter < 9) {
            game_prize_message.chapter = story_mode_progress->chapter + 1;
        } else if (story_mode_progress->chapter == 9 && VERSION_SELECT(game_progress_is_car_owned_or_in_shop(30), game_progress_is_car_owned_or_in_shop(30), game_progress_is_car_owned(30)) == 0) {
            game_prize_message.cars[st->car_count] = 30;
            st->car_count++;
        }
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            if (VERSION_SELECT(game_progress_is_part_in_shop, game_progress_is_part_in_shop, game_progress_is_part_owned)(part_prizes[story_mode_progress->chapter - 1][i]) == 0) {
                game_prize_message.parts[st->part_count] = part_prizes[story_mode_progress->chapter - 1][i];
                st->part_count++;
            }
        }
        if (st->part_count == 0) {
            game_prize_message.tickets += 10;
        }
        ok = 1;
        for (i = 1; i < 10; i++) {
            if (game_progress_is_chapter_cleared(1, i) == 0) {
                ok = 0;
            }
        }
#if VERSION == VERSION_PAL
        if ((u8)ok && game_progress_is_car_owned_or_in_shop(34) == 0)
#else
        if ((u8)ok)
#endif
        {
            game_prize_message.cars[st->car_count] = 34;
            st->car_count++;
        }
        break;
    case 2:
        if (game_progress_is_car_owned_or_in_shop(car_prizes[story_mode_progress->chapter - 1]) == 0) {
            game_prize_message.cars[st->car_count] = car_prizes[story_mode_progress->chapter - 1];
            st->car_count++;
        } else {
            game_prize_message.tickets += 20;
        }
        break;
    }
    game_start_prize_message(story_mode_main_event_manager, story_mode_draw_event_manager);
    story_progress.save_state = 1;
}
/* fzgx:end story_mode_next_init */

/* fzgx:begin story_mode_next_main */
void story_mode_next_main(void) {
    s32 bit = (pad_buttons[0].pressed.buttons >> 8) & 1;

    if (game_prize_message.active != 0 && bit != 0 && game_prize_message.timer >= 15 && game_prize_message.timer <= 120) {
        game_prize_message.timer = 120;
    }
    if (game_prize_message.active == 0) {
        mode_next_submode = 146;
    }
}
/* fzgx:end story_mode_next_main */

/* fzgx:begin story_mode_next_exit */
void story_mode_next_exit(void) {
    bitmap_free(186);
}
/* fzgx:end story_mode_next_exit */

/* fzgx:begin story_mode_movie_init */
void story_mode_movie_init(void) {
    if (story_mode_progress->chapter == 9) {
        mode_next_submode = 147;
    } else if (story_mode_chapter->movie[1] != NULL) {
        s8 save_state;

        strcpy(movie_script_commands[0], story_mode_chapter->movie[1]);
        strcpy(movie_script_commands[1], "end");
        if (story_mode_progress->chapter == 0 && story_progress.save_state == 1) {
            story_mode_progress->return_submode = 134;
        } else {
            story_mode_progress->return_submode = 135;
        }
        save_state = story_progress.save_state;
        movie_params_init();
        movie_display.skip_mask = 4;
        if (save_state != 1 || story_mode_progress->difficulty > 0) {
            movie_display.skip_mask |= 1;
        }
        mode_next = 8;
    } else {
        mode_next_submode = 135;
    }
}
/* fzgx:end story_mode_movie_init */

/* fzgx:begin story_mode_movie_main */
// story_mode_movie_main: empty in retail (single blr).
void story_mode_movie_main(void) {
}
/* fzgx:end story_mode_movie_main */

/* fzgx:begin story_mode_movie_exit */
// story_mode_movie_exit: empty in retail (single blr).
void story_mode_movie_exit(void) {
}
/* fzgx:end story_mode_movie_exit */

/* fzgx:begin story_mode_ending_init */
void story_mode_ending_init(void) {
    strcpy(movie_script_commands[0], "MAXON");
    strcpy(movie_script_commands[1], "BGMED");
    strcpy(movie_script_commands[2], "movie/story09B");
    strcpy(movie_script_commands[3], "STRL");
    strcpy(movie_script_commands[4], "MAXOFF");
    strcpy(movie_script_commands[5], "WAIT_0100");
    strcpy(movie_script_commands[6], "CUT0010");
    strcpy(movie_script_commands[7], "movie/story01B");
    strcpy(movie_script_commands[8], "CUT0140");
    strcpy(movie_script_commands[9], "movie/story02B");
    strcpy(movie_script_commands[10], "CUT0010");
    strcpy(movie_script_commands[11], "movie/story03B");
    strcpy(movie_script_commands[12], "CUT0065");
    strcpy(movie_script_commands[13], "movie/story04B");
    strcpy(movie_script_commands[14], "CUT0070");
    strcpy(movie_script_commands[15], "movie/story05B");
    strcpy(movie_script_commands[16], "CUT0080");
    strcpy(movie_script_commands[17], "movie/story06B");
    strcpy(movie_script_commands[18], "CUT1190");
    strcpy(movie_script_commands[19], "movie/story07B");
    strcpy(movie_script_commands[20], "CUT0000");
    strcpy(movie_script_commands[21], "movie/story08B");
    strcpy(movie_script_commands[22], "BGMOU_0500_0500");
    strcpy(movie_script_commands[23], "WAIT_1200");
    strcpy(movie_script_commands[24], "end");
    movie_display.language = main_language;
    movie_display.furigana = 1;
    movie_display.background = 0;
    movie_display.kind = 0;
    movie_display.width = 640;
    movie_display.height = 336;
    movie_display.x = 0;
    movie_display.y = 0;
    movie_display.scale_x = 1.0f;
    movie_display.scale_y = 1.0f;
    movie_display.skip_mask = 7;
    movie_display.logo = 0;
    movie_display.pad_port = -1;
    movie_display.volume = -1;
    movie_display.skipped = 0;
    movie_display.scale_x = 0.5f;
    movie_display.scale_y = 0.5f;
    movie_display.x = 136;
    movie_display.y = 0;
    movie_display.language = -1;
    movie_display.furigana = 0;
    movie_display.kind = 2;
    movie_display.volume = 0;
    movie_display.skip_mask = 4;
    if (story_progress.save_state != 1 || story_mode_progress->difficulty > 0) {
        movie_display.skip_mask |= 1;
    }
    mode_next = 8;
    story_mode_progress->return_submode = 135;
}
/* fzgx:end story_mode_ending_init */

/* fzgx:begin story_mode_ending_main */
// story_mode_ending_main: empty in retail (single blr).
void story_mode_ending_main(void) {
}
/* fzgx:end story_mode_ending_main */

/* fzgx:begin story_mode_ending_exit */
// story_mode_ending_exit: empty in retail (single blr).
void story_mode_ending_exit(void) {
}
/* fzgx:end story_mode_ending_exit */

/* fzgx:begin story_mode_aft_ending_init */
void story_mode_aft_ending_init(void) {
    mode_next_submode = 135;
}
/* fzgx:end story_mode_aft_ending_init */

/* fzgx:begin story_mode_aft_ending_main */
// story_mode_aft_ending_main: empty in retail (single blr).
void story_mode_aft_ending_main(void) {
}
/* fzgx:end story_mode_aft_ending_main */

/* fzgx:begin story_mode_aft_ending_exit */
// story_mode_aft_ending_exit: empty in retail (single blr).
void story_mode_aft_ending_exit(void) {
}
/* fzgx:end story_mode_aft_ending_exit */

/* fzgx:begin story_mode_gameover_init */
// story_mode_gameover_init: empty in retail (single blr).
void story_mode_gameover_init(void) {
}
/* fzgx:end story_mode_gameover_init */

/* fzgx:begin story_mode_gameover_main */
void story_mode_gameover_main(void) {
    mode_next_submode = 135;
}
/* fzgx:end story_mode_gameover_main */

/* fzgx:begin story_mode_gameover_exit */
// story_mode_gameover_exit: empty in retail (single blr).
void story_mode_gameover_exit(void) {
}
/* fzgx:end story_mode_gameover_exit */

/* fzgx:begin story_mode_game_set_steps */
void story_mode_game_set_steps(RaceState *race) {
    story_mode_quit_request = 0;
    story_mode_scenario_ended = 0;
    race->race_start_init = (GameStepFn)story_mode_game_race_start_init;
    race->race_setup = (GameStepFn)story_mode_game_setup;
    race->flags |= 0x100000;
    if (story_mode_first_race_start != 0) {
        story_mode_first_race_start = 0;
    } else {
        race->flags |= 0x200;
    }
}
/* fzgx:end story_mode_game_set_steps */

/* fzgx:begin story_mode_game_setup */
s32 story_mode_game_setup(RaceState *race) {
    if (story_mode_chapter->triggers[1] != NULL) {
        Scenario_Init(&story_mode_scenario_context, story_mode_chapter->triggers[1], race);
        Scenario_Main(&story_mode_scenario_context);
    }
    return 0;
}
/* fzgx:end story_mode_game_setup */

/* fzgx:begin story_mode_game_race_start_init */
s32 story_mode_game_race_start_init(RaceState *race) {
    story_mode_quit_request = 0;
    story_mode_scenario_ended = 0;
    race->race_update = (GameStepFn)story_mode_game_update;
    race->race_update_paused = (s32 (*)(void))story_mode_game_pause;
    race->race_start_main = (GameStepFn)story_mode_game_race_start_main;
    race->fail_result_main = (GameStepFn)story_mode_game_fail_result_main;
    race->race_result_main = (GameStepFn)story_mode_game_race_result_main;
    race->check_race_end = (GameModeFn)story_mode_game_check_result;
    race->race_exit = (u32 (*)())story_mode_game_exit;
    camera_set_type(0, 0);
    race->flags |= 8;
    story_mode_remove_scenario_events();
    if (story_mode_chapter->triggers[2] != NULL) {
        Scenario_Init(&story_mode_scenario_context, story_mode_chapter->triggers[2], race);
        Scenario_Main(&story_mode_scenario_context);
    }
    Scenario_Init(&story_mode_scenario_context, story_mode_chapter->triggers[3], race);
    event_set_manager(story_mode_main_event_manager);
    story_mode_scenario_main_event = event_set("Scenario_Main", (TaskCallback)Scenario_Main, &story_mode_scenario_context, 1);
    event_set_manager(story_mode_draw_event_manager);
    story_mode_scenario_disp_event = event_set("Scenario_Disp", (TaskCallback)Scenario_Disp, &story_mode_scenario_context, 1);
    event_set_manager(story_mode_draw_event_manager);
    story_mode_wait_timer = 420;
    return 0;
}
/* fzgx:end story_mode_game_race_start_init */

/* fzgx:begin story_mode_game_race_start_main */
// story_mode_game_race_start_main: returns a constant.
s32 story_mode_game_race_start_main(void) {
    return 0;
}
/* fzgx:end story_mode_game_race_start_main */

/* fzgx:begin story_mode_game_update */
s32 story_mode_game_update(u32 *race) {
    s32 ret = 0;

    story_mode_race_flags = *race;
    story_mode_is_paused = story_mode_race_flags & 2;
    if (story_mode_quit_request != 0) {
        ret = 2;
    }
    return ret;
}
/* fzgx:end story_mode_game_update */

/* fzgx:begin story_mode_game_check_result */
s32 story_mode_game_check_result(void) {
    if (story_mode_scenario_context.flags244 & 0x80000000) {
        return 1;
    }
    if (story_mode_scenario_context.flags244 & 0x40000000) {
        return -1;
    }
    return 0;
}
/* fzgx:end story_mode_game_check_result */

/* fzgx:begin story_mode_game_fail_result_main */
s32 story_mode_game_fail_result_main(RaceState *race) {
    if (story_mode_scenario_ended == 0) {
        race->flags |= 0x80000;
    }
    return 0;
}
/* fzgx:end story_mode_game_fail_result_main */

/* fzgx:begin story_mode_game_pause */
s32 story_mode_game_pause(void) {
    u8 *state = game_get_mission_display_state_ptr();

    switch (state[0]) {
    case 1:
        event_set_manager(story_mode_draw_event_manager);
        story_mode_pause_menu_event = event_set("disp_pause_menu", (TaskCallback)disp_pause_menu, &story_mode_pause_menu_timer, 5);
        story_mode_pause_menu_timer = 10;
        state[0] = 2;
        return 4;
    case 2:
        if (PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 9) || PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 8) ||
            PAD_BIT(pad_buttons[story_mode_progress->port].pressed.buttons, 12)) {
            state[0] = 3;
            story_mode_pause_menu_timer = 10;
        }
        return 4;
    case 3:
        if (story_mode_pause_menu_timer != 0) {
            return 4;
        }
        event_set_manager(story_mode_draw_event_manager);
        event_remove(story_mode_pause_menu_event);
        state[0] = 0;
        break;
    }
    return 0;
}
/* fzgx:end story_mode_game_pause */

/* fzgx:begin story_mode_game_race_result_main */
s32 story_mode_game_race_result_main(void) {
    if (story_mode_scenario_ended == 0) {
        story_mode_scenario_ended = 1;
        story_mode_remove_scenario_events();
    }
    return 2;
}
/* fzgx:end story_mode_game_race_result_main */

/* fzgx:begin story_mode_game_exit */
s32 story_mode_game_exit(void) {
    story_mode_remove_scenario_events();
    return 0;
}
/* fzgx:end story_mode_game_exit */

/* fzgx:begin story_mode_disp_chapter_select */
/* The camera record the menu screens hand to mathutil_mtxA_from_view_look_at_roll: eye at 0x4, target at 0x10, 0x24 bytes. Two other modules
 * keep one in .bss with the same size and offsets (pilotpoint pilotpoint_camera, customize customize_view_camera). Retail's
 * frame here has the same 0x24 bytes; neither this function nor those two use unk_0 or unk_1C. */
typedef struct ViewCamera {
    u32 unused_word;
    Vec eye;
    Vec at;
    u32 unused_words[2];
} ViewCamera;

void story_mode_disp_chapter_select(void) {
    FontDrawPacket pkt1;
    FontDrawPacket pkt2;
    FontDrawPacket pkt3;
    FontDrawPacket pkt4;
    FontDrawPacket pkt5;
    ViewCamera cam;
    s32 has_very_hard;
    s32 chapter = story_mode_progress->chapter;
#if VERSION == VERSION_PAL
    char *chapter_help[5] = {
        "Select a chapter.",
        "W\344hle ein Kapitel!",
        "S\351lectionnez un chapitre.",
        "Elige un cap\355tulo.",
        "Seleziona capitolo.",
    };
    char *level_help[5] = {
        "Select a difficulty level.",
        "W\344hle einen Schwierigkeitsgrad!",
        "S\351lectionnez un niveau de difficult\351.",
        "Elige un nivel de dificultad.",
        "Seleziona difficolt\340.",
    };
#endif

    SelS_DispSpriteBG();
    sels_disp_button_guide(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
    switch (story_mode_select_step) {
    case 1:
#if VERSION == VERSION_PAL
        sels_disp_message_bar(chapter_help[main_language]);
#elif VERSION == VERSION_JPN
        sels_disp_message_bar("\203X\203g\201[\203\212\201[\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B");
#else
        sels_disp_message_bar("Select a chapter.");
#endif
        break;
    case 2:
#if VERSION == VERSION_PAL
        sels_disp_message_bar(level_help[main_language]);
#elif VERSION == VERSION_JPN
        sels_disp_message_bar("\203\214\203x\203\213\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B");
#else
        sels_disp_message_bar("Select a level.");
#endif
        break;
    }
    pkt1 = sprite_default_packet;
    pkt1.image = 0x10000 - 17898;
    pkt1.x = 167.0f;
    pkt1.y = 38.0f;
    pkt1.z = 90.0f;
    pkt1.flags = 10;
    SprToBuf(&pkt1);
    SelS_DispPolygonBG(NULL);
    {
        Vec eye = {0.0f, 0.0f, -8.5f};
        Vec at = {0.0f, 0.0f, 0.0f};

        cam.eye = eye;
        cam.at = at;
        cam.eye.x = 0.0f;
        cam.eye.y = 0.0f;
        cam.eye.z = -8.5f;
        cam.at.x = 0.0f;
        cam.at.y = 0.0f;
        cam.at.z = 0.0f;
        if (story_mode_select_step == 3) {
            cam.eye.z = -8.5f + 0.3f * (30 - story_mode_wait_timer);
        }
        mathutil_mtxA_from_view_look_at_roll(&cam.eye, &cam.at, 0);
    }
    mathutil_mtxA_to_mtxB();
    av_material_set_light_mask(0);
    sprite_save_wide_anchor();
    {
        static const GXColor black = {0, 0, 0, 0xFF};

        pkt2 = sprite_default_packet;
        sprite_clear_wide_anchor();
        pkt2.image = 0x12;
        pkt2.x = 320.0f;
        pkt2.y = 240.0f;
        pkt2.scale_x *= 640.0f / bitmap_get_image_width(0x12);
        pkt2.scale_y *= 480.0f / bitmap_get_image_height(pkt2.image);
        pkt2.z = 220.0f;
        pkt2.flags = 10;
        pkt2.color = black;
        pkt2.alpha = 0.3f;
        sprite_draw_now(&pkt2);
    }
    sprite_restore_wide_anchor();
    save_perspective();
    if (screen_is_wide()) {
        set_perspective(55.0f, 1.7777778f, 0.1f, 90000.0f);
    } else {
        set_perspective(55.0f, 1.3333334f, 0.1f, 90000.0f);
    }
    objput_set_z_mode(0, 7, 0);
    {
        s32 courses[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0};
        u8 mtx[0x30];
        Vec model_pos = {0.0f, 0.8f, 0.0f};

        model_pos.x = 0.0f;
        model_pos.y = 0.8f;
        model_pos.z = 0.0f;
        mathutil_mtxA_from_translate_xyz(0.0f, 0.0f, 0.0f);
        mathutil_mtxA_to_mtx(mtx);
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_translate(&model_pos);
        gxutil_load_pos_nrm_mtxA();
        objput_load_or_clear_tex_mtxs(1);
        objput_set_tex_mtx(0, mtx);
        objput_set_alpha(0.5f);
        objput_draw_model_immediate(scene_models[SCENE_MODELS_STORY]->entries[(s8)courses[chapter]].model);
        objput_load_or_clear_tex_mtxs(0);
        objput_set_z_mode(1, 3, 1);
        restore_perspective();
    }
    font_reset();
    font_set_style(2);
    font_set_align(9);
#if VERSION != VERSION_JPN
    font_enable_flags(0x80000000);
#endif
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(8.0f);
#if VERSION == VERSION_JPN
    font_set_scale(1.1666666f, 1.1666666f);
    font_set_pos(320.0f, 200.0f);
    font_printf_furigana_markup("%s", story_mode_chapters[chapter].title[STORY_LANGUAGE]);
#else
    font_set_scale(1.0f, 1.1666666f);
    font_set_space_scale(VERSION_SELECT(0.25f, 0.5f, 0.25f));
    font_set_pos(320.0f, 200.0f);
    font_printf_fit_width(480.0f, "%s", story_mode_chapters[chapter].title[STORY_LANGUAGE]);
#endif
    if (!(story_seen_chapters & (0x8000 >> chapter)) && game_progress_is_chapter_owned(0, chapter)) {
#if VERSION == VERSION_PAL
        char *new_text[5] = {
            "New!",
            "Neu!",
            "Nouveau!",
            "\241Nuevo!",
            "Nuovo!",
        };
#endif

        font_reset();
        font_set_style(2);
#if VERSION == VERSION_PAL
        font_enable_flags(0x80000000);
#endif
        font_set_align(1);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(2.0f);
        font_set_scale(0.75f, 0.75f);
        font_set_pos(320.0f, 250.0f);
        font_set_alpha(0.75f + 0.25f * mathutil_sin((65536.0f * (((s32)game_frame_count) % 30) / 30.0f)));
#if VERSION == VERSION_PAL
        font_printf(new_text[main_language]);
#else
        font_printf("NEW!");
#endif
    }
    if (chapter > 0) {
        pkt3 = sprite_default_packet;
        pkt3.image = 0x10000 - 17917;
        pkt3.x = 40.0f;
        pkt3.y = 200.0f;
        pkt3.flags = 10;
        pkt3.scale_x = pkt3.scale_y = 1.0f + 0.5f * story_mode_select_arrow_timers[0] / 15.0f;
        SprToBuf(&pkt3);
    }
    if (chapter < 9 && game_progress_is_chapter_owned(0, chapter + 1)) {
        pkt4 = sprite_default_packet;
        pkt4.image = 0x10000 - 17917;
        pkt4.x = 600.0f;
        pkt4.y = 200.0f;
        pkt4.flags = 10;
        pkt4.rotation_z = -32768;
        pkt4.scale_x = pkt4.scale_y = 1.0f + 0.5f * story_mode_select_arrow_timers[1] / 15.0f;
        SprToBuf(&pkt4);
    }
    {
        f32 xs[2][3] = {{224.0f, 416.0f, 0.0f}, {184.0f, 320.0f, 456.0f}};

        has_very_hard = game_progress_is_chapter_owned(2, chapter) ? 1 : 0;
        pkt5 = sprite_default_packet;
        pkt5.image = 0x10000 - 17886;
        pkt5.x = 320.0f;
        pkt5.y = 356.0f;
        pkt5.flags = 10;
        if (story_mode_window_open <= 100) {
            pkt5.scale_x = 80.0f * story_mode_window_open / 100.0f;
            pkt5.scale_y = 0.5f;
            SprToBuf(&pkt5);
        } else {
            sprite_draw_nine_slice_tiled(&pkt5, 640, 3, 640, (s32)(82.0f * ((story_mode_window_open - 100) / 100.0f)));
        }
        if (story_mode_window_open == 200) {
#if VERSION == VERSION_PAL
            char *names[5][3] = {
                {"NORMAL", "HARD", "VERY HARD"},
                {"NORMAL", "SCHWER", "EXTREM"},
                {"NORMAL", "DIFFICILE", "TRES DIFFICILE"},
                {"NORMAL", "DIF\315CIL", "MUY DIF\315CIL"},
                {"NORMALE", "DIFFICILE", "MOLTO DIFFICILE"},
            };
#endif

            switch (story_mode_select_step) {
            case 1:
                font_reset();
                font_enable_shadow();
                font_set_style(2);
                font_enable_flags(0x80000000);
                font_set_align(1);
                font_set_scale(VERSION_SELECT(0.75f, 0.75f, 0.8333333f), 0.8333333f);
                font_set_spacing(0.0f, 16.0f);
                font_set_pos(320.0f, VERSION_SELECT(328.0f, 328.0f, 332.0f));
                font_set_space_scale(0.5f);
#if VERSION == VERSION_PAL
                font_printf_fit_width(600.0f, "%s", story_mode_chapters[chapter].story[STORY_LANGUAGE]);
#else
                font_printf_furigana_markup("%s", story_mode_chapters[chapter].story[STORY_LANGUAGE]);
#endif
                break;
            case 2:
                if (!has_very_hard) {
                    story_mode_disp_difficulty_button(0x10000 - 17897, VERSION_SELECT("NORMAL", names[main_language][0], "NORMAL"), story_mode_progress->difficulty == 0, xs[0][0], 345.0f);
                    story_mode_disp_difficulty_button(0x10000 - 17896, VERSION_SELECT("HARD", names[main_language][1], "HARD"), story_mode_progress->difficulty == 1, xs[0][1], 345.0f);
                } else {
                    story_mode_disp_difficulty_button(0x10000 - 17897, VERSION_SELECT("NORMAL", names[main_language][0], "NORMAL"), story_mode_progress->difficulty == 0, xs[1][0], 345.0f);
                    story_mode_disp_difficulty_button(0x10000 - 17896, VERSION_SELECT("HARD", names[main_language][1], "HARD"), story_mode_progress->difficulty == 1, xs[1][1], 345.0f);
                    story_mode_disp_difficulty_button(0x10000 - 17895, VERSION_SELECT("VERY HARD", names[main_language][2], "VERY HARD"), story_mode_progress->difficulty == 2, xs[1][2], 345.0f);
                }
                pkt5 = sprite_default_packet;
                pkt5.x = xs[has_very_hard][story_mode_progress->difficulty];
                pkt5.y = 345.0f;
                pkt5.z = pkt5.z - 0.003f;
                pkt5.flags = 10;
                pkt5.alpha = 0.5f;
                pkt5.image = 0x10000 - 17892;
                pkt5.color.r = (40.0f + 40.0f * mathutil_sin((16384.0f + 65536.0f * (story_mode_frame_count % 60) / 60.0f)));
                pkt5.color.g = (80.0f + 80.0f * mathutil_sin((16384.0f + 65536.0f * (story_mode_frame_count % 60) / 60.0f)));
                pkt5.color.b = (80.0f + 80.0f * mathutil_sin((16384.0f + 65536.0f * (story_mode_frame_count % 60) / 60.0f)));
                sprite_draw_nine_slice_tiled(&pkt5, 7, 7, 128, 24);
                if (chapter > 0) {
                    font_reset();
                    font_set_type(5);
                    font_enable_flags(0x80000000);
                    font_set_align(2);
                    font_set_pos(320.0f, 365.0f);
                    {
                        GXColor yellow = {0xFF, 0xFF, 0x00, 0x00};

                        font_set_color(yellow);
                    }
                    font_set_space_scale(0.5f);
                    font_printf("BEST TIME");
                    font_reset();
                    font_set_type(5);
                    font_set_pos(320.0f, 365.0f);
                    if (game_progress_is_chapter_cleared(story_mode_progress->difficulty, chapter)) {
                        if (game_progress.story[story_mode_progress->difficulty].times[chapter].min != 0 ||
                            game_progress.story[story_mode_progress->difficulty].times[chapter].sec != 0 ||
                            game_progress.story[story_mode_progress->difficulty].times[chapter].ms != 0) {
                            font_printf("%2d'%02d\"%03d\n", game_progress.story[story_mode_progress->difficulty].times[chapter].min,
                                       game_progress.story[story_mode_progress->difficulty].times[chapter].sec,
                                       game_progress.story[story_mode_progress->difficulty].times[chapter].ms);
                            return;
                        }
                    }
                    font_printf(" -'--\"---\n");
                }
                break;
            }
        }
    }
}
/* fzgx:end story_mode_disp_chapter_select */

/* fzgx:begin story_mode_disp_difficulty_button */
void story_mode_disp_difficulty_button(u32 image, const char *text, u8 active, f32 x, f32 y) {
    FontDrawPacket pkt;
    f32 alpha = 1.0f;

    if (!active) {
        alpha = 0.5f;
    }
    pkt = sprite_default_packet;
    pkt.image = 0x10000 - 17887;
    pkt.x = x;
    pkt.y = y;
    pkt.z = pkt.z - 0.002f;
    pkt.alpha = alpha;
    pkt.flags = 11;
    SprToBuf(&pkt);
    pkt.rotation_z = -32768;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = image;
    pkt.x = x;
    pkt.y = y;
    pkt.z = pkt.z - 0.004f;
    pkt.alpha = alpha;
    pkt.flags = 15;
    SprToBuf(&pkt);
    pkt.flags = 0x100007;
    SprToBuf(&pkt);
    pkt.rotation_z = -32768;
    pkt.flags = 15;
    SprToBuf(&pkt);
    pkt.flags = 0x100007;
    SprToBuf(&pkt);
    font_reset();
    font_set_style(2);
    font_set_align(1);
    font_set_alpha(alpha);
    font_set_spacing(-1.0f, 0.0f);
    font_set_scale(0.5f, 0.5833333f);
    font_set_z(0.09f);
    font_set_pos(x, y - 7.0f);
#if VERSION == VERSION_PAL
    font_printf_fit_width(104.0f, "%s", text);
#else
    font_printf("%s", text);
#endif
}
/* fzgx:end story_mode_disp_difficulty_button */

/* fzgx:begin story_mode_disp_mission */
void story_mode_disp_mission(void) {
    FontDrawPacket pkt;
    f32 top;
    f32 y;
    f32 line;
    f32 wave;
    GXColor unused_white_color = {0xFF, 0xFF, 0xFF, 0x00}; /* Not read by any code. Kept as in the retail data order. */
    f32 unused_float_224[1] = {224.0f}; /* Not read by any code. Kept as in the retail data order. */

    y = story_mode_mission_scroll_y <= 0 ? story_mode_mission_scroll_y + 233 : 233;
    pkt = sprite_default_packet;
    pkt.image = 0x10000 - 17886;
    pkt.x = 320.0f;
    pkt.y = y;
    pkt.flags = 10;
    if (story_mode_window_open <= 100) {
        pkt.scale_x = 80.0f * story_mode_window_open / 100.0f;
        pkt.scale_y = 0.5f;
        SprToBuf(&pkt);
    } else {
        sprite_draw_nine_slice_tiled(&pkt, 640, 3, 640, (s32)(136.0f * ((story_mode_window_open - 100) / 100.0f)));
    }
    if (story_mode_window_open != 200) {
        return;
    }
    pkt = sprite_default_packet;
    top = 16.0f + y;
    pkt.image = 0x10000 - 17889;
    pkt.x = 320.0f;
    pkt.y = top;
    pkt.z = pkt.z - 0.01f;
    pkt.flags = 10;
    sprite_draw_nine_slice_tiled(&pkt, 7, 7, 474, 90);
    pkt = sprite_default_packet;
    pkt.image = 0x10000 - 17892;
    pkt.x = 320.0f;
    pkt.y = top;
    pkt.z = pkt.z - 0.03f;
    pkt.alpha = 0.5f;
    pkt.image = 0x10000 - 17892;
    wave = mathutil_sin((65536.0f * (((s32)game_frame_count) % 15) / 15.0f));
    pkt.color.r = (40.0f + 40.0f * wave);
    wave = mathutil_sin((65536.0f * (((s32)game_frame_count) % 15) / 15.0f));
    pkt.color.g = (80.0f + 80.0f * wave);
    wave = mathutil_sin((65536.0f * (((s32)game_frame_count) % 15) / 15.0f));
    pkt.flags = 10;
    pkt.color.b = (80.0f + 80.0f * wave);
    sprite_draw_nine_slice_tiled(&pkt, 7, 7, 474, 90);
    pkt = sprite_default_packet;
    pkt.image = 0x10000 - 17894;
    pkt.x = 320.0f;
    pkt.y = top;
    pkt.z = pkt.z - 0.04f;
    pkt.scale_y = 1.1621622f;
    pkt.flags = 15;
    SprToBuf(&pkt);
    pkt.flags = 0x100007;
    SprToBuf(&pkt);
    pkt.rotation_z = -32768;
    pkt.flags = 15;
    SprToBuf(&pkt);
    pkt.flags = 0x100007;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x10000 - 17903;
    pkt.x = 197.0f;
    pkt.y = y - 58.0f;
    pkt.z = pkt.z - 0.01f;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x10000 - 17902;
    pkt.x = 372.0f;
    pkt.y = y - 58.0f;
    pkt.z = pkt.z - 0.01f;
    sprite_set_image_rect(&pkt, 0x10000 - 17902, story_mode_progress->chapter * 36, 0, 36, 24);
    SprToBuf(&pkt);
    font_reset();
    font_enable_shadow();
    font_set_style(2);
    font_set_z(0.0001f);
    font_set_align(1);
#if VERSION != VERSION_JPN
    font_enable_flags(0x80000000);
#endif
    font_set_scale(0.8333333f, 0.8333333f);
    font_set_spacing(0.0f, 12.0f);
    if (strstr(story_mode_chapters[story_mode_progress->chapter].mission[STORY_LANGUAGE][story_mode_progress->difficulty], "\n") != NULL) {
        line = 22.0f;
    } else {
        line = 9.0f;
    }
    font_set_pos(320.0f, (14.0f + y) - line);
    font_set_space_scale(0.5f);
#if VERSION == VERSION_PAL
    font_printf_fit_width(450.0f, "%s", story_mode_chapters[story_mode_progress->chapter].mission[STORY_LANGUAGE][story_mode_progress->difficulty]);
#else
    font_printf_furigana_markup("%s", story_mode_chapters[story_mode_progress->chapter].mission[STORY_LANGUAGE][story_mode_progress->difficulty]);
#endif
}
/* fzgx:end story_mode_disp_mission */

/* fzgx:begin disp_pause_menu */
void disp_pause_menu(s32 *timer) {
    f32 f;
    FontDrawPacket pkt;
    u8 *state;
    f32 t;
    f32 y;
    s32 n;

    state = game_get_mission_display_state_ptr();
    t = (10.0f - *timer) / 10.0f;
    if (*state == 3) {
        t = 1.0f - t;
    }
    t = t * t;
    pkt = sprite_default_packet;
    pkt.x = 320.0f;
    pkt.y = 200.0f;
    pkt.z = 1e-6f;
    pkt.flags = 10;
    pkt.image = 2;
    pkt.alpha = t;
    n = 3.0f * (45.0f * t);
    if (n > 45) {
        n = 45;
    }
    f = 1.1f;
    f *= t;
    if (f > 1.0f) {
        f = 1.0f;
    }
    sprite_draw_nine_slice_tiled(&pkt, 18, n, 480, (s32)(188.0f * f));
    pkt = sprite_default_packet;
    pkt.image = 0xBA11;
    pkt.x = 214.0f;
    y = 200.0f - 60.0f * t;
    pkt.y = y;
    pkt.z = 9e-7f;
    pkt.scale_y = t;
    pkt.alpha = t;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0xBA12;
    pkt.x = 390.0f;
    pkt.y = y;
    pkt.z = 9e-7f;
    pkt.scale_y = t;
    pkt.alpha = t;
    sprite_set_image_rect(&pkt, 0xBA12, story_mode_progress->chapter * 36, 0, 36, 24);
    SprToBuf(&pkt);
    font_reset();
    font_enable_shadow();
    font_set_z(9e-7f);
    font_set_align(1);
    font_set_space_scale(0.4f);
    font_set_spacing(0.0f, 16.0f);
    font_set_style(2);
    font_enable_flags(0x80000000);
    font_set_type(42);
    font_set_scale(0.8f, 0.8f * t);
    font_set_alpha(t);
#if VERSION == VERSION_PAL
    font_set_pos(320.0f, 200.0f + 10.0f * t + (strstr(story_mode_chapters[story_mode_progress->chapter].mission[STORY_LANGUAGE][story_mode_progress->difficulty], "\n") != NULL ? 0.0f : 13.0f));
#else
    font_set_pos(320.0f, 200.0f + 10.0f * t);
#endif
#if VERSION == VERSION_PAL
    font_printf_fit_width(450.0f, "%s", story_mode_chapters[story_mode_progress->chapter].mission[STORY_LANGUAGE][story_mode_progress->difficulty]);
#else
    font_printf_furigana_markup("%s", story_mode_chapters[story_mode_progress->chapter].mission[STORY_LANGUAGE][story_mode_progress->difficulty]);
#endif
    if (story_mode_progress->difficulty > 0) {
        u32 images[3] = {0x10000 - 17897, 0x10000 - 17896, 0x10000 - 17895};
#if VERSION == VERSION_PAL
        char *names[5][3] = {
            {"NORMAL", "HARD", "VERY HARD"},
            {"NORMAL", "SCHWER", "EXTREM"},
            {"NORMAL", "DIFFICILE", "TRES DIFFICILE"},
            {"NORMAL", "DIF\315CIL", "MUY DIF\315CIL"},
            {"NORMALE", "DIFFICILE", "MOLTO DIFFICILE"},
        };
#else
        char *names[3] = {"NORMAL", "HARD", "VERY HARD"};
#endif

        pkt = sprite_default_packet;
        pkt.image = 0xBA21;
        pkt.x = 320.0f;
        y = 200.0f - 20.0f * t;
        pkt.y = y;
        pkt.z = 9e-7f;
        pkt.scale_y = t;
        pkt.alpha = t;
        pkt.flags = 11;
        SprToBuf(&pkt);
        pkt.rotation_z = -32768;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.image = images[story_mode_progress->difficulty];
        pkt.x = 320.0f;
        pkt.y = y;
        pkt.z = 8e-7f;
        pkt.scale_y = t;
        pkt.alpha = t;
        pkt.flags = 15;
        SprToBuf(&pkt);
        pkt.flags = 0x100007;
        SprToBuf(&pkt);
        pkt.rotation_z = -32768;
        pkt.flags = 15;
        SprToBuf(&pkt);
        pkt.flags = 0x100007;
        SprToBuf(&pkt);
        font_reset();
        font_set_style(2);
        font_set_align(1);
        font_set_alpha(t);
        font_set_spacing(-1.0f, 0.0f);
        font_set_scale(0.5f, 0.5833333f * t);
        font_set_z(VERSION_SELECT(9e-7f, 7e-7f, 9e-7f));
        font_set_pos(320.0f, 200.0f - 27.0f * t);
#if VERSION == VERSION_PAL
        font_printf_fit_width(104.0f, "%s", names[main_language][story_mode_progress->difficulty]);
#else
        font_printf("%s", names[story_mode_progress->difficulty]);
#endif
    }
}
/* fzgx:end disp_pause_menu */

/* fzgx:begin story_mode_remove_scenario_events */
void story_mode_remove_scenario_events(void) {
    event_set_manager(story_mode_main_event_manager);
    if (story_mode_scenario_main_event != -1) {
        event_remove(story_mode_scenario_main_event);
        story_mode_scenario_main_event = -1;
    }
    event_set_manager(story_mode_draw_event_manager);
    if (story_mode_scenario_disp_event != -1) {
        event_remove(story_mode_scenario_disp_event);
        story_mode_scenario_disp_event = -1;
    }
}
/* fzgx:end story_mode_remove_scenario_events */

/* fzgx:begin story_mode_wait_for_loads */
void story_mode_wait_for_loads(void) {
    while (load_is_busy() || som_is_thread_running()) {
        load_update();
        reset_exec();
        VIWaitForRetrace();
    }
}
/* fzgx:end story_mode_wait_for_loads */

/* fzgx:begin story_mode_free_stream_buffer */
void story_mode_free_stream_buffer(uintptr_t *handle) {
    u32 heap = alloc_switch_to_main_heap();

    if (*handle != -1) {
        alloc_free_to_heap(__OSCurrHeap, (void *)(*handle), "story_mode.c", VERSION_SELECT(2443, 2483, 2411));
        *handle = -1;
    }
    OSSetCurrentHeap(heap);
}
#if VERSION != VERSION_PAL
/* Unknown retail object: .data 0x13F74, 0x67 bytes. No code or data in any REL refers to it. */
/* "Accessing the memory card. Do not touch the memory card or the power." */
char story_mode_str_memcard_access_warning[] =
    "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x83" "A\x83N\x83Z\x83X\x92\x86[\x82\xBF\x82\xE3\x82\xA4]\x82\xC5\x82\xB7\x81" "B\n"
    "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xE2\x93" "d[\x82\xC5\x82\xF1]\x8C\xB9[\x82\xB0\x82\xF1]\x82\xC9\x90G[\x82\xB3\x82\xED]\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n";

/* Unknown retail object: .rodata 0x778, 8 bytes (2e-7f, 1e-7f). No code or data in any REL refers to it. */
const f32 story_mode_unused_tiny_float_pair[2] = {2e-7f, 1e-7f};
#endif
/* fzgx:end story_mode_free_stream_buffer */
