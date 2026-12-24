#include "minmax.h"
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
#include "game/car_id.h"

/* car_test.c: the machine test scene (main.rel, one translation unit) */


/* one light of the test scene (0xC bytes) */
typedef struct CarTestLight {
    u8 *color;
    f32 distance;
    s16 rot_y;
    s16 rot_z;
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
    s8 tex_index[5];
} CarTest;


extern void *av_copy_memset_lc(void *dst, int value, u32 size);
extern s8 car_get_lod_model_count(Car *car, s8 lod);
void car_test_init_cars(Car *cars);
void car_test_init_lights(CarTestLight *lights);

typedef struct Line3 {
    Vec3 a;
    Vec3 b;
} Line3;

#include "game/game_main.h"
#include "font_color.h"
#include "rel/main_rel/driver_api.h"

extern u32 timer_slot_elapsed_us(u32);
extern void timer_slot_start(u32);
extern void objput_draw_model(void *);
extern void avline_set_line_width(u8);
extern void avline_draw_seg_color(Vec3 *, Vec3 *, GXColor *);
extern void car_draw_main_model(Car *, s8, f32);
extern void car_calc_part_mtxs_from_joints(Car *, Car *);
extern void driver_update_for_car(Car *);
extern void driver_draw_for_car(Car *, s32);
extern void debug_text_printf(const char *, ...);
extern void av_material_set_specular_scale(f32, f32, f32);
extern void av_material_set_texture_enable(u32);
extern void mathutil_mtxA_rotate_y(s32 angle);

/* one pad's button words */
extern GamePad pad_buttons[4];
extern char *car_code_names[];

extern void car_print_tex_list(struct AvTextureList *);
extern void car_draw_model_tex_info(CarModel *, u8, s16, s16, u32, f32);
extern u32 av_disp_calc_tex_size(struct AvTextureList *);
extern u32 av_disp_calc_vtx_num(CarModelInfo *);

extern void car_free_array(void *, s8);
void car_draw_emblem_part_common(void *car, u32 part, u32 flags, f32 alpha);

/* degrees to the 0x10000-per-turn angle unit; folds to an int constant (315 gives 0xE000) */
#define DEG_TO_S16(deg) ((s16)(182.04445f * (deg)))

typedef struct GXLightObj {
    u32 dummy[16];
} GXLightObj;

extern u32 av_system_flags;

extern void mathutil_mtxA_rotate_z(s32 angle);
extern void avline_set_blend(s32, s32, s32, s32);
extern void avline_draw_strip_color(u16 n, Vec3 *pts, GXColor *c);
extern void av_disp_draw_model(void *);
extern void light_load_spec(Vec3 *v);
extern void GXInitLightPos(GXLightObj *lt, f32 x, f32 y, f32 z);
extern void GXInitLightDir(GXLightObj *lt, f32 x, f32 y, f32 z);
extern void GXInitLightSpot(void *lt_obj, f32 cutoff, u32 spot_func);
extern void GXInitLightColor(GXLightObj *lt_obj, GXColor color);
extern void GXInitLightDistAttn(void *lt_obj, f32 ref_dist, f32 ref_br, u32 dist_func);
extern void light_load_obj(GXLightObj *lt, s32 id);
extern void light_set_mask(s32);
extern void av_material_set_ambient_color(f32 r, f32 g, f32 b);

/* fzgx:begin car_test_init */
/* Screens, in the order of mode_names. */
enum {
    CAR_TEST_MODE_TOP,
    CAR_TEST_MODE_SELECT,
    CAR_TEST_MODE_CHECK,
    CAR_TEST_MODE_LIGHT_CHG,
    CAR_TEST_MODE_BGCOL_CHG,
    CAR_TEST_MODE_ALL_DISP,
};
static char *mode_names[6] = {"CAR_TESTTOP", "CAR_SELECT", "CAR_CHECK", "LIGHT_CHG", "BGCOL_CHG", "ALL_DISP"};
static char *mode_help[6] = {"(Menu:exit)", "(A:Check)\n(B:Top)", "(B:Select)", "(B:Top)", "(B:Top)", "(B:Top)"};

