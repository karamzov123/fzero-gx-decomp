#include "game/rob_motion.h"
#include "game/machine_parameters.h"
#include "game/machine_record.h"
#include "rel/main_rel/machine_display.h"
#include "game/save_data.h"
#include "game/light.h"
#include "game/scene_models.h"
#include "game/name_tables.h"
#include "game/rel_module.h"
#include "game/race_select.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSTime.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "scene_id.h"
#include "types.h"
#include "game/render_view.h"
#include "game/memcard_request.h"
#include "game/race_state.h"
#include "rel/main_rel/heap.h"
#include "game/main_rel/parts.h"
#include "rel/main_rel/part_display.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "font.h"
#include "game/pad.h"
#include "rel/main_rel/task_manager.h"

/* pilotpoint.c: the pilot point screen after a race (fze.pilotpoint.rel, one translation unit) */

/* one scene of the pilot point screen: name and its init, main and exit functions */
typedef struct PPScene {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} PPScene;

#include "game/game_main.h"



#include "game/pad.h"
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern s16 sels_get_chara_car(u32);

/* sprite tint, copied as one word into a packet's color */

typedef struct PPVec {
    f32 x;
    f32 y;
    f32 z;
} PPVec;

/* camera eye and target */
typedef struct PPCamera {
    u32 flags;
    PPVec eye;
    PPVec target;
    u8 pad_1C[8];
} PPCamera;

extern void mathutil_mtxA_from_view_look_at_roll(PPVec *, PPVec *, s16);
extern void CalcSingleLight(LightDef *);
extern void parts_set_color_record(void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void sound_play_pilot_exchange_se(s32);
#include "game/mode.h"

#include "game/sound_streams.h"


extern u32 light_calc_buf_size(u16, u16, u16);
extern void light_init_buf(void *);
extern void event_exec(void);
extern void timer_set_main_events_done(void);
extern void event_exit(void);
extern void LightMain(void *);
extern void scene_models_load(u32);
extern void scene_models_free(u32);
extern void bitmap_create_heap(int);
extern void bitmap_destroy_heap(int);
extern void load_mode_bitmaps(s16);
extern void load_free_mode_bitmaps(s16);
extern void bitmap_cache_open(int, int);
extern void bitmap_cache_close(int);
extern void screen_fade_set_alpha(f32);
extern void debug_text_clear(void);
extern void sound_scene_begin(void);
extern void sound_scene_end(void);
extern void sound_bgm_play(void *h, u8 track);
extern void game_get_race_state(RaceState *);
extern void sels_set_time_limit(s32 value);
extern void SelS_DispPolygonBG(void *);
extern void SelS_DispSpriteBG(void);
extern void sels_disp_ac_card_icons(void);
extern void sels_disp_ac_button_guide(u32 buttons, s32 alternate);
extern void sels_disp_message_bar_full(void *);
extern void sprite_draw_nine_slice(FontDrawPacket *, f32, f32, f32, f32);
typedef struct PPCardSerial {
    u32 serial_high;
    u32 serial_low;
} PPCardSerial;
#include "game/pad_state.h"
extern s32 memcard_enabled;
extern void font_set_color(GXColor color);
extern void font_printf_fit_width(f32, const char *, ...);
extern void sprite_set_cell_grid(u16, u16, u16, u16, u16, u16);
extern void sprite_set_cell(FontDrawPacket *, u32, s16, s16);
extern void sprite_draw_buffer(void);
extern s32 memcard_get_game_card_serial(PPCardSerial *);

extern s32 ranking_get_new_record_index(void);
extern s32 ghost_get_result(void);
extern s32 ghost_get_staff_result(void);
extern u8 pilotpoint_get_player_index(void);
extern void pilotpoint_result_noop(void);

/* one reward entry of .data 0x2AB4: a part id and its flags */
typedef struct PPOffer {
    s16 id;
    u32 flags;
} PPOffer;

/* the rewards of this visit (.bss 0x110) */
typedef struct PPExchange {
    u32 flags;
    s16 cursor;
    s16 return_cursor;
    PPOffer offers[8];
    u32 flash_start_frame;
    u32 flash_time;
} PPExchange;

typedef struct PPPilotModels {
    Rob robs[3];
} PPPilotModels;

/* Lap-rank sprite of one score category: name table, position and scale. */
typedef struct PPScoreSprite {
    char **names;
    s32 x;
    s32 y;
    f32 scale_x;
    f32 scale_y;
} PPScoreSprite;

/* One score category: points counted so far, points still to count and the per-frame step,
 * plus where its number is printed. */
typedef struct PPScore {
    s32 cur;
    s32 remaining;
    s32 step;
    s32 x;
    s32 y;
    f32 scale_x;
    f32 scale_y;
} PPScore;

/* Display order of the score categories and how many frames each phase of a row takes. */
typedef struct PPScoreRow {
    s32 index;
    s32 hide_if_zero;
    u8 mask;
    u8 pad_9[3];
    s32 unread_word;
    s32 sprite_frames;
    s32 count_frames;
    s32 wait_frames;
} PPScoreRow;
extern u8 pilotpoint_has_password(void);
extern u32 game_rand_seed;
extern s16 sels_get_car_chara_id(s16);
extern s16 sels_get_partner_num(s16);
extern s16 sels_get_partner_chara_id(s16, s16);
extern u16 screen_get_fb_width(void);
extern u32 strtable_find(StringTable *, const char *);
extern MachineRecord *game_get_machine_records_ptr(void);
extern void ax_get_random_parts_and_car(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
extern s16 parts_get_flagged_index_in_kind(s16, s16, u32);
extern s16 parts_get_random_flagged(s16, u32, u32);
extern u32 parts_get_flags(s16);
extern void sels_set_default_part_colors(s16, s16);

/* a machine's catalogue entry, filled by parts_get_info */
typedef struct PPPartInfo {
    s16 id;
    s16 kind;
    f32 weight;
    s16 grade;
    u8 pad_A[0x6];
} PPPartInfo;

/* a scissor rectangle for a sprite's vertex callback */
typedef struct PPRect {
    s16 x, y, w, h;
} PPRect;

extern void parts_get_info(s16, PPPartInfo *);
extern char *parts_get_name(s16, char *, s16);
extern s16 parts_get_kind(s16);
extern u16 screen_get_xfb_height(void);


extern void sels_disp_param_graph(s16 x, s16 y, s16 z, void *rec, s32 image, GXColor color, FontVertexCallback callback, f32 alpha);
extern char *sels_get_weight_class_text(f32, s16, char *);
extern void *parts_calc_car_parameters(s16, s16, s16, MachineParameterRecord *);
extern char *parts_get_car_name(s16, s16, s16, char *, s16);
extern void sels_disp_message_bar(void *);
extern void sels_disp_time_left(void);

extern s32 sels_is_time_over(void);
extern s32 memcard_enabled;
extern s16 sels_get_partner_num(s16);

/* one ticket reward: kind -1 ends the list; 0 machine part, 1 character, 2-4 parts, 5 BGM, 6 tickets */
typedef struct PPReward {
    s16 kind;
    u8 id;
    u8 pad;
    u16 image;
} PPReward;

extern s32 game_progress_is_part_in_shop(s16);
extern void game_progress_add_part_to_shop(s16);
extern void game_progress_reset_shop_music_to_mute_city(void);
void pilotpoint_mode_main(void);
void pilotpoint_update_timers(void);
void pilotpoint_submode_init(void);
void pilotpoint_prepare_init(void);
void pilotpoint_prepare_main(void);
void pilotpoint_prepare_exit(void);
void pilotpoint_result_point_init(void);
void pilotpoint_result_point_main(void);
void pilotpoint_result_point_exit(void);
void pilotpoint_garage_init(void);
void pilotpoint_garage_main(void);
void pilotpoint_garage_exit(void);
void pilotpoint_password_init(void);
void pilotpoint_password_main(void);
void pilotpoint_password_exit(void);
void pilotpoint_machine_get_init(void);
void pilotpoint_machine_get_main(void);
void pilotpoint_machine_get_exit(void);
void pilotpoint_memcard_init(void);
void pilotpoint_memcard_main(void);
void pilotpoint_memcard_exit(void);
void pilotpoint_gameover_init(void);
void pilotpoint_gameover_main(void);
void pilotpoint_gameover_exit(void);
void pilotpoint_dest_init(void);
void pilotpoint_dest_main(void);
void pilotpoint_dest_exit(void);
void pilotpoint_draw_points_label(PPScoreSprite *, f32);
void pilotpoint_draw_points_number(PPScore *, f32);
void pilotpoint_draw_pilot_rank_up(s32);
void pilotpoint_draw_points_reached(s32);
void pilotpoint_draw_pilot_title_promoted(s32);
void pilotpoint_draw_pilot_title_up(s32);
void pilotpoint_set_flash_time(u32);
void pilotpoint_get_preview_part_slots(s16 *, s16 *, s16 *);
void pilotpoint_get_replaced_part_slots(s16 *body_slot, s16 *cockpit_slot, s16 *booster_slot);
s16 pilotpoint_get_bought_parts(s16 *out);
s16 pilotpoint_get_offer_parts(s16 *out);
s16 pilotpoint_get_bought_pilots(s16 *out);
s16 pilotpoint_get_offer_pilots(s16 *out);

Rob *pilotpoint_get_preview_pilot(void);
Rob *pilotpoint_get_pilot_not_kept(void);
char *pilotpoint_get_text(s16, s16);
/* names of the link states, for the debug display */
char *pilotpoint_link_state_names[45] = {
    "NON",
    "MASTER RECV",
    "MASTER SEND",
    "SLAVE SEND",
    "SLAVE RECV",
    "INIT",
    "TEST",
    "TESTEND",
    "SETUP",
    "SETUP_DONE",
    "SETUP_COUNTER",
    "SETUP_CNT_DONE",
    "UNLINK",
    "COIN",
    "ENTRY_WAIT",
    "CHALLENGER",
    "CHALLENGER_OK",
    "ENTRY",
    "ENTRY_OK",
    "SINGLECHECK",
    "SINGLECHECK_OK",
    "COURSE",
    "COURSE_OK",
    "COURSE_DATA",
    "COURSE_DATA_OK",
    "MACHINE",
    "MACHINE_OK",
    "CONFIG",
    "CONFIG_OK",
    "COUNTERADJUST",
    "LINKWAIT",
    "LINKWAITOK",
    "LINKSEL",
    "LINKDELIVERYSTART",
    "LINKDELIVERY",
    "LINKDELIVERYOK",
    "LINKSELOK",
    "COURSEVIEW",
    "COURSEVIEW_OK",
    "LINKREQ",
    "LINKSTANDBY",
    "LINKOK",
    "LINK",
    "PAUSE",
    "ERROR",
};
/* the scenes of the pilot point screen: name, init, main, exit */
PPScene pilotpoint_submodes[8] = {
    {"prepare", pilotpoint_prepare_init, pilotpoint_prepare_main, pilotpoint_prepare_exit},
    {"result_point", pilotpoint_result_point_init, pilotpoint_result_point_main, pilotpoint_result_point_exit},
    {"garage", pilotpoint_garage_init, pilotpoint_garage_main, pilotpoint_garage_exit},
    {"password", pilotpoint_password_init, pilotpoint_password_main, pilotpoint_password_exit},
    {"machine_get", pilotpoint_machine_get_init, pilotpoint_machine_get_main, pilotpoint_machine_get_exit},
    {"memcard", pilotpoint_memcard_init, pilotpoint_memcard_main, pilotpoint_memcard_exit},
    {"gameover", pilotpoint_gameover_init, pilotpoint_gameover_main, pilotpoint_gameover_exit},
    {"dest", pilotpoint_dest_init, pilotpoint_dest_main, pilotpoint_dest_exit},
};
char *pilotpoint_garage_texts[13][6] = {
    {"You have the required Pilot Points. Please select the parts or the pilot. ", "", "", "", "", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xAA\x92\x99\x82\xDC\x82\xE8\x82\xDC\x82\xB5\x82\xBD\x81" "B\x8C\xF0\x8A\xB7\x82\xB5\x82\xBD\x82\xA2\x83p\x81[\x83" "c\x82\xE2\x83p\x83" "C\x83\x8D\x83" "b\x83g\x82\xF0\x91I\x91\xF0\x82\xB5\x82\xC4\x89\xBA\x82\xB3\x82\xA2\x81" "B"},
    {"You can exchange your Pilot Points for parts items. \nYou will spend your Pilot Points as you get the new parts. \nThe original parts \x81iformer pilot\x81j will be scrapped \x81ifired\x81j. \nPlease think carefully before making any decisions. ", "", "", "", "", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xF0\x83p\x81[\x83" "c\x93\x99\x82\xC9\x8C\xF0\x8A\xB7\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B\n\x8C\xF0\x8A\xB7\x82\xB7\x82\xE9\x82\xC6\x83|\x83" "C\x83\x93\x83g\x82\xCD\x8F\xC1\x94\xEF\x82\xB3\x82\xEA\x82\xDC\x82\xB7\x81" "B\n\x95\xCF\x8DX\x91O\x82\xCC\x83p\x81[\x83" "c\x81i\x83p\x83" "C\x83\x8D\x83" "b\x83g\x81j\x82\xCD\x94p\x8A\xFC\x8F\x88\x95\xAA\x81i\x89\xF0\x8C\xD9\x81j\x82\xB3\x82\xEA\x82\xDC\x82\xB7\x81" "B\n\x82\xE6\x82\xAD\x8Dl\x82\xA6\x82\xC4\x8C\x88\x92\xE8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"PILOT POINTS", "", "", "", "", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g"},
    {"BODY PARTS", "", "", "", "", "\x83{\x83" "f\x83" "B\x83p\x81[\x83" "c"},
    {"COCKPIT PARTS", "", "", "", "", "\x83R\x83" "b\x83N\x83s\x83" "b\x83g\x83p\x81[\x83" "c"},
    {"BOOST PARTS", "", "", "", "", "\x83u\x81[\x83X\x83g\x83p\x81[\x83" "c"},
    {"BODY", "", "", "", "", "\x83{\x83" "f\x83" "B"},
    {"COCKPIT", "", "", "", "", "\x83R\x83" "b\x83N\x83s\x83" "b\x83g"},
    {"BOOST", "", "", "", "", "\x83u\x81[\x83X\x83g"},
    {"GRIP", "", "", "", "", "\x83O\x83\x8A\x83" "b\x83v"},
    {"PILOT", "", "", "", "", "\x83p\x83" "C\x83\x8D\x83" "b\x83g"},
    {"Weight", "", "", "", "", "\x83" "E\x83G\x83" "C\x83g"},
    {"EXIT", "", "", "", "", "\x83" "C\x83O\x83W\x83" "b\x83g"},
};
char *pilotpoint_label_place_texts[6] = {"PLACE", "PLACE", "PLACE", "PLACE", "PLACE", "PLACE"};
char *pilotpoint_label_destroy_texts[6] = {"DESTROY", "DESTROY", "DESTROY", "DESTROY", "DESTROY", "DESTROY"};
char *pilotpoint_label_total_time_texts[6] = {"TOTAL TIME", "TOTAL TIME", "TOTAL TIME", "TOTAL TIME", "TOTAL TIME", "TOTAL TIME"};
char *pilotpoint_label_rank_in_texts[6] = {"RANK IN", "RANK IN", "RANK IN", "RANK IN", "RANK IN", "RANK IN"};
char *pilotpoint_label_safe_driving_texts[6] = {"SAFE DRIVING", "SAFE DRIVING", "SAFE DRIVING", "SAFE DRIVING", "SAFE DRIVING", "SAFE DRIVING"};
char *pilotpoint_label_booster_texts[6] = {"BOOSTER", "BOOSTER", "BOOSTER", "BOOSTER", "BOOSTER", "BOOSTER"};
char *pilotpoint_label_max_speed_texts[6] = {"MAX SPEED", "MAX SPEED", "MAX SPEED", "MAX SPEED", "MAX SPEED", "MAX SPEED"};
char *pilotpoint_label_champion_texts[6] = {"CHAMPION", "CHAMPION", "CHAMPION", "CHAMPION", "CHAMPION", "CHAMPION"};
char *pilotpoint_label_target_time_texts[6] = {"TARGET TIME", "TARGET TIME", "TARGET TIME", "TARGET TIME", "TARGET TIME", "TARGET TIME"};
char *pilotpoint_label_staff_ghost_texts[6] = {"STAFF GHOST", "STAFF GHOST", "STAFF GHOST", "STAFF GHOST", "STAFF GHOST", "STAFF GHOST"};
char *pilotpoint_label_special_texts[6] = {"SPECIAL", "SPECIAL", "SPECIAL", "SPECIAL", "SPECIAL", "SPECIAL"};
char *pilotpoint_label_total_texts[6] = {"TOTAL", "TOTAL", "TOTAL", "TOTAL", "TOTAL", "TOTAL"};
char *pilotpoint_label_current_points_texts[6] = {"CURRENT PILOT POINTS", "CURRENT PILOT POINTS", "CURRENT PILOT POINTS", "CURRENT PILOT POINTS", "CURRENT PILOT POINTS", "CURRENT PILOT POINTS"};
char *pilotpoint_label_points_to_parts_texts[6] = {"          more\npoints to get\nthe parts.", "UNTIL GET PARTS", "UNTIL GET PARTS", "UNTIL GET PARTS", "UNTIL GET PARTS", "\x83p\x81[\x83" "c\x83Q\x83" "b\x83g\x82\xDC\x82\xC5\n            pts"};
char *pilotpoint_label_parts_gained_texts[6] = {"Parts can be\n       gained", "UNTIL GET PARTS", "UNTIL GET PARTS", "UNTIL GET PARTS", "UNTIL GET PARTS", "\x83p\x81[\x83" "c\x82\xF0\x83Q\x83" "b\x83g\n        \x82\xC5\x82\xAB\x82\xDC\x82\xB7"};
char *pilotpoint_name_texts[6] = {"NAME", "NAME", "NAME", "NAME", "NAME", "NAME"};
char *pilotpoint_pilot_rank_texts[6] = {"PILOT RANK", "PILOT RANK", "PILOT RANK", "PILOT RANK", "PILOT RANK", "PILOT RANK"};
char *pilotpoint_great_texts[6] = {"Great!", "Great!", "Great!", "Great!", "Great!", "Great!"};
char *pilotpoint_rank_upgraded_texts[6] = {"Pilot Rank upgraded!", "PILOT RANK\x82\xAA\x8F\xE3\x82\xAA\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "PILOT RANK\x82\xAA\x8F\xE3\x82\xAA\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "PILOT RANK\x82\xAA\x8F\xE3\x82\xAA\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "PILOT RANK\x82\xAA\x8F\xE3\x82\xAA\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83\x89\x83\x93\x83N\x82\xAA\x8F\xE3\x82\xAA\x82\xE8\x82\xDC\x82\xB5\x82\xBD"};
char *pilotpoint_congratulation_texts[6] = {"Congratulation!", "Congratulation!", "Congratulation!", "Congratulation!", "Congratulation!", "Congratulation!"};
char *pilotpoint_points_reached_texts[6] = {"You have the required\nPilot Points!", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xAA\n\x92\x99\x82\xDC\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xAA\n\x92\x99\x82\xDC\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xAA\n\x92\x99\x82\xDC\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xAA\n\x92\x99\x82\xDC\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xAA\n\x92\x99\x82\xDC\x82\xE8\x82\xDC\x82\xB5\x82\xBD"};
char *pilotpoint_wonderful_texts[6] = {"Wonderful!", "Wonderful!", "Wonderful!", "Wonderful!", "Wonderful!", "Wonderful!"};
char *pilotpoint_title_promoted_texts[6] = {"Promoted to Pilot Title!", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83\x89\x83\x93\x83N\x82\xAA\x8F\xCC\x8D\x86\x82\xC9\n\x95\xCF\x82\xED\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83\x89\x83\x93\x83N\x82\xAA\x8F\xCC\x8D\x86\x82\xC9\n\x95\xCF\x82\xED\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83\x89\x83\x93\x83N\x82\xAA\x8F\xCC\x8D\x86\x82\xC9\n\x95\xCF\x82\xED\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83\x89\x83\x93\x83N\x82\xAA\x8F\xCC\x8D\x86\x82\xC9\n\x95\xCF\x82\xED\x82\xE8\x82\xDC\x82\xB5\x82\xBD", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83\x89\x83\x93\x83N\x82\xAA\x8F\xCC\x8D\x86\x82\xC9\n\x95\xCF\x82\xED\x82\xE8\x82\xDC\x82\xB5\x82\xBD"};
char *pilotpoint_title_upgraded_texts[6] = {"Pilot Title upgraded!", "\x90V\x82\xBD\x82\xC8\x8F\xCC\x8D\x86\x82\xF0\x93\xBE\x82\xDC\x82\xB5\x82\xBD", "\x90V\x82\xBD\x82\xC8\x8F\xCC\x8D\x86\x82\xF0\x93\xBE\x82\xDC\x82\xB5\x82\xBD", "\x90V\x82\xBD\x82\xC8\x8F\xCC\x8D\x86\x82\xF0\x93\xBE\x82\xDC\x82\xB5\x82\xBD", "\x90V\x82\xBD\x82\xC8\x8F\xCC\x8D\x86\x82\xF0\x93\xBE\x82\xDC\x82\xB5\x82\xBD", "\x90V\x82\xBD\x82\xC8\x8F\xCC\x8D\x86\x82\xF0\x93\xBE\x82\xDC\x82\xB5\x82\xBD"};
char *pilotpoint_help_message_texts[6] = {"You can customize your original machine as you earn the required Pilot Points. ", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xF0\x8BK\x92\xE8\x90\x94\x92\x99\x82\xDF\x82\xE9\x82\xC6\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x82\xF0\x83J\x83X\x83^\x83}\x83" "C\x83Y\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xF0\x8BK\x92\xE8\x90\x94\x92\x99\x82\xDF\x82\xE9\x82\xC6\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x82\xF0\x83J\x83X\x83^\x83}\x83" "C\x83Y\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xF0\x8BK\x92\xE8\x90\x94\x92\x99\x82\xDF\x82\xE9\x82\xC6\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x82\xF0\x83J\x83X\x83^\x83}\x83" "C\x83Y\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xF0\x8BK\x92\xE8\x90\x94\x92\x99\x82\xDF\x82\xE9\x82\xC6\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x82\xF0\x83J\x83X\x83^\x83}\x83" "C\x83Y\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B", "\x83p\x83" "C\x83\x8D\x83" "b\x83g\x83|\x83" "C\x83\x93\x83g\x82\xF0\x8BK\x92\xE8\x90\x94\x92\x99\x82\xDF\x82\xE9\x82\xC6\x83I\x83\x8A\x83W\x83i\x83\x8B\x83}\x83V\x83\x93\x82\xF0\x83J\x83X\x83^\x83}\x83" "C\x83Y\x82\xC5\x82\xAB\x82\xDC\x82\xB7\x81" "B"};
/* memory card messages: English, German, French, Spanish, Italian, Japanese */
char *pilotpoint_memcard_texts[29][6] = {
    {"Now Loading. \n\tDo not pull out the Memory Card. \n\tIt can damage the file. \n", "Now Loading GER", "Now Loading FRA", "Now Loading SPA", "Now Loading ITA", "\x83\x8D\x81[\x83h\x92\x86\x82\xC5\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\x83t\x83@\x83" "C\x83\x8B\x82\xAA\x89\xF3\x82\xEA\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81" "B\n"},
    {"Failed to load. \n\tPlease remove the Memory Card. \n", "Load Failed GER", "Load Failed FRA", "Load Failed SPA", "Load Failed ITA", "\x83\x8D\x81[\x83h\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tThere is no F-ZERO GX game data. \n\tPlease remove the Memory Card. \n", "No File GER", "No File FRA", "No File SPA", "No File ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x82" "e\x81|\x82y\x82" "d\x82q\x82n \x82" "f\x82w\x82\xCC\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xAA\x93\xFC\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \nF-ZERO GX game data is corrupted. \n\tPlease remove the Memory Card. \n", "File Broken GER", "File Broken FRA", "File Broken SPA", "File Broken ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x82" "e\x81|\x82y\x82" "d\x82q\x82n \x82" "f\x82w\x82\xCC\x83Q\x81[\x83\x80\x83" "f\x81[\x83^\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tThis Memory Card needs to be\n\tformatted by NINTENDO GAMECUBE. \n\tPlease remove the Memory Card. \n", "Encoding GER", "Encoding FRA", "Encoding SPA", "Encoding ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x82m\x82h\x82m\x82s\x82" "d\x82m\x82" "c\x82n\x81@\x82" "f\x82`\x82l\x82" "d\x82" "b\x82t\x82" "a\x82" "d\x82\xC5\x8F\x89\x8A\xFA\x89\xBB\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tThis Memory Card is broken or unformatted.  \n\tPlease remove the Memory Card. \n", "IO Error GER", "IO Error FRA", "IO Error SPA", "IO Error ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x89\xF3\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xA9\x81" "A\n\t\x83t\x83H\x81[\x83}\x83" "b\x83g\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"This Memory Card can not be used. \n\tPlease remove the Memory Card. \n", "Other Error GER", "Other Error FRA", "Other Error SPA", "Other Error ITA", "\x82\xB1\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Playing without the Memory Card. \n", "Memcard no use GER", "Memcard no use FRA", "Memcard no use SPA", "Memcard no use ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8Eg\x82\xED\x82\xB8\x82\xC9\x83v\x83\x8C\x83" "C\x82\xB5\x82\xDC\x82\xB7\x81" "B\n"},
    {"Wrong Memory Card. Please remove\n\t the Memory Card and insert \n\tthe /bcff0000/Original Memory Card/bcffffff/ which you started\n\t the game. Save within the given time. \n ", "not same card GER", "not same card FRA", "not same card SPA", "not same card ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x8D\xB7\x82\xB5\x91\xD6\x82\xA6\x82\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83Q\x81[\x83\x80\x8AJ\x8En\x8E\x9E\x82\xC9\x8Eg\x97p\x82\xB5\x82\xBD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8D\xB7\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83^\x83" "C\x83\x80\x83" "A\x83" "E\x83g\x82\xC9\x82\xC8\x82\xE9\x82\xC6\x83Z\x81[\x83u\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Canceled \n", "canceled GER\n", "canceled FRA", "canceled SPA", "not same card ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x83Z\x81[\x83u\x82\xB5\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n"},
    {"Cound not read the data from the Memory Card. \n\t Please remove the Memory Card. \n", "Can not read GER", "Can not read FRA", "Can not read SPA", "Can not read ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x83" "f\x81[\x83^\x82\xAA\x93\xC7\x82\xDF\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"There is no Memory Card. Please insert\n\t the /bcff0000/original/bcffffff/ Memory Card which started\n\t the game. Save within the given time. \n\tSave within the given time. \n", "Pull out Memcard GER", "Pull out Memcard FRA", "Pull out Memcard SPA", "Pull out Memcard ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x94\xB2\x82\xA9\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\n\x83Q\x81[\x83\x80\x8AJ\x8En\x8E\x9E\x82\xC9\x8Eg\x97p\x82\xB5\x82\xBD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\n\t\x8D\xB7\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83^\x83" "C\x83\x80\x83" "A\x83" "E\x83g\x82\xC9\x82\xC8\x82\xE9\x82\xC6\x83Z\x81[\x83u\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Now saving. \n\tDo not pull out the Memory Card. \n\tIt can damage the file. \n", "Now saving GER", "Now Saving FRA", "Now Saving SPA", "Now Saving ITA", "\x83Z\x81[\x83u\x92\x86\x82\xC5\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\x83t\x83@\x83" "C\x83\x8B\x82\xAA\x89\xF3\x82\xEA\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81" "B\n"},
    {"Finished saving in the Memory card. \n", "Save ok GER", "Save ok FRA", "Save ok SPA", "Save ok ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xD6\x82\xCC\x83Z\x81[\x83u\x82\xAA\x8FI\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n"},
    {"Failed to save in the Memory Card. \n\tPlease remove the Memory Card. \n", "Save failed GER", "Save failed FRA", "Save failed SPA", "Save failed ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xD6\x82\xCC\x83Z\x81[\x83u\x82\xAA\x90\xB3\x8F\xED\x82\xC9\n\t\x8Ds\x82\xC8\x82\xED\x82\xEA\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA2\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"The Memory Card is ready. \n\tDo not touch the Memory Card during the play. \n\tIt can damage the file. \n ", "Memcard ready GER", "Memcard ready FRA", "Memcard ready SPA", "Memcard ready ITA", "/bcffff00/\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x8F\x80\x94\xF5\x82\xAA\x82\xC5\x82\xAB\x82\xDC\x82\xB5\x82\xBD\x81" "B/bcffffff/\n\t\x83v\x83\x8C\x83" "C\x92\x86\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x82\xCD\x8Ds\x82\xC8\x82\xED\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x83t\x83@\x83" "C\x83\x8B\x82\xAA\x89\xF3\x82\xEA\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81" "B\n"},
    {"Now checking. \nDo not pull out the Memory Card. \nIt can damage the file\n ", "Memcard checking GER", "Memcard checking FRA", "Memcard checking SPA", "Memcard checking ITA", "\x83`\x83" "F\x83" "b\x83N\x92\x86\x82\xC5\x82\xB7\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x94\xB2\x82\xA9\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Please insert F-ZERO LICENSE CARD after\n\tthe data is loaded from the Memory Card. ", "Defalut GER", "Default FRA", "Default SPA", "Default ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x83" "f\x81[\x83^\x83\x8D\x81[\x83h\x82\xAA\x8A\xAE\x97\xB9\x82\xB7\x82\xE9\x82\xDC\x82\xC5\n\t \x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xCC\x91}\x93\xFC\x82\xF0\x82\xA8\x91\xD2\x82\xBF\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Please make sure there is no foreign objectin the slot,\tbefore you insert the Memory Card. \nIt is recommended to only save F-ZERO GX data in the Memory Card.  \nDo not touch the Memory Cardduring the play. It can damage to file. \n", "Caution GER", "Caution FRA", "Caution SPA", "Caution ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8D\xB7\x82\xB5\x8D\x9E\x82\xDE\x91O\x82\xC9\x83X\x83\x8D\x83" "b\x83g\x82\xC9\x88\xD9\x8F\xED\x82\xAA\x82\xC8\x82\xA2\x82\xA9\x8Am\x94" "F\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n\t\x81u\x82" "e\x82y\x82" "d\x82q\x82n\x81@\x82" "f\x82w\x81v\x88\xC8\x8AO\x82\xCC\x83" "f\x81[\x83^\x82\xF0\x93\xFC\x82\xEA\x82\xC8\x82\xA2\x82\xC5\x8Eg\x97p\x82\xB7\x82\xE9\x82\xB1\x82\xC6\x82\xF0\x90\x84\x8F\xA7\x82\xB5\x82\xDC\x82\xB7\x81" "B\n\t\x83v\x83\x8C\x83" "C\x92\x86\x82\xCC\x83J\x81[\x83h\x82\xCC\x94\xB2\x82\xAB\x8D\xB7\x82\xB5\x82\xCD\x81" "A\x90\xE2\x91\xCE\x82\xC9\x82\xA8\x82\xE2\x82\xDF\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"NINTENDO GAMECUBE Memory Card\n\tcan not\tbe used at this time. \n", "Memcard Off GER", "Memcard Off FRA", "Memcard Off SPA", "Memcard Off ITA", "\x82\xBD\x82\xBE\x8D\xA1\x81" "A\x82m\x82h\x82m\x82s\x82" "d\x82m\x82" "c\x82n\x81@\x82" "f\x82`\x82l\x82" "d\x82" "b\x82t\x82" "a\x82" "d\n\t\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8Eg\x97p\x82\xB7\x82\xE9\x82\xB1\x82\xC6\x82\xAA\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Memory Card ca not be used at this time. \n", "All Card Off GER", "All Card Off FRA", "All Card Off SPA", "All Card Off ITA", "\x82\xBD\x82\xBE\x8D\xA1\x81" "A\x83J\x81[\x83h\x82\xCC\x8Eg\x97p\x82\xCD\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Error occurred in the Memory Card Slot\n\tPlease Follow the instructions on the screen", "Slot Error GER", "Slot Error FRA", "Slot Error SPA", "Slot Error ITA", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x83X\x83\x8D\x83" "b\x83g\x82\xC9\x83G\x83\x89\x81[\x82\xAA\x94\xAD\x90\xB6\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n\x89\xE6\x96\xCA\x82\xCC\x8Ew\x8E\xA6\x82\xC9\x8F]\x82\xC1\x82\xC4\x89\xBA\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Memory Cad can not be used at this time. \n", "No Receive GER", "No Receive FRA", "No Receive SPA", "No Receive ITA", "\x82\xBD\x82\xBE\x8D\xA1\x81" "A\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x8E\xF3\x95t\x82\xCD\x8Ds\x82\xC8\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\n\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8Eg\x97p\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\n"},
    {"Insert the Memory Card with F-ZERO GX data. \n", "Insert Memcard GER", "Insert Memcard FRA", "Insert Memcard SPA", "Insert Memcard ITA", "\x82" "e\x81|\x82y\x82" "d\x82q\x82n\x81@\x82" "f\x82w\x82\xCC\x83" "f\x81[\x83^\x82\xAA\x93\xFC\x82\xC1\x82\xBD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8D\xB7\x82\xB5\x82\xC4\x89\xBA\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"},
    {"Do not insert the Memory Card with an important data. \nIt can get damaged\n", "No use Important card GER", "No use Important card FRA", "No use Important card SPA", "No use Important card ITA", "\x83" "f\x81[\x83^\x82\xAA\x8E\xB8\x82\xED\x82\xEA\x82\xE9\x8B\xB0\x82\xEA\x82\xAA\x82\xA0\x82\xE9\x82\xCC\x82\xC5\x91\xE5\x90\xD8\x82\xC8\x83J\x81[\x83h\x82\xCD\x8Eg\x97p\x82\xB5\x82\xC8\x82\xA2\x82\xC5\x89\xBA\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B"},
    {"Now checking...\n", "Now checking GER", "Now checking FRA", "Now checking SPA", "Now checking ITA", "\x83`\x83" "F\x83" "b\x83N\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "E\x81" "E\x81" "E\n"},
    {"Succeeded to read/write\n", "Read Write OK GER", "Read Write OK FRA", "Read Write OK SPA", "Read Write OK ITA", "\x83\x8A\x81[\x83h\x81^\x83\x89\x83" "C\x83g\x82\xC5\x82\xAB\x82\xDC\x82\xB5\x82\xBD\n"},
    {"Failed to read/write\n", "Read Write falied GER", "Read Write failed FRA", "Read Write failed SPA", "Read Write failed ITA", "\x83\x8A\x81[\x83h\x81^\x83\x89\x83" "C\x83g\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\n"},
    {"Please insert the Memory Card\nbefore you insert the F-ZERO LICENSE CARD.\n", "Read Write falied GER", "Read Write failed FRA", "Read Write failed SPA", "Read Write failed ITA", "\x83\x81\x83\x82\x83\x8A\x81|\x83J\x81[\x83h\x82\xF0\x82\xB2\x8Eg\x97p\x82\xB7\x82\xE9\x95\xFB\x82\xCD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x90\xE6\x82\xC9\x8D\xB7\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2"},
};
PPOffer pilotpoint_offer_templates[8] = {
    {-1, 0x24},
    {-1, 0x8},
    {-1, 0x2A},
    {-1, 0x8},
    {-1, 0x2A},
    {-1, 0x8},
    {-1, 0x2A},
    {-1, 0x30},
};
PPScoreSprite pilotpoint_parts_gained_sprite = {pilotpoint_label_parts_gained_texts, 533, 337, 0.45f, 0.55f};
PPScoreSprite pilotpoint_label_sprites[14] = {
    {pilotpoint_label_place_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_destroy_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_total_time_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_rank_in_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_safe_driving_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_booster_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_max_speed_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_champion_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_target_time_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_staff_ghost_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_special_texts, 136, 0, 0.5f, 0.5f},
    {pilotpoint_label_total_texts, 136, 336, 0.7f, 0.7f},
    {pilotpoint_label_current_points_texts, 136, 380, 0.5f, 0.7f},
    {pilotpoint_label_points_to_parts_texts, 533, 335, 0.45f, 0.55f},
};
PPScore pilotpoint_score_counters[14] = {
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 0, 0.6f, 0.6666666f},
    {0, 0, 0, 504, 336, 0.8f, 0.8333333f},
    {0, 0, 0, 504, 380, 0.8f, 0.8333333f},
    {0, 0, 0, 597, 344, 0.45f, 0.5833333f},
};
PPScoreRow pilotpoint_score_rows[14] = {
    {11, 0, 0x3, {0}, 0, 0, 0, 0},
    {12, 0, 0x3, {0}, 0, 0, 0, 0},
    {13, 0, 0x3, {0}, 0, 0, 0, 0},
    {0, 0, 0x1, {0}, 25, 10, 5, 10},
    {1, 0, 0x1, {0}, 25, 10, 5, 10},
    {2, 0, 0x2, {0}, 25, 10, 5, 10},
    {3, 1, 0x2, {0}, 25, 10, 5, 10},
    {4, 0, 0x3, {0}, 25, 10, 5, 10},
    {5, 0, 0x3, {0}, 25, 10, 5, 10},
    {6, 0, 0x2, {0}, 25, 10, 5, 10},
    {7, 1, 0x1, {0}, 25, 10, 5, 10},
    {8, 1, 0x2, {0}, 25, 10, 5, 10},
    {9, 1, 0x2, {0}, 25, 10, 5, 10},
    {10, 1, 0x3, {0}, 25, 10, 5, 10},
};
u32 pilotpoint_part_flag_mask = 0x80000000;
s16 pilotpoint_unused_s16_thirty = 30;
s16 pilotpoint_part_lod = 1;
u32 pilotpoint_part_lod_mask = 0x2;
u32 pilotpoint_unused_u32_bit16 = 0x10000;
u32 pilotpoint_pilot_lod_mask = 0x40000000;
u32 pilotpoint_pilot_color_mask = 0x80000000;
s32 pilotpoint_garage_disp_event = -1;
s32 pilotpoint_rob_events[6] = {-1, -1, -1, -1, -1, -1};
u32 pilotpoint_reward_kind0_images[6] = {0x8D00, 0x8D01, 0x8D02, 0x8D03, 0x8D04, 0x8D05};
u32 pilotpoint_reward_part_images[3] = {0x8D12, 0x8D11, 0x8D13};
u32 pilotpoint_reward_kind1_images[10] = {0x8D06, 0x8D07, 0x8D08, 0x8D09, 0x8D0A, 0x8D0B, 0x8D0C, 0x8D0D, 0x8D0E, 0x8D0F};

s32 pilotpoint_submode_timer = 0;
s32 pilotpoint_result_skipped = 0;
s32 pilotpoint_result_frame = 0;
s32 pilotpoint_result_row_y = 0;
s32 pilotpoint_result_row_count = 0;
void *pilotpoint_light_buffer = 0;
void *pilotpoint_machine_get_ring_model = NULL;
TaskManager *pilotpoint_calc_event_manager;
TaskManager *pilotpoint_disp_event_manager;
s32 pilotpoint_prepare_frame_width;
s32 pilotpoint_prepare_frame_height;
s32 pilotpoint_prepare_frame_width_step;
s32 pilotpoint_prepare_frame_height_step;
s32 pilotpoint_prepare_fade_timer;
s32 pilotpoint_show_target_time;
s32 pilotpoint_show_champion;
s32 pilotpoint_count_end_frame;
s32 pilotpoint_points_goal;
s32 pilotpoint_points;
s32 pilotpoint_points_reached;
s32 pilotpoint_points_reached_timer;
s32 pilotpoint_unread_reached_goal;
char pilotpoint_pilot_name[0x14];
char pilotpoint_old_title[0x40];
char pilotpoint_new_title[0x40];
s32 pilotpoint_rank_up_pending;
s32 pilotpoint_rank_up_timer;
s32 pilotpoint_title_promoted_timer;
s32 pilotpoint_title_up_timer;
s32 pilotpoint_title_promoted;
s32 pilotpoint_title_upgraded;
s32 pilotpoint_old_rank;
s32 pilotpoint_new_rank;
PPExchange pilotpoint_exchange;
s16 pilotpoint_offer_part_set_count;
s16 pilotpoint_offer_pilot_count;
s16 pilotpoint_part_model_count;
s16 pilotpoint_pilot_model_count;
MachineRecord pilotpoint_preview_record __attribute__((aligned(32)));
void *pilotpoint_preview_part_models; /* MachineParts records */
MachineParts *pilotpoint_offer_part_models;
RenderView *pilotpoint_offer_part_views;
RenderView *pilotpoint_offer_pilot_views;
PPPilotModels *pilotpoint_offer_pilot_models;
Rob pilotpoint_current_pilot_models[3];
RenderView pilotpoint_machine_view[1];
RenderView pilotpoint_pilot_view[1];
s32 pilotpoint_garage_intro_timer;
s32 pilotpoint_garage_intro_shown;
PPCamera pilotpoint_camera;
PPRect pilotpoint_offer_pilot_scissor;
PPRect pilotpoint_preview_pilot_scissor;
s32 pilotpoint_next_submode;
PPReward pilotpoint_rewards[54];

/* fzgx:begin _prolog */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
void _prolog(void) {
    RaceState race;

    rel_loader_mode_main = pilotpoint_mode_main;
    rel_loader_mode_draw = pilotpoint_update_timers;
    rel_loader_submode_init = pilotpoint_submode_init;

    pilotpoint_light_buffer = alloc_from_heap(__OSCurrHeap, light_calc_buf_size(0x20, 0x20, 0x40), "pilotpoint.c", 787);
    light_init_buf(pilotpoint_light_buffer);

    pilotpoint_calc_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "pilotpoint.c", 788);
    event_init(pilotpoint_calc_event_manager, 0x80);

    pilotpoint_disp_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "pilotpoint.c", 789);
    event_init(pilotpoint_disp_event_manager, 0x80);

    event_set_manager(pilotpoint_disp_event_manager);
    event_set("LightMain", LightMain, pilotpoint_light_buffer, 2);

    scene_models_load(1);
    bitmap_create_heap(2);
    load_mode_bitmaps(13);
    load_mode_bitmaps(1);
    bitmap_cache_open(2, 0);

    mode_next_submode = SCENE_ID(0xAC);
    screen_fade_set_alpha(0.0f);

    debug_text_clear();
    sound_scene_begin();

    sound_bgm_play(sound_streams->bgm, 0x1F);
    pilotpoint_get_player_index();
    game_get_race_state(&race);
}
/* fzgx:end _prolog */

/* fzgx:begin _epilog */
void _epilog(void) {
    event_set_manager(pilotpoint_calc_event_manager);
    event_exit();
    event_set_manager(pilotpoint_disp_event_manager);
    event_exit();
    bitmap_cache_close(2);
    load_free_mode_bitmaps(1);
    load_free_mode_bitmaps(13);
    bitmap_destroy_heap(2);
    scene_models_free(1);
    sound_scene_end();
    alloc_free_to_heap(__OSCurrHeap, pilotpoint_light_buffer, "pilotpoint.c", 860);
    pilotpoint_light_buffer = 0;
}
/* fzgx:end _epilog */

/* fzgx:begin pilotpoint_mode_main */
void pilotpoint_mode_main(void) {
    event_set_manager(pilotpoint_calc_event_manager);
    event_exec();
    timer_set_main_events_done();
    event_set_manager(pilotpoint_disp_event_manager);
    event_exec();
}
/* fzgx:end pilotpoint_mode_main */

/* fzgx:begin pilotpoint_update_timers */
void pilotpoint_update_timers(void) {
    pilotpoint_submode_timer--;
    if (race_select.time_left != 0xFFFFFFFFU) {
        race_select.time_left--;
    }
}
/* fzgx:end pilotpoint_update_timers */

/* fzgx:begin pilotpoint_submode_init */
void pilotpoint_submode_init(void) {
    PPScene *scene;
    s32 index;

    scene = pilotpoint_submodes;
    index = mode_current_submode;
    scene += index - SCENE_ID(172);
    rel_loader_submode_main = scene->main;
    rel_loader_submode_exit = scene->exit;
    scene->init();
}
/* fzgx:end pilotpoint_submode_init */

/* fzgx:begin pilotpoint_prepare_init */
void pilotpoint_prepare_init(void) {
    u32 old_flags;

    pilotpoint_submode_timer = 60;
    old_flags = race_select.flags;
    pilotpoint_prepare_frame_width = 24;
    pilotpoint_prepare_frame_height = 24;
    pilotpoint_prepare_frame_width_step = 16;
    pilotpoint_prepare_frame_height_step = 16;
    pilotpoint_prepare_fade_timer = 12;
    race_select.flags = old_flags | 0x40000000;
    sels_set_time_limit(539);
    race_select.flags = old_flags;
    sound_se_play(0xA9110000);
}
/* fzgx:end pilotpoint_prepare_init */

/* fzgx:begin pilotpoint_prepare_main */
void pilotpoint_prepare_main(void) {
    f32 label_y;
    f32 label_x;
    f32 alpha;
    f32 middle_corner;
    f32 title_corner;
    f32 lower_corner;
    f32 bottom_corner;
    f64 fade_length;
    f32 max_alpha;
    f32 left_size_1;
    f32 left_size_2;
    f32 left_size_3;
    f32 left_size_4;
    f32 left_size_5;
    f32 left_size_6;
    f32 left_size_7;
    f32 left_size_8;
    f32 right_size_1;
    f32 right_size_2;
    f32 right_size_3;
    f32 right_size_4;
    f32 right_size_5;
    f32 right_size_6;
    f32 wide_corner;
    f32 right_size_8;
    FontDrawPacket packet;

    SelS_DispPolygonBG(NULL);
    SelS_DispSpriteBG();
    sels_disp_ac_card_icons();
    sels_disp_ac_button_guide(0x1000000, 1);
    sels_disp_message_bar_full(pilotpoint_help_message_texts[main_language]);
    packet = sprite_default_packet;
    label_x = 167.0f;
    label_y = 38.0f;
    packet.image = 0x10000 - 28155;
    packet.x = label_x;
    packet.y = label_y;
    packet.z = 90.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x10000 - 25045;
    packet.flags = 10;
    pilotpoint_prepare_frame_height += pilotpoint_prepare_frame_height_step;
    if (pilotpoint_prepare_frame_height > 190) {
        pilotpoint_prepare_frame_height = 190;
        pilotpoint_prepare_frame_width += pilotpoint_prepare_frame_width_step;
    }
    if (pilotpoint_prepare_frame_width > 396) {
        pilotpoint_prepare_frame_width = 396;
    }
    packet.x = 320.0f;
    packet.y = 216.0f;
    middle_corner = 8.0f;
    sprite_draw_nine_slice(&packet, pilotpoint_prepare_frame_width, pilotpoint_prepare_frame_height, middle_corner, middle_corner);
    packet.x = 320.0f;
    packet.y = 96.0f;
    title_corner = 8.0f;
    sprite_draw_nine_slice(&packet, pilotpoint_prepare_frame_width, 38.0f, title_corner, title_corner);
    packet.x = 320.0f;
    packet.y = 336.0f;
    lower_corner = 8.0f;
    sprite_draw_nine_slice(&packet, pilotpoint_prepare_frame_width, 38.0f, lower_corner, lower_corner);
    packet.x = 320.0f;
    packet.y = 380.0f;
    bottom_corner = 8.0f;
    sprite_draw_nine_slice(&packet, pilotpoint_prepare_frame_width, 38.0f, bottom_corner, bottom_corner);
    if (pilotpoint_prepare_frame_width == 396 && pilotpoint_prepare_frame_height == 190) {
        fade_length = 12.0;
        max_alpha = 1.0f;
        alpha = fade_length - pilotpoint_prepare_fade_timer;
        alpha /= fade_length;
        if (alpha > max_alpha) {
            alpha = max_alpha;
        }
        packet.alpha = alpha;
        packet.x = 99.0f;
        packet.y = 96.0f;
        left_size_1 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_1, left_size_1, 8.0f, 8.0f);
        packet.x = 99.0f;
        packet.y = 140.0f;
        left_size_2 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_2, left_size_2, 8.0f, 8.0f);
        packet.x = 99.0f;
        packet.y = 178.0f;
        left_size_3 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_3, left_size_3, 8.0f, 8.0f);
        packet.x = 99.0f;
        packet.y = 216.0f;
        left_size_4 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_4, left_size_4, 8.0f, 8.0f);
        packet.x = 99.0f;
        packet.y = 254.0f;
        left_size_5 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_5, left_size_5, 8.0f, 8.0f);
        packet.x = 99.0f;
        packet.y = 292.0f;
        left_size_6 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_6, left_size_6, 8.0f, 8.0f);
        packet.x = 99.0f;
        packet.y = 336.0f;
        left_size_7 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_7, left_size_7, 8.0f, 8.0f);
        packet.x = 99.0f;
        packet.y = 380.0f;
        left_size_8 = 30.0f;
        sprite_draw_nine_slice(&packet, left_size_8, left_size_8, 8.0f, 8.0f);
        packet.x = 541.0f;
        packet.y = 96.0f;
        right_size_1 = 30.0f;
        sprite_draw_nine_slice(&packet, right_size_1, right_size_1, 8.0f, 8.0f);
        packet.x = 541.0f;
        packet.y = 140.0f;
        right_size_2 = 30.0f;
        sprite_draw_nine_slice(&packet, right_size_2, right_size_2, 8.0f, 8.0f);
        packet.x = 541.0f;
        packet.y = 178.0f;
        right_size_3 = 30.0f;
        sprite_draw_nine_slice(&packet, right_size_3, right_size_3, 8.0f, 8.0f);
        packet.x = 541.0f;
        packet.y = 216.0f;
        right_size_4 = 30.0f;
        sprite_draw_nine_slice(&packet, right_size_4, right_size_4, 8.0f, 8.0f);
        packet.x = 541.0f;
        packet.y = 254.0f;
        right_size_5 = 30.0f;
        sprite_draw_nine_slice(&packet, right_size_5, right_size_5, 8.0f, 8.0f);
        packet.x = 541.0f;
        packet.y = 292.0f;
        right_size_6 = 30.0f;
        sprite_draw_nine_slice(&packet, right_size_6, right_size_6, 8.0f, 8.0f);
        packet.x = 575.0f;
        packet.y = 336.0f;
        wide_corner = 8.0f;
        sprite_draw_nine_slice(&packet, 98.0f, 42.0f, wide_corner, wide_corner);
        packet.x = 541.0f;
        packet.y = 380.0f;
        right_size_8 = 30.0f;
        sprite_draw_nine_slice(&packet, right_size_8, right_size_8, 8.0f, 8.0f);
        pilotpoint_prepare_fade_timer--;
    }
    if (pilotpoint_submode_timer < 0) {
        mode_next_submode = SCENE_ID(173);
    }
}
/* fzgx:end pilotpoint_prepare_main */

