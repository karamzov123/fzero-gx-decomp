#include "game/car_id.h"
#include "game/result_mode.h"
#include "game/cup.h"
#include "rel/main_rel/sel_static_disp_b_api.h"
#include "game/sound_id.h"
#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/race_state.h"
#include "game/image_id.h"
#include "game/race_mode.h"
#include "rel/main_rel/enemy_ctrl_b_api.h"
#include "rel/main_rel/ranking_api.h"
#include "rel/main_rel/face_api.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/mtx.h"
#include "rel/main_rel/sel_static_disp_d_api.h"
#include "rel/main_rel/bg_aur_b_api.h"
#include "rel/main_rel/font_api.h"
#include "rel/main_rel/spline_c_api.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/main_rel/sel_static_disp_c_api.h"
#include "rel/main_rel/car_name.h"
#include "minmax.h"
#include "game/main_rel/car_types.h"
#include "game/mode.h"
#include "game/game_progress.h"
#include "rel/main_rel/course_background.h"
#include "game/light.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "types.h"
#include "version.h"
#include "dolphin/types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static_disp.h"
#include "game/vec3.h"
#include "font.h"
/* TU2b (sel_static_disp mode state) globals read here */
#if VERSION == VERSION_JPN
#endif
extern u8 game_goal_view_mask;
#include "psvec.h"
#include "fpscr_trunc.h"
#include "dol/gx_state_cache.h"
#include "font_color.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/sprite_api.h"
#include "game/language.h"

/* the rows of BMP_RESGC_ASC_CUP */
enum {
    RACE_LABEL_RUBY_CUP = 0,
    RACE_LABEL_SAPPHIRE_CUP = 1,
    RACE_LABEL_EMERALD_CUP = 2,
    RACE_LABEL_DIAMOND_CUP = 3,
    RACE_LABEL_AX_CUP = 4,
    RACE_LABEL_VS_BATTLE = 5,
    RACE_LABEL_TIME_ATTACK = 6,
    RACE_LABEL_PRACTICE = 7,
};


typedef struct ResultCarWindowArgs {
    s32 x;
    s32 y;
    s32 frame_width;
    s32 frame_height;
    s32 fill_width;
    s32 fill_height;
    u32 *x_spans; /* the edges of the pieces of the window's image */
    s32 x_span_count;
    u32 *y_spans;
    s32 y_span_count;
} ResultCarWindowArgs;


typedef struct ResultWindowArgs {
    s32 x;
    s32 y;
    s32 frame_width;
    s32 frame_height;
    s32 fill_width;
    s32 fill_height;
} ResultWindowArgs;

/* One row of a results or records table; result_draw_list fills one and passes it to the functions that draw its cells. */
typedef struct ResultRow {
    s32 top;
    s32 row_height;
    s32 rows_above;
    s32 rows_below;
    s32 up_arrow_offset;
    s32 down_arrow_offset;
    f32 scroll;
    f32 scroll_target;
    s32 index;
    s32 stock_car;
    const char *record_name;
    const char *racer_name;
    u32 time;
    u8 course;
    u8 car;
    u8 balance;
    u8 body;
    u8 cockpit;
    u8 booster;
    u8 pad_3A[2];
    u32 best_lap_time;
    u16 max_speed;
    u16 race_scores[5];
    s32 racer;
    u8 pad_50[4];
    u16 total_points;
    u8 race_points[5];
    u8 pad_5B;
    s32 place;
    u8 rank;
    u8 prev_rank;
    u16 win_count;
    s32 draw_y;
    s32 x_offset;
    s32 monitor_slide_x;
    s32 rank_slide_x;
    s32 detail_slide_x;
    s32 anim_frame;
    FontDrawPacket packet[3];
} ResultRow;

extern void car_draw(Car *car, s8 lod, Car *joint_source, s16 is_animated, u8 color, f32 alpha);
#ifdef __MWERKS__
extern u32 screen_get_fb_width(void);
extern u32 screen_get_xfb_height(void);
#else
extern u16 screen_get_fb_width(void);
extern u16 screen_get_xfb_height(void);
#endif
extern void gxutil_set_projectionv(GxutilProjection *proj);
extern u32 bitmap_chara_by_chara_id[44];

#include "game/game_main.h"

void result_draw_time(void);
void result_draw_course_header(u32 pos_x, u32 pos_y, u32 view);
void result_draw_race_mode_label(u32 unused, s32 pos_y, u32 view);
void result_draw_car_window(u32 pos_x, u32 pos_y, u32 view);
void result_draw_rank(u32 pos_x, u32 pos_y, u32 view);
void result_draw_destroy_count(u32 pos_x, u32 pos_y, u32 view);
void result_draw_lap_times(u32 pos_x, u32 pos_y, u32 view);
void result_draw_time_text(u32 pos_x, u32 pos_y, u32 view, u32 min, u32 sec, u32 msec, GXColor color_ptr);
void result_draw_max_speed(s32 x, s32 y, s32 idx);
void result_draw_faces(s32 pos_x, s32 pos_y, u32 view);
void result_draw_window(const ResultWindowArgs *args);
void result_draw_gp_rank(void);
void result_draw_gp_total(void);
void result_draw_list(s32 list_kind, u8 *course);
BOOL result_is_row_highlighted(s32 list_kind, s32 *row);
void result_draw_list_header(s32 list_kind, const ResultRow *row);
void result_draw_title(s32 list_kind, u32 index);
void result_draw_row_background(s32 list_kind, const ResultRow *row);
void result_draw_row_rank(s32 unused, const ResultRow *row);
void result_draw_row_monitor(s32 list_kind, const ResultRow *obj);
void result_draw_row_player_icon(s32 list_kind, const ResultRow *row);
void result_draw_row_car_name(s32 list_kind, ResultRow *entry);
void result_draw_row_name(s32 list_kind, const ResultRow *row);
void result_draw_row_race_points(s32 list_kind, ResultRow *obj);
void result_draw_row_balance(s32 list_kind, const ResultRow *row);
void result_draw_row_value(s32 list_kind, const ResultRow *row);
void result_draw_row_win_count(s32 list_kind, const ResultRow *row);
void result_draw_course_records(s32 list_kind, const ResultRow *row);
void result_draw_scroll_arrows(s32 list_kind, f32 scroll_target, s32 page_rows, s32 row_height, s32 top, s32 up_offset, s32 down_offset);
void result_set_right_scissor_skew(const FontDrawPacket *packet, FontVertex *vertices);
void result_set_right_scissor_outline(const FontDrawPacket *packet, FontVertex *vertices);
void result_set_left_scissor(const FontDrawPacket *packet, FontVertex *vertices);
void result_set_right_scissor(const FontDrawPacket *packet, FontVertex *vertices);
void result_set_full_width_scissor(const FontDrawPacket *packet, FontVertex *vertices);
void result_set_scissor(u32 x, u32 y, u32 width, u32 height);
void result_draw_tm_rank(void);
void result_draw_tm_input(void);
void result_draw_vs_rank(void);
void result_draw_vs_total(void);
void result_draw_practice(void);
u32 result_get_rank(s32 index);
void result_draw_to_menu(void);
void result_draw_mission(void);
void result_draw_none(void);

