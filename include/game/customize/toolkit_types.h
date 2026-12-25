#ifndef GAME_CUSTOMIZE_TOOLKIT_TYPES_H
#define GAME_CUSTOMIZE_TOOLKIT_TYPES_H

#include "types.h"

/* Toolkit.flags */
#define TOOLKIT_QUESTION 0x40000000  /* a yes or no question is open */

/* Toolkit.mode */
#define TOOLKIT_IN_USE 0x20000000
#define TOOLKIT_TOOL_DONE 0x40000000
#define TOOLKIT_SELECTING 0x80000000

/* the tool box (toolkit_state) */
typedef struct Toolkit {
    u8 port;
    u8 pad_1[3];
    u32 mode;  /* 0x80000000 or 0x40000000: choosing a tool; 0x20000000: a tool is in use */
    u32 flags; /* 0x40000000: a question is open */
    u8 pen;    /* pen size, 0 to 4: 1 to 9 pixels */
    u8 cleared_byte;
    u8 tool;   /* tool in use */
    u8 cursor; /* tool under the cursor */
    u8 yes;    /* the question's cursor is on YES */
    u8 pad_11;
    s16 sample_top; /* first sample shown; the list shows four rows of five */
    u8 sample_col;
    u8 sample_row;
    s16 fade;
    s16 arrow_up; /* runs to 10 after the list scrolls */
    s16 arrow_down;
} Toolkit;

/* one tool of the tool box */
typedef struct Tool {
    u16 id;
    u32 image;
    u32 image_lit;
    u16 fade;
} Tool;

#endif
