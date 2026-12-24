#ifndef REL_CUSTOMIZE_EMBLEM_EDITOR_H
#define REL_CUSTOMIZE_EMBLEM_EDITOR_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* the edit state of the emblem editor (emblem.c's emblem_maker_editor, handed out by emblem_maker_get_editor) */
typedef struct EmblemEditor {
    u32 flags;
    u32 turn; /* rotate and flip requests for the tools 9 and 10 */
    GXColor color;
    s16 start_x; /* where the line, box or circle began */
    s16 start_y;
    s16 x; /* cursor, in canvas pixels */
    s16 y;
    s16 time;
    s16 undo_newest;
    s16 undo_oldest;
    s16 undo_pos;
    u8 tool; /* row of toolkit_tool_funcs */
    u8 pad_1D[3];
    u8 *canvas;
    u8 pad_24[4];
    u8 port;
    u8 pad_29[3];
} EmblemEditor;

EmblemEditor *emblem_maker_get_editor(void);

#endif