/* The result-row packet templates (retail .rodata 92C0, 9318, 9370): one per display callback. */
static const FontDrawPacket result_rank_font_packet = {
    0, 0.0f, 0.0f, 0.1f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0, 1.0f, 0x04000000, 0.0f,
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL, result_set_left_scissor, 0
};
static const FontDrawPacket result_points_font_packet = {
    0, 0.0f, 0.0f, 0.1f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0, 1.0f, 0x04000000, 0.0f,
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL, result_set_right_scissor, 0
};
static const FontDrawPacket result_icon_font_packet = {
    0, 0.0f, 0.0f, 0.1f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0, 0, 1.0f, 0x04000000, 0.0f,
    { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, 0, 0, 0, NULL, NULL, result_set_full_width_scissor, 0
};
/* link state names: a static table of a header that the sel_static_disp translation units include (unread here) */
static char *sel_static_b_link_state_names[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND", "SETUP",
    "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT", "CHALLENGER",
    "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK", "COURSE", "COURSE_OK", "COURSE_DATA",
    "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST", "LINKWAIT", "LINKWAITOK",
    "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK", "COURSEVIEW", "COURSEVIEW_OK",
    "LINKREQ", "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR"
};
/* Display handlers of the result screens, indexed by result_mode. */
void (*result_draw_funcs[11])(void) = {
    result_draw_time, result_draw_gp_rank, result_draw_gp_total, result_draw_vs_rank, result_draw_vs_total, result_draw_tm_rank,
    result_draw_tm_input, result_draw_practice, result_draw_to_menu, result_draw_mission, result_draw_none,
};

u8 *result_list_order = NULL;
u32 result_left_scissor_x = 0;
u32 result_left_scissor_width = 0;
u32 result_right_scissor_x = 0;
u32 result_right_scissor_width = 0;
u32 result_scissor_y = 0;
u32 result_scissor_height = 0;
/* Unknown retail object: .bss 8E444..8E517, no retail function reads it (end of the TU's .bss) */
static u8 result_unused_212_bytes[0xD4];

/* fzgx:begin result_draw_time */
void result_draw_time(void) {
    u32 v;
    u8 player_count;
    u8 mask;

    v = camera_get_current_view();
    player_count = game_race_state.player_count;
    mask = 1 << v;
    if (player_count < 1 || !(game_goal_view_mask & mask)) {
        return;
    }
    sprite_set_wide_anchor(0x140);
    if (camera_get_view_count() == 1) {
        result_draw_course_header(0x25, 0x31, v);
        result_draw_car_window(0x2c, 0x40, v);
        result_draw_destroy_count(0xdb, 0x14a, v);
        result_draw_rank(0x39, 0x128, v);
        result_draw_race_mode_label(0x25, 0x31, v);
        result_draw_lap_times(0xf2, 0x40, v);
        result_draw_max_speed(0xf2, 0x122, v);
        result_draw_faces(0x2c, 0x15a, v);
    }
    sprite_clear_wide_anchor();
}
/* fzgx:end result_draw_time */

/* fzgx:begin result_draw_course_header */
void result_draw_course_header(u32 pos_x, u32 pos_y, u32 view) {
    char *course_name;
    RaceState *race;
    f32 bracket_scale;
    s32 cursor_x;
    char *venue_name;
    f32 venue_scale;
    f32 spacing;
    f32 course_scale;
    f32 close_scale;
    f32 venue_width;
    f32 course_width;
    font_reset();
    font_set_type(FONT_ASC_SEL_24x24);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(0.0f);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    bracket_scale = 0.9583333f;
    font_set_scale(bracket_scale, bracket_scale);
    font_set_pos((s32)pos_x, (s32)pos_y);
    font_printf("[");
    race = &game_race_state;
    venue_name = background_venue_names[background_index_by_course[race->course_id]];
    cursor_x = pos_x;
    cursor_x += 23.0f;
    font_set_spacing(2.0f, 0.0f);
    venue_scale = 0.6666667f;
    font_set_scale(venue_scale, venue_scale);
    font_set_pos(cursor_x, (s32)pos_y);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_space_scale(0.5f);
    font_print(venue_name);
    venue_width = font_get_max_width(venue_name);
    cursor_x += venue_width;
    cursor_x += 14;
    course_name = background_course_names_by_language[race->course_id][main_language];
    font_set_type(FONT_ASC_24x24);
    spacing = 0.0f;
    font_set_spacing(spacing, spacing);
    course_scale = 0.5833333f;
    font_set_scale(course_scale, course_scale);
    font_set_pos(cursor_x, (s32)pos_y);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_space_scale(0.5f);
    font_print(course_name);
    course_width = font_get_max_width(course_name);
    cursor_x += course_width;
    font_set_type(FONT_ASC_SEL_24x24);
    close_scale = 0.9583333f;
    font_set_scale(close_scale, close_scale);
    font_set_pos(cursor_x, (s32)pos_y);
    font_printf("]");
    cursor_x += 23.0f;
    sels_disp_separator_bar(cursor_x, pos_y + 8, 596 - cursor_x, 0);
}
/* fzgx:end result_draw_course_header */

/* fzgx:begin result_draw_race_mode_label */
void result_draw_race_mode_label(u32 unused, s32 pos_y, u32 view) {
    FontDrawPacket packet;
    s32 label;

    if (game_race_state.flags & RACE_FLAG_PRACTICE) {
        label = RACE_LABEL_PRACTICE;
    } else {
        switch (game_race_state.mode) {
        case RACE_MODE_GRAND_PRIX:
            switch (game_race_state.cup) {
            case CUP_RUBY: label = RACE_LABEL_RUBY_CUP; break;
            case CUP_SAPPHIRE: label = RACE_LABEL_SAPPHIRE_CUP; break;
            case CUP_EMERALD: label = RACE_LABEL_EMERALD_CUP; break;
            case CUP_DIAMOND: label = RACE_LABEL_DIAMOND_CUP; break;
            case CUP_AX: label = RACE_LABEL_AX_CUP; break;
            default: label = RACE_LABEL_RUBY_CUP; break;
            }
            break;
        case RACE_MODE_VS_BATTLE:
        case RACE_MODE_NO_RECORD:
            label = RACE_LABEL_VS_BATTLE;
            break;
        case RACE_MODE_TIME_ATTACK:
            label = RACE_LABEL_TIME_ATTACK;
            break;
        default:
            label = RACE_LABEL_PRACTICE;
            break;
        }
    }

    packet = sprite_default_packet;
    packet.image = BMP_RESGC_ASC_CUP;
    sprite_set_cell_grid(0, 0, 0xA0, 0x10, 1, 8);
    sprite_set_cell(&packet, packet.image, 0, label);
    packet.x = 596.0f;
    packet.y = pos_y - 8;
    packet.flags = SPRITE_TOP_RIGHT;
    SprToBuf(&packet);
}

/* Unknown retail object: unread literal, likely from stripped code (.rodata 93F4) */
static const f32 result_unused_f32_528[1] = { 528.0f };
/* fzgx:end result_draw_race_mode_label */

/* fzgx:begin result_draw_car_window */

void result_draw_car_window(u32 pos_x, u32 pos_y, u32 view) {
    Car *car_view;
    s32 x = pos_x;
    s32 y = pos_y;
    s32 port;
    s32 car_id;
    s16 chara_id;
    s8 lod;
    u8 *garage_record;
    LightDef *q;
    FontDrawPacket packet;
    ResultCarWindowArgs window_args;
    Mtx44 ortho_mtx;
    LightDef light;
    u32 x_spans[4] = {26, 35, 156, 165};
    u32 y_spans[6] = {24, 33, 133, 142, 242, 251};
    char car_name_buf[32], parts_name_buf[32];
    GxutilProjection saved_projection;
    u32 scissor_x, scissor_y, scissor_width, scissor_height;
    s32 color;
    window_args.x = x;
    window_args.y = y;
    window_args.frame_width = 192;
    window_args.frame_height = 278;
    window_args.fill_width = 180;
    window_args.fill_height = 270;
    window_args.x_spans = x_spans;
    window_args.x_span_count = 4;
    window_args.y_spans = y_spans;
    window_args.y_span_count = 6;
    result_draw_window((void *)&window_args);
    car_view = car_get_port_data((s8)view);
    if (!car_view) {
        for (port = 0; port < 4; port++) {
            car_view = car_get_port_data((s8)port);
            if (car_view)
                break;
        }
        if (!car_view)
            return;
    }
    car_id = car_view->kind;
    chara_id = sels_get_car_chara_id(car_id);
    font_reset();
    font_set_type(FONT_ASC_14x16);
    font_enable_uppercase();
    font_set_spacing(-4.0f, 0.0f);
    {
        font_set_color((GXColor){0xC0, 0xC0, 0xC0, 0x00});
    }
    font_set_pos(x + 15, y + 16);
    font_set_z(40.0f);
    font_printf("NAME:");
    font_set_pos(x + 15, y + 32);
    font_print(rob_chara_names[chara_id]);
    font_set_pos(x + 15, y + 54);
    font_printf("MACHINE");
    font_set_pos(x + 15, y + 70);
    font_enable_uppercase();
    if (car_id > CAR_RAINP) {
        car_get_garage_record(car_view->body);
        if (car_view) {
            garage_record = car_get_garage_record(car_view->body);
            if (garage_record)
                font_print(parts_get_car_name(garage_record[0x81A4], garage_record[0x81AC], garage_record[0x81B4],
                                              parts_name_buf, 0));
        }
    } else
        font_print(car_get_name(car_id, LANGUAGE_ENGLISH, car_name_buf));
    if (car_view) {
        lod = car_get_loaded_lod(car_view, 0);
        GXGetProjectionv((f32 *)&saved_projection);
        GXGetScissor(&scissor_x, &scissor_y, &scissor_width, &scissor_height);
        C_MTXOrtho(ortho_mtx, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 90000.0f);
        gx_cache_set_projection(ortho_mtx, GX_ORTHOGRAPHIC);
        q = &light_menu_def;
        light = *q;
        light.dir[0] = 0.3f;
        light.dir[1] = 0.7f;
        light.dir[2] = -1.0f;
        CalcSingleLight(&light);
        result_set_scissor(48, 69, 180, 270);
        mathutil_mtxA_from_translate_xyz(sprite_get_wide_x(138), 208.0f, -1000.0f);
        mathutil_mtxA_scale_uniform(-50.0f);
        {
            f32 wide_width = sprite_get_wide_width(1);
            mathutil_mtxA_scale_xyz(wide_width, 1.0f, 1.0f);
        }
        mathutil_mtxA_rotate_z(32768);
        mathutil_mtxA_rotate_x(-16384);
        gxutil_load_pos_nrm_mtxA();
        gx_cache_set_z_mode(1, GX_LEQUAL, 0);
        parts_set_color_record(car_get_garage_record(car_view->body));
        car_draw(car_view, lod, car_view, 0, car_view->cv, 1.0f);
        gx_cache_set_scissor(scissor_x, scissor_y, scissor_width, scissor_height);
#if VERSION == VERSION_JPN
        GXSetProjectionv((f32 *)&saved_projection);
#else
        gxutil_set_projectionv(&saved_projection);
#endif
    }
    {
        s16 raw_color = car_view->cv;
        if (raw_color < 0)
            color = 0;
        else {
            color = 3;
            if (raw_color <= 3)
                color = raw_color;
        }
    }
    packet = sprite_default_packet;
    packet.image = (s16)color | (bitmap_chara_by_chara_id[chara_id] << 8);
    packet.x = x + 96;
    packet.y = y + 11;
    packet.z = 10.0f;
    packet.alpha = 1.0f;
    packet.flags = SPRITE_TOP;
    SprToBuf(&packet);
}

/* fzgx:end result_draw_car_window */

/* fzgx:begin result_draw_rank */
void result_draw_rank(u32 pos_x, u32 pos_y, u32 view) {
    u32 upper_image;
    f32 upper_x;
    u32 image;
    f32 lower_x;
    u32 single_image;
    f32 single_x;
    u32 rank_x = pos_x;
    u32 arg0_local = pos_x;
    s32 rank_y;
    s32 place;
    s32 use_th;
    s32 place_mod100;
    s32 suffix;
    u32 record_suffix_cell;
    u32 label_image;
    f32 label_x;
    u32 suffix_cell;
    f32 suffix_x;
    f32 suffix_y;
    FontDrawPacket packet;
    u32 rank_text[4];
    s32 rank;
    f32 rank_width;

    rank = result_get_rank(view);
    if (rank != -1) {
        if (game_race_state.mode == RACE_MODE_TIME_ATTACK) {
            if (rank == 0) {
                packet = sprite_default_packet;
                upper_image = BMP_RES_ASC_RANK;
                packet.flags = SPRITE_TOP;
                packet.image = upper_image;
                sprite_set_image_rect(&packet, upper_image, 0, 0, 116, 32);
                upper_x = 140.0f;
                packet.x = upper_x;
                packet.y = 224.0f;
                SprToBuf(&packet);
                packet = sprite_default_packet;
                image = BMP_RES_ASC_RANK;
                packet.flags = SPRITE_TOP;
                packet.image = image;
                sprite_set_image_rect(&packet, image, 0, 32, 160, 32);
                lower_x = 140.0f;
                packet.x = lower_x;
                packet.y = 254.0f;
                SprToBuf(&packet);
            } else {
                packet = sprite_default_packet;
                single_image = BMP_RES_ASC_RANK;
                packet.flags = SPRITE_TOP;
                packet.image = single_image;
                sprite_set_image_rect(&packet, single_image, 0, 64, 160, 32);
                single_x = 140.0f;
                packet.x = single_x;
                packet.y = 256.0f;
                SprToBuf(&packet);
            }
            rank_x = arg0_local + 70;
            rank_y = pos_y - 3;
            font_reset();
            font_set_type(FONT_RES_ASC_TIME_NUM);
            font_set_spacing(-6.0f, 0.0f);
            font_set_z(5.0f);
            font_set_align(TEXT_RIGHT);
            font_set_pos((s32)rank_x, rank_y);
            sprintf((char *)rank_text, "%d", (rank + 1));
            font_print((const char *)rank_text);
            place = rank + 1;
            use_th = 0;
            place_mod100 = place % 100;
            if (place_mod100 >= 10 && place % 100 <= 20) {
                use_th = 1;
            }
            if (use_th != 0) {
                suffix = 3;
            } else {
                use_th = 0;
                if ((place_mod100 % 10) >= 4 || (place_mod100 % 10) == 0) {
                    use_th = 1;
                }
                if (use_th != 0) {
                    suffix = 3;
                } else {
                    suffix = (place_mod100 % 10) - 1;
                }
            }
            record_suffix_cell = suffix & 0xFF;
            packet = sprite_default_packet;
            packet.image = BMP_RES_ASC_TH;
            sprite_set_cell_grid(0, 0, 24, 24, 2, 2);
            suffix_x = (s32)(rank_x - 4);
            suffix_y = rank_y + 8;
            packet.x = suffix_x;
            packet.y = suffix_y;
            packet.z = 5.0f;
            sprite_set_cell(&packet, packet.image,
                       ((s32)record_suffix_cell % 2),
                       ((record_suffix_cell >> 1) & 0x7F));
            SprToBuf((&packet));
            packet = sprite_default_packet;
            label_image = BMP_RES_ASC_RANK;
            packet.image = label_image;
            sprite_set_image_rect(&packet, label_image, 116, 0, 44, 32);
            label_x = (s32)(rank_x + 26);
            packet.x = label_x;
            packet.y = rank_y + 6;
            SprToBuf((&packet));
        } else {
            font_reset();
            font_set_type(FONT_RES_ASC_TIME_NUM);
            font_set_spacing(-6.0f, 0.0f);
            font_set_z(5.0f);
            font_set_pos((s32)arg0_local, (s32)pos_y);
            sprintf((char *)rank_text, "%d", (rank + 1));
            font_print((const char *)rank_text);
            rank_width = font_get_max_width((const char *)rank_text);
            place = rank + 1;
            place_mod100 = place % 100;
            use_th = 0;
            if (place_mod100 >= 10 && place % 100 <= 20) {
                use_th = 1;
            }
            if (use_th != 0) {
                suffix = 3;
            } else {
                use_th = 0;
                if ((place_mod100 % 10) >= 4 || (place_mod100 % 10) == 0) {
                    use_th = 1;
                }
                if (use_th != 0) {
                    suffix = 3;
                } else {
                    suffix = (place_mod100 % 10) - 1;
                }
            }
            suffix_cell = suffix & 0xFF;
            packet = sprite_default_packet;
            packet.image = BMP_RES_ASC_TH;
            sprite_set_cell_grid(0, 0, 24, 24, 2, 2);
            packet.x = (s32)rank_x + rank_width - 4.0f;
            packet.y = (s32)(pos_y + 7);
            packet.z = 5.0f;
            sprite_set_cell(&packet, packet.image,
                       ((s32)suffix_cell % 2),
                       ((suffix_cell >> 1) & 0x7F));
            SprToBuf((&packet));
        }
    }
}
/* fzgx:end result_draw_rank */

/* fzgx:begin result_draw_destroy_count */
void result_draw_destroy_count(u32 pos_x, u32 pos_y, u32 view) {
    s32 destroy_count;
    s32 tens;
    s32 j;
    s32 i;
    s32 ones;
    FontDrawPacket packet;
    f32 size;
    size = 12.0f;
    destroy_count = game_goal_record_destroy_counts[view];
    ones = destroy_count % 10;
    tens = destroy_count / 10;
    packet = sprite_default_packet;
    packet.y = (f32)(s32)pos_y;
    if (ones >= 6) {
        for (i = 6; i <= ones; i++) {
            packet = sprite_default_packet;
            packet.image = BMP_RES_ENEMY_ICON_S;
            packet.x = (f32)(s32)pos_x - (f32)((i - 1) % 5) * size;
            packet.y = (f32)(s32)pos_y;
            packet.flags = SPRITE_BOTTOM_RIGHT;
            packet.scale_x *= size / bitmap_get_image_width(packet.image);
            packet.scale_y *= size / bitmap_get_image_width(packet.image);
            SprToBuf(&packet);
        }
        pos_y = (s32)((s32)pos_y - 15.0f);
    }
    if (ones >= 1) {
        for (j = 1; j <= ones; j++) {
            packet = sprite_default_packet;
            packet.image = BMP_RES_ENEMY_ICON_S;
            packet.x = (f32)(s32)pos_x - (f32)((j - 1) % 5) * size;
            packet.y = (f32)(s32)pos_y;
            packet.flags = SPRITE_BOTTOM_RIGHT;
            packet.scale_x *= size / bitmap_get_image_width(packet.image);
            packet.scale_y *= size / bitmap_get_image_width(packet.image);
            SprToBuf(&packet);
        }
        pos_y = (s32)((s32)pos_y - 15.0f);
    }
    if (tens >= 1) {
        for (i = 0; i < tens; i++) {
            packet = sprite_default_packet;
            packet.image = BMP_RES_ENEMY_ICON;
            packet.x = (f32)((s32)pos_x - i * 12);
            packet.y = (f32)(s32)pos_y;
            packet.flags = SPRITE_BOTTOM_RIGHT;
            packet.scale_x *= size / bitmap_get_image_width(packet.image);
            packet.scale_y *= size / bitmap_get_image_width(packet.image);
            SprToBuf(&packet);
        }
    }
}
/* fzgx:end result_draw_destroy_count */

/* fzgx:begin result_draw_lap_times */
/* Placeholder whose retail body is unknown: .rodata 9488..94A7 ("NO NAME", "NO DATA", 100.0f, 350.0f, 44.0f, 8.0f) and
   .data 4248C/42494 ("NAME", "PILOT RANK") are read by no retail code and sits between result_draw_destroy_count's and result_draw_lap_times's literals, so it is the pool of a static
   function the REL link strips strip_allow.txt. Its later users (result_draw_faces, result_draw_row_balance, result_draw_row_win_count) share 100.0f,
   44.0f and 8.0f with it. Only its literals and their order are known. */
static void draw_no_entry_placeholder(void) {
    char name[8] = "NO NAME";
    char data[8] = "NO DATA";

    font_reset();
    font_set_pos(100.0f, 350.0f);
    font_print(name);
    font_set_pos(44.0f, 8.0f);
    font_print(data);
    font_print("NAME");
    font_print("PILOT RANK");
}

void result_draw_lap_times(u32 pos_x, u32 pos_y, u32 view) {
    u32 count;
    s32 x = pos_x;
    s32 y = pos_y;
    u32 y1;
    u32 y0;
    s32 last;
    CarTime *cur;
    s32 i;
    CarProgress *obj;
    CarTime *lap_time;
    u32 image;
    f32 scale;
    s32 frame;
    s32 rem;
    f32 one;
    f32 t;
    GXColor normal_color;
    GXColor pulse_from_color;
    GXColor pulse_to_color;
    GXColor best_lap_color;
    GXColor lap_color;
    GXColor total_time_color;
    GXColor total_bar_color;
    GXColor best_lap_only_color;
    GXColor white;
    GXColor bar_color;
    GXColor green;
    ResultCarWindowArgs window_args;
    FontDrawPacket packet;
    white = (GXColor){255, 255, 255, 255};
    normal_color = total_time_color = white;
    bar_color = (GXColor){0, 240, 230, 255};
    pulse_from_color = total_bar_color = bar_color;
    pulse_to_color = (GXColor){0, 120, 115, 255};
    green = (GXColor){160, 255, 0, 255};
    best_lap_color = best_lap_only_color = green;
    {
        u32 x_spans[4] = {26, 35, 316, 325};
        u32 y_spans[6] = {24, 33, 101, 110, 178, 187};
        window_args.x = pos_x;
        window_args.y = pos_y;
        window_args.frame_width = 354;
        window_args.frame_height = 222;
        window_args.fill_width = 340;
        window_args.fill_height = 208;
        window_args.x_spans = x_spans;
        window_args.x_span_count = 4;
        window_args.y_spans = y_spans;
        window_args.y_span_count = 6;
        result_draw_window((void *)&window_args);
        packet = sprite_default_packet;
        image = BMP_RESGC_ASC_TIME;
        packet.image = image;
        sprite_set_image_rect(&packet, image, 0, 108, 96, 36);
        packet.x = x + 22;
        packet.y = y + 179;
        packet.z = 30.0f;
        packet.scale_x *= 0.75f;
        packet.scale_y *= 0.75f;
        SprToBuf(&packet);
        obj = &game_goal_record_laps[view];
        count = game_get_lap_count() & 0xFF;
        if (count <= 5) {
            y1 = pos_y + 18;
            y0 = pos_y + 16;
            last = count - 1;
            for (i = 0; i < (s32)count; i++) {
                if (i < 5) {
                    lap_time = &obj->lap_times[1] + (last - i);
                    if (lap_time->frames == obj->best_lap_time.frames && lap_time->frac == obj->best_lap_time.frac) {
                        lap_color = best_lap_color;
                    } else {
                        lap_color = normal_color;
                    }
                    result_draw_time_text(pos_x + 332, y1, view, lap_time->min, lap_time->sec, lap_time->ms, lap_color);
                    packet = sprite_default_packet;
                    image = BMP_RESGC_ASC_TIME;
                    packet.image = image;
                    sprite_set_image_rect(&packet, image, 0, 36, 96, 36);
                    packet.x = x + 22;
                    packet.y = (s32)y0;
                    packet.z = 30.0f;
                    packet.scale_x *= 0.75f;
                    packet.scale_y *= 0.75f;
                    packet.color = lap_color;
                    SprToBuf(&packet);
                    font_reset();
                    font_set_type(FONT_RES_ASC_TIME_NUM);
                    font_set_pos(x + 80, (s32)y1);
                    font_set_color(lap_color);
                    scale = 0.75f;
                    font_set_scale(scale, scale);
                    font_printf("%1d", i + 1);
                }
                y1 += 32;
                y0 += 32;
            }
        } else {
            cur = &obj->best_lap_time;
            packet = sprite_default_packet;
            image = BMP_RES_ASC_TIME_BEST;
            packet.image = image;
            packet.x = x + 22;
            packet.y = y + 7;
            packet.z = 30.0f;
            SprToBuf(&packet);
            result_draw_time_text(pos_x + 332, pos_y + 18, view, cur->min, cur->sec, cur->ms, best_lap_only_color);
        }
        lap_time = &obj->total_time;
        result_draw_time_text(pos_x + 332, pos_y + 179, view, lap_time->min, lap_time->sec, lap_time->ms, total_time_color);
        packet = sprite_default_packet;
        packet.image = BMP_WHITE_MASK8X8;
        packet.x = x + 1;
        packet.y = y + 176;
        packet.z = 54.0f;
        packet.color = total_bar_color;
        packet.scale_x *= 343.0f / bitmap_get_image_width(BMP_WHITE_MASK8X8);
        packet.scale_y *= 30.0f / bitmap_get_image_height(packet.image);
        frame = game_anim_frame_count;
        scale = 65536.0f;
        rem = frame % 120;
        scale = (f32)(scale * rem);
        one = 1.0f;
        t = (one + mathutil_sin((s32)(scale / 120.0f))) / 2.0f;
        packet.color.r = (pulse_from_color.r * (one - t)) + (pulse_to_color.r * t);
        packet.color.g = (pulse_from_color.g * (one - t)) + (pulse_to_color.g * t);
        packet.color.b = (pulse_from_color.b * (one - t)) + (pulse_to_color.b * t);
        packet.alpha = 0.35f;
        SprToBuf(&packet);
    }
}
/* fzgx:end result_draw_lap_times */

/* fzgx:begin result_draw_time_text */
/* Placeholders whose retail bodies are unknown: .rodata 94FC..95A7 is read by no retail code except 20.0f (9568, later
   read by result_draw_list_header/result_draw_row_name) and 0.8f (95A4, later read by result_draw_row_value/result_draw_course_records), nor .data 424A4 ("%-2d"). It sits between
   result_draw_lap_times's and result_draw_time_text's literals, so it is the pool of two static functions the REL link strips
   strip_allow.txt, panel variants of result_draw_lap_times/result_draw_max_speed (same colour words and frame lists). Only their local
   initializers, literals and their order are known. */
static void panel_placeholder_a(u32 *out) {
    GXColor colors[6] = {
        { 0xFF, 0xFF, 0xFF, 0xFF }, { 0x00, 0xF0, 0xE6, 0xFF }, { 0x00, 0x78, 0x73, 0xFF },
        { 0xFF, 0xFF, 0x00, 0xFF }, { 0xFF, 0xFF, 0x00, 0xFF }, { 0x80, 0x80, 0xFF, 0xFF },
    };
    u32 list0[4] = { 26, 35, 316, 325 };
    u32 list1[6] = { 24, 33, 101, 110, 178, 187 };
    u32 shadow[9] = { 0x19FF1900, 0x19FF1900 };

    font_set_color(colors[0]);
    font_set_color(*(GXColor *)list0);
    font_set_color(*(GXColor *)list1);
    font_set_color(*(GXColor *)shadow);
    font_set_pos((f32)(*out * 255.0), 20.0f);
}

static void panel_placeholder_b(void) {
    u32 list0[4] = { 26, 35, 316, 325 };
    GXColor color0 = { 0xFF, 0xFF, 0xFF, 0x00 };
    u8 shadow0[4] = { 0x19, 0xFF, 0x19, 0x00 };
    u32 list1[4] = { 26, 35, 316, 325 };
    u32 colors[4] = { 0x19FF1900, 0x00FFFFFF, 0x00FFFFFF, 0xFFFFFF00 };

    font_set_color(*(GXColor *)list0);
    font_set_color(color0);
    font_set_color(*(GXColor *)shadow0);
    font_set_color(*(GXColor *)list1);
    font_set_color(*(GXColor *)colors);
    font_set_space_scale(0.8f);
    font_printf("%-2d", 0);
}

void result_draw_time_text(u32 pos_x, u32 pos_y, u32 view, u32 min, u32 sec, u32 msec, GXColor color) {
    f32 value;

    font_reset();
    font_set_type(FONT_RES_ASC_TIME_NUM);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_align(TEXT_RIGHT);
    font_set_color(color);
    font_set_spacing(-2.0f, 0.0f);
    value = 0.75f;
    font_set_scale(value, value);
    font_set_pos((s32)pos_x, (s32)pos_y);
    font_printf("%02d<%02d=%03d", min & 0xFF, sec & 0xFF, msec & 0xFFFF);
}
/* fzgx:end result_draw_time_text */

/* fzgx:begin result_draw_max_speed */
/* Placeholder whose retail body is unknown: .data 424BC ("%02d;%02d<%03d") is read by no retail code and sits between
   result_draw_time_text's and result_draw_max_speed's literals, so it belongs to a static function the REL link strips strip_allow.txt,
   a twin of result_draw_time_text with the other time separators (its other literals are result_draw_time_text's). */
static void draw_time_placeholder(u32 x, u32 y, u32 min, u32 sec, u32 msec) {
    font_set_pos((s32)x, (s32)y);
    font_printf("%02d;%02d<%03d", min & 0xFF, sec & 0xFF, msec & 0xFFFF);
}

void result_draw_max_speed(s32 x, s32 y, s32 idx) {
    GXColor color;
    u32 x_spans[4] = {0x1a, 0x23, 0x13c, 0x145};
    u32 y_spans[2] = {0x18, 0x21};
    ResultCarWindowArgs args;
    FontDrawPacket packet;

    args.x = x;
    args.y = y;
    args.frame_width = 0x162;
    args.frame_height = 0x34;
    args.fill_width = 0x154;
    args.fill_height = 0x2a;
    args.x_spans = x_spans;
    args.x_span_count = 4;
    args.y_spans = y_spans;
    args.y_span_count = 2;
    result_draw_window((void *)&args);

    color.r = 0xa0;
    color.g = 0xff;
    color.b = 0;
    color.a = 0xff;

    packet = sprite_default_packet;
    packet.image = BMP_RESGC_ASC_TIME;
    sprite_set_image_rect(&packet, BMP_RESGC_ASC_TIME, 0, 0x90, 0x60, 0x24);
    packet.x = x + 0x1a;
    packet.y = y + 0xe;
    packet.z = 30.0f;
    packet.scale_x *= 0.75f;
    packet.scale_y *= 0.75f;
    SprToBuf(&packet);

    font_reset();
    font_set_type(FONT_RES_ASC_TIME_NUM);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_align(TEXT_RIGHT);
    font_set_pos((x + 0x14c - bitmap_get_image_width(BMP_RESGC_ASC_TIME_UNIT)), (y + 0x10));
    font_set_color(color);
    font_set_scale(0.75f, 0.75f);
    font_printf("%4d", (s32)game_goal_record_max_speeds[idx]);

    packet = sprite_default_packet;
    packet.image = BMP_RESGC_ASC_TIME_UNIT;
    packet.x = x + 0x14c;
    packet.y = y + 0x17;
    packet.z = 30.0f;
    packet.flags = SPRITE_TOP_RIGHT;
    packet.scale_x *= 0.75f;
    packet.scale_y *= 0.75f;
    SprToBuf(&packet);
}

/* fzgx:end result_draw_max_speed */

/* fzgx:begin result_draw_faces */
/* Unknown retail objects: .rodata 95C4..95FB, no retail function reads them (between result_draw_max_speed's and result_draw_faces's
   initializers; the frame lists and colours of a stripped result_draw_max_speed variant) */
static const u32 result_unused_numbers_26_to_325_a[4] = { 26, 35, 316, 325 };
static const u32 result_unused_numbers_24_33[2] = { 24, 33 };
static const u8 result_unused_color_yellow[4] = { 0xFF, 0xFF, 0x00, 0xFF };
static const u8 result_unused_color_green_a[4] = { 0x19, 0xFF, 0x19, 0x00 };
static const u32 result_unused_u32_zero[1] = { 0 };
static const u32 result_unused_numbers_26_to_325_b[4] = { 26, 35, 316, 325 };
static const u8 result_unused_color_green_b[4] = { 0x19, 0xFF, 0x19, 0x00 };

void result_draw_faces(s32 pos_x, s32 pos_y, u32 view) {
    FontDrawPacket packet;
    HudRankFaceEntry face_bounds[6];
    u8 name_buf[17];
    s32 i;
    u8 entry_count;
    f32 center_x, center_y;
    void *name;
    const char *license_name;
    s16 active_face;
    u8 slot_count;
    s32 separator_count;

    if (game_race_state.mode == RACE_MODE_GRAND_PRIX || game_race_state.mode == RACE_MODE_NO_RECORD) {
        if (game_race_state.racer_count > 1) {
            packet = sprite_default_packet;
            packet.image = face_is_players_only() ? BMP_RES_ASC_VS : BMP_RES_ASC_TOP;
            packet.x = (f32)pos_x;
            packet.y = (f32)(pos_y + 2);
            packet.z = 5.0f;
            SprToBuf(&packet);
            sels_disp_separator_bar(pos_x, pos_y + 18, 596 - pos_x, 0);
            entry_count = face_get_entry_count();
            for (i = 0; i < entry_count; i++) {
                face_bounds[i].x = pos_x + 22 + i * 88;
                face_bounds[i].y = pos_y + 30;
                face_bounds[i].size = 68.0f;
                face_bounds[i].number_x = pos_x + 22 + i * 88;
                face_bounds[i].number_y = pos_y + 26;
                if (face_is_players_only() != 0) {
                    const char *player_names[4] = {"\203A\203C\203\213\203g\203\223\201@\203Z\203i", "\202`\201D\203`\203F\203U\203\212\203X\201@", "\203l\203\213\203\\\203\223\201@\203s\203P\201@", "\203A\203\211\203\223\201@\203v\203\215\203X\203g"};
                    const char *license_names[4] = {"\203}\203X\203^\201[\203\211\203C\203Z\203\223\203X", "\202R\202Q\213\211\203\211\203C\203Z\203\223\203X", "\203p\203C\203\215\203b\203g\214\363\225\342\220\266", "\202r\202r\213\211\203\211\203C\203Z\203\223\203X"};
                    name = name_buf;
                    center_x = face_bounds[i].x + face_bounds[i].size / 2.0f;
                    center_y = 10.0f + (face_bounds[i].y + face_bounds[i].size / 2.0f);
                    mem_util_set(name, 0, 17);
                    strncpy(name, player_names[i], 16);
                    license_name = license_names[i];
                    packet = sprite_default_packet;
                    packet.image = BMP_COM_WAKU;
                    packet.flags = SPRITE_TOP;
                    packet.x = center_x;
                    packet.y = 10.0f + center_y;
                    packet.z = 1.0f;
                    packet.flags = SPRITE_TOP;
                    sprite_draw_nine_slice(&packet, 86.0f, 30.0f, 8.0f, 8.0f);
                    if (name_buf[0] != 0) {
                        font_reset();
                        font_set_pos(center_x, 15.0f + center_y);
                        font_set_align(TEXT_CENTER);
                        font_set_scale(0.375f, 0.375f);
                        font_set_style(2);
                        font_enable_flags(FONT_SHADOW);
                        font_set_space_scale(0.5f);
                        font_print_fit_width(80.0f, name);
                        font_reset();
                        font_set_pos(center_x, 12.0f + (14.0f + center_y));
                        font_set_align(TEXT_CENTER);
                        font_set_scale(0.375f, 0.375f);
                        font_set_style(2);
                        font_set_space_scale(0.5f);
                        font_enable_flags(FONT_SHADOW | FONT_PROPORTIONAL);
                        font_print_fit_width(80.0f, license_name);
                    } else {
                        font_reset();
                        font_set_pos(center_x, 21.0f + center_y);
                        font_set_align(TEXT_CENTER);
                        font_set_scale(0.375f, 0.375f);
                        font_set_style(2);
                        font_set_space_scale(0.5f);
                        font_enable_flags(FONT_SHADOW | FONT_PROPORTIONAL);
                        font_print("NO DATA");
                    }
                }
            }
            active_face = hud_draw_rank_faces(face_bounds, entry_count, 0);
            slot_count = face_is_players_only() ? 4 : 6;
            i = entry_count;
            if ((u32)i < slot_count) {
                for (; i < slot_count; i++) {
                    packet = sprite_default_packet;
                    packet.image = BMP_RES_FACE_COVER;
                    packet.x = (f32)(pos_x + 22 + i * 88);
                    packet.y = (f32)(pos_y + 30);
                    packet.z = 10.0f;
                    SprToBuf(&packet);
                    packet.image = BMP_RES_FACE_WAKU;
                    packet.x = (f32)(pos_x + 18 + i * 88);
                    packet.y = (f32)(pos_y + 26);
                    packet.z = 2.0f;
                    SprToBuf(&packet);
                }
            }
            packet = sprite_default_packet;
            packet.image = BMP_RES_WINDOW;
            sprite_set_image_rect(&packet, packet.image, 0, 0, 22, bitmap_get_image_height(packet.image));
            packet.x = 44.0f;
            packet.y = (f32)(pos_y + 64);
            packet.z = 100.0f;
            packet.flags = SPRITE_LEFT;
            SprToBuf(&packet);
            separator_count = face_is_players_only() ? 3 : 5;
            for (i = 0; i < separator_count; i++) {
                packet = sprite_default_packet;
                packet.image = BMP_RES_CENTER;
                sprite_set_image_rect(&packet, packet.image, 0, 0, 20, bitmap_get_image_height(packet.image));
                packet.x = (f32)(144 + i * 88);
                packet.y = (f32)(pos_y + 64);
                packet.z = 100.0f;
                packet.scale_x *= 1.1f;
                packet.flags = SPRITE_CENTER;
                SprToBuf(&packet);
            }
            packet = sprite_default_packet;
            packet.image = BMP_RES_WINDOW;
            sprite_set_image_rect(&packet, packet.image, 110, 0, 22, bitmap_get_image_height(packet.image));
            if (face_is_players_only() != 0)
                packet.x = 399.0f;
            else
                packet.x = 574.0f;
            packet.y = (f32)(pos_y + 64);
            packet.z = 100.0f;
            packet.flags = SPRITE_LEFT;
            SprToBuf(&packet);
            if (face_is_players_only() != 0) {
                packet = sprite_default_packet;
                if (active_face == 0) {
                    packet.image = BMP_RESAC_ICON_WIN;
                    sprite_calc_pulse_colors(60, 0.85f, 50, &packet.color_add, &packet.color);
                } else {
                    packet.image = BMP_RESAC_ICON_LOSE;
                }
                packet.x = 510.0f;
                packet.y = (f32)(pos_y + 64);
                packet.z = 100.0f;
                packet.flags = SPRITE_CENTER;
                SprToBuf(&packet);
            }
        }
    }
}
/* fzgx:end result_draw_faces */

/* fzgx:begin result_draw_window */
/* Unknown retail objects: .rodata 9648..96C7, no retail function reads them (between result_draw_faces's and result_draw_window's
   literals: the shadow and frame colours and the positions of a stripped panel function) */
static const u8 result_unused_color_table[27][4] = {
    { 0x19, 0xFF, 0x19, 0x00 }, { 0x19, 0xFF, 0x19, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xFF, 0xFF, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xFF, 0xFF, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xFF, 0xFF, 0x00, 0xFF }, { 0x00, 0x00, 0x00, 0x00 },
    { 0x19, 0xFF, 0x19, 0x00 }, { 0x19, 0xFF, 0x19, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0x80, 0x80, 0xFF, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0xF4, 0x96, 0x28, 0x00 }, { 0x80, 0x80, 0xFF, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 }, { 0xFF, 0xFF, 0xFF, 0x00 },
};
static const f32 result_unused_five_floats[5] = { 354.0f, 84.0f, 22.0f, 0.65f, 192.0f };

void result_draw_window(const ResultWindowArgs *args) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = BMP_RES_DATA_WAKU;
    packet.x = args->x;
    packet.y = args->y;
    packet.z = 48.0f;
    sprite_draw_nine_slice_tiled(&packet, 0x28, 0x10, args->frame_width, args->frame_height);
    if (args->frame_height > 0x38) {
        packet = sprite_default_packet;
        packet.image = BMP_RES_DATA_WAKU_DECO;
        packet.z = 46.0f;
        packet.flags = SPRITE_CENTER;
        packet.x = args->x + 5;
        packet.y = args->y + 0x1C;
        SprToBuf(&packet);
        packet.x = args->x + 5;
        packet.y = args->y + args->frame_height - 0x1C;
        SprToBuf(&packet);
        packet.x = args->x + 5;
        packet.y = args->y + args->frame_height / 2;
        SprToBuf(&packet);
        packet.x = args->x + args->frame_width - 5;
        packet.y = args->y + 0x1C;
        SprToBuf(&packet);
        packet.x = args->x + args->frame_width - 5;
        packet.y = args->y + args->frame_height - 0x1C;
        SprToBuf(&packet);
        packet.x = args->x + args->frame_width - 5;
        packet.y = args->y + args->frame_height / 2;
        SprToBuf(&packet);
    }
    packet = sprite_default_packet;
    packet.image = BMP_RES_DATA_WAKU_BG;
    packet.x = args->x + (args->frame_width - args->fill_width) / 2;
    packet.y = args->y + (args->frame_height - args->fill_height) / 2;
    packet.z = 55.0f;
    sprite_draw_tiled(&packet, args->fill_width, args->fill_height);
}
/* fzgx:end result_draw_window */

