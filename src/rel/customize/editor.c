#include "types.h"
#include "game/pad_state.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSCache.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/customize/emblem_editor.h"
#include "font.h"
#include "game/pad.h"

/* the editing window (lbl_3_bss_A23EC) */
typedef struct EditWindow {
    u8 page; /* the preview canvas shown now; the other one is drawn into */
    u8 pad_1[3];
    u8 *preview[2];
    u32 flags;
    u8 dragging; /* a line, box or circle has its first corner */
    u8 zoom;     /* 1, 2 or 4 */
    u8 port;
    u8 pad_13;
    s16 fade;
    u8 hold; /* frames the button has been held */
    u8 unk_17;
    u8 unk_18;
    u8 pad_19[3];
} EditWindow;

#include "game/game_main.h"

extern void (*lbl_3_data_3738[18])(EmblemEditor *);
extern u8 fn_3_19C94(void);
extern GXColor color_picker_get_color(void);
extern void fn_3_1445C(void);
extern u8 fn_3_14600(void);
extern GXColor fn_3_19F7C(u8 *, s16, s16);
extern void color_picker_reset_blend(void);
void color_picker_set_color(GXColor color);
void customize_editor_update_canvas(u8 *canvas);
extern void fn_3_19CA4(void);
extern void fn_3_19CCC(void);
extern void DCStoreRange(void *, u32);
extern f32 lbl_8006D188(s32);
extern s32 fn_1_4FC50(const FontDrawPacket *, u32, u16, u16, void *);
extern void fn_1_52690(const FontDrawPacket *, FontVertex *);
extern s8 fn_1_A5DC4(void);
extern void debug_draw_begin(void);
extern void debug_draw_rect_fill(s16, s16, s16, s16, GXColor);
extern void debug_draw_end(void);
extern void fn_1_4E0F4(void);
extern void emblem_canvas_set_pixel(u8 *canvas, s16 x, s16 y, GXColor color);
void customize_editor_draw_checkerboard(const FontDrawPacket *packet, FontVertex *vertices);
void customize_editor_draw_grid(void);
void customize_editor_draw_cursor(s16, s16);

#if VERSION != VERSION_JPN
u8 lbl_3_bss_A23E8 = 0;
#endif
EditWindow lbl_3_bss_A23EC;
u8 lbl_3_bss_A2408;
s16 lbl_3_bss_A240A;
s16 lbl_3_bss_A240C;

/* Unknown retail object: .rodata 0x538, 4 bytes (colour FF FF FF FF). No code or data in any REL refers to it. */
const GXColor lbl_3_rodata_538 = {0xFF, 0xFF, 0xFF, 0xFF};

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#define WINDOW lbl_3_bss_A23EC
/* the preview canvas being drawn */
#define PREVIEW WINDOW.preview[(WINDOW.page + 1) % 2]

void customize_editor_init(void) {
    EmblemEditor *editor;

    editor = fn_3_14074();
    editor->x = 0x20;
    editor->y = 0x20;
    WINDOW.flags = 0x20000000;
    WINDOW.zoom = 1;
    WINDOW.hold = 0;
    WINDOW.page = 0;
    WINDOW.preview[0] = fn_1_45D0(__OSCurrHeap, 0x2000, "editor.c", VERSION_SELECT(0x4A, 0x4A, 0x49));
    WINDOW.preview[1] = fn_1_45D0(__OSCurrHeap, 0x2000, "editor.c", VERSION_SELECT(0x4B, 0x4B, 0x4A));
#if VERSION != VERSION_JPN
    fn_80008BEC(WINDOW.preview[0], 0, 0x2000);
    fn_80008BEC(WINDOW.preview[1], 0, 0x2000);
#endif
    lbl_3_bss_A2408 = 0;
}

void customize_editor_open(void) {
    WINDOW.flags = 0x80000000;
}

void customize_editor_close(void) {
    WINDOW.dragging = 0;
    WINDOW.flags = 0x40000000;
}

void customize_editor_free_previews(void) {
    fn_1_46B4(__OSCurrHeap, WINDOW.preview[0], "editor.c", VERSION_SELECT(0x71, 0x71, 0x6D));
    fn_1_46B4(__OSCurrHeap, WINDOW.preview[1], "editor.c", VERSION_SELECT(0x72, 0x72, 0x6E));
}

void customize_editor_cycle_zoom(void) {
    WINDOW.zoom *= 2;
    if (WINDOW.zoom > 6) {
        WINDOW.zoom = 1;
    }
}

#define PAD lbl_1_bss_9F8[WINDOW.port]
#define RUN_TOOL(n) lbl_3_data_3738[n](editor)

