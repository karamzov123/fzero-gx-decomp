/* sasnd's sequencer. Its functions follow SndInit, sasnd_core.c's first, in retail: a file of its own, so its calls of
 * SndPushOutCommand are not expanded. Functions are in reverse source order. */
#include "msl/math_functions.h"
#include "dol/sasnd.h"
#include "byte_order.h"
#include "sasnd/sasnd.h"
#if VERSION == VERSION_PAL
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"

#endif

/* Sentinel stored in SndSeq.order: no return address pending. */
#define SEQ_NO_ORDER 0xFF000000u

void SndRunSeqs(void);
void SndStopSeqs(u32 cmd);
void SndExecSeqCommand(u32 cmd);

u8 sndSeqEndMarker[4] = {0xFF, 0xFF, 0xFF, 0xFF};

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
            !(sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT)) {
            sndState->seq[i].flags |= SND_SEQ_PAUSED;
        }
    }
}

static inline void ResumeSeq(u32 cmd) {
    u8 i;
    for (i = 0; i < 16; i++) {
        if ((cmd & 0xF) == sndState->seq[i].bank && (s32)sndState->seq[i].flags != 0 &&
            !(sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT)) {
            sndState->seq[i].flags &= ~SND_SEQ_PAUSED;
        }
    }
}

static inline void FadeOutSeq(u32 cmd) {
    u8 i;
    for (i = 0; i < 16; i++) {
        if ((s32)sndState->seq[i].flags != 0 && (sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) &&
            (cmd & 0xF) == sndState->seq[i].bank) {
            sndState->seq[i].flags |= SND_SEQ_FADES | SND_SEQ_FADES_OUT;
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
    u8 *seq_data;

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
        rec = (u8 *)((sub << 2) + (uintptr_t)rec);
        off = *(u32 *)(rec + 4);
        if (off == 0) {
            return;
        }
        seq_data = tbl + off;
        idx = 0x7F;
        flags = seq_data[0];
        if (!(flags & SND_SEQ_ONE_SHOT)) {
            for (i = 0; i < 16; i++) {
                if ((s32)sndState->seq[i].flags != 0 && sndState->seq[i].bank == found &&
                    !(sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT)) {
                    idx = i;
                    break;
                }
            }
        } else if ((flags & SND_SEQ_EXCLUSIVE) == SND_SEQ_EXCLUSIVE) {
            for (i = 0; i < 16; i++) {
                if ((s32)sndState->seq[i].flags != 0 && (sndState->seq[i].headerFlags & SND_SEQ_GROUP) == (flags & SND_SEQ_GROUP)) {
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
                if (sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) {
                    idx = i;
                    break;
                }
            }
        }

#ifndef __MWERKS__
        if (idx == 0x7F) {
            return; /* all 16 players are busy: the original writes far behind the array */
        }
#endif
        sndState->seq[idx].bank = found;
        sndState->seq[idx].tempo = 0x10000;
        sndState->seq[idx].cmd = cmd;
        sndState->seq[idx].wait = 0;
        sndState->seq[idx].headerFlags = seq_data[0];
        if (!(sndState->seq[idx].headerFlags & SND_SEQ_ONE_SHOT)) {
            sndState->seq[idx].flags = SND_SEQ_ACTIVE | SND_SEQ_SETS_VOLUME;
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
                sndState->seq[idx].flags ^= SND_SEQ_ACTIVE | SND_SEQ_SETS_VOLUME | SND_SEQ_FADES_IN;
                sndState->fadeInStep = 0;
            } else {
                sndState->seq[idx].vol = 0x7F0000;
                sndState->seq[idx].prevVol = 0x7F0000;
            }
        } else {
            sndState->seq[idx].flags = SND_SEQ_ACTIVE;
            sndState->seq[idx].order = SEQ_NO_ORDER;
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
                    if ((sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) != 0) {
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
            if ((sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) == 0) {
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
            if ((sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) != 0)
                sndState->seq[i].flags = 0;
        }
        break;
    case (s32)0xA0001100:
        for (i = 0; i < 16; i++) {
            if (bank == sndState->seq[i].bank) {
                if (keepUnflagged == 0) {
                    sndState->seq[i].flags = 0;
                } else if ((sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) != 0) {
                    sndState->seq[i].flags = 0;
                }
            }
        }
        break;
    case (s32)0xA0001200:
        if (keepUnflagged != 0) return;
        for (i = 0; i < 16; i++) {
            if (bank == sndState->seq[i].bank &&
                (sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) == 0)
                sndState->seq[i].flags = 0;
        }
        break;
    case (s32)0xA0001300:
        for (i = 0; i < 16; i++) {
            if (bank == sndState->seq[i].bank &&
                (sndState->seq[i].headerFlags & SND_SEQ_ONE_SHOT) != 0)
                sndState->seq[i].flags = 0;
        }
        break;
    }
}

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
        if (flags & SND_SEQ_FADES) {
            ((i)[sndState->seq]).vol += ((i)[sndState->seq]).volStep;
            if (((i)[sndState->seq]).vol < 0) {
                ((i)[sndState->seq]).vol = 0;
            } else if (((i)[sndState->seq]).vol > 0x7F0000) {
                ((i)[sndState->seq]).vol = 0x7F0000;
            }
        }
        if (((i)[sndState->seq]).flags & SND_SEQ_FADES) {
            ((i)[sndState->seq]).vol &= 0x7F0000;
            if (((i)[sndState->seq]).vol != ((i)[sndState->seq]).prevVol) {
                ((i)[sndState->seq]).prevVol = ((i)[sndState->seq]).vol;
                SndPushOutCommand((((i)[sndState->seq]).vol << 8) | 0xA01C0000 | ((i)[sndState->seq]).bank);
                if (((i)[sndState->seq]).vol == 0) {
                    SndPushOutCommand(((i)[sndState->seq]).bank | 0xA0000000 | 0x1200);
                    ((i)[sndState->seq]).flags = 0;
                } else if (((i)[sndState->seq]).vol == 0x7F0000) {
                    ((i)[sndState->seq]).flags &= (u8)~(SND_SEQ_FADES | SND_SEQ_FADES_OUT);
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
                    if (((i)[sndState->seq]).flags & (SND_SEQ_SETS_VOLUME | SND_SEQ_FADES_IN)) {
                        msg = 0xA01C0000;
                        if (((i)[sndState->seq]).flags & SND_SEQ_FADES_IN) {
                            ((i)[sndState->seq]).flags &= (u8)~(SND_SEQ_FADES | SND_SEQ_FADES_IN);
                        } else {
                            ((i)[sndState->seq]).flags &= (u8)~SND_SEQ_SETS_VOLUME;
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
            if (((i)[sndState->seq]).headerFlags & SND_SEQ_ONE_SHOT) {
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