/* fzgx:begin pilotpoint_prepare_exit */
// pilotpoint_prepare_exit: empty in retail (single blr).
void pilotpoint_prepare_exit(void) {
}
/* fzgx:end pilotpoint_prepare_exit */

/* fzgx:begin pilotpoint_result_point_init */
void pilotpoint_result_point_init(void) {
    RaceState race;
    GamePlayer *player;
    s32 rank;
    PPScore *score;
    s32 i;
    PPScoreRow *row;
    s32 total;
    u8 mask;
    u32 oldFlags;
    f64 product;
    s32 limit;
    s32 cap;

    pilotpoint_show_target_time = 0;
    pilotpoint_show_champion = 0;
    score = pilotpoint_score_counters;
    for (i = 0; i < 14; i++, score++) {
        score->cur = 0;
        score->step = 0;
        score->remaining = 0;
    }
    game_get_race_state(&race);
    player = &race.players[pilotpoint_get_player_index()];
    pilotpoint_score_counters[0].cur = player->place_points / 10 * 10;
    pilotpoint_score_counters[1].cur = player->destroy_points / 10 * 10;
    pilotpoint_score_counters[2].cur = player->total_time_points / 10 * 10;
    if (race.mode == 2) {
        rank = ranking_get_new_record_index() + 1;
        if (rank == 0 || (race.flags & 0x1000) == 0) {
            pilotpoint_score_counters[3].cur = 0;
        } else if (rank == 1) {
            pilotpoint_score_counters[3].cur = 5000;
        } else if (rank == 2) {
            pilotpoint_score_counters[3].cur = 4000;
        } else if (rank == 3) {
            pilotpoint_score_counters[3].cur = 3000;
        } else if (rank == 4) {
            pilotpoint_score_counters[3].cur = 2000;
        } else if (rank == 5) {
            pilotpoint_score_counters[3].cur = 1500;
        } else if (rank >= 6 && rank <= 30) {
            pilotpoint_score_counters[3].cur = 999 - (rank - 5) * 10;
        } else {
            pilotpoint_score_counters[3].cur = 0;
        }
    } else {
        pilotpoint_score_counters[3].cur = 0;
    }
    pilotpoint_score_counters[3].cur = pilotpoint_score_counters[3].cur / 10 * 10;
    pilotpoint_score_counters[4].cur = player->safe_driving_points / 10 * 10;
    pilotpoint_score_counters[5].cur = player->booster_points / 10 * 10;
    pilotpoint_score_counters[6].cur = player->max_speed_points / 10 * 10;
    if (pilotpoint_show_champion != 0) {
        pilotpoint_score_counters[7].cur = (s32)player->champion_points / 10 * 10;
    } else {
        pilotpoint_score_counters[7].cur = 0;
    }
    if (pilotpoint_show_target_time != 0) {
        pilotpoint_score_counters[8].cur = (s32)player->target_time_points / 10 * 10;
    } else {
        pilotpoint_score_counters[8].cur = 0;
    }
    if (race.mode == 2) {
        if (ghost_get_staff_result() == 1 && player->race_places[0] != 254) {
            pilotpoint_score_counters[9].cur = 50000;
        } else {
            pilotpoint_score_counters[9].cur = 0;
        }
    } else {
        pilotpoint_score_counters[9].cur = 0;
    }
    pilotpoint_score_counters[10].cur = player->special_points / 10 * 10;
    if (race.mode == 2 && ghost_get_staff_result() == 0 && ghost_get_result() == 1) {
        if (race_select.ghost_choice == 3) {
            pilotpoint_score_counters[10].cur += 3000;
        } else if (race_select.ghost_choice == 2) {
            pilotpoint_score_counters[10].cur += 2000;
        } else if (race_select.ghost_choice == 1) {
            pilotpoint_score_counters[10].cur += 1000;
        }
    }
    race_select.ghost_choice = 0;
    pilotpoint_result_row_count = 0;
    mask = (race_select.mode == 9) ? 1 : 2;
    for (i = 0, row = pilotpoint_score_rows; i < 14; i++, row++) {
        score = &pilotpoint_score_counters[row->index];
        if (score->cur + score->remaining != 0 || row->hide_if_zero == 0) {
            if ((row->mask & mask) != 0) {
                if (!(row->index == 11 || row->index == 12 || row->index == 13)) {
                    pilotpoint_result_row_count++;
                }
            }
        }
    }
    product = 25.0 * pilotpoint_result_row_count;
    pilotpoint_count_end_frame = 60.0 + product;
    total = 0;
    for (i = 0; i < 14; i++) {
        PPScoreRow *row = pilotpoint_score_rows;
        s32 j;

        for (j = 0; j < 14; j++, row++) {
            if (row->index == i) {
                break;
            }
        }
        total += pilotpoint_score_counters[i].cur;
        pilotpoint_score_counters[i].remaining = pilotpoint_score_counters[i].cur;
        pilotpoint_score_counters[i].step = pilotpoint_score_counters[i].remaining / (row->count_frames - 1);
        pilotpoint_score_counters[i].cur = 0;
    }
    pilotpoint_score_counters[11].step = total / 29.0;
    cap = 99900;
    limit = 100000;
    pilotpoint_score_counters[12].cur = cap;
    pilotpoint_points_goal = limit;
    pilotpoint_points = cap;
    pilotpoint_score_counters[13].cur = 100;
    pilotpoint_points_reached = 0;
    pilotpoint_points_reached_timer = 0;
    if (total + cap - limit >= 0) {
        pilotpoint_points_reached = 1;
        pilotpoint_points_reached_timer = 240;
        pilotpoint_unread_reached_goal = limit;
    }
    sprintf(pilotpoint_pilot_name, "\x82\xBF\x82\xE6\x82\xCC\x82\xD3\x82\xB6\x82\xBA\x82\xAB\x82\xE6");
    sprintf(pilotpoint_old_title, "\x82\xA2\x82\xEB\x82\xCD\x82\xC9\x83\x89\x83" "C\x83Z\x83\x93\x83X");
    sprintf(pilotpoint_new_title, "\x82\xD9\x82\xD6\x82\xC6\x83\x89\x83" "C\x83Z\x83\x93\x83X");
    if (total >= 0) {
        pilotpoint_rank_up_pending = 0;
        pilotpoint_rank_up_timer = 0;
    }
    pilotpoint_title_promoted_timer = 0;
    pilotpoint_title_up_timer = 0;
    pilotpoint_title_promoted = 0;
    pilotpoint_title_upgraded = 0;
    if (pilotpoint_old_rank < 20 && pilotpoint_new_rank >= 20) {
        pilotpoint_title_promoted = 1;
        pilotpoint_title_promoted_timer = 240;
        pilotpoint_rank_up_pending = 0;
        pilotpoint_rank_up_timer = 0;
    } else if (pilotpoint_old_rank != pilotpoint_new_rank && pilotpoint_new_rank >= 20) {
        pilotpoint_title_upgraded = 1;
        pilotpoint_title_up_timer = 240;
        pilotpoint_rank_up_pending = 0;
        pilotpoint_rank_up_timer = 0;
    }
    pilotpoint_result_noop();
    oldFlags = race_select.flags;
    pilotpoint_submode_timer = 0x924;
    pilotpoint_result_frame = 0;
    pilotpoint_result_skipped = 0;
    race_select.flags = oldFlags | 0x40000000;
    sels_set_time_limit(0x923);
    race_select.flags = oldFlags;
}
/* fzgx:end pilotpoint_result_point_init */

