#ifndef GAME_MAIN_REL_COURSE_WORK_H
#define GAME_MAIN_REL_COURSE_WORK_H

#include "dol/av_model_archive.h"
#include "types.h"
#include "dolphin/gx/GXTexObj.h"
#include "layout_check.h"
#include "game/spot_light.h"
#include "game/fog_channel.h"
#include "game/course_data.h"
#include "game/motes.h"
#include "game/main_rel/rain.h"
#include "game/course_data.h"
#include "game/motes.h"
#include "game/vec3.h"
#include "game/mtx34.h"
#include "dol/av_model.h"

/* The memory behind current_background.work. Every course lays it out its own way; the course is the one whose handlers
 * run (the table in background.c, named by its "bg_*" strings), and background_work_sizes there has the sizes that the
 * checks below repeat. */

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
    GXTexObj tex_obj;
} RainRippleFrame;

typedef struct RainRippleWork {
    GXTexObj noise_tex_obj;
    u8 noise[0x200] __attribute__((aligned(32)));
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
    RainWork rain;
    LightningWork lightning;
    BgLigCloud sparks[4];
    RainRippleWork ripples;
    FogChannel saved_fog[4]; /* each view's fog before the lightning changed it; type -1 for none */
    SpotLightList spots;
    s32 object_index; /* of the course object of kind 10 */
} BgLigWork;

CHECK_OFFSET(BgLigWork, object_index, 0xFD64);
CHECK_SIZE(BgLigWork, 0xFD80);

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
    AvModelArchive *model;
    u32 cleared_word_08;
    u32 node_count;
    u32 link_count;
    CourseFlagNode *nodes;
    CourseFlagLink *links;
    Vec3 *positions; /* the model's own vertices, put back when the flag is released */
} CourseFlag;

/* bg_san (bg_san.c): dust that the cars and creatures raise */
typedef struct BgSanDust {
    Vec3 pos;
    Vec3 vel;
    Vec3 color;
    f32 size;
    s16 angle;
    s16 angular_speed;
    s16 life;
} BgSanDust;

typedef struct BgSanSandCloud {
    Vec3 pos;
    Vec3 vel;
    Vec3 color;
    f32 size;
    s16 angle;
    s16 angular_speed;
    s16 fade;
} BgSanSandCloud;

typedef struct BgSanWork {
    Vec3 creature_prev_pos[4];
    BgSanDust dust[20];
    BgSanSandCloud clouds[15]; /* the last one stays in front of the camera */
    f32 cloud_brightness;
    u8 pad_006C4[0x8];
    void *distort_texture;
    void *unread_texture;
    SpotLightList spots;
    AvModel *flag_model_a;
    AvModel *flag_model_b;
} BgSanWork;

CHECK_SIZE(BgSanWork, 0x1C60);

/* bg_por (bg_san_c.c): the light trails behind the ships over Port Town */
typedef struct BgPorTrailPoint {
    Vec3 pos;
    f32 tex_t;
} BgPorTrailPoint;

/* A ring of the last 128 positions of the two edges of a trail. */
typedef struct BgPorRibbon {
    s16 head; /* the newest point */
    f32 tex_t;
    BgPorTrailPoint upper[128];
    BgPorTrailPoint lower[128];
} BgPorRibbon;

typedef struct BgPorShipTrail {
    CourseObject *ship;
    Vec3 pos; /* the ship's position one update ago */
    s32 age;  /* updates since the start, up to 0xF8 */
    f32 alpha;
    BgPorRibbon ribbon;
} BgPorShipTrail;

typedef struct BgPorWork {
    f32 view_distance[4];
    s32 ship_count;
    BgPorShipTrail ships[20];
    u8 pad_14294[0xC];
    RainWork rain;
} BgPorWork;

CHECK_OFFSET(BgPorWork, rain, 0x142A0);

/* bg_for (bg_san_d.c, bg_for.c) */
typedef struct BgForWork {
    SpotLightList spots;
    AvModel *leaf_model;
    CourseFlare flare;
    AvModel *green_light_model;
    s16 green_light_fade[4];
} BgForWork;

/* bg_mut (bg_cas_d.c) */
typedef struct BgMutWork {
    s32 pod_object; /* the course object that phys.c draws at every pod, -1 for none */
} BgMutWork;

/* bg_big (bg_san_b.c): a pool of water */
typedef struct BgBigPool {
    CourseObject *object;
    Vec3 pos;
    Vec3 up;
    f32 mtx[3][4];
    f32 max_scale;
} BgBigPool;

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

