/* Debug checks drawn during a race (Check, CheckDisp) and name tags. */
#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/main_rel/car_flags.h"
#include "game/image_id.h"
#include "rel/main_rel/ghost_api.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/camera_api.h"
#include "game/mtx34.h"
#include "dol/mathutil_angle.h"
#include "rel/main_rel/replay_api.h"
#include "dol/mtx.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/bg_lig_api.h"
#include "font_color.h"
#include "game/main_rel/live_camera_types.h"
#include "rel/main_rel/perspective.h"
#include "minmax.h"
#include "rel/main_rel/ord_tbl_api.h"
#include "dolphin/gx/GXStruct.h"
#include "game/mode.h"
#include "game/main_rel/car_types.h"
#include "types.h"
#include "game/scene_models.h"
#include "rel/main_rel/camera_view.h"
#include "rel/main_rel/heap.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "psvec.h"
#include "mathutil.h"
#include "font.h"
#include "game/language.h"

/* accessory_b.c: rear-view danger indicator and overhead name/marker tags (main.rel, one TU) */

#include "game/marker_matrix.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/sprite_api.h"
#include "rel/main_rel/objput_api.h"

typedef struct {
    OrdTblNode node;
    Mtx mtx;
    f32 scale;
    char text[1];
} DisplayData;

extern CarBody *car_get_body(int index);
extern CarProgress *car_get_progress(s32 index);
extern void car_get_ground_normal(int index, Vec3 *out);
extern u32 car_get_flags(int index);
extern s8 car_get_count(void);
extern u8 car_get_port(int index);
extern u8 car_get_rank(s32);
extern f32 car_get_course_gap(u32, s32);

#include "game/story_progress.h"

#include "game/game_main.h"
#include "mathutil_data.h"
#include "mathutil_lc.h"

void check_reset(void);
void Check(void *context);
void CheckDisp(void *context);
void check_draw_overhead_tags(void);
void check_draw_marker_tag(
    void *mtx, struct Vec3 *normal, char *text, void *model, u8 is_view_space, u8 is_rival, u8 is_low, f32 persp_tan);
void check_setup_tag_ortho(const FontDrawPacket *packet, FontVertex *vertices);
void check_draw_tag_text(OrdTblNode *node);
s8 check_get_car_with_port(s8 car_index);

u32 check_behind_cars[4];
f32 check_behind_dists[4];
u8 check_show_tag_text[32];

void check_reset(void) {
    check_behind_cars[0] = 0;
    check_behind_dists[0] = 0.0f;
    check_behind_cars[1] = 0;
    check_behind_dists[1] = 0.0f;
    check_behind_cars[2] = 0;
    check_behind_dists[2] = 0.0f;
    check_behind_cars[3] = 0;
    check_behind_dists[3] = 0.0f;
    check_show_tag_text[0] = 0;
}

void Check(void *context) {
    s16 item;
    u32 i;
    u32 j;
    u32 inner_count;
    u32 outer_count;

    inner_count = car_get_count();
    outer_count = camera_get_view_count();
    for (i = 0; i < outer_count; i++) {
        if ((item = camera_get_view_car(i)) == 0xFFFFFFFF) {
            check_behind_dists[i] = 0.0f;
            check_behind_cars[i] = 0;
        } else {
            int found;
            f32 limit;

            found = 0;
            limit = -4.8f;
            for (j = 0; j < inner_count; j++) {
                if (item != j) {
                    f32 value = car_get_course_gap(item, j);
                    if (!(value > limit)) {
                        if (!found) {
                            check_behind_dists[i] = value;
                            found = 1;
                            check_behind_cars[i] = j;
                        }
                        if (value > check_behind_dists[i]) {
                            check_behind_cars[i] = j;
                            check_behind_dists[i] = value;
                        }
                    }
                }
            }
            if (!found) {
                check_behind_cars[i] = 0;
                check_behind_dists[i] = 0.0f;
            }
        }
    }
}

/* The value at x on the line through (x0, y0) and (x1, y1). */
static inline f32 remap(f32 x, f32 x0, f32 y0, f32 x1, f32 y1) {
    return (y0 * x1 - y1 * x0) / (x1 - x0) + x * ((y1 - y0) / (x1 - x0));
}