/* fzgx:begin pilotpoint_result_point_main */
/* fade-in of a rank banner from its countdown: (t - 18) / 18, clamped to [0, 1] */

#define PP_FADE(t) PP_CLAMP((f32)((t) - 18.0) / 18.0)

#define PP_CLAMP(v) ((v) < 0.0 ? 0.0 : ((v) > 1.0 ? 1.0 : (v)))

/* Pilot-point result screen, one frame: the frame grid, the pilot name and rank banners, then the
 * score rows counting up into the total (11), which then drains into the banked points (12). */

void pilotpoint_result_point_main(void) {
    FontDrawPacket pkt;
    FontDrawPacket frame;
    PPScore *scores;
    u32 i;
    u32 elapsed;
    PPScoreSprite *sprite;
    PPScore *score;
    PPScoreRow *row;
    s32 shown;
    s32 mask;  /* 1 when the game mode is 9, else 2; tested against each row's u8 mask */
    f32 alpha;
    f32 t;
    u32 oldFlags;

    SelS_DispPolygonBG(NULL);
    SelS_DispSpriteBG();
    sels_disp_ac_card_icons();
    sels_disp_ac_button_guide(0x1000000, 1);
    sels_disp_message_bar_full(pilotpoint_help_message_texts[main_language]);
    pkt = sprite_default_packet;
    pkt.image = 0x9205;
    pkt.x = 167.0f;
    pkt.y = 38.0f;
    pkt.z = 90.0f;
    pkt.flags = 10;
    SprToBuf(&pkt);
    frame = sprite_default_packet;
    frame.image = 0x9E2B;
    frame.flags = 10;
    frame.x = 320.0f;
    frame.y = 96.0f;
    sprite_draw_nine_slice(&frame, 396.0f, 38.0f, 8.0f, 8.0f);
    frame.x = 320.0f;
    frame.y = 216.0f;
    sprite_draw_nine_slice(&frame, 396.0f, 190.0f, 8.0f, 8.0f);
    frame.x = 320.0f;
    frame.y = 336.0f;
    sprite_draw_nine_slice(&frame, 396.0f, 38.0f, 8.0f, 8.0f);
    frame.x = 320.0f;
    frame.y = 380.0f;
    sprite_draw_nine_slice(&frame, 396.0f, 38.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 96.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 140.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 178.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 216.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 254.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 292.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 336.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 99.0f;
    frame.y = 380.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 541.0f;
    frame.y = 96.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 541.0f;
    frame.y = 140.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 541.0f;
    frame.y = 178.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 541.0f;
    frame.y = 216.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 541.0f;
    frame.y = 254.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 541.0f;
    frame.y = 292.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);
    frame.x = 575.0f;
    frame.y = 336.0f;
    sprite_draw_nine_slice(&frame, 98.0f, 42.0f, 8.0f, 8.0f);
    frame.x = 541.0f;
    frame.y = 380.0f;
    sprite_draw_nine_slice(&frame, 30.0f, 30.0f, 8.0f, 8.0f);

    mask = (race_select.mode == 9) ? 1 : 2;
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_style(2);
    if (pilotpoint_rank_up_pending != 0 && pilotpoint_rank_up_timer < 120) {
        alpha = PP_FADE(pilotpoint_rank_up_timer);
    } else if (pilotpoint_title_promoted != 0 && pilotpoint_title_promoted_timer < 120) {
        alpha = PP_FADE(pilotpoint_title_promoted_timer);
    } else if (pilotpoint_title_upgraded != 0 && pilotpoint_title_up_timer < 120) {
        alpha = PP_FADE(pilotpoint_title_up_timer);
    } else {
        alpha = 1.0f;
    }

    font_set_scale(0.5f, 0.5f);
    font_set_align(8);
    {
        GXColor c = {0xA0, 0xFF, 0x00, 0xFF};
        font_set_color(c);
    }
    font_set_pos(136.0f, 96.0f);
    font_printf("%s ", pilotpoint_name_texts[main_language]);
    font_set_scale(0.5f, 0.55f);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }
    font_printf_fit_width(108.0f, "%s", pilotpoint_pilot_name);
    font_set_alpha(1.0f);

    font_set_scale(0.5f, 0.5f);
    {
        GXColor c = {0xA0, 0xFF, 0x00, 0xFF};
        font_set_color(c);
    }
    font_set_pos(300.0f, 96.0f);
    font_printf_fit_width(80.0f, "%s ", pilotpoint_pilot_rank_texts[main_language]);
    font_set_scale(0.5f, 0.55f);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }
    font_set_alpha(alpha);
    font_set_pos(400.0f, 96.0f);
    font_printf_fit_width(108.0f, "%s", pilotpoint_old_title);
    pkt = sprite_default_packet;
    pkt.image = 0x9500;
    sprite_set_cell_grid(0, 0, 20, 20, 10, 4);
    sprite_set_cell(&pkt, pkt.image, pilotpoint_old_rank % 10, pilotpoint_old_rank / 10);
    pkt.x = 388.0f;
    pkt.y = 97.0f;
    pkt.z = 0.05f;
    pkt.flags = 10;
    pkt.alpha = alpha;
    SprToBuf(&pkt);
    font_set_alpha(1.0f);

    font_set_scale(0.5f, 0.5f);
    {
        GXColor c = {0xA0, 0xFF, 0x00, 0xFF};
        font_set_color(c);
    }
    font_set_pos(300.0f, 96.0f);
    font_printf_fit_width(80.0f, "%s ", pilotpoint_pilot_rank_texts[main_language]);
    font_set_scale(0.5f, 0.55f);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }
    alpha = 1.0f - alpha;
    font_set_alpha(alpha);
    font_set_pos(400.0f, 96.0f);
    font_printf_fit_width(108.0f, "%s", pilotpoint_new_title);
    pkt = sprite_default_packet;
    pkt.image = 0x9500;
    sprite_set_cell_grid(0, 0, 20, 20, 10, 4);
    sprite_set_cell(&pkt, pkt.image, pilotpoint_new_rank % 10, pilotpoint_new_rank / 10);
    pkt.x = 388.0f;
    pkt.y = 97.0f;
    pkt.z = 0.05f;
    pkt.flags = 10;
    pkt.alpha = alpha;
    SprToBuf(&pkt);
    font_set_alpha(1.0f);

    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    row = pilotpoint_score_rows;
    pilotpoint_result_row_y = 139;
    elapsed = 0;
    for (i = 0; i < 14; i++, row++) {
        score = &pilotpoint_score_counters[row->index];
        scores = pilotpoint_score_counters;  /* loop-invariant: hoisted after the mask conversion, live to the end */
        sprite = &pilotpoint_label_sprites[row->index];
        shown = 0;
        if ((score->cur + score->remaining != 0 || row->hide_if_zero == 0) && (row->mask & (u8)mask)) {
            {
                GXColor c = {0xA0, 0xFF, 0x00, 0xFF};
                font_set_color(c);
            }
            font_set_align(8);
            if (sprite->y == 0) {
                font_set_pos(sprite->x, pilotpoint_result_row_y);
            } else {
                font_set_pos(sprite->x, sprite->y);
            }
            font_set_scale(sprite->scale_x, sprite->scale_y);
            if (elapsed > pilotpoint_result_frame) {
                t = 0.0f;
            } else if (elapsed + row->sprite_frames <= pilotpoint_result_frame) {
                t = 1.0f;
            } else {
                t = (pilotpoint_result_frame - elapsed) / (f32)row->sprite_frames;
            }
            if (t > 0.0f && sprite->x != -1 && sprite->y != -1) {
                if (t < 1.0f) {
                    sound_se_play(0xA9010900);
                }
                if (row->index == 13 && scores[13].cur <= 0) {
                    {
                        GXColor c = {0xFF, 0x80, 0x80, 0xFF};
                        font_set_color(c);
                    }
                    pilotpoint_draw_points_label(&pilotpoint_parts_gained_sprite, 1.0f);
                    {
                        GXColor c = {0xA0, 0xFF, 0x00, 0xFF};
                        font_set_color(c);
                    }
                } else {
                    pilotpoint_draw_points_label(sprite, t);
                    if (row->index != 11 && (u32)(row->index - 12) > 1) {
                        shown = 1;
                    }
                }
            }
            elapsed += row->sprite_frames;
            font_set_align(10);
            {
                GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(c);
            }
            if (score->y == 0) {
                font_set_pos(score->x, pilotpoint_result_row_y);
            } else {
                font_set_pos(score->x, score->y);
            }
            font_set_scale(score->scale_x, score->scale_y);
            if (elapsed > pilotpoint_result_frame) {
                t = 0.0f;
            } else if (elapsed + row->count_frames <= pilotpoint_result_frame) {
                t = 1.0f;
            } else {
                t = (pilotpoint_result_frame - elapsed) / (f32)row->count_frames;
            }
            if (t > 0.0f) {
                if (row->index != 11 && (u32)(row->index - 12) > 1) {
                    if (score->step >= 0) {
                        if (score->remaining <= score->step) {
                            score->cur += score->remaining;
                            scores[11].cur += score->remaining;
                            if (score->step != 0 || score->remaining != 0) {
                                sound_se_play(0xA9010B00);
                            }
                            score->remaining = 0;
                            score->step = 0;
                        } else {
                            score->cur += score->step;
                            scores[11].cur += score->step;
                            score->remaining -= score->step;
                            sound_se_play(0xA9010A00);
                        }
                    } else {
                        if (score->remaining >= score->step) {
                            score->cur += score->remaining;
                            scores[11].cur += score->remaining;
                            if (score->step != 0 || score->remaining != 0) {
                                sound_se_play(0xA9010B00);
                            }
                            score->remaining = 0;
                            score->step = 0;
                        } else {
                            score->cur += score->step;
                            scores[11].cur += score->step;
                            score->remaining -= score->step;
                            sound_se_play(0xA9010A00);
                        }
                    }
                }
                if (row->index != 13 || scores[13].cur > 0) {
                    pilotpoint_draw_points_number(score, t);
                    if (row->index != 11 && (u32)(row->index - 12) > 1) {
                        shown = 1;
                    }
                }
            }
            elapsed += row->count_frames;
            elapsed += row->wait_frames;
            if (shown) {
                pilotpoint_result_row_y += 22;
            }
        }
    }

    if (pilotpoint_result_frame >= pilotpoint_count_end_frame) {
        PPScore *bank = pilotpoint_score_counters;
        if (scores[11].step > 0) {
            if (scores[11].cur <= scores[11].step) {
                bank[12].cur += scores[11].cur;
                pilotpoint_points += scores[11].cur;
                if (scores[11].step != 0 || scores[11].cur != 0) {
                    sound_se_play(0xA9010800);
                }
                scores[11].step = 0;
                scores[11].cur = 0;
            } else {
                bank[12].cur += scores[11].step;
                scores[11].cur -= scores[11].step;
                pilotpoint_points += scores[11].step;
                sound_se_play(0xA9010700);
            }
        } else {
            if (scores[11].cur >= scores[11].step) {
                bank[12].cur += scores[11].cur;
                pilotpoint_points += scores[11].cur;
                if (scores[11].step != 0 || scores[11].cur != 0) {
                    sound_se_play(0xA9010800);
                }
                scores[11].step = 0;
                scores[11].cur = 0;
            } else {
                bank[12].cur += scores[11].step;
                scores[11].cur -= scores[11].step;
                pilotpoint_points += scores[11].step;
                sound_se_play(0xA9010700);
            }
        }
    }
    scores[13].cur = pilotpoint_points_goal - pilotpoint_points;
    if (scores[13].cur < 0) {
        scores[13].cur = 0;
    }

    if (pilotpoint_result_frame >= 90.0 + pilotpoint_count_end_frame && pilotpoint_rank_up_timer > 0) {
        if (pilotpoint_rank_up_timer == 240) {
            sound_se_play(0xA9150300);
        }
        pilotpoint_rank_up_timer--;
        pilotpoint_result_frame--;
        sprite_draw_buffer();
        pilotpoint_draw_pilot_rank_up(pilotpoint_rank_up_timer);
    } else if (pilotpoint_result_frame >= 90.0 + pilotpoint_count_end_frame && pilotpoint_points_reached_timer > 0) {
        pilotpoint_points_reached_timer--;
        pilotpoint_result_frame--;
        sprite_draw_buffer();
        pilotpoint_draw_points_reached(pilotpoint_points_reached_timer);
    } else if (pilotpoint_result_frame >= 90.0 + pilotpoint_count_end_frame && pilotpoint_title_promoted_timer > 0) {
        pilotpoint_title_promoted_timer--;
        pilotpoint_result_frame--;
        sprite_draw_buffer();
        pilotpoint_draw_pilot_title_promoted(pilotpoint_title_promoted_timer);
    } else if (pilotpoint_result_frame >= 90.0 + pilotpoint_count_end_frame && pilotpoint_title_up_timer > 0) {
        pilotpoint_title_up_timer--;
        pilotpoint_result_frame--;
        sprite_draw_buffer();
        pilotpoint_draw_pilot_title_up(pilotpoint_title_up_timer);
    }

    if (pilotpoint_result_skipped == 0 && ((pad_any_buttons.pressed.buttons >> 8) & 1)) {
        if (pilotpoint_result_frame < 30.0 + pilotpoint_count_end_frame) {
            pilotpoint_result_frame = 2.0 + (30.0 + pilotpoint_count_end_frame);
            pilotpoint_submode_timer = 540 - pilotpoint_result_frame;
            for (i = 0, row = pilotpoint_score_rows; i < 14; i++, row++) {
                s32 index = row->index;
                score = &pilotpoint_score_counters[index];
                if (index != 11 && (u32)(index - 12) > 1) {
                    score->cur += score->remaining;
                    scores[11].cur += score->remaining;
                    score->remaining = 0;
                }
            }
            for (i = 0, row = pilotpoint_score_rows; i < 14; i++, row++) {
                if (row->index == 11 || row->index == 12 || row->index == 13) {
                    if (scores[11].cur > 0) {
                        pilotpoint_score_counters[12].cur += scores[11].cur;
                        pilotpoint_points += scores[11].cur;
                        scores[11].step = 0;
                        scores[11].cur = 0;
                    } else {
                        pilotpoint_score_counters[12].cur += scores[11].cur;
                        pilotpoint_points += scores[11].cur;
                        scores[11].step = 0;
                        scores[11].cur = 0;
                    }
                }
            }
            oldFlags = race_select.flags;
            race_select.flags = oldFlags | 0x40000000;
            sels_set_time_limit(pilotpoint_submode_timer);
            race_select.flags = oldFlags;
        } else {
            pilotpoint_result_skipped = 1;
            oldFlags = race_select.flags;
            race_select.flags = oldFlags | 0x40000000;
            sels_set_time_limit(0);
            race_select.flags = oldFlags;
        }
    }

    pilotpoint_result_frame++;
    if (scores[11].cur == 0 && pilotpoint_result_frame >= 30.0 + pilotpoint_count_end_frame && pilotpoint_rank_up_timer <= 0 &&
        pilotpoint_points_reached_timer <= 0 && pilotpoint_title_promoted_timer <= 0 && pilotpoint_title_up_timer <= 0 && pilotpoint_submode_timer > 120) {
        pilotpoint_submode_timer = 120;
    }
    if (pilotpoint_result_skipped != 0 || pilotpoint_submode_timer <= 0) {
        if (pilotpoint_points_reached != 0) {
            mode_next_submode = SCENE_ID(0xAE);
        } else {
            PPCardSerial result;
            result.serial_low = 0;
            result.serial_high = 0;
            if (memcard_enabled != 0 && memcard_get_game_card_serial(&result) != 0) {
                mode_next_submode = SCENE_ID(0xB0);
                sound_fade_flags |= 0x28;
            } else if (pilotpoint_has_password() == 0) {
                mode_next_submode = SCENE_ID(0xB2);
                sound_fade_flags |= 0x28;
            } else {
                mode_next_submode = SCENE_ID(0xAF);
                sound_fade_flags |= 0x20;
            }
        }
    }
}
/* fzgx:end pilotpoint_result_point_main */

/* fzgx:begin pilotpoint_result_point_exit */
s32 pilotpoint_garage_confirm_pressed = 0;

// pilotpoint_result_point_exit: empty in retail (single blr).

void pilotpoint_result_point_exit(void) {
}
/* fzgx:end pilotpoint_result_point_exit */

/* fzgx:begin pilotpoint_init_offers */
/* narrower than archive.c's definitions (s32 ax_get_default_part_or_car, u32 pilotpoint_get_player_index): retail passes and compares the
 * results without re-extending them, so they are declared as the values they hold */

/* fills pilotpoint_exchange's eight entries from .data 0x2AB4: each flag-8 entry gets a random id of its category
 * (parts_get_random_flagged) not among the three ax_get_random_parts_and_car returned for it, each flag-0x10 entry a random car_get_random_non_default id;
 * then sets a random stock colour (0-3) on the current garage record (sels_set_default_part_colors) and the record copy at
 * pilotpoint_preview_record. The declaration order gives retail's callee-saved registers. */

void pilotpoint_init_offers(void) {
    s16 m;
    u8 ids[3][3];
    s16 pilot_count;
    s16 i;
    s16 k;
    s16 j;
    u8 machine;
    u32 used[3];
    s16 part_count;
    s16 n;
    MachineRecord *rec;
    u32 mask;

    mask = pilotpoint_part_flag_mask;
    part_count = 0;
    pilot_count = 0;
    mem_util_set(used, 0, sizeof(used));
    mem_util_set(ids, 0, sizeof(ids));
    ax_get_random_parts_and_car(&ids[0][0], &ids[0][1], &ids[0][2], &ids[1][0], &ids[1][1], &ids[1][2], &ids[2][0], &ids[2][1], &ids[2][2], &machine);
    ids[0][0] = parts_get_flagged_part_of_kind(ids[0][0], 0, mask);
    ids[0][1] = parts_get_flagged_part_of_kind(ids[0][1], 0, mask);
    ids[0][2] = parts_get_flagged_part_of_kind(ids[0][2], 0, mask);
    ids[1][0] = parts_get_flagged_part_of_kind(ids[1][0], 1, mask);
    ids[1][1] = parts_get_flagged_part_of_kind(ids[1][1], 1, mask);
    ids[1][2] = parts_get_flagged_part_of_kind(ids[1][2], 1, mask);
    ids[2][0] = parts_get_flagged_part_of_kind(ids[2][0], 2, mask);
    ids[2][1] = parts_get_flagged_part_of_kind(ids[2][1], 2, mask);
    ids[2][2] = parts_get_flagged_part_of_kind(ids[2][2], 2, mask);

    mem_util_set(&pilotpoint_exchange, 0, sizeof(pilotpoint_exchange));
    mem_util_copy(pilotpoint_exchange.offers, pilotpoint_offer_templates, sizeof(pilotpoint_exchange.offers));
    for (k = 0; k < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0]); k++) {
        if (pilotpoint_exchange.offers[k].flags & 8) {
            part_count++;
        }
        if (pilotpoint_exchange.offers[k].flags & 0x10) {
            pilot_count++;
        }
    }
    pilotpoint_exchange.return_cursor = 1;
    pilotpoint_exchange.flags |= 0x80000000;
    pilotpoint_offer_part_set_count = part_count / 3;
    pilotpoint_offer_pilot_count = pilot_count;
    pilotpoint_part_model_count = pilotpoint_offer_part_set_count + 1;
    pilotpoint_pilot_model_count = pilotpoint_offer_pilot_count + 1;

    k = 0;
    for (i = 0; i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0]); i++) {
        if (pilotpoint_exchange.offers[i].flags & 8) {
            do {
                pilotpoint_exchange.offers[i].id = parts_get_random_flagged(k, mask, 0x10000000);
            } while (pilotpoint_exchange.offers[i].id == ids[k][0] ||
                     pilotpoint_exchange.offers[i].id == ids[k][1] ||
                     pilotpoint_exchange.offers[i].id == ids[k][2] ||
                     pilotpoint_exchange.offers[i].id == parts_get_flagged_part_of_kind(ax_get_default_part_or_car(k), k, mask) ||
                     (used[k] & (1 << parts_get_flagged_index_in_kind(pilotpoint_exchange.offers[i].id, k, mask))));
            used[k] |= 1 << parts_get_flagged_index_in_kind(pilotpoint_exchange.offers[i].id, k, mask);
            if (pilotpoint_exchange.offers[i].flags & 0x20) {
                k++;
            }
        }
        if (pilotpoint_exchange.offers[i].flags & 0x10) {
            do {
                pilotpoint_exchange.offers[i].id = car_get_random_non_default();
            } while (pilotpoint_exchange.offers[i].id == ax_get_default_part_or_car(3) ||
                     pilotpoint_exchange.offers[i].id == machine);
        }
    }

    ids[0][0] = pilotpoint_exchange.offers[1].id;
    ids[0][1] = pilotpoint_exchange.offers[2].id;
    ids[1][0] = pilotpoint_exchange.offers[3].id;
    ids[1][1] = pilotpoint_exchange.offers[4].id;
    ids[2][0] = pilotpoint_exchange.offers[5].id;
    ids[2][1] = pilotpoint_exchange.offers[6].id;
    game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB;
    n = (game_rand_seed >> 16) & 3;

    rec = game_get_machine_records_ptr() + pilotpoint_get_player_index();
    rec->flags |= (1U << 31) | (1U << 30);
    for (k = 0; k < 3; k++) {
        rec->parts[k].id = parts_get_flagged_part_of_kind(ax_get_default_part_or_car(k), k, mask);
    }
    sels_set_default_part_colors(pilotpoint_get_player_index(), n);

    for (k = 0; k < 3; k++) {
        for (j = 0; j < 0x19; j++) {
            if (!(parts_get_flags(parts_get_flagged_part_of_kind(j, k, mask)) & 0x80000000)) {
                continue;
            }
            if (parts_get_flags(parts_get_flagged_part_of_kind(j, k, mask)) & 0x10000000) {
                continue;
            }
            pilotpoint_preview_record.parts[k].id = parts_get_flagged_part_of_kind(j, k, mask);
            for (m = 0; m < 1; m++) {
                pilotpoint_preview_record.parts[k].colors[m] =
                    parts_get_default_color(pilotpoint_preview_record.parts[k].id, n % 4 + m);
            }
            break;
        }
    }
    pilotpoint_preview_record.flags |= (1U << 31) | (1U << 30);

    switch (n) {
    case 0:
        pilotpoint_pilot_color_mask = 0x80000000;
        break;
    case 1:
        pilotpoint_pilot_color_mask = 0x40000000;
        break;
    case 2:
        pilotpoint_pilot_color_mask = 0x20000000;
        break;
    case 3:
        pilotpoint_pilot_color_mask = 0x10000000;
        break;
    default:
        pilotpoint_pilot_color_mask = 0x80000000;
        break;
    }
    pilotpoint_set_flash_time(0xF);
}
/* fzgx:end pilotpoint_init_offers */