/* fzgx:begin result_draw_gp_rank */
void result_draw_gp_rank(void) {
    result_list_order = game_race_state.rank_order;
    if (result_mode == result_prev_mode) {
        result_draw_list(RESULT_LIST_RACE, 0);
    }
}
/* fzgx:end result_draw_gp_rank */

/* fzgx:begin result_draw_gp_total */
void result_draw_gp_total(void) {
    result_list_order = game_race_state.standings;
    if (result_mode == result_prev_mode) {
        result_draw_list(RESULT_LIST_GP_TOTAL, 0);
    }
}
/* fzgx:end result_draw_gp_total */

/* fzgx:begin result_draw_list */
/* one results row: the layout result_draw_list_header .. result_draw_scroll_arrows read */

/* the viewport block: separate TU statics at the start of .bss (dtk splits at 8E43C/8E440): the
 * order table, then two horizontal spans and one vertical */

/* retail .rodata (result_rank_font_packet) up to this function's own constants at 0x414 */

static inline BOOL is_time_attack_result(s32 list_kind) {
    BOOL r = TRUE;
    if (!((u32)(list_kind - RESULT_LIST_TIME_ATTACK) <= 1)) r = FALSE;
    return r;
}

static inline BOOL is_times_list(s32 list_kind) {
    BOOL r = TRUE;
    if (!is_time_attack_result(list_kind) && list_kind != RESULT_LIST_UNUSED_TIMES) r = FALSE;
    return r;
}