void customize_editor_refresh_preview(void) {
    EmblemEditor *editor;
    u8 *canvas;
    GXColor color;

    editor = fn_3_14074();
    fn_80008BEC(PREVIEW, 0, 0x2000);
    if (!(WINDOW.flags & 0x20000000)) {
        if (fn_3_19C94() != 9 && fn_3_19C94() != 10) {
            customize_editor_draw_grid();
        } else {
            editor->tool = fn_3_19C94();
        }
        if ((PAD_BIT(PAD.pressed.buttons, 8)) && (WINDOW.flags & 0x40000000)) {
            editor = fn_3_14074();
            canvas = editor->canvas;
            editor->canvas = PREVIEW;
            editor->color = color_picker_get_color();
            RUN_TOOL(0);
            editor->canvas = canvas;
            WINDOW.flags = 0x80000000;
            return;
        }
        if (PAD_BIT(PAD.held.buttons, 8) && (WINDOW.flags & 0x80000000)) {
            switch (editor->tool) {
            case 1:
                editor->color = color_picker_get_color();
                RUN_TOOL(editor->tool);
                if (WINDOW.hold > 39) {
                    editor->flags |= 0x04000000;
                    fn_3_1445C();
                    WINDOW.hold = 0;
                } else if (!fn_3_14600()) {
                    WINDOW.hold++;
                }
                break;
            case 0:
                editor->color = color_picker_get_color();
                RUN_TOOL(editor->tool);
                if (WINDOW.hold > 39) {
                    editor->flags |= 0x04000000;
                    fn_3_1445C();
                    WINDOW.hold = 0;
                } else if (!fn_3_14600()) {
                    WINDOW.hold++;
                }
#if VERSION != VERSION_JPN
                return;
#endif
            }
        }
        if ((PAD_BIT(PAD.pressed.buttons, 8)) && (WINDOW.flags & 0x80000000)) {
            editor->color = color_picker_get_color();
            switch (editor->tool) {
            case 2:
                RUN_TOOL(editor->tool);
                fn_3_1445C();
                break;
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
                if (!WINDOW.dragging) {
                    editor->start_x = editor->x;
                    editor->start_y = editor->y;
                    WINDOW.dragging = 1;
                } else {
                    WINDOW.dragging = 0;
                    DCInvalidateRange(PREVIEW, 0x2000);
                    RUN_TOOL(editor->tool);
                    DCStoreRange(PREVIEW, 0x2000);
                    fn_3_1445C();
                }
                break;
            }
        }
        if (editor->tool == 9) {
            if (PAD_BIT(PAD.pressed.buttons, 0) || PAD_BIT(PAD.pressed.analog, 0)) {
                editor->turn |= 0x20000000;
            }
            if ((PAD_BIT(PAD.pressed.buttons, 1)) || (PAD_BIT(PAD.pressed.analog, 1))) {
                editor->turn |= 0x10000000;
            }
            RUN_TOOL(fn_3_19C94());
        }
        if (editor->tool == 10) {
            if (PAD_BIT(PAD.pressed.buttons, 0) || PAD_BIT(PAD.pressed.analog, 0)) {
                editor->turn |= 0x20000000;
            }
            if ((PAD_BIT(PAD.pressed.buttons, 1)) || (PAD_BIT(PAD.pressed.analog, 1))) {
                editor->turn |= 0x10000000;
            }
            if ((PAD_BIT(PAD.pressed.buttons, 3)) || (PAD_BIT(PAD.pressed.analog, 3))) {
                editor->turn |= 0x80000000;
            }
            if ((PAD_BIT(PAD.pressed.buttons, 2)) || (PAD_BIT(PAD.pressed.analog, 2))) {
                editor->turn |= 0x40000000;
            }
            RUN_TOOL(fn_3_19C94());
        }
    }
    if ((PAD_BIT(PAD.pressed.buttons, 10))) {
        color = fn_3_19F7C(editor->canvas, editor->x, editor->y);
        editor->color = color;
        if (color.a) {
            color_picker_reset_blend();
            color_picker_set_color(color);
        }
    }
    switch (editor->tool) {
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
        if (WINDOW.dragging) {
            canvas = editor->canvas;
            editor->canvas = PREVIEW;
            editor->color = color_picker_get_color();
            DCInvalidateRange(PREVIEW, 0x2000);
            if (editor->tool == 7) {
                RUN_TOOL(4);
            } else if (editor->tool == 8) {
                RUN_TOOL(5);
            } else {
                RUN_TOOL(editor->tool);
            }
            customize_editor_update_canvas(PREVIEW);
            DCStoreRange(PREVIEW, 0x2000);
            editor->canvas = canvas;
        } else {
            editor->color = color_picker_get_color();
            canvas = editor->canvas;
            editor->canvas = PREVIEW;
            RUN_TOOL(0);
            editor->canvas = canvas;
        }
        break;
    default:
        canvas = editor->canvas;
        editor->color = color_picker_get_color();
        editor->canvas = PREVIEW;
        RUN_TOOL(0);
        editor->canvas = canvas;
        break;
    }
    if ((PAD_BIT(PAD.pressed.buttons, 9))) {
        sound_se_play(0xA9150500);
        switch (editor->tool) {
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
            if (!WINDOW.dragging) {
                WINDOW.dragging = 0;
                WINDOW.flags = 0x20000000;
                fn_3_19CA4();
            } else {
                WINDOW.dragging = 0;
            }
            break;
        case 0:
        case 1:
        case 9:
        case 10:
            fn_3_1445C();
            /* fall through */
        default:
            WINDOW.dragging = 0;
            WINDOW.flags = 0x20000000;
            fn_3_19CCC();
            break;
        }
    }
    editor->turn = 0;
}

