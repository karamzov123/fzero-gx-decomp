#include "game/rob.h"
#include "game/machine_record.h"
#include "game/rep_memcard_tables.h"
#include "types.h"
#include "game/render_view.h"
#include "game/memcard_request.h"
#include "game/save_data.h"
#include "game/rel_module.h"
#include "game/race_select.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "dolphin/vi.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/part_display.h"
#include "version.h"
#include "game/pad.h"
#include "game/sel_car.h"
#include "ppc_intrinsics.h"
#include "sofdec/sj.h"
#include "rel/main_rel/task_manager.h"
/* ---- sel.c: mode, course and machine select (fze.sel.rel, first translation unit) ---- */

/* __LINE__ of an allocation call after sel_update_car_map: the Japanese file is 19 lines shorter there. */
#define SEL_LATE_LINE(n) VERSION_SELECT(n, n, (n) - 19)


/* one cursor slot of a course entry: RaceSelectScreen.step selects the active one */


/* one course entry of the table at SelState.screen_states */

typedef struct {
    u8 pad_0[0x58];
    void *value;
} SelArcInfo;

typedef struct {
    s16 id;
    u8 pad_2[2];
    u32 flags;
} SelCell;

/* main_rel game state and interfaces */
/* fzgx-allow: S2 volatile: the handles are written by callbacks queued through load_queue_call and run by load_update. */
extern volatile u32 game_save_aram_cursors[8]; /* fzgx-allow: S2 see above */
#include "game/mode.h"


#include "game/system_cursor.h"
#include "game/story_progress.h"
extern s16 sels_use_normal_car_map;
extern u8 sel_half_size_views[0x18];
#include "game/sound_streams.h"

extern s32 car_map_find_car(s16 *, s16 *, s16, u32, SelCell *, s16, s16);
extern void sound_scene_begin(void);
extern u32 light_calc_buf_size(u16, u16, u16);
extern void light_init_buf(void *);
extern void scene_models_load(u32);
extern void bitmap_create_heap(int);
extern void load_mode_bitmaps(s16);
extern void load_cancel_all(void);
extern void load_free_all_slots(void);
extern void load_queue_reset_aram_cursor(void);
extern void bitmap_cache_open(int, int);
extern void sprite_set_wide_anchor(u32);
extern u32 alloc_switch_to_main_heap(void);
extern u32 load_queue_set_stream_buffer(uintptr_t buffer, u32 size);
extern u32 load_get_aram_end(void);
extern void load_queue_set_aram_cursor(u32);
extern u32 load_queue_call(void *, volatile void *);  /* fzgx-allow: S2 the queued callback writes its argument later (the two handle slots below) */
extern void scene_models_preload(u32);
extern void bitmap_preload(s32);
extern void load_queue_reset_stream_buffer(void);
extern void screen_fade_set_alpha(f32);
extern void LightMain(u8 *buf);
extern void sound_counter_set(u8, s16);
extern s16 sels_get_cup_course(s16, s16);
extern s16 car_count_available_as_rival(void);
extern void sels_save_screen_change_time(void);
extern void game_clear_machine_records(void);
extern void event_exec(void);
extern void timer_set_main_events_done(void);
extern void sels_update_player_wait(void *);
extern void sound_stream_fade_update(void);
extern void event_exit(void);
extern void camera_manager_destroy(void);
extern s32 load_unlock_file(const char *path);
extern void ADXT_SetOutVol(void *, u32);
extern void ADXT_Stop(void *);
extern void sound_scene_end(void);
extern void bitmap_cache_close(int);
extern void load_free_mode_bitmaps(s16);
extern void bitmap_destroy_heap(s32);
extern void scene_models_free(u32);

/* functions of this file used before their definition */
void sel_main(void);
void sel_draw(void);
void sel_setup_race(void);
void sel_submode_init(void);
void sel_update_slide(void);

/* ---- .data ---- */

/* link state names: a static table of a header that both sel translation units include */
static char *sel_link_state_names[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND", "SETUP",
    "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT", "CHALLENGER",
    "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK", "COURSE", "COURSE_OK", "COURSE_DATA",
    "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST", "LINKWAIT", "LINKWAITOK",
    "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK", "COURSEVIEW", "COURSEVIEW_OK",
    "LINKREQ", "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR"
};

s8 sel_is_course_selectable[0x70] = {
    0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1,
    1, 1, 0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
s16 sel_car_map_cars[114] = {
    -1, -1, -1, -1, 41, 31, 32, 6, 2, 5, 4, 1,
    33, 34, 45, -1, -1, -1, -1, -1, -1, -1, -1, 42,
    3, 7, 8, 9, 0, 10, 11, 12, 13, 46, -1, -1,
    -1, -1, -1, -1, -1, -1, 43, 14, 15, 16, 17, 18,
    19, 20, 21, 22, 47, -1, -1, -1, -1, -1, -1, -1,
    -1, 44, 35, 36, 23, 24, 25, 26, 27, 37, 38, 48,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, 54, 55, 39,
    28, 29, 30, 40, 56, 57, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1
};
s16 sel_car_map_ids[38] = {
    49, -1, 2, -1, 5, -1, 36, -1, 32, -1, 33, -1,
    34, -1, 31, -1, 46, -1, 48, -1, 6, -1, 4, -1,
    40, -1, 39, -1, 35, -1, 37, -1, 38, -1, 45, -1,
    47, -1
};
s16 sel_config_car_lod = 1;
s16 sel_custom_car_lod = 1;
s16 sel_car_lod = 1;
s16 sel_car_color = 4;
u32 sel_rob_lod_mask = 0x40000000;

/* button sequences: {kind, 0, buttons, frames} steps, ended by -1 */
u8 sel_record_cmd_code_ruby_cup[48] = {
    0x02, 0x00, 0x04, 0x01, 0x01, 0x00, 0x08, 0x01, 0x01, 0x00, 0x02, 0x01, 0x01, 0x00, 0x00, 0x11,
    0x01, 0x00, 0x02, 0x01, 0x01, 0x00, 0x10, 0x01, 0x01, 0x00, 0x40, 0x01, 0x01, 0x00, 0x02, 0x01,
    0x01, 0x00, 0x20, 0x01, 0x01, 0x00, 0x08, 0x01, 0x01, 0x00, 0x00, 0x11, 0xFF, 0xFF, 0xFF, 0xFF
};
u8 sel_record_cmd_code_sapphire_cup[48] = {
    0x02, 0x00, 0x00, 0x11, 0x01, 0x00, 0x04, 0x01, 0x01, 0x00, 0x02, 0x01, 0x01, 0x00, 0x04, 0x01,
    0x01, 0x00, 0x02, 0x01, 0x01, 0x00, 0x10, 0x01, 0x01, 0x00, 0x04, 0x01, 0x01, 0x00, 0x80, 0x01,
    0x01, 0x00, 0x02, 0x01, 0x01, 0x00, 0x08, 0x01, 0x01, 0x00, 0x10, 0x01, 0xFF, 0xFF, 0xFF, 0xFF
};
u8 sel_record_cmd_code_emerald_cup[48] = {
    0x02, 0x00, 0x08, 0x01, 0x01, 0x00, 0x00, 0x11, 0x01, 0x00, 0x02, 0x01, 0x01, 0x00, 0x20, 0x01,
    0x01, 0x00, 0x04, 0x01, 0x01, 0x00, 0x40, 0x01, 0x01, 0x00, 0x02, 0x01, 0x01, 0x00, 0x00, 0x11,
    0x01, 0x00, 0x40, 0x01, 0x01, 0x00, 0x04, 0x01, 0x01, 0x00, 0x02, 0x01, 0xFF, 0xFF, 0xFF, 0xFF
};
u8 sel_record_cmd_code_diamond_cup[36] = {
    0x01, 0x00, 0x10, 0x03, 0x01, 0x00, 0x02, 0x03, 0x01, 0x00, 0x00, 0x13, 0x01, 0x00, 0x20, 0x03,
    0x01, 0x00, 0x08, 0x03, 0x01, 0x00, 0x08, 0x03, 0x01, 0x00, 0x40, 0x03, 0x01, 0x00, 0x40, 0x03,
    0xFF, 0xFF, 0xFF, 0xFF
};
u8 sel_record_cmd_code_ax_cup[36] = {
    0x01, 0x00, 0x40, 0x03, 0x01, 0x00, 0x04, 0x03, 0x01, 0x00, 0x08, 0x03, 0x01, 0x00, 0x40, 0x03,
    0x01, 0x00, 0x00, 0x13, 0x01, 0x00, 0x02, 0x03, 0x01, 0x00, 0x80, 0x03, 0x01, 0x00, 0x10, 0x03,
    0xFF, 0xFF, 0xFF, 0xFF
};
u8 *sel_record_cmd_code_sequences[5] = {
    sel_record_cmd_code_ruby_cup, sel_record_cmd_code_sapphire_cup, sel_record_cmd_code_emerald_cup, sel_record_cmd_code_diamond_cup, sel_record_cmd_code_ax_cup
};
struct {
    u32 count;
    u8 **sequences;
} sel_record_codes = { 5, sel_record_cmd_code_sequences };
s16 sel_default_cars[4] = { 6, 2, 5, 4 };
s16 sel_default_car_ids[4] = { 6, 2, 5, 4 };
s32 sel_vehicle_archive[2] = { -1, -1 };
char *sel_str_car_sel = "CAR_SEL";
/* Heap handle. volatile: sel_free_stream_buffer, queued through load_queue_call, frees the heap and writes -1 here. */
void *volatile sel_stream_buffer = (void *)-1; /* fzgx-allow: S2 see above */
char sel_str_file_sel[] = "sel.c";
char sel_str_wrong_car_map_col_row[] = "Wrong CarMap col row\n";

/* ---- .bss ---- */
void *sel_light_buf = 0;
void *sel_screen_states = 0;
s16 sel_seen_card_mask = 0;
s16 sel_cards_to_load = 0;
s8 sel_stream_buffer_free_queued = 0;
u32 sel_vehicle_archive_size = 0;
s32 sel_next_screen = 0;
s16 sel_car_map_col_num = 0;
s16 sel_car_map_row_num = 0;
SelCell sel_car_map[6][19];
/* 9 records of 0x81C0 bytes, each a multiple of 32. The buffer starts at a 32-byte boundary
   (0x3C0, after the 0x390-byte grid). */
MachineRecord sel_custom_car_records[9] __attribute__((aligned(32)));
SelCarEntry *sel_car_models;
TaskManager *sel_main_event_manager;
TaskManager *sel_draw_event_manager;
s16 sel_fade_frames;
s8 sel_max_car_num;
u8 sel_is_slot_a_garage_loaded;
u8 sel_garage_loaded_flags[0x10];
MachineParts sel_custom_car_models[9];
MachineParts sel_player_custom_car_models[4];
/* ---- private types of the TU1 blocks */

/* sel_setup_race */
typedef struct {
    u8 cleared_lead_byte;
    u8 car;
    u8 color;
    u8 emblem_count;
    u8 part_count;
    u8 cleared_byte;
    u8 name[5];
    u8 balance;
} TitleSlotInfo;


/* sel_course_init */
typedef struct AdxSjdHandle AdxSjdHandle;

/* sel_course_init */
typedef struct ADXStream ADXStream;

/* sel_course_init */
typedef struct AXRNAHandle AXRNAHandle;

/* sel_course_init */
typedef struct LSCObject LSCObject;

/* sel_course_init */
typedef struct ADX_AMP ADX_AMP;

/* sel_course_init */
typedef struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxSjdHandle *decoder;
    ADXStream *stream;
    AXRNAHandle *rna;
    SJ *stream_sj;
    SJ *input_sj;
    SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 cleared_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 loop_end_padding;
    s32 cleared_54;
    s32 cleared_58;
    s32 cleared_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 cleared_64;
    s16 cleared_68;
    s16 cleared_6A;
    s8 stream_loop_enabled;
    s8 auto_recover;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 play_start_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amp;
    SJ *amp_input[2];
    SJ *amp_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 trap_num_samples;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *filename_buffer;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_offset_sectors;
    s32 pending_file_sectors;
} ADXTHandle;


/* sel_machine_init */
typedef signed short s16;


/* sel_machine_init */
typedef unsigned char u8;

/* sel_machine_init */
typedef unsigned short u16;


/* sel_machine_init */
typedef struct {
u32 a, b;
} Result;

/* sel_init_magcard_car_record */
typedef struct {
    u8 a;
    u8 pad[3];
    u32 arr[1];
} SelDefaultPartRecord;

/* sel_init_magcard_car_record */
typedef struct {
    u8 pad0[0x40e00];
    u32 flags;
    u8 entrant_lead_byte;
    u8 entrant_car;
    u8 pad1[0x48FA0 - 0x40e06];
    u8 x;
    u8 pad2[3];
    SelDefaultPartRecord e[3];
} SelBig;

/* sel_unlock_magcard_car_cell */
typedef struct {
    u32 light_buf;  
    u32 screen_states;  
    s16 seen_card_mask;  
    s16 cards_to_load;  
    u8 stream_buffer_free_queued;  
    u8 pad_D[0x3];
    u32 vehicle_archive_size;  
} SelBssBase;

/* sel_init_custom_car_cells */
typedef struct {
    u8 pad[4];
    u32 flags;
} SelCarMapCellFlags;


/* sel_init_custom_car_cells */
typedef struct {
    s16 id;
    u16 pad;
    u32 flags;
} SelFnEntry;


/* sel_setup_emblem_projection */
typedef struct SelEmblemCar {
    u8 pad000[0x390];
    u32 flags;               /* 0x390 */
    u8 pad394[0xc];
    CarPart *parts;             /* 0x3a0 */
    void *emblem_models;              /* 0x3a4 */
    u8 pad3a8[0x12];
    s16 lod;                /* 0x3ba */
} SelEmblemCar;

/* sel_setup_emblem_projection */
typedef struct SelResult {
    SelEmblemCar *car;          /* 0x0 */
    u8 count;                   /* 0x4 */
    u8 pad05[0x10420 - 0x5];
    u32 should_skip;              /* 0x10420 */
    int (*can_draw)(void *);      /* 0x10424 */
    void (*render)(void *, void *, f32); /* 0x10428 */
    void (*draw)(void *, void *);      /* 0x1042c */
} SelResult;

/* sel_setup_emblem_projection */
typedef struct CopyData {
    u32 words[0x110];           /* 0x440 bytes */
} CopyData;

/* sel_machine_main */
typedef signed char s8;

/* sel_machine_main */
typedef double f64;


/* sel_assign_player_car */
typedef struct SelCarMapCellRef {
    s16 id;
    u8 pad[2];
    u32 flags;
} SelCarMapCellRef;

/* sel_config_init */
typedef struct {
    u8 pad_0[0x2];
    s16 car;
    u8 pad_4[0x4];
    u8 color_bit;
    u8 pad_9[0x17];
} SelSavedPlayer;

/* sel_config_init */
typedef struct {
    u32 player;
    Rob *robs;
    Rob (*partner_robs)[2];
    void *cars;
    MachineParts *custom_cars;
    s16 lod;
    s16 first_color;
    u32 rob_lod_mask;
    u8 *player_states;
    RenderView *car_views;
    RenderView *rob_views;
    u32 rob_level;
    u32 disp_level;
    u32 rob_color_mask;
    u32 use_rob_arc;
    u8 pad_38[0x28];
    u32 unread_one_word;
    u8 pad_64[0x4];
} SelMachineConfigSetup;


/* sel_config_main */
typedef struct {
    u32 player;
    Rob *robs;
    Rob (*partner_robs)[2];
    u32 cars;
    MachineParts *custom_cars;
    s16 lod;
    s16 first_color;
    u32 rob_lod_mask;
    u8 *player_states;
    u8 *car_views;
    u8 *rob_views;
    u32 rob_level;
    u32 disp_level;
    u32 rob_color_mask;
    u32 use_rob_arc;
    u8 pad_38[0x28];
    u32 unread_one_word;
    u8 pad_64[0x4];
} SelMachineConfigParams;

/* sel_caution_main */
struct S14 {
    u32 f;
};


/* sel_card_all_main */
typedef struct {
    u8 pad_0[0x16];
    u8 confirmed;
    u8 alt_next_screen;
    u8 pad_18[8];
    u16 sound_delay;
} SelCardScreenView;


/* sel_load_vehicle_archive */
typedef struct {
    s16 index;
    u16 id;
    u32 lod_mask;
    u8 color_mask;
    u8 pad[0x17];
} SelEnt;


/* sel_update_mode_menu */
struct NavigationTable { s16 entry[12][8]; };

/* sel_update_player_num_menu */
typedef struct {
    s16 mode;
    s16 prev_mode;
    s16 player_num;
    s16 car_num;
} SelPlayerNumMenu;

/* sel_update_car_map */
typedef struct {
    s16 id;
    u16 pad;
    u32 flags;
} SelCarMapCellEntry;

#include "rel/sel/slot_kind.h"


/* sel_reset_screen_state */

/* sel_memcard_check_main */
typedef struct {
    u32 flags;  
    u8 pad_4[0xC];
} SelAfterMemcardFlags;

/* sel_gamedata_load_init */

typedef struct SelScene {
    char name[32];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} SelScene;

extern SelScene sel_scenes[];
/* ---- one declaration per symbol */
void sel_mode_init(void);
void sel_mode_main(void);
void sel_mode_exit(void);
void sel_course_init(void);
void sel_course_main(void);
void sel_course_exit(void);
void sel_machine_init(void);
void sel_init_magcard_car_record(void);
void sel_unlock_magcard_car_cell(void);
void sel_init_custom_car_cells(void);
void sel_show_player_custom_car_cells(void);
s16 sel_get_inserted_card_mask(void);
void sel_setup_emblem_projection(u8 index, MachineRecord *entries, s16 lod);
void sel_machine_main(void);
void sel_machine_exit(void);
void sel_start_your_engine_init(void);
void sel_start_your_engine_main(void);
void sel_start_your_engine_exit(void);
void sel_record_init(void);
void sel_record_main(void);
void sel_record_exit(void);
u32 sel_assign_player_car(u32 player, u32 initial_count);
void sel_init_player_cars(void);
void sel_com_init(void);
void sel_com_main(void);
void sel_com_exit(void);
void sel_config_init(void);
void sel_init_setting_cursor(RaceSelect *obj);
s16 sel_update_practice_settings(RaceSelect *state);
s16 sel_update_vs_settings(RaceSelect *state);
void sel_config_main(void);
void sel_config_exit(void);
void sel_magcard_init(void);
void sel_magcard_main(void);
void sel_magcard_exit(void);
void sel_magcard_data_init(void);
void sel_magcard_data_main(void);
void sel_magcard_data_exit(void);
void sel_magcard_buy_init(void);
void sel_magcard_buy_main(void);
void sel_magcard_buy_exit(void);
void sel_mag_name_input_init(void);
void sel_mag_name_input_main(void);
void sel_mag_name_input_exit(void);
void sel_challenger_standby_init(void);
void sel_challenger_standby_main(void);
u8 sel_is_challenger_standby_done(void);
void sel_challenger_standby_exit(void);
void sel_challenger_wait_init(void);
void sel_challenger_wait_main(void);
void sel_challenger_wait_exit(void);
void sel_caution_init(void);
void sel_caution_main(void);
void sel_caution_exit(void);
void sel_card_all_init(void);
void sel_card_all_main(void);
void sel_card_all_exit(void);
int sel_count_controllers(void);
void sel_load_vehicle_archive(SelCarEntry *cars);
void sel_load_custom_car_parts(MachineParts *context, MachineParts *records);
void sel_free_vehicle_archive(SelCarEntry *data);
void sel_free_custom_car_parts(MachineParts *first, MachineParts *second);
void sel_update_mode_menu(RaceSelect *menu);
s16 sel_update_time_attack_menu(RaceSelect *state);
void sel_update_player_num_menu(SelPlayerNumMenu *obj);
void sel_update_car_num_menu(RaceSelect *menu);
void sel_update_class_menu(RaceSelect *state);
int sel_is_cup_available(s16 cup);
void sel_update_cup_menu(RaceSelect *state);
void sel_validate_course_cursor(RaceSelect *cursor);
void sel_update_course_menu(RaceSelect *cursor);
s16 sel_update_car_map(RaceSelect *setup);
void sel_apply_mode_settings(RaceSelect *self);
void sel_course_exit_hook(RaceSelect *state);
void sel_machine_exit_hook(RaceSelect *state);
void sel_apply_mode_settings_com(RaceSelect *state);
void sel_apply_mode_settings_config(RaceSelect *state);
void sel_reset_screen_state(RaceSelect *, s16);
s16 sel_get_screen_step(RaceSelect *self, s32 index);
void sel_advance_screen_step(RaceSelect *object, int index);
void sel_rewind_screen_step(RaceSelect *self, int index);
void sel_cust_load_init(void);
void sel_cust_load_main(void);
void sel_cust_load_exit(void);
void sel_wait_for_loads(void);
void sel_free_stream_buffer(void **handle);
void sel_store_aram_cursor(u32 *cursor);
u32 sel_is_game_data_loaded(void);
u8 sel_is_game_data_load_started(void);
void memcard_load_calc(void);
void sel_memcard_check_init(void);
void sel_memcard_check_main(void);
// sel_memcard_check_exit: empty in retail (single blr). void sel_memcard_check_exit(void);
void sel_gamedata_load_init(void);
void sel_gamedata_load_main(void);
// sel_gamedata_load_exit: empty in retail (single blr). void sel_gamedata_load_exit(void);
void sel_custdata_load_init(void);
void sel_custdata_load_main(void);
// sel_custdata_load_exit: empty in retail (single blr). void sel_custdata_load_exit(void);
void sel_magcard_succeed_init(void);
void sel_magcard_succeed_main(void);
void sel_magcard_succeed_exit(void);
void sel_singlecheck_init(void);
void sel_singlecheck_main(void);
void sel_singlecheck_exit(void);
void sel_set_screen_after_memcard(u32 flags);
void sel_set_after_memcard_flag(u32 shift);
void sel_start_slide(u32 step, u32 start, u32 end, u32 flags);
extern u8 ax_get_course_index(u8);
extern void game_set_race_mode(u8);
extern void game_set_start_flags(s32);
extern void game_clear_start_flags(u32);
#ifdef __MWERKS__
extern void game_init_race_state(void *, u32, u32, u32, u32, u32, u32);
#else
extern void game_init_race_state(void *, u8, u8, u8, u8, u8, u32);
#endif
extern void camera_set_2p_split_type(u8);
extern void camera_set_3p_layout(u8);
extern MachineRecord *game_get_machine_records_ptr(void);
extern void game_set_player_entrants(u8, TitleSlotInfo *);
extern void game_set_time_limits(s32, s32, s32, s32, s32, u8);
extern void game_set_target_time(u32);
extern void game_set_booster_point_params(u8, u32);
extern void game_set_pilot_point_rate_level(u8);
extern void game_set_max_speed_point_min(u16);

extern struct ADXTHandle *ADXT_Create(s32, void *, s32);
extern void sound_bgm_play_new(void *, u32);
extern void sels_set_time_limit(s32);
extern void SelModeDisp(void);
s32 sel_disp_event;
u32 sel_screen_frame_counter;
extern void sels_set_player_decision(s16, u32, u32);
extern u8 sel_secret_course_music;
extern u8 sels_music_0_on;
extern u8 sels_music_1_on;
extern void SelCourseDisp(void);
extern void ghost_clear_race_ghosts(void);
extern int game_progress_is_course_owned(u8);
u16 sel_course_decide_frames;
u8 sel_course_flash_timer;
u16 sel_course_enlarge_timer;
extern int link_stub_zero_b(void);
extern int link_is_off(void);
extern s32 sels_is_time_over(void);
extern u32 ghost_update_list_load(void);
extern u8 memcard_get_busy_slots(void);
extern void sels_find_cup_course(s16, void *, void *);
extern void stage_preload_select(s32);
extern void stage_load_select(u32);
extern void sound_play_course_select_se(s16);
extern void ghost_start_list_load(void);
extern void ghost_store_selected(void);
extern void stage_unload_select(void);
u8 sel_course_secret_armed;
s32 sel_machine_config_rob_events[4];
s32 sel_machine_config_partner_events[4][2];
RenderView sel_car_map_view[1];
RenderView sel_car_views[4];
RenderView sel_rob_views[4];

extern void sels_clear_player_state(void *);
extern void car_map_init_sel(s16 *, s16, void *, s16, s16);
extern void sels_set_machine_records(void *);
extern u16 screen_get_fb_width(void);
extern void SelCarMapDisp(void);
extern int memcard_get_game_card_serial(s64 *);
extern void sels_clear_emb_projections(void);
extern void sels_clear_emblem_car_models(void);
extern void emb_projection_enable_draw(void);
extern void sel_show_custom_car_models(void);
extern s32 memcard_enabled;
extern int memcard_is_card_inserted(int);
extern void sels_alloc_emb_projection(u8);
extern void sels_alloc_emblem_car_model(u8);
extern SelResult *sels_get_emb_projection(u8);
extern SelEmblemCar *sels_get_emblem_car_model(u8);
extern void *car_load_emblem_models(MachineRecord *, s16);
extern int emb_projection_can_draw_model(void *);
extern void emb_projection_draw_depth_part(void *, void *, f32);
extern void emb_projection_draw_part_placed(void *, void *);
extern u8 emb_projection_setup_machine(MachineRecord *, void *);
extern void sel_hide_custom_car_models(void);
extern void mode_set_draw_before_exit(u32);
extern void emb_projection_disable_draw(void);
extern void fade_stop(void);
extern void sels_init_car_color_sets(void);
extern void sels_free_emb_projections(void);
extern void sels_free_emblem_car_models(void);
extern void SelStartYourEngineDisp(void);
extern void game_preload_car_archives(void);
#include "game/game_main.h"
extern s32 load_is_busy(void);
extern void SelRecordDisp(void);
extern void record_init(void);
extern void cmd_code_init(void *value);
extern u8 sel_record_course_id;
extern u32 cmd_code_update(void);
extern u8 record_update(void);
extern void result_ranking_update_course(u8 *sel, s16 port);
extern void record_exit(void);
extern u32 pad_si_types[4];
extern int car_map_is_car_available(s16, SelCarMapCellRef *, s16, s16);
extern void SelComDisp(void *task, f32 overwritten_float);
extern u32 game_rand_seed;
extern int car_get_own_player_index(void);
extern void sels_set_default_part_colors(s16, s16);
extern void sels_init_machine_config(u8 *, void *, void *, s32 *, void *, s32 *);
extern void stage_preload(s32 stage, int value);
extern void background_preload(int, int);
extern void load_set_lock_new_slots(u32);
extern void scene_models_preload_effects(void);
extern void car_preload_crash_models(void);
s32 sel_changes_car_map;
s32 sel_machine_leave_timer;
SelMachineConfigSetup sel_machine_config;

