#include "rel/main_rel/course_background.h"
#include "game/main_rel/phys_types.h"
#include "game/sprite_flags.h"
#include "game/main_rel/car_flags.h"
#include "game/race_state.h"
#include "game/hud_flag.h"
#include "game/image_id.h"
#include "game/race_mode.h"
#include "game/float_constants.h"
#include "game/inline_math.h"
#include "rel/main_rel/enemy_ctrl_b_api.h"
#include "rel/main_rel/enemy_ctrl_c_api.h"
#include "game/main_rel/face_types.h"
#include "game/main_rel/bg_win_c_types.h"
#include "game/main_rel/ax_course_record.h"
#include "rel/main_rel/face_api.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/live_camera_api.h"
#include "rel/main_rel/ranking_api.h"
#include "rel/main_rel/bg_win_c_api.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "msl/math_functions.h"
#include "rel/main_rel/sprite_api.h"
#include "rel/main_rel/enemy_ctrl_api.h"
#include "game/vec3.h"
#include "game/main_rel/car_progress.h"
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

#include "game/story_progress.h"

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

#include "game/main_rel/sprite_object.h"
#include "minmax.h"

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

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */
typedef void (*HudSplitDrawFunc)(s32, s32, s32);

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */
struct HudCourseMapMarkFade { s32 frames; u32 unused_word; };

/* _prologue */
typedef Vec3 HudWorldPos;

/* _prologue */

typedef signed char s8;

/* The result is an int for its callers: hud_draw_rank and hud_draw_rank_ac use r3 as it is (no clrlwi), and face.c and
 * accessory.c declare u32 too. Retail's body (lbz, blr) fits both types. game.c still defines it as u8. */
extern u32 sprite_printf_outline(u32, u32, const char *, f32, ...);
extern CarProgress *car_get_progress(s32 index);

extern const f64 hud_int_to_double_bias;
#include "game/game_main.h"

void hud_draw_screen(void);
void hud_draw_view(void);
void hud_draw_energy_meter_split(s32 car_index, s32 x, s32 y);
extern void hud_update_energy_light(Sprite *self);
void hud_draw_rank_split(s32 car_index, s32 x, s32 y);
void hud_draw_speed_split(s32 car_index, s32 x, s32 y);
void hud_start_lap_list_scroll(u8 value);
void hud_draw_split_dummy(s32 car_index, s32 x, s32 y);
void hud_draw_lap_count_split(s32 car_index, s32 x, s32 y);
void hud_draw_player_number(s32 car_index, s32 x, s32 y);
extern void hud_update_reverse_warning(Sprite *object);
#if VERSION != VERSION_JPN
extern void hud_draw_course_view_lap_count(u32 unused, s16 lap_count, f32 alpha);
#endif
void hud_init(void);
void hud_hide_all(void);
void hud_set_lap_time(u32 index, u32 value);
void hud_set_best_lap_time(u32 view, u32 time);
void hud_draw_course_map_marks(f32 fov, f32 x, f32 y);
void hud_draw_energy_meter_for_operation(s32 car_index);

