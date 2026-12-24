/* Built with -inline on,noauto,deferred: retail calls the small queue push SndPushOutCommand, and functions and .bss
 * are in reverse source order. */
#include "byte_order.h"
#include "sasnd/sasnd.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/os/OSCache.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSAlloc.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "sdk_addresses.h"
#include "dolphin/dvd.h"

/* the AX voice block read by the sequencer tick */
typedef struct SndAxVoice {
    u8 pad_0[0x146];
    u16 state;
} SndAxVoice;

#if VERSION == VERSION_PAL
/* Header of a bank file: "gcax", then "DTPK" for a sound bank or "PCMD" for its wave data. 1.30
 * keeps the two in separate files, and a loaded bank keeps its header. */
typedef struct SndFileHeader {
    u32 magic;
    u32 type;
    u32 version;
    u32 size; /* of the data after the first 0x20 bytes */
    u8 pad_10[0x34];
    u32 loadedId;
    u8 pad_48;
    u8 slotCount;
    u8 pad_4A[2];
    u8 bankId;
    u8 fxBankId;
    u8 pad_4E[2];
    u32 copiedWordA;
    u32 copiedWordB;
} SndFileHeader;
#else
/* sound bank file header: magics "gcax" and "DTPK" at +0x0, "TBLD" at +0xA4 */
typedef struct SndFileHeader {
    u32 magic;
    u32 type;
    u32 version;
    u8 pad_C[0x98];
    u32 tableMagic;
    u8 pad_A8[4];
    u32 bankDataSize;
    u8 pad_B0[0x10];
    u32 bankAreaSize;
    u32 tableLoadedId;
    u8 pad_C8;
    u8 slotCount;
    u8 pad_CA[2];
    u8 bankId;
    u8 fxBankId;
    u8 pad_CE[2];
    u32 tableCopiedWordA;
    u32 tableCopiedWordB;
} SndFileHeader;

/* the block after the TBLD data: magic "PCMD" at +0x4 */
typedef struct SndFileChunk {
    u32 magic;
    u32 type;
    u8 pad_8[4];
    u32 size;
    u8 pad_10[0x10];
    u32 waveAreaSize;
} SndFileChunk;
#endif

extern BOOL DVDOpen(char *, DVDFileInfo *);
extern s32 DVDReadPrio(DVDFileInfo *, void *, s32, s32, s32);
extern BOOL DVDClose(DVDFileInfo *);
extern void ARQPostRequest(ARQRequest *, u32, u32, u32, uintptr_t, uintptr_t, u32, ARQCallback);
extern u32 ARAlloc(u32);
extern u32 ARFree(u32 *);
extern double floor(double);
extern void AXRegisterAuxACallback(void (*callback)(void *data, void *context), void *context);
extern void AXRegisterAuxBCallback(void (*callback)(void *data, void *context), void *context);
extern u32 AXFXReverbHiShutdown(void *);
extern u32 AXFXReverbStdShutdown(void *);
#if VERSION == VERSION_PAL
extern u32 AXFXReverbHiShutdownDpl2(void *);
#endif
extern s32 AXFXChorusShutdown(void *);
extern int AXFXDelayShutdown(void *);
extern void MIXSetInput(void *, s32);
extern s32 MIXGetInput(void *);
extern void SndKillVoices(u32);
extern void SndKillVoice(u32);
#if VERSION == VERSION_PAL
extern void SndExecDriverCommand(void);
extern void SndExecNoteOn(void);
extern void SndExecNoteOff(void);
extern void SndExecPitchBend(void);
extern void SndExecProgramChange(void);
extern void SndExecControlChange(void);
#else
extern void SndExecCommand(u32);
#endif
extern void SndStopBankTracks(u32 bank);
extern void SndReleaseAllTracks(void);
extern void SndInitTracks(void);
extern void SndFreeBankSlots(u8 channel, u8 kind);
extern void SndInitBankMix(u8);
extern s32 SndExecMixCommand(u32, s32, s16);
extern void SndInitMix(void);

extern const u16 snd_fade_step_table[132];
extern const s16 *const snd_wave_table_ptr;
/* The TU is built with deferred inlining, which emits functions and .bss objects from the last to the first, so
 * both stand here in the reverse of their address order. */
SndState snd_state_storage;
ARQRequest snd_init_arq_request;
ARQRequest snd_wave_arq_request;
AXFX_REVERBSTD snd_aux_a_reverb_std;
AXFX_REVERBSTD snd_aux_b_reverb_std;
AXFX_REVERBHI snd_aux_a_reverb_hi;
AXFX_REVERBHI snd_aux_b_reverb_hi;
AXFX_CHORUS snd_aux_a_chorus;
AXFX_CHORUS snd_aux_b_chorus;
AXFX_DELAY snd_aux_a_delay;
AXFX_DELAY snd_aux_b_delay;
#if VERSION == VERSION_PAL
AXFX_REVERBHI_DPL2 snd_aux_a_reverb_hi_dpl2;
#endif
SndState *sndState;
volatile s32 sndArqBusy; /* Updated asynchronously by the ARQ callback while polling. */
BOOL sndSavedInterrupts;
static const char snd_str_version[] =
    VERSION_SELECT("\nsasnd Ver 1.13h Build:Jul  1 2003 21:06:15\n", "\nsasnd Ver 1.30 Build:Jun  2 2003 14:39:42\n",
                   "\nsasnd Ver 1.13h Build:Jul  1 2003 21:06:15\n");
static const char snd_str_cannot_open[] = "Cannot open %s";
static const char snd_str_not_sound_allocation_size[] = "Not Sound Allocation Size %d";
const char *const snd_version_string = snd_str_version;
u8 sndSeqEndMarker[4] = {0xFF, 0xFF, 0xFF, 0xFF};

void SndPushOutCommand(u32 command);
void SndArqCallback(u32 request);
void SndArqFreeCallback(u32 request);
s32 SndInitAreas(u32 *size);
void SndInitState(u32 externalMemory, u32 bankRamSize, u32 waveRamSize, u32 bankRam, u32 aramBase, uintptr_t version);
void SndRunSeqs(void);
void SndStopSeqs(u32 cmd);
void SndExecSeqCommand(u32 cmd);
#if VERSION == VERSION_PAL
void SndUpdateVoices(void);
#endif

void SndForwardSeqCommand(void) {
    u32 command = sndState->command;

    if ((command & 0x40) == 0) {
        SndExecSeqCommand(command);
    }
}

static inline void PauseSeq(u32 cmd) {
    u8 i;

    for (i = 0; i < 16; i++) {
        if ((cmd & 0xF) == sndState->seq[i].bank && (s32)sndState->seq[i].flags != 0 &&
            !(sndState->seq[i].headerFlags & 0x80)) {
            sndState->seq[i].flags |= 1;
        }
    }
}

static inline void ResumeSeq(u32 cmd) {
    u8 i;
            for (i = 0; i < 16; i++) {
                if ((cmd & 0xF) == sndState->seq[i].bank && (s32)sndState->seq[i].flags != 0 &&
                    !(sndState->seq[i].headerFlags & 0x80)) {
                    sndState->seq[i].flags &= ~1;
                }
            }
}

static inline void FadeOutSeq(u32 cmd) {
    u8 i;
    for (i = 0; i < 16; i++) {
        if ((s32)sndState->seq[i].flags != 0 && (sndState->seq[i].headerFlags & 0x80) &&
            (cmd & 0xF) == sndState->seq[i].bank) {
            sndState->seq[i].flags |= 6;
            sndState->seq[i].volStep = snd_fade_step_table[(cmd >> 8) & 0x7F];
            sndState->seq[i].volStep = (sndState->seq[i].volStep ^ 0xFFFFFFFF) + 1;
        }
    }
}