extern int sels_is_practice_setting_disabled(u32);
extern u32 game_progress_is_master_class_unlocked(void);
extern void sels_save_cursor_move_time(s16);
extern u32 sels_is_vs_setting_disabled(s16);
extern u8 link_is_player_present(u8);
extern u8 link_get_own_index(void);
extern void link_get_player_car(u8, s8 *, s8 *);
extern u8 link_get_record_index(u8);
extern void sels_set_part_color_set(s16, s16);
extern s32 sels_update_machine_config(void *, void *, void *, void *, void *, s32 *, s32);
extern void stage_unlock_files(s32);
extern void background_unlock_files(s32);
extern void sels_set_player_rob_motion(s16, s16, void *, void *, s32, const char * *, u32);
extern void av_load_init_archive_textures(void *, void *);
extern void car_init_common_textures(void *archive);
extern void sels_exit_machine_config(void *, void *, void *, void *, void *, void *);
extern void sels_free_custom_car_models(MachineParts *parts);
extern void SelMagCardCheckDisp(void);
#include "game/scene_models.h"
extern void archive_change_dir(void *);
extern void *mdlload_texture_list(void *);
extern s16 sels_get_car_chara_id(s16);
extern s16 sels_get_partner_chara_id(s16, s16);
extern s16 sels_get_partner_num(s16);
extern void SelMagCardDataDisp(void);
Rob sel_pilots[4];    /* the mode of each player */
extern u32 sels_get_time_left(void);
extern void av_load_free_texture_list(void *);
extern void SelMagCardBuyDisp(void);
extern void SelMagNameInputDisp(void);
extern void name_entry_init(void *main_manager, void *disp_manager, u8 port);
extern void name_entry_confirm(void);
extern s32 name_entry_update(void);
extern void name_entry_exit(void);
extern void SelChallengerStandbyDisp(void);
extern u8 link_stub_one(void);
Rob sel_partner_robs[4][2]; /* and the ones that come with it */
s32 sel_magcard_load_state;
#ifdef __MWERKS__
extern u8 link_stub_zero_c(void);
extern u8 link_is_state(int);
#else
extern int link_stub_zero_c(void);
extern int link_is_state(void);
#define link_is_state(records) (link_is_state)()
#endif
extern void SelChallengerWaitDisp(void);
extern void SelCautionDisp(void);
extern void SelCardAllDisp(void);
extern void memcard_forget_game_card(void);
u8 sel_challenger_standby_frames;
extern char *car_get_file_name(s16 car_type, char *name, s32 initialize);
extern s32 archive_load(void *);
extern void archive_set_enabled(u32);
extern void car_load(void *, void *);
extern void car_init_load_entry(s8, u8 *);
extern void car_load_array(u8 *, u8 *, s8);
extern void ArchiveSetCurrent(intptr_t);
extern void sels_clear_car_models(void *);
extern void ArchiveFreeARC(s32);
extern void sound_stream_fade(u32 flags, s32 frames);
extern int link_stub_zero_a(void);
extern void link_stub_noop(void);
u8 sel_challenger_standby_is_over;
extern int game_progress_is_diamond_cup_unlocked(void);
extern int game_progress_is_ax_cup_unlocked(int);
extern void sels_update_course_music(s16);
#include "game/pad_state.h"
extern const char *sels_wait_motion_names[];
#ifdef __MWERKS__
extern s16 car_map_move_cursor_nearest(s16, s16, s16, s16, SelCarMapCellEntry *, s16, s16);
extern s16 car_map_move_cursor(s16, s16, s16, SelCarMapCellEntry *, s16, s16);
#else
extern s32 car_map_move_cursor_nearest(s16, s32, s16, s16, SelCarMapCellEntry *, s16, s16);
extern s32 car_map_move_cursor(s16, s16, s16, SelCarMapCellEntry *, s16, s16);
#endif
extern void sels_start_rob_decide_motion(s16, s16, void *, void *, void *);
extern void sound_play_car_select_se(s32);
extern void * sels_get_rob_arc_path(s32, u32);
extern void av_file_change_dir(const char *);
extern char *car_get_tex_file_name(s16 car_type, char *name, u8 suffix, s32 initialize);
extern void game_set_machine_record(u8, MachineRecord *);
u32 sel_card_load_calc_arg;
s16 sel_time_attack_cursor;
extern void custom_memcard_init(void *, void *);
extern s32 custom_memcard_is_busy(void);
extern void custom_memcard_request_load(void *, s32);
SelPilotViewLoadState sel_pilot_view_load_states[4];
extern int custom_memcard_get_last_slot(void);
extern int memcard_get_result(void);
extern void custom_memcard_exit(void);
extern void load_update(void);
extern void pad_update(void);
extern void reset_exec(void);
extern s32 som_is_thread_running(void);
extern void av_frame_wait_draw_done(void);
extern u32 load_get_aram_cursor(void);
void *sel_cust_load_buffer;
s32 sel_cust_load_is_requested;
extern s32 memcard_get_probe_result(u32);
extern u32 memcard_has_succeeded(void);
extern void memcard_start_request(u8, u8, MemcardRequest *);
extern void load_game_progress_from_save(void);
u32 sel_game_data_loaded;
extern void SelMagCardSucceedDisp(void);
extern void SelSinglecheckDisp(u32 overwritten_value, f32 overwritten_float);
u8 sel_game_data_load_started;
SelAfterMemcardFlags sel_after_memcard_flags;

/* fzgx:begin sel_find_car_cell */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
s16 sel_find_car_cell(s16 *first, s16 *second, s16 third, u32 fourth) {
    return car_map_find_car(second, first, third, fourth, sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
}
/* fzgx:end sel_find_car_cell */

/* fzgx:begin _prolog */
static inline void sel_reset_players(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        race_select.players[i].car = -1;
        race_select.balance[i] = 50;
        sound_counter_set(50, i);
    }
}

void _prolog(void) {
    SelArcInfo info;
    RaceSelect *state;
    u32 heap;
    u32 size;
    s16 i;

    if (race_select.chosen_class_id != -1) {
        race_select.class_id = race_select.chosen_class_id;
    }
    state = &race_select;
    state->port = 0;
    state->flags &= ~0x200;
    if (!(state->flags & 0x40000000)) {
        state->flags |= 0x100;
    }
    if (load_open("vehicle/vehicle_sel.arc.lz", &info) == 0) {
        OSPanic(sel_str_file_sel, 0x298, "vehicle archive file is nothing");
    }
    sel_vehicle_archive_size = ((u32)load_get_size(&info) + 0x1F) & ~0x1F;
    load_close(&info);
    game_save_aram_cursors[0] = 0;
    game_save_aram_cursors[1] = 0;
    game_save_aram_cursors[2] = 0;
    game_save_aram_cursors[3] = 0;
    game_save_aram_cursors[4] = 0;
    game_save_aram_cursors[5] = 0;
    game_save_aram_cursors[6] = 0;
    game_save_aram_cursors[7] = 0;
    mem_util_set(sel_custom_car_records, 0, sizeof(sel_custom_car_records));
    sound_scene_begin();
    sel_screen_states = alloc_zeroed_from_heap(__OSCurrHeap, 0xC24, sel_str_file_sel, 0x2A9);
    sel_car_models = alloc_zeroed_from_heap(__OSCurrHeap, 41 * sizeof(SelCarEntry), sel_str_file_sel, 0x2AA);
    for (i = 0; i < 41; i++) {
        sel_car_models[i].archive_id = -1;
    }
    sel_light_buf = (void *)alloc_from_heap(__OSCurrHeap, light_calc_buf_size(32, 32, 64), sel_str_file_sel, 0x2AC);
    light_init_buf(sel_light_buf);
    sel_main_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), sel_str_file_sel, 0x2AD);
    event_init(sel_main_event_manager, 0x80);
    sel_draw_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), sel_str_file_sel, 0x2AE);
    event_init(sel_draw_event_manager, 0x80);
    camera_manager_create(sel_main_event_manager, sel_draw_event_manager);
    scene_models_load(1);
    if (state->flags & 0x40000000) {
        bitmap_create_heap(2);
        load_mode_bitmaps(mode_current);
        load_cancel_all();
        load_free_all_slots();
        load_queue_reset_aram_cursor();
        bitmap_cache_open(1, 0);
        bitmap_cache_open(2, 0);
        bitmap_cache_open(3, 0);
    } else if (state->flags & 0x02000000) {
        bitmap_load(0x9A);
        bitmap_load(0x9B);
        bitmap_load(0x30);
    } else {
        bitmap_create_heap(2);
        bitmap_load(0x9A);
        bitmap_load(0x9B);
        bitmap_load(0x9D);
        bitmap_load(0xA1);
        bitmap_load(0x9C);
        bitmap_load(0xA2);
        load_cancel_all();
        load_free_all_slots();
        load_queue_reset_aram_cursor();
        bitmap_cache_open(2, 1);
    }
    sprite_set_wide_anchor(0x140);
    if (!(state->flags & 0x02000000) && !(state->flags & 0x80000000)) {
        heap = alloc_switch_to_main_heap();
        size = OSCheckHeap(__OSCurrHeap) - 0x10000;
        sel_stream_buffer = (void *)alloc_from_heap(__OSCurrHeap, size, sel_str_file_sel, 0x2ED);
        load_queue_set_stream_buffer((uintptr_t)sel_stream_buffer, size);
        load_queue_set_aram_cursor((load_get_aram_end() & ~0x1F) - sel_vehicle_archive_size);
        load_queue_file("vehicle/vehicle_sel.arc.lz", 2);
        load_queue_call(sel_store_aram_cursor, game_save_aram_cursors);
        if (!(state->flags & 0x20)) {
            scene_models_preload(1);
            scene_models_preload(6);
            bitmap_preload(0x9A);
            bitmap_preload(0x9B);
            bitmap_preload(0xBA);
            bitmap_preload(0xA0);
        }
        load_queue_reset_stream_buffer();
        sel_stream_buffer_free_queued = 1;
        load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
        OSSetCurrentHeap(heap);
    }
    system_cursor.countdown = 0;
    system_cursor.selected = 13;
    screen_fade_set_alpha(0.0f);
    event_set_manager(sel_draw_event_manager);
    event_set("LightMain", (TaskCallback)LightMain, sel_light_buf, 2);
    race_select.show_button_guide = 1;
    race_select.screen_states = sel_screen_states;
    if (!(state->flags & 0x30)) {
        race_select.mode = -1;
    }
    state->flags &= ~0x08000000;
    state->flags &= ~0x04000000;
    state->flags &= ~0x01000000;
    state->flags &= ~0x00200000;
    state->flags &= ~0x00100000;
    state->flags &= ~0x00080000;
    state->flags &= ~0x80;
    state->flags &= ~0x40;
    if (state->flags & 0x40000000) {
        s16 mode;

        mode = 0x1A;
        if (state->flags & 0x2000) {
            mode = 0x16;
        }
        mode_next_submode = mode;
        for (i = 0; i < 4; i++) {
            race_select.balance[i] = 50;
            sound_counter_set(50, i);
        }
        race_select.mode = 9;
        race_select.player_num = 1;
        race_select.car_num = 30;
        race_select.class_id = 1;
        sel_reset_players();
        race_select.players[0].car = 6;
        race_select.cup = 6;
        race_select.index_in_cup = 0;
        race_select.course = sels_get_cup_course(6, 0);
        race_select.unread_set_one = 1;
        race_select.unread_set_zero = 0;
        sels_use_normal_car_map = 0;
        sel_car_map_col_num = 0x13;
        sel_car_map_row_num = 2;
        sel_fade_frames = 0xF;
    } else {
        mode_next_submode = 0xE;
        sel_car_map_col_num = 0x13;
        sel_car_map_row_num = 6;
        sel_fade_frames = 0xF;
        if (state->flags & 0x20) {
            mode_next_submode = 0xF;
        } else if (state->flags & 0x10) {
            mode_next_submode = 0x10;
        } else {
            race_select.screen_states->cursors[0].value = -1;
            sel_init_setting_cursor(&race_select);
        }
    }
    if ((state->flags & 0x40000000) || (state->flags & 0x02000000)) {
        state->flags |= 0x20000000;
    }
    race_select.player_bits = 0;
    race_select.player_bits |= 0x80000000 >> state->port;
    sel_max_car_num = car_count_available_as_rival() < 30 ? car_count_available_as_rival() : 30;
    rel_loader_mode_main = sel_main;
    rel_loader_mode_draw = sel_draw;
    rel_loader_submode_init = sel_submode_init;
    if (state->flags & 0x02000000) {
        s16 player = state->port;

        race_select.mode = 4;
        race_select.player_num = 1;
        race_select.car_num = 1;
        for (i = 0; i < 4; i++) {
            race_select.players[i].car = -1;
        }
        race_select.players[player].car = 6;
        race_select.players[player].color_bit = 1;
        race_select.balance[player] = 50;
        race_select.course = 1;
        race_select.cup = 1;
        race_select.index_in_cup = 0;
        sound_counter_set(50, player);
        sel_rob_lod_mask = 0x80000000;
        mode_next_submode = 0x12;
    }
    sels_save_screen_change_time();
    game_clear_machine_records();
    mem_util_set(&race_select.slide_flags, 0, 0xC);
    sel_is_slot_a_garage_loaded = sel_garage_loaded_flags[0] = 0;
}
/* fzgx:end _prolog */

/* fzgx:begin sel_main */
void sel_main(void) {
    RaceSelect *state;
    u8 *entry;
    s16 i;

    sel_update_slide();
    sel_half_size_views[0] = 0;
    if (race_select.time_left != 0xFFFFFFFF && race_select.time_stopped == 0) {
        race_select.time_left -= 1;
    }

    state = &race_select;
    if (((state->flags >> 11) & 1) == 0 && race_select.time_left <= 300) {
        if (race_select.time_left % 60 == 0 && race_select.time_left != 0 && fade_is_active() == 0) {
            sound_se_play(0xA9010C00);
        }
    }
    if (sel_next_screen == -1) {
        fade_is_active();
    }

    {
        int active;
        if ((race_select.slide_flags & 0x80000000) != 0 &&
            (race_select.slide_flags & 0x40000000) == 0 &&
            (state->flags & 0x8) == 0) {
            active = 1;
        } else {
            if (fade_is_active()) active = 1;
            else active = 0;
        }
        if (active == 0) {
            entry = (u8 *)race_select.screen_states + (s16)(mode_current_submode - 14) * 148;
            for (i = 0; i < 4; i++) {
                sels_update_player_wait(entry + 36);
                entry += 28;
            }
            if (mode_current_submode != 20) {
                if (fade_is_active() == 0) {
                    if ((state->flags & 0x8000000) != 0) {
                        if ((state->flags & 0x200000) != 0) {
                            story_progress.port = race_select.port;
                            story_progress.car = 6;
                            story_progress.return_submode = 134;
                            mode_next = 9;
                        } else if ((state->flags & 0x100000) != 0) {
                            mode_next = 3;
                        } else if ((state->flags & 0x80000) != 0) {
                            mode_next = 5;
                        } else if ((state->flags & 0x80) != 0) {
                            mode_next = 12;
                        } else if ((state->flags & 0x40) != 0) {
                            mode_next = 15;
                        } else {
                            mode_next = 2;
                        }
                    } else if ((state->flags & 0x4000000) != 0) {
                        mode_next = 10;
                    } else if ((state->flags & 0x1000000) != 0) {
                        mode_next = 9;
                    }
                }
                sound_stream_fade_update();
            }
        }
    }
}
/* fzgx:end sel_main */

/* fzgx:begin sel_draw */
void sel_draw(void) {
    event_set_manager(sel_main_event_manager);
    event_exec();
    timer_set_main_events_done();
    event_set_manager(sel_draw_event_manager);
    event_exec();
}
/* fzgx:end sel_draw */

/* fzgx:begin _epilog */
void _epilog(void) {
    u32 f;

    /* The `& (v | ~v)` identity is exact for u32 (v | ~v == 0xFFFFFFFF). Finding 388. */
    f = race_select.flags & (race_select.flags | ~race_select.flags);

    race_select.flags = f & 0xFFFFFFEF;
    race_select.flags = f & 0xFFFFFFCF;
    if (!(f & 0x80000000)) {
        sel_free_vehicle_archive(sel_car_models);
        sel_free_custom_car_parts(sel_custom_car_models, sel_player_custom_car_models);
    }

    alloc_free_to_heap(__OSCurrHeap, sel_screen_states, sel_str_file_sel, 0x424);
    alloc_free_to_heap(__OSCurrHeap, sel_car_models, sel_str_file_sel, 0x425);
    alloc_free_to_heap(__OSCurrHeap, sel_light_buf, sel_str_file_sel, 0x426);

    event_set_manager(sel_main_event_manager);
    event_exit();
    event_set_manager(sel_draw_event_manager);
    event_exit();
    camera_manager_destroy();
    load_queue_reset_stream_buffer();
    load_unlock_file("vehicle/vehicle_sel.arc.lz");

    if (mode_current != 1 || mode_current_submode != 0x10) {
        if (sound_streams != 0) {
            ADXT_SetOutVol(sound_streams->bgm, -999);
            ADXT_SetOutVol(sound_streams->voice, -999);
            ADXT_Stop(sound_streams->bgm);
            ADXT_Stop(sound_streams->voice);
        }
    }

    sound_scene_end();
    if (race_select.flags & 0x40000000) {
        bitmap_cache_close(3);
        bitmap_cache_close(2);
        bitmap_cache_close(1);
        load_free_mode_bitmaps(mode_current);
        bitmap_destroy_heap(2);
    } else {
        bitmap_cache_close(2);
        bitmap_free(0xa2);
        bitmap_free(0x9c);
        bitmap_free(0xa1);
        bitmap_free(0x9d);
        bitmap_free(0x9b);
        bitmap_free(0x9a);
        bitmap_free(0x95);
        bitmap_destroy_heap(2);
    }
    scene_models_free(1);
    if (mode_next == 2) {
        sel_setup_race();
    }
}
/* LOST CODE (docs/LOST_CODE.md): a helper shared with customize.c and profile.c is gone. Only its numbers are left.
   STRIPPED-FUNCTION STAND-IN, not original code. Layout stub for .rodata 0x4..0x30, which no function reads except
   the u32->f64 bias at 0x28 (sel_config_main). customize.c and profile.c start with the same run (there with 0.001 and
   0.01), so the three files most likely shared a static helper, whose body the link dropped. No function of any module,
   region or F-Zero AX (GFZJ8P Rev C) has this run. Dead-stripped here too (config/GFZE01/sel/strip_allow.txt). */
static void sel_stripped_rodata_screen(f32 *o, u32 *w, u32 i) {
    static const u32 zero[1] = { 0 };

    w[0] = zero[0];
    o[0] = 320.0f;
    o[1] = 240.0f;
    o[2] = 0.00001f;
    o[3] = 0.0001f;
    o[4] = 0.5f;
    o[5] = 480.0f;
    o[6] = 2.0f;
    o[7] = (f32)i;
}
/* fzgx:end _epilog */

/* fzgx:begin sel_setup_race */
#define PLAYER(i) race_select.players[i]

#define PLAYER_DATA_SIZE 0x81C0

void sel_setup_race(void) {
    u8 i;
    TitleSlotInfo slots[4];
    u32 car_count_or_course;
    u32 course;
    u32 count;
    s32 lap_count;
    s32 sel;
    u32 playerDataSize;
    s16 bit;
    s16 v;
    MachineRecord *pd;
    u8 loopIndex;
    u8 idx;

    idx = ax_get_course_index(race_select.course);
    course = race_select.course & 0xFF;
    switch (race_select.mode) {
    case 9:
    case 11:
        game_set_race_mode(6);
        break;
    case 0:
        game_set_race_mode(0);
        if (race_select.car_num > 4) {
            game_set_race_mode(6);
        }
        if (race_select.player_num < 2) {
            game_set_race_mode(3);
        }
        v = race_select.car_num;
        race_select.car_num = v < 1 ? 1 : (v > 4 ? 4 : v);
        v = race_select.player_num;
        race_select.player_num = v < 1 ? 1 : (v > 4 ? 4 : v);
        break;
    case 1:
        game_set_race_mode(1);
        course = race_select.cup & 0xFF;
        break;
    case 3:
        if (race_select.practice_lap_num == 0) {
            game_set_race_mode(3);
        } else {
            game_set_race_mode(6);
            game_set_start_flags(0x4000010);
        }
        game_clear_start_flags(0x20000);
        break;
    default:
        game_set_race_mode(2);
        break;
    }

    car_count_or_course = race_select.car_num & 0xFF;
    count = race_select.player_num & 0xFF;
    if (race_select.flags & 0x40000000) {
        u8 n = sel_ax_course_lap_counts[idx][0];
        game_init_race_state(0, n, n, course, 10, car_count_or_course, 0);
    } else {
        lap_count = 3;
        if (race_select.mode == 0) {
            lap_count = race_select.vs_lap_num;
            if (race_select.cpu_on == 1) {
                car_count_or_course = 4;
            }
            camera_set_2p_split_type(race_select.split_type != 0);
            sel = 4;
            if (race_select.layout_3p == 0) {
                sel = 3;
            }
            camera_set_3p_layout(sel);
            if (race_select.handicap_on == 1) {
                game_set_start_flags(0x20000);
            } else {
                game_clear_start_flags(0x20000);
            }
            if (race_select.vs_restore_on == 1) {
                game_set_start_flags(0x8000);
            } else {
                game_clear_start_flags(0x8000);
            }
        } else if (race_select.mode == 3) {
            lap_count = race_select.practice_lap_num;
            car_count_or_course = (race_select.cpu_num + race_select.player_num) & 0xFF;
            if (race_select.practice_restore_on == 1) {
                game_set_start_flags(0x8000);
            } else {
                game_clear_start_flags(0x8000);
            }
        }
        game_init_race_state(0, lap_count & 0xFF, 1, course, 1, car_count_or_course, 0);
    }

    if (race_select.flags & 0x40000000) {
        for (bit = 0; bit <= 3; bit++) {
            if (PLAYER(0).color_bit & (1 << bit)) {
                break;
            }
        }
        playerDataSize = PLAYER_DATA_SIZE;
        for (i = 0; (loopIndex = i, (s32)loopIndex < 1); i++) {
            u32 n = i;
            s8 car = PLAYER(i).car;
            if (car > 40) {
                pd = &game_get_machine_records_ptr()[n];
                if (!(pd->flags & 0x40000000)) {
                    car = pd->car;
                } else {
                    car = loopIndex + 50;
                }
            }
            slots[n].car = car;
            slots[n].color = PLAYER(i).color_bit;
            slots[n].part_count = game_get_machine_records_ptr()[n].entrant.part_count;
            slots[n].emblem_count = game_get_machine_records_ptr()[n].entrant.emblem_count;
            slots[n].balance = race_select.balance[n];
            mem_util_copy(slots[n].name, "AV   ", 5);
        }
        game_set_player_entrants(1, slots);
    } else {
        for (i = 0; i < 4U; i++) {
            u8 n = i;
            u32 index = i;
            s16 value;
            if (PLAYER(i).car > 40) {
                pd = &game_get_machine_records_ptr()[index];
                PLAYER(i).car = n + 50;
                if (!(pd->flags & 0x40000000)) {
                    PLAYER(i).car = pd->car;
                }
            }
            value = PLAYER(i).car;
            slots[index].car = value;
            slots[index].color = PLAYER(i).color_bit;
            slots[index].balance = race_select.balance[index];
            slots[index].part_count = game_get_machine_records_ptr()[index].entrant.part_count;
            slots[index].emblem_count = game_get_machine_records_ptr()[index].entrant.emblem_count;
            slots[index].cleared_byte = 0;
            slots[index].cleared_lead_byte = 0;
            mem_util_copy(slots[index].name, "AV   ", 5);
        }
        game_set_player_entrants(count, slots);
    }

    if (race_select.flags & 0x40000000) {
        const RepMemcardWindow *w;
        car_count_or_course = idx;
        w = &sel_ax_course_window_specs[car_count_or_course].windows[2];
        game_set_time_limits(w->start_seconds, (u16)(w->lap_seconds + w->decrease_seconds), w->gate1_seconds, w->gate2_seconds, w->gate3_seconds, w->decrease_seconds);
        game_set_target_time(sel_ax_course_target_times[car_count_or_course]);
        game_set_booster_point_params(sel_ax_course_booster_params[car_count_or_course].booster_point_min, sel_ax_course_booster_params[car_count_or_course].booster_point_step);
        game_set_pilot_point_rate_level(idx);
        game_set_max_speed_point_min(sel_ax_course_speed_minimums[car_count_or_course]);
    }
}
/* fzgx:end sel_setup_race */

/* fzgx:begin sel_mode_init */
void sel_mode_init(void) {
    u8 *audio;
    u32 flags;
    RaceSelectScreen *screen;
    s16 result;
    s16 value;
    s16 previous;

    event_set_manager(sel_draw_event_manager);
    sel_disp_event = (event_set("SelModeDisp", (TaskCallback)SelModeDisp, 0, 8));
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    audio = ((u8 *)sound_streams);
    sel_screen_frame_counter = 0;
    if (audio != 0) {
        if (*(u32 *)audio == 0) {
            sound_streams->bgm = ADXT_Create(2, audio + 0x10, 0x25124);
        }
        if (sound_streams->voice == 0) {
            sound_streams->voice = ADXT_Create(2, sound_streams->voice_work, 0x25124);
        }
        sound_bgm_play_new(sound_streams->bgm, 45);
    }
    flags = race_select.flags;
    race_select.flags = flags & 0xFFBFFFFF;
    if (0x40000000 & flags) {
        screen = &race_select.screen_states[mode_current_submode - 14];
        value = screen->cursors[0].value;
        if (value < 9) {
            result = 9;
        } else {
            result = 10;
            if (value <= 10) result = value;
        }
        screen->cursors[0].value = result;
    } else {
        screen = &race_select.screen_states[mode_current_submode - 14];
        if (screen->cursors[0].value < 0 || screen->cursors[0].value > 8) {
            screen->cursors[0].value = 1;
            switch (mode_prev) {
            case 12: screen->cursors[0].value = 7; break;
            case 15: screen->cursors[0].value = 8; break;
            case 3: screen->cursors[0].value = 6; break;
            case 5: screen->cursors[0].value = 5; break;
            case 9: screen->cursors[0].value = 4; break;
            }
        }
    }
    sel_next_screen = (-1);
    race_select.mode = -1;
    race_select.show_button_guide = 1;
    sels_set_time_limit(360);
    previous = race_select.prev_mode;
    race_select.flags &= 0xFFFFFFFB;
    if (previous != -1) {
        race_select.screen_states[mode_current_submode - 14].cursors[0].value = previous;
    }
}
/* fzgx:end sel_mode_init */

/* fzgx:begin sel_mode_main */
#include "game/pad.h"

#define SCAN_PLAYERS(i, sound)                                                         \
    for (i = 0; i < 4; i++) {                                                       \
        if (pad_status[i].err == -1) {                                         \
            continue;                                                               \
        }                                                                           \
        if (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31) == 0) {           \
            continue;                                                               \
        }                                                                           \
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 9)) {                                     \
            delta--;                                                                \
        }                                                                           \
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 8)) {                                     \
            delta++;                                                                \
        }                                                                           \
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 8)) {                                     \
            sels_set_player_decision(i, sound, 1);                                               \
        } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 9)) {                              \
            sels_set_player_decision(i, sound, 0);                                               \
        }                                                                           \
    }