/* Draws the CHECK mark below the viewed machine when another one is close behind it, and then the name tags above
 * the other machines. */
void CheckDisp(void *context) {
    s32 player;
    f32 dist;
    u32 target;
    s32 car_index;
    s16 angle;
    s32 count;
    f32 rel_xpos_diff;
    f32 target_rel_xpos;
    s16 tilt;
    f32 scale;
    f32 aspect_ratio;
    f32 dummy;
    f32 inv_aspect;
    Vec3 pos;
    Vec3 view_pos;
    f32 inv;
    f32 y;
    f32 x;
    f32 screen_x;
    f32 screen_y;
    f32 largest;
    f32 size;
    f32 persp_inv_tan;
    FontDrawPacket packet;
    s8 mode;

    player = camera_get_current_view();
    dist = check_behind_dists[player];
    target = check_behind_cars[player];
    car_index = camera_get_view_car(player);
    if (camera_is_view_driving(player) == 0) {
        return;
    }
    check_draw_overhead_tags();
    if (dist < -100.0f) {
        return;
    }
    if (0.0f == dist) {
        return;
    }
    if (car_get_flags(car_index) & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE | BODY_FINISHED)) {
        return;
    }
    if (car_get_flags(target) & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE | BODY_RETIRED)) {
        return;
    }
    count = game_get_surviving_racer_count();
    if (car_get_rank(car_index) + 1 >= count) {
        return;
    }
    target_rel_xpos = car_get_progress(target)->rel_xpos;
    {
        CarProgress *car = car_get_progress(car_index);
        rel_xpos_diff = target_rel_xpos - car->rel_xpos;
        tilt = car->yaw_on_road;
    }
    scale = 1.0f;
    if (rel_xpos_diff > 40.0f) {
        return;
    }
    if (rel_xpos_diff < -40.0f) {
        return;
    }
    if (tilt > 0x3000) {
        return;
    }
    if (tilt < -0x3000) {
        return;
    }
    get_perspective(&dummy, &aspect_ratio, &dummy, &dummy);
    persp_inv_tan = get_perspective_inv_tan();
    inv_aspect = 1.0f / aspect_ratio;
    car_get_pos(target, &pos);
    mathutil_mtxA_from_mtxB_translate(&pos);
    mathutil_mtxA_set_3x3_identity();
    mathutil_mtxA_translate_y_at(&mathutilData->mtxA[0][0], 0.2f);
    psvec_set(&view_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    if (view_pos.z > -1.0f) {
        view_pos.z = -1.0f;
    }
    inv = -1.0f / view_pos.z;
    screen_x = inv_aspect * (inv * (view_pos.x * persp_inv_tan));
    screen_y = inv * (view_pos.y * persp_inv_tan);
    mode = camera_get_mode();
    y = 445.0f;
    switch (mode) {
    case 0:
        x = 320.0f + 20.0f * screen_x;
        if (x < 15.0f) {
            x = 15.0f;
        } else if (x > 625.0f) {
            x = 625.0f;
        }
        break;
    case 1:
        switch (player) {
        case 0:
            {
                f32 t = 320.0f + 90.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 15.0f, 625.0f);
            }
            y = 225.0f;
            break;
        case 1:
            {
                f32 t = 320.0f + 90.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 15.0f, 625.0f);
            }
            break;
        }
        break;
    case 2:
        x = 10.0f * screen_x;
        switch (player) {
        case 0:
            x += 160.0f;
            if (x < 18.0f) {
                x = 18.0f;
            } else if (x > 302.0f) {
                x = 302.0f;
            }
            break;
        case 1:
            x += 480.0f;
            if (x < 338.0f) {
                x = 338.0f;
            } else if (x > 622.0f) {
                x = 622.0f;
            }
            break;
        }
        break;
    case 3:
        switch (player) {
        case 0:
            {
                f32 t = 320.0f + 20.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 15.0f, 625.0f);
            }
            y = 225.0f;
            break;
        case 1:
            {
                f32 t = 160.0f + 10.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 10.0f, 310.0f);
            }
            scale = 0.5f;
            break;
        case 2:
            {
                f32 t = 480.0f + 10.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 330.0f, 630.0f);
            }
            scale = 0.5f;
            break;
        }
        break;
    case 4:
        switch (player) {
        case 1:
            {
                f32 t = 320.0f + 20.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 15.0f, 625.0f);
            }
            y = 225.0f;
            break;
        case 0:
            {
                f32 t = 160.0f + 10.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 10.0f, 310.0f);
            }
            scale = 0.5f;
            break;
        case 2:
            {
                f32 t = 480.0f + 10.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 330.0f, 630.0f);
            }
            scale = 0.5f;
            break;
        }
        break;
    case 5:
        switch (player) {
        case 2:
            {
                f32 t = 320.0f + 20.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 15.0f, 625.0f);
            }
            y = 225.0f;
            break;
        case 0:
            {
                f32 t = 160.0f + 10.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 10.0f, 310.0f);
            }
            scale = 0.5f;
            break;
        case 1:
            {
                f32 t = 480.0f + 10.0f * screen_x;
                x = CLAMP_LOW_FIRST(t, 330.0f, 630.0f);
            }
            scale = 0.5f;
            break;
        }
        break;
    case 6:
    case 8:
        x = 20.0f * screen_x;
        scale = 0.5f;
        switch (player) {
        case 0:
            x += 160.0f;
            if (x < 10.0f) {
                x = 10.0f;
            } else if (x > 310.0f) {
                x = 310.0f;
            }
            y = 225.0f;
            break;
        case 1:
            x += 480.0f;
            if (x < 330.0f) {
                x = 330.0f;
            } else if (x > 630.0f) {
                x = 630.0f;
            }
            y = 225.0f;
            break;
        case 2:
            x += 160.0f;
            if (x < 10.0f) {
                x = 10.0f;
            } else if (x > 310.0f) {
                x = 310.0f;
            }
            break;
        case 3:
            x += 480.0f;
            if (x < 330.0f) {
                x = 330.0f;
            } else if (x > 630.0f) {
                x = 630.0f;
            }
            break;
        }
        break;
    }
    largest = MAX(PPC_FABS(screen_x), PPC_FABS(screen_y));
    if (largest > 0.8f) {
        f32 k = 0.8f / largest;
        view_pos.x *= k;
        view_pos.y *= k;
        angle = mathutil_atan2(view_pos.y - 0.2f * k, view_pos.x) + 0x4000;
    } else {
        angle = mathutil_atan2(view_pos.y - 0.2f * largest, view_pos.x) + 0x4000;
    }
    packet = sprite_default_packet;
    if (bitmap_is_loaded(IMAGE_GROUP_RAC)) {
        packet.image = BMP_RAC_CHECK;
    } else if (bitmap_is_loaded(IMAGE_GROUP_RES)) {
        packet.image = BMP_RES_CHECK;
    }
    if ((s32)packet.image != 0) {
        static const GXColor color = {0xFF, 0x88, 0x33, 0x88};
        size = CLAMP_LOW_FIRST(remap(-dist, 4.8f, 1.0f, 100.0f, 0.0f), 0.5f, 1.0f);
        size *= scale;
        packet.x = x;
        packet.y = y;
        packet.z = 1.0f;
        packet.rotation_z = angle / 2;
        packet.scale_x *= size;
        packet.scale_y *= size;
        packet.color = color;
        packet.flags = SPRITE_CENTER;
        SprToBuf(&packet);
    }
}

