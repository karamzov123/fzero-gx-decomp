#include "types.h"
#include "game/scene_models.h"
#include "dol/gxutil.h"
#include "font.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXStruct.h"
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "game/main_rel/car_types.h"

/* car_test.c: the machine test scene (main.rel, one translation unit) */


/* one light of the test scene (0xC bytes) */
typedef struct CarTestLight {
    u8 *color;
    f32 distance;
    s16 rot_x;
    s16 rot_y;
} CarTestLight;

/* the state of the test scene (0x2C bytes) */
typedef struct CarTest {
    Car *cars;
    s8 sel;
    s8 channel;
    s8 mode;
    s8 car;
    s8 model;
    u8 pad_9[3];
    u32 *disp_masks;
    char **mode_names;
    char **mode_help;
    u8 *bg_color;
    CarTestLight *lights;
    u32 flags;
    s8 lod;
    s8 lod_level[5];
} CarTest;


extern void *fn_800793D4(void *dst, int value, u32 size);
extern s8 fn_1_816E8(Car *car, s8 lod);
void car_test_init_cars(Car *cars);
void car_test_init_lights(CarTestLight *lights);

typedef struct Line3 {
    Vec3 a;
    Vec3 b;
} Line3;

#include "game/game_main.h"

extern u32 timer_slot_elapsed_us(u32);
extern void timer_slot_start(u32);
extern void fn_1_55210(void *);
extern void avline_set_zmode(s32);
extern void avline_draw_seg_color(Vec3 *, Vec3 *, GXColor *);
extern void fn_1_87238(Car *, s8, f32);
extern void fn_1_87610(Car *, Car *);
extern void fn_1_A77DC(Car *);
extern void fn_1_A7854(Car *, s32);
extern void fn_1_A8DD4(const char *, ...);
extern void fn_1_A8EB0(int, int);
extern void fn_1_A8EF8(u16, u16);
extern void fn_80074D68(f32, f32, f32);
extern void fn_80074D78(u32);
extern void mathutil_mtxA_rotate_y(s32 angle);

/* one pad's button words */
extern GamePad lbl_1_bss_9F8[4];
extern char *lbl_1_data_1F318[];

extern void fn_1_49514(GXColor *);
extern void fn_1_8CB78(CarTexList *);
extern void fn_1_8CC04(CarModel *, u8, s16, s16, u32, f32);
extern u32 fn_80077D40(CarTexList *);
extern u32 fn_80077BD4(CarModelInfo *);

extern void fn_1_7F954(void *, s32);
void fn_1_7ECB8(void *arg0, u32 arg1, u32 arg2, f32 arg3);

/* degrees to the 0x10000-per-turn angle unit; folds to an int constant (315 gives 0xE000) */
#define DEG_TO_S16(deg) ((s16)(182.04445f * (deg)))

typedef struct GXLightObj {
    u32 dummy[16];
} GXLightObj;

extern u32 lbl_801A6CE0;

extern void mathutil_mtxA_rotate_z(s32 angle);
extern void avline_set_blend(s32, s32, s32, s32);
extern void avline_draw_strip_color(s32 n, Vec3 *pts, GXColor *c);
extern void fn_80077F8C(void *);
extern void light_load_spec(Vec3 *v);
extern void GXInitLightPos(GXLightObj *lt, f32 x, f32 y, f32 z);
extern void GXInitLightDir(GXLightObj *lt, f32 x, f32 y, f32 z);
extern void GXInitLightSpot(void *lt_obj, f32 cutoff, u32 spot_func);
extern void GXInitLightColor(GXLightObj *lt_obj, GXColor color);
extern void GXInitLightDistAttn(void *lt_obj, f32 ref_dist, f32 ref_br, u32 dist_func);
extern void light_load_obj(GXLightObj *lt, s32 id);
extern void light_set_mask(s32);
extern void fn_80074CF4(f32 r, f32 g, f32 b);

/* fzgx:begin car_test_init */
static char *mode_names[6] = {"CAR_TESTTOP", "CAR_SELECT", "CAR_CHECK", "LIGHT_CHG", "BGCOL_CHG", "ALL_DISP"};
static char *mode_help[6] = {"(Menu:exit)", "(A:Check)\n(B:Top)", "(B:Select)", "(B:Top)", "(B:Top)", "(B:Top)"};