void SndExecSeqCommand(u32 cmd) {
    u8 idx;
    u8 *d;
    s8 found;
    u8 i;
    u8 j;
    u8 hit;
    u32 *p;
    u32 ofs;
    u32 off;
    u8 *rec;
    u8 *tbl;
    u32 sub;
    u8 flags;
    u8 * seq_data;

    found = -1;

    if ((cmd >> 24) == 0xA0) {
        if ((cmd & 0x00FF0000) > 0xA0000) {
            return;
        }
        switch (cmd & 0x00FF0000) {
        case 0:
            SndStopSeqs(cmd);
            break;
        case 0x20000:
            PauseSeq(cmd);
            break;
        case 0x30000:
            ResumeSeq(cmd);
            break;
        case 0x60000:
            break;
        case 0x90000:
            sndState->fadeInBank = cmd & 0xF;
            sndState->fadeInStep = snd_fade_step_table[((0x7F) & ((cmd >> 8)))];
            break;
        case 0xA0000:
            FadeOutSeq(cmd);
            break;
        }
        return;
    }

    hit = 0;
    for (i = 0; i < 16; i++) {
        d = (u8 *)sndState->bankState[i].bank;
        if (d == NULL) {
            continue;
        }
        p = &((SndBank *)d)->seqOffset;
        ofs = 4;
        tbl = (u8 *)(*p + (uintptr_t)d);
        for (j = 0; j <= tbl[0]; ofs += 4, j++) {
            p = (u32 *)(tbl + ofs);
            if ((*p >> 16) == (cmd >> 16)) {
                hit = 1;
                break;
            }
        }
        if (hit) {
            found = i;
            break;
        }
    }

    if (found != -1) {
    rec = tbl + (*p & 0xFFFF);
    sub = (cmd >> 8) & 0xFF;
    if (sub > rec[0]) {
        return;
    }
    rec = (u8 *)((sub << 2) + (uintptr_t)rec); off = *(u32 *)(rec + 4);
    if (off == 0) {
        return;
    }
    seq_data = tbl + off;
    idx = 0x7F;
    flags = seq_data[0];
    if (!(flags & 0x80)) {
        for (i = 0; i < 16; i++) {
            if ((s32)sndState->seq[i].flags != 0 && sndState->seq[i].bank == found &&
                !(sndState->seq[i].headerFlags & 0x80)) {
                idx = i;
                break;
            }
        }
    } else if ((flags & 0x10) == 0x10) {
        for (i = 0; i < 16; i++) {
            if ((s32)sndState->seq[i].flags != 0 && (sndState->seq[i].headerFlags & 0xF) == (flags & 0xF)) {
                idx = i;
                break;
            }
        }
    }
    if (idx == 0x7F) {
        for (i = 0; i < 16; i++) {
            if ((s32)sndState->seq[i].flags == 0) {
                idx = i;
                break;
            }
        }
    }
    if (idx == 0x7F) {
        for (i = 0; i < 16; i++) {
            if (sndState->seq[i].headerFlags & 0x80) {
                idx = i;
                break;
            }
        }
    }

    sndState->seq[idx].bank = found;
    sndState->seq[idx].tempo = 0x10000;
    sndState->seq[idx].cmd = cmd;
    sndState->seq[idx].wait = 0;
    sndState->seq[idx].headerFlags = seq_data[0];
    if (!(sndState->seq[idx].headerFlags & 0x80)) {
        sndState->seq[idx].flags = 0x90;
        sndState->seq[idx].base = seq_data;
        sndState->seq[idx].order = (uintptr_t)(seq_data + 4);
        sndState->seq[idx].cur = sndSeqEndMarker;
        if (sndState->fadeInStep == 0) {
            sndState->seq[idx].vol = 0x7F0000;
            sndState->seq[idx].prevVol = 0x7F0000;
        } else if (sndState->fadeInBank == found) {
            sndState->seq[idx].volStep = sndState->fadeInStep;
            sndState->seq[idx].vol = 0;
            sndState->seq[idx].prevVol = 0;
            sndState->seq[idx].flags ^= 0x98;
            sndState->fadeInStep = 0;
        } else {
            sndState->seq[idx].vol = 0x7F0000;
            sndState->seq[idx].prevVol = 0x7F0000;
        }
    } else {
        sndState->seq[idx].flags = 0x80;
        sndState->seq[idx].order = 0xFF000000;
        sndState->seq[idx].cur = seq_data + 1;
    }
    SndRunSeqs();
    }
#if VERSION != VERSION_PAL
    else if (sndState->errorCallback != NULL) {
        sndState->errorCallback(-3, cmd);
    }
#endif
}

void SndStopSeqs(u32 cmd) {
    u32 opcode;
    u32 keepUnflagged;
    u32 bank;
    u8 i;

    if ((cmd & 0xFF00) > 0x1900) return;
    opcode = cmd & ~0xFF;
    bank = cmd & 0xF;
    keepUnflagged = cmd & 0x80;
    switch (opcode) {
    case (s32)0xA0000100:
        for (i = 0; i < 16; i++) {
            if (keepUnflagged == 0) {
                sndState->seq[i].flags = 0;
            } else {
                if (bank == sndState->seq[i].bank) {
                    if ((sndState->seq[i].headerFlags & 0x80) != 0) {
                        sndState->seq[i].flags = 0;
                    }
                } else {
                    sndState->seq[i].flags = 0;
                }
            }
        }
        break;
    case (s32)0xA0000200:
        for (i = 0; i < 16; i++) {
            if ((sndState->seq[i].headerFlags & 0x80) == 0) {
                if (keepUnflagged == 0) {
                    sndState->seq[i].flags = 0;
                } else if (bank != sndState->seq[i].bank) {
                    sndState->seq[i].flags = 0;
                }
            }
        }
        break;
    case (s32)0xA0000300:
        for (i = 0; i < 16; i++) {
            if ((sndState->seq[i].headerFlags & 0x80) != 0)
                sndState->seq[i].flags = 0;
        }
        break;
    case (s32)0xA0001100:
        for (i = 0; i < 16; i++) {
            if (bank == sndState->seq[i].bank) {
                if (keepUnflagged == 0) {
                    sndState->seq[i].flags = 0;
                } else if ((sndState->seq[i].headerFlags & 0x80) != 0) {
                    sndState->seq[i].flags = 0;
                }
            }
        }
        break;
    case (s32)0xA0001200:
        if (keepUnflagged != 0) return;
        for (i = 0; i < 16; i++) {
            if (bank == sndState->seq[i].bank &&
                (sndState->seq[i].headerFlags & 0x80) == 0)
                sndState->seq[i].flags = 0;
        }
        break;
    case (s32)0xA0001300:
        for (i = 0; i < 16; i++) {
            if (bank == sndState->seq[i].bank &&
                (sndState->seq[i].headerFlags & 0x80) != 0)
                sndState->seq[i].flags = 0;
        }
        break;
    }
}

/* Sentinel stored in SndSeq.order: no return address pending. */
#define SEQ_NO_ORDER 0xFF000000u

void SndRunSeqs(void) {
    u8 i;
    u8 *q;
    u8 *p;
    s32 flags;
    u32 msg;
    u32 w;
    u32 cmd;
    u32 operand;
    s32 c;
    u32 s;
    u32 b;
    u32 lo;
    u32 more;
    u32 first_byte;
    u32 second_byte;

    for (i = 0; i < 16; i++) {
        flags = ((i)[sndState->seq]).flags;
        if (flags == 0) {
            continue;
        }
        if (flags & 2) {
            ((i)[sndState->seq]).vol += ((i)[sndState->seq]).volStep;
            if (((i)[sndState->seq]).vol < 0) {
                ((i)[sndState->seq]).vol = 0;
            } else if (((i)[sndState->seq]).vol > 0x7F0000) {
                ((i)[sndState->seq]).vol = 0x7F0000;
            }
        }
        if (((i)[sndState->seq]).flags & 2) {
            ((i)[sndState->seq]).vol &= 0x7F0000;
            if (((i)[sndState->seq]).vol != ((i)[sndState->seq]).prevVol) {
                ((i)[sndState->seq]).prevVol = ((i)[sndState->seq]).vol;
                SndPushOutCommand((((i)[sndState->seq]).vol << 8) | 0xA01C0000 | ((i)[sndState->seq]).bank);
                if (((i)[sndState->seq]).vol == 0) {
                    SndPushOutCommand(((i)[sndState->seq]).bank | 0xA0000000 | 0x1200);
                    ((i)[sndState->seq]).flags = 0;
                } else if (((i)[sndState->seq]).vol == 0x7F0000) {
                    ((i)[sndState->seq]).flags &= 0xF9;
                }
            }
        }
        if ((((i)[sndState->seq]).wait >> 16) > 0) {
            continue;
        }
        p = ((i)[sndState->seq]).cur;
    top:
        /* labels: the event parser restarts from two nested loops */
        q = p;
        c = *p;
        if (c == 0xFF) {
            p = (u8 *)((i)[sndState->seq]).order;
            if ((uintptr_t)p == SEQ_NO_ORDER) {
                ((i)[sndState->seq]).flags = 0;
                continue;
            }
            for (;;) {
                w = BE32(*(u32 *)p);
                p += 4;
                cmd = w >> 24;
                operand = w & 0xFFFFFF;
                if (cmd == 0) {
                    break;
                }
                if (cmd != 0x80) {
                    p = ((i)[sndState->seq]).base + operand;
                    if (cmd != 0x90) {
                        if (operand == 0) {
                            ((i)[sndState->seq]).flags = 0;
                            goto next; /* leave both loops */
                        }
                        ((i)[sndState->seq]).order = SEQ_NO_ORDER;
                        goto top; /* resume parsing at p */
                    }
                } else {
                    SndPushOutCommand((operand << 8) | ((i)[sndState->seq]).bank | 0x80);
                    if (((i)[sndState->seq]).flags & 0x18) {
                        msg = 0xA01C0000;
                        if (((i)[sndState->seq]).flags & 8) {
                            ((i)[sndState->seq]).flags &= 0xF5;
                        } else {
                            ((i)[sndState->seq]).flags &= 0xEF;
                            msg |= 0x7F00;
                        }
                        msg |= ((i)[sndState->seq]).bank;
                        SndPushOutCommand(msg);
                    }
                }
            }
            /* command 0: call, the return address goes to order */
            ((i)[sndState->seq]).order = (uintptr_t)p;
            p = ((i)[sndState->seq]).base + operand;
            goto top; /* resume parsing at p */
        }
        if (c & 0x80) {
            ((i)[sndState->seq]).status = *q;
            s = *q++;
        } else {
            s = ((i)[sndState->seq]).status;
        }
        b = *q++;
        lo = b & 0x7F;
        msg = (s << 24) | (lo << 16);
        more = b & 0x80;
        switch (s & 0xF0) {
        case 0x90:
        case 0xA0:
        case 0xB0:
        case 0xF0:
            b = *q++;
            msg |= (b & 0x7F) << 8;
            more = b & 0x80;
            break;
        case 0xE0:
            msg = (msg & 0xFF00FFFF) | (lo << 8);
            break;
        case 0xD0:
            if (((i)[sndState->seq]).headerFlags & 0x80) {
                second_byte = ((1)[q]);
                first_byte = ((0)[q]);
                q += 2;
                msg &= 0xBFFFFFFF;
                msg |= ((first_byte & 0x7F) << 8) | ((second_byte & 0x7F) << 4);
                more = second_byte & 0x80;
            }
            break;
        }
        msg |= ((i)[sndState->seq]).bank;
        SndPushOutCommand(msg);
        if (more & 0x80) {
            p = q;
            goto top; /* another event follows without a delta time */
        }
        msg = *q++;
        if (msg & 0x80) {
            b = *q++;
            msg = ((msg & 0x7F) << 7) | (b & 0x7F);
            msg &= 0x3FFF;
        }
        ((i)[sndState->seq]).wait += msg << 16;
        ((i)[sndState->seq]).cur = q;
    next:;
    }
}

