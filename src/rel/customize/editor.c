#include "game/sound_id.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
#include "rel/customize/toolkit_api.h"
#include "rel/customize/editor_b_api.h"
#include "rel/customize/emblem_api.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/main_rel/driver_b_api.h"
#include "rel/customize/emblem_canvas_api.h"
#include "minmax.h"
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

#include "game/customize/editor_types.h"

#include "game/game_main.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sprite_api.h"

/* customize_editor_window.flags */
#define EDITOR_WINDOW_OPEN 0x80000000  /* draws with the held button */
#define EDITOR_WINDOW_WAIT_PRESS 0x40000000  /* opens, but waits for a new press */
#define EDITOR_WINDOW_CLOSED 0x20000000

extern void (*toolkit_tool_funcs[18])(EmblemEditor *);
void customize_editor_clear_canvas_border(u8 *canvas);
void customize_editor_draw_checkerboard(const FontDrawPacket *packet, FontVertex *vertices);
void customize_editor_move_cursor(void);
void customize_editor_draw_grid(s16, s16);

#if VERSION != VERSION_JPN
u8 customize_editor_cursor_moved = 0;
#endif
EditWindow customize_editor_window;
u8 customize_editor_repeat_frame;
s16 customize_editor_center_x;
s16 customize_editor_center_y;

/* Unknown retail object: .rodata 0x538, 4 bytes (colour FF FF FF FF). No code or data in any REL refers to it. */
const GXColor customize_editor_unused_color_white = {0xFF, 0xFF, 0xFF, 0xFF};

/* the preview canvas being drawn */

void customize_editor_init(void) {
    EmblemEditor *editor;

    editor = emblem_maker_get_editor();
    editor->x = 0x20;
    editor->y = 0x20;
    customize_editor_window.flags = EDITOR_WINDOW_CLOSED;
    customize_editor_window.zoom = 1;
    customize_editor_window.hold = 0;
    customize_editor_window.page = 0;
    customize_editor_window.preview[0] = alloc_from_heap(__OSCurrHeap, 0x2000, "editor.c", VERSION_SELECT(0x4A, 0x4A, 0x49));
    customize_editor_window.preview[1] = alloc_from_heap(__OSCurrHeap, 0x2000, "editor.c", VERSION_SELECT(0x4B, 0x4B, 0x4A));
#if VERSION != VERSION_JPN
    mem_util_set(customize_editor_window.preview[0], 0, 0x2000);
    mem_util_set(customize_editor_window.preview[1], 0, 0x2000);
#endif
    customize_editor_repeat_frame = 0;
}

void customize_editor_open(void) {
    customize_editor_window.flags = EDITOR_WINDOW_OPEN;
}

void customize_editor_open_wait_press(void) {
    customize_editor_window.dragging = 0;
    customize_editor_window.flags = EDITOR_WINDOW_WAIT_PRESS;
}

void customize_editor_free_previews(void) {
    alloc_free_to_heap(__OSCurrHeap, customize_editor_window.preview[0], "editor.c", VERSION_SELECT(0x71, 0x71, 0x6D));
    alloc_free_to_heap(__OSCurrHeap, customize_editor_window.preview[1], "editor.c", VERSION_SELECT(0x72, 0x72, 0x6E));
}

void customize_editor_cycle_zoom(void) {
    customize_editor_window.zoom *= 2;
    if (customize_editor_window.zoom > 6) {
        customize_editor_window.zoom = 1;
    }
}

