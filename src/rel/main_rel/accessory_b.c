/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way) */
#include "dolphin/gx/GXStruct.h"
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
#include "mathutil_mtxA_translate_y.h"
#include "font.h"

/* accessory_b.c: rear-view danger indicator and overhead name/marker tags (main.rel, one TU) */

typedef struct {
    f32 m[16];
} Mtx44;







#include "game/marker_matrix.h"

typedef struct {
    f32 x, y, z;
} TagPos;

typedef struct {
    u8 next[4];
    void *draw;
    u8 mtx[0x30];
    f32 scale;
    char text[1];
} DisplayData;

extern void C_MTXOrtho(Mtx44 *, f32, f32, f32, f32, f32, f32);
extern s32 camera_get_mode(void);
extern void game_get_race_state(RaceState *);
extern s16 game_get_submode(void);
extern u32 game_get_surviving_racer_count(void);
extern s32 game_get_rival_car_index(void);
extern s32 bitmap_is_loaded(s32);
extern void font_set_color(GXColor value);
extern void sprite_set_wide_anchor(u32);
extern void sprite_save_wide_anchor(void);
extern void sprite_restore_wide_anchor(void);
extern void *ord_tbl_get_entry_for_pos(void *);
extern void ord_tbl_insert_node(void *, void *);
extern void *ord_tbl_alloc_node(u32);
extern void objput_draw_model(void *obj);
extern s16 camera_get_view_car(s32 index);
extern s32 camera_is_view_driving(u8);
extern void *car_get_body(s32);
extern CarProgress *car_get_progress(s32);
extern void car_get_ground_normal(s32, struct Vec3 *);
extern void car_get_pos(s32, Vec3 *);
extern u32 car_get_flags(s32);
extern s8 car_get_count(void);
extern u8 car_get_port(s32 car_index);
extern u8 car_get_rank(s32);
extern f32 car_get_course_gap(u32, s32);
extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern f32 get_perspective_tan(void);
extern f32 get_perspective_inv_tan(void);
extern u8 link_get_player_name(u8, void *);
extern u32 ghost_get_count(void);
extern u8 *ghost_get_label(u32);
extern s32 ghost_is_shown(void);
extern s32 replay_is_playing(void);
extern void mathutil_mtxA_project_to_screen(void *, void *, f32);
extern void gx_cache_set_projection(void *, s32);

#include "game/story_progress.h"

extern s32 mathutil_atan2(f32, f32);
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_rotate_z_s_c(f32, f32);
#include "game/game_main.h"
#include "mathutil_data.h"

void check_reset(void);
void Check(void);
void CheckDisp(void);
void check_draw_overhead_tags(void);
void check_draw_marker_tag(void *mtx, struct Vec3 *normal, u8 *text, void *model, u8 is_view_space, u8 is_rival, u8 is_low, f32 persp_tan);
void check_setup_tag_ortho(void);
void check_draw_tag_text(DisplayData *tag);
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

void Check(void) {
    s16 item;
    u32 i;
    u32 j;
    u32 inner_count;
    u32 outer_count;

    inner_count = car_get_count();
    outer_count = camera_get_view_count();
    for (i = 0; i < outer_count; i++) {
        if ((item = camera_get_view_car(i)) == 0xFFFFFFFF) {
            ((f32 *)&check_behind_dists)[i] = 0.0f;
            ((u32 *)&check_behind_cars)[i] = 0;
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
                            ((f32 *)&check_behind_dists)[i] = value;
                            found = 1;
                            ((u32 *)&check_behind_cars)[i] = j;
                        }
                        if (value > ((f32 *)&check_behind_dists)[i]) {
                            ((u32 *)&check_behind_cars)[i] = j;
                            ((f32 *)&check_behind_dists)[i] = value;
                        }
                    }
                }
            }
            if (!found) {
                ((u32 *)&check_behind_cars)[i] = 0;
                ((f32 *)&check_behind_dists)[i] = 0.0f;
            }
        }
    }
}