CarTest *car_test_scene;

// Allocates the state of the machine test scene, its lights and masks.
void car_test_init(Car *cars, s8 fits_in_memory) {
    u8 *bg_color;
    CarTestLight *lights;
    u32 *masks;

    car_test_scene = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(CarTest), "car_test.c", 51);
    bg_color = alloc_zeroed_from_heap(__OSCurrHeap, 4, "car_test.c", 52);
    lights = alloc_zeroed_from_heap(__OSCurrHeap, 2 * sizeof(CarTestLight), "car_test.c", 53);
    masks = alloc_zeroed_from_heap(__OSCurrHeap, 41 * sizeof(u32), "car_test.c", 54);
    av_copy_memset_lc(masks, 0xFF, 41 * sizeof(u32));
    car_test_init_cars(cars);
    car_test_init_lights(lights);
    car_test_scene->cars = cars;
    car_test_scene->sel = 2;
    car_test_scene->mode = CAR_TEST_MODE_CHECK;
    car_test_scene->lod = CARLOD_HI;
    car_test_scene->model = car_get_lod_model_count(car_test_scene->cars + car_test_scene->car, car_test_scene->lod);
    car_test_scene->disp_masks = masks;
    car_test_scene->mode_names = mode_names;
    car_test_scene->mode_help = mode_help;
    car_test_scene->bg_color = bg_color;
    car_test_scene->lights = lights;
    if (fits_in_memory == 0) {
        car_test_scene->flags |= 0x40000000;
    }
    font_set_shadow(2, 2, 1.0f);
    font_enable_shadow();
}
/* fzgx:end car_test_init */

/* fzgx:begin car_test_init_cars */
void car_test_init_cars(Car *cars) {
    f32 energy;
    Car *car;
    int i;

    energy = 100.0f;
    car = cars;
    for (i = 0; i < 41; i++) {
        car->body = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(CarBody), "car_test.c", 88);
        car->body->kind = i;
        car->body->index = i;
        car->body->energy = energy;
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
        light->color = alloc_zeroed_from_heap(__OSCurrHeap, 4, "car_test.c", 104);
        memset(light->color, 0xFF, 4);
        light->distance = 17.320507f;
        light->rot_y = DEG_TO_S16(315);
        light->rot_z = DEG_TO_S16(45);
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
    debug_text_set_pos_in_cells(20, 10);
    if (car_test_scene->model == n) {
        m = info->count;
        debug_text_printf("nmodel    :%d\n", info->count);
        for (i = 0; i < m; i++) {
            debug_text_printf("%s\n", info->entries[i].name);
        }
        model = info->model;
        debug_text_printf("center    :%2.2f %2.2f %2.2f\n", model->center.x, model->center.y, model->center.z);
        debug_text_printf("radius    :%2.2f\n", model->radius);
        debug_text_printf("ntex      :%d\n", model->textureCount);
    } else {
        model = test->cars[test->car].lods[test->lod].models[test->model];
        debug_text_printf("center    :%2.2f %2.2f %2.2f\n", model->center.x, model->center.y, model->center.z);
        debug_text_printf("radius    :%2.2f\n", model->radius);
        debug_text_printf("ntex      :%d\n", model->textureCount);
    }
}

static void disp_tex_info(struct AvTextureList *tex) {
    s8 i;

    debug_text_set_pos_in_cells(20, 10);
    debug_text_printf("ntex      :%d\n", tex->count);
    for (i = 0; i < (u32)tex->count; i++) {
        debug_text_printf("tex[%2d] ", i);
        debug_text_printf("%3dx%3d mip%d\n", ((CarTex *)tex->entries)[i].width, ((CarTex *)tex->entries)[i].height, ((CarTex *)tex->entries)[i].max_lod);
    }
}

