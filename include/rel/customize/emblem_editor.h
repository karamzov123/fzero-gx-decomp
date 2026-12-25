#ifndef REL_CUSTOMIZE_EMBLEM_EDITOR_H
#define REL_CUSTOMIZE_EMBLEM_EDITOR_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* the tools of the emblem editor, named in toolkit_tool_names */
#define TOOL_DRAW 0
#define TOOL_ERASE 1
#define TOOL_FILL 2
#define TOOL_LINE 3
#define TOOL_CIRCLE 4
#define TOOL_RECT 5
#define TOOL_ZOOM 6
#define TOOL_FILLED_CIRCLE 7
#define TOOL_FILLED_RECT 8
#define TOOL_ROTATE 9
#define TOOL_INVERT 10
#define TOOL_LOAD_SAMPLE 11
#define TOOL_CLEAR 12
#define TOOL_UNDO 13
#define TOOL_REDO 14
#define TOOL_LOAD_EMBLEM 15
#define TOOL_SAVE_EMBLEM 16
#define TOOL_CLOSE_EDITOR 17

/* EmblemEditor.flags */
#define EMBLEM_MAKER_GRID 0x80000000  /* the Y Button switches it */
#define EMBLEM_MAKER_QUIT_ASKED 0x40000000
#define EMBLEM_MAKER_QUITTING 0x20000000  /* fades out */
#define EMBLEM_MAKER_CHANGED 0x10000000  /* nothing reads it */
#define EMBLEM_MAKER_PUSH_ALWAYS 0x4000000  /* the next undo entry is stored without a comparison */
#define EMBLEM_MAKER_HELP 0x2000000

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