/* The allocated record table, typed.
 * REVIEW NOTE: inferred accessor. The pointer is void * like the two beside it; pilotpoint_collect_exchange_results and pilotpoint_draw_machine_specs read it
 * through this and pilotpoint_preview_machine_view_callback casts it in place, which is the only combination found that matches all three. */
static inline MachineParts *pilotpoint_get_preview_part_models(void) {
    return pilotpoint_preview_part_models;
}
/* fzgx:begin pilotpoint_collect_exchange_results */
void pilotpoint_collect_exchange_results(void) {
    s32 unused_int;
    s16 ids[6];
    s16 loc_C[2];
    s16 loc_A;
    s16 booster_part;
    u8 * unused_byte_ptr;
    pilotpoint_get_preview_part_slots(loc_C, &loc_A, &booster_part);
    loc_C[0] = pilotpoint_get_preview_part_models()[loc_C[0]][0].index;
    loc_A = pilotpoint_get_preview_part_models()[loc_A][1].index;
    booster_part = pilotpoint_get_preview_part_models()[booster_part][2].index;
    pilotpoint_get_preview_pilot();
    pilotpoint_get_replaced_part_slots(loc_C, &loc_A, &booster_part);
    if (loc_C[0] != 15) {
        loc_C[0] = pilotpoint_get_preview_part_models()[loc_C[0]][0].index;
    }
    if (loc_A != 15) {
        loc_A = pilotpoint_get_preview_part_models()[loc_A][1].index;
    }
    if (booster_part != 15) {
        booster_part = pilotpoint_get_preview_part_models()[booster_part][2].index;
    }
    pilotpoint_get_pilot_not_kept();
    ids[0] = 75;
    ids[1] = 75;
    ids[2] = 75;
    pilotpoint_get_bought_parts(ids);
    ids[0] = 75;
    ids[1] = 75;
    ids[2] = 75;
    ids[3] = 75;
    ids[4] = 75;
    ids[5] = 75;
    pilotpoint_get_offer_parts(ids);
    ids[0] = 41;
    pilotpoint_get_bought_pilots(ids);
    ids[0] = 41;
    pilotpoint_get_offer_pilots(ids);
    game_get_machine_records_ptr()[pilotpoint_get_player_index() & 0xFF].flags |= (1U << 31) | (1U << 30);
}
/* fzgx:end pilotpoint_collect_exchange_results */

/* fzgx:begin pilotpoint_load_offer_models */
/* narrower than archive.c's s32 definition: retail passes the result on without re-extending it */

/* sets up what pilotpoint_garage_exit tears down: five alloc_zeroed_from_heap blocks (pilotpoint.c lines 0x888-0x88D) sized by the
 * pilotpoint_offer_part_set_count counts, the slot table parts_load_cars reads, and the elements at pilotpoint_current_pilot_models and *pilotpoint_offer_pilot_models
 * for each machine id (sels_get_car_chara_id gives its pilot's picture), each with a "RobExec" task (task_add, event_set).
 * The pilotpoint_current_pilot_models loop moves elem on by j + 1 elements per pass, as retail's accumulating add does. */

void pilotpoint_load_offer_models(void) {
    s16 np;
    u32 mask;
    u32 word;
    s16 machine;
    s16 i;
    s16 j;
    s16 col;
    s16 n;
    s16 machines[2];
    PartSelection slots[3];
    Rob *elem;

    mask = pilotpoint_part_flag_mask;
    pilotpoint_preview_part_models = alloc_zeroed_from_heap(__OSCurrHeap, pilotpoint_part_model_count * sizeof(MachineParts), "pilotpoint.c", 0x888);
    pilotpoint_offer_part_models = alloc_zeroed_from_heap(__OSCurrHeap, pilotpoint_part_model_count * sizeof(MachineParts), "pilotpoint.c", 0x889);
    pilotpoint_offer_part_views = alloc_zeroed_from_heap(__OSCurrHeap, pilotpoint_offer_part_set_count * (3 * sizeof(RenderView)), "pilotpoint.c", 0x88A);
    pilotpoint_offer_pilot_views = alloc_zeroed_from_heap(__OSCurrHeap, pilotpoint_offer_pilot_count * sizeof(RenderView), "pilotpoint.c", 0x88B);
    pilotpoint_offer_pilot_models = alloc_zeroed_from_heap(__OSCurrHeap, pilotpoint_offer_pilot_count * sizeof(PPPilotModels), "pilotpoint.c", 0x88D);

    word = pilotpoint_part_lod_mask;
    for (j = 0; j < 3; j++) {
        slots[0].indices[j] = parts_get_flagged_part_of_kind(ax_get_default_part_or_car(j), j, mask);
    }
    slots[0].lod_mask = word;
    machine = ax_get_default_part_or_car(j);

    np = 0;
    j = 1;
    col = 0;
    for (i = 0; i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0]); i++) {
        if (pilotpoint_exchange.offers[i].flags & 8) {
            slots[j].indices[col] = pilotpoint_exchange.offers[i].id;
            slots[j].lod_mask = word;
            if (pilotpoint_exchange.offers[i].flags & 0x20) {
                j = 1;
                col++;
            } else {
                j++;
            }
        }
        if (pilotpoint_exchange.offers[i].flags & 0x10) {
            machines[np] = pilotpoint_exchange.offers[i].id;
            np++;
        }
    }
    parts_load_cars(slots, *(MachineParts *)pilotpoint_preview_part_models, pilotpoint_part_model_count);
    parts_load_cars(slots, *pilotpoint_offer_part_models, pilotpoint_part_model_count);

    {
        char name[8] = "CAR_SEL";

        elem = pilotpoint_current_pilot_models;
        n = 0;
        rob_load(elem, sels_get_car_chara_id(machine), pilotpoint_pilot_lod_mask, pilotpoint_pilot_color_mask);
        event_set_manager(pilotpoint_calc_event_manager);
        pilotpoint_rob_events[n++] = event_set("RobExec", (TaskCallback)RobExec, elem, 8);
        rob_set_motion(elem, &elem->slots[ROB_BODY], strtable_find(&elem->slots[ROB_BODY].skeleton->motions->names, name));
        for (j = 0; j < sels_get_partner_num(machine); j++) {
            elem = &elem[j] + 1;
            rob_load(elem, sels_get_partner_chara_id(machine, j), pilotpoint_pilot_lod_mask, pilotpoint_pilot_color_mask);
            event_set_manager(pilotpoint_calc_event_manager);
            pilotpoint_rob_events[n++] = event_set("RobExec", (TaskCallback)RobExec, elem, 8);
            rob_set_motion(elem, &elem->slots[ROB_BODY], strtable_find(&elem->slots[ROB_BODY].skeleton->motions->names, name));
        }
        for (i = 0; i < pilotpoint_offer_pilot_count; i++) {
            elem = pilotpoint_offer_pilot_models[i].robs;
            rob_load(elem, sels_get_car_chara_id(machines[i]), pilotpoint_pilot_lod_mask, pilotpoint_pilot_color_mask);
            event_set_manager(pilotpoint_calc_event_manager);
            pilotpoint_rob_events[n++] = event_set("RobExec", (TaskCallback)RobExec, elem, 8);
            rob_set_motion(elem, &elem->slots[ROB_BODY], strtable_find(&elem->slots[ROB_BODY].skeleton->motions->names, name));
            for (j = 0; j < sels_get_partner_num(machines[i]); j++) {
                elem = &pilotpoint_offer_pilot_models[i].robs[j] + 1;
                rob_load(elem, sels_get_partner_chara_id(machines[i], j), pilotpoint_pilot_lod_mask, pilotpoint_pilot_color_mask);
                event_set_manager(pilotpoint_calc_event_manager);
                pilotpoint_rob_events[n++] = event_set("RobExec", (TaskCallback)RobExec, elem, 8);
                rob_set_motion(elem, &elem->slots[ROB_BODY], strtable_find(&elem->slots[ROB_BODY].skeleton->motions->names, name));
            }
        }
    }

    sels_init_views(pilotpoint_offer_part_views, pilotpoint_offer_part_set_count * 3, (screen_get_fb_width() >> 2) & 0x3FFF, 0x78);
    sels_init_views(pilotpoint_offer_pilot_views, pilotpoint_offer_pilot_count, (screen_get_fb_width() >> 2) & 0x3FFF, 0x78);
    sels_init_views(pilotpoint_machine_view, 1, screen_get_fb_width(), 0x1E0);
    sels_init_views(pilotpoint_pilot_view, 1, (screen_get_fb_width() >> 1) & 0x7FFF, 0xF0);
}
/* fzgx:end pilotpoint_load_offer_models */

/* fzgx:begin pilotpoint_set_flash_time */
void pilotpoint_set_flash_time(u32 flash_time) {
    pilotpoint_exchange.flash_time = flash_time;
}
/* fzgx:end pilotpoint_set_flash_time */

/* fzgx:begin pilotpoint_get_preview_part_slots */
void pilotpoint_get_preview_part_slots(s16 *body_slot, s16 *cockpit_slot, s16 *booster_slot) {
    s16 kind;
    s16 part_slot;
    u32 flags;
    s16 i;
    s16 part_index;
    s16 cursor_index;

    cursor_index = pilotpoint_exchange.cursor;
    *body_slot = *cockpit_slot = *booster_slot = 0;
    part_index = 0;
    i = 0;

    while (i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0])) {
        flags = pilotpoint_exchange.offers[i].flags;
        if ((flags & 0x8) != 0) {
            if ((flags & 0x40) != 0 || i == cursor_index) {
                kind = part_index / pilotpoint_offer_part_set_count;
                part_slot = part_index % pilotpoint_offer_part_set_count + 1;
                switch (kind) {
                case 0:
                    *body_slot = part_slot;
                    break;
                case 1:
                    *cockpit_slot = part_slot;
                    break;
                case 2:
                    *booster_slot = part_slot;
                    break;
                }
            }
            part_index++;
        }
        i++;
    }
}
/* fzgx:end pilotpoint_get_preview_part_slots */

/* fzgx:begin pilotpoint_get_replaced_part_slots */
void pilotpoint_get_replaced_part_slots(s16 *body_slot, s16 *cockpit_slot, s16 *booster_slot) {
    s16 offer_index;
    s16 index;

    index = 0;
    offer_index = 0;

    *booster_slot = 15;
    *cockpit_slot = 15;
    *body_slot = 15;

    while (offer_index < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0])) {
        if ((pilotpoint_exchange.offers[offer_index].flags & 0x8) && (pilotpoint_exchange.offers[offer_index].flags & 0x40)) {
            s16 quotient = index / pilotpoint_offer_part_set_count;
            switch (quotient) {
            case 0:
                *body_slot = 0;
                break;
            case 1:
                *cockpit_slot = 0;
                break;
            case 2:
                *booster_slot = 0;
                break;
            }
        }
        index++, offer_index++;
    }
}
/* fzgx:end pilotpoint_get_replaced_part_slots */

/* fzgx:begin pilotpoint_get_bought_parts */
s16 pilotpoint_get_bought_parts(s16 *out) {
    s16 i;
    s16 count;

    count = 0;
    i = 0;
    while (i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0])) {
        if ((pilotpoint_exchange.offers[i].flags & 0x8) && (pilotpoint_exchange.offers[i].flags & 0x40)) {
            out[count++] = pilotpoint_exchange.offers[i].id;
        }
        i++;
    }
    return count;
}
/* fzgx:end pilotpoint_get_bought_parts */

/* fzgx:begin pilotpoint_get_offer_parts */
s16 pilotpoint_get_offer_parts(s16 *out) {
    s16 i;
    s16 count;

    count = 0;
    i = 0;
    while (i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0])) {
        if (pilotpoint_exchange.offers[i].flags & 0x8) {
            out[count++] = pilotpoint_exchange.offers[i].id;
        }
        i++;
    }
    return count;
}
/* fzgx:end pilotpoint_get_offer_parts */

/* fzgx:begin pilotpoint_get_bought_pilots */
s16 pilotpoint_get_bought_pilots(s16 *out) {
    s16 i;
    s16 count;
    u32 flags;

    count = 0;
    i = 0;
    while (i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0])) {
        flags = pilotpoint_exchange.offers[i].flags;
        if ((flags & 0x10) && (flags & 0x40)) {
            out[count++] = pilotpoint_exchange.offers[i].id;
        }
        i++;
    }
    return count;
}
/* fzgx:end pilotpoint_get_bought_pilots */

/* fzgx:begin pilotpoint_get_offer_pilots */
s16 pilotpoint_get_offer_pilots(s16 *out) {
    s16 i;
    s16 count;

    count = 0;
    i = 0;
    while (i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0])) {
        if (pilotpoint_exchange.offers[i].flags & 0x10) {
            out[count++] = pilotpoint_exchange.offers[i].id;
        }
        i++;
    }
    return count;
}
/* fzgx:end pilotpoint_get_offer_pilots */

/* fzgx:begin pilotpoint_get_preview_pilot */
Rob *pilotpoint_get_preview_pilot(void) {
    Rob *result;
    u32 flags;
    s16 i;
    s16 count;
    s16 target;

    target = pilotpoint_exchange.cursor;
    result = pilotpoint_current_pilot_models;
    count = 0;

    for (i = 0; i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0]); i++) {
        flags = pilotpoint_exchange.offers[i].flags;
        if (flags & 0x10) {
            if ((flags & 0x40) || i == target) {
                result = &pilotpoint_offer_pilot_models->robs[count];
                break;
            }
            count++;
        }
    }
    return result;
}
/* fzgx:end pilotpoint_get_preview_pilot */

/* fzgx:begin pilotpoint_get_pilot_not_kept */
Rob *pilotpoint_get_pilot_not_kept(void) {
    Rob *result;
    u32 flags;
    s16 i;

    result = pilotpoint_offer_pilot_models->robs;
    i = 0;
    while (i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0])) {
        flags = pilotpoint_exchange.offers[i].flags;
        if ((flags & 0x10) && (flags & 0x40)) {
            result = pilotpoint_current_pilot_models;
            break;
        }
        i++;
    }
    return result;
}
/* fzgx:end pilotpoint_get_pilot_not_kept */

/* fzgx:begin pilotpoint_garage_control */
static inline s32 pilotpoint_wrap_index(s32 i, s32 min, s32 max) {
    return i > max ? min : i < min ? max : i;
}

static inline s32 pilotpoint_can_afford_offer(u32 flags) {
    s16 cost;
    if (flags & 4) return 1;
    if (flags & 8) cost = 15000;
    else if (flags & 16) cost = 20000;
    else cost = -1;
    if (cost > 99900) return 0;
    return 1;
}

u32 pilotpoint_garage_control(void) {
    PPExchange *sel;
    f32 intro_timer;
    f32 intro_fraction;
    s16 direction;
    s16 vertical;
    s16 old;
    s16 candidate;
    s16 count;
    s16 i;
    s16 parent;
    u32 result;
    f64 intro_fraction_abs;

    sel = &pilotpoint_exchange;
    intro_timer = pilotpoint_garage_intro_timer;
    intro_fraction = (intro_timer - 10.0f) / 20.0f;
    result = 0;
    direction = 0;
    vertical = 0;
    old = sel->cursor;
    if (pilotpoint_garage_intro_shown == 1) {
        if (((pad_buttons[0].pressed.buttons >> 8) & 1) || pilotpoint_garage_intro_timer > 300) {
            sound_se_play(0xA9010100);
            pilotpoint_garage_intro_shown = 0;
            pilotpoint_garage_intro_timer = 0;
        }
        return 0;
    }
    intro_fraction_abs = PPC_FABS(intro_fraction);
    if (intro_fraction_abs <= 1.0 && intro_fraction_abs >= 0.0) return 0;
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT(pad_buttons[0].repeat.analog, 1)) direction = 1;
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT(pad_buttons[0].repeat.analog, 0)) direction--;
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3)) vertical = -1;
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2)) vertical++;
    sel->cursor = pilotpoint_wrap_index(sel->cursor + direction, 0, 7);
    while ((pilotpoint_exchange.offers[sel->cursor].flags & 1) || !pilotpoint_can_afford_offer(pilotpoint_exchange.offers[sel->cursor].flags)) {
        if (!direction) direction = 1;
        sel->cursor = pilotpoint_wrap_index(sel->cursor + direction, 0, 7);
    }
    pilotpoint_exchange.flags = (pilotpoint_exchange.offers[pilotpoint_exchange.cursor].flags & 4) ? (pilotpoint_exchange.flags | 0x80000000) : (pilotpoint_exchange.flags & 0x7FFFFFFF);
    if (pilotpoint_exchange.flags & 0x80000000) {
        if (vertical < 0) {
            candidate = pilotpoint_exchange.return_cursor;
            count = 0;
            while ((pilotpoint_exchange.offers[candidate].flags & 1) || !pilotpoint_can_afford_offer(pilotpoint_exchange.offers[candidate].flags)) {
                candidate = pilotpoint_wrap_index(candidate + 1, 1, 7);
                if (count > 10) { candidate = 0; break; }
                count++;
            }
            sel->cursor = candidate;
        }
    } else if (vertical > 0) {
        pilotpoint_exchange.return_cursor = sel->cursor;
        sel->cursor = 0;
    }
    pilotpoint_exchange.flags = (pilotpoint_exchange.offers[sel->cursor].flags & 4) ? (pilotpoint_exchange.flags | 0x80000000) : (pilotpoint_exchange.flags & 0x7FFFFFFF);
    if (sel->cursor != old) sound_se_play(0xA9010000);
    if ((pad_buttons[0].pressed.buttons >> 8) & 1) {
        parent = sel->cursor;
        if (pilotpoint_exchange.offers[parent].flags & 4) {
            result = 1;
            sound_se_play(0xA9010200);
        } else if (pilotpoint_can_afford_offer(pilotpoint_exchange.offers[parent].flags) == 1) {
            pilotpoint_exchange.offers[parent].flags |= 0x40;
            while (pilotpoint_exchange.offers[parent].flags & 2) parent--;
            pilotpoint_exchange.offers[parent].flags |= 1;
            pilotpoint_exchange.flash_start_frame = game_frame_count;
            pilotpoint_exchange.flags &= ~0x60000000;
            if (pilotpoint_exchange.offers[sel->cursor].flags & 8) {
                pilotpoint_exchange.flags |= 0x40000000;
                sound_se_play(0xA9110400);
            }
            if (pilotpoint_exchange.offers[sel->cursor].flags & 16) {
                pilotpoint_exchange.flags |= 0x20000000;
                sound_play_pilot_exchange_se(pilotpoint_exchange.offers[sel->cursor].id);
            }
        }
    }
    for (i = 0; i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0]); i++) {
        if (!(pilotpoint_exchange.offers[i].flags & 1)) {
            parent = i;
            while (pilotpoint_exchange.offers[parent].flags & 2) parent--;
            if (pilotpoint_exchange.offers[parent].flags & 1) pilotpoint_exchange.offers[i].flags |= 1;
        }
    }
    return result;
}
/* fzgx:end pilotpoint_garage_control */

/* fzgx:begin pilotpoint_offer_part_view_callback */
s32 pilotpoint_offer_part_view_callback(s16 *view_index) {
    PPVec *eye;
    s16 slot;
    s16 kind;
    PPVec *at;
    LightDef light;
    PPVec rot;
    s32 v;
    s32 q;
    f32 sc;
    f32 scaled_dir_x;
    f32 scaled_dir_y;
    u32 ang;

    v = *view_index;
    q = v / pilotpoint_offer_part_set_count;
    kind = q;
    slot = v - q * pilotpoint_offer_part_set_count + 1;

    eye = &pilotpoint_camera.eye;
    mem_util_set(eye, 0, sizeof(PPVec));
    at = &pilotpoint_camera.target;
    mem_util_set(at, 0, sizeof(PPVec));

    if (kind == 0) {
        PPVec pos = {0.0f, 5.4117646f, -3.2470589f};
        mem_util_copy(eye, &pos, sizeof(PPVec));
    } else {
        PPVec pos = {0.0f, 5.0f, -3.0f};
        mem_util_copy(eye, &pos, sizeof(PPVec));
    }
    {
        PPVec target = {0.0f, 0.0f, 0.0f};
        mem_util_copy(at, &target, sizeof(PPVec));
    }
    mathutil_mtxA_from_view_look_at_roll(eye, at, 0);
    mathutil_mtxA_to_mtxB();

    sc = 0.7f;
    light = light_menu_def;
    scaled_dir_x = light_menu_def.dir[0] * sc;
    scaled_dir_y = light_menu_def.dir[1] * sc;
    light.dir[0] = scaled_dir_x - scaled_dir_y;
    light.dir[1] = scaled_dir_x + scaled_dir_y;
    light.dir[2] = light_menu_def.dir[2];
    CalcSingleLight(&light);
    parts_set_color_record(&pilotpoint_preview_record);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_rotate_x(0x2000);
    ang = game_frame_count % 360;
    mathutil_mtxA_rotate_y(182.04445f * ang);
    {
        static const PPVec zero = {0.0f, 0.0f, 0.0f};
        void *cockpit_out = 0;
        void *booster_out = 0;

        rot = zero;

        switch (kind) {
        case 0:
            parts_draw_body(pilotpoint_offer_part_models[slot], &cockpit_out, &booster_out, pilotpoint_part_lod, 1.0f);
            break;
        case 1:
            parts_draw_cockpit(pilotpoint_offer_part_models[slot], &rot, pilotpoint_part_lod, 1.0f);
            break;
        case 2:
            parts_draw_booster(pilotpoint_offer_part_models[slot], &rot, pilotpoint_part_lod, 1.0f);
            break;
        }
    }
    return 0;
}
/* fzgx:end pilotpoint_offer_part_view_callback */

/* fzgx:begin pilotpoint_offer_pilot_view_callback */
s32 pilotpoint_offer_pilot_view_callback(s16 *pilot_index) {
    Rob *obj;
    s16 id;
    s32 off;
    s16 i;
    LightDef light;
    f32 sc;
    f32 scaled_dir_x;
    f32 scaled_dir_y;

    obj = pilotpoint_offer_pilot_models[*pilot_index].robs;
    id = sels_get_chara_car(obj->character);
    pilotpoint_camera.eye.x = 0.55 * -mathutil_sin(0xEEE);
    pilotpoint_camera.eye.y = 0.83f;
    pilotpoint_camera.eye.z = 0.55 * -mathutil_sin(0x4EEE);
    pilotpoint_camera.target.x = 0.0f;
    if (id == 10) {
        pilotpoint_camera.target.x = 0.06666667f;
    }
    pilotpoint_camera.target.y = 0.83f;
    pilotpoint_camera.target.z = 0.0f;
    mathutil_mtxA_from_view_look_at_roll(&pilotpoint_camera.eye, &pilotpoint_camera.target, 0);
    mathutil_mtxA_to_mtxB();

    sc = 0.7f;
    light = light_menu_def;
    scaled_dir_x = light_menu_def.dir[0] * sc;
    scaled_dir_y = light_menu_def.dir[1] * sc;
    light.dir[0] = scaled_dir_x - scaled_dir_y;
    light.dir[1] = scaled_dir_x + scaled_dir_y;
    light.dir[2] = light_menu_def.dir[2];
    CalcSingleLight(&light);
    mathutil_mtxA_from_mtxB();

    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 0.0f;
    rob_draw(obj);
    for (i = 0, off = 0; i < sels_get_partner_num(id); i++) {
        obj = (Rob *)((u8 *)obj + off + sizeof(*obj));
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
        rob_draw(obj);
        off += sizeof(*obj);
    }
    return 0;
}
/* fzgx:end pilotpoint_offer_pilot_view_callback */

/* fzgx:begin pilotpoint_preview_machine_view_callback */
s32 pilotpoint_preview_machine_view_callback(void) {
    LightDef *light_def;
    LightDef light;
    f32 y;
    f32 x;
    f32 scale;
    void *sel0;
    void *sel1;
    s16 a;
    s16 b;
    s16 c;

    mem_util_set(&pilotpoint_camera.eye, 0, sizeof(PPVec));
    mem_util_set(&pilotpoint_camera.target, 0, sizeof(PPVec));
    {
        PPVec eye = {0.0f, 10.0f, -5.0f};
        mem_util_copy(&pilotpoint_camera.eye, &eye, sizeof(PPVec));
    }
    {
        PPVec at = {0.0f, 0.0f, 0.0f};
        mem_util_copy(&pilotpoint_camera.target, &at, sizeof(PPVec));
    }
    mathutil_mtxA_from_view_look_at_roll(&pilotpoint_camera.eye, &pilotpoint_camera.target, 0);
    mathutil_mtxA_to_mtxB();

    light_def = &light_menu_def;
    scale = 0.7f;
    x = light_def->dir[0] * scale;
    y = light_def->dir[1] * scale;
    light = *light_def;
    light.dir[0] = x - y;
    light.dir[1] = x + y;
    light.dir[2] = light_def->dir[2];
    CalcSingleLight(&light);

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));

    sel0 = 0;
    sel1 = 0;
    pilotpoint_get_preview_part_slots(&a, &b, &c);

    if (((MachineParts *)pilotpoint_preview_part_models)[a][0].index == parts_get_flagged_part_of_kind(ax_get_default_part_or_car(0), 0, 0x80000000)) {
        parts_set_color_record(game_get_machine_records_ptr() + pilotpoint_get_player_index());
    } else {
        parts_set_color_record(&pilotpoint_preview_record);
    }
    parts_draw_body(((MachineParts *)pilotpoint_preview_part_models)[a], &sel0, &sel1, pilotpoint_part_lod, 1.0f);
    mathutil_mtxA_push();

    if (((MachineParts *)pilotpoint_preview_part_models)[b][1].index == parts_get_flagged_part_of_kind(ax_get_default_part_or_car(1), 1, 0x80000000)) {
        parts_set_color_record(game_get_machine_records_ptr() + pilotpoint_get_player_index());
    } else {
        parts_set_color_record(&pilotpoint_preview_record);
    }
    parts_draw_cockpit(((MachineParts *)pilotpoint_preview_part_models)[b], sel0, pilotpoint_part_lod, 1.0f);
    mathutil_mtxA_peek();

    if (((MachineParts *)pilotpoint_preview_part_models)[c][2].index == parts_get_flagged_part_of_kind(ax_get_default_part_or_car(2), 2, 0x80000000)) {
        parts_set_color_record(game_get_machine_records_ptr() + pilotpoint_get_player_index());
    } else {
        parts_set_color_record(&pilotpoint_preview_record);
    }
    parts_draw_booster(((MachineParts *)pilotpoint_preview_part_models)[c], sel1, pilotpoint_part_lod, 1.0f);
    mathutil_mtx_stack_drop();
    return 0;
}
/* fzgx:end pilotpoint_preview_machine_view_callback */

