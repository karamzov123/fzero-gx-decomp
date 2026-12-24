/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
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
extern f32 mathutil_sin(s32);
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

#define PALETTE color_picker_palette
#define PICKER color_picker
#define PAD pad_buttons[PICKER.port]
#define STICK pad_axis_values[PICKER.port]
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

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

    if (PICKER.flags & 0x40000000) {
        if (((PAD.repeat.analog >> 7) & 1)) {
            if (PICKER.cursor - 4 < 0) {
                PICKER.cur.r = PICKER.custom_color[0];
                PICKER.cur.g = PICKER.custom_color[1];
                PICKER.cur.b = PICKER.custom_color[2];
                PICKER.prev = PALETTE[PICKER.cursor];
                sound_se_play(0xA9150600);
                PICKER.saved_cursor = PICKER.cursor;
                PICKER.cursor = 2;
                PICKER.flags = 0x80000000;
                PICKER.color_blend = 0.0f;
            } else {
                PICKER.flags = 0x40000000;
                PICKER.prev = PALETTE[PICKER.cursor];
                sound_se_play(0xA9150600);
                PICKER.cursor -= 4;
                PICKER.color_blend = 0.0f;
                color_picker_set_color(PALETTE[PICKER.cursor]);
            }
        }
        if (((PAD.repeat.analog >> 6) & 1)) {
            if (PICKER.cursor + 4 < 16) {
                PICKER.flags = 0x40000000;
                PICKER.prev = PALETTE[PICKER.cursor];
                sound_se_play(0xA9150600);
                PICKER.cursor += 4;
                PICKER.color_blend = 0.0f;
            }
            color_picker_set_color(PALETTE[PICKER.cursor]);
        }
        if (((PAD.repeat.analog >> 4) & 1)) {
            if (PICKER.cursor % 4 != 0) {
                PICKER.flags = 0x40000000;
                PICKER.prev = PALETTE[PICKER.cursor];
                sound_se_play(0xA9150600);
                PICKER.color_blend = 0.0f;
                PICKER.cursor--;
            }
            color_picker_set_color(PALETTE[PICKER.cursor]);
        }
        if (((PAD.repeat.analog >> 5) & 1)) {
            if (PICKER.cursor % 4 != 3) {
                PICKER.flags = 0x40000000;
                PICKER.prev = PALETTE[PICKER.cursor];
                sound_se_play(0xA9150600);
                PICKER.color_blend = 0.0f;
                PICKER.cursor++;
            }
            color_picker_set_color(PALETTE[PICKER.cursor]);
        }
    } else {
        if (((PAD.repeat.analog >> 7) & 1)) {
            PICKER.hold = 0;
            if (PICKER.cursor - 1 >= 0) {
                PICKER.flags = 0x80000000;
                sound_se_play(0xA9150600);
                PICKER.cursor--;
            }
            color_picker_set_color((GXColor){PICKER.custom_color[0], PICKER.custom_color[1], PICKER.custom_color[2], 255});
        }
        if (((PAD.repeat.analog >> 6) & 1)) {
            PICKER.hold = 0;
            PICKER.cursor++;
            sound_se_play(0xA9150600);
            if (PICKER.cursor >= 3) {
                PICKER.cursor = PICKER.saved_cursor;
                PICKER.flags = 0x40000000;
                PICKER.prev.r = PICKER.custom_color[0];
                PICKER.prev.g = PICKER.custom_color[1];
                PICKER.prev.b = PICKER.custom_color[2];
                PICKER.color_blend = 0.0f;
                color_picker_set_color(PALETTE[PICKER.cursor]);
            } else {
                PICKER.flags = 0x80000000;
                color_picker_set_color((GXColor){PICKER.custom_color[0], PICKER.custom_color[1], PICKER.custom_color[2], 255});
            }
        }
        /* PAD_BIT (game/pad.h) stands in here only: plain shifts leave 2 diff lines in this test */
        if (PAD_BIT(PAD.held.analog, 4) || PAD_BIT(PAD.held.analog, 5)) {
            old = PICKER.custom_color[PICKER.cursor];
            color_picker_set_color((GXColor){PICKER.custom_color[0], PICKER.custom_color[1], PICKER.custom_color[2], 255});
            if (PICKER.hold > 40) {
                step = STICK.substickX < 0.0f ? -8 : 8;
            } else if (PICKER.hold > 20) {
                step = STICK.substickX < 0.0f ? -4 : 4;
            } else {
                step = STICK.substickX < 0.0f ? -1 : 1;
            }
            if (PICKER.hold >= 20) {
                PICKER.custom_color[PICKER.cursor] = CLAMP(PICKER.custom_color[PICKER.cursor] + step, 0, 255);
            } else if (((pad_any_buttons.repeat.analog >> 5) & 1) || ((pad_any_buttons.repeat.analog >> 4) & 1)) {
                PICKER.custom_color[PICKER.cursor] = CLAMP(PICKER.custom_color[PICKER.cursor] + step, 0, 255);
            }
            if (PPC_FABS(STICK.substickX) >= 0.8f) {
                PICKER.hold++;
            } else {
                PICKER.hold = 0;
            }
            if (PICKER.custom_color[PICKER.cursor] != 0 && PICKER.custom_color[PICKER.cursor] != 255 && old != PICKER.custom_color[PICKER.cursor]) {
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

    if (PICKER.flags & 0x80000000) {
        PICKER.slider_fade = CLAMP(PICKER.slider_fade + 1, 0, 10);
    } else {
        PICKER.slider_fade = CLAMP(PICKER.slider_fade - 1, 0, 10);
    }
    PICKER.color_blend = CLAMP(PICKER.color_blend + 0.1f, 0.0f, 1.0f);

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
    pkt.alpha = CLAMP(PICKER.slider_fade / 10.0f, 0.0f, 1.0f);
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
    pkt.alpha = CLAMP(1.0f - PICKER.slider_fade / 10.0f, 0.0f, 1.0f);
    pkt.flags = 5;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = EDITOR_B_IMAGE(0x8634);
    pkt.x = 564.0f;
    pkt.y = 91.0f;
    pkt.z = 40.0f;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(PICKER.flags, 2, 31, 31) && !PPC_RLWNM(PICKER.flags, 3, 31, 31)) {
        pkt.color.r = PICKER.prev.r * (1.0f - PICKER.color_blend) + PICKER.color_blend * PALETTE[PICKER.cursor].r;
        pkt.color.g = PICKER.prev.g * (1.0f - PICKER.color_blend) + PICKER.color_blend * PALETTE[PICKER.cursor].g;
        pkt.color.b = PICKER.prev.b * (1.0f - PICKER.color_blend) + PICKER.color_blend * PALETTE[PICKER.cursor].b;
    } else if (PICKER.flags & 0xA0000000) {
        pkt.color.r = PICKER.prev.r * (1.0f - PICKER.color_blend) + PICKER.custom_color[0] * PICKER.color_blend;
        pkt.color.g = PICKER.prev.g * (1.0f - PICKER.color_blend) + PICKER.custom_color[1] * PICKER.color_blend;
        pkt.color.b = PICKER.prev.b * (1.0f - PICKER.color_blend) + PICKER.custom_color[2] * PICKER.color_blend;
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
    pkt.color.r = PICKER.custom_color[0];
    pkt.color.g = PICKER.custom_color[1];
    pkt.color.b = PICKER.custom_color[2];
    pkt.color.a = 255;
    pkt.flags = 5;
    SprToBuf(&pkt);
    pkt.x = 585.0f;
    pkt.flags |= 0x80000;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x8600;
    for (i = 0; i < 3; i++) {
        pkt.x = PICKER.custom_color[i] * 124 / 255 + 479;
        pkt.y = i * 40 + 203;
        pkt.z = 50.0f;
        pkt.flags = 5;
        SprToBuf(&pkt);
    }

    if (PICKER.flags & 0x40000000) {
        pkt = sprite_default_packet;
        pkt.image = EDITOR_B_IMAGE(0x8635);
        pkt.x = 474 + (PICKER.cursor % 4) * 33 + (PICKER.cursor % 4) / 2;
        pkt.y = (PICKER.cursor / 4) * 24 + 297;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - mathutil_sin(65535.0f * (game_frame_count % 60) / 120.0f) / 2.0f;
        pkt.flags = 5;
        SprToBuf(&pkt);
    }

    if ((PICKER.flags & 0x80000000) && PICKER.cursor < 3) {
        pkt = sprite_default_packet;
        pkt.image = EDITOR_B_IMAGE(0x8636);
        pkt.x = 472.0f;
        pkt.y = PICKER.cursor * 40 + 186;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - mathutil_sin(65535.0f * (game_frame_count % 60) / 120.0f) / 2.0f;
        pkt.flags = 5;
        SprToBuf(&pkt);
        pkt.x = 544.0f;
        pkt.y = PICKER.cursor * 40 + 186;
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
            pkt.color = PALETTE[i * 4 + j];
            SprToBuf(&pkt);
        }
    }

    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 174.0f);
    font_set_align(0);
    font_set_scale(0.5f, 0.5f);
    font_enable_flags(0x80000000);
    font_printf("R%3u", PICKER.custom_color[0]);
    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 215.0f);
    font_set_scale(0.5f, 0.5f);
    font_set_align(0);
    font_enable_flags(0x80000000);
#if VERSION == VERSION_PAL
    font_printf("%c%3u", green_label(), PICKER.custom_color[1]);
#else
    font_printf("G%3u", PICKER.custom_color[1]);
#endif
    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 255.0f);
    font_enable_flags(0x80000000);
    font_set_align(0);
    font_set_scale(0.5f, 0.5f);
#if VERSION == VERSION_PAL
    font_printf("%c%3u", blue_label(), PICKER.custom_color[2]);
#else
    font_printf("B%3u", PICKER.custom_color[2]);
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
                pkt.color.g = PICKER.custom_color[1];
                pkt.color.b = PICKER.custom_color[2];
                break;
            case 1:
                pkt.color.r = PICKER.custom_color[0];
                pkt.color.g = step << 3;
                pkt.color.b = PICKER.custom_color[2];
                break;
            case 2:
                pkt.color.r = PICKER.custom_color[0];
                pkt.color.g = PICKER.custom_color[1];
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