static inline BOOL is_times_or_title_list(s32 list_kind) {
    BOOL r = TRUE;
    if (!is_times_list(list_kind) && list_kind != RESULT_LIST_TITLE_RANKING) r = FALSE;
    return r;
}

static inline BOOL is_time_attack_list(s32 list_kind) {
    BOOL r = TRUE;
    if (!is_times_or_title_list(list_kind) && list_kind != RESULT_LIST_RECORDS) r = FALSE;
    return r;
}

static inline BOOL is_unused_list(s32 list_kind) {
    BOOL r = TRUE;
    if (!((u32)(list_kind - RESULT_LIST_UNUSED_RACE) <= 1)) r = FALSE;
    return r;
}

static inline BOOL is_unused_or_title_list(s32 list_kind) {
    BOOL r = TRUE;
    if (!is_unused_list(list_kind) && list_kind != RESULT_LIST_TITLE_RANKING) r = FALSE;
    return r;
}

static inline BOOL is_grand_prix_list(s32 list_kind) {
    BOOL r = TRUE;
    if (!((u32)list_kind <= 1)) r = FALSE;
    return r;
}

static inline BOOL is_race_result_list(s32 list_kind) {
    BOOL r = FALSE;
    if (list_kind == RESULT_LIST_RACE || list_kind == RESULT_LIST_VS_RACE || list_kind == RESULT_LIST_UNUSED_RACE || list_kind == RESULT_LIST_PRACTICE) r = TRUE;
    return r;
}

static inline BOOL in_range(const ResultRow *row, s32 hi) {
    return row->index > hi ? FALSE : row->index >= 0;
}

#define CLIP(pos, size, x, w, max) \
    pos = (x) > (max) ? (max) : (x); \
    size = ((pos + w) > max ? max : (pos + w)) - pos

static inline BOOL is_not_total_ranking(s32 list_kind) {
    BOOL r = TRUE;
    if (!is_race_result_list(list_kind) && !is_time_attack_list(list_kind)) r = FALSE;
    return r;
}