void customize_editor_update(void) {
    EmblemEditor *editor;
    u8 *canvas;
    GXColor color;

    editor = emblem_maker_get_editor();
    mem_util_set(customize_editor_window.preview[(customize_editor_window.page + 1) % 2], 0, 0x2000);
    if (!(customize_editor_window.flags & EDITOR_WINDOW_CLOSED)) {
        if (toolkit_get_tool() != TOOL_ROTATE && toolkit_get_tool() != TOOL_INVERT) {
            customize_editor_move_cursor();
        } else {
            editor->tool = toolkit_get_tool();
        }
        if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_A)) && (customize_editor_window.flags & EDITOR_WINDOW_WAIT_PRESS)) {
            editor = emblem_maker_get_editor();
            canvas = editor->canvas;
            editor->canvas = customize_editor_window.preview[(customize_editor_window.page + 1) % 2];
            editor->color = color_picker_get_color();
            toolkit_tool_funcs[0](editor);
            editor->canvas = canvas;
            customize_editor_window.flags = EDITOR_WINDOW_OPEN;
            return;
        }
        if (PAD_BIT(pad_buttons[customize_editor_window.port].held.buttons, PAD_A) && (customize_editor_window.flags & EDITOR_WINDOW_OPEN)) {
            switch (editor->tool) {
            case TOOL_ERASE:
                editor->color = color_picker_get_color();
                toolkit_tool_funcs[editor->tool](editor);
                if (customize_editor_window.hold > 39) {
                    editor->flags |= EMBLEM_MAKER_PUSH_ALWAYS;
                    emblem_maker_push_undo();
                    customize_editor_window.hold = 0;
                } else if (!emblem_maker_matches_undo()) {
                    customize_editor_window.hold++;
                }
                break;
            case TOOL_DRAW:
                editor->color = color_picker_get_color();
                toolkit_tool_funcs[editor->tool](editor);
                if (customize_editor_window.hold > 39) {
                    editor->flags |= EMBLEM_MAKER_PUSH_ALWAYS;
                    emblem_maker_push_undo();
                    customize_editor_window.hold = 0;
                } else if (!emblem_maker_matches_undo()) {
                    customize_editor_window.hold++;
                }
#if VERSION != VERSION_JPN
                return;
#endif
            }
        }
        if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_A)) && (customize_editor_window.flags & EDITOR_WINDOW_OPEN)) {
            editor->color = color_picker_get_color();
            switch (editor->tool) {
            case TOOL_FILL:
                toolkit_tool_funcs[editor->tool](editor);
                emblem_maker_push_undo();
                break;
            case TOOL_LINE:
            case TOOL_CIRCLE:
            case TOOL_RECT:
            case TOOL_FILLED_CIRCLE:
            case TOOL_FILLED_RECT:
                if (!customize_editor_window.dragging) {
                    editor->start_x = editor->x;
                    editor->start_y = editor->y;
                    customize_editor_window.dragging = 1;
                } else {
                    customize_editor_window.dragging = 0;
                    DCInvalidateRange(customize_editor_window.preview[(customize_editor_window.page + 1) % 2], 0x2000);
                    toolkit_tool_funcs[editor->tool](editor);
                    DCStoreRange(customize_editor_window.preview[(customize_editor_window.page + 1) % 2], 0x2000);
                    emblem_maker_push_undo();
                }
                break;
            }
        }
        if (editor->tool == TOOL_ROTATE) {
            if (PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[customize_editor_window.port].pressed.analog, PAD_STICK_LEFT)) {
                editor->turn |= 0x20000000;
            }
            if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_RIGHT)) || (PAD_BIT(pad_buttons[customize_editor_window.port].pressed.analog, PAD_STICK_RIGHT))) {
                editor->turn |= 0x10000000;
            }
            toolkit_tool_funcs[toolkit_get_tool()](editor);
        }
        if (editor->tool == TOOL_INVERT) {
            if (PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[customize_editor_window.port].pressed.analog, PAD_STICK_LEFT)) {
                editor->turn |= 0x20000000;
            }
            if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_RIGHT)) || (PAD_BIT(pad_buttons[customize_editor_window.port].pressed.analog, PAD_STICK_RIGHT))) {
                editor->turn |= 0x10000000;
            }
            if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_UP)) || (PAD_BIT(pad_buttons[customize_editor_window.port].pressed.analog, PAD_STICK_UP))) {
                editor->turn |= 0x80000000;
            }
            if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_DOWN)) || (PAD_BIT(pad_buttons[customize_editor_window.port].pressed.analog, PAD_STICK_DOWN))) {
                editor->turn |= 0x40000000;
            }
            toolkit_tool_funcs[toolkit_get_tool()](editor);
        }
    }
    if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_X))) {
        color = toolkit_get_pixel(editor->canvas, editor->x, editor->y);
        editor->color = color;
        if (color.a) {
            color_picker_use_custom_color();
            color_picker_set_color(color);
        }
    }
    switch (editor->tool) {
    case TOOL_LINE:
    case TOOL_CIRCLE:
    case TOOL_RECT:
    case TOOL_FILLED_CIRCLE:
    case TOOL_FILLED_RECT:
        if (customize_editor_window.dragging) {
            canvas = editor->canvas;
            editor->canvas = customize_editor_window.preview[(customize_editor_window.page + 1) % 2];
            editor->color = color_picker_get_color();
            DCInvalidateRange(customize_editor_window.preview[(customize_editor_window.page + 1) % 2], 0x2000);
            if (editor->tool == TOOL_FILLED_CIRCLE) {
                toolkit_tool_funcs[4](editor);
            } else if (editor->tool == TOOL_FILLED_RECT) {
                toolkit_tool_funcs[5](editor);
            } else {
                toolkit_tool_funcs[editor->tool](editor);
            }
            customize_editor_clear_canvas_border(customize_editor_window.preview[(customize_editor_window.page + 1) % 2]);
            DCStoreRange(customize_editor_window.preview[(customize_editor_window.page + 1) % 2], 0x2000);
            editor->canvas = canvas;
        } else {
            editor->color = color_picker_get_color();
            canvas = editor->canvas;
            editor->canvas = customize_editor_window.preview[(customize_editor_window.page + 1) % 2];
            toolkit_tool_funcs[0](editor);
            editor->canvas = canvas;
        }
        break;
    default:
        canvas = editor->canvas;
        editor->color = color_picker_get_color();
        editor->canvas = customize_editor_window.preview[(customize_editor_window.page + 1) % 2];
        toolkit_tool_funcs[0](editor);
        editor->canvas = canvas;
        break;
    }
    if ((PAD_BIT(pad_buttons[customize_editor_window.port].pressed.buttons, PAD_B))) {
        sound_se_play(SE_TOOLKIT_CANCEL);
        switch (editor->tool) {
        case TOOL_LINE:
        case TOOL_CIRCLE:
        case TOOL_RECT:
        case TOOL_FILLED_CIRCLE:
        case TOOL_FILLED_RECT:
            if (!customize_editor_window.dragging) {
                customize_editor_window.dragging = 0;
                customize_editor_window.flags = EDITOR_WINDOW_CLOSED;
                toolkit_set_selecting();
            } else {
                customize_editor_window.dragging = 0;
            }
            break;
        case TOOL_DRAW:
        case TOOL_ERASE:
        case TOOL_ROTATE:
        case TOOL_INVERT:
            emblem_maker_push_undo();
            /* fall through */
        default:
            customize_editor_window.dragging = 0;
            customize_editor_window.flags = EDITOR_WINDOW_CLOSED;
            toolkit_set_selecting2();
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
    FontDrawPacket packet;
    EmblemEditor *editor;
    s32 size;

    editor = emblem_maker_get_editor();
    if (customize_editor_window.flags & EDITOR_WINDOW_CLOSED) {
        customize_editor_window.fade = CLAMP_LOW_FIRST(customize_editor_window.fade - 1, 0, 5);
    } else {
        customize_editor_window.fade = CLAMP_LOW_FIRST(customize_editor_window.fade + 1, 0, 5);
    }
    size = 64 / customize_editor_window.zoom;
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

    packet = sprite_default_packet;
    packet.image = BMP_EMB_W;
    packet.x = 192.0f;
    packet.y = 105.0f;
    packet.z = 90.0f;
    packet.scale_x = 32.0f;
    packet.scale_y = 32.0f;
    packet.flags = SPRITE_CALLBACK | SPRITE_CENTER;
    packet.alpha = 0.0f;
    packet.vertex_callback = customize_editor_draw_checkerboard;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_EMB_WAKU04;
    packet.x = 184.0f;
    packet.y = 86.0f;
    packet.z = 100.0f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet.x = bitmap_get_image_width(packet.image) + 184;
    packet.flags |= SPRITE_FLIP_X;
    SprToBuf(&packet);
    if (editor->flags & EMBLEM_MAKER_GRID) {
        customize_editor_draw_grid(192, 105);
    }

    packet = sprite_default_packet;
    packet.image = BMP_EMB_SELECTOR_L;
    packet.x = 175.0f;
    packet.y = 88.0f;
    packet.z = 90.0f;
    packet.alpha = 0.5f + customize_editor_window.fade / 10.0f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet.x = 420.0f;
    packet.y = 88.0f;
    packet.z = 90.0f;
    packet.flags = SPRITE_FLIP_X | SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet.x = 175.0f;
    packet.y = 334.0f;
    packet.z = 90.0f;
    packet.flags = SPRITE_FLIP_Y | SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet.x = 420.0f;
    packet.y = 334.0f;
    packet.z = 90.0f;
    packet.flags |= SPRITE_FLIP_X;
    SprToBuf(&packet);

    packet = sprite_default_packet;
    packet.image = BMP_EMB_CURSOR;
    packet.x = 202 + (half_w + (editor->x - x)) * customize_editor_window.zoom * 4 + customize_editor_window.zoom * 2;
    packet.y = 94 + (half_h + (editor->y - y)) * customize_editor_window.zoom * 4 + customize_editor_window.zoom * 2;
    packet.z = 29.0f;
    packet.flags = SPRITE_CENTER;
    SprToBuf(&packet);
    GXInvalidateTexAll();

    packet = sprite_default_packet;
    packet.x = 320.0f;
    packet.y = 232.0f;
    packet.z = 50.0f;
    packet.scale_x = packet.scale_y = 4.0f * customize_editor_window.zoom;
    packet.flags = SPRITE_CALLBACK | SPRITE_CENTER;
    packet.vertex_callback = sprite_load_pixels_callback;
    if (customize_editor_window.zoom > 1) {
        sprite_set_rect(&packet, x - half_w, y - half_h, half_w * 2, half_h * 2, 64, 64);
    }
    sprite_add_pixels(&packet, 5, 64, 64, editor->canvas);

    packet = sprite_default_packet;
    packet.x = 480.0f;
    packet.y = 92.0f;
    packet.z = 50.0f;
    packet.scale_x = 1.0f;
    packet.scale_y = 480.0f / 448.0f;
    packet.flags = SPRITE_TOP_LEFT;
    sprite_add_pixels(&packet, 5, 64, 64, editor->canvas);

    color = color_picker_get_color();
    off_x = customize_editor_window.preview_offset_x * customize_editor_window.zoom;
    off_y = customize_editor_window.preview_offset_y * customize_editor_window.zoom;
    pulse = 64.0f * (1.0f + mathutil_sin(65535.0f * (game_frame_count % 120) / 119.0f));

    packet = sprite_default_packet;
    packet.x = 320.0f;
    packet.y = 232.0f;
    packet.z = 30.0f;
    packet.scale_x = packet.scale_y = 4.0f * customize_editor_window.zoom;
    packet.flags = SPRITE_CENTER;
    packet.vertex_callback = sprite_load_pixels_callback;
    if (!BIT_TEST_MSB(customize_editor_window.flags, 2 /* EDITOR_WINDOW_CLOSED */)) {
        if (color.r >= 8 || color.g >= 8 || color.b >= 8) {
            packet.color.r = packet.color.g = packet.color.b = 255 - pulse;
        }
        if (color.r < 248 || color.g < 248 || color.b < 248) {
            packet.color_add.r = packet.color_add.g = packet.color_add.b = pulse;
        }
    } else {
        packet.color.r = packet.color.g = packet.color.b = 255;
        packet.color_add.r = packet.color_add.g = packet.color_add.b = 0;
    }
    if (customize_editor_window.zoom > 1) {
        sprite_set_rect(&packet, off_x + (x - half_w), off_y + (y - half_h), half_w * 2, half_h * 2, 64, 64);
    }
    sprite_add_pixels(&packet, 5, 64, 64, customize_editor_window.preview[(customize_editor_window.page + 1) % 2]);

    packet = sprite_default_packet;
    packet.x = 480.0f;
    packet.y = 92.0f;
    packet.z = 30.0f;
    packet.scale_x = 1.0f;
    packet.scale_y = 480.0f / 448.0f;
    packet.flags = SPRITE_TOP_LEFT;
    if (!BIT_TEST_MSB(customize_editor_window.flags, 2 /* EDITOR_WINDOW_CLOSED */)) {
        packet.color.r = packet.color.g = packet.color.b = 255 - pulse * 2;
        packet.color_add.r = packet.color_add.g = packet.color_add.b = pulse * 2;
    } else {
        packet.color.r = packet.color.g = packet.color.b = 255;
        packet.color_add.r = packet.color_add.g = packet.color.b = 0; /* retail clears color.b here, not color_add.b */
    }
#if VERSION == VERSION_JPN
    sprite_add_pixels(&packet, 5, 64, 64, customize_editor_window.preview[customize_editor_window.page]);
#else
    sprite_add_pixels(&packet, 5, 64, 64, customize_editor_window.preview[(customize_editor_window.page + 1) % 2]);
#endif
    customize_editor_window.page = (customize_editor_window.page + 1) % 2;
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
    size = customize_editor_window.zoom * 8;
    dark = (GXColor){0x00, 0x00, 0x00, 0x64};
    light = (GXColor){0x37, 0x37, 0x37, 0x64};
    if (screen_is_wide()) {
        off = 4 / customize_editor_window.zoom;
    }
    draw2d_begin();
    for (i = 0; i < 256 / size; i++) {
        for (j = off; j < 256 / size - off; j++) {
            if ((i % 2) ^ (j % 2)) {
                draw2d_rect_fill(x + size * j, y + size * i, size, size, dark);
            } else {
                draw2d_rect_fill(x + size * j, y + size * i, size, size, light);
            }
        }
    }
    draw2d_end();
    sprite_setup_gx();
}

/* moves the cursor with the stick and the direction buttons */
void customize_editor_move_cursor(void) {
    EmblemEditor *editor;
    u8 moved;
    f32 x;
    f32 y;
    s16 half_w;
    s16 half_h;

    moved = 0;
    editor = emblem_maker_get_editor();
    customize_editor_repeat_frame++;
    x = pad_axis_values[customize_editor_window.port].stickX;
    y = pad_axis_values[customize_editor_window.port].stickY;

    if ((x < -0.25f && customize_editor_repeat_frame % (customize_editor_window.zoom + 6) == 0) ||
        (x < -0.6f && customize_editor_repeat_frame % (customize_editor_window.zoom + 4) == 0) ||
        (x < -0.95f && customize_editor_repeat_frame % 4 == 0) ||
        PAD_BIT(pad_buttons[customize_editor_window.port].repeat.buttons, PAD_LEFT)) {
        moved = 1;
        editor->x = CLAMP_LOW_FIRST(editor->x - 1, 1, 62);
#if VERSION != VERSION_JPN
        customize_editor_cursor_moved = 1;
#endif
    } else if ((x > 0.25f && customize_editor_repeat_frame % (customize_editor_window.zoom + 6) == 0) ||
        (x > 0.6f && customize_editor_repeat_frame % (customize_editor_window.zoom + 4) == 0) ||
        (x > 0.95f && customize_editor_repeat_frame % 4 == 0) ||
        PAD_BIT(pad_buttons[customize_editor_window.port].repeat.buttons, PAD_RIGHT)) {
        moved = 1;
        editor->x = CLAMP_LOW_FIRST(editor->x + 1, 1, 62);
#if VERSION != VERSION_JPN
        customize_editor_cursor_moved = 1;
#endif
    }

    if ((y > 0.25f && customize_editor_repeat_frame % (customize_editor_window.zoom + 6) == 0) ||
        (y > 0.6f && customize_editor_repeat_frame % (customize_editor_window.zoom + 4) == 0) ||
        (y > 0.95f && customize_editor_repeat_frame % 4 == 0) ||
        PAD_BIT(pad_buttons[customize_editor_window.port].repeat.buttons, PAD_UP)) {
        moved = 1;
        editor->y = CLAMP_LOW_FIRST(editor->y - 1, 1, 62);
#if VERSION != VERSION_JPN
        customize_editor_cursor_moved = 1;
#endif
    } else if ((y < -0.25f && customize_editor_repeat_frame % (customize_editor_window.zoom + 6) == 0) ||
        (y < -0.6f && customize_editor_repeat_frame % (customize_editor_window.zoom + 4) == 0) ||
        (y < -0.95f && customize_editor_repeat_frame % 4 == 0) ||
        PAD_BIT(pad_buttons[customize_editor_window.port].repeat.buttons, PAD_DOWN)) {
        moved = 1;
        editor->y = CLAMP_LOW_FIRST(editor->y + 1, 1, 62);
#if VERSION != VERSION_JPN
        customize_editor_cursor_moved = 1;
#endif
    }

    if (moved) {
        customize_editor_repeat_frame = 1;
    }

    half_w = (64 / customize_editor_window.zoom) / 2;
    half_h = (64 / customize_editor_window.zoom) / 2;
    if (customize_editor_center_x + half_w / 2 < 63 || customize_editor_center_x - half_w / 2 > 0) {
        customize_editor_center_x = editor->x;
    }
    if (customize_editor_center_y + half_h / 2 < 63 || customize_editor_center_y - half_h / 2 > 0) {
        customize_editor_center_y = editor->y;
    }

    editor->tool = toolkit_get_tool();
}

/* draws the pixel grid over the canvas */
void customize_editor_draw_grid(s16 x, s16 y) {
    u16 width;
    FontDrawPacket packet;
    u8 count;
    u8 i;

    width = 0x40 / customize_editor_window.zoom;
    count = 0x100 / width - 1;
    packet = sprite_default_packet;
    packet.image = BMP_COM_WAKU;
    packet.flags = SPRITE_TOP_LEFT;
    packet.z = 28.0f;
    packet.color_add = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    for (i = 0; i < count; i++) {
        packet.x = (i + 1) * width + 191;
        packet.y = 105.0f;
        packet.scale_x = 0.06f;
        packet.scale_y = 10.68f;
        SprToBuf(&packet);
        packet.x = 192.0f;
        packet.y = (i + 1) * width + 104;
        packet.scale_x = 10.68f;
        if (i >= count / 2 && i < count / 2 + 5) {
            packet.scale_y = 0.04f;
        } else {
            packet.scale_y = 0.06f;
        }
        SprToBuf(&packet);
    }
}

/* clears the outermost pixels of a canvas */
void customize_editor_clear_canvas_border(u8 *canvas) {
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