static inline void sel_go_to_course_screen(void) {
    sel_next_screen = (0xF);
    sels_save_screen_change_time();
    fade_begin(0, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sound_se_play(0xA9010100);
}

#define MAY_CANCEL() (!(menu->flags & 0x40000000) || (menu->flags & 0x4000))

#define MAY_CANCEL_G() (!(race_select.flags & 0x40000000) || (race_select.flags & 0x4000))

static inline s32 sel_is_input_blocked(void) {
    u32 flags = race_select.slide_flags;
    if ((flags & 0x80000000) && !(flags & 0x40000000) && !(race_select.flags & 8)) {
        return 1;
    }
    if (fade_is_active() != 0) {
        return 1;
    }
    return 0;
}

void sel_mode_main(void) {
    s16 delta;
    s16 i;
    s16 player_idx;
    s16 player_index;
    RaceSelect *menu;
    s16 step;
    s32 v;
    s32 mode;

    step = sel_get_screen_step( &race_select, mode_current_submode);
    if (sel_next_screen == -1) {
        fade_is_active();
    }
    if (sel_is_input_blocked()) {
        return;
    }
    if ((sel_next_screen) != -1) {
        v = sel_next_screen;
        sel_next_screen = (-1);
        mode_next_submode = v;
        return;
    }
    menu = &race_select;
    mode = menu->mode;
    if (mode == -1) {
        sel_update_mode_menu( (RaceSelect *)(menu));
        return;
    }
    delta = 0;
    switch (menu->mode) {
    case 0:
        if (menu->flags & 0x200) {
            switch (step) {
            case 0:
                sel_update_class_menu( (RaceSelect *)(menu));
                SCAN_PLAYERS(i, 2);
                if (delta > 0) {
                    sel_advance_screen_step( &race_select, mode_current_submode);
                    sound_se_play(0xA9010100);
                }
                if (delta < 0 && MAY_CANCEL()) {
                    race_select.mode = -1;
                    sound_se_play(0xA9010200);
                }
                break;
            case 1:
                sel_update_player_num_menu( (SelPlayerNumMenu *)(RaceSelect *)(menu));
                SCAN_PLAYERS(i, 3);
                if (delta > 0) {
                    sel_advance_screen_step( &race_select, mode_current_submode);
                    sound_se_play(0xA9010100);
                }
                if (delta < 0 && MAY_CANCEL()) {
                    sel_rewind_screen_step( &race_select, mode_current_submode);
                    sound_se_play(0xA9010200);
                }
                break;
            case 2:
                sel_update_car_num_menu(menu);
                SCAN_PLAYERS(i, 4);
                if (delta > 0) {
                    sel_go_to_course_screen();
                    race_select.show_button_guide = 0;
                }
                if (delta < 0 && MAY_CANCEL()) {
                    sel_rewind_screen_step( &race_select, mode_current_submode);
                    sound_se_play(0xA9010200);
                }
                break;
            }
        } else {
            switch (step) {
            case 0:
                sel_update_player_num_menu( (SelPlayerNumMenu *)(RaceSelect *)(menu));
                SCAN_PLAYERS(i, 3);
                if (delta > 0) {
                    sel_go_to_course_screen();
                    race_select.show_button_guide = 0;
                }
                if (delta < 0 || ((s16)sel_count_controllers()) < 2) {
                    if (MAY_CANCEL()) {
                        race_select.mode = -1;
                        sound_se_play(0xA9010200);
                        sel_start_slide(1, 0, 0x1E, 9);
                    }
                }
                break;
            }
        }
        break;
    case 1:
    case 11:
        switch (step) {
        case 0:
            sel_update_class_menu( &race_select);
            SCAN_PLAYERS(player_idx, 2);
            if (delta > 0) {
                sel_go_to_course_screen();
                race_select.show_button_guide = 0;
                if (race_select.mode == 1) {
                    race_select.flags |= 0x400000;
                }
            }
            if (delta < 0 && MAY_CANCEL_G()) {
                race_select.mode = -1;
                sound_se_play(0xA9010200);
                sel_start_slide(1, 0, 0x1E, 5);
            }
            break;
        }
        break;
    case 2:
        switch (step) {
        case 0:
            race_select.setting_cursor = sel_update_time_attack_menu(menu);
            SCAN_PLAYERS(player_index, 3);
            if (delta > 0) {
                if (race_select.setting_cursor == 1) {
                    race_select.flags |= 4;
                }
                sel_go_to_course_screen();
                race_select.show_button_guide = 0;
            }
            if (delta < 0 && MAY_CANCEL_G()) {
                race_select.mode = -1;
                sound_se_play(0xA9010200);
                sel_start_slide(1, 0, 0x1E, 0x11);
            }
            break;
        }
        break;
    }
}
/* fzgx:end sel_mode_main */

/* fzgx:begin sel_mode_exit */
void sel_mode_exit(void) {
    RaceSelect *state;

    if (sel_disp_event != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
    state = &race_select;
    sel_apply_mode_settings(state);
    sel_wait_for_loads();
    state->prev_mode = state->mode;
}
s32 sel_course_resets_mode = 0;
s16 sel_course_pending_step = 0;
/* fzgx:end sel_mode_exit */

/* fzgx:begin sel_course_init */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_course_init(void) {

    RaceSelect *st;
    RaceSelect *st2;
    s32 v;

    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelCourseDisp", (TaskCallback)SelCourseDisp, 0, 8);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
#if VERSION != VERSION_JPN
    if (race_select.mode == 2 || race_select.mode == 10) {
        ghost_clear_race_ghosts();
    }
#endif
    st = &race_select;
    if (st->flags & 0x40000000) {
        st->cup = 6;
    } else {
        while (!sel_is_cup_available(st->cup)) {
            v = st->cup + 1;
            st->cup = v > 10 ? 0 : (v < 0 ? 10 : v);
        }
    }
    st2 = &race_select;
    if (st2->cup == 5) {
        while ((st2->index_in_cup == 5 && !game_progress_is_course_owned(0)) ||
               (st2->index_in_cup != 5 && !game_progress_is_course_owned(st2->index_in_cup + 1))) {
            v = st2->index_in_cup + 1;
            st2->index_in_cup = v > 5 ? 0 : (v < 0 ? 5 : v);
        }
    }
    if (st->flags & 0x40000000) {
        st2->cup = 6;
    }
    sel_validate_course_cursor(&race_select);
    if (race_select.mode != 1) {
        load_queue_reset_aram_cursor();
        bitmap_cache_open(3, 0);
    }
    sel_next_screen = -1;
    sels_set_time_limit(0x2D0);
    race_select.screen_states->opponent_waiting = 0;
    sel_course_decide_frames = 0;
    sel_course_flash_timer = 0;
    sel_course_enlarge_timer = 0;
    race_select.screen_states->se_played = 0;
    race_select.show_button_guide = 1;
    sel_secret_course_music = 0;
    sels_music_0_on = 0;
    sels_music_1_on = 0;
    sel_course_secret_armed = 1;
    sound_bgm_play_new(sound_streams->bgm, 0x2D);
    sel_course_pending_step = 0;
}
/* fzgx:end sel_course_init */

/* fzgx:begin sel_course_main */
#include "game/pad.h"
#include "game/rand.h"

void sel_course_main(void) {
    u32 flags;
    s16 ret;
    s16 count;
    s32 list_ready;
    RaceSelect *sel;
    s16 i;
    s16 t;
    u32 v;
    s16 decided_cup_index;
    s16 decided_course_in_cup;
    s16 cup_index;
    s16 course_in_cup;
    s32 old;
    s32 is_blocked;
    u32 lab_v;

    ret = sel_get_screen_step( &race_select, mode_current_submode);
    count = 0;
    if (sel_next_screen == -1) {
        fade_is_active();
    }
    lab_v = race_select.slide_flags;
    if (((lab_v & 0x80000000) != 0) &&
        ((lab_v & 0x40000000) == 0) &&
        ((race_select.flags & 0x8) == 0)) {
        is_blocked = 1;
    } else {
        if (fade_is_active() != 0) {
            is_blocked = 1;
        } else {
            is_blocked = 0;
        }
    }
    if (is_blocked != 0) {
        return;
    }
    if (memcard_get_busy_slots() != 0) {
        return;
    }
    old = sel_next_screen;
    if (old != -1) {
        sel_next_screen = -1;
        mode_next_submode = old;
        return;
    }
    if (((2) == race_select.mode) || race_select.mode == 10) {
        old = (ghost_update_list_load() == 0);
        list_ready = old;
    } else {
        list_ready = 1;
    }
    sel = &race_select;
    if ((sel->flags & 0x40000000) != 0 && list_ready != 0) {
        if ((sel->flags & 0x200) != 0) {
            switch (ret) {
            case 0:
                if (sels_is_time_over() == 0) {
                    sel_update_cup_menu( &race_select);
                }
                for (i = 0; i < 4; i++) {
                    if (((-1) != pad_status[i].err) &&
                        (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) != 0) {
                        if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                            count--;
                        }
                        if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                            count++;
                        }
                        if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                            sels_set_player_decision(i, 5, 1);
                        } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                            sels_set_player_decision(i, 5, 0);
                        }
                    }
                }
                if (count > 0) {
                    sel_advance_screen_step( &race_select, mode_current_submode);
                    sel_validate_course_cursor(&race_select);
                    sound_se_play(0xA9010100);
                }
                if (count < 0 &&
                    ((sel->flags & 0x40000000) == 0 || (sel->flags & 0x4000) != 0)) {
                    sel_next_screen = 14;
                    t = sel_get_screen_step( &race_select, 14);
                    if (t == 0) {
                        sel_course_resets_mode = 1;
                    }
                    sels_save_screen_change_time();
                    fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                    sel_screen_frame_counter = 0;
                    sound_se_play(0xA9010200);
                    sel_reset_screen_state( &race_select, sel_next_screen);
                }
                break;
            case 1:
                if (sel_course_flash_timer > 1) {
                    sel_course_flash_timer -= 1;
                }
                if (sel_course_enlarge_timer > 1) {
                    sel_course_enlarge_timer -= 1;
                }
                if (sel_course_decide_frames != 0) {
                    u16 c = sel_course_decide_frames;
                    c--;
                    sel_course_decide_frames = c;
                    if (c == 0xb3) {
                        if (race_select.course != 0x24) {
                            sel_secret_course_music = 0;
                        } else if (sel_secret_course_music != 0) {
                            sound_se_play(0xA9000400);
                        }
                        sel_course_secret_armed = 0;
                    }
                    if (sel_course_decide_frames == 0xaa) {
                        sels_find_cup_course(race_select.course, &decided_cup_index, &decided_course_in_cup);
                        sound_play_course_select_se(decided_course_in_cup);
                    }
                    if (sel_course_decide_frames == 1) {
                        sel_next_screen = 16;
                        sels_save_screen_change_time();
                        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                        sel_screen_frame_counter = 0;
                    }
                } else {
                    if (sels_is_time_over() == 0) {
                        sel_update_course_menu( &race_select);
                    }
                    for (i = 0; i < 4; i++) {
                        if (((-1) != pad_status[i].err) &&
                            (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) != 0) {
                            if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                count--;
                            }
                            if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                                count++;
                            }
                            if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                                sels_set_player_decision(i, 6, 1);
                            } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                sels_set_player_decision(i, 6, 0);
                            }
                        }
                    }
                    if (count > 0) {
                        if (race_select.screen_states->se_played == 0) {
                            sound_se_play(0xA9010100);
                            race_select.screen_states->se_played = 1;
                        }
                        sels_set_time_limit(0);
                        if ((u8)link_is_off() != 0 || (u8)link_stub_zero_b() == 0) {
                            if (sel_course_enlarge_timer == 1) {
                                stage_load_select(race_select.course);
                                sel_course_decide_frames = 180;
                            }
                        }
                        if (sel_course_enlarge_timer == 0) {
                            if (race_select.mode != 2 && race_select.mode != 10) {
                                sel_course_enlarge_timer = 60;
                            } else {
                                sel_course_enlarge_timer = 1;
                            }
                        }
                        if (sel_course_flash_timer == 0) {
                            sel_course_flash_timer = 20;
                        }
                        if (PAD_BIT(pad_buttons[0].pressed.buttons, 12) != 0 &&
                            sel_course_secret_armed != 0 &&
                            (pad_buttons[1].held.buttons & 0xb) == 0xb &&
                            ((pad_buttons[1].held.buttons >> 2) & 1) == 0) {
                            sel_course_secret_armed = 0;
                            sel_secret_course_music = 1;
                        }
                        race_select.show_button_guide = 0;
                    }
                    if (count < 0 &&
                        ((sel->flags & 0x40000000) == 0 || (sel->flags & 0x4000) != 0)) {
                        sel_rewind_screen_step( &race_select, mode_current_submode);
                        if (race_select.screen_states->se_played == 0) {
                            sound_se_play(0xA9010200);
                            race_select.screen_states->se_played = 1;
                        }
                    }
                }
                break;
            }
        } else {
            if (sel_course_flash_timer > 1) {
                sel_course_flash_timer -= 1;
            }
            if (sel_course_enlarge_timer > 1) {
                sel_course_enlarge_timer -= 1;
            }
            if (sel_course_decide_frames != 0) {
                u16 c = sel_course_decide_frames;
                c--;
                sel_course_decide_frames = c;
                if (c == 0xb3) {
                    if (race_select.course != 0x24) {
                        sel_secret_course_music = 0;
                    } else if (sel_secret_course_music != 0) {
                        sound_se_play(0xA9000400);
                    }
                    sel_course_secret_armed = 0;
                }
                if (sel_course_decide_frames == 0xaa) {
                    sels_find_cup_course(race_select.course, &cup_index, &course_in_cup);
                    sound_play_course_select_se(course_in_cup);
                }
                if (sel_course_decide_frames == 1) {
                    sel_next_screen = 16;
                    sels_save_screen_change_time();
                    fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                    sel_screen_frame_counter = 0;
                }
            } else {
                if (sels_is_time_over() == 0) {
                    sel_update_course_menu( &race_select);
                }
                for (i = 0; i < 4; i++) {
                    if (((-1) != pad_status[i].err) &&
                        (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) != 0) {
                        if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                            count--;
                        }
                        if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                            count++;
                        }
                        if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                            sels_set_player_decision(i, 6, 1);
                        } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                            sels_set_player_decision(i, 6, 0);
                        }
                    }
                }
                if (count > 0) {
                    sels_set_time_limit(0);
                    if ((u8)link_is_off() != 0 || (u8)link_stub_zero_b() == 0) {
                        if (sel_course_enlarge_timer == 1) {
                            stage_load_select(race_select.course);
                            sel_course_decide_frames = 180;
                        }
                    }
                    if (race_select.screen_states->se_played == 0) {
                        sound_se_play(0xA9010100);
                        race_select.screen_states->se_played = 1;
                    }
                    if (sel_course_enlarge_timer == 0) {
                        if (race_select.mode != 2 && race_select.mode != 10) {
                            sel_course_enlarge_timer = 60;
                        } else {
                            sel_course_enlarge_timer = 1;
                        }
                    }
                    if (sel_course_flash_timer == 0) {
                        sel_course_flash_timer = 20;
                    }
                    if (PAD_BIT(pad_buttons[0].pressed.buttons, 12) != 0 &&
                        sel_course_secret_armed != 0 &&
                        (pad_buttons[1].held.buttons & 0xb) == 0xb &&
                        ((pad_buttons[1].held.buttons >> 2) & 1) == 0) {
                        sel_course_secret_armed = 0;
                        sel_secret_course_music = 1;
                    }
                    race_select.show_button_guide = 0;
                }
                if (count < 0 &&
                    ((sel->flags & 0x40000000) == 0 || (sel->flags & 0x4000) != 0)) {
                    sel_rewind_screen_step( &race_select, mode_current_submode);
                    if (race_select.screen_states->se_played == 0) {
                        sound_se_play(0xA9010200);
                        race_select.screen_states->se_played = 1;
                    }
                    sels_set_time_limit(0);
                }
            }
        }
    } else {
        if (list_ready != 0) {
            if (race_select.mode == 1) {
                switch (ret) {
                case 0:
                    sel_update_cup_menu( &race_select);
                    for (i = 0; i < 4; i++) {
                        if (((-1) != pad_status[i].err) &&
                            (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) != 0) {
                            if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                count--;
                            }
                            if (PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) {
                                count = (count + 1);
                            }
                            if (PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) {
                                sels_set_player_decision(i, 5, 1);
                                sels_save_screen_change_time();
                            } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                sels_set_player_decision(i, 5, 0);
                                sels_save_screen_change_time();
                            }
                        }
                    }
                    if (count > 0) {
                        t = sel_get_inserted_card_mask();
                        v = sel->flags;
                        sel_cards_to_load = t;
                        sel_seen_card_mask = t;
                        if ((v & 0x400) != 0 && t != 0) {
                            sel_next_screen = 20;
                        } else {
                            sel_cards_to_load = 0;
                            sel_seen_card_mask = 0;
                            sel_next_screen = 16;
                        }
                        sel_validate_course_cursor(&race_select);
                        sound_se_play(0xA9010100);
                        race_select.show_button_guide = 0;
                    }
                    if (count < 0 &&
                        ((sel->flags & 0x40000000) == 0 || (sel->flags & 0x4000) != 0)) {
                        v = sel->flags;
                        sel_next_screen = 14;
                        sel->flags &= 0xffffffefU;
                        sel->flags &= 0xffffffcfU;
                        t = sel_get_screen_step( &race_select, 14);
                        if (t == 0) {
                            sel_course_resets_mode = 1;
                        }
                        sound_se_play(0xA9010200);
                        sel_reset_screen_state( &race_select, sel_next_screen);
                    }
                    if (count != 0) {
                        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                        sel_screen_frame_counter = 0;
                    }
                    break;
                }
            } else {
                switch (ret) {
                case 0:
                    sel_update_cup_menu( &race_select);
                    for (i = 0; i < 4; i++) {
                        if (((-1) != pad_status[i].err) &&
                            (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) != 0) {
                            if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                count--;
                            }
                            if (PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) {
                                count = (count + 1);
                            }
                            if (PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) {
                                sels_set_player_decision(i, 5, 1);
                            } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                sels_set_player_decision(i, 5, 0);
                            }
                        }
                    }
                    if (count > 0) {
                        sel_course_pending_step = 1;
                        sound_se_play(0xA9010100);
                        stage_preload_select(0);
                        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                        sel_screen_frame_counter = 0;
                        return;
                    }
                    if (sel_course_pending_step > 0) {
                        fade_begin(1, sel_fade_frames, sel_draw_event_manager);
                        v = sel->flags;
                        sel_screen_frame_counter = 0;
                        sel_course_pending_step = 0;
                        if ((v & 0x4) != 0) {
                            sel_next_screen = 33;
                            sels_save_screen_change_time();
                            fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                            sel_screen_frame_counter = 0;
                            sels_set_time_limit(0);
                        } else {
                            sel_advance_screen_step( &race_select, mode_current_submode);
                            sel_validate_course_cursor(&race_select);
                        }
                    }
                    if (count < 0 &&
                        (((flags = sel->flags) & 0x40000000) == 0 || (flags & 0x4000) != 0)
#if VERSION != VERSION_JPN
                        && (flags & 0x20) == 0
#endif
                    ) {
                        v = sel->flags;
                        sel_next_screen = 14;
                        sel->flags &= 0xffffffefU;
                        sel->flags &= 0xffffffcfU;
                        t = sel_get_screen_step( &race_select, 14);
                        if (t == 0) {
                            sel_course_resets_mode = 1;
                        }
                        sels_save_screen_change_time();
                        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                        sel_screen_frame_counter = 0;
                        sound_se_play(0xA9010200);
                        sel_reset_screen_state( &race_select, sel_next_screen);
                    }
                    break;
                case 1:
                    if (((2) == race_select.mode) && PAD_BIT(pad_buttons[0].pressed.buttons, 11) != 0) {
                        ghost_start_list_load();
                    } else {
                        sel_update_course_menu( &race_select);
                        for (i = 0; i < 4; i++) {
                            if (((-1) != pad_status[i].err) &&
                                (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) != 0) {
                                if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                    count--;
                                }
                                if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                                    count++;
                                }
                                if ((PAD_BIT(pad_buttons[i].pressed.buttons, 8) != 0) || sels_is_time_over() != 0) {
                                    sels_set_player_decision(i, 6, 1);
                                } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) != 0) {
                                    sels_set_player_decision(i, 6, 0);
                                }
                            }
                        }
                        if (count > 0) {
                            t = sel_get_inserted_card_mask();
                            v = sel->flags;
                            sel_cards_to_load = t;
                            sel_seen_card_mask = t;
                            if ((v & 0x400) != 0 && t != 0) {
                                sel_next_screen = 20;
                            } else {
                                sel_cards_to_load = 0;
                                sel_seen_card_mask = 0;
                                sel_next_screen = 16;
                            }
                            sels_save_screen_change_time();
                            fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                            sel_screen_frame_counter = 0;
                            sound_se_play(0xA9010100);
                            sels_set_time_limit(0);
                            race_select.show_button_guide = 0;
                        }
                        if (count < 0 &&
                            ((sel->flags & 0x40000000) == 0 || (sel->flags & 0x4000) != 0)) {
                            sel_course_pending_step = -1;
                            fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                            sel_screen_frame_counter = 0;
                            sound_se_play(0xA9010200);
                            return;
                        }
                        if (sel_course_pending_step < 0) {
                            fade_begin(1, sel_fade_frames, sel_draw_event_manager);
                            sel_screen_frame_counter = 0;
                            sel_course_pending_step = 0;
                            sel_rewind_screen_step( &race_select, mode_current_submode);
                            load_queue_reset_aram_cursor();
                            bitmap_cache_close(3);
                            bitmap_cache_open(3, 0);
                        }
                    }
                    break;
                }
            }
        }
    }
    if (list_ready == 0) {
        mode_next_submode = -1;
    }
}

/* fzgx:end sel_course_main */

/* fzgx:begin sel_course_exit */
void sel_course_exit(void) {
    if (sel_course_resets_mode == 1) {
        sel_course_resets_mode = 0;
        race_select.mode = -1;
    }
    if (race_select.mode != 1) {
        bitmap_cache_close(3);
    }
    sel_wait_for_loads();
    ghost_store_selected();
    if (sel_disp_event != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
    {
        RaceSelect *state = &race_select;
        if (!(state->flags & 0x80000000)) {
            stage_unload_select();
        }
        sel_course_exit_hook(&race_select);
        if (state->flags & 0x40000000) {
            race_select.players[0].car = 6;
        }
    }
}
/* fzgx:end sel_course_exit */

/* fzgx:begin sel_machine_init */
void sel_machine_init(void) {
RaceSelect *g;
RaceSelectPlayer *player;
s16 j;
s16 i;
s16 count;
s16 mode;
s64 result;
count = 4;
bitmap_free(159);
g = &race_select;
if (!(g->flags & 0x80000000) && mode_prev_submode != 20) {
sel_load_vehicle_archive(sel_car_models);
}
if (mode_prev_submode != 20 && mode_prev_submode != 16) {
for (j = 0; j < 4; j++) {
mem_util_set(&game_get_machine_records_ptr()[j], 0, sizeof(MachineRecord));
sels_clear_player_state(&race_select.screen_states[mode_current_submode - 14].player_states[j]);
}
for (i = 0; i < 9; i++) {
mem_util_set(&sel_custom_car_records[i], 0, sizeof(MachineRecord));
}
sel_garage_loaded_flags[0] = 0;
sel_is_slot_a_garage_loaded = 0;
}
if (!sel_is_slot_a_garage_loaded) {
for (i = 41; i <= 44; i++) {
mem_util_set(&sel_custom_car_records[i - 41], 0, sizeof(MachineRecord));
}
}
if (!sel_garage_loaded_flags[0]) {
for (i = 45; i <= 48; i++) {
mem_util_set(&sel_custom_car_records[i - 41], 0, sizeof(MachineRecord));
}
}
sel_car_map_col_num = (19);
sel_car_map_row_num = (6);
if (g->flags & 0x40000000) {
if (sels_use_normal_car_map == 0) {
sel_car_map_col_num = (19);
sel_car_map_row_num = (2);
car_map_init_sel(sel_car_map_ids, 38, (*(u8 (*)[0x3A4])&sel_car_map), 2, 19);
} else {
car_map_init_sel(sel_car_map_cars, 114, (*(u8 (*)[0x3A4])&sel_car_map), 6, 19);
}
} else {
car_map_init_sel(sel_car_map_cars, 114, (*(u8 (*)[0x3A4])&sel_car_map), 6, 19);
}
sel_init_magcard_car_record();
sel_unlock_magcard_car_cell();
sel_init_custom_car_cells();
sel_show_player_custom_car_cells();
sels_set_machine_records(sel_custom_car_records );
for (i = 0; i < 4; i++) {
sel_machine_config_rob_events[i] = -1;
for (j = 0; j < 2; j++) {
sel_machine_config_partner_events[i][j] = -1;
}
}
{
u32 table[5] = {0x80000000, 0x80000000, 0x40000000, 0x20000000, 0x20000000};
mode = race_select.player_num;
sel_rob_lod_mask = table[mode];
}
if (mode == 0) {
g->flags |= 0x08000000;
race_select.players[0].car = -1;
race_select.players[1].car = -1;
race_select.players[2].car = -1;
race_select.players[3].car = -1;
player = &race_select.players[race_select.port];
player->car = 6;
} else {
sel_init_player_cars();
}
if (g->flags & 0x20000000) {
count = 1;
}
if (!(g->flags & 0x80000000)) {
if (mode_prev_submode != 20) {
sels_init_views(sel_car_map_view, 1, screen_get_fb_width(), 480);
if ((g->flags & 0x40000000) && sels_use_normal_car_map == 0) {
sels_init_views(sel_car_views, count, screen_get_fb_width(), 480);
if (g->flags & 0x1000) {
sels_init_views(sel_rob_views, count, screen_get_fb_width(), 480);
} else {
sels_init_views(sel_rob_views, count, screen_get_fb_width() >> 1, 240);
}
} else {
sels_init_views(sel_car_views, count, screen_get_fb_width() >> 1, 240);
if (!(g->flags & 0x100)) {
sels_init_views(sel_rob_views, count, screen_get_fb_width() >> 1, 240);
}
}
if (g->flags & 0x100) {
bitmap_load(160);
}
}
sel_load_custom_car_parts(sel_custom_car_models, sel_player_custom_car_models);
}
event_set_manager(sel_draw_event_manager);
if (sel_disp_event == -1) {
sel_disp_event = event_set("SelCarMapDisp", (TaskCallback)SelCarMapDisp, 0, 8);
}
fade_begin(1, sel_fade_frames, sel_draw_event_manager);
sel_screen_frame_counter = 0;
sel_next_screen = (-1);
sel_changes_car_map = -1;
sel_machine_leave_timer = 90;
if (mode_prev_submode != 16) {
sels_set_time_limit(720);
}
race_select.screen_states->opponent_waiting = 0;
if (memcard_get_game_card_serial( (s64 *)(Result *)(&result)) == 1) {
sound_se_play(0xa9122600);
}
race_select.show_button_guide = 1;
if (g->flags & 0x40000000) {
sels_clear_emb_projections();
sels_clear_emblem_car_models();
for (i = 4; i < 8; i++) {
if (sel_custom_car_records[i].entrant.emblem_count) {
sel_setup_emblem_projection(i, sel_custom_car_records, sel_custom_car_lod);
}
}
}
sels_clear_emb_projections();
sels_clear_emblem_car_models();
for (i = 0; i < 8; i++) {
if (sel_custom_car_records[i].entrant.emblem_count) {
if (PPC_RLWNM(sel_custom_car_records[i].flags, 2, 31, 31)) {
sel_setup_emblem_projection(i, sel_custom_car_records, sel_custom_car_lod);
} else {
sel_setup_emblem_projection(i, sel_custom_car_records, 1);
}
}
}
emb_projection_enable_draw();
sel_show_custom_car_models();
return;
}
/* fzgx:end sel_machine_init */

/* fzgx:begin sel_init_magcard_car_record */
#define SEL ((SelBig *)sel_custom_car_records)

void sel_init_magcard_car_record(void) {
    s16 i;
    s16 j;

    if ((race_select.flags & ((u32)1 << 30)) == 0) {
        SEL->flags &= ~((u32)3 << 30);
        return;
    }

    if ((SEL->flags & ((u32)1 << 31)) != 0 &&
        (SEL->flags & ((u32)1 << 30)) != 0) {
        return;
    }

    SEL->flags |= ((u32)3 << 30);
    SEL->entrant_car = 0x31;

    for (i = 0; i < 3; i++) {
        SEL->e[i].a = parts_get_flagged_part_of_kind(ax_get_default_part_or_car(i), i, (u32)1 << 31);
    }

    SEL->x = ax_get_default_part_or_car(i);

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            SEL->e[i].arr[j] = parts_get_default_color(SEL->e[i].a, PART_COLOR_FIRST + j);
        }
    }
}
/* fzgx:end sel_init_magcard_car_record */

