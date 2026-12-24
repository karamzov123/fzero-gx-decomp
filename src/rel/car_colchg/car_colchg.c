#include "types.h"
#include "game/render_view.h"
#include "game/rel_module.h"
#include "dol/gxutil.h"
#include "font.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "game/vec3.h"
#include "dolphin/gx/GXStruct.h"

/* car_colchg.c: the machine color-change test scene (fze.car_colchg.rel, one translation unit) */

/* one pad's button words: held, trigger and repeat */






/* one machine of the car table (0x440 bytes) */
typedef struct ColchgCar {
    u8 pad_0[0x324];
    s32 archive_id;
    u8 pad_328[0x90];
    s16 cv;
    u8 pad_3BA[0x86];
} ColchgCar;

/* one color entry of a machine's color list (car_color_lists): id -1 ends the list */
typedef struct ColorEntry {
    s16 id;
    s16 unread_halfword;
    u32 unread_word;
    u32 color;  /* 0xRRGGBBAA */
} ColorEntry;

/* the current selection */
typedef struct ColchgSelect {
    s16 car;
    s16 material_id;
    s16 material_index;
    s16 channel;
    u8 pad_8[0x4];
    s16 lod;
} ColchgSelect;


typedef struct CarEntry {
    s16 id;
    u8 pad_2[0x2];
    u32 lod_mask;
    u8 pad_8[0x18];
} CarEntry;



typedef struct LightObj {
    u8 data[0x40];
} LightObj;

typedef struct ColchgSubmode {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} ColchgSubmode;

#include "game/pad_state.h"

#include "game/pad.h"
#include "game/system_cursor.h"
#include "game/mode.h"


#include "game/game_main.h"
extern ColorEntry *car_color_lists[];


extern u32 light_calc_buf_size(u16, u16, u16);
extern void light_init_buf(void *);
#include "rel/main_rel/task_manager.h"
extern void event_exec(void);
extern void timer_set_main_events_done(void);
extern void event_exit(void);
extern void camera_manager_destroy(void);
extern void car_free_stock_array(void *);
extern void LightMain(u8 *buf);
extern void screen_fade_set_alpha(f32);
extern void av_material_set_ambient_color(f32, f32, f32);
extern void debug_text_set_pos_in_cells(int, int);
extern void debug_text_printf(const char *, ...);
extern void font_make_pad_format(char *, const char *, const char *, const char *);
extern void car_draw(ColchgCar *, s8, ColchgCar *, s16, u8, f32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_tf_point_xyz(Vec3 *, f32, f32, f32);
extern void light_load_spec(Vec3 *);
extern void GXInitLightPos(LightObj *, f32, f32, f32);
extern void GXInitLightDir(LightObj *, f32, f32, f32);
extern void GXInitLightSpot(void *lt_obj, f32 cutoff, u32 spot_func);
extern void GXInitLightColor(LightObj *, GXColor);
extern void GXInitLightDistAttn(void *lt_obj, f32 ref_dist, f32 ref_br, u32 dist_func);
extern void light_load_obj(LightObj *, int);
extern void light_set_mask(int);
extern void car_init_load_entry(s8, CarEntry *);
extern void car_load_array(void *, CarEntry *, s8);
extern void mode_submode_error_init(void);
extern void mode_submode_noop_main(void);
extern void mode_submode_noop_exit(void);

void colchg_mode_main(void);
void colchg_mode_draw(void);
void light_calc(void);
void colchg_submode_init(void);
void colchg_menu_disp(void);
void colchg_selcar_disp(ColchgCar *cars);
void colchg_selmate_disp(ColchgCar *cars);
void colchg_chgcol_disp(ColchgCar *cars);
void colchg_ezsel_disp(void);
void colchg_save_disp(void);
void colchg_load_disp(void);
void colchg_load_cars(void);
s32 colchg_car_from_above_view_callback(ColchgCar *car);
s32 colchg_car_from_below_view_callback(ColchgCar *car);

s16 colchg_car_name_language = 5;

void *colchg_light_buf = 0;
ColchgCar *colchg_cars = NULL;
ColchgSelect *colchg_select;
TaskManager *colchg_exec_event_manager;
TaskManager *colchg_disp_event_manager;
RenderView colchg_views[2];
s16 colchg_disp_event;
u32 colchg_saved_color[2];

/* fzgx:begin _prolog */
void _prolog(void) {
    s16 i;

    colchg_select = alloc_zeroed_from_heap(__OSCurrHeap, 0x10, "car_colchg.c", 0x93);
    colchg_cars = alloc_zeroed_from_heap(__OSCurrHeap, 0xAE40, "car_colchg.c", 0x94);
    for (i = 0; i < 0x29; i++) {
        colchg_cars[i].archive_id = -1;
    }
    colchg_light_buf = alloc_from_heap(__OSCurrHeap, light_calc_buf_size(0x20, 0x20, 0x40), "car_colchg.c", 0x96);
    light_init_buf(colchg_light_buf);
    colchg_exec_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "car_colchg.c", 0x97);
    event_init(colchg_exec_event_manager, 0x80);
    colchg_disp_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "car_colchg.c", 0x98);
    event_init(colchg_disp_event_manager, 0x80);
    camera_manager_create(colchg_exec_event_manager, colchg_disp_event_manager);
    system_cursor.countdown = 0;
    system_cursor.selected = 0x72;
    mode_next_submode = 0x72;
    screen_fade_set_alpha(0.0f);
    av_material_set_ambient_color(0.25f, 0.25f, 0.25f);
    event_set_manager(colchg_disp_event_manager);
    event_set("LightMain", (TaskCallback)LightMain, colchg_light_buf, 2);
    event_set("light_calc", (TaskCallback)light_calc, 0, 3);
    for (i = 0; i < 2; i++) {
        render_view_init(&colchg_views[i], 0x200, 0x200);
        render_view_alloc_image(&colchg_views[i]);
    }
    rel_loader_mode_main = colchg_mode_main;
    rel_loader_mode_draw = colchg_mode_draw;
    rel_loader_submode_init = colchg_submode_init;
}
/* fzgx:end _prolog */