void car_test_draw_car(Car *car) {
    s8 count;
    Line3 x_axis_line, y_axis_line, z_axis_line;
    s16 i, k;

    if (car_test_scene->flags & 0x40000000) {
        return;
    }
    count = car->lods[car_test_scene->lod].info->count;
    if (car->body->index == car_test_scene->car || car_test_scene->mode == CAR_TEST_MODE_ALL_DISP) {
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtxB();
        {
            GXColor x_axis_color = {0x00, 0xFF, 0x00, 0xFF};
            GXColor y_axis_color = {0x00, 0xFF, 0x00, 0xFF};
            GXColor z_axis_color = {0x00, 0xFF, 0x00, 0xFF};

            mem_util_set(&x_axis_line, 0, sizeof(Line3));
            mem_util_set(&y_axis_line, 0, sizeof(Line3));
            mem_util_set(&z_axis_line, 0, sizeof(Line3));
            x_axis_line.a.x = -100.0f;
            x_axis_line.b.x = 100.0f;
            y_axis_line.a.y = -100.0f;
            y_axis_line.b.y = 100.0f;
            z_axis_line.a.z = -100.0f;
            z_axis_line.b.z = 100.0f;
            avline_set_line_width(2);
            gxutil_load_pos_nrm_mtxA();
            avline_draw_seg_color(&x_axis_line.a, &x_axis_line.b, &x_axis_color);
            avline_draw_seg_color(&y_axis_line.a, &y_axis_line.b, &y_axis_color);
            avline_draw_seg_color(&z_axis_line.a, &z_axis_line.b, &z_axis_color);
        }
        if (car_test_scene->mode == CAR_TEST_MODE_ALL_DISP) {
            s8 v = car->body->index;
            f32 column_offset = 6.0f * (v % 2);
            f32 row_offset = 6.0f * (v / 2);
            car->body->pos.x = 3.0f - column_offset;
            car->body->pos.z = -3.0f + row_offset;
        }
        mathutil_mtxA_translate(&car->body->pos);
        if (car_test_scene->mode == CAR_TEST_MODE_ALL_DISP) {
            mathutil_mtxA_rotate_y((182.044449f * (game_frame_count % 360)));
        }
        {
            u8 *c = car_test_scene->lights->color;
            av_material_set_specular_scale(c[0] / 255.0f, c[1] / 255.0f, c[2] / 255.0f);
        }
        av_material_set_texture_enable((u32)PPC_CNTLZW(car_test_scene->flags & 0x80000000) >> 5);
        mathutil_mtxA_push();
        mathutil_mtxA_from_translate(&car->body->pos);
        mathutil_mtxA_to_mtx(car->body->mtx);
        driver_update_for_car(car);
        driver_draw_for_car(car, 0);
        mathutil_mtxA_pop();
        car->lod = car_test_scene->lod;
        timer_slot_start(3);
        if (car_test_scene->model == count) {
            i = 0;
            k = 0;
            for (; i < count; i++) {
                if (((1 << i) & car_test_scene->disp_masks[car_test_scene->car]) && i != 0) {
                    if ((s16)k > car->part_count - 1) {
                        break;
                    }
                    if (strstr(car->lods[car_test_scene->lod].info->entries[i].name, "pos_")
                        != car->lods[car_test_scene->lod].info->entries[i].name) {
                        if (car->lods[car_test_scene->lod].models[i] == NULL) {
                            k++;
                        } else {
                            mathutil_mtxA_push();
                            if (car->part_mtxs != NULL) {
                                car_calc_part_mtxs_from_joints(car, car);
                                mathutil_mtxA_peek();
                                mathutil_mtxA_mult_right(car->part_mtxs + k * 0x30);
                                gxutil_load_pos_nrm_mtxA();
                                objput_draw_model(car->lods[car_test_scene->lod].models[i]);
                            }
                            mathutil_mtxA_pop();
                            k++;
                        }
                    }
                }
            }
            gxutil_load_pos_nrm_mtxA();
            car_draw_main_model(car, car_test_scene->lod, 1.0f);
        } else {
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model(car->lods[car_test_scene->lod].models[car_test_scene->model]);
        }
        {
            s16 r = timer_slot_elapsed_us(3);
            debug_text_set_pos(0x140, 0x190);
            debug_text_printf("cpu:%d\n", r);
        }
        mathutil_mtxA_pop();
    }
}
/* fzgx:end car_test_draw_car */

