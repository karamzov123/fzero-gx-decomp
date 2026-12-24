#include "minmax.h"
#include "game/game_progress.h"
#include "game/main_rel/car_progress.h"
#include "game/mode.h"
#include "dolphin/gx/GXStruct.h"
#include "msl/math.h"
#include "game/name_tables.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "types.h"
#include "game/hud_source.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/face.h"
#include "font_color.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/phys_api.h"
#include "rel/main_rel/screen_effect_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/effect_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/ghost_api.h"
#include "game/language.h"

/* Race HUD image ids from 0x9420 up: the Japanese image table has one entry less ahead of them. */
#define HUD_IMAGE(id) VERSION_SELECT(id, id, (id) - 1)

typedef struct {
    u32 enabled;  // 1 loads, 0 stores
    u16 x;  // 5 loads, 0 stores
    u16 y;  // 5 loads, 0 stores
    u16 screen_y;  // 0 loads, 1 stores
    u8 pad_A[0x6];
    u16 cols;  // 1 loads, 0 stores
    u16 rows;  // 1 loads, 0 stores
    u16 cell_size;  // 1 loads, 0 stores
    u16 draw_x;  // 1 loads, 0 stores
    u16 draw_y;  // 1 loads, 0 stores
    u8 pad_1A[0x2];
    u32 color;  // 1 loads, 0 stores
    u8 alpha;  // 0 loads, 1 stores
    u8 red;  // 0 loads, 1 stores
    u8 green;  // 0 loads, 1 stores
    u8 blue;  // 0 loads, 1 stores
    u8 pad_24[0x4];
} EfbPeekState;
extern EfbPeekState efb_peek_state;

typedef struct {
    u32 lap_time;
    u32 best_lap_time;
    u8 list_scroll_timer;
    u8 best_lap;
    u8 prev_best_lap;
    u8 fade_timer;
} HudLapTimeState;

extern u32 sprite_wide_anchor_enabled;

extern u32 sprite_wide_anchor_x;

typedef struct {
    u32 heap;  // 1 loads, 1 stores
    u8 pad_4[0x100];
} FacePrevHeapBlock;
extern FacePrevHeapBlock face_prev_heap;

#include "game/story_progress.h"


extern u32 face_heap;

extern f32 hud_course_view_venue_x;

#include "font.h"
#include "lc_mtx.h"

/* _prologue */
typedef signed short s16;

/* _prologue */

/* _prologue */
typedef unsigned short u16;

/* _prologue */

/* _prologue */
typedef unsigned char u8;

/* _prologue */
typedef float f32;

/* _prologue */
typedef double f64;

/* _prologue */
typedef struct Sprite {
    s32 used;
    u8 pad_4[2];
    s16 state;
    FontDrawPacket packet;
    u8 pad_60[0x18];
    void (*func)(void *);
    u32 draw;
} Sprite;

/* _prologue */

/* _prologue */

/* _prologue */
typedef struct HudAcProgress {
    u8 pad_000[0x118];
    int lap;
    u8 pad_11c[0xd0];
    u8 race_min;
    u8 race_sec;
    u16 race_ms;
} HudAcProgress;

/* _prologue */
typedef struct HudSoloProgress {
    unsigned char pad_000[0x118];
    int lap;
    unsigned char pad_11c[0xd0];
    unsigned char race_min;
    unsigned char race_sec;
    unsigned short race_ms;
} HudSoloProgress;

/* _prologue */

/* _prologue */

/* _prologue */



/* _prologue */
typedef struct EnemyCtrlEntry {
    s16 x;
    s16 y;
    f32 size;
    s16 number_x;
    s16 number_y;
} EnemyCtrlEntry;

/* _prologue */
typedef struct {
	s16 x;
	s16 y;
	f32 size;
	s16 number_x;
	s16 number_y;
} HudRankFaceEntry;

/* _prologue */
typedef struct {
	HudRankFaceEntry entries[6];
} HudRankFacesLayout;

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */
typedef void (*HudSplitDrawFunc)(s32, s32, s32);
typedef struct HudSplitDrawFuncs { HudSplitDrawFunc f[6]; } HudSplitDrawFuncs;

/* _prologue */
typedef struct HudSplitVec {
f32 x;
f32 y;
f32 z;
} HudSplitVec;

/* _prologue */
typedef struct HudSplitViewOffsets { HudSplitVec v[3][4]; } HudSplitViewOffsets;

/* _prologue */
typedef struct HudSplitItemPositions { HudSplitVec v[3][6]; } HudSplitItemPositions;

/* _prologue */
typedef struct HudSplitItemAnchors { s32 v[6]; } HudSplitItemAnchors;

/* _prologue */
struct HudVerticalPartitionPositions {
    u32 y0;
    u32 y1;
    u32 y2;
    u32 y3;
    u32 y4;
    u32 y5;
    u32 y6;
    u32 y7;
    u32 y8;
    u32 y9;
    u32 y10;
    u32 y11;
};


/* _prologue */
struct HudHorizontalPartitionPositions {
    u32 x0;
    u32 x1;
    u32 x2;
    u32 x3;
    u32 x4;
    u32 x5;
    u32 x6;
    u32 x7;
    u32 x8;
    u32 x9;
    u32 x10;
    u32 x11;
};


/* _prologue */
typedef struct EnemyCtrlFace {
    u32 flags;
    u32 car_index;
    u8 pad_8[0x10];
    s32 player;
    u8 pad_1C[0x1C];
    u32 shake_timer;
    u32 hop_timer;
    u8 pad_40[0x20];
    void *texture;
} EnemyCtrlFace;

/* _prologue */
typedef struct HudEnergyLightView {
    u32 used;
    u8 pad4[2];
    s16 state;
    u32 image;
} HudEnergyLightView;

/* _prologue */
struct HudRankSuffixImages {
    u32 a[4];
};

/* _prologue */

/* _prologue */
struct HudLapRowDigitImages {
    u32 digit_0; u32 digit_1; u32 digit_2; u32 digit_3;
    u32 digit_4; u32 digit_5; u32 digit_6; u32 digit_7;
    u32 digit_8; u32 digit_9;
};

/* _prologue */
struct HudLapRowAdvances {
    u32 lap_tens_advance; u32 lap_ones_advance; u32 lap_gap_advance; u32 min_tens_advance;
    u32 min_ones_advance; u32 min_mark_advance; u32 sec_tens_advance; u32 sec_ones_advance;
    u32 sec_mark_advance; u32 ms_hundreds_advance; u32 ms_tens_advance; u32 ms_ones_advance;
};

/* _prologue */
struct HudRaceTimeDigitImages { u32 a[10]; };

/* _prologue */
struct HudLapCountDigitImages {
    u32 images[10];
};

/* _prologue */
typedef struct HudWarningSprite {
    s32 used;
    u16 pad4;
    s16 state;
    u8 pad8[0x2c];
    f32 alpha;
    u8 pad38[0x28];
    s32 car_index;
} HudWarningSprite;

/* _prologue */
typedef struct {
    u8 pad_0[0x1E0];
    u8 min;
    u8 sec;
    u16 ms;
} ClearRecord;


/* _prologue */

/* _prologue */

/* _prologue */



/* _prologue */
typedef struct {
    u8 minutes;
    u8 seconds;
    u16 ms;
    u8 pad_4[0x14];
    u16 valid;
} HudCourseRecord;

/* _prologue */
struct HudCourseMapMarkFade { s32 frames; u32 unused_word; };

/* _prologue */
typedef Vec3 HudWorldPos;

/* _prologue */
typedef struct {
f32 x;
f32 y;
f32 z;
} HudScreenPos;


/* _prologue */

/* hud_draw_view_split */
typedef signed char s8;



/* hud_draw_energy_meter */

/* hud_draw_rank_split */

/* hud_draw_speed */

/* hud_draw_speed_split */
/* hud_draw_lap_list */
typedef struct {
    f32 x;
    f32 y;
    f32 scaleX;
    f32 scaleY;
    f32 alpha;
    u32 time;
    s32 index;
    GXColor color_add;
    GXColor color;
} HudLapTimeRow;

/* hud_draw_lap_list */
typedef struct {
    u8 pad_0[3];
    u8 lap_time_timer;
    u8 pad_4[4];
    u8 count;
    u8 pad_9[7];
    u32 times[8];
} HudResultView;

/* hud_draw_lap_list */
typedef struct {
    u32 lap_time;
    u32 best_lap_time;
    u8 list_scroll_timer;
    u8 best_lap;
    u8 prev_best_lap;
    u8 fade_timer;
} HudLapTimesView;

/* hud_draw_lap_time */
union HudLapTimeColor {
	u32 w;
	GXColor c;
};

/* hud_draw_lap_time */
struct HudLapTimeRowParams {
	f32 x;
	f32 y;
	f32 scale_x;
	f32 scale_y;
	f32 alpha;
	u32 time;
	s32 lap;
	union HudLapTimeColor color_add;
	union HudLapTimeColor color;
};

/* hud_draw_lap_time_row */
struct HudLapTimeRowInput {
    f32 x, y, scale_x, scale_y, alpha;
    u32 time;
    s32 lap;
    GXColor color_add;
    GXColor color;
};


/* hud_draw_lap_count */

/* hud_show_reverse_warning */
typedef struct {
    u8 pad_0[0x6];
    u16 state;
    u32 image;
    f32 x;
    f32 y;
    f32 z;
    f32 scale_x;
    f32 scale_y;
    u8 pad_20[0x18];
    u32 flags;
    f32 wide_anchor_x;
    GXColor color;
    u8 pad_44[0x1c];
    void *car_index;
    u8 pad_64[0x14];
    void (*update)(void);
} HudReverseWarningSprite;

/* hud_update_reverse_warning */
typedef struct HudWarningProgress {
    u8 pad0[0x10c];
    s32 is_reverse;
} HudWarningProgress;




/* hud_draw_course_view */



/* hud_draw_course_map_marks */


extern s32 camera_is_free_active(void);
extern s32 camera_get_mode(void);
extern u32 live_camera_get_table_duration(void);
extern void ax_get_dummy_course_record(u8, HudCourseRecord *);
extern s32 ranking_get_course_records(u32 id, TimeRecord *time, TimeRecord *max_speed, TimeRecord *best_lap);
extern f32 game_result_get_lap_list_rows(u32 view);
extern void *game_result_get_player_ptr(s32 index);
extern void game_get_race_state(void *out);
extern u8 *game_get_goal_record(u8 index, f32 *max_speed, u8 *destroy_count);
/* The result is an int for its callers: hud_draw_rank and hud_draw_rank_ac use r3 as it is (no clrlwi), and face.c and
 * accessory.c declare u32 too. Retail's body (lbz, blr) fits both types. game.c still defines it as u8. */