/* fzgx:begin colchg_mode_main */
void colchg_mode_main(void) {
    if (fade_is_active() == 0) {
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 12)) {
            mode_next_submode = 0x75;
        }
    }
}
/* fzgx:end colchg_mode_main */

/* fzgx:begin colchg_mode_draw */
void colchg_mode_draw(void) {
    event_set_manager(colchg_exec_event_manager);
    event_exec();
    timer_set_main_events_done();
    event_set_manager(colchg_disp_event_manager);
    event_exec();
}
/* fzgx:end colchg_mode_draw */

/* fzgx:begin _epilog */
/* Frees the cars, the two view images, the events and the state. */
void _epilog(void) {
    s16 i;

    car_free_stock_array(colchg_cars);
    for (i = 0; i < 2; i++) {
        render_view_free_image(&colchg_views[i]);
    }
    event_set_manager(colchg_exec_event_manager);
    event_exit();
    event_set_manager(colchg_disp_event_manager);
    event_exit();
    alloc_free_to_heap(__OSCurrHeap, colchg_light_buf, "car_colchg.c", 0xDA);
    camera_manager_destroy();
    alloc_free_to_heap(__OSCurrHeap, colchg_select, "car_colchg.c", 0xDC);
}
/* fzgx:end _epilog */

/* fzgx:begin colchg_menu_init */
void colchg_menu_init(void) {
    // Creates the display event of the menu.
    event_set_manager(colchg_disp_event_manager);
    colchg_disp_event = event_set("colchg_menu_disp", (TaskCallback)colchg_menu_disp, 0, 8);
    fade_begin(1, 15, colchg_disp_event_manager);
}
/* fzgx:end colchg_menu_init */

/* fzgx:begin colchg_menu_main */
void colchg_menu_main(void) {
    s32 value;
    s8 delta;

    if (fade_is_active() == 0) {
        delta = 0;
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 3) || PAD_BIT(pad_any_buttons.repeat.analog, 3)) {
            delta = -1;
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 2) || PAD_BIT(pad_any_buttons.repeat.analog, 2)) {
            delta++;
        }
        value = system_cursor.selected + delta;
        value = (system_cursor.selected = (value > 0x73) ? 0x73 : ((value < 0x73) ? 0x73 : value));
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 8)) {
            mode_next_submode = value;
        }
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
            mode_next_submode = 0x75;
        }
    }
}
/* fzgx:end colchg_menu_main */