extern void hud_draw_lap_time(u32 pos_x, u32 pos_y, u32 view);
extern void hud_draw_lap_count(s32 x, s32 y, s32 lap, s32 lap_count);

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
void hud_draw_screen(void) {
    s32 i;
    u32 x;
    u32 *p;

    if ((mode_current == 2) &&
        (game_get_submode() == SMD_GAME_COURSE_INTRO || game_get_submode() == SMD_GAME_CUSTOMIZE)) {
        return;
    }

    if (((mode_current == MD_GAME)) && game_get_submode() == SMD_GAME_COURSE_VIEW) {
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
        if (x & HUD_TOGGLE) {
            *p = ~x;
        }
    }

    if (bitmap_is_loaded(IMAGE_GROUP_RAC) == 0) {
        return;
    }

    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor(0x60);
    }

    if ((hud_flags[0] >> 31) && camera_is_free_active() == 0 && game_race_state.player_count < 2) {
        u8 face_count = face_get_entry_count();

        if ((race_select.flags & SELECT_AX) == 0) {
            HudRankFaceEntry layout[6] = {{24, 24, 72.0f, 18, 24},   {24, 102, 64.0f, 18, 102},
                                          {24, 172, 64.0f, 18, 172}, {24, 242, 56.0f, 20, 242},
                                          {24, 304, 56.0f, 20, 304}, {24, 366, 56.0f, 20, 366}};

            hud_draw_rank_faces(layout, face_count, 1);
        } else {
            HudRankFaceEntry layout[6] = {{20, 21, 72.0f, 18, 21},   {20, 100, 58.0f, 17, 100},
                                          {20, 164, 58.0f, 17, 164}, {20, 228, 50.0f, 19, 228},
                                          {20, 284, 50.0f, 19, 284}, {20, 339, 50.0f, 19, 339}};

            hud_draw_rank_faces(layout, face_count, 1);
        }
    }

    sprite_clear_wide_anchor();

    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor(0x140);
    }

    if (race_select.flags & SELECT_AX) {
        s32 v;
        s32 t;
        s32 q;

        if (game_race_state.flags & RACE_FLAG_TIME_LIMIT) {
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

    if (bitmap_is_loaded(IMAGE_GROUP_RAC) != 0) {
        if (race_select.flags & SELECT_AX) {
            hud_draw_view_ac();
        } else if (camera_get_view_count() == 1) {
            if (!(race_select.flags & SELECT_AX)) {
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
    CarProgress *progress;
    int offset;

    car_index = camera_get_current_view_car();
    if (car_index == -1 || car_index < 0) {
        return;
    }
    progress = car_get_progress(car_index);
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
        hud_draw_race_time(0x1bc, offset + 0x43, progress->race_time.min,
            progress->race_time.sec, progress->race_time.ms);
        hud_draw_lap_time(0x269, offset + 0x6e, (camera_get_current_view()));
        hud_draw_lap_list(0x269, offset + 0x96);
        hud_draw_destroy_count(car_index, 0x268, offset);
        sprite_clear_wide_anchor();
    }
}
/* fzgx:end hud_draw_view_1p */

/* fzgx:begin hud_draw_view_split */
void hud_draw_view_split(void) {
    HudSplitDrawFunc funcs[6] = {hud_draw_player_number, hud_draw_lap_count_split, hud_draw_energy_meter_split, hud_draw_split_dummy, hud_draw_rank_split, hud_draw_speed_split};
    Vec3 offsets[3][4] = {
        {{20.0f, 20.0f, 0.0f}, {20.0f, 260.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
        {{16.0f, 24.0f, 0.0f}, {336.0f, 24.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}},
        {{16.0f, 20.0f, 0.0f}, {336.0f, 20.0f, 0.0f}, {16.0f, 260.0f, 0.0f}, {336.0f, 260.0f, 0.0f}}
    };
    Vec3 positions[3][6] = {
        {{0.0f, 0.0f, 0.0f}, {388.0f, 0.0f, 0.0f}, {464.0f, 0.0f, 0.0f}, {478.0f, 39.0f, 0.0f}, {0.0f, 160.0f, 0.0f}, {503.0f, 179.0f, 0.0f}},
        {{0.0f, 0.0f, 0.0f}, {75.0f, 0.0f, 0.0f}, {151.0f, 0.0f, 0.0f}, {164.0f, 39.0f, 0.0f}, {0.0f, 392.0f, 0.0f}, {190.0f, 411.0f, 0.0f}},
        {{0.0f, 0.0f, 0.0f}, {75.0f, 0.0f, 0.0f}, {151.0f, 0.0f, 0.0f}, {164.0f, 39.0f, 0.0f}, {0.0f, 160.0f, 0.0f}, {190.0f, 179.0f, 0.0f}}
    };
    s32 values[6] = {0, 640, 640, 640, 0, 640};
    s32 idx;
    Vec3 *pos;
    s32 *val;
    HudSplitDrawFunc *fn;
    Vec3 *off;
    s32 row;
    s32 i;
    f32 x;
    f32 y;
    s32 car_index;
    car_index = camera_get_current_view_car();
    idx = camera_get_current_view();
    if (car_index == -1 || car_index < 0) {
        Vec3 *v = &offsets[2][idx];
        if (camera_get_3p_layout() == 3) {
            hud_draw_live_icon((s32)v->x, (s32)v->y);
        }
        return;
    }
    switch (camera_get_mode()) {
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
    pos = positions[row];
    val = values;
    fn = funcs;
    off = &offsets[row][idx];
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
    switch (camera_get_mode()) {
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
    CarProgress *progress;
    int value;

    car_index = camera_get_current_view_car();
    if (car_index == -1 || car_index < 0) {
        return;
    }
    progress = car_get_progress(car_index);
    if (progress == 0) {
        return;
    }
    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor(0x60);
    }
    hud_draw_rank_ac(car_index, 0x18, 0x19c);
    sprite_clear_wide_anchor();
    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor(0x140);
    }
    hud_show_reverse_warning(car_index);
    hud_draw_course_out(car_index);
    sprite_clear_wide_anchor();
    if (camera_get_view_count() == 1) {
        sprite_set_wide_anchor(0x220);
    }
    value = 0;
    hud_draw_energy_meter(car_index);
    hud_draw_speed(car_index);
    hud_draw_lap_count(0x19a, 0x18, progress->lap + 1, game_get_lap_count());
    if ((hud_draw_above_race_time_dummy(0x268, 0x43) & 0xff) != 0) {
        value = 0x25;
    }
    hud_draw_race_time(0x1bc, value + 0x43, (u8)(progress->race_time.min), (u8)(progress->race_time.sec), progress->race_time.ms);
    hud_draw_lap_time(0x269, value + 0x6e, (camera_get_current_view()));
    hud_draw_lap_list(0x269, value + 0x96);
    hud_draw_destroy_count(car_index, 0x268, value);
    sprite_clear_wide_anchor();
}
/* fzgx:end hud_draw_view_ac */

/* fzgx:begin hud_draw_vertical_partition */
void hud_draw_vertical_partition(void) {
    FontDrawPacket packet;
    s32 positions[12] = {28, 35, 62, 69, 218, 225, 252, 259, 408, 415, 442, 449};
    u32 i;
    packet = sprite_default_packet;
    packet.image = BMP_RAC_PARTITION;
    sprite_set_image_rect(&packet, BMP_RAC_PARTITION, 0, 0, 4, 8);
    packet.scale_x *= 120.0f;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 11.0f;
    packet.rotation_z = 0x4000;
    packet.flags = SPRITE_CENTER;
    SprToBuf(&packet);
    for (i = 0; i < 12; i++) {
        packet = sprite_default_packet;
        packet.image = BMP_RAC_PARTITION;
        sprite_set_image_rect(&packet, packet.image, 4, 0, 4, 8);
        packet.x = 320.0f;
        packet.y = positions[i];
        packet.z = 10.0f;
        packet.rotation_z = 0x4000;
        packet.flags = SPRITE_CENTER;
        SprToBuf(&packet);
    }
}
/* fzgx:end hud_draw_vertical_partition */

/* fzgx:begin hud_draw_horizontal_partition */
void hud_draw_horizontal_partition(void) {
    FontDrawPacket packet;
    s32 positions[12] = {28, 35, 62, 69, 298, 305, 332, 339, 568, 575, 602, 609};
    u32 i;
    packet = sprite_default_packet;
    packet.image = BMP_RAC_PARTITION;
    sprite_set_image_rect(&packet, BMP_RAC_PARTITION, 0, 0, 4, 8);
    packet.scale_x *= 160.0f;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 13.0f;
    packet.flags = SPRITE_CENTER;
    SprToBuf(&packet);
    for (i = 0; i < 12; i++) {
        packet = sprite_default_packet;
        packet.image = BMP_RAC_PARTITION;
        sprite_set_image_rect(&packet, packet.image, 4, 0, 4, 8);
        packet.x = positions[i];
        packet.y = 240.0f;
        packet.z = 12.0f;
        packet.flags = SPRITE_CENTER;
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
    f32 left_x;
    f32 center_y;
    f32 top_y;
    f32 top_left_z;
    s32 tint_z;
    f32 top_left_tint_z;
    f32 right_x;
    f32 top_right_z;
    u32 top_right_flags;
    f32 top_right_tint_z;
    f32 bottom_y;
    f32 bottom_left_z;
    u32 bottom_left_flags;
    f32 bottom_left_tint_z;
    f32 bottom_right_z;
    u32 bottom_right_flags;
    f32 bottom_right_tint_z;
    GXColor tint;
    FontDrawPacket packet;
    tint = hud_player_mark_color;
    image = BMP_RES_MARK_PLAYER;
    if (use_rac_images != 0) {
        image = BMP_RAC_MARK_PLAYER;
    }
    tint_image = BMP_RES_MARK_PLAYER_W;
    if (use_rac_images != 0) {
        tint_image = BMP_RAC_MARK_PLAYER_W;
    }
    offset = 0.3f * (8.0f * scale_x);
    packet = sprite_default_packet;
    left_x = x - offset;
    center_y = y;
    top_y = center_y - offset;
    packet.image = image;
    top_left_z = z;
    packet.x = left_x;
    packet.y = top_y;
    packet.z = top_left_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = SPRITE_BOTTOM_RIGHT;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    tint_z = z + 1;
    top_left_tint_z = tint_z;
    packet.image = tint_image;
    packet.x = left_x;
    packet.y = top_y;
    packet.z = top_left_tint_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = SPRITE_BOTTOM_RIGHT;
    packet.color = tint;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    right_x = x + offset;
    packet.image = image;
    top_right_z = z;
    packet.x = right_x;
    packet.y = top_y;
    packet.z = top_right_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = SPRITE_FLIP_X | SPRITE_BOTTOM_LEFT;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    top_right_flags = SPRITE_FLIP_X | SPRITE_BOTTOM_LEFT;
    top_right_tint_z = tint_z;
    packet.image = tint_image;
    packet.x = right_x;
    packet.y = top_y;
    packet.z = top_right_tint_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = top_right_flags;
    packet.color = tint;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    bottom_y = y + offset;
    packet.image = image;
    bottom_left_z = z;
    packet.x = left_x;
    packet.y = bottom_y;
    packet.z = bottom_left_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = SPRITE_FLIP_Y | SPRITE_TOP_RIGHT;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    bottom_left_flags = SPRITE_FLIP_Y | SPRITE_TOP_RIGHT;
    bottom_left_tint_z = tint_z;
    packet.image = tint_image;
    packet.x = left_x;
    packet.y = bottom_y;
    packet.z = bottom_left_tint_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = bottom_left_flags;
    packet.color = tint;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = image;
    bottom_right_z = z;
    packet.x = right_x;
    packet.y = bottom_y;
    packet.z = bottom_right_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = SPRITE_FLIP_X | SPRITE_FLIP_Y | SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    bottom_right_flags = SPRITE_FLIP_X | SPRITE_FLIP_Y | SPRITE_TOP_LEFT;
    bottom_right_tint_z = tint_z;
    packet.image = tint_image;
    packet.x = right_x;
    packet.y = bottom_y;
    packet.z = bottom_right_tint_z;
    packet.scale_x = packet.scale_x * scale_x;
    packet.scale_y = packet.scale_y * scale_y;
    packet.flags = bottom_right_flags;
    packet.color = tint;
    SprToBuf(&packet);
}
/* fzgx:end hud_draw_player_mark */

/* fzgx:begin hud_draw_rank_faces */
static const GXColor hud_rank_faces_highlight_color = {0xFF, 0xFF, 0, 0xFF};
static const GXColor hud_rank_faces_number_color = {0, 0xFF, 0xFF, 0xFF};

s16 hud_draw_rank_faces(const HudRankFaceEntry *entries, u8 count, s32 flag) {
    FontDrawPacket packet;
    FontDrawPacket head;
    s32 n;
    s16 result;
    u32 img0;
    u32 img1;
    s32 i;
    u32 img2;
    u32 img3;
    u32 img4;
    s32 digits;
    FaceListEntry *obj;
    s16 dx;
    s16 dy;
    s16 draw_x;
    s16 draw_y;
    s32 center_x;
    s32 center_y;
    s32 active;
    f32 range;
    f32 mark_scale;

    result = -1;
    img0 = flag ? BMP_RAC_FACE_W : BMP_RES_FACE_W;
    img1 = flag ? BMP_RAC_FACE_MARK : BMP_RES_FACE_MARK;
    img2 = flag ? BMP_RAC_FACE_WAKU_BG : BMP_RES_FACE_WAKU_BG;
    img3 = flag ? BMP_RAC_FACE_SHINE : BMP_RES_FACE_WAKU;
    img4 = flag ? BMP_RAC_FACE_WAKU : BMP_RES_FACE_WAKU;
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
        obj = face_find_by_rank(i);
        if (obj == NULL) {
            continue;
        }
        if (obj == NULL) {
            dx = 0;
            dy = 0;
        } else if (obj->hop_timer == 0 && obj->shake_timer != 0) {
            range = 7.0 * (obj->shake_timer / 10.0f);
            dx = range * (EFFECT_RAND01() - 0.5);
            dy = range * (EFFECT_RAND01() - 0.5);
        } else {
            dx = 0;
            dy = 0;
        }
        center_x = entries[i].x + entries[i].size / 2;
        center_y = entries[i].y + entries[i].size / 2;
        draw_x = center_x + dx;
        draw_y = center_y + dy;

        packet = sprite_default_packet;
        packet.image = img2;
        packet.x = draw_x;
        packet.y = draw_y;
        packet.z = i * 10 + 7;
        packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
        packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
        packet.flags = SPRITE_CENTER;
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
            packet.x = draw_x;
            packet.y = draw_y;
            packet.z = i * 10 + 6;
            packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
            packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
            packet.color = hud_rank_faces_highlight_color;
            packet.alpha = 0.75 + 0.25 * mathutil_sin(65536.0f * (game_frame_count % 30) / 30.0f);
            packet.flags = SPRITE_CENTER;
            SprToBuf(&packet);
        }

        if (obj != NULL && obj->texture != NULL) {
            packet = sprite_default_packet;
            packet.x = draw_x;
            packet.y = draw_y;
            packet.z = i * 10 + 5;
            packet.scale_x *= entries[i].size / 64;
            packet.scale_y *= entries[i].size / 64;
            packet.flags = SPRITE_CENTER;
            sprite_use_mask(&packet);
            sprite_add_pixels(&packet, 5, 0x40, 0x40, obj->texture);
        }

        packet = sprite_default_packet;
        packet.image = img3;
        packet.x = draw_x;
        packet.y = draw_y;
        packet.z = i * 10 + 4;
        packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
        packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
        packet.flags = SPRITE_CENTER;
        SprToBuf(&packet);

        packet = sprite_default_packet;
        packet.image = img4;
        packet.x = draw_x;
        packet.y = draw_y;
        packet.z = i * 10 + 3;
        packet.scale_x *= entries[i].size / bitmap_get_image_width(img2);
        packet.scale_y *= entries[i].size / bitmap_get_image_height(img2);
        packet.flags = SPRITE_CENTER;
        if (active) {
            mark_scale = 2.0f * (2.0f * entries[i].size) / 255.0f;
            sprite_calc_pulse_colors(60, 0.85f, 50, &packet.color_add, &packet.color);
            hud_draw_player_mark(draw_x, draw_y, i * 10 + 5, flag, mark_scale, mark_scale);
        }
        SprToBuf(&packet);

        if (obj->car_index == game_get_rival_car_index()) {
            packet = sprite_default_packet;
            packet.image = BMP_RAC_ASC_RIVAL;
            packet.x = draw_x;
            packet.y = 29.0f + draw_y;
            packet.z = i * 10 + 2;
            packet.flags = SPRITE_CENTER;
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

    actor = car_get_progress(car_index);
    race_time = actor->race_time.min * 60000 + actor->race_time.sec * 1000 + actor->race_time.ms;
    lap_time = actor->lap_times[1].min * 60000 + actor->lap_times[1].sec * 1000 + actor->lap_times[1].ms;
    width = 0.5f * ((lap_time != 0 && !(game_race_state.flags & RACE_FLAG_BOOST_FROM_START)) ? race_time - lap_time : 9999);
    obj = car_index;
    full = bitmap_get_image_width(BMP_RAC_ENERGY_POW) * car_get_energy(obj) / 100.0f;
    flag = width < full - 16.0f;
    alpha = 1.0f;
    if (!HUD_SHOWS(camera_get_current_view(), HUD_ENERGY)) {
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
        alpha = clampf((f32)(game_frame_count % period) / period, 0.1f, 1.0f);
    }

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ASC_ENERGY;
    packet.x = 569.0f;
    packet.y = 50.0f;
    sprite_draw_in_viewport(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ENERGY_WAKU;
    packet.x = 480.0f;
    packet.y = 24.0f;
    packet.z = 50.0f;
    sprite_draw_in_viewport(&packet);

    if (actor->lap + 1 >= 2 || (game_race_state.flags & RACE_FLAG_BOOST_FROM_START)) {
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ENERGY_POW;
        if (flag) {
            value = (width + 16) * car_get_energy(obj) / 100.0f;
        } else {
            value = full;
        }
        sprite_set_image_rect(&packet, packet.image, 0, 0, value, bitmap_get_image_height(BMP_RAC_ENERGY_POW));
        packet.x = 484.0f;
        packet.y = 28.0f;
        packet.color_add = add;
        packet.color.r *= alpha;
        packet.color.g *= alpha;
        packet.color.b *= alpha;
        packet.z = 38.0f;
        sprite_draw_in_viewport(&packet);
    }

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ENERGY_W;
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
    packet.color.r *= alpha;
    packet.color.g *= alpha;
    packet.color.b *= alpha;
    packet.z = 40.0f;
    sprite_draw_in_viewport(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ENERGY_WAKU_SHINE;
    packet.x = 484.0f;
    packet.y = 28.0f;
    packet.scale_x *= bitmap_get_image_width(BMP_RAC_ENERGY_POW) / bitmap_get_image_width(packet.image);
    packet.z = 35.0f;
    sprite_draw_in_viewport(&packet);

    if (flag) {
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ENERGY_SHINE;
        packet.x = width + 484;
        packet.y = 28.0f;
        packet.z = 30.0f;
        sprite_draw_in_viewport(&packet);
    }

    if (!HUD_SHOWS(camera_get_current_view(), HUD_ENERGY_LIGHT)) {
        return;
    }
    if (!(car_get_flags(obj) & BODY_BOOST_PRESSED)) {
        return;
    }
    if (car_get_flags(obj) & BODY_OUT_OF_COURSE) {
        return;
    }
    sprite = sprite_alloc_object();
    if (sprite == NULL) {
        return;
    }
    sprite->packet.image = BMP_RAC_ENERGY_LIGHT1;
    sprite->packet.x = 472.0f;
    sprite->packet.y = 12.0f;
    sprite->packet.z = 28.0f;
    if (camera_get_view_count() == 1 && (s32)sprite_wide_anchor_enabled != 0) {
        sprite->packet.flags |= SPRITE_WIDE_ANCHOR;
        sprite->packet.wide_anchor_x = (s32)sprite_wide_anchor_x;
    }
    sprite->state = 0;
    sprite->update = hud_update_energy_light;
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

    actor = car_get_progress(car_index);
    race_time = actor->race_time.min * 60000 + actor->race_time.sec * 1000 + actor->race_time.ms;
    lap_time = actor->lap_times[1].min * 60000 + actor->lap_times[1].sec * 1000 + actor->lap_times[1].ms;
    width = 0.5f * (lap_time != 0 ? race_time - lap_time : 9999);
    obj = car_index;
    full = bitmap_get_image_width(BMP_RAC_ENERGY_POW) * car_get_energy(obj) / 100.0f;
    flag = width < full - 16.0f;
    alpha = 1.0f;
    if (!HUD_SHOWS(camera_get_current_view(), HUD_ENERGY)) {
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
        alpha = clampf((f32)(game_frame_count % period) / period, 0.1f, 1.0f);
    }

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ASC_ENERGY;
    packet.x = x + 89;
    packet.y = y + 22;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ENERGY_WAKU;
    sprite_set_image_rect(&packet, packet.image, 0, 0, bitmap_get_image_width(BMP_RAC_ENERGY_WAKU), 10);
    packet.x = x;
    packet.y = y;
    packet.z = 50.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ENERGY_WAKU;
    sprite_set_image_rect(&packet, packet.image, 0, 14, bitmap_get_image_width(BMP_RAC_ENERGY_WAKU), 10);
    packet.x = x;
    packet.y = y + 10;
    packet.z = 51.0f;
    SprToBuf(&packet);

    if (actor->lap + 1 >= 2) {
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ENERGY_POW;
        if (flag) {
            value = (width + 16) * car_get_energy(obj) / 100.0f;
        } else {
            value = full;
        }
        sprite_set_image_rect(&packet, packet.image, 0, 0, value, bitmap_get_image_height(BMP_RAC_ENERGY_POW));
        packet.x = x + 4;
        packet.y = y + 4;
        packet.color_add = add;
        packet.color.r *= alpha;
        packet.color.g *= alpha;
        packet.color.b *= alpha;
        packet.z = 38.0f;
        packet.scale_y *= 12.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
    }

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ENERGY_W;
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
    packet.color.r *= alpha;
    packet.color.g *= alpha;
    packet.color.b *= alpha;
    packet.z = 40.0f;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_RAC_ENERGY_WAKU_SHINE;
    packet.x = x + 4;
    packet.y = y + 4;
    packet.scale_x *= bitmap_get_image_width(BMP_RAC_ENERGY_POW) / bitmap_get_image_width(packet.image);
    packet.scale_y *= 12.0f / bitmap_get_image_height(packet.image);
    packet.z = 35.0f;
    SprToBuf(&packet);

    if (flag) {
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ENERGY_SHINE;
        packet.x = x + 4 + width;
        packet.y = y + 4;
        packet.z = 30.0f;
        packet.scale_y *= 12.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
    }

    if (!HUD_SHOWS(camera_get_current_view(), HUD_ENERGY_LIGHT)) {
        return;
    }
    if (!(car_get_flags(obj) & BODY_BOOST_PRESSED)) {
        return;
    }
    if (car_get_flags(obj) & BODY_OUT_OF_COURSE) {
        return;
    }
    sprite = sprite_alloc_object();
    if (sprite == NULL) {
        return;
    }
    sprite->packet.image = BMP_RAC_ENERGY_LIGHT1;
    sprite->packet.x = x - 8;
    sprite->packet.y = y - 12;
    sprite->packet.z = 28.0f;
    sprite->packet.scale_y *= 0.75f;
    if ((s32)sprite_wide_anchor_enabled != 0) {
        sprite->packet.flags |= SPRITE_WIDE_ANCHOR;
        sprite->packet.wide_anchor_x = (s32)sprite_wide_anchor_x;
    }
    sprite->state = 0;
    sprite->update = hud_update_energy_light;
}
/* fzgx:end hud_draw_energy_meter_split */

/* fzgx:begin hud_update_energy_light */
void hud_update_energy_light(Sprite *self) {
    u32 images[7] = {BMP_RAC_ENERGY_LIGHT0, BMP_RAC_ENERGY_LIGHT1, BMP_RAC_ENERGY_LIGHT2, BMP_RAC_ENERGY_LIGHT3, BMP_RAC_ENERGY_LIGHT4, BMP_RAC_ENERGY_LIGHT5, BMP_RAC_ENERGY_LIGHT6};

    if (self->state < 14) {
        self->packet.image = images[self->state / 2];
        self->state += 1;
    } else {
        self->active = 0;
    }
}
/* fzgx:end hud_update_energy_light */

/* fzgx:begin hud_draw_rank */
void hud_draw_rank(int car_index) {
    FontDrawPacket local;
    s32 rank;
    s32 max;

    if (!HUD_SHOWS(camera_get_current_view(), HUD_RANK)) {
        return;
    }
    rank = car_get_rank(car_index) + 1;
    max = game_get_surviving_racer_count();
    if (rank > max) {
        return;
    }
    font_reset();
    font_set_type(FONT_RAC_RANK_NUM);
    font_set_pos(320.0f, 24.0f);
    font_set_align(TEXT_CENTER);
    font_set_viewport_relative(1);
    font_printf("%02d", rank);
    font_reset();
    font_set_type(FONT_RAC_RANK_NUM_S);
    font_set_pos(334.0f, 79.0f);
    font_set_viewport_relative(1);
    font_printf("%02d", max);
    local = sprite_default_packet;
    local.image = BMP_RAC_RANK_NUM_SLASH;
    local.x = 321.0f;
    local.y = 80.0f;
    sprite_draw_in_viewport(&local);
    local = sprite_default_packet;
    local.image = BMP_RAC_ASC_POS;
    local.x = 275.0f;
    local.y = 80.0f;
    sprite_draw_in_viewport(&local);
}
/* fzgx:end hud_draw_rank */

/* fzgx:begin hud_draw_rank_split */
void hud_draw_rank_split(s32 car_index, s32 x, s32 y) {
    FontDrawPacket pkt;
    s32 is_th;
    s32 is_teen;
    s32 last_two_digits;
    s32 n;

    if (HUD_SHOWS(camera_get_current_view(), HUD_RANK)) {
        s32 t = car_get_rank(car_index) + 1;
        u32 suffix_images[4] = {BMP_RAC_ASC_ST, BMP_RAC_ASC_ND, BMP_RAC_ASC_RD, BMP_RAC_ASC_TH};

        font_reset();
        font_set_type(FONT_RAC_RANK_NUM);
        font_set_scale(0.72727275f, 0.73214287f);
        font_set_pos(x, y);
        font_printf("%1d", t);
        pkt = sprite_default_packet;
        is_teen = 0;
        last_two_digits = t % 100;
        if (last_two_digits >= 10 && t % 100 <= 20) {
            is_teen = 1;
        }
        if (is_teen != 0) {
            n = 3;
        } else {
            is_th = 0;
            if (last_two_digits % 10 >= 4 || last_two_digits % 10 == 0) {
                is_th = 1;
            }
            if (is_th != 0) {
                n = 3;
            } else {
                n = last_two_digits % 10 - 1;
            }
        }
        pkt.image = suffix_images[n];
        pkt.x = x + 34;
        pkt.y = y + 29;
        SprToBuf(&pkt);
    }
}
/* fzgx:end hud_draw_rank_split */

/* fzgx:begin hud_draw_rank_ac */
void hud_draw_rank_ac(int car_index, int x, int y) {
    FontDrawPacket local;
    s32 rank;
    s32 max;

    if (!HUD_SHOWS(camera_get_current_view(), HUD_RANK)) {
        return;
    }
    rank = car_get_rank(car_index) + 1;
    font_reset();
    font_set_type(FONT_RAC_RANK_NUM);
    font_set_pos(x, y);
    font_set_scale(0.8181818f, 0.78571427f);
    font_set_spacing(2.0f, 0.0f);
    font_set_viewport_relative(1);
    font_printf("%02d", rank);
    max = game_get_surviving_racer_count();
    font_reset();
    font_set_type(FONT_RAC_RANK_NUM_S);
    font_set_pos(x + 0x5c, y + 0x1a);
    font_set_viewport_relative(1);
    font_printf("%02d", max);
    local = sprite_default_packet;
    local.image = BMP_RAC_RANK_NUM_SLASH;
    local.x = x + 0x4e;
    local.y = y + 0x1a;
    sprite_draw_in_viewport(&local);
    local = sprite_default_packet;
    local.image = BMP_RAC_ASC_POS;
    local.x = x + 0x4e;
    local.y = y + 0xd;
    sprite_draw_in_viewport(&local);
}
/* fzgx:end hud_draw_rank_ac */

/* fzgx:begin hud_draw_machine_stock */
void hud_draw_machine_stock(s32 car_index) {
    FontDrawPacket pat;
    s32 id;
    s32 i;

    id = game_get_machine_stock();
    if (id == -1) {
        return;
    }
    if (!HUD_SHOWS(camera_get_current_view(), HUD_MACHINE_STOCK)) {
        return;
    }
    pat = sprite_default_packet;
    pat.image = BMP_RAC_STOCK_ICON;
    pat.x = 24.0f;
    pat.y = 432.0f;
    sprite_draw_in_viewport(&pat);
    {
        u32 digit_images[10] = {BMP_RAC_TIME_NUM0, BMP_RAC_TIME_NUM1, BMP_RAC_TIME_NUM2, BMP_RAC_TIME_NUM3, BMP_RAC_TIME_NUM4, BMP_RAC_TIME_NUM5, BMP_RAC_TIME_NUM6, BMP_RAC_TIME_NUM7, BMP_RAC_TIME_NUM8, BMP_RAC_TIME_NUM9};

        pat = sprite_default_packet;
        pat.y = 432.0f;
        for (i = 0; i <= 1; i++) {
            pat.image = digit_images[id / (s32)pow(10.0, i) % 10];
            pat.x = 64 - 22 * i;
            sprite_draw_in_viewport(&pat);
            pat.image = BMP_RAC_TIME_NUM_BASE;
            pat.z += 0.01f;
            sprite_draw_in_viewport(&pat);
        }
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
    FontDrawPacket pkt;

    count = car_get_destroy_count(car_index);
    if (!HUD_SHOWS(camera_get_current_view(), HUD_DESTROY_COUNT)) {
        return;
    }
    if (HUD_SHOWS(camera_get_current_view(), HUD_LAP_TIME)) {
        ypos = (y + (150.0f +
                               (22.0f *
                                     CLAMP_LOW_FIRST(game_result_get_lap_list_rows((camera_get_current_view())), 0.0f, 4.0f))));
    } else {
        ypos = y + 0x6c;
    }
    pkt = sprite_default_packet;
    pkt.y = ypos;
    if (count > 30) {
        count = 30;
    }
    if (count / 10 > 0) {
        pkt.image = BMP_RAC_ENEMY_ICON;
        for (i = 0; i < count / 10; i++) {
            pkt.x = 616 - i * 18;
            pkt.flags = SPRITE_TOP_RIGHT;
            sprite_draw_in_viewport(&pkt);
        }
        pkt.y += 23.0f;
    }
    pkt.image = BMP_RAC_ENEMY_ICON_S;
    for (i = 0; i < count % 10; i++) {
        pkt.x = 616 - i * 17;
        pkt.flags = SPRITE_TOP_RIGHT;
        sprite_draw_in_viewport(&pkt);
    }
}
/* fzgx:end hud_draw_destroy_count */

/* fzgx:begin hud_draw_speed */
void hud_draw_speed(int car_index) {
    FontDrawPacket packet;
    s32 speed;

    speed = car_get_speed(car_index);
    if (HUD_SHOWS(camera_get_current_view(), HUD_SPEED)) {
        font_reset();
        font_set_type(FONT_RAC_SPEED_NUM);
        font_set_pos(484.0f, 424.0f);
        font_set_spacing(2.0f, 0.0f);
        font_set_viewport_relative(1U);
        font_printf("%4d", speed);
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ASC_KMH;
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
    if (HUD_SHOWS(camera_get_current_view(), HUD_SPEED)) {
        font_reset();
        font_set_type(FONT_RAC_SPEED_NUM);
        font_set_pos(x, y);
        font_set_scale(0.6666667f, 0.6875f);
        font_set_spacing(1.0f, 0.0f);
        font_printf("%4d", speed);
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ASC_KMH;
        packet.x = x + 0x45;
        packet.y = y + 0xA;
        SprToBuf(&packet);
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
    GameResultView *list;
    HudLapTimeState *entry;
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
    if (HUD_SHOWS(camera_get_current_view(), HUD_LAP_TIME)) {
        list = game_result_get_player_ptr(camera_get_current_view());
        entry = &hud_lap_times[camera_get_current_view()];
        alpha = 1.0f - list->lap_time_timer / 15.0f;
        n = list->laps_done;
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
        sprite.scale_x = 0.7f;
        sprite.scale_y = 0.8f;
        sprite.alpha = 1.0f;
        sprite.lap = -1;
        sprite.color_add = hud_lap_list_add_color;
        sprite.color = hud_lap_list_initial_color;
        if (entry->list_scroll_timer != 0) {
            entry->list_scroll_timer--;
        }
        last = n + skip;
        lap_time = list->lap_times[--last % 8];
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
        sprite.lap = skip;
        for (i = 0; i < n - 1; i++) {
            k = i + skip;
            sprite.time = list->lap_times[k % 8];
            if (i == 0) {
                sprite.scale_y = scale;
            } else {
                sprite.scale_y = 1.0f;
            }
            sprite.scale_y *= shrink;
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
            sprite.lap++;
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
    hud_lap_times[value].list_scroll_timer = 0xf;
}
/* fzgx:end hud_start_lap_list_scroll */

/* fzgx:begin hud_draw_lap_time */
static const GXColor hud_lap_time_add_color = {0, 0, 0, 0};
static const GXColor hud_lap_time_color = {0xFF, 0xFF, 0xFF, 0};

void hud_draw_lap_time(u32 pos_x, u32 pos_y, u32 view) {
    HudLapTimeState *p = &hud_lap_times[view];
    HudLapTimeRow out;
    FontDrawPacket msg;

    if (HUD_SHOWS(camera_get_current_view(), HUD_LAP_TIME)) {
        msg = sprite_default_packet;
        msg.image = BMP_RAC_ASC_LAP;
        msg.x = 560.0f;
        msg.y = (s32)pos_y;
        sprite_draw_in_viewport(&msg);
        msg = sprite_default_packet;
        msg.image = BMP_RAC_ASC_TIME;
        msg.x = 586.0f;
        msg.y = (s32)pos_y;
        sprite_draw_in_viewport(&msg);

        out.x = (s32)pos_x;
        out.y = (s32)(pos_y + 14);
        out.scale_x = 0.7f;
        out.scale_y = 0.8f;
        out.alpha = 1.0f;
        out.lap = -1;
        out.color_add = hud_lap_time_add_color;
        out.color = hud_lap_time_color;
        out.time = p->lap_time;
        if (p->best_lap_time != 0) {
            if ((p->lap_time & 0xFFFFF000) == 0) {
                f32 t = (p->lap_time & 0xFFF) / 1000.0f;
                f32 x = 2.0f * t;

                out.color_add.r = 255.0f * (1.0f - t);
                out.color_add.g = 255.0f * (1.0f - t);
                out.color_add.b = 255.0f * (1.0f - t);
                if (x > 1.0f) {
                    x = 1.0f;
                }
                out.color.a = 255.0f * (1.0f - x);
            }
        }
        hud_draw_lap_time_row(&out);
    }
}
/* fzgx:end hud_draw_lap_time */

/* fzgx:begin hud_draw_lap_time_row */
static inline f32 hud_transparency_to_alpha(u8 a) {
    return 1.0f - a / 255.0f;
}

void hud_draw_lap_time_row(HudLapTimeRow *row) {
    FontDrawPacket packet;
    u32 digit_images[10] = {BMP_RAC_TIME_NUM0, BMP_RAC_TIME_NUM1, BMP_RAC_TIME_NUM2, BMP_RAC_TIME_NUM3, BMP_RAC_TIME_NUM4, BMP_RAC_TIME_NUM5, BMP_RAC_TIME_NUM6, BMP_RAC_TIME_NUM7, BMP_RAC_TIME_NUM8, BMP_RAC_TIME_NUM9};
    f32 advances[12] = {22.0f, 16.0f, 25.0f, 22.0f, 22.0f, 10.0f, 22.0f, 22.0f, 10.0f, 22.0f, 22.0f, 22.0f};
    s32 i;
    s32 lap = row->lap;
    u32 time = row->time;
    s32 first = 0;
    packet = sprite_default_packet;
    packet.x = sprite_to_viewport_x(row->x);
    packet.y = sprite_to_viewport_y(row->y);
    packet.scale_x = row->alpha * row->scale_x * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
    packet.scale_y = row->scale_y * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
    packet.flags = SPRITE_TOP_LEFT;
    packet.alpha = row->alpha;
    packet.color_add = row->color_add;
    if (camera_get_view_count() > 1) {
        if (camera_get_current_view() & 1) packet.x -= 9.0f;
        else packet.x += 5.0f;
    }
    if (lap == -1) first = 3;
    else if (lap < 9) first = 1;
    for (i = 11; i >= first; i--) {
        packet.x -= row->scale_x * (row->alpha * advances[i]) * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
        if (i != 2) {
            packet.color = row->color;
            switch (i) {
            case 0: packet.image = digit_images[((lap + 1) / 10) % 10]; packet.color = (GXColor){0xFF, 0xFF, 0xFF, 0}; break;
            case 1: packet.image = digit_images[(lap + 1) % 10]; packet.color = (GXColor){0xFF, 0xFF, 0xFF, 0}; break;
            case 3: packet.image = digit_images[((time >> 20) & 255) / 10]; break;
            case 4: packet.image = digit_images[((time >> 20) & 255) % 10]; break;
            case 6: packet.image = digit_images[((time >> 12) & 255) / 10]; break;
            case 7: packet.image = digit_images[((time >> 12) & 255) % 10]; break;
            case 9: packet.image = digit_images[(time & 4095) / 100]; break;
            case 10: packet.image = digit_images[((time & 4095) / 10) % 10]; break;
            case 11: packet.image = digit_images[(time & 4095) % 10]; break;
            case 5: packet.image = BMP_RAC_TIME_CHON; break;
            case 8: packet.image = BMP_RAC_TIME_CHON2; break;
            default: packet.image = BMP_RAC_TIME_NUM0; break;
            }
            packet.alpha = row->alpha;
            SprToBuf(&packet);
            if ((s32)packet.image == BMP_RAC_TIME_CHON || (s32)packet.image == BMP_RAC_TIME_CHON2) {
                packet.image = BMP_RAC_TIME_CHON_BASE;
                packet.z += 0.01f;
                packet.color = (GXColor){0xFF, 0xFF, 0xFF, 0};
                packet.alpha = hud_transparency_to_alpha(row->color.a);
                sprite_draw_in_viewport(&packet);
            } else {
                packet.image = BMP_RAC_TIME_NUM_BASE;
                packet.z += 0.01f;
                packet.color = (GXColor){0xFF, 0xFF, 0xFF, 0};
                packet.alpha = hud_transparency_to_alpha(row->color.a);
                sprite_draw_in_viewport(&packet);
            }
        }
    }
}
/* fzgx:end hud_draw_lap_time_row */

/* fzgx:begin hud_draw_race_time */
void hud_draw_race_time(s32 x, s32 y, s32 minutes, s32 seconds, s32 ms) {
    FontDrawPacket packet;
    u32 digit_images[10] = {BMP_RAC_TIME_NUM0, BMP_RAC_TIME_NUM1, BMP_RAC_TIME_NUM2, BMP_RAC_TIME_NUM3, BMP_RAC_TIME_NUM4, BMP_RAC_TIME_NUM5, BMP_RAC_TIME_NUM6, BMP_RAC_TIME_NUM7, BMP_RAC_TIME_NUM8, BMP_RAC_TIME_NUM9};
    s32 view;
    view = camera_get_current_view();
    if (HUD_SHOWS(view, HUD_RACE_TIME)) {
        packet = sprite_default_packet;
        packet.y = (f32)(y + 14);
        packet.image = digit_images[(minutes / 10) % 10];
        packet.x = (f32)x;
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images[minutes % 10];
        packet.x = (f32)(x + 22);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_CHON;
        packet.x = (f32)(x + 44);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_CHON_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images[(seconds / 10) % 10];
        packet.x = (f32)(x + 54);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images[seconds % 10];
        packet.x = (f32)(x + 78);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_CHON2;
        packet.x = (f32)(x + 98);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_CHON_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images[(ms / 100) % 10];
        packet.x = (f32)(x + 108);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images[(ms / 10) % 10];
        packet.x = (f32)(x + 130);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet.image = digit_images[ms % 10];
        packet.x = (f32)(x + 152);
        sprite_draw_in_viewport(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        sprite_draw_in_viewport(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ASC_TIME;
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
void hud_draw_lap_count(s32 x, s32 y, s32 lap, s32 lap_count) {
    s32 i;
    u32 digit_images[10] = {BMP_RAC_TIME_NUM0, BMP_RAC_TIME_NUM1, BMP_RAC_TIME_NUM2, BMP_RAC_TIME_NUM3, BMP_RAC_TIME_NUM4, BMP_RAC_TIME_NUM5, BMP_RAC_TIME_NUM6, BMP_RAC_TIME_NUM7, BMP_RAC_TIME_NUM8, BMP_RAC_TIME_NUM9};
    FontDrawPacket packet;
    s32 v;

    i = camera_get_current_view();
    if (HUD_SHOWS(i, HUD_LAP_COUNT)) {
        if (lap_count < 10) {
            packet = sprite_default_packet;
            v = lap % 10;
            packet.image = digit_images[v];
            packet.x = x;
            packet.y = y;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = BMP_RAC_LAP_SLASH;
            packet.x = x + 22;
            packet.y = y;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            v = lap_count % 10;
            packet.image = digit_images[v];
            packet.x = x + 34;
            packet.y = y;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = BMP_RAC_ASC_LAP;
            packet.x = x + 30;
            packet.y = y + 26;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
        } else {
            packet = sprite_default_packet;
            v = lap / 10;
            packet.image = digit_images[v];
            packet.x = x - 16;
            packet.y = y;
            packet.scale_x *= 0.8f;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            v = lap % 10;
            packet.image = digit_images[v];
            packet.x = x + 1;
            packet.y = y;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = BMP_RAC_LAP_SLASH;
            packet.x = x + 20;
            packet.y = y;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            v = lap_count / 10;
            packet.image = digit_images[v];
            packet.x = x + 31;
            packet.y = y;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            v = lap_count % 10;
            packet.image = digit_images[v];
            packet.x = x + 48;
            packet.y = y;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet.image = BMP_RAC_ASC_LAP;
            packet.x = x + 41;
            packet.y = y + 26;
            packet.scale_x = 1.0f;
            sprite_draw_in_viewport((FontDrawPacket *)(void *)(&packet));
        }
    }
}
/* fzgx:end hud_draw_lap_count */

/* fzgx:begin hud_draw_lap_count_split */
void hud_draw_lap_count_split(s32 car_index, s32 x, s32 y) {
    FontDrawPacket packet;
    u32 digit_images[10] = {BMP_RAC_TIME_NUM0, BMP_RAC_TIME_NUM1, BMP_RAC_TIME_NUM2, BMP_RAC_TIME_NUM3, BMP_RAC_TIME_NUM4, BMP_RAC_TIME_NUM5, BMP_RAC_TIME_NUM6, BMP_RAC_TIME_NUM7, BMP_RAC_TIME_NUM8, BMP_RAC_TIME_NUM9};
    s32 lap_number;
    s32 lap_total;

    lap_number = (car_get_progress(car_index))->lap + 1;
    lap_total = game_get_lap_count();
    if (HUD_SHOWS(camera_get_current_view(), HUD_LAP_COUNT)) {
        if (lap_total < 10) {
            packet = sprite_default_packet;
            packet.image = digit_images[lap_number % 10];
            packet.x = x + 3;
            packet.y = y;
            packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
            packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
            SprToBuf(&packet);
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = BMP_RAC_LAP_SLASH;
            packet.x = x + 0x12;
            packet.y = y;
            packet.scale_x *= 10.0f / bitmap_get_image_width(BMP_RAC_LAP_SLASH);
            packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = digit_images[lap_total % 10];
            packet.x = x + 0x1C;
            packet.y = y;
            packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
            packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
            SprToBuf(&packet);
            packet.image = BMP_RAC_TIME_NUM_BASE;
            packet.z += 0.01f;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            packet.image = BMP_RAC_ASC_LAP;
            packet.x = x + 0x2D;
            packet.y = y + 9;
            SprToBuf(&packet);
            return;
        }
        packet = sprite_default_packet;
        packet.image = digit_images[lap_number / 10];
        packet.x = x - 0x1D;
        packet.y = y;
        packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
        packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet.image = digit_images[lap_number % 10];
        packet.x = x - 0xD;
        packet.y = y;
        SprToBuf(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_RAC_LAP_SLASH;
        packet.x = x + 2;
        packet.y = y;
        packet.scale_x *= 10.0f / bitmap_get_image_width(BMP_RAC_LAP_SLASH);
        packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = digit_images[lap_total / 10];
        packet.x = x + 0xC;
        packet.y = y;
        packet.scale_x *= 16.0f / bitmap_get_image_width(packet.image);
        packet.scale_y *= 20.0f / bitmap_get_image_height(packet.image);
        SprToBuf(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet.image = digit_images[lap_total % 10];
        packet.x = x + 0x1C;
        packet.y = y;
        SprToBuf(&packet);
        packet.image = BMP_RAC_TIME_NUM_BASE;
        packet.z += 0.01f;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_RAC_ASC_LAP;
        packet.x = x + 0x2D;
        packet.y = y + 9;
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
    packet.image = BMP_RAC_PLAYER;
    sprite_set_cell_grid(0, 0, 24, 20, 2, 2);
    packet.x = x;
    packet.y = y;
    packet.z = 10.0f;
    sprite_set_cell(&packet, packet.image, (view % 2), (view / 2));
}
    SprToBuf(&packet);
    packet = sprite_default_packet;
    number_x = x + 12;
    packet.image = BMP_RAC_PLAYER_CIRCLE;
    number_y = y + 10;
    packet.x = number_x;
    packet.y = number_y;
    packet.z = 20.0f;
    packet.flags = SPRITE_CENTER;
    SprToBuf(&packet);
}
/* fzgx:end hud_draw_player_number */

/* fzgx:begin hud_show_reverse_warning */
void hud_show_reverse_warning(int car_index) {
    u32 index;
    CarProgress *actor;
    Sprite *sprite;
    f32 factor;

    index = camera_get_current_view();
    if (!HUD_SHOWS(index, HUD_REVERSE_WARNING)) {
        return;
    }

    actor = car_get_progress(car_index);
    if (actor == 0) {
        return;
    }
    if (actor->is_reverse == 0) {
        return;
    }
    if (actor->reverse_changed == 0) {
        return;
    }

    sprite = sprite_alloc_object();
    if (sprite == 0) {
        return;
    }

    sprite->packet.image = BMP_REVERSE;
    sprite->packet.x = 320.0f;
    sprite->packet.y = 240.0f;
    sprite->packet.z = 999.0f;

    if (camera_get_view_count() == 1) {
        factor = 1.0f;
    } else {
        factor = 0.8f;
    }
    sprite->packet.scale_x *= factor;

    if (camera_get_view_count() == 1) {
        factor = 1.0f;
    } else {
        factor = 0.8f;
    }
    sprite->packet.scale_y *= factor;

    sprite->packet.flags = SPRITE_CENTER;
    {
        GXColor color = {0xFF, 0x88, 0x33, 0xFF};
        sprite->packet.color = color;
    }

    if (camera_get_view_count() == 1 && (s32)sprite_wide_anchor_enabled != 0) {
        u32 value = sprite->packet.flags | 0x8000000;
        sprite->packet.flags = value;
        sprite->packet.wide_anchor_x = (s32)sprite_wide_anchor_x;
    }

    sprite->state = 0;
    sprite->update = hud_update_reverse_warning;
    sprite->car_index = car_index;
    sprite->packet.x = sprite_to_viewport_x(sprite->packet.x);
    sprite->packet.y = sprite_to_viewport_y(sprite->packet.y);
}
/* fzgx:end hud_show_reverse_warning */

/* fzgx:begin hud_update_reverse_warning */
void hud_update_reverse_warning(Sprite *object) {
    s32 state;
    s32 car_index;
    CarProgress *target;

    state = object->state;
    object->state = (state + 1 > 59) ? 0 : ((++state < 0) ? 59 : state);
    if (object->state < 0x1e) {
        object->packet.alpha = 1.0f;
    } else {
        object->packet.alpha = 0.0f;
    }
    if (car_get_restart_timer(object->car_index) != 0) {
        object->packet.alpha = 0.0f;
        object->active = 0;
    }
    if (object->state == 0x1e) {
        car_index = object->car_index;
        target = car_get_progress(car_index);
        if (target != 0) {
            if (target->is_reverse == 0) {
                object->active = 0;
            }
            if ((car_get_flags(car_index) & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE | BODY_FINISHED | BODY_TIME_UP)) != 0) {
                object->active = 0;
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
    if (!(car_get_flags(car_index) & (BODY_ENERGY_OUT | BODY_FINISHED | BODY_TIME_UP))) {
        n = car_get_restart_timer(car_index);
        if (n > 0x14 && n < 0xAA) {
            pkt = sprite_default_packet;
            pkt.image = BMP_RAC_COURSEOUT;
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
                        pkt.flags = SPRITE_LEFT;
                        pkt.x = 320.0f - ((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
                    } else {
                        pkt.flags = SPRITE_RIGHT;
                        pkt.x = 320.0f + ((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
                    }
                } else if (d > 0 && d < 0xA) {
                    pkt.flags = SPRITE_RIGHT;
                    pkt.x = 320.0f + ((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
                } else {
                    pkt.flags = SPRITE_LEFT;
                    pkt.x = 320.0f - ((bitmap_get_image_width(pkt.image) >> 1U) & 0x7FFF);
                }
                pkt.y = (f32)y + (240.0f - ((bitmap_get_image_height(pkt.image) >> 1U) & 0x7FFF));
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


void hud_draw_story_gauges(void) {
    FontDrawPacket count_packet;
    FontDrawPacket speed_packet;
    FontDrawPacket distance_packet;
    s8 total;
    s8 collected;
    s32 shown_count;
    s8 shown;
    f32 left;
    f32 top;
    f32 size;
    s32 value;
    s32 target;
    s32 i;
    f32 scale;
    f32 pointer_y;
    f32 distance_left;
    s32 digit;
    s32 digits_left;
    f32 digit_x;

    value = 0;
    if (hud_story_source.timer != NULL) {
        value = *hud_story_source.timer;
    }
    hud_draw_time_left(value);

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_COUNT)) {
        if (camera_get_view_count() == 1) {
            sprite_set_wide_anchor(0xA0);
        }
        count_packet = sprite_default_packet;
        count_packet.image = BMP_STO_FLAG;
        count_packet.x = 108.0f;
        count_packet.y = 24.0f;
        SprToBuf(&count_packet);

        total = phys_get_obj_count(PHYS_TYPE_FLAG0);
        collected = total - phys_count_remaining_objs(1);
        scale = 1.0f;
        shown_count = collected;
        if (hud_story_source.timer != NULL) {
            value = *hud_story_source.timer;
            if (value > 0) {
                shown_count = collected - 1;
                scale = hud_calc_count_shrink_scale(value, scale);
            }
        }
        shown = shown_count;
        count_packet = sprite_default_packet;
        count_packet.image = BMP_STO_ASC_2;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(shown / 10) * 18, 0, 18, 24);
        count_packet.x = 133.0f;
        count_packet.y = 36.0f;
        count_packet.flags = SPRITE_LEFT;
        if ((s8)(shown / 10) != (s8)(collected / 10)) {
            count_packet.scale_y = scale;
            count_packet.alpha = scale;
        }
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = BMP_STO_ASC_2;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(shown % 10) * 18, 0, 18, 24);
        count_packet.x = 149.0f;
        count_packet.y = 36.0f;
        count_packet.flags = SPRITE_LEFT;
        if ((s8)(shown % 10) != (s8)(collected % 10)) {
            count_packet.scale_y = scale;
            count_packet.alpha = scale;
        }
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = BMP_STO_ASC_2;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(total / 10) * 18, 0, 18, 24);
        count_packet.x = 181.0f;
        count_packet.y = 36.0f;
        count_packet.flags = SPRITE_LEFT;
        count_packet.color = hud_story_total_tens_color;
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = BMP_STO_ASC_2;
        sprite_set_image_rect(&count_packet, count_packet.image, (s8)(total % 10) * 18, 0, 18, 24);
        count_packet.x = 197.0f;
        count_packet.y = 36.0f;
        count_packet.flags = SPRITE_LEFT;
        count_packet.color = hud_story_total_ones_color;
        SprToBuf(&count_packet);

        count_packet = sprite_default_packet;
        count_packet.image = BMP_STO_ASC_SLASH;
        count_packet.x = 168.0f;
        count_packet.y = 26.0f;
        count_packet.color = hud_story_slash_color;
        SprToBuf(&count_packet);
        sprite_clear_wide_anchor();
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_SPEED)) {
        value = 0;
        target = 800;
        if (camera_get_view_count() == 1) {
            sprite_set_wide_anchor(0);
        }
        if (hud_story_source.speed != NULL) {
            value = *hud_story_source.speed;
        }
        if (hud_story_source.speed_target_or_slot != 0) {
            target = hud_story_source.speed_target_or_slot;
        }

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_METER_WAKU;
        speed_packet.x = 30.0f;
        speed_packet.y = 117.0f;
        speed_packet.z -= 0.01f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_SKELETON;
        speed_packet.x = 24.0f;
        speed_packet.y = 432.0f;
        speed_packet.z -= 0.05f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_METER;
        speed_packet.x = 34.0f;
        speed_packet.y = 121.0f;
        speed_packet.z -= 0.02f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_METER_SHINE;
        speed_packet.x = 34.0f;
        speed_packet.y = 121.0f;
        speed_packet.z -= 0.03f;
        speed_packet.scale_y = 40.5f;
        SprToBuf(&speed_packet);

        pointer_y = 430.0f - 309.0f * (value - target) / 300.0f;
        if (pointer_y < 116.0f) {
            pointer_y = 116.0f;
        } else if (pointer_y > 430.0f) {
            pointer_y = 430.0f;
        }

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_ARROW;
        speed_packet.x = 19.0f;
        speed_packet.y = pointer_y - 5.0f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_ARROW;
        speed_packet.x = 49.0f;
        speed_packet.y = pointer_y - 5.0f;
        speed_packet.rotation_z = -0x8000;
        speed_packet.flags = SPRITE_BOTTOM_RIGHT;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_METER_LINE;
        speed_packet.x = 30.0f;
        speed_packet.y = pointer_y;
        speed_packet.z -= 0.04f;
        SprToBuf(&speed_packet);

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_ASC_KMH;
        speed_packet.x = 131.0f;
        speed_packet.y = pointer_y - 4.0f;
        SprToBuf(&speed_packet);

        for (i = 0; (i < 5 && value > 0) || (i == 0 && value <= 0); i++) {
            speed_packet = sprite_default_packet;
            speed_packet.image = BMP_STO_ASC;
            sprite_set_image_rect(&speed_packet, speed_packet.image, (s8)(value % 10) * 20, 0, 20, 20);
            speed_packet.x = 110.0f - 18.0f * i;
            speed_packet.y = pointer_y - 13.0f;
            SprToBuf(&speed_packet);
            value /= 10;
        }

        for (i = 0; i < 3 && target > 0; i++) {
            speed_packet = sprite_default_packet;
            speed_packet.image = BMP_STO_ASC_02;
            sprite_set_image_rect(&speed_packet, speed_packet.image, (s8)(target % 10) * 12, 0, 12, 12);
            speed_packet.x = 83.0f - 12.0f * i;
            speed_packet.y = 439.0f;
            speed_packet.scale_y = 1.5f;
            SprToBuf(&speed_packet);
            target /= 10;
        }

        speed_packet = sprite_default_packet;
        speed_packet.image = BMP_STO_900;
        speed_packet.x = 95.0f;
        speed_packet.y = 445.0f;
        SprToBuf(&speed_packet);
        sprite_clear_wide_anchor();
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_DISTANCE)) {
        distance_left = 0.0f;
        if (camera_get_view_count() == 1) {
            sprite_set_wide_anchor(0xA0);
        }
        if (hud_story_source.race_state != NULL && hud_story_source.progress != NULL) {
            CarProgress *progress = hud_story_source.progress;
            distance_left = progress->course_length * hud_story_source.race_state->lap_count - progress->race_distance;
        }
        left = 105.0f;
        top = 24.0f;
        size = 1.0f;
        if (distance_left < 1000.0f) {
            left = 200.0f;
            top = 128.0f;
            size = 1.5f;
        }
        digits_left = distance_left;

        distance_packet = sprite_default_packet;
        distance_packet.image = BMP_STO_REST;
        distance_packet.x = left;
        distance_packet.y = top;
        distance_packet.scale_x *= size;
        distance_packet.scale_y *= size;
        SprToBuf(&distance_packet);

        distance_packet = sprite_default_packet;
        distance_packet.image = BMP_STO_ASC_M;
        distance_packet.x = left + 130.0f * size;
        distance_packet.y = top + 9.0f * size;
        distance_packet.scale_x *= size;
        distance_packet.scale_y *= size;
        SprToBuf(&distance_packet);

        for (digit = 0; (digit < 5 && digits_left > 0) || (digit == 0 && digits_left <= 0); digit++) {
            distance_packet = sprite_default_packet;
            distance_packet.image = BMP_STO_ASC;
            sprite_set_image_rect(&distance_packet, distance_packet.image, (s8)(digits_left % 10) * 20, 0, 20, 20);
            distance_packet.y = top;
            digit_x = 109.0f - 19.0f * digit;
            distance_packet.x = left + digit_x * size;
            distance_packet.scale_x *= size;
            distance_packet.scale_y *= size;
            SprToBuf(&distance_packet);
            digits_left /= 10;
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
    CarProgress *rec;
#endif
    s32 n;
    s32 sixtieth;
    s32 k;
    s32 j;
    s32 angle;
    u32 i;
    f32 t;
    f32 late;
    f32 glow;
    f32 scale;

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_GET)) {
        f32 time = 0.0f;
        s32 slot = 0;
        f32 xs[2] = {149.0f, 480.0f};
        f32 ys[2] = {36.0f, 36.0f};
        f32 x0;
        f32 y0;
        s32 *timer;
        timer = hud_story_source.timer;
        if (timer != NULL) {
            time = *timer;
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
        packet.image = BMP_STO_GET;
        x0 = xs[slot];
        y0 = ys[slot];
        packet.x = x0 + t * (320.0f - x0);
        packet.y = y0 + t * (240.0f - y0);
        packet.scale_y = packet.scale_x = (32.0f + 112.0f * t) / 144.0f;
        packet.alpha = (t < 0.2f) ? 0.2f : t;
        packet.flags = SPRITE_CENTER;
        SprToBuf(&packet);
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_DANGER)) {
        packet = sprite_default_packet;
        packet.image = BMP_STO_DANGER;
        packet.x = 320.0f;
        packet.y = 240.0f;
        if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_COUNTDOWN)) {
            packet.y -= 44.0f;
        }
        packet.flags = SPRITE_CENTER;
        SprToBuf(&packet);
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_TIME_UP)) {
        packet = sprite_default_packet;
        packet.image = BMP_STO_TIMEUP;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.flags = SPRITE_CENTER;
        SprToBuf(&packet);
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_YOU_LOSE)) {
        font_reset();
        font_set_pos(320.0f, 240.0f);
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
        font_printf("YOU LOSE!");
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_BOMB)) {
        font_reset();
        font_set_pos(320.0f, 240.0f);
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
        font_printf("BOMB!");
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_COUNTDOWN)) {
        n = 0;
        if (hud_story_source.timer != NULL) {
            n = *hud_story_source.timer;
        }
        sixtieth = n % 60;
        packet = sprite_default_packet;
        late = (sixtieth > 30) ? sixtieth - 30 : 0;
        packet.image = BMP_STO_COUNT;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z -= 0.01f;
        packet.flags = SPRITE_CENTER;
        scale = 1.0f + late / 10.0f;
        packet.scale_x = scale;
        packet.scale_y = scale;
        packet.alpha = 1.0f - late / 30.0f;
        sprite_set_image_rect(&packet, packet.image, n / 60 * 60, 0, 60, 52);
        SprToBuf(&packet);
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_CLEAR)) {
        packet2 = sprite_default_packet;
        n = 0;
        if (hud_story_source.timer != NULL) {
            n = *hud_story_source.timer;
        }
        packet2.image = BMP_STO_CLEAR;
        if (n > 105.0) {
            t = (f32)(n - 105.0) / 15.0f;
            packet2.flags = SPRITE_CENTER;
            packet2.x = 320.0f;
            packet2.y = 240.0f;
            packet2.scale_x = packet2.scale_y = 1.0f + 9.0f * t;
            packet2.alpha = 1.0f - t;
            SprToBuf(&packet2);
        } else {
            k = n - 105.0;
            angle = 0x10000 - (k % 60) * 0x444;
            packet2.flags = SPRITE_LEFT;
            packet2.scale_x = 0.0625f;
            for (i = 0, j = 0; i < 16; i++, j += 0x800) {
                glow = 1.0f + mathutil_sin((s16)(angle - j));
                packet2.x = 100.0f + 27.5f * i;
                packet2.y = 240.0f;
                glow = 255.0f * (0.5f * glow);
                packet2.u0 = packet2.scale_x * i;
                packet2.u1 = packet2.scale_x * (i + 1);
                packet2.color_add.r = glow;
                packet2.color_add.g = glow;
                packet2.color_add.b = glow;
                SprToBuf(&packet2);
            }
        }
    }

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_FAILED)) {
        packet3 = sprite_default_packet;
        n = 0;
        if (hud_story_source.timer != NULL) {
            n = *hud_story_source.timer;
        }
        packet3.image = BMP_STO_FAILED;
        if (n > 105.0) {
            t = (f32)(n - 105.0) / 15.0f;
            packet3.flags = SPRITE_CENTER;
            packet3.x = 320.0f;
            packet3.y = 240.0f;
            packet3.scale_x = packet3.scale_y = 1.0f + 9.0f * t;
            packet3.alpha = 1.0f - t;
            SprToBuf(&packet3);
        } else {
            packet3.flags = SPRITE_CENTER;
            packet3.x = 320.0f;
            packet3.y = 240.0f;
            SprToBuf(&packet3);
        }
    }

#if VERSION != VERSION_JPN
    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_CLEAR_TIME)) {
        rec = game_get_goal_record(car_get_own_player_index(), &goal_max_speed, &destroy_count);
        font_reset();
        font_set_type(FONT_ASC_18x18);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_align(TEXT_RIGHT);
        font_set_pos(320.0f, 320.0f);
        font_set_color((GXColor){0xFF, 0xFF, 0, 0});
        font_set_space_scale(0.5f);
        font_set_scale(1.5f, 1.5f);
        font_printf("CLEAR TIME");
        font_reset();
        font_set_type(FONT_ASC_18x18);
        font_set_scale(1.5f, 1.5f);
        font_set_pos(320.0f, 320.0f);
        font_printf("%2d'%02d\"%03d\n", rec->total_time.min, rec->total_time.sec, rec->total_time.ms);
    }
#endif

    if (HUD_SHOWS(camera_get_current_view(), HUD_STORY_ACCEL_ON)) {
        packet = sprite_default_packet;
        packet.image = BMP_STO_ACCELON;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.flags = SPRITE_CENTER;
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

    if (HUD_SHOWS(camera_get_current_view(), HUD_TIME_LEFT)) {
        game_get_race_state(&game_race_state);
        if (game_race_state.flags & RACE_FLAG_TIME_LIMIT) {
            is_low = 0;
            seconds = CLAMP_LOW_FIRST((game_race_state.time_limit_frames + 0x3B) / 60, 0, 0x3E7);
            if (seconds < 0xA) {
                is_low = 1;
            }
            font_reset();
            if (is_low != 0) {
                font_set_color(hud_time_left_low_color);
            }
            font_set_type(FONT_RAC_TIME_AC);
            font_set_align(TEXT_CENTER | TEXT_MIDDLE);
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
            font_set_type(FONT_RAC_TIME_AC_S);
            font_set_align(TEXT_CENTER | TEXT_MIDDLE);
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
            packet.image = BMP_RAC_ASC_TIME;
            packet.x = 262.0f;
            packet.y = 80.0f;
            SprToBuf(&packet);
        }
    }
}
/* fzgx:end hud_draw_time_left */

/* fzgx:begin hud_draw_above_race_time_dummy */
u32 hud_draw_above_race_time_dummy(s32 x, s32 y) {
    u32 bit = HUD_SHOWS(camera_get_current_view(), HUD_ABOVE_RACE_TIME);
    return bit ? 0 : 0;
}
/* fzgx:end hud_draw_above_race_time_dummy */

/* fzgx:begin hud_draw_live_icon */
void hud_draw_live_icon(u32 x, u32 y) {
    f32 icon_x;
    u32 image;
    f32 icon_y;
    FontDrawPacket packet;
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(640);
    packet = sprite_default_packet;
    icon_x = (s32)(x + 304);
    image = BMP_RAC_ICON_LIVE;
    packet.image = image;
    icon_y = (s32)(y - 11);
    packet.x = icon_x;
    packet.y = icon_y;
    packet.z = 7.0f;
    packet.flags = SPRITE_TOP_RIGHT;
    SprToBuf(&packet);
    sprite_restore_wide_anchor();
}
/* fzgx:end hud_draw_live_icon */

/* fzgx:begin hud_draw_course_view_venue */
/* The first parameter is not used here. hud_draw_course_view passes the frame count in r3 (extsh), so it is a parameter. */
void hud_draw_course_view_venue(s16 unused, f32 value) {
    s32 index;
    f64 d;
    FontDrawPacket packet;

    switch (current_background.index) {
    case BACKGROUND_NONE:
        break;
    case BACKGROUND_MUT:
    case BACKGROUND_COM:
    case BACKGROUND_COM_S:
        index = 0;
        break;
    case BACKGROUND_POR:
    case BACKGROUND_POR_S:
        index = 1;
        break;
    case BACKGROUND_BIG:
    case BACKGROUND_BIG_S:
        index = 2;
        break;
    case BACKGROUND_LIG:
    case BACKGROUND_LIG_S:
        index = 3;
        break;
    case BACKGROUND_SAN:
    case BACKGROUND_SAN_S:
        index = 4;
        break;
    case BACKGROUND_FOR:
        index = 5;
        break;
    case BACKGROUND_FIR:
    case BACKGROUND_FIR_S:
        index = 6;
        break;
    case BACKGROUND_CAS:
        index = 7;
        break;
    case BACKGROUND_MET:
        index = 8;
        break;
    case BACKGROUND_TOW:
        index = 9;
        break;
    case BACKGROUND_ELE:
        index = 10;
        break;
    case BACKGROUND_RAI:
        index = 11;
        break;
    }

    packet = sprite_default_packet;
    packet.image = BMP_VIEW_AREA;
    sprite_set_image_rect(&packet, packet.image, 0, (36 * index), bitmap_get_image_width(packet.image), 36);

    d = (232.0f - hud_course_view_venue_x) * 0.04;
    hud_course_view_venue_x += d;
    packet.x = hud_course_view_venue_x;
    packet.y = 188.0f;
    packet.alpha = value;
    packet.z = 1.0f;
    packet.flags = SPRITE_CENTER;
    SprToBuf(&packet);
}

/* the course name eases toward its place. MWCC inlines it in hud_draw_course_view and the link strips this copy (its 210.0f
 * stays here, after hud_draw_course_view_venue's literals) */
static void hud_draw_course_view_course_name(f32 alpha) {
    f64 d;
    s32 course;

    d = (232.0f - hud_course_view_course_name_x) * 0.04;
    hud_course_view_course_name_x += d;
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
    font_set_align(TEXT_CENTER);
    font_enable_flags(SPRITE_TEXT_Z_STEP);
    font_set_scale(0.8333333f, 0.8333333f);
#if VERSION == VERSION_JPN
    font_set_spacing(-2.0f, 0.0f);
#else
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_spacing(-2.0f, 0.0f);
    } else {
        font_enable_flags(FONT_PROPORTIONAL);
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
    packet.image = BMP_COM_GRADATION_CHIP;
    packet.rotation_z = -0x4000;
    packet.y = 1.0f;
    sprite_add_mask(&packet);
    font_set_color(color3);
    font_set_vertex_callback_param(0.0f);
    font_set_alpha(alpha);
#if VERSION != VERSION_JPN
    font_enable_flags(FONT_PROPORTIONAL);
#endif
    font_set_pos(x, y);
    font_set_vertex_callback(sprite_gradient_callback);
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
    if (game_race_state.mode != RACE_MODE_TIME_ATTACK) {
        offset_y = 60;
    }
#if VERSION == VERSION_JPN
    image_offset_x = lap_count >= 10 ? 50 : 0;
#else
    if (main_language == LANGUAGE_JAPANESE) {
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
    packet.image = BMP_VIEW_LAP;
    packet.alpha = alpha;
    packet.flags = SPRITE_CENTER;
    packet.x = 529 - (s16)image_offset_x;
    packet.y = (360 + offset_y);
    packet.z = 3.0f;
    SprToBuf(&packet);
#if VERSION == VERSION_JPN
    text_offset_x = lap_count >= 10 ? 27 : 0;
#else
    if (main_language == LANGUAGE_JAPANESE) {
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
    font_set_type(FONT_VIEW_LAP_NUM);
    font_set_pos((590 - (s16)text_offset_x), ((355 + offset_y)));
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_z(4.0f);
    font_set_alpha(alpha);
    font_printf("%d", lap_count);
}
/* fzgx:end hud_draw_course_view_lap_count */

/* fzgx:begin hud_draw_course_view_record */
static const GXColor hud_course_view_record_color = {0, 0xFF, 0, 0};

/* The first two parameters are not used here. hud_draw_course_view passes them in r3 and r4 (lha), so they are parameters. */
void hud_draw_course_view_record(u32 unused1, s16 unused2, f32 alpha) {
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
    packet.image = BMP_VIEW_ASC_RECORD;
    cell_height = bitmap_get_image_height(0xBB03U) / 3;
    sprite_set_cell_grid(0, 0, bitmap_get_image_width(packet.image), cell_height, 1, 3);
    sprite_set_cell(&packet, packet.image, 0U, 0U);
    packet.alpha = alpha;
    packet.x = 290.0f;
    packet.y = 412.0f;
    packet.z = 2.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = BMP_VIEW_ASC_RECORD;
    row2_cell_height = bitmap_get_image_height(0xBB03U) / 3;
    sprite_set_cell_grid(0, 0, bitmap_get_image_width(packet.image), row2_cell_height, 1, 3);
    sprite_set_cell(&packet, packet.image, 0U, 2U);
    packet.alpha = alpha;
    packet.x = 372.0f;
    packet.y = 412.0f;
    packet.z = 3.0f;
    SprToBuf(&packet);
    font_reset();
    font_set_type(FONT_VIEW_NUM);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_scale(0.75f, 0.75f);
    font_set_pos(452.0f, 409.0f);
    font_set_z(4.0f);
    font_set_alpha(alpha);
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
    AxCourseRecord rec;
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
    best = rec.seconds * 1000 + rec.minutes * 60000 + rec.milliseconds;
    target = ((time >> 12) & 0xFF) * 1000 + ((time >> 20) & 0xFF) * 60000 + (time & 0xFFF);
    if (rec.run_count == 0 || best == 0x7FFFF) {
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
    if (setup.mode == RACE_MODE_TIME_ATTACK) {
        hud_draw_course_view_record(flag, b, alpha);
    }
    sprite_clear_wide_anchor();
}
/* fzgx:end hud_draw_course_view */

/* fzgx:begin hud_init */
void hud_init(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        hud_flags[i] = HUD_RACE_DEFAULT;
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
    f32 fade_level;
    f32 marker_x;
    u32 ghost_index;
    FontDrawPacket packet;
    Vec3 mark_screen_pos;
    Vec3 ghost_screen_pos;
    HudWorldPos *point;
    f32 phase;
    f32 tan_half_fov;
    tan_half_fov = mathutil_tan((s32)(ANGLE_PER_DEGREE * (0.5f * fov)));
    packet = sprite_default_packet;
    packet.image = BMP_RAC_POS_4P;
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
            packet.image = BMP_RAC_POS_4P;
            fade_level = 1.0f - hud_course_map_mark_fade.frames / 60.0f;
            packet.color_add.r = 255.0f * fade_level;
            packet.color_add.g = 255.0f * fade_level;
            packet.color_add.b = 255.0f * fade_level;
            packet.color_add.a = 0;
            packet.z = (sprite_default_packet.z - 0.05f) + (0.01f * (s32)(order % mark_count));
            mathutil_mtxA_project_to_screen(&game_race_state.course_map_marks[i], &mark_screen_pos, tan_half_fov);
            marker_x = x + mark_screen_pos.x;
            packet.flags = SPRITE_CENTER;
            packet.x = marker_x;
            packet.y = y + mark_screen_pos.y;
            if (i == 4) {
                sprite_set_cell(&packet, packet.image, 1, 4);
            } else {
                sprite_set_cell(&packet, packet.image, (i % 2), (i / 2));
            }
            SprToBuf(&packet);
        }
        i++;
    } while (i < 5);
    for (ghost_index = 0; ghost_index < ghost_get_count(); ghost_index++) {
        point = ghost_get_pos(ghost_index);
        if (point) {
            phase = (game_frame_count - ((ghost_index * 60U) >> 1)) % (((ghost_get_count()) * 60U) >> 1);
            phase /= (((u32)ghost_get_count()) * 60U) >> 1;
            phase *= 0.01;
            sprite_set_cell_grid(0, 0, 8, 14, 4, 5);
            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_4P;
            sprite_set_cell(&packet, packet.image, 2, 2);
            packet.z = sprite_default_packet.z - phase;
            mathutil_mtxA_project_to_screen(point, &ghost_screen_pos, tan_half_fov);
            packet.x = (x + ghost_screen_pos.x) - 4.0f;
            packet.y = y + ghost_screen_pos.y;
            packet.flags = SPRITE_CENTER;
            SprToBuf(&packet);
            packet = sprite_default_packet;
            cell_index = ghost_index + 3;
            packet.image = BMP_RAC_POS_4P;
            cell_x = cell_index & 3;
            cell_y = (cell_index >> 2) + 2;
            sprite_set_cell(&packet, packet.image, cell_x, cell_y);
            packet.z = sprite_default_packet.z - phase;
            mathutil_mtxA_project_to_screen(point, &ghost_screen_pos, tan_half_fov);
            packet.x = 4.0f + (x + ghost_screen_pos.x);
            packet.y = y + ghost_screen_pos.y;
            packet.flags = SPRITE_CENTER;
            SprToBuf(&packet);
        }
    }
}
/* fzgx:end hud_draw_course_map_marks */

/* fzgx:begin hud_draw_energy_meter_for_operation */
void hud_draw_energy_meter_for_operation(s32 car_index) {
    hud_draw_energy_meter(car_index);
}
/* fzgx:end hud_draw_energy_meter_for_operation */
