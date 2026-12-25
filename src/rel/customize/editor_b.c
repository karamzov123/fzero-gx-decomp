#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "minmax.h"
#include "types.h"
#include "rel/main_rel/sound_se.h"
#include "version.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "rel/customize/globals.h"
#include "font.h"
#include "game/language.h"


typedef struct {
    GXColor prev;
    GXColor cur;
    u32 flags;
    u8 cursor;
    u8 port;
    s16 saved_cursor;
    u16 custom_color[4]; /* red, green, blue and alpha of the custom colour */
    s16 slider_fade;
    u8 pad_1A[0x2];
    f32 color_blend;
    s16 hold;
    u8 pad_22[0x6];
} ColorPicker;

#include "game/pad_state.h"

#include "game/game_main.h"
#if VERSION == VERSION_PAL

#endif
void color_picker_handle_input(void);
void color_picker_set_color(GXColor color);

/* editor palette (own data block of the retail TU) */
GXColor color_picker_palette[16] = {
    {0xED, 0x1C, 0x24, 0xFF}, {0xF7, 0x94, 0x1D, 0xFF}, {0xFF, 0xF2, 0x00, 0xFF}, {0x8D, 0xC6, 0x3F, 0xFF},
    {0x39, 0xB5, 0x4A, 0xFF}, {0x00, 0xAE, 0xEF, 0xFF}, {0x00, 0x54, 0xA6, 0xFF}, {0x66, 0x2D, 0x91, 0xFF},
    {0xEC, 0x00, 0x8C, 0xFF}, {0x9E, 0x0B, 0x0E, 0xFF}, {0x82, 0x7B, 0x00, 0xFF}, {0x00, 0x5E, 0x20, 0xFF},
    {0x00, 0x36, 0x63, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0x81, 0x81, 0x81, 0xFF}, {0x00, 0x00, 0x00, 0xFF},
};

ColorPicker color_picker;


void color_picker_init(void) {
    color_picker.flags = 0x40000000;
    color_picker.cursor = 0;
    color_picker.cur = color_picker_palette[color_picker.cursor];
    color_picker.custom_color[0] = 0;
    color_picker.custom_color[1] = 0;
    color_picker.custom_color[2] = 0;
    color_picker.custom_color[3] = 0xFF;
    color_picker.hold = 0;
}

void color_picker_update(void) {
    color_picker_handle_input();
}