/* Draws the tags above machines that suit the mode: players, the rival, linked players' names and ghosts. */
void check_draw_overhead_tags(void) {
    s32 i;
#if VERSION == VERSION_JPN
    u32 rank_tag_models[3] = {0x2F, 0x30, 0x31};
    u32 port_tag_models[4] = {0x33, 0x34, 0x35, 0x36};
#else
    u32 rank_tag_models[3] = {1, 2, 5};
    u32 port_tag_models[4] = {0, 3, 4, 6};
#endif
    static const char staff_ghost[] = "Staff\nGhost";
    struct Vec3 ground_normal;
    struct Vec3 ghost_up;
    struct Vec3 up;
    char player_name[0x18];
    RaceState race;
    CarProgress *progress;
    s32 rival_car;
    s32 mode = 1;
    CarBody *body;
    f32 val;
    s32 idx;
    u8 is_rival;
    u32 j;
    char *label;
    if (mode_current != MD_GAME && mode_current != MD_STORY)
        return;
    if (game_get_submode() != SMD_GAME_RACE) {
        switch (game_get_submode()) {
        case SMD_GAME_RACE_START:
            break;
        default:
            return;
        }
    }
    {
        if (replay_is_playing() != 0)
            return;
        game_get_race_state(&race);
        val = get_perspective_tan();
        rival_car = game_get_rival_car_index();
        if (mode_current == MD_STORY)
            mode = story_progress.show_rank_tags;
        for (i = 0; i < race.racer_count; i++) {
            body = car_get_body(i);
            if (body->flags & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE | BODY_RETIRED))
                continue;
            progress = body->progress;
            if (body->camera_slot != -1 && camera_get_current_view() == body->camera_slot)
                continue;
            idx = check_get_car_with_port(i);
            is_rival = i == rival_car;
            if (mode == 0 || progress->rank >= 3) {
                if (idx == -1 && !is_rival)
                    continue;
            }
            if (body->flags & BODY_FINISHED)
                continue;
            car_get_ground_normal(i, &ground_normal);
            if (idx != -1) {
                if (check_show_tag_text[0] != 0) {
                    if (link_get_player_name(idx, player_name) != 0) {
                        check_draw_marker_tag(body->mtx, &ground_normal, player_name, 0, 0, is_rival, 0, val);
                        continue;
                    }
                }
                check_draw_marker_tag(body->mtx, &ground_normal, 0, effect_models->entries[port_tag_models[idx]].model, 0,
                                      is_rival, 0, val);
                continue;
            }
            if (mode != 0) {
                u8 lvl = progress->rank;
                if (lvl < 3) {
                    check_draw_marker_tag(body->mtx, &ground_normal, 0, effect_models->entries[rank_tag_models[lvl]].model,
                                          0, is_rival, 0, val);
                    continue;
                }
            }
            if (!is_rival)
                continue;
            check_draw_marker_tag(body->mtx, &ground_normal, 0, 0, 0, is_rival, 0, val);
        }
        if (ghost_is_shown() != 0) {
            if (mode_current == MD_STORY && story_progress.rival_car == -2) {
                ghost_up.x = 0.0f;
                ghost_up.y = 1.0f;
                ghost_up.z = 0.0f;
                check_draw_marker_tag(ghost_draw_mtxs, &ghost_up, 0, 0, 1, 1, 0, val);
                return;
            }
        }
        if (ghost_is_shown() != 0) {
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
            if (fade_is_active() == 0) {
                for (j = 0; j < ghost_get_count(); j++) {
                    label = ghost_get_label(j);
                    if (main_language != LANGUAGE_JAPANESE && strstr(label, "\x8A\x4A\x94\xAD\x8E\xD2") != 0)
                        label = (char *)staff_ghost;
                    check_draw_marker_tag(&ghost_draw_mtxs[j], &up, label, 0, 1, 0, 0, val);
                }
            }
        }
    }
    return;
}

