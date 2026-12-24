#ifndef GAME_CARD_FILE_H
#define GAME_CARD_FILE_H

#include "types.h"
#include "version.h"

/* A file of this game on a memory card, as the card listing keeps it. */
typedef struct McFile {
#if VERSION == VERSION_JPN
    u8 type;            /* 0x00 */
    char name[0x23];    /* 0x01 */
#else
    u8 corrupt;            /* 0x00 */
    u8 type;            /* 0x01 */
    char name[0x22];    /* 0x02 */
#endif
    u32 size;           /* 0x24 */
    u32 time;           /* 0x28: seconds */
    void *info;         /* 0x2C */
} McFile;

extern McFile memcard_files[2][128]; /* by card slot */

#endif