extern s32 bitmap_is_loaded(s32 index);
extern u16 bitmap_get_image_height(u32 value);
extern Sprite *sprite_alloc_object(void);
extern s32 sprite_add_pixels(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
extern void sprite_set_cell_grid(s16, s16, s16, s16, s16, s16);
extern void sprite_set_cell(FontDrawPacket *packet, u32 image, s16 x, s16 y);
extern void sprite_add_mask(const FontDrawPacket *);
extern void sprite_use_mask(void *obj);
extern f32 sprite_to_viewport_x(f32 value);
extern f32 sprite_to_viewport_y(f32 value);
extern void sprite_object_to_viewport(Sprite *);
extern void sprite_draw_in_viewport(FontDrawPacket *src);
extern void sprite_set_wide_anchor(u32 value);
extern void sprite_clear_wide_anchor(void);
extern void sprite_save_wide_anchor(void);
extern void sprite_restore_wide_anchor(void);
extern void sprite_gradient_callback(void);
#ifdef __MWERKS__
extern u32 sprite_printf_outline(u32, u32, const char *, f32, ...);
#else
extern void sprite_printf_outline(s32 x, s32 y, f32 depth, const char *format, ...);
#define sprite_printf_outline(x, y, fmt, wide_anchor_x) (sprite_printf_outline)((s32)(x), (s32)(y), (wide_anchor_x), (fmt))
#endif
extern u8 camera_get_3p_layout(void);
extern void sprite_calc_pulse_colors(u32, f32, u8, GXColor *, GXColor *);
extern CarProgress *car_get_progress(s32 index);
extern EnemyCtrlFace *face_get_entry(s32);
/* The result is signed for its caller: hud_draw_rank_faces tests it with cmpwi. face.c defines it as u32 (lwz, blr fits both). */
extern s32 face_is_players_only(void);
extern u8 face_get_entry_count(void);
extern FaceListEntry *face_find_by_rank(s32 player);
extern void mathutil_mtxA_project_to_screen(HudWorldPos *, HudScreenPos *, f32);
extern f64 pow(f64, f64);


extern const f64 hud_int_to_double_bias;
extern f32 mathutil_sin(s32);
#include "game/game_main.h"


void enemy_ctrl_free(void);
void enemy_ctrl_reset_ai_wrapper(void *body);
u8 *enemy_ctrl_get_line_data(void);
void enemy_ctrl_set_enabled(u8 value);
void hud_draw_screen(void);
void hud_draw_view(void);
extern void hud_draw_view_1p(void);
extern void hud_draw_view_split(void);
extern void hud_draw_view_ac(void);
extern void hud_draw_vertical_partition(void);
extern void hud_draw_horizontal_partition(void);
extern void hud_draw_player_mark(s16 x, s16 y, s16 z, s32 use_rac_images, f32 scale_x, f32 scale_y);
extern s16 hud_draw_rank_faces(const EnemyCtrlEntry *entries, u8 count, s32 flag);
extern void hud_draw_energy_meter(s32 car_index);
void hud_draw_energy_meter_split(s32 car_index, s32 x, s32 y);
extern void hud_update_energy_light(HudEnergyLightView *self);
extern void hud_draw_rank(int);
void hud_draw_rank_split(s32 car_index, s32 x, s32 y);
extern void hud_draw_rank_ac(int, int, int);
extern void hud_draw_machine_stock();
extern void hud_draw_destroy_count(u32 car_index, u32 right_x, s32 y);
extern void hud_draw_speed(int);
void hud_draw_speed_split(s32 car_index, s32 x, s32 y);
extern void hud_draw_lap_list(int, int);
void hud_start_lap_list_scroll(u8 value);
extern void hud_draw_lap_time_row(void *);
extern void hud_draw_race_time(s32 x, s32 y, s32 minutes, s32 seconds, s32 ms);
void hud_draw_split_dummy(s32 car_index, s32 x, s32 y);
void hud_draw_lap_count_split(s32 car_index, s32 x, s32 y);
void hud_draw_player_number(s32 car_index, s32 x, s32 y);
extern void hud_show_reverse_warning(int);
extern void hud_update_reverse_warning(HudWarningSprite *object);
extern void hud_draw_course_out(int);
extern void hud_draw_story_gauges(void);
extern void hud_draw_story_messages(void);
extern void hud_draw_time_left(s32);
extern u32 hud_draw_above_race_time_dummy();
extern void hud_draw_live_icon(u32, u32);
extern void hud_draw_course_view_venue(s16 unused, f32 value);
extern void hud_draw_outlined_text(f32 x, f32 y, const char *text, f32 alpha);
#if VERSION != VERSION_JPN
extern void hud_draw_course_view_lap_count(u32 unused, s16 lap_count, f32 alpha);
#endif
extern void hud_draw_course_view_record(u32 unused1, s16 unused2, f32 farg0);
extern void hud_draw_course_view(void);
void hud_init(void);
void hud_hide_all(void);
void hud_set_lap_time(u32 index, u32 value);
void hud_set_best_lap_time(u32 view, u32 time);
void hud_draw_course_map_marks(f32 fov, f32 x, f32 y);
void hud_draw_energy_meter_for_operation(s32 car_index);
u32 efb_peek_is_enabled(void);
u16* efb_peek_get_x_ptr(void);
u8* efb_peek_get_y_ptr(void);
u8* efb_peek_get_screen_y_ptr(void);
u8* efb_peek_get_depth_ptr(void);
u8* efb_peek_get_cols_ptr(void);
u8* efb_peek_get_rows_ptr(void);
u16* efb_peek_get_cell_size_ptr(void);
u8* efb_peek_get_draw_x_ptr(void);
u16* efb_peek_get_draw_y_ptr(void);
EfbPeekState* efb_peek_get_state(void);
u8* efb_peek_get_alpha_ptr(void);
u8* efb_peek_get_red_ptr(void);
u8* efb_peek_get_green_ptr(void);
u8* efb_peek_get_blue_ptr(void);
void efb_peek_read(void);
void efb_peek_draw(void);

extern void hud_draw_lap_time();
extern void hud_draw_lap_count();

/* names of the link states (retail code does not read this table) */
char *hud_link_state_names[45] = {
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
    "ERROR"
};
u32 hud_flags[4] = {0xFF9FFFFF, 0xFF9FFFFF, 0xFF9FFFFF, 0xFF9FFFFF};
f32 hud_course_view_venue_x = 632.0f;
f32 hud_course_view_course_name_x = -68.0f;
f32 hud_course_view_unread_429 = 429.0f;
f32 hud_course_view_unread_460 = 460.0f;
f32 hud_course_view_unread_91 = 91.0f;
f32 hud_course_view_unread_160_a = 160.0f;
f32 hud_course_view_unread_160_b = 160.0f;

HudLapTimeState hud_lap_times[4];
struct HudCourseMapMarkFade hud_course_map_mark_fade;

/* fzgx:begin hud_draw_screen */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
static const HudRankFacesLayout hud_rank_faces_layout = {24, 24, 72.0f, 18, 24, 24, 102, 64.0f, 18, 102, 24, 172, 64.0f, 18, 172, 24, 242, 56.0f, 20, 242, 24, 304, 56.0f, 20, 304, 24, 366, 56.0f, 20, 366};
static const HudRankFacesLayout hud_rank_faces_ac_layout = {20, 21, 72.0f, 18, 21, 20, 100, 58.0f, 17, 100, 20, 164, 58.0f, 17, 164, 20, 228, 50.0f, 19, 228, 20, 284, 50.0f, 19, 284, 20, 339, 50.0f, 19, 339};

/* six EnemyCtrlEntry rows for hud_draw_rank_faces, copied whole onto the stack */

void hud_draw_screen(void) {
	HudRankFacesLayout faces_layout;
	HudRankFacesLayout faces_ac_layout;
	s32 i;
	u32 x;
	u32 *p;

	if (((2) == mode_current) && (game_get_submode() == SMD_GAME_COURSE_INTRO || game_get_submode() == SMD_GAME_CUSTOMIZE)) {
		return;
	}

	if ((((mode_current) == ((2)))) && game_get_submode() == SMD_GAME_COURSE_VIEW) {
		hud_draw_course_view();
	} else {
		hud_course_view_venue_x = 632.0f;
		hud_course_view_course_name_x = -68.0f;
		hud_course_view_unread_429 = 429.0f;
		hud_course_view_unread_460 = 460.0f;
		hud_course_view_unread_91 = 91.0f;
		hud_course_view_unread_160_a = 160.0f;
		hud_course_view_unread_160_b = 160.0f;
	}

	for (i = 0, p = hud_flags; i < 4; i++, p++) {
		x = *p;
		if (x & 1) {
			*p = ~x;
		}
	}

	if (bitmap_is_loaded(0x94) == 0) {
		return;
	}

	if (camera_get_view_count() == 1) {
		sprite_set_wide_anchor(0x60);
	}

	if ((hud_flags[0] >> 31) && camera_is_free_active() == 0 && game_race_state.player_count < 2) {
		u8 face_count = face_get_entry_count();

		if ((race_select.flags & 0x40000000) == 0) {
			faces_layout = hud_rank_faces_layout;
			hud_draw_rank_faces((const EnemyCtrlEntry *)&faces_layout, face_count, 1);
		} else {
			faces_ac_layout = hud_rank_faces_ac_layout;
			hud_draw_rank_faces((const EnemyCtrlEntry *)&faces_ac_layout, face_count, 1);
		}
	}

	sprite_clear_wide_anchor();

	if (camera_get_view_count() == 1) {
		sprite_set_wide_anchor(0x140);
	}

	if (race_select.flags & 0x40000000) {
		s32 v;
		s32 t;
		s32 q;

		if (game_race_state.flags & 0x40000) {
			t = 0x63;
			q = (game_race_state.time_limit_frames + 0x3b) / 60;
			if (q < 0x63) {
				t = q;
			}
			v = t;
		}
		hud_draw_time_left(v);
	}

	sprite_clear_wide_anchor();
}
/* fzgx:end hud_draw_screen */

/* fzgx:begin hud_draw_view */
void hud_draw_view(void) {
    if (mode_current == MD_GAME &&
        (game_get_submode() == SMD_GAME_COURSE_INTRO || game_get_submode() == SMD_GAME_CUSTOMIZE)) {
        return;
    }

    if (bitmap_is_loaded(0x94) != 0) {
        if (race_select.flags & 0x40000000) {
            hud_draw_view_ac();
        } else if (camera_get_view_count() == 1) {
            if (!(race_select.flags & 0x40000000)) {
                hud_draw_view_1p();
            } else {
                hud_draw_view_ac();
            }
        } else {
            hud_draw_view_split();
        }
    }
}
/* fzgx:end hud_draw_view */

/* fzgx:begin hud_draw_view_1p */
void hud_draw_view_1p(void) {
    int car_index;
    HudSoloProgress *progress;
    int offset;

    car_index = camera_get_current_view_car();
    if (car_index == -1 || car_index < 0) {
        return;
    }
    progress = ((HudSoloProgress *)car_get_progress(car_index));
    if (progress != 0) {
        if (camera_get_view_count() == 1)
            sprite_set_wide_anchor(0x60);
        hud_draw_machine_stock(car_index);
        sprite_clear_wide_anchor();
        if (camera_get_view_count() == 1)
            sprite_set_wide_anchor(0x140);
        hud_draw_rank(car_index);
        hud_show_reverse_warning(car_index);
        hud_draw_story_gauges();
        hud_draw_story_messages();
        sprite_clear_wide_anchor();
        if (camera_get_view_count() == 1)
            sprite_set_wide_anchor(0x220);
        offset = 0;
        hud_draw_energy_meter(car_index);
        hud_draw_speed(car_index);
        hud_draw_lap_count(0x19a, 0x18, progress->lap + 1,
            game_get_lap_count());
        if (((u8)hud_draw_above_race_time_dummy(0x268, 0x43)) != 0)
            offset = 0x25;
        hud_draw_race_time(0x1bc, offset + 0x43, progress->race_min,
            progress->race_sec, progress->race_ms);
        hud_draw_lap_time(0x269, offset + 0x6e, ((int)camera_get_current_view()));
        hud_draw_lap_list(0x269, offset + 0x96);
        hud_draw_destroy_count(car_index, 0x268, offset);
        sprite_clear_wide_anchor();
    }
}
/* fzgx:end hud_draw_view_1p */

/* fzgx:begin hud_draw_view_split */
static const HudSplitDrawFuncs hud_split_draw_funcs = {hud_draw_player_number, hud_draw_lap_count_split, hud_draw_energy_meter_split, hud_draw_split_dummy, hud_draw_rank_split, hud_draw_speed_split};
static const HudSplitViewOffsets hud_split_view_offsets = {20.0f, 20.0f, 0.0f, 20.0f, 260.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 16.0f, 24.0f, 0.0f, 336.0f, 24.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 16.0f, 20.0f, 0.0f, 336.0f, 20.0f, 0.0f, 16.0f, 260.0f, 0.0f, 336.0f, 260.0f, 0.0f};
static const HudSplitItemPositions hud_split_item_positions = {0.0f, 0.0f, 0.0f, 388.0f, 0.0f, 0.0f, 464.0f, 0.0f, 0.0f, 478.0f, 39.0f, 0.0f, 0.0f, 160.0f, 0.0f, 503.0f, 179.0f, 0.0f, 0.0f, 0.0f, 0.0f, 75.0f, 0.0f, 0.0f, 151.0f, 0.0f, 0.0f, 164.0f, 39.0f, 0.0f, 0.0f, 392.0f, 0.0f, 190.0f, 411.0f, 0.0f, 0.0f, 0.0f, 0.0f, 75.0f, 0.0f, 0.0f, 151.0f, 0.0f, 0.0f, 164.0f, 39.0f, 0.0f, 0.0f, 160.0f, 0.0f, 190.0f, 179.0f, 0.0f};
static const HudSplitItemAnchors hud_split_item_anchors = {0, 640, 640, 640, 0, 640};

void hud_draw_view_split(void) {
HudSplitDrawFuncs funcs = hud_split_draw_funcs;
HudSplitViewOffsets offsets = hud_split_view_offsets;
HudSplitItemPositions positions = hud_split_item_positions;
HudSplitItemAnchors values = hud_split_item_anchors;
s32 idx;
HudSplitVec *pos;
s32 *val;
HudSplitDrawFunc *fn;
HudSplitVec *off;
s32 row;
s32 i;
f32 x;
f32 y;
s32 car_index;
car_index = camera_get_current_view_car();
idx = ((s32)camera_get_current_view());
if (car_index == -1 || car_index < 0) {
HudSplitVec *v = &offsets.v[2][idx];
if (camera_get_3p_layout() == 3) {
hud_draw_live_icon((s32)v->x, (s32)v->y);
}
return;
}
switch ((s8)camera_get_mode()) {
case 1:
row = 0;
break;
case 2:
row = 1;
break;
case 6:
case 7:
case 8:
row = 2;
break;
default:
return;
}
pos = positions.v[row];
val = values.v;
fn = funcs.f;
off = &offsets.v[row][idx];
for (i = 0; i < 6; i++) {
x = pos->x + off->x;
y = pos->y + off->y;
sprite_set_wide_anchor((s32)sprite_to_viewport_x((f32)*val));
(*fn)(car_index, x, y);
sprite_clear_wide_anchor();
pos++;
val++;
fn++;
}
hud_show_reverse_warning(car_index);
switch ((s8)camera_get_mode()) {
case 1:
hud_draw_horizontal_partition();
break;
case 2:
hud_draw_vertical_partition();
break;
case 6:
case 7:
case 8:
hud_draw_horizontal_partition();
hud_draw_vertical_partition();
break;
}
}
/* fzgx:end hud_draw_view_split */

/* fzgx:begin hud_draw_view_ac */
void hud_draw_view_ac(void) {
    int car_index;
    HudAcProgress *progress;
    int value;

    car_index = camera_get_current_view_car();
    if (car_index == -1 || car_index < 0) {
        return;
    }
    progress = ((HudAcProgress *)car_get_progress(car_index));
    if (progress == 0) {
        return;
    }
    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor( (int)(0x60));
    }
    hud_draw_rank_ac(car_index, 0x18, 0x19c);
    sprite_clear_wide_anchor();
    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor( (int)(0x140));
    }
    hud_show_reverse_warning(car_index);
    hud_draw_course_out(car_index);
    sprite_clear_wide_anchor();
    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor( (int)(0x220));
    }
    value = 0;
    hud_draw_energy_meter(car_index);
    hud_draw_speed(car_index);
    hud_draw_lap_count(0x19a, 0x18, progress->lap + 1, game_get_lap_count());
    if ((hud_draw_above_race_time_dummy(0x268, 0x43) & 0xff) != 0) {
        value = 0x25;
    }
    hud_draw_race_time(0x1bc, value + 0x43, (u8)(progress->race_min), (u8)(progress->race_sec), (u16)(progress->race_ms));
    hud_draw_lap_time(0x269, value + 0x6e, ((int)camera_get_current_view()));
    hud_draw_lap_list(0x269, value + 0x96);
    hud_draw_destroy_count( (int)(car_index), (int)(0x268), value);
    sprite_clear_wide_anchor();
}
/* fzgx:end hud_draw_view_ac */

/* fzgx:begin hud_draw_vertical_partition */
static const struct HudVerticalPartitionPositions hud_vertical_partition_positions = {0x1C, 0x23, 0x3E, 0x45, 0xDA, 0xE1, 0xFC, 0x103, 0x198, 0x19F, 0x1BA, 0x1C1};

void hud_draw_vertical_partition(void) {
    FontDrawPacket packet;
    struct HudVerticalPartitionPositions positions;
    u32 i;
    positions = hud_vertical_partition_positions;
    packet = sprite_default_packet;
    packet.image = HUD_IMAGE(0x9457);
    sprite_set_image_rect(&packet, HUD_IMAGE(0x9457), 0, 0, 4, 8);
    packet.scale_x *= 120.0f;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 11.0f;
    packet.rotation_z = 0x4000;
    packet.flags = 10;
    SprToBuf(&packet);
    for (i = 0; i < 12; i++) {
        packet = sprite_default_packet;
        packet.image = HUD_IMAGE(0x9457);
        sprite_set_image_rect(&packet, packet.image, 4, 0, 4, 8);
        packet.x = 320.0f;
        packet.y = ((s32 *)&positions)[i];
        packet.z = 10.0f;
        packet.rotation_z = 0x4000;
        packet.flags = 10;
        SprToBuf(&packet);
    }
}
/* fzgx:end hud_draw_vertical_partition */

/* fzgx:begin hud_draw_horizontal_partition */
static const struct HudHorizontalPartitionPositions hud_horizontal_partition_positions = {0x1C, 0x23, 0x3E, 0x45, 0x12A, 0x131, 0x14C, 0x153, 0x238, 0x23F, 0x25A, 0x261};

