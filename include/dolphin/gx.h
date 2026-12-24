#ifndef DOLPHIN_GX_H
#define DOLPHIN_GX_H

#include "dolphin/types.h"
#include "dolphin/hw_regs.h"

/* The GX write-gather pipe: one memory-mapped port at GX_FIFO_BASE (0xCC008000), written through
   the member whose width the command needs. Declared as an MWCC absolute object: every store is
   emitted in order (volatile), addressed by literal (`lis rX, 0xCC01; stb rY, -0x8000(rX)`) with no
   relocation, and the named object cannot alias the `gx` context, which keeps retail's schedule.
   Proven by GXSetViewportJitter (GXSetViewportJitter) and GXSetFog (GXSetFog). */
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    u64 u64;
    s8 s8;
    s16 s16;
    s32 s32;
    s64 s64;
    f32 f32;
    f64 f64;
} PPCWGPipe;
typedef PPCWGPipe WGPipe;

#ifdef __MWERKS__
volatile PPCWGPipe GXWGFifo : GX_FIFO_BASE; /* volatile: hardware port */

#define GX_WRITE_U8(v) (GXWGFifo.u8 = (u8)(v))
#define GX_WRITE_U16(v) (GXWGFifo.u16 = (u16)(v))
#define GX_WRITE_U32(v) (GXWGFifo.u32 = (u32)(v))
#define GX_WRITE_F32(v) (GXWGFifo.f32 = (f32)(v))

/* The same port through a pointer, which can alias other memory: MWCC then reloads values between the writes. */
#define GX_WRITE_ALIASED_U8(v) (*(volatile u8 *)GX_FIFO_BASE = (u8)(v))    /* volatile: hardware port */
#define GX_WRITE_ALIASED_U32(v) (*(volatile u32 *)GX_FIFO_BASE = (u32)(v)) /* volatile: hardware port */
#define GX_WRITE_ALIASED_F32(v) (*(volatile f32 *)GX_FIFO_BASE = (f32)(v)) /* volatile: hardware port */
#else
/* Other compilers (ports): the platform layer defines this one function, and every graphics command comes through it:
   the low `size` bytes (1, 2 or 4) of `bits`, most significant byte first. */
extern void GXPortWrite(u32 bits, u32 size);

static inline void GXPortWriteF32(f32 value) {
    union {
        f32 value;
        u32 bits;
    } word;

    word.value = value;
    GXPortWrite(word.bits, 4);
}

#define GX_WRITE_U8(v) GXPortWrite((u8)(v), 1)
#define GX_WRITE_U16(v) GXPortWrite((u16)(v), 2)
#define GX_WRITE_U32(v) GXPortWrite((u32)(v), 4)
#define GX_WRITE_F32(v) GXPortWriteF32(v)
#define GX_WRITE_ALIASED_U8(v) GX_WRITE_U8(v)
#define GX_WRITE_ALIASED_U32(v) GX_WRITE_U32(v)
#define GX_WRITE_ALIASED_F32(v) GX_WRITE_F32(v)
#endif

/* BP (raster) register write: command byte 0x61 followed by the register word. */
#define GX_WRITE_RAS_REG(value)  \
    do {                         \
        GX_WRITE_U8(0x61);       \
        GX_WRITE_U32(value);     \
    } while (0)

/* XF register write: command byte 0x10, then (count - 1) << 16 | address, then the data words. */
#define GX_WRITE_XF_REG_HDR(addr, count) \
    do {                                  \
        GX_WRITE_U8(0x10);                \
        GX_WRITE_U32((((count) - 1) << 16) | (addr)); \
    } while (0)

#endif
