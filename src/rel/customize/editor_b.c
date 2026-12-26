/* Emblem editor: the colour picker. */
#include "game/sound_id.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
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

/* color_picker.flags */
#define PICKER_ON_SLIDERS 0x80000000  /* the cursor is on the red, green and blue sliders */
#define PICKER_ON_PALETTE 0x40000000
#define PICKER_CUSTOM_COLOR 0x20000000  /* shows the mixed colour, not one of the palette */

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
    color_picker.flags = PICKER_ON_PALETTE;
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

/* Moves the colour picker's cursor over the palette with the C stick, or over the red, green and blue sliders, and
 * applies the chosen colour. */
void color_picker_handle_input(void) {
    s16 old;
    s16 step;

    if (color_picker.flags & PICKER_ON_PALETTE) {
        if (((pad_buttons[color_picker.port].repeat.analog >> PAD_CSTICK_UP) & 1)) {
            if (color_picker.cursor - 4 < 0) {
                color_picker.cur.r = color_picker.custom_color[0];
                color_picker.cur.g = color_picker.custom_color[1];
                color_picker.cur.b = color_picker.custom_color[2];
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(SE_TOOLKIT_MOVE);
                color_picker.saved_cursor = color_picker.cursor;
                color_picker.cursor = 2;
                color_picker.flags = PICKER_ON_SLIDERS;
                color_picker.color_blend = 0.0f;
            } else {
                color_picker.flags = PICKER_ON_PALETTE;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(SE_TOOLKIT_MOVE);
                color_picker.cursor -= 4;
                color_picker.color_blend = 0.0f;
                color_picker_set_color(color_picker_palette[color_picker.cursor]);
            }
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> PAD_CSTICK_DOWN) & 1)) {
            if (color_picker.cursor + 4 < 16) {
                color_picker.flags = PICKER_ON_PALETTE;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(SE_TOOLKIT_MOVE);
                color_picker.cursor += 4;
                color_picker.color_blend = 0.0f;
            }
            color_picker_set_color(color_picker_palette[color_picker.cursor]);
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> PAD_CSTICK_LEFT) & 1)) {
            if (color_picker.cursor % 4 != 0) {
                color_picker.flags = PICKER_ON_PALETTE;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(SE_TOOLKIT_MOVE);
                color_picker.color_blend = 0.0f;
                color_picker.cursor--;
            }
            color_picker_set_color(color_picker_palette[color_picker.cursor]);
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> PAD_CSTICK_RIGHT) & 1)) {
            if (color_picker.cursor % 4 != 3) {
                color_picker.flags = PICKER_ON_PALETTE;
                color_picker.prev = color_picker_palette[color_picker.cursor];
                sound_se_play(SE_TOOLKIT_MOVE);
                color_picker.color_blend = 0.0f;
                color_picker.cursor++;
            }
            color_picker_set_color(color_picker_palette[color_picker.cursor]);
        }
    } else {
        if (((pad_buttons[color_picker.port].repeat.analog >> PAD_CSTICK_UP) & 1)) {
            color_picker.hold = 0;
            if (color_picker.cursor - 1 >= 0) {
                color_picker.flags = PICKER_ON_SLIDERS;
                sound_se_play(SE_TOOLKIT_MOVE);
                color_picker.cursor--;
            }
            color_picker_set_color(
                (GXColor){color_picker.custom_color[0], color_picker.custom_color[1], color_picker.custom_color[2], 255});
        }
        if (((pad_buttons[color_picker.port].repeat.analog >> PAD_CSTICK_DOWN) & 1)) {
            color_picker.hold = 0;
            color_picker.cursor++;
            sound_se_play(SE_TOOLKIT_MOVE);
            if (color_picker.cursor >= 3) {
                color_picker.cursor = color_picker.saved_cursor;
                color_picker.flags = PICKER_ON_PALETTE;
                color_picker.prev.r = color_picker.custom_color[0];
                color_picker.prev.g = color_picker.custom_color[1];
                color_picker.prev.b = color_picker.custom_color[2];
                color_picker.color_blend = 0.0f;
                color_picker_set_color(color_picker_palette[color_picker.cursor]);
            } else {
                color_picker.flags = PICKER_ON_SLIDERS;
                color_picker_set_color(
                    (GXColor){color_picker.custom_color[0], color_picker.custom_color[1], color_picker.custom_color[2], 255});
            }
        }
        /* PAD_BIT (game/pad.h) stands in here only: plain shifts leave 2 diff lines in this test */
        if (PAD_BIT(pad_buttons[color_picker.port].held.analog, PAD_CSTICK_LEFT) ||
            PAD_BIT(pad_buttons[color_picker.port].held.analog, PAD_CSTICK_RIGHT)) {
            old = color_picker.custom_color[color_picker.cursor];
            color_picker_set_color(
                (GXColor){color_picker.custom_color[0], color_picker.custom_color[1], color_picker.custom_color[2], 255});
            if (color_picker.hold > 40) {
                step = pad_axis_values[color_picker.port].substickX < 0.0f ? -8 : 8;
            } else if (color_picker.hold > 20) {
                step = pad_axis_values[color_picker.port].substickX < 0.0f ? -4 : 4;
            } else {
                step = pad_axis_values[color_picker.port].substickX < 0.0f ? -1 : 1;
            }
            if (color_picker.hold >= 20) {
                color_picker.custom_color[color_picker.cursor] =
                    CLAMP_LOW_FIRST(color_picker.custom_color[color_picker.cursor] + step, 0, 255);
            } else if (((pad_any_buttons.repeat.analog >> PAD_CSTICK_RIGHT) & 1) ||
                ((pad_any_buttons.repeat.analog >> PAD_CSTICK_LEFT) & 1)) {
                color_picker.custom_color[color_picker.cursor] =
                    CLAMP_LOW_FIRST(color_picker.custom_color[color_picker.cursor] + step, 0, 255);
            }
            if (PPC_FABS(pad_axis_values[color_picker.port].substickX) >= 0.8f) {
                color_picker.hold++;
            } else {
                color_picker.hold = 0;
            }
            if (color_picker.custom_color[color_picker.cursor] != 0 && color_picker.custom_color[color_picker.cursor] != 255 &&
                old != color_picker.custom_color[color_picker.cursor]) {
                sound_se_play(SE_TOOLKIT_VALUE);
            }
        }
    }
}