void hud_draw_horizontal_partition(void) {
    FontDrawPacket packet;
    struct HudHorizontalPartitionPositions positions;
    u32 i;
    positions = hud_horizontal_partition_positions;
    packet = sprite_default_packet;
    packet.image = HUD_IMAGE(0x9457);
    sprite_set_image_rect(&packet, HUD_IMAGE(0x9457), 0, 0, 4, 8);
    packet.scale_x *= 160.0f;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 13.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    for (i = 0; i < 12; i++) {
        packet = sprite_default_packet;
        packet.image = HUD_IMAGE(0x9457);
        sprite_set_image_rect(&packet, packet.image, 4, 0, 4, 8);
        packet.x = ((s32 *)&positions)[i];
        packet.y = 240.0f;
        packet.z = 12.0f;
        packet.flags = 10;
        SprToBuf(&packet);
    }
}
/* fzgx:end hud_draw_horizontal_partition */

/* fzgx:begin hud_draw_player_mark */
static const GXColor hud_player_mark_color = {0xF0, 0x8C, 0x14, 0xFF};

void hud_draw_player_mark(s16 x, s16 y, s16 z, s32 use_rac_images, f32 scale_x, f32 scale_y) {
u32 tint_image;
u32 image;
f32 offset;
f64 image_bias_tl;
f32 left_x;
f32 center_y;
f32 top_y;
f32 top_left_z;
s32 tint_z;
f64 tint_bias_tl;
f32 top_left_tint_z;
f64 image_bias_tr;
f32 right_x;
f32 top_right_z;
f64 tint_bias_tr;
u32 top_right_flags;
f32 top_right_tint_z;
f64 image_bias_bl;
f32 bottom_y;
f32 bottom_left_z;
f64 tint_bias_bl;
u32 bottom_left_flags;
f32 bottom_left_tint_z;
f64 image_bias_br;
f32 bottom_right_z;
f64 tint_bias_br;
u32 bottom_right_flags;
f32 bottom_right_tint_z;
struct PlayerMarkColor { u8 r, g, b, a; } tint;
FontDrawPacket packet;
tint = *(struct PlayerMarkColor *)&hud_player_mark_color;
image = HUD_IMAGE(0x9729);
if (use_rac_images != 0) {
image = HUD_IMAGE(0x9438);
}
tint_image = HUD_IMAGE(0x972A);
if (use_rac_images != 0) {
tint_image = HUD_IMAGE(0x9439);
}
offset = (0.3f * (8.0f * scale_x));
packet = sprite_default_packet;
image_bias_tl = (*(const f64 *)&hud_int_to_double_bias);
left_x = (x - offset);
center_y = y;
top_y = (center_y - offset);
packet.image = image;
top_left_z = z;
packet.x = left_x;
packet.y = top_y;
packet.z = top_left_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = 15;
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
tint_z = (z + 1);
tint_bias_tl = (*(const f64 *)&hud_int_to_double_bias);
top_left_tint_z = tint_z;
packet.image = tint_image;
packet.x = left_x;
packet.y = top_y;
packet.z = top_left_tint_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = 15;
*(struct PlayerMarkColor *)((u8 *)&packet + 56) = tint;
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
image_bias_tr = (*(const f64 *)&hud_int_to_double_bias);
right_x = (x + offset);
packet.image = image;
top_right_z = z;
packet.x = right_x;
packet.y = top_y;
packet.z = top_right_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = (0x80000 + 13);
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
tint_bias_tr = (*(const f64 *)&hud_int_to_double_bias);
top_right_flags = (0x80000 + 13);
top_right_tint_z = tint_z;
packet.image = tint_image;
packet.x = right_x;
packet.y = top_y;
packet.z = top_right_tint_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = top_right_flags;
*(struct PlayerMarkColor *)((u8 *)&packet + 56) = tint;
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
image_bias_bl = (*(const f64 *)&hud_int_to_double_bias);
bottom_y = (y + offset);
packet.image = image;
bottom_left_z = z;
packet.x = left_x;
packet.y = bottom_y;
packet.z = bottom_left_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = (0x100000 + 7);
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
tint_bias_bl = (*(const f64 *)&hud_int_to_double_bias);
bottom_left_flags = (0x100000 + 7);
bottom_left_tint_z = tint_z;
packet.image = tint_image;
packet.x = left_x;
packet.y = bottom_y;
packet.z = bottom_left_tint_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = bottom_left_flags;
*(struct PlayerMarkColor *)((u8 *)&packet + 56) = tint;
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
image_bias_br = (*(const f64 *)&hud_int_to_double_bias);
packet.image = image;
bottom_right_z = z;
packet.x = right_x;
packet.y = bottom_y;
packet.z = bottom_right_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = (0x180000 + 5);
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
tint_bias_br = (*(const f64 *)&hud_int_to_double_bias);
bottom_right_flags = (0x180000 + 5);
bottom_right_tint_z = tint_z;
packet.image = tint_image;
packet.x = right_x;
packet.y = bottom_y;
packet.z = bottom_right_tint_z;
packet.scale_x = (packet.scale_x * scale_x);
packet.scale_y = (packet.scale_y * scale_y);
packet.flags = bottom_right_flags;
*(struct PlayerMarkColor *)((u8 *)&packet + 56) = tint;
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
}
/* fzgx:end hud_draw_player_mark */

/* fzgx:begin hud_draw_rank_faces */
static const GXColor hud_rank_faces_highlight_color = {0xFF, 0xFF, 0, 0xFF};
static const GXColor hud_rank_faces_number_color = {0, 0xFF, 0xFF, 0xFF};

s16 hud_draw_rank_faces(const EnemyCtrlEntry *entries, u8 count, s32 flag) {
    FontDrawPacket packet;
    FontDrawPacket head;
    GXColor color;
    s32 n;
    s16 result;
    u32 img0;
    u32 img1;
    s32 i;
    u32 img2;
    u32 img3;
    u32 img4;
    s32 digits;
    EnemyCtrlFace *obj;
    s16 dx;
    s16 dy;
    s16 px;
    s16 py;
    s32 cx;
    s32 cy;
    s32 active;
    f32 range;
    f32 mark_scale;

    result = -1;
    img0 = flag ? HUD_IMAGE(0x9437) : HUD_IMAGE(0x9728);
    img1 = flag ? HUD_IMAGE(0x944C) : HUD_IMAGE(0x972F);
    img2 = flag ? HUD_IMAGE(0x9454) : HUD_IMAGE(0x9734);
    img3 = flag ? HUD_IMAGE(0x9453) : HUD_IMAGE(0x9714);
    img4 = flag ? 0x9418 : HUD_IMAGE(0x9714);
    digits = flag ? 11 : 20;

    if (camera_get_view_count() > 1) {
        return -1;
    }
    if (face_get_entry(0) == NULL) {
        return -1;
    }

    head = sprite_default_packet;
    head.image = img0;
    sprite_add_mask(&head);

    if (count > 6) {
        count = 6;
    }
    n = count;
    for (i = 0; i < n; i++) {
        active = 0;
        obj = (void *)face_find_by_rank(i);
        if (obj == NULL) {
            continue;
        }
        if (obj == NULL) {
            dx = 0;
            dy = 0;
        } else if (obj->hop_timer == 0 && obj->shake_timer != 0) {
            range = 7.0 * (obj->shake_timer / 10.0f);
            dx = range * ((u16)effect_rand15() / 32767.0f - 0.5);
            dy = range * ((u16)effect_rand15() / 32767.0f - 0.5);
        } else {
            dx = 0;
            dy = 0;
        }
        cx = entries[i].x + entries[i].size / 2;
        cy = entries[i].y + entries[i].size / 2;
        px = cx + dx;
        py = cy + dy;

        packet = sprite_default_packet;
        packet.image = img2;
        packet.x = px;
        packet.y = py;
        packet.z = i * 10 + 7;
        packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
        packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
        packet.flags = 10;
        SprToBuf(&packet);

        if (face_is_players_only()) {
            if (obj->player == 0) {
                active = 1;
            }
        } else {
            if (obj->player != -1) {
                active = 1;
            }
        }

        if (active) {
            packet = sprite_default_packet;
            packet.image = img1;
            packet.x = px;
            packet.y = py;
            packet.z = i * 10 + 6;
            packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
            packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
            packet.color = hud_rank_faces_highlight_color;
            packet.alpha = 0.75 + 0.25 * mathutil_sin(65536.0f * (game_frame_count % 30) / 30.0f);
            packet.flags = 10;
            SprToBuf(&packet);
        }

        if (obj != NULL && obj->texture != NULL) {
            packet = sprite_default_packet;
            packet.x = px;
            packet.y = py;
            packet.z = i * 10 + 5;
            packet.scale_x *= entries[i].size / 64;
            packet.scale_y *= entries[i].size / 64;
            packet.flags = 10;
            sprite_use_mask(&packet);
            sprite_add_pixels(&packet, 5, 0x40, 0x40, obj->texture);
        }

        packet = sprite_default_packet;
        packet.image = img3;
        packet.x = px;
        packet.y = py;
        packet.z = i * 10 + 4;
        packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
        packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
        packet.flags = 10;
        SprToBuf(&packet);

        packet = sprite_default_packet;
        packet.image = img4;
        packet.x = px;
        packet.y = py;
        packet.z = i * 10 + 3;
        packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
        packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
        packet.flags = 10;
        if (active) {
            mark_scale = 2.0f * (2.0f * entries[i].size) / 255.0f;
            sprite_calc_pulse_colors(60, 0.85f, 50, &packet.color_add, &packet.color);
            hud_draw_player_mark(px, py, i * 10 + 5, flag, mark_scale, mark_scale);
        }
        SprToBuf(&packet);

        if (obj->car_index == game_get_rival_car_index()) {
            packet = sprite_default_packet;
            packet.image = 0x9407;
            packet.x = px;
            packet.y = 29.0f + py;
            packet.z = i * 10 + 2;
            packet.flags = 10;
            SprToBuf(&packet);
        }

        font_reset();
        font_set_type(digits);
        font_set_pos(dx + entries[i].number_x, dy + entries[i].number_y);
        font_set_z(i * 10 + 2);
        font_set_color(hud_rank_faces_number_color);
        if (!flag) {
            font_set_scale(1.1f, 1.1f);
        }
        font_printf("%1d", i + 1);
        if (active) {
            result = i;
        }
    }
    return result;
}
/* fzgx:end hud_draw_rank_faces */

/* fzgx:begin hud_draw_energy_meter */
static const GXColor hud_energy_meter_color = {0xE6, 0, 0, 0xFF};