void color_picker_handle_input(void) {
    s16 old;
    s16 step;

    if (color_picker.flags & 0x40000000) {
        if (((pad_buttons[color_picker.port].repeat.analog >> 7) & 1)) {
            if (color_picker.cursor - 4 < 0) {
                color_picker.cur.r = color_picker.custom_color[0];
                color_picker.cur.g = color_picker.custom_color[1];
                color_picker.cur.b = color_picker.custom_color[2];
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(0xA9150600);
                color_picker.saved_cursor = color_picker.cursor;
                color_picker.cursor = 2;
                color_picker.flags = 0x80000000;
                color_picker.color_blend = 0.0f;
            } else {
                color_picker.flags = 0x40000000;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(0xA9150600);
                color_picker.cursor -= 4;
                color_picker.color_blend = 0.0f;
                color_picker_set_color(color_picker_palette[color_picker.cursor]);
            }
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> 6) & 1)) {
            if (color_picker.cursor + 4 < 16) {
                color_picker.flags = 0x40000000;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(0xA9150600);
                color_picker.cursor += 4;
                color_picker.color_blend = 0.0f;
            }
            color_picker_set_color(color_picker_palette[color_picker.cursor]);
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> 4) & 1)) {
            if (color_picker.cursor % 4 != 0) {
                color_picker.flags = 0x40000000;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(0xA9150600);
                color_picker.color_blend = 0.0f;
                color_picker.cursor--;
            }
            color_picker_set_color(color_picker_palette[color_picker.cursor]);
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> 5) & 1)) {
            if (color_picker.cursor % 4 != 3) {
                color_picker.flags = 0x40000000;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(0xA9150600);
                color_picker.color_blend = 0.0f;
                color_picker.cursor++;
            }
            color_picker_set_color(color_picker_palette[color_picker.cursor]);
        }
    } else {
        if (((pad_buttons[color_picker.port].repeat.analog >> 7) & 1)) {
            color_picker.hold = 0;
            if (color_picker.cursor - 1 >= 0) {
                color_picker.flags = 0x80000000;
                sound_se_play(0xA9150600);
                color_picker.cursor--;
            }
            color_picker_set_color((GXColor){color_picker.custom_color[0], color_picker.custom_color[1], color_picker.custom_color[2], 255});
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> 6) & 1)) {
            color_picker.hold = 0;
            color_picker.cursor++;
            sound_se_play(0xA9150600);
            if (color_picker.cursor >= 3) {
                color_picker.cursor = color_picker.saved_cursor;
                color_picker.flags = 0x40000000;
                color_picker.prev.r = color_picker.custom_color[0];
                color_picker.prev.g = color_picker.custom_color[1];
                color_picker.prev.b = color_picker.custom_color[2];
                color_picker.color_blend = 0.0f;
                color_picker_set_color(color_picker_palette[color_picker.cursor]);
            } else {
                color_picker.flags = 0x80000000;
                color_picker_set_color((GXColor){color_picker.custom_color[0], color_picker.custom_color[1], color_picker.custom_color[2], 255});
            }
        }
        /* PAD_BIT (game/pad.h) stands in here only: plain shifts leave 2 diff lines in this test */
        if (PAD_BIT(pad_buttons[color_picker.port].held.analog, 4) || PAD_BIT(pad_buttons[color_picker.port].held.analog, 5)) {
            old = color_picker.custom_color[color_picker.cursor];
            color_picker_set_color((GXColor){color_picker.custom_color[0], color_picker.custom_color[1], color_picker.custom_color[2], 255});
            if (color_picker.hold > 40) {
                step = pad_axis_values[color_picker.port].substickX < 0.0f ? -8 : 8;
            } else if (color_picker.hold > 20) {
                step = pad_axis_values[color_picker.port].substickX < 0.0f ? -4 : 4;
            } else {
                step = pad_axis_values[color_picker.port].substickX < 0.0f ? -1 : 1;
            }
            if (color_picker.hold >= 20) {
                color_picker.custom_color[color_picker.cursor] = CLAMP_LOW_FIRST(color_picker.custom_color[color_picker.cursor] + step, 0, 255);
            } else if (((pad_any_buttons.repeat.analog >> 5) & 1) || ((pad_any_buttons.repeat.analog >> 4) & 1)) {
                color_picker.custom_color[color_picker.cursor] = CLAMP_LOW_FIRST(color_picker.custom_color[color_picker.cursor] + step, 0, 255);
            }
            if (PPC_FABS(pad_axis_values[color_picker.port].substickX) >= 0.8f) {
                color_picker.hold++;
            } else {
                color_picker.hold = 0;
            }
            if (color_picker.custom_color[color_picker.cursor] != 0 && color_picker.custom_color[color_picker.cursor] != 255 && old != color_picker.custom_color[color_picker.cursor]) {
                sound_se_play(0xA9150700);
            }
        }
    }
}

void color_picker_set_color(GXColor color) {
    color_picker.cur = color;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(color_picker.flags, 3, 31, 31)) {
        GXColor prev = {0, 0, 0, 255};
        prev.r = color_picker.custom_color[0];
        prev.g = color_picker.custom_color[1];
        prev.b = color_picker.custom_color[2];
        color_picker.prev = prev;
        color_picker.custom_color[0] = color.r;
        color_picker.custom_color[1] = color.g;
        color_picker.custom_color[2] = color.b;
    }
}

GXColor color_picker_get_color(void) {
    return color_picker.cur;
}

void color_picker_use_custom_color(void) {
    color_picker.color_blend = 0.0f;
    color_picker.flags |= 0x20000000u;
}

#if VERSION == VERSION_JPN
/* Sprite images from 0x8602 up are numbered one lower in the Japanese build. */
#define EDITOR_B_IMAGE(id) ((id) - 1)
#else
#define EDITOR_B_IMAGE(id) (id)
#endif

