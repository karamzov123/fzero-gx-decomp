#ifndef GAME_SPRITE_FLAGS_H
#define GAME_SPRITE_FLAGS_H

/* FontDrawPacket.flags (font.h). The low four bits say which point of the image lies at x, y: bits 0-1 left, center,
 * right and bits 2-3 top, middle, bottom, each counted from 1; 0 is the left or top edge as well. */
#define SPRITE_TOP_LEFT 5
#define SPRITE_TOP 6
#define SPRITE_TOP_RIGHT 7
#define SPRITE_LEFT 9
#define SPRITE_CENTER 10
#define SPRITE_RIGHT 11
#define SPRITE_BOTTOM_LEFT 13
#define SPRITE_BOTTOM 14
#define SPRITE_BOTTOM_RIGHT 15
#define SPRITE_ANCHOR_MASK 0xF
#define SPRITE_TEXT_Z_STEP 0x10000     /* text only: each character lies behind the one before */
#define SPRITE_DRAW_NOW 0x20000        /* not through the sprite buffer */
#define SPRITE_PERSPECTIVE 0x40000     /* drawn at the depth z of the 3D view */
#define SPRITE_FLIP_X 0x80000
#define SPRITE_FLIP_Y 0x100000
#define SPRITE_FONT_GLYPH 0x400000     /* the image is a character of a loaded font */
#define SPRITE_PIXELS 0x800000         /* drawn from the pixels at the packet's pointer, not from an image */
#define SPRITE_MASKED 0x1000000        /* only where the mask sprite (mask) is */
#define SPRITE_IS_MASK 0x2000000       /* a mask for others, not drawn itself */
#define SPRITE_CALLBACK 0x4000000      /* vertex_callback changes the four corners */
#define SPRITE_WIDE_ANCHOR 0x8000000   /* on a wide screen the width shrinks towards wide_anchor_x */
#define SPRITE_FULL_COLOR 0x10000000   /* a gray image is not colored with color and color_add */

/* FontState.flags, for font_enable_flags(). The bits below 0x10000000 go into the sprites of the text. */
#define FONT_UPPERCASE 0x20000000
#define FONT_SHADOW 0x40000000
#define FONT_PROPORTIONAL 0x80000000   /* uses the kerning tables */

/* The alignment for font_set_align(): the horizontal part, plus the vertical part. */
#define TEXT_LEFT 0
#define TEXT_CENTER 1
#define TEXT_RIGHT 2
#define TEXT_JUSTIFY 4                 /* spreads the characters over FontState.width */
#define TEXT_TOP 0
#define TEXT_MIDDLE 8
#define TEXT_BOTTOM 0x10

/* The fonts, by retail's own names (font_type_names, font.c), for font_set_type(). */
enum {
    FONT_ADVAC_CREDIT_NUM,
    FONT_ADVAC_START_NUM,
    FONT_ASC_8x16,
    FONT_ASC_12x12,
    FONT_ASC_14x16,
    FONT_ASC_18x18,
    FONT_ASC_18x18_TIME,
    FONT_ASC_SEL_12x16,
    FONT_ASC_SEL_24x24,
    FONT_GAR_ASC_8x10,
    FONT_RAC_ASC_TIME_NUM,
    FONT_RAC_FACE_NUM,
    FONT_RAC_RANK_NUM,
    FONT_RAC_RANK_NUM_S,
    FONT_RAC_VS_RANK_NUM,
    FONT_RAC_SPEED_NUM,
    FONT_RAC_TIME_AC,
    FONT_RAC_TIME_AC_S,
    FONT_RES_ASC,
    FONT_RES_ASC_TIME_NUM,
    FONT_RES_FACE_NUM,
    FONT_RES_NAME_ASC,
    FONT_RES_NAME_ASC_S,
    FONT_RES_TIME_NUM,
    FONT_RES_TIME_NUM_S,
    FONT_RESAC_NUM,
    FONT_RESGC_ASC_SS,
    FONT_RESGC_ASC_Y,
    FONT_RESGC_CUSTOM_FONT,
    FONT_RESGC_PLATE_ASC,
    FONT_RESGC_PLATE_ASC_S,
    FONT_RESGC_V_ASC,
    FONT_RES_VS_RANK_NUM,
    FONT_SEL_NAME_ASC,
    FONT_SEL_WEIGHT_NUM,
    FONT_SEL_CUSTOM_FONT,
    FONT_SELAC_DATA_NUM,
    FONT_SELAC_TIME_NUM,
    FONT_SELAC_TIME_NUM_S,
    FONT_SELAF_COIN_NUM,
    FONT_VIEW_LAP_NUM,
    FONT_VIEW_NUM,
    FONT_ASC_24x24,
    FONT_REP_SPEED_NUM,
    FONT_TYPE_COUNT
};

#endif