#include "mathutil_lc.h"
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

/* The value at x on the line through (x0, y0) and (x1, y1). */
static inline f32 remap(f32 x, f32 x0, f32 y0, f32 x1, f32 y1) {
    return (y0 * x1 - y1 * x0) / (x1 - x0) + x * ((y1 - y0) / (x1 - x0));
}

void CheckDisp(void) {
    s32 player;
    f32 dist;
    u32 target;
    s32 id;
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
    Vec3 v;
    f32 inv;
    f32 y;
    f32 x;
    f32 sx;
    f32 sy;
    f32 m;
    f32 size;
    f32 persp_inv_tan;
    FontDrawPacket packet;
    s8 mode;

    player = camera_get_current_view();
    dist = ((f32 *)&check_behind_dists)[player];
    target = ((u32 *)&check_behind_cars)[player];
    id = camera_get_view_car(player);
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
    if (car_get_flags(id) & 0x10880) {
        return;
    }
    if (car_get_flags(target) & 0x8000880) {
        return;
    }
    count = game_get_surviving_racer_count();
    if ((u8)car_get_rank(id) + 1 >= count) {
        return;
    }
    target_rel_xpos = car_get_progress(target)->rel_xpos;
    {
        CarProgress *car = car_get_progress(id);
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
    psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    if (v.z > -1.0f) {
        v.z = -1.0f;
    }
    inv = -1.0f / v.z;
    sx = inv_aspect * (inv * (v.x * persp_inv_tan));
    sy = inv * (v.y * persp_inv_tan);
    mode = camera_get_mode();
    y = 445.0f;
    switch (mode) {
    case 0:
        x = 320.0f + 20.0f * sx;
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
                f32 t = 320.0f + 90.0f * sx;
                x = (t < 15.0f) ? 15.0f : ((t > 625.0f) ? 625.0f : t);
            }
            y = 225.0f;
            break;
        case 1:
            {
                f32 t = 320.0f + 90.0f * sx;
                x = (t < 15.0f) ? 15.0f : ((t > 625.0f) ? 625.0f : t);
            }
            break;
        }
        break;
    case 2:
        x = 10.0f * sx;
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
                f32 t = 320.0f + 20.0f * sx;
                x = (t < 15.0f) ? 15.0f : ((t > 625.0f) ? 625.0f : t);
            }
            y = 225.0f;
            break;
        case 1:
            {
                f32 t = 160.0f + 10.0f * sx;
                x = (t < 10.0f) ? 10.0f : ((t > 310.0f) ? 310.0f : t);
            }
            scale = 0.5f;
            break;
        case 2:
            {
                f32 t = 480.0f + 10.0f * sx;
                x = (t < 330.0f) ? 330.0f : ((t > 630.0f) ? 630.0f : t);
            }
            scale = 0.5f;
            break;
        }
        break;
    case 4:
        switch (player) {
        case 1:
            {
                f32 t = 320.0f + 20.0f * sx;
                x = (t < 15.0f) ? 15.0f : ((t > 625.0f) ? 625.0f : t);
            }
            y = 225.0f;
            break;
        case 0:
            {
                f32 t = 160.0f + 10.0f * sx;
                x = (t < 10.0f) ? 10.0f : ((t > 310.0f) ? 310.0f : t);
            }
            scale = 0.5f;
            break;
        case 2:
            {
                f32 t = 480.0f + 10.0f * sx;
                x = (t < 330.0f) ? 330.0f : ((t > 630.0f) ? 630.0f : t);
            }
            scale = 0.5f;
            break;
        }
        break;
    case 5:
        switch (player) {
        case 2:
            {
                f32 t = 320.0f + 20.0f * sx;
                x = (t < 15.0f) ? 15.0f : ((t > 625.0f) ? 625.0f : t);
            }
            y = 225.0f;
            break;
        case 0:
            {
                f32 t = 160.0f + 10.0f * sx;
                x = (t < 10.0f) ? 10.0f : ((t > 310.0f) ? 310.0f : t);
            }
            scale = 0.5f;
            break;
        case 1:
            {
                f32 t = 480.0f + 10.0f * sx;
                x = (t < 330.0f) ? 330.0f : ((t > 630.0f) ? 630.0f : t);
            }
            scale = 0.5f;
            break;
        }
        break;
    case 6:
    case 8:
        x = 20.0f * sx;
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
    m = (PPC_FABS(sx) > PPC_FABS(sy)) ? PPC_FABS(sx) : PPC_FABS(sy);
    if (m > 0.8f) {
        f32 k = 0.8f / m;
        v.x *= k;
        v.y *= k;
        angle = mathutil_atan2(v.y - 0.2f * k, v.x) + 0x4000;
    } else {
        angle = mathutil_atan2(v.y - 0.2f * m, v.x) + 0x4000;
    }
    packet = sprite_default_packet;
    if (bitmap_is_loaded(0x94)) {
        packet.image = VERSION_SELECT(0x944F, 0x944F, 0x944E);
    } else if (bitmap_is_loaded(0x97)) {
        packet.image = VERSION_SELECT(0x9732, 0x9732, 0x9731);
    }
    if ((s32)packet.image != 0) {
        static const GXColor color = {0xFF, 0x88, 0x33, 0x88};
        size = CLAMP(remap(-dist, 4.8f, 1.0f, 100.0f, 0.0f), 0.5f, 1.0f);
        size *= scale;
        packet.x = x;
        packet.y = y;
        packet.z = 1.0f;
        packet.rotation_z = angle / 2;
        packet.scale_x *= size;
        packet.scale_y *= size;
        packet.color = color;
        packet.flags = 10;
        SprToBuf(&packet);
    }
}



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
 u8 player_name[0x18];
 RaceState race;
 u8 *progress;
 s32 rival_car;
 s32 mode = 1;
 CarBody *o;
 f32 val;
 s32 idx;
 u8 is_rival;
 u32 j;
 u8 *label;
 if (mode_current != 2 && mode_current != 9) return;
 if (game_get_submode() != 41) {
 switch (game_get_submode()) {
 case 40: break;
 /* no tags outside submodes 40 and 41 */
 default: goto end;
 }
 }
 {
 if (replay_is_playing() != 0) return;
 game_get_race_state(&race);
 val=get_perspective_tan();
 rival_car=game_get_rival_car_index();
 if (mode_current == 9) mode=story_progress.show_rank_tags;
 for(i=0;i<race.racer_count;i++) {
 o=(CarBody *)car_get_body(i);
 if(o->flags & 0x8000880) continue;
 progress=(u8 *)o->progress;
 if(o->camera_slot != -1 && camera_get_current_view() == o->camera_slot) continue;
 idx=check_get_car_with_port(i);
 is_rival=(i==rival_car);
 if(mode==0 || progress[0x115]>=3) {
 if(idx==-1 && !is_rival) continue;
 }
 if(o->flags & 0x10000) continue;
 car_get_ground_normal(i,&ground_normal);
 if(idx!=-1) {
 if(((0)[check_show_tag_text]) != 0) {
 if(link_get_player_name(idx,player_name)!=0) {
 check_draw_marker_tag(o->mtx,(void *)&ground_normal,(void *)player_name,(void *)0,0,is_rival,0,val);
 continue;
 }
 }
 check_draw_marker_tag(o->mtx,(void *)&ground_normal,(void *)0,effect_models->entries[port_tag_models[idx]].model,0,is_rival,0,val);
 continue;
 }
 if(mode!=0) {
 u8 lvl=progress[0x115];
 if(lvl<3) {
 check_draw_marker_tag(o->mtx,(void *)&ground_normal,(void *)0,effect_models->entries[rank_tag_models[lvl]].model,0,is_rival,0,val);
 continue;
 }
 }
 if(!is_rival) continue;
 check_draw_marker_tag(o->mtx,(void *)&ground_normal,(void *)0,(void *)0,0,is_rival,0,val);
 }
 if(ghost_is_shown()!=0) {
 if(mode_current==9 && story_progress.rival_car==-2) {
 ghost_up.x=0.0f; ghost_up.y=1.0f; ghost_up.z=0.0f;
 check_draw_marker_tag((void *)ghost_draw_mtxs,(void *)&ghost_up,(void *)0,(void *)0,1,1,0,val);
 return;
 }
 }
 if(ghost_is_shown()!=0) {
 up.x=0.0f; up.y=1.0f; up.z=0.0f;
 if(fade_is_active()==0) {
 for(j=0;j<ghost_get_count();j++) {
 label=ghost_get_label(j);
 if(main_language!=5 && strstr((char *)label,"\x8A\x4A\x94\xAD\x8E\xD2")!=0) label=(u8 *)staff_ghost;
 check_draw_marker_tag((void *)&ghost_draw_mtxs[j],(void *)&up,(void *)label,(void *)0,1,0,0,val);
 }
 }
 }
 }