static inline f32 hud_clamp(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

void hud_draw_energy_meter(s32 car_index) {
    GXColor add;
    FontDrawPacket packet;
    u32 width;
    CarProgress *actor;
    s32 obj;
    BOOL flag;
    u32 lap_time;
    u32 race_time;
    f32 value;
    f32 full;
    f32 alpha;
    s32 sum;
    s32 period;
    Sprite *sprite;

    actor = (CarProgress *)car_get_progress(car_index);
    race_time = actor->race_time.min * 60000 + actor->race_time.sec * 1000 + actor->race_time.ms;
    lap_time = actor->lap_times[1].min * 60000 + actor->lap_times[1].sec * 1000 + actor->lap_times[1].ms;
    width = 0.5f * ((lap_time != 0 && !(game_race_state.flags & 0x10)) ? race_time - lap_time : 9999);
    obj = car_index;
    full = bitmap_get_image_width(0x9416) * car_get_energy(obj) / 100.0f;
    flag = width < full - 16.0f;
    alpha = 1.0f;
    if (!(hud_flags[camera_get_current_view()] >> 30 & 1)) {
        return;
    }
    if (actor == NULL) {
        return;
    }
    if (flag) {
        add.r = add.g = add.b = 80;
    } else {
        add.r = add.g = add.b = 0;
    }
    value = car_get_energy(obj);
    if (value < 25.0f && game_get_submode() == SMD_GAME_RACE) {
        period = 30;
        if (value < 15.0f) {
            period = 15;
        }
        alpha = hud_clamp((f32)(game_frame_count % period) / period, 0.1f, 1.0f);
    }

    packet = sprite_default_packet;
    packet.image = 0x9400;
    packet.x = 569.0f;
    packet.y = 50.0f;
    sprite_draw_in_viewport(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9417;
    packet.x = 480.0f;
    packet.y = 24.0f;
    packet.z = 50.0f;
    sprite_draw_in_viewport(&packet);

    if (actor->lap + 1 >= 2 || (game_race_state.flags & 0x10)) {
        packet = sprite_default_packet;
        packet.image = 0x9416;
        if (flag) {
            value = (width + 16) * car_get_energy(obj) / 100.0f;
        } else {
            value = full;
        }
        sprite_set_image_rect(&packet, packet.image, 0, 0, value, bitmap_get_image_height(0x9416));
        packet.x = 484.0f;
        packet.y = 28.0f;
        packet.color_add = add;
        packet.color.r = packet.color.r * alpha;
        packet.color.g = packet.color.g * alpha;
        packet.color.b = packet.color.b * alpha;
        packet.z = 38.0f;
        sprite_draw_in_viewport(&packet);
    }

    packet = sprite_default_packet;
    packet.image = HUD_IMAGE(0x9436);
    packet.x = 484.0f;
    packet.y = 28.0f;
    packet.scale_x *= full / bitmap_get_image_width(packet.image);
    packet.scale_y *= 2.0f;
    packet.color = hud_energy_meter_color;
    sum = packet.color.r + add.r;
    packet.color.r = MIN(sum, 255);
    sum = packet.color.g + add.g;
    packet.color.g = MIN(sum, 255);
    sum = packet.color.b + add.b;
    packet.color.b = MIN(sum, 255);
    packet.color.r = packet.color.r * alpha;
    packet.color.g = packet.color.g * alpha;
    packet.color.b = packet.color.b * alpha;
    packet.z = 40.0f;
    sprite_draw_in_viewport(&packet);

    packet = sprite_default_packet;
    packet.image = HUD_IMAGE(0x9451);
    packet.x = 484.0f;
    packet.y = 28.0f;
    packet.scale_x *= bitmap_get_image_width(0x9416) / bitmap_get_image_width(packet.image);
    packet.z = 35.0f;
    sprite_draw_in_viewport(&packet);

    if (flag) {
        packet = sprite_default_packet;
        packet.image = HUD_IMAGE(0x9450);
        packet.x = width + 484;
        packet.y = 28.0f;
        packet.z = 30.0f;
        sprite_draw_in_viewport(&packet);
    }

    if (!(hud_flags[camera_get_current_view()] >> 20 & 1)) {
        return;
    }
    if (!(car_get_flags(obj) & 0x40)) {
        return;
    }
    if (car_get_flags(obj) & 0x800) {
        return;
    }
    sprite = sprite_alloc_object();
    if (sprite == NULL) {
        return;
    }
    sprite->packet.image = 0x9410;
    sprite->packet.x = 472.0f;
    sprite->packet.y = 12.0f;
    sprite->packet.z = 28.0f;
    if (camera_get_view_count() == 1 && (s32)sprite_wide_anchor_enabled != 0) {
        sprite->packet.flags |= 0x8000000;
        sprite->packet.wide_anchor_x = (s32)sprite_wide_anchor_x;
    }
    sprite->state = 0;
    sprite->func = (void (*)(void *))hud_update_energy_light;
    sprite_object_to_viewport(sprite);
}
/* fzgx:end hud_draw_energy_meter */

/* fzgx:begin hud_draw_energy_meter_split */
static const GXColor hud_split_energy_meter_color = {0xE6, 0, 0, 0xFF};

void hud_draw_energy_meter_split(s32 car_index, s32 x, s32 y) {
    GXColor add;
    FontDrawPacket packet;
    u32 width;
    CarProgress *actor;
    s32 obj;
    BOOL flag;
    u32 lap_time;
    u32 race_time;
    f32 value;
    f32 full;
    f32 alpha;
    s32 sum;
    s32 period;
    Sprite *sprite;

    actor = (CarProgress *)car_get_progress(car_index);
    race_time = actor->race_time.min * 60000 + actor->race_time.sec * 1000 + actor->race_time.ms;
    lap_time = actor->lap_times[1].min * 60000 + actor->lap_times[1].sec * 1000 + actor->lap_times[1].ms;
    width = 0.5f * (lap_time != 0 ? race_time - lap_time : 9999);
    obj = car_index;
    full = bitmap_get_image_width(0x9416) * car_get_energy(obj) / 100.0f;
    flag = width < full - 16.0f;
    alpha = 1.0f;
    if (!(hud_flags[camera_get_current_view()] >> 30 & 1)) {
        return;
    }
    if (flag) {
        add.r = add.g = add.b = 80;
    } else {
        add.r = add.g = add.b = 0;
    }
    value = car_get_energy(obj);
    if (value < 25.0f && game_get_submode() == SMD_GAME_RACE) {
        period = 30;
        if (value < 15.0f) {
            period = 15;
        }
        alpha = hud_clamp((f32)(game_frame_count % period) / period, 0.1f, 1.0f);
    }

    packet = sprite_default_packet;
    packet.image = 0x9400;
    packet.x = x + 89;
    packet.y = y + 22;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9417;
    sprite_set_image_rect(&packet, packet.image, 0, 0, bitmap_get_image_width(0x9417), 10);
    packet.x = x;
    packet.y = y;
    packet.z = 50.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = 0x9417;
    sprite_set_image_rect(&packet, packet.image, 0, 14, bitmap_get_image_width(0x9417), 10);
    packet.x = x;
    packet.y = y + 10;
    packet.z = 51.0f;
    SprToBuf(&packet);

    if (actor->lap + 1 >= 2) {
        packet = sprite_default_packet;
        packet.image = 0x9416;
        if (flag) {
            value = (width + 16) * car_get_energy(obj) / 100.0f;
        } else {
            value = full;
        }
        sprite_set_image_rect(&packet, packet.image, 0, 0, value, bitmap_get_image_height(0x9416));
        packet.x = x + 4;
        packet.y = y + 4;
        packet.color_add = add;
        packet.color.r = packet.color.r * alpha;
        packet.color.g = packet.color.g * alpha;
        packet.color.b = packet.color.b * alpha;
        packet.z = 38.0f;
        packet.scale_y *= 12.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
    }

    packet = sprite_default_packet;
    packet.image = HUD_IMAGE(0x9436);
    packet.x = x + 4;
    packet.y = y + 4;
    packet.scale_x *= full / bitmap_get_image_width(packet.image);
    packet.scale_y *= 12.0f / bitmap_get_image_height(packet.image);
    packet.color = hud_split_energy_meter_color;
    sum = packet.color.r + add.r;
    packet.color.r = MIN(sum, 255);
    sum = packet.color.g + add.g;
    packet.color.g = MIN(sum, 255);
    sum = packet.color.b + add.b;
    packet.color.b = MIN(sum, 255);
    packet.color.r = packet.color.r * alpha;
    packet.color.g = packet.color.g * alpha;
    packet.color.b = packet.color.b * alpha;
    packet.z = 40.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = HUD_IMAGE(0x9451);
    packet.x = x + 4;
    packet.y = y + 4;
    packet.scale_x *= bitmap_get_image_width(0x9416) / bitmap_get_image_width(packet.image);
    packet.scale_y *= 12.0f / bitmap_get_image_height(packet.image);
    packet.z = 35.0f;
    SprToBuf(&packet);

    if (flag) {
        packet = sprite_default_packet;
        packet.image = HUD_IMAGE(0x9450);
        packet.x = x + 4 + width;
        packet.y = y + 4;
        packet.z = 30.0f;
        packet.scale_y *= 12.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
    }

    if (!(hud_flags[camera_get_current_view()] >> 20 & 1)) {
        return;
    }
    if (!(car_get_flags(obj) & 0x40)) {
        return;
    }
    if (car_get_flags(obj) & 0x800) {
        return;
    }
    sprite = sprite_alloc_object();
    if (sprite == NULL) {
        return;
    }
    sprite->packet.image = 0x9410;
    sprite->packet.x = x - 8;
    sprite->packet.y = y - 12;
    sprite->packet.z = 28.0f;
    sprite->packet.scale_y *= 0.75f;
    if ((s32)sprite_wide_anchor_enabled != 0) {
        sprite->packet.flags |= 0x8000000;
        sprite->packet.wide_anchor_x = (s32)sprite_wide_anchor_x;
    }
    sprite->state = 0;
    sprite->func = (void (*)(void *))hud_update_energy_light;
}
/* fzgx:end hud_draw_energy_meter_split */

/* fzgx:begin hud_update_energy_light */
static const u32 hud_energy_light_images[7] = {0x940F, 0x9410, 0x9411, 0x9412, 0x9413, 0x9414, 0x9415};

void hud_update_energy_light(HudEnergyLightView *self) {
    u32 images[7];

    images[0] = hud_energy_light_images[0];
    images[1] = hud_energy_light_images[1];
    images[2] = hud_energy_light_images[2];
    images[3] = hud_energy_light_images[3];
    images[4] = hud_energy_light_images[4];
    images[5] = hud_energy_light_images[5];
    images[6] = hud_energy_light_images[6];

    if (self->state < 14) {
        self->image = images[self->state / 2];
        self->state = self->state + 1;
    } else {
        self->used = 0;
    }
}
/* fzgx:end hud_update_energy_light */

/* fzgx:begin hud_draw_rank */
void hud_draw_rank(int car_index) {
    FontDrawPacket local;
    s32 rank;
    s32 max;

    if (((hud_flags[camera_get_current_view()] >> 29) & 1) == 0) {
        return;
    }
    rank = car_get_rank(car_index) + 1;
    max = game_get_surviving_racer_count();
    if (rank > max) {
        return;
    }
    font_reset();
    font_set_type(0xc);
    font_set_pos(320.0f, 24.0f);
    font_set_align(1);
    font_set_viewport_relative(1);
    font_printf("%02d", rank);
    font_reset();
    font_set_type(0xd);
    font_set_pos(334.0f, 79.0f);
    font_set_viewport_relative(1);
    font_printf("%02d", max);
    local = sprite_default_packet;
    local.image = HUD_IMAGE(0x9429);
    local.x = 321.0f;
    local.y = 80.0f;
    sprite_draw_in_viewport(&local);
    local = sprite_default_packet;
    local.image = 0x9405;
    local.x = 275.0f;
    local.y = 80.0f;
    sprite_draw_in_viewport(&local);
}
/* fzgx:end hud_draw_rank */

/* fzgx:begin hud_draw_rank_split */
static const struct HudRankSuffixImages hud_rank_suffix_images = {0x9408, 0x9404, 0x9406, 0x9409};

void hud_draw_rank_split(s32 car_index, s32 x, s32 y) {
    struct HudRankSuffixImages tbl;
    FontDrawPacket pkt;
    s32 t;
    s32 g;
    s32 f;
    s32 m;
    s32 n;

    if (((hud_flags[camera_get_current_view()] >> 29) & 1) != 0) {
        t = car_get_rank(car_index) + 1;
        tbl = *(const struct HudRankSuffixImages *)&hud_rank_suffix_images;
        font_reset();
        font_set_type(12);
        font_set_scale(0.72727275f, 0.73214287f);
        font_set_pos(x, y);
        font_printf("%1d", t);
        pkt = sprite_default_packet;
        f = 0;
        m = t % 100;
        if (m >= 10 && t % 100 <= 20) {
            f = 1;
        }
        if (f != 0) {
            n = 3;
        } else {
            g = 0;
            if (m % 10 >= 4 || m % 10 == 0) {
                g = 1;
            }
            if (g != 0) {
                n = 3;
            } else {
                n = m % 10 - 1;
            }
        }
        pkt.image = tbl.a[n];
        pkt.x = (x + 34);
        pkt.y = (y + 29);
        SprToBuf(&pkt);
    }
}
/* fzgx:end hud_draw_rank_split */

/* fzgx:begin hud_draw_rank_ac */
void hud_draw_rank_ac(int car_index, int x, int y) {
    FontDrawPacket local;
    s32 rank;
    s32 max;

    if (((hud_flags[camera_get_current_view()] >> 29) & 1) == 0) {
        return;
    }
    rank = car_get_rank(car_index) + 1;
    font_reset();
    font_set_type(0xc);
    font_set_pos(x, y);
    font_set_scale(0.8181818f, 0.78571427f);
    font_set_spacing(2.0f, 0.0f);
    font_set_viewport_relative(1);
    font_printf("%02d", rank);
    max = game_get_surviving_racer_count();
    font_reset();
    font_set_type(0xd);
    font_set_pos(x + 0x5c, y + 0x1a);
    font_set_viewport_relative(1);
    font_printf("%02d", max);
    local = sprite_default_packet;
    local.image = HUD_IMAGE(0x9429);
    local.x = x + 0x4e;
    local.y = y + 0x1a;
    sprite_draw_in_viewport(&local);
    local = sprite_default_packet;
    local.image = 0x9405;
    local.x = x + 0x4e;
    local.y = y + 0xd;
    sprite_draw_in_viewport(&local);
}
/* fzgx:end hud_draw_rank_ac */

/* fzgx:begin hud_draw_machine_stock */
static const u32 hud_machine_stock_digit_images[10] = {HUD_IMAGE(0x9440), HUD_IMAGE(0x9441), HUD_IMAGE(0x9442), HUD_IMAGE(0x9443), HUD_IMAGE(0x9444), HUD_IMAGE(0x9445), HUD_IMAGE(0x9446), HUD_IMAGE(0x9447), HUD_IMAGE(0x9448), HUD_IMAGE(0x9449)};

void hud_draw_machine_stock(void) {
    FontDrawPacket pat;
    u32 tbl[10];
    s32 id;
    s32 off;
    s32 i;

    id = game_get_machine_stock();
    if (id == -1) {
        return;
    }
    if (((hud_flags[camera_get_current_view()] >> 0x1CU) & 1) == 0) {
        return;
    }
    pat = sprite_default_packet;
    pat.image = HUD_IMAGE(0x942D);
    pat.x = 24.0f;
    pat.y = 432.0f;
    sprite_draw_in_viewport(&pat);
    tbl[0] = hud_machine_stock_digit_images[0];
    tbl[1] = hud_machine_stock_digit_images[1];
    tbl[2] = hud_machine_stock_digit_images[2];
    tbl[3] = hud_machine_stock_digit_images[3];
    tbl[4] = hud_machine_stock_digit_images[4];
    tbl[5] = hud_machine_stock_digit_images[5];
    tbl[6] = hud_machine_stock_digit_images[6];
    tbl[7] = hud_machine_stock_digit_images[7];
    tbl[8] = hud_machine_stock_digit_images[8];
    tbl[9] = hud_machine_stock_digit_images[9];
    pat = sprite_default_packet;
    pat.y = 432.0f;
    for (i = 0, off = 0; i <= 1; i++, off += 0x16) {
        pat.image = tbl[id / (s32)pow(10.0, i) % 10];
        pat.x = (0x40 - off);
        sprite_draw_in_viewport(&pat);
        pat.image = HUD_IMAGE(0x9430);
        pat.z += 0.01f;
        sprite_draw_in_viewport(&pat);
    }
}
/* fzgx:end hud_draw_machine_stock */

/* fzgx:begin hud_draw_destroy_count */
/* 0.0f */

/* 4.0f */

/* 150.0f */

/* 22.0f */

/* 23.0f */

void hud_draw_destroy_count(u32 car_index, u32 right_x, s32 y) {
    s32 count;
    s32 ypos;
    s32 i;
    s32 x;
    FontDrawPacket pkt;

    count = car_get_destroy_count(car_index);
    if (((hud_flags[camera_get_current_view()] >> 21) & 1) == 0) {
        return;
    }
    if ((hud_flags[camera_get_current_view()] >> 24) & 1) {
        ypos = (y + (150.0f +
                               (22.0f *
                                     CLAMP_LOW_FIRST(game_result_get_lap_list_rows(((s32)camera_get_current_view())), 0.0f, 4.0f))));
    } else {
        ypos = y + 0x6c;
    }
    pkt = sprite_default_packet;
    pkt.y = ypos;
    if (count > 30) {
        count = 30;
    }
    if (count / 10 > 0) {
        pkt.image = 0x940D;
        for (i = 0; i < count / 10; i++) {
            pkt.x = (616 - i * 18);
            pkt.flags = 7;
            sprite_draw_in_viewport(&pkt);
        }
        pkt.y += 23.0f;
    }
    pkt.image = 0x940E;
    for (i = 0; i < count % 10; i++) {
        pkt.x = (616 - i * 17);
        pkt.flags = 7;
        sprite_draw_in_viewport(&pkt);
    }
}
/* fzgx:end hud_draw_destroy_count */

/* fzgx:begin hud_draw_speed */
void hud_draw_speed(int car_index) {
    FontDrawPacket packet;
    s32 speed;

    speed = car_get_speed(car_index);
    if (((hud_flags[camera_get_current_view()]) >> 0x1BU) & 1) {
        font_reset();
        font_set_type((0xF));
        font_set_pos(484.0f, 424.0f);
        font_set_spacing(2.0f, 0.0f);
        font_set_viewport_relative((1U));
        font_printf("%4d", speed);
        packet = sprite_default_packet;
        packet.image = 0x9401;
        packet.x = 588.0f;
        packet.y = 443.0f;
        sprite_draw_in_viewport(&packet);
    }
}
/* fzgx:end hud_draw_speed */

/* fzgx:begin hud_draw_speed_split */
void hud_draw_speed_split(s32 car_index, s32 x, s32 y) {
    FontDrawPacket packet;
    s32 speed;

    speed = car_get_speed(car_index);
    if (((hud_flags[camera_get_current_view()]) >> 0x1BU) & 1) {
        font_reset();
        font_set_type((0xF));
        font_set_pos(x, y);
        font_set_scale(0.6666667f, 0.6875f);
        font_set_spacing(1.0f, 0.0f);
        font_printf("%4d", speed);
        packet = sprite_default_packet;
        packet.image = 0x9401;
        packet.x = (x + 0x45);
        packet.y = (y + 0xA);
        SprToBuf((FontDrawPacket *)(&packet));
    }
}
/* fzgx:end hud_draw_speed_split */

/* fzgx:begin hud_draw_lap_list */
static const GXColor hud_lap_list_last_color = {0xFF, 0xFF, 0xFF, 0};
static const GXColor hud_lap_list_add_color = {0, 0, 0, 0};
static const GXColor hud_lap_list_initial_color = {0xFF, 0xFF, 0xFF, 0};
static const GXColor hud_lap_list_last_best_color = {0xFF, 0xFF, 0, 0};
static const GXColor hud_lap_list_best_color = {0xFF, 0xFF, 0, 0};
static const GXColor hud_lap_list_normal_color = {0xFF, 0xFF, 0xFF, 0};

void hud_draw_lap_list(int x, int y) {
    GXColor color;
    HudLapTimeRow sprite;
    HudResultView *list;
    HudLapTimesView *entry;
    s32 i;
    s32 skip;
    u32 lap_time;
    f32 step;
    f32 alpha;
    f32 scale;
    f32 shrink;
    f32 fade;
    s32 n;
    s32 last;
    s32 k;

    scale = 1.0f;
    color = hud_lap_list_last_color;
    if ((hud_flags[camera_get_current_view()] >> 24) & 1) {
        list = game_result_get_player_ptr(((s32)camera_get_current_view()));
        entry = &((HudLapTimesView *)&hud_lap_times)[camera_get_current_view()];
        alpha = 1.0f - list->lap_time_timer / 15.0f;
        n = list->count;
        if (n < 1) {
            return;
        }
        if (n > 4) {
            skip = n - 4;
            if (entry->list_scroll_timer != 0) {
                alpha = 1.0f;
                skip--;
                scale = entry->list_scroll_timer / 15.0f;
            }
            n = 4;
        } else {
            skip = 0;
        }
        sprite.x = x;
        sprite.y = y;
        sprite.scaleX = 0.7f;
        sprite.scaleY = 0.8f;
        sprite.alpha = 1.0f;
        sprite.index = -1;
        sprite.color_add = hud_lap_list_add_color;
        sprite.color = hud_lap_list_initial_color;
        if (entry->list_scroll_timer != 0) {
            entry->list_scroll_timer--;
        }
        last = n + skip;
        lap_time = list->times[--last % 8];
        if (lap_time == entry->best_lap_time) {
            if (entry->best_lap != last) {
                entry->prev_best_lap = entry->best_lap;
                entry->fade_timer = 60;
                entry->best_lap = last;
            }
            color = hud_lap_list_last_best_color;
        }
        step = 22.0f * scale;
        shrink = 0.8f;
        sprite.index = skip;
        for (i = 0; i < n - 1; i++) {
            k = i + skip;
            sprite.time = list->times[k % 8];
            if (i == 0) {
                sprite.scaleY = scale;
            } else {
                sprite.scaleY = 1.0f;
            }
            sprite.scaleY *= shrink;
            if (entry->best_lap == k) {
                sprite.color = hud_lap_list_best_color;
            } else if (entry->prev_best_lap == k && entry->fade_timer != 0) {
                fade = 1.0f - entry->fade_timer / 60.0f;
                fade *= 255.0f;
                sprite.color.b = fade;
                sprite.color.r = 255;
                sprite.color.g = 255;
            } else {
                sprite.color = hud_lap_list_normal_color;
            }
            hud_draw_lap_time_row(&sprite);
            if (i == 0) {
                sprite.y += step;
            } else {
                sprite.y += 22.0f;
            }
            sprite.index++;
        }
        if (entry->fade_timer != 0) {
            entry->fade_timer--;
        }
        sprite.time = lap_time;
        sprite.color = color;
        sprite.alpha = alpha;
        hud_draw_lap_time_row(&sprite);
    }
}
/* fzgx:end hud_draw_lap_list */

/* fzgx:begin hud_start_lap_list_scroll */
// Starts the 15-frame scroll of a view's lap list.

void hud_start_lap_list_scroll(u8 value) {
    (&hud_lap_times[0].list_scroll_timer)[value * 0xc] = 0xf;
}
/* fzgx:end hud_start_lap_list_scroll */

/* fzgx:begin hud_draw_lap_time */
static const GXColor hud_lap_time_add_color = {0, 0, 0, 0};
static const GXColor hud_lap_time_color = {0xFF, 0xFF, 0xFF, 0};

void hud_draw_lap_time(pos_x, pos_y, view)
u32 pos_x;
u32 pos_y;
u32 view;
{
	HudLapTimeState *p = (HudLapTimeState *)((u8 *)&hud_lap_times + view * 12);
	struct HudLapTimeRowParams out;
	FontDrawPacket msg;

	if (((hud_flags[camera_get_current_view()] >> 24) & 1) != 0) {
		msg = sprite_default_packet;
		msg.image = 0x9402;
		msg.x = 560.0f;
		msg.y = (s32)pos_y;
		sprite_draw_in_viewport(&msg);
		msg = sprite_default_packet;
		msg.image = 0x940A;
		msg.x = 586.0f;
		msg.y = (s32)pos_y;
		sprite_draw_in_viewport(&msg);

		out.x = (s32)pos_x;
		out.y = (s32)(pos_y + 14);
		out.scale_x = 0.7f;
		out.scale_y = 0.8f;
		out.alpha = 1.0f;
		out.lap = -1;
		out.color_add.c = hud_lap_time_add_color;
		out.color.c = hud_lap_time_color;
		out.time = p->lap_time;
		if (p->best_lap_time != 0) {
			if ((p->lap_time & 0xFFFFF000) == 0) {
				f32 t = (p->lap_time & 0xFFF) / 1000.0f;
				f32 x = 2.0f * t;

				out.color_add.c.r = (255.0f * (1.0f - t));
				out.color_add.c.g = (255.0f * (1.0f - t));
				out.color_add.c.b = (255.0f * (1.0f - t));
				if (x > 1.0f) {
					x = 1.0f;
				}
				out.color.c.a = (255.0f * (1.0f - x));
			}
		}
		hud_draw_lap_time_row(&out);
	}
}
/* fzgx:end hud_draw_lap_time */

/* fzgx:begin hud_draw_lap_time_row */
static const struct HudLapRowDigitImages hud_lap_time_row_digit_images = {HUD_IMAGE(0x9440), HUD_IMAGE(0x9441), HUD_IMAGE(0x9442), HUD_IMAGE(0x9443), HUD_IMAGE(0x9444), HUD_IMAGE(0x9445), HUD_IMAGE(0x9446), HUD_IMAGE(0x9447), HUD_IMAGE(0x9448), HUD_IMAGE(0x9449)};
static const struct HudLapRowAdvances hud_lap_time_row_char_advances = {0x41B00000, 0x41800000, 0x41C80000, 0x41B00000, 0x41B00000, 0x41200000, 0x41B00000, 0x41B00000, 0x41200000, 0x41B00000, 0x41B00000, 0x41B00000};
static const GXColor hud_lap_time_row_lap_tens_color = {0xFF, 0xFF, 0xFF, 0};
static const GXColor hud_lap_time_row_lap_ones_color = {0xFF, 0xFF, 0xFF, 0};
static const GXColor hud_lap_time_row_separator_base_color = {0xFF, 0xFF, 0xFF, 0};
static const GXColor hud_lap_time_row_digit_base_color = {0xFF, 0xFF, 0xFF, 0};

static inline f32 hud_transparency_to_alpha(u8 a) {
    return 1.0f - a / 255.0f;
}

void hud_draw_lap_time_row(void *row) {
    FontDrawPacket packet;
    struct HudLapRowDigitImages digit_images = hud_lap_time_row_digit_images;
    struct HudLapRowAdvances advances = hud_lap_time_row_char_advances;
    s32 i;
    s32 lap = ((struct HudLapTimeRowInput *)row)->lap;
    u32 time = ((struct HudLapTimeRowInput *)row)->time;
    s32 first = 0;
    packet = sprite_default_packet;
    packet.x = sprite_to_viewport_x(((struct HudLapTimeRowInput *)row)->x);
    packet.y = sprite_to_viewport_y(((struct HudLapTimeRowInput *)row)->y);
    packet.scale_x = ((struct HudLapTimeRowInput *)row)->alpha * ((struct HudLapTimeRowInput *)row)->scale_x * ((u32)camera_get_view_count() == 1 ? 1.0f : 0.8f);
    packet.scale_y = ((struct HudLapTimeRowInput *)row)->scale_y * ((u32)camera_get_view_count() == 1 ? 1.0f : 0.8f);
    packet.flags = 5;
    packet.alpha = ((struct HudLapTimeRowInput *)row)->alpha;
    packet.color_add = ((struct HudLapTimeRowInput *)row)->color_add;
    if ((u32)camera_get_view_count() > 1) {
        if (camera_get_current_view() & 1) packet.x -= 9.0f;
        else packet.x += 5.0f;
    }
    if (lap == -1) first = 3;
    else if (lap < 9) first = 1;
    for (i = 11; i >= first; i--) {
        packet.x -= (((struct HudLapTimeRowInput *)row)->scale_x * (((struct HudLapTimeRowInput *)row)->alpha * ((f32 *)&advances)[i]) * ((u32)camera_get_view_count() == 1 ? 1.0f : 0.8f));
        if (i != 2) {
            packet.color = ((struct HudLapTimeRowInput *)row)->color;
            switch (i) {
            case 0: packet.image = ((u32 *)&digit_images)[((lap + 1) / 10) % 10]; packet.color = hud_lap_time_row_lap_tens_color; break;
            case 1: packet.image = ((u32 *)&digit_images)[(lap + 1) % 10]; packet.color = hud_lap_time_row_lap_ones_color; break;
            case 3: packet.image = ((u32 *)&digit_images)[((time >> 20) & 255) / 10]; break;
            case 4: packet.image = ((u32 *)&digit_images)[((time >> 20) & 255) % 10]; break;
            case 6: packet.image = ((u32 *)&digit_images)[((time >> 12) & 255) / 10]; break;
            case 7: packet.image = ((u32 *)&digit_images)[((time >> 12) & 255) % 10]; break;
            case 9: packet.image = ((u32 *)&digit_images)[(time & 4095) / 100]; break;
            case 10: packet.image = ((u32 *)&digit_images)[((time & 4095) / 10) % 10]; break;
            case 11: packet.image = ((u32 *)&digit_images)[(time & 4095) % 10]; break;
            case 5: packet.image = HUD_IMAGE(0x943E); break;
            case 8: packet.image = HUD_IMAGE(0x943F); break;
            default: packet.image = HUD_IMAGE(0x9440); break;
            }
            packet.alpha = ((struct HudLapTimeRowInput *)row)->alpha;
            SprToBuf(&packet);
            if ((s32)packet.image == HUD_IMAGE(0x943E) || (s32)packet.image == HUD_IMAGE(0x943F)) {
                packet.image = HUD_IMAGE(0x942F);
                packet.z += 0.01f;
                packet.color = hud_lap_time_row_separator_base_color;
                packet.alpha = hud_transparency_to_alpha(((struct HudLapTimeRowInput *)row)->color.a);
                sprite_draw_in_viewport(&packet);
            } else {
                packet.image = HUD_IMAGE(0x9430);
                packet.z += 0.01f;
                packet.color = hud_lap_time_row_digit_base_color;
                packet.alpha = hud_transparency_to_alpha(((struct HudLapTimeRowInput *)row)->color.a);
                sprite_draw_in_viewport(&packet);
            }
        }
    }
}
/* fzgx:end hud_draw_lap_time_row */

/* fzgx:begin hud_draw_race_time */
static const struct HudRaceTimeDigitImages hud_race_time_digit_images = {HUD_IMAGE(0x9440), HUD_IMAGE(0x9441), HUD_IMAGE(0x9442), HUD_IMAGE(0x9443), HUD_IMAGE(0x9444), HUD_IMAGE(0x9445), HUD_IMAGE(0x9446), HUD_IMAGE(0x9447), HUD_IMAGE(0x9448), HUD_IMAGE(0x9449)};

void hud_draw_race_time(s32 x, s32 y, s32 minutes, s32 seconds, s32 ms) {
    FontDrawPacket packet;
    struct HudRaceTimeDigitImages digit_images;
    s32 view;
    digit_images = hud_race_time_digit_images;
    view = ((s32)camera_get_current_view());
    if (((hud_flags[view] >> 25) & 1) != 0) {
        packet = sprite_default_packet;
        packet.y = (f32)(y + 14);
        packet.image = digit_images.a[(minutes / 10) % 10];
        packet.x = (f32)x;
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images.a[minutes % 10];
        packet.x = (f32)(x + 22);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x943e);
        packet.x = (f32)(x + 44);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x942f);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images.a[(seconds / 10) % 10];
        packet.x = (f32)(x + 54);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images.a[seconds % 10];
        packet.x = (f32)(x + 78);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x943f);
        packet.x = (f32)(x + 98);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x942f);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images.a[(ms / 100) % 10];
        packet.x = (f32)(x + 108);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images.a[(ms / 10) % 10];
        packet.x = (f32)(x + 130);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images.a[ms % 10];
        packet.x = (f32)(x + 152);
        sprite_draw_in_viewport(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet = sprite_default_packet;
        packet.image = 0x940a;
        packet.x = 586.0f;
        packet.y = (f32)y;
        sprite_draw_in_viewport(&packet);
    }
}
/* fzgx:end hud_draw_race_time */