/* fzgx:begin colchg_menu_exit */
// Removes the display event.
void colchg_menu_exit(void) {
    event_set_manager(colchg_disp_event_manager);
    event_remove(colchg_disp_event);
}
/* fzgx:end colchg_menu_exit */

/* fzgx:begin colchg_selcar_init */
void colchg_selcar_init(void) {
    colchg_load_cars();
    event_set_manager(colchg_disp_event_manager);
    colchg_disp_event = event_set("colchg_selcar_disp", (TaskCallback)colchg_selcar_disp, colchg_cars, 8);
    fade_begin(1, 15, colchg_disp_event_manager);
}
/* fzgx:end colchg_selcar_init */

/* fzgx:begin colchg_selcar_main */
void colchg_selcar_main(void) {
    ColorEntry *entries;
    s32 value;
    s8 delta;

    if (fade_is_active() == 0) {
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
            mode_next_submode = 0x72;
        }
        delta = 0;
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 0) || PAD_BIT(pad_any_buttons.repeat.analog, 0)) {
            delta = -1;
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 1) || PAD_BIT(pad_any_buttons.repeat.analog, 1)) {
            delta++;
        }
        if (delta != 0) {
            value = colchg_select->car + delta;
            colchg_select->car = value > 40 ? 0 : value < 0 ? 40 : value;
        }
        entries = car_color_lists[colchg_select->car];
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 8) && entries->id != -1) {
            mode_next_submode = 0x76;
        }
    }
}
/* fzgx:end colchg_selcar_main */

/* fzgx:begin colchg_selcar_exit */
// Removes the display event.
void colchg_selcar_exit(void) {
    event_set_manager(colchg_disp_event_manager);
    event_remove(colchg_disp_event);
}
/* fzgx:end colchg_selcar_exit */

/* fzgx:begin colchg_selmate_init */
void colchg_selmate_init(void) {
    ColorEntry *entries = car_color_lists[colchg_select->car];

    event_set_manager(colchg_disp_event_manager);
    colchg_disp_event = event_set("colchg_selmate_disp", (TaskCallback)colchg_selmate_disp, colchg_cars, 8);
    fade_begin(1, 15, colchg_disp_event_manager);
    colchg_select->material_id = entries[colchg_select->material_index].id;
    colchg_saved_color[0] = entries[colchg_select->material_index].color;
}
/* fzgx:end colchg_selmate_init */

/* fzgx:begin colchg_selmate_main */
void colchg_selmate_main(void) {
    ColorEntry *entries;
    s8 change;
    s16 count;
    s32 index;

    entries = car_color_lists[colchg_select->car];
    if (fade_is_active() == 0) {
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 8)) {
            mode_next_submode = 0x77;
        }
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
            mode_next_submode = 0x73;
        }
        change = 0;
        // Direct polling of the button-edge reads and the second button-edge source.
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 0) || PAD_BIT(pad_any_buttons.repeat.analog, 0)) {
            change = -1;
        }
        // Direct polling of the button-edge reads and the second button-edge source.
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 1) || PAD_BIT(pad_any_buttons.repeat.analog, 1)) {
            change++;
        }
        if (change != 0) {
            count = 0;
            while (car_color_lists[colchg_select->car][count].id != -1) {
                count++;
            }
            entries[colchg_select->material_index].color = colchg_saved_color[0];
            index = colchg_select->material_index + change;
            if (index > count - 1) {
                index = 0;
            } else if (index < 0) {
                index = count - 1;
            }
            colchg_select->material_index = index;
            if (entries[colchg_select->material_index].id == -1) {
                index = colchg_select->material_index - change;
                if (index > count - 1) {
                    index = 0;
                } else if (index < 0) {
                    index = count - 1;
                }
                colchg_select->material_index = index;
            }
            colchg_select->material_id = entries[colchg_select->material_index].id;
            colchg_saved_color[0] = entries[colchg_select->material_index].color;
        }
        if (game_frame_count & 1) {
            entries[colchg_select->material_index].color = 0;
        } else {
            entries[colchg_select->material_index].color = -1;
        }
    }
}
/* fzgx:end colchg_selmate_main */