void result_draw_list(s32 list_kind, u8 *course) {
    ResultRow rowbuf;
    ResultRow *row = &rowbuf;
    FontDrawPacket packet;
    s32 i;
    RankEntry *entry;
    GamePlayer *rec;
    s32 idx;
    u32 left;
    s32 k;

    sprite_set_wide_anchor(0x140);
    mem_util_set(row, 0, sizeof(*row));
    if (is_race_result_list(list_kind) || is_time_attack_list(list_kind)) {
        row->scroll = result_list_race_scroll;
        row->scroll_target = result_list_race_target;
    } else {
        row->scroll = result_list_total_scroll;
        row->scroll_target = result_list_total_target;
    }
    if (course == NULL) {
        row->course = game_race_state.course_id;
    } else {
        row->course = course[0];
    }
    packet = sprite_default_packet;
    packet.image = BMP_RAC_FACE_W;
    sprite_add_mask(&packet);
    result_draw_list_header(list_kind, row);

    row->up_arrow_offset = 0;
    row->down_arrow_offset = 0;
    if (is_time_attack_list(list_kind)) {
        row->top = 0x9E;
        row->row_height = 0x48;
        row->rows_above = 1;
        row->rows_below = 1;
        row->up_arrow_offset = -2;
        row->down_arrow_offset = -4;
    } else if (is_unused_or_title_list(list_kind)) {
        row->top = 0x68;
        row->row_height = 0x41;
        row->rows_above = 1;
        row->rows_below = 1;
    } else if (is_grand_prix_list(list_kind)) {
        row->top = 0x6C;
        row->row_height = 0x38;
        row->rows_above = 1;
        row->rows_below = 1;
    } else if (result_page_rows <= 4) {
        row->top = 0x77;
        row->row_height = 0x48;
        row->rows_above = 0;
        row->rows_below = 0;
    } else {
        row->top = 0x6C;
        row->row_height = 0x38;
        row->rows_above = 1;
        row->rows_below = 1;
    }
    row->x_offset = is_not_total_ranking(list_kind) ? 0 : 10;
    row->anim_frame = game_anim_frame_count - result_anim_start_frame;
    if (row->anim_frame == 16) {
        sound_se_play(SE_WINDOW_OPEN);
    }

    for (i = -row->rows_above; i < result_page_rows + row->rows_below; i++) {
        row->index = i + (s32)row->scroll;
        if (is_time_attack_list(list_kind)) {
            if (!in_range(row, 9)) {
                continue;
            }
            entry = &ranking_sorted_entries.entries[row->index];
            row->stock_car = entry->stock_car;
            row->record_name = entry->name;
            row->time = entry->total_time;
            row->best_lap_time = entry->best_lap_time;
            row->max_speed = entry->max_speed;
            row->car = entry->car;
            row->balance = entry->balance;
            row->body = entry->body;
            row->cockpit = entry->cockpit;
            row->booster = entry->booster;
        } else if (is_unused_or_title_list(list_kind)) {
            if (!in_range(row, game_race_state.racer_count - 1)) {
                continue;
            }
            idx = result_list_order[row->index];
            row->racer = idx;
            rec = &game_race_state.players[idx];
            row->place = rec->race_places[game_race_state.race_index];
            row->stock_car = rec->stock_car;
            row->racer_name = rec->name;
            row->car = rec->car;
            row->time = rec->race_times[game_race_state.race_index];
        } else {
            if (!in_range(row, game_race_state.racer_count - 1)) {
                continue;
            }
            idx = result_list_order[row->index];
            row->racer = idx;
            rec = &game_race_state.players[idx];
            row->place = rec->race_places[game_race_state.race_index];
            row->total_points = rec->total_points;
            row->win_count = rec->win_count;
            row->stock_car = rec->stock_car;
            row->car = rec->car;
            row->racer_name = rec->name;
            for (k = 0; k < 5; k++) {
                row->race_points[k] = rec->race_points[k];
                row->race_scores[k] = rec->race_scores[k];
            }
            row->time = rec->race_times[game_race_state.race_index];
            row->rank = rec->rank;
            row->prev_rank = rec->prev_rank;
        }
        row->packet[0] = result_rank_font_packet;
        row->packet[1] = result_points_font_packet;
        row->packet[2] = result_icon_font_packet;
        if (result_is_row_highlighted(list_kind, (void *)row)) {
            static const GXColor gold = {0xFA, 0xDC, 0x82, 0xFF};
            GXColor color_add = {0, 0, 0, 0};
            /* Accepted shortcut: font.h types FontDrawPacket.color/color_add as u8[4]; the colours are stored through a
               GXColor view until font.c (FT lane) settles the field type. */
            row->packet[2].color = gold;
            row->packet[1].color = gold;
            row->packet[0].color = gold;
            row->packet[2].color_add = color_add;
            row->packet[1].color_add = color_add;
            row->packet[0].color_add = color_add;
        }
        row->monitor_slide_x = CLAMP_LOW_FIRST(555 - row->anim_frame * 40, 0, 555);
        row->rank_slide_x = row->monitor_slide_x + CLAMP_LOW_FIRST(610 - row->anim_frame * 40, 0, 55);
        row->detail_slide_x = row->monitor_slide_x + CLAMP_LOW_FIRST(row->anim_frame * 60 - 1415, -455, 0);
        row->draw_y = row->top + (row->row_height * (i - (row->scroll - fpscr_trunc(row->scroll))));
        left = 0;
        result_left_scissor_x = left;
        result_right_scissor_x = result_left_scissor_width = 120 + row->x_offset + row->monitor_slide_x;
        result_right_scissor_width = 640;
        result_scissor_y = row->top - 6;
        result_scissor_height = result_page_rows * row->row_height;
        CLIP(result_left_scissor_x, result_left_scissor_width, left, result_left_scissor_width, 639.0f);
        CLIP(result_right_scissor_x, result_right_scissor_width, result_right_scissor_x, 640, 639.0f);
        CLIP(result_scissor_y, result_scissor_height, result_scissor_y, result_scissor_height, 479.0f);
        result_draw_row_background(list_kind, row);
        result_draw_row_rank(list_kind, row);
        result_draw_row_monitor(list_kind, row);
        result_draw_row_player_icon(list_kind, row);
        result_draw_row_car_name(list_kind, row);
        result_draw_row_name(list_kind, row);
        result_draw_row_race_points(list_kind, row);
        result_draw_row_balance(list_kind, row);
        result_draw_row_value(list_kind, row);
        result_draw_row_win_count(list_kind, row);
    }
    result_draw_course_records(list_kind, row);
    if (mode_current != MD_TITLE) {
        result_draw_scroll_arrows(list_kind, row->scroll_target, result_page_rows, row->row_height, row->top, row->up_arrow_offset, row->down_arrow_offset);
    }
    sprite_clear_wide_anchor();
}

#undef CLIP
/* fzgx:end result_draw_list */

/* fzgx:begin result_is_row_highlighted */
BOOL result_is_row_highlighted(s32 list_kind, s32 *row) {
    u32 r;
    if (list_kind == RESULT_LIST_TITLE_RANKING || list_kind == RESULT_LIST_RECORDS) {
        return row[8] == 0;
    }
    if (is_time_attack_list(list_kind)) {
        r = 0;
        if ((s32)(ranking_has_new_record()) != 0) {
            if (row[8] == (s32)(ranking_get_new_record_index())) {
                r = 1;
            }
        }
        return r;
    }
    return game_race_state.player_count > row[19];
}
/* fzgx:end result_is_row_highlighted */

/* fzgx:begin result_draw_list_header */
/* Results header: "[venue name] course name" centred in two passes (pass 0 measures, pass 1 draws),
 * then the four header sprites. Other modes go to result_draw_title. */

void result_draw_list_header(s32 list_kind, const ResultRow *row) {
    s32 pass;
    s32 width;
    s32 left;
    f32 center;
    const char *name;
    const char *text;
    s16 cup;
    s16 index;
    FontDrawPacket packet;

    if (is_unused_or_title_list(list_kind)) {
        width = 0;
        font_reset();
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        center = 320.0f;
        for (pass = 0; pass <= 1; pass++) {
            left = center - (width / 2);
            width = 0;
            font_set_type(FONT_ASC_SEL_24x24);
            font_set_scale(0.5f, 0.5f);
            if (pass) {
                font_set_pos((left + width), 70.0f);
                font_printf("[");
            }
            name = background_venue_names[background_index_by_course[row->course]];
            width += 12;
            font_set_type(FONT_ASC_SEL_24x24);
            font_set_scale(0.5f, 0.5f);
            if (pass) {
                font_set_pos((left + width), 70.0f);
                font_print(name);
            }
            width += font_get_max_width(name);
            font_set_type(FONT_ASC_SEL_24x24);
            font_set_scale(0.5f, 0.5f);
            if (pass) {
                font_set_pos((left + width), 70.0f);
                font_printf("]");
            }
            text = background_course_names_by_language[row->course][main_language];
            width += 18;
            font_set_type(FONT_ASC_24x24);
            font_set_scale(0.5f, 0.5f);
            if (pass) {
                font_set_pos((left + width), 70.0f);
                font_print(text);
            }
            width += font_get_max_width(text);
        }
        sels_find_cup_course(row->course, &cup, &index);
        packet = sprite_default_packet;
        packet.image = BMP_RESAC_AREA;
        sprite_set_cell_grid(0, 0, 36, 36, 6, 1);
        sprite_set_cell(&packet, packet.image, index, 0);
        packet.x = 112.0f;
        packet.y = 30.0f;
        packet.z = 5.0f;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_RESAC_COURSE;
        sprite_set_cell_grid(0, 0, 36, 36, 6, 1);
        sprite_set_cell(&packet, packet.image, index, 0);
        packet.x = 492.0f;
        packet.y = 30.0f;
        packet.z = 5.0f;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = is_time_attack_list(list_kind) ? BMP_RESAC_ASC_TIME : BMP_RESAC_ASC_TOTAL;
        packet.x = 320.0f;
        packet.y = 33.0f;
        packet.z = 10.0f;
        packet.flags = SPRITE_TOP;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_RESAC_PLATE_2;
        packet.x = 320.0f;
        packet.y = 19.0f;
        packet.z = 20.0f;
        packet.flags = SPRITE_TOP;
        SprToBuf(&packet);
    } else {
        result_draw_title(list_kind, row->course);
    }
}

/* fzgx:end result_draw_list_header */

/* fzgx:begin result_draw_title */

void result_draw_title(s32 list_kind, u32 index) {
    u8 idx;
    u8 pass;
    s32 width;
    s32 total;
    FontDrawPacket packet;
    s32 left;
    const char *text;

    total = 0;
    packet = sprite_default_packet;
    packet.image = BMP_RESGC_PLATE;
    packet.x = 320.0f;
    packet.y = 24.0f;
    packet.z = 50.0f;
    packet.flags = SPRITE_TOP;
    SprToBuf(&packet);

    font_reset();
    font_set_type(FONT_RESGC_PLATE_ASC);
    font_set_pos(320.0f, 29.0f);
    font_set_align(TEXT_CENTER);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_z(40.0f);
    font_set_space_scale(0.5f);
    switch (list_kind) {
    case RESULT_LIST_RACE:
        font_printf("RESULTS");
        break;
    case RESULT_LIST_GP_TOTAL:
        font_printf("TOTAL RANKING");
        break;
    case RESULT_LIST_VS_RACE:
        font_printf("VS RESULTS");
        break;
    case RESULT_LIST_VS_TOTAL:
        font_printf("VS TOTAL RANKING");
        break;
    case RESULT_LIST_TIME_ATTACK:
    case RESULT_LIST_TIME_ATTACK_INPUT:
    case RESULT_LIST_RECORDS:
        font_printf("TIME ATTACK");
        break;
    case RESULT_LIST_PRACTICE:
        font_printf("PRACTICE");
        break;
    }

    idx = index;
    /* pass 0 measures the line, pass 1 draws it centred */
    for (pass = 0; pass <= 1; pass++) {
        left = 320.0f - (total / 2);
        width = 0;
        text = background_venue_names[background_index_by_course[idx]];
        font_reset();
        font_set_type(FONT_RESGC_PLATE_ASC_S);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_z(40.0f);
        font_set_align(TEXT_LEFT | TEXT_MIDDLE);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 0.0f);
        if (pass) {
            font_set_pos(left, 72.0f);
            font_print(text);
        }
        width += font_get_max_width(text);
        width += 10;

        text = background_course_names_by_language[(s32)idx][main_language];
        font_reset();
        font_set_type(FONT_ASC_24x24);
        font_set_scale(0.5833333f, 0.5833333f);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_z(40.0f);
        font_set_align(TEXT_LEFT | TEXT_MIDDLE);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 0.0f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        if (pass) {
            font_set_pos((left + width), 72.0f);
            font_print(text);
        }
        width += font_get_max_width(text);
        total = width;
    }
}
/* fzgx:end result_draw_title */

/* fzgx:begin result_draw_row_background */
/* one results row (layout shared with result_draw_list's ResultRow) */

static inline BOOL is_total_list(s32 list_kind) {
    BOOL r = FALSE;
    if (list_kind == RESULT_LIST_GP_TOTAL || list_kind == RESULT_LIST_VS_TOTAL) {
        r = TRUE;
    }
    return r;
}

void result_draw_row_background(s32 list_kind, const ResultRow *row) {
    FontDrawPacket packet;
    FontDrawPacket sub;
    s32 j;
    s32 n;
    s32 i;

    packet = row->packet[0];
    packet.image = BMP_RES_SIDE;
    packet.x = 32 + row->x_offset + row->rank_slide_x;
    packet.y = row->draw_y;
    packet.z = 50.0f;
    sprite_set_image_rect(&packet, BMP_RES_SIDE, 0, 0, 18, 48);
    SprToBuf(&packet);

    packet = row->packet[1];
    packet.image = BMP_RES_SIDE;
    packet.x = row->detail_slide_x + 590;
    packet.y = row->draw_y;
    packet.z = 50.0f;
    sprite_set_image_rect(&packet, BMP_RES_SIDE, 18, 0, 18, 48);
    SprToBuf(&packet);

    packet = row->packet[0];
    packet.image = BMP_RES_CENTER;
    packet.y = row->draw_y;
    packet.z = 50.0f;
    for (i = 0; i < 3; i++) {
        packet.x = 50 + row->x_offset + i * 20 + row->rank_slide_x;
        SprToBuf(&packet);
    }

    packet = row->packet[1];
    packet.image = BMP_RES_CENTER;
    packet.y = row->draw_y;
    packet.z = 50.0f;
    for (j = 3; j < 10; j++) {
        packet.x = 50 + row->x_offset + j * 20 + row->detail_slide_x;
        if (j == 9 && is_total_list(list_kind)) {
            sub = packet;
            sprite_set_image_rect(&sub, packet.image, 0, 0, 10, 48);
            SprToBuf(&sub);
        } else {
            SprToBuf(&packet);
        }
    }

    for (n = 0; n < 5; n++) {
        packet.x = row->detail_slide_x + (270 + n * 20);
        SprToBuf(&packet);
    }
    for (n = 0; n < 5; n++) {
        packet.x = row->detail_slide_x + (390 + n * 20);
        SprToBuf(&packet);
    }
    for (n = 0; n < 4; n++) {
        packet.x = row->detail_slide_x + (510 + n * 20);
        SprToBuf(&packet);
    }

    packet = row->packet[1];
    packet.image = BMP_RES_CENTER_MIZO;
    packet.x = row->detail_slide_x + 250;
    packet.y = row->draw_y;
    packet.z = 50.0f;
    SprToBuf(&packet);

    packet = row->packet[1];
    packet.image = BMP_RES_CENTER_MIZO;
    packet.x = row->detail_slide_x + 370;
    packet.y = row->draw_y;
    packet.z = 50.0f;
    SprToBuf(&packet);

    packet = row->packet[1];
    packet.image = BMP_RES_CENTER_MIZO;
    packet.x = row->detail_slide_x + 490;
    packet.y = row->draw_y;
    packet.z = 50.0f;
    SprToBuf(&packet);
}
/* fzgx:end result_draw_row_background */

