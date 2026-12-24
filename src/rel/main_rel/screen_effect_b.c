/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "game/fog_channel.h"
#include "types.h"
#include "game/scene_models.h"
#include "msl/string.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "dol/av_material.h"
#include "game/vec3.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/car.h"
#include "psvec.h"
#include "font.h"
#include "fpscr.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sprite_api.h"
#include "rel/main_rel/coli_api.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/enemy_ctrl_api.h"







typedef float f32;

typedef unsigned char u8;


typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;




typedef struct { u8 head_and_flags[8]; u32 center_x,center_y,center_z; f32 radius; } ObjputModelView;

typedef ObjputModelView ScreenEffectModelView;

typedef struct CourseMapTexObj {
    u32 flags;
    u8 pad_04[4];
    u32 dimensions;
    u32 texture_address;
    u8 pad_10[4];
    u32 format;
    u8 pad_18[7];
    u8 texture_flags;
} CourseMapTexObj;












typedef struct {
    u32 flags;
    s32 count;
    void *entries;
} ModelLodTable;



typedef struct {
    void *a;
    void *b;
    void *c;
    u32 d;
} LoadArgs;

typedef ObjputModelView ScreenEffectModelView;
extern s32 av_frame_wait_draw_done(void);
extern void stage_init_objects(void);
extern void stage_init_fog(void);
extern void stage_find_course_map_model(void);
extern u8 stage_is_file_load_disabled(void);
extern void av_load_free_texture_list(void *);
extern void av_load_free_model_archive(void *);
extern void stcoli_unload(void);
extern void live_camera_free_data(void);
extern intptr_t stage_select_lod_model(CourseModelSet *manager, u32 *out, s32 coarsest, f32 value);
extern void stcoli_preload(s32 stage, int async);
extern void load_set_lock_new_slots(u32 value);
extern void live_camera_preload_data(s32 course_id);
extern s32 load_unlock_file(const char *path);
extern s16 camera_get_view_car(s32 index);
extern s32 camera_is_live_course_shot(void);
extern void stage_update_object_anims(void);
extern void stage_calc_fog_anim(f32 time);
extern void stage_calc_object_centers(void);
extern void car_get_pos(int index, Vec3 *out);
extern u32 objput_load_or_clear_tex_mtxs(s32 enable);
extern intptr_t stage_select_lod_model_unit_scale(void *lod_table);
extern void mathutil_mtxA_rotate_x(s32);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_y(s16);
#else
extern void mathutil_mtxA_rotate_y(s32);
#endif
extern void objput_draw_model_immediate_culled(ObjputModelView *);
extern void objput_draw_model_immediate_culled_mtxA(ScreenEffectModelView *);
extern void objput_set_cull_radius_scale(f32 scale);
extern void objput_set_tex_mtx_from_translate_xy(s32 index, f32 x, f32 y);
extern void mathutil_mtxA_rotate_z(s32);

extern void sprite_add_mask(const FontDrawPacket *src);
extern void sprite_use_mask(void *obj);
extern void GXGetTexObjAll(const CourseMapTexObj *, u32 *, u16 *, u16 *, u32 *, u32 *, u32 *, u8 *);
extern void mathutil_mtxA_from_view_look_at(Vec3 *eye, Vec3 *target);
extern f32 mathutil_set_screen_size(f32 width, f32 height);
#include "mathutil_data.h"
#ifdef __MWERKS__
extern s8 camera_get_mode(void);
#else
extern s32 camera_get_mode(void);
#endif
extern u8 camera_get_3p_layout(void);
extern void frustum_save(void);
extern void stage_draw_course_map_image(s32 large);
extern void frustum_restore(void);
extern void gxutil_set_projectionv(f32 *);
extern void FogInit(void);
extern AvModelArchive *background_model_archive;
extern void *mdlload_texture_list_lz_unbuffered(void *name);
extern void *mdlload_model_archive_lz_unbuffered(void *name, void *user);
extern u32 av_disp_calc_tex_size();
extern u32 av_disp_calc_vtx_num();
extern void stcoli_load(s32 course, s32 load_skeletons);
extern void live_camera_load_data(void);
extern void stcoli_bind_groups(void *);
extern u16 sels_get_cup_course(s16 cup, s16 index);
extern void stage_unload_select(void);
extern void *mdlload_texture_list_lz(void *name);
extern void *mdlload_model_archive_lz(void *name, void *user);
#include "game/game_main.h"
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern void CalcSingleLight(void *value);
extern void objput_set_alpha(f32 alpha);
extern void objput_set_mul_color(f32 r, f32 g, f32 b, f32 a);
extern void *stage_get_last_lod_model(ModelLodTable *table);



typedef struct StageFogPreset {
    s8 background;
    s8 type;
    u8 pad_2[2];
    f32 start;
    f32 end;
    u8 r;
    u8 g;
    u8 b;
    u8 pad_F;
} StageFogPreset;

const StageFogPreset stage_fog_presets[5] = {
    { 4, 5, { 0, 0 }, -200.0f, 1000.0f, 0x00, 0x6E, 0x96, 0 },
    { 8, 5, { 0, 0 }, -200.0f, 2000.0f, 0x0A, 0x0A, 0x28, 0 },
    { 7, 4, { 0, 0 }, 0.0f, 3000.0f, 0x17, 0x1A, 0x1D, 0 },
    { 12, 2, { 0, 0 }, 0.0f, 820.0f, 0x6E, 0x78, 0x79, 0 },
    { -1, 4, { 0, 0 }, 0.0f, 100.0f, 0, 0, 0, 0 },
};