/* fzgx:begin sel_unlock_magcard_car_cell */

void sel_unlock_magcard_car_cell(void) {
    s16 slot_y;
    s16 slot_x;
    u32 state;

    if (!(race_select.flags & 0x40000000)) {
        return;
    }

    state = sel_custom_car_records[8].flags;
    if (!(state & ((u32)1 << 31)) || !(state & 0x40000000)) {
        return;
    }

    car_map_find_car(&slot_y, &slot_x, 0x31, 0, sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
    sel_car_map[slot_y][slot_x].flags &= ~0x40000000;
}

/* fzgx:end sel_unlock_magcard_car_cell */

/* fzgx:begin sel_init_custom_car_cells */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_init_custom_car_cells(void) {
    s16 i;
    s16 row;
    s16 col;
    MachineRecord *e;

    for (i = 0x29; i <= 0x30; i++) {
        s16 idx;

        car_map_find_car(&row, &col, i, 0, (SelCell *)((SelFnEntry *)(*(u32 (*)[233])&sel_car_map)),
                    sel_car_map_row_num, sel_car_map_col_num);
        idx = i - 0x29;
        ((SelCarMapCellFlags (*)[19])(*(u32 (*)[233])&sel_car_map))[row][col].flags |= 0x20000000;
        e = &sel_custom_car_records[idx];
        if (e->flags & 0x80000000) {
            e->entrant.car = i;
            ((SelCarMapCellFlags (*)[19])(*(u32 (*)[233])&sel_car_map))[row][col].flags &= ~0x40000000;
        }
    }
}
/* fzgx:end sel_init_custom_car_cells */

/* fzgx:begin sel_show_player_custom_car_cells */
void sel_show_player_custom_car_cells(void) {
    u8 *flags;
    s16 slot_y;
    s16 slot_x;

    if (race_select.flags & 0x20000000) {
        return;
    }
    car_map_find_car(&slot_y, &slot_x, 0x36, 0, sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
    flags = (u8 *)&sel_car_map[0][0].flags;
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
    car_map_find_car(&slot_y, &slot_x, 0x37, 0, sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
    car_map_find_car(&slot_y, &slot_x, 0x38, 0, sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
    car_map_find_car(&slot_y, &slot_x, 0x39, 0, sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
    *(u32 *)(flags + slot_y * 0x98 + slot_x * 8) |= 0x10000000;
}
/* fzgx:end sel_show_player_custom_car_cells */

/* fzgx:begin sel_get_inserted_card_mask */
s16 sel_get_inserted_card_mask(void) {
    s16 result = 0;

    if (memcard_enabled == 1 && memcard_is_card_inserted(0) == 1) {
        result |= 1;
    }
    if (memcard_enabled == 1 && memcard_is_card_inserted(1) == 1) {
        result |= 2;
    }
    return result;
}
/* fzgx:end sel_get_inserted_card_mask */

/* fzgx:begin sel_setup_emblem_projection */
void sel_setup_emblem_projection(u8 index, MachineRecord *entries, s16 lod) {
    u32 i = index & 0xff;
    MachineRecord *entry = &entries[i];
    SelEmblemCar *object;
    SelResult *result;
    u8 old_value;
    u8 value;

    if ((entry->flags & ((u32)1 << 31)) == 0) {
        return;
    }
    if (entry->entrant.emblem_count > 4) {
        return;
    }
    if (entry->entrant.emblem_count == 0) {
        return;
    }
    sels_alloc_emb_projection(index);
    sels_alloc_emblem_car_model(index);
    result = sels_get_emb_projection(index);
    object = sels_get_emblem_car_model(index);
    old_value = entry->entrant.car;
    value = entry->car;

    if (entry->flags & 0x40000000) {
        object->flags |= 0x04000000;
        object->parts = sel_custom_car_models[i];
    } else {
        entry->entrant.car = value;
        *(CopyData *)object =
            *(CopyData *)&sel_car_models[value];
    }

    object->lod = lod;
    object->emblem_models = car_load_emblem_models(entry, (1 << object->lod));
    result->car = object;
    result->count = 4;
    result->can_draw = emb_projection_can_draw_model;
    result->render = emb_projection_draw_depth_part;
    result->draw = emb_projection_draw_part_placed;
    result->should_skip = 0;
    emb_projection_setup_machine(entry, result);
    entry->entrant.car = old_value;
}
/* fzgx:end sel_setup_emblem_projection */

/* fzgx:begin sel_machine_main */
/* Fields of the selection work area addressed from its 0x50000 upper half. */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

static inline s16 sel_get_inserted_card_mask_inline(void) {
    s16 card_mask = 0;
    if (memcard_enabled == 1 && memcard_is_card_inserted(0) == 1) {
        card_mask |= 1;
    }
    if (memcard_enabled == 1 && memcard_is_card_inserted(1) == 1) {
        card_mask |= 2;
    }
    return card_mask;
}

void sel_machine_main(void) {
s16 car_map_fade_frames;
s16 fade_frames;
s16 card_mask;
s16 count;
s16 i;
s32 next;
s16 status;


if (sel_next_screen == -1) {
fade_is_active();
}
if (sel_is_input_blocked()) {
return;
}
if (((s32)sel_next_screen) != -1) {
mode_next_submode = sel_next_screen;
sel_next_screen = (-1);
if ((sel_changes_car_map) != -1) {
sel_changes_car_map = -1;
sels_use_normal_car_map = !sels_use_normal_car_map;
}
return;
}
status = sel_update_car_map(&race_select);
if (!(race_select.flags & 0x40000000)) {
card_mask = sel_get_inserted_card_mask_inline();
sel_cards_to_load = card_mask - sel_seen_card_mask;
if (card_mask != 0) {
sel_cards_to_load = card_mask ;
if (race_select.flags & 0x400) {
sound_se_play(0xA9010100);
sel_next_screen = (20);
mode_set_draw_before_exit(1);
sel_hide_custom_car_models();
emb_projection_disable_draw();
sel_seen_card_mask = card_mask ;
if (sel_stream_buffer_free_queued == 0) {
load_queue_reset_stream_buffer();
sel_stream_buffer_free_queued = 1;
load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
}
} else if (status == 0) {
count = 0;
for (i = 0; i < 4; i++) {
if (pad_status[i].err != -1 &&
PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) {
if (PAD_BIT(pad_buttons[i].held.buttons, 11)) {
count++;
}
if (PAD_BIT(pad_buttons[i].held.buttons, 11)) {
sels_set_player_decision(i, 2, 1);
}
}
}
if (count != 0) {
sound_se_play(0xA9010100);
sel_hide_custom_car_models();
emb_projection_disable_draw();
sel_next_screen = (20);
mode_set_draw_before_exit(1);
sel_seen_card_mask = card_mask ;
if (sel_stream_buffer_free_queued == 0) {
load_queue_reset_stream_buffer();
sel_stream_buffer_free_queued = 1;
load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
}
return;
}
}
}
if ((sel_next_screen) != -1) {
return;
}
}
if (status == 0) {
sel_machine_leave_timer = 90;
}
if (status == 1) {
if (sel_machine_leave_timer -- > 0) {
return;
}
next = 18;
if (race_select.flags & 0x400000) {
next = 34;
}
fade_frames = sel_fade_frames ;
sel_next_screen = next;
fade_begin(0, fade_frames, sel_draw_event_manager);
sel_screen_frame_counter = (0);
sels_save_screen_change_time();
if (race_select.mode == 1) {
sound_fade_flags |= 0x24;
}
} else if (status == -1) {
if (race_select.flags & 0x2000000) {
race_select.flags |= 0x4000000;
}
sel_next_screen = (15);
fade_frames = sel_fade_frames ;
fade_begin(0, fade_frames, sel_draw_event_manager);
sel_screen_frame_counter = (0);
sels_save_screen_change_time();
} else if (status == 2) {
if (90.0 == sel_machine_leave_timer) {
sel_next_screen = (16);
car_map_fade_frames = sel_fade_frames ;
fade_begin(0, car_map_fade_frames, sel_draw_event_manager);
sel_screen_frame_counter = (0);
sels_save_screen_change_time();
sel_changes_car_map = 1;
}
}
}
/* fzgx:end sel_machine_main */

/* fzgx:begin sel_machine_exit */
void sel_machine_exit(void) {
    RaceSelect *s;
    s32 offset;
    s16 i;
    s16 n;
    fade_stop();
    sel_wait_for_loads();

    if (mode_next_submode == 0x12) {
        s16 *submode;

        s = &race_select;
        i = 0;
        submode = (*(s16 (*)[4])&mode_current_submode);
        offset = 0;
        while (i < 4) {
            sels_clear_player_state(((u8 *)s->screen_states) + (*submode - 0xe) * 0x94 + offset + 0x24);
            offset += 0x1c;
            i++;
        }
    }

    if (mode_next_submode != 0x14 && sel_disp_event != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }

    sel_machine_exit_hook(&race_select);

    s = &race_select;

    if ((s->flags & 0x80000000) == 0 && mode_next_submode != 0x14) {
        n = 4;
        if (s->flags & 0x20000000) {
            n = 1;
        }
        sels_free_views(sel_rob_views, n);
        sels_free_views(sel_car_views, n);
        sels_free_views(sel_car_map_view, 1);
        if (s->flags & 0x100) {
            bitmap_free(0xa0);
        }
    }

    sel_free_custom_car_parts(sel_custom_car_models, sel_player_custom_car_models);

    if (mode_next_submode != 0x14) {
        sels_set_machine_records(game_get_machine_records_ptr());
        sels_init_car_color_sets();
    }

    if (s->flags & 0x40000000) {
        if (race_select.players[0].car == 6) {
            race_select.balance[0] = 0x32;
        }
        sound_counter_set(race_select.balance[0], 0);
    }

    if (s->flags & 0x40000000) {
        sels_free_emb_projections();
        sels_free_emblem_car_models();
    } else {
        s16 mode = race_select.mode;
        if ((u16)mode <= 1 || mode == 3 || mode == 2) {
            sels_free_emb_projections();
            sels_free_emblem_car_models();
            emb_projection_disable_draw();
        }
    }
}
/* fzgx:end sel_machine_exit */

/* fzgx:begin sel_start_your_engine_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_start_your_engine_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelStartYourEngineDisp", (TaskCallback)SelStartYourEngineDisp, 0, 8);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = (-1);
    bitmap_load(0x8b);
    bitmap_load(0xa1);
    game_preload_car_archives();
}
/* fzgx:end sel_start_your_engine_init */

/* fzgx:begin sel_start_your_engine_main */
void sel_start_your_engine_main(void) {
    s32 is_blocked;
    u32 flags;

    if (sel_next_screen == -1) {
        fade_is_active();
    }
    flags = race_select.slide_flags;
    if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0 && (race_select.flags & 8) == 0) {
        is_blocked = 1;
    } else if (fade_is_active() != 0) {
        is_blocked = 1;
    } else {
        is_blocked = 0;
    }
    if (is_blocked != 0) {
        return;
    }
    if (sel_next_screen != -1) {
        mode_next_submode = sel_next_screen;
        sel_next_screen = -1;
        return;
    }
    if (game_mode_frame_count <= 300 && ((pad_buttons[race_select.port].pressed.buttons >> 8) & 1) == 0) {
        return;
    }
    if (load_is_busy() != 0) {
        return;
    }
    race_select.flags |= 0x08000000;
    fade_begin(0, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sels_save_screen_change_time();
}
/* fzgx:end sel_start_your_engine_main */

/* fzgx:begin sel_start_your_engine_exit */
void sel_start_your_engine_exit(void) {
    sel_wait_for_loads();
    bitmap_free(0x8b);
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = (-1);
    }
}
/* fzgx:end sel_start_your_engine_exit */

/* fzgx:begin sel_record_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_record_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = (event_set("SelRecordDisp", (TaskCallback)SelRecordDisp, 0, 8));
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = (-1);
    record_init();
    cmd_code_init((u8 *)&sel_record_codes);
    race_select.screen_states->show_password = 0;
}
/* fzgx:end sel_record_init */

/* fzgx:begin sel_record_main */
void sel_record_main(void) {
    u32 code;
    RaceSelect *state;
    s32 busy;
    s64 result;
    s16 cup;
    u16 index_in_cup;

    code = cmd_code_update();
    sels_find_cup_course(sel_record_course_id, &cup, &index_in_cup);
    if (memcard_get_busy_slots() != 0) {
        return;
    }
    if (((u16)code == 0 && cup == 1) || ((u16)code == 1 && cup == 2) ||
        ((u16)code == 2 && cup == 3) || ((u16)code == 3 && cup == 4) ||
        ((u16)code == 4 && cup == 5)) {
        if (memcard_get_game_card_serial(&result) != 0) {
            race_select.screen_states->show_password = 1;
        }
    }
    if (sel_next_screen == -1) {
        fade_is_active();
    }
    if ((race_select.slide_flags & 0x80000000) != 0 && (race_select.slide_flags & 0x40000000) == 0 &&
        (race_select.flags & 8) == 0) {
        busy = 1;
    } else if (fade_is_active() != 0) {
        busy = 1;
    } else {
        busy = 0;
    }
    if (busy != 0) {
        return;
    }
    if (sel_next_screen != -1) {
        mode_next_submode = sel_next_screen;
        sel_next_screen = -1;
        return;
    }
    state = &race_select;
    if (state->screen_states->show_password == 0) {
        busy = record_update();
    } else {
        result_ranking_update_course(&sel_record_course_id, state->port);
        busy = 0;
    }
    if (busy != 0) {
        return;
    }
    if ((u16)code != 0xFFFF) {
        return;
    }
    if (((pad_buttons[race_select.port].pressed.buttons >> 9) & 1) == 0) {
        return;
    }
    if (state->screen_states->show_password != 0) {
        state->screen_states->show_password = 0;
        return;
    }
    sel_next_screen = 15;
    fade_begin(0, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sels_save_screen_change_time();
}
/* fzgx:end sel_record_main */

/* fzgx:begin sel_record_exit */
void sel_record_exit(void) {
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
    record_exit();
}
/* fzgx:end sel_record_exit */

/* fzgx:begin sel_assign_player_car */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

u32 sel_assign_player_car(u32 player, u32 assigned_count) {
    s16 player_index;
    s64 *mask;
    s64 masks[4];
    s16 *slot;
    s16 i;
    s16 selected;

    player_index = player;
    slot = &race_select.mode;
    slot += player_index * 16;
    selected = *(slot += 7);
    if (selected == -1) {
        if (race_select.flags & 0x40000000)
            selected = sel_default_car_ids[player_index];
        else
            selected = sel_default_cars[player_index];
    }
    mask = &masks[player_index];
    *mask = 0;
    for (i = 0; i < 4; i++) {
        if ((s16)player != i) {
            if ((s16)car_map_is_car_available(race_select.players[i].car,
                 (SelCarMapCellRef *)sel_car_map,
                 sel_car_map_row_num, sel_car_map_col_num) == 1) {
                *mask |= (s32)(1 << race_select.players[i].car);
            }
        }
    }
    if (pad_si_types[player_index] == 0x09000000 ||
        pad_si_types[player_index] == 0x88000000 ||
        pad_si_types[player_index] == 0x8B100000 ||
        pad_si_types[player_index] == 0x08000000
#if VERSION != VERSION_JPN
        || (s16)player == race_select.port
#endif
    ) {
        if (race_select.player_num > (s16)assigned_count) {
            if (race_select.flags & 0x10000000) {
                while (!(s16)car_map_is_car_available(selected,
                       (SelCarMapCellRef *)sel_car_map,
                       sel_car_map_row_num, sel_car_map_col_num) ||
                       ((((1 << selected)) & (*mask))) != 0) {
                    selected = (selected + 1) % 41;
                }
            }
            *slot = selected;
            assigned_count++;
        } else {
            *slot = -1;
#if VERSION != VERSION_JPN
            sels_clear_player_state(&race_select.screen_states[mode_current_submode - 14].player_states[player_index]);
#endif
        }
    } else {
        *slot = -1;
#if VERSION != VERSION_JPN
        sels_clear_player_state(&race_select.screen_states[mode_current_submode - 14].player_states[player_index]);
#endif
    }
    return assigned_count;
}
/* fzgx:end sel_assign_player_car */

/* fzgx:begin sel_init_player_cars */
void sel_init_player_cars(void) {
    s16 *slot;
    s32 j;
    s16 m;
    s16 i;
    s16 k;
    s32 port;
    s16 count;
    u32 filled;

    port = race_select.port;
    if ((race_select.flags & 0x30)
#if VERSION == VERSION_PAL
        && mode_prev_submode != 20 && mode_prev_submode != 16
#endif
    ) {
        for (i = 0; i < 4; i++) {
            s16 id = race_select.players[i].car;
            if (id != -1 && (id > 40 || (s16)car_map_is_car_available(id, (SelCarMapCellRef *)sel_car_map, sel_car_map_row_num, sel_car_map_col_num) == 0)) {
                race_select.players[i].car = sel_default_cars[i];
                race_select.balance[i] = 50;
                sound_counter_set(50, i);
            }
        }
    } else {
        if (race_select.player_num == 0) {
            slot = &race_select.players[0].car;
            slot[0] = -1;
            slot[16] = -1;
            slot[32] = -1;
            slot[48] = -1;
            slot[(s16)port * 16] = 6;
        }
        for (k = 0; k < 4; k++) {
            if ((s16)car_map_is_car_available(race_select.players[k].car, (SelCarMapCellRef *)sel_car_map, sel_car_map_row_num, sel_car_map_col_num) == 0) {
                if ((mode_prev_submode == 20 || mode_prev_submode == 16) && race_select.players[k].car >= 54 && race_select.players[k].car <= 57) {
                    continue;
                }
                race_select.players[k].car = -1;
                race_select.balance[k] = 50;
                sound_counter_set(50, k);
            } else {
                sound_counter_set(race_select.balance[k], k);
            }
        }
        {
            s32 idx = (s16)port;
            slot = &race_select.mode;
            slot += idx * 16;
            if (*(slot += 7) == -1) {
                if (race_select.flags & 0x40000000) {
                    *slot = sel_default_car_ids[idx];
                } else {
                    *slot = sel_default_cars[idx];
                }
                race_select.balance[idx] = 50;
                sound_counter_set(50, (u8)port);
            }
        }
        count = 1;
        for (m = 0; m < 4; m++) {
            if (m != (s16)port && race_select.players[m].car != -1) {
                if (race_select.player_num <= count) {
                    race_select.players[m].car = -1;
                    race_select.balance[m] = 50;
                    sound_counter_set(50, m);
                }
                count++;
            }
        }
        filled = sel_assign_player_car(port, 0);
        for (j = 0; (s16)j < 4; j++) {
            if ((s16)j != (s16)port) {
                filled = sel_assign_player_car(j, filled);
            }
        }
        while ((s16)filled < race_select.player_num) {
            for (j = 0; (s16)j < 4; j++) {
                if (race_select.players[j].car == -1) {
                    race_select.players[(s16)j].car = sel_default_cars[(s16)j];
                    filled++;
                    break;
                }
            }
        }
        if (race_select.flags & 0x18000) {
            for (i = 0; i < 4; i++) {
                if (race_select.players[i].car != -1) {
                    car_map_find_car(&race_select.cursor[i].row, &race_select.cursor[i].col, race_select.players[i].car, (3u << 30), sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
                    mem_util_set(race_select.repeat, 0, 16);
                    mem_util_copy(race_select.anchor, race_select.cursor, 16);
                }
            }
        }
    }
}
/* fzgx:end sel_init_player_cars */

/* fzgx:begin sel_com_init */
void sel_com_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelComDisp", (TaskCallback)SelComDisp, 0, 8);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
}
/* fzgx:end sel_com_init */

/* fzgx:begin sel_com_main */
void sel_com_main(void) {
    mode_next_submode = 0x12;
}
/* fzgx:end sel_com_main */

/* fzgx:begin sel_com_exit */
void sel_com_exit(void) {
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
    sel_apply_mode_settings_com(&race_select);
}
/* fzgx:end sel_com_exit */

/* fzgx:begin sel_config_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

/* the retail TU's .data objects this function uses, at their retail offsets */

void sel_config_init(void) {
    RaceSelect *gs;
    RaceSelect *gs2;
    SelMachineConfigSetup *desc;
    RaceSelectPlayer *player;
    SelSavedPlayer records[4];
    u32 heap;
    u32 size;
    s16 shift;
    s16 i;
    u8 j;
    u8 fade_frames;
    u8 index;

    sel_wait_for_loads();
    if (race_select.player_num == 0) {
        race_select.flags |= 0x08000000;
        race_select.players[0].car = -1;
        race_select.players[1].car = -1;
        race_select.players[2].car = -1;
        race_select.players[3].car = -1;
        player = &race_select.players[race_select.port];
        player->car = 6;
    }
    gs = &race_select;
    if (gs->flags & 0x40000000) {
        index = gs->port;
        if (gs->players[index].car == 0x31 || gs->players[index].car < 0x29) {
            shift = rand15() & 3;
            race_select.players[index].color_bit = 1 << shift;
            sels_set_default_part_colors(car_get_own_player_index(), shift);
        }
    }
    if (!(gs->flags & 0x02000000)) {
        mem_util_copy(records, memcard_race_settings->players, sizeof(records));
        for (i = 0; i < 4; i++) {
            if (race_select.players[i].car == records[i].car) {
                race_select.players[i].color_bit = records[i].color_bit;
            }
        }
    } else {
        race_select.players[0].color_bit = 1;
    }
    gs2 = &race_select;
    desc = &sel_machine_config;
    desc->robs = sel_pilots;
    desc->partner_robs = sel_partner_robs;
    desc->cars = sel_car_models;
    desc->custom_cars = sel_custom_car_models;
    desc->player_states = (u8 *)gs2->screen_states + (mode_current_submode - 14) * 0x94 + 0x24;
    desc->lod = sel_config_car_lod;
    desc->first_color = sel_car_color;
    desc->rob_lod_mask = sel_rob_lod_mask;
    desc->car_views = sel_car_views;
    desc->rob_views = sel_rob_views;
    desc->disp_level = 8;
    desc->rob_level = 8;
    desc->rob_color_mask = 0xF0000000;
    desc->use_rob_arc = 1;
    desc->unread_one_word = 1;
    sels_init_machine_config((u8 *)desc, sel_main_event_manager, sel_draw_event_manager,
                (*(s32 (*)[4])&sel_machine_config_rob_events), (*(u8 (*)[0x20])&sel_machine_config_partner_events),
                &sel_disp_event);
    fade_frames = sel_fade_frames;
    sel_next_screen = (-1);
    fade_begin(1, fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    gs2->screen_states->opponent_waiting = 0;
    if (gs->flags & 0x40000000) {
        sels_clear_emb_projections();
        sels_clear_emblem_car_models();
        sel_setup_emblem_projection(car_get_own_player_index(), game_get_machine_records_ptr(), 1);
    } else if (race_select.mode == 3 || race_select.mode == 2) {
        sels_clear_emblem_car_models();
        sels_clear_emb_projections();
        sel_setup_emblem_projection(0, game_get_machine_records_ptr(), 1);
        emb_projection_enable_draw();
    } else if (race_select.mode == 0) {
        sels_clear_emblem_car_models();
        sels_clear_emb_projections();
        for (j = 0; j < 4; j++) {
            sel_setup_emblem_projection(j, game_get_machine_records_ptr(), 1);
        }
        emb_projection_enable_draw();
    }
    heap = alloc_switch_to_main_heap();
    size = OSCheckHeap(__OSCurrHeap) - 0x10000;
    sel_stream_buffer = (void *)alloc_from_heap(__OSCurrHeap, size, sel_str_file_sel, VERSION_SELECT(0xC60, 0xC60, 0xC59));
    load_queue_set_stream_buffer((uintptr_t)sel_stream_buffer, size);
    if (gs->flags & 0x02000000) {
        s32 kinds[10] = {0, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D};

        load_queue_reset_aram_cursor();
        load_queue_call(sel_store_aram_cursor, &game_save_aram_cursors[0]);
        stage_preload(kinds[story_progress.chapter], 1);
        background_preload(kinds[story_progress.chapter], 1);
        load_queue_call(sel_store_aram_cursor, &game_save_aram_cursors[1]);
        /* retail reads unk_4 again off a fresh base after the call */
        game_save_aram_cursors[2] = game_save_aram_cursors[1];
        load_set_lock_new_slots(1);
        scene_models_preload_effects();
        scene_models_preload(2);
        bitmap_preload(0xBA);
        bitmap_preload(0xBB);
        car_preload_crash_models();
        bitmap_preload(0x94);
        load_set_lock_new_slots(0);
        load_queue_call(sel_store_aram_cursor, &game_save_aram_cursors[3]);
    } else {
        load_queue_set_aram_cursor(game_save_aram_cursors[0]);
        gs = &race_select;
        stage_preload(gs->course, 1);
        background_preload(gs->course, 1);
        load_queue_call(sel_store_aram_cursor, &game_save_aram_cursors[1]);
        /* retail reads unk_4 again off a fresh base after the call */
        game_save_aram_cursors[2] = game_save_aram_cursors[1];
        scene_models_preload_effects();
        scene_models_preload(2);
        bitmap_preload(0xBB);
        load_queue_call(sel_store_aram_cursor, &game_save_aram_cursors[3]);
    }
    load_queue_reset_stream_buffer();
    sel_stream_buffer_free_queued = (1);
    load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
    OSSetCurrentHeap(heap);
}
/* fzgx:end sel_config_init */

/* fzgx:begin sel_init_setting_cursor */
void sel_init_setting_cursor(RaceSelect *obj) {
    obj->setting_cursor = 8;
}
/* fzgx:end sel_init_setting_cursor */

/* fzgx:begin sel_update_practice_settings */
#include "game/pad.h"

s16 sel_update_practice_settings(RaceSelect *state) {
    s32 value_delta;
    s16 setting;
    s32 cursor_delta = 0;
    s16 i;
    s16 old_cursor;
    s32 step;
    s32 next_cursor;
    s16 result = 0;
    s16 k;
    s16 n;
    s16 m;
    s32 master_unlocked;
    s16 old;
    s32 next;
    u32 analog;
    u32 buttons;
    s32 max_class_id;
    s16 decide_delta;
    u32 side_analog;
    u32 side_buttons;
    s16 old_class_id;

    /* Controller state is sampled separately for each test. */
    master_unlocked = game_progress_is_master_class_unlocked() ? 1 : 0;
    for (i = 0; i < 4; i++) {
        if (pad_status[i].err != -1 && PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) {
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 3) || PAD_BIT(pad_buttons[i].repeat.analog, 3)) cursor_delta--;
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 2) || PAD_BIT(pad_buttons[i].repeat.analog, 2)) cursor_delta++;
            buttons = pad_buttons[i].repeat.buttons;
            if (((buttons >> 2) & 1) || (((analog = pad_buttons[i].repeat.analog) >> 2) & 1)) sels_save_cursor_move_time(i);
            else if (((buttons >> 3) & 1) || ((analog >> 3) & 1)) sels_save_cursor_move_time(i);
        }
    }
    old_cursor = state->setting_cursor;
    if ((s16)cursor_delta != 0) {
        step = (s16)cursor_delta;
        do {
            next_cursor = state->setting_cursor + step;
            state->setting_cursor = next_cursor > 8 ? 0 : next_cursor < 0 ? 8 : next_cursor;
        } while ((s16)sels_is_practice_setting_disabled(state->setting_cursor) != 0);
    }
    if (old_cursor != state->setting_cursor) {
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    decide_delta = 0;
    if (state->setting_cursor == 8) {
        for (k = 0; k < 4; k++) {
            if (pad_status[k].err != -1 && PPC_RLWNM(race_select.player_bits, (k + 1) & 31, 31, 31)) {
                if (PAD_BIT(pad_buttons[k].pressed.buttons, 9)) decide_delta--;
                if (PAD_BIT(pad_buttons[k].pressed.buttons, 8)) decide_delta = (decide_delta + 1);
                buttons = pad_buttons[k].pressed.buttons;
                if ((buttons >> 8) & 1) sels_set_player_decision(k, 9, 1);
                else if ((buttons >> 9) & 1) sels_set_player_decision(k, 9, 0);
            }
        }
        if (decide_delta != 0) sound_se_play(0xA9010100);
        result = decide_delta;
    } else {
        for (n = 0; n < 4; n++) {
            if (pad_status[n].err != -1 && PPC_RLWNM(race_select.player_bits, (n + 1) & 31, 31, 31)) {
                if (PAD_BIT(pad_buttons[n].pressed.buttons, 9)) decide_delta--;
                if (PAD_BIT(pad_buttons[n].pressed.buttons, 8)) decide_delta = (decide_delta + 1);
                buttons = pad_buttons[n].pressed.buttons;
                if ((buttons >> 8) & 1) sels_set_player_decision(n, 9, 1);
                else if ((buttons >> 9) & 1) sels_set_player_decision(n, 9, 0);
            }
        }
        if (decide_delta < 0) {
            result = -1;
            sound_se_play(0xA9010200);
        } else if (decide_delta > 0) {
            state->setting_cursor = 8;
            sound_se_play(0xA9010100);
        }
        value_delta = 0;
        for (m = 0; m < 4; m++) {
            if (pad_status[m].err != -1 && PPC_RLWNM(race_select.player_bits, (m + 1) & 31, 31, 31)) {
                if (PAD_BIT(pad_buttons[m].repeat.buttons, 0) || PAD_BIT(pad_buttons[m].repeat.analog, 0)) value_delta--;
                if (PAD_BIT(pad_buttons[m].repeat.buttons, 1) || PAD_BIT(pad_buttons[m].repeat.analog, 1)) value_delta++;
                side_buttons = pad_buttons[m].repeat.buttons;
                if (((side_buttons >> 1) & 1) || (((side_analog = pad_buttons[m].repeat.analog) >> 1) & 1)) sels_save_cursor_move_time(m);
                else if ((side_buttons & 1) || (side_analog & 1)) sels_save_cursor_move_time(m);
            }
        }
        setting = state->setting_cursor;
        switch (setting) {
        case 4:
            old = state->cpu_num;
            next = old + (s16)value_delta;
            state->cpu_num = next > 29 ? 0 : next < 0 ? 29 : next;
            if (old != state->cpu_num) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 6:
            old = state->layout_3p;
            next = old + (s16)value_delta;
            state->layout_3p = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->layout_3p) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 3:
            old = state->cpu_on;
            next = old + (s16)value_delta;
            state->cpu_on = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->cpu_on) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 1:
            old = state->handicap_on;
            next = old + (s16)value_delta;
            state->handicap_on = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->handicap_on) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 7:
            old = state->split_type;
            next = old + (s16)value_delta;
            state->split_type = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->split_type) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 2:
            old = state->practice_restore_on;
            next = old + (s16)value_delta;
            state->practice_restore_on = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->practice_restore_on) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 0:
            old = state->practice_lap_num;
            next = old + (s16)value_delta;
            state->practice_lap_num = next > 20 ? 0 : next < 0 ? 20 : next;
            if (old != state->practice_lap_num) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 5:
            old_class_id = state->class_id;
            max_class_id = 2;
            if (master_unlocked) max_class_id = 3;
            next = old_class_id + (s16)value_delta;
            if (next > max_class_id) next = 0;
            else if (next < 0) {
                next = 2;
                if (master_unlocked) next = 3;
            }
            state->class_id = next;
            if (old_class_id != state->class_id) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            state->chosen_class_id = state->class_id;
            break;
        }
        if (setting != state->setting_cursor) {
            sound_se_play(0xA9010000);
            game_menu_frame_count = 0;
        }
    }
    return result;
}
/* fzgx:end sel_update_practice_settings */