end:
 return;
}


void check_draw_marker_tag(void *mtx, struct Vec3 *normal, u8 *text, void *model,
                 u8 is_view_space, u8 is_rival, u8 is_low, f32 persp_tan) {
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
    if (PPC_FABSF(normal->x) > 0.00009999999747378752 ||
        PPC_FABSF(normal->y) > 0.00009999999747378752) {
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
    objput_draw_model(effect_models->entries[EFFECT_MODEL_7].model);
    if (is_rival) {
        mathutil_mtxA_translate_xyz(0.0f, 1.0f, 0.0f);
        mathutil_mtxA_set_3x3_identity();
        mathutil_mtxA_scale_uniform(model_scale);
        mathutil_mtxA_scale_uniform(distance_scale);
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model(effect_models->entries[EFFECT_MODEL_9].model);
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
    u32 origin[3] = {0, 0, 0};
    DisplayData *data = (DisplayData *)model;
            mathutil_mtxA_to_mtx(data->mtx);
            data->scale = 1.0f / distance_scale;
            data->draw = (void *)check_draw_tag_text;
            strcpy(data->text, (const char *)text);
            ord_tbl_insert_node(ord_tbl_get_entry_for_pos(origin), data);
}
        }
    } else {
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model(model);
    }
}




void check_setup_tag_ortho(void) {
    Mtx44 out;

    C_MTXOrtho(&out, 0.0f, 480.0f, 0.0f, 640.0f, 0.1f, 90000.0f);
    gx_cache_set_projection(&out, 1);
    gx_cache_set_z_mode(1, 3, 1);
}





void check_draw_tag_text(DisplayData *tag)
{
    f32 z;
    f32 scale;
    f32 depth;
    f32 size;
    TagPos vec;
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(0x140);
    scale = get_perspective_tan();
    mathutil_mtxA_from_mtx(tag->mtx);
    font_reset();
    font_set_type(5);
    if (strcmp((void *)tag->text, (void *)("STAFF")) == 0) {
        GXColor color = {0xFF, 0xFF, 0x10, 0xFF};
        font_set_color(color);
    }
    z = mathutilData->mtxA[2][3];
    depth = -90000.1 - 9000.0 / z;
    psvec_set(&vec, z, mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    font_set_z(-depth);
    mathutil_mtxA_project_to_screen(&vec, (void *)&vec, scale);
    font_set_pos(vec.x, vec.y);
    font_set_vertex_callback((FontVertexCallback)check_setup_tag_ortho);
    font_enable_shadow();
    font_set_align(0x11);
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


#undef CLAMP

s8 check_get_car_with_port(s8 car_index) {
    if ((s8)car_get_port(car_index) == -1) {
        return -1;
    }
    return car_index;
}