CarTest *lbl_1_bss_6D7E8;

// Initialize the shared light state and its required resources.
void car_test_init(Car *cars, s8 flag) {
    u8 *bg_color;
    CarTestLight *lights;
    u32 *masks;

    lbl_1_bss_6D7E8 = fn_1_4630(__OSCurrHeap, sizeof(CarTest), "car_test.c", 51);
    bg_color = fn_1_4630(__OSCurrHeap, 4, "car_test.c", 52);
    lights = fn_1_4630(__OSCurrHeap, 2 * sizeof(CarTestLight), "car_test.c", 53);
    masks = fn_1_4630(__OSCurrHeap, 41 * sizeof(u32), "car_test.c", 54);
    fn_800793D4(masks, 0xFF, 41 * sizeof(u32));
    car_test_init_cars(cars);
    car_test_init_lights(lights);
    lbl_1_bss_6D7E8->cars = cars;
    lbl_1_bss_6D7E8->sel = 2;
    lbl_1_bss_6D7E8->mode = 2;
    lbl_1_bss_6D7E8->lod = 0;
    lbl_1_bss_6D7E8->model = fn_1_816E8(lbl_1_bss_6D7E8->cars + lbl_1_bss_6D7E8->car, lbl_1_bss_6D7E8->lod);
    lbl_1_bss_6D7E8->disp_masks = masks;
    lbl_1_bss_6D7E8->mode_names = mode_names;
    lbl_1_bss_6D7E8->mode_help = mode_help;
    lbl_1_bss_6D7E8->bg_color = bg_color;
    lbl_1_bss_6D7E8->lights = lights;
    if (flag == 0) {
        lbl_1_bss_6D7E8->flags |= 0x40000000;
    }
    fn_1_495D8(2, 2, 1.0f);
    fn_1_495FC();
}
/* fzgx:end car_test_init */

/* fzgx:begin car_test_init_cars */
void car_test_init_cars(Car *cars) {
    f32 unk_184;
    Car *car;
    int i;

    unk_184 = 100.0f;
    car = cars;
    for (i = 0; i < 41; i++) {
        car->body = fn_1_4630(__OSCurrHeap, sizeof(CarBody), "car_test.c", 88);
        car->body->unk_6 = i;
        car->body->index = i;
        car->body->unk_184 = unk_184;
        car++;
    }
}
/* fzgx:end car_test_init_cars */

/* fzgx:begin car_test_init_lights */
void car_test_init_lights(CarTestLight *lights) {
    CarTestLight *light;
    s8 i;

    light = lights;
    for (i = 0; i < 2; i++) {
        light->color = fn_1_4630(__OSCurrHeap, 4, "car_test.c", 104);
        memset(light->color, 0xFF, 4);
        light->distance = 17.320507f;
        light->rot_x = DEG_TO_S16(315);
        light->rot_y = DEG_TO_S16(45);
        light++;
    }
}
/* fzgx:end car_test_init_lights */

/* fzgx:begin car_test_draw_car */
/* The model and texture statistics of the selected machine. MWCC inlines the two functions in
   car_test_draw_hud and the link removes these copies. Their strings are made here: they are in .data
   after "car_test.c" and before the strings of car_test_draw_car. */
static void disp_model_info(CarTest *test, CarModelInfo *info) {
    s8 n;
    s8 i;
    s8 m;
    CarModel *model;

    n = info->count;
    fn_1_A8EB0(20, 10);
    if (lbl_1_bss_6D7E8->model == n) {
        m = info->count;
        fn_1_A8DD4("nmodel    :%d\n", info->count);
        for (i = 0; i < m; i++) {
            fn_1_A8DD4("%s\n", info->entries[i].name);
        }
        model = info->model;
        fn_1_A8DD4("center    :%2.2f %2.2f %2.2f\n", model->center.x, model->center.y, model->center.z);
        fn_1_A8DD4("radius    :%2.2f\n", model->radius);
        fn_1_A8DD4("ntex      :%d\n", model->ntex);
    } else {
        model = test->cars[test->car].lods[test->lod].models[test->model];
        fn_1_A8DD4("center    :%2.2f %2.2f %2.2f\n", model->center.x, model->center.y, model->center.z);
        fn_1_A8DD4("radius    :%2.2f\n", model->radius);
        fn_1_A8DD4("ntex      :%d\n", model->ntex);
    }
}