/* draws the editing window: the grid, its frame, the canvas at the current zoom, the cursor and the small view */
void customize_editor_draw_window(s16 time) {
    s16 half_w;
    s16 half_h;
    s16 x;
    s16 y;
    u8 off_x;
    u8 off_y;
    u8 pulse;
    GXColor color;
    FontDrawPacket p;
    EmblemEditor *editor;
    s32 size;

    editor = fn_3_14074();
    if (WINDOW.flags & 0x20000000) {
        WINDOW.fade = CLAMP(WINDOW.fade - 1, 0, 5);
    } else {
        WINDOW.fade = CLAMP(WINDOW.fade + 1, 0, 5);
    }
    size = 64 / WINDOW.zoom;
    x = editor->x;
    y = editor->y;
    half_w = size / 2;
    half_h = size / 2;
    if (x - half_w < 0) {
        x = half_w;
    } else if (x + half_w >= 64) {
        x = 64 - half_w;
    }
    if (y - half_h < 0) {
        y = half_h;
    } else if (y + half_h >= 64) {
        y = 64 - half_h;
    }

    p = lbl_1_rodata_26F8;
    p.image = VERSION_SELECT(0x863A, 0x863A, 0x8639);
    p.x = 192.0f;
    p.y = 105.0f;
    p.z = 90.0f;
    p.scale_x = 32.0f;
    p.scale_y = 32.0f;
    p.flags = 0x400000A;
    p.alpha = 0.0f;
    p.vertex_callback = customize_editor_draw_checkerboard;
    fn_1_4F734(&p);

    p = lbl_1_rodata_26F8;
    p.image = VERSION_SELECT(0x8607, 0x8607, 0x8606);
    p.x = 184.0f;
    p.y = 86.0f;
    p.z = 100.0f;
    p.flags = 5;
    fn_1_4F734(&p);
    p.x = fn_1_48690(p.image) + 184;
    p.flags |= 0x80000;
    fn_1_4F734(&p);
    if (editor->flags & 0x80000000) {
        customize_editor_draw_cursor(192, 105);
    }

    p = lbl_1_rodata_26F8;
    p.image = VERSION_SELECT(0x8605, 0x8605, 0x8604);
    p.x = 175.0f;
    p.y = 88.0f;
    p.z = 90.0f;
    p.alpha = 0.5f + WINDOW.fade / 10.0f;
    p.flags = 5;
    fn_1_4F734(&p);
    p.x = 420.0f;
    p.y = 88.0f;
    p.z = 90.0f;
    p.flags = 0x80005;
    fn_1_4F734(&p);
    p.x = 175.0f;
    p.y = 334.0f;
    p.z = 90.0f;
    p.flags = 0x100005;
    fn_1_4F734(&p);
    p.x = 420.0f;
    p.y = 334.0f;
    p.z = 90.0f;
    p.flags |= 0x80000;
    fn_1_4F734(&p);

    p = lbl_1_rodata_26F8;
    p.image = VERSION_SELECT(0x8603, 0x8603, 0x8602);
    p.x = 202 + (half_w + (editor->x - x)) * WINDOW.zoom * 4 + WINDOW.zoom * 2;
    p.y = 94 + (half_h + (editor->y - y)) * WINDOW.zoom * 4 + WINDOW.zoom * 2;
    p.z = 29.0f;
    p.flags = 10;
    fn_1_4F734(&p);
    GXInvalidateTexAll();

    p = lbl_1_rodata_26F8;
    p.x = 320.0f;
    p.y = 232.0f;
    p.z = 50.0f;
    p.scale_x = p.scale_y = 4.0f * WINDOW.zoom;
    p.flags = 0x400000A;
    p.vertex_callback = fn_1_52690;
    if (WINDOW.zoom > 1) {
        fn_1_517EC(&p, x - half_w, y - half_h, half_w * 2, half_h * 2, 64, 64);
    }
    fn_1_4FC50(&p, 5, 64, 64, editor->canvas);

    p = lbl_1_rodata_26F8;
    p.x = 480.0f;
    p.y = 92.0f;
    p.z = 50.0f;
    p.scale_x = 1.0f;
    p.scale_y = 480.0f / 448.0f;
    p.flags = 5;
    fn_1_4FC50(&p, 5, 64, 64, editor->canvas);

    color = color_picker_get_color();
    off_x = WINDOW.unk_17 * WINDOW.zoom;
    off_y = WINDOW.unk_18 * WINDOW.zoom;
    pulse = 64.0f * (1.0f + lbl_8006D188(65535.0f * (lbl_801A66A0 % 120) / 119.0f));

    p = lbl_1_rodata_26F8;
    p.x = 320.0f;
    p.y = 232.0f;
    p.z = 30.0f;
    p.scale_x = p.scale_y = 4.0f * WINDOW.zoom;
    p.flags = 10;
    p.vertex_callback = fn_1_52690;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (!PPC_RLWNM(WINDOW.flags, 3, 31, 31)) {
        if (color.r >= 8 || color.g >= 8 || color.b >= 8) {
            p.color.r = p.color.g = p.color.b = 255 - pulse;
        }
        if (color.r < 248 || color.g < 248 || color.b < 248) {
            p.color_add.r = p.color_add.g = p.color_add.b = pulse;
        }
    } else {
        p.color.r = p.color.g = p.color.b = 255;
        p.color_add.r = p.color_add.g = p.color_add.b = 0;
    }
    if (WINDOW.zoom > 1) {
        fn_1_517EC(&p, off_x + (x - half_w), off_y + (y - half_h), half_w * 2, half_h * 2, 64, 64);
    }
    fn_1_4FC50(&p, 5, 64, 64, PREVIEW);

    p = lbl_1_rodata_26F8;
    p.x = 480.0f;
    p.y = 92.0f;
    p.z = 30.0f;
    p.scale_x = 1.0f;
    p.scale_y = 480.0f / 448.0f;
    p.flags = 5;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (!PPC_RLWNM(WINDOW.flags, 3, 31, 31)) {
        p.color.r = p.color.g = p.color.b = 255 - pulse * 2;
        p.color_add.r = p.color_add.g = p.color_add.b = pulse * 2;
    } else {
        p.color.r = p.color.g = p.color.b = 255;
        p.color_add.r = p.color_add.g = p.color.b = 0; /* retail clears color.b here, not color_add.b */
    }
#if VERSION == VERSION_JPN
    fn_1_4FC50(&p, 5, 64, 64, WINDOW.preview[WINDOW.page]);
#else
    fn_1_4FC50(&p, 5, 64, 64, PREVIEW);
#endif
    WINDOW.page = (WINDOW.page + 1) % 2;
}