/* fzgx:begin pilotpoint_preview_pilot_view_callback */
/* Same search as pilotpoint_get_preview_pilot: the selected or active machine's element. */
static inline Rob *pilotpoint_find_preview_pilot(void) {
    u32 flags;
    s16 i;
    s16 count = 0;
    s16 sel = pilotpoint_exchange.cursor;
    Rob *target = pilotpoint_current_pilot_models;

    for (i = count; i < sizeof(pilotpoint_exchange.offers) / sizeof(pilotpoint_exchange.offers[0]); i++) {
        flags = pilotpoint_exchange.offers[i].flags;
        if (flags & 0x10) {
            if ((flags & 0x40) || i == sel) {
                return &pilotpoint_offer_pilot_models->robs[count];
            }
            count++;
        }
    }
    return target;
}

s32 pilotpoint_preview_pilot_view_callback(void) {
    Rob *obj;
    s16 id;
    s32 off;
    s16 i;
    LightDef light;
    f32 sc;
    f32 scaled_dir_x;
    f32 scaled_dir_y;

    obj = pilotpoint_find_preview_pilot();
    id = sels_get_chara_car(obj->character);
    pilotpoint_camera.eye.x = 0.55 * -mathutil_sin(0xEEE);
    pilotpoint_camera.eye.y = 0.83f;
    pilotpoint_camera.eye.z = 0.55 * -mathutil_sin(0x4EEE);
    pilotpoint_camera.target.x = 0.0f;
    if (id == 10) {
        pilotpoint_camera.target.x = 0.06666667f;
    }
    pilotpoint_camera.target.y = 0.83f;
    pilotpoint_camera.target.z = 0.0f;
    mathutil_mtxA_from_view_look_at_roll(&pilotpoint_camera.eye, &pilotpoint_camera.target, 0);
    mathutil_mtxA_to_mtxB();

    sc = 0.7f;
    light = light_menu_def;
    scaled_dir_x = light_menu_def.dir[0] * sc;
    scaled_dir_y = light_menu_def.dir[1] * sc;
    light.dir[0] = scaled_dir_x - scaled_dir_y;
    light.dir[1] = scaled_dir_x + scaled_dir_y;
    light.dir[2] = light_menu_def.dir[2];
    CalcSingleLight(&light);
    mathutil_mtxA_from_mtxB();

    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 0.0f;
    rob_draw(obj);
    for (i = 0, off = 0; i < sels_get_partner_num(id); i++) {
        obj = (Rob *)((u8 *)obj + off + sizeof(*obj));
        obj->pos.x = 0.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = 0.0f;
        rob_draw(obj);
        off += sizeof(*obj);
    }
    return 0;
}
/* fzgx:end pilotpoint_preview_pilot_view_callback */

/* fzgx:begin pilotpoint_draw_cursor */
void pilotpoint_draw_cursor(s16 x, s16 y, s16 z, s32 mode) {
    FontDrawPacket pkt;
    GXColor white = {255, 255, 255, 255};
    GXColor magenta = {255, 0, 255, 255};

    if (mode == 0) {
        pkt = sprite_default_packet;
        pkt.flags = 0x5;
        pkt.x = x - 52;
        pkt.y = y - 43;
        pkt.z = z;
        pkt.image = 0x8403;
        pkt.color = magenta;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.flags = 0x5;
        pkt.x = x - 52;
        pkt.y = y - 43;
        pkt.z = z - 1;
        pkt.image = 0x8402;
        pkt.color = white;
        SprToBuf(&pkt);
        pkt.flags = 0x80007;
        pkt.x = x + 52;
        pkt.y = y - 43;
        pkt.z = z;
        pkt.image = 0x8403;
        pkt.color = magenta;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.flags = 0x80007;
        pkt.x = x + 52;
        pkt.y = y - 43;
        pkt.z = z - 1;
        pkt.image = 0x8402;
        pkt.color = white;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.flags = 0x10000D;
        pkt.x = x - 52;
        pkt.y = y + 43;
        pkt.z = z;
        pkt.image = 0x8403;
        pkt.color = magenta;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.flags = 0x10000D;
        pkt.x = x - 52;
        pkt.y = y + 43;
        pkt.z = z - 1;
        pkt.image = 0x8402;
        pkt.color = white;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.flags = 0x18000F;
        pkt.x = x + 52;
        pkt.y = y + 43;
        pkt.z = z;
        pkt.image = 0x8403;
        pkt.color = magenta;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.flags = 0x18000F;
        pkt.x = x + 52;
        pkt.y = y + 43;
        pkt.z = z - 1;
        pkt.image = 0x8402;
        pkt.color = white;
        SprToBuf(&pkt);
        return;
    }
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x5;
    pkt.x = x - 111;
    pkt.y = y - 27;
    pkt.z = z;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x5;
    pkt.x = x - 87;
    pkt.y = y - 27;
    pkt.z = z;
    pkt.scale_x *= 9.625f;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x5;
    pkt.x = x - 87;
    pkt.y = y - 27;
    pkt.z = z - 1;
    pkt.scale_x *= 9.625f;
    pkt.color = white;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x5;
    pkt.x = x - 111;
    pkt.y = y - 27;
    pkt.z = z - 1;
    pkt.color = white;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x80007;
    pkt.x = x + 111;
    pkt.y = y - 27;
    pkt.z = z;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x80007;
    pkt.x = x + 87;
    pkt.y = y - 27;
    pkt.z = z;
    pkt.scale_x *= 9.625f;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x80007;
    pkt.x = x + 87;
    pkt.y = y - 27;
    pkt.z = z - 1;
    pkt.scale_x *= 9.625f;
    pkt.color = white;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x80007;
    pkt.x = x + 111;
    pkt.y = y - 27;
    pkt.z = z - 1;
    pkt.color = white;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x10000D;
    pkt.x = x - 111;
    pkt.y = y + 27;
    pkt.z = z;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x10000D;
    pkt.x = x - 87;
    pkt.y = y + 27;
    pkt.z = z;
    pkt.scale_x *= 9.625f;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x10000D;
    pkt.x = x - 87;
    pkt.y = y + 27;
    pkt.z = z - 1;
    pkt.scale_x *= 9.625f;
    pkt.color = white;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x10000D;
    pkt.x = x - 111;
    pkt.y = y + 27;
    pkt.z = z - 1;
    pkt.color = white;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x18000F;
    pkt.x = x + 111;
    pkt.y = y + 27;
    pkt.z = z;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8403;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x18000F;
    pkt.x = x + 87;
    pkt.y = y + 27;
    pkt.z = z;
    pkt.scale_x *= 9.625f;
    pkt.color = magenta;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 24, 0, 8, 20);
    pkt.flags = 0x18000F;
    pkt.x = x + 87;
    pkt.y = y + 27;
    pkt.z = z - 1;
    pkt.scale_x *= 9.625f;
    pkt.color = white;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8402;
    sprite_set_image_rect(&pkt, pkt.image, 0, 0, 24, 20);
    pkt.flags = 0x18000F;
    pkt.x = x + 111;
    pkt.y = y + 27;
    pkt.z = z - 1;
    pkt.color = white;
    SprToBuf(&pkt);
}
/* fzgx:end pilotpoint_draw_cursor */

/* fzgx:begin pilotpoint_draw_offer_text */
static inline s16 pilotpoint_get_offer_cost(u32 flags) {
    if (flags & 8) {
        return 15000;
    } else if (flags & 16) {
        return 20000;
    }
    return -1;
}

void pilotpoint_draw_offer_text(s16 x, s16 y) {
    char name[0x44];
    PPPartInfo info;
    s16 cur;
    u32 flags;

    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.458333343f, 0.458333343f);
    font_set_align(9);
    {
        GXColor c = {0, 255, 0, 0};
        font_set_color(c);
    }
    font_set_pos(x + 85, y + 10);
    font_printf(pilotpoint_get_text(3, 0));
    font_set_pos(x + 251, y + 10);
    font_printf(pilotpoint_get_text(4, 0));
    font_set_pos(x + 417, y + 10);
    font_printf(pilotpoint_get_text(5, 0));
    font_set_pos(x + 545, y + 10);
    font_printf(pilotpoint_get_text(10, 0));
    {
        GXColor c = {255, 255, 255, 0};
        font_set_color(c);
    }
    font_set_pos(x + 85, y + 91);
    font_printf("%dpts", pilotpoint_get_offer_cost(pilotpoint_exchange.offers[1].flags));
    font_set_pos(x + 251, y + 91);
    font_printf("%dpts", pilotpoint_get_offer_cost(pilotpoint_exchange.offers[3].flags));
    font_set_pos(x + 417, y + 91);
    font_printf("%dpts", pilotpoint_get_offer_cost(pilotpoint_exchange.offers[5].flags));
    font_set_pos(x + 545, y + 91);
    font_printf("%dpts", pilotpoint_get_offer_cost(pilotpoint_exchange.offers[7].flags));
    {
        GXColor c = {255, 255, 255, 0};
        font_set_color(c);
    }
    font_set_scale(0.666666687f, 0.666666687f);
    font_set_pos(x + 167, y + 121);
    font_printf(pilotpoint_get_text(12, 0));
    cur = pilotpoint_exchange.cursor;
    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    flags = pilotpoint_exchange.offers[cur].flags;
    if (flags & 8) {

        parts_get_info(pilotpoint_exchange.offers[cur].id, &info);
        font_set_scale(0.616993487f, 0.666666687f);
        font_set_align(8);
        {
            GXColor c = {0, 255, 0, 0};
            font_set_color(c);
        }
        font_set_pos(x + 8, y + 156);
        font_enable_uppercase();
        {
            s16 kinds[3] = {6, 7, 8};
            font_printf(pilotpoint_get_text(kinds[info.kind], 0));
        }
        font_enable_uppercase();
        font_set_pos(x + 87, y + 156);
        font_set_scale(0.416666657f, 0.833333313f);
        font_set_align(8);
        {
            GXColor c = {255, 255, 255, 0};
            font_set_color(c);
        }
        font_printf("%s", parts_get_name(pilotpoint_exchange.offers[cur].id, name, main_language));
        font_set_pos(x + 326, y + 156);
        font_set_scale(0.486274511f, 0.666666687f);
        font_set_align(10);
        font_printf("%dkg\n", (s16)info.weight);
    } else if (flags & 0x10) {
        font_set_scale(0.616993487f, 0.666666687f);
        font_set_align(8);
        {
            GXColor c = {0, 255, 0, 0};
            font_set_color(c);
        }
        font_set_pos(x + 8, y + 156);
        font_printf(pilotpoint_get_text(10, 0));
        font_set_pos(x + 87, y + 156);
        font_set_scale(0.416666657f, 0.833333313f);
        font_set_align(8);
        {
            GXColor c = {255, 255, 255, 0};
            font_set_color(c);
        }
        switch (main_language) {
        case 5:
            font_printf("%s", rob_chara_names_japanese[sels_get_car_chara_id(pilotpoint_exchange.offers[cur].id)]);
            break;
        case 0:
        default:
            font_printf("%s", rob_chara_names[sels_get_car_chara_id(pilotpoint_exchange.offers[cur].id)]);
            break;
        }
    }
}
/* fzgx:end pilotpoint_draw_offer_text */

/* fzgx:begin pilotpoint_set_offer_pilot_scissor */
void pilotpoint_set_offer_pilot_scissor(void) {
    gx_cache_set_scissor(pilotpoint_offer_pilot_scissor.x, pilotpoint_offer_pilot_scissor.y, pilotpoint_offer_pilot_scissor.w, pilotpoint_offer_pilot_scissor.h);
}
/* fzgx:end pilotpoint_set_offer_pilot_scissor */

/* fzgx:begin pilotpoint_draw_offers */
/* An offer can be bought if its cost is within the point limit. */

void pilotpoint_draw_offers(s16 x, s16 y) {
    s16 cnt0;
    s16 cnt1;
    f32 scale;
    FontDrawPacket spr;
    s16 i;
    f32 savedY;
    u32 flags;

    cnt0 = 0;
    cnt1 = 0;
    scale = screen_get_xfb_height() / 480.0f;
    pilotpoint_offer_pilot_scissor.x = x + 0x202;
    pilotpoint_offer_pilot_scissor.y = (y + 16) * scale;
    pilotpoint_offer_pilot_scissor.w = 62;
    pilotpoint_offer_pilot_scissor.h = 62.0f * scale;
    spr = sprite_default_packet;
    spr.flags = 10;
    spr.y = y + 0x31;
    for (i = 0; (u32)i < 8; i++) {
        spr.x = x + 0x2e + (s32)((u32)i - 1) * 0x4e + ((s32)((u32)i - 1) / 2) * 10;
        spr.z = 50.0f;
        spr.scale_y = 1.0f;
        spr.scale_x = 1.0f;
        if (i == pilotpoint_exchange.cursor) {
            spr.z -= spr.scale_y;
        }
        flags = pilotpoint_exchange.offers[i].flags;
        {
            GXColor white = {255, 255, 255, 255};
            spr.color = white;
        }
        if ((flags & 1) || !pilotpoint_can_afford_offer(flags)) {
            GXColor gray = {63, 63, 63, 63};
            spr.color = gray;
        }
        if (pilotpoint_exchange.offers[i].flags & 8) {
            savedY = spr.y;
            if (parts_get_kind(pilotpoint_exchange.offers[i].id) == 0) {
                spr.y += 5.0f;
            }
            if (parts_get_kind(pilotpoint_exchange.offers[i].id) == 1) {
                spr.y += 7.0f;
            }
            render_view_draw_as_sprite(&pilotpoint_offer_part_views[cnt0], &spr, (RenderViewCallback)pilotpoint_offer_part_view_callback, &cnt0);
            spr.y = savedY;
            cnt0++;
        }
        if (pilotpoint_exchange.offers[i].flags & 0x10) {
            spr.x = x + 0x221;
            spr.flags |= 0x4000000;
            spr.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))pilotpoint_set_offer_pilot_scissor;
            render_view_draw_as_sprite(&pilotpoint_offer_pilot_views[cnt1], &spr, (RenderViewCallback)pilotpoint_offer_pilot_view_callback, &cnt1);
            cnt1++;
        }
        if (i == pilotpoint_exchange.cursor) {
            if (pilotpoint_exchange.offers[i].flags & 4) {
                pilotpoint_draw_cursor(x + 0xa7, y + 0x79, 1.0f + spr.z, 1);
            } else {
                pilotpoint_draw_cursor(spr.x, spr.y, 1.0f + spr.z, 0);
            }
        }
    }
}
/* fzgx:end pilotpoint_draw_offers */

/* fzgx:begin pilotpoint_set_preview_pilot_scissor */
void pilotpoint_set_preview_pilot_scissor(void) {
    gx_cache_set_scissor(pilotpoint_preview_pilot_scissor.x, pilotpoint_preview_pilot_scissor.y, pilotpoint_preview_pilot_scissor.w, pilotpoint_preview_pilot_scissor.h);
}
/* fzgx:end pilotpoint_set_preview_pilot_scissor */

/* fzgx:begin pilotpoint_draw_pilot_view */
/* Draws the points total: the label in green, the value in white. MWCC inlines it into pilotpoint_garage_disp, the only
 * caller. The link strips this out-of-line copy (strip_allow.txt); its literals and strings stay here. */
static void pilotpoint_draw_points_total(f32 label_x, f32 value_x, f32 y, s32 points) {
    font_set_pos(label_x, y);
    font_set_scale(0.666666687f, 0.666666687f);
    font_set_align(8);
    {
        GXColor c = {0, 255, 0, 0};
        font_set_color(c);
    }
    font_printf(pilotpoint_get_text(2, 0));
    font_set_pos(value_x, y);
    font_set_scale(0.480392188f, 0.833333313f);
    font_set_align(10);
    {
        GXColor c = {255, 255, 255, 0};
        font_set_color(c);
    }
    if (PPC_ABS(points) > 1) {
        font_printf("%dpts\n", points);
    } else {
        font_printf("%dpt\n", points);
    }
}

/* Index of the first lit entry that is either marked 0x40 or is the current
 * one; the caller does not use the result (retail keeps the loop anyway). */

static inline s16 pilotpoint_find_preview_pilot_index(void) {
    s16 i;
    s16 cur;

    cur = pilotpoint_exchange.cursor;
    for (i = 0; i < 8U; i++) {
        if (pilotpoint_exchange.offers[i].flags & 0x10) {
            if (pilotpoint_exchange.offers[i].flags & 0x40) {
                break;
            }
            if (i == cur) {
                break;
            }
        }
    }
    return i;
}

static inline s32 pilotpoint_is_flash_over(void) {
    if (pilotpoint_exchange.flash_start_frame == 0xFFFFFFFF) {
        return 1;
    }
    if (game_frame_count - pilotpoint_exchange.flash_start_frame > pilotpoint_exchange.flash_time) {
        pilotpoint_exchange.flash_start_frame = 0xFFFFFFFF;
        return 1;
    }
    return 0;
}

void pilotpoint_draw_pilot_view(void) {
    FontDrawPacket s;
    f32 scale;

    s = sprite_default_packet;
    scale = screen_get_xfb_height() / 480.0f;
    pilotpoint_preview_pilot_scissor.x = 0x117;
    pilotpoint_preview_pilot_scissor.w = 0x54;
    pilotpoint_preview_pilot_scissor.y = 314.0f * scale;
    pilotpoint_preview_pilot_scissor.h = 84.0f * scale;
    s.x = 321.0f;
    s.y = 356.0f;
    s.z = 50.0f;

    pilotpoint_find_preview_pilot_index();

    s.flags = 0x0400000A;
    s.scale_y = 0.75f;
    s.scale_x = 0.75f;
    s.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))pilotpoint_set_preview_pilot_scissor;
    render_view_draw_as_sprite(pilotpoint_pilot_view, &s, (RenderViewCallback)pilotpoint_preview_pilot_view_callback, NULL);

    {
    GXColor magenta = {0xFF, 0x00, 0xFF, 0xFF};
    GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
    s = sprite_default_packet;
    s.image = 18;
    s.flags = 10;
    s.x = 321.0f;
    s.y = 356.0f;
    s.z = 51.0f;
    s.color = magenta;
    s.alpha = 0.3f;
    if ((pilotpoint_exchange.flags & 0x20000000) && !pilotpoint_is_flash_over()) {
        if (game_frame_count % 3 != 0) {
            s.color = c;
        }
        sprite_draw_nine_slice(&s, 88.0f, 88.0f, 2.0f, 2.0f);
    } else if (pilotpoint_exchange.offers[pilotpoint_exchange.cursor].flags & 0x10) {
        sprite_draw_nine_slice(&s, 88.0f, 88.0f, 2.0f, 2.0f);
    }
    }
}
/* fzgx:end pilotpoint_draw_pilot_view */

/* fzgx:begin pilotpoint_draw_machine_specs */
#include "rel/main_rel/selection_text.h"
static inline void pilotpoint_get_bought_part_slots(s16 *pa, s16 *pb, s16 *pc) {
    s16 quot;
    s16 slot;
    s32 div;
    u32 flags;
    s16 i;
    s16 count;

    *pa = *pb = *pc = 0;
    count = 0;
    i = 0;

    while ((u32)i < 8) {
        flags = pilotpoint_exchange.offers[i].flags;
        if ((flags & 0x8) != 0) {
            if ((flags & 0x40) != 0) {
                div = count / pilotpoint_offer_part_set_count;
                quot = div;
                slot = count % pilotpoint_offer_part_set_count + 1;
                switch (quot) {
                case 0:
                    *pa = slot;
                    break;
                case 1:
                    *pb = slot;
                    break;
                case 2:
                    *pc = slot;
                    break;
                }
            }
            count++;
        }
        i++;
    }
}

/* The chosen machine's own graph: its parts, its stats and the yellow outline (the active one follows in pilotpoint_draw_machine_specs). */
static inline void draw_selected_graph(s16 x, s16 y, MachineParameterRecord *rec) {
    static const GXColor color = {0xFF, 0xFF, 0x00, 0x00};

    s16 a, b, c;

    pilotpoint_get_preview_part_slots(&a, &b, &c);
    a = pilotpoint_get_preview_part_models()[a][0].index;
    b = pilotpoint_get_preview_part_models()[b][1].index;
    c = pilotpoint_get_preview_part_models()[c][2].index;
    sels_disp_param_graph(x + 0x4B, y + 0x4B, 10, parts_calc_car_parameters(a, b, c, rec), 0x8401, color, 0, 0.3f);
}

void pilotpoint_draw_machine_specs(s16 x, s16 y) {
    static const GXColor active_color = {0xFF, 0x00, 0x00, 0x00};
    MachineParameterRecord disp;
    FontDrawPacket pkt;
    char text[0x40];
    char name[0x40];
    PPPartInfo info0;
    PPPartInfo info1;
    s16 weight;
    s16 preview_body, preview_cockpit, preview_booster;
    s16 bought_body, bought_cockpit, bought_booster;

    pilotpoint_get_preview_part_slots(&preview_body, &preview_cockpit, &preview_booster);
    preview_body = pilotpoint_get_preview_part_models()[preview_body][0].index;
    preview_cockpit = pilotpoint_get_preview_part_models()[preview_cockpit][1].index;
    preview_booster = pilotpoint_get_preview_part_models()[preview_booster][2].index;

    pilotpoint_get_bought_part_slots(&bought_body, &bought_cockpit, &bought_booster);
    bought_body = pilotpoint_get_preview_part_models()[bought_body][0].index;
    bought_cockpit = pilotpoint_get_preview_part_models()[bought_cockpit][1].index;
    bought_booster = pilotpoint_get_preview_part_models()[bought_booster][2].index;

    font_reset();
    font_enable_shadow();
    font_set_pos(x + 0x92, y + 0xB);
    font_set_scale(0.41666666f, 0.41666666f);
    font_set_align(8);
    font_set_space_scale(0.5f);
    font_printf("%s\n", parts_get_car_name(preview_body, preview_cockpit, preview_booster, text, main_language));
    font_set_space_scale(1.0f);
    font_enable_uppercase();
    font_set_type(0x23);
    font_set_pos(x + 0x92, y + 0x15);
    font_set_align(0);
    font_set_scale(0.92156863f, 1.0f);
    font_printf("%s\n", parts_get_car_name(preview_body, preview_cockpit, preview_booster, text, 0));
    font_disable_uppercase();

    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);

    parts_get_info(preview_body, &info0);
    weight = 0;
    weight += info0.weight;
    font_set_pos(x + 0x9E, y + 0x3E);
    font_set_align(8);
    font_printf(pilotpoint_get_text(6, 0));
    font_set_pos(x + 0xF2, y + 0x3E);
    font_set_align(9);
    {
        GXColor c = {0xFF, 0xFF, 0x00, 0x00};
        font_set_color(c);
    }
    font_printf("%s", parts_get_grade_name(info0.grade, text, main_language));
    parts_get_info(bought_body, &info1);
    font_set_pos(x + 0xDC, y + 0x3E);
    font_set_align(9);
    {
        GXColor c = {0xFF, 0x00, 0x00, 0x00};
        font_set_color(c);
    }
    font_printf("%s", parts_get_grade_name(info1.grade, text, main_language));
    pkt = sprite_default_packet;
    pkt.image = 0x9A0C;
    pkt.x = x + 0xE6;
    pkt.y = y + 0x3E;
    pkt.scale_x *= 0.5f;
    pkt.scale_y *= 0.5f;
    pkt.flags = 0x8000A;
    SprToBuf(&pkt);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }

    parts_get_info(preview_booster, &info0);
    weight += info0.weight;
    font_set_pos(x + 0x9E, y + 0x4F);
    font_set_align(8);
    font_printf(pilotpoint_get_text(8, 0));
    font_set_pos(x + 0xF2, y + 0x4F);
    font_set_align(9);
    {
        GXColor c = {0xFF, 0xFF, 0x00, 0x00};
        font_set_color(c);
    }
    font_printf("%s", parts_get_grade_name(info0.grade, text, main_language));
    parts_get_info(bought_booster, &info1);
    font_set_pos(x + 0xDC, y + 0x4F);
    font_set_align(9);
    {
        GXColor c = {0xFF, 0x00, 0x00, 0x00};
        font_set_color(c);
    }
    font_printf("%s", parts_get_grade_name(info1.grade, text, main_language));
    pkt = sprite_default_packet;
    pkt.image = 0x9A0C;
    pkt.x = x + 0xE6;
    pkt.y = y + 0x4F;
    pkt.scale_x *= 0.5f;
    pkt.scale_y *= 0.5f;
    pkt.flags = 0x8000A;
    SprToBuf(&pkt);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }

    parts_get_info(preview_cockpit, &info0);
    weight += info0.weight;
    font_set_pos(x + 0x9E, y + 0x60);
    font_set_align(8);
    font_printf(pilotpoint_get_text(9, 0));
    font_set_pos(x + 0xF2, y + 0x60);
    font_set_align(9);
    {
        GXColor c = {0xFF, 0xFF, 0x00, 0x00};
        font_set_color(c);
    }
    font_printf("%s", parts_get_grade_name(info0.grade, text, main_language));
    parts_get_info(bought_cockpit, &info1);
    font_set_pos(x + 0xDC, y + 0x60);
    font_set_align(9);
    {
        GXColor c = {0xFF, 0x00, 0x00, 0x00};
        font_set_color(c);
    }
    font_printf("%s", parts_get_grade_name(info1.grade, text, main_language));
    pkt = sprite_default_packet;
    pkt.image = 0x9A0C;
    pkt.x = x + 0xE6;
    pkt.y = y + 0x60;
    pkt.scale_x *= 0.5f;
    pkt.scale_y *= 0.5f;
    pkt.flags = 0x8000A;
    SprToBuf(&pkt);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }

    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_align(1);
    font_set_space_scale(0.5f);
    font_set_pos(x + 0xBD, y + 0x82);
    if (main_language == 5) {
        font_set_align(2);
        font_set_pos(x + 0xF8, y + 0x82);
    }
    switch (main_language) {
    case 0:
        font_set_scale(0.5f, 0.5f);
        break;
    case 5:
    default:
        font_set_scale(0.5f, 0.5f);
        break;
    }
    font_printf(sels_get_weight_class_text(weight, main_language, name));

    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_align(0);
    font_set_space_scale(0.5f);
    font_set_scale(0.45882353f, 0.5f);
    font_set_pos(x + 0x92, y + 0x6E);
    font_printf(pilotpoint_get_text(0xB, 0));
    font_printf(" ");
    {
        GXColor c = {0xFF, 0xFF, 0x00, 0x00};
        font_set_color(c);
    }
    font_set_space_scale(1.0f);
    font_printf("%4d", weight);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }
    font_printf("kg");

    draw_selected_graph(x, y, &disp);
    pilotpoint_get_bought_part_slots(&bought_body, &bought_cockpit, &bought_booster);
    bought_body = pilotpoint_get_preview_part_models()[bought_body][0].index;
    bought_cockpit = pilotpoint_get_preview_part_models()[bought_cockpit][1].index;
    bought_booster = pilotpoint_get_preview_part_models()[bought_booster][2].index;
    sels_disp_param_graph(x + 0x4B, y + 0x4B, 11, parts_calc_car_parameters(bought_body, bought_cockpit, bought_booster, &disp), 0x8401, active_color, 0, 0.3f);
}
/* fzgx:end pilotpoint_draw_machine_specs */

