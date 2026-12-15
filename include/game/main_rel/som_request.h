#ifndef GAME_MAIN_REL_SOM_REQUEST_H
#define GAME_MAIN_REL_SOM_REQUEST_H

// Hand-owned (not generated): the file request of the stream decoder in som.c, which fn_1_12F78 and fn_1_12FD4
// (now in live_camera.c) fill in. A file name, then the two fields fn_1_1304C reads.
//
// REVIEW NOTE: inferred. The object is volatile because retail keeps the three stores of fn_1_12FD4 in source order,
// name[0] first (it becomes the stbu). MWCC's scheduler keeps that order only if the byte store has to stay ahead of
// another instruction, and only two things make that so: the stores are volatile, or they go past the end of the
// declared object (an object declared smaller than 0x80 bytes also matches, measured). With a plain object the store
// of arg1 comes first (5 rows). The other state of som.c next to this object (cursor, offset, buffer toggle, ready
// flag) is volatile in retail too. A pointer to volatile inside fn_1_12FD4 gives the same bytes; they cannot tell
// which of the two the original had. fn_1_1304C reads through a plain pointer (a volatile one is 2 rows off).
//
// The generated rel/main_rel/live_camera.h declares the same object without the qualifier (the header generator
// does not know qualifiers), so a file must not include both.

#include "types.h"

typedef struct {
    char name[0x80];
    u32 unk_80;
    u32 unk_84;
    u8 pad_88[0x4];
} SomFileRequest;
extern volatile SomFileRequest lbl_1_bss_3B30; /* fzgx-allow: S2 see the REVIEW NOTE above */

#endif