/* fzgx:begin hud_draw_split_dummy */

void hud_draw_split_dummy(s32 car_index, s32 x, s32 y) {
}
/* fzgx:end hud_draw_split_dummy */

/* fzgx:begin hud_draw_lap_count */
void hud_draw_lap_count(x, y, lap, lap_count)
s32 x;
s32 y;
s32 lap;
s32 lap_count;
{
    s32 i;
    struct HudLapCountDigitImages digit_images = {HUD_IMAGE(0x9440), HUD_IMAGE(0x9441), HUD_IMAGE(0x9442), HUD_IMAGE(0x9443), HUD_IMAGE(0x9444), HUD_IMAGE(0x9445), HUD_IMAGE(0x9446), HUD_IMAGE(0x9447), HUD_IMAGE(0x9448), HUD_IMAGE(0x9449)};
    FontDrawPacket packet;
    s32 v;

    i = camera_get_current_view();
    if (((hud_flags[i] >> 26) & 1) != 0) {
        if (lap_count < 10) {
            packet = sprite_default_packet;
            v = (lap % 10);
            packet.image = digit_images.images[v];
            packet.x = x;
            packet.y = y;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = 0x941E;
            packet.x = (x + 22);
            packet.y = y;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            v = (lap_count % 10);
            packet.image = digit_images.images[v];
            packet.x = (x + 34);
            packet.y = y;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = 0x9402;
            packet.x = (x + 30);
            packet.y = (y + 26);
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
        } else {
            packet = sprite_default_packet;
            v = (lap / 10);
            packet.image = digit_images.images[v];
            packet.x = (x - 16);
            packet.y = y;
            packet.scale_x *= 0.8f;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            v = (lap % 10);
            packet.image = digit_images.images[v];
            packet.x = (x + 1);
            packet.y = y;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = 0x941E;
            packet.x = (x + 20);
            packet.y = y;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            v = (lap_count / 10);
            packet.image = digit_images.images[v];
            packet.x = (x + 31);
            packet.y = y;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            v = (lap_count % 10);
            packet.image = digit_images.images[v];
            packet.x = (x + 48);
            packet.y = y;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = 0x9402;
            packet.x = (x + 41);
            packet.y = (y + 26);
            packet.scale_x = 1.0f;
            sprite_draw_in_viewport( (FontDrawPacket *)(void *)(&packet));
        }
    }
}
/* fzgx:end hud_draw_lap_count */