/* fzgx:begin pilotpoint_garage_disp */
/* Draws the preview window of the offered machine (compare pilotpoint_draw_pilot_view). MWCC inlines it
 * into pilotpoint_garage_disp, the only caller. The link strips this out-of-line copy (strip_allow.txt); its literals stay
 * here. */
static void pilotpoint_draw_machine_view(void) {
    FontDrawPacket s;

    s = sprite_default_packet;
    s.x = 492.0f;
    s.y = 332.0f;
    s.z = 40.0f;
    s.flags = 10;
    render_view_draw_as_sprite(pilotpoint_machine_view, &s, (RenderViewCallback)pilotpoint_preview_machine_view_callback, NULL);

    {
    static const GXColor pink = {0xFF, 0x00, 0xFF, 0xFF};
    GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
    s = sprite_default_packet;
    s.image = 0x8404;
    s.flags = 10;
    s.x = 492.0f;
    s.y = 322.0f;
    s.z = 41.0f;
    s.color = pink;
    s.alpha = 0.3f;
    if ((pilotpoint_exchange.flags & 0x40000000) && !pilotpoint_is_flash_over()) {
        if (game_frame_count % 3 != 0) {
            s.color = c;
        }
        sprite_draw_nine_slice(&s, 238.0f, 156.0f, 8.0f, 8.0f);
    } else if (pilotpoint_exchange.offers[pilotpoint_exchange.cursor].flags & 8) {
        sprite_draw_nine_slice(&s, 238.0f, 156.0f, 8.0f, 8.0f);
    }
    }
}

#define clamp01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))

/* Per-screen-mode layout (title bar edge width, text scale) and the
 * fade-in / fade-out alphas for the title bar and the headline text. */

static inline void pilotpoint_calc_garage_intro(s16 *box_width, f32 *scale, f32 *box_scale, f32 *textAlpha) {

    *scale = 1.0f;
    *box_width = 470;
    switch (main_language) {
    case 0:
        *box_width *= 1.2901961f; *scale *= 0.83137256f;
        break;
    }
    if (pilotpoint_garage_intro_shown != 0) {
        
        *box_scale = clamp01(pilotpoint_garage_intro_timer / 10.0f);
        *textAlpha = clamp01((pilotpoint_garage_intro_timer - 10.0f) / 20.0f);
    } else {
        
        *box_scale = 1.0f - clamp01((pilotpoint_garage_intro_timer - 10.0f) / 20.0f);
        *textAlpha = 1.0f - clamp01(pilotpoint_garage_intro_timer / 10.0f);
    }
}

#define PP_MAX(a, b) ((a) > (b) ? (a) : (b))
void pilotpoint_garage_disp(void) {
    f32 text_alpha;
    f32 box_scale;
    f32 text_scale;
    FontDrawPacket packet;
    FontDrawPacket points_packet;
    s16 box_width;

    pilotpoint_calc_garage_intro(&box_width, &text_scale, &box_scale, &text_alpha);
    if (0.0f != box_scale) {
        packet = sprite_default_packet;
        packet.image = 0x8407;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z = 0.01f;
        packet.flags = 10;
        sprite_draw_nine_slice(&packet, PP_MAX(box_width * box_scale, 8.001f), PP_MAX(100.0f * box_scale, 8.001f), 8.0f, 8.0f);
        packet.z = 0.02f;
        packet.alpha = 0.5f;
        sprite_draw_nine_slice(&packet, PP_MAX(box_width * box_scale, 8.001f), PP_MAX(100.0f * box_scale, 8.001f), 8.0f, 8.0f);
    }
    if (0.0f != text_alpha) {
        font_reset();
        font_set_align(9);
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_z(0.0001f);
        font_set_alpha(text_alpha);
        font_set_scale((16.0f * text_scale) / 24.0f, 0.6666666865348816f);
        font_set_pos(320.0f, 240.0f);
        font_printf(pilotpoint_get_text(1, main_language));
    }
    pilotpoint_draw_offer_text(24,73);
    pilotpoint_draw_offers(24,73);
    packet = sprite_default_packet;
    packet.image = 0x8406;
    packet.x = 24.0f;
    packet.y = 73.0f;
    packet.z = 90.0f;
    SprToBuf(&packet);
    points_packet = sprite_default_packet;
    points_packet.image = 0x8407;
    points_packet.x = 368.0f;
    points_packet.y = 193.0f;
    points_packet.z = 90.0f;
    sprite_draw_nine_slice(&points_packet, 248.0f, 36.0f, 8.0f, 8.0f);
    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_space_scale(0.5f);
    pilotpoint_draw_points_total(376.0f, 608.0f, 211.0f, 99900);
    pilotpoint_draw_pilot_view();
    pilotpoint_draw_machine_view();
    pilotpoint_draw_machine_specs(20,257);
    packet = sprite_default_packet;
    packet.image = 0x8400;
    packet.x = 20.0f;
    packet.y = 257.0f;
    packet.z = 90.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x8405;
    packet.x = 176.0f;
    packet.y = 239.0f;
    packet.z = 90.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x9203;
    packet.x = 167.0f;
    packet.y = 38.0f;
    packet.z = 90.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    sels_disp_message_bar(pilotpoint_get_text(0, main_language));
    SelS_DispPolygonBG(0);
    SelS_DispSpriteBG();
    sels_disp_ac_button_guide(0x40800000,1);
    sels_disp_time_left();
}
/* fzgx:end pilotpoint_garage_disp */

/* fzgx:begin pilotpoint_garage_init */
void pilotpoint_garage_init(void) {
    pilotpoint_init_offers();
    pilotpoint_load_offer_models();
    sels_set_time_limit(2400);
    event_set_manager(pilotpoint_disp_event_manager);
    pilotpoint_garage_disp_event = event_set("pilotpoint_garage_disp", (TaskCallback)pilotpoint_garage_disp, 0, 8);
    pilotpoint_next_submode = -1;
    sound_bgm_play(sound_streams->bgm, 15);
    pilotpoint_garage_intro_shown = 1;
    pilotpoint_garage_intro_timer = 0;
    sound_se_play(0xA9072A00);
}
/* fzgx:end pilotpoint_garage_init */

/* fzgx:begin pilotpoint_garage_main */
void pilotpoint_garage_main(void) {
    s32 result;
    s32 t;
    s16 i;
    PPCardSerial local;

    pilotpoint_garage_intro_timer++;
    if (game_mode_frame_count < 30) {
        result = 1;
    } else if (fade_is_active() != 0) {
        if (pilotpoint_garage_confirm_pressed == 0) {
            u16 flags = pad_buttons[race_select.port].pressed.buttons;

            if ((flags >> 8) & 1) {
                pilotpoint_garage_confirm_pressed = 1;
            }
        }
        result = 1;
    } else {
        PPExchange *p = &pilotpoint_exchange;

        if (p->flash_start_frame == -1) {
            t = 1;
        } else if (game_frame_count - p->flash_start_frame > p->flash_time) {
            p->flash_start_frame = -1;
            t = 1;
        } else {
            t = 0;
        }
        if (t == 0) {
            result = 0;
        } else {
            result = 0;
        }
    }
    if (result == 0) {
        if (pilotpoint_next_submode != -1) {
            mode_next_submode = pilotpoint_next_submode;
            pilotpoint_next_submode = -1;
        } else if ((s16)pilotpoint_garage_control() != 0 || sels_is_time_over() != 0) {
            local.serial_low = 0;
            local.serial_high = 0;
            for (i = 0; i < 8u; i++) {
                if (pilotpoint_exchange.offers[i].flags & 4) {
                    pilotpoint_exchange.cursor = i;
                    break;
                }
            }
            if (memcard_enabled != 0 && memcard_get_game_card_serial(&local) != 0) {
                pilotpoint_next_submode = SCENE_ID(0xB0);
                sound_fade_flags |= 0x2C;
            } else if ((pilotpoint_has_password() & 0xFF) == 0) {
                mode_next_submode = SCENE_ID(0xB2);
            } else {
                mode_next_submode = SCENE_ID(0xAF);
            }
            sels_set_time_limit(0);
        }
    }
}
/* fzgx:end pilotpoint_garage_main */

/* fzgx:begin pilotpoint_garage_exit */
/* the three elements at pilotpoint_current_pilot_models, then each record at *pilotpoint_offer_pilot_models with its sub-elements; one helper
 * for both loops (j counts the first) gives retail's register colours */

static inline void pilotpoint_free_pilot_models(void) {
    s16 i;
    s16 j;
    Rob *elem;
    s16 h;

    for (j = 0; j < 3; j++) {
        rob_free(&pilotpoint_current_pilot_models[j]);
    }
    for (i = 0; i < pilotpoint_offer_pilot_count; i++) {
        elem = pilotpoint_offer_pilot_models[i].robs;
        h = sels_get_chara_car(elem->character);
        rob_free(elem);
        for (j = 0; j < sels_get_partner_num(h); j++) {
            rob_free(&pilotpoint_offer_pilot_models[i].robs[j] + 1);
        }
    }
}

void pilotpoint_garage_exit(void) {
    s16 i;

    if (pilotpoint_garage_disp_event != -1) {
        event_set_manager(pilotpoint_disp_event_manager);
        event_remove(pilotpoint_garage_disp_event);
        pilotpoint_garage_disp_event = -1;
    }
    for (i = 0; i < sizeof(pilotpoint_rob_events) / sizeof(pilotpoint_rob_events[0]); i++) {
        if (pilotpoint_rob_events[i] != -1) {
            event_set_manager(pilotpoint_calc_event_manager);
            event_remove(pilotpoint_rob_events[i]);
            pilotpoint_rob_events[i] = -1;
        }
    }
    parts_free_cars(*(MachineParts *)pilotpoint_preview_part_models, pilotpoint_part_model_count);
    parts_free_cars(*pilotpoint_offer_part_models, pilotpoint_part_model_count);
    pilotpoint_free_pilot_models();
    sels_free_views(pilotpoint_offer_part_views, pilotpoint_offer_part_set_count * 3);
    sels_free_views(pilotpoint_offer_pilot_views, pilotpoint_offer_pilot_count);
    sels_free_views(pilotpoint_machine_view, 1);
    sels_free_views(pilotpoint_pilot_view, 1);
    alloc_free_to_heap(__OSCurrHeap, pilotpoint_offer_pilot_models, "pilotpoint.c", 0x90C);
    alloc_free_to_heap(__OSCurrHeap, pilotpoint_offer_pilot_views, "pilotpoint.c", 0x90E);
    alloc_free_to_heap(__OSCurrHeap, pilotpoint_offer_part_views, "pilotpoint.c", 0x90F);
    alloc_free_to_heap(__OSCurrHeap, pilotpoint_preview_part_models, "pilotpoint.c", 0x910);
    alloc_free_to_heap(__OSCurrHeap, pilotpoint_offer_part_models, "pilotpoint.c", 0x911);
    pilotpoint_collect_exchange_results();
}
/* fzgx:end pilotpoint_garage_exit */

/* fzgx:begin pilotpoint_draw_countdown */
void pilotpoint_draw_countdown(s16 x_offset, s16 y_offset, s16 frames) {
    f32 x;
    s32 n;
    f32 t;
    s32 d;

    t = mathutil_sin(65536.0f * (((s32)game_frame_count % 60) % 120) / 120.0f);
    n = frames / 60;
    font_reset();
    x = 320.0f + x_offset;
    font_set_pos(x, 240.0f + y_offset);
    font_set_type(0x17);
    font_set_align(9);
    font_set_z(5.0f);
    font_set_scale(0.7f, 0.7f);
    font_printf("%d", d = n / 10);
    font_set_pos(x, 240.0f + y_offset);
    {
        GXColor c = {0x00, 0x00, 0xFA, 0x00};
        font_set_color(c);
    }
    t = 0.3f + (0.4f * t);
    font_set_alpha(t);
    font_set_type(0x18);
    font_set_align(9);
    font_set_scale(0.7f, 0.7f);
    font_set_z(9.0f);
    font_printf("%d", d);
    font_reset();
    x = 20.0f + x;
    font_set_pos(x, 240.0f + y_offset);
    {
        GXColor c = {0xFA, 0xFA, 0xFA, 0xFF};
        font_set_color(c);
    }
    font_set_type(0x17);
    font_set_align(9);
    font_set_scale(0.7f, 0.7f);
    font_set_z(5.0f);
    font_printf("%d", d = n % 10);
    font_set_pos(x, 240.0f + y_offset);
    {
        GXColor c = {0x00, 0x00, 0xFA, 0x00};
        font_set_color(c);
    }
    font_set_alpha(t);
    font_set_type(0x18);
    font_set_align(9);
    font_set_scale(0.7f, 0.7f);
    font_set_z(9.0f);
    font_printf("%d", d);
}
/* fzgx:end pilotpoint_draw_countdown */

/* fzgx:begin pilotpoint_machine_get_init */
static inline u8 pilotpoint_add_part_rewards(s16 index, u16 type, s32 kind) {
    PPReward *p;
    u8 count = 0;
    u32 mask = 1;
    u32 highBit;
    u8 i;
    u32 bit;

    highBit = 0x80000000;
    pilotpoint_rewards[index].kind = type;
    pilotpoint_rewards[index].id = 0;
    pilotpoint_rewards[index].image = pilotpoint_reward_part_images[kind];

    p = &pilotpoint_rewards[index];
    for (i = 0; mask != 0 && i < 12; i++) {
        bit = 31 - PPC_CNTLZW(mask);
        if (bit < 12) {
            p->kind = type;
            p->id = parts_get_flagged_part_of_kind(bit, kind, 0x80000000);
            p->image = pilotpoint_reward_part_images[kind];
            if (game_progress_is_part_in_shop(p->id) == 0) {
                game_progress_add_part_to_shop(p->id);
                p++;
                count++;
            }
        }
        mask &= ~(highBit >> (31 - bit));
    }
    return count;
}

void pilotpoint_machine_get_init(void) {
    s32 n;
    u8 tick;

    bitmap_load(0x8D);
    bitmap_load(0x97);
    mem_util_set(pilotpoint_rewards, 0xFF, sizeof(pilotpoint_rewards));

    n = 0;
    tick = OSGetTick() % 6;
    pilotpoint_rewards[n].kind = 0;
    pilotpoint_rewards[n].id = 0x20;
    pilotpoint_rewards[n].image = pilotpoint_reward_kind0_images[tick];
    n += pilotpoint_rewards[n].image != 0x8D00;

    pilotpoint_rewards[(s16)n].kind = 1;
    pilotpoint_rewards[(s16)n].id = OSGetTick() % 10 + 0x1F;
    pilotpoint_rewards[(s16)n].image = pilotpoint_reward_kind1_images[pilotpoint_rewards[(s16)n].id - 0x1F];
    n = n + 1;

    n += pilotpoint_add_part_rewards(n, 2, 0);
    n += pilotpoint_add_part_rewards(n, 3, 1);
    n += pilotpoint_add_part_rewards(n, 4, 2);

    pilotpoint_rewards[(s16)n].kind = 5;
    pilotpoint_rewards[(s16)n].id = 0;
    pilotpoint_rewards[(s16)n].image = 0x8D10;
    game_progress_reset_shop_music_to_mute_city();
    n = (s16)n + 1;
    pilotpoint_rewards[(s16)n].kind = 6;
    pilotpoint_rewards[(s16)n].id = 0;
    pilotpoint_rewards[(s16)n].image = 0x8D15;
    pilotpoint_rewards[(s16)n + 1].kind = 0xFFFF;
    pilotpoint_rewards[(s16)n + 1].id = 0xFF;
    pilotpoint_rewards[(s16)n + 1].image = 0xFFFF;

    sound_bgm_play(sound_streams->bgm, 29);

    if (main_language == 5) {
        scene_models_load(4);
        if (scene_models[SCENE_MODELS_OPERATION] != NULL) {
            pilotpoint_machine_get_ring_model = scene_models[SCENE_MODELS_OPERATION]->entries[10].model;
        }
    } else {
        scene_models_load(5);
        if (scene_models[SCENE_MODELS_OPERATION_US] != NULL) {
            pilotpoint_machine_get_ring_model = scene_models[SCENE_MODELS_OPERATION_US]->entries[10].model;
        }
    }
}
/* fzgx:end pilotpoint_machine_get_init */

/* fzgx:begin pilotpoint_machine_get_main */
#include "rel/main_rel/car_name.h"
#include "game/rand.h"
extern s32 memcard_is_card_inserted(s32);
extern void sprite_draw_nine_slice_tiled(FontDrawPacket *, s32, s32, s32, s32);
extern void save_perspective(void);
extern f32 get_aspect_ratio(void);
extern void set_perspective(f32, f32, f32, f32);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void restore_perspective(void);
extern s32 game_progress_get_tickets(void);
extern void game_progress_set_tickets(s32);
extern void objput_set_add_color(f32, f32, f32, f32);
extern void objput_set_alpha(f32);

static f32 pp_fade = 1.0f;
static s16 pp_timer = 3720;
static f32 pp_message_fade = 0.1f;
/* Unknown retail object: .data 0x3070, 4 bytes (0.1f). No code or data in any REL refers to it. */
f32 pilotpoint_unused_f32_tenth = 0.1f;
static s32 pp_first = 1;

/* Unknown retail object: .bss 0x9440, 4 bytes. No code or data in any REL refers to it. */
u32 pilotpoint_unused_u32 = 0;
static u8 pp_closed = 0;
static u8 pp_skip = 0;
static s16 pp_reward = 0;
/* Unknown retail object: .bss 0x9448, 8 bytes. No code or data in any REL refers to it. */
s64 pilotpoint_unused_s64 = 0;
static u8 pp_frame = 0;
s16 pilotpoint_memcard_disp_event;
s32 pilotpoint_memcard_save_requested;
#define MSG(i) pilotpoint_memcard_texts[i][main_language]
#define KIND pilotpoint_rewards[pp_reward].kind

static void pilotpoint_draw_name_frame(f32 scale) {
    FontDrawPacket pkt;

    pkt = sprite_default_packet;
    pkt.image = 0xC;
    pkt.x = 320.0f;
    pkt.y = 402.0f;
    pkt.z = 10.0f;
    pkt.flags = 0xA;
    sprite_draw_nine_slice_tiled(&pkt, 7, 7, (400.0f * scale), (36.0f * scale));
}

static void pilotpoint_draw_message_frame(f32 scale, f32 y) {
    FontDrawPacket pkt;

    pkt = sprite_default_packet;
    pkt.image = 0xC;
    pkt.x = 320.0f;
    pkt.y = y;
    pkt.z = 10.0f;
    pkt.flags = 0xA;
    if (main_language != 5) {
        sprite_draw_nine_slice_tiled(&pkt, 7, 7, (548.0f * scale), (134.0f * scale));
    } else {
        sprite_draw_nine_slice_tiled(&pkt, 7, 7, (586.0f * scale), (134.0f * scale));
    }
}

static void pilotpoint_draw_ticket_frame(s16 n) {
    FontDrawPacket pkt;

    pkt = sprite_default_packet;
    pkt.image = 0xC;
    pkt.x = 449.0f;
    pkt.y = 329.0f;
    pkt.z = 10.0f;
    pkt.flags = 0xA;
    sprite_draw_nine_slice_tiled(&pkt, 7, 7, (14.21f * n), (3.2f * n));
}

/* Unknown retail object: .rodata 0x314, 4 bytes (colour 00 80 80 FF). No code or data in any REL refers to it. */
const GXColor pilotpoint_unused_color_teal = {0x00, 0x80, 0x80, 0xFF};

#define PILOTPOINT_DRAW_RING_MODEL(v, scale) \
    save_perspective(); \
    set_perspective(45.0f, get_aspect_ratio(), 0.001f, 100.0f); \
    objput_set_z_mode(1, 7, 1); \
    mathutil_mtxA_from_identity(); \
    mathutil_mtxA_translate(v); \
    mathutil_mtxA_scale_uniform(scale); \
    gxutil_load_pos_nrm_mtxA(); \
    objput_draw_model_immediate(pilotpoint_machine_get_ring_model); \
    objput_set_z_mode(1, 3, 1); \
    restore_perspective()