/* fzgx:begin result_draw_row_rank */
void result_draw_row_rank(s32 unused, const ResultRow *row) {
    s32 draw_y;
    s32 slide_x;
    s32 x_offset;
    s32 rank;
    FontDrawPacket pkt;

    sprite_set_cell_grid(0, 0, 0x24, 0x28, 0xa, 4);

    pkt = result_rank_font_packet;

    rank = row->index;
    x_offset = row->x_offset;
    slide_x = row->rank_slide_x;
    draw_y = row->draw_y;

    pkt.image = BMP_RES_RANK_ASC;
    pkt.x = x_offset + 0x37 + slide_x;
    pkt.y = draw_y + 4;
    pkt.z = 47.0f;

    sprite_set_cell(&pkt, BMP_RES_RANK_ASC, (rank % 10), (rank / 10));
    SprToBuf(&pkt);
}
/* fzgx:end result_draw_row_rank */

/* fzgx:begin result_draw_row_monitor */
/* sel_static_disp.c's .rodata, laid out as retail (base result_rank_font_packet) */

void result_draw_row_monitor(s32 list_kind, const ResultRow *obj) {
    s32 x;
    s32 y;
    u8 idx;
    s32 n;
    Car *car;
    FontDrawPacket packet;

    x = (obj->x_offset + 0x78) + obj->monitor_slide_x;
    y = obj->draw_y + 0x17;

    if (is_unused_or_title_list(list_kind) || is_time_attack_list(list_kind)) {
        packet = obj->packet[2];
        packet.image = BMP_RES_MONITOR_L;
        packet.x = x;
        packet.y = y;
        packet.z = 46.0f;
        packet.flags |= SPRITE_CENTER;
        SprToBuf(&packet);
    }

    packet = obj->packet[2];
    packet.image = BMP_RES_MONITOR_SCREEN;
    packet.x = x;
    packet.y = y;
    packet.z = 45.0f;
    packet.flags |= SPRITE_CENTER;
    SprToBuf(&packet);

    packet = obj->packet[2];
    packet.image = BMP_RES_MONITOR;
    packet.x = x;
    packet.y = y;
    packet.z = 40.0f;
    packet.flags |= SPRITE_CENTER;
    SprToBuf(&packet);

    {
        u32 pilot_images[4] = {BMP_RES_MONITOR_FACE_CV0, BMP_RES_MONITOR_FACE_CV1, BMP_RES_MONITOR_FACE_CV2, BMP_RES_MONITOR_FACE_CV3};
        u32 machine_images[4] = {BMP_RES_MONITOR_VEHICLE_CV0, BMP_RES_MONITOR_VEHICLE_CV1, BMP_RES_MONITOR_VEHICLE_CV2, BMP_RES_MONITOR_VEHICLE_CV3};

        if (is_time_attack_list(list_kind)) {
            idx = 0;
        } else {
            car = car_get_data(obj->racer);
            if (car != NULL) {
                idx = car->cv % 4;
            } else {
                idx = 0;
            }
        }

        packet = result_icon_font_packet;
        if (result_show_pilots != 0) {
            packet.image = pilot_images[idx];
            sprite_set_cell_grid(0, 0, 36, 36, 6, 7);
            packet.x = x;
            packet.y = y;
            packet.z = 42.0f;
            n = obj->stock_car;
        } else {
            packet.image = machine_images[idx];
            sprite_set_cell_grid(0, 0, 64, 64, 6, 7);
            n = MIN(41, obj->car);
            packet.x = x;
            packet.y = y - 2;
            packet.z = 38.0f;
        }
        sprite_set_cell(&packet, packet.image, n % 6, n / 6);
        packet.flags |= SPRITE_CENTER;
        SprToBuf(&packet);
    }
}
/* fzgx:end result_draw_row_monitor */

/* fzgx:begin result_draw_row_player_icon */
/* the badge's colours (black, colour_add 0xC0 grey), retail's 8 bytes at 0x47C */

/* retail tests the mode as this chain of flags, each set to TRUE then cleared (as in result_draw_row_balance) */

void result_draw_row_player_icon(s32 list_kind, const ResultRow *row) {
    FontDrawPacket packet;
    s32 show;
    show = FALSE;
    if (list_kind == RESULT_LIST_UNUSED_RACE || list_kind == RESULT_LIST_VS_RACE || list_kind == RESULT_LIST_VS_TOTAL) {
        show = TRUE;
    }
    if (!show) {
        return;
    }
    if (is_unused_or_title_list(list_kind)) {
        return;
    }
    packet = row->packet[2];
    packet.image = BMP_RESGC_LOOP;
    packet.x = row->monitor_slide_x + 0x8A;
    packet.y = row->draw_y + 3;
    packet.z = 41.0f;
    SprToBuf(&packet);

    packet = result_icon_font_packet;
    if (list_kind == RESULT_LIST_TITLE_RANKING || list_kind == RESULT_LIST_RECORDS) {
        show = row->index == 0;
    } else if (is_time_attack_list(list_kind)) {
        show = 0;
        if (ranking_has_new_record() != 0 && row->index == ranking_get_new_record_index()) {
            show = 1;
        }
    } else {
        show = game_race_state.player_count > row->racer;
    }
    if (show) {
        packet.image = BMP_RES_PLAYER;
        sprite_set_cell_grid(0, 0, 0x18, 0x14, 2, 2);
        sprite_set_cell(&packet, packet.image, (row->racer % 2), (row->racer / 2));
    } else {
        packet.image = BMP_RES_PLAYER_CPU;
        sprite_set_cell_grid(0, 0, 0x18, 0x14, 2, 2);
        sprite_set_cell(&packet, packet.image, (row->index % 2), (row->index / 2 % 2));
        if (result_page_rows > 4) {
            static const GXColor color = { 0x00, 0x00, 0x00, 0x00 };
            static const GXColor color_add = { 0xC0, 0xC0, 0xC0, 0x00 };
            /* Accepted shortcut: font.h types FontDrawPacket.color/color_add as u8[4]; the colours are stored through a
               GXColor view until font.c (FT lane) settles the field type. */
            packet.color = color;
            packet.color_add = color_add;
        }
    }
    packet.x = row->monitor_slide_x + 0xA4;
    packet.y = row->draw_y + 0x15;
    packet.z = 33.0f;
    SprToBuf(&packet);
}
/* fzgx:end result_draw_row_player_icon */

/* fzgx:begin result_draw_row_car_name */
/* REVIEW NOTE: the enum is inferred. Retail keeps this image id in a register of its own, loaded before the two
 * coordinates; MWCC does that for a local of an enum type and folds an integer one into the store. */
typedef enum {
    IMAGE_NAME_BOX = BMP_RES_SLIDE
} ImageId;

static inline BOOL is_valid_part_id(u32 c) {
    return c <= 74 ? TRUE : FALSE;
}


static inline void set_name_box_packet(FontDrawPacket *p, u32 image, f32 x, f32 y) {
    p->image = image;
    p->x = x;
    p->y = y;
    p->z = 48.0f;
}

void result_draw_row_car_name(s32 list_kind, ResultRow *entry) {
    u32 x;
    u32 y;
    s32 show;
    FontDrawPacket packet;
    GXColor color;
    char buf[0x100];

    x = entry->detail_slide_x + 160;
    y = entry->draw_y + 37;
    if (is_unused_or_title_list(list_kind) || is_time_attack_list(list_kind)) {
        s32 packetIY, packetIX;
        ImageId packetImage;
        packet = entry->packet[1];
        packetImage = IMAGE_NAME_BOX;
        packetIX = entry->detail_slide_x + 126;
        packetIY = entry->draw_y + 32;
        set_name_box_packet(&packet, packetImage, packetIX, packetIY);
        SprToBuf(&packet);
    }
    if (!is_time_attack_list(list_kind)) {
        return;
    }
    font_reset();
    font_set_type(FONT_RES_NAME_ASC_S);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_vertex_callback(result_set_right_scissor);
    font_set_z(47.0f);
    font_enable_uppercase();
    font_set_space_scale(0.5f);
    font_set_pos(x, y);
    if (list_kind == RESULT_LIST_TITLE_RANKING || list_kind == RESULT_LIST_RECORDS) {
        show = entry->index == 0;
    } else if (is_time_attack_list(list_kind)) {
        show = 0;
        if (ranking_has_new_record() != 0 && entry->index == ranking_get_new_record_index()) {
            show = 1;
        }
    } else {
        show = game_race_state.player_count > entry->racer;
    }
    if (show) {
        color.a = 255;
        color.b = 255;
        color.r = 255;
        color.g = 255.0f * ((1.0f - mathutil_sin((s32)(65536.0f * ((s32)game_anim_frame_count % 60) / 60.0f))) / 2.0f);
        font_set_color(color);
    }
    if (result_show_pilots != 0) {
        if (mathutil_str_equal((rob_chara_names[sels_get_car_chara_id(entry->stock_car)]), "GOMAR & SHIOH")) {
            font_print("GOMAR , SHIOH");
        } else {
            font_print(rob_chara_names[sels_get_car_chara_id(entry->stock_car)]);
        }
    } else if (entry->car < CAR_GARAGE) {
        font_print(car_get_name(entry->car, LANGUAGE_ENGLISH, buf));
    } else if (is_valid_part_id(entry->body) && is_valid_part_id(entry->cockpit) && is_valid_part_id(entry->booster)) {
        font_print(parts_get_car_name(entry->body, entry->cockpit, entry->booster, buf, 0));
    }
}
/* fzgx:end result_draw_row_car_name */

/* fzgx:begin result_draw_row_name */