/* fzgx:begin sel_update_vs_settings */
s16 sel_update_vs_settings(RaceSelect *state) {
    s32 value_delta;
    s16 setting;
    s32 cursor_delta = 0;
    s16 i;
    s16 old_cursor;
    s32 step;
    s32 next_cursor;
    s16 result = 0;
    s16 k;
    s16 n;
    s16 m;
    s16 old;
    s32 next;
    u32 analog;
    u32 buttons;
    s16 decide_delta;
    u32 side_analog;
    u32 side_buttons;

    for (i = 0; i < 4; i++) {
        if (pad_status[i].err != -1 && PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) {
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 3) || PAD_BIT(pad_buttons[i].repeat.analog, 3)) cursor_delta--;
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 2) || PAD_BIT(pad_buttons[i].repeat.analog, 2)) cursor_delta++;
            buttons = pad_buttons[i].repeat.buttons;
            if (((buttons >> 2) & 1) || (((analog = pad_buttons[i].repeat.analog) >> 2) & 1)) sels_save_cursor_move_time(i);
            else if (((buttons >> 3) & 1) || ((analog >> 3) & 1)) sels_save_cursor_move_time(i);
        }
    }
    old_cursor = state->setting_cursor;
    if ((s16)cursor_delta != 0) {
        step = (s16)cursor_delta;
        do {
            next_cursor = state->setting_cursor + step;
            state->setting_cursor = next_cursor > 8 ? 0 : next_cursor < 0 ? 8 : next_cursor;
        } while ((s16)sels_is_vs_setting_disabled(state->setting_cursor) != 0);
    }
    if (old_cursor != state->setting_cursor) {
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    decide_delta = 0;
    if (state->setting_cursor == 8) {
        for (k = 0; k < 4; k++) {
            if (pad_status[k].err != -1 && PPC_RLWNM(race_select.player_bits, (k + 1) & 31, 31, 31)) {
                if (PAD_BIT(pad_buttons[k].pressed.buttons, 9)) decide_delta--;
                if (PAD_BIT(pad_buttons[k].pressed.buttons, 8)) decide_delta = (decide_delta + 1);
                buttons = pad_buttons[k].pressed.buttons;
                if ((buttons >> 8) & 1) sels_set_player_decision(k, 9, 1);
                else if ((buttons >> 9) & 1) sels_set_player_decision(k, 9, 0);
            }
        }
        if (decide_delta != 0) sound_se_play(0xA9010100);
        result = decide_delta;
    } else {
        for (n = 0; n < 4; n++) {
            if (pad_status[n].err != -1 && PPC_RLWNM(race_select.player_bits, (n + 1) & 31, 31, 31)) {
                if (PAD_BIT(pad_buttons[n].pressed.buttons, 9)) decide_delta--;
                if (PAD_BIT(pad_buttons[n].pressed.buttons, 8)) decide_delta = (decide_delta + 1);
                buttons = pad_buttons[n].pressed.buttons;
                if ((buttons >> 8) & 1) sels_set_player_decision(n, 9, 1);
                else if ((buttons >> 9) & 1) sels_set_player_decision(n, 9, 0);
            }
        }
        if (decide_delta < 0) {
            result = -1;
            sound_se_play(0xA9010200);
        } else if (decide_delta > 0) {
            state->setting_cursor = 8;
            sound_se_play(0xA9010100);
        }
        value_delta = 0;
        for (m = 0; m < 4; m++) {
            if (pad_status[m].err != -1 && PPC_RLWNM(race_select.player_bits, (m + 1) & 31, 31, 31)) {
                if (PAD_BIT(pad_buttons[m].repeat.buttons, 0) || PAD_BIT(pad_buttons[m].repeat.analog, 0)) value_delta--;
                if (PAD_BIT(pad_buttons[m].repeat.buttons, 1) || PAD_BIT(pad_buttons[m].repeat.analog, 1)) value_delta++;
                side_buttons = pad_buttons[m].repeat.buttons;
                if (((side_buttons >> 1) & 1) || (((side_analog = pad_buttons[m].repeat.analog) >> 1) & 1)) sels_save_cursor_move_time(m);
                else if ((side_buttons & 1) || (side_analog & 1)) sels_save_cursor_move_time(m);
            }
        }
        setting = state->setting_cursor;
        switch (setting) {
        case 4:
            old = state->cpu_num;
            next = old + (s16)value_delta;
            state->cpu_num = next > 29 ? 0 : next < 0 ? 29 : next;
            if (old != state->cpu_num) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 6:
            old = state->layout_3p;
            next = old + (s16)value_delta;
            state->layout_3p = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->layout_3p) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 3:
            old = state->cpu_on;
            next = old + (s16)value_delta;
            state->cpu_on = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->cpu_on) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 1:
            old = state->handicap_on;
            next = old + (s16)value_delta;
            state->handicap_on = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->handicap_on) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 7:
            old = state->split_type;
            next = old + (s16)value_delta;
            state->split_type = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->split_type) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 2:
            old = state->vs_restore_on;
            next = old + (s16)value_delta;
            state->vs_restore_on = next > 1 ? 0 : next < 0 ? 1 : next;
            if (old != state->vs_restore_on) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 0:
            old = state->vs_lap_num;
            next = old + (s16)value_delta;
            state->vs_lap_num = next > 20 ? 1 : next < 1 ? 20 : next;
            if (old != state->vs_lap_num) {
                sound_se_play(0xA9010000);
                game_menu_frame_count = 0;
            }
            break;
        case 5:
            break;
        }
        if (setting != state->setting_cursor) {
            sound_se_play(0xA9010000);
            game_menu_frame_count = 0;
        }
    }
    return result;
}
/* fzgx:end sel_update_vs_settings */

/* fzgx:begin sel_config_main */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

/* the retail TU's .rodata ahead of this function's objects (lbl_10_rodata_0..0x80) */

/* +0x20 2.0 and +0x28 the unsigned int-to-float constant are compiler literals */

/* +0x48 90.0 and +0x50 the signed int-to-float constant are compiler literals */

static inline s32 sel_get_class_max(void) {
    s32 r = (game_progress_is_master_class_unlocked());
    s32 n = 2;

    if (r != 0) {
        n = 3;
    }
    return n;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void sel_config_main(void) {
    RaceSelect *gs;
    RaceSelect *players;
    GamePad *pads;
    s16 result;
    s16 j;
    s16 i;
    s16 k;
    s8 car;
    s8 color;
    u32 flags;

    if (game_mode_frame_count == 30.0) {
        sound_se_play(0xA9120500);
    }
    gs = &race_select;
    if ((gs->flags & 0x40000000) && !(u8)link_is_off()) {
        for (j = 0; j < 4; j++) {
            if (!link_is_player_present(j)) {
                continue;
            }
            if (j == link_get_own_index()) {
                continue;
            }
            link_get_player_car(j, &car, &color);
            if (color < 0 || color > 3) {
                color = CLAMP(color, 0, 3);
            }
            if (car >= 41) {
                car = game_get_machine_records_ptr()[link_get_record_index(j)].entrant.car;
                if (car == 49) {
                    sels_set_default_part_colors(link_get_record_index(j), color);
                } else if (car > 40) {
                    sels_set_part_color_set(link_get_record_index(j), color);
                }
            }
        }
    }
    if (sel_next_screen == -1) {
        fade_is_active();
    }
    if (sel_is_input_blocked()) {
        return;
    }
    if (((s32)sel_next_screen) != -1) {
        s32 v = sel_next_screen;

        sel_next_screen = (-1);
        mode_next_submode = v;
        return;
    }
    if (!(gs->flags & 0x40000000) && race_select.mode == 0) {
        switch (sel_get_screen_step( &race_select, mode_current_submode)) {
        case 0:
            result = sels_update_machine_config( (SelMachineConfigParams *)(&(*((SelMachineConfigParams *)&sel_machine_config))), sel_main_event_manager, sel_draw_event_manager,
                                 (*(s32 (*)[4])&sel_machine_config_rob_events), (*(u8 (*)[0x20])&sel_machine_config_partner_events),
                                 &sel_disp_event, 1);
            if (result == 1) {
                race_select.setting_cursor = 8;
                sel_advance_screen_step( &race_select, mode_current_submode);
                sound_se_play(0xA9010100);
                race_select.cpu_num = CLAMP(race_select.cpu_num, 0, 29);
                race_select.layout_3p = CLAMP(race_select.layout_3p, 0, 1);
                race_select.cpu_on = CLAMP(race_select.cpu_on, 0, 1);
                race_select.handicap_on = CLAMP(race_select.handicap_on, 0, 1);
                race_select.split_type = CLAMP(race_select.split_type, 0, 1);
                race_select.vs_restore_on = CLAMP(race_select.vs_restore_on, 0, 1);
                race_select.vs_lap_num = CLAMP(race_select.vs_lap_num, 1, 20);
                race_select.class_id = 1;
                sel_start_slide(1, 0, 30, 34);
            } else if (result == -1) {
                flags = gs->flags;
                if (flags & 0x02000000) {
                    story_progress.return_submode = 0x87;
                    gs->flags = flags | 0x01000000;
                } else if (flags & 0x00400000) {
                    gs->flags = flags | 0x04000000;
                } else {
                    sel_next_screen = (0x10);
                }
                fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                sel_screen_frame_counter = 0;
                sels_save_screen_change_time();
                load_cancel_all();
                stage_unlock_files(race_select.course);
                background_unlock_files(race_select.course);
                load_queue_reset_stream_buffer();
                sel_stream_buffer_free_queued = (1);
                load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
            }
            break;
        case 1:
            result = sel_update_vs_settings(&race_select);
            if (result > 0) {
                flags = gs->flags;
                if (flags & 0x02000000) {
                    gs->flags = flags | 0x01000000;
                } else {
                    gs->flags = flags | 0x08000000;
                }
                sound_fade_flags |= 0x24;
                fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                sel_screen_frame_counter = 0;
                sels_save_screen_change_time();
            }
            if (result < 0) {
                flags = gs->flags;
                if (!(flags & 0x40000000) || (flags & 0x4000)) {
                    players = &race_select;
                    pads = pad_buttons;
                    for (i = 0; i < 4; i++) {
                        if ((pads[i].pressed.buttons >> 9) & 1) {
                            const char *names[1] = {"SEL_WAIT"};

                            sels_set_player_rob_motion(i, players->players[i].car, ((SelMachineConfigParams *)&sel_machine_config)->robs + i, ((SelMachineConfigParams *)&sel_machine_config)->partner_robs[i], 0,
                                        names, 1);
                            sels_clear_player_state(&race_select.screen_states[mode_current_submode - 14].player_states[i]);
                        }
                    }
                    sel_rewind_screen_step( &race_select, mode_current_submode);
                    sound_se_play(0xA9010200);
                    sel_start_slide(1, 0, 30, 33);
                }
            }
            break;
        }
    } else if (!(gs->flags & 0x40000000) && race_select.mode == 3) {
        switch (sel_get_screen_step( &race_select, mode_current_submode)) {
        case 0:
            result = sels_update_machine_config( (SelMachineConfigParams *)(&(*((SelMachineConfigParams *)&sel_machine_config))), sel_main_event_manager, sel_draw_event_manager,
                                 (*(s32 (*)[4])&sel_machine_config_rob_events), (*(u8 (*)[0x20])&sel_machine_config_partner_events),
                                 &sel_disp_event, 1);
            if (result == 1) {
                race_select.setting_cursor = 8;
                sel_advance_screen_step( &race_select, mode_current_submode);
                sound_se_play(0xA9010100);
                race_select.cpu_num = CLAMP(race_select.cpu_num, 0, 29);
                race_select.layout_3p = CLAMP(race_select.layout_3p, 0, 1);
                race_select.cpu_on = CLAMP(race_select.cpu_on, 0, 1);
                race_select.handicap_on = CLAMP(race_select.handicap_on, 0, 1);
                race_select.split_type = CLAMP(race_select.split_type, 0, 1);
                race_select.practice_restore_on = CLAMP(race_select.practice_restore_on, 0, 1);
                race_select.practice_lap_num = CLAMP(race_select.practice_lap_num, 0, 20);
                race_select.chosen_class_id = race_select.class_id = CLAMP(race_select.class_id, 0, sel_get_class_max());
                sel_start_slide(1, 0, 30, 34);
            } else if (result == -1) {
                flags = gs->flags;
                if (flags & 0x02000000) {
                    story_progress.return_submode = 0x87;
                    gs->flags = flags | 0x01000000;
                } else if (flags & 0x00400000) {
                    gs->flags = flags | 0x04000000;
                } else {
                    sel_next_screen = (0x10);
                }
                fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                sel_screen_frame_counter = 0;
                sels_save_screen_change_time();
                load_cancel_all();
                stage_unlock_files(race_select.course);
                background_unlock_files(race_select.course);
                load_queue_reset_stream_buffer();
                sel_stream_buffer_free_queued = (1);
                load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
            }
            break;
        case 1:
            result = sel_update_practice_settings(&race_select);
            if (result > 0) {
                flags = gs->flags;
                if (flags & 0x02000000) {
                    gs->flags = flags | 0x01000000;
                } else {
                    gs->flags = flags | 0x08000000;
                }
                sound_fade_flags |= 0x24;
                fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                sel_screen_frame_counter = 0;
                sels_save_screen_change_time();
            }
            if (result < 0) {
                flags = gs->flags;
                if (!(flags & 0x40000000) || (flags & 0x4000)) {
                    players = &race_select;
                    pads = pad_buttons;
                    for (k = 0; k < 4; k++) {
                        if ((pads[k].pressed.buttons >> 9) & 1) {
                            const char *names[1] = {"SEL_WAIT"};

                            sels_set_player_rob_motion(k, players->players[k].car, ((SelMachineConfigParams *)&sel_machine_config)->robs + k, ((SelMachineConfigParams *)&sel_machine_config)->partner_robs[k], 0,
                                        names, 1);
                            sels_clear_player_state(&race_select.screen_states[mode_current_submode - 14].player_states[k]);
                        }
                    }
                    sel_rewind_screen_step( &race_select, mode_current_submode);
                    sound_se_play(0xA9010200);
                    sel_start_slide(1, 0, 30, 33);
                }
            }
            break;
        }
    } else {
        result = sels_update_machine_config( (SelMachineConfigParams *)(&(*((SelMachineConfigParams *)&sel_machine_config))), sel_main_event_manager, sel_draw_event_manager,
                             (*(s32 (*)[4])&sel_machine_config_rob_events), (*(u8 (*)[0x20])&sel_machine_config_partner_events),
                             &sel_disp_event, 0);
        if (result == 1) {
            flags = gs->flags;
            if (flags & 0x02000000) {
                gs->flags = flags | 0x01000000;
            } else {
                gs->flags = flags | 0x08000000;
            }
            sound_fade_flags |= 0x24;
            fade_begin(0, sel_fade_frames, sel_draw_event_manager);
            sel_screen_frame_counter = 0;
            sels_save_screen_change_time();
        } else if (result == -1) {
            flags = gs->flags;
            if (flags & 0x02000000) {
                story_progress.return_submode = 0x87;
                gs->flags = flags | 0x01000000;
            } else if (flags & 0x00400000) {
                gs->flags = flags | 0x04000000;
            } else {
                sel_next_screen = (0x10);
            }
            fade_begin(0, sel_fade_frames, sel_draw_event_manager);
            sel_screen_frame_counter = 0;
            sels_save_screen_change_time();
            load_cancel_all();
            stage_unlock_files(race_select.course);
            background_unlock_files(race_select.course);
            load_queue_reset_stream_buffer();
            sel_stream_buffer_free_queued = (1);
            load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
        }
    }
}
/* fzgx:end sel_config_main */

/* fzgx:begin sel_config_exit */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void sel_config_exit(void) {
    s16 value;
    u32 flags;
    s16 i;

    sel_wait_for_loads();
    sel_apply_mode_settings_config(&race_select);
    for (i = 0; i < 4; i++) {
        value = race_select.players[i].car;
        if (value < 0 || value > 0x28) {
            MachineRecord *p = &game_get_machine_records_ptr()[i];
            flags = *(u32 *)p;
            if ((flags & 0x80000000) == 0)
                continue;
            if (mode_next_submode == 0x10)
                *(u32 *)p = flags & 0x3fffffff;
            if ((*(u32 *)p & 0x40000000) != 0)
                continue;
            value = p->car;
        }
        if (sel_car_color != (s16)(sel_car_color + sel_car_models[value].cv % 4)) {
            av_load_init_archive_textures(sel_car_models[value].models[sel_config_car_lod].archive, sel_car_models[value].color_textures[sel_car_color % 4]);
            car_init_common_textures(sel_car_models[value].models[sel_config_car_lod].archive);
            sel_car_models[value].cv = sel_car_color;
        }
    }
    sels_exit_machine_config((*(u8 (*)[0x14])&sel_machine_config),
                sel_main_event_manager,
                sel_draw_event_manager,
                (u8 *)sel_machine_config_rob_events,
                (*(u8 (*)[0x20])&sel_machine_config_partner_events),
                &sel_disp_event);
    {
        sels_free_custom_car_models(sel_machine_config.custom_cars);
    }
    if ((race_select.flags & 0x40000000) != 0) {
        sels_free_emb_projections();
        sels_free_emblem_car_models();
    } else {
        value = race_select.mode;
        if ((u16)(value - 2) <= 1 || value == 0) {
            emb_projection_disable_draw();
            sels_free_emblem_car_models();
            sels_free_emb_projections();
        }
    }
}
/* fzgx:end sel_config_exit */

/* fzgx:begin sel_magcard_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_magcard_init(void) {
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelMagCardCheckDisp", (TaskCallback)SelMagCardCheckDisp, 0, 8);
    sels_set_time_limit(480);
    sel_next_screen = (-1);
}
/* fzgx:end sel_magcard_init */

/* fzgx:begin sel_magcard_main */
void sel_magcard_main(void) {
    s16 count = 0;
    s16 i;
    s32 *sp;
    s32 value;

    if (sel_next_screen == -1) {
        fade_is_active();
    }
    if (sel_is_input_blocked()) {
        return;
    }

    sp = &sel_next_screen;
    if (*sp != -1) {
        value = *sp;
        *sp = -1;
        mode_next_submode = value;
        return;
    }

    for (i = 0; i < 4; i++) {
        if (pad_status[i].err == -1) {
            continue;
        }

        if (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31) == 0) {
            continue;
        }

        if (PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 12) != 0) {
            count++;
        }

        if (PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 12) != 0) {
            sels_set_player_decision(i, 2, 1);
        }
    }

    if (count == 0 && sels_is_time_over() == 0) {
        return;
    }

    sel_set_after_memcard_flag(0);
    sel_next_screen = 27;
    fade_begin(0, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
}
/* fzgx:end sel_magcard_main */

/* fzgx:begin sel_magcard_exit */
void sel_magcard_exit(void) {
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = (-1);
    }
}
/* fzgx:end sel_magcard_exit */

/* fzgx:begin sel_magcard_data_init */
/* one 0x20-byte player record of race_select; globals.h types the object as one struct */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

/* the retail TU's .data objects this function uses, at their retail offsets */

static inline void sel_init_magcard_car_parts(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        sel_custom_car_records[8].parts[i].id = parts_get_flagged_part_of_kind(ax_get_default_part_or_car(i), i, 1U << 31);
    }
    sel_custom_car_records[8].car = ax_get_default_part_or_car(i);
}

static inline void sel_set_magcard_car_part_colors(s16 row, s16 first) {
    s16 i;

    for (i = 0; i < 1; i++) {
        sel_custom_car_records[8].parts[row].colors[i] =
            parts_get_default_color(sel_custom_car_records[8].parts[row].id, first + i);
    }
}

void sel_magcard_data_init(void) {
    RaceSelect *gs;
    s16 shift;
    u8 index;
    s16 player;
    u32 mask;
    RaceSelect *players;
    s16 j;
    s16 i;
    s16 k;
    s16 n;

    gs = &race_select;
    shift = rand15() & 3;
    index = gs->port;
    sel_magcard_load_state = 1;
    if (!(gs->flags & 0x40000000)) {
        sel_custom_car_records[8].flags &= 0x3FFFFFFF;
    } else if (!(sel_custom_car_records[8].flags & (1U << 31)) ||
               !(sel_custom_car_records[8].flags & 0x40000000)) {
        sel_custom_car_records[8].flags |= (1U << 31) | (1U << 30);
        sel_custom_car_records[8].entrant.car = 0x31;
        sel_init_magcard_car_parts();
        for (k = 0; k < 3; k++) {
            sel_set_magcard_car_part_colors(k, PART_COLOR_FIRST);
        }
    }
    if (gs->flags & 0x40000000) {
        for (j = 0; j < 3; j++) {
            for (n = 0; n < 1; n++) {
                sel_custom_car_records[8].parts[j].colors[n] =
                    parts_get_default_color(sel_custom_car_records[8].parts[j].id, shift + n);
            }
        }
        sels_set_machine_records(sel_custom_car_records);
    }
    if (car_common_textures == 0) {
        archive_change_dir("vehicle/");
        car_common_textures = mdlload_texture_list("carcmntex.tpl");
        archive_change_dir("..");
    }
    sel_load_custom_car_parts(sel_custom_car_models, 0);
    player = index;
    players = &race_select;
    players->players[player].car = 0x31;
    if (!(gs->flags & (1U << 31))) {
        sels_init_views(sel_car_views, 1, screen_get_fb_width(), 0x1E0);
        sels_init_views(sel_rob_views, 1, screen_get_fb_width(), 0x1E0);
    }
    if (!(gs->flags & (1U << 31))) {
        const char *names[1] = {"SEL_WAIT"};

        switch (shift) {
        case 0:
            mask = 1U << 31;
            break;
        case 1:
            mask = 0x40000000;
            break;
        case 2:
            mask = 0x20000000;
            break;
        case 3:
            mask = 0x10000000;
            break;
        default:
            mask = 1U << 31;
            break;
        }
        rob_load(&sel_pilots[player], sels_get_car_chara_id(sel_custom_car_records[8].car),
                   1U << 31, mask);
        for (i = 0; i < (s16)sels_get_partner_num(0x31); i++) {
            rob_load(&sel_partner_robs[player][i], sels_get_partner_chara_id(0x31, i), 1U << 31, mask);
        }
        sels_set_player_rob_motion(index, 0x31, &sel_pilots[player], sel_partner_robs[player], 0,
                    names, 1);
    }
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelMagCardDataDisp", (TaskCallback)SelMagCardDataDisp, 0, 8);
    if (sel_magcard_load_state == 1) {
        sels_set_time_limit(0x1E0);
    } else {
        sels_set_time_limit(0xF0);
    }
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = (-1);
    sound_se_play(0xA9100100);
    gs->flags |= 0x800;
    race_select.show_button_guide = 1;
}
/* fzgx:end sel_magcard_data_init */