/* draws the checkerboard behind the canvas (vertex callback of the grid's packet) */
void customize_editor_draw_checkerboard(const FontDrawPacket *packet, FontVertex *vertices) {
    s16 x;
    s16 y;
    u8 i;
    u8 j;
    GXColor dark;
    GXColor light;
    s16 size;
    s16 off;

    x = packet->x;
    y = packet->y;
    off = 0;
    size = WINDOW.zoom * 8;
    dark = (GXColor){0x00, 0x00, 0x00, 0x64};
    light = (GXColor){0x37, 0x37, 0x37, 0x64};
    if (fn_1_A5DC4()) {
        off = 4 / WINDOW.zoom;
    }
    debug_draw_begin();
    for (i = 0; i < 256 / size; i++) {
        for (j = off; j < 256 / size - off; j++) {
            if ((i % 2) ^ (j % 2)) {
                debug_draw_rect_fill(x + size * j, y + size * i, size, size, dark);
            } else {
                debug_draw_rect_fill(x + size * j, y + size * i, size, size, light);
            }
        }
    }
    debug_draw_end();
    fn_1_4E0F4();
}

/* moves the cursor with the stick and the direction buttons */
void customize_editor_draw_grid(void) {
    EmblemEditor *editor;
    u8 moved;
    f32 x;
    f32 y;
    s16 half_w;
    s16 half_h;

    moved = 0;
    editor = fn_3_14074();
    lbl_3_bss_A2408++;
    x = lbl_1_bss_BF0[WINDOW.port].stickX;
    y = lbl_1_bss_BF0[WINDOW.port].stickY;

    if ((x < -0.25f && lbl_3_bss_A2408 % (WINDOW.zoom + 6) == 0) ||
        (x < -0.6f && lbl_3_bss_A2408 % (WINDOW.zoom + 4) == 0) ||
        (x < -0.95f && lbl_3_bss_A2408 % 4 == 0) ||
        PAD_BIT(PAD.repeat.buttons, 0)) {
        moved = 1;
        editor->x = CLAMP(editor->x - 1, 1, 62);
#if VERSION != VERSION_JPN
        lbl_3_bss_A23E8 = 1;
#endif
    } else if ((x > 0.25f && lbl_3_bss_A2408 % (WINDOW.zoom + 6) == 0) ||
               (x > 0.6f && lbl_3_bss_A2408 % (WINDOW.zoom + 4) == 0) ||
               (x > 0.95f && lbl_3_bss_A2408 % 4 == 0) ||
               PAD_BIT(PAD.repeat.buttons, 1)) {
        moved = 1;
        editor->x = CLAMP(editor->x + 1, 1, 62);
#if VERSION != VERSION_JPN
        lbl_3_bss_A23E8 = 1;
#endif
    }

    if ((y > 0.25f && lbl_3_bss_A2408 % (WINDOW.zoom + 6) == 0) ||
        (y > 0.6f && lbl_3_bss_A2408 % (WINDOW.zoom + 4) == 0) ||
        (y > 0.95f && lbl_3_bss_A2408 % 4 == 0) ||
        PAD_BIT(PAD.repeat.buttons, 3)) {
        moved = 1;
        editor->y = CLAMP(editor->y - 1, 1, 62);
#if VERSION != VERSION_JPN
        lbl_3_bss_A23E8 = 1;
#endif
    } else if ((y < -0.25f && lbl_3_bss_A2408 % (WINDOW.zoom + 6) == 0) ||
               (y < -0.6f && lbl_3_bss_A2408 % (WINDOW.zoom + 4) == 0) ||
               (y < -0.95f && lbl_3_bss_A2408 % 4 == 0) ||
               PAD_BIT(PAD.repeat.buttons, 2)) {
        moved = 1;
        editor->y = CLAMP(editor->y + 1, 1, 62);
#if VERSION != VERSION_JPN
        lbl_3_bss_A23E8 = 1;
#endif
    }

    if (moved) {
        lbl_3_bss_A2408 = 1;
    }

    half_w = (64 / WINDOW.zoom) / 2;
    half_h = (64 / WINDOW.zoom) / 2;
    if (lbl_3_bss_A240A + half_w / 2 < 63 || lbl_3_bss_A240A - half_w / 2 > 0) {
        lbl_3_bss_A240A = editor->x;
    }
    if (lbl_3_bss_A240C + half_h / 2 < 63 || lbl_3_bss_A240C - half_h / 2 > 0) {
        lbl_3_bss_A240C = editor->y;
    }

    editor->tool = fn_3_19C94();
}