#if VERSION == VERSION_PAL
/* Advances the sequencers by the time since the last call. */
BOOL SndUpdateSeqTimers(void) {
    BOOL ticked = FALSE;
    u32 tick = OSGetTick();
    u32 elapsed;
    u8 i;
    s32 active;

    /* OSTicksToMilliseconds, rounded */
    elapsed = floor((f32)(0.5 + (f32)(((tick - sndState->lastTick) * 8) / (OS_TIMER_CLOCK / 125000)) / 1000.0));
    sndState->elapsed = elapsed;
    if (elapsed != 0) {
        for (i = 0; i < 0x10; i++) {
            active = sndState->seq[i].flags;
            if (active != 0 && !(active & 1)) {
                sndState->seq[i].wait -= sndState->seq[i].tempo * elapsed;
                sndState->frames++;
            }
        }
        ticked = TRUE;
    }
    sndState->lastTick = tick;
    return ticked;
}
#endif

s32 SndInit(u32 externalMemory, u32 bankRamSize, u32 waveRamSize, u32 bankRam, u32 aram_base) {
    BOOL enabled;
    u32 *buffer;
    u32 i;
    uintptr_t version = (uintptr_t)snd_version_string;
    sndSavedInterrupts = 0;
    sndArqBusy = 0;
    sndState = &snd_state_storage;
    SndInitState(externalMemory,bankRamSize,waveRamSize,bankRam,aram_base,version);
    SndInitTracks();
    if (bankRamSize == 0) return -1;
    if (waveRamSize == 0) return -2;
    sndState->bankRamSize = bankRamSize;
    sndState->waveRamSize = waveRamSize - 0x21e0;
    sndState->externalMemory = externalMemory;
    if (externalMemory != 0) {
        if (bankRam == 0) return -3;
        if (aram_base == 0) return -4;
        sndState->aramBase = aram_base;
        sndState->silenceAddr = sndState->aramBase;
        sndState->bankRam = bankRam;
    } else {
        sndState->aramBase = ARAlloc(waveRamSize);
        sndState->silenceAddr = sndState->aramBase;
        enabled = OSDisableInterrupts();
        sndState->bankRam = (uintptr_t)OSAllocFromHeap(__OSCurrHeap,bankRamSize);
        OSRestoreInterrupts(enabled);
    }
    aram_base = OSDisableInterrupts();
    buffer = (u32 *)OSAllocFromHeap(__OSCurrHeap,0x100);
    OSRestoreInterrupts(aram_base);
    for (i = 0; i < 64; i++) buffer[i] = 0;
    sndArqBusy = 1;
    ARQPostRequest(&snd_init_arq_request,0,0,1,(uintptr_t)buffer,sndState->silenceAddr,0x100,SndArqFreeCallback);
    while (sndArqBusy != 0) {}
    sndArqBusy = 1;
    ARQPostRequest(&snd_init_arq_request,0,0,1,(uintptr_t)snd_wave_table_ptr,sndState->silenceAddr + 0x100,0x20e0,SndArqCallback);
    while (sndArqBusy != 0) {}
    sndState->waveArea[0] = sndState->silenceAddr + 0x21e0;
    sndState->builtinWaveAddr = sndState->silenceAddr + 0x100;
    sndState->bankArea[0] = sndState->bankRam;
    AXRegisterAuxACallback(0,0);
    AXRegisterAuxBCallback(0,0);
    return 0;
}

