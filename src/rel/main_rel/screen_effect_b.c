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







typedef float f32;

typedef unsigned char u8;

struct fn_1_7A240_lbl_1_rodata_3278 {
u8 pad_0[0x54];
f32 unk_54;
u8 pad_58[0x18];
f32 unk_70;
u8 pad_74[0xC];
f32 unk_80;
u8 pad_84[0x28];
f32 unk_AC;
f32 unk_B0;
};

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;




typedef struct { u8 unk_00[8]; u32 unk_08,unk_0C,unk_10; f32 unk_14; } Sig_fn_1_556F8_Fn1_556F8Object;

typedef Sig_fn_1_556F8_Fn1_556F8Object Sig_fn_1_5575C_Fn1_5575CObject;

typedef struct Sig_fn_80036070_Fn80036070Data {
    u32 flags;
    u8 pad_04[4];
    u32 dimensions;
    u32 scaled_value;
    u8 pad_10[4];
    u32 value_14;
    u8 pad_18[7];
    u8 enabled;
} Sig_fn_80036070_Fn80036070Data;












typedef struct {
    u32 flags;
    s32 count;
    void *entries;
} EffectTable;



typedef struct {
    void *a;
    void *b;
    void *c;
    u32 d;
} LoadArgs;

typedef Sig_fn_1_556F8_Fn1_556F8Object Sig_fn_1_5575C_Fn1_5575CObject;
extern void fn_1_4E638(s32 arg);
extern s32 fn_8006FDEC(void);
extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);
extern void fn_1_9A864(void);
extern u8 fn_1_7B074(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void stcoli_unload(void);
extern void fn_1_FA84(void);
extern intptr_t fn_1_79C88(CourseModelSet *manager, u32 *out, s32 reverse, f32 value);
extern void stcoli_preload(s32 stage, int arg1);
extern void fn_1_46EA8(u32 value);
extern void fn_1_12620(s32 arg0);
extern s32 fn_1_46DC4(const char *path);
extern s16 fn_1_6B48(s32 index);
extern s32 fn_1_6F84(void);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern void fn_1_7A6B4(void);
extern void fn_1_7AA50(f32 time);
extern void fn_1_7A9B8(void);
extern void fn_1_862D4(int index, Vec3 *out);
extern u32 fn_1_56018(s32 enable);
extern intptr_t fn_1_7A648(void *arg0);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x(s16);
#else
extern void mathutil_mtxA_rotate_x(s32);
#endif
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_y(s16);
#else
extern void mathutil_mtxA_rotate_y(s32);
#endif
extern void fn_1_556F8(Sig_fn_1_556F8_Fn1_556F8Object *);
extern void fn_1_5575C(Sig_fn_1_5575C_Fn1_5575CObject *);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_z(s16);
#else
extern void mathutil_mtxA_rotate_z(s32);
#endif

extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51990(void *obj);
extern void fn_1_D07E0(f32 arg0, f32 arg1, f32 arg2);
extern void GXGetTexObjAll(const Sig_fn_80036070_Fn80036070Data *, u32 *, u16 *, u16 *, u32 *, u32 *, u32 *, u8 *);
extern void fn_8006F120(Vec3 *arg0, Vec3 *arg1);
extern f32 fn_8006F774(f32 arg0, f32 arg1);
#include "mathutil_data.h"
#ifdef __MWERKS__
extern s8 camera_get_state(void);
#else
extern s32 camera_get_state(void);
#endif
extern u8 fn_1_5348(void);
extern void frustum_save(void);
extern void fn_1_7926C(s32 arg0);
extern void frustum_restore(void);
extern void fn_80072270(f32 *);
extern void FogInit(void);
extern AvModelArchive *lbl_1_bss_384B4;
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40();
extern u32 fn_80077BD4();
extern void stcoli_load(s32 course, s32 initModels);
extern void fn_1_F6A8(void);
extern void fn_1_9AABC(int mode);
extern void stcoli_bind_groups(void *);
extern u16 fn_1_12EF24(s16 value, s16 index);
extern void fn_1_7B4C0(void);
extern void *fn_1_D38C4(void *name);
extern void *fn_1_D35D4(void *name, void *user);
#include "game/game_main.h"
extern s8 fn_1_A5DC4(void);
extern void save_perspective(void);
#ifdef __MWERKS__
extern f32 lbl_8006D188(s16);
#else
extern f32 lbl_8006D188(s32);
#endif
extern void set_perspective(f32 fovy, f32 aspect, f32 near, f32 far);
extern void CalcSingleLight(void *value);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void restore_perspective(void);
extern f32 get_perspective_tan(void);
extern void *fn_1_7A67C(EffectTable *table);



typedef struct ScreenFxEntry {
    s8 key;
    s8 type;
    u8 pad_2[2];
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 pad_F;
} ScreenFxEntry;

const ScreenFxEntry lbl_1_rodata_3278[5] = {
    { 4, 5, { 0, 0 }, -200.0f, 1000.0f, 0x00, 0x6E, 0x96, 0 },
    { 8, 5, { 0, 0 }, -200.0f, 2000.0f, 0x0A, 0x0A, 0x28, 0 },
    { 7, 4, { 0, 0 }, 0.0f, 3000.0f, 0x17, 0x1A, 0x1D, 0 },
    { 12, 2, { 0, 0 }, 0.0f, 820.0f, 0x6E, 0x78, 0x79, 0 },
    { -1, 4, { 0, 0 }, 0.0f, 100.0f, 0, 0, 0, 0 },
};

/* Owned .data and .bss for screen_effect_b.c */
u8 *lbl_1_data_1DEF0[45] __attribute__((aligned(8))) = {
    (u8 *)"NON",
    (u8 *)"MASTER RECV",
    (u8 *)"MASTER SEND",
    (u8 *)"SLAVE SEND",
    (u8 *)"SLAVE RECV",
    (u8 *)"INIT",
    (u8 *)"TEST",
    (u8 *)"TESTEND",
    (u8 *)"SETUP",
    (u8 *)"SETUP_DONE",
    (u8 *)"SETUP_COUNTER",
    (u8 *)"SETUP_CNT_DONE",
    (u8 *)"UNLINK",
    (u8 *)"COIN",
    (u8 *)"ENTRY_WAIT",
    (u8 *)"CHALLENGER",
    (u8 *)"CHALLENGER_OK",
    (u8 *)"ENTRY",
    (u8 *)"ENTRY_OK",
    (u8 *)"SINGLECHECK",
    (u8 *)"SINGLECHECK_OK",
    (u8 *)"COURSE",
    (u8 *)"COURSE_OK",
    (u8 *)"COURSE_DATA",
    (u8 *)"COURSE_DATA_OK",
    (u8 *)"MACHINE",
    (u8 *)"MACHINE_OK",
    (u8 *)"CONFIG",
    (u8 *)"CONFIG_OK",
    (u8 *)"COUNTERADJUST",
    (u8 *)"LINKWAIT",
    (u8 *)"LINKWAITOK",
    (u8 *)"LINKSEL",
    (u8 *)"LINKDELIVERYSTART",
    (u8 *)"LINKDELIVERY",
    (u8 *)"LINKDELIVERYOK",
    (u8 *)"LINKSELOK",
    (u8 *)"COURSEVIEW",
    (u8 *)"COURSEVIEW_OK",
    (u8 *)"LINKREQ",
    (u8 *)"LINKSTANDBY",
    (u8 *)"LINKOK",
    (u8 *)"LINK",
    (u8 *)"PAUSE",
    (u8 *)"ERROR"
};

Obj_1_data_1DFA4 lbl_1_data_1DFA4 __attribute__((aligned(4))) = {
    0.0f,
    0x00000000U,
    -1,
    {0x00U, 0x00U}
};

typedef struct fn_1_7926C_Entry {
    f32 unk_0;
    f32 unk_4[3];
    f32 unk_10[3];
} fn_1_7926C_Entry;
fn_1_7926C_Entry lbl_1_data_1DFB0[46] __attribute__((aligned(8))) = {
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

static u8 s_bss_6D600 __attribute__((aligned(32))) = 0;
static u8 s_bss_6D601 = 0;
FogChannel lbl_1_bss_6D620[4] __attribute__((aligned(32)));
static FogChannel lbl_1_bss_6D680[4];
static FogChannel lbl_1_bss_6D6E0[4];
static FogChannel lbl_1_bss_6D740;
FogChannel lbl_1_bss_6D758 __attribute__((aligned(8)));
struct AvTextureList *lbl_1_bss_6D770 __attribute__((aligned(16)));
AvModelArchive *lbl_1_bss_6D774 __attribute__((aligned(4)));
static Obj_1_bss_6D778_At0 *s_bss_6D778 __attribute__((aligned(8)));
static f32 lbl_1_bss_6D77C[4];
static f32 lbl_1_bss_6D78C[3];
static s32 lbl_1_bss_6D798;
static u32 lbl_1_bss_6D79C;
static u32 lbl_1_bss_6D7A0;
static u32 lbl_1_bss_6D7A4;


#include "game/main_rel/car_types.h"
/* game/vec3.h: inlined above */

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



static inline int fade_more(u32 channel, s32 *arg) {
    u32 count = fn_1_58C4();
    *arg = channel;
    return channel < count;
}

void StageCalc(void) {
    FogChannel *cur;
    FogChannel *prev;
    FogChannel *next;
    u32 i;
    s32 idx;
    FogChannel *src;
    f32 t;
    f32 s;
    Vec3f pos;

    if (lbl_1_data_1DFA4.unk_8 != -1) {
        lbl_1_data_1DFA4.unk_0 = (s32)lbl_1_data_1DFA4.unk_4;
        fn_1_7A6B4();
        fn_1_7A9B8();
        if (lbl_1_bss_3BE0 != NULL) {
            if (lbl_1_bss_3BE0->fog_curves != 0) {
                fn_1_7AA50(lbl_1_data_1DFA4.unk_0);
            }
            cur = lbl_1_bss_6D620;
            prev = lbl_1_bss_6D680;
            next = lbl_1_bss_6D6E0;
            for (i = 0; fade_more(i, &idx); cur++, prev++, next++, i++) {
                idx = fn_1_6B48(idx);
                if (idx >= 0) {
                    if (fn_1_6F84() != 0) {
                        fn_1_681C((u8)i, (u32 *)&pos);
                    } else {
                        fn_1_862D4(idx, (Vec3 *)((Triple *)&pos));
                    }
                    if (fn_1_1FB80( (void *)(Vec3f *)(&pos), 0x4000) & 0x4000) {
                        src = &lbl_1_bss_6D740;
                    } else {
                        src = &lbl_1_bss_6D758;
                    }
                } else {
                    src = &lbl_1_bss_6D758;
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
                    cur->key.unk_10 = (next->key.type == prev->key.type) ? 0 : 32;
                }
                if (next->key.enabled != 0) {
                    *next = *src;
                }
                src = cur->src;
                if (cur->key.unk_10 < 32) {
                    cur->key.unk_10++;
                } else {
                    cur->key.enabled = src->key.enabled;
                }
                t = cur->key.unk_10 / 32.0f;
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
        lbl_1_data_1DFA4.unk_4++;
    }
}




void StageDisp(void) {
    CourseFile **v0;
    u32 v4;
    CourseCellState *v3;
    CourseCell *v1;
    u32 v11;
    CourseModelSet **v10;
    CourseInstance *v18;
    Obj_1_data_2A7E0 *v2;
    uintptr_t v14;
    f32 v6,v16,v20;
    if(lbl_1_data_1DFA4.unk_8 != -1) {
        v0=&lbl_1_bss_3BE0;
        if(*v0) {
            v1=(*v0)->cells;
            v3=lbl_1_bss_3BE4;
            v2=&lbl_1_data_2A7E0;
            v4=0;
            while(v4 < (*v0)->cell_count) {
                if(v4==0) lbl_8006DCA4();
                else lbl_8006DFE8(v3->matrix);
                fn_80072558();
                v10=v1->models;
                v11=0;
                while(v11 < v1->model_count) {
                    v14=fn_1_7A648(*v10);
                    if(v14) {
                        if(v1->uv_scroll[0] || v1->uv_scroll[1] || v1->uv_scroll[2] || v1->uv_scroll[3]) {
                            v20 = 0.0166666675f;
{
    s32 v12;
                            v12=0;
                            do {
                                f32 *v15=v1->uv_scroll[v12];
                                if(v15) {
                                    v16=v20*v2->unk_1C[0];
                                    fn_1_5616C(v12,v15[0]*v16,v15[1]*v16);
                                }
                                v12++;
                            }while(v12<4);
}
                            fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                            fn_1_56018(0);
                        } else fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                    }
                    v11++; v10++;
                }
                v18=(*v0)->cells[v4].instances;
                lbl_8006DAEC();
                v11=0;
                while(v11 < (*v0)->cells[v4].instance_count) {
                    lbl_8006DBE4();
                    lbl_8006E0A4(&v18->pos);
                    mathutil_mtxA_rotate_z(v18->rot_z);
                    mathutil_mtxA_rotate_y(v18->rot_y);
                    mathutil_mtxA_rotate_x(v18->rot_x);
                    lbl_8006E13C(&v18->scale);
                    v6=v18->scale.x>v18->scale.y?v18->scale.x:v18->scale.y;
                    v20=v18->scale.z>v6?v18->scale.z:v6;
                    fn_1_55FC4(v20);
                    {uintptr_t v8=fn_1_79C88(v18->models, 0, 0, v20);
                    if(v8) fn_1_5575C((Sig_fn_1_5575C_Fn1_5575CObject *)v8);}
                    v11++; v18++;
                }
                lbl_8006DC20();
                v4++; v3++; v1++;
            }
        }
    }
}




// Release the active screen-effect resources and reset the effect state.
void fn_1_79100(void) {
    fn_1_9A864();

    if (!fn_1_7B074()) {
        if (lbl_1_bss_6D770 != 0 || lbl_1_bss_6D774 != 0) {
            fn_8006FDEC();
        }

        if (lbl_1_bss_6D770 != 0) {
            fn_80071718(lbl_1_bss_6D770);
            lbl_1_bss_6D770 = 0;
        }

        if (lbl_1_bss_6D774 != 0) {
            fn_800711A8(lbl_1_bss_6D774);
            lbl_1_bss_6D774 = 0;
        }
    }

    stcoli_unload();
    fn_1_FA84();
    lbl_1_data_1DFA4.unk_8 = -1;
}

/* Finds the model whose name has the C??_MAP form. */
static inline void screen_effect_find_map(AvModelArchive *models) {
    s32 i;
    const u8 *name;
    AvModelEntry *entries;

    for (i = 0; i < (s32)models->count; i++) {
        entries = models->entries;
        name = (const u8 *)entries[i].name;
        if (name[0] == 'C' && name[3] == '_' && name[4] == 'M' && name[5] == 'A' && name[6] == 'P' &&
            name[7] == '\0') {
            s_bss_6D778 = (Obj_1_bss_6D778_At0 *)entries[i].model;
            return;
        }
    }
}

void fn_1_791B0(void) {
    s_bss_6D778 = 0;
    if (lbl_1_data_1DFA4.unk_8 >= 0 && lbl_1_bss_6D774 != 0) {
        screen_effect_find_map(lbl_1_bss_6D774);
    }
}







void fn_1_7926C(s32 arg0) {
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
    fn_1_7926C_Entry *entry;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 dx;
    f32 dy;
    s32 idx;

    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    fn_80074188(0, 0, 640, 480);
    fn_1_4E638(0);

    if (arg0 != 0) {
        packet = lbl_1_rodata_26F8;
        packet.image = VERSION_SELECT(0x9458, 0x9458, 0x9457);
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z += 0.03f;
        packet.alpha = 0.75f;
        fn_1_4F734(&packet);
    }

    if (s_bss_6D778->unk_18 > 1) {
        GXGetTexObjAll((const Sig_fn_80036070_Fn80036070Data *)(s_bss_6D778->unk_24 + 0x20),
                    &texture2, &width, &height, &format, &unused14, &unused10, &flag);
        texture2 += 0x80000000;
        packet2 = lbl_1_rodata_26F8;
        packet2.x = 0.0f;
        packet2.y = 0.0f;
        packet2.z += 0.02f;
        packet2.flags |= 0x800000;
        packet2.format = format;
        packet2.width = width;
        packet2.height = height;
        packet2.pixels = (void *)(uintptr_t)texture2;
    }

    GXGetTexObjAll((const Sig_fn_80036070_Fn80036070Data *)s_bss_6D778->unk_24,
                &texture, &width, &height, &format, &unused14, &unused10, &flag);
    texture += 0x80000000;
    packet = lbl_1_rodata_26F8;

    if (arg0 != 0) {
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

    if (s_bss_6D778->unk_18 > 1) {
        fn_1_51914(&packet2);
        fn_1_51990(&packet);
    }
    fn_1_4F734(&packet);

    idx = lbl_1_data_1DFA4.unk_8;
    idx = ((u32)idx < 46) ? idx : 0;
    entry = &lbl_1_data_1DFB0[idx];
    fn_8006F120((Vec3 *)entry->unk_4, (Vec3 *)entry->unk_10);
    fn_8006F774(width * packet.scale_x, height * packet.scale_y);
    fn_1_D07E0(entry->unk_0, x, y);
    fn_8006F774(640.0f, 480.0f);
}






void fn_1_79654(void) {
    f32 mtx[3][4];
    f32 proj[6];
    f32 vp[7];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 mode;
    u32 i;
    s8 state;

    if ((lbl_1_bss_960 == 2 || lbl_1_bss_960 == 9) && s_bss_6D778 != 0) {
        mode = 0;
        state = camera_get_state();
        if (state == 0) {
            if ((lbl_1_data_3D544[0] >> 23) & 1) {
                mode = 1;
            }
        } else if (state == 7 || (state == 6 && fn_1_5348() == 4)) {
            for (i = 0; i < fn_1_58C4(); i++) {
                if ((lbl_1_data_3D544[i] >> 23) & 1) {
                    mode = fn_1_58C4();
                }
            }
        }
        if (mode == 1 || (u8)(mode - 3) <= 1) {
            lbl_8006DD14(lbl_801A6D00->mtxB, mtx);
            GXGetViewportv(proj);
            GXGetScissor(&a, &b, &c, &d);
            GXGetProjectionv(vp);
            frustum_save();
            fn_1_7926C(mode == 3 || mode == 4);
            frustum_restore();
            fn_80072270(vp);
            fn_80074188(a, b, c, d);
            GXSetViewport(proj[0], proj[1], proj[2], proj[3], proj[4], proj[5]);
            lbl_8006DD14(mtx, lbl_801A6D00->mtxB);
        }
    }
}




void fn_1_79810(void) {
    u32 source_flags;
    CourseCellState *dst;
    CourseCell *src;
    s32 i;

    dst = lbl_1_bss_3BE4;
    src = lbl_1_bss_3BE0->cells;
    for (i = 0; i < lbl_1_bss_3BE0->cell_count; i++, src++, dst++) {
        source_flags = dst->unk_9C;
        fn_80008BEC(dst, 0, 0xa0);
        dst->unk_9C = source_flags;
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
        lbl_8006D758();
        lbl_8006DB74(dst->matrix);
        lbl_8006E0C8(&src->origin);
        lbl_8006DB74(dst->previous_matrix);
        if (src->extra != 0) {
            dst->unk_98 = src->extra->unk_0C;
        }
        dst->flags |= src->flags;
    }
}









/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



static inline void fx_reset(FogChannel *e) {
    e->key.enabled = 0;
    e->key.type = 5;
    e->key.start = 0.0f;
    e->key.end = 100.0f;
    e->key.r = 0;
    e->key.g = 0;
    e->key.b = 0;
}

void fn_1_79948(void) {
    FogChannel *e;
    const ScreenFxEntry *ent;
    s32 i;

    if (lbl_1_bss_3BE0 != NULL && lbl_1_bss_3BE0->fog_curves != 0) {
        lbl_1_bss_6D758.key.enabled = 1;
        lbl_1_bss_6D758.key.type = lbl_1_bss_3BE0->fog_type != 0 ? *lbl_1_bss_3BE0->fog_type : 4;
        fn_1_7AA50(0.0f);
    } else {
        fx_reset(&lbl_1_bss_6D758);
    }

    e = &lbl_1_bss_6D740;
    fx_reset(e);
    for (ent = lbl_1_rodata_3278; ent->key != -1; ent++) {
        if (ent->key == lbl_1_data_2A7E0.unk_0) {
            e->key.enabled = 1;
            lbl_1_bss_6D740.key.type = ent->type;
            e->key.start = ent->unk_4;
            e->key.end = ent->unk_8;
            e->key.r = ent->unk_C;
            e->key.g = ent->unk_D;
            e->key.b = ent->unk_E;
        }
    }

    for (i = 0; i < 4; i++) {
        lbl_1_bss_6D620[i] = lbl_1_bss_6D758;
        lbl_1_bss_6D620[i].src = &lbl_1_bss_6D758;
        lbl_1_bss_6D620[i].key.unk_10 = 0x20;
        lbl_1_bss_6D680[i] = lbl_1_bss_6D620[i];
        lbl_1_bss_6D6E0[i] = lbl_1_bss_6D620[i];
    }
    FogInit();
}



typedef struct {
    u8 unk00[0x8];
    f32 angle;
} EffectResult;



intptr_t fn_1_79C88(CourseModelSet *manager, u32 *out, s32 reverse, f32 value) {
    AvModel *data;
    f32 *rodata = (((f32 *)&lbl_1_rodata_3278));
    CourseModelLod *node;
    EffectResult result;
    f32 phase;
    f32 limit;
    f32 factor;
    f32 tmp;
    s32 index;
    s32 i;

    node = manager->lods;
    data = node->model;
    if (((0) == data)) {
        return 0;
    }

    lbl_8006E1B0(&data->center, &result);
    phase = -result.angle;
    limit = -lbl_801A6D00->mtxA[2][3];
    if ((manager->flags & 2) != 0) {
        if (limit < 1.1920929e-07f) {
            index = 0;
        } else {
            index = 0;
            while (index < manager->count) {
                if (limit < node->threshold) {
                    break;
                }
                index++;
                node++;
            }
        }
    } else {
        if (phase < 1.1920929e-07f) {
            index = 0;
        } else {
            tmp = 2.0f * data->radius;
            value = tmp * value;
            factor = phase * get_perspective_tan();
            index = 0;
            while (index < manager->count) {
                if (value > node->threshold / 240.0f * factor) {
                    break;
                }
                index++;
                node++;
            }
        }
    }

    if (node->model != 0 && index < manager->count) {
        if (reverse != 0) {
            for (i = index; i < manager->count; i++) {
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

static inline f32 effect_clamp_final(f32 low, f32 high, f32 value)
{
if (value < low) {
return low;
} else {
return value > high ? high : value;
}
}
void *fn_1_79E54(CourseModelSet *arg0, u32 *outId, f32 *outF, s32 advance, f32 scale) { s32 n31;
s32 n30;
const struct fn_1_7A240_lbl_1_rodata_3278 *c;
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
f32 blend;
f32 factor;
f32 t;
f32 k;
f32 prevTime;
CourseModelLod *p;
Vec3 pos;
blend = scale;
c = (const struct fn_1_7A240_lbl_1_rodata_3278 *)&lbl_1_rodata_3278;
*outF = c->unk_54;
e = arg0->lods;
obj = e->model;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
tbl = arg0;
count = tbl->count;
has40 = tbl->flags & 0x40;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = c->unk_70;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0(&obj->center, &pos);
depth = -pos.z;
dist = -lbl_801A6D00->mtxA[2][3];
if (tbl->flags & 2) {
if (dist < c->unk_AC) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->threshold) {
if (has1) {
result = dist;
p = tbl->lods + n30 - 1;
prevTime = p[-1].threshold;
t = (dist - prevTime) / (p->threshold - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = c->unk_B0 * obj->radius;
blend = factor * blend;
result = c->unk_80 * blend / (depth * get_perspective_tan());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < c->unk_AC) {
i = 0;
} else {
f32 factorB = c->unk_B0 * obj->radius;
f32 inv;
blend = factorB * blend;
k = depth * get_perspective_tan();
inv = c->unk_80;
for (i = 0; i < n31; i++, e++) {
t = e->threshold / inv;
if (blend > t * k) {
if (has1) {
result = c->unk_80 * blend / k;
p = tbl->lods + n30 - 1;
prevTime = p[-1].threshold;
t = (result - prevTime) / (p->threshold - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = c->unk_80 * blend / k;
}
}
break;
}
}
}
}
if (e->model != ((void *)0) && i < n31) {
if (advance && i != n31 - 1) {
    s32 j;
    for (j = i; j < n31 - 1; j++) {
        e++;
        if (!e->model) {
            e--;
            break;
        }
    }
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = c->unk_54)) {
p = tbl->lods + count - 1;
endTime = p->threshold;
t = (endTime - result) / (endTime - p[-1].threshold);
bounds.low = c->unk_70;
*outF = effect_clamp_final(bounds.low, bounds.high, t);
}
}
if (*outF > c->unk_70) {
if (outId != ((void *)0) ) {
*outId = e->flags;
}
return e->model;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}

void *fn_1_7A240(CourseModelSet *arg0, u32 *outId, f32 *outF, CourseModelSet *arg3, f32 scale) { s32 n31;
s32 n30;
const struct fn_1_7A240_lbl_1_rodata_3278 *c;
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
f32 prevTime;
CourseModelLod *p;
Vec3 pos;
c = (const struct fn_1_7A240_lbl_1_rodata_3278 *)&lbl_1_rodata_3278;
*outF = c->unk_54;
obj = arg0->lods->model;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
if (arg3 != ((void *)0) ) {
tbl = arg3;
} else {
tbl = arg0;
}
count = tbl->count;
has40 = tbl->flags & 0x40;
e = tbl->lods;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = c->unk_70;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0(&obj->center, &pos);
depth = -pos.z;
if (arg0->flags & 2) {
dist = -lbl_801A6D00->mtxA[2][3];
} else {
dist = depth;
}
if (arg3 != ((void *)0) ) {
dist -= obj->radius;
}
if (tbl->flags & 2) {
if (dist < c->unk_AC) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->threshold) {
if (has1) {
result = dist;
p = tbl->lods + n30 - 1;
prevTime = p[-1].threshold;
t = (dist - prevTime) / (p->threshold - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = c->unk_B0 * obj->radius;
scale = factor * scale;
result = c->unk_80 * scale / (depth * get_perspective_tan());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < c->unk_AC) {
i = 0;
} else {
f32 factorB = c->unk_B0 * obj->radius;
f32 scaled = factorB * scale;
f32 inv;
k = depth * get_perspective_tan();
inv = c->unk_80;
for (i = 0; i < n31; i++, e++) {
t = e->threshold / inv;
if (scaled > t * k) {
if (has1) {
result = c->unk_80 * scaled / k;
p = tbl->lods + n30 - 1;
prevTime = p[-1].threshold;
t = (result - prevTime) / (p->threshold - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = c->unk_80 * scaled / k;
}
}
break;
}
}
}
}
if (e->model != ((void *)0) && i < n31) {
if (arg3 != ((void *)0) ) {
obj = fn_1_7A67C( (EffectTable *)(CourseModelSet *)(arg0));
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = c->unk_54)) {
p = tbl->lods + count - 1;
endTime = p->threshold;
t = (endTime - result) / (endTime - p[-1].threshold);
bounds.low = c->unk_70;
*outF = effect_clamp_final(bounds.low, bounds.high, t);
}
}
if (*outF > c->unk_70 && obj != ((void *)0) ) {
if (outId != ((void *)0) ) {
*outId = e->flags;
}
return obj;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}




intptr_t fn_1_7A648(void *arg0) {
    return fn_1_79C88((CourseModelSet *)arg0, 0, 0, 1.0f);
}


typedef struct {
    u8 unk00[0x8];
    void *value;
    u32 unk0c;
} EffectEntry;

void *fn_1_7A67C(EffectTable *table) {
    s32 index;
    EffectEntry *entry;

    index = table->count - 1;
    if ((table->flags & 1) != 0) {
        index--;
    }
    if ((table->flags & 0x40) != 0) {
        index -= 2;
    }
    entry = (EffectEntry *)table->entries;
    entry += index;
    return entry->value;
}





void fn_1_7A6B4(void) {
    CourseFile **manager;
    CourseCellState *dst;
    CourseCell *src;
    s32 i;
    BackgroundCurve *anim;
    f32 t;
    f32 len;


    manager = &lbl_1_bss_3BE0;
    dst = lbl_1_bss_3BE4;
    i = 0;
    src = (*manager)->cells;
    while (i < (*manager)->cell_count) {
        anim = src->anim;
        if (anim != 0) {
            t = lbl_1_data_1DFA4.unk_0;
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
            lbl_8006D7DC(&dst->pos);
            mathutil_mtxA_rotate_z(dst->rot_z);
            mathutil_mtxA_rotate_y(dst->rot_y);
            mathutil_mtxA_rotate_x(dst->rot_x - src->rot_x);
            mathutil_mtxA_rotate_y(-src->rot_y);
            mathutil_mtxA_rotate_z(-src->rot_z);
            lbl_8006E0C8(src);
            lbl_8006DB74(dst->matrix);
            lbl_8006D7DC(&dst->previous_offset);
            mathutil_mtxA_rotate_z(dst->previous_rot_z);
            mathutil_mtxA_rotate_y(dst->previous_rot_y);
            mathutil_mtxA_rotate_x(dst->previous_rot_x - src->rot_x);
            mathutil_mtxA_rotate_y(-src->rot_y);
            mathutil_mtxA_rotate_z(-src->rot_z);
            lbl_8006E0C8(src);
            lbl_8006DB74(dst->previous_matrix);
        }
        i++;
        dst++;
        src++;
    }
}



// Resets the active screen-effect entries and releases each attached resource.
void fn_1_7A9B8(void) {
    CourseCellState *entry;
    CourseCell *effect;
    s32 i;

    i = 0;
    entry = lbl_1_bss_3BE4;
    effect = lbl_1_bss_3BE0->cells;
    while (i < lbl_1_bss_3BE0->cell_count) {
        if (effect->extra != 0) {
            lbl_8006DBAC(&entry->matrix);
            lbl_8006E1B0(effect->extra, &entry->unk_8C);
        }
        i++;
        entry++;
        effect++;
    }
}










void fn_1_7AA50(f32 time) {
    BackgroundCurve *c;
    f32 hi;
    f32 lo;
    f32 t;
    f32 len;

    c = lbl_1_bss_3BE0->fog_curves;
    lo = lbl_1_data_4;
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
    lbl_1_bss_6D758.key.start = bg_curve_eval(t, c[0].count, c[0].keys);
    lbl_1_bss_6D758.key.end = bg_curve_eval(t, c[1].count, c[1].keys);
    lbl_1_bss_6D758.key.r = 255.0f * bg_curve_eval(t, c[2].count, c[2].keys);
    lbl_1_bss_6D758.key.g = 255.0f * bg_curve_eval(t, c[3].count, c[3].keys);
    lbl_1_bss_6D758.key.b = 255.0f * bg_curve_eval(t, c[4].count, c[4].keys);
}


#ifndef REL_MAIN_REL_SCREEN_EFFECT_H
#define REL_MAIN_REL_SCREEN_EFFECT_H


// Generated by `fzgx headers --module main_rel --tu screen_effect.c`: globals of screen_effect.c (referenced by its
// functions or living in its .data block), layouts recovered from every access in the module.

// lbl_1_bss_6C8EC: .bss size 0x860, 10 refs from screen_effect.c

// lbl_1_data_1DFA4: .data size 0xC, 10 refs from screen_effect.c (own data block)
typedef struct {
    f32 unk_0;  // 2 loads, 1 stores
    u32 unk_4;  // 2 loads, 2 stores
    s16 unk_8;  // 6 loads, 2 stores
    u8 pad_A[0x2];
} Obj_1_data_1DFA4;

// lbl_1_data_1D960: .data size 0x58, 9 refs from screen_effect.c

// lbl_1_bss_6D600: .bss size 0x20, 6 refs from screen_effect.c
/* Non-owning section view; the original member objects keep their definitions. */

// lbl_1_data_1DAC0: .data size 0x44, 6 refs from screen_effect.c (own data block)

// lbl_1_data_1DCF0: .data size 0x4, 5 refs from screen_effect.c (own data block)

// lbl_1_bss_6D7A8: .bss size 0x18, 5 refs from screen_effect.c

// lbl_1_data_1D9B8: .data size 0x108, 5 refs from screen_effect.c

// lbl_1_bss_6D14C: .bss size 0x5C, 5 refs from screen_effect.c

// lbl_1_bss_6D774: .bss size 0x4, 4 refs from screen_effect.c

// lbl_1_data_4: .data size 0x4, 3 refs from screen_effect.c

// lbl_1_bss_6D778: .bss size 0x30, 3 refs from screen_effect.c
typedef struct {
    u8 pad_0[0x18];
    u16 unk_18;  // 2 loads, 0 stores
    u8 pad_1A[0xA];
    u8 *unk_24;  // 2 loads, 0 stores
} Obj_1_bss_6D778_At0;

// lbl_1_bss_6C8D8: .bss size 0x4, 3 refs from screen_effect.c

// lbl_1_bss_6C8E4: .bss size 0x4, 2 refs from screen_effect.c

// lbl_1_bss_6C8E8: .bss size 0x4, 2 refs from screen_effect.c

// lbl_1_data_1E558: .data size 0x34, 2 refs from screen_effect.c (own data block)

// lbl_1_data_1DB9C: .data size 0x24, 2 refs from screen_effect.c (own data block)

// lbl_1_bss_6D770: .bss size 0x4, 2 refs from screen_effect.c

// jumptable_1_data_1DBC0: .data size 0x94, 1 refs from screen_effect.c (own data block)

// lbl_1_data_1DFB0: .data size 0x508, 1 refs from screen_effect.c (own data block)

// lbl_1_data_1E5C0: .data size 0x34, 1 refs from screen_effect.c (own data block)

// str_grid: .data size 0xA0, 1 refs from screen_effect.c (own data block)

// jumptable_1_data_1DB04: .data size 0x98, 1 refs from screen_effect.c (own data block)

// lbl_1_data_1DC80: .data size 0x48, 1 refs from screen_effect.c (own data block)

// jumptable_1_data_1DCC8: .data size 0x28, 1 refs from screen_effect.c (own data block)

#endif  // REL_MAIN_REL_SCREEN_EFFECT_H




static void fn_1_7B2E8_bounds(void) {
    f32 sum[3] = {0.0f, 0.0f, 0.0f};
    s32 i;
    s32 count;
    f32 scale;
    f32 radius;
    AvModel *model;

    count = 0;
    for (i = 0; i < (s32)lbl_1_bss_6D774->count; i++) {
        model = lbl_1_bss_6D774->entries[i].model;
        if (strstr(lbl_1_bss_6D774->entries[i].name, str_grid) == 0) {
            radius = model->radius > radius ? model->radius : radius;
            count++;
            psvec_add(sum, &model->center, sum);
        }
    }
    scale = 1.0f / count;
    psvec_scale(sum, scale, lbl_1_bss_6D77C);
    lbl_1_bss_6D77C[3] = radius;
    lbl_1_bss_6D78C[0] = radius;
    lbl_1_bss_6D78C[1] = 0.0f;
    lbl_1_bss_6D78C[2] = radius;
}

void fn_1_7ACDC(u32 course) {
    LoadArgs args = {0};
    char texture_file[32];
    char file[32];

    if (lbl_1_data_1DFA4.unk_8 != course) {
        fn_1_79100();
        if (!fn_1_7B074()) {
            sprintf(texture_file, "%sst%02d.tpl.lz", "stage/", course);
            sprintf(file, "%sst%02d.gma.lz", "stage/", course);
            lbl_1_bss_6D770 = fn_1_D3A4C(texture_file);
            lbl_1_bss_6D798 = fn_80077D40(lbl_1_bss_6D770);
            lbl_1_bss_6D774 = fn_1_D3768(file, lbl_1_bss_6D770);
            lbl_1_bss_6D79C = fn_80077BD4(lbl_1_bss_6D774);
        }
        stcoli_load(course, 1);
        fn_1_F6A8();
    }
    if (!s_bss_6D601) {
        fn_1_9AABC(course);
    }
    args.a = &lbl_1_bss_6D774;
    args.b = &lbl_1_bss_38460[SCENE_MODELS_RACE];
    if (!s_bss_6D601) {
        args.c = &lbl_1_bss_384B4;
    }
    stcoli_bind_groups(&args);
    lbl_1_data_1DFA4.unk_8 = course;
    s_bss_6D601 = 0;
    fn_1_79810();
    fn_1_79948();
    fn_1_791B0();
    fn_1_9A1E8();
    lbl_1_data_1DFA4.unk_4 = 0;
}




// Return the current screen effect value.
s16 fn_1_7B054(void) {
    return lbl_1_data_1DFA4.unk_8;
}

AvModelArchive *fn_1_7B064(void) {
    return lbl_1_bss_6D774;
}

u8 fn_1_7B074(void) {
    return s_bss_6D600;
}

void fn_1_7B084(s32 stage, int value) {
    char text_a[32];
    char text_b[32];
    sprintf(text_a, "%sst%02d.tpl.lz", "stage/", stage);
    sprintf(text_b, "%sst%02d.gma.lz", "stage/", stage);
    if (value == 0) {
        fn_1_465D0(text_a, 1);
        fn_1_465D0(text_b, 1);
        stcoli_preload(stage, 0);
    } else {
        fn_1_465D0(text_a, 2);
        fn_1_465D0(text_b, 2);
        stcoli_preload(stage, 1);
    }
    fn_1_46EA8(value);
    fn_1_12620(stage);
    sprintf(text_a, "enemy_line/line%02d.bin", stage);
    fn_1_465D0(text_a, 1);
    fn_1_46EA8(0);
}

void fn_1_7B184(s32 stage) {
    char buf_48[0x20];
    char buf_28[0x20];
    char buf_08[0x20];
    sprintf(buf_48, "%sst%02d.tpl.lz", "stage/", stage);
    sprintf(buf_28, "%sst%02d.gma.lz", "stage/", stage);
    sprintf(buf_08, "stage/COLI_COURSE%02d.lz", stage);

    fn_1_46DC4(buf_48);
    fn_1_46DC4(buf_28);
    fn_1_46DC4(buf_08);
}



void fn_1_7B218(s32 enabled) {
    char text_a[0x20];
    char text_b[0x20];
    s32 i;
    s16 index;

    i = 0;
    do {
        index = fn_1_12EF24(lbl_1_bss_8B3A0.group, i);
        if (index >= 0) {
            sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", index);
            sprintf(text_b, "%sselst%02d.gma.lz", "stage/", index);
            if (enabled == 0) {
                fn_1_465D0(text_a, 1);
                fn_1_465D0(text_b, 1);
            } else {
                fn_1_465D0(text_a, 2);
                fn_1_465D0(text_b, 2);
            }
        }
        i++;
    } while (i < 6);
}





/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ object spans the retail objects in between, which this function does not touch.
 * The .bss, .rodata and .data primers below must come in that order: it sets which section base MWCC keeps in
 * which saved register. */



/* Shared literal pool primer: screen_effect.unk_8 pools its literals behind one
   base (lbl_1_rodata_3278 here). These dummy functions, in a section the link
   ignores, reference the pooled literals in retail address order. */

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them and the
 * string literals after them off one section base; the gaps span retail objects this function does not touch */




/* averages the bounding-sphere centres of every model whose name does not contain "GRID" and keeps the largest
 * radius; as its own inline function its locals take the register order retail has */

void fn_1_7B2E8(u32 course) {
    char text_a[0x20];
    char text_b[0x20];

    if (lbl_1_data_1DFA4.unk_8 != course) {
        fn_1_7B4C0();
        sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", course);
        sprintf(text_b, "%sselst%02d.gma.lz", "stage/", course);
        lbl_1_bss_6D770 = fn_1_D38C4(text_a);
        lbl_1_bss_6D774 = fn_1_D35D4(text_b, lbl_1_bss_6D770);
    }
    if (lbl_1_bss_6D770 != NULL && lbl_1_bss_6D774 != NULL) {
        fn_1_7B2E8_bounds();
    }
    lbl_1_data_1DFA4.unk_8 = course;
}

// Releases active screen effects and resets the effect state.
void fn_1_7B4C0(void) {
    if (lbl_1_bss_6D770 != 0 || lbl_1_bss_6D774 != 0) {
        fn_8006FDEC();
    }

    if (lbl_1_bss_6D770 != 0) {
        fn_80071718(lbl_1_bss_6D770);
        lbl_1_bss_6D770 = 0;
    }

    if (lbl_1_bss_6D774 != 0) {
        fn_800711A8(lbl_1_bss_6D774);
        lbl_1_bss_6D774 = 0;
    }

    lbl_1_data_1DFA4.unk_8 = -1;
}



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


#include "game/scene_work.h"








static inline void drawCourseModels(void) {
    s32 i;
    AvModel *model;

    for (i = 0; i < lbl_1_bss_6D774->count; i++) {
        model = lbl_1_bss_6D774->entries[i].model;
        if (lbl_1_bss_960 == 5) {
            if (strstr(lbl_1_bss_6D774->entries[i].name, str_grid) == 0) {
                fn_1_5621C(0.9960784316062927f, 0.800000011920929f, 0.9411764740943909f, 0.8999999761581421f);
                fn_1_556B8(model);
                fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
            }
        } else {
            fn_1_556B8(model);
        }
    }
}

/* Draws the course preview, spinning it and fading it in unless it is ready. */
static void draw_course(s32 ready) {
    f32 alpha;
    /* Unread retail initializers: no surviving reader. REVIEW NOTE: the two constants sit in .rodata right before
     * this helper's literals, so they are its locals; their names and purpose are unknown. */
    f32 unused_zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    GXColor unused_color = {0x00, 0x40, 0x3A, 0xFF};

    alpha = 1.0f;
    if (lbl_1_data_1DFA4.unk_8 != -1) {
        if (ready == 0) {
            alpha = (lbl_1_bss_6D7A0 & 0x3F) / 63.0f;
        }
        mathutil_mtxA_rotate_y((s16)(lbl_1_bss_6D7A0 + 0x4000));
        lbl_8006E0B4(-lbl_1_bss_6D77C[0], -lbl_1_bss_6D77C[1], -lbl_1_bss_6D77C[2]);
        fn_1_55FF0(alpha);
        fn_80072558();
        drawCourseModels();
    }
}

void fn_1_7B558(s32 arg0, s32 arg1, u32 x, u32 y, u32 w, u32 h, f32 scale) {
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
    f32 fov;
    f32 dist;

#if VERSION != VERSION_JPN
    if (fn_1_A5DC4() != 0) {
        x = (u32)(320.0f - (320.0f * (320.0f - x)) / 427.0f);
        w = (u32)((640.0f * w) / 854.0f);
    }
#endif
    if (lbl_1_bss_6D770 == 0 || lbl_1_bss_6D774 == 0) {
        return;
    }
    if (arg1 != 0) {
        lbl_1_bss_6D7A0 = (lbl_801A66A0 & 0x1FF) << 7;
    } else if ((lbl_1_bss_6D7A0 & 0x3F) == 0) {
        lbl_1_bss_6D7A0 = 1;
    } else if ((lbl_1_bss_6D7A0 & 0x3F) < 63) {
        lbl_1_bss_6D7A0 = lbl_1_bss_6D7A0 + 1;
    }
    lbl_8006DD14(lbl_801A6D00->mtxB, mtx);
    GXGetViewportv(viewport);
    GXGetScissor(&sx, &sy, &sw, &sh);
    save_perspective();
    frustum_save();
    angle = (s16)lbl_1_bss_6D7A0 + 0x4000;
    eye.x = 0.0f;
    eye.y = lbl_8006D188((8192.0f + (4096.0f * lbl_8006D188(angle))));
    eye.z = lbl_8006D188((16384.0f + (8192.0f + (4096.0f * lbl_8006D188(angle)))));
    radius = lbl_1_bss_6D77C[3];
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    set_perspective(55.0f, 1.2f, 0.1f, 90000.0f);
    GXSetViewport(x, y, w, h, 0.0f, 1.0f);
    fn_80074188(x, y, w, h);
    fov = 5006.22216796875f;
    dist = (scale * radius) / lbl_8006D21C(fov);
    psvec_sub(&eye, &at, &lbl_801A66CC->scratchVec);
    lbl_8006D668(&lbl_801A66CC->scratchVec);
    psvec_scale_add(&at, &lbl_801A66CC->scratchVec, dist, &eye);
    fn_8006F120((Vec3 *)&eye, (Vec3 *)&at);
    lbl_8006DCDC();
    if (arg0 != 0) {
        CalcSingleLight(&lbl_1_data_1E5C0);
    }
    draw_course(arg1);
    frustum_restore();
    restore_perspective();
    fn_80074188(sx, sy, sw, sh);
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    lbl_8006DD14(mtx, lbl_801A6D00->mtxB);
}


/* LOST CODE (docs/LOST_CODE.md): the function that used these two strings is gone. Only the strings are left.
 * STRIPPED-FUNCTION STAND-IN, not original code: keeps two .data strings that no function in any region
 * reads, most likely of a function the link stripped. */
static void screen_effect_b_data_tail(const char **s) {
    s[0] = "FC";
    s[1] = "ROAD_MDL_NOCOLI";
}