/* fzgx:begin colchg_selmate_exit */
void colchg_selmate_exit(void) {
    ColorEntry *entries = car_color_lists[colchg_select->car];

    event_set_manager(colchg_disp_event_manager);
    event_remove(colchg_disp_event);
    entries[colchg_select->material_index].color = colchg_saved_color[0];
}
/* fzgx:end colchg_selmate_exit */

/* fzgx:begin colchg_chgcol_init */
void colchg_chgcol_init(void) {
    event_set_manager(colchg_disp_event_manager);
    colchg_disp_event = event_set("colchg_chgcol_disp", (TaskCallback)colchg_chgcol_disp, colchg_cars, 8);
    fade_begin(1, 15, colchg_disp_event_manager);
}
/* fzgx:end colchg_chgcol_init */

/* fzgx:begin colchg_chgcol_main */
/* Splits an RGBA word into its R, G and B channels; returns the array.
 * REVIEW NOTE: inferred helper, inlined at its only call. Retail forms the array's address before the three stores and
 * keeps it for the print loop; assigning the array to the pointer directly gives 5 other rows. */
static inline s16 *colchg_unpack_color(s16 *rgb, u32 color) {
    rgb[0] = color >> 24;
    rgb[1] = (color >> 16) & 0xFF;
    rgb[2] = (color >> 8) & 0xFF;
    return rgb;
}

// Channel editor: pick R/G/B with left/right, change it with up/down, write it back into the entry.
void colchg_chgcol_main(void) {
    s16 rgb[3];
    s16 *chan;
    ColorEntry *entries;
    u32 color;
    s8 delta;
    s8 step;
    s8 i;
    s32 value;
    u8 shift;

    if (fade_is_active() == 0) {
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
            mode_next_submode = 0x76;
        }
        delta = 0;
        step = 0;
        entries = car_color_lists[colchg_select->car];
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 3) || PAD_BIT(pad_any_buttons.repeat.analog, 3)) {
            delta = -1;
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 2) || PAD_BIT(pad_any_buttons.repeat.analog, 2)) {
            delta++;
        }
        if (delta != 0) {
            value = colchg_select->channel + delta;
            colchg_select->channel = value > 2 ? 0 : value < 0 ? 2 : value;
        }
        color = entries[colchg_select->material_index].color;
        chan = colchg_unpack_color(rgb, color);
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 0) || PAD_BIT(pad_any_buttons.repeat.analog, 0)) {
            step = -1;
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 1) || PAD_BIT(pad_any_buttons.repeat.analog, 1)) {
            step++;
        }
        if (step != 0) {
            value = rgb[colchg_select->channel] + step;
            rgb[colchg_select->channel] = value > 255 ? 0 : value < 0 ? 255 : value;
        }
        shift = (3 - colchg_select->channel) * 8;
        entries[colchg_select->material_index].color &= ~(0xFF << shift);
        entries[colchg_select->material_index].color |= rgb[colchg_select->channel] << shift;
        {
            /* the R/G/B name table (lbl_9_rodata_8) points at the retail strings */
            char *names[3] = {"R", "G", "B"};

            debug_text_set_pos_in_cells(2, 0x14);
            for (i = 0; i < 3; i++) {
                debug_text_printf("%s%s:%d\n", i == colchg_select->channel ? ">" : " ", names[i], chan[i]);
            }
        }
    }
}
/* fzgx:end colchg_chgcol_main */

/* fzgx:begin colchg_chgcol_exit */
// Removes the display event.
void colchg_chgcol_exit(void) {
    event_set_manager(colchg_disp_event_manager);
    event_remove(colchg_disp_event);
}
/* fzgx:end colchg_chgcol_exit */

/* fzgx:begin colchg_ezsel_init */
// Register the easy-selection display callback and retain its menu handle.
void colchg_ezsel_init(void) {
    event_set_manager(colchg_disp_event_manager);
    colchg_disp_event = event_set("colchg_ezsel_disp", (TaskCallback)colchg_ezsel_disp, 0, 8);
}
/* fzgx:end colchg_ezsel_init */

/* fzgx:begin colchg_ezsel_main */
void colchg_ezsel_main(void) {
    s8 change;
    s32 value;

    if (fade_is_active() == 0) {
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
            mode_next_submode = 0x72;
        }
        change = 0;
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 0) || PAD_BIT(pad_any_buttons.repeat.analog, 0)) {
            change = -1;
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 1) || PAD_BIT(pad_any_buttons.repeat.analog, 1)) {
            change++;
        }
        if (change != 0) {
            value = colchg_select->car + change;
            colchg_select->car = value > 40 ? 0 : value < 0 ? 40 : value;
        }
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 8)) {
            mode_next_submode = 0x76;
        }
    }
}
/* fzgx:end colchg_ezsel_main */