static void disp_tex_info(CarTexList *tex) {
    s8 i;

    fn_1_A8EB0(20, 10);
    fn_1_A8DD4("ntex      :%d\n", tex->count);
    for (i = 0; i < tex->count; i++) {
        fn_1_A8DD4("tex[%2d] ", i);
        fn_1_A8DD4("%3dx%3d mip%d\n", tex->items[i].width, tex->items[i].height, tex->items[i].max_lod);
    }
}

void car_test_draw_car(Car *car) {
    s8 count;
    Line3 l0, l1, l2;
    s16 i, k;

    if (lbl_1_bss_6D7E8->flags & 0x40000000) {
        return;
    }
    count = car->lods[lbl_1_bss_6D7E8->lod].info->count;
    if (car->body->index == lbl_1_bss_6D7E8->car || lbl_1_bss_6D7E8->mode == 5) {
        lbl_8006DAEC();
        lbl_8006DCA4();
        {
            GXColor c0 = {0x00, 0xFF, 0x00, 0xFF};
            GXColor c1 = {0x00, 0xFF, 0x00, 0xFF};
            GXColor c2 = {0x00, 0xFF, 0x00, 0xFF};

            fn_80008BEC(&l0, 0, sizeof(Line3));
            fn_80008BEC(&l1, 0, sizeof(Line3));
            fn_80008BEC(&l2, 0, sizeof(Line3));
            l0.a.x = -100.0f;
            l0.b.x = 100.0f;
            l1.a.y = -100.0f;
            l1.b.y = 100.0f;
            l2.a.z = -100.0f;
            l2.b.z = 100.0f;
            avline_set_zmode(2);
            fn_80072558();
            avline_draw_seg_color(&l0.a, &l0.b, &c0);
            avline_draw_seg_color(&l1.a, &l1.b, &c1);
            avline_draw_seg_color(&l2.a, &l2.b, &c2);
        }
        if (lbl_1_bss_6D7E8->mode == 5) {
            s8 v = car->body->index;
            f32 t0 = 6.0f * (v % 2);
            f32 t1 = 6.0f * (v / 2);
            car->body->pos.x = 3.0f - t0;
            car->body->pos.z = -3.0f + t1;
        }
        lbl_8006E0A4(&car->body->pos);
        if (lbl_1_bss_6D7E8->mode == 5) {
            mathutil_mtxA_rotate_y((182.044449f * (lbl_801A66A0 % 360)));
        }
        {
            u8 *c = lbl_1_bss_6D7E8->lights->color;
            fn_80074D68(c[0] / 255.0f, c[1] / 255.0f, c[2] / 255.0f);
        }
        fn_80074D78((u32)PPC_CNTLZW(lbl_1_bss_6D7E8->flags & 0x80000000) >> 5);
        lbl_8006DAEC();
        lbl_8006D7DC(&car->body->pos);
        lbl_8006DB74(car->body->mtx);
        fn_1_A77DC(car);
        fn_1_A7854(car, 0);
        lbl_8006DB30();
        car->lod = lbl_1_bss_6D7E8->lod;
        timer_slot_start(3);
        if (lbl_1_bss_6D7E8->model == count) {
            i = 0;
            k = 0;
            for (; i < count; i++) {
                if (((1 << i) & lbl_1_bss_6D7E8->disp_masks[lbl_1_bss_6D7E8->car]) && i != 0) {
                    if ((s16)k > car->limit - 1) {
                        break;
                    }
                    if (strstr(car->lods[lbl_1_bss_6D7E8->lod].info->entries[i].name, "pos_")
                        != car->lods[lbl_1_bss_6D7E8->lod].info->entries[i].name) {
                        if (car->lods[lbl_1_bss_6D7E8->lod].models[i] == NULL) {
                            k++;
                        } else {
                            lbl_8006DAEC();
                            if (car->parts != NULL) {
                                fn_1_87610(car, car);
                                lbl_8006DBE4();
                                lbl_8006DFC4(car->parts + k * 0x30);
                                fn_80072558();
                                fn_1_55210(car->lods[lbl_1_bss_6D7E8->lod].models[i]);
                            }
                            lbl_8006DB30();
                            k++;
                        }
                    }
                }
            }
            fn_80072558();
            fn_1_87238(car, lbl_1_bss_6D7E8->lod, 1.0f);
        } else {
            fn_80072558();
            fn_1_55210(car->lods[lbl_1_bss_6D7E8->lod].models[lbl_1_bss_6D7E8->model]);
        }
        {
            s16 r = timer_slot_elapsed_us(3);
            fn_1_A8EF8(0x140, 0x190);
            fn_1_A8DD4("cpu:%d\n", r);
        }
        lbl_8006DB30();
    }
}
/* fzgx:end car_test_draw_car */