void SndInitState(u32 externalMemory, u32 bankRamSize, u32 waveRamSize, u32 bankRam, u32 aramBase, uintptr_t version) {
    u32 i;
    u32 j;
    u32 k;

    sndState->outCount = 0;
    sndState->inCount = 0;
    sndState->outRead = 0;
    sndState->inWrite = 0;
    sndState->command = 0;
    sndState->outWrite = 0;
    sndState->voiceSerial = 1;
    sndState->ready = 1;
    sndState->inRead = 0;
    sndState->fadeInStep = 0;
    sndState->frames = 0;
    sndState->areasReady = 0;
    sndState->slotsInUse = 0;
    sndState->masterVolume = 0x7F;
    sndState->stereo = 1;
    sndState->outputMode = 1;
    sndState->budget = 0x40;
    sndState->busy = 0;
    sndState->auxAFxType = 0xFF;
    sndState->auxBFxType = 0xFF;
    sndState->curFxBankId = 0xFF;
    sndState->curFxIndex = 0xFF;
    sndState->rejectedCommand = 0;
    sndState->clearedByte = 0;
    sndState->commandCallback = 0;
#if VERSION != VERSION_PAL
    sndState->errorCallback = 0;
    sndState->fxHeap = -1;
#endif

    for (i = 0; i < 64; i++) {
        sndState->inQueue[i] = 0;
        sndState->outQueue[i] = 0;
    }

    for (i = 0; i < 64; i++) {
        sndState->voice[i].type = 0xFF;
        sndState->voice[i].note = 0;
        sndState->voice[i].layer = 0;
        sndState->voice[i].obj = 0;
        sndState->voice[i].playState = 0;
        sndState->voice[i].link0 = 0xFF;
        sndState->voice[i].link1 = 0xFF;
    }

    for (i = 0; i < 64; i++) {
        sndState->slot[i].used = 0;
        sndState->slot[i].cullWhenSilent = 0;
        sndState->slot[i].pitchBend = 0x40;
        sndState->slot[i].sustain = 0;
        sndState->slot[i].modulation = 0;
        sndState->slot[i].unreadController2 = 0;
        sndState->slot[i].clearedByte = 0;
    }

    for (i = 0; i < 16; i++) {
        sndState->bankState[i].loadedId = -1;
        sndState->bankState[i].bank = 0;
        sndState->bankState[i].id = 0xFF;
        sndState->bankState[i].fxBankId = 0xFF;
        sndState->mix[i].selectedIndex = 0xFF;
        sndState->mix[i].selectedVolume = 0x7F;
        sndState->mix[i].defaultVolume = 0x7F;
        sndState->mix[i].selectedVolumeBias = 0x40;
        sndState->mix[i].defaultVolumeBias = 0x40;
        sndState->bankAreaUsed[i] = 0;
        sndState->bankArea[i] = 0;
        sndState->bankAreaSize[i] = 0;
        sndState->waveAreaUsed[i] = 0;
        sndState->waveArea[i] = 0;
        sndState->waveAreaSize[i] = 0;
        for (j = 0; j < 16; j++) {
            for (k = 0; k < 4; k++) {
                sndState->slotMap[i][j][k] = 0xFF;
            }
        }
    }

    for (i = 0; i < 16; i++) {
        sndState->seq[i].flags = 0;
    }

    sndState->masterLevel = 0;
    sndState->pendingMasterLevel = 0;
    for (i = 0; i < 16; i++) {
        sndState->bankLevel[i] = 0;
        sndState->unflaggedSlotLevel[i] = 0;
        sndState->flaggedSlotLevel[i] = 0;
        sndState->pendingUnflaggedSlotLevel[i] = 0;
        sndState->pendingFlaggedSlotLevel[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        sndState->trackLevel[i] = 0;
        sndState->clearedBankHalfwords[i] = 0;
        sndState->trackLevelPending[i] = 0;
    }

    SndInitMix();
}

u32 SndExit(void) {
	SndState *base;
	SndState *state;
	u32 val;
	char buf[0x404];

	base = sndState;
	base->command = 0xA0000110;

	SndKillVoices(0xA0000100);
	SndReleaseAllTracks();
	SndExecMixCommand(0x10, 0xA0000500, 0);

	state = sndState;
	if (state->externalMemory == 0) {
		OSFreeToHeap(__OSCurrHeap, (void *)state->bankRam);
		ARFree(&val);
		state = sndState;
		if (state->waveRamSize != val) {
			sprintf(buf, snd_str_not_sound_allocation_size, val);
			return val;
		}
	}

	state = sndState;
	switch (state->auxAFxType) {
	case 0:
		AXFXReverbStdShutdown(&snd_aux_a_reverb_std);
		break;
	case 1:
		AXFXReverbHiShutdown(&snd_aux_a_reverb_hi);
		break;
	case 2:
		AXFXChorusShutdown(&snd_aux_a_chorus);
		break;
	case 3:
		AXFXDelayShutdown(&snd_aux_a_delay);
		break;
#if VERSION == VERSION_PAL
	case 4:
		AXFXReverbHiShutdownDpl2(&snd_aux_a_reverb_hi_dpl2);
		break;
#endif
	}
	AXRegisterAuxACallback(0, 0);

	state = sndState;
	switch (state->auxBFxType) {
	case 0:
		AXFXReverbStdShutdown(&snd_aux_b_reverb_std);
		break;
	case 1:
		AXFXReverbHiShutdown(&snd_aux_b_reverb_hi);
		break;
	case 2:
		AXFXChorusShutdown(&snd_aux_b_chorus);
		break;
	case 3:
		AXFXDelayShutdown(&snd_aux_b_delay);
		break;
	}
	AXRegisterAuxBCallback(0, 0);
	return 0;
}

#if VERSION == VERSION_PAL

static inline void PushOut(u32 msg) {
    if (sndState->outCount < 0x40) {
        sndState->outQueue[sndState->outWrite] = msg;
        sndState->outWrite = (sndState->outWrite + 1) & 0x3F;
        sndState->outCount++;
    }
}

/* Runs one event of the output queue. */
static inline void ExecCommand(u32 msg) {
    sndState->command = msg;
    if ((msg >> 24) >= 0x80) {
        switch ((msg >> 24) & 0xF0) {
        case 0x80:
            SndExecNoteOff();
            break;
        case 0x90:
            SndExecNoteOn();
            break;
        case 0xA0:
            SndExecDriverCommand();
            break;
        case 0xB0:
            SndExecControlChange();
            break;
        case 0xC0:
            SndExecProgramChange();
            break;
        case 0xD0:
            break;
        case 0xE0:
            SndExecPitchBend();
            break;
        case 0xF0:
            break;
        }
    }
}

void SndUpdate(void) {
    u32 msg;
    u8 n;

    if (sndState->ready != 1) {
        return;
    }
    sndState->ready = 0;
    SndUpdateSeqTimers();
    SndUpdateVoices();

    n = sndState->budget;
    if (sndState->inCount != 0) {
        do {
            msg = sndState->inQueue[sndState->inRead];
            if ((msg >> 24) == 0xA0) {
                PushOut(msg | 0x40);
                SndExecSeqCommand(msg | 0x40);
            } else if ((msg >> 24) < 0xA8) {
                PushOut(msg);
            } else if ((msg >> 24) < 0xAD) {
                SndExecSeqCommand(msg);
            } else {
                PushOut(msg);
            }
            n--;
            sndState->inQueue[sndState->inRead] = 0;
            sndState->inRead = (sndState->inRead + 1) & 0x3F;
            sndState->inCount--;
        } while (sndState->inCount != 0 && n != 0);
    }

    if (sndState->outCount != 0) {
        do {
            msg = sndState->outQueue[sndState->outRead];
            ExecCommand(msg);
            sndState->outQueue[sndState->outRead] = 0;
            sndState->outRead = (sndState->outRead + 1) & 0x3F;
            sndState->outCount--;
        } while (sndState->outCount != 0);
    }

    SndRunSeqs();
    sndState->ready = 1;
}
#else
void SndUpdate(void) {
    u32 tick;
    u32 elapsed;
    u8 i;
    u8 n;
    SndNote *note;
    u32 msg;
    s32 r;
    s32 active;
    u16 count;
    u8 type;

    if (sndState->ready != 1) {
        return;
    }
    sndState->ready = 0;
    tick = OSGetTick();
    /* OSTicksToMilliseconds, rounded */
    elapsed = floor((f32)(0.5 + (f32)(((tick - sndState->lastTick) * 8) / (OS_TIMER_CLOCK / 125000)) / 1000.0));
    sndState->elapsed = elapsed;
    if (elapsed != 0) {
        for (i = 0; i < 0x10; i++) {
            active = sndState->seq[i].flags;
            if (active != 0 && !(active & 1)) {
                sndState->seq[i].wait -= sndState->seq[i].tempo * elapsed;
            }
        }
    }
    sndState->lastTick = tick;

    for (i = 0; i < 0x40; i++) {
        type = sndState->voice[i].type;
        if (type == 0xFF) {
            continue;
        }
        if (((SndAxVoice *)sndState->voice[i].obj)->state == 0) {
            if (type != 4 || sndState->voice[i].playState != 0) {
                SndKillVoice(i);
            }
        } else if (sndState->voice[i].playState == 2) {
            if (type == 3) {
                r = MIXGetInput(sndState->voice[i].obj);
                if (sndState->voice[i].releaseCountOrStage == 0 || r <= -450) {
                    SndKillVoice(i);
                } else {
                    sndState->voice[i].releaseCountOrStage--;
                    r += sndState->voice[i].step;
                    MIXSetInput(sndState->voice[i].obj, r);
                }
            } else if (sndState->voice[i].releaseCountOrStage == 2 && sndState->voice[i].envLevel == (s32)0xFC400000) {
                SndKillVoice(i);
            }
        } else if (sndState->voice[i].playState == 1) {
            if (sndState->voice[i].releaseCountOrStage == 0 && sndState->voice[i].envLevel == 0) {
                note = sndState->voice[i].note;
                sndState->voice[i].envRate = note->decayRate << 16;
                sndState->voice[i].envTarget = note->sustainLevel << 16;
                sndState->voice[i].releaseCountOrStage = 1;
            }
        }
    }

    n = sndState->budget;
    if (sndState->inCount != 0) {
        do {
            msg = sndState->inQueue[sndState->inRead];
            if ((msg >> 24) == 0xA0) {
                if (sndState->outCount < 0x40) {
                    sndState->outQueue[sndState->outWrite] = msg | 0x40;
                    sndState->outWrite = (sndState->outWrite + 1) & 0x3F;
                    sndState->outCount++;
                }
                SndExecSeqCommand(msg | 0x40);
            } else if ((msg >> 24) < 0xA8) {
                if (sndState->outCount < 0x40) {
                    sndState->outQueue[sndState->outWrite] = msg;
                    sndState->outWrite = (sndState->outWrite + 1) & 0x3F;
                    sndState->outCount++;
                }
            } else if ((msg >> 24) < 0xAD) {
                SndExecSeqCommand(msg);
            } else {
                if (sndState->outCount < 0x40) {
                    sndState->outQueue[sndState->outWrite] = msg;
                    sndState->outWrite = (sndState->outWrite + 1) & 0x3F;
                    sndState->outCount++;
                }
            }
            n--;
            sndState->inQueue[sndState->inRead] = 0;
            sndState->inRead = (sndState->inRead + 1) & 0x3F;
            sndState->inCount--;
        } while (sndState->inCount != 0 && n != 0);
    }

    if (sndState->outCount != 0) {
        do {
            SndExecCommand(sndState->outQueue[sndState->outRead]);
            sndState->outQueue[sndState->outRead] = 0;
            sndState->outRead = (sndState->outRead + 1) & 0x3F;
            sndState->outCount--;
        } while (sndState->outCount != 0);
    }

    SndRunSeqs();
    sndState->frames++;
    sndState->ready = 1;
}
#endif

s32 SndSendCommand(u32 value) {
    s32 result = 0;
    SndState *queue;

    queue = sndState;
    if (queue->busy != 0) {
        return -3;
    }

    queue->busy = -1;
    if ((value & 0x80000000) == 0) {
        result = -2;
    } else {
        sndSavedInterrupts = OSDisableInterrupts();
        queue = sndState;
        if (queue->inCount < 0x40 && queue->inQueue[queue->inWrite] == 0) {
            queue->inQueue[queue->inWrite] = value;
            queue = sndState;
            queue->inWrite = (queue->inWrite + 1) & 0x3f;
            queue = sndState;
            queue->inCount++;
        } else {
            result = -1;
        }
        OSRestoreInterrupts(sndSavedInterrupts);
    }

    queue = sndState;
    queue->busy = 0;
    return result;
}

s32 SndSendSystemCommand(u16 id, s32 command, s16 value) {
    s32 result;
    u32 message;
    s32 i;
    u16 bank;

    bank = id;
    message = (id & 0x1F) + command;
    if (command & 0x00FF0000) {
        switch (command) {
        case 0xA0010000:
        case 0xA0040000:
        case 0xA0090000:
        case 0xA00A0000:
        case 0xA0100000:
        case 0xA0190000:
        case 0xA01C0000:
            message += (value & 0x7F) << 8;
            break;
        case 0xA0050000:
        case 0xA0070000:
        case 0xA0110000:
            message += ((value + 0x40) & 0x7F) << 8;
            break;
        case 0xA0280000:
        case 0xA0290000:
            message += ((value - 1) & 0xF) << 8;
            break;
        case 0xA0310000:
            sndState->pendingMasterLevel = value;
            break;
        case 0xA0340000:
            if (bank & 0x10) {
                for (i = 0; i < 16; i++) {
                    sndState->pendingUnflaggedSlotLevel[i] = value;
                }
            } else {
                sndState->pendingUnflaggedSlotLevel[(u16)id] = value;
            }
            break;
        case 0xA0400000:
            if (bank & 0x10) {
                for (i = 0; i < 16; i++) {
                    sndState->pendingFlaggedSlotLevel[i] = value;
                }
            } else {
                sndState->pendingFlaggedSlotLevel[(u16)id] = value;
            }
            break;
        case 0xA0020000:
        case 0xA0030000:
            break;
        default:
            return -2;
        }
    }

    result = 0;
    if (sndState->busy) {
        result = -3;
    } else {
        sndState->busy = -1;
        if (!(message & 0x80000000)) {
            result = -2;
        } else {
            sndSavedInterrupts = OSDisableInterrupts();
            if (sndState->inCount < 64 && sndState->inQueue[sndState->inWrite] == 0) {
                sndState->inQueue[sndState->inWrite] = message;
                sndState->inWrite = (sndState->inWrite + 1) & 0x3F;
                sndState->inCount++;
            } else {
                result = -1;
            }
            OSRestoreInterrupts(sndSavedInterrupts);
        }
        sndState->busy = 0;
    }
    return result;
}

s32 SndSendControlChange(u32 bank, u32 part, u32 command, u32 setting) {
    s32 ret;
    s32 val;

    val = (0x1F & bank) + ((((part - 1) & 0xF) << 24));
    val = val + command;
    if (command != 0) {
        switch (command) {
        case 0xB0780000:
            break;
        case 0xB0270000:
        case 0xB0070000:
        case 0xB00D0000:
        case 0xB00E0000:
        case 0xB02D0000:
        case 0xB02E0000:
            val += (setting & 0x7F) << 8;
            break;
        case 0xA0110000:
        case 0xB00A0000:
        case 0xB02A0000:
            val += ((setting + 0x40) & 0x7F) << 8;
            break;
        default:
            return -2;
        }
    }
    ret = 0;
    if (sndState->busy != 0) {
        ret = -3;
    } else {
        sndState->busy = -1;
        if ((val & 0x80000000) == 0) {
            ret = -2;
        } else {
            sndSavedInterrupts = OSDisableInterrupts();
            if (sndState->inCount < 0x40 && sndState->inQueue[sndState->inWrite] == 0) {
                sndState->inQueue[sndState->inWrite] = val;
                sndState->inWrite = (sndState->inWrite + 1) & 0x3F;
                sndState->inCount++;
            } else {
                ret = -1;
            }
            OSRestoreInterrupts(sndSavedInterrupts);
        }
        sndState->busy = 0;
    }
    return ret;
}

s32 SndGetBankVolume(u32 bankIndex, s32 command) {
    if (bankIndex >= 0x10) {
        return -0x80;
    }
    switch (command) {
    case (s32)0xA0040000:
        return sndState->mix[bankIndex].selectedVolume;
    case (s32)0xA0100000:
        return sndState->mix[bankIndex].defaultVolume;
    default:
        return -0x80;
    }
}

#if VERSION == VERSION_PAL
/* Copies bank file image arg0 and wave file image arg1 into areas arg2. */
s32 SndLoadBankAndWaves(SndFileHeader *hdr, SndFileHeader *wave, u32 bankIndex) {
    s32 ret = 0;
    s32 idx;
    SndFileHeader *info;
    u8 *bank;

    if (bankIndex >= 16) {
        return -1;
    }
    if (sndState->areasReady == 0) {
        return -4;
    }
    if (sndState->bankState[bankIndex].loadedId == 0xFFFFFFFF) {
        if (hdr->magic != 'gcax' || hdr->type != 'DTPK') {
            ret = -2;
        } else if (hdr->version < 0x23C0000) {
            ret = -9;
        } else {
            if (sndState->bankAreaSize[bankIndex] >= hdr->size + 0x20 && sndState->bankAreaUsed[bankIndex] == 0) {
                idx = bankIndex;
            }
            if (idx >= 0) {
                if (sndState->slotsInUse + hdr->slotCount <= 0x40 && ret == 0) {
                    bank = (u8 *)sndState->bankArea[bankIndex];
                    memcpy(bank, hdr, hdr->size + 0x20);
                    info = (SndFileHeader *)sndState->bankArea[bankIndex];
                    sndState->slotsInUse += info->slotCount;
                    sndState->bankAreaUsed[bankIndex] = 1;
                    sndState->bankState[bankIndex].bank = (SndBank *)bank;
                    sndState->bankState[bankIndex].slotCount = info->slotCount;
                    sndState->bankState[bankIndex].loadedId = info->loadedId;
                    sndState->bankState[bankIndex].id = info->bankId;
                    sndState->bankState[bankIndex].fxBankId = info->fxBankId;
                    sndState->firstCopiedHeaderWord = info->copiedWordA;
                    sndState->secondCopiedHeaderWord = info->copiedWordB;
                    SndInitBankMix(bankIndex);
                } else {
                    ret = -5;
                }
            } else {
                ret = -6;
            }
        }
    } else {
        ret = -3;
    }

    if (ret == 0) {
        idx = -1;
        if (sndState->waveAreaSize[bankIndex] >= wave->size + 0x20) {
            idx = bankIndex;
        }
        if (idx >= 0) {
            if (wave->magic != 'gcax' || wave->type != 'PCMD') {
                ret = -8;
            }
            if (ret == 0) {
                sndState->waveAreaUsed[idx] = 1;
                sndState->bankState[bankIndex].base = sndState->waveArea[idx];
                if (wave->size != 0) {
                    sndArqBusy = 1;
                    ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (u32)wave, sndState->waveArea[idx], wave->size + 0x20,
                                   SndArqCallback);
                    while (1) {
                        if (sndArqBusy == 0) {
                            break;
                        }
                    }
                }
            }
        } else {
            ret = -7;
        }
    }
    return ret;
}