/* fzgx:begin colchg_ezsel_exit */
// Removes the display event.
void colchg_ezsel_exit(void) {
    event_set_manager(colchg_disp_event_manager);
    event_remove(colchg_disp_event);
}
/* fzgx:end colchg_ezsel_exit */

/* fzgx:begin colchg_save_init */
// Register the save-screen callback and reset the color-change save state.
void colchg_save_init(void) {
    event_set_manager(colchg_disp_event_manager);
    colchg_disp_event = event_set("colchg_save_disp", (TaskCallback)colchg_save_disp, 0, 8);
    mode_next = 10;
}
/* fzgx:end colchg_save_init */

/* fzgx:begin colchg_save_main */
void colchg_save_main(void) {
    if (fade_is_active() == 0) {
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
            mode_next = 10;
        }
    }
}
/* fzgx:end colchg_save_main */

/* fzgx:begin colchg_save_exit */
// Removes the display event.
void colchg_save_exit(void) {
    event_set_manager(colchg_disp_event_manager);
    event_remove(colchg_disp_event);
}
/* fzgx:end colchg_save_exit */

/* fzgx:begin colchg_load_init */
// Loads the cars and creates the display event.
void colchg_load_init(void) {
    colchg_load_cars();
    event_set_manager(colchg_disp_event_manager);
    colchg_disp_event = event_set("colchg_load_disp", (TaskCallback)colchg_load_disp, 0, 8);
    fade_begin(1, 15, colchg_disp_event_manager);
}
/* fzgx:end colchg_load_init */

/* fzgx:begin colchg_load_main */
void colchg_load_main(void) {
    if (fade_is_active() == 0) {
        mode_next_submode = 0x73;
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 9)) {
            mode_next_submode = 0x72;
        }
        if (PAD_BIT(pad_any_buttons.pressed.buttons, 8)) {
            mode_next_submode = 0x76;
        }
    }
}
/* fzgx:end colchg_load_main */

/* fzgx:begin colchg_load_exit */
void colchg_load_exit(void) {
    // Removes the display event.
    event_set_manager(colchg_disp_event_manager);
    event_remove(colchg_disp_event);
}
/* fzgx:end colchg_load_exit */

/* fzgx:begin colchg_menu_disp */
void colchg_menu_disp(void) {
    s8 i;

    font_set_pos(160.0f, 50.0f);
    font_printf("[ \x83\x81\x83j\x83\x85\x81[ ]\n\n");  /* "[ menu ]" */
    for (i = 0x72; i < 0x79; i++) {
        switch (i) {
        case 0x73:
            font_printf("%s\x83}\x83V\x83\x93\x83Z\x83\x8C\x83N\x83g\n",  /* "%s machine select" */
                       system_cursor.selected == i ? "*" : " ");
            break;
        }
    }
}
/* fzgx:end colchg_menu_disp */

/* fzgx:begin colchg_car_from_above_view_callback */
s32 colchg_car_from_above_view_callback(ColchgCar *car) {
    s16 lod = colchg_select->lod;

    mathutil_mtxA_from_translate_xyz(0.0f, 0.0f, -10.0f);
    mathutil_mtxA_rotate_y(-0x8000);
    mathutil_mtxA_rotate_x(0x10000 - 0x2000);
    mathutil_mtxA_rotate_y(((game_frame_count % 360) * 182.04444885253906f));
    mathutil_mtxA_scale_uniform(2.0f);
    gxutil_load_pos_nrm_mtxA();
    car_draw(car, lod, car, 0, car->cv, 1.0f);
    return 0;
}
/* fzgx:end colchg_car_from_above_view_callback */

/* fzgx:begin colchg_car_from_below_view_callback */
s32 colchg_car_from_below_view_callback(ColchgCar *car) {
    s16 lod = colchg_select->lod;

    mathutil_mtxA_from_translate_xyz(0.0f, 0.0f, -10.0f);
    mathutil_mtxA_rotate_y(-0x8000);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y((182.04444885253906f * (game_frame_count % 360)));
    mathutil_mtxA_scale_uniform(2.0f);
    gxutil_load_pos_nrm_mtxA();
    car_draw(car, lod, car, 0, car->cv, 1.0f);
    return 0;
}
/* fzgx:end colchg_car_from_below_view_callback */