/* fzgx:begin car_test_draw_hud */
void car_test_draw_hud(CarTest *test) {
    s8 car = test->car;
    s8 i;

    if (test->flags & 0x40000000) {
        fn_1_496FC(160.0f, 100.0f);
        fn_1_4AE0C("\x82\xad\x82\xe9\x82\xdc\x83\x54\x83\x43\x83\x59\x82\xaa\x82\xa8\x82\xa8\x82\xab\x82\xb7\x82\xac\x82\xc4\x83\x71\x81\x5b\x83\x76\n"
                   "\x82\xb1\x82\xa6\x82\xbf\x82\xe1\x82\xa2\x82\xdc\x82\xb5\x82\xbd\x81\x49\n");
        return;
    }
    if (PAD_BIT(lbl_1_bss_9F8[1].held.buttons, 11)) {
        s8 lod;
        u8 level;

        fn_1_A8EB0(20, 3);
        fn_1_A8DD4("%s\n", lbl_1_data_1F318[test->cars[test->car].kind]);
        fn_1_8CB78(test->cars[test->car].tex[test->cars[test->car].cv % 4]);
        for (lod = 0; lod < 5; lod++) {
            if (lod != test->lod && ((1 << lod) & test->cars[test->car].lod_mask)) {
                level = test->lod_level[lod];
                fn_1_8CC04(*test->cars[test->car].lods[lod].models, level, lod * 150 + 10, 300, 0xFFFFFFFF, 0.35f);
            }
        }
        level = test->lod_level[test->lod];
        fn_1_8CC04(*test->cars[test->car].lods[test->lod].models, level, test->lod * 150 + 10, 300, 0xFF000000, 0.5f);
        return;
    }
    fn_1_495C8(1);
    fn_1_496FC(320.0f, 30.0f);
    fn_1_4AE0C("%s\n", test->mode_names[test->mode]);
    fn_1_495C8(0);
    fn_1_4955C(0.5f, 1.0f);
    fn_1_4AE0C("%s\n", test->mode_help[test->mode]);
    fn_1_4955C(1.0f, 1.0f);
    switch (lbl_1_bss_6D7E8->mode) {
    case 0:
        fn_1_495C8(0);
        fn_1_496FC(120.0f, 100.0f);
        for (i = 0; i < 5; i++) {
            if (i != 0) {
                if (test->sel == i) {
                    GXColor c = {0xFF, 0x00, 0x00, 0x00};
                    fn_1_49514(&c);
                } else {
                    GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(&c);
                }
                fn_1_4AE0C("%d %s\n", i, test->mode_names[i]);
            }
        }
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_496FC(120.0f, 300.0f);
        fn_1_4955C(0.5f, 1.0f);
        fn_1_4AE0C("[Z]:Reset Car Position\n");
        fn_1_4955C(1.0f, 1.0f);
        break;
    case 2:
        fn_1_495C8(0);
        fn_1_496FC(10.0f, 200.0f);
        fn_1_4955C(0.5f, 1.0f);
        fn_1_4AE0C("[Spec]\n");
        fn_1_4AE0C("(Pad2 Didital)\n");
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 0) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "R", test->lights->color[0]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 1) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "G", test->lights->color[1]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 2) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "B", test->lights->color[2]);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("\n[MoveLight]\n");
        fn_1_4AE0C("Pad2 C-STICK,L,R\n");
        fn_1_4955C(1.0f, 1.0f);
        if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 3)) {
            CarModelInfo *info = test->cars[test->car].lods[test->lod].info;
            disp_model_info(test, info);
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 2)) {
            CarTexList *tex = test->cars[test->car].tex[test->cars[test->car].cv % 4];
            disp_tex_info(tex);
        }
        break;
    case 3:
        fn_1_495C8(0);
        fn_1_496FC(10.0f, 200.0f);
        fn_1_4955C(0.5f, 1.0f);
        fn_1_4AE0C("[Spec]\n");
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 0) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "R", test->lights->color[0]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 1) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "G", test->lights->color[1]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 2) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "B", test->lights->color[2]);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4955C(1.0f, 1.0f);
        break;
    case 1: {
        CarModelInfo *info = test->cars[test->car].lods[test->lod].info;
        CarTexList *tex = test->cars[test->car].tex[test->cars[test->car].cv % 4];

        fn_1_495C8(0);
        fn_1_496FC(10.0f, 100.0f);
        fn_1_4955C(0.5f, 0.5f);
        if (test->model == info->count) {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("[DISP OBEY FLAGS]\n");
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("-----------------\n");
        for (i = 0; i < info->count; i++) {
            if (!((1 << i) & test->disp_masks[test->car]) ||
                strstr(info->entries[i].name, "pos_") == info->entries[i].name) {
                GXColor c = {0x7F, 0x7F, 0x7F, 0x00};
                fn_1_49514(&c);
            }
            if (i == test->model) {
                GXColor c = {0xFF, 0x00, 0x00, 0x00};
                fn_1_49514(&c);
            }
            if (strstr(info->entries[i].name, "pos_") == info->entries[i].name) {
                fn_1_4AE0C("PosData\n");
                {
                    GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(&c);
                }
            } else {
                fn_1_4AE0C("%s[%s]\n", info->entries[i].name, ((1 << i) & test->disp_masks[test->car]) ? "ON" : "OFF");
                {
                    GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(&c);
                }
            }
        }
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("\n\n\n(Y:Tggle)\n(X:All Tggle)\n");
        fn_1_4955C(1.0f, 1.0f);
        fn_1_496FC(410.0f, 100.0f);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_4AE0C("TexSize:%7d\n", fn_80077D40(tex));
        fn_1_4AE0C("VtxNum :%7d\n", fn_80077BD4(info));
        fn_1_4955C(1.0f, 1.0f);
        if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 3)) {
            CarModelInfo *info = test->cars[test->car].lods[test->lod].info;
            disp_model_info(test, info);
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 2)) {
            CarTexList *tex = test->cars[test->car].tex[test->cars[test->car].cv % 4];
            disp_tex_info(tex);
        }
        {
            char *lod_names[6] = {"CARLOD_HI", "CARLOD_MHI", "CARLOD_MLOW", "CARLOD_LOW", "CARLOD_CRASH", "CARLOD_NODISP"};
            fn_1_496FC(450.0f, 350.0f);
            fn_1_4955C(0.5f, 1.0f);
            fn_1_4AE0C("(LOD:C-Stick)\n\n");
            fn_1_4AE0C("     %s\n", lod_names[test->lod]);
            fn_1_4955C(1.0f, 1.0f);
        }
        break;
    }
    case 4:
        fn_1_495C8(0);
        fn_1_496FC(120.0f, 200.0f);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 0) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "R", test->bg_color[0]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 1) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "G", test->bg_color[1]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 2) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "B", test->bg_color[2]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            fn_1_49514(&c);
        }
        if (test->channel != 3) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        fn_1_4AE0C("%s:%3d\n", "A", test->bg_color[3]);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&c);
        }
        break;
    case 5:
        return;
    }
    fn_1_495C8(0);
    fn_1_496FC(120.0f, 420.0f);
    {
        char *cv_names[8] = {"CARCV0", "CARCV1", "CARCV2", "CARCV3",
                            "CARSV0", "CARSV1", "CARSV2", "CARSV3"};
        fn_1_4AE0C("%2d/%2d:[%s](%s)\n", car, 40, lbl_1_data_1F318[car], cv_names[test->cars[test->car].cv] + 3);
    }
}
/* fzgx:end car_test_draw_hud */