void result_draw_row_name(s32 list_kind, const ResultRow *row) {
    char *ptr;
    u32 length;
#if VERSION != VERSION_JPN
    char *prompt;
    s32 page;
    f32 prompt_x;
    f32 prompt_y;
    f32 z;
    f32 frame_height;
    char prompt_buf[0x100];
#endif
    char name_buf[17];
    GXColor highlight_color;

    if (is_time_attack_list(list_kind)) {
        font_reset();
        font_set_vertex_callback(result_set_right_scissor_outline);
        font_set_vertex_callback_param(0.0f);
        font_set_align(TEXT_LEFT | TEXT_MIDDLE);
        font_set_pos((row->x_offset + 180 + row->detail_slide_x), (row->draw_y + 21));
        font_set_scale(0.75f, 0.75f);
        font_set_z(48.0f);
        name_buf[16] = 0;
        strncpy(name_buf, row->record_name, 16);
        if (result_mode == RESULT_MODE_TM_INPUT && row->index == (s32)(ranking_get_new_record_index())) {
            if (result_name_entry_full != 0) {
                length = strlen(name_buf);
            } else {
                length = strlen(name_buf) - 2;
            }
        } else {
            length = strlen(name_buf);
        }
        ptr = name_buf;
        for (list_kind = 0; list_kind < length; list_kind += 2) {
            if (strncmp(ptr, "\201\347", 2) == 0) {
                strncpy(ptr, "  ", 2);
                strcpy((ptr + 1), (ptr + 2));
                ptr += 1;
            } else {
                ptr += 2;
            }
        }
        if (result_mode == RESULT_MODE_TM_INPUT && row->index == (s32)(ranking_get_new_record_index())) {
            font_set_color((GXColor){0xFF, 0xFF, 0x00, 0xFF});
            font_set_add_color((GXColor){0x00, 255.0f * mathutil_sin((s16)(game_anim_frame_count << 8)), 255.0f * mathutil_sin((s16)(game_anim_frame_count << 8)), 0x00});
            if (result_name_entry_full != 0) {
                if (game_anim_frame_count % 60 > 10) {
                    strncpy(name_buf + strlen(name_buf), "\201\350", 3);
                }
            } else {
                if (game_anim_frame_count % 60 > 50 && strlen(name_buf) >= 2) {
                    name_buf[strlen(name_buf) - 2] = 0;
                }
            }
        }
        font_print(name_buf);
        if (result_mode == RESULT_MODE_TM_INPUT && row->index == (s32)(ranking_get_new_record_index())) {
#if VERSION == VERSION_USA
            const char *page_names[4][6] = {
                { "Capital Letters", "GER Capital Letters", "FRE Capital Letters", "SPA Capital Letters", "ITA Capital Letters", "\x89p\x90\x94" },
                { " Small Letters ", "GER Small Letters", "FRE Small Letters", "SPA Small Letters", "ITA Small Letters", "\x8BL\x8D\x86" },
                { "     Signs     ", "GER Signs", "FRE Signs", "SPA Signs", "ITA Signs", "\x82\xA9\x82\xC8" },
                { "    Numbers   ", "GER Numbers", "FRE Numbers", "SPA Numbers", "ITA Numbers", "\x83J\x83i" },
            };
            const char *help_formats[6] = {
                "\x83\xA0 Delete \x83\x9F Enter \x83\xB4[%s]", "GER \x83\xA0 Delete \x83\x9F Enter \x83\xB4[%s]",
                "FRE \x83\xA0 Delete \x83\x9F Enter \x83\xB4[%s]", "SPA \x83\xA0 Delete \x83\x9F Enter \x83\xB4[%s]",
                "ITA \x83\xA0 Delete \x83\x9F Enter \x83\xB4[%s]", "\x83\xA0 \x8F\xC1\x82\xB7 \x83\x9F \x8C\x88\x92\xE8 \x83\xB4[%s]",
            };
#elif VERSION == VERSION_PAL
            const char *page_names[4][6] = {
                { "Capital Letters", "Gro\xDF" "buchstaben", "Majuscules", "May\xFAsculas", "Maiuscole", "\x89p\x90\x94" },
                { " Small Letters ", "Kleinbuchstaben", "Minuscules", "Min\xFAsculas", "Minuscole", "\x8BL\x8D\x86" },
                { "     Signs     ", "Zeichen", "Symboles", "S\xEDmbolos", "Simboli", "\x82\xA9\x82\xC8" },
                { "    Numbers   ", "Zahlen", "Chiffres", "N\xFAmeros", "Numeri", "\x83J\x83i" },
            };
            const char *help_formats[6] = {
                "\x83\xA0 Delete \x83\x9F Enter \x83\xB4[%s]", "\x83\xA0 L\xF6schen \x83\x9F Auswahl \x83\xB4[%s]",
                "\x83\xA0 Effacer \x83\x9F S\xE9lectionner \x83\xB4[%s]", "\x83\xA0 Borrar \x83\x9F Seleccionar \x83\xB4[%s]",
                "\x83\xA0 Cancella \x83\x9F Seleziona \x83\xB4[%s]", "\x83\xA0 \x8F\xC1\x82\xB7 \x83\x9F \x8C\x88\x92\xE8 \x83\xB4[%s]",
            };
#else
            const char *page_names[4] = { "\x89p\x90\x94", "\x8BL\x8D\x86", "\x82\xA9\x82\xC8", "\x83J\x83i" };
            char prompt_buf[0x100] = "                       ";
#endif
            if (row->anim_frame > 45.0f) {
#if VERSION == VERSION_JPN
                sprintf(prompt_buf, "\x83\xA0 \x8F\xC1\x82\xB7 \x83\x9F \x8C\x88\x92\xE8 \x83\xB4[%s]",
                        page_names[CLAMP_LOW_FIRST(result_name_entry_page, 0, sizeof(page_names) / sizeof(page_names[0]) - 1)]);
#else
                page = result_name_entry_page;
                sprintf(prompt_buf, help_formats[main_language], page_names[CLAMP_LOW_FIRST(page, 0, 3)][main_language]);
#endif
            }
            font_reset();
            font_enable_flags(FONT_PROPORTIONAL);
            font_set_space_scale(0.5f);
#if VERSION != VERSION_JPN
            if (main_language != LANGUAGE_JAPANESE) {
                prompt = prompt_buf;
                prompt_x = row->x_offset + 158;
                prompt_y = row->draw_y + 46;
                if (row->anim_frame > 45.0f) {
                    font_set_pos(prompt_x, prompt_y);
                    z = 0.01f;
                    font_set_z(z - 0.0005);
                    font_set_scale(0.6666667f, 0.6666667f);
                    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
                    font_print(prompt);
#if VERSION == VERSION_PAL
                    /* the box behind the text is as wide as the text of the language */
                    {
                        f32 width = 13.333334f + font_get_max_width(prompt);

                        sprite_draw_frame(0, prompt_x + width / 2.0f - 10.0f, prompt_y, width, 13.333334f + font_get_height(prompt), 0.01f);
                    }
#else
                    frame_height = 13.333334f + font_get_height(prompt);
                    sprite_draw_frame(0, 166.0f + prompt_x, prompt_y, 348.33334f, frame_height, 0.01f);
#endif
                }
            } else {
                sprite_draw_text_in_frame(0, (row->x_offset + 290), (row->draw_y + 46), 0.01f, 20.0f, (9.0f + 7.0f * MIN(1.0f, (row->anim_frame - 40.0f) / 5.0f)) / 24.0f, prompt_buf);
            }
#else
            sprite_draw_text_in_frame(0, (row->x_offset + 290), (row->draw_y + 46), 0.01f, 20.0f, (9.0f + 7.0f * MIN(1.0f, (row->anim_frame - 40.0f) / 5.0f)) / 24.0f, prompt_buf);
#endif
        }
    } else {
        font_reset();
        font_set_type(FONT_RES_NAME_ASC);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_vertex_callback(result_set_right_scissor_skew);
        if (is_unused_or_title_list(list_kind) || is_time_attack_list(list_kind)) {
            font_set_pos((row->x_offset + 166 + row->detail_slide_x), (row->draw_y + 11));
        } else if (is_grand_prix_list(list_kind)) {
            font_set_pos((row->x_offset + 150 + row->detail_slide_x), (row->draw_y + 13));
        } else {
            font_set_pos((row->detail_slide_x + 196), (row->draw_y + 13));
        }
        font_set_z(47.0f);
        font_enable_uppercase();
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 0.0f);
        if (list_kind == RESULT_LIST_TITLE_RANKING || list_kind == RESULT_LIST_RECORDS) {
            list_kind = row->index == 0;
        } else if (is_time_attack_list(list_kind)) {
            list_kind = 0;
            if ((s32)(ranking_has_new_record()) != 0 && row->index == (s32)(ranking_get_new_record_index())) list_kind = 1;
        } else {
            list_kind = row->racer < game_race_state.player_count;
        }
        if (list_kind) {
            highlight_color.a = 255;
            highlight_color.b = 255;
            highlight_color.r = 255;
            highlight_color.g = 255.0f * ((1.0f - mathutil_sin((s32)(65536.0f * ((s32)game_anim_frame_count % 60) / 60.0f))) / 2.0f);
            font_set_color(highlight_color);
        }
        if (result_show_pilots != 0) {
            if (mathutil_str_equal(rob_chara_names[sels_get_car_chara_id(row->stock_car)], "GOMAR & SHIOH") != 0) {
                font_print_fit_width(170.0f, "GOMAR , SHIOH");
            } else {
                font_print_fit_width(170.0f, rob_chara_names[sels_get_car_chara_id(row->stock_car)]);
            }
        } else {
            font_print_fit_width(170.0f, row->racer_name);
        }
    }
}
/* fzgx:end result_draw_row_name */

/* fzgx:begin result_draw_row_race_points */
static inline BOOL is_versus_list(s32 list_kind) {
    BOOL r = FALSE;
    if (list_kind == RESULT_LIST_UNUSED_RACE || list_kind == RESULT_LIST_VS_RACE || list_kind == RESULT_LIST_VS_TOTAL) {
        r = TRUE;
    }
    return r;
}

void result_draw_row_race_points(s32 list_kind, ResultRow *obj) {
    s32 x;
    s32 y;
    s32 value;
    s32 width;
    FontDrawPacket packet;
    char buf[0x100];

    if (!is_versus_list(list_kind) && !is_grand_prix_list(list_kind)) {
        return;
    }
    if (!is_total_list(list_kind)) {
        return;
    }
    if (obj->place == 0xFF) {
        return;
    }
    x = obj->x_offset + obj->detail_slide_x;
    y = obj->draw_y + 14;
    x += 0x1A7;
    if (list_kind == RESULT_LIST_VS_TOTAL) {
        x -= 10;
    }
    font_reset();
    font_set_type(FONT_RESGC_ASC_Y);
    font_set_vertex_callback(result_set_right_scissor);
    font_set_pos(x, y);
    font_set_z(47.0f);
    font_set_align(TEXT_RIGHT);
    if (is_grand_prix_list(list_kind)) {
        value = obj->race_points[game_race_state.race_index];
    } else {
        value = obj->race_points[0];
    }
    if (is_versus_list(list_kind)) {
        sprintf(buf, "%02d", CLAMP_LOW_FIRST(value, 0, 99));
    } else {
        sprintf(buf, "%03d", CLAMP_LOW_FIRST(value, 0, 999));
    }
    font_print(buf);
    width = font_get_max_width(buf);
    packet = result_points_font_packet;
    packet.image = BMP_RESGC_ASC_Y;
    sprite_set_image_rect(&packet, BMP_RESGC_ASC_Y, 100, 0, 10, 16);
    packet.x = x - width;
    packet.y = y;
    packet.z = 47.0f;
    packet.flags |= SPRITE_TOP_RIGHT;
    SprToBuf(&packet);
}
/* fzgx:end result_draw_row_race_points */

/* fzgx:begin result_draw_row_balance */
/* retail tests the mode as this chain of flags, each set to TRUE then cleared (the same chain as result_draw_row_value) */

/* GC/2.5 (2.0 also matches): 1.3.2 schedules the three row loads after the mode test's first steps; the row
 * must be const for 2.x to keep retail's order */

void result_draw_row_balance(s32 list_kind, const ResultRow *row) {
    s32 x = 0x17F + row->x_offset + row->detail_slide_x;
    s32 y = row->draw_y + 0x10;
    FontDrawPacket packet;

    if (is_time_attack_list(list_kind)) {
        packet = result_points_font_packet;
        packet.image = BMP_RES_PARA;
        packet.x = x;
        packet.y = y;
        packet.z = 46.0f;
        SprToBuf(&packet);
        packet = result_points_font_packet;
        packet.image = BMP_RES_DATA_ARROW;
        packet.x = (x - 4) + (f32)row->balance * (bitmap_get_image_width(BMP_RES_PARA) - 2) / 100.0f;
        packet.y = y - 10;
        packet.z = 45.0f;
        SprToBuf(&packet);
    }
}
/* fzgx:end result_draw_row_balance */

/* fzgx:begin result_draw_row_value */
void result_draw_row_value(s32 list_kind, const ResultRow *row) {
    FontDrawPacket packet;
    char buf[0x100];
    s32 x;
    s32 y;
    u8 diff;

    packet = result_points_font_packet;
    packet.image = BMP_RES_ARROW;
    packet.x = 0x1AB + row->x_offset + row->detail_slide_x;
    packet.y = row->draw_y + 14;
    if (list_kind == RESULT_LIST_VS_TOTAL) {
        packet.x += -10.0f;
    }
    packet.z = 47.0f;
    SprToBuf(&packet);
    x = list_kind == RESULT_LIST_VS_TOTAL ? 445 : 455;
    y = row->draw_y + 12;
    if (!is_total_list(list_kind) && row->place == 0xFF) {
        font_reset();
        font_set_type(FONT_RES_NAME_ASC);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_vertex_callback(result_set_right_scissor_skew);
        font_set_pos((row->detail_slide_x + 0x1C0), y);
        font_set_z(47.0f);
        font_set_scale(0.8f, 1.0f);
        font_set_spacing(-1.0f, 0.0f);
        font_print("RUNNING");
    } else if (!is_total_list(list_kind) && row->place == 0xFE) {
        font_reset();
        font_set_type(FONT_RES_NAME_ASC);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_vertex_callback(result_set_right_scissor_skew);
        font_set_pos((row->detail_slide_x + 0x1C0), y);
        font_set_z(47.0f);
        font_set_scale(0.8f, 1.0f);
        font_set_spacing(-1.0f, 0.0f);
        font_print("DISQUALIFIED");
    } else if (is_race_result_list(list_kind) || is_time_attack_list(list_kind)) {
        if (is_time_attack_list(list_kind)) {
            switch (result_ranking_sort) {
            case 0:
            default:
                sprintf(buf, "%02d:%02d;%03d", (row->time >> 20) & 0xFF,
                        (row->time >> 12) & 0xFF, row->time & 0xFFF);
                break;
            case 1:
                sprintf(buf, "%04d", row->max_speed);
                packet = result_points_font_packet;
                packet.image = BMP_RES_ASC_KMH;
                packet.x = row->detail_slide_x + (row->x_offset + 0x205);
                packet.y = row->draw_y + 21;
                packet.z = 47.0f;
                SprToBuf(&packet);
                break;
            case 2:
                sprintf(buf, "%02d:%02d;%03d", (row->best_lap_time >> 20) & 0xFF,
                        (row->best_lap_time >> 12) & 0xFF, row->best_lap_time & 0xFFF);
                break;
            }
        } else {
            sprintf(buf, "%02d:%02d;%03d", (row->time >> 20) & 0xFF,
                    (row->time >> 12) & 0xFF, row->time & 0xFFF);
        }
        font_reset();
        font_set_type(FONT_RES_ASC);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_pos((row->detail_slide_x + 0x1C0), y);
        font_set_vertex_callback(result_set_right_scissor);
        font_set_z(47.0f);
        font_print(buf);
    } else {
        font_reset();
        font_set_type(FONT_RES_ASC);
        font_set_pos((x + row->detail_slide_x), y);
        font_set_vertex_callback(result_set_right_scissor);
        font_set_z(47.0f);
        font_printf("%04d", row->total_points);
        packet = result_points_font_packet;
        packet.image = BMP_RES_PTS;
        packet.x = 0x42 + x + row->detail_slide_x;
        packet.y = row->draw_y + 15;
        packet.z = 47.0f;
        SprToBuf(&packet);
        if (row->rank != row->prev_rank) {
            packet = result_rank_font_packet;
            packet.x = row->rank_slide_x + 24;
            packet.y = row->draw_y + 12;
            packet.z = 40.0f;
            packet.alpha = game_anim_frame_count % 60 > 30 ? 1.0f : 0.0f;
            if (row->rank < row->prev_rank) {
                packet.image = BMP_RES_ARROW_UP;
                SprToBuf(&packet);
                diff = row->prev_rank - row->rank;
            } else {
                packet.image = BMP_RES_ARROW_DOWN;
                SprToBuf(&packet);
                diff = row->rank - row->prev_rank;
            }
            font_reset();
            font_set_type(FONT_RESGC_ASC_SS);
            font_set_pos((row->rank_slide_x + 24), (row->draw_y + 28));
            font_set_vertex_callback(result_set_left_scissor);
            font_set_z(47.0f);
            font_printf("%2d", diff);
        }
    }
}
/* fzgx:end result_draw_row_value */