/* fzgx:begin car_test_draw_hud */
void car_test_draw_hud(CarTest *test) {
    s8 car = test->car;
    s8 i;

    if (test->flags & 0x40000000) {
        font_set_pos(160.0f, 100.0f);
        font_printf("\x82\xad\x82\xe9\x82\xdc\x83\x54\x83\x43\x83\x59\x82\xaa\x82\xa8\x82\xa8\x82\xab\x82\xb7\x82\xac\x82\xc4\x83\x71\x81\x5b\x83\x76\n"
                   "\x82\xb1\x82\xa6\x82\xbf\x82\xe1\x82\xa2\x82\xdc\x82\xb5\x82\xbd\x81\x49\n");
        return;
    }
    if (PAD_BIT(pad_buttons[1].held.buttons, 11)) {
        s8 lod;
        u8 tex_index;

        debug_text_set_pos_in_cells(20, 3);
        debug_text_printf("%s\n", car_code_names[test->cars[test->car].kind]);
        car_print_tex_list(test->cars[test->car].tex[test->cars[test->car].cv % 4]);
        for (lod = 0; lod < 5; lod++) {
            if (lod != test->lod && ((1 << lod) & test->cars[test->car].lod_mask)) {
                tex_index = test->tex_index[lod];
                car_draw_model_tex_info(*test->cars[test->car].lods[lod].models, tex_index, lod * 150 + 10, 300, 0xFFFFFFFF, 0.35f);
            }
        }
        tex_index = test->tex_index[test->lod];
        car_draw_model_tex_info(*test->cars[test->car].lods[test->lod].models, tex_index, test->lod * 150 + 10, 300, 0xFF000000, 0.5f);
        return;
    }
    font_set_align(1);
    font_set_pos(320.0f, 30.0f);
    font_printf("%s\n", test->mode_names[test->mode]);
    font_set_align(0);
    font_set_scale(0.5f, 1.0f);
    font_printf("%s\n", test->mode_help[test->mode]);
    font_set_scale(1.0f, 1.0f);
    switch (car_test_scene->mode) {
    case CAR_TEST_MODE_TOP:
        font_set_align(0);
        font_set_pos(120.0f, 100.0f);
        for (i = 0; i < 5; i++) {
            if (i != 0) {
                if (test->sel == i) {
                    GXColor c = {0xFF, 0x00, 0x00, 0x00};
                    font_set_color(c);
                } else {
                    GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(c);
                }
                font_printf("%d %s\n", i, test->mode_names[i]);
            }
        }
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_set_pos(120.0f, 300.0f);
        font_set_scale(0.5f, 1.0f);
        font_printf("[Z]:Reset Car Position\n");
        font_set_scale(1.0f, 1.0f);
        break;
    case CAR_TEST_MODE_CHECK:
        font_set_align(0);
        font_set_pos(10.0f, 200.0f);
        font_set_scale(0.5f, 1.0f);
        font_printf("[Spec]\n");
        font_printf("(Pad2 Didital)\n");
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 0) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "R", test->lights->color[0]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 1) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "G", test->lights->color[1]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 2) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "B", test->lights->color[2]);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("\n[MoveLight]\n");
        font_printf("Pad2 C-STICK,L,R\n");
        font_set_scale(1.0f, 1.0f);
        if (PAD_BIT(pad_buttons[1].held.analog, 3)) {
            CarModelInfo *info = test->cars[test->car].lods[test->lod].info;
            disp_model_info(test, info);
        }
        if (PAD_BIT(pad_buttons[1].held.analog, 2)) {
            struct AvTextureList *tex = test->cars[test->car].tex[test->cars[test->car].cv % 4];
            disp_tex_info(tex);
        }
        break;
    case CAR_TEST_MODE_LIGHT_CHG:
        font_set_align(0);
        font_set_pos(10.0f, 200.0f);
        font_set_scale(0.5f, 1.0f);
        font_printf("[Spec]\n");
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 0) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "R", test->lights->color[0]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 1) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "G", test->lights->color[1]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 2) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "B", test->lights->color[2]);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_set_scale(1.0f, 1.0f);
        break;
    case CAR_TEST_MODE_SELECT: {
        CarModelInfo *info = test->cars[test->car].lods[test->lod].info;
        struct AvTextureList *tex = test->cars[test->car].tex[test->cars[test->car].cv % 4];

        font_set_align(0);
        font_set_pos(10.0f, 100.0f);
        font_set_scale(0.5f, 0.5f);
        if (test->model == info->count) {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        font_printf("[DISP OBEY FLAGS]\n");
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("-----------------\n");
        for (i = 0; i < info->count; i++) {
            if (!((1 << i) & test->disp_masks[test->car]) ||
                strstr(info->entries[i].name, "pos_") == info->entries[i].name) {
                GXColor c = {0x7F, 0x7F, 0x7F, 0x00};
                font_set_color(c);
            }
            if (i == test->model) {
                GXColor c = {0xFF, 0x00, 0x00, 0x00};
                font_set_color(c);
            }
            if (strstr(info->entries[i].name, "pos_") == info->entries[i].name) {
                font_printf("PosData\n");
                {
                    GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(c);
                }
            } else {
                font_printf("%s[%s]\n", info->entries[i].name, ((1 << i) & test->disp_masks[test->car]) ? "ON" : "OFF");
                {
                    GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    font_set_color(c);
                }
            }
        }
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("\n\n\n(Y:Tggle)\n(X:All Tggle)\n");
        font_set_scale(1.0f, 1.0f);
        font_set_pos(410.0f, 100.0f);
        font_set_scale(0.5f, 0.5f);
        font_printf("TexSize:%7d\n", av_disp_calc_tex_size(tex));
        font_printf("VtxNum :%7d\n", av_disp_calc_vtx_num(info));
        font_set_scale(1.0f, 1.0f);
        if (PAD_BIT(pad_buttons[1].held.analog, 3)) {
            CarModelInfo *info = test->cars[test->car].lods[test->lod].info;
            disp_model_info(test, info);
        }
        if (PAD_BIT(pad_buttons[1].held.analog, 2)) {
            struct AvTextureList *tex = test->cars[test->car].tex[test->cars[test->car].cv % 4];
            disp_tex_info(tex);
        }
        {
            char *lod_names[6] = {"CARLOD_HI", "CARLOD_MHI", "CARLOD_MLOW", "CARLOD_LOW", "CARLOD_CRASH", "CARLOD_NODISP"};
            font_set_pos(450.0f, 350.0f);
            font_set_scale(0.5f, 1.0f);
            font_printf("(LOD:C-Stick)\n\n");
            font_printf("     %s\n", lod_names[test->lod]);
            font_set_scale(1.0f, 1.0f);
        }
        break;
    }
    case CAR_TEST_MODE_BGCOL_CHG:
        font_set_align(0);
        font_set_pos(120.0f, 200.0f);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 0) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "R", test->bg_color[0]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 1) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "G", test->bg_color[1]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 2) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "B", test->bg_color[2]);
        {
            GXColor c = {0xFF, 0x00, 0x00, 0x00};
            font_set_color(c);
        }
        if (test->channel != 3) {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s:%3d\n", "A", test->bg_color[3]);
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        break;
    case CAR_TEST_MODE_ALL_DISP:
        return;
    }
    font_set_align(0);
    font_set_pos(120.0f, 420.0f);
    {
        char *cv_names[8] = {"CARCV0", "CARCV1", "CARCV2", "CARCV3",
                            "CARSV0", "CARSV1", "CARSV2", "CARSV3"};
        font_printf("%2d/%2d:[%s](%s)\n", car, 40, car_code_names[car], cv_names[test->cars[test->car].cv] + 3);
    }
}
/* fzgx:end car_test_draw_hud */