#if VERSION == VERSION_PAL
/* The letters of the green and blue sliders: PAL shows them in the menu's language. */
static inline u8 green_label(void) {
    if (main_language == LANGUAGE_FRENCH || main_language == LANGUAGE_SPANISH || main_language == LANGUAGE_ITALIAN) {
        return 'V';
    }
    return 'G';
}

static inline u8 blue_label(void) {
    if (main_language == LANGUAGE_SPANISH) {
        return 'A';
    }
    return 'B';
}
#endif

void color_picker_draw(s16 time) {
    FontDrawPacket pkt;
    u8 step;
    u8 channel;
    u8 i;
    u8 j;

    if (color_picker.flags & 0x80000000) {
        color_picker.slider_fade = CLAMP_LOW_FIRST(color_picker.slider_fade + 1, 0, 10);
    } else {
        color_picker.slider_fade = CLAMP_LOW_FIRST(color_picker.slider_fade - 1, 0, 10);
    }
    color_picker.color_blend = CLAMP_LOW_FIRST(color_picker.color_blend + 0.1f, 0.0f, 1.0f);

    pkt = sprite_default_packet;
    pkt.image = EDITOR_B_IMAGE(0x8609);
    pkt.x = 456.0f;
    pkt.y = 86.0f;
    pkt.z = 75.0f;
    pkt.flags = 5;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = EDITOR_B_IMAGE(0x860B);
    pkt.x = 474.0f;
    pkt.y = 141.0f;
    pkt.z = 60.0f;
    pkt.color.r = 255;
    pkt.color.g = 242;
    pkt.color.b = 0;
    pkt.color.a = 255;
    pkt.alpha = CLAMP_LOW_FIRST(color_picker.slider_fade / 10.0f, 0.0f, 1.0f);
    pkt.flags = 5;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = EDITOR_B_IMAGE(0x860A);
    pkt.x = 474.0f;
    pkt.y = 294.0f;
    pkt.z = 60.0f;
    pkt.color.r = 255;
    pkt.color.g = 242;
    pkt.color.b = 0;
    pkt.color.a = 255;
    pkt.alpha = CLAMP_LOW_FIRST(1.0f - color_picker.slider_fade / 10.0f, 0.0f, 1.0f);
    pkt.flags = 5;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = EDITOR_B_IMAGE(0x8634);
    pkt.x = 564.0f;
    pkt.y = 91.0f;
    pkt.z = 40.0f;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(color_picker.flags, 2, 31, 31) && !PPC_RLWNM(color_picker.flags, 3, 31, 31)) {
        pkt.color.r = color_picker.prev.r * (1.0f - color_picker.color_blend) + color_picker.color_blend * color_picker_palette[color_picker.cursor].r;
        pkt.color.g = color_picker.prev.g * (1.0f - color_picker.color_blend) + color_picker.color_blend * color_picker_palette[color_picker.cursor].g;
        pkt.color.b = color_picker.prev.b * (1.0f - color_picker.color_blend) + color_picker.color_blend * color_picker_palette[color_picker.cursor].b;
    } else if (color_picker.flags & 0xA0000000) {
        pkt.color.r = color_picker.prev.r * (1.0f - color_picker.color_blend) + color_picker.custom_color[0] * color_picker.color_blend;
        pkt.color.g = color_picker.prev.g * (1.0f - color_picker.color_blend) + color_picker.custom_color[1] * color_picker.color_blend;
        pkt.color.b = color_picker.prev.b * (1.0f - color_picker.color_blend) + color_picker.custom_color[2] * color_picker.color_blend;
        pkt.color.a = 255;
    }
    pkt.flags = 5;
    SprToBuf(&pkt);
    pkt.x = 587.0f;
    pkt.flags |= 0x80000;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = EDITOR_B_IMAGE(0x860D);
    pkt.x = 565.0f;
    pkt.y = 152.0f;
    pkt.z = 50.0f;
    pkt.color.r = color_picker.custom_color[0];
    pkt.color.g = color_picker.custom_color[1];
    pkt.color.b = color_picker.custom_color[2];
    pkt.color.a = 255;
    pkt.flags = 5;
    SprToBuf(&pkt);
    pkt.x = 585.0f;
    pkt.flags |= 0x80000;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x8600;
    for (i = 0; i < 3; i++) {
        pkt.x = color_picker.custom_color[i] * 124 / 255 + 479;
        pkt.y = i * 40 + 203;
        pkt.z = 50.0f;
        pkt.flags = 5;
        SprToBuf(&pkt);
    }

    if (color_picker.flags & 0x40000000) {
        pkt = sprite_default_packet;
        pkt.image = EDITOR_B_IMAGE(0x8635);
        pkt.x = 474 + (color_picker.cursor % 4) * 33 + (color_picker.cursor % 4) / 2;
        pkt.y = (color_picker.cursor / 4) * 24 + 297;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - mathutil_sin(65535.0f * (game_frame_count % 60) / 120.0f) / 2.0f;
        pkt.flags = 5;
        SprToBuf(&pkt);
    }

    if ((color_picker.flags & 0x80000000) && color_picker.cursor < 3) {
        pkt = sprite_default_packet;
        pkt.image = EDITOR_B_IMAGE(0x8636);
        pkt.x = 472.0f;
        pkt.y = color_picker.cursor * 40 + 186;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - mathutil_sin(65535.0f * (game_frame_count % 60) / 120.0f) / 2.0f;
        pkt.flags = 5;
        SprToBuf(&pkt);
        pkt.x = 544.0f;
        pkt.y = color_picker.cursor * 40 + 186;
        pkt.flags |= 0x80000;
        SprToBuf(&pkt);
    }

    pkt = sprite_default_packet;
    pkt.image = EDITOR_B_IMAGE(0x863A);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            pkt.x = 482 + j * 33 + j / 2;
            pkt.y = i * 24 + 303;
            pkt.z = 40.0f;
            pkt.scale_x = 3.0f;
            pkt.scale_y = 1.5f;
            pkt.flags = 5;
            pkt.color = color_picker_palette[i * 4 + j];
            SprToBuf(&pkt);
        }
    }

    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 174.0f);
    font_set_align(0);
    font_set_scale(0.5f, 0.5f);
    font_enable_flags(0x80000000);
    font_printf("R%3u", color_picker.custom_color[0]);
    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 215.0f);
    font_set_scale(0.5f, 0.5f);
    font_set_align(0);
    font_enable_flags(0x80000000);
