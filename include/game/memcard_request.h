#ifndef GAME_MEMCARD_REQUEST_H
#define GAME_MEMCARD_REQUEST_H

#include "types.h"
#include "layout_check.h"

/* MemcardRequest.file_type */
#define MEMCARD_FILE_DEBUG 0
#define MEMCARD_FILE_GAME 1
#define MEMCARD_FILE_GHOST 2
#define MEMCARD_FILE_GARAGE 3
#define MEMCARD_FILE_EMBLEM 4
#define MEMCARD_FILE_REPLAY 5

/* MemcardRequest.file_types and MemcardFileMenu.flags: a bit per file type */
#define MEMCARD_LIST_GHOSTS 0x4
#define MEMCARD_LIST_EMBLEMS 0x10
#define MEMCARD_LIST_REPLAYS 0x20

/* the mode of memcard_start_request(); FINISHED and NONE are the state of a card */
#define CARD_MODE_SAVE 0
#define CARD_MODE_SAVE_SECTOR 1
#define CARD_MODE_LOAD 2
#define CARD_MODE_LIST 3
#define CARD_MODE_LIST_AND_LOAD 4
#define CARD_MODE_DELETE 5
#define CARD_MODE_CHECK 6
#define CARD_MODE_FINISHED 0xFE
#define CARD_MODE_NONE 0xFF

/* the slot of memcard_start_request() */
#define CARD_SLOT_A 0
#define CARD_SLOT_B 1
#define CARD_SLOT_ASK 2
#define CARD_SLOT_LAST 3  /* the one last used, or ask */
#define CARD_SLOT_AUTO 4  /* the one last used or the only one with a card, or ask */

/* MemcardRequest.flags, which memcard.c keeps in CardWork.flags with bits of its own */
#define CARD_NO_RETRY 0x2  /* an error can only be left with A */
#define CARD_OVERWRITE 0x4  /* a file that is there is replaced without a question; an error takes this back */
#define CARD_MESSAGE_TIMED 0x8  /* delay_timer runs for the last message */
#define CARD_OWN_BUFFER 0x20  /* the buffer belongs to the caller */
#define CARD_SPACE_KNOWN 0x80  /* freeBytes and freeFiles were read */
#define CARD_MAY_BE_MISSING 0x100  /* a missing file is no error */
#define CARD_WRITES 0x200
#define CARD_MAY_FORMAT 0x400  /* the error offers to format the card */
#define CARD_MAY_DELETE 0x800  /* the error offers to delete the file */
#define CARD_RENAME 0x1000  /* new_name is given */
#define CARD_QUIET 0x2000  /* only the first steps show their window */
#define CARD_OVERWRITE_KEPT 0x4000  /* like CARD_OVERWRITE, also after an error */
#define CARD_NO_ERRORS 0x8000  /* an error ends the request without a message */
#define CARD_BECOMES_GAME_CARD 0x10000  /* the serial number of the card goes into the save */

/* A memory card request, handed to memcard_start_request (memcard.c) with the operation and the slot. Callers clear it first. */
typedef struct MemcardRequest {
    u8 file_type;        /* 0x00: which kind of file (index into memcard.c's file table) */
    u8 pad_1[3];
    u32 flags;      /* 0x04 */
    char *comment;  /* 0x08: the file's comment line; NULL keeps the old one */
    void *buffer;   /* 0x0C: the data to save, or where to load it */
    u32 size;       /* 0x10: for files without a fixed size */
    char *name;     /* 0x14: end of the file name, for the same files */
    char *new_name; /* 0x18: likewise for a second name, when flags has 0x1000 */
    u8 pad_1C[4];
    u32 file_types;     /* 0x20: which files a listing wants */
} MemcardRequest;

CHECK_SIZE(MemcardRequest, 0x24);

#endif
