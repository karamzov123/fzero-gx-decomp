#ifndef GAME_MAIN_REL_COURSE_WORK_H
#define GAME_MAIN_REL_COURSE_WORK_H

#include "types.h"
#include "layout_check.h"
#include "game/course_data.h"
#include "game/spot_light.h"
#include "game/fog_channel.h"
#include "game/course_data.h"
#include "game/motes.h"
#include "game/main_rel/rain.h"

/* The work memory behind current_background.unk_3C. Every course lays it out its own way; the course is the one whose
 * handlers run (the table in background.c, named by its "bg_*" strings). */

/* bg_lig's lightning: up to five flashes one after another, then a pause. */
typedef struct LightningWork {
    f32 brightness;
    s32 index;
    s32 count;
    f32 strengths[5];
    s32 delays[5];
    s32 pause; /* frames until the next series */
    s32 timer; /* frames until the next flash */
} LightningWork;

typedef struct BgLigCloud {
    Vec3 pos;
    Vec3 vel;
    Vec3 scale;
    f32 value;
    s16 phase;
    s16 step;
    s16 count;
} BgLigCloud;

/* bg_lig's rain on the ground: a noise texture that bends an animated 16x16 dot texture (bg_lig_init_rain_road_textures draws both). */
typedef struct RainRippleFrame {
    u8 pixels[0x100];
    u32 tex_obj[8];
} RainRippleFrame;

typedef struct RainRippleWork {
    u32 noise_tex_obj[8];
    u8 noise[0x200];
    RainRippleFrame frames[4][8]; /* by density and time */
    f32 offset_s;
    f32 offset_t;
    s16 densities[4];
    s16 levels[4]; /* density for each view, -1 for none */
    s16 scale_s;
    s16 scale_t;
} RainRippleWork;

/* bg_lig (mdlload.c, bg_lig.c) */
typedef struct BgLigWork {
    f32 view_distance[4]; /* squared distance from the camera to its target, at most 30 */
    u8 pad_0010[0x10];
    RainWork rain;
    u8 pad_C02C[0x14];
    LightningWork lightning;
    BgLigCloud sparks[4];
    u8 pad_C13C[0x4];
    RainRippleWork ripples;
    u8 pad_E77C[0x4];
    FogChannel saved_fog[4]; /* each view's fog before the lightning changed it; type -1 for none */
    SpotLightList spots;
    s32 object_index; /* of the course object of kind 10 */
} BgLigWork;

CHECK_SIZE(BgLigWork, 0xFD68);

/* bg_win_gx (bg_win.c, ranking_d.c) */
typedef struct { u32 x; u32 y; u32 z; } BgWinGxPos;
typedef struct {
    u8 pad_0[0x04];
    BgWinGxPos positions[5];
    u8 pad_40[0x0C];
    CourseObject *win_object_kind_2;
    CourseObject *win_object_kind_3;
    CourseObject *win_object_kind_4;
    CourseObject *win_object_kind_5;
    u8 podium_spot_count;
    u8 bg_count;
    u8 ground_count;
    u8 pad_5F;
    CourseObject *podium_spot_objects[5];
    CourseObject *podium_objects[20];
    CourseObject *ground_objects[20];
    void *logo_models[5]; /* the TV logo, drawn by interview.c */
} BgWinGxWork;

CHECK_OFFSET(BgWinGxWork, logo_models, 0x114);

/* bg_san's flags: an 11-wide grid of cloth nodes, joined by links, that moves the vertices of a flag model. */
typedef struct CourseFlagNode {
    u8 fixed; /* 1: held in place */
    u8 cleared_byte;
    u8 vtx_count; /* vertices at this node */
    u16 vtx_indices[4];
    u8 pad_C[4];
    Vec3 pos; /* position */
    Vec3 prev_pos; /* previous position */
    Vec3 rest_pos; /* rest position */
    Vec3 vel; /* velocity */
    f32 weight;  /* weight */
} CourseFlagNode;

typedef struct CourseFlagLink {
    CourseFlagNode *a;
    CourseFlagNode *b;
    f32 rest_len_sq; /* rest length squared */
} CourseFlagLink;

typedef struct CourseFlag {
    u32 cleared_word_00;
    void *model;
    u32 cleared_word_08;
    u32 node_count;
    u32 link_count;
    CourseFlagNode *nodes;
    CourseFlagLink *links;
    Vec3 *positions; /* the model's own vertices, put back when the flag is released */
} CourseFlag;