#define SND_ALLOC(dst, sz) { BOOL en = OSDisableInterrupts(); dst = OSAllocFromHeap(__OSCurrHeap, sz); OSRestoreInterrupts(en); }

/* Size of bank area i. The helper is inferred: SndLoadBankFile of the older versions reads its free space through
 * the same kind of inline. */
static inline s32 AreaSize(SndState *state, u32 i) {
    return state->bankAreaSize[i];
}

/* Loads wave file arg1 into wave area arg2, then bank file arg0 into bank area arg2. */
s32 SndLoadBankAndWaveFiles(char *bankName, char *waveName, u32 bankIndex) {
    u32 size;
    s32 len;
    SndFileHeader *hdr;
    s32 rem;
    SndFileHeader *info;
    u32 dst;
    u32 off;
    DVDFileInfo fi;
    s32 ret = 0;
    u32 chunk;
    s32 tries;
    s32 idx;
    BOOL enabled;
    u8 *buf;
    u8 *bank;

    if (bankIndex >= 16) {
        return -1;
    }
    if (sndState->areasReady == 0) {
        return -4;
    }
    if (sndState->bankAreaSize[bankIndex] == 0) {
        return -6;
    }
    if (sndState->bankState[bankIndex].loadedId == 0xFFFFFFFF) {
        if (!DVDOpen(waveName, &fi)) {
            char msg[0x400];
            sprintf(msg, snd_str_cannot_open, waveName);
            return -1;
        }
        hdr = (SndFileHeader *)sndState->bankArea[bankIndex];
        len = DVDReadPrio(&fi, hdr, 0x20, 0, 2);
        DCInvalidateRange(hdr, len);
        idx = -1;
        if (hdr->type == 'PCMD') {
            size = hdr->size + 0x20;
            if (sndState->waveAreaSize[bankIndex] >= size && sndState->waveAreaUsed[bankIndex] == 0) {
                idx = bankIndex;
            }
            if (idx >= 0) {
                sndState->waveAreaUsed[idx] = 1;
                sndState->bankState[idx].base = sndState->waveArea[idx];
                if (size != 0) {
                    SND_ALLOC(buf, size);
                    if (buf != NULL) {
                        len = DVDReadPrio(&fi, buf, size, 0, 2);
                        DCInvalidateRange(buf, len);
                        sndArqBusy = 1;
                        ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (u32)buf, sndState->waveArea[idx], size, SndArqFreeCallback);
                        while (1) {
                            if (sndArqBusy == 0) {
                                break;
                            }
                        }
                    } else {
                        rem = size;
                        off = 0;
                        if (size >= 0x20000) {
                            enabled = OSDisableInterrupts();
                            for (tries = 20, chunk = 0x14000; tries != 0; tries--, chunk -= 0x1000) {
                                size = chunk;
                                buf = OSAllocFromHeap(__OSCurrHeap, chunk);
                                if (buf != NULL) {
                                    break;
                                }
                            }
                            OSRestoreInterrupts(enabled);
                        } else {
                            buf = NULL;
                        }
                        if (buf != NULL) {
                            dst = sndState->waveArea[idx];
                            while ((s32)(rem - size) > 0) {
                                len = DVDReadPrio(&fi, buf, size, off, 2);
                                off += len;
                                rem -= len;
                                DCInvalidateRange(buf, len);
                                sndArqBusy = 1;
                                ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (u32)buf, dst, size, SndArqCallback);
                                while (sndArqBusy != 0) {
                                }
                                dst += len;
                            }
                            if (rem >= 0) {
                                len = DVDReadPrio(&fi, buf, rem, off, 2);
                                DCInvalidateRange(buf, len);
                                sndArqBusy = 1;
                                ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (u32)buf, dst, rem, SndArqFreeCallback);
                                while (1) {
                                    if (sndArqBusy == 0) {
                                        break;
                                    }
                                }
                            }
                        } else if ((chunk = AreaSize(sndState, bankIndex)) != 0) {
                            buf = (u8 *)sndState->bankArea[bankIndex];
                            dst = sndState->waveArea[idx];
                            while ((s32)(rem - chunk) >= 0) {
                                len = DVDReadPrio(&fi, buf, chunk, off, 2);
                                off += len;
                                rem -= len;
                                DCInvalidateRange(buf, len);
                                sndArqBusy = 1;
                                ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (u32)buf, dst, chunk, SndArqCallback);
                                while (sndArqBusy != 0) {
                                }
                                dst += len;
                            }
                            if (rem != 0) {
                                len = DVDReadPrio(&fi, buf, rem, off, 2);
                                DCInvalidateRange(buf, len);
                                sndArqBusy = 1;
                                ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (u32)buf, dst, rem, SndArqCallback);
                                while (1) {
                                    if (sndArqBusy == 0) {
                                        break;
                                    }
                                }
                            }
                        } else {
                            ret = -8;
                        }
                    }
                } else {
                    ret = -7;
                }
            } else {
                ret = -6;
            }
        } else {
            ret = -2;
        }
        DVDClose(&fi);

        if (ret == 0) {
            if (!DVDOpen(bankName, &fi)) {
                char msg[0x400];
                sprintf(msg, snd_str_cannot_open, bankName);
                return -1;
            }
            hdr = (SndFileHeader *)sndState->bankArea[bankIndex];
            len = DVDReadPrio(&fi, hdr, 0xC0, 0, 2);
            DCInvalidateRange(hdr, len);
            if (hdr->magic != 'gcax' || hdr->type != 'DTPK') {
                ret = -2;
            } else if (hdr->version < 0x23C0000) {
                ret = -9;
            } else {
                if (sndState->bankAreaSize[bankIndex] >= hdr->size + 0x20 && sndState->bankAreaUsed[bankIndex] == 0) {
                    idx = bankIndex;
                }
                if (idx >= 0) {
                    if (sndState->slotsInUse + hdr->slotCount <= 0x40 && ret == 0) {
                        bank = (u8 *)sndState->bankArea[bankIndex];
                        DVDReadPrio(&fi, bank, hdr->size + 0x20, 0, 2);
                        info = (SndFileHeader *)sndState->bankArea[bankIndex];
                        sndState->slotsInUse += info->slotCount;
                        sndState->bankAreaUsed[bankIndex] = 1;
                        sndState->bankState[bankIndex].bank = (SndBank *)bank;
                        sndState->bankState[bankIndex].slotCount = info->slotCount;
                        sndState->bankState[bankIndex].loadedId = info->loadedId;
                        sndState->bankState[bankIndex].id = info->bankId;
                        sndState->bankState[bankIndex].fxBankId = info->fxBankId;
                        sndState->firstCopiedHeaderWord = info->copiedWordA;
                        sndState->secondCopiedHeaderWord = info->copiedWordB;
                        SndInitBankMix(bankIndex);
                    } else {
                        ret = -5;
                    }
                } else {
                    ret = -6;
                }
            }
            DVDClose(&fi);
        }
    } else {
        ret = -3;
    }
    return ret;
}