void pilotpoint_machine_get_main(void) {
    FontDrawPacket pkt;

    SelS_DispPolygonBG(NULL);
    if ((pp_closed == 0 && memcard_is_card_inserted(1) == 0) || pp_timer < 120) {
        if ((pad_any_buttons.pressed.buttons >> 8 & 1) && pp_timer < 3240 && pp_timer >= 120) {
            pp_timer = 119;
            pp_message_fade = 1.0f;
        }
        if (pp_timer <= 120 && pp_timer > 0) {
            if (pp_timer < 15) {
                pp_fade -= 0.06f;
            }
            pilotpoint_draw_message_frame(pp_fade, 375.0f);
            if (1.0f == pp_message_fade) {
                if (1.0f == pp_fade) {
                    pilotpoint_draw_countdown(-20, 180, 0);
                }
                font_reset();
                font_set_space_scale(0.5f);
                font_set_align(9);
                font_set_vertex_callback(sprite_outline_callback);
                font_set_vertex_callback_param(7.0f);
                font_enable_flags(0x80000000);
                if (main_language != 5) {
                    if (pp_fade >= 0.2f) {
                        font_set_scale(0.8f * pp_fade, 0.8f * pp_fade);
                        font_set_pos(320.0f, 370.0f);
                        font_printf(MSG(9));
                    }
                } else if (pp_fade >= 0.2f) {
                    font_set_pos(320.0f, 375.0f);
                    font_set_scale(0.8f * pp_fade, 0.8f * pp_fade);
                    font_printf(MSG(9));
                }
            }
        } else if (pp_timer > 120) {
            if (pp_message_fade < 1.0f) {
                pp_message_fade += 0.06f;
            }
            pilotpoint_draw_message_frame(pp_message_fade, 375.0f);
            if (1.0f == pp_message_fade) {
                pilotpoint_draw_countdown(-20, 180, pp_timer - 120);
                font_reset();
                font_set_space_scale(0.5f);
                if (main_language == 0) {
                    font_set_scale(0.8f * pp_message_fade, 0.8f * pp_message_fade);
                    font_set_pos(320.0f, 358.0f);
                } else {
                    font_set_pos(320.0f, 360.0f);
                    font_set_scale(pp_message_fade, pp_message_fade);
                }
                font_set_space_scale(0.5f);
                font_set_vertex_callback(sprite_outline_callback);
                font_set_vertex_callback_param(7.0f);
                font_set_align(9);
                font_enable_flags(0x80000000);
                font_printf(MSG(11));
            }
        } else if (pilotpoint_has_password() == 0) {
            mode_next_submode = SCENE_ID(0xB2);
        } else {
            mode_next_submode = SCENE_ID(0xAF);
        }
        if (pp_timer > 0) {
            pp_timer--;
        }
        return;
    }

    if (pp_closed == 0) {
        pilotpoint_draw_message_frame(pp_message_fade, 375.0f);
        if (pp_message_fade <= 1.0f && pp_message_fade > 0.1f) {
            pp_message_fade -= 0.06f;
        } else if (pp_message_fade <= 0.1f) {
            pp_closed = 1;
        }
    }
    if (KIND == -1 || pp_skip != 0) {
        if (pp_fade > 0.1f) {
            PPVec eye = {0.02f, -8.8f, -60.0f};
            u8 n;

            pp_fade -= 0.06f;
            n = (pp_fade - 0.1f) / 0.06f;
            pilotpoint_draw_name_frame(pp_fade);
            pilotpoint_draw_ticket_frame(n);
            PILOTPOINT_DRAW_RING_MODEL(&eye, 0.23f * pp_fade);
        } else {
            mode_next_submode = SCENE_ID(0xB1);
        }
    }
    if (pp_closed != 0) {
        LightDef light;
        PPVec eye;

        pkt = sprite_default_packet;
        light = light_menu_def;
        eye.x = 0.02f;
        eye.y = -8.8f;
        eye.z = -60.0f;
        mathutil_mtxA_to_mtxB();
        {
            f32 k = 0.7f;
            light.dir[0] = light_menu_def.dir[0] * k - light_menu_def.dir[1] * k;
            light.dir[1] = light_menu_def.dir[0] * k + light_menu_def.dir[1] * k;
            light.dir[2] = light_menu_def.dir[2];
        }
        CalcSingleLight(&light);
        if (pp_frame < 10 && pp_first != 0) {
            PILOTPOINT_DRAW_RING_MODEL(&eye, 0.03f + 0.02f * pp_frame);
            pilotpoint_draw_ticket_frame(pp_frame);
            pilotpoint_draw_name_frame(0.1f + 0.09f * pp_frame);
            pp_frame++;
            return;
        }
        if (pp_frame >= 65 || (pp_frame < 45 && KIND != -1)) {
            PILOTPOINT_DRAW_RING_MODEL(&eye, 0.23f);
        }
        if (KIND != -1) {
            pp_first = 0;
            pilotpoint_draw_name_frame(1.0f);
            pilotpoint_draw_ticket_frame(10);
        }
        if (pp_frame == 10 && KIND != -1) {
            sound_se_play(0xA9150200);
        }
        if (KIND != -1) {
            font_set_pos(383.0f, 321.0f);
            font_set_scale(0.6f, 0.7f);
            font_enable_flags(0x80000000);
            font_set_space_scale(0.5f);
            font_printf("Tickets");
        }
        if (KIND != -1) {
            font_set_space_scale(1.0f);
            if (KIND != 6) {
                font_set_pos(381.0f, 324.0f);
                font_set_scale(0.55f, 0.55f);
                font_printf("\x81\x40%9u\n", game_progress_get_tickets());
            } else {
                font_set_pos(381.0f, 324.0f);
                font_set_scale(0.55f, 0.55f);
                if (pp_frame >= 105 && pp_frame < 125) {
                    game_progress_set_tickets(game_progress_get_tickets() + 1);
                    font_printf("\x81\x40%9u\n", game_progress_get_tickets());
                    sound_se_play(0xA9010700);
                } else if (pp_frame >= 125) {
                    font_printf("\x81\x40%9u\n", game_progress_get_tickets());
                } else {
                    font_printf("\x81\x40%9u\n", game_progress_get_tickets());
                }
            }
        }
        if (KIND != -1) {
            s16 kind = KIND;

            pkt.image = pilotpoint_rewards[pp_reward].image;
            pkt.x = 320.0f;
            pkt.y = 140.0f;
            pkt.z = 10.0f;
            pkt.flags = 0xA;
            if (kind < 2 || kind > 4) {
                if (pp_frame < 25 && pp_frame >= 10) {
                    pkt.scale_x = pkt.scale_y = 0.1f + 0.06f * (pp_frame - 10);
                } else if (pp_frame >= 10 && pp_frame < 65) {
                    pkt.scale_x = pkt.scale_y = 1.0f;
                } else if (pp_frame < 80 && pp_frame >= 65 && kind != 6) {
                    pkt.scale_x = pkt.scale_y = 1.0f - 0.06f * (pp_frame - 65);
                }
                if (kind == 6) {
                    if (pp_frame >= 150 && pp_frame < 165) {
                        pkt.scale_x = pkt.scale_y = 1.0f - 0.06f * (pp_frame - 150);
                        SprToBuf(&pkt);
                    }
                    if (pp_frame >= 65 && pp_frame < 150) {
                        pkt.scale_x = pkt.scale_y = 1.0f;
                        SprToBuf(&pkt);
                    }
                }
                if (pp_frame < 80) {
                    SprToBuf(&pkt);
                }
            } else {
                s32 prev = 0;
                s32 next = 0;

                if (pp_reward > 0) {
                    prev = pilotpoint_rewards[pp_reward - 1].kind == KIND;
                }
                if (pp_reward < 54) {
                    next = kind == pilotpoint_rewards[pp_reward + 1].kind;
                }
                if (prev == 0 && next != 0) {
                    if (pp_frame < 25 && pp_frame >= 10) {
                        pkt.scale_x = pkt.scale_y = 0.1f + 0.06f * (pp_frame - 10);
                    } else {
                        pkt.scale_x = pkt.scale_y = 1.0f;
                    }
                    SprToBuf(&pkt);
                } else if (prev != 0 && next != 0) {
                    pkt.scale_x = pkt.scale_y = 1.0f;
                    SprToBuf(&pkt);
                } else if (prev != 0 && next == 0) {
                    if (pp_frame < 80 && pp_frame >= 65) {
                        pkt.scale_x = pkt.scale_y = 1.0f - 0.06f * (pp_frame - 65);
                    } else {
                        pkt.scale_x = pkt.scale_y = 1.0f;
                    }
                    if (pp_frame < 80) {
                        SprToBuf(&pkt);
                    }
                } else {
                    if (pp_frame < 80 && pp_frame >= 65) {
                        pkt.scale_x = pkt.scale_y = 1.0f - 0.06f * (pp_frame - 65);
                    }
                    if (pp_frame < 25 && pp_frame >= 10) {
                        pkt.scale_x = pkt.scale_y = 0.1f + 0.06f * (pp_frame - 10);
                    }
                    if (pp_frame < 80) {
                        SprToBuf(&pkt);
                    }
                }
            }
        }
        if (pp_frame >= 25 && pp_frame < 45) {
            s32 dir;
            f32 t;
            f32 one = 1.0f;

            dir = pp_reward % 2 == 0 ? 100 : -100;
            t = pp_frame - 25;
            pkt.image = 0x8D14;
            pkt.x = 320.0f + dir * mathutil_sin(32768.0f * (t / 20.0f));
            pkt.y = 140.0f + 10.0f * t;
            pkt.z = 7.0f;
            pkt.rotation_z = (pp_frame - 45) << 12;
            if (pp_frame - 25 <= 10) {
                pkt.scale_x = pkt.scale_y = 0.3f + 0.07f * t * one;
                pkt.alpha = 0.3f + 0.04f * t * one;
            } else if (pp_frame - 25 <= 20 && pp_frame - 25 > 10) {
                pkt.scale_x = pkt.scale_y = one - 0.1f * (t - 10.0f) * one;
                pkt.alpha = 0.7f - 0.07f * (t - 10.0f) * one;
            }
            pkt.flags = 0xA;
            SprToBuf(&pkt);
        } else if (pp_frame < 65 && pp_frame >= 45) {
            pkt.image = 0x8D14;
            pkt.x = 320.0f;
            pkt.y = 340.0f;
            pkt.z = 7.0f;
            pkt.flags = 0xA;
            if (pp_frame < 65) {
                s32 k = pp_frame - 45;
                u8 c;

                pkt.scale_x = pkt.scale_y = 0.01f + 0.1f * k;
                pkt.alpha = 1.0f - 0.05f * k;
                c = 12.75f * k;
                pkt.color_add.a = 0;
                pkt.color_add.b = c;
                pkt.color_add.g = c;
                pkt.color_add.r = c;
            }
            if (pp_frame == 51) {
                sound_se_play(0xA9000800);
            }
            SprToBuf(&pkt);
        }
        if (pp_frame >= 45 && pp_frame < 65) {
            f32 s = mathutil_sin(32768.0f * ((s16)(pp_frame - 45) / 20.0f));

            save_perspective();
            set_perspective(45.0f, get_aspect_ratio(), 0.001f, 100.0f);
            objput_set_z_mode(1, 7, 1);
            mathutil_mtxA_from_identity();
            mathutil_mtxA_translate(&eye);
            mathutil_mtxA_scale_uniform(0.23f);
            gxutil_load_pos_nrm_mtxA();
            objput_set_add_color(0.5f * s, 0.5f * s, 0.5f * s, 0.0f);
            objput_set_alpha(1.0f - 0.2f * s);
            objput_draw_model_immediate(pilotpoint_machine_get_ring_model);
            objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
            objput_set_z_mode(1, 3, 1);
            restore_perspective();
        }
        if (pp_frame >= 25) {
            f32 sc = 0.2f * (pp_frame - 25);
            char buf[64];

            font_set_align(9);
            if (sc >= 1.0f) {
                sc = 1.0f;
            }
            font_set_scale(sc, sc);
            font_set_pos(320.0f, 402.0f);
            switch (KIND) {
            case 0:
                font_printf("%s", background_course_names_by_language[pilotpoint_rewards[pp_reward].id][main_language]);
                break;
            case 1:
                font_printf("%s", car_get_name(pilotpoint_rewards[pp_reward].id, main_language, buf));
                break;
            case 2:
            case 3:
            case 4:
                font_printf("%s", parts_get_name(pilotpoint_rewards[pp_reward].id, buf, main_language));
                break;
            case 6:
                if (main_language != 5) {
                    font_printf("%s", "F-ZERO Tickets");
                } else {
                    font_printf("%s", "\x82\x65\x81\x7C\x82\x79\x82\x64\x82\x71\x82\x6E\x83\x60\x83\x50\x83\x62\x83\x67");
                }
                break;
            case 5:
                if (main_language != 5) {
                    font_printf("%s", "Special BGM");
                } else {
                    font_printf("%s", "\x83\x7E\x83\x85\x81\x5B\x83\x67\x83\x56\x83\x65\x83\x42\x82\xCC\x82\x61\x82\x66\x82\x6C");
                }
                break;
            }
        }
        if ((pp_frame == 105 && KIND != 6) || pp_frame == 225) {
            pp_frame = 10;
            pp_reward++;
        } else if (KIND != -1) {
            pp_frame++;
        }
    }
}
/* fzgx:end pilotpoint_machine_get_main */

/* fzgx:begin pilotpoint_machine_get_exit */
extern u8 memcard_get_busy_slots(void);
extern s32 memcard_get_probe_result(u32);
extern void sync_game_progress_save(void);
extern void memcard_make_file_comment(u32, void *);
extern void memcard_start_request(u8 kind, u8 slot, MemcardRequest *param);
extern s32 memcard_has_succeeded(void);
void pilotpoint_memcard_disp(void);


void pilotpoint_machine_get_exit(void) {
    bitmap_free(151);
    bitmap_free(141);
    if (main_language == 5) {
        scene_models_free(4);
    } else {
        scene_models_free(5);
    }
}
/* fzgx:end pilotpoint_machine_get_exit */

/* fzgx:begin pilotpoint_memcard_init */
void pilotpoint_memcard_init(void) {
    bitmap_load(151);
    sels_set_time_limit(4800);
    event_set_manager(pilotpoint_disp_event_manager);
    pilotpoint_memcard_disp_event = event_set("pilotpoint_memcard_disp", (TaskCallback)pilotpoint_memcard_disp, 0, 8);
}
/* fzgx:end pilotpoint_memcard_init */

/* fzgx:begin pilotpoint_memcard_main */
void pilotpoint_memcard_main(void) {
    MemcardRequest cfg;
    u8 comment[64];

    SelS_DispPolygonBG(0);
    if (memcard_get_busy_slots()) {
        return;
    }
    if (sels_is_time_over()) {
        mode_next_submode = pilotpoint_has_password() ? SCENE_ID(0xaf) : SCENE_ID(0xb2);
        return;
    }
    if (memcard_is_card_inserted(1)) {
        if (memcard_get_probe_result(1) == 0 && pilotpoint_memcard_save_requested == 0) {
            sync_game_progress_save();
            memcard_make_file_comment(1, comment);
            cfg.file_type = 1;
            cfg.comment = (char *)comment;
            cfg.buffer = &memcard_game_data;
            cfg.flags = 0xA004;
            memcard_start_request(0, 1, &cfg);
            pilotpoint_memcard_save_requested = 1;
            return;
        }
    } else {
        pilotpoint_memcard_save_requested = 0;
    }
    memcard_has_succeeded();
}
/* fzgx:end pilotpoint_memcard_main */

/* fzgx:begin pilotpoint_memcard_exit */
void pilotpoint_memcard_exit(void) {
    bitmap_free(151);
    event_set_manager(pilotpoint_disp_event_manager);
    event_remove(pilotpoint_memcard_disp_event);
}
/* fzgx:end pilotpoint_memcard_exit */

/* fzgx:begin pilotpoint_memcard_disp */
extern s32 CARDProbeEx(s32, s32 *, s32 *);
extern s32 memcard_is_card_available(s32);
extern s32 memcard_get_result(void);

static f32 pp_card_text_fade = 1.0f;
static f32 pp_card_fade = 0.1f;
static s16 pp_card_timer = 30;
static s16 pp_card_delay = 480;
static s16 pp_card_timeout = 3600;

/* Unknown retail object: .bss 0x9458, 1 byte. No code or data in any REL refers to it. */
u8 pilotpoint_unused_u8 = 0;
static u8 pilotpoint_cleared_on_no_card = 0;
static u8 pilotpoint_cleared_on_card_busy = 0;
static u8 pilotpoint_unread_card_busy = 0;
static u8 pilotpoint_save_succeeded = 0;

/* Unknown retail object: .rodata 0x384, 4 bytes (colour FF FF FF FF). No code or data in any REL refers to it. */
const GXColor pilotpoint_unused_color_white = {0xFF, 0xFF, 0xFF, 0xFF};

#define MSG2(i) pilotpoint_memcard_texts[i][main_language]

void pilotpoint_memcard_disp(void) {
    char *msg;
    s32 result;

    if (memcard_is_card_inserted(1) == 0 && pilotpoint_save_succeeded == 0) {
        if (pp_card_fade < 1.0f) {
            pp_card_fade += 0.1f;
        }
        pilotpoint_cleared_on_no_card = 0;
        pilotpoint_unread_card_busy = 0;
        if ((pad_any_buttons.pressed.buttons >> 8 & 1) && pp_card_delay == 0 && pp_card_timeout > 0) {
            pp_card_timeout = 0;
        }
        pilotpoint_draw_message_frame(pp_card_text_fade, 240.0f);
        if (pp_card_text_fade >= 0.8f) {
            pilotpoint_draw_countdown(-20, 48, pp_card_timeout);
        }
        if (pp_card_timeout == 0) {
            if (pp_card_timer > 15) {
                pp_card_text_fade = 1.0f;
            }
            font_set_pos(320.0f, 215.0f);
            font_reset();
            font_set_space_scale(0.5f);
            font_set_scale(0.8f * pp_card_text_fade, 0.8f * pp_card_text_fade);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param(7.0f);
            font_set_align(9);
            font_enable_flags(0x80000000);
            msg = MSG2(9);
            if (pp_card_timer > 0 && pp_card_timer < 15) {
                pp_card_text_fade -= 0.06f;
            } else if (pp_card_timer == 0) {
                sels_set_time_limit(0);
            }
            font_set_pos(320.0f, 240.0f);
            font_set_scale(0.8f * pp_card_text_fade, 0.8f * pp_card_text_fade);
            font_set_align(9);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param(7.0f);
            font_printf(msg);
            pp_card_timer--;
        } else {
            font_reset();
            font_set_pos(320.0f, 226.0f);
            font_set_scale(0.8f, 0.8f);
            font_set_space_scale(0.5f);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param(7.0f);
            font_set_align(9);
            font_enable_flags(0x80000000);
            font_printf(MSG2(11));
            pp_card_timeout--;
            if (pp_card_delay > 0) {
                pp_card_delay--;
            }
        }
    } else if (pp_card_timeout == 0) {
        if (pp_card_timer > 15) {
            pp_card_text_fade = 1.0f;
        }
        pilotpoint_draw_message_frame(pp_card_text_fade, 240.0f);
        font_set_pos(320.0f, 215.0f);
        font_reset();
        font_set_scale(0.8f * pp_card_text_fade, 0.8f * pp_card_text_fade);
        font_set_space_scale(0.5f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_set_align(9);
        font_enable_flags(0x80000000);
        msg = MSG2(9);
        if (pp_card_timer > 0 && pp_card_timer < 15) {
            pp_card_text_fade -= 0.06f;
        } else if (pp_card_timer == 0) {
            sels_set_time_limit(0);
        }
        font_set_pos(320.0f, 240.0f);
        font_set_scale(0.8f * pp_card_text_fade, 0.8f * pp_card_text_fade);
        font_set_align(9);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_printf(msg);
        pp_card_timer--;
    } else if (CARDProbeEx(1, NULL, NULL) == -2) {
        if (pp_card_fade < 1.0f) {
            pp_card_fade += 0.1f;
        }
        pilotpoint_draw_message_frame(pp_card_fade, 240.0f);
        pilotpoint_draw_countdown(-20, 48, pp_card_timeout);
        font_reset();
        font_set_scale(0.8f * pp_card_fade, 0.8f * pp_card_fade);
        font_set_align(9);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
        font_set_pos(320.0f, 220.0f);
        font_set_z(1.0f);
        font_printf(MSG2(6));
        if (pp_card_timeout > 0) {
            pp_card_timeout--;
        }
    } else if (memcard_is_card_available(1) == 0 && memcard_is_card_inserted(1) != 0) {
        if (pp_card_fade < 1.0f) {
            pp_card_fade += 0.1f;
        }
        pilotpoint_draw_message_frame(pp_card_fade, 240.0f);
        font_reset();
        font_set_pos(320.0f, 240.0f);
        font_set_scale(0.8f * pp_card_fade, 0.8f * pp_card_fade);
        font_set_align(9);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
        font_printf(MSG2(12));
    } else if (memcard_get_busy_slots()) {
        if (pp_card_fade < 1.0f) {
            pp_card_fade += 0.1f;
        }
        pilotpoint_draw_message_frame(pp_card_fade, 240.0f);
        pilotpoint_cleared_on_card_busy = 0;
        pilotpoint_unread_card_busy = 1;
        font_reset();
        font_set_pos(320.0f, 240.0f);
        font_set_scale(0.8f * pp_card_fade, 0.8f * pp_card_fade);
        font_set_align(9);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
        font_printf(MSG2(12));
    } else if (memcard_has_succeeded()) {
        if (pp_card_timer > 15) {
            pp_card_text_fade = 1.0f;
        }
        pilotpoint_draw_message_frame(pp_card_text_fade, 240.0f);
        font_set_pos(320.0f, 240.0f);
        font_set_scale(0.8f * pp_card_fade, 0.8f * pp_card_fade);
        font_set_align(9);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
        msg = MSG2(13);
        if (pp_card_timer > 0 && pp_card_timer < 15) {
            pp_card_text_fade -= 0.06f;
        } else if (pp_card_timer == 0) {
            sels_set_time_limit(0);
        }
        font_set_pos(320.0f, 240.0f);
        font_set_scale(0.8f * pp_card_text_fade, 0.8f * pp_card_text_fade);
        font_set_align(9);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_printf(msg);
        pilotpoint_save_succeeded = 1;
        pp_card_timer--;
    } else {
        if (pp_card_fade < 1.0f) {
            pp_card_fade += 0.1f;
        }
        if (pp_card_delay == 0) {
            if ((pad_any_buttons.pressed.buttons >> 8 & 1) && pp_card_timeout > 0) {
                pp_card_timeout = 0;
            }
        } else {
            pp_card_delay--;
        }
        if (pp_card_timeout > 0) {
            pp_card_timeout--;
        }
        result = memcard_get_result();
        if (pp_card_fade > 0.2f) {
            pilotpoint_draw_message_frame(pp_card_fade, 240.0f);
            pilotpoint_draw_countdown(-20, 48, pp_card_timeout);
        }
        font_reset();
        font_set_scale(0.8f * pp_card_fade, 0.8f * pp_card_fade);
        font_set_align(9);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(7.0f);
        font_set_space_scale(0.5f);
        font_enable_flags(0x80000000);
        if (memcard_is_card_inserted(1) == 0 && pilotpoint_save_succeeded != 0) {
            pilotpoint_save_succeeded = 0;
        }
        switch (result) {
        case -4:
            font_set_pos(320.0f, 227.0f);
            msg = MSG2(2);
            break;
        case -5:
            if (main_language != 5) {
                font_set_pos(328.0f, 234.0f);
            } else {
                font_set_pos(320.0f, 227.0f);
            }
            msg = MSG2(5);
            break;
        case -6:
        case -124:
            if (main_language != 5) {
                font_set_pos(332.0f, 227.0f);
            } else {
                font_set_pos(320.0f, 227.0f);
            }
            msg = MSG2(3);
            break;
        case -13:
            if (main_language != 5) {
                font_set_pos(317.0f, 227.0f);
            } else {
                font_set_pos(320.0f, 227.0f);
            }
            msg = MSG2(4);
            break;
        case -119:
            if (main_language != 5) {
                font_set_pos(310.0f, 234.0f);
            } else {
                font_set_pos(315.0f, 227.0f);
            }
            msg = MSG2(8);
            break;
        default:
            font_set_pos(320.0f, 227.0f);
            msg = MSG2(14);
            break;
        }
        font_printf(msg);
    }
}
/* fzgx:end pilotpoint_memcard_disp */

/* fzgx:begin pilotpoint_password_init */
typedef struct PPRecord {
    u8 minutes;
    u8 seconds;
    u16 milliseconds;
    u8 car;
    u8 pad_5[0x3];
    u8 balance;
    u8 pad_9[0x15];
} PPRecord;

extern u8 ax_get_course_index(u8);
extern void ax_get_dummy_course_record(u8, PPRecord *);
extern void password_encode(void);
void pilotpoint_draw_card_messages(f32);
extern void sprite_draw_frame(u8 *, f32, f32, f32, f32, f32);
extern u8 *password_get_string(void);
/* font.c defines it as void (s32); retail compares its f1 result with 500.0f */
extern u8 password_get_body(void);
extern u8 password_get_cockpit(void);
extern u8 password_get_booster(void);
extern s16 parts_get_part_of_kind(s16, s16);
/* sel_static_disp.c defines the 5th to 8th parameters as int and void *; retail passes them sign-extended */

s32 pilotpoint_card_expired;
PPRecord pilotpoint_password_record;

void pilotpoint_draw_password(void);

void pilotpoint_password_init(void) {
    pilotpoint_card_expired = 0;
    pilotpoint_submode_timer = 480;
    ax_get_dummy_course_record(ax_get_course_index(race_select.course), &pilotpoint_password_record);
    password_encode();
    sound_se_play(0xA9122800);
}
/* fzgx:end pilotpoint_password_init */

/* fzgx:begin pilotpoint_password_main */
void pilotpoint_password_main(void) {
    SelS_DispPolygonBG(NULL);
    sels_disp_ac_card_icons();
    pilotpoint_draw_password();
    pilotpoint_draw_card_messages(1.0f);
    if (pilotpoint_submode_timer < 420 && ((pad_any_buttons.pressed.buttons >> 8 & 1) != 0 || pilotpoint_submode_timer < 0)) {
        mode_next_submode = SCENE_ID(178);
        sound_fade_flags |= 44;
    }
}
/* fzgx:end pilotpoint_password_main */

/* fzgx:begin pilotpoint_password_exit */
// pilotpoint_password_exit: empty in retail (single blr).

void pilotpoint_password_exit(void) {
}
/* fzgx:end pilotpoint_password_exit */

/* fzgx:begin pilotpoint_draw_password */
/* draws the record password screen: eight images (0x9100-0x9106) offset by dx while pilotpoint_submode_timer (480 from
 * pilotpoint_password_init) is above 450, the "Your Record PASSWORD" / "MACHINE DATA" / "BEST TOTAL TIME" captions, the website
 * notice in Japanese when main_language is 5 and in English otherwise, the string from password_get_string (scaled down past
 * 500.0f wide), the time in pilotpoint_password_record as minutes'seconds"milliseconds, and sels_disp_car_name_by_parts with the part ids
 * parts_get_part_of_kind gives */
void pilotpoint_draw_password(void) {
    f32 dx;
    f32 wave;
    f32 w;
    f32 y;
    u32 course;
    s32 car;
    s32 v;
    u32 ms;
    s32 i;
    FontDrawPacket pkt;

    if (pilotpoint_submode_timer > 450) {
        dx = 0.03333333507180214f * (640.0f * (30 - (480 - pilotpoint_submode_timer)));
    } else {
        dx = 0.0f;
    }
    course = ax_get_course_index(race_select.course);
    ms = pilotpoint_password_record.seconds * 1000 + pilotpoint_password_record.minutes * 60000 + pilotpoint_password_record.milliseconds;
    car = pilotpoint_password_record.car;
    v = pilotpoint_password_record.balance;
    wave = 0.15f * mathutil_sin(game_frame_count * 0x444);

    pkt = sprite_default_packet;
    pkt.image = 0x9105;
    pkt.x = 48.0f - dx;
    pkt.y = 87.0f;
    pkt.z = 0.101f;
    pkt.flags = 5;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9104;
    pkt.x = 320.0f - dx;
    pkt.y = 153.0f;
    pkt.z = 0.099f;
    pkt.flags = 11;
    pkt.color.r = 0;
    pkt.color.g = 0xFF;
    pkt.color.b = 0xFF;
    pkt.alpha = 0.3f + wave;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9104;
    pkt.x = 320.0f - dx;
    pkt.y = 153.0f;
    pkt.z = 0.099f;
    pkt.flags = 0x80009;
    pkt.color.r = 0;
    pkt.color.g = 0xFF;
    pkt.color.b = 0xFF;
    pkt.alpha = 0.3f + wave;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9102;
    pkt.x = 346.0f - dx;
    pkt.y = 217.0f;
    pkt.flags = 10;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9103;
    pkt.x = (346.0f + ((v - 50) * 15 / 50)) - dx;
    pkt.y = 217.0f;
    pkt.flags = 10;
    pkt.z -= 0.001f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9100;
    sprite_set_image_rect(&pkt, pkt.image, 0, course * 36, bitmap_get_image_width(pkt.image), 36);
    pkt.x = 228.0f - dx;
    pkt.y = 105.0f;
    pkt.scale_x *= 0.8f;
    pkt.scale_y *= 0.8f;
    pkt.flags = 10;
    pkt.z = 0.099f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9101;
    sprite_set_image_rect(&pkt, pkt.image, 0, course * 28, bitmap_get_image_width(pkt.image), 28);
    pkt.x = 466.0f - dx;
    pkt.y = 105.0f;
    pkt.flags = 10;
    pkt.z = 0.099f;
    pkt.scale_x *= 0.8f;
    pkt.scale_y *= 0.8f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x9106;
    sprite_set_cell_grid(0, 0, 64, 64, 6, 7);
    i = car < 0 ? 0 : (car > 41 ? 41 : car);
    sprite_set_cell(&pkt, pkt.image, i % 6, i / 6);
    pkt.x = 286.0f - dx;
    pkt.y = 217.0f;
    pkt.flags = 10;
    pkt.z = 0.099f;
    SprToBuf(&pkt);

    font_reset();
    {
        GXColor c = {0x00, 0xFF, 0x00, 0x00};
        font_set_color(c);
    }
    font_set_align(9);
    font_set_pos(320.0f + dx, 52.0f);
    font_set_scale(0.6666666865348816f, 0.5833333134651184f);
    font_enable_flags(0x80000000);
    font_printf("Your Record PASSWORD");
    sprite_draw_frame(NULL, 320.0f + dx, 52.0f, 488.0f, 28.0f, 0.101f);
    font_set_pos(226.0f - dx, 189.0f);
    font_set_scale(0.5f, 0.4166666567325592f);
    font_printf("MACHINE DATA");
    font_set_pos(470.0f - dx, 189.0f);
    font_printf("BEST TOTAL TIME");

    font_reset();
    {
        GXColor c = {0xFF, 0x80, 0x00, 0x00};
        font_set_color(c);
    }
    font_set_align(9);
    font_set_pos(320.0f + dx, 280.0f);
    font_enable_flags(0x80000000);
    font_set_scale(0.5f, 0.5f);
    if (main_language == 5) {
        /* the same notice in Japanese, as Shift-JIS bytes */
        font_printf("\202e\201|\202y\202d\202q\202n\214\366\216\256\203y\201[\203W\201w"
                   "/bcffff00/http://f-zero.jp//bcff8000/"
                   "\201x\202\305\203p\203X\203\217\201[\203h\202\360\n"
                   "\223\374\227\315\202\267\202\352\202\316\201A\203C\203\223\203^\201[\203l\203b\203g"
                   "\203\211\203\223\203L\203\223\203O\202\311\216Q\211\301\202\305\202\253\202\334\202\267\201B");
    } else {
        font_printf("Enter your password at the F-ZERO official website\n"
                   "(/bcffff00/http://f-zero.jp/bcff8000/) to join the Internet Ranking! ");
    }
    sprite_draw_frame(NULL, 320.0f + dx, 280.0f, 488.0f, 44.0f, 0.101f);

    font_reset();
    font_enable_shadow();
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(c);
    }
    font_set_align(9);
    font_enable_flags(0x80000000);
    font_set_z(0.09f);
    font_set_pos(272.0f + (48.0f - dx), 151.0f);
    font_set_scale(1.25f, 1.0833333730697632f);
    w = font_get_width((const char *)password_get_string());
    if (w > 500.0f) {
        font_set_scale(30.0f * (500.0f / w) / 24.0f, 1.0833333730697632f);
    }
    font_printf("%s", password_get_string());
    font_set_pos(422.0f + (48.0f - dx), 217.0f);
    font_set_scale(1.0f, 1.0833333730697632f);
    font_printf("%01d'%02d\"%03d", ms / 1000 / 60, ms / 1000 % 60, ms % 1000);
    /* through a local: retail converts 217.0f at run time (fctiwz), where a literal argument is folded */
    y = 217.0f;
    sels_disp_car_name_by_parts(166.0f - dx, y, 10, car, 0.9f, 0.9f, main_language, parts_get_part_of_kind(0, password_get_body()),
                parts_get_part_of_kind(1, password_get_cockpit()), parts_get_part_of_kind(2, password_get_booster()), 0.1f);
}
/* fzgx:end pilotpoint_draw_password */