void color_picker_set_color(GXColor color) {
    color_picker.cur = color;
    if (BIT_TEST_MSB(color_picker.flags, 2 /* PICKER_CUSTOM_COLOR */)) {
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
    color_picker.flags |= PICKER_CUSTOM_COLOR;
}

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

/* Draws the colour picker: the palette, the three colour sliders and the button hints; the part in use is
 * highlighted. */
void color_picker_draw(s16 time) {
    FontDrawPacket pkt;
    u8 step;
    u8 channel;
    u8 i;
    u8 j;

    if (color_picker.flags & PICKER_ON_SLIDERS) {
        color_picker.slider_fade = CLAMP_LOW_FIRST(color_picker.slider_fade + 1, 0, 10);
    } else {
        color_picker.slider_fade = CLAMP_LOW_FIRST(color_picker.slider_fade - 1, 0, 10);
    }
    color_picker.color_blend = CLAMP_LOW_FIRST(color_picker.color_blend + 0.1f, 0.0f, 1.0f);

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_WAKU_05;
    pkt.x = 456.0f;
    pkt.y = 86.0f;
    pkt.z = 75.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_COLOR_CUSTOM;
    pkt.x = 474.0f;
    pkt.y = 141.0f;
    pkt.z = 60.0f;
    pkt.color.r = 255;
    pkt.color.g = 242;
    pkt.color.b = 0;
    pkt.color.a = 255;
    pkt.alpha = CLAMP_LOW_FIRST(color_picker.slider_fade / 10.0f, 0.0f, 1.0f);
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_COLOR_16;
    pkt.x = 474.0f;
    pkt.y = 294.0f;
    pkt.z = 60.0f;
    pkt.color.r = 255;
    pkt.color.g = 242;
    pkt.color.b = 0;
    pkt.color.a = 255;
    pkt.alpha = CLAMP_LOW_FIRST(1.0f - color_picker.slider_fade / 10.0f, 0.0f, 1.0f);
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_MAIN_COLOR;
    pkt.x = 564.0f;
    pkt.y = 91.0f;
    pkt.z = 40.0f;
    if (BIT_TEST_MSB(color_picker.flags, 1 /* PICKER_ON_PALETTE */) && !BIT_TEST_MSB(color_picker.flags, 2 /* PICKER_CUSTOM_COLOR */)) {
        pkt.color.r = color_picker.prev.r * (1.0f - color_picker.color_blend) +
            color_picker.color_blend * color_picker_palette[color_picker.cursor].r;
        pkt.color.g = color_picker.prev.g * (1.0f - color_picker.color_blend) +
            color_picker.color_blend * color_picker_palette[color_picker.cursor].g;
        pkt.color.b = color_picker.prev.b * (1.0f - color_picker.color_blend) +
            color_picker.color_blend * color_picker_palette[color_picker.cursor].b;
    } else if (color_picker.flags & (PICKER_CUSTOM_COLOR | PICKER_ON_SLIDERS)) {
        pkt.color.r = color_picker.prev.r * (1.0f - color_picker.color_blend) + color_picker.custom_color[0] * color_picker.color_blend;
        pkt.color.g = color_picker.prev.g * (1.0f - color_picker.color_blend) + color_picker.custom_color[1] * color_picker.color_blend;
        pkt.color.b = color_picker.prev.b * (1.0f - color_picker.color_blend) + color_picker.custom_color[2] * color_picker.color_blend;
        pkt.color.a = 255;
    }
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    pkt.x = 587.0f;
    pkt.flags |= SPRITE_FLIP_X;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_CUSTOM_COLOR;
    pkt.x = 565.0f;
    pkt.y = 152.0f;
    pkt.z = 50.0f;
    pkt.color.r = color_picker.custom_color[0];
    pkt.color.g = color_picker.custom_color[1];
    pkt.color.b = color_picker.custom_color[2];
    pkt.color.a = 255;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    pkt.x = 585.0f;
    pkt.flags |= SPRITE_FLIP_X;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_ARROW;
    for (i = 0; i < 3; i++) {
        pkt.x = color_picker.custom_color[i] * 124 / 255 + 479;
        pkt.y = i * 40 + 203;
        pkt.z = 50.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
    }

    if (color_picker.flags & PICKER_ON_PALETTE) {
        pkt = sprite_default_packet;
        pkt.image = BMP_EMB_SELECTOR_16;
        pkt.x = 474 + (color_picker.cursor % 4) * 33 + (color_picker.cursor % 4) / 2;
        pkt.y = (color_picker.cursor / 4) * 24 + 297;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - mathutil_sin(65535.0f * (game_frame_count % 60) / 120.0f) / 2.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
    }

    if ((color_picker.flags & PICKER_ON_SLIDERS) && color_picker.cursor < 3) {
        pkt = sprite_default_packet;
        pkt.image = BMP_EMB_SELECTOR_C;
        pkt.x = 472.0f;
        pkt.y = color_picker.cursor * 40 + 186;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - mathutil_sin(65535.0f * (game_frame_count % 60) / 120.0f) / 2.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
        pkt.x = 544.0f;
        pkt.y = color_picker.cursor * 40 + 186;
        pkt.flags |= SPRITE_FLIP_X;
        SprToBuf(&pkt);
    }

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_W;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            pkt.x = 482 + j * 33 + j / 2;
            pkt.y = i * 24 + 303;
            pkt.z = 40.0f;
            pkt.scale_x = 3.0f;
            pkt.scale_y = 1.5f;
            pkt.flags = SPRITE_TOP_LEFT;
            pkt.color = color_picker_palette[i * 4 + j];
            SprToBuf(&pkt);
        }
    }

    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 174.0f);
    font_set_align(TEXT_LEFT);
    font_set_scale(0.5f, 0.5f);
    font_enable_flags(FONT_PROPORTIONAL);
    font_printf("R%3u", color_picker.custom_color[0]);
    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 215.0f);
    font_set_scale(0.5f, 0.5f);
    font_set_align(TEXT_LEFT);
    font_enable_flags(FONT_PROPORTIONAL);
#if VERSION == VERSION_PAL
    font_printf("%c%3u", green_label(), color_picker.custom_color[1]);
#else
    font_printf("G%3u", color_picker.custom_color[1]);
#endif
    font_reset();
    font_set_z(30.0f);
    font_set_pos(484.0f, 255.0f);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_align(TEXT_LEFT);
    font_set_scale(0.5f, 0.5f);
#if VERSION == VERSION_PAL
    font_printf("%c%3u", blue_label(), color_picker.custom_color[2]);
#else
    font_printf("B%3u", color_picker.custom_color[2]);
#endif

    pkt.image = BMP_EMB_W;
    pkt.z = 30.0f;
    pkt.scale_x = 0.5f;
    pkt.scale_y = 1.5f;
    pkt.flags = SPRITE_TOP_LEFT;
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
    pkt.image = BMP_EMB_C;
    pkt.x = 594.0f;
    pkt.y = 92.0f;
    pkt.z = 30.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
}