/* fzgx:begin sel_magcard_data_main */
#include "game/pad.h"
/* globals.h has no field at race_select+0x98 (padding there); retail reads it as a word */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

static inline u16 sel_get_pressed_buttons(s16 port) {
    return pad_buttons[port].pressed.buttons;
}

void sel_magcard_data_main(void) {
    s16 count;
    s16 index;
    s32 done;
    s16 step;
    RaceSelect *gs;
    s16 player;
    s16 i;
    s16 j;
    s16 k;
    s16 n;

    index = race_select.port;
    count = 0;
    step = sel_get_screen_step( &race_select, mode_current_submode);
    done = 0;
    if (game_mode_frame_count == 0x78) {
        sound_se_play(0xA9122000);
    }
    gs = &race_select;
    if (!(gs->flags & (1U << 31))) {
        player = index;
        RobExec(&sel_pilots[player]);
        for (i = 0; i < (s16)sels_get_partner_num(race_select.players[player].car);
             i++) {
            RobExec(&sel_partner_robs[player][i]);
        }
    }
    if (sel_next_screen == -1) {
        fade_is_active();
    }
    if (sel_is_input_blocked()) {
        return;
    }
    if (((s32)sel_next_screen) != -1) {
        s32 v = sel_next_screen;

        sel_next_screen = (-1);
        mode_next_submode = v;
        return;
    }
    if (sel_magcard_load_state == 1) {
        switch (step) {
        case 0:
            for (j = 0; j < 4; j++) {
                if (pad_status[j].err == -1) {
                    continue;
                }
                if (PPC_RLWNM(race_select.player_bits, (j + 1) & 31, 31, 31) == 0) {
                    continue;
                }
                if (PAD_BIT(sel_get_pressed_buttons(index), 8)) {
                    count++;
                }
                if (PAD_BIT(sel_get_pressed_buttons(index), 8)) {
                    sels_set_player_decision(j, 0, 1);
                }
            }
            if (count != 0 || (0x1E0 - (sels_get_time_left())) > 0xF0 || sels_is_time_over() != 0) {
                sel_advance_screen_step( &race_select, mode_current_submode);
                sels_set_player_decision(index, 0, 1);
            }
            break;
        case 1:
            for (k = 0; k < 4; k++) {
                if (pad_status[k].err == -1) {
                    continue;
                }
                if (PPC_RLWNM(race_select.player_bits, (k + 1) & 31, 31, 31) == 0) {
                    continue;
                }
                if (PAD_BIT(sel_get_pressed_buttons(index), 8)) {
                    count++;
                }
                if (PAD_BIT(sel_get_pressed_buttons(index), 8)) {
                    sels_set_player_decision(k, 0, 1);
                    sels_save_screen_change_time();
                }
            }
            if (count != 0 || sels_is_time_over() != 0) {
                sel_advance_screen_step( &race_select, mode_current_submode);
                done = 1;
            }
            break;
        }
    } else {
        for (n = 0; n < 4; n++) {
            if (pad_status[n].err == -1) {
                continue;
            }
            if (PPC_RLWNM(race_select.player_bits, (n + 1) & 31, 31, 31) == 0) {
                continue;
            }
            if (PAD_BIT(sel_get_pressed_buttons(index), 8)) {
                count++;
            }
            if (PAD_BIT(sel_get_pressed_buttons(index), 8)) {
                sels_set_player_decision(n, 0, 1);
                sels_save_screen_change_time();
            }
        }
        if (count != 0 || sels_is_time_over() != 0) {
            done = 1;
        }
    }
    if (done == 1) {
        sel_next_screen = ((gs->flags & 0x2000) ? 0x15 : 0xE);
        sels_set_time_limit(0);
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        sound_fade_flags |= 0x24;
        race_select.show_button_guide = 0;
    }
}
/* fzgx:end sel_magcard_data_main */

/* fzgx:begin sel_magcard_data_exit */

void sel_magcard_data_exit(void) {
    Rob *rob;
    RaceSelect *state;
    int port;
    s16 index;
    u32 flags;
    s16 *rec;
    s32 i;
    s16 count;

    state = &race_select;
    port = state->port;
    index = port;
    flags = state->flags;
    rec = (s16 *)((u8 *)state + (index << 5));
    count = *(rec += 7); /* players[index].car */

    if ((flags & (1u << 31)) == 0) {
        rob = sel_pilots;
        rob += index;
        rob_free(rob);
        rob = sel_partner_robs[0];
        rob += index * 2;
        i = 0;
        while ((s16)i < (s16)sels_get_partner_num(count)) {
            rob_free(rob);
            rob++;
            i++;
        }
    }

    flags = state->flags;
    if ((flags & (1u << 31)) == 0) {
        sels_free_views(sel_car_views, 1);
        sels_free_views(sel_rob_views, 1);
    }

    if (sel_disp_event != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }

    sel_free_custom_car_parts(sel_custom_car_models, (0));
    if (car_common_textures != 0) {
        av_load_free_texture_list(car_common_textures);
        car_common_textures = 0;
    }

    *rec = -1;
    flags = state->flags;
    state->flags = flags & 0xfffff7ff;
}

/* fzgx:end sel_magcard_data_exit */

/* fzgx:begin sel_magcard_buy_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_magcard_buy_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelMagCardBuyDisp", (TaskCallback)SelMagCardBuyDisp, 0, 8);
    sels_set_time_limit(480);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = (-1);
}
/* fzgx:end sel_magcard_buy_init */

/* fzgx:begin sel_magcard_buy_main */
void sel_magcard_buy_main(void) {
    s16 j;
    s16 i;

    if (sel_next_screen == -1) {
        fade_is_active();
    }
    if (sel_is_input_blocked()) {
        return;
    }
    if (sel_next_screen != -1) {
        mode_next_submode = sel_next_screen;
        sel_next_screen = -1;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (pad_status[i].err != -1 && PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31) &&
            PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 8)) {
            sels_set_player_decision(i, 2, 1);
        }
    }
    if (PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 8)) {
        sels_set_time_limit(0);
    }
    for (j = 0; j < 4; j++) {
        if (pad_status[j].err != -1 && PPC_RLWNM(race_select.player_bits, (j + 1) & 31, 31, 31) &&
            PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 12)) {
            sels_set_player_decision(j, 2, 1);
        }
    }
    if (PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 12) || sels_is_time_over() != 0) {
        sel_next_screen = 24;
        sels_set_time_limit(0);
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        if (sel_next_screen == 14) {
            sound_fade_flags |= 36;
        }
    }
}
/* fzgx:end sel_magcard_buy_main */

/* fzgx:begin sel_magcard_buy_exit */
void sel_magcard_buy_exit(void) {
    s32 disp_event = sel_disp_event;

    if (disp_event != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
}
/* fzgx:end sel_magcard_buy_exit */

/* fzgx:begin sel_mag_name_input_init */
void sel_mag_name_input_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelMagNameInputDisp", (TaskCallback)SelMagNameInputDisp, 0, 8);
    sels_set_time_limit(3600);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = -1;
    race_select.show_button_guide = 1;
    name_entry_init(sel_main_event_manager, sel_draw_event_manager, race_select.port);
}
/* fzgx:end sel_mag_name_input_init */

/* fzgx:begin sel_mag_name_input_main */
void sel_mag_name_input_main(void) {
    s32 is_blocked;

    if (sel_next_screen == -1) {
        fade_is_active();
    }

    if ((race_select.slide_flags & ((u32)1 << 31)) != 0 &&
        (race_select.slide_flags & 0x40000000) == 0 &&
        (race_select.flags & 0x8) == 0) {
        is_blocked = 1;
    } else if (fade_is_active() != 0) {
        is_blocked = 1;
    } else {
        is_blocked = 0;
    }

    if (is_blocked == 0) {
        if ((sel_next_screen) != -1) {
            s32 next_screen = sel_next_screen;
            sel_next_screen = -1;
            mode_next_submode = next_screen;
        } else {
            if (sels_is_time_over() != 0) {
                sels_set_time_limit(0);
                name_entry_confirm();
            }
            if (name_entry_update() != 0) {
                race_select.show_button_guide = 0;
                sels_set_time_limit(0);
                fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                sel_screen_frame_counter = 0;
                sel_next_screen = 0x19;
            }
        }
    }
}
/* fzgx:end sel_mag_name_input_main */

/* fzgx:begin sel_mag_name_input_exit */
void sel_mag_name_input_exit(void) {
    name_entry_exit();
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = ((u32)-1);
    }
}
/* fzgx:end sel_mag_name_input_exit */

/* fzgx:begin sel_challenger_standby_init */
void sel_challenger_standby_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelChallengerStandbyDisp", (TaskCallback)SelChallengerStandbyDisp, 0, 8);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sels_set_time_limit(900);
    race_select.screen_states->opponent_waiting = 0;
    sel_next_screen = -1;
    sound_bgm_play_new(sound_streams->bgm, 0x1F);
    sel_challenger_standby_frames = 180;
    sel_challenger_standby_is_over = 0;
}
/* fzgx:end sel_challenger_standby_init */

/* fzgx:begin sel_challenger_standby_main */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_challenger_standby_main(void) {
    u8 result;
    s32 is_blocked;

    if (sel_next_screen == -1) {
        fade_is_active();
    }

    if ((race_select.slide_flags & 0x80000000) != 0 &&
        (race_select.slide_flags & 0x40000000) == 0 &&
        (race_select.flags & 8) == 0) {
        is_blocked = 1;
    } else {
        if (fade_is_active() != 0) {
            is_blocked = 1;
        } else {
            is_blocked = 0;
        }
    }

    if (is_blocked == 0) {
        if (((s32)sel_next_screen) != -1) {
            s16 value = sel_next_screen;
            sel_next_screen = (-1);
            mode_next_submode = value;
        } else {
            result = link_stub_one();
            if (result != 0 || sel_challenger_standby_frames < 0xb4) {
                if (sel_challenger_standby_frames != 0) {
                    sel_challenger_standby_frames--;
                }
            }
            if (sels_get_time_left() == 0x12c) {
                sound_se_play(0xA9122100u);
            }
            if (sels_is_time_over() != 0) {
                sel_challenger_standby_is_over = 1;
                race_select.screen_states->opponent_waiting = 1;
                if (result == 0) {
                    if (sel_challenger_standby_frames != 0) {
                        return;
                    }
                }
                if (sel_is_challenger_standby_done() != 0) {
                    sel_next_screen = (0xf);
                    fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                    sel_screen_frame_counter = 0;
                    sound_fade_flags |= 0x24;
                }
            }
        }
    }
}
/* fzgx:end sel_challenger_standby_main */

/* fzgx:begin sel_is_challenger_standby_done */
u8 sel_is_challenger_standby_done(void) {
    if (fade_is_active() != 0) {
        return 1;
    }
    if (sel_challenger_standby_is_over == 0) {
        return 0;
    }
    if ((link_stub_zero_c() == 0 && link_is_state(0x10) == 0) || sel_challenger_standby_frames != 0) {
        return 0;
    }
    return 1;
}
/* fzgx:end sel_is_challenger_standby_done */

/* fzgx:begin sel_challenger_standby_exit */
void sel_challenger_standby_exit(void) {
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
    sound_bgm_play_new(sound_streams->bgm, 0x2d);
}
/* fzgx:end sel_challenger_standby_exit */

/* fzgx:begin sel_challenger_wait_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_challenger_wait_init(void) {
    s32 lab_t0;

    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelChallengerWaitDisp", (TaskCallback)SelChallengerWaitDisp, 0, 8);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = (0);
    lab_t0 = 0x384;
    sels_set_time_limit(lab_t0);
    race_select.screen_states->opponent_waiting = 0;
    sel_next_screen = (-1);
    sound_bgm_play_new(sound_streams->bgm, 0x1f);
    bitmap_load(2);
}
/* fzgx:end sel_challenger_wait_init */

/* fzgx:begin sel_challenger_wait_main */
void sel_challenger_wait_main(void) {
    s32 is_blocked;
    u32 flags;

    if (sel_next_screen == -1) {
        fade_is_active();
    }

    flags = race_select.slide_flags;
    if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0 && (race_select.flags & 8) == 0) {
        is_blocked = 1;
    } else if (fade_is_active() != 0) {
        is_blocked = 1;
    } else {
        is_blocked = 0;
    }

    if (is_blocked != 0) {
        return;
    }

    if (sel_next_screen != -1) {
        mode_next_submode = sel_next_screen;
        sel_next_screen = -1;
        return;
    }

    if ((pad_buttons[race_select.port].pressed.buttons >> 12) & 1) {
        race_select.mode = 9;
        sel_apply_mode_settings(&race_select);
        sel_next_screen = 26;
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        if (sel_next_screen != 21) {
            sound_fade_flags |= 0x24;
        }
    } else if (sels_is_time_over() != 0 && link_is_state(13) == 0 && link_is_state(15) == 0) {
        race_select.flags |= 0x4000000;
    }
}
/* fzgx:end sel_challenger_wait_main */

/* fzgx:begin sel_challenger_wait_exit */
void sel_challenger_wait_exit(void) {
    bitmap_free(2);
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
}
/* fzgx:end sel_challenger_wait_exit */

/* fzgx:begin sel_caution_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_caution_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = (event_set("SelCautionDisp", (TaskCallback)SelCautionDisp, 0, 8));
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = (-1);
    sels_set_time_limit(0x1e0);
    race_select.flags |= 0x800;
    sound_se_play(0xa9121500);
}
/* fzgx:end sel_caution_init */

/* fzgx:begin sel_caution_main */


void sel_caution_main(void) {
    u32 slide_flags;
    int is_blocked;
    s16 end_index;
    s16 confirm_count = 0;

    if ((s32)(*(struct S14 *)(&sel_next_screen)).f == -1) {
        fade_is_active();
    }
    slide_flags = race_select.slide_flags;
    if ((slide_flags & 0x80000000) != 0 && (slide_flags & 0x40000000) == 0 &&
        (race_select.flags & 8) == 0) {
        is_blocked = 1;
    } else {
        if (fade_is_active() != 0) is_blocked = 1;
        else is_blocked = 0;
    }
    if (is_blocked != 0) return;
    if (sel_next_screen != -1) {
        mode_next_submode = sel_next_screen;
        sel_next_screen = -1;
        return;
    }
    {
    s16 port_index;
    port_index = 0;
    while (port_index < 4) {
        if (pad_status[port_index].err != -1 &&
            PPC_RLWNM(race_select.player_bits, (port_index + 1) & 31, 31, 31) != 0) {
            if (PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 8) != 0)
                confirm_count = (confirm_count + 1);
            if (PAD_BIT(pad_buttons[race_select.port].pressed.buttons, 8) != 0)
                sels_set_player_decision(port_index, 2, 1);
        }
        port_index++;
    }
    end_index = port_index;
    }
    if ((confirm_count != 0 && sels_get_time_left() < 300) || sels_is_time_over() != 0) {
        sels_set_time_limit(0);
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        (*(struct S14 *)(&sel_next_screen)).f = 31;
    }
}

/* fzgx:end sel_caution_main */

/* fzgx:begin sel_caution_exit */
void sel_caution_exit(void) {
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
    race_select.flags &= ~0x00000800;
}
/* fzgx:end sel_caution_exit */

/* fzgx:begin sel_card_all_init */
s32 sel_memcard_load_event = -1;

void sel_card_all_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelCardAllDisp", (TaskCallback)SelCardAllDisp, NULL, 8);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = -1;
    sels_set_time_limit(900);
    race_select.screen_states->confirmed = 0;
    race_select.screen_states->alt_next_screen = 0;
    if (memcard_enabled != 0) {
        memcard_forget_game_card();
        event_set_manager(sel_main_event_manager);
        sel_memcard_load_event = event_set("memcard_load_calc", (TaskCallback)memcard_load_calc, &sel_card_load_calc_arg, 8);
    }
    sound_bgm_play_new(sound_streams->bgm, 3);
    race_select.screen_states->sound_delay = 0x4F;
}
/* fzgx:end sel_card_all_init */

/* fzgx:begin sel_card_all_main */


void sel_card_all_main(void) {
    u32 slide_flags_now;
    RaceSelect *st;
    s32 is_blocked;
    s16 count = 0;
    s16 i;
    u8 flag;

    mode_next_submode = 14;
    st = &race_select;
    if ((((SelCardScreenView *)st->screen_states))->sound_delay != 0) {
        st->screen_states->sound_delay--;
        if ((((SelCardScreenView *)st->screen_states))->sound_delay == 0) {
            sound_se_play(0xA9121E00);
        }
    }
    if ((sel_next_screen) == -1) {
        fade_is_active();
    }
    if (((slide_flags_now = race_select.slide_flags) & 0x80000000) != 0 &&
        (slide_flags_now & 0x40000000) == 0 &&
        (race_select.flags & 0x8) == 0) {
        is_blocked = 1;
    } else if (fade_is_active() != 0) {
        is_blocked = 1;
    } else {
        is_blocked = 0;
    }
    if (is_blocked == 0) {
        if ((sel_next_screen) != -1) {
            s32 value = sel_next_screen;
            sel_next_screen = (-1);
            mode_next_submode = value;
        } else {
            for (i = 0; i < 4; i++) {
                if (pad_status[i].err != -1) {
                    if (PPC_RLWNM(race_select.player_bits, ((i + 1) & 31), 31, 31) != 0) {
                        if (PAD_BIT((pad_buttons[(race_select.port)]).pressed.buttons, 12) != 0) {
                            count++;
                        }
                        if (PAD_BIT((pad_buttons[(race_select.port)]).pressed.buttons, 12) != 0) {
                            sels_set_player_decision(i, 0, 1);
                        }
                    }
                }
            }
            if (count != 0 || sels_is_time_over() != 0) {
                (((SelCardScreenView *)st->screen_states))->confirmed = 1;
                sels_set_time_limit(0);
            }
            if (count != 0 || sels_is_time_over() != 0) {
                sels_set_time_limit(0);
                flag = (((SelCardScreenView *)st->screen_states))->alt_next_screen;
                sel_next_screen = (0x19 + ((-flag | flag) >> 31));
                fade_begin(0, sel_fade_frames, sel_draw_event_manager);
                sel_screen_frame_counter = 0;
            }
        }
    }
}


/* fzgx:end sel_card_all_main */

