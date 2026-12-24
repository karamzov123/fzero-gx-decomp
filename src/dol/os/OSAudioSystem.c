#include "types.h"
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/types.h>
#include "dolphin/hw_regs.h"


/* --- dol/OSAudioSystem.c --- */
#include "msl/string.h"


/* DSP startup program copied to the audio initialization buffer. */
u8 DSPInitCode[128] = {
    0x02, 0x9F, 0x00, 0x10, 0x02, 0x9F, 0x00, 0x33, 0x02, 0x9F, 0x00, 0x34, 0x02, 0x9F, 0x00, 0x35,
    0x02, 0x9F, 0x00, 0x36, 0x02, 0x9F, 0x00, 0x37, 0x02, 0x9F, 0x00, 0x38, 0x02, 0x9F, 0x00, 0x39,
    0x12, 0x06, 0x12, 0x03, 0x12, 0x04, 0x12, 0x05, 0x00, 0x80, 0x80, 0x00, 0x00, 0x88, 0xFF, 0xFF,
    0x00, 0x84, 0x10, 0x00, 0x00, 0x64, 0x00, 0x1D, 0x02, 0x18, 0x00, 0x00, 0x81, 0x00, 0x1C, 0x1E,
    0x00, 0x44, 0x1B, 0x1E, 0x00, 0x84, 0x08, 0x00, 0x00, 0x64, 0x00, 0x27, 0x19, 0x1E, 0x00, 0x00,
    0x00, 0xDE, 0xFF, 0xFC, 0x02, 0xA0, 0x80, 0x00, 0x02, 0x9C, 0x00, 0x28, 0x16, 0xFC, 0x00, 0x54,
    0x16, 0xFD, 0x43, 0x48, 0x00, 0x21, 0x02, 0xFF, 0x02, 0xFF, 0x02, 0xFF, 0x02, 0xFF, 0x02, 0xFF,
    0x02, 0xFF, 0x02, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

void __OSInitAudioSystem(void) {
    u32 start_tick;
    u16 dsp_status;
    u32 padding;
    memcpy((void *)((u8 *)OSGetArenaHi() - 128), (void *)FZGX_ADDR___OSAudioInitBuffer, 128);
    memcpy((void *)FZGX_ADDR___OSAudioInitBuffer, (void *)DSPInitCode, 128);
    DCFlushRange((void *)FZGX_ADDR___OSAudioInitBuffer, 128);
    __DSPRegs[9] = 0x43;
    __DSPRegs[5] = 0x8AC;
    __DSPRegs[5] |= 1;
    while (__DSPRegs[5] & 1)
        ;
    __DSPRegs[0] = 0;
    while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000)
        ;
    *(u32 *)&__DSPRegs[16] = 0x1000000;
    *(u32 *)&__DSPRegs[18] = 0;
    *(u32 *)&__DSPRegs[20] = 0x20;
    dsp_status = __DSPRegs[5];
    while (!(dsp_status & 0x20))
        dsp_status = __DSPRegs[5];
    __DSPRegs[5] = dsp_status;
    start_tick = OSGetTick();
    while ((s32)(OSGetTick() - start_tick) < 0x892)
        ;
    *(u32 *)&__DSPRegs[16] = 0x1000000;
    *(u32 *)&__DSPRegs[18] = 0;
    *(u32 *)&__DSPRegs[20] = 0x20;
    dsp_status = __DSPRegs[5];
    while (!(dsp_status & 0x20))
        dsp_status = __DSPRegs[5];
    __DSPRegs[5] = dsp_status;
    __DSPRegs[5] &= ~0x800;
    while ((__DSPRegs[5]) & 0x400)
        ;
    __DSPRegs[5] &= ~4;
    dsp_status = __DSPRegs[2];
    while (!(dsp_status & 0x8000))
        dsp_status = __DSPRegs[2];
    (void)__DSPRegs[3];
    /* WARNING: compiler-diff device, not original code: a dead compare. Retail has one more instruction here, the
     * conversion of the mailbox halfword (`clrlwi r5, r0, 16`) whose result is not used. A discarded or unread 32-bit
     * mail, an empty test and a test stored in a local (78 forms) do not give it. */
    (void)(dsp_status != 0x8000);

    __DSPRegs[5] |= 4;
    __DSPRegs[5] = 0x8AC;
    __DSPRegs[5] |= 1;
    while (__DSPRegs[5] & 1)
        ;
    memcpy((void *)FZGX_ADDR___OSAudioInitBuffer, (void *)((u8 *)OSGetArenaHi() - 128), 128);
}

void __OSStopAudioSystem(void) {
    u32 scratch_word;
    __DSPRegs[5] = 0x804;
    scratch_word = __DSPRegs[27];
    __DSPRegs[27] = scratch_word & ~0x8000;
    scratch_word = (__DSPRegs[5]);
    while (scratch_word & (0x400)) {
        scratch_word = (__DSPRegs[5]);
    };
    scratch_word = (__DSPRegs[5]);
    while (scratch_word & (0x200)) {
        scratch_word = (__DSPRegs[5]);
    };
    __DSPRegs[5] = 0x8ac;
    __DSPRegs[0] = 0;
    while (((__DSPRegs[2] << 16) | __DSPRegs[3]) & 0x80000000)
        ;
    scratch_word = OSGetTick();
    while ((s32)(OSGetTick() - scratch_word) < 0x2c)
        ;
    __DSPRegs[5] |= 1;
    scratch_word = (__DSPRegs[5]);
    while (scratch_word & (0x001)) {
        scratch_word = (__DSPRegs[5]);
    };
}