void check_draw_marker_tag(
    void *mtx, struct Vec3 *normal, char *text, void *model, u8 is_view_space, u8 is_rival, u8 is_low, f32 persp_tan) {
    f32 model_scale;
    f32 distance_scale;
    f32 d;

    if (text != 0) {
        model_scale = 0.25f;
    } else {
        model_scale = 2.0f;
    }
    if (is_low) {
        model_scale = 0.25f;
    }
    distance_scale = 2.0f * model_scale;
    if (!is_view_space) {
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_tf_vec(normal, normal);
        mathutil_mtxA_mult_right(mtx);
    } else {
        mathutil_mtxA_from_mtx(mtx);
    }
    mathutil_mtxA_set_3x3_identity();
    if (PPC_FABSF(normal->x) > 9.999999747378752e-5 ||
        PPC_FABSF(normal->y) > 9.999999747378752e-5) {
        normal->z = 0.0f;
        mathutil_vec_normalize_len(normal);
        mathutil_mtxA_rotate_z_s_c(-normal->x, normal->y);
    }
    mathutil_mtxA_translate_xyz(0.0f, 1.5f, 0.0f);
    mathutil_mtxA_scale_uniform(model_scale);
    d = -av_system_mathutil_data->mtxA[2][3];
    d *= persp_tan;
    {
        f32 q = 240.0f / d;
        if ((q * distance_scale) < 32.0f) {
            distance_scale = d * (32.0f / distance_scale / 240.0f);
        } else if ((q * distance_scale) > 128.0f) {
            distance_scale = d * (128.0f / distance_scale / 240.0f);
        } else {
            distance_scale = 1.0f;
        }
    }
    mathutil_mtxA_scale_uniform(distance_scale);
    if (is_low) {
        mathutil_mtxA_translate_xyz(0.0f, -4.0f, 0.0f);
    }
    mathutil_mtxA_translate_xyz(0.0f, 1.0f, 0.0f);
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model(effect_models->entries[EFFECT_MODEL_ARROW].model);
    if (is_rival) {
        mathutil_mtxA_translate_xyz(0.0f, 1.0f, 0.0f);
        mathutil_mtxA_set_3x3_identity();
        mathutil_mtxA_scale_uniform(model_scale);
        mathutil_mtxA_scale_uniform(distance_scale);
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model(effect_models->entries[EFFECT_MODEL_COM2].model);
        mathutil_mtxA_translate_xyz(0.0f, 0.4f, 0.0f);
        if (model == 0) {
            return;
        }
    }
    mathutil_mtxA_translate_xyz(0.0f, 1.0f, 0.0f);
    mathutil_mtxA_set_3x3_identity();
    mathutil_mtxA_scale_uniform(model_scale);
    mathutil_mtxA_scale_uniform(distance_scale);
    if (text != 0) {
        text[0x10] = 0;
        model = ord_tbl_alloc_node(0x50);
        if (model != 0) {
            {
                Vec3 origin = {0.0f, 0.0f, 0.0f};
                DisplayData *data = model;
                mathutil_mtxA_to_mtx(data->mtx);
                data->scale = 1.0f / distance_scale;
                data->node.drawFunc = check_draw_tag_text;
                strcpy(data->text, (const char *)text);
                ord_tbl_insert_node(ord_tbl_get_entry_for_pos(&origin), &data->node);
            }
        }
    } else {
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model(model);
    }
}