/* Opens the bank that is already in memory area arg0. */
s32 SndAttachBank(u32 bankIndex) {
    s32 ret = 0;
    SndFileHeader *hdr;

    if (bankIndex >= 16) {
        return -1;
    }
    if (sndState->areasReady == 0) {
        return -4;
    }
    if (sndState->bankState[bankIndex].loadedId == 0xFFFFFFFF) {
        if (sndState->bankAreaUsed[bankIndex] == 0) {
            hdr = (SndFileHeader *)sndState->bankArea[bankIndex];
            if (hdr->magic != 'gcax' || hdr->type != 'DTPK') {
                ret = -2;
            } else if (hdr->version < 0x23C0000) {
                ret = -7;
            } else {
                if (sndState->slotsInUse + hdr->slotCount <= 0x40) {
                    sndState->slotsInUse += hdr->slotCount;
                    sndState->bankAreaUsed[bankIndex] = 1;
                    sndState->bankState[bankIndex].bank = (SndBank *)hdr;
                    sndState->bankState[bankIndex].slotCount = hdr->slotCount;
                    sndState->bankState[bankIndex].loadedId = hdr->loadedId;
                    sndState->bankState[bankIndex].id = hdr->bankId;
                    sndState->bankState[bankIndex].fxBankId = hdr->fxBankId;
                    sndState->firstCopiedHeaderWord = hdr->copiedWordA;
                    sndState->secondCopiedHeaderWord = hdr->copiedWordB;
                    SndInitBankMix(bankIndex);
                } else {
                    ret = -5;
                }
            }
        } else {
            ret = -6;
        }
    } else {
        ret = -3;
    }
    return ret;
}

/* Divides the bank memory and the wave memory into 16 areas each. An area in use keeps its size. */
s32 SndSetAreaSizes(u32 *bankSize, u32 *waveSize) {
    u32 *size = bankSize;
    s32 ret = 0;
    u32 total = 0;
    s32 used = -1;
    s32 first = 16;
    s32 i;
    u32 next;

    for (i = 1; i < 16; i++) {
        if (sndState->bankAreaUsed[i - 1] == 1) {
            used = i - 1;
            break;
        }
    }
    for (i = 1; i < 16; i++, size++) {
        if (sndState->bankAreaSize[i - 1] != *size) {
            first = i - 1;
            break;
        }
    }
    for (i = 0, size = bankSize; i < 16; i++, size++) {
        if (*size & 0x1F) {
            ret = -3;
            break;
        }
    }
    if (used < first && ret == 0) {
        for (i = 1; i < 16; i++, bankSize++) {
            total += *bankSize;
            next = sndState->bankArea[i - 1] + *bankSize;
            if (total <= sndState->bankRamSize) {
                sndState->bankAreaSize[i - 1] = *bankSize;
                sndState->bankArea[i] = next;
            } else {
                ret = -1;
                break;
            }
        }
        if (ret == 0) {
            total += *bankSize;
            sndState->bankAreaSize[15] = *bankSize;
            sndState->scratch = (u8 *)(sndState->bankArea[0] + total);
            sndState->scratchSize = sndState->bankRamSize - total;
        }
    } else {
        ret = -2;
    }

    if (ret == 0) {
        size = waveSize;
        first = 16;
        for (i = 1; i < 16; i++, size++) {
            if (sndState->waveAreaSize[i - 1] != *size) {
                first = i - 1;
                break;
            }
        }
        for (i = 0, size = waveSize; i < 16; i++, size++) {
            if (*size & 0x3F) {
                ret = -4;
                break;
            }
        }
        total = 0;
        if (used < first && ret == 0) {
            for (i = 1; i < 16; i++, waveSize++) {
                total += *waveSize;
                next = sndState->waveArea[i - 1] + *waveSize;
                if (total <= sndState->waveRamSize) {
                    sndState->waveArea[i] = (u32)next;
                    sndState->waveAreaSize[i - 1] = *waveSize;
                } else {
                    ret = -5;
                    break;
                }
            }
            if (ret == 0) {
                sndState->waveAreaSize[15] = *waveSize;
            }
        } else {
            ret = -6;
        }
        if (ret == 0) {
            sndState->areasReady = 1;
        }
    }
    return ret;
}

s32 SndFreeBank(u32 bankIndex) {
    s32 ret = 0;

    if (bankIndex >= 16) {
        ret = -1;
    } else if (sndState->bankState[bankIndex].loadedId != 0xFFFFFFFF) {
        SndStopBankTracks(bankIndex);
        SndFreeBankSlots(bankIndex, 0);
        SndFreeBankSlots(bankIndex, 1);
        sndState->slotsInUse -= sndState->bankState[bankIndex].slotCount;
        sndState->bankState[bankIndex].loadedId = -1;
        sndState->bankState[bankIndex].fxBankId = 0xFF;
        sndState->bankState[bankIndex].id = 0xFF;
        sndState->bankState[bankIndex].slotCount = 0;
        sndState->bankAreaUsed[bankIndex] = 0;
        sndState->bankState[bankIndex].bank = NULL;
        sndState->waveAreaUsed[bankIndex] = 0;
        sndState->bankState[bankIndex].base = 0;
    } else {
        ret = -2;
    }
    return ret;
}
#else
static inline s32 FreeBank(u32 bankIndex) {
    s32 ret;
    u32 i;

    ret = 0;
    if (bankIndex >= 16) {
        ret = -1;
    } else if (sndState->bankState[bankIndex].loadedId != 0xFFFFFFFF) {
        SndStopBankTracks(bankIndex);
        SndFreeBankSlots(bankIndex, 0);
        SndFreeBankSlots(bankIndex, 1);
        sndState->slotsInUse -= sndState->bankState[bankIndex].slotCount;
        sndState->bankState[bankIndex].loadedId = -1;
        sndState->bankState[bankIndex].fxBankId = 0xFF;
        sndState->bankState[bankIndex].id = 0xFF;
        sndState->bankState[bankIndex].slotCount = 0;
        for (i = 0; i < 16; i++) {
            if (sndState->bankArea[i] == (uintptr_t)sndState->bankState[bankIndex].bank) {
                sndState->bankAreaUsed[i] = 0;
                sndState->bankState[bankIndex].bank = NULL;
            }
            if (sndState->waveArea[i] == sndState->bankState[bankIndex].base) {
                sndState->waveAreaUsed[i] = 0;
                sndState->bankState[bankIndex].base = 0;
            }
        }
    } else {
        ret = -2;
    }
    return ret;
}