/* fzgx:begin car_test_check_car */
// Does nothing: the test for the shown car has no effect.
void car_test_check_car(Car *car) {
    if (car->body->index == car_test_scene->car) {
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
    s8 tex_step;
    s8 dlod;
    s32 count;

    dy = 0;
    tex_step = 0;
    dx = 0;
    if (car_test_scene->flags & 0x40000000) {
        return;
    }
    switch (test->mode) {
    case CAR_TEST_MODE_TOP:
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3)) {
            dx = -1;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2)) {
            dx++;
        }
        test->sel += dx;
        if (test->sel < 1) {
            test->sel = 4;
        }
        if (test->sel > 4) {
            test->sel = 1;
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            test->mode = test->sel;
            return;
        }
        break;
    case CAR_TEST_MODE_SELECT:
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT(pad_buttons[0].repeat.analog, 0)) {
            dx = -1;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT(pad_buttons[0].repeat.analog, 1)) {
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
        if (PAD_BIT(pad_buttons[1].held.buttons, 11)) {
            if (PAD_BIT(pad_buttons[1].repeat.analog, 3)) {
                tex_step = -1;
            }
            if (PAD_BIT(pad_buttons[1].repeat.analog, 2)) {
                tex_step++;
            }
            {
                s32 tex_count = (s8)(*test->cars[test->car].lods[test->lod].models)->textureCount;

                if (tex_step != 0) {
                    s32 last = tex_count - 1;
                    s32 next = test->tex_index[test->lod] + tex_step;

                    if (next > last) {
                        next = 0;
                    } else if (next < 0) {
                        next = last;
                    }
                    test->tex_index[test->lod] = next;
                }
            }
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3)) {
            dy = -1;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2)) {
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
            test->tex_index[0] = 0;
            test->tex_index[1] = 0;
            test->tex_index[2] = 0;
            test->tex_index[3] = 0;
            test->tex_index[4] = 0;
        }
        if (test->model != count && PAD_BIT(pad_buttons[0].pressed.buttons, 11)) {
            test->disp_masks[test->car] ^= 1 << test->model;
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 10)) {
            if (test->disp_masks[test->car] & 0x80000000) {
                memset(&test->disp_masks[test->car], 0, 4);
            } else {
                memset(&test->disp_masks[test->car], -1, 4);
            }
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
            test->mode = CAR_TEST_MODE_CHECK;
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
            test->mode = CAR_TEST_MODE_TOP;
            test->channel = 0;
        }
        if (PAD_BIT(pad_buttons[1].pressed.buttons, 4)) {
            test->flags ^= 0x80000000;
        }
        dlod = 0;
        if (PAD_BIT(pad_buttons[1].held.buttons, 11)) {
            if (PAD_BIT(pad_buttons[1].repeat.analog, 1)) {
                dlod = 1;
            } else if (PAD_BIT(pad_buttons[1].repeat.analog, 0)) {
                dlod = -1;
            }
        } else if (PAD_BIT(pad_buttons[0].repeat.analog, 6) || PAD_BIT(pad_buttons[0].repeat.analog, 5)) {
            dlod = 1;
        } else if (PAD_BIT(pad_buttons[0].repeat.analog, 7) || PAD_BIT(pad_buttons[0].repeat.analog, 4)) {
            dlod = -1;
        }
        if (dlod != 0) {
            do {
                s32 lod = test->lod + dlod;

                test->lod = (lod > 4) ? 0 : ((lod < 0) ? 4 : lod);
            } while (!((1 << test->lod) & test->cars[test->car].lod_mask));
            test->model = car_get_lod_model_count(&test->cars[test->car], test->lod);
            return;
        }
        break;
    case CAR_TEST_MODE_CHECK:
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
            test->mode = CAR_TEST_MODE_SELECT;
        }
        if (PAD_BIT(pad_buttons[1].repeat.buttons, 3)) {
            dx = -1;
        }
        if (PAD_BIT(pad_buttons[1].repeat.buttons, 2)) {
            dx++;
        }
        if (PAD_BIT(pad_buttons[1].repeat.buttons, 0)) {
            dy = -1;
        }
        if (PAD_BIT(pad_buttons[1].repeat.buttons, 1)) {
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
        if (PAD_BIT(pad_buttons[1].pressed.buttons, 4)) {
            test->flags ^= 0x80000000;
            return;
        }
        break;
    case CAR_TEST_MODE_BGCOL_CHG:
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3)) {
            dx = -1;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2)) {
            dx++;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT(pad_buttons[0].repeat.analog, 0)) {
            dy = -1;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT(pad_buttons[0].repeat.analog, 1)) {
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
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 11)) {
            av_copy_memset_lc(test->bg_color, 0, 4);
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
            test->mode = CAR_TEST_MODE_TOP;
            test->channel = 0;
            return;
        }
        break;
    case CAR_TEST_MODE_LIGHT_CHG:
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
            test->mode = CAR_TEST_MODE_TOP;
            test->channel = 0;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3) ||
            PAD_BIT(pad_buttons[1].repeat.buttons, 3) || PAD_BIT(pad_buttons[1].repeat.analog, 3)) {
            dx = -1;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2) ||
            PAD_BIT(pad_buttons[1].repeat.buttons, 2) || PAD_BIT(pad_buttons[1].repeat.analog, 2)) {
            dx++;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT(pad_buttons[0].repeat.analog, 0) ||
            PAD_BIT(pad_buttons[1].repeat.buttons, 0) || PAD_BIT(pad_buttons[1].repeat.analog, 0)) {
            dy = -1;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT(pad_buttons[0].repeat.analog, 1) ||
            PAD_BIT(pad_buttons[1].repeat.buttons, 1) || PAD_BIT(pad_buttons[1].repeat.analog, 1)) {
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
    case CAR_TEST_MODE_ALL_DISP:
        break;
    }
}
/* fzgx:end car_test_update */

