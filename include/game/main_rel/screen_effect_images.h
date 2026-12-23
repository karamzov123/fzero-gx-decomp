#ifndef GAME_MAIN_REL_SCREEN_EFFECT_IMAGES_H
#define GAME_MAIN_REL_SCREEN_EFFECT_IMAGES_H

#include "types.h"

/* The texture format a copied image is drawn with and the format it is copied in. */
typedef struct ScreenImageFormat {
    u32 texture;
    u32 copy;
} ScreenImageFormat;

/* The images one kind of effect copies: a row of lbl_1_data_1D960 for each, and their number. */
typedef struct ScreenEffectImages {
    u8 format[5];
    u8 count;
} ScreenEffectImages;

#endif