s32 SndLoadBank(SndFileHeader *data, u32 bankIndex) {
    u32 size;
    u32 word;
    s32 ret;
    s32 waveArea;
    u32 i;
    u32 off;
    s32 bankArea;
    u32 areaSize;
    u8 count;
    uintptr_t dst;
    SndFileChunk *chunk;
    u32 length;
    uintptr_t src;

    ret = 0;
    if (bankIndex >= 16) {
        return -1;
    }
    if (sndState->bankState[bankIndex].loadedId == 0xFFFFFFFF) {
        off = 0x20;
        if (data->magic == 'gcax') {
            if (data->type == 'DTPK') {
                if (data->version >= 0x2280000) {
                    if (sndState->areasReady == 0) {
                        off = 0xA0;
                        if (SndInitAreas((u32 *)((u8 *)data + 0x20)) != 0) {
                            ret = -4;
                        }
                    } else {
                        off = 0xA0;
                    }
                } else {
                    ret = -9;
                }
            } else {
                ret = -2;
            }
            off += 0x20;
            if (data->tableMagic == 'TBLD' && ret == 0) {
                bankArea = -1;
                count = data->slotCount;
                size = data->bankDataSize;
                areaSize = data->bankAreaSize;
                word = data->tableLoadedId;
                if (sndState->slotsInUse + count <= 0x40) {
                    for (i = 0; i < 16; i++) {
                        if (sndState->bankAreaSize[i] == areaSize && sndState->bankAreaUsed[i] == 0) {
                            bankArea = i;
                            break;
                        }
                    }
                    if (bankArea >= 0) {
                        dst = sndState->bankArea[bankArea];
                        memcpy((void *)dst, (u8 *)data + off, size);
                        off += size;
                        sndState->bankAreaUsed[bankArea] = 1;
                        sndState->bankState[bankIndex].bank = (SndBank *)dst;
                        sndState->bankState[bankIndex].slotCount = count;
                        sndState->bankState[bankIndex].loadedId = word;
                        sndState->bankState[bankIndex].id = data->bankId;
                        sndState->bankState[bankIndex].fxBankId = data->fxBankId;
                        sndState->firstCopiedHeaderWord = data->tableCopiedWordA;
                        sndState->secondCopiedHeaderWord = data->tableCopiedWordB;
                        sndState->slotsInUse += count;
                        SndInitBankMix(bankIndex);
                    } else {
                        ret = -6;
                    }
                } else {
                    ret = -5;
                }
            }
            waveArea = -1;
            if (ret == 0) {
                chunk = (SndFileChunk *)((uintptr_t)data + off);
                if (chunk->type == 'PCMD') {
                    length = chunk->size;
                    areaSize = chunk->waveAreaSize;
                    for (i = 0; i < 16; i++) {
                        if (sndState->waveAreaSize[i] == areaSize && sndState->waveAreaUsed[i] == 0) {
                            waveArea = i;
                            break;
                        }
                    }
                    if (waveArea >= 0) {
                        sndState->waveAreaUsed[waveArea] = 1;
                        src = (uintptr_t)data + (off + 0x20);
                        sndState->bankState[bankIndex].base = sndState->waveArea[waveArea];
                        if (length != 0) {
                            sndArqBusy = 1;
                            ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, src, sndState->waveArea[waveArea], length,
                                           SndArqCallback);
                            while (1) {
                                if (sndArqBusy == 0) {
                                    break;
                                }
                            }
                        }
                    } else {
                        FreeBank(bankIndex);
                        ret = -7;
                    }
                } else {
                    FreeBank(bankIndex);
                    ret = -2;
                }
            }
        } else {
            ret = -2;
        }
    } else {
        ret = -3;
    }
    return ret;
}

#define SND_ALLOC(dst, sz) { BOOL en = OSDisableInterrupts(); dst = OSAllocFromHeap(__OSCurrHeap, sz); OSRestoreInterrupts(en); }
s32 SndLoadBankFile(char *name, u32 bankIndex) {
    u32 i;
    char msg[0x400];
    u32 id;
    u32 *hdr;
    u32 off;
    u32 waveAreaSize;
    s32 idx;
    s32 cnt;
    u32 size;
    u32 psize;
    s32 read_len;
    u32 bankAreaSize;
    s32 pidx;
    s32 ret;
    u8 *bank;
    s32 n;
    u32 dst;
    u8 *buf;
    s32 rem;
    s32 tries;
    u32 chunk;
    BOOL enabled;
    SndState *p;
    DVDFileInfo fi;

    ret = 0;
    if (bankIndex >= 16) {
        return -1;
    }
    if (sndState->bankState[bankIndex].loadedId + 0x10000 == 65535) {
        if (!DVDOpen(name, &fi)) {
            sprintf(msg, snd_str_cannot_open, name);
            return -1;
        }
        SND_ALLOC(hdr, 0x20);
        n = DVDReadPrio(&fi, hdr, 0x20, 0, 2);
        off = n;
        DCInvalidateRange(hdr, n);
        if (hdr[0] == 0x67636178) {
            if (hdr[1] == 0x4454504B) {
                if (hdr[2] >= 0x2280000) {
                    if (sndState->areasReady == 0) {
                        OSFreeToHeap(__OSCurrHeap, hdr);
                        SND_ALLOC(hdr, 0x80);
                        n = DVDReadPrio(&fi, hdr, 0x80, off, 2);
                        off += n;
                        DCInvalidateRange(hdr, n);
                        if (SndInitAreas(hdr) != 0) {
                            ret = -4;
                        }
                    } else {
                        off += 0x80;
                    }
                } else {
                    ret = -9;
                }
            } else {
                ret = -2;
            }

            OSFreeToHeap(__OSCurrHeap, hdr);
            SND_ALLOC(hdr, 0x40);
            n = DVDReadPrio(&fi, hdr, 0x40, off, 2);
            off += 0x20;
            DCInvalidateRange(hdr, n);
            if (hdr[1] == 0x54424C44 && ret == 0) {
                p = sndState;
                idx = -1;
                cnt = (hdr[10] >> 16) & 0xFF;
                size = hdr[3];
                bankAreaSize = hdr[8];
                id = hdr[9];
                if (p->slotsInUse + cnt <= 0x40) {
                    for (i = 0; i < 16; i++) {
                        if (sndState->bankAreaSize[i] == bankAreaSize && sndState->bankAreaUsed[i] == 0) {
                            idx = i;
                            break;
                        }
                    }
                    if (idx >= 0) {
                        bank = (u8 *)p->bankArea[idx];
                        n = DVDReadPrio(&fi, bank, size, off, 2);
                        off += n;
                        DCInvalidateRange(bank, n);
                        sndState->bankAreaUsed[idx] = 1;
                        sndState->bankState[bankIndex].bank = (SndBank *)bank;
                        sndState->bankState[bankIndex].slotCount = cnt;
                        sndState->bankState[bankIndex].loadedId = id;
                        sndState->bankState[bankIndex].id = hdr[11] >> 24;
                        sndState->bankState[bankIndex].fxBankId = (hdr[11] >> 16) & 0xFF;
                        sndState->firstCopiedHeaderWord = hdr[12];
                        sndState->secondCopiedHeaderWord = hdr[13];
                        sndState->slotsInUse += cnt;
                        SndInitBankMix(bankIndex);
                    } else {
                        ret = -6;
                    }
                } else {
                    ret = -5;
                }
            }

            pidx = -1;
            if (ret == 0) {
                OSFreeToHeap(__OSCurrHeap, hdr);
                SND_ALLOC(hdr, 0x40);
                n = DVDReadPrio(&fi, hdr, 0x40, off, 2);
                off += 0x20;
                DCInvalidateRange(hdr, n);
                if (hdr[1] == 0x50434D44) {
                    p = sndState;
                    psize = hdr[3];
                    waveAreaSize = hdr[8];
                    for (i = 0; i < 16; i++) {
                        if (sndState->waveAreaSize[i] == waveAreaSize && sndState->waveAreaUsed[i] == 0) {
                            pidx = i;
                            break;
                        }
                    }
                    if (pidx >= 0) {
                        p->waveAreaUsed[pidx] = 1;
                        sndState->bankState[bankIndex].base = sndState->waveArea[pidx];
                        if (psize != 0) {
                            SND_ALLOC(buf, psize);
                            if (buf != NULL) {
                                n = DVDReadPrio(&fi, buf, psize, off, 2);
                                DCInvalidateRange(buf, n);
                                sndArqBusy = 1;
                                ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (uintptr_t)buf, sndState->waveArea[pidx], psize, SndArqFreeCallback);
                                while (1) {
                                    if (sndArqBusy == 0) {
                                        break;
                                    }
                                }
                            } else {
                                rem = psize;
                                if (psize >= 0x20000) {
                                    enabled = OSDisableInterrupts();
                                    for (tries = 20, chunk = 0x14000; tries != 0; tries--, chunk -= 0x1000) {
                                        psize = chunk;
                                        buf = OSAllocFromHeap(__OSCurrHeap, chunk);
                                        if (buf != NULL) {
                                            break;
                                        }
                                    }
                                    OSRestoreInterrupts(enabled);
                                } else {
                                    buf = NULL;
                                }
                                if (buf != NULL) {
                                    read_len = psize;
                                    dst = sndState->waveArea[pidx];
                                    while ((s32)(rem - psize) > 0) {
                                        n = DVDReadPrio(&fi, buf, read_len, off, 2);
                                        off += n;
                                        rem -= n;
                                        DCInvalidateRange(buf, n);
                                        sndArqBusy = 1;
                                        ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (uintptr_t)buf, dst, psize, SndArqCallback);
                                        while (sndArqBusy != 0) {
                                        }
                                        dst += n;
                                    }
                                    if (rem >= 0) {
                                        n = DVDReadPrio(&fi, buf, rem, off, 2);
                                        DCInvalidateRange(buf, n);
                                        sndArqBusy = 1;
                                        ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (uintptr_t)buf, dst, rem, SndArqFreeCallback);
                                        while (1) {
                                            if (sndArqBusy == 0) {
                                                break;
                                            }
                                        }
                                    }
                                } else {
                                    if (sndState->scratchSize != 0) {
                                        psize = sndState->scratchSize;
                                        buf = sndState->scratch;
                                        dst = sndState->waveArea[pidx];
                                        while ((s32)(rem - psize) >= 0) {
                                            n = DVDReadPrio(&fi, buf, psize, off, 2);
                                            off += n;
                                            rem -= n;
                                            DCInvalidateRange(buf, n);
                                            sndArqBusy = 1;
                                            ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (uintptr_t)buf, dst, psize, SndArqCallback);
                                            while (sndArqBusy != 0) {
                                            }
                                            dst += n;
                                        }
                                        if (rem != 0) {
                                            n = DVDReadPrio(&fi, buf, rem, off, 2);
                                            DCInvalidateRange(buf, n);
                                            sndArqBusy = 1;
                                            ARQPostRequest(&snd_wave_arq_request, 0, 0, 1, (uintptr_t)buf, dst, rem, SndArqCallback);
                                            while (1) {
                                                if (sndArqBusy == 0) {
                                                    break;
                                                }
                                            }
                                        }
                                    } else {
                                        FreeBank(bankIndex);
                                        ret = -8;
                                    }
                                }
                            }
                        }
                    } else {
                        FreeBank(bankIndex);
                        ret = -7;
                    }
                } else {
                    FreeBank(bankIndex);
                    ret = -2;
                }
            }
        } else {
            ret = -2;
        }
        OSFreeToHeap(__OSCurrHeap, hdr);
        DVDClose(&fi);
    } else {
        ret = -3;
    }
    return ret;
}