void check_setup_tag_ortho(const FontDrawPacket *packet, FontVertex *vertices) {
    Mtx44 out;

    C_MTXOrtho(out, 0.0f, 480.0f, 0.0f, 640.0f, 0.1f, 90000.0f);
    gx_cache_set_projection(out, GX_ORTHOGRAPHIC);
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
}

void check_draw_tag_text(OrdTblNode *node)
{
    DisplayData *tag = (DisplayData *)node;
    f32 z;
    f32 scale;
    f32 depth;
    f32 size;
    Vec3 vec;
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(0x140);
    scale = get_perspective_tan();
    mathutil_mtxA_from_mtx(tag->mtx);
    font_reset();
    font_set_type(FONT_ASC_18x18);
    if (strcmp(tag->text, "STAFF") == 0) {
        GXColor color = {0xFF, 0xFF, 0x10, 0xFF};
        font_set_color(color);
    }
    z = mathutilData->mtxA[2][3];
    depth = -90000.1 - 9000.0 / z;
    psvec_set(&vec, z, mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    font_set_z(-depth);
    mathutil_mtxA_project_to_screen(&vec, &vec, scale);
    font_set_pos(vec.x, vec.y);
    font_set_vertex_callback(check_setup_tag_ortho);
    font_enable_shadow();
    font_set_align(TEXT_CENTER | TEXT_BOTTOM);
    if (tag->scale < 0.5f) {
        tag->scale = 0.5f;
    }
    font_set_alpha(0.8f);
    size = 2.0f * tag->scale;
    font_set_scale(size, size);
    font_set_spacing(0.0f, 0.0f);
    font_print(tag->text);
    sprite_restore_wide_anchor();
}

s8 check_get_car_with_port(s8 car_index) {
    if ((s8)car_get_port(car_index) == -1) {
        return -1;
    }
    return car_index;
}