/* fzgx:begin result_draw_row_win_count */
/* GC/2.5: retail loads row->win_count between `mflr` and the LR save, which 1.3.2 never schedules; 2.5 does for
 * a const parameter */

void result_draw_row_win_count(s32 list_kind, const ResultRow *row) {
    s32 n;
    s32 x = row->detail_slide_x + 0x21D;
    s32 y = row->draw_y - 4;
    FontDrawPacket packet;

    if (list_kind == RESULT_LIST_VS_TOTAL && (n = row->win_count) >= 1) {
        packet = result_points_font_packet;
        packet.image = BMP_RESGC_MEDAL;
        packet.x = x;
        packet.y = y;
        packet.z = 46.0f;
        SprToBuf(&packet);
        packet = result_points_font_packet;
        packet.image = BMP_RESGC_V;
        packet.x = x + 11;
        packet.y = y + 12;
        packet.z = 45.0f;
        SprToBuf(&packet);
        font_reset();
        font_set_type(FONT_RESGC_V_ASC);
        font_set_align(TEXT_CENTER);
        font_set_pos((x + 0x22), (y + 0x18));
        font_set_z(44.0f);
        font_set_vertex_callback(result_set_right_scissor);
        font_printf("%d", n >= 99 ? 99 : n);
    }
}
/* fzgx:end result_draw_row_win_count */

/* fzgx:begin result_draw_course_records */
/* Shared literal pool layout of the TU (result_rank_font_packet .. +0x54C): tables and
   the literals this function reads, in retail order. */

static inline void sels_setup_result_font(s32 type) {
    font_reset();
    font_set_type(type);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_space_scale(0.5f);
    font_set_scale(0.8f, 0.8f);
}

void result_draw_course_records(s32 list_kind, const ResultRow *row) {

    char buf[256];
    FontDrawPacket packet;
    RankedTime best;
    RankedTime max_speed;
    RankedTime best_lap;
    s32 pos;
    s32 time_x;
    s32 speed_x;
    s32 lap_x;
    s32 i;

    if (is_time_attack_list(list_kind)) {
        packet = sprite_default_packet;
        packet.image = BMP_RES_WINDOW;
        sprite_set_image_rect(&packet, BMP_RES_WINDOW, 0, 0, 87, 40);
        packet.x = 74.0f;
        packet.y = 92.0f;
        packet.z = 60.0f;
        SprToBuf(&packet);
        for (i = 0, pos = 161; i < 9; i++, pos += 40) {
            packet = sprite_default_packet;
            packet.image = BMP_RES_WINDOW;
            sprite_set_image_rect(&packet, packet.image, 47, 0, 40, 40);
            packet.x = pos;
            packet.y = 92.0f;
            packet.z = 60.0f;
            SprToBuf(&packet);
        }
        packet = sprite_default_packet;
        packet.image = BMP_RES_WINDOW;
        sprite_set_image_rect(&packet, BMP_RES_WINDOW, 87, 0, 45, 40);
        packet.x = pos;
        packet.y = 92.0f;
        packet.z = 60.0f;
        SprToBuf(&packet);
        ranking_get_course_records(row->course, &best.record, &max_speed.record, &best_lap.record);
        if (result_ranking_sort == 0) { time_x = -1; speed_x = 115; lap_x = 319; }
        if (result_ranking_sort == 1) { time_x = 101; speed_x = -1; lap_x = 326; }
        if (result_ranking_sort == 2) { time_x = 106; speed_x = 341; lap_x = -1; }
        if (time_x != -1) { sels_setup_result_font(FONT_RES_NAME_ASC); font_set_pos((f32)time_x, 105.0f); font_printf("TOTAL TIME"); }
        if (speed_x != -1) { sels_setup_result_font(FONT_RES_NAME_ASC); font_set_pos((f32)speed_x, 105.0f); font_printf("MAX SPEED"); }
        if (lap_x != -1) { sels_setup_result_font(FONT_RES_NAME_ASC); font_set_pos((f32)lap_x, 105.0f); font_printf("BEST LAP"); }
        if (time_x != -1) {
            sels_setup_result_font(FONT_RES_ASC);
            sprintf(buf, "%02d:%02d;%03d", (best.record.time >> 20) & 255, (best.record.time >> 12) & 255, best.record.time & 4095);
            font_set_pos((time_x + 106), 105.0f);
            font_print(buf);
        }
        if (speed_x != -1) {
            sels_setup_result_font(FONT_RES_ASC);
            sprintf(buf, "  %04d", max_speed.record.speed);
            font_set_pos((speed_x + 89), 105.0f);
            font_print(buf);
            packet = sprite_default_packet;
            packet.image = BMP_RES_ASC_KMH;
            packet.x = speed_x + 156;
            packet.y = 110.0f;
            SprToBuf(&packet);
        }
        if (lap_x != -1) {
            sels_setup_result_font(FONT_RES_ASC);
            sprintf(buf, "%02d:%02d;%03d", (best_lap.record.lap >> 20) & 255, (best_lap.record.lap >> 12) & 255, best_lap.record.lap & 4095);
            font_set_pos((lap_x + 101), 105.0f);
            font_print(buf);
        }
    }
}
/* fzgx:end result_draw_course_records */

/* fzgx:begin result_draw_scroll_arrows */

void result_draw_scroll_arrows(s32 list_kind, f32 scroll_target, s32 page_rows, s32 row_height, s32 top, s32 up_offset, s32 down_offset) {
    FontDrawPacket packet;
    if (game_anim_frame_count - result_anim_start_frame >= result_list_scroll_end && list_kind != RESULT_LIST_TIME_ATTACK_INPUT) {
        if (scroll_target < (result_list_count - page_rows)) {
            packet = sprite_default_packet;
            packet.image = BMP_RES_NEXT;
            sprite_set_image_rect(&packet, packet.image, 20, 0, 20, 12);
            packet.x = 302.0f;
            {
                s32 bottom_y = page_rows * row_height - 6;
                bottom_y += down_offset;
                packet.y = (f32)(top + bottom_y);
            }
            packet.z = 50.0f;
            packet.alpha = game_anim_frame_count % 60 > 30 ? 1.0f : 0.0f;
            SprToBuf(&packet);
        }
        if (scroll_target > 0.0f) {
            packet = sprite_default_packet;
            packet.image = BMP_RES_NEXT;
            sprite_set_image_rect(&packet, packet.image, 0, 0, 20, 12);
            packet.x = 302.0f;
            packet.y = (f32)(top - 16 + up_offset);
            packet.z = 50.0f;
            packet.alpha = game_anim_frame_count % 60 > 30 ? 1.0f : 0.0f;
            SprToBuf(&packet);
        }
    }
}
/* fzgx:end result_draw_scroll_arrows */

/* fzgx:begin result_set_right_scissor_skew */
void result_set_right_scissor_skew(const FontDrawPacket *packet, FontVertex *vertices) {
    f32 increment = 5.0f;

    vertices[0].x += increment;
    vertices[1].x += increment;
    result_set_right_scissor(packet, vertices);
}
/* fzgx:end result_set_right_scissor_skew */

/* fzgx:begin result_set_right_scissor_outline */
// Draws the text outline inside the right scissor, opens the scissor to the full screen, then sets it again for the text.

void result_set_right_scissor_outline(const FontDrawPacket *packet, FontVertex *vertices) {
    u32 height;
    u32 width;

    result_set_scissor(result_right_scissor_x, result_scissor_y, result_right_scissor_width, result_scissor_height);
    sprite_outline_callback(packet, vertices);

    height = screen_get_xfb_height() & 0xffff;
    width = screen_get_fb_width() & 0xffff;
    gx_cache_set_scissor(0, 0, width, height);

    result_set_right_scissor(packet, vertices);
}
/* fzgx:end result_set_right_scissor_outline */

/* fzgx:begin result_set_left_scissor */
// Scissor of the left part of a list row.

void result_set_left_scissor(const FontDrawPacket *packet, FontVertex *vertices) {
    result_set_scissor(result_left_scissor_x, result_scissor_y, result_left_scissor_width, result_scissor_height);
}
/* fzgx:end result_set_left_scissor */

/* fzgx:begin result_set_right_scissor */
// Scissor of the right part of a list row.

void result_set_right_scissor(const FontDrawPacket *packet, FontVertex *vertices) {
    result_set_scissor(result_right_scissor_x, result_scissor_y, result_right_scissor_width, result_scissor_height);
}
/* fzgx:end result_set_right_scissor */

/* fzgx:begin result_set_full_width_scissor */
// Scissor of the full width of a list row.

void result_set_full_width_scissor(const FontDrawPacket *packet, FontVertex *vertices) {
    result_set_scissor(0, result_scissor_y, 640, result_scissor_height);
}
/* fzgx:end result_set_full_width_scissor */

/* fzgx:begin result_set_scissor */
void result_set_scissor(u32 x, u32 y, u32 width, u32 height) {
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(0x140);
    gx_cache_set_scissor((u32)(sprite_get_wide_x(x)),
                (u32)((y * (screen_get_xfb_height() & 0xffff)) / 480.0f),
                (u32)(sprite_get_wide_width(width)),
                (u32)((height * (screen_get_xfb_height() & 0xffff)) / 480.0f));
    sprite_restore_wide_anchor();
}
/* fzgx:end result_set_scissor */

/* fzgx:begin result_draw_tm_rank */
void result_draw_tm_rank(void) {
    if (result_mode == result_prev_mode) {
        result_draw_list(RESULT_LIST_TIME_ATTACK, 0);
    }
}
/* fzgx:end result_draw_tm_rank */

/* fzgx:begin result_draw_tm_input */
void result_draw_tm_input(void) {
    if (result_mode == result_prev_mode) {
        result_draw_list(RESULT_LIST_TIME_ATTACK_INPUT, 0);
    }
}
/* fzgx:end result_draw_tm_input */

/* fzgx:begin result_draw_vs_rank */
void result_draw_vs_rank(void) {
    u32 best;
    u32 most;
    u32 i;
    GamePlayer *racer;

    result_list_order = game_race_state.rank_order;
    if (result_mode == result_prev_mode) {
        result_draw_list(RESULT_LIST_VS_RACE, 0);
    }
    font_reset();
    font_enable_shadow();
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    best = 0x0633B063;
    most = 0;
    for (i = 0; i < game_race_state.racer_count; i++) {
        racer = &game_race_state.players[game_race_state.rank_order[i]];
        if (racer->race_places[0] != 0xFE) {
            if (best > racer->best_lap_times[0]) {
                best = racer->best_lap_times[0];
            }
            if (most < racer->max_speeds[0]) {
                most = racer->max_speeds[0];
            }
        }
    }
    font_disable_shadow();
}
/* fzgx:end result_draw_vs_rank */

/* fzgx:begin result_draw_vs_total */
void result_draw_vs_total(void) {
    result_list_order = game_race_state.standings;
    if (result_mode == result_prev_mode) {
        result_draw_list(RESULT_LIST_VS_TOTAL, 0);
    }
}
/* fzgx:end result_draw_vs_total */

/* fzgx:begin result_draw_practice */
void result_draw_practice(void) {
    result_list_order = game_race_state.rank_order;
    if (result_mode != result_prev_mode) {
        return;
    }
    result_draw_list(RESULT_LIST_PRACTICE, 0);
}
/* fzgx:end result_draw_practice */

/* fzgx:begin result_get_rank */
u32 result_get_rank(s32 index) {
    CarProgress *entry = &game_goal_record_laps[index];

    if (game_race_state.mode == RACE_MODE_TIME_ATTACK) {
        return ranking_get_new_record_index();
    }

    return entry->rank;
}
/* fzgx:end result_get_rank */

/* fzgx:begin result_draw_to_menu */

void result_draw_to_menu(void) {
}
/* fzgx:end result_draw_to_menu */

/* fzgx:begin result_draw_mission */

void result_draw_mission(void) {
}
/* fzgx:end result_draw_mission */

/* fzgx:begin result_draw_none */

void result_draw_none(void) {
}

/* Unknown retail objects: .rodata 9810..9827, no retail function reads them (after result_draw_scroll_arrows's literals, at the end
   of the TU's .rodata: the leftovers of stripped code) */
static const u32 result_unused_fa00_pair[2] = { 0xFA00, 0xFA00 };
static const f32 result_unused_four_floats[4] = { 550.0f, 0.4f, 11.0f, 580.0f };
/* fzgx:end result_draw_none */
