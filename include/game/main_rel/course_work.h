#ifndef GAME_MAIN_REL_COURSE_WORK_H
#define GAME_MAIN_REL_COURSE_WORK_H

#include "types.h"
#include "layout_check.h"
#include "game/spot_light.h"
#include "game/fog_channel.h"
#include "game/course_data.h"
#include "game/motes.h"
#include "game/main_rel/rain.h"

/* The work memory behind current_background.work. Every course lays it out its own way; the course is the one whose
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
    void *model;
    u32 cleared_word_08;
    u32 node_count;
    u32 link_count;
    CourseFlagNode *nodes;
    CourseFlagLink *links;
    Vec3 *positions; /* the model's own vertices, put back when the flag is released */
} CourseFlag;

/* bg_mut (bg_cas_d.c) */
typedef struct BgMutWork {
    s32 placed_object_index;
} BgMutWork;

/* bg_fir (spline_b.c) */
typedef MOTES(36) BgFirWork;

/* bg_met (bg_cas_d.c) */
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
    void *comet_model;
    struct AvModel *path_trail_model;
    struct AvModel *sky_trail_model;
    f32 comet_density; /* 0 to 1: how many of the comets are drawn */
    BgMetComet comets[100];
    s16 add_color_timer;
} BgMetWork;

/* bg_cas (bg_cas.c): the glass dice, drawn with the picture behind them */
typedef struct BgCasDice {
    u8 count;
    CourseObject *objects[16];
    f32 texture_mtx[4][12]; /* one of each for every view */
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
    s32 placed_object_index;
    BgCasDice dice;
    void *dice_model;
} BgCasWork;

/* bg_san (bg_san.c) */
typedef struct BgSanDust {
    Vec3 pos;
    Vec3 vel;
    Vec3 color;
    f32 size;
    s16 angle;
    s16 angular_speed;
    s16 life; /* frames left; 0: free */
} BgSanDust;

typedef struct BgSanSandCloud {
    Vec3 pos;
    Vec3 vel;
    Vec3 color;
    f32 size;
    s16 angle;
    s16 angular_speed;
    s16 fade; /* 0 to 15: from visible to gone */
} BgSanSandCloud;

typedef struct BgSanWork {
    Vec3 creature_prev_pos[4];
    BgSanDust dust[20];
    BgSanSandCloud sand_clouds[15]; /* the last one stays in front of the camera */
    f32 cloud_brightness;
    u8 pad_06C4[0x8];
    void *distort_texture;
    void *unread_model_1_textures;
    SpotLightList spots;
    void *flag_model_a;
    void *flag_model_b;
} BgSanWork;

/* bg_por (bg_san_c.c): the two ribbons that a ship draws behind it */
typedef struct BgPorRibbonPoint {
    Vec3 pos;
    f32 tex_t;
} BgPorRibbonPoint;

typedef struct BgPorRibbon {
    s16 head;
    f32 tex_t;
    BgPorRibbonPoint upper[128];
    BgPorRibbonPoint lower[128];
} BgPorRibbon;

typedef struct BgPorShipTrail {
    CourseObject *object;
    Vec3 pos; /* of the object at the last update */
    s32 age;
    f32 alpha;
    BgPorRibbon ribbon;
} BgPorShipTrail;

typedef struct BgPorWork {
    f32 view_distance[4];
    s32 ship_count;
    BgPorShipTrail trails[20];
    RainWork rain;
} BgPorWork;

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
    CourseObject *object;
    Vec3 pos;
    Vec3 up;
    f32 mtx[12];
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

/* bg_win_gx (bg_win.c, ranking_d.c, winning.c, interview.c) */
enum {
    WIN_POS_UNREAD,
    WIN_POS_OTHER_ROBS,
    WIN_POS_FIRST_PLACE,
    WIN_POS_SECOND_PLACE,
    WIN_POS_THIRD_PLACE
};

typedef struct {
    s32 placed_object_index;
    Vec3 positions[5]; /* WIN_POS_* */
    u8 pad_40[0x0C];
    CourseObject *place_objects[3]; /* moved to the robots of the first three places */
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

CHECK_SIZE(BgMutWork, 0x4);
CHECK_SIZE(BgFirWork, 0x764);
CHECK_SIZE(BgMetWork, 0x1B1E8);
CHECK_SIZE(BgCasWork, 0x174);
CHECK_SIZE(BgSanWork, 0x1C60);
CHECK_SIZE(BgPorWork, 0x202C0);
CHECK_SIZE(BgForWork, 0x226C);
CHECK_SIZE(BgBigWork, 0x18B0);
CHECK_SIZE(BgTowWork, 0x1704);
CHECK_SIZE(BgAurWork, 0x2748);
CHECK_OFFSET(BgWinGxWork, logo_models, 0x114);
CHECK_SIZE(BgWinGxWork, 0x128);
CHECK_SIZE(RankingWork, 0x157CC);

#endif