/* fzgx:begin car_test_check_car */
// Compares the object's entry selector with the active global selector.
void car_test_check_car(Car *car) {
    if (car->body->index == lbl_1_bss_6D7E8->car) {
        return;
    }
}
/* fzgx:end car_test_check_car */

/* fzgx:begin car_test_update */
/* step a colour channel, held at the ends of its range */
#define STEP_CHANNEL(c, step) \
    (c) += (step);            \
    (c) = ((c) > 0xFFU) ? 0xFF : (c)

void car_test_update(CarTest *test) {
    s8 dx;
    s8 dy;
    s8 danim;
    s8 dlod;
    s32 count;

    dy = 0;
    danim = 0;
    dx = 0;
    if (lbl_1_bss_6D7E8->flags & 0x40000000) {
        return;
    }
    switch (test->mode) {
    case 0:
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 3)) {
            dx = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 2)) {
            dx++;
        }
        test->sel += dx;
        if (test->sel < 1) {
            test->sel = 4;
        }
        if (test->sel > 4) {
            test->sel = 1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8)) {
            test->mode = test->sel;
            return;
        }
        break;
    case 1:
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 0)) {
            dx = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 1)) {
            dx++;
        }
        test->car += dx;
        if (test->car < 0) {
            test->car = 40;
        }
        if (test->car > 40) {
            test->car = 0;
        }
        count = (s8)test->cars[test->car].lods[test->lod].info->count;
        if (PAD_BIT(lbl_1_bss_9F8[1].held.buttons, 11)) {
            if (PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 3)) {
                danim = -1;
            }
            if (PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 2)) {
                danim++;
            }
            {
                s32 frames = (s8)(*test->cars[test->car].lods[test->lod].models)->ntex;

                if (danim != 0) {
                    s32 last = frames - 1;
                    s32 next = test->lod_level[test->lod] + danim;

                    if (next > last) {
                        next = 0;
                    } else if (next < 0) {
                        next = last;
                    }
                    test->lod_level[test->lod] = next;
                }
            }
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 3)) {
            dy = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 2)) {
            dy++;
        }
        test->model += dy;
        if (test->model < 0) {
            test->model = count;
        }
        if (test->model > count) {
            test->model = 0;
        }
        if (dx != 0) {
            test->model = count;
            test->lod_level[0] = 0;
            test->lod_level[1] = 0;
            test->lod_level[2] = 0;
            test->lod_level[3] = 0;
            test->lod_level[4] = 0;
        }
        if (test->model != count && PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 11)) {
            test->disp_masks[test->car] ^= 1 << test->model;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 10)) {
            if (test->disp_masks[test->car] & 0x80000000) {
                memset(&test->disp_masks[test->car], 0, 4);
            } else {
                memset(&test->disp_masks[test->car], -1, 4);
            }
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8)) {
            test->mode = 2;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)) {
            test->mode = 0;
            test->channel = 0;
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].pressed.buttons, 4)) {
            test->flags ^= 0x80000000;
        }
        dlod = 0;
        if (PAD_BIT(lbl_1_bss_9F8[1].held.buttons, 11)) {
            if (PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 1)) {
                dlod = 1;
            } else if (PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 0)) {
                dlod = -1;
            }
        } else if (PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 6) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 5)) {
            dlod = 1;
        } else if (PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 7) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 4)) {
            dlod = -1;
        }
        if (dlod != 0) {
            do {
                s32 lod = test->lod + dlod;

                test->lod = (lod > 4) ? 0 : ((lod < 0) ? 4 : lod);
            } while (!((1 << test->lod) & test->cars[test->car].lod_mask));
            test->model = fn_1_816E8(&test->cars[test->car], test->lod);
            return;
        }
        break;
    case 2:
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)) {
            test->mode = 1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 3)) {
            dx = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 2)) {
            dx++;
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 0)) {
            dy = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 1)) {
            dy++;
        }
        test->channel += dx;
        if (test->channel < 0) {
            test->channel = 2;
        }
        if (test->channel > 2) {
            test->channel = 0;
        }
        switch (test->channel) {
        case 0:
            STEP_CHANNEL(test->lights->color[0], dy);
            break;
        case 1:
            STEP_CHANNEL(test->lights->color[1], dy);
            break;
        case 2:
            STEP_CHANNEL(test->lights->color[2], dy);
            break;
        case 3:
            STEP_CHANNEL(test->lights->color[3], dy);
            break;
        }
        if (PAD_BIT(lbl_1_bss_9F8[1].pressed.buttons, 4)) {
            test->flags ^= 0x80000000;
            return;
        }
        break;
    case 4:
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 3)) {
            dx = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 2)) {
            dx++;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 0)) {
            dy = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 1)) {
            dy++;
        }
        test->channel += dx;
        if (test->channel < 0) {
            test->channel = 3;
        }
        if (test->channel > 3) {
            test->channel = 0;
        }
        switch (test->channel) {
        case 0:
            STEP_CHANNEL(test->bg_color[0], dy);
            break;
        case 1:
            STEP_CHANNEL(test->bg_color[1], dy);
            break;
        case 2:
            STEP_CHANNEL(test->bg_color[2], dy);
            break;
        case 3:
            STEP_CHANNEL(test->bg_color[3], dy);
            break;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 11)) {
            fn_800793D4(test->bg_color, 0, 4);
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)) {
            test->mode = 0;
            test->channel = 0;
            return;
        }
        break;
    case 3:
        if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)) {
            test->mode = 0;
            test->channel = 0;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 3) ||
            PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 3)) {
            dx = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 2) ||
            PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 2)) {
            dx++;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 0) ||
            PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 0)) {
            dy = -1;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 1) ||
            PAD_BIT(lbl_1_bss_9F8[1].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[1].repeat.analog, 1)) {
            dy++;
        }
        test->channel += dx;
        if (test->channel < 0) {
            test->channel = 2;
        }
        if (test->channel > 2) {
            test->channel = 0;
        }
        switch (test->channel) {
        case 0:
            STEP_CHANNEL(test->lights->color[0], dy);
            return;
        case 1:
            STEP_CHANNEL(test->lights->color[1], dy);
            return;
        case 2:
            STEP_CHANNEL(test->lights->color[2], dy);
            return;
        case 3:
            STEP_CHANNEL(test->lights->color[3], dy);
            break;
        }
        break;
    case 5:
        break;
    }
}
/* fzgx:end car_test_update */