/* fzgx:begin sel_card_all_exit */
void sel_card_all_exit(void) {
    if (sel_disp_event != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
    if (sel_memcard_load_event != -1) {
        event_set_manager(sel_main_event_manager);
        event_remove(sel_memcard_load_event);
        sel_memcard_load_event = -1;
    }
}
/* fzgx:end sel_card_all_exit */

/* fzgx:begin sel_count_controllers */
int sel_count_controllers(void) {
    int count = 0;
    u32 value;
    s16 i = 0;

    while (i < 4) {
        value = pad_si_types[i];

        if (value == 0x09000000 ||
            value == 0x88000000 ||
            value == 0x8B100000 ||
            value == 0x08000000) {
            count++;
        }
        i++;
    }

    return count;
}
/* fzgx:end sel_count_controllers */

/* fzgx:begin sel_load_vehicle_archive */
void sel_load_vehicle_archive(SelCarEntry *cars) {
    s16 i;

    if (race_select.flags & 0x2000000u) {
        if (sel_vehicle_archive[0] == -1) {
            char out[0x20];
            char str[0x20];
            u32 buf[8];
            u32 one = 1;

            mem_util_set(buf, 0, 0x20);
            i = sel_car_color;
            ((SelEnt *)buf)->id = 6;
            ((SelEnt *)buf)->color_mask = (one << i);
            ((SelEnt *)buf)->lod_mask = one << sel_car_lod;
            sprintf(out, "vehicle/%s_e.arc.lz", car_get_file_name(6, str, 0));
            sel_vehicle_archive[0] = archive_load(out);
            if (car_common_textures == 0) {
                archive_change_dir("vehicle/");
                car_common_textures = mdlload_texture_list("carcmntex.tpl");
                archive_change_dir("..");
            }
            archive_set_enabled(1);
            archive_change_dir("vehicle/");
            car_load(buf, (u8 *)&cars[6]);
            archive_change_dir("..");
            archive_set_enabled(0);
            cars[6].archive_id = sel_vehicle_archive[0];
        }
    } else if (sel_vehicle_archive[0] == -1) {
        SelEnt entries[41];
        i = 0;
        {
            SelEnt *p = entries;
            u32 zero = i;
            u32 one = 1;

            while (i < 41) {
                car_init_load_entry(i, (u8 *)p);
                p->index = i;
                i++;
                p->color_mask = zero;
                p->color_mask = p->color_mask | (one << sel_car_color);
                p->lod_mask = one << sel_car_lod;
                p++;
            }
            sel_vehicle_archive[0] = archive_load("vehicle/vehicle_sel.arc.lz");
            archive_set_enabled(1);
            car_load_array((u8 *)cars, (u8 *)entries, 41);
            archive_set_enabled(0);
            for (i = 0; i < 41; i++) {
                cars[i].archive_id = sel_vehicle_archive[0];
            }
        }
    }
}
/* fzgx:end sel_load_vehicle_archive */

/* fzgx:begin sel_load_custom_car_parts */
void sel_load_custom_car_parts(MachineParts *context, MachineParts *records) {
    MachineRecord *entry;
    s16 i;
    u32 one;

    if (race_select.flags & ((u32)1 << 31)) {
        return;
    }

    i = 0;
    one = 1;
    while (i < 9U) {
        entry = &sel_custom_car_records[i];
        if ((entry->flags & ((u32)1 << 31)) &&
            (entry->flags & ((u32)1 << 30))) {
            parts_load_custom_car(entry, context[i], one << sel_custom_car_lod);
        }
        i++;
    }

    if (records != 0) {
        i = 0;
        one = 1;
        while (i < 4) {
            entry = &game_get_machine_records_ptr()[i];
            if ((entry->flags & ((u32)1 << 31)) &&
                (entry->flags & ((u32)1 << 30))) {
                parts_load_custom_car(entry, records[i], one << sel_custom_car_lod);
            }
            i++;
        }
    }
}
/* fzgx:end sel_load_custom_car_parts */

/* fzgx:begin sel_free_vehicle_archive */
void sel_free_vehicle_archive(SelCarEntry *data) {
    s16 i;
    s32 value = sel_vehicle_archive[0];

    if ((race_select.flags & ((u32)1 << 31)) == 0) {
        if (value != -1) {
            archive_set_enabled(1);
            ArchiveSetCurrent(value);
        } else {
            archive_set_enabled(0);
        }

        sels_clear_car_models(data);
        archive_set_enabled(0);

        if (car_common_textures != 0) {
            av_load_free_texture_list(car_common_textures);
            car_common_textures = 0;
        }

        if (value != -1) {
            ArchiveFreeARC(value);
            sel_vehicle_archive[0] = -1;
        }

        for (i = 0; i < 41; i++) {
            data[i].archive_id = sel_vehicle_archive[0];
        }
    }
}
/* fzgx:end sel_free_vehicle_archive */

/* fzgx:begin sel_free_custom_car_parts */
void sel_free_custom_car_parts(MachineParts *first, MachineParts *second) {
    s16 i;
    MachineParts *ptr;

    ptr = first;
    for (i = 0; i < 9U; i++) {
        parts_free_car(*ptr);
        ptr++;
    }

    if (second != 0) {
        ptr = second;
        i = 0;
        for (; i < 4; i++) {
            parts_free_car(*ptr);
            ptr++;
        }
    }
}
/* fzgx:end sel_free_custom_car_parts */

/* fzgx:begin sel_update_mode_menu */
static inline s16 sel_count_controllers_inline(void) {
    s16 i;
    s16 count = 0;
    for (i = 0; i < 4; i++) {
        if (pad_si_types[i] == 0x09000000 || pad_si_types[i] == 0x88000000 ||
            pad_si_types[i] == 0x8B100000 || pad_si_types[i] == 0x08000000) count++;
    }
    return count;
}

void sel_update_mode_menu(RaceSelect *menu) {
    static const struct NavigationTable nav = {{
        {-1, 4, 1, 2, -1, 3, -1, 7},
        {-1, 3, -1, 0, -1, -1, -1, 4},
        {-1, 7, 0, -1, -1, 4, -1, -1},
        {1, 5, -1, 4, -1, -1, 0, 6},
        {0, 6, 3, 7, 1, 5, 2, 8},
        {3, -1, -1, 6, -1, -1, 4, -1},
        {4, -1, 5, 8, 3, -1, 7, -1},
        {2, 8, 4, -1, 0, 6, -1, -1},
        {7, -1, 6, -1, 4, -1, -1, -1},
        {-1, -1, -1, 10, -1, -1, -1, -1},
        {-1, -1, 9, -1, -1, -1, -1, -1},
        {-1, -1, -1, -1, -1, -1, -1, -1},
    }};
    struct NavigationTable nav_copy;
    RaceSelectScreen *screen;
    RaceSelectSlot *slot;
    s16 decide_delta;
    s16 i;
    s16 j;
    s16 direction;

    screen = &menu->screen_states[(s16)(mode_current_submode - 14)];
    slot = &screen->cursors[screen->step];
    nav_copy = nav;

    for (i = 0; i < 4; i++) {
        direction = -1;
        if ((pad_si_types[i] == 0x09000000 || pad_si_types[i] == 0x88000000 ||
             pad_si_types[i] == 0x8B100000 || pad_si_types[i] == 0x08000000) &&
            PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) {
            if ((PAD_BIT(pad_buttons[i].repeat.buttons, 3)) || (PAD_BIT(pad_buttons[i].repeat.analog, 3))) direction = 0;
            if ((PAD_BIT(pad_buttons[i].repeat.buttons, 2)) || (PAD_BIT(pad_buttons[i].repeat.analog, 2))) direction = 1;
            if ((PAD_BIT(pad_buttons[i].repeat.buttons, 0)) || (PAD_BIT(pad_buttons[i].repeat.analog, 0))) direction = 2;
            if ((PAD_BIT(pad_buttons[i].repeat.buttons, 1)) || (PAD_BIT(pad_buttons[i].repeat.analog, 1))) direction = 3;
            if (((PAD_BIT(pad_buttons[i].repeat.buttons, 0)) || (PAD_BIT(pad_buttons[i].repeat.analog, 0))) &&
                ((PAD_BIT(pad_buttons[i].repeat.buttons, 3)) || (PAD_BIT(pad_buttons[i].repeat.analog, 3)))) direction = 4;
            if (((PAD_BIT(pad_buttons[i].repeat.buttons, 0)) || (PAD_BIT(pad_buttons[i].repeat.analog, 0))) &&
                ((PAD_BIT(pad_buttons[i].repeat.buttons, 2)) || (PAD_BIT(pad_buttons[i].repeat.analog, 2)))) direction = 5;
            if (((PAD_BIT(pad_buttons[i].repeat.buttons, 1)) || (PAD_BIT(pad_buttons[i].repeat.analog, 1))) &&
                ((PAD_BIT(pad_buttons[i].repeat.buttons, 3)) || (PAD_BIT(pad_buttons[i].repeat.analog, 3)))) direction = 6;
            if (((PAD_BIT(pad_buttons[i].repeat.buttons, 1)) || (PAD_BIT(pad_buttons[i].repeat.analog, 1))) &&
                ((PAD_BIT(pad_buttons[i].repeat.buttons, 2)) || (PAD_BIT(pad_buttons[i].repeat.analog, 2)))) direction = 7;
            if (direction != -1) {
                s16 next = nav_copy.entry[slot->value][direction];
                if (next != -1) {
                    slot->value = next;
                    sels_save_cursor_move_time(i);
                    sound_se_play(0xA9010000);
                    game_menu_frame_count = 0;
                }
            }
        }
    }
    decide_delta = 0;
    for (j = 0; j < 4; j++) {
        if (pad_status[j].err != -1 &&
            PPC_RLWNM(race_select.player_bits, (j + 1) & 31, 31, 31)) {
            if (PAD_BIT(pad_buttons[j].pressed.buttons, 9)) decide_delta--;
            if ((PAD_BIT(pad_buttons[j].pressed.buttons, 8)) || sels_is_time_over()) decide_delta++;
            if ((PAD_BIT(pad_buttons[j].pressed.buttons, 8)) || sels_is_time_over()) {
                sels_set_player_decision(j, 1, 1);
            } else if (PAD_BIT(pad_buttons[j].pressed.buttons, 9)) {
                sels_set_player_decision(j, 1, 0);
            }
        }
    }
    if (race_select.flags & 0x200) {
        if (decide_delta > 0) {
            menu->mode = slot->value;
            sound_se_play(0xA9010100);
            switch (menu->mode) {
            case 10: sound_se_play(0xA9100300); break;
            case 9: sound_se_play(0xA9100200); break;
            }
            sels_set_time_limit(0);
        }
    } else if (decide_delta > 0) {
        s16 value = slot->value;
        if (value != 0 || sel_count_controllers_inline() >= 2) {
            menu->mode = value;
            sound_se_play(0xA9010100);
            switch (menu->mode) {
            case 10: sound_se_play(0xA9100300); break;
            case 9: sound_se_play(0xA9100200); break;
            }
            sels_set_time_limit(0);
        }
    }
    if (decide_delta < 0 &&
        ((race_select.flags & 0x40000000) == 0 ||
         (race_select.flags & 0x4000) != 0)) {
        sels_save_screen_change_time();
        race_select.flags |= 0x04000000;
        fade_stop();
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        sound_se_play(0xA9010200);
        sound_fade_flags |= 0x24;
    }
    switch (menu->mode) {
    case 3:
        sel_next_screen = 15;
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        break;
    case 4:
        race_select.flags |= 0x08000000;
        race_select.flags |= 0x00200000;
        fade_begin(0, 60, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        sound_fade_flags |= 0x2C;
        sound_stream_fade(44, 60);
        break;
    case 6:
        race_select.flags |= 0x08000000;
        race_select.flags |= 0x00100000;
        fade_begin(0, 60, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        sound_fade_flags |= 0x2C;
        sound_stream_fade(44, 60);
        break;
    case 5:
        race_select.flags |= 0x08000000;
        race_select.flags |= 0x00080000;
        fade_begin(0, 60, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        sound_fade_flags |= 0x2C;
        sound_stream_fade(44, 60);
        break;
    case 7:
        race_select.flags |= 0x08000000;
        race_select.flags |= 0x80;
        fade_begin(0, 60, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        sound_fade_flags |= 0x2C;
        sound_stream_fade(44, 60);
        break;
    case 8:
        race_select.flags |= 0x08000000;
        race_select.flags |= 0x40;
        fade_begin(0, 60, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        sound_fade_flags |= 0x2C;
        sound_stream_fade(44, 60);
        break;
    case 9:
        if (((pad_buttons[race_select.port].held.analog >> 8) & 1) || !(u8)link_stub_zero_a()) {
            link_stub_noop();
            sel_next_screen = (15);
        } else {
            sel_next_screen = (21);
        }
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        break;
    case 10:
        sel_next_screen = 15;
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        break;
    default:
        switch (menu->mode) {
        case 0:
            sel_start_slide(1, 0, 30, 10);
            menu->player_num = menu->player_num < 2 ? 2 :
                (menu->player_num > sel_count_controllers_inline() ? sel_count_controllers_inline() : menu->player_num);
            break;
        case 1:
        case 11:
            sel_start_slide(1, 0, 30, 6);
            break;
        case 2:
            sel_start_slide(1, 0, 30, 18);
            break;
        }
        break;
    }
}
/* fzgx:end sel_update_mode_menu */

/* fzgx:begin sel_update_time_attack_menu */

s16 sel_update_time_attack_menu(RaceSelect *state) {
    s32 res;
    s32 sum;
    s16 old;
    s16 counter;
    s16 i;

    old = sel_time_attack_cursor;
    counter = 0;
    for (i = 0; i < 4; i++) {
        if (pad_status[i].err == -1) {
            continue;
        }
        if (PPC_RLWNM(race_select.player_bits, ((i + 1) & 31), 31, 31) != 0) {
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 3) ||
                PAD_BIT(pad_buttons[i].repeat.analog, 3)) {
                counter--;
            }
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 2) ||
                PAD_BIT(pad_buttons[i].repeat.analog, 2)) {
                counter++;
            }
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 2) ||
                PAD_BIT(pad_buttons[i].repeat.analog, 2)) {
                sels_save_cursor_move_time(i);
            } else if (PAD_BIT(pad_buttons[i].repeat.buttons, 3) ||
                       PAD_BIT(pad_buttons[i].repeat.analog, 3)) {
                sels_save_cursor_move_time(i);
            }
        }
    }

    sum = sel_time_attack_cursor + counter;
    if (sum < 0) {
        res = 0;
    } else {
        res = 1;
        if (sum <= 1) {
            res = sum;
        }
    }
    sel_time_attack_cursor = res;
    if ((s16)res != old) {
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    return sel_time_attack_cursor;
}
/* fzgx:end sel_update_time_attack_menu */

/* fzgx:begin sel_update_player_num_menu */

void sel_update_player_num_menu(SelPlayerNumMenu *obj) {
    s16 count;
    s16 delta = 0;
    s16 j;
    s32 t;
    s32 c;
    count = sel_count_controllers_inline();

    for (j = 0; j < 4; j++) {
        if (pad_status[j].err == -1) {
            continue;
        }

        if (PPC_RLWNM(race_select.player_bits, (j + 1) & 31, 31, 31) != 0) {
            if (PAD_BIT(pad_buttons[j].repeat.buttons, 3) ||
                PAD_BIT(pad_buttons[j].repeat.analog, 3)) {
                delta--;
            }

            if (PAD_BIT(pad_buttons[j].repeat.buttons, 2) ||
                (((1) & ((pad_buttons[j].repeat.analog >> 2))))) {
                delta++;
            }

            if (PAD_BIT(pad_buttons[j].repeat.buttons, 2) ||
                PAD_BIT(pad_buttons[j].repeat.analog, 2)) {
                sels_save_cursor_move_time(j);
            } else if (PAD_BIT(pad_buttons[j].repeat.buttons, 3) ||
                       PAD_BIT(pad_buttons[j].repeat.analog, 3)) {
                sels_save_cursor_move_time(j);
            }
        }
    }

    if ((race_select.flags & 0x200) != 0) {
        c = count;
        t = ((obj->player_num) + delta);
        if (t > c) {
            t = 0;
        } else if (t < 0) {
            t = c;
        }
        obj->player_num = t;
    } else {
        c = count;
        t = ((obj->player_num) + delta);
        if (t > c) {
            t = 2;
        } else if (t < 2) {
            t = c;
        }
        obj->player_num = t;
    }

    if (delta != 0) {
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }

    if (obj->mode == 0) {
        obj->car_num = obj->player_num;
        if (obj->player_num == 1) {
            obj->car_num = 30;
        }
    }
}

/* fzgx:end sel_update_player_num_menu */

/* fzgx:begin sel_update_car_num_menu */

/* Number of ports with a controller. F-Zero AX calls such a function here and never reads the result; only the loop
 * is left. */
static inline s32 sel_count_pads(void) {
    s32 n = 0;
    s16 i;
    PADStatus *pad = pad_status;

    for (i = 0; i < 4; i++, pad++) {
        if (pad->err != -1) {
            n++;
        }
    }
    return n;
}

void sel_update_car_num_menu(RaceSelect *menu) {
    s16 dir = 0;
    s32 pad_count = 0;
    s32 max_in;
    s16 max;
    s16 port;
    s32 min;
    s32 lower;
    s32 value;
    s32 wrap;

    max_in = 30;
    if (menu->flags & 2) {
        max_in = sel_max_car_num;
    }
    max = (s16)max_in;
    pad_count = sel_count_pads();
    for (port = 0; port < 4; port++) {
        if (pad_status[port].err != -1 && PPC_RLWNM(race_select.player_bits, (port + 1) & 31, 31, 31)) {
            if (PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3)) {
                dir--;
            }
            if (PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2)) {
                dir++;
            }
            if (PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2)) {
                sels_save_cursor_move_time(port);
            } else if (PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3)) {
                sels_save_cursor_move_time(port);
            }
        }
    }
    value = menu->car_num + dir;
    wrap = max;
    if (value > max) {
        value = 1;
        if (menu->player_num > 1) {
            value = menu->player_num;
        }
    } else {
        lower = menu->player_num;
        min = 1;
        if (lower > 1) {
            min = lower;
        }
        if (value < min) {
            value = wrap;
        }
    }
    menu->car_num = value;
    if (dir != 0) {
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
}

/* fzgx:end sel_update_car_num_menu */

/* fzgx:begin sel_update_class_menu */

void sel_update_class_menu(RaceSelect *state) {
s32 master_unlocked;
s16 delta;
s16 i;
s32 out;
s32 next_class_id;
s32 next_basic_class_id;
master_unlocked = game_progress_is_master_class_unlocked() ? 1 : 0;
delta = 0;
for (i = 0; i < 4; i++) {
if (pad_status[i].err != -1 &&
PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) {
if (PAD_BIT(pad_buttons[i].repeat.buttons, 3) || PAD_BIT(pad_buttons[i].repeat.analog, 3)) {
delta--;
}
if (PAD_BIT(pad_buttons[i].repeat.buttons, 2) || PAD_BIT(pad_buttons[i].repeat.analog, 2)) {
delta++;
}
if (PAD_BIT(pad_buttons[i].repeat.buttons, 2) || PAD_BIT(pad_buttons[i].repeat.analog, 2)) {
sels_save_cursor_move_time(i);
} else if (PAD_BIT(pad_buttons[i].repeat.buttons, 3) || PAD_BIT(pad_buttons[i].repeat.analog, 3)) {
sels_save_cursor_move_time(i);
}
}
}
if (master_unlocked) {
next_class_id = state->class_id + delta;
if (next_class_id > 3) out = 0;
else {
out = 3;
if (next_class_id >= 0) out = next_class_id;
}
state->class_id = out;
} else {
next_basic_class_id = state->class_id + delta;
if (next_basic_class_id > 2) out = 0;
else {
out = 2;
if (next_basic_class_id >= 0) out = next_basic_class_id;
}
state->class_id = out;
}
state->chosen_class_id = state->class_id;
if (delta != 0) {
sound_se_play(0xA9010000);
game_menu_frame_count = 0;
}
}

/* fzgx:end sel_update_class_menu */

/* fzgx:begin sel_is_cup_available */
inline int sel_is_cup_available(s16 cup) {
    if ((race_select.flags & 0x200) != 0) {
        if (cup == 0) {
            return 1;
        }
        if (cup >= 1 && cup <= 3) {
            return 1;
        }
        if (cup == 4) {
            if (game_progress_is_diamond_cup_unlocked() != 0) {
                return 1;
            }
        }
        if (cup == 5) {
            if (game_progress_is_ax_cup_unlocked(race_select.mode == 1) != 0) {
                return 1;
            }
        }
    } else {
        if (cup >= 1 && cup <= 3) {
            return 1;
        }
        if (cup == 4) {
            if (game_progress_is_diamond_cup_unlocked() != 0) {
                return 1;
            }
        }
        if (cup == 5) {
            if (game_progress_is_ax_cup_unlocked(race_select.mode == 1) != 0) {
                return 1;
            }
        }
    }

    return 0;
}
/* fzgx:end sel_is_cup_available */

/* fzgx:begin sel_update_cup_menu */
#include "game/pad.h"
/* Wraps value around the inclusive range [min, max]. */
#define SEL_WRAP(value, min, max) ((value) > (max) ? (min) : (value) < (min) ? (max) : (value))

void sel_update_cup_menu(RaceSelect *state) {
    s16 delta = 0;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (pad_status[i].err != -1 && PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) {
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 0) || PAD_BIT(pad_buttons[i].repeat.analog, 0)) {
                delta--;
            }
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 1) || PAD_BIT(pad_buttons[i].repeat.analog, 1)) {
                delta++;
            }
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 1) || PAD_BIT(pad_buttons[i].repeat.analog, 1)) {
                sels_save_cursor_move_time(i);
            } else if (PAD_BIT(pad_buttons[i].repeat.buttons, 0) || PAD_BIT(pad_buttons[i].repeat.analog, 0)) {
                sels_save_cursor_move_time(i);
            }
        }
    }
    if (delta != 0) {
        if (state->flags & 0x40000000) {
            state->cup = SEL_WRAP(state->cup + delta, 6, 8);
        } else {
            do {
                state->cup = SEL_WRAP(state->cup + delta, 0, 10);
            } while (!sel_is_cup_available(state->cup));
        }
        state->index_in_cup = 0;
        sound_se_play(0xa9010000);
    }
}
/* fzgx:end sel_update_cup_menu */

/* fzgx:begin sel_validate_course_cursor */
#define WRAP(v, max) ((v) > (max) ? 0 : (v) < 0 ? (max) : (v))

/* One cursor step along the current row (cup 0: the flat list 0..0x6E; else the grid columns 0..5), skipping
 * locked or empty entries. Retail carries this code twice, expanded in sel_validate_course_cursor (step 0) and sel_update_course_menu: the
 * same opcode sequence (registers differ; 120 opcodes in order, 34 of them operand-identical). */
static inline void sel_cursor_step(RaceSelect *cursor, s32 dir) {
    s32 move_;
    s16 fmove;
    s8 tries;
    s16 step;
    s16 steps;
    s32 next;
    s32 skip;
    move_ = dir;
    if (cursor->cup == 0) {
        /* flat list 0..0x6E, skipping locked entries */
        fmove = dir;
        next = cursor->course;
        next = next < 0 ? 0 : next > 0x6E ? 0x6E : next;
        if ((cursor->flags & 2) && fmove == 0 && (*(s8 (*)[])&(*(u8 (*)[0x1A0])&sel_is_course_selectable))[next] == 0) {
            fmove = 1;
        }
        steps = PPC_ABS(fmove);
        step = fmove < 0 ? -1 : fmove > 0;
        while (steps-- > 0) {
            next = WRAP(next + step, 0x6E);
            if (cursor->flags & 2) {
                while ((*(s8 (*)[])&(*(u8 (*)[0x1A0])&sel_is_course_selectable))[next] == 0) {
                    next = WRAP(next + step, 0x6E);
                }
            }
        }
        cursor->index_in_cup = next;
        cursor->course = cursor->index_in_cup;
    } else {
        /* grid row: columns 0..5, skipping empty or locked slots */
        tries = 0;
        do {
            skip = 0;
            cursor->index_in_cup = WRAP(cursor->index_in_cup + move_, 5);
            cursor->course = sels_get_cup_course(cursor->cup, cursor->index_in_cup);
            if (cursor->course == -1 && move_ == 0) {
                move_ = 1;
            }
            if (cursor->cup == 5 &&
                ((cursor->index_in_cup == 5 && game_progress_is_course_owned(0) == 0) ||
                 (cursor->index_in_cup != 5 && game_progress_is_course_owned(cursor->index_in_cup + 1) == 0))) {
                skip = 1;
                if (move_ == 0) {
                    move_ = skip;
                }
            }
            tries++;
        } while ((cursor->course == -1 || (*(s8 (*)[])&(*(u8 (*)[0x1A0])&sel_is_course_selectable))[cursor->course] == 0 || skip) && tries < 6);
    }

}

void sel_validate_course_cursor(RaceSelect *cursor) {
    sel_cursor_step(cursor, 0);
    if (race_select.mode != 1) {
        sel_wait_for_loads();
    }
    if (race_select.mode != 1 && (cursor->flags & 0x80000000) == 0) {
        stage_load_select(cursor->course);
    }
}
/* fzgx:end sel_validate_course_cursor */

/* fzgx:begin sel_update_course_menu */
#include "game/pad.h"

void sel_update_course_menu(RaceSelect *cursor) {
    s16 i;
    s32 dir;
    s16 old;
    dir = 0;
    for (i = 0; i < 4; i++) {
        if (pad_status[i].err != -1 && PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31)) {
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 0) || PAD_BIT(pad_buttons[i].repeat.analog, 0)) dir--;
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 1) || PAD_BIT(pad_buttons[i].repeat.analog, 1)) dir++;
            if (PAD_BIT(pad_buttons[i].repeat.buttons, 1) || PAD_BIT(pad_buttons[i].repeat.analog, 1)) sels_save_cursor_move_time(i);
            else if (PAD_BIT(pad_buttons[i].repeat.buttons, 0) || PAD_BIT(pad_buttons[i].repeat.analog, 0)) sels_save_cursor_move_time(i);
        }
    }
    if (race_select.mode == 1) {
        dir = 0;
    }

    old = cursor->course;
    sel_cursor_step(cursor, dir);
    if (old != cursor->course) {
        sound_se_play(0xA9010000);
    }
    sels_update_course_music(cursor->course);
    if (race_select.mode == 10) {
        s16 vdir = 0;
        s16 j;
        for (j = 0; j < 4; j++) {
            if (pad_status[j].err != -1 && PPC_RLWNM(race_select.player_bits, (j + 1) & 31, 31, 31)) {
                if (PAD_BIT(pad_buttons[j].repeat.analog, 8)) vdir--;
                if (PAD_BIT(pad_buttons[j].repeat.analog, 9)) vdir++;
                if (PAD_BIT(pad_buttons[j].repeat.analog, 9)) sels_save_cursor_move_time(j);
                else if (PAD_BIT(pad_buttons[j].repeat.analog, 8)) sels_save_cursor_move_time(j);
            }
        }
        if (vdir != 0) {
            race_select.ghost_choice = WRAP(race_select.ghost_choice + vdir, 3);
            sound_se_play(0xA9010000);
        }
        if (race_select.ghost_choice == 3 && PAD_BIT(pad_any_buttons.held.analog, 8)) {
            race_select.ghost_choice = 5;
        }
        if (race_select.ghost_choice == 5 && !PAD_BIT(pad_any_buttons.held.analog, 8)) {
            race_select.ghost_choice = 3;
        }
    }
    if (dir != 0 && !(cursor->flags & 0x80000000)) {
        stage_load_select(cursor->course);
    }
}
/* fzgx:end sel_update_course_menu */

/* fzgx:begin sel_update_car_map */
static inline void sel_queue_free_stream_buffer(void) {
    load_queue_reset_stream_buffer();
    sel_stream_buffer_free_queued = 1;
    load_queue_call(sel_free_stream_buffer, &sel_stream_buffer);
}

static inline s16 sel_get_saved_car(s16 who) {
    MachineRecord *save = &game_get_machine_records_ptr()[who];

    if (race_select.flags & 0x40000000) {
        save = &game_get_machine_records_ptr()[car_get_own_player_index()];
    }
    return -1;
}

static inline void sel_set_player_custom_car(s16 player) {
    s16 *slot;
    s16 custom;
    MachineRecord *src;
    u8 value;
    s16 idx;

    idx = player;
    if (race_select.flags & 0x40000000) {
        idx = 0;
    }
    slot = &race_select.players[idx].car;
    if (*slot != -1 && (custom = *slot - 41) >= 0) {
        src = &sel_custom_car_records[custom];
        if (src->flags & 0x80000000) {
            if (race_select.flags & 0x40000000) {
                game_set_machine_record(car_get_own_player_index(), src);
                value = *slot;
                game_get_machine_records_ptr()[car_get_own_player_index()].entrant.car = value;
            } else {
                game_set_machine_record(idx, src);
                value = *slot;
                game_get_machine_records_ptr()[idx].entrant.car = value;
            }
            if (!(race_select.flags & 0x20000000)) {
                *slot = idx + 0x36;
            }
        }
    }
}

s16 sel_update_car_map(RaceSelect *setup) {
    s16 count;
    RaceSelectScreen *screen;
    s16 i;
    s16 j;
    s16 k;
    s16 vehicle;
    s16 next;
    s16 ready;
    s16 machine;
    s16 dx;
    s16 dy;
    s16 cur;
    s16 who;
    s16 custom;
    GamePad *pad;
    SelPilotViewLoadState *view_load;
    RaceSelectRecord *rec;
    s16 *slot;
    s64 used;
    s32 state;
    u32 heap;
    u32 size;
    char name[0x40];
    char path[0x40];
    char gma[0x20];
    char tpl[0x20];
    s16 col;
    s16 row;
    s32 stage;

    screen = &setup->screen_states[(s16)(mode_current_submode - 14)];
    ready = 0;
    count = 0;
    for (j = 0; j < 4; j++) {
        if (setup->players[j].car != -1) {
            count++;
        }
    }
    for (i = 0; i < 4; i++) {
        dx = 0;
        machine = setup->players[i].car;
        dy = 0;
        state = (rec = &screen->player_states[i])->state;
        pad = &pad_buttons[i];
        view_load = &sel_pilot_view_load_states[i];
        if (state == 0) {
            if (PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31) && ((pad->pressed.buttons >> 9) & 1) &&
                (!(race_select.flags & 0x40000000) || (race_select.flags & 0x4000))) {
                sound_se_play(0xA9010200);
                if (sel_stream_buffer_free_queued == 0) {
                    sel_queue_free_stream_buffer();
                    sel_wait_for_loads();
                }
                return -1;
            }
            if ((race_select.flags & 0x40000000) && (race_select.flags & 0x1000) && view_load->load_state == 4) {
                sels_set_player_rob_motion(i, machine, &sel_pilots[i], sel_partner_robs[i], 1,
                            sels_wait_motion_names, 4);
            }
        } else if (((pad->pressed.buttons >> 9) & 1) && (!(race_select.flags & 0x40000000) || (race_select.flags & 0x4000))) {
            sels_clear_player_state(&rec->state);
            sels_set_player_decision(i, 0, 0);
            sound_se_play(0xA9010200);
            who = i;
            if (race_select.flags & 0x40000000) {
                who = 0;
            }
            slot = &race_select.players[who].car;
            if (*slot != -1 && (*slot >= 0x36 || (race_select.flags & 0x20000000))) {
                if (race_select.flags & 0x40000000) {
                    mem_util_set(&game_get_machine_records_ptr()[car_get_own_player_index()], 0, sizeof(MachineRecord));
                } else {
                    mem_util_set(&game_get_machine_records_ptr()[who], 0, sizeof(MachineRecord));
                }
                if (!(race_select.flags & 0x20000000)) {
                    if ((*slot = sel_get_saved_car(who)) == -1) {
                        if (race_select.flags & 0x40000000) {
                            *slot = sel_default_car_ids[who];
                        } else {
                            *slot = sel_default_cars[who];
                        }
                    }
                }
            }
            machine = setup->players[i].car;
            load_cancel_all();
            if (sel_stream_buffer != (void *)-1) {
                sel_queue_free_stream_buffer();
            }
        } else {
            if (rec->state == 2) {
                ready++;
                continue;
            }
            if (rec->state == 1) {
                if ((pad_buttons[i].pressed.buttons >> 8) & 1) {
                    rec->state = 2;
                }
                continue;
            }
        }
        if (sels_is_time_over() == 0) {
            if (race_select.flags & 0x40000000) {
                if (i == 0) {
                    if (sels_use_normal_car_map != 0) {
                        if (((pad->repeat.buttons >> 3) & 1) || ((pad->repeat.analog >> 3) & 1)) {
                            dy--;
                            sound_se_play(0xA9010000);
                        }
                        if (((pad->repeat.buttons >> 2) & 1) || ((pad->repeat.analog >> 2) & 1)) {
                            dy++;
                            sound_se_play(0xA9010000);
                        }
                    }
                    if ((pad->repeat.buttons & 1) || (pad->repeat.analog & 1) ||
                        ((pad->repeat.analog >> 8) & 1)) {
                        dx--;
                        sound_se_play(0xA9010000);
                    }
                    if (((pad->repeat.buttons >> 1) & 1) || ((pad->repeat.analog >> 1) & 1) ||
                        ((pad->repeat.analog >> 9) & 1)) {
                        dx++;
                        sound_se_play(0xA9010000);
                    }
                }
            } else if (setup->players[i].car != -1) {
                if (((pad->repeat.buttons >> 3) & 1) || ((pad->repeat.analog >> 3) & 1)) {
                    dy--;
                    sound_se_play(0xA9010000);
                }
                if (((pad->repeat.buttons >> 2) & 1) || ((pad->repeat.analog >> 2) & 1)) {
                    dy++;
                    sound_se_play(0xA9010000);
                }
                if ((pad->repeat.buttons & 1) || (pad->repeat.analog & 1)) {
                    dx--;
                    sound_se_play(0xA9010000);
                }
                if (((pad->repeat.buttons >> 1) & 1) || ((pad->repeat.analog >> 1) & 1)) {
                    dx++;
                    sound_se_play(0xA9010000);
                }
            }
        }
        if (dx != 0 || dy != 0) {
            cur = setup->players[i].car;
            if (count + 1 > setup->player_num && cur == -1) {
                continue;
            }
            if (race_select.flags & 0x18000) {
                next = car_map_move_cursor_nearest(i, cur, dy, dx, (*(SelCarMapCellEntry (*)[6][19])&sel_car_map)[0], sel_car_map_row_num,
                                   sel_car_map_col_num);
            } else {
                next = car_map_move_cursor(cur, dy, dx, (*(SelCarMapCellEntry (*)[6][19])&sel_car_map)[0], sel_car_map_row_num,
                                   sel_car_map_col_num);
            }
            if (cur != next) {
                sels_save_cursor_move_time(i);
            }
            if (setup->flags & 0x10000000) {
                used = 0;
                for (j = 0; j < 4; j++) {
                    if (i != j && setup->players[j].car != -1) {
                        used |= 1 << setup->players[j].car;
                    }
                }
                while (used & (1 << next)) {
                    if (race_select.flags & 0x18000) {
                        next = car_map_move_cursor_nearest(i, next, dy, dx, (*(SelCarMapCellEntry (*)[6][19])&sel_car_map)[0], sel_car_map_row_num,
                                           sel_car_map_col_num);
                    } else {
                        next = car_map_move_cursor(next, dy, dx, (*(SelCarMapCellEntry (*)[6][19])&sel_car_map)[0], sel_car_map_row_num,
                                           sel_car_map_col_num);
                    }
                }
            }
            setup->players[i].car = next;
        }
        if (setup->players[i].car == -1) {
            continue;
        }
        setup->players[i].color_bit = 1;
        if (!((pad->pressed.buttons >> 8) & 1) && sels_is_time_over() == 0) {
            continue;
        }
        sels_set_time_limit(0);
        car_map_find_car(&row, &col, setup->players[i].car, 0, sel_car_map[0], sel_car_map_row_num, sel_car_map_col_num);
        if (!((*(SelCarMapCellEntry (*)[6][19])&sel_car_map)[row][col].flags & 0xC0000000)) {  /* fzgx-allow: A1 entry state flag bits, not an address */
            if ((race_select.flags & 0x40000000) && (race_select.flags & 0x1000)) {
                sels_start_rob_decide_motion(i, machine, &sel_pilots[i], sel_partner_robs[i], &rec->state);
                rec->state = 1;
            } else {
#if VERSION != VERSION_JPN
                if (rec->state != 2) {
                    ready++;
                }
#endif
                rec->state = 2;
            }
            sels_set_player_decision(i, 0, 1);
            custom = setup->players[i].car - 41;
            if (custom >= 0) {
                MachineRecord *p = &sel_custom_car_records[custom];

                if ((p->flags & 0x80000000) && !(p->flags & 0x40000000)) {
                    sound_play_car_select_se(p->car);
                } else {
                    sound_play_car_select_se(setup->players[i].car);
                }
            } else {
                sound_play_car_select_se(setup->players[i].car);
            }
            sound_se_play(0xA9010100);
            if (sel_stream_buffer == (void *)-1) {
                heap = alloc_switch_to_main_heap();
                size = OSCheckHeap(__OSCurrHeap) - 0x10000;
                sel_stream_buffer = (void *)alloc_from_heap(__OSCurrHeap, size, sel_str_file_sel, SEL_LATE_LINE(0x16AD));
                if (size > 0x1E000) {
                    load_queue_set_stream_buffer((uintptr_t)sel_stream_buffer, size);
                    sel_stream_buffer_free_queued = 0;
                }
                OSSetCurrentHeap(heap);
            }
            if (race_select.mode != 1) {
                vehicle = setup->players[i].car;
                if (!(race_select.flags & 0x80000000) && vehicle <= 40) {
                    load_queue_file( (sels_get_rob_arc_path(vehicle, sel_rob_lod_mask)), 1);
                    av_file_change_dir("vehicle");
                    av_file_change_dir((car_get_file_name(vehicle, path, 0)));
                    for (k = 5; k <= 7; k++) {
                        car_get_tex_file_name(vehicle, name, k, 0);
                        load_queue_file( name, 1);
                    }
                    av_file_change_dir("../../");
                }
            } else {
                stage = sels_get_cup_course(race_select.cup, 0);
                scene_models_preload_effects();
                bitmap_preload(0xBB);
                bitmap_preload(0x9A);
                bitmap_preload(0x9B);
                bitmap_preload(0xA1);
                scene_models_preload(1);
                sprintf(tpl, "stage/selst%02d.tpl.lz", stage);
                sprintf(gma, "stage/selst%02d.gma.lz", stage);
                load_queue_file( tpl, 1);
                load_queue_file( gma, 1);
                load_set_lock_new_slots(0);
            }
            sels_set_time_limit(0);
            sel_set_player_custom_car(i);
        }
        race_select.show_button_guide = 0;
    }
    if (ready >= setup->player_num) {
        if (sel_stream_buffer_free_queued == 0) {
            sel_queue_free_stream_buffer();
        }
        return 1;
    }
    return 0;
}
/* fzgx:end sel_update_car_map */