/* bg_cas (bg_cas.c): the dice, with one entry per view for the refraction texture */
typedef struct BgCasDice {
    u8 count;
    CourseObject *objects[16];
    Mtx texture_mtx[4];
    u32 scissor_left[4];
    u32 scissor_top[4];
    u32 scissor_width[4];
    u32 scissor_height[4];
    u32 divided_width[4];
    u32 divided_height[4];
    f32 view_size_divisor;
    u32 effect_slot;
} BgCasDice;

typedef struct BgCasWork {
    s32 coin_object; /* the course object that phys.c draws at every coin, -1 for none */
    BgCasDice dice;
    AvModel *dice_model;
} BgCasWork;

CHECK_SIZE(BgCasWork, 0x174);

/* bg_fir (spline_b.c) */
typedef MOTES(36) BgFirWork;

CHECK_SIZE(BgFirWork, 0x764);

/* bg_met (bg_cas_d.c): comets with a trail of particles */
typedef struct BgMetCometParticle {
    s32 life;
    Vec3 pos;
    Vec3 prev;
    Vec3 vel;
    s16 rot;
    s16 rotVel;
    f32 alpha;
    f32 size;
} BgMetCometParticle;

typedef struct BgMetComet {
    s32 is_on_path;
    s32 life;
    Vec3 pos;
    Vec3 prev;
    Vec3 vel;
    s16 rot_x;
    s16 rot_y;
    s16 spin_x;
    s16 spin_y;
    f32 alpha;
    f32 size;
    BgMetCometParticle particles[20];
} BgMetComet;

typedef MOTES(20) BgMetMotes;

typedef struct BgMetWork {
    BgMetMotes motes;
    AvModel *comet_model;
    AvModel *path_trail_model;
    AvModel *sky_trail_model;
    f32 comet_density; /* 0 to 1: how many comets are born */
    BgMetComet comets[100];
    s16 add_color_timer;
} BgMetWork;

CHECK_SIZE(BgMetWork, 0x1B1E8);

/* bg_tow (bg_tow.c) */
/* The search lights: the main object, the other parts and one camera setup per view. */
typedef struct {
    s32 partCount;
    s32 camPointCount;
    CourseObject *main;
    CourseObject *parts[16];
    s32 isFlash[16];
    Vec3 pos[4];
    Vec3 dir[4];
    Vec3 up[4];
    Mtx car_mtx[4];
    Vec3 target[4];
    Vec3 road_forward[4];
    Mtx look_mtx[4];
    Mtx camPointMtx[16];
} BgTowSearch;

/* The background work of the tower stage (current_background.work). */
typedef struct {
    s32 windowCount;
    CourseObject *windows[64];
    s32 tex_row[64];
    f32 window_tex_s[64];
    f32 window_tex_t[64];
    f32 window_tex2_t[64];
    Mtx windowMtx[64];
    AvModel *model;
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

/* bg_rai (ranking_c.c): the floating cubes and the grid cells they stand in */
typedef struct BgRaiCube {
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

typedef struct BgRaiWork {
    s32 count;
    s32 lap; /* of the car the progress follows */
    s32 next; /* the slot that starts to move next */
    u32 grid[20][20][40];
    BgRaiCube slots[400];
} BgRaiWork;

CHECK_SIZE(BgRaiWork, 0x157CC);

/* Index of BgWinGxWork.positions. */
enum {
    WIN_POS_UNREAD,
    WIN_POS_OTHER_ROBS,
    WIN_POS_FIRST_PLACE,
    WIN_POS_SECOND_PLACE,
    WIN_POS_THIRD_PLACE
};

/* bg_win_gx (bg_win.c, ranking_d.c, winning.rel, interview.rel): the podium */
typedef struct BgWinGxWork {
    s32 placed_object; /* always -1 */
    Vec3 positions[5]; /* of the robs on the podium: the other two, then first to third place */
    u8 pad_40[0xC];
    CourseObject *place_objects[4];
    u8 podium_spot_count;
    u8 podium_count;
    u8 ground_count;
    CourseObject *podium_spot_objects[5];
    CourseObject *podium_objects[20];
    CourseObject *ground_objects[20];
    AvModel *models[5]; /* the parts of the TV logo */
} BgWinGxWork;

CHECK_SIZE(BgWinGxWork, 0x128);

#endif