/* fzgx:begin car_test_update_lights */
/* .bss 0x9F8 is four 0x14-byte button records (held, previous, pressed, released); this reads the second */
#define CLAMP(x, lo, hi) (((x) < (lo)) ? (lo) : (((x) > (hi)) ? (hi) : (x)))

void car_test_update_lights(void) {
    Vec3 v;
    GXLightObj light;
    Vec3 pts[21];
    s8 i;

    if (lbl_1_bss_6D7E8->flags & 0x40000000) {
        return;
    }
    if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 4)) {
        lbl_1_bss_6D7E8->lights->rot_x += DEG_TO_S16(1);
    }
    if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 5)) {
        lbl_1_bss_6D7E8->lights->rot_x += DEG_TO_S16(359);
    }
    if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 7)) {
        lbl_1_bss_6D7E8->lights->rot_y += DEG_TO_S16(1);
    }
    if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 6)) {
        lbl_1_bss_6D7E8->lights->rot_y += DEG_TO_S16(359);
    }
    if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 8)) {
        lbl_1_bss_6D7E8->lights->distance += 0.1f;
    }
    if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 9)) {
        lbl_1_bss_6D7E8->lights->distance -= 0.1f;
    }
    lbl_1_bss_6D7E8->lights->rot_x %= DEG_TO_S16(360);
    lbl_1_bss_6D7E8->lights->rot_y %= DEG_TO_S16(360);
    lbl_1_bss_6D7E8->lights->distance = CLAMP(lbl_1_bss_6D7E8->lights->distance, 0.01f, 17.320507f);
    if (PAD_BIT(lbl_1_bss_9F8[1].pressed.buttons, 9)) {
        lbl_1_bss_6D7E8->lights->distance = 17.320507f;
        lbl_1_bss_6D7E8->lights->rot_x = DEG_TO_S16(315);
        lbl_1_bss_6D7E8->lights->rot_y = DEG_TO_S16(45);
    }

    v.x = lbl_1_bss_6D7E8->lights->distance;
    v.z = 0.0f;
    v.y = 0.0f;
    lbl_8006D758();
    mathutil_mtxA_rotate_y(lbl_1_bss_6D7E8->lights->rot_x);
    mathutil_mtxA_rotate_z(lbl_1_bss_6D7E8->lights->rot_y);
    lbl_8006E1B0(&v, &v);

    if (PAD_BIT(lbl_1_bss_9F8[1].held.analog, 7) || PAD_BIT(lbl_1_bss_9F8[1].held.analog, 4) || PAD_BIT(lbl_1_bss_9F8[1].held.analog, 6) || PAD_BIT(lbl_1_bss_9F8[1].held.analog, 5) ||
        PAD_BIT(lbl_1_bss_9F8[1].held.analog, 8) || PAD_BIT(lbl_1_bss_9F8[1].held.analog, 9) || PAD_BIT(lbl_1_bss_9F8[1].held.buttons, 8)) {
        Vec3 origin = {0.0f, 0.0f, 0.0f};
        GXColor green = {0x00, 0xFF, 0x00, 0xFF};
        GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        Vec3 w;

        w.x = lbl_1_bss_6D7E8->lights->distance;
        w.z = 0.0f;
        w.y = 0.0f;
        lbl_8006DCA4();
        avline_set_zmode(6);
        avline_set_blend(1, 1, 1, 0);
        avline_draw_seg_color(&origin, &v, &green);
        lbl_8006E0A4(&v);
        fn_80072558();
        if (lbl_801A6CE0 & 1) {
            fn_80077F8C(lbl_1_bss_38454->entries[4].model);
        }
        /* a 20-point circle about each axis, closed by repeating the first point */
        for (i = 0; i < 20; i++) {
            lbl_8006D758();
            mathutil_mtxA_rotate_y(182.04445f * (i * 360 / 20));
            mathutil_mtxA_rotate_z(lbl_1_bss_6D7E8->lights->rot_y);
            lbl_8006E1B0(&w, &pts[i]);
        }
        memcpy(&pts[20], &pts[0], sizeof(Vec3));
        lbl_8006DCA4();
        avline_draw_strip_color(21, pts, &white);
        for (i = 0; i < 20; i++) {
            lbl_8006D758();
            mathutil_mtxA_rotate_y(lbl_1_bss_6D7E8->lights->rot_x);
            mathutil_mtxA_rotate_z(182.04445f * (i * 360 / 20));
            lbl_8006E1B0(&w, &pts[i]);
        }
        memcpy(&pts[20], &pts[0], sizeof(Vec3));
        lbl_8006DCA4();
        avline_draw_strip_color(21, pts, &white);
    }

    lbl_8006DCA4();
    lbl_8006E1B0(&v, &v);
    light_load_spec(&v);
    GXInitLightPos(&light, v.x, v.y, v.z);
    GXInitLightDir(&light, v.x, v.y, v.z);
    GXInitLightSpot(&light, 0.0f, 0);
    {
        GXColor c = *(GXColor *)lbl_1_bss_6D7E8->lights->color;
        GXInitLightColor(&light, c);
    }
    GXInitLightDistAttn(&light, 0.0f, 0.0f, 0);
    light_load_obj(&light, 1);
    light_set_mask(1);
    fn_80074CF4(0.6f, 0.6f, 0.6f);
}
/* fzgx:end car_test_update_lights */

/* fzgx:begin car_test_free */
void car_test_free(CarTest *test) {
    s8 i;

    for (i = 0; i < 41; i++) {
        fn_1_46B4(__OSCurrHeap, test->cars[i].body, "car_test.c", 787);
    }
    fn_1_7F954(test->cars, 41);
    for (i = 0; i < 2; i++) {
        fn_1_46B4(__OSCurrHeap, test->lights[i].color, "car_test.c", 801);
    }
    fn_1_46B4(__OSCurrHeap, test->bg_color, "car_test.c", 804);
    fn_1_46B4(__OSCurrHeap, test->disp_masks, "car_test.c", 805);
    fn_1_46B4(__OSCurrHeap, test, "car_test.c", 806);
    fn_1_49614();
    fn_80074D68(1.0f, 1.0f, 1.0f);
    fn_80074D78(1);
}
/* fzgx:end car_test_free */