/* draws the pixel grid over the canvas */
void customize_editor_draw_cursor(s16 x, s16 y) {
    u16 width;
    FontDrawPacket p;
    u8 count;
    u8 i;

    width = 0x40 / WINDOW.zoom;
    count = 0x100 / width - 1;
    p = lbl_1_rodata_26F8;
    p.image = 12;
    p.flags = 5;
    p.z = 28.0f;
    p.color_add = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    for (i = 0; i < count; i++) {
        p.x = (i + 1) * width + 191;
        p.y = 105.0f;
        p.scale_x = 0.06f;
        p.scale_y = 10.68f;
        fn_1_4F734(&p);
        p.x = 192.0f;
        p.y = (i + 1) * width + 104;
        p.scale_x = 10.68f;
        if (i >= count / 2 && i < count / 2 + 5) {
            p.scale_y = 0.04f;
        } else {
            p.scale_y = 0.06f;
        }
        fn_1_4F734(&p);
    }
}

/* clears the outermost pixels of a canvas */
void customize_editor_update_canvas(u8 *canvas) {
    GXColor clear = {0, 0, 0, 0};
    u32 i;

    for (i = 0; i < 64; i++) {
        emblem_canvas_set_pixel(canvas, i, 0, clear);
        emblem_canvas_set_pixel(canvas, i, 63, clear);
    }
    for (i = 0; i < 64; i++) {
        emblem_canvas_set_pixel(canvas, 0, i, clear);
        emblem_canvas_set_pixel(canvas, 63, i, clear);
    }
}