/* fzgx:begin hud_draw_lap_count_split */
void hud_draw_lap_count_split(s32 car_index, s32 x, s32 y) {
    typedef struct {
        u8 pad_0[0x118];
        s32 lap;
    } HudLapCountProgress;
    FontDrawPacket packet;
    u32 digit_images[10] = {HUD_IMAGE(0x9440), HUD_IMAGE(0x9441), HUD_IMAGE(0x9442), HUD_IMAGE(0x9443), HUD_IMAGE(0x9444), HUD_IMAGE(0x9445), HUD_IMAGE(0x9446), HUD_IMAGE(0x9447), HUD_IMAGE(0x9448), HUD_IMAGE(0x9449)};
    s32 lap_number;
    s32 lap_total;

    lap_number = ((HudLapCountProgress *)car_get_progress(car_index))->lap + 1;
    lap_total = game_get_lap_count();
    if (((hud_flags)[camera_get_current_view()] >> 26) & 1) {
        if (lap_total < 10) {
            packet = sprite_default_packet;
            packet.image = digit_images[lap_number % 10];
            packet.x = (x + 3);
            packet.y = y;
            packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
            packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
            SprToBuf(&packet);
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x941E;
            packet.x = (x + 0x12);
            packet.y = y;
            packet.scale_x *= 10.0f / bitmap_get_image_width(0x941E);
            packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = digit_images[lap_total % 10];
            packet.x = (x + 0x1C);
            packet.y = y;
            packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
            packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
            SprToBuf(&packet);
            packet.image = HUD_IMAGE(0x9430);
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = 0x9402;
            packet.x = (x + 0x2D);
            packet.y = (y + 9);
            SprToBuf(&packet);
            return;
        }
        packet = sprite_default_packet;
        packet.image = digit_images[lap_number / 10];
        packet.x = (x - 0x1D);
        packet.y = y;
        packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
        packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet.image = digit_images[lap_number % 10];
        packet.x = (x - 0xD);
        packet.y = y;
        SprToBuf(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x941E;
        packet.x = (x + 2);
        packet.y = y;
        packet.scale_x *= 10.0f / bitmap_get_image_width(0x941E);
        packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = digit_images[lap_total / 10];
        packet.x = (x + 0xC);
        packet.y = y;
        packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
        packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet.image = digit_images[lap_total % 10];
        packet.x = (x + 0x1C);
        packet.y = y;
        SprToBuf(&packet);
        packet.image = HUD_IMAGE(0x9430);
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x9402;
        packet.x = (x + 0x2D);
        packet.y = (y + 9);
        SprToBuf(&packet);
    }
}
/* fzgx:end hud_draw_lap_count_split */

/* fzgx:begin hud_draw_player_number */
void hud_draw_player_number(s32 car_index, s32 x, s32 y) {
    FontDrawPacket packet;
    f32 number_x;
    f32 number_y;

{
    s32 view;
    view = camera_get_current_view();
    packet = sprite_default_packet;
    packet.image = HUD_IMAGE(0x9421);
    sprite_set_cell_grid(0, 0, 24, 20, 2, 2);
    packet.x = x;
    packet.y = y;
    packet.z = 10.0f;
    sprite_set_cell(&packet, packet.image, (view % 2), (view / 2));
}
    SprToBuf(&packet);
    packet = sprite_default_packet;
    number_x = x + 12;
    packet.image = HUD_IMAGE(0x9422);
    number_y = y + 10;
    packet.x = number_x;
    packet.y = number_y;
    packet.z = 20.0f;
    packet.flags = 10;
    SprToBuf(&packet);
}
/* fzgx:end hud_draw_player_number */

/* fzgx:begin hud_show_reverse_warning */
void hud_show_reverse_warning(int car_index) {
    typedef struct {
        u8 pad_00[0x10C];
        s32 is_reverse;
        s32 reverse_changed;
    } HudReverseProgress;
    u32 index;
    HudReverseProgress *actor;
    HudReverseWarningSprite *state;
    f32 factor;

    index = camera_get_current_view();
    if (((hud_flags[index] >> 19) & 1) == 0) {
        return;
    }

    actor = (HudReverseProgress *)car_get_progress(car_index);
    if (actor == 0) {
        return;
    }
    if (actor->is_reverse == 0) {
        return;
    }
    if (actor->reverse_changed == 0) {
        return;
    }

    state = (void *)sprite_alloc_object();
    if (state == 0) {
        return;
    }

    state->image = HUD_IMAGE(0x9435);
    state->x = 320.0f;
    state->y = 240.0f;
    state->z = 999.0f;

    if (camera_get_view_count() == 1) {
        factor = 1.0f;
    } else {
        factor = 0.8f;
    }
    state->scale_x *= factor;

    if (camera_get_view_count() == 1) {
        factor = 1.0f;
    } else {
        factor = 0.8f;
    }
    state->scale_y *= factor;

    state->flags = 10;
    {
        GXColor color = {0xFF, 0x88, 0x33, 0xFF};
        state->color = color;
    }

    if (camera_get_view_count() == 1 && (s32)sprite_wide_anchor_enabled != 0) {
        u32 value = state->flags | 0x8000000;
        state->flags = value;
        state->wide_anchor_x = (s32)sprite_wide_anchor_x;
    }

    state->state = 0;
    state->update = (void (*)())hud_update_reverse_warning;
    state->car_index = (void *)(uintptr_t)car_index;
    state->x = sprite_to_viewport_x(state->x);
    state->y = sprite_to_viewport_y(state->y);
}
/* fzgx:end hud_show_reverse_warning */

/* fzgx:begin hud_update_reverse_warning */
void hud_update_reverse_warning(HudWarningSprite *object) {
    s32 state;
    s32 car_index;
    HudWarningProgress *target;

    state = object->state;
    object->state = (state + 1 > 59) ? 0 : ((++state < 0) ? 59 : state);
    if (object->state < 0x1e) {
        object->alpha = 1.0f;
    } else {
        object->alpha = 0.0f;
    }
    if (car_get_restart_timer(object->car_index) != 0) {
        object->alpha = 0.0f;
        object->used = 0;
    }
    if (object->state == 0x1e) {
        car_index = object->car_index;
        target = ((void *)car_get_progress(car_index));
        if (target != 0) {
            if (target->is_reverse == 0) {
                object->used = 0;
            }
            if ((car_get_flags(car_index) & 0x10010880) != 0) {
                object->used = 0;
            }
        }
    }
}
/* fzgx:end hud_update_reverse_warning */

/* fzgx:begin hud_draw_course_out */
void hud_draw_course_out(int car_index) {
s32 base;
s32 y;
s32 n;
s32 i;
FontDrawPacket pkt;
f32 scale;
f32 step;
f32 count;
if (!(car_get_flags(car_index) & 0x10010080)) {
n = car_get_restart_timer(car_index);
if (n > 0x14 && n < 0xAA) {
pkt = sprite_default_packet;
pkt.image = 0x940C;
pkt.z = 999.0f;
if (camera_get_view_count() == 1) {
scale = 1.0f;
} else {
scale = 0.8f;
}
pkt.scale_x *= scale;
if (camera_get_view_count() == 1) {
scale = 1.0f;
} else {
scale = 0.8f;
}
pkt.scale_y *= scale;
base = n - 0x14;
pkt.alpha = 0.0f;
for (i = 0, y = 0; i < 13; i++, y += 4) {
s32 d;
pkt.scale_y = 1.0f;
d = base - i;
if (i < 6) {
if (d > 0 && d < 0xA) {
pkt.flags = 9;
pkt.x = 320.0f - (f32)((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
} else {
pkt.flags = 0xB;
pkt.x = 320.0f + (f32)((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
}
} else if (d > 0 && d < 0xA) {
pkt.flags = 0xB;
pkt.x = 320.0f + (f32)((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
} else {
pkt.flags = 9;
pkt.x = 320.0f - (f32)((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
}
pkt.y = (f32)y + (240.0f - (f32)((bitmap_get_image_height(pkt.image) >> 1U) & 0x7FFF));
if (d > 0 && d < 0xA) {
pkt.scale_x *= mathutil_sqrt(10.0f / (f32)(d + 1));
pkt.alpha = (f32)d / 10.0f;
} else if (d > 0x82 && d < 0x96) {
pkt.scale_x *= mathutil_sqrt(20.0f / (f32)(0x97 - d));
pkt.alpha = (f32)(0x96 - d) / 20.0f;
} else if (d >= 0xA && d <= 0x82) {
pkt.scale_x = 1.0f;
pkt.alpha = 1.0f;
} else if (d <= 0 || d >= 0x96) {
pkt.alpha = 0.0f;
}
count = 13.0f;
step = 0.07692308f;
pkt.v0 = (f32)i / count;
pkt.v1 = (f32)(i + 1) / count;
pkt.scale_y *= step;
SprToBuf(&pkt);
}
}
}
}
/* fzgx:end hud_draw_course_out */

/* fzgx:begin hud_draw_story_gauges */
static const GXColor hud_story_total_tens_color = {0xFF, 0xF2, 0, 0xFF};
static const GXColor hud_story_total_ones_color = {0xFF, 0xF2, 0, 0xFF};
static const GXColor hud_story_slash_color = {0xFF, 0xF2, 0, 0xFF};

static inline f32 hud_calc_count_shrink_scale(s32 n, f32 scale) {
    if (n > 15) {
        return scale;
    }
    return n / 15.0f;
}

typedef struct HudStoryProgress {
    u8 pad_00[0xF8];
    f32 race_distance;         /* 0x0F8 */
    f32 course_length;         /* 0x0FC */
} HudStoryProgress;

void hud_draw_story_gauges(void) {
    FontDrawPacket count_packet;
    FontDrawPacket speed_packet;
    FontDrawPacket distance_packet;
    s8 a;
    s8 d;
    s32 shown_count;
    s8 cur;
    f32 x0;
    f32 y0;
    f32 s;
    s32 n;
    s32 m;
    s32 i;
    f32 scale;
    f32 y;
    f32 v;
    s32 j;
    s32 c;
    f32 t;

    n = 0;
    if (hud_story_source.timer != NULL) {
        n = *hud_story_source.timer;
    }
    hud_draw_time_left(n);

    if (((hud_flags)[camera_get_current_view()] >> 14) & 1) {
        if (camera_get_view_count() == 1) {
            sprite_set_wide_anchor(0xA0);
        }
        count_packet = sprite_default_packet;
        count_packet.image = 0xBA0D;
        count_packet.x = 108.0f;
        count_packet.y = 24.0f;
        SprToBuf(&count_packet);

        a = phys_get_obj_count(1);
        d = a - phys_count_remaining_objs(1);
        scale = 1.0f;
        shown_count = d;
        if (hud_story_source.timer != NULL) {
            n = *hud_story_source.timer;
            if (n > 0) {
                shown_count = d - 1;
                scale = hud_calc_count_shrink_scale(n, scale);
            }
        }
        cur = shown_count;
        count_packet = sprite_default_packet;
        count_packet.image = 0xBA1D;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(cur / 10) * 18, 0, 18, 24);
        count_packet.x = 133.0f;
        count_packet.y = 36.0f;
        count_packet.flags = 9;
        if ((s8)(cur / 10) != (s8)(d / 10)) {
            count_packet.scale_y = scale;
            count_packet.alpha = scale;
        }
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = 0xBA1D;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(cur % 10) * 18, 0, 18, 24);
        count_packet.x = 149.0f;
        count_packet.y = 36.0f;
        count_packet.flags = 9;
        if ((s8)(cur % 10) != (s8)(d % 10)) {
            count_packet.scale_y = scale;
            count_packet.alpha = scale;
        }
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = 0xBA1D;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(a / 10) * 18, 0, 18, 24);
        count_packet.x = 181.0f;
        count_packet.y = 36.0f;
        count_packet.flags = 9;
        count_packet.color = hud_story_total_tens_color;
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = 0xBA1D;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(a % 10) * 18, 0, 18, 24);
        count_packet.x = 197.0f;
        count_packet.y = 36.0f;
        count_packet.flags = 9;
        count_packet.color = hud_story_total_ones_color;
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = 0xBA1E;
        count_packet.x = 168.0f;
        count_packet.y = 26.0f;
        count_packet.color = hud_story_slash_color;
        SprToBuf(&count_packet);
        sprite_clear_wide_anchor();
    }

    if (((hud_flags)[camera_get_current_view()] >> 13) & 1) {
        n = 0;
        m = 800;
        if (camera_get_view_count() == 1) {
            sprite_set_wide_anchor(0);
        }
        if (hud_story_source.speed != NULL) {
            n = *hud_story_source.speed;
        }
        if (hud_story_source.speed_target_or_slot != 0) {
            m = hud_story_source.speed_target_or_slot;
        }

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA10;
        speed_packet.x = 30.0f;
        speed_packet.y = 117.0f;
        speed_packet.z -= 0.01f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA14;
        speed_packet.x = 24.0f;
        speed_packet.y = 432.0f;
        speed_packet.z -= 0.05f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA0F;
        speed_packet.x = 34.0f;
        speed_packet.y = 121.0f;
        speed_packet.z -= 0.02f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA20;
        speed_packet.x = 34.0f;
        speed_packet.y = 121.0f;
        speed_packet.z -= 0.03f;
        speed_packet.scale_y = 40.5f;
        SprToBuf(&speed_packet);

        y = 430.0f - 309.0f * (n - m) / 300.0f;
        if (y < 116.0f) {
            y = 116.0f;
        } else if (y > 430.0f) {
            y = 430.0f;
        }

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA02;
        speed_packet.x = 19.0f;
        speed_packet.y = y - 5.0f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA02;
        speed_packet.x = 49.0f;
        speed_packet.y = y - 5.0f;
        speed_packet.rotation_z = -0x8000;
        speed_packet.flags = 15;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA1B;
        speed_packet.x = 30.0f;
        speed_packet.y = y;
        speed_packet.z -= 0.04f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA07;
        speed_packet.x = 131.0f;
        speed_packet.y = y - 4.0f;
        SprToBuf(&speed_packet);

        for (i = 0; (i < 5 && n > 0) || (i == 0 && n <= 0); i++) {
            speed_packet = sprite_default_packet;
            speed_packet.image = 0xBA04;
            sprite_set_image_rect(&speed_packet, speed_packet.image, (s8)(n % 10) * 20, 0, 20, 20);
            speed_packet.x = 110.0f - 18.0f * i;
            speed_packet.y = y - 13.0f;
            SprToBuf(&speed_packet);
            n /= 10;
        }

        for (i = 0; i < 3 && m > 0; i++) {
            speed_packet = sprite_default_packet;
            speed_packet.image = 0xBA05;
            sprite_set_image_rect(&speed_packet, speed_packet.image, (s8)(m % 10) * 12, 0, 12, 12);
            speed_packet.x = 83.0f - 12.0f * i;
            speed_packet.y = 439.0f;
            speed_packet.scale_y = 1.5f;
            SprToBuf(&speed_packet);
            m /= 10;
        }

        speed_packet = sprite_default_packet;
        speed_packet.image = 0xBA00;
        speed_packet.x = 95.0f;
        speed_packet.y = 445.0f;
        SprToBuf(&speed_packet);
        sprite_clear_wide_anchor();
    }

    if (((hud_flags)[camera_get_current_view()] >> 12) & 1) {
        v = 0.0f;
        if (camera_get_view_count() == 1) {
            sprite_set_wide_anchor(0xA0);
        }
        if (hud_story_source.race_state != NULL && hud_story_source.progress != NULL) {
            HudStoryProgress *u8p = (HudStoryProgress *)hud_story_source.progress;
            v = u8p->course_length * hud_story_source.race_state[4] - u8p->race_distance;
        }
        x0 = 105.0f;
        y0 = 24.0f;
        s = 1.0f;
        if (v < 1000.0f) {
            x0 = 200.0f;
            y0 = 128.0f;
            s = 1.5f;
        }
        c = v;

        distance_packet = sprite_default_packet;
        distance_packet.image = 0xBA13;
        distance_packet.x = x0;
        distance_packet.y = y0;
        distance_packet.scale_x *= s;
        distance_packet.scale_y *= s;
        SprToBuf(&distance_packet);

        distance_packet = sprite_default_packet;
        distance_packet.image = 0xBA08;
        distance_packet.x = x0 + 130.0f * s;
        distance_packet.y = y0 + 9.0f * s;
        distance_packet.scale_x *= s;
        distance_packet.scale_y *= s;
        SprToBuf(&distance_packet);

        for (j = 0; (j < 5 && c > 0) || (j == 0 && c <= 0); j++) {
            distance_packet = sprite_default_packet;
            distance_packet.image = 0xBA04;
            sprite_set_image_rect(&distance_packet, distance_packet.image, (s8)(c % 10) * 20, 0, 20, 20);
            distance_packet.y = y0;
            t = (109.0f - 19.0f * j);
            distance_packet.x = x0 + t * s;
            distance_packet.scale_x *= s;
            distance_packet.scale_y *= s;
            SprToBuf(&distance_packet);
            c /= 10;
        }
        sprite_clear_wide_anchor();
    }
}
/* fzgx:end hud_draw_story_gauges */

/* fzgx:begin hud_draw_story_messages */
void hud_draw_story_messages(void) {
    FontDrawPacket packet;
    FontDrawPacket packet2;
    FontDrawPacket packet3;
#if VERSION != VERSION_JPN
    f32 goal_max_speed;
    u8 destroy_count;
    ClearRecord *rec;
#endif
    s32 n;
    s32 m;
    s32 k;
    s32 j;
    s32 angle;
    u32 i;
    f32 t;
    f32 v;
    f32 c;
    f32 scale;

    if ((hud_flags[camera_get_current_view()] >> 11) & 1) {
        f32 time = 0.0f;
        s32 slot = 0;
        f32 xs[2] = {149.0f, 480.0f};
        f32 ys[2] = {36.0f, 36.0f};
        f32 x0;
        f32 y0;
        s32 *p;
        p = hud_story_source.timer;
        if (p != NULL) {
            time = *p;
        }
        if (hud_story_source.speed_target_or_slot != 0) {
            slot = hud_story_source.speed_target_or_slot;
        }
        if (time > 15.0f) {
            t = 1.0f;
        } else {
            t = time / 15.0f;
        }
        packet = sprite_default_packet;
        packet.image = 0xBA0E;
        x0 = xs[slot];
        y0 = ys[slot];
        packet.x = x0 + t * (320.0f - x0);
        packet.y = y0 + t * (240.0f - y0);
        packet.scale_y = packet.scale_x = (32.0f + 112.0f * t) / 144.0f;
        packet.alpha = (t < 0.2f) ? 0.2f : t;
        packet.flags = 10;
        SprToBuf(&packet);
    }

    if ((hud_flags[camera_get_current_view()] >> 10) & 1) {
        packet = sprite_default_packet;
        packet.image = 0xBA0B;
        packet.x = 320.0f;
        packet.y = 240.0f;
        if ((hud_flags[camera_get_current_view()] >> 3) & 1) {
            packet.y -= 44.0f;
        }
        packet.flags = 10;
        SprToBuf(&packet);
    }

    if ((hud_flags[camera_get_current_view()] >> 7) & 1) {
        packet = sprite_default_packet;
        packet.image = 0xBA15;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.flags = 10;
        SprToBuf(&packet);
    }

    if ((hud_flags[camera_get_current_view()] >> 6) & 1) {
        font_reset();
        font_set_pos(320.0f, 240.0f);
        font_set_align(9);
        font_printf("YOU LOSE!");
    }

    if ((hud_flags[camera_get_current_view()] >> 5) & 1) {
        font_reset();
        font_set_pos(320.0f, 240.0f);
        font_set_align(9);
        font_printf("BOMB!");
    }

    if ((hud_flags[camera_get_current_view()] >> 3) & 1) {
        n = 0;
        if (hud_story_source.timer != NULL) {
            n = *hud_story_source.timer;
        }
        m = n % 60;
        packet = sprite_default_packet;
        v = (m > 30) ? m - 30 : 0;
        packet.image = 0xBA0A;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z -= 0.01f;
        packet.flags = 10;
        scale = 1.0f + v / 10.0f;
        packet.scale_x = scale;
        packet.scale_y = scale;
        packet.alpha = 1.0f - v / 30.0f;
        sprite_set_image_rect(&packet, packet.image, n / 60 * 60, 0, 60, 52);
        SprToBuf(&packet);
    }

    if ((hud_flags[camera_get_current_view()] >> 9) & 1) {
        packet2 = sprite_default_packet;
        n = 0;
        if (hud_story_source.timer != NULL) {
            n = *hud_story_source.timer;
        }
        packet2.image = 0xBA09;
        if (n > 105.0) {
            t = (f32)(n - 105.0) / 15.0f;
            packet2.flags = 10;
            packet2.x = 320.0f;
            packet2.y = 240.0f;
            packet2.scale_x = packet2.scale_y = 1.0f + 9.0f * t;
            packet2.alpha = 1.0f - t;
            SprToBuf(&packet2);
        } else {
            k = n - 105.0;
            angle = 0x10000 - (k % 60) * 0x444;
            packet2.flags = 9;
            packet2.scale_x = 0.0625f;
            for (i = 0, j = 0; i < 16; i++, j += 0x800) {
                c = 1.0f + mathutil_sin( (s16)(angle - j));
                packet2.x = 100.0f + 27.5f * i;
                packet2.y = 240.0f;
                c = 255.0f * (0.5f * c);
                packet2.u0 = packet2.scale_x * i;
                packet2.u1 = packet2.scale_x * (i + 1);
                packet2.color_add.r = c;
                packet2.color_add.g = c;
                packet2.color_add.b = c;
                SprToBuf(&packet2);
            }
        }
    }

    if ((hud_flags[camera_get_current_view()] >> 8) & 1) {
        packet3 = sprite_default_packet;
        n = 0;
        if (hud_story_source.timer != NULL) {
            n = *hud_story_source.timer;
        }
        packet3.image = 0xBA0C;
        if (n > 105.0) {
            t = (f32)(n - 105.0) / 15.0f;
            packet3.flags = 10;
            packet3.x = 320.0f;
            packet3.y = 240.0f;
            packet3.scale_x = packet3.scale_y = 1.0f + 9.0f * t;
            packet3.alpha = 1.0f - t;
            SprToBuf(&packet3);
        } else {
            packet3.flags = 10;
            packet3.x = 320.0f;
            packet3.y = 240.0f;
            SprToBuf(&packet3);
        }
    }

#if VERSION != VERSION_JPN
    if ((hud_flags[camera_get_current_view()] >> 1) & 1) {
        rec = ((ClearRecord *)game_get_goal_record(car_get_own_player_index(), &goal_max_speed, &destroy_count));
        font_reset();
        font_set_type(5);
        font_enable_flags(0x80000000);
        font_set_align(2);
        font_set_pos(320.0f, 320.0f);
        font_set_color((GXColor){0xFF, 0xFF, 0, 0});
        font_set_space_scale(0.5f);
        font_set_scale(1.5f, 1.5f);
        font_printf("CLEAR TIME");
        font_reset();
        font_set_type(5);
        font_set_scale(1.5f, 1.5f);
        font_set_pos(320.0f, 320.0f);
        font_printf("%2d'%02d\"%03d\n", rec->min, rec->sec, rec->ms);
    }
#endif

    if ((hud_flags[camera_get_current_view()] >> 4) & 1) {
        packet = sprite_default_packet;
        packet.image = 0xBA01;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.flags = 10;
        SprToBuf(&packet);
    }
}
/* fzgx:end hud_draw_story_messages */

/* fzgx:begin hud_draw_time_left */
static const GXColor hud_time_left_low_color = {0xFF, 0, 0, 0xFF};
static const GXColor hud_time_left_overlay_color = {0, 0, 0, 0};

void hud_draw_time_left(s32 unused_seconds) {
    FontDrawPacket packet;
    s32 is_low;
    s32 seconds;

    if (((hud_flags[camera_get_current_view()]) >> 17) & 1) {
        game_get_race_state(&game_race_state);
        if (game_race_state.flags & 0x40000) {
            is_low = 0;
            seconds = CLAMP_LOW_FIRST((game_race_state.time_limit_frames + 0x3B) / 60, 0, 0x3E7);
            if (seconds < 0xA) {
                is_low = 1;
            }
            font_reset();
            if (is_low != 0) {
                font_set_color(hud_time_left_low_color);
            }
            font_set_type(0x10);
            font_set_align(9);
            if (seconds > 0x63) {
                font_set_scale(0.67f, 1.0f);
                font_set_pos(280.0f, 49.0f);
                font_printf("%1d", seconds / 100);
                font_set_pos(320.0f, 49.0f);
                font_printf("%1d", (seconds / 10) % 10);
                font_set_pos(360.0f, 49.0f);
                font_printf("%1d", seconds % 10);
            } else {
                font_set_pos(290.0f, 49.0f);
                font_printf("%1d", seconds / 10);
                font_set_pos(350.0f, 49.0f);
                font_printf("%1d", seconds % 10);
            }
            font_reset();
            font_set_type(0x11);
            font_set_align(9);
            font_set_color(hud_time_left_overlay_color);
            font_set_alpha(0.5f);
            if (seconds > 0x63) {
                font_set_scale(0.67f, 1.0f);
                font_set_pos(280.0f, 49.0f);
                font_printf("%1d", seconds / 100);
                font_set_pos(320.0f, 49.0f);
                font_printf("%1d", (seconds / 10) % 10);
                font_set_pos(360.0f, 49.0f);
                font_printf("%1d", seconds % 10);
            } else {
                font_set_pos(290.0f, 49.0f);
                font_printf("%1d", seconds / 10);
                font_set_pos(350.0f, 49.0f);
                font_printf("%1d", seconds % 10);
            }
            packet = sprite_default_packet;
            packet.image = 0x940A;
            packet.x = 262.0f;
            packet.y = 80.0f;
            SprToBuf(&packet);
        }
    }
}
/* fzgx:end hud_draw_time_left */

/* fzgx:begin hud_draw_above_race_time_dummy */
u32 hud_draw_above_race_time_dummy(void) {
    u32 bit = (hud_flags[camera_get_current_view()] >> 16) & 1;
    return bit ? 0 : 0;
}
/* fzgx:end hud_draw_above_race_time_dummy */

/* fzgx:begin hud_draw_live_icon */
void hud_draw_live_icon(u32 x, u32 y) {
    f32 icon_x;
    u32 image;
    f32 icon_y;
    FontDrawPacket packet;
    /* frame */
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(640);
    packet = sprite_default_packet;
    icon_x = (s32)(x + 304);
    image = 0x941C;
    packet.image = image;
    icon_y = (s32)(y - 11);
    packet.x = icon_x;
    packet.y = icon_y;
    packet.z = 7.0f;
    packet.flags = 7;
    SprToBuf((FontDrawPacket *)&packet);
    sprite_restore_wide_anchor();
}
/* fzgx:end hud_draw_live_icon */

/* fzgx:begin hud_draw_course_view_venue */
/* The first parameter is not used here. hud_draw_course_view passes the frame count in r3 (extsh), so it is a parameter. */
void hud_draw_course_view_venue(s16 unused, f32 value) {
    s32 index;
    f64 cur;
    f64 d;
    FontDrawPacket packet;

    switch (current_background.index) {
    case 0:
        break;
    case 1:
    case 17:
    case 18:
        index = 0;
        break;
    case 2:
    case 3:
        index = 1;
        break;
    case 4:
    case 5:
        index = 2;
        break;
    case 6:
    case 7:
        index = 3;
        break;
    case 8:
    case 9:
        index = 4;
        break;
    case 10:
        index = 5;
        break;
    case 11:
    case 12:
        index = 6;
        break;
    case 13:
        index = 7;
        break;
    case 14:
        index = 8;
        break;
    case 15:
        index = 9;
        break;
    case 16:
        index = 10;
        break;
    case 19:
        index = 11;
        break;
    }

    packet = sprite_default_packet;
    packet.image = (0x10000 - 0x4500);
    sprite_set_image_rect(&packet, packet.image, 0, (36 * index), bitmap_get_image_width(packet.image), 36);

    d = (232.0f - hud_course_view_venue_x) * 0.04;
    hud_course_view_venue_x += d;
    packet.x = hud_course_view_venue_x;
    packet.y = 188.0f;
    packet.alpha = value;
    packet.z = 1.0f;
    packet.flags = 10;
    SprToBuf(&packet);
}

/* the course name eases toward its place. MWCC inlines it in hud_draw_course_view and the link strips this copy (its 210.0f
 * stays here, after hud_draw_course_view_venue's literals) */
static void hud_draw_course_view_course_name(f32 alpha) {
    f64 d;
    s32 course;

    d = (232.0f - hud_course_view_course_name_x) * 0.04;
    hud_course_view_course_name_x = hud_course_view_course_name_x + d;
    course = CLAMP_LOW_FIRST(stage_get_course_id(), 0, 110); /* 111 courses x 6 languages of name pointers */
    hud_draw_outlined_text(hud_course_view_course_name_x, 210.0f, background_course_names_by_language[course][main_language], alpha);
}
/* fzgx:end hud_draw_course_view_venue */

/* fzgx:begin hud_draw_outlined_text */
static const GXColor hud_outlined_text_outer_color = {0x32, 0x49, 0x64, 0x00};
static const GXColor hud_outlined_text_middle_color = {0xA3, 0xAD, 0xB9, 0x00};
static const GXColor hud_outlined_text_inner_color = {0x44, 0x49, 0x4E, 0};
static const GXColor hud_outlined_text_fill_color = {0xA0, 0xFF, 0xFF, 0x00};

void hud_draw_outlined_text(f32 x, f32 y, const char *text, f32 alpha) {
#if VERSION != VERSION_JPN
    f32 outer_alpha;
    f32 middle_alpha;
    f32 inner_alpha;
#endif
    s32 outline_x;
    s32 outline_y;
    FontDrawPacket packet;
    GXColor color0;
    GXColor color1;
    GXColor color2;
    GXColor color3;
#if VERSION == VERSION_JPN
    color0 = hud_outlined_text_outer_color;
    color1 = hud_outlined_text_middle_color;
#else
    outer_alpha = 0.2f * alpha;
    color0 = hud_outlined_text_outer_color;
    middle_alpha = 0.25f * alpha;
    color1 = hud_outlined_text_middle_color;
    inner_alpha = 0.3f * alpha;
#endif
    color2 = hud_outlined_text_inner_color;
    font_reset();
    font_set_align(1);
    font_enable_flags(0x10000);
    font_set_scale(0.8333333f, 0.8333333f);
#if VERSION == VERSION_JPN
    font_set_spacing(-2.0f, 0.0f);
#else
    if ((s32)main_language == LANGUAGE_JAPANESE) {
        font_set_spacing(-2.0f, 0.0f);
    } else {
        font_enable_flags(0x80000000);
    }
#endif
    font_set_color(color0);
    font_set_vertex_callback_param(0.21f);
    font_set_alpha(VERSION_SELECT(outer_alpha, outer_alpha, 0.3f * alpha));
    outline_x = x;
    outline_y = y;
    sprite_printf_outline(outline_x, outline_y, text, 4.0f);
    font_set_color(color1);
    font_set_vertex_callback_param(0.17f);
    font_set_alpha(VERSION_SELECT(middle_alpha, middle_alpha, 0.4f * alpha));
    sprite_printf_outline(outline_x, outline_y, text, 3.0f);
    font_set_color(color2);
    font_set_vertex_callback_param(0.12f);
    font_set_alpha(VERSION_SELECT(inner_alpha, inner_alpha, 0.7f * alpha));
    sprite_printf_outline(outline_x, outline_y, text, 2.0f);
    color3 = hud_outlined_text_fill_color;
    packet = sprite_default_packet;
    packet.image = 5;
    packet.rotation_z = -0x4000;
    packet.y = 1.0f;
    sprite_add_mask(&packet);
    font_set_color(color3);
    font_set_vertex_callback_param(0.0f);
    font_set_alpha(alpha);
#if VERSION != VERSION_JPN
    font_enable_flags(0x80000000);
#endif
    font_set_pos(x, y);
    font_set_vertex_callback((FontVertexCallback)sprite_gradient_callback);
    font_set_z(1.0f);
    font_printf(text);
}
/* fzgx:end hud_draw_outlined_text */

/* fzgx:begin hud_draw_course_view_lap_count */
/* The Japanese build has no language test here, and its only caller hud_draw_course_view inlines the function. */
#if VERSION == VERSION_JPN
static
#endif
void hud_draw_course_view_lap_count(u32 unused, s16 lap_count, f32 alpha) {
    s16 offset_y;
    s32 image_offset_x;
    s32 text_offset_x;
    FontDrawPacket packet;

    if (lap_count == 0) {
        return;
    }
    offset_y = 28;
    if (game_race_state.mode != 2) {
        offset_y = 60;
    }
#if VERSION == VERSION_JPN
    image_offset_x = lap_count >= 10 ? 50 : 0;
#else
    if ((s32)main_language == LANGUAGE_JAPANESE) {
        if (lap_count >= 10) {
            image_offset_x = 50;
        } else {
            image_offset_x = 0;
        }
    } else {
        if (lap_count >= 10) {
            image_offset_x = -25;
        } else {
            image_offset_x = -29;
        }
    }
#endif
    packet = sprite_default_packet;
    packet.image = 0xBB01;
    ((f32 *)&packet)[0xB] = alpha;
    ((u32 *)&packet)[0xC] = 10;
    packet.x = (529 - (s16)image_offset_x);
    packet.y = (((360) + offset_y));
    packet.z = (3.0f);
    SprToBuf((FontDrawPacket *)&packet);
#if VERSION == VERSION_JPN
    text_offset_x = lap_count >= 10 ? 27 : 0;
#else
    if ((s32)main_language == LANGUAGE_JAPANESE) {
        if (lap_count >= 10) {
            text_offset_x = 27;
        } else {
            text_offset_x = 0;
        }
    } else {
        if (lap_count >= 10) {
            text_offset_x = 133;
        } else {
            text_offset_x = 106;
        }
    }
#endif
    font_reset();
    font_set_type(0x28);
    font_set_pos((590 - (s16)text_offset_x), (((355) + offset_y)));
    font_set_align(9);
    font_set_z((4.0f));
    font_set_alpha(alpha);
    font_printf("%d", lap_count);
}
/* fzgx:end hud_draw_course_view_lap_count */

/* fzgx:begin hud_draw_course_view_record */
static const GXColor hud_course_view_record_color = {0, 0xFF, 0, 0};

/* The first two parameters are not used here. hud_draw_course_view passes them in r3 and r4 (lha), so they are parameters. */
void hud_draw_course_view_record(u32 unused1, s16 unused2, f32 farg0) {
    FontDrawPacket packet;
    RankedTime best;
    RankedTime max_speed;
    RankedTime best_lap;
    u32 time;
    s16 cell_height;
    s16 row2_cell_height;

    ranking_get_course_records(game_race_state.course_id, &best.record, &max_speed.record, &best_lap.record);
    time = best.record.time;
    packet = sprite_default_packet;
    packet.image = 0xBB03;
    cell_height = (bitmap_get_image_height(0xBB03U) / 3);
    sprite_set_cell_grid(0, 0, bitmap_get_image_width(packet.image), cell_height, 1, 3);
    sprite_set_cell(&packet, packet.image, 0U, 0U);
    packet.alpha = farg0;
    packet.x = 290.0f;
    packet.y = 412.0f;
    packet.z = 2.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0xBB03;
    row2_cell_height = (bitmap_get_image_height(0xBB03U) / 3);
    sprite_set_cell_grid(0, 0, bitmap_get_image_width(packet.image), row2_cell_height, 1, 3);
    sprite_set_cell(&packet, packet.image, 0U, 2U);
    packet.alpha = farg0;
    packet.x = 372.0f;
    packet.y = 412.0f;
    packet.z = 3.0f;
    SprToBuf(&packet);
    font_reset();
    font_set_type(0x29);
    font_enable_flags(0x80000000U);
    font_set_scale(0.75f, 0.75f);
    font_set_pos(452.0f, 409.0f);
    font_set_z(4.0f);
    font_set_alpha(farg0);
    font_set_color(hud_course_view_record_color);
    font_enable_shadow();
    font_printf("%02d;%02d<%03d", (u8) (time >> 0x14U), (u8) (time >> 0xCU), time & 0xFFF);
}
/* fzgx:end hud_draw_course_view_record */

/* fzgx:begin hud_draw_course_view */

/* ax_get_dummy_course_record's output: a time as minutes, seconds, milliseconds */

/* retail passes these extra arguments; the callees' own units declare fewer */

/* same registers as hud_draw_outlined_text(const char *, f32, f32, f32); this order evaluates the floats first, as retail */

static inline s32 in_range(s32 x, s32 lo, s32 hi) {
    if (x > hi) {
        return 0;
    }
    return x >= lo;
}

void hud_draw_course_view(void) {
    s32 now;
    s32 duration;
    u8 value;
    u32 flag;
    s32 best;
    s32 target;
    u32 time;
    f32 alpha;
    s16 a;
    s16 b;
    HudCourseRecord rec;
    RaceState setup;

    now = game_get_submode_timer();
    duration = live_camera_get_table_duration();
    if (!in_range(now, 20, duration)) {
        return;
    }
    game_get_race_state(&setup);
    value = game_get_lap_count();
    sels_find_cup_course(setup.course_id, &a, &b);
    flag = 0;
    ax_get_dummy_course_record(b, &rec);
    time = setup.target_time;
    best = rec.seconds * 1000 + rec.minutes * 60000 + rec.ms;
    target = ((time >> 12) & 0xFF) * 1000 + ((time >> 20) & 0xFF) * 60000 + (time & 0xFFF);
    if (rec.valid == 0 || best == 0x7FFFF) {
        flag = 1;
    }
    if (best > target) {
        flag = 1;
    }
    if (in_range(now, duration - 120, duration)) {
        alpha = (duration - now) / 120.0f;
    } else if (in_range(now, 10, 40)) {
        alpha = 1.0f - (40 - now) / 30.0f;
    } else if (now < 10) {
        alpha = 0.0f;
    } else {
        alpha = 1.0f;
    }
    sprite_set_wide_anchor(0x60);
    hud_draw_course_view_venue(now, alpha);
    /* the f64 step keeps retail's separate fmul and fadd */
    hud_draw_course_view_course_name(alpha);
    sprite_set_wide_anchor(0x220);
    hud_draw_course_view_lap_count(flag, value, alpha);
    if (setup.mode == 2) {
        hud_draw_course_view_record(flag, b, alpha);
    }
    sprite_clear_wide_anchor();
}
/* fzgx:end hud_draw_course_view */

/* fzgx:begin hud_init */
void hud_init(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        hud_flags[i] = 0xFFFB8004;
        hud_lap_times[i].lap_time = 0;
        hud_lap_times[i].best_lap_time = 0;
        hud_lap_times[i].list_scroll_timer = 0;
        hud_lap_times[i].best_lap = 0;
    }
}
/* fzgx:end hud_init */

/* fzgx:begin hud_hide_all */
void hud_hide_all(void) {
    u32 *p = hud_flags;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
}
/* fzgx:end hud_hide_all */

/* fzgx:begin hud_set_lap_time */
// Sets the lap time of a view.

void hud_set_lap_time(u32 index, u32 value) {
    u32* slots = &hud_lap_times[0].lap_time;
    slots[(index & 0xff) * 3] = value;
}
/* fzgx:end hud_set_lap_time */

/* fzgx:begin hud_set_best_lap_time */
void hud_set_best_lap_time(u32 view, u32 time) {
    hud_lap_times[view & 0xFF].best_lap_time = time;
}
/* fzgx:end hud_set_best_lap_time */

/* fzgx:begin hud_draw_course_map_marks */
void hud_draw_course_map_marks(f32 fov, f32 x, f32 y) {

RaceState *race;
u8 mark_mask;
s32 bit;
s32 i;
u32 mark_count;
u32 cycle;
u32 cell_index;
u32 order;
s32 cell_x;
s32 cell_y;
f32 scratch_value;
u32 ghost_index;
FontDrawPacket packet;
HudScreenPos mark_screen_pos;
HudScreenPos ghost_screen_pos;
HudWorldPos *point;
f32 phase;
f32 tan_half_fov;
tan_half_fov = mathutil_tan((s32)(182.04445f * (0.5f * fov)));
packet = sprite_default_packet;
packet.image = HUD_IMAGE(0x9425);
sprite_set_cell_grid(0, 0, 16, 14, 2, 5);
race = &game_race_state;
mark_mask = race->course_map_mark_mask;
mark_count = 0;
for (bit = 0; bit < 5; bit++) {
if (mark_mask & (1 << bit)) mark_count++;
}
if ((s32)mark_count == 0) {
hud_course_map_mark_fade.frames = 0;
} else {
if (hud_course_map_mark_fade.frames < 60) {
hud_course_map_mark_fade.frames++;
}
}
i = 0;
do {
if ((race->course_map_mark_mask & (1 << i)) != 0) {
packet = sprite_default_packet;
cycle = game_frame_count >> 5;
order = i + (mark_count - cycle % mark_count);
packet.image = HUD_IMAGE(0x9425);
scratch_value = 1.0f - hud_course_map_mark_fade.frames / 60.0f;
packet.color_add.r = 255.0f * scratch_value;
packet.color_add.g = 255.0f * scratch_value;
packet.color_add.b = 255.0f * scratch_value;
packet.color_add.a = 0;
packet.z = (sprite_default_packet.z - 0.05f) + (0.01f * (s32)(order % mark_count));
mathutil_mtxA_project_to_screen(&game_race_state.course_map_marks[i], &mark_screen_pos, tan_half_fov);
scratch_value = (x + mark_screen_pos.x);
packet.flags = 10;
packet.x = scratch_value;
packet.y = (y + mark_screen_pos.y);
if (i == 4) {
sprite_set_cell( (FontDrawPacket *)(FontDrawPacket *)(&packet), packet.image, 1, 4);
} else {
sprite_set_cell( (FontDrawPacket *)(FontDrawPacket *)(&packet), packet.image, (i % 2), (i / 2));
}
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
}
i++;
} while (i < 5);
ghost_index = 0;
while (ghost_index < ghost_get_count()) {
point = ((HudWorldPos *)ghost_get_pos(ghost_index));
if (point) {
phase = ((game_frame_count - ((ghost_index * 60U) >> 1)) % ((((u32)ghost_get_count()) * 60U) >> 1));
phase /= ((((u32)ghost_get_count()) * 60U) >> 1);
phase *= 0.01;
sprite_set_cell_grid(0, 0, 8, 14, 4, 5);
packet = sprite_default_packet;
packet.image = HUD_IMAGE(0x9425);
sprite_set_cell( (FontDrawPacket *)(FontDrawPacket *)(&packet), packet.image, 2, 2);
packet.z = sprite_default_packet.z - phase;
mathutil_mtxA_project_to_screen(point, &ghost_screen_pos, tan_half_fov);
packet.x = (x + ghost_screen_pos.x) - 4.0f;
packet.y = y + ghost_screen_pos.y;
packet.flags = 10;
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
packet = sprite_default_packet;
cell_index = ghost_index + 3;
packet.image = HUD_IMAGE(0x9425);
cell_x = cell_index & 3;
cell_y = (cell_index >> 2) + 2;
sprite_set_cell( (FontDrawPacket *)(FontDrawPacket *)(&packet), packet.image, cell_x, cell_y);
packet.z = sprite_default_packet.z - phase;
mathutil_mtxA_project_to_screen(point, &ghost_screen_pos, tan_half_fov);
packet.x = 4.0f + (x + ghost_screen_pos.x);
packet.y = y + ghost_screen_pos.y;
packet.flags = 10;
SprToBuf( (FontDrawPacket*)(FontDrawPacket *)(&packet));
}
ghost_index++;
}
}
/* fzgx:end hud_draw_course_map_marks */

/* fzgx:begin hud_draw_energy_meter_for_operation */
void hud_draw_energy_meter_for_operation(s32 car_index) {
    hud_draw_energy_meter(car_index);
}
/* fzgx:end hud_draw_energy_meter_for_operation */