/* fzgx:begin sel_apply_mode_settings */
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))

void sel_apply_mode_settings(RaceSelect *self) {
    s32 value;

    switch (self->mode) {
    case 1:
    case 11:
        self->player_num = 1;
        value = 30;
        if (self->flags & 0x2) {
            value = sel_max_car_num;
        }
        self->car_num = value;
        break;
    case 0:
        if (race_select.flags & 0x200) {
            self->car_num = SEL_MAX(1, SEL_MAX(self->car_num, SEL_MAX(self->player_num, 1)));
        } else {
            self->car_num = self->player_num;
        }
        break;
    case 2:
        self->player_num = 1;
        self->car_num = 1;
        break;
    case 3:
        self->player_num = 1;
        self->car_num = 1;
        break;
    case 9:
        self->car_num = 30;
        self->player_num = 1;
        self->class_id = 1;
        break;
    case 10:
        self->player_num = 1;
        self->car_num = 1;
        self->class_id = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        break;
    }

    if (self->player_num <= 1) {
        self->flags |= 0x20000000;
        return;
    }
    self->flags &= 0xDFFFFFFF;
    if (self->player_num == 2) {
        self->flags |= 0x00040000;
        return;
    }
    self->flags &= ~0x00040000;
}
/* fzgx:end sel_apply_mode_settings */

/* fzgx:begin sel_course_exit_hook */
void sel_course_exit_hook(RaceSelect *state) {
}
/* fzgx:end sel_course_exit_hook */

/* fzgx:begin sel_machine_exit_hook */
void sel_machine_exit_hook(RaceSelect *state) {
}
/* fzgx:end sel_machine_exit_hook */

/* fzgx:begin sel_apply_mode_settings_com */
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))

void sel_apply_mode_settings_com(RaceSelect *state) {
    s32 value;

    switch (state->mode) {
    case 1:
    case 11:
        state->player_num = 1;
        value = 30;
        if (state->flags & 0x2) {
            value = sel_max_car_num;
        }
        state->car_num = value;
        break;
    case 0:
        if (race_select.flags & 0x200) {
            state->car_num = SEL_MAX(1, SEL_MAX(state->car_num, SEL_MAX(state->player_num, 1)));
        } else {
            state->car_num = state->player_num;
        }
        break;
    case 2:
        state->player_num = 1;
        state->car_num = 1;
        break;
    case 3:
        state->player_num = 1;
        state->car_num = 1;
        break;
    case 9:
        state->car_num = 30;
        state->player_num = 1;
        state->class_id = 1;
        break;
    case 10:
        state->player_num = 1;
        state->car_num = 1;
        state->class_id = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        break;
    }

    if (state->player_num <= 1) {
        state->flags |= 0x20000000;
        return;
    }
    state->flags &= 0xDFFFFFFF;
    if (state->player_num == 2) {
        state->flags |= 0x00040000;
        return;
    }
    state->flags &= ~0x00040000;
}
/* fzgx:end sel_apply_mode_settings_com */

/* fzgx:begin sel_apply_mode_settings_config */
#define SEL_MAX(x, y) ((x) > (y) ? (x) : (y))

void sel_apply_mode_settings_config(RaceSelect *state) {
    int value;

    switch (state->mode) {
    case 1:
    case 11:
        state->player_num = 1;
        value = 30;
        if (state->flags & 0x2) {
            value = sel_max_car_num;
        }
        state->car_num = value;
        break;
    case 0:
        if (race_select.flags & 0x200) {
            state->car_num = SEL_MAX(1, SEL_MAX(state->car_num, SEL_MAX(state->player_num, 1)));
        } else {
            state->car_num = state->player_num;
        }
        break;
    case 2:
        state->player_num = 1;
        state->car_num = 1;
        break;
    case 3:
        state->player_num = 1;
        state->car_num = 1;
        break;
    case 9:
        state->car_num = 30;
        state->player_num = 1;
        state->class_id = 1;
        break;
    case 10:
        state->player_num = 1;
        state->car_num = 1;
        state->class_id = 1;
        break;
    default:
        break;
    }

    if (state->player_num <= 1) {
        state->flags |= 0x20000000;
        return;
    }
    state->flags &= 0xDFFFFFFF;
    if (state->player_num == 2) {
        state->flags |= 0x00040000;
        return;
    }
    state->flags &= ~0x00040000;
}
/* fzgx:end sel_apply_mode_settings_config */

/* fzgx:begin sel_reset_screen_state */
void sel_reset_screen_state(RaceSelect *owner, s16 index) {
    RaceSelectScreen *entry = &owner->screen_states[(s16)(index - 14)];
    entry->step = 0;
    mem_util_set(entry->player_states, 0, sizeof(entry->player_states));
}
/* fzgx:end sel_reset_screen_state */

/* fzgx:begin sel_get_screen_step */
s16 sel_get_screen_step(RaceSelect *self, s32 index) {
    RaceSelectScreen *course = &self->screen_states[(s16)(index - 14)];

    return course->step;
}
/* fzgx:end sel_get_screen_step */

/* fzgx:begin sel_advance_screen_step */
void sel_advance_screen_step(RaceSelect *object, int index) {
    RaceSelectScreen *course = &object->screen_states[(s16)(index - 14)];

    course->step++;
}
/* fzgx:end sel_advance_screen_step */

/* fzgx:begin sel_rewind_screen_step */
void sel_rewind_screen_step(RaceSelect *self, int index) {
    s16 *value = (s16 *)(((u8 *)self->screen_states) + (s16)(index - 0xe) * 0x94 + 0x14);
    (*value)--;
}
/* fzgx:end sel_rewind_screen_step */

/* fzgx:begin sel_cust_load_init */
void sel_cust_load_init(void) {
    void *value;

    value = alloc_zeroed_from_heap(__OSCurrHeap, 0x20700, sel_str_file_sel, SEL_LATE_LINE(0x1766));
    sel_cust_load_buffer = value;
    custom_memcard_init(sel_main_event_manager, sel_draw_event_manager);
    sel_next_screen = (-1);
}
/* fzgx:end sel_cust_load_init */

/* fzgx:begin sel_cust_load_main */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_cust_load_main(void) {
    s32 v;
    s16 card_slot;

    if (custom_memcard_is_busy() != 0) {
        return;
    }

    if (sel_next_screen == -1) {
        fade_is_active();
    }

    {
        s32 is_blocked;
        if ((race_select.slide_flags & 0x80000000)
            && !(race_select.slide_flags & 0x40000000)
            && !(race_select.flags & 0x8)) {
            is_blocked = 1;
        } else if (fade_is_active() != 0) {
            is_blocked = 1;
        } else {
            is_blocked = 0;
        }
        if (is_blocked != 0) {
            return;
        }
    }

    v = sel_next_screen;
    if (v != -1) {
        sel_next_screen = (-1);
        mode_next_submode = v;
        return;
    }

    if (sel_cust_load_is_requested != 0) {
        s16 a = sel_cards_to_load;
        sel_cust_load_is_requested = 0;
        if (a != 0) {
            sel_next_screen = (0x14);
            mode_set_draw_before_exit(1);
        } else {
            sel_next_screen = (0x10);
            fade_begin(0, sel_fade_frames, sel_draw_event_manager);
            sel_screen_frame_counter = 0;
        }
        sels_set_machine_records(sel_custom_car_records);
    } else {
        s16 a = sel_cards_to_load;
        sel_cust_load_is_requested = 1;
        card_slot = 4;
        if (a & 1) {
            sel_cards_to_load = a & ~1;
            card_slot = 0;
        } else if (a & 2) {
            sel_cards_to_load = a & ~2;
            card_slot = 1;
        }
        custom_memcard_request_load(sel_cust_load_buffer, card_slot);
    }
}
/* fzgx:end sel_cust_load_main */

/* fzgx:begin sel_cust_load_exit */
void sel_cust_load_exit(void) {
    if (custom_memcard_get_last_slot() == 0) {
        if (memcard_get_result() == 0) {
            mem_util_copy(sel_custom_car_records, sel_cust_load_buffer, 0x20700);
            sel_is_slot_a_garage_loaded = 1;
        } else {
            sel_is_slot_a_garage_loaded = 0;
        }
    }
    if (custom_memcard_get_last_slot() == 1) {
        if (memcard_get_result() == 0) {
            mem_util_copy(&sel_custom_car_records[4], sel_cust_load_buffer, 0x20700);
            sel_garage_loaded_flags[0] = 1;
        } else {
            sel_garage_loaded_flags[0] = 0;
        }
    }
    custom_memcard_exit();
    alloc_free_to_heap(__OSCurrHeap, sel_cust_load_buffer, sel_str_file_sel, SEL_LATE_LINE(0x17a0));
}
/* fzgx:end sel_cust_load_exit */

/* fzgx:begin sel_wait_for_loads */
void sel_wait_for_loads(void) {
    while (load_is_busy() != 0 || som_is_thread_running() != 0) {
        load_update();
        pad_update();
        reset_exec();
        VIWaitForRetrace();
    }
    av_frame_wait_draw_done();
}
/* fzgx:end sel_wait_for_loads */

/* fzgx:begin sel_free_stream_buffer */
void sel_free_stream_buffer(void **handle) {
    u32 old_heap;

    old_heap = alloc_switch_to_main_heap();
    if (*handle != (void *)-1) {
        alloc_free_to_heap(__OSCurrHeap, *handle, sel_str_file_sel, SEL_LATE_LINE(0x181E));
        *handle = (void *)-1;
    }
    OSSetCurrentHeap(old_heap);
}
/* fzgx:end sel_free_stream_buffer */

/* fzgx:begin sel_store_aram_cursor */
void sel_store_aram_cursor(u32 *cursor) {
    *cursor = load_get_aram_cursor();
}

u32 sel_memcard_load_flags = 0;
/* fzgx:end sel_store_aram_cursor */

/* fzgx:begin sel_is_game_data_loaded */
u32 sel_is_game_data_loaded(void) {
    return sel_game_data_loaded;
}
/* fzgx:end sel_is_game_data_loaded */

/* fzgx:begin sel_is_game_data_load_started */
u8 sel_is_game_data_load_started(void) {
    return sel_game_data_load_started;
}
/* fzgx:end sel_is_game_data_load_started */

/* fzgx:begin memcard_load_calc */
void memcard_load_calc(void) {
    MemcardRequest request;
    if (memcard_get_busy_slots() != 0) return;
    if ((memcard_enabled) != 0 && memcard_is_card_inserted(1) != 0) {
        if (PPC_RLWNM(sel_memcard_load_flags, 5, 31, 31)) return;
        if (PPC_RLWNM(sel_memcard_load_flags, 6, 31, 31)) return;
        if ((s32)sel_memcard_load_flags == 0) {
            sel_memcard_load_flags = sel_memcard_load_flags | 0x80000000;
        } else {
            switch (PPC_CNTLZW(sel_memcard_load_flags)) {
            case 0:
                if (memcard_get_probe_result(1) == 0) {
                    sel_game_data_load_started = 1;
                    mem_util_set(&request, 0, sizeof(request));
                    request.file_type = 1;
                    request.flags = 0xA004;
                    request.buffer = &memcard_game_data;
                    memcard_start_request(2, 4, &request);
                    sel_memcard_load_flags &= 0x7FFFFFFF;
                    sel_memcard_load_flags |= 0x20000000;
                }
                break;
            case 2:
                sel_game_data_loaded = memcard_has_succeeded();
                load_game_progress_from_save();
                if (memcard_get_result() == 0) {
                    mem_util_set(&request, 0, sizeof(request));
                    request.file_type = 3;
                    request.flags = 0xA004;
                    request.buffer = (u8 *)&sel_custom_car_records[4];
                    memcard_start_request(2, 4, &request);
                    sel_memcard_load_flags &= 0xDFFFFFFF;
                    sel_memcard_load_flags |= 0x10000000;
                }
                break;
            case 3:
                sel_memcard_load_flags = sel_memcard_load_flags & 0xEFFFFFFF;
                sel_memcard_load_flags |= 0x08000000;
                break;
            }
        }
    } else {
        sel_memcard_load_flags = 0;
        sel_game_data_load_started = 0;
        sel_memcard_load_flags |= 0x80000000;
        mem_util_set(sel_custom_car_records, 0, 0x40E00);
        sel_game_data_loaded = 0;
        memcard_forget_game_card();
    }
}
/* fzgx:end memcard_load_calc */

/* fzgx:begin sel_memcard_check_init */
void sel_memcard_check_init(void) {
    fade_begin(1, 0xf, sel_draw_event_manager);
    sels_set_time_limit(0x1e0);
}
/* fzgx:end sel_memcard_check_init */

/* fzgx:begin sel_memcard_check_main */
void sel_memcard_check_main(void) {
    if (memcard_enabled == 0) {
        sel_set_screen_after_memcard((*(u32 (*)[4])&sel_after_memcard_flags)[0]);
    } else if (memcard_is_card_inserted(1) == 0) {
        sel_set_screen_after_memcard((*(u32 (*)[4])&sel_after_memcard_flags)[0]);
    } else {
        mode_next_submode = 0x1c;
    }
}
/* fzgx:end sel_memcard_check_main */

/* fzgx:begin sel_memcard_check_exit */
// sel_memcard_check_exit: empty in retail (single blr).
void sel_memcard_check_exit(void) {
}
/* fzgx:end sel_memcard_check_exit */

/* fzgx:begin sel_gamedata_load_init */
void sel_gamedata_load_init(void) {
    MemcardRequest data;

    mem_util_set(&data, 0, sizeof(data));
    data.file_type = 1;
    data.flags = 0x2004;
    data.buffer = &memcard_game_data;
    memcard_start_request(2, 4, &data);
}
/* fzgx:end sel_gamedata_load_init */

/* fzgx:begin sel_gamedata_load_main */
void sel_gamedata_load_main(void) {
    if (!memcard_get_busy_slots()) {
        if (!memcard_get_result()) {
            load_game_progress_from_save();
        }
        mode_next_submode = 0x1d;
    }
}
/* fzgx:end sel_gamedata_load_main */

/* fzgx:begin sel_gamedata_load_exit */
// sel_gamedata_load_exit: empty in retail (single blr).
void sel_gamedata_load_exit(void) {
}
/* fzgx:end sel_gamedata_load_exit */

/* fzgx:begin sel_custdata_load_init */
void sel_custdata_load_init(void) {
    MemcardRequest local;

    mem_util_set(&local, 0, sizeof(local));
    local.file_type = 3;
    local.flags = 0x2004;
    local.buffer = &sel_custom_car_records[4];
    memcard_start_request(2, 1, &local);
}
/* fzgx:end sel_custdata_load_init */

/* fzgx:begin sel_custdata_load_main */
void sel_custdata_load_main(void) {
    if (!memcard_get_busy_slots()) {
        sel_set_screen_after_memcard((*(u32 (*)[4])&sel_after_memcard_flags)[0]);
    }
}
/* fzgx:end sel_custdata_load_main */

/* fzgx:begin sel_custdata_load_exit */
// sel_custdata_load_exit: empty in retail (single blr).
void sel_custdata_load_exit(void) {
}
/* fzgx:end sel_custdata_load_exit */

/* fzgx:begin sel_magcard_succeed_init */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void sel_magcard_succeed_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelMagCardSucceedDisp", (TaskCallback)SelMagCardSucceedDisp, 0, 8);
    sels_set_time_limit(480);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
    sel_next_screen = (-1);
}
/* fzgx:end sel_magcard_succeed_init */

/* fzgx:begin sel_magcard_succeed_main */
void sel_magcard_succeed_main(void) {
    u32 flags;
    s32 is_blocked;
    s16 i;
    u8 idx;

    if (sel_next_screen == -1) {
        fade_is_active();
    }
    flags = race_select.slide_flags;
    if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0 && (race_select.flags & 8) == 0) {
        is_blocked = 1;
    } else if (fade_is_active() != 0) {
        is_blocked = 1;
    } else {
        is_blocked = 0;
    }
    if (is_blocked != 0) {
        return;
    }
    if (sel_next_screen != -1) {
        mode_next_submode = sel_next_screen;
        sel_next_screen = -1;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (pad_status[i].err != -1 && PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31) &&
            ((pad_buttons[race_select.port].pressed.buttons >> 8) & 1)) {
            sels_set_player_decision(i, 2, 1);
        }
    }
    if ((pad_buttons[race_select.port].pressed.buttons >> 8) & 1) {
        sels_set_time_limit(0);
    }
    for (i = 0; i < 4; i++) {
        if (pad_status[i].err != -1 && PPC_RLWNM(race_select.player_bits, (i + 1) & 31, 31, 31) &&
            ((pad_buttons[race_select.port].pressed.buttons >> 12) & 1)) {
            sels_set_player_decision(i, 2, 1);
        }
    }
    idx = race_select.port;
    if (((pad_buttons[idx].pressed.buttons >> 12) & 1) || sels_is_time_over() != 0) {
        sel_next_screen = 25;
        sels_set_time_limit(0);
        fade_begin(0, sel_fade_frames, sel_draw_event_manager);
        sel_screen_frame_counter = 0;
        if (sel_next_screen == 14) {
            sound_fade_flags |= 0x24;
        }
    }
}
/* fzgx:end sel_magcard_succeed_main */

/* fzgx:begin sel_magcard_succeed_exit */
void sel_magcard_succeed_exit(void) {
    if (sel_disp_event != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = -1;
    }
}
/* fzgx:end sel_magcard_succeed_exit */

/* fzgx:begin sel_singlecheck_init */
void sel_singlecheck_init(void) {
    event_set_manager(sel_draw_event_manager);
    sel_disp_event = event_set("SelSinglecheckDisp", (TaskCallback)SelSinglecheckDisp, 0, 8);
    fade_begin(1, sel_fade_frames, sel_draw_event_manager);
    sel_screen_frame_counter = 0;
}
/* fzgx:end sel_singlecheck_init */

/* fzgx:begin sel_singlecheck_main */
void sel_singlecheck_main(void) {
    mode_next_submode = 0xf;
}
/* fzgx:end sel_singlecheck_main */

/* fzgx:begin sel_singlecheck_exit */
void sel_singlecheck_exit(void) {
    if ((sel_disp_event) != -1) {
        event_set_manager(sel_draw_event_manager);
        event_remove(sel_disp_event);
        sel_disp_event = (-1);
    }
}
/* fzgx:end sel_singlecheck_exit */

/* fzgx:begin sel_set_screen_after_memcard */
void sel_set_screen_after_memcard(u32 flags) {
    u32 shift;
    u16 value;

    shift = 1;
    if (PPC_RLWNM(flags, shift, 31, 31)) {
        value = 0x17;
    } else {
        shift = 2;
        if (PPC_RLWNM(flags, shift, 31, 31)) {
            value = 0x19;
        } else {
            shift = 3;
            if (PPC_RLWNM(flags, shift, 31, 31)) {
                value = 0x15;
            } else {
                shift = 4;
                if (PPC_RLWNM(flags, shift, 31, 31) ||
                    (shift = 5, PPC_RLWNM(flags, shift, 31, 31))) {
                    value = 0x0e;
                } else {
                    value = 0x17;
                }
            }
        }
    }
    mode_next_submode = value;
}
/* fzgx:end sel_set_screen_after_memcard */

/* fzgx:begin sel_set_after_memcard_flag */
void sel_set_after_memcard_flag(u32 shift) {
    (*(u32 (*)[4])&sel_after_memcard_flags)[0] |= (1u << 31) >> shift;
}
/* fzgx:end sel_set_after_memcard_flag */

/* fzgx:begin sel_submode_init */
void sel_submode_init(void) {
    SelScene *scene = sel_scenes;

    scene += mode_current_submode - 0xd;

    rel_loader_submode_main = scene->main;
    rel_loader_submode_exit = scene->exit;
    scene->init();
}
/* fzgx:end sel_submode_init */

/* fzgx:begin sel_start_slide */
void sel_start_slide(u32 step, u32 start, u32 end, u32 flags) {
    race_select.slide_flags = 0;
    race_select.slide_flags |= 0x80000000;
    race_select.slide_flags |= flags;
    race_select.slide_step = step;
    race_select.slide_value = start;
    race_select.slide_end = end;
}
/* fzgx:end sel_start_slide */

/* fzgx:begin sel_update_slide */
void sel_update_slide(void) {
    if ((race_select.slide_flags & 0x80000000u) == 0) {
        return;
    }

    race_select.slide_value += race_select.slide_step;
    if ((race_select.slide_step > 0 && race_select.slide_value >= race_select.slide_end) ||
        (race_select.slide_step < 0 && race_select.slide_value <= race_select.slide_end)) {
        race_select.slide_flags = 0;
    }
}

extern void mode_submode_error_init(void);
extern void mode_submode_noop_main(void);
extern void mode_submode_noop_exit(void);

SelScene sel_scenes[] = {
    { "SMD_SEL_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { "SMD_SEL_MODE", sel_mode_init, sel_mode_main, sel_mode_exit },
    { "SMD_SEL_COURSE", sel_course_init, sel_course_main, sel_course_exit },
    { "SMD_SEL_MACHINE", sel_machine_init, sel_machine_main, sel_machine_exit },
    { "SMD_SEL_COM", sel_com_init, sel_com_main, sel_com_exit },
    { "SMD_SEL_CONFIG", sel_config_init, sel_config_main, sel_config_exit },
    { "SMD_SEL_MAGCARD", sel_magcard_init, sel_magcard_main, sel_magcard_exit },
    { "SMD_SEL_CUST_LOAD", sel_cust_load_init, sel_cust_load_main, sel_cust_load_exit },
    { "SMD_SEL_CHALLNGER_STANDBY", sel_challenger_standby_init, sel_challenger_standby_main, sel_challenger_standby_exit },
    { "SMD_SEL_CHALLNGER_WAIT", sel_challenger_wait_init, sel_challenger_wait_main, sel_challenger_wait_exit },
    { "SMD_SEL_MAGCARD_BUY", sel_magcard_buy_init, sel_magcard_buy_main, sel_magcard_buy_exit },
    { "SMD_SEL_MAG_NAME_INPUT", sel_mag_name_input_init, sel_mag_name_input_main, sel_mag_name_input_exit },
    { "SMD_SEL_MAGCARD_DATA", sel_magcard_data_init, sel_magcard_data_main, sel_magcard_data_exit },
    { "SMD_SEL_CAUTION", sel_caution_init, sel_caution_main, sel_caution_exit },
    { "SMD_SEL_MEMCARD_CHECK", sel_memcard_check_init, sel_memcard_check_main, sel_memcard_check_exit },
    { "SMD_SEL_GAMEDATA_LOAD", sel_gamedata_load_init, sel_gamedata_load_main, sel_gamedata_load_exit },
    { "SMD_SEL_CUSTDATA_LOAD", sel_custdata_load_init, sel_custdata_load_main, sel_custdata_load_exit },
    { "SMD_SEL_MAGCARD_SUCCEED", sel_magcard_succeed_init, sel_magcard_succeed_main, sel_magcard_succeed_exit },
    { "SMD_SEL_CARD_ALL", sel_card_all_init, sel_card_all_main, sel_card_all_exit },
    { "SMD_SEL_SINGLECHECK", sel_singlecheck_init, sel_singlecheck_main, sel_singlecheck_exit },
    { "SMD_SEL_RECORD", sel_record_init, sel_record_main, sel_record_exit },
    { "SMD_SEL_START_YOUR_ENGINE", sel_start_your_engine_init, sel_start_your_engine_main, sel_start_your_engine_exit },
    { "SMD_SEL_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
};
/* fzgx:end sel_update_slide */
