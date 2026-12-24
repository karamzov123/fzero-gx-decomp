#ifndef GAME_MEMCARD_REQUEST_H
#define GAME_MEMCARD_REQUEST_H

#include "types.h"
#include "layout_check.h"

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