/* fzgx:begin car_test_update_lights */
/* .bss 0x9F8 is four 0x14-byte button records (held, previous, pressed, released); this reads the second */

void car_test_update_lights(void) {
    Vec3 v;
    GXLightObj light;
    Vec3 pts[21];
    s8 i;

    if (car_test_scene->flags & 0x40000000) {
        return;
    }
    if (PAD_BIT(pad_buttons[1].held.analog, 4)) {
        car_test_scene->lights->rot_y += DEG_TO_S16(1);
    }
    if (PAD_BIT(pad_buttons[1].held.analog, 5)) {
        car_test_scene->lights->rot_y += DEG_TO_S16(359);
    }
    if (PAD_BIT(pad_buttons[1].held.analog, 7)) {
        car_test_scene->lights->rot_z += DEG_TO_S16(1);
    }
    if (PAD_BIT(pad_buttons[1].held.analog, 6)) {
        car_test_scene->lights->rot_z += DEG_TO_S16(359);
    }
    if (PAD_BIT(pad_buttons[1].held.analog, 8)) {
        car_test_scene->lights->distance += 0.1f;
    }
    if (PAD_BIT(pad_buttons[1].held.analog, 9)) {
        car_test_scene->lights->distance -= 0.1f;
    }
    car_test_scene->lights->rot_y %= DEG_TO_S16(360);
    car_test_scene->lights->rot_z %= DEG_TO_S16(360);
    car_test_scene->lights->distance = CLAMP_LOW_FIRST(car_test_scene->lights->distance, 0.01f, 17.320507f);
    if (PAD_BIT(pad_buttons[1].pressed.buttons, 9)) {
        car_test_scene->lights->distance = 17.320507f;
        car_test_scene->lights->rot_y = DEG_TO_S16(315);
        car_test_scene->lights->rot_z = DEG_TO_S16(45);
    }

    v.x = car_test_scene->lights->distance;
    v.z = 0.0f;
    v.y = 0.0f;
    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_y(car_test_scene->lights->rot_y);
    mathutil_mtxA_rotate_z(car_test_scene->lights->rot_z);
    mathutil_mtxA_tf_point(&v, &v);

    if (PAD_BIT(pad_buttons[1].held.analog, 7) || PAD_BIT(pad_buttons[1].held.analog, 4) || PAD_BIT(pad_buttons[1].held.analog, 6) || PAD_BIT(pad_buttons[1].held.analog, 5) ||
        PAD_BIT(pad_buttons[1].held.analog, 8) || PAD_BIT(pad_buttons[1].held.analog, 9) || PAD_BIT(pad_buttons[1].held.buttons, 8)) {
        Vec3 origin = {0.0f, 0.0f, 0.0f};
        GXColor green = {0x00, 0xFF, 0x00, 0xFF};
        GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        Vec3 w;

        w.x = car_test_scene->lights->distance;
        w.z = 0.0f;
        w.y = 0.0f;
        mathutil_mtxA_from_mtxB();
        avline_set_line_width(6);
        avline_set_blend(1, 1, 1, 0);
        avline_draw_seg_color(&origin, &v, &green);
        mathutil_mtxA_translate(&v);
        gxutil_load_pos_nrm_mtxA();
        if (av_system_flags & 1) {
            av_disp_draw_model(common_models->entries[4].model);
        }
        /* a 20-point circle about each axis, closed by repeating the first point */
        for (i = 0; i < 20; i++) {
            mathutil_mtxA_from_identity();
            mathutil_mtxA_rotate_y(182.04445f * (i * 360 / 20));
            mathutil_mtxA_rotate_z(car_test_scene->lights->rot_z);
            mathutil_mtxA_tf_point(&w, &pts[i]);
        }
        memcpy(&pts[20], &pts[0], sizeof(Vec3));
        mathutil_mtxA_from_mtxB();
        avline_draw_strip_color(21, pts, &white);
        for (i = 0; i < 20; i++) {
            mathutil_mtxA_from_identity();
            mathutil_mtxA_rotate_y(car_test_scene->lights->rot_y);
            mathutil_mtxA_rotate_z(182.04445f * (i * 360 / 20));
            mathutil_mtxA_tf_point(&w, &pts[i]);
        }
        memcpy(&pts[20], &pts[0], sizeof(Vec3));
        mathutil_mtxA_from_mtxB();
        avline_draw_strip_color(21, pts, &white);
    }

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(&v, &v);
    light_load_spec(&v);
    GXInitLightPos(&light, v.x, v.y, v.z);
    GXInitLightDir(&light, v.x, v.y, v.z);
    GXInitLightSpot(&light, 0.0f, 0);
    {
        GXColor c = *(GXColor *)car_test_scene->lights->color;
        GXInitLightColor(&light, c);
    }
    GXInitLightDistAttn(&light, 0.0f, 0.0f, 0);
    light_load_obj(&light, 1);
    light_set_mask(1);
    av_material_set_ambient_color(0.6f, 0.6f, 0.6f);
}
/* fzgx:end car_test_update_lights */

/* fzgx:begin car_test_free */
void car_test_free(CarTest *test) {
    s8 i;

    for (i = 0; i < 41; i++) {
        alloc_free_to_heap(__OSCurrHeap, test->cars[i].body, "car_test.c", 787);
    }
    car_free_array(test->cars, 41);
    for (i = 0; i < 2; i++) {
        alloc_free_to_heap(__OSCurrHeap, test->lights[i].color, "car_test.c", 801);
    }
    alloc_free_to_heap(__OSCurrHeap, test->bg_color, "car_test.c", 804);
    alloc_free_to_heap(__OSCurrHeap, test->disp_masks, "car_test.c", 805);
    alloc_free_to_heap(__OSCurrHeap, test, "car_test.c", 806);
    font_disable_shadow();
    av_material_set_specular_scale(1.0f, 1.0f, 1.0f);
    av_material_set_texture_enable(1);
}
/* fzgx:end car_test_free */