/* fzgx:begin colchg_selcar_disp */
#include "rel/main_rel/car_name.h"
void colchg_selcar_disp(ColchgCar *cars) {
    char format[32];
    char longest[32];
    char text[32];
    char name[32];
    FontDrawPacket panel;
    s16 car_id = colchg_select->car;
    s16 i;
    s32 max_length;
    ColorEntry *entries = car_color_lists[car_id];

    font_set_pos(160.0f, 50.0f);
    font_printf("[ \x83}\x83V\x83\x93\x83Z\x83\x8C\x83N\x83g ]\n\n");  /* "[ machine select ]" */
    max_length = 0;
    car_get_name(colchg_select->car, colchg_car_name_language, name);
    for (i = 0; i < 41; i++) {
        s32 length = strlen(name);
        if (length > max_length) {
            max_length = length;
            strcpy(longest, name);
        }
    }
    font_make_pad_format(format, "%%-%ds", longest, name);
    sprintf(text, format, name);
    font_set_scale(250.0f / font_get_width(text), 1.0f);
    font_printf(text);
    font_set_scale(1.0f, 1.0f);
    font_set_scale(1.0f, 1.0f);
    font_printf("(%2d)\n", colchg_select->car);
    if (PAD_BIT(pad_any_buttons.held.buttons, 8) && entries->id == -1) {
        /* "this machine cannot change color" */
        font_printf("\x82\xB1\x82\xCC\x82\xAD\x82\xE9\x82\xDC\x82\xCD\x83J\x83\x89\x81[\x83`\x83" "F\x83\x93\x83W\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\n");
    }
    for (i = 0; i < 2; i++) {
        panel = sprite_default_packet;
        panel.z = 255.0f;
        panel.y = 0.5f * (480.0f * (i % 2));
        switch (i) {
        case 0:
            render_view_draw_as_sprite(&colchg_views[i], &panel, (RenderViewCallback)colchg_car_from_above_view_callback, &cars[car_id]);
            break;
        case 1:
            render_view_draw_as_sprite(&colchg_views[i], &panel, (RenderViewCallback)colchg_car_from_below_view_callback, &cars[car_id]);
            break;
        }
    }
}
/* fzgx:end colchg_selcar_disp */

/* fzgx:begin colchg_selmate_disp */
static inline s16 colchg_count_materials(ColorEntry *entry) {
    s16 count = 0;
    while (entry->id != -1) {
        entry++;
        count++;
    }
    return count;
}

void colchg_selmate_disp(ColchgCar *cars) {
    FontDrawPacket panel;
    s16 i;
    ColorEntry *entry;
    s16 car_id;

    car_id = colchg_select->car;
    font_set_pos(160.0f, 50.0f);
    entry = car_color_lists[colchg_select->car];
    /* "[ material select ]" */
    font_printf("[ \x83}\x83" "e\x83\x8A\x83" "A\x83\x8B\x83Z\x83\x8C\x83N\x83g ]\n\n%2d(ID%d/%d))\n",
               colchg_select->material_id, colchg_select->material_index, colchg_count_materials(entry) - 1);
    for (i = 0; i < 2; i++) {
        panel = sprite_default_packet;
        panel.z = 255.0f;
        panel.y = 480.0f * (i % 2) * 0.5f;
        switch (i) {
        case 0:
            render_view_draw_as_sprite(&colchg_views[i], &panel, (RenderViewCallback)colchg_car_from_above_view_callback, &cars[car_id]);
            break;
        case 1:
            render_view_draw_as_sprite(&colchg_views[i], &panel, (RenderViewCallback)colchg_car_from_below_view_callback, &cars[car_id]);
            break;
        }
    }
}
/* fzgx:end colchg_selmate_disp */