/* Owned .data and .bss for screen_effect_b.c */
char *stage_link_state_names[45] __attribute__((aligned(8))) = {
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

StageState stage_state __attribute__((aligned(4))) = {
    0.0f,
    0x00000000U,
    -1,
    {0x00U, 0x00U}
};

typedef struct CourseMapCamera {
    f32 pers;
    f32 pos[3];
    f32 intr[3];
} CourseMapCamera;
CourseMapCamera stage_course_map_cameras[46] __attribute__((aligned(8))) = {
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {-1453.1f, 3065.8f, 2617.39f}, {-55.804f, 32.908f, 813.575f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {-1850.3f, 2661.35f, 3309.59f}, {100.709f, -423.8f, 346.668f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {2495.16f, 3201.14f, 2415.68f}, {-197.44f, 188.687f, 61.665f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {41.0f, {-945.67f, 5456.42f, 2849.35f}, {633.593f, -136.23f, 742.721f}},
    {30.0f, {-1790.0f, 2021.86f, -2655.8f}, {579.091f, -24.644f, -471.35f}},
    {30.0f, {1059.23f, 9204.63f, 1028.65f}, {830.559f, 23.423f, 874.964f}},
    {30.0f, {551.46f, 4205.69f, 2810.94f}, {1010.73f, -193.23f, 244.705f}},
    {30.0f, {-993.68f, 3246.83f, 1995.78f}, {348.295f, -124.82f, 505.527f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {25.725f, 4032.75f, 5661.56f}, {995.864f, -213.15f, 910.707f}},
    {30.0f, {988.697f, 3643.98f, 1828.7f}, {594.492f, 77.203f, 707.69f}},
    {30.0f, {1905.26f, 4588.76f, 5590.89f}, {836.766f, -142.22f, 1176.5f}},
    {30.0f, {2692.71f, 3193.71f, 2816.07f}, {-458.67f, 413.986f, 193.381f}},
    {30.0f, {-3297.4f, 7980.35f, 2690.42f}, {-1753.6f, 166.879f, 239.668f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {7056.94f, 1792.42f, -7486.2f}, {2344.72f, -1532.6f, 172.119f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {3338.16f, 14123.4f, 1016.06f}, {1034.12f, 319.767f, -2138.7f}},
    {30.0f, {1395.96f, 6827.19f, -102.56f}, {1395.96f, -44.319f, -102.56f}},
    {30.0f, {-230.41f, 5436.58f, 1601.16f}, {-545.66f, -86.341f, 767.51f}},
    {30.0f, {3209.87f, 7414.73f, 4074.21f}, {50.845f, -642.05f, 1289.66f}},
    {30.0f, {-163.71f, 3436.72f, -793.48f}, {484.608f, 99.455f, 260.178f}},
    {30.0f, {2305.86f, 3385.95f, -2377.5f}, {-1016.5f, -528.08f, -156.84f}},
    {30.0f, {-1397.5f, 3065.8f, 2660.49f}, {-0.169f, 32.908f, 856.673f}},
    {30.0f, {795.274f, 4188.01f, 826.741f}, {128.467f, -26.667f, 99.29f}},
    {30.0f, {-1122.7f, 2328.14f, 4537.71f}, {110.398f, 104.582f, 510.996f}},
    {30.0f, {-1425.0f, 6109.08f, 2847.34f}, {218.286f, -7.85f, 612.158f}},
    {30.0f, {-1894.2f, 6485.46f, 5429.16f}, {203.837f, 116.8f, 840.625f}},
    {50.0f, {-164.06f, 3579.6f, 1788.47f}, {759.456f, -87.399f, 235.669f}},
    {30.0f, {429.75f, 4681.7f, 685.3f}, {-378.6f, 229.679f, -55.006f}},
    {30.0f, {429.75f, 4681.7f, 685.3f}, {-378.6f, 229.679f, -55.006f}},
    {30.0f, {-1066.8f, 14294.3f, -4063.2f}, {-1187.7f, -69.448f, -4140.9f}},
    {30.0f, {543.26f, 6465.14f, 587.372f}, {503.548f, -96.669f, 535.133f}},
    {30.0f, {4142.14f, 16774.8f, -2977.2f}, {4142.14f, 140.83f, -2977.2f}},
    {60.0f, {326.564f, 17348.8f, -5992.4f}, {326.564f, -10.0f, -5992.4f}},
    {30.0f, {1160.07f, 14376.3f, -3278.6f}, {1160.07f, 482.898f, -3278.6f}},
    {30.0f, {153.233f, 3867.25f, 3639.22f}, {599.789f, -150.44f, 927.076f}},
    {30.0f, {2789.68f, 3790.85f, 1439.51f}, {1182.17f, -229.01f, -207.73f}},
    {30.0f, {2685.91f, 3580.75f, -2473.1f}, {864.345f, -24.278f, -771.26f}},
};

static char str_grid[8] = "GRID";

static u8 stage_file_load_disabled __attribute__((aligned(32))) = 0;
static u8 stage_skip_background_load = 0;
FogChannel stage_view_fogs[4] __attribute__((aligned(32)));
static FogChannel stage_view_fogs_from[4];
static FogChannel stage_view_fogs_to[4];
static FogChannel stage_area_fog;
FogChannel stage_course_fog __attribute__((aligned(8)));
struct AvTextureList *stage_texture_list __attribute__((aligned(16)));
AvModelArchive *stage_model_archive __attribute__((aligned(4)));
static CourseMapModel *stage_course_map_model __attribute__((aligned(8)));
static f32 stage_select_bounds[4];
static f32 stage_select_bounds_size[3];
static s32 stage_tex_size;
static u32 stage_vtx_num;
static u32 stage_select_spin_angle;
static u32 stage_pad_0;


#include "game/main_rel/car_types.h"
/* game/vec3.h: inlined above */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



static inline int stage_is_fog_view(u32 channel, s32 *out_channel) {
    u32 count = camera_get_view_count();
    *out_channel = channel;
    return channel < count;
}

void StageCalc(void *context) {
    FogChannel *cur;
    FogChannel *prev;
    FogChannel *next;
    u32 i;
    s32 idx;
    FogChannel *src;
    f32 t;
    f32 s;
    Vec3f pos;

    if (stage_state.course_id != -1) {
        stage_state.time = (s32)stage_state.frame;
        stage_update_object_anims();
        stage_calc_object_centers();
        if (stcoli_data != NULL) {
            if (stcoli_data->fog_curves != 0) {
                stage_calc_fog_anim(stage_state.time);
            }
            cur = stage_view_fogs;
            prev = stage_view_fogs_from;
            next = stage_view_fogs_to;
            for (i = 0; stage_is_fog_view(i, &idx); cur++, prev++, next++, i++) {
                idx = camera_get_view_car(idx);
                if (idx >= 0) {
                    if (camera_is_live_course_shot() != 0) {
                        camera_get_view_pos((u8)i, (u32 *)&pos);
                    } else {
                        car_get_pos(idx, (Vec3 *)((Triple *)&pos));
                    }
                    if (coli_get_trigger_area_flags( (void *)(Vec3f *)(&pos), 0x4000) & 0x4000) {
                        src = &stage_area_fog;
                    } else {
                        src = &stage_course_fog;
                    }
                } else {
                    src = &stage_course_fog;
                }
                if (src != cur->src) {
                    prev->key = cur->key;
                    prev->src = cur->src;
                    *cur = *src;
                    *next = *src;
                    if (prev->key.enabled == 0) {
                        prev->key.type = next->key.type;
                        prev->key.start = next->key.end;
                        prev->key.end = next->key.end + (next->key.end - next->key.start);
                        prev->key.r = next->key.r;
                        prev->key.g = next->key.g;
                        prev->key.b = next->key.b;
                    }
                    if (next->key.enabled == 0) {
                        next->key.type = prev->key.type;
                        cur->key.enabled = prev->key.enabled;
                        next->key.start = prev->key.end;
                        next->key.end = prev->key.end + (prev->key.end - prev->key.start);
                        next->key.r = prev->key.r;
                        next->key.g = prev->key.g;
                        next->key.b = prev->key.b;
                    }
                    cur->src = src;
                    cur->key.fade_frame = (next->key.type == prev->key.type) ? 0 : 32;
                }
                if (next->key.enabled != 0) {
                    *next = *src;
                }
                src = cur->src;
                if (cur->key.fade_frame < 32) {
                    cur->key.fade_frame++;
                } else {
                    cur->key.enabled = src->key.enabled;
                }
                t = cur->key.fade_frame / 32.0f;
                s = 1.0f - t;
                if (prev->key.start != next->key.start) {
                    cur->key.start = (s * prev->key.start) + (t * next->key.start);
                } else {
                    cur->key.start = next->key.start;
                }
                if (prev->key.end != next->key.end) {
                    cur->key.end = (s * prev->key.end) + (t * next->key.end);
                } else {
                    cur->key.end = next->key.end;
                }
                if (prev->key.r != next->key.r) {
                    cur->key.r = (s * prev->key.r) + (t * next->key.r);
                } else {
                    cur->key.r = next->key.r;
                }
                if (prev->key.g != next->key.g) {
                    cur->key.g = (s * prev->key.g) + (t * next->key.g);
                } else {
                    cur->key.g = next->key.g;
                }
                if (prev->key.b != next->key.b) {
                    cur->key.b = (s * prev->key.b) + (t * next->key.b);
                } else {
                    cur->key.b = next->key.b;
                }
            }
        }
        stage_state.frame++;
    }
}




void StageDisp(void *context) {
    CourseFile **coli;
    u32 i;
    CourseCellState *runtime;
    CourseCell *group;
    u32 k;
    CourseModelSet **lod_table;
    CourseInstance *inst;
    BackgroundState *background;
    uintptr_t group_model;
    f32 max_xy,scroll_time,scale_factor;
    if(stage_state.course_id != -1) {
        coli=&stcoli_data;
        if(*coli) {
            group=(*coli)->cells;
            runtime=stcoli_cell_states;
            background=&current_background;
            i=0;
            while(i < (*coli)->cell_count) {
                if(i==0) mathutil_mtxA_from_mtxB();
                else mathutil_mtxA_from_mtxB_mult_right(runtime->matrix);
                gxutil_load_pos_nrm_mtxA();
                lod_table=group->models;
                k=0;
                while(k < group->model_count) {
                    group_model=stage_select_lod_model_unit_scale(*lod_table);
                    if(group_model) {
                        if(group->uv_scroll[0] || group->uv_scroll[1] || group->uv_scroll[2] || group->uv_scroll[3]) {
                            scale_factor = 0.0166666675f;
{
    s32 layer;
                            layer=0;
                            do {
                                f32 *scroll=group->uv_scroll[layer];
                                if(scroll) {
                                    scroll_time=scale_factor*background->frames_f32[0];
                                    objput_set_tex_mtx_from_translate_xy(layer,scroll[0]*scroll_time,scroll[1]*scroll_time);
                                }
                                layer++;
                            }while(layer<4);
}
                            objput_draw_model_immediate_culled((ObjputModelView *)group_model);
                            objput_load_or_clear_tex_mtxs(0);
                        } else objput_draw_model_immediate_culled((ObjputModelView *)group_model);
                    }
                    k++; lod_table++;
                }
                inst=(*coli)->cells[i].instances;
                mathutil_mtxA_push();
                k=0;
                while(k < (*coli)->cells[i].instance_count) {
                    mathutil_mtxA_peek();
                    mathutil_mtxA_translate(&inst->pos);
                    mathutil_mtxA_rotate_z(inst->rot_z);
                    mathutil_mtxA_rotate_y(inst->rot_y);
                    mathutil_mtxA_rotate_x(inst->rot_x);
                    mathutil_mtxA_scale(&inst->scale);
                    max_xy=inst->scale.x>inst->scale.y?inst->scale.x:inst->scale.y;
                    scale_factor=inst->scale.z>max_xy?inst->scale.z:max_xy;
                    objput_set_cull_radius_scale(scale_factor);
                    {uintptr_t inst_model=stage_select_lod_model(inst->models, 0, 0, scale_factor);
                    if(inst_model) objput_draw_model_immediate_culled_mtxA((ScreenEffectModelView *)inst_model);}
                    k++; inst++;
                }
                mathutil_mtx_stack_drop();
                i++; runtime++; group++;
            }
        }
    }
}




// Frees the stage files.
void stage_unload(void) {
    background_unload();

    if (!stage_is_file_load_disabled()) {
        if (stage_texture_list != 0 || stage_model_archive != 0) {
            av_frame_wait_draw_done();
        }

        if (stage_texture_list != 0) {
            av_load_free_texture_list(stage_texture_list);
            stage_texture_list = 0;
        }

        if (stage_model_archive != 0) {
            av_load_free_model_archive(stage_model_archive);
            stage_model_archive = 0;
        }
    }

    stcoli_unload();
    live_camera_free_data();
    stage_state.course_id = -1;
}

/* Finds the model whose name has the C??_MAP form. */
static inline void stage_find_course_map_in_archive(AvModelArchive *models) {
    s32 i;
    const u8 *name;
    AvModelEntry *entries;

    for (i = 0; i < (s32)models->count; i++) {
        entries = models->entries;
        name = (const u8 *)entries[i].name;
        if (name[0] == 'C' && name[3] == '_' && name[4] == 'M' && name[5] == 'A' && name[6] == 'P' &&
            name[7] == '\0') {
            stage_course_map_model = (CourseMapModel *)entries[i].model;
            return;
        }
    }
}

void stage_find_course_map_model(void) {
    stage_course_map_model = 0;
    if (stage_state.course_id >= 0 && stage_model_archive != 0) {
        stage_find_course_map_in_archive(stage_model_archive);
    }
}







void stage_draw_course_map_image(s32 large) {
    FontDrawPacket packet;
    FontDrawPacket packet2;
    u32 texture;
    u32 texture2;
    u32 format;
    u32 unused14;
    u32 unused10;
    u16 width;
    u16 height;
    u8 flag;
    CourseMapCamera *entry;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 dx;
    f32 dy;
    s32 idx;

    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, 640, 480);
    sprite_set_projection(0);

    if (large != 0) {
        packet = sprite_default_packet;
        packet.image = VERSION_SELECT(0x9458, 0x9458, 0x9457);
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z += 0.03f;
        packet.alpha = 0.75f;
        SprToBuf(&packet);
    }

    if (stage_course_map_model->textureCount > 1) {
        GXGetTexObjAll((const CourseMapTexObj *)(stage_course_map_model->textureObjects + 0x20),
                    &texture2, &width, &height, &format, &unused14, &unused10, &flag);
        texture2 += 0x80000000;
        packet2 = sprite_default_packet;
        packet2.x = 0.0f;
        packet2.y = 0.0f;
        packet2.z += 0.02f;
        packet2.flags |= 0x800000;
        packet2.format = format;
        packet2.width = width;
        packet2.height = height;
        packet2.pixels = (void *)(uintptr_t)texture2;
    }

    GXGetTexObjAll((const CourseMapTexObj *)stage_course_map_model->textureObjects,
                &texture, &width, &height, &format, &unused14, &unused10, &flag);
    texture += 0x80000000;
    packet = sprite_default_packet;

    if (large != 0) {
        packet.scale_x = 1.5f;
        packet.scale_y = 1.5f;
        x = 480.0f;
        y = 360.0f + (128.0f * (0.5f * packet.scale_x));
    } else {
        packet.scale_x = 1.0f;
        packet.scale_y = 1.0f;
        x = (640.0f - (128.0f * (0.5f * packet.scale_x))) - 8.0f;
        y = 408.0f;
    }

    w = width;
    h = height;
    dx = (0.5f * w) * packet.scale_x;
    dy = h * packet.scale_y;
    x -= dx;
    y -= dy;
    packet.x = x;
    packet.y = y;
    packet.z += 0.02f;
    packet.flags |= 0x800000;
    packet.format = format;
    packet.width = width;
    packet.height = height;
    packet.pixels = (void *)(uintptr_t)texture;
    { GXColor white = {0xFF, 0xFF, 0xFF, 0xFF}; packet.color = white; }

    if (stage_course_map_model->textureCount > 1) {
        sprite_add_mask(&packet2);
        sprite_use_mask(&packet);
    }
    SprToBuf(&packet);

    idx = stage_state.course_id;
    idx = ((u32)idx < 46) ? idx : 0;
    entry = &stage_course_map_cameras[idx];
    mathutil_mtxA_from_view_look_at((Vec3 *)entry->pos, (Vec3 *)entry->intr);
    mathutil_set_screen_size(width * packet.scale_x, height * packet.scale_y);
    hud_draw_course_map_marks(entry->pers, x, y);
    mathutil_set_screen_size(640.0f, 480.0f);
}






void stage_draw_course_map(void) {
    f32 mtx[3][4];
    f32 viewport[6];
    f32 projection[7];
    u32 scissor_x;
    u32 scissor_y;
    u32 scissor_w;
    u32 scissor_h;
    u8 view_count;
    u32 i;
    s8 camera_mode;

    if ((mode_current == 2 || mode_current == 9) && stage_course_map_model != 0) {
        view_count = 0;
        camera_mode = camera_get_mode();
        if (camera_mode == 0) {
            if ((hud_flags[0] >> 23) & 1) {
                view_count = 1;
            }
        } else if (camera_mode == 7 || (camera_mode == 6 && camera_get_3p_layout() == 4)) {
            for (i = 0; i < camera_get_view_count(); i++) {
                if ((hud_flags[i] >> 23) & 1) {
                    view_count = camera_get_view_count();
                }
            }
        }
        if (view_count == 1 || (u8)(view_count - 3) <= 1) {
            mathutil_mtx_copy(av_system_mathutil_data->mtxB, mtx);
            GXGetViewportv(viewport);
            GXGetScissor(&scissor_x, &scissor_y, &scissor_w, &scissor_h);
            GXGetProjectionv(projection);
            frustum_save();
            stage_draw_course_map_image(view_count == 3 || view_count == 4);
            frustum_restore();
            gxutil_set_projectionv(projection);
            gx_cache_set_scissor(scissor_x, scissor_y, scissor_w, scissor_h);
            GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
            mathutil_mtx_copy(mtx, av_system_mathutil_data->mtxB);
        }
    }
}




void stage_init_objects(void) {
    u32 source_flags;
    CourseCellState *dst;
    CourseCell *src;
    s32 i;

    dst = stcoli_cell_states;
    src = stcoli_data->cells;
    for (i = 0; i < stcoli_data->cell_count; i++, src++, dst++) {
        source_flags = dst->kept_on_reset;
        mem_util_set(dst, 0, 0xa0);
        dst->kept_on_reset = source_flags;
        dst->pos.x = src->pos.x;
        dst->pos.y = src->pos.y;
        dst->pos.z = src->pos.z;
        dst->previous_offset.x = src->pos.x - src->origin.x;
        dst->previous_offset.y = src->pos.y - src->origin.y;
        dst->previous_offset.z = src->pos.z - src->origin.z;
        dst->rot_x = src->rot_x;
        dst->rot_y = src->rot_y;
        dst->rot_z = src->rot_z;
        dst->previous_rot_x = src->rot_x;
        dst->previous_rot_y = src->rot_y;
        dst->previous_rot_z = src->rot_z;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_to_mtx(dst->matrix);
        mathutil_mtxA_translate_neg(&src->origin);
        mathutil_mtxA_to_mtx(dst->previous_matrix);
        if (src->extra != 0) {
            dst->radius = src->extra->radius;
        }
        dst->flags |= src->flags;
    }
}









/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



static inline void stage_reset_fog_channel(FogChannel *e) {
    e->key.enabled = 0;
    e->key.type = 5;
    e->key.start = 0.0f;
    e->key.end = 100.0f;
    e->key.r = 0;
    e->key.g = 0;
    e->key.b = 0;
}

void stage_init_fog(void) {
    FogChannel *e;
    const StageFogPreset *ent;
    s32 i;

    if (stcoli_data != NULL && stcoli_data->fog_curves != 0) {
        stage_course_fog.key.enabled = 1;
        stage_course_fog.key.type = stcoli_data->fog_type != 0 ? *stcoli_data->fog_type : 4;
        stage_calc_fog_anim(0.0f);
    } else {
        stage_reset_fog_channel(&stage_course_fog);
    }

    e = &stage_area_fog;
    stage_reset_fog_channel(e);
    for (ent = stage_fog_presets; ent->background != -1; ent++) {
        if (ent->background == current_background.index) {
            e->key.enabled = 1;
            stage_area_fog.key.type = ent->type;
            e->key.start = ent->start;
            e->key.end = ent->end;
            e->key.r = ent->r;
            e->key.g = ent->g;
            e->key.b = ent->b;
        }
    }

    for (i = 0; i < 4; i++) {
        stage_view_fogs[i] = stage_course_fog;
        stage_view_fogs[i].src = &stage_course_fog;
        stage_view_fogs[i].key.fade_frame = 0x20;
        stage_view_fogs_from[i] = stage_view_fogs[i];
        stage_view_fogs_to[i] = stage_view_fogs[i];
    }
    FogInit();
}



typedef struct {
    u8 x_and_y[0x8];
    f32 z;
} ModelCenter;



intptr_t stage_select_lod_model(CourseModelSet *lod_table, u32 *out, s32 coarsest, f32 scale) {
    AvModel *data;
    CourseModelLod *node;
    ModelCenter center;
    f32 depth;
    f32 origin_depth;
    f32 factor;
    f32 diameter;
    s32 index;
    s32 i;

    node = lod_table->lods;
    data = node->model;
    if (((0) == data)) {
        return 0;
    }

    mathutil_mtxA_tf_point(&data->center, &center);
    depth = -center.z;
    origin_depth = -av_system_mathutil_data->mtxA[2][3];
    if ((lod_table->flags & 2) != 0) {
        if (origin_depth < 1.1920929e-07f) {
            index = 0;
        } else {
            for (index = 0; index < lod_table->count; index++, node++) {
                if (origin_depth < node->threshold) {
                    break;
                }
            }
        }
    } else {
        if (depth < 1.1920929e-07f) {
            index = 0;
        } else {
            diameter = 2.0f * data->radius;
            scale = diameter * scale;
            factor = depth * get_perspective_tan();
            for (index = 0; index < lod_table->count; index++, node++) {
                if (scale > node->threshold / 240.0f * factor) {
                    break;
                }
            }
        }
    }

    if (node->model != 0 && index < lod_table->count) {
        if (coarsest != 0) {
            for (i = index; i < lod_table->count; i++) {
                if (node->model == 0) {
                    break;
                }
                node++;
            }
            node--;
        }
        if (out != 0) {
            *out = node->flags;
        }
        return (intptr_t)node->model;
    }
    if (out != 0) {
        *out = 0;
    }
    return 0;
}

static inline f32 stage_clamp_lod_fade(f32 value, f32 low, f32 high)
{
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
void *stage_select_lod_model_with_fade(CourseModelSet *lod_table, u32 *out_flags, f32 *outF, s32 coarsest, f32 scale) { s32 draw_lod_count;
    s32 lod_count;
    CourseModelSet *tbl;
    struct AvModel *obj;
    CourseModelLod *e;
    s32 i;
    s32 has1;
    s32 has40;
    s32 count;
    f32 result;
    f32 depth;
    f32 dist;
    f32 size;
    f32 factor;
    f32 t;
    f32 k;
    f32 prev_threshold;
    CourseModelLod *p;
    Vec3 pos;
    size = scale;
    *outF = 1.0f;
    e = lod_table->lods;
    obj = e->model;
    if (obj == ((void *)0) ) {
        return ((void *)0) ;
    }
    tbl = lod_table;
    count = tbl->count;
    has40 = tbl->flags & 0x40;
    has1 = tbl->flags & 1;
    lod_count = has40 ? count - 2 : count;
    draw_lod_count = has1 ? lod_count - 1 : lod_count;
    if (tbl->flags & 0x80) {
        result = 0.0f;
    } else {
        result = main_float_max;
    }
    mathutil_mtxA_tf_point(&obj->center, &pos);
    depth = -pos.z;
    dist = -av_system_mathutil_data->mtxA[2][3];
    if (tbl->flags & 2) {
        if (dist < 1.1920929e-07f) {
            i = 0;
        } else {
            for (i = 0; i < tbl->count; i++, e++) {
                if (dist < e->threshold) {
                    if (has1) {
                        result = dist;
                        p = tbl->lods + lod_count - 1;
                        prev_threshold = p[-1].threshold;
                        t = (dist - prev_threshold) / (p->threshold - prev_threshold);
                        *outF = stage_clamp_lod_fade(t, 0.0f, 1.0f) ;
                    }
                    if (has40) {
                        if (!(tbl->flags & 0x80)) {
                            factor = 2.0f * obj->radius;
                            size = factor * size;
                            result = 240.0f * size / (depth * get_perspective_tan());
                        } else if (!has1) {
                            result = dist;
                        }
                    }
                    break;
                }
            }
        }
    } else {
        if (depth < 1.1920929e-07f) {
            i = 0;
        } else {
            f32 factorB = 2.0f * obj->radius;
            f32 half_height;
            size = factorB * size;
            k = depth * get_perspective_tan();
            half_height = 240.0f;
            for (i = 0; i < draw_lod_count; i++, e++) {
                t = e->threshold / half_height;
                if (size > t * k) {
                    if (has1) {
                        result = 240.0f * size / k;
                        p = tbl->lods + lod_count - 1;
                        prev_threshold = p[-1].threshold;
                        t = (result - prev_threshold) / (p->threshold - prev_threshold);
                        *outF = stage_clamp_lod_fade(t, 0.0f, 1.0f) ;
                    }
                    if (has40) {
                        if (tbl->flags & 0x80) {
                            result = dist;
                        } else if (!has1) {
                            result = 240.0f * size / k;
                        }
                    }
                    break;
                }
            }
        }
    }
    if (e->model != ((void *)0) && i < draw_lod_count) {
        if (coarsest && i != draw_lod_count - 1) {
            s32 j;
            for (j = i; j < draw_lod_count - 1; j++) {
                e++;
                if (!e->model) {
                    e--;
                    break;
                }
            }
        }
        if (has40) {
            f32 last_threshold;
            if (*outF >= 1.0f) {
                p = tbl->lods + count - 1;
                last_threshold = p->threshold;
                t = (last_threshold - result) / (last_threshold - p[-1].threshold);
                *outF = stage_clamp_lod_fade(t, 0.0f, 1.0f);
            }
        }
        if (*outF > 0.0f) {
            if (out_flags != ((void *)0) ) {
                *out_flags = e->flags;
            }
            return e->model;
        }
    }
    if (out_flags != ((void *)0) ) {
        *out_flags = 0;
    }
    return ((void *)0) ;
}

void *stage_select_lod_model_by_table(CourseModelSet *lod_table, u32 *out_flags, f32 *outF, CourseModelSet *threshold_table, f32 scale) { s32 draw_lod_count;
    s32 lod_count;
    CourseModelSet *tbl;
    struct AvModel *obj;
    CourseModelLod *e;
    s32 i;
    s32 has1;
    s32 has40;
    s32 count;
    f32 result;
    f32 depth;
    f32 dist;
    f32 factor;
    f32 t;
    f32 k;
    f32 prev_threshold;
    CourseModelLod *p;
    Vec3 pos;
    *outF = 1.0f;
    obj = lod_table->lods->model;
    if (obj == ((void *)0) ) {
        return ((void *)0) ;
    }
    if (threshold_table != ((void *)0) ) {
        tbl = threshold_table;
    } else {
        tbl = lod_table;
    }
    count = tbl->count;
    has40 = tbl->flags & 0x40;
    e = tbl->lods;
    has1 = tbl->flags & 1;
    lod_count = has40 ? count - 2 : count;
    draw_lod_count = has1 ? lod_count - 1 : lod_count;
    if (tbl->flags & 0x80) {
        result = 0.0f;
    } else {
        result = main_float_max;
    }
    mathutil_mtxA_tf_point(&obj->center, &pos);
    depth = -pos.z;
    if (lod_table->flags & 2) {
        dist = -av_system_mathutil_data->mtxA[2][3];
    } else {
        dist = depth;
    }
    if (threshold_table != ((void *)0) ) {
        dist -= obj->radius;
    }
    if (tbl->flags & 2) {
        if (dist < 1.1920929e-07f) {
            i = 0;
        } else {
            for (i = 0; i < tbl->count; i++, e++) {
                if (dist < e->threshold) {
                    if (has1) {
                        result = dist;
                        p = tbl->lods + lod_count - 1;
                        prev_threshold = p[-1].threshold;
                        t = (dist - prev_threshold) / (p->threshold - prev_threshold);
                        *outF = stage_clamp_lod_fade(t, 0.0f, 1.0f) ;
                    }
                    if (has40) {
                        if (!(tbl->flags & 0x80)) {
                            factor = 2.0f * obj->radius;
                            scale = factor * scale;
                            result = 240.0f * scale / (depth * get_perspective_tan());
                        } else if (!has1) {
                            result = dist;
                        }
                    }
                    break;
                }
            }
        }
    } else {
        if (depth < 1.1920929e-07f) {
            i = 0;
        } else {
            f32 factorB = 2.0f * obj->radius;
            f32 scaled = factorB * scale;
            f32 half_height;
            k = depth * get_perspective_tan();
            half_height = 240.0f;
            for (i = 0; i < draw_lod_count; i++, e++) {
                t = e->threshold / half_height;
                if (scaled > t * k) {
                    if (has1) {
                        result = 240.0f * scaled / k;
                        p = tbl->lods + lod_count - 1;
                        prev_threshold = p[-1].threshold;
                        t = (result - prev_threshold) / (p->threshold - prev_threshold);
                        *outF = stage_clamp_lod_fade(t, 0.0f, 1.0f) ;
                    }
                    if (has40) {
                        if (tbl->flags & 0x80) {
                            result = dist;
                        } else if (!has1) {
                            result = 240.0f * scaled / k;
                        }
                    }
                    break;
                }
            }
        }
    }
    if (e->model != ((void *)0) && i < draw_lod_count) {
        if (threshold_table != ((void *)0) ) {
            obj = stage_get_last_lod_model( (ModelLodTable *)(CourseModelSet *)(lod_table));
        }
        if (has40) {
            f32 last_threshold;
            if (*outF >= 1.0f) {
                p = tbl->lods + count - 1;
                last_threshold = p->threshold;
                t = (last_threshold - result) / (last_threshold - p[-1].threshold);
                *outF = stage_clamp_lod_fade(t, 0.0f, 1.0f);
            }
        }
        if (*outF > 0.0f && obj != ((void *)0) ) {
            if (out_flags != ((void *)0) ) {
                *out_flags = e->flags;
            }
            return obj;
        }
    }
    if (out_flags != ((void *)0) ) {
        *out_flags = 0;
    }
    return ((void *)0) ;
}




intptr_t stage_select_lod_model_unit_scale(void *lod_table) {
    return stage_select_lod_model((CourseModelSet *)lod_table, 0, 0, 1.0f);
}


typedef struct {
    u8 flags_and_name[0x8];
    void *value;
    u32 threshold;
} LodEntry;

void *stage_get_last_lod_model(ModelLodTable *table) {
    s32 index;
    LodEntry *entry;

    index = table->count - 1;
    if ((table->flags & 1) != 0) {
        index--;
    }
    if ((table->flags & 0x40) != 0) {
        index -= 2;
    }
    entry = (LodEntry *)table->entries;
    entry += index;
    return entry->value;
}





void stage_update_object_anims(void) {
    CourseFile **course_file;
    CourseCellState *dst;
    CourseCell *src;
    s32 i;
    BackgroundCurve *anim;
    f32 t;
    f32 len;


    course_file = &stcoli_data;
    dst = stcoli_cell_states;
    i = 0;
    src = (*course_file)->cells;
    while (i < (*course_file)->cell_count) {
        anim = src->anim;
        if (anim != 0) {
            t = stage_state.time;
            if (!(src->anim_flags & 1)) {
                len = src->end - src->start;
                t -= (len * fpscr_floor(t / len));
                t += src->start;
            }
            t /= 60.0f;
            if (anim[0].keys != 0) {
                dst->previous_rot_x = dst->rot_x;
                dst->rot_x = 182.044449f * bg_curve_eval(t, anim[0].count, anim[0].keys);
            }
            if (anim[1].keys != 0) {
                dst->previous_rot_y = dst->rot_y;
                dst->rot_y = 182.044449f * bg_curve_eval(t, anim[1].count, anim[1].keys);
            }
            if (anim[2].keys != 0) {
                dst->previous_rot_z = dst->rot_z;
                dst->rot_z = 182.044449f * bg_curve_eval(t, anim[2].count, anim[2].keys);
            }
            if (anim[3].keys != 0) {
                dst->previous_offset.x = dst->pos.x - src->origin.x;
                dst->pos.x = bg_curve_eval(t, anim[3].count, anim[3].keys);
            }
            if (anim[4].keys != 0) {
                dst->previous_offset.y = dst->pos.y - src->origin.y;
                dst->pos.y = bg_curve_eval(t, anim[4].count, anim[4].keys);
            }
            if (anim[5].keys != 0) {
                dst->previous_offset.z = dst->pos.z - src->origin.z;
                dst->pos.z = bg_curve_eval(t, anim[5].count, anim[5].keys);
            }
            mathutil_mtxA_from_translate(&dst->pos);
            mathutil_mtxA_rotate_z(dst->rot_z);
            mathutil_mtxA_rotate_y(dst->rot_y);
            mathutil_mtxA_rotate_x((s16)(dst->rot_x - src->rot_x));
            mathutil_mtxA_rotate_y(-src->rot_y);
            mathutil_mtxA_rotate_z((s16)-src->rot_z);
            mathutil_mtxA_translate_neg(src);
            mathutil_mtxA_to_mtx(dst->matrix);
            mathutil_mtxA_from_translate(&dst->previous_offset);
            mathutil_mtxA_rotate_z(dst->previous_rot_z);
            mathutil_mtxA_rotate_y(dst->previous_rot_y);
            mathutil_mtxA_rotate_x((s16)(dst->previous_rot_x - src->rot_x));
            mathutil_mtxA_rotate_y(-src->rot_y);
            mathutil_mtxA_rotate_z((s16)-src->rot_z);
            mathutil_mtxA_translate_neg(src);
            mathutil_mtxA_to_mtx(dst->previous_matrix);
        }
        i++;
        dst++;
        src++;
    }
}



// Transforms the centre of each object.
void stage_calc_object_centers(void) {
    CourseCellState *entry;
    CourseCell *cell;
    s32 i;

    i = 0;
    entry = stcoli_cell_states;
    cell = stcoli_data->cells;
    while (i < stcoli_data->cell_count) {
        if (cell->extra != 0) {
            mathutil_mtxA_from_mtx(&entry->matrix);
            mathutil_mtxA_tf_point(cell->extra, &entry->center);
        }
        i++;
        entry++;
        cell++;
    }
}










void stage_calc_fog_anim(f32 time) {
    BackgroundCurve *c;
    f32 hi;
    f32 lo;
    f32 t;
    f32 len;

    c = stcoli_data->fog_curves;
    lo = main_float_max;
    hi = 0.0f;
    if (lo > c[0].keys[0].time) {
        lo = c[0].keys[0].time;
    }
    if (hi < c[0].keys[c[0].count - 1].time) {
        hi = c[0].keys[c[0].count - 1].time;
    }
    if (lo > c[1].keys[0].time) {
        lo = c[1].keys[0].time;
    }
    if (hi < c[1].keys[c[1].count - 1].time) {
        hi = c[1].keys[c[1].count - 1].time;
    }
    if (lo > c[2].keys[0].time) {
        lo = c[2].keys[0].time;
    }
    if (hi < c[2].keys[c[2].count - 1].time) {
        hi = c[2].keys[c[2].count - 1].time;
    }
    if (lo > c[3].keys[0].time) {
        lo = c[3].keys[0].time;
    }
    if (hi < c[3].keys[c[3].count - 1].time) {
        hi = c[3].keys[c[3].count - 1].time;
    }
    if (lo > c[4].keys[0].time) {
        lo = c[4].keys[0].time;
    }
    if (hi < c[4].keys[c[4].count - 1].time) {
        hi = c[4].keys[c[4].count - 1].time;
    }
    lo *= 60.0f;
    hi *= 60.0f;
    t = time - lo;
    len = hi - lo;
    t -= (len * fpscr_floor(t / len));
    t += lo;
    t /= 60.0f;
    stage_course_fog.key.start = bg_curve_eval(t, c[0].count, c[0].keys);
    stage_course_fog.key.end = bg_curve_eval(t, c[1].count, c[1].keys);
    stage_course_fog.key.r = 255.0f * bg_curve_eval(t, c[2].count, c[2].keys);
    stage_course_fog.key.g = 255.0f * bg_curve_eval(t, c[3].count, c[3].keys);
    stage_course_fog.key.b = 255.0f * bg_curve_eval(t, c[4].count, c[4].keys);
}


#ifndef REL_MAIN_REL_SCREEN_EFFECT_H
#define REL_MAIN_REL_SCREEN_EFFECT_H

typedef struct {
    f32 time;  // 2 loads, 1 stores
    u32 frame;  // 2 loads, 2 stores
    s16 course_id;  // 6 loads, 2 stores
    u8 pad_A[0x2];
} StageState;

// screen_effect_image_formats: .data size 0x58, 9 refs from screen_effect.c

// lbl_1_bss_6D600: .bss size 0x20, 6 refs from screen_effect.c
/* Non-owning section view; the original member objects keep their definitions. */

// screen_effect_str_screen_effect_c: .data size 0x44, 6 refs from screen_effect.c (own data block)

// screen_effect_str_non: .data size 0x4, 5 refs from screen_effect.c (own data block)

// light_max_objects: .bss size 0x18, 5 refs from screen_effect.c

// screen_effect_mode_images: .data size 0x108, 5 refs from screen_effect.c


// stage_model_archive: .bss size 0x4, 4 refs from screen_effect.c

// main_float_max: .data size 0x4, 3 refs from screen_effect.c

// lbl_1_bss_6D778: .bss size 0x30, 3 refs from screen_effect.c
typedef struct {
    u8 pad_0[0x18];
    u16 textureCount;  // 2 loads, 0 stores
    u8 pad_1A[0xA];
    u8 *textureObjects;  // 2 loads, 0 stores
} CourseMapModel;

// screen_effect_noise_type: .bss size 0x4, 3 refs from screen_effect.c

// screen_effect_heap: .bss size 0x4, 2 refs from screen_effect.c

// screen_effect_prev_heap: .bss size 0x4, 2 refs from screen_effect.c

// light_scene_def_null: .data size 0x34, 2 refs from screen_effect.c (own data block)

// screen_effect_str_draw_quad_st_wrong: .data size 0x24, 2 refs from screen_effect.c (own data block)

// stage_texture_list: .bss size 0x4, 2 refs from screen_effect.c

// stage_course_map_cameras: .data size 0x508, 1 refs from screen_effect.c (own data block)

#endif  // REL_MAIN_REL_SCREEN_EFFECT_H

/* Averages the bounding-sphere centres of the models without "GRID" in the name and keeps the largest radius.
 * Its own inline function: its locals then take the register order retail has. */
static void stage_calc_select_bounds(void) {
    f32 sum[3] = {0.0f, 0.0f, 0.0f};
    s32 i;
    s32 count;
    f32 scale;
    f32 radius;
    AvModel *model;

    count = 0;
    for (i = 0; i < (s32)stage_model_archive->count; i++) {
        model = stage_model_archive->entries[i].model;
        if (strstr(stage_model_archive->entries[i].name, str_grid) == 0) {
            radius = model->radius > radius ? model->radius : radius;
            count++;
            psvec_add(sum, &model->center, sum);
        }
    }
    scale = 1.0f / count;
    psvec_scale(sum, scale, stage_select_bounds);
    stage_select_bounds[3] = radius;
    stage_select_bounds_size[0] = radius;
    stage_select_bounds_size[1] = 0.0f;
    stage_select_bounds_size[2] = radius;
}

void stage_load(u32 course) {
    LoadArgs args = {0};
    char texture_file[32];
    char file[32];

    if (stage_state.course_id != course) {
        stage_unload();
        if (!stage_is_file_load_disabled()) {
            sprintf(texture_file, "%sst%02d.tpl.lz", "stage/", course);
            sprintf(file, "%sst%02d.gma.lz", "stage/", course);
            stage_texture_list = mdlload_texture_list_lz_unbuffered(texture_file);
            stage_tex_size = av_disp_calc_tex_size(stage_texture_list);
            stage_model_archive = mdlload_model_archive_lz_unbuffered(file, stage_texture_list);
            stage_vtx_num = av_disp_calc_vtx_num(stage_model_archive);
        }
        stcoli_load(course, 1);
        live_camera_load_data();
    }
    if (!stage_skip_background_load) {
        background_load(course);
    }
    args.a = &stage_model_archive;
    args.b = &scene_models[SCENE_MODELS_RACE];
    if (!stage_skip_background_load) {
        args.c = &background_model_archive;
    }
    stcoli_bind_groups(&args);
    stage_state.course_id = course;
    stage_skip_background_load = 0;
    stage_init_objects();
    stage_init_fog();
    stage_find_course_map_model();
    background_init();
    stage_state.frame = 0;
}




// Returns the loaded course number.
s16 stage_get_course_id(void) {
    return stage_state.course_id;
}

AvModelArchive *stage_get_model_archive(void) {
    return stage_model_archive;
}

u8 stage_is_file_load_disabled(void) {
    return stage_file_load_disabled;
}

void stage_preload(s32 stage, int value) {
    char text_a[32];
    char text_b[32];
    sprintf(text_a, "%sst%02d.tpl.lz", "stage/", stage);
    sprintf(text_b, "%sst%02d.gma.lz", "stage/", stage);
    if (value == 0) {
        load_queue_file(text_a, 1);
        load_queue_file(text_b, 1);
        stcoli_preload(stage, 0);
    } else {
        load_queue_file(text_a, 2);
        load_queue_file(text_b, 2);
        stcoli_preload(stage, 1);
    }
    load_set_lock_new_slots(value);
    live_camera_preload_data(stage);
    sprintf(text_a, "enemy_line/line%02d.bin", stage);
    load_queue_file(text_a, 1);
    load_set_lock_new_slots(0);
}

void stage_unlock_files(s32 stage) {
    char texture_path[0x20];
    char model_path[0x20];
    char collision_path[0x20];
    sprintf(texture_path, "%sst%02d.tpl.lz", "stage/", stage);
    sprintf(model_path, "%sst%02d.gma.lz", "stage/", stage);
    sprintf(collision_path, "stage/COLI_COURSE%02d.lz", stage);

    load_unlock_file(texture_path);
    load_unlock_file(model_path);
    load_unlock_file(collision_path);
}



void stage_preload_select(s32 lock) {
    char text_a[0x20];
    char text_b[0x20];
    s32 i;
    s16 index;

    i = 0;
    do {
        index = sels_get_cup_course(race_select.cup, i);
        if (index >= 0) {
            sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", index);
            sprintf(text_b, "%sselst%02d.gma.lz", "stage/", index);
            if (lock == 0) {
                load_queue_file(text_a, 1);
                load_queue_file(text_b, 1);
            } else {
                load_queue_file(text_a, 2);
                load_queue_file(text_b, 2);
            }
        }
        i++;
    } while (i < 6);
}

void stage_load_select(u32 course) {
    char text_a[0x20];
    char text_b[0x20];

    if (stage_state.course_id != course) {
        stage_unload_select();
        sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", course);
        sprintf(text_b, "%sselst%02d.gma.lz", "stage/", course);
        stage_texture_list = mdlload_texture_list_lz(text_a);
        stage_model_archive = mdlload_model_archive_lz(text_b, stage_texture_list);
    }
    if (stage_texture_list != NULL && stage_model_archive != NULL) {
        stage_calc_select_bounds();
    }
    stage_state.course_id = course;
}

// Frees the selst model.
void stage_unload_select(void) {
    if (stage_texture_list != 0 || stage_model_archive != 0) {
        av_frame_wait_draw_done();
    }

    if (stage_texture_list != 0) {
        av_load_free_texture_list(stage_texture_list);
        stage_texture_list = 0;
    }

    if (stage_model_archive != 0) {
        av_load_free_model_archive(stage_model_archive);
        stage_model_archive = 0;
    }

    stage_state.course_id = -1;
}



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


#include "game/scene_work.h"








static inline void stage_draw_select_models(void) {
    s32 i;
    AvModel *model;

    for (i = 0; i < stage_model_archive->count; i++) {
        model = stage_model_archive->entries[i].model;
        if (mode_current == 5) {
            if (strstr(stage_model_archive->entries[i].name, str_grid) == 0) {
                objput_set_mul_color(0.9960784316062927f, 0.800000011920929f, 0.9411764740943909f, 0.8999999761581421f);
                objput_draw_model_immediate(model);
                objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
            }
        } else {
            objput_draw_model_immediate(model);
        }
    }
}

/* Draws the course preview: spinning, or standing and fading in. */
static void stage_draw_select_model(s32 spin) {
    f32 alpha;
    /* Unread retail initializers: no surviving reader. REVIEW NOTE: the two constants sit in .rodata right before
     * this helper's literals, so they are its locals; their names and purpose are unknown. */
    f32 unused_zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    GXColor unused_color = {0x00, 0x40, 0x3A, 0xFF};

    alpha = 1.0f;
    if (stage_state.course_id != -1) {
        if (spin == 0) {
            alpha = (stage_select_spin_angle & 0x3F) / 63.0f;
        }
        mathutil_mtxA_rotate_y((s16)(stage_select_spin_angle + 0x4000));
        mathutil_mtxA_translate_xyz(-stage_select_bounds[0], -stage_select_bounds[1], -stage_select_bounds[2]);
        objput_set_alpha(alpha);
        gxutil_load_pos_nrm_mtxA();
        stage_draw_select_models();
    }
}

void stage_draw_select(s32 lit, s32 spin, u32 x, u32 y, u32 w, u32 h, f32 scale) {
    f32 mtx[3][4];
    f32 viewport[6];
    Vec3 at;
    Vec3 eye;
    u32 sx;
    u32 sy;
    u32 sw;
    u32 sh;
    s32 angle;
    f32 radius;
    f32 half_fov;
    f32 dist;

#if VERSION != VERSION_JPN
    if (screen_is_wide() != 0) {
        x = (u32)(320.0f - (320.0f * (320.0f - x)) / 427.0f);
        w = (u32)((640.0f * w) / 854.0f);
    }
#endif
    if (stage_texture_list == 0 || stage_model_archive == 0) {
        return;
    }
    if (spin != 0) {
        stage_select_spin_angle = (game_frame_count & 0x1FF) << 7;
    } else if ((stage_select_spin_angle & 0x3F) == 0) {
        stage_select_spin_angle = 1;
    } else if ((stage_select_spin_angle & 0x3F) < 63) {
        stage_select_spin_angle += 1;
    }
    mathutil_mtx_copy(av_system_mathutil_data->mtxB, mtx);
    GXGetViewportv(viewport);
    GXGetScissor(&sx, &sy, &sw, &sh);
    save_perspective();
    frustum_save();
    angle = (s16)stage_select_spin_angle + 0x4000;
    eye.x = 0.0f;
    eye.y = mathutil_sin((8192.0f + (4096.0f * mathutil_sin(angle))));
    eye.z = mathutil_sin((16384.0f + (8192.0f + (4096.0f * mathutil_sin(angle)))));
    radius = stage_select_bounds[3];
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    set_perspective(55.0f, 1.2f, 0.1f, 90000.0f);
    GXSetViewport(x, y, w, h, 0.0f, 1.0f);
    gx_cache_set_scissor(x, y, w, h);
    half_fov = 5006.22216796875f;
    dist = (scale * radius) / mathutil_tan(half_fov);
    psvec_sub(&eye, &at, &game_scene_work->scratchVec);
    mathutil_vec_normalize_len(&game_scene_work->scratchVec);
    psvec_scale_add(&at, &game_scene_work->scratchVec, dist, &eye);
    mathutil_mtxA_from_view_look_at((Vec3 *)&eye, (Vec3 *)&at);
    mathutil_mtxA_to_mtxB();
    if (lit != 0) {
        CalcSingleLight(&light_menu_def);
    }
    stage_draw_select_model(spin);
    frustum_restore();
    restore_perspective();
    gx_cache_set_scissor(sx, sy, sw, sh);
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    mathutil_mtx_copy(mtx, av_system_mathutil_data->mtxB);
}


/* LOST CODE (docs/LOST_CODE.md): the function that used these two strings is gone. Only the strings are left.
 * STRIPPED-FUNCTION STAND-IN, not original code: keeps two .data strings that no function in any region
 * reads, most likely of a function the link stripped. */
static void screen_effect_b_data_tail(const char **s) {
    s[0] = "FC";
    s[1] = "ROAD_MDL_NOCOLI";
}
