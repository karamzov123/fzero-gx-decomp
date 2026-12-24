#ifndef GAME_CUSTOMIZE_EDITOR_TYPES_H
#define GAME_CUSTOMIZE_EDITOR_TYPES_H

#include "types.h"

/* the editing window (customize_editor_window) */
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
    u8 preview_offset_x;
    u8 preview_offset_y;
    u8 pad_19[3];
} EditWindow;

#endif