#if VERSION == VERSION_PAL
    font_printf("%c%3u", green_label(), color_picker.custom_color[1]);
#else
    font_printf("G%3u", color_picker.custom_color[1]);
#endif
    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 255.0f);
    font_enable_flags(0x80000000);
    font_set_align(0);
    font_set_scale(0.5f, 0.5f);
#if VERSION == VERSION_PAL
    font_printf("%c%3u", blue_label(), color_picker.custom_color[2]);
#else
    font_printf("B%3u", color_picker.custom_color[2]);
#endif

    pkt.image = EDITOR_B_IMAGE(0x863A);
    pkt.z = 30.0f;
    pkt.scale_x = 0.5f;
    pkt.scale_y = 1.5f;
    pkt.flags = 5;
    for (channel = 0; channel < 3; channel++) {
        pkt.y = channel * 40 + 191;
        for (step = 0; step < 31; step++) {
            pkt.x = step * 4 + 482;
            switch (channel) {
            case 0:
                pkt.color.r = step << 3;
                pkt.color.g = color_picker.custom_color[1];
                pkt.color.b = color_picker.custom_color[2];
                break;
            case 1:
                pkt.color.r = color_picker.custom_color[0];
                pkt.color.g = step << 3;
                pkt.color.b = color_picker.custom_color[2];
                break;
            case 2:
                pkt.color.r = color_picker.custom_color[0];
                pkt.color.g = color_picker.custom_color[1];
                pkt.color.b = step << 3;
                break;
            }
            SprToBuf(&pkt);
        }
    }

    pkt = sprite_default_packet;
    pkt.image = 0x8601;
    pkt.x = 594.0f;
    pkt.y = 92.0f;
    pkt.z = 30.0f;
    pkt.flags = 5;
    SprToBuf(&pkt);
}
