#ifndef BYTE_ORDER_H
#define BYTE_ORDER_H

#include "types.h"

/* Byte order of data that is read or written as bytes (requirement R5 of docs/RECOMPILATION_SCOPE.md).
 *
 * BEnn(x) converts a value just loaded from big-endian bytes to the machine's order, and a value about to be stored
 * as big-endian bytes back (the operation is its own inverse). LE_SWAPPED(x, swap) is for little-endian data,
 * which the original swaps by hand: `swap` is its expression, `x` the loaded value. On the GameCube BEnn is the value itself,
 * so retail code does not change.
 *
 * Use them for streams the code walks as bytes: ADX, WAV, SFD and MPEG data, Shift-JIS text, sound sequences, pixels
 * handled four at a time. Do NOT use them for a file that is loaded and then used through a struct (GMA models,
 * COLI_COURSE, motions, archives, sound bank tables): a port converts those once, when it loads them. */
#if defined(__MWERKS__) || (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define BE16(x) (x)
#define BE32(x) (x)
#define BE_S16(x) (x)
#define BE_S32(x) (x)
#define LE_SWAPPED(x, swap) (swap)
#else
#define BE16(x) ((u16)__builtin_bswap16((u16)(x)))
#define BE32(x) ((u32)__builtin_bswap32((u32)(x)))
#define BE_S16(x) ((s16)__builtin_bswap16((u16)(x)))
#define BE_S32(x) ((s32)__builtin_bswap32((u32)(x)))
#define LE_SWAPPED(x, swap) (x)
#endif

#endif