/* bg_san (bg_san.c) */
typedef struct BgSanWork {
    u8 pad_0000[0x6CC];
    void *distort_texture;
    void *unread_model_1_textures;
    SpotLightList spots;
    void *flag_model_a;
    void *flag_model_b;
} BgSanWork;

/* the part of its work that bg_san_c.c uses: the same distances and rain as bg_lig */
typedef struct BgSanRainWork {
    f32 view_distance[4];
    u8 pad_00010[0x14290];
    RainWork rain;
} BgSanRainWork;

/* bg_for (bg_san_d.c, bg_for.c) */
typedef struct BgForWork {
    SpotLightList spots;
    void *leaf_model;
    CourseFlare flare;
    void *green_light_model;
    s16 green_light_fade[4];
} BgForWork;

/* bg_big (bg_san_b.c) */
typedef struct {
    void *object;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_10[0xC];
    u32 mtx;
    u8 pad_20[0x2C];
    f32 max_scale;
} BgBigPool;

/* the work memory of the bg_big course */
typedef struct BgBigWork {
    u8 pad_000[0x10];
    s32 count;
    BgBigPool entries[30];
    u8 pad_974[0x2C];
    u32 per_view_words[84];
    f32 unread_radius;
    u8 pad_AF4[0xE0];
    void *water_tex;
    CourseFlare flare;
} BgBigWork;

/* bg_tow (bg_tow.c) */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgTowVec;


/* The search lights: the main object, the other parts and one camera setup per view. */
typedef struct {
    s32 partCount;
    s32 camPointCount;
    CourseObject *main;
    CourseObject *parts[16];
    s32 isFlash[16];
    BgTowVec pos[4];
    BgTowVec dir[4];
    BgTowVec up[4];
    f32 car_mtx[4][12];
    BgTowVec target[4];
    BgTowVec road_forward[4];
    f32 look_mtx[4][12];
    f32 camPointMtx[16][12];
} BgTowSearch;

/* The background work of the tower stage (current_background.work). */
typedef struct {
    s32 windowCount;
    CourseObject *windows[64];
    s32 tex_row[64];
    f32 window_tex_s[64];
    f32 window_tex_t[64];
    f32 window_tex2_t[64];
    f32 windowMtx[64][12];
    void *model;
    BgTowSearch search;
} BgTowWork;

/* bg_aur (bg_aur.c) */
/* Elevator stop (bg_aur_register_entry types 4-8, "ELEV STOP OVER!"): a model object whose shaft
 * texture scrolls. */
typedef struct {
    f32 pos;
    f32 speed;
    f32 arrived;
    f32 base;
    f32 scroll[3];
    f32 scroll_speed[3];
    f32 scroll_speed0[3];
    CourseObject *obj;
    /* set by the registration type of bg_aur_register_entry */
    u8 is_top_or_colony;
    u8 is_tower_base;
    u8 is_cargo;
    u8 is_box;
} BgAurElev;

typedef MOTES(10) BgAurMotes;

typedef struct {
    s32 setup;
    s32 timer[32];
    SpotLightList spots;
    BgAurMotes motes;
    BgAurElev elevs[64];
    s32 elev_count;
    s32 started;
    s32 wait;
    f32 top_height_max;
    f32 top_height_min;
    f32 tower_base_height_max;
    f32 tower_base_height_min;
    f32 time;
    f32 duration;
} BgAurWork;

/* bg_rai (ranking_c.c) */
typedef struct {
    s32 active;
    s32 cooldown;
    Vec3 velocity;
    Vec3 spin;
    Vec3 cleared_vec;
    s32 ix;
    s32 iy;
    s32 iz;
    CourseObject *model;
} BgRaiCube;

/* the course object's work (BackgroundState.work): the floating objects and the grid cells they stand in */
typedef struct RankingWork {
    s32 count;
    s32 lap; /* of the car the progress follows */
    s32 next; /* the slot that starts to move next */
    u32 grid[20][20][40];
    BgRaiCube slots[400];
} RankingWork;

CHECK_SIZE(BgSanWork, 0x1C60);
CHECK_SIZE(BgForWork, 0x226C);
CHECK_SIZE(BgBigWork, 0x18B0);
CHECK_SIZE(BgTowWork, 0x1704);
CHECK_SIZE(BgAurWork, 0x2748);
CHECK_SIZE(BgWinGxWork, 0x128);
CHECK_SIZE(RankingWork, 0x157CC);

#endif
