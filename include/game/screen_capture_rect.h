#ifndef GAME_SCREEN_CAPTURE_RECT_H
#define GAME_SCREEN_CAPTURE_RECT_H

#include "types.h"
#include "layout_check.h"

/* The part of the screen that ScrefcSetMode copies into a texture. */
typedef struct {
    s16 x, y;
    s16 width, height;
    s16 offset_x, offset_y;
    s32 half_size;
} ScreenCaptureRect;

CHECK_SIZE(ScreenCaptureRect, 0x10);

#endif