s32 SndFreeBank(u32 bankIndex) {
    s32 ret;
    u32 i;

    ret = 0;
    if (bankIndex >= 16) {
        ret = -1;
    } else if (sndState->bankState[bankIndex].loadedId + 0x10000 != 65535) {
        SndStopBankTracks(bankIndex);
        SndFreeBankSlots(bankIndex, 0);
        SndFreeBankSlots(bankIndex, 1);
        sndState->slotsInUse -= sndState->bankState[bankIndex].slotCount;
        sndState->bankState[bankIndex].loadedId = -1;
        sndState->bankState[bankIndex].fxBankId = 0xFF;
        sndState->bankState[bankIndex].id = 0xFF;
        sndState->bankState[bankIndex].slotCount = 0;
        for (i = 0; i < 16; i++) {
            if (sndState->bankArea[i] == (uintptr_t)sndState->bankState[bankIndex].bank) {
                sndState->bankAreaUsed[i] = 0;
                sndState->bankState[bankIndex].bank = NULL;
            }
            if (sndState->waveArea[i] == sndState->bankState[bankIndex].base) {
                sndState->waveAreaUsed[i] = 0;
                sndState->bankState[bankIndex].base = 0;
            }
        }
    } else {
        ret = -2;
    }
    return ret;
}

/* Divides the bank memory and the wave memory into 16 areas each; 1.30 does it in SndSetAreaSizes. */
s32 SndInitAreas(u32 *size) {
    s32 ret = 0;
    s32 i;
    uintptr_t next;
    u32 total = 0;

    for (i = 1; i < 16; i++) {
        total += *size;
        next = sndState->bankArea[i - 1] + *size;
        sndState->bankAreaSize[i - 1] = *size;
        if (next <= sndState->bankArea[0] + sndState->bankRamSize) {
            sndState->bankArea[i] = next;
        } else {
            ret = -1;
            break;
        }
        size++;
    }
    if (ret == 0) {
        total += *size;
        sndState->bankAreaSize[15] = *size;
        size++;
        sndState->scratch = (u8 *)(sndState->bankArea[0] + total);
        sndState->scratchSize = sndState->bankRamSize - total;
        for (i = 1; i < 16; i++) {
            next = sndState->waveArea[i - 1] + *size;
            sndState->waveAreaSize[i - 1] = *size;
            if (next <= sndState->waveArea[0] + sndState->waveRamSize) {
                sndState->waveArea[i] = (u32)next;
            } else {
                ret = -1;
                break;
            }
            size++;
        }
        if (ret == 0) {
            sndState->waveAreaSize[15] = *size;
        }
    }
    if (ret == 0) {
        sndState->areasReady = 1;
    }
    return ret;
}
#endif

void SndArqFreeCallback(u32 request) {
    u32 source = ((ARQRequest *)request)->source;

    if (source != 0) {
        OSFreeToHeap(__OSCurrHeap, (void *)source);
    }
    sndArqBusy = 0;
}

void SndArqCallback(u32 request) {
    sndArqBusy = 0;
}

void SndPushOutCommand(u32 command) {
    if (sndState->outCount >= 0x40) {
        return;
    }
    sndState->outQueue[sndState->outWrite] = command;
    sndState->outWrite = (sndState->outWrite + 1) & 0x3f;
    sndState->outCount = sndState->outCount + 1;
}

#if VERSION == VERSION_PAL
/* Frees the voices that ended and steps the ones that fade out. */
void SndUpdateVoices(void) {
    u8 i;
    u8 type;
    s32 r;
    SndNote *note;

    for (i = 0; i < 0x40; i++) {
        type = sndState->voice[i].type;
        if (type == 0xFF) {
            continue;
        }
        if (((SndAxVoice *)sndState->voice[i].obj)->state == 0) {
            if (type != 4 || sndState->voice[i].playState != 0) {
                SndKillVoice(i);
            }
        } else if (sndState->voice[i].playState == 2) {
            if (type == 3) {
                r = MIXGetInput(sndState->voice[i].obj);
                if (sndState->voice[i].releaseCountOrStage == 0 || r <= -450) {
                    SndKillVoice(i);
                } else {
                    sndState->voice[i].releaseCountOrStage--;
                    r += sndState->voice[i].step;
                    MIXSetInput(sndState->voice[i].obj, r);
                }
            } else if (sndState->voice[i].releaseCountOrStage == 2 && sndState->voice[i].envLevel == (s32)0xFC400000) {
                SndKillVoice(i);
            }
        } else if (sndState->voice[i].playState == 1) {
            if (sndState->voice[i].releaseCountOrStage == 0 && sndState->voice[i].envLevel == 0) {
                note = sndState->voice[i].note;
                sndState->voice[i].envRate = note->decayRate << 16;
                sndState->voice[i].envTarget = note->sustainLevel << 16;
                sndState->voice[i].releaseCountOrStage = 1;
            }
        }
    }
}
#endif

static inline s32 QueuePush(u32 value) {
    s32 status = 0;

    if (sndState->busy != 0) {
        status = -3;
    } else {
        sndState->busy = -1;
        if ((value & 0x80000000) == 0) {
            status = -2;
        } else {
            BOOL enabled;
            enabled = OSDisableInterrupts();
            sndSavedInterrupts = enabled;
            if (sndState->inCount < 64 && sndState->inQueue[sndState->inWrite] == 0) {
                sndState->inQueue[sndState->inWrite] = value;
                sndState->inWrite = (sndState->inWrite + 1) & 0x3F;
                sndState->inCount = sndState->inCount + 1;
            } else {
                status = -1;
            }
            OSRestoreInterrupts(sndSavedInterrupts);
        }
        sndState->busy = 0;
    }
    return status;
}

s32 SndSendFxCommand(s32 command, u32 fx_word) {
    s32 status;
    u32 lab_t0;
    switch (command) {
    case 0xA4000000:
        lab_t0 = (fx_word & 0x7F00) - 0x5B900000;
        status = QueuePush(lab_t0);
        if (status != 0) {
            return status;
        }
        fx_word = ((fx_word & 0x7F) << 8) - 0x5C000000;
        break;
    default:
        return -2;
    }
    return QueuePush(fx_word);
}