/* fzgx:begin pilotpoint_gameover_init */
void pilotpoint_gameover_init(void) {
    pilotpoint_card_expired = 0;
    pilotpoint_submode_timer = 366;
}
/* fzgx:end pilotpoint_gameover_init */

/* fzgx:begin pilotpoint_gameover_main */
void pilotpoint_gameover_main(void) {
    s32 dx;
    s32 dy;
    f32 t;
    f32 y_or_alpha;
    FontDrawPacket pkt;

    dx = -5.0f + 10.0f * (rand15() / 32767.0f);
    dy = -5.0f + 10.0f * (rand15() / 32767.0f);
    SelS_DispPolygonBG(NULL);
    sels_disp_ac_card_icons();
    sels_disp_ac_button_guide(0, 1);
    if (pilotpoint_submode_timer == 336.0) {
        sound_se_play(0xA9150100);
    } else if (pilotpoint_submode_timer == 318.0) {
        sound_se_play(0xA9150100);
    } else if (pilotpoint_submode_timer == 306.0) {
        sound_se_play(0xA9150000);
        sound_se_play(0xA9110600);
    }
    if (pilotpoint_submode_timer > 336.0) {
        t = (f32)(366.0 - pilotpoint_submode_timer) / 29.0;
        pkt = sprite_default_packet;
        pkt.image = 0x9208;
        pkt.x = 320.0f;
        pkt.flags = 14;
        y_or_alpha = t * (224.0f * t * t);
        pkt.y = y_or_alpha;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.image = 0x9207;
        pkt.x = 320.0f;
        pkt.y = 448.0f - y_or_alpha;
        pkt.flags = 6;
        SprToBuf(&pkt);
    } else if (pilotpoint_submode_timer > 318.0) {
        t = mathutil_sqrt((f32)(336.0 - pilotpoint_submode_timer) / 17.0);
        t = mathutil_sin(16384.0f + 32768.0f * t);
        t = PPC_FABS(t);
        pkt = sprite_default_packet;
        pkt.image = 0x9208;
        pkt.x = 320.0f;
        y_or_alpha = 204.0f + 20.0f * t;
        pkt.y = y_or_alpha;
        pkt.flags = 14;
        SprToBuf(&pkt);
        pkt = sprite_default_packet;
        pkt.image = 0x9207;
        pkt.x = 320.0f;
        pkt.y = 448.0f - y_or_alpha;
        pkt.flags = 6;
        SprToBuf(&pkt);
    } else if (pilotpoint_submode_timer > 306.0) {
        pkt = sprite_default_packet;
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.flags = 14;
        pkt.image = 0x9208;
        SprToBuf(&pkt);
        pkt.flags = 6;
        pkt.image = 0x9207;
        SprToBuf(&pkt);
    } else if (pilotpoint_submode_timer > 300) {
        pkt = sprite_default_packet;
        pkt.x = dx + 320;
        pkt.y = dy + 224;
        pkt.flags = 14;
        pkt.image = 0x9208;
        SprToBuf(&pkt);
        pkt.flags = 6;
        pkt.image = 0x9207;
        SprToBuf(&pkt);
    } else {
        pkt = sprite_default_packet;
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.flags = 14;
        pkt.image = 0x9208;
        SprToBuf(&pkt);
        pkt.flags = 6;
        pkt.image = 0x9207;
        SprToBuf(&pkt);
    }
    if (game_mode_frame_count == 66.0) {
        sound_bgm_play(sound_streams->bgm, 39);
    }
    font_reset();
    font_enable_shadow();
    font_set_align(9);
    font_enable_flags(0x80000000);
    y_or_alpha = 1.0f;
    if (pilotpoint_submode_timer > 300) {
        y_or_alpha = 0.0f;
    } else if (pilotpoint_submode_timer > 270.0) {
        y_or_alpha -= (f32)((f32)(pilotpoint_submode_timer - 270.0) / 30.0);
    }
    font_set_alpha(y_or_alpha);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
        font_set_color(c);
    }
    pilotpoint_draw_card_messages(y_or_alpha);
    pkt = sprite_default_packet;
    pkt.image = 0x9201;
    pkt.x = 320.0f;
    pkt.y = 224.0f;
    pkt.flags = 10;
    pkt.z = 0.09f;
    if (pilotpoint_submode_timer > 318.0) {
        pkt.scale_x = 0.0f;
        pkt.scale_y = 0.0f;
        pkt.alpha = 0.0f;
    } else if (pilotpoint_submode_timer > 306.0) {
        t = mathutil_sqrt((f32)(pilotpoint_submode_timer - 300 - 6.0) / 12.0);
        pkt.scale_x = 1.0f + t;
        pkt.scale_y = 1.0f + t;
        pkt.alpha = 1.0f - t;
    } else if (pilotpoint_submode_timer > 300) {
        pkt.x = 320.0f + dx;
        pkt.y = 224.0f + dy;
    }
    SprToBuf(&pkt);
    if (pilotpoint_submode_timer < 0) {
        mode_next_submode = SCENE_ID(179);
    }
}
/* fzgx:end pilotpoint_gameover_main */

/* fzgx:begin pilotpoint_gameover_exit */


// pilotpoint_gameover_exit: empty in retail (single blr).
void pilotpoint_gameover_exit(void) {
}
/* fzgx:end pilotpoint_gameover_exit */

/* fzgx:begin pilotpoint_dest_init */
void pilotpoint_dest_init(void) {
    pilotpoint_submode_timer = 60;
    sound_fade_flags |= 44;
}
/* fzgx:end pilotpoint_dest_init */

/* fzgx:begin pilotpoint_dest_main */
void pilotpoint_dest_main(void) {
    FontDrawPacket pkt;

    pkt = sprite_default_packet;
    pkt.x = 320.0f;
    pkt.y = 224.0f;
    pkt.flags = 14;
    pkt.image = 0x9208;
    SprToBuf(&pkt);
    pkt.flags = 6;
    pkt.image = 0x9207;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x9201;
    pkt.x = 320.0f;
    pkt.y = 224.0f;
    pkt.flags = 10;
    pkt.z = 0.09f;
    SprToBuf(&pkt);
    font_reset();
    font_enable_shadow();
    font_set_align(9);
    font_enable_flags(0x80000000);
    {
        GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
        font_set_color(c);
    }
    pilotpoint_draw_card_messages(1.0f);
    if (pilotpoint_submode_timer > 0) {
        screen_fade_set_alpha(1.0f - pilotpoint_submode_timer / 60.0f);
    } else {
        mode_next = 10;
    }
}
/* fzgx:end pilotpoint_dest_main */

/* fzgx:begin pilotpoint_dest_exit */
// pilotpoint_dest_exit: empty in retail (single blr).

void pilotpoint_dest_exit(void) {
}
/* fzgx:end pilotpoint_dest_exit */

/* fzgx:begin pilotpoint_draw_points_label */
void pilotpoint_draw_points_label(PPScoreSprite *sprite, f32 t) {
    char buf[256];

    if (sprite->y != 0 || 1.0f == t) {
        sprintf(buf, "%s", sprite->names[main_language]);
        font_printf(buf);
        return;
    }
    if (t < 0.6f) {
        f32 len = strlen(sprite->names[main_language]);
        u32 n = len * t;
        strncpy(buf, sprite->names[main_language], n);
        if ((game_frame_count & 3) < 2) {
            buf[n] = '_';
            buf[n + 1] = 0;
        } else {
            buf[n] = 0;
        }
    } else if ((game_frame_count & 3) < 2) {
        sprintf(buf, "%s_", sprite->names[main_language]);
    } else {
        sprintf(buf, "%s", sprite->names[main_language]);
    }
    font_printf(buf);
}
/* fzgx:end pilotpoint_draw_points_label */

/* fzgx:begin pilotpoint_draw_points_number */
void pilotpoint_draw_points_number(PPScore *score, f32 t) {
    char buf[2];
    u32 total;
    f32 t_squared;
    u32 i;
    u32 len;
    u8 c;
    s32 value;
    s32 offset;
    s32 y;
    s32 k;

    if (score != NULL && 0.0f != t) {
        if (1.0f == t || score->cur == 0) {
            font_set_scale(score->scale_x, score->scale_y);
            font_printf("%d", score->cur);
            return;
        }
        if (score->y == 0) {
            y = pilotpoint_result_row_y;
        } else {
            y = score->y;
        }
        t_squared = t * t;
        for (k = 0, len = 10; k < 10; k++) {
            if (PPC_FABS((f32)score->cur) < len) {
                len = k + 1;
                break;
            }
            len *= 10;
        }
        if (score->cur < 0) {
            len++;
        }
        total = len;
        total += 1;
        offset = 0;
        i = 0;
        value = PPC_FABS((f32)score->cur);
        while (i < len) {
            if (score->cur < 0 && i == len - 1) {
                c = '-';
            } else {
                c = '0' + value % 10;
                value = value / 10;
            }
            if ((i + 2) / (f32)total < t_squared) {
                font_set_pos(score->x - offset, y);
                font_set_scale(score->scale_x, score->scale_y);
                font_printf("%c", c);
                buf[0] = c;
                buf[1] = 0;
                offset = offset + font_get_max_width(buf);
            } else if ((f32)i / total < t_squared) {
                font_set_pos(score->x - offset, y);
                font_set_scale(score->scale_x, score->scale_y);
                c = '0' + rand15() % 10;
                font_printf("%c", c);
                buf[0] = c;
                buf[1] = 0;
                offset = offset + font_get_max_width(buf);
            }
            i++;
        }
    }
}
/* fzgx:end pilotpoint_draw_points_number */

/* fzgx:begin pilotpoint_draw_pilot_rank_up */

void pilotpoint_draw_pilot_rank_up(s32 frames_left) {
    FontDrawPacket pkt;
    f32 t;

    pkt = sprite_default_packet;
    pkt.image = 0x9E2B;
    pkt.flags = 10;
    pkt.z = 0.09f;
    if (frames_left > 222.0) {
        f32 alpha;

        alpha = (f32)(240 - frames_left) / 18.0;
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = alpha;
        pkt.alpha = alpha * alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    } else if (frames_left > 18.0) {
        if (222.0 == frames_left) {
            sound_se_play(0xA9110100);
        }
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        sprite_draw_nine_slice(&pkt, 300.0f, 160.0f, 8.0f, 8.0f);
        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_align(9);
        font_set_scale(0.7f, 0.7f);
        font_set_pos(320.0f, 207.0f);
        font_printf("%s", pilotpoint_rank_upgraded_texts[main_language]);
        if (frames_left < 168.0 && frames_left > 138.0) {
            t = frames_left - 138.0;
            t /= 30.0;
            t = 0.5 - PPC_FABS(t - 0.5f);
            t *= 2.0f;
            pkt = sprite_default_packet;
#if VERSION == VERSION_JPN
            pkt.image = 0x944C;
#else
            pkt.image = 0x944D;
#endif
            pkt.x = 320.0f;
            pkt.y = 264.0f;
            pkt.flags = 10;
            pkt.scale_x = 5.0f * t * t;
            pkt.scale_y = pkt.scale_x;
            pkt.z = 0.09f - 0.05f;
            SprToBuf(&pkt);
        }
        if (frames_left > 153.0) {
            font_set_scale(0.7f, 0.7f);
            font_set_pos(320.0f, 264.0f);
            font_printf("%s", pilotpoint_old_title);
            pkt = sprite_default_packet;
            pkt.image = 0x9500;
            sprite_set_cell_grid(0, 0, 20, 20, 10, 4);
            sprite_set_cell(&pkt, pkt.image, pilotpoint_old_rank % 10, pilotpoint_old_rank / 10);
            pkt.x = 230.0f;
            pkt.y = 264.0f;
            pkt.z = 0.05f;
            pkt.flags = 10;
            SprToBuf(&pkt);
            pkt.x = 410.0f;
            SprToBuf(&pkt);
        } else {
            font_set_style(2);
            font_set_pos(320.0f, 264.0f);
            font_set_scale(0.7f, 0.7f);
            {
                GXColor c = {0xFF, 0xFF, 0x40, 0xFF};
                font_set_color(c);
            }
            font_printf("%s", pilotpoint_new_title);
            font_set_style(0);
            {
                GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
                font_set_color(c);
            }
            pkt = sprite_default_packet;
            pkt.image = 0x9500;
            sprite_set_cell_grid(0, 0, 20, 20, 10, 4);
            sprite_set_cell(&pkt, pkt.image, pilotpoint_new_rank % 10, pilotpoint_new_rank / 10);
            pkt.x = 230.0f;
            pkt.y = 264.0f;
            pkt.z = 0.05f;
            pkt.flags = 10;
            SprToBuf(&pkt);
            pkt.x = 410.0f;
            SprToBuf(&pkt);
        }
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        pkt = sprite_default_packet;
        pkt.image = 0x9202;
        pkt.z = 0.07f;
        pkt.x = 320.0f;
        pkt.y = 179.0f;
        {
            f32 fade;
            f32 square;

            fade = frames_left - 204.0;
            fade /= 18.0;
            t = fade < 0.0f ? 0.0f : fade > 1.0f ? 1.0f : fade;
            pkt.flags = 10;
            square = 1.0f - t;
            square = square * square;
            pkt.alpha = square;
            pkt.scale_x = 1.0f + 2.0f * t;
            pkt.scale_y = pkt.scale_x;
        }
        SprToBuf(&pkt);
    } else {
        pkt.alpha = (f32)frames_left / 18.0;
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = pkt.alpha * pkt.alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    }
}
/* fzgx:end pilotpoint_draw_pilot_rank_up */

/* fzgx:begin pilotpoint_draw_points_reached */

void pilotpoint_draw_points_reached(s32 frames_left) {
    FontDrawPacket pkt;

    pkt = sprite_default_packet;
    pkt.image = 0x9E2B;
    pkt.flags = 10;
    pkt.z = 0.09f;
    if (frames_left > 222.0) {
        f32 alpha = (f32)(240 - frames_left) / 18.0;

        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = alpha;
        pkt.alpha *= alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    } else if (frames_left > 18.0) {
        if (222.0 == frames_left) {
            sound_se_play(0xA9110300);
        }
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        sprite_draw_nine_slice(&pkt, 300.0f, 160.0f, 8.0f, 8.0f);
        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_align(9);
        font_set_scale(0.8f, 0.8f);
        font_set_pos(320.0f, 244.0f);
        font_printf(pilotpoint_points_reached_texts[main_language]);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        pkt = sprite_default_packet;
        pkt.image = 0x9200;
        pkt.z = 0.07f;
        pkt.x = 320.0f;
        pkt.y = 179.0f;
        {
            f32 t = 0.0f;
            f32 fade = frames_left - 204.0;

            fade /= 18.0;
            t = fade < 0.0f ? 0.0f : fade > 1.0f ? 1.0f : fade;
            {
                f32 square = 1.0f - t;
                f32 scale;

                pkt.flags = 10;
                square *= square;
                pkt.alpha = square;
                scale = 1.0f + 2.0f * t;
                pkt.scale_x = scale;
                pkt.scale_y = scale;
                SprToBuf(&pkt);
            }
        }
    } else {
        f32 alpha = (f32)frames_left / 18.0;

        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = alpha;
        pkt.alpha *= alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    }
}
/* fzgx:end pilotpoint_draw_points_reached */

/* fzgx:begin pilotpoint_draw_pilot_title_promoted */
void pilotpoint_draw_pilot_title_promoted(s32 frames_left) {
    FontDrawPacket pkt;

    pkt = sprite_default_packet;
    pkt.image = 0x9E2B;
    pkt.flags = 10;
    pkt.z = 0.09f;
    if (frames_left > 222.0) {
        f32 alpha = (f32)(240 - frames_left) / 18.0;

        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = alpha;
        pkt.alpha *= alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    } else if (frames_left > 18.0) {
        if (222.0 == frames_left) {
            sound_se_play(0xA9110200);
        }
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        sprite_draw_nine_slice(&pkt, 300.0f, 160.0f, 8.0f, 8.0f);
        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_align(9);
        font_set_scale(0.8f, 0.8f);
        font_set_pos(320.0f, 244.0f);
        font_printf(pilotpoint_title_promoted_texts[main_language]);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        pkt = sprite_default_packet;
        pkt.image = 0x9206;
        pkt.x = 320.0f;
        pkt.y = 179.0f;
        {
            f32 t = 0.0f;
            f32 fade = frames_left - 204.0;

            fade /= 18.0;
            t = fade < 0.0f ? 0.0f : fade > 1.0f ? 1.0f : fade;
            {
                f32 square = 1.0f - t;
                f32 scale;

                pkt.flags = 10;
                square *= square;
                pkt.alpha = square;
                scale = 1.0f + 2.0f * t;
                pkt.z = 0.07f;
                pkt.scale_x = scale;
                pkt.scale_y = scale;
                SprToBuf(&pkt);
            }
        }
    } else {
        f32 alpha = (f32)frames_left / 18.0;

        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = alpha;
        pkt.alpha *= alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    }
}
/* fzgx:end pilotpoint_draw_pilot_title_promoted */

/* fzgx:begin pilotpoint_draw_pilot_title_up */
void pilotpoint_draw_pilot_title_up(s32 frames_left) {
    FontDrawPacket pkt;

    pkt = sprite_default_packet;
    pkt.image = 0x9E2B;
    pkt.flags = 10;
    pkt.z = 0.09f;
    if (frames_left > 222.0) {
        f32 alpha = (f32)(240 - frames_left) / 18.0;

        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = alpha;
        pkt.alpha *= alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    } else if (frames_left > 18.0) {
        if (222.0 == frames_left) {
            sound_se_play(0xA9110200);
        }
        pkt.x = 320.0f;
        pkt.y = 224.0f;
        sprite_draw_nine_slice(&pkt, 300.0f, 160.0f, 8.0f, 8.0f);
        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_align(9);
        font_set_scale(0.8f, 0.8f);
        font_set_pos(320.0f, 244.0f);
        font_printf(pilotpoint_title_upgraded_texts[main_language]);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        pkt = sprite_default_packet;
        pkt.image = 0x9206;
        pkt.x = 320.0f;
        pkt.y = 179.0f;
        {
            f32 t = 0.0f;
            f32 fade = frames_left - 204.0;

            fade /= 18.0;
            t = fade < 0.0f ? 0.0f : fade > 1.0f ? 1.0f : fade;
            {
                f32 square = 1.0f - t;
                f32 scale;

                pkt.flags = 10;
                square *= square;
                pkt.alpha = square;
                scale = 1.0f + 2.0f * t;
                pkt.z = 0.07f;
                pkt.scale_x = scale;
                pkt.scale_y = scale;
                SprToBuf(&pkt);
            }
        }
    } else {
        f32 alpha = (f32)frames_left / 18.0;

        pkt.x = 320.0f;
        pkt.y = 224.0f;
        pkt.alpha = alpha;
        pkt.alpha *= alpha;
        sprite_draw_nine_slice(&pkt, 300.0f * pkt.alpha, 160.0f * pkt.alpha, 8.0f, 8.0f);
    }
}
/* fzgx:end pilotpoint_draw_pilot_title_up */

/* fzgx:begin pilotpoint_result_noop */
/* not referenced: 6-language notices */
char *pilotpoint_unfasten_seatbelt_texts[6] = {"Please unfasten your seatbelt.\n", "", "", "", "", "\x83V\x81[\x83g\x83x\x83\x8B\x83g\x82\xF0\x82\xCD\x82\xB8\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"};
char *pilotpoint_card_expired_texts[6] = {"Your F-ZERO LICENSE CARD has expired.\n", "", "", "", "", "\x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xAA\x8Eg\x97p\x90\xA7\x8C\xC0\x82\xC9\x92" "B\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\n"};
char *pilotpoint_card_renew_texts_1[6] = {"You can transfer your play data by renewing\n", "", "", "", "", "\x82\xB1\x82\xCC\x83" "f\x81[\x83^\x82\xC5\x88\xF8\x82\xAB\x91\xB1\x82\xAB\x83v\x83\x8C\x83" "C\x82\xB7\x82\xE9\x8F\xEA\x8D\x87\x82\xCD\x8E\x9F\x89\xF1\x82\xCC\n"};
char *pilotpoint_card_renew_texts_2[6] = {"your F-ZERO LICENSE CARD when you play next time.\n", "", "", "", "", "\x83v\x83\x8C\x83" "C\x8E\x9E\x82\xC9\x81u\x83J\x81[\x83h\x82\xCC\x88\xF8\x82\xAB\x8Cp\x82\xAC\x81v\x82\xF0\x8Ds\x82\xC1\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\n"};
char *pilotpoint_take_cards_texts[6] = {"Please take your cards.\n", "", "", "", "", "\x83J\x81[\x83h\x82\xF0\x96Y\x82\xEA\x82\xB8\x82\xC9\x82\xA8\x8E\x9D\x82\xBF\x8B" "A\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\n"};
char *pilotpoint_take_memcard_texts[6] = {"Please take your Memory Card.\n", "", "", "", "", "\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x96Y\x82\xEA\x82\xB8\x82\xC9\x82\xA8\x8E\x9D\x82\xBF\x8B" "A\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\n"};
char *pilotpoint_take_license_card_texts[6] = {"Please take your F-ZERO LICENSE CARD.\n", "", "", "", "", "\x83\x89\x83" "C\x83Z\x83\x93\x83X\x83J\x81[\x83h\x82\xF0\x96Y\x82\xEA\x82\xB8\x82\xC9\x82\xA8\x8E\x9D\x82\xBF\x8B" "A\x82\xE8\x82\xAD\x82\xBE\x82\xB3\x82\xA2\n"};

// pilotpoint_result_noop: empty in retail (single blr).

void pilotpoint_result_noop(void) {
}
/* fzgx:end pilotpoint_result_noop */

/* fzgx:begin pilotpoint_get_player_index */

u8 pilotpoint_get_player_index(void) {
    RaceState local;
    u32 result;

    game_get_race_state(&local);
    if (local.pilot_point_use_first_player != 0) {
        result = 0;
    } else {
        result = local.pilot_point_player;
    }
    return result;
}
/* fzgx:end pilotpoint_get_player_index */

/* fzgx:begin pilotpoint_get_text */
char *pilotpoint_get_text(s16 group, s16 lang) {
    return pilotpoint_garage_texts[group][lang];
}
/* fzgx:end pilotpoint_get_text */

/* fzgx:begin pilotpoint_draw_card_messages */
static inline GXColor with_alpha(GXColor c, f32 alpha) {
    c.a = 255.0f * alpha;
    return c;
}

extern void font_begin_text_bounds(void);
extern void font_draw_frame_at_z(GXColor color, f32 z, f32 padding);

/* Unknown retail objects: .rodata 0x4F4..0x514, nine colours. No code or data in any REL refers to them. */
const GXColor pilotpoint_unused_green_white_colors[9] = {
    {0x19, 0xFF, 0x19, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF},
    {0x19, 0xFF, 0x19, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF},
    {0x19, 0xFF, 0x19, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0x19, 0xFF, 0x19, 0xFF},
};

void pilotpoint_draw_card_messages(f32 alpha) {
    FontDrawPacket pkt;

    if (mode_current_submode != SCENE_ID(0xAF)) {
        font_begin_text_bounds();
    } else {
        pkt = sprite_default_packet;
        pkt.image = 0x9E2B;
        pkt.x = 320.0f;
        pkt.y = 375.0f;
        pkt.z = 0.08f;
        pkt.flags = 10;
        pkt.alpha = alpha;
        sprite_draw_nine_slice(&pkt, 428.0f, 130.0f, 8.0f, 8.0f);
        font_reset();
        font_enable_shadow();
        font_set_align(9);
        font_enable_flags(0x80000000);
    }
    font_set_space_scale(0.5f);
    font_set_z(0.07f);
    if (memcard_is_card_inserted(1) != 0) {
        if (pilotpoint_card_expired != 0) {
            font_set_pos(320.0f, 364.0f);
            font_set_scale(0.5416667f, 0.5416667f);
            {
                GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
                font_set_color(c);
            }
            font_printf(pilotpoint_card_expired_texts[main_language]);
            font_printf(pilotpoint_card_renew_texts_1[main_language]);
            font_printf(pilotpoint_card_renew_texts_2[main_language]);
        } else {
            font_set_pos(320.0f, 375.0f);
        }
        font_set_scale(0.5416667f, 0.5416667f);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
            font_set_color(c);
        }
        font_printf(pilotpoint_take_memcard_texts[main_language]);
        {
            GXColor unused_green_color = {0x19, 0xFF, 0x19, 0xFF}; /* Not read by any code. Kept as in the retail data order. */
            GXColor unused_white_color = {0xFF, 0xFF, 0xFF, 0xFF}; /* Not read by any code. Kept as in the retail data order. */
            GXColor unused_other_green_color = {0x19, 0xFF, 0x19, 0xFF}; /* Not read by any code. Kept as in the retail data order. */
        }
    } else if (pilotpoint_card_expired != 0) {
        font_set_pos(320.0f, 364.0f);
        font_set_scale(0.5416667f, 0.5416667f);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0xFF};
            font_set_color(c);
        }
        font_printf(pilotpoint_card_expired_texts[main_language]);
        font_printf(pilotpoint_card_renew_texts_1[main_language]);
        font_printf(pilotpoint_card_renew_texts_2[main_language]);
    }
    if ((pilotpoint_card_expired != 0 || memcard_is_card_inserted(1) != 0) && mode_current_submode != SCENE_ID(0xAF)) {
        GXColor white = {0xFF, 0xFF, 0xFF, 0x00};

        font_draw_frame_at_z(with_alpha(white, alpha), 0.08f, 30.0f);
    }
}
/* fzgx:end pilotpoint_draw_card_messages */

/* fzgx:begin pilotpoint_has_password */
u8 pilotpoint_has_password(void) {
    PPRecord rec;

    if (race_select.mode == 9) {
        return 0;
    }
    ax_get_dummy_course_record(ax_get_course_index(race_select.course), &rec);
    if (rec.minutes == 8 && rec.seconds == 44 && rec.milliseconds == 287) {
        return 0;
    }
    return 1;
}
/* fzgx:end pilotpoint_has_password */