/* fzgx:begin colchg_chgcol_disp */
void colchg_chgcol_disp(ColchgCar *cars) {
    FontDrawPacket panel;
    s16 car_id = colchg_select->car;
    s16 i;

    font_set_pos(160.0f, 50.0f);
    font_printf("[ \x83J\x83\x89\x81[\x83`\x83" "F\x83\x93\x83W ]\n");  /* "[ color change ]" */
    for (i = 0; i < 2; i++) {
        panel = sprite_default_packet;
        panel.z = 255.0f;
        panel.y = 480.0f * (i % 2) * 0.5f;
        switch (i) {
        case 0:
            render_view_draw_as_sprite(&colchg_views[i], &panel, (RenderViewCallback)colchg_car_from_above_view_callback, &cars[car_id]);
            break;
        case 1:
            render_view_draw_as_sprite(&colchg_views[i], &panel, (RenderViewCallback)colchg_car_from_below_view_callback, &cars[car_id]);
            break;
        }
    }
}
/* fzgx:end colchg_chgcol_disp */

/* fzgx:begin colchg_ezsel_disp */
#include "rel/main_rel/car_name.h"
void colchg_ezsel_disp(void) {
    char name[0x20];

    debug_text_set_pos_in_cells(0x14, 0x14);
    debug_text_printf("%2d/%2d [%-16s]", colchg_select->car, 0x29, car_get_name(colchg_select->car, 0, name));
}
/* fzgx:end colchg_ezsel_disp */

/* fzgx:begin colchg_save_disp */
void colchg_save_disp(void) {
    debug_text_set_pos_in_cells(0x14, 0x14);
    debug_text_printf("Save?\n");
}
/* fzgx:end colchg_save_disp */

/* fzgx:begin colchg_load_disp */
void colchg_load_disp(void) {
    debug_text_set_pos_in_cells(0x14, 0xA);
    debug_text_printf("Select Load Data\n");
}
/* fzgx:end colchg_load_disp */

/* fzgx:begin light_calc */
void light_calc(void) {
    static const GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};
    LightObj light;
    Vec3 dir;

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point_xyz(&dir, 200.0f, 200.0f, 200.0f);
    light_load_spec(&dir);
    GXInitLightPos(&light, dir.x, dir.y, dir.z);
    GXInitLightDir(&light, dir.x, dir.y, dir.z);
    GXInitLightSpot(&light, 0.0f, 0);
    GXInitLightColor(&light, color);
    GXInitLightDistAttn(&light, 0.0f, 0.0f, 0);
    light_load_obj(&light, 1);
    light_set_mask(1);
    av_material_set_ambient_color(0.6f, 0.6f, 0.6f);
}
/* fzgx:end light_calc */

/* fzgx:begin colchg_load_cars */
void colchg_load_cars(void) {
    CarEntry entries[0x29];
    s8 i;

    for (i = 0; i < 0x29; i++) {
        car_init_load_entry(i, &entries[i]);
        entries[i].lod_mask = 1;
        entries[i].id = i;
    }
    car_load_array(colchg_cars, entries, 0x29);
}
/* fzgx:end colchg_load_cars */

/* fzgx:begin colchg_submode_init */
ColchgSubmode colchg_submodes[9] = {
    {"SMD_CARCOLCHG_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_CARCOLCHG_MENU", colchg_menu_init, colchg_menu_main, colchg_menu_exit},
    {"SMD_CARCOLCHG_SELCAR", colchg_selcar_init, colchg_selcar_main, colchg_selcar_exit},
    {"SMD_CARCOLCHG_LOAD", colchg_load_init, colchg_load_main, colchg_load_exit},
    {"SMD_CARCOLCHG_SAVE", colchg_save_init, colchg_save_main, colchg_save_exit},
    {"SMD_CARCOLCHG_SELTEX", colchg_selmate_init, colchg_selmate_main, colchg_selmate_exit},
    {"SMD_CARCOLCHG_CHGCOL", colchg_chgcol_init, colchg_chgcol_main, colchg_chgcol_exit},
    {"SMD_CARCOLCHG_EZSEL", colchg_ezsel_init, colchg_ezsel_main, colchg_ezsel_exit},
    {"SMD_CARCOLCHG_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
};

// Installs the handlers of the current submode and runs its init.
void colchg_submode_init(void) {
    ColchgSubmode *scene = colchg_submodes;

    scene += mode_current_submode - 0x71;
    rel_loader_submode_main = scene->main;
    rel_loader_submode_exit = scene->exit;
    scene->init();
}
/* fzgx:end colchg_submode_init */
