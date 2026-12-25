/* Built with -inline auto,deferred, like sasnd_ctrl.c: functions are in reverse source order, and callers inline
 * functions that come after them in .text (SndKillVoices inlines SndKillVoice). */
#include "dol/snd_message.h"
#include "sasnd/sasnd_modes.h"
#include "dol/mix.h"
#include "msl/stdlib.h"
#include "dolphin/ax.h"
#include "msl/float_limits.h"
#include "sasnd/sasnd.h"
#include "ppc_intrinsics.h"


#define NAN MSL_FLOAT_NAN
#define INFINITY MSL_FLOAT_HUGE
static inline double sqrt(double x) {
    if (x > 0.0) {
        double guess = PPC_FRSQRTE(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}

static const s16 snd_layer_fader_table[16] = {
    -900, -420, -390, -360, -330, -300, -270, -240, -210, -180, -150, -120, -90, -60, -30, 0
};
static const u8 snd_stereo_left_levels[32] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xEF, 0xDF, 0xCF, 0xBF, 0xAF, 0x9F, 0x8F, 0x7F, 0x6F, 0x5F, 0x4F, 0x3F, 0x2F, 0x1F, 0x0F, 0x00
};
static const u8 snd_stereo_right_levels[32] = {
    0x0F, 0x1F, 0x2F, 0x3F, 0x4F, 0x5F, 0x6F, 0x7F, 0x8F, 0x9F, 0xAF, 0xBF, 0xCF, 0xDF, 0xEF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00
};
/* Curve of the 128 pan positions. 1.30 has it after the volume curve. */
#define PAN_CURVE \
    { \
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, \
        0x01, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x07, 0x08, 0x09, \
        0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x13, 0x14, 0x15, 0x17, 0x18, 0x1A, 0x1C, 0x1D, \
        0x1F, 0x21, 0x23, 0x25, 0x27, 0x29, 0x2B, 0x2E, 0x30, 0x32, 0x34, 0x36, 0x38, 0x3A, 0x3C, 0x3E, \
        0x40, 0x42, 0x44, 0x46, 0x48, 0x4A, 0x4C, 0x4E, 0x50, 0x52, 0x54, 0x57, 0x59, 0x5B, 0x5D, 0x5E, \
        0x60, 0x62, 0x64, 0x65, 0x67, 0x68, 0x6A, 0x6B, 0x6C, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, \
        0x75, 0x76, 0x77, 0x77, 0x78, 0x79, 0x79, 0x7A, 0x7B, 0x7B, 0x7C, 0x7C, 0x7C, 0x7D, 0x7D, 0x7D, \
        0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F \
    }

#if VERSION != VERSION_PAL
static const u8 snd_pan_curve[128] = PAN_CURVE;
#endif
static const u8 snd_mix_value_curve[128] = {
    0x00, 0x0B, 0x0F, 0x13, 0x16, 0x19, 0x1B, 0x1D, 0x1F, 0x21, 0x23, 0x25, 0x27, 0x28, 0x2A, 0x2B,
    0x2D, 0x2E, 0x2F, 0x31, 0x32, 0x33, 0x34, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E,
    0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x49, 0x4A, 0x4B, 0x4C, 0x4D,
    0x4E, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x52, 0x53, 0x54, 0x55, 0x55, 0x56, 0x57, 0x58, 0x58, 0x59,
    0x5A, 0x5A, 0x5B, 0x5C, 0x5C, 0x5D, 0x5E, 0x5E, 0x5F, 0x60, 0x60, 0x61, 0x62, 0x62, 0x63, 0x64,
    0x64, 0x65, 0x66, 0x66, 0x67, 0x67, 0x68, 0x69, 0x69, 0x6A, 0x6A, 0x6B, 0x6C, 0x6C, 0x6D, 0x6D,
    0x6E, 0x6E, 0x6F, 0x70, 0x70, 0x71, 0x71, 0x72, 0x72, 0x73, 0x74, 0x74, 0x75, 0x75, 0x76, 0x76,
    0x77, 0x77, 0x78, 0x78, 0x79, 0x79, 0x7A, 0x7A, 0x7B, 0x7B, 0x7C, 0x7C, 0x7D, 0x7D, 0x7E, 0x7F
};
#if VERSION == VERSION_PAL
static const u8 snd_pan_curve[128] = PAN_CURVE;
#endif

extern void SndDetachTrackVoice(u32);
extern void SndUpdateBankSlots(u16 event, u8 channel);
extern void SndExecSeqCommand(u32 cmd);
extern void SndUpdateAllSlots(u16 event);
s16 SndCalcSlotVolume(SndLayer *layer, SndNote *info, u8 slot, u8 count, f32 *out_db, s16 *out_level);
void SndCalcStereoVolumes(s16 pan, f32 db, s16 level, s16 *left, s16 *right);
s32 SndCheckExclusiveGroup(SndNote *note);
void SndKillVoices(u32 event);
#if VERSION == VERSION_PAL
void SndExecModeCommand(void);
void SndExecSystemCommand(void);
#endif
void SndReleaseVoice(u32 index);
void SndKillVoice(u32 voiceIndex);

extern s32 SndCalcPitchBend(u8, u8, u8);
extern s32 SndAllocVoice(u8);
extern f64 log10(f64);
#if VERSION == VERSION_PAL
extern void AXSetVoiceLpf(void *, SndLpf *);
#endif

extern void SndUpdateMatchingVoices(u16, u32);
extern void SndExecPartEvent(u32);
extern void SndReleaseAllTracks(void);
extern void SndUpdateTargetVoices(u16);
extern void SndForwardSeqCommand(void);
extern void SndSetBankParam(u16, u16);
extern void SndUpdateTargetSlots(u16);
extern void SndSelectList(u32);
extern void SndReloadDefaultList(void);
extern void SndSetFx(u8, u8);
#if VERSION == VERSION_PAL
extern void SndExecTrackCommand(void);
extern void SndExecFxCommand(void);
#else
extern void SndExecTrackCommand(void);
#endif
extern void SndSetSlotProgram(u8, u8);

/* Pitch depth in cents (at most 1200) and volume depth (at most 120) of a note, scaled by the modulation wheel. */
static inline s32 PitchModDepth(SndLayer *layer, SndNote *note, u8 slot) {
    s8 v;
    s32 t;

    v = layer->pitchModRange;
    if (v > 0) {
        t = (v + 1) * 1200;
        t >>= 7;
        t *= sndState->slot[slot].modulation;
        t >>= 7;
        t += note->pitchModDepth;
        if (t > 1200) {
            t = 1200;
        }
    } else if (v < 0) {
        t = PPC_FABS(v);
        t *= 1200;
        t >>= 7;
        t *= sndState->slot[slot].modulation;
        t >>= 7;
        t = note->pitchModDepth - t;
        if (t < 0) {
            t = 0;
        }
    } else {
        t = note->pitchModDepth;
    }
    return t;
}

static inline s32 VolModDepth(SndLayer *layer, SndNote *note, u8 slot) {
    s8 v;
    s32 t;

    v = layer->volModRange;
    if (v > 0) {
        t = (v + 1) * 120;
        t >>= 7;
        t *= sndState->slot[slot].modulation;
        t >>= 7;
        t = note->volModDepth + t;
        if (t > 120) {
            t = 120;
        }
    } else if (v < 0) {
        t = PPC_FABS(v);
        t *= 120;
        t >>= 7;
        t *= sndState->slot[slot].modulation;
        t >>= 7;
        t = note->volModDepth - t;
        if (t < 0) {
            t = 0;
        }
    } else {
        t = note->volModDepth;
    }
    return t;
}

static inline s16 Pitch(u8 slot, u8 *program, u8 key, SndLayer *layer, s16 *rnd, SndNote *note) {
    s32 fine;
    s32 coarse;
    s32 detune;

    coarse = program[0] != 0 ? 0 : key - 60;
    coarse += note->coarse + sndState->slot[slot].coarse;
    fine = note->fine + sndState->slot[slot].fine;
    if (note->pitchRandom != 0) {
        fine += *rnd;
    } else {
        *rnd = 0;
    }
    detune = SndCalcPitchBend(slot, layer->bendUp, layer->bendDown);
    fine += (detune >> 2) & 0x3F;
    coarse += detune >> 8;
    return 100.0 * coarse + 1.5625 * fine;
}

/* The articulators of the aux sends hold 16.16 levels; only 1.30 scales the level. */
#if VERSION == VERSION_PAL
#define SEND_LEVEL(level) ((level) << 16)
#else
#define SEND_LEVEL(level) (level)
#endif

#define LEVEL(dst, v)                                                    \
    if ((v) != 0) {                                                      \
        dst = (10.0 * (20.0 * log10(v / 127.0f)));     \
    } else {                                                             \
        dst = -904;                                                      \
    }

#if VERSION == VERSION_PAL
/* Leaves Pro Logic II: its four-channel reverb cannot run in the other modes. */
static inline void StopDpl2Reverb(void) {
    if (AXGetMode() == AX_MODE_DPL2 && sndState->auxAFxType == SND_FX_REVERB_HI_DPL2) {
        SndSetFx(0, 127);
    }
}

/* Sets whether the voices of a part of a bank are silenced when their volume is 0. */
static inline void SetPartCulling(u32 bank, u32 part, u8 value) {
    u8 i;

    for (i = 0; i < 4; i++) {
        u8 index = sndState->slotMap[bank][part][i];
        if (index != 0xff) sndState->slot[index].cullWhenSilent = value;
    }
}
#endif

/* 1.30 no longer checks that the current bank is loaded. */
#if VERSION == VERSION_PAL
#define HAS_BANK(bank) 1
#else
#define HAS_BANK(bank) ((bank) != NULL)
#endif

static inline SndWave *GetBankWave(u16 sample) {
    SndBank *bank = sndState->bankState[sndState->curBank].bank;
    SndWave *w = (SndWave *)(bank->waveOffset + (uintptr_t)bank + 4);
    u32 i;

    for (i = 0; i < sample - 0x100; i++) {
        w++;
    }
    return w;
}

/* 1.30 lets a note choose its voice's resampling filter. */
#if VERSION == VERSION_PAL
#define SRC_TYPE(note) (note->srcType)
#else
#define SRC_TYPE(note) 1
#endif

#if VERSION != VERSION_PAL
void SndExecCommand(u32 message) {
    u32 bankIndex;
    u32 value;
    s32 event;
    u32 status;
    u32 command;
    status = (message >> 24);
    command = message & 0xff700000;
    event = (message >> 16) & 0x7f;
    sndState->command = message;
    value = (message >> 8) & 0xff;
    bankIndex = message & 0xf;
    if (status >= 0x80) {
        switch (status & 0xf0) {
        case 0x80:
            SndUpdateMatchingVoices(0x8000, 0x0f7f00ff);
            break;
        case 0x90:
            if (value != 0) {
                SndExecPartEvent(0x9000);
            } else {
                SndUpdateMatchingVoices(0x8000, 0x0f7f00ff);
            }
            break;
        case 0xa0:
            switch (status & 0xf) {
            case 0:
                switch (event) {
                case 0:
                    switch (value) {
                    case 1:
                        SndKillVoices(SND_STOP_ALL);
                        SndReleaseAllTracks();
                        break;
                    case 2:
                        SndKillVoices(SND_STOP_NOTES);
                        break;
                    case 3:
                        SndKillVoices(SND_STOP_SOUNDS);
                        break;
                    case 4:
                        SndReleaseAllTracks();
                        break;
                    case 8:
                        sndState->stereo = 1;
                        sndState->outputMode = SND_OUTPUT_STEREO;
                        if (AXGetMode() != AX_MODE_STEREO) AXSetMode(AX_MODE_STEREO);
                        if (MIXGetSoundMode() != MIX_SOUND_MODE_STEREO) MIXSetSoundMode(MIX_SOUND_MODE_STEREO);
                        break;
                    case 9:
                        sndState->stereo = 0;
                        sndState->outputMode = SND_OUTPUT_MONO;
                        if (AXGetMode() != AX_MODE_STEREO) AXSetMode(AX_MODE_STEREO);
                        if (MIXGetSoundMode() != MIX_SOUND_MODE_STEREO) MIXSetSoundMode(MIX_SOUND_MODE_STEREO);
                        break;
                    case 0x11:
                        SndKillVoices(SND_STOP_ALL_OF_BANK);
                        break;
                    case 0x12:
                        SndKillVoices(SND_STOP_NOTES_OF_BANK);
                        break;
                    case 0x13:
                        SndKillVoices(SND_STOP_SOUNDS_OF_BANK);
                        break;
                    case 0x18:
                    case 0x19:
                        if (!(message & 0x40)) SndExecSeqCommand(message);
                        break;
                    case 0x28:
                        sndState->stereo = 1;
                        sndState->outputMode = SND_OUTPUT_SURROUND;
                        if (AXGetMode() != AX_MODE_SURROUND) AXSetMode(AX_MODE_SURROUND);
                        if (MIXGetSoundMode() != MIX_SOUND_MODE_SURROUND) MIXSetSoundMode(MIX_SOUND_MODE_SURROUND);
                        break;
                    case 0x29:
                        sndState->stereo = 1;
                        sndState->outputMode = SND_OUTPUT_DPL2;
                        if (AXGetMode() != AX_MODE_DPL2) AXSetMode(AX_MODE_DPL2);
                        if (MIXGetSoundMode() != MIX_SOUND_MODE_DPL2) MIXSetSoundMode(MIX_SOUND_MODE_DPL2);
                        break;
                    }
                    break;
                case 1:
                    sndState->masterVolume = value;
                    SndUpdateMatchingVoices(0xa001, 0);
                    break;
                case 2:
                    SndUpdateTargetVoices(0xa002);
                    if (!(message & 0x40)) SndExecSeqCommand(message);
                    break;
                case 3:
                    SndForwardSeqCommand();
                    break;
                case 4:
                case 5:
                case 0x10:
                case 0x11:
                    {
                        u32 id = event + 0xa000;
                        SndSetBankParam(id, 0xa004);
                        SndUpdateTargetSlots(0xa004);
                        SndUpdateTargetVoices((u16)id);
                    }
                    break;
                case 7:
                    SndUpdateTargetSlots(0xa007);
                    SndUpdateTargetVoices(0xa007);
                    break;
                case 9:
                    SndForwardSeqCommand();
                    break;
                case 10:
                    SndForwardSeqCommand();
                    break;
                case 0x19:
                    SndSelectList(0);
                    break;
                case 0x1c:
                    sndState->mix[(u8)bankIndex].bankVolume = snd_mix_value_curve[value];
                    SndUpdateMatchingVoices(0xa01c, 0xf);
                    break;
                case 0x24:
                    {
                        void (*callback)(u32, u32) = sndState->commandCallback;
                        if (callback != 0) callback(bankIndex, value);
                    }
                    break;
                case 0x28:
                case 0x29:
                    {
                        u8 i;
                        for (i = 0; i < 4; i++) {
                            u8 index = sndState->slotMap[(u8)bankIndex][(u8)value][i];
                            if (index != 0xff) sndState->slot[index].cullWhenSilent = 0x29 - event;
                        }
                    }
                    break;
                case 0x30:
                    sndState->budget = value;
                    break;
                case 0x31:
                    sndState->masterLevel = sndState->pendingMasterLevel;
                    SndUpdateMatchingVoices(0xa001, 0);
                    break;
                case 0x34:
                    SndSetBankParam(0xa034, 0xa034);
                    SndUpdateTargetVoices(0xa034);
                    break;
                case 0x37:
                    SndReloadDefaultList();
                    break;
                case 0x38:
                    SndSelectList(1);
                    break;
                case 0x40:
                    SndSetBankParam(0xa040, 0xa034);
                    SndUpdateTargetVoices(0xa040);
                    break;
                }
                break;
            case 4:
                switch (command) {
                case (s32)SND_FX_START:
                    SndSetFx(sndState->fxBankId, value);
                    break;
                case (s32)SND_FX_BANK:
                    sndState->fxBankId = value;
                    break;
                }
                break;
            case 5:
            case 6:
            case 7:
                SndExecTrackCommand();
                break;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                SndForwardSeqCommand();
                break;
            }
            break;
        case 0xb0:
            switch (event) {
            case 0:
                SndExecPartEvent(0xb000);
                break;
            case 1:
            case 2:
                {
                    u32 id = event + 0xb000;
                    SndExecPartEvent((u16)id);
                    SndUpdateMatchingVoices(id, 0x0f00000f);
                }
                break;
            case 7:
                SndExecPartEvent(0xb007);
                SndUpdateMatchingVoices(0xb007, 0x0f00000f);
                break;
            case 10:
                SndExecPartEvent(0xb00a);
                SndUpdateMatchingVoices(0xb00a, 0x0f00000f);
                break;
            case 11:
                break;
            case 13:
                SndExecPartEvent(0xb00d);
                SndUpdateMatchingVoices(0xb00d, 0x0f00000f);
                break;
            case 14:
                SndExecPartEvent(0xb00e);
                SndUpdateMatchingVoices(0xb00d, 0x0f00000f);
                break;
            case 0x27:
                SndExecPartEvent(0xb007);
                break;
            case 0x2a:
                SndExecPartEvent(0xb00a);
                break;
            case 0x2b:
                break;
            case 0x2d:
                SndExecPartEvent(0xb00d);
                break;
            case 0x2e:
                SndExecPartEvent(0xb00e);
                break;
            case 0x40:
                SndExecPartEvent(0xb040);
                SndUpdateMatchingVoices(0xb040, 0x0f00000f);
                break;
            case 0x41:
                break;
            case 0x78:
                SndUpdateMatchingVoices(0xb078, 0xf);
                break;
            }
            break;
        case 0xc0:
            {
                u8 scan;
                u32 bank;
                u32 bankOffset;
                u32 sub;
                u8 *data;
                u32 word;
                SndState *obj;
                u32 indexOffset;
                u8 i;
                u8 *table;
                s32 index;
                word = (obj = sndState)->command;
                bank = word & 0xf;
                bankOffset = bank << 6;
                {
                    data = (u8 *)obj->bankState[bank].bank;
                    index = obj->slotMap[0][0][bankOffset + (sub = (word >> 22) & 0x3c)];
                }
                if (index != 0xff) {
                    indexOffset = (u8)index * sizeof(SndSlot);
                    if (!(obj->slot[(u8)index].flags & SND_SLOT_COMMON_PROGRAM)) {
                    scan = 0;
                    table = data + *(u32 *)(data + 0x1c);
                    for (data = table; scan <= (&obj->slot[0].partAndProgram[1])[indexOffset]; scan++) {
                        data += 2;
                    }
                    if ((*(u16 *)(table + *(u16 *)data) >> 8) >= ((word >> 16) & 0x7f)) {
                        SndExecPartEvent(0xc000);
                        for (i = 0; i < 4; i++) {
                            s32 n = (sndState->slotMap[0][0] + i)[bankOffset + sub];
                            if (n != 0xff) SndSetSlotProgram(bank, n);
                        }
                    }
                    }
                }
            }
            break;
        case 0xe0:
            SndExecPartEvent(0xe000);
            SndUpdateMatchingVoices(0xe000, 0x0f00000f);
            break;
        }
    }
}
#endif

#if VERSION == VERSION_PAL
/* Commands 0xB0: controllers. */
void SndExecControlChange(void) {
    s32 event = (sndState->command >> 16) & 0x7F;
    u32 id;

    switch (event) {
    case 0:
        SndExecPartEvent(0xb000);
        break;
    case 1:
        SndExecPartEvent(0xb001);
        SndUpdateMatchingVoices(0xb001, 0x0f00000f);
        break;
    case 2:
        SndExecPartEvent(0xb002);
        SndUpdateMatchingVoices(0xb002, 0x0f00000f);
        break;
    case 7:
    case 10:
    case 11:
        id = event + 0xb000;
        SndExecPartEvent((u16)id);
        SndUpdateMatchingVoices(id, 0x0f00000f);
        break;
    case 13:
        SndExecPartEvent(0xb00d);
        SndUpdateMatchingVoices(0xb00d, 0x0f00000f);
        break;
    case 14:
        SndExecPartEvent(0xb00e);
        SndUpdateMatchingVoices(0xb00d, 0x0f00000f);
        break;
    case 0x27:
    case 0x2a:
    case 0x2b:
        SndExecPartEvent((u16)(event - 0x20 + 0xb000));
        break;
    case 0x2d:
        SndExecPartEvent(0xb00d);
        break;
    case 0x2e:
        SndExecPartEvent(0xb00e);
        break;
    case 0x40:
        SndExecPartEvent(0xb040);
        SndUpdateMatchingVoices(0xb040, 0x0f00000f);
        break;
    case 0x41:
        break;
    case 0x78:
        SndUpdateMatchingVoices(0xb078, 0xf);
        break;
    }
}

/* Commands 0xC0: program change. */
void SndExecProgramChange(void) {
    u8 bankIndex = sndState->command & 0xF;
    u32 part = (sndState->command >> 24) & 0xF;
    SndBank *bank = sndState->bankState[bankIndex].bank;
    s32 index = sndState->slotMap[bankIndex][part][0];
    u8 *table;
    u8 i;
    u16 *offset;

    if (index != 0xff) {
        if (!(sndState->slot[(u8)index].flags & SND_SLOT_COMMON_PROGRAM)) {
            table = (u8 *)bank + bank->programOffset;
            offset = (u16 *)table;
            for (i = 0; i <= sndState->slot[(u8)index].partAndProgram[1]; i++) {
                offset++;
            }
            if ((*(u16 *)(table + *offset) >> 8) >= ((sndState->command >> 16) & 0x7F)) {
                SndExecPartEvent(0xc000);
                for (i = 0; i < 4; i++) {
                    index = sndState->slotMap[bankIndex][part][i];
                    if (index != 0xff) SndSetSlotProgram(bankIndex, index);
                }
            }
        }
    }
}

/* Commands 0xE0: pitch bend. */
void SndExecPitchBend(void) {
    SndExecPartEvent(0xe000);
    SndUpdateMatchingVoices(0xe000, 0x0f00000f);
}

/* Commands 0x80: note off. */
void SndExecNoteOff(void) {
    SndUpdateMatchingVoices(0x8000, 0x0f7f00ff);
}

/* Commands 0x90: note on; velocity 0 is a note off. */
void SndExecNoteOn(void) {
    if (!(sndState->command & 0xFF00)) {
        SndUpdateMatchingVoices(0x8000, 0x0f7f00ff);
    } else {
        SndExecPartEvent(0x9000);
    }
}

/* 1.30 gives each kind of event its own handler, called through the table in the core file. */

/* Commands 0xA0: controls, by the group in the low bits of the status. */
void SndExecDriverCommand(void) {
    switch ((sndState->command >> 24) & 0xF) {
    case 0:
        SndExecSystemCommand();
        break;
    case 4:
        SndExecFxCommand();
        break;
    case 5:
    case 6:
    case 7:
        SndExecTrackCommand();
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        SndForwardSeqCommand();
        break;
    }
}
#endif

void SndKillVoice(u32 voiceIndex) {
    if (sndState->voice[voiceIndex].type != SND_VOICE_FREE) {
        AXSetVoiceState(sndState->voice[voiceIndex].obj,
                    0);
        MIXReleaseChannel(sndState->voice[voiceIndex].obj);
        AXFreeVoice(sndState->voice[voiceIndex].obj);
        sndState->voice[voiceIndex].obj = 0;
        if (sndState->voice[voiceIndex].type == SND_VOICE_TRACK) {
            SndDetachTrackVoice(voiceIndex);
        } else {
            AXARTRemoveSound(&sndState->voice[voiceIndex].sound);
        }
        sndState->voice[voiceIndex].type = SND_VOICE_FREE;
        sndState->voice[voiceIndex].startCommand = 0;
        sndState->voice[voiceIndex].playState = SND_PLAY_STOPPED;
        if (sndState->voice[voiceIndex].link0 == voiceIndex) {
            sndState->voice[voiceIndex].link0 = 0xFF;
        } else {
            if (sndState->voice[voiceIndex].link1 == voiceIndex) {
                sndState->voice[voiceIndex].link1 = 0xFF;
            }
        }
    }
}

void SndReleaseVoice(u32 index) {
    s16 value;

    if (sndState->voice[index].type != SND_VOICE_FREE) {
        sndState->voice[index].playState = SND_PLAY_RELEASING;
        if (sndState->voice[index].type == SND_VOICE_TRACK) {
            sndState->voice[index].step = -960 / sndState->voice[index].releaseCountOrStage;
            if (sndState->voice[index].step == 0) {
                sndState->voice[index].step = -1;
            }
        } else {
            value = sndState->voice[index].note->releaseRate;
            if (value != 0) {
                sndState->voice[index].envArt.delta = value << 16;
            } else {
                sndState->voice[index].envArt.delta = -960 << 16;
            }
            sndState->voice[index].envArt.target = -960 << 16;
            sndState->voice[index].releaseCountOrStage = 2;
        }
        if (sndState->voice[index].prio >= 2 && !(sndState->voice[index].prio & 0x80)) {
            sndState->voice[index].prio--;
            AXSetVoicePriority(sndState->voice[index].obj, sndState->voice[index].prio);
        }
    }
}

void SndStartLayerVoice(u16 *layerOffset, u8 slotIndex) {
    SndWave local_wave;
    AXPBADPCM adpcm;
    AXPBADDR params;
    AXPBADDR params2;
    AXPBADPCMLOOP adpcm_loop;
    s32 volModDepth;
    u8 bps;
    SndWave *wave;
    SndNote *note = NULL;
    f32 db;
    s16 level;
    u32 surroundPan;
    s16 fader;
    u32 ok = 1;
    s32 auxASend;
    s32 voice = -1;
    s32 pitch;
    s32 vol;
    u8 pan;
    s32 fine;
    s32 auxBSend;
    u8 prio;
    s32 mode;
    u8 enable;
    s32 coarse;
    u8 range;
    s32 detune;
    s32 cents;
    u8 vflags;
    u8 *program;
    u32 n;
    u32 i;
    s32 j;
    s32 k;
    u8 p;
    u8 vel;
    s16 left;
    s16 right;
    u32 fx;
    u32 loop_end;
    u32 base;
    u32 loop_start;
    u32 start;
    u32 cur;
    s16 rnd;
    s32 pitchModDepth;
    s32 voice2;
    u32 key;
    SndLayer *layer;

    if (*layerOffset == 0) {
        return;
    }
    program = sndState->slot[slotIndex].program;
    if (program == NULL) {
        return;
    }
    mode = program[0];
    layer = (SndLayer *)(program + *layerOffset);
    vel = (sndState->command >> 8) & 0xFF;
    key = (sndState->command >> 16) & 0xFF;
    if (mode == 0) {
        if (vel >= layer->lo && vel <= layer->hi) {
            note = (SndNote *)&layer->min;
            for (i = 0; i < layer->count; i++) {
                if (note->key >= key) {
                    break;
                }
                note++;
            }
        }
    } else if ((u32)mode == 1) {
        if ((s32)key <= layer->max) {
            s32 d = key - layer->min;
            if (d >= 0) {
                s32 o = layer->offs[d];
                if (o != 0) {
                    note = (SndNote *)((u8 *)layer + o);
                }
            }
        }
    } else {
        n = (((sndState->command >> 4) & 0xF) << 7) | key;
        if ((s32)n <= layer->count) {
            note = &((SndNote *)&layer->min)[n];
        }
    }
    if (note != NULL && mode != 0) {
        if (vel >= layer->lo) {
            if (vel <= layer->hi) {
                if (SndCheckExclusiveGroup(note) != 0) {
                    note = NULL;
                }
            } else {
                note = NULL;
            }
        } else {
            note = NULL;
        }
    }
    if (note == NULL) {
        return;
    }

    enable = 1;
    if (sndState->slot[slotIndex].cullWhenSilent != 0) {
        if (sndState->masterVolume == 0) {
            enable = 0;
        }
        if (sndState->slot[slotIndex].mixVolume == 0) {
            enable = 0;
        }
        if (sndState->slot[slotIndex].volume == 0) {
            enable = 0;
        }
    }
    if (enable == 0) {
        return;
    }
    if (note->sample == 0) {
        return;
    }
    if (sndState->slot[slotIndex].flags & SND_SLOT_OWN_LEVEL) {
        if (note->prio == 10) {
            prio = 11;
        } else {
            prio = note->prio + 11;
        }
    } else {
        prio = note->prio + 11;
    }

    coarse = program[0] != 0 ? 0 : key - 60;
    coarse += note->coarse + sndState->slot[slotIndex].coarse;
    fine = note->fine + sndState->slot[slotIndex].fine;
    range = note->pitchRandom;
    if (range != 0) {
        rnd = (s32)rand() % (range * 2) - range;
        fine += rnd;
    } else {
        rnd = 0;
    }
    detune = SndCalcPitchBend(slotIndex, layer->bendUp, layer->bendDown);
    fine += (detune >> 2) & 0x3F;
    coarse += detune >> 8;
    cents = 100.0 * coarse + 1.5625 * fine;
    pitch = cents << 16;
    if (pitch > 2400 << 16) {
        sndState->rejectedCommand = sndState->command;
    } else {
        voice = SndAllocVoice(prio);
    }
    if (voice == -1) {
        return;
    }

    if (sndState->slot[slotIndex].flags & SND_SLOT_OWN_LEVEL) {
        sndState->voice[voice].type = SND_VOICE_NOTE_OWN_LEVEL;
    } else {
        sndState->voice[voice].type = SND_VOICE_NOTE;
    }
    sndState->voice[voice].startCommand = sndState->command;
    sndState->voice[voice].slot = slotIndex;
    sndState->voice[voice].note = note;
    sndState->voice[voice].layer = layer;
    sndState->voice[voice].rnd = rnd;
    vflags = SND_VOICE_IN_USE;
    if (sndState->slot[slotIndex].flags & SND_SLOT_OWN_LEVEL) {
        vflags |= SND_VOICE_HAS_OWN_LEVEL;
    }
    if (note->flags & 0x80) {
        vflags |= SND_VOICE_IGNORES_KEY_OFF;
    }
    sndState->voice[voice].flags = vflags;
    if (sndState->slot[slotIndex].sustain != 0) {
        sndState->voice[voice].flags |= SND_VOICE_SUSTAINED;
    }
    sndState->voice[voice].exclusiveGroup = note->exclusiveGroup;
    if (sndState->slot[slotIndex].flags & SND_SLOT_OWN_LEVEL) {
        if (note->prio == 10) {
            sndState->voice[voice].prio = 0x8B;
        } else {
            sndState->voice[voice].prio = prio;
        }
    } else {
        sndState->voice[voice].prio = prio;
    }
    sndState->voice[voice].exclusiveMode = note->exclusiveMode & 0xCF;
    sndState->voice[voice].releaseCountOrStage = 0;

    if (note->sample >= 0x100) {
        wave = GetBankWave(note->sample);
    } else {
        n = note->sample;
        local_wave.rate = 44100;
        local_wave.stereo = 0;
        local_wave.format = 4;
        local_wave.loop_start = 0;
        if (n <= 42) {
            local_wave.offset2 = 200;
            local_wave.loop_end = VERSION_SELECT(99, 100, 99);
            local_wave.offset = (n - 1) * 200;
        } else if (n <= 84) {
            local_wave.offset2 = 400;
            local_wave.loop_end = VERSION_SELECT(199, 200, 199);
            local_wave.offset = (n - 43) * 200;
        } else {
            local_wave.offset2 = 100;
            local_wave.loop_end = VERSION_SELECT(49, 50, 49);
            local_wave.offset = (n - 85) * 100;
        }
        wave = &local_wave;
    }

    AXARTInitSound(&sndState->voice[voice].sound, sndState->voice[voice].obj, 32000);
    vol = SndCalcSlotVolume(layer, note, slotIndex, vel, &db, &level);
    if (wave->stereo == 1) {
        pan = 4;
        p = note->pan;
        if (note->pan & 0x80) {
            p = sndState->slot[slotIndex].pan;
        }
        SndCalcStereoVolumes(snd_pan_curve[p], db, level, &left, &right);
        vol = left;
    } else {
        p = note->pan;
        if (note->pan & 0x80) {
            p = sndState->slot[slotIndex].pan;
        }
        pan = snd_pan_curve[p];
    }
    if (sndState->stereo == 0) {
        if (wave->stereo == 1) {
            pan = 0x40;
            vol = (s16)(0.75f * (left + right) + vol);
        } else {
            left = -20.0 * log10(sqrt((f32)((127 - pan) / 127)));
            right = 20.0 * log10(sqrt((f32)(pan / 127)));
            pan = 0x40;
            vol = (s16)(0.75f * (left + right) + vol);
        }
    }

    if (note->fader & 0x80) {
        fader = snd_layer_fader_table[sndState->slot[slotIndex].fader];
    } else {
        fader = snd_layer_fader_table[note->fader];
    }

    p = program[0];
    if (note->useSlotSends != 0 || p == 0) {
        fx = sndState->slot[slotIndex].auxFlags;
        if (sndState->slot[slotIndex].auxA != 0) {
            auxASend = 10.0 * (20.0 * log10(sndState->slot[slotIndex].auxA / 127.0f));
        } else {
            auxASend = -904;
        }
        if (sndState->slot[slotIndex].auxB != 0) {
            auxBSend = 10.0 * (20.0 * log10(sndState->slot[slotIndex].auxB / 127.0f));
        } else {
            auxBSend = -904;
        }
    } else {
        fx = note->auxFlags;
        if (note->auxA != 0) {
            auxASend = 10.0 * (20.0 * log10(note->auxA / 127.0f));
        } else {
            auxASend = -904;
        }
        if (note->auxB != 0) {
            auxBSend = 10.0 * (20.0 * log10(note->auxB / 127.0f));
        } else {
            auxBSend = -904;
        }
    }

    p = note->surroundPan & 0x80 ? sndState->slot[slotIndex].surroundPan : note->surroundPan;
    surroundPan = snd_pan_curve[p];
    if ((wave->format & 3) == 0) {
        params.format = 10;
        bps = 2;
        adpcm.gain = 0x800;
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 2; k++) {
                adpcm.a[j][k] = 0;
            }
        }
        adpcm.pred_scale = 0;
        adpcm.yn1 = 0;
        adpcm.yn2 = 0;
    } else if ((wave->format & 3) == 1) {
        params.format = 25;
        bps = 1;
        adpcm.gain = 0x100;
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 2; k++) {
                adpcm.a[j][k] = 0;
            }
        }
        adpcm.pred_scale = 0;
        adpcm.yn1 = 0;
        adpcm.yn2 = 0;
    } else {
        params.format = 0;
        bps = 4;
        adpcm.gain = wave->gain;
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 2; k++) {
                adpcm.a[j][k] = wave->coef[j * 2 + k];
            }
        }
        adpcm.pred_scale = wave->ps;
        adpcm.yn1 = wave->yn1;
        adpcm.yn2 = wave->yn2;
    }

    if (note->sample >= 0x100) {
        base = wave->offset + sndState->bankState[sndState->curBank].base;
    } else {
        base = sndState->builtinWaveAddr + wave->offset;
    }
    if (bps != 4) {
        start = base / bps;
        cur = start;
    } else {
        start = base * 2;
        cur = start + 2;
    }
    if (wave->format & 4) {
        params.loopFlag = 1;
        if (bps != 4) {
            loop_start = start + wave->loop_start;
            loop_end = LOOP_END(start, wave);
            adpcm_loop.loop_pred_scale = 0;
            adpcm_loop.loop_yn1 = 0;
            adpcm_loop.loop_yn2 = 0;
        } else {
            loop_start = start + wave->loop_start;
            loop_end = start + wave->loop_end;
            adpcm_loop.loop_pred_scale = wave->loop_ps;
            adpcm_loop.loop_yn1 = wave->loop_yn1;
            adpcm_loop.loop_yn2 = wave->loop_yn2;
        }
        AXSetVoiceAdpcmLoop(sndState->voice[voice].obj, &adpcm_loop);
    } else {
        params.loopFlag = 0;
        if (bps != 4) {
            loop_start = sndState->silenceAddr / bps;
            loop_end = LOOP_END(start, wave);
        } else {
            loop_start = sndState->silenceAddr * 2 + 2;
            loop_end = start + wave->loop_end;
        }
    }
    params.loopAddressHi = loop_start >> 16;
    params.loopAddressLo = loop_start;
    params.endAddressHi = loop_end >> 16;
    params.endAddressLo = loop_end;
    params.currentAddressHi = cur >> 16;
    params.currentAddressLo = cur;
    AXSetVoiceAddr(sndState->voice[voice].obj, &params);
    AXSetVoiceAdpcm(sndState->voice[voice].obj, &adpcm);
    AXSetVoiceSrcType(sndState->voice[voice].obj, SRC_TYPE(note));
#if VERSION == VERSION_PAL
    AXSetVoiceLpf(sndState->voice[voice].obj, &note->lpf);
#endif
    AXARTInitArtPanning(&sndState->voice[voice].panArt);
    AXARTInitArtPitch(&sndState->voice[voice].pitchArt);
    AXARTInitArtVolume(&sndState->voice[voice].volArt);
    AXARTInitArtAuxAVolume(&sndState->voice[voice].auxAArt);
    AXARTInitArtAuxBVolume(&sndState->voice[voice].auxBArt);
    AXARTInitArtVolumeEnv(&sndState->voice[voice].envArt);
    AXARTInitArtPitchMod(&sndState->voice[voice].pitchModArt);
    AXARTInitArtVolumeMod(&sndState->voice[voice].volModArt);
    if (note->pitchLfoWave == 0) {
        AXARTInitLfo(&sndState->voice[voice].pitchModArt.lfo, AXARTSine, 0x40, note->pitchLfoRate);
    } else if (note->pitchLfoWave == 1) {
        AXARTInitLfo(&sndState->voice[voice].pitchModArt.lfo, AXARTSquare, 0x40, note->pitchLfoRate);
    } else if (note->pitchLfoWave == 2) {
        AXARTInitLfo(&sndState->voice[voice].pitchModArt.lfo, AXARTSaw, 0x40, note->pitchLfoRate);
    } else if (note->pitchLfoWave == 3) {
        AXARTInitLfo(&sndState->voice[voice].pitchModArt.lfo, AXARTReverseSaw, 0x40, note->pitchLfoRate);
    } else if (note->pitchLfoWave == 4) {
        AXARTInitLfo(&sndState->voice[voice].pitchModArt.lfo, AXARTTriangle, 0x40, note->pitchLfoRate);
    } else if (note->pitchLfoWave == 5) {
        AXARTInitLfo(&sndState->voice[voice].pitchModArt.lfo, AXARTNoise, 0x40, note->pitchLfoRate);
    }
    if (note->volLfoWave == 0) {
        AXARTInitLfo(&sndState->voice[voice].volModArt.lfo, AXARTSine, 0x40, note->volLfoRate);
    } else if (note->volLfoWave == 1) {
        AXARTInitLfo(&sndState->voice[voice].volModArt.lfo, AXARTSquare, 0x40, note->volLfoRate);
    } else if (note->volLfoWave == 2) {
        AXARTInitLfo(&sndState->voice[voice].volModArt.lfo, AXARTSaw, 0x40, note->volLfoRate);
    } else if (note->volLfoWave == 3) {
        AXARTInitLfo(&sndState->voice[voice].volModArt.lfo, AXARTReverseSaw, 0x40, note->volLfoRate);
    } else if (note->volLfoWave == 4) {
        AXARTInitLfo(&sndState->voice[voice].volModArt.lfo, AXARTTriangle, 0x40, note->volLfoRate);
    } else if (note->volLfoWave == 5) {
        AXARTInitLfo(&sndState->voice[voice].volModArt.lfo, AXARTNoise, 0x40, note->volLfoRate);
    }
    pitchModDepth = PitchModDepth(layer, note, slotIndex);
    pitchModDepth <<= 16;
    sndState->voice[voice].pitchModArt.cents = pitchModDepth;
    volModDepth = VolModDepth(layer, note, slotIndex);
    sndState->voice[voice].volModArt.attenuation = volModDepth << 16;
    sndState->voice[voice].vol = vol;
    sndState->voice[voice].volArt.attenuation = (vol - volModDepth) << 16;
    sndState->voice[voice].panArt.pan = pan;
    sndState->voice[voice].panArt.span = surroundPan;
    sndState->voice[voice].pitchArt.cents = pitch;
    sndState->voice[voice].auxAArt.attenuation = SEND_LEVEL(auxASend);
    sndState->voice[voice].auxBArt.attenuation = SEND_LEVEL(auxBSend);
    if (note->attackRate != 0) {
        sndState->voice[voice].envArt.delta = note->attackRate << 16;
        sndState->voice[voice].envArt.target = 0;
        sndState->voice[voice].envArt.attenuation = -960 << 16;
    } else {
        sndState->voice[voice].envArt.delta = 0;
        sndState->voice[voice].envArt.target = 0;
        sndState->voice[voice].envArt.attenuation = 0;
    }
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].pitchArt.art);
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].volArt.art);
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].auxAArt.art);
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].auxBArt.art);
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].envArt.art);
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].panArt.art);
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].pitchModArt.art);
    AXARTAddArticulator(&sndState->voice[voice].sound, &sndState->voice[voice].volModArt.art);
    AXARTAddSound(&sndState->voice[voice].sound);
    if (fx & 1) {
        MIXAuxAPreFader(sndState->voice[voice].obj);
    } else {
        MIXAuxAPostFader(sndState->voice[voice].obj);
    }
    if (fx & 2) {
        MIXAuxBPreFader(sndState->voice[voice].obj);
    } else {
        MIXAuxBPostFader(sndState->voice[voice].obj);
    }
    MIXSetFader(sndState->voice[voice].obj, (s32)fader);

    if (wave->stereo == 1) {
        voice2 = SndAllocVoice(prio);
        if (voice2 != -1) {
            sndState->voice[voice2].type = sndState->voice[voice].type;
            sndState->voice[voice2].startCommand = sndState->voice[voice].startCommand;
            sndState->voice[voice2].slot = sndState->voice[voice].slot;
            sndState->voice[voice2].note = sndState->voice[voice].note;
            sndState->voice[voice2].layer = sndState->voice[voice].layer;
            sndState->voice[voice2].flags = sndState->voice[voice].flags;
            sndState->voice[voice2].exclusiveGroup = sndState->voice[voice].exclusiveGroup;
            sndState->voice[voice2].prio = sndState->voice[voice].prio;
            sndState->voice[voice2].exclusiveMode = sndState->voice[voice].exclusiveMode;
            sndState->voice[voice2].releaseCountOrStage = sndState->voice[voice].releaseCountOrStage;
            sndState->voice[voice2].step = sndState->voice[voice].step;
            if (sndState->stereo != 0) {
                vol = right;
                pan = 0x7C;
            }
            AXARTInitSound(&sndState->voice[voice2].sound, sndState->voice[voice2].obj, 32000);
            if ((wave->format & 3) == 0) {
                params2.format = 10;
            } else if ((wave->format & 3) == 1) {
                params2.format = 25;
            } else {
                params2.format = 0;
            }
            start = wave->offset + sndState->bankState[sndState->curBank].base + wave->offset2;
            if (bps != 4) {
                start /= bps;
            } else {
                start *= 2;
            }
            if (wave->format & 4) {
                params2.loopFlag = 1;
                if (bps != 4) {
                    loop_start = start + wave->loop_start;
                    loop_end = LOOP_END(start, wave);
                } else {
                    loop_start = start + wave->loop_start;
                    loop_end = LOOP_END(start, wave);
                }
                AXSetVoiceAdpcmLoop(sndState->voice[voice2].obj, &adpcm_loop);
            } else {
                params2.loopFlag = 0;
                if (bps != 4) {
                    loop_start = sndState->silenceAddr / bps;
                    loop_end = LOOP_END(start, wave);
                } else {
                    loop_start = sndState->silenceAddr * 2;
                    loop_end = LOOP_END(start, wave);
                }
            }
            params2.loopAddressHi = loop_start >> 16;
            params2.loopAddressLo = loop_start;
            params2.endAddressHi = loop_end >> 16;
            params2.endAddressLo = loop_end;
            params2.currentAddressHi = start >> 16;
            params2.currentAddressLo = start;
            AXARTInitArtPanning(&sndState->voice[voice2].panArt);
            AXARTInitArtPitch(&sndState->voice[voice2].pitchArt);
            AXARTInitArtVolume(&sndState->voice[voice2].volArt);
            AXARTInitArtAuxAVolume(&sndState->voice[voice2].auxAArt);
            AXARTInitArtAuxBVolume(&sndState->voice[voice2].auxBArt);
            AXARTInitArtVolumeEnv(&sndState->voice[voice2].envArt);
            AXARTInitArtPitchMod(&sndState->voice[voice2].pitchModArt);
            AXARTInitArtVolumeMod(&sndState->voice[voice2].volModArt);
            if (note->pitchLfoWave == 0) {
                AXARTInitLfo(&sndState->voice[voice2].pitchModArt.lfo, AXARTSine, 0x40, note->pitchLfoRate);
            } else if (note->pitchLfoWave == 1) {
                AXARTInitLfo(&sndState->voice[voice2].pitchModArt.lfo, AXARTSquare, 0x40, note->pitchLfoRate);
            } else if (note->pitchLfoWave == 2) {
                AXARTInitLfo(&sndState->voice[voice2].pitchModArt.lfo, AXARTSaw, 0x40, note->pitchLfoRate);
            } else if (note->pitchLfoWave == 3) {
                AXARTInitLfo(&sndState->voice[voice2].pitchModArt.lfo, AXARTReverseSaw, 0x40, note->pitchLfoRate);
            } else if (note->pitchLfoWave == 4) {
                AXARTInitLfo(&sndState->voice[voice2].pitchModArt.lfo, AXARTTriangle, 0x40, note->pitchLfoRate);
            } else if (note->pitchLfoWave == 5) {
                AXARTInitLfo(&sndState->voice[voice2].pitchModArt.lfo, AXARTNoise, 0x40, note->pitchLfoRate);
            }
            if (note->volLfoWave == 0) {
                AXARTInitLfo(&sndState->voice[voice2].volModArt.lfo, AXARTSine, 0x40, note->volLfoRate);
            } else if (note->volLfoWave == 1) {
                AXARTInitLfo(&sndState->voice[voice2].volModArt.lfo, AXARTSquare, 0x40, note->volLfoRate);
            } else if (note->volLfoWave == 2) {
                AXARTInitLfo(&sndState->voice[voice2].volModArt.lfo, AXARTSaw, 0x40, note->volLfoRate);
            } else if (note->volLfoWave == 3) {
                AXARTInitLfo(&sndState->voice[voice2].volModArt.lfo, AXARTReverseSaw, 0x40, note->volLfoRate);
            } else if (note->volLfoWave == 4) {
                AXARTInitLfo(&sndState->voice[voice2].volModArt.lfo, AXARTTriangle, 0x40, note->volLfoRate);
            } else if (note->volLfoWave == 5) {
                AXARTInitLfo(&sndState->voice[voice2].volModArt.lfo, AXARTNoise, 0x40, note->volLfoRate);
            }
            sndState->voice[voice2].pitchModArt.cents = pitchModDepth;
            sndState->voice[voice2].volModArt.attenuation = volModDepth << 16;
            sndState->voice[voice2].vol = vol;
            sndState->voice[voice2].volArt.attenuation = (vol - volModDepth) << 16;
            sndState->voice[voice2].volArt.attenuation = vol << 16;
            sndState->voice[voice2].panArt.pan = pan;
            sndState->voice[voice2].panArt.span = surroundPan;
            sndState->voice[voice2].pitchArt.cents = pitch;
            sndState->voice[voice2].auxAArt.attenuation = SEND_LEVEL(auxASend);
            sndState->voice[voice2].auxBArt.attenuation = SEND_LEVEL(auxBSend);
            if (note->attackRate != 0) {
                sndState->voice[voice2].envArt.delta = note->attackRate << 16;
                sndState->voice[voice2].envArt.target = 0;
                sndState->voice[voice2].envArt.attenuation = -960 << 16;
            } else {
                sndState->voice[voice2].envArt.delta = 0;
                sndState->voice[voice2].envArt.target = 0;
                sndState->voice[voice2].envArt.attenuation = 0;
            }
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].pitchArt.art);
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].volArt.art);
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].auxAArt.art);
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].auxBArt.art);
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].envArt.art);
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].panArt.art);
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].pitchModArt.art);
            AXARTAddArticulator(&sndState->voice[voice2].sound, &sndState->voice[voice2].volModArt.art);
            AXARTAddSound(&sndState->voice[voice2].sound);
            if (fx & 1) {
                MIXAuxAPreFader(sndState->voice[voice2].obj);
            } else {
                MIXAuxAPostFader(sndState->voice[voice2].obj);
            }
            if (fx & 2) {
                MIXAuxBPreFader(sndState->voice[voice2].obj);
            } else {
                MIXAuxBPostFader(sndState->voice[voice2].obj);
            }
            MIXSetFader(sndState->voice[voice2].obj, (s32)fader);
#if VERSION == VERSION_PAL
            AXSetVoiceLpf(sndState->voice[voice2].obj, &note->lpf);
#endif
            AXSetVoiceAddr(sndState->voice[voice2].obj, &params2);
            AXSetVoiceAdpcm(sndState->voice[voice2].obj, &adpcm);
            AXSetVoiceSrcType(sndState->voice[voice2].obj, SRC_TYPE(note));
            AXSetVoiceState(sndState->voice[voice2].obj, 1);
            sndState->voice[voice2].playState = SND_PLAY_PLAYING;
            if (sndState->voice[voice2].prio >= 2 && !(sndState->voice[voice2].prio & 0x80)) {
                sndState->voice[voice2].prio--;
                AXSetVoicePriority(sndState->voice[voice2].obj, sndState->voice[voice2].prio);
            }
            sndState->voice[voice].link0 = voice;
            sndState->voice[voice].link1 = voice2;
            sndState->voice[voice2].link0 = voice;
            sndState->voice[voice2].link1 = voice2;
        } else {
            ok = 0;
        }
    }
#if VERSION == VERSION_PAL
    else {
        sndState->voice[voice].link0 = 0xFF;
        sndState->voice[voice].link1 = 0xFF;
    }
#endif

    if (ok) {
        AXSetVoiceState(sndState->voice[voice].obj, 1);
        sndState->voice[voice].playState = SND_PLAY_PLAYING;
        if (sndState->voice[voice].prio >= 2 && !(sndState->voice[voice].prio & 0x80)) {
            sndState->voice[voice].prio--;
            AXSetVoicePriority(sndState->voice[voice].obj, sndState->voice[voice].prio);
        }
    } else {
        SndKillVoice((u8)voice);
    }
}

void SndCalcStereoVolumes(s16 pan, f32 db, s16 level, s16 *left, s16 *right) {
    u8 idx;
    f32 a;
    f32 b;

    /* Older versions always take the entry below the pan's; 1.30 does so only right of the centre. */
#if VERSION == VERSION_PAL
    idx = pan / 4;
    if (idx > 15) {
        idx -= 1;
    }
#else
    idx = pan / 4 - 1;
#endif
    a = db + (f32)(20.0 * log10((f32)snd_stereo_left_levels[idx] / 255.0f));
    b = db + (f32)(20.0 * log10((f32)snd_stereo_right_levels[idx] / 255.0f));

    *left = (f32)level + 10.0f * a;
    *right = (f32)level + 10.0f * b;

    if (*left < -960) {
        *left = -960;
    }
    if (*right < -960) {
        *right = -960;
    }
}

s32 SndCheckExclusiveGroup(SndNote *note) {
    u32 i;
    s32 result = 0;
    u32 flags = note->exclusiveMode & 0x8F;
    /* Share the common return path used by all command branches. */
    if (flags == 0) goto end;
    if (flags == SND_EXCLUSIVE) {
        for (i = 0; i < 64; i++) {
            if ((sndState->voice[i].type == SND_VOICE_NOTE || sndState->voice[i].type == SND_VOICE_NOTE_OWN_LEVEL) &&
                sndState->voice[i].exclusiveMode == SND_EXCLUSIVE &&
                (sndState->voice[i].startCommand & 0x0F7F00FF) == (sndState->command & 0x0F7F00FF)) {
                SndReleaseVoice(i);
            }
        }
    } else if (flags & SND_EXCLUSIVE_SLOT_REPLACES) {
        for (i = 0; i < 64; i++) {
            if ((sndState->voice[i].type == SND_VOICE_NOTE || sndState->voice[i].type == SND_VOICE_NOTE_OWN_LEVEL) &&
                sndState->voice[i].exclusiveMode == (SND_EXCLUSIVE | SND_EXCLUSIVE_SLOT_REPLACES) &&
                (sndState->voice[i].startCommand & 0x0F00000F) == (sndState->command & 0x0F00000F) &&
                sndState->voice[i].exclusiveGroup == note->exclusiveGroup) {
                SndReleaseVoice(i);
            }
        }
    } else if (flags & SND_EXCLUSIVE_SLOT_REFUSED) {
        for (i = 0; i < 64; i++) {
            if ((sndState->voice[i].type == SND_VOICE_NOTE || sndState->voice[i].type == SND_VOICE_NOTE_OWN_LEVEL) &&
                sndState->voice[i].exclusiveMode == (SND_EXCLUSIVE | SND_EXCLUSIVE_SLOT_REFUSED) &&
                (sndState->voice[i].startCommand & 0x0F00000F) == (sndState->command & 0x0F00000F) &&
                sndState->voice[i].exclusiveGroup == note->exclusiveGroup) {
                result = 1;
                break;
            }
        }
    } else if (flags & SND_EXCLUSIVE_BANK_REPLACES) {
        for (i = 0; i < 64; i++) {
            if ((sndState->voice[i].type == SND_VOICE_NOTE || sndState->voice[i].type == SND_VOICE_NOTE_OWN_LEVEL) &&
                sndState->voice[i].exclusiveMode == (SND_EXCLUSIVE | SND_EXCLUSIVE_BANK_REPLACES) &&
                (sndState->voice[i].startCommand & 0x0F000000) == (sndState->command & 0x0F000000) &&
                sndState->voice[i].exclusiveGroup == note->exclusiveGroup) {
                SndReleaseVoice(i);
            }
        }
    } else if (flags & SND_EXCLUSIVE_BANK_REFUSED) {
        for (i = 0; i < 64; i++) {
            if ((sndState->voice[i].type == SND_VOICE_NOTE || sndState->voice[i].type == SND_VOICE_NOTE_OWN_LEVEL) &&
                sndState->voice[i].exclusiveMode == (SND_EXCLUSIVE | SND_EXCLUSIVE_BANK_REFUSED) &&
                (sndState->voice[i].startCommand & 0x0F000000) == (sndState->command & 0x0F000000) &&
                sndState->voice[i].exclusiveGroup == note->exclusiveGroup) {
                result = 1;
                break;
            }
        }
    }
end:
    return result;
}

s16 SndCalcSlotVolume(SndLayer *layer, SndNote *info, u8 slot, u8 velocity, f32 *out_db, s16 *out_level) {
    SndBank *bank;
    u8 i;
    u8 *p;
    u8 v;
    f32 level;
    s16 result;

    bank = sndState->bankState[sndState->curBank].bank;
    if (HAS_BANK(bank)) {
        /* the record address spelled as integers, as in SndCalcNoteLevel (sasnd_mix.c) */
        p = (u8 *)(bank->levelOffset + (uintptr_t)bank + layer->levelCurve * 0x80 + 4);
        for (i = 0; i < velocity; i++) {
            p++;
        }
        v = *p;
        if (v != 0) {
            level = 20.0 * log10(v / 255.0f);
        } else {
            level = -960.0f;
        }
        v = info->volume;
        if (v != 0) {
            level += (f32)(20.0 * log10(v / 255.0f));
        } else {
            level = -960.0f;
        }
        v = sndState->slot[slot].volume;
        if (v != 0) {
            level += (f32)(20.0 * log10(v / 127.0f));
        } else {
            level = -960.0f;
        }
        v = sndState->slot[slot].mixVolume;
        if (v != 0) {
            level += (f32)(20.0 * log10(v / 127.0f));
        } else {
            level = -960.0f;
        }
        if (sndState->slot[slot].flags & SND_SLOT_OWN_LEVEL) {
            result = sndState->flaggedSlotLevel[sndState->curBank];
        } else {
            v = sndState->mix[sndState->curBank].bankVolume;
            if (v != 0) {
                level += (f32)(20.0 * log10(v / 127.0f));
            } else {
                level = -960.0f;
            }
            result = sndState->unflaggedSlotLevel[sndState->curBank];
        }
        v = sndState->masterVolume;
        if (v != 0) {
            level += (f32)(20.0 * log10(v / 127.0f));
        } else {
            level = -960.0f;
        }
        result += sndState->masterLevel;
        *out_db = level;
        *out_level = result;
        result += (s16)(10.0f * level);
        if (result < -960) {
            result = -960;
        }
        return result;
    } else {
        *out_db = -960.0f;
        *out_level = -960;
        return -960;
    }
}

#if VERSION == VERSION_PAL
/* Commands 0xA0: the library's own controls. */
void SndExecSystemCommand(void) {
    switch ((sndState->command >> 16) & 0x7F) {
    case 0:
        SndExecModeCommand();
        break;
    case 1:
        sndState->masterVolume = (sndState->command >> 8) & 0x7F;
        SndUpdateMatchingVoices(0xa001, 0);
        break;
    case 2:
        SndUpdateTargetVoices(0xa002);
        if (!(sndState->command & 0x40)) SndExecSeqCommand(sndState->command);
        break;
    case 3:
        SndForwardSeqCommand();
        break;
    case 4:
        SndSetBankParam(0xa004, 0xa004);
        SndUpdateTargetSlots(0xa004);
        SndUpdateTargetVoices(0xa004);
        break;
    case 5:
        SndSetBankParam(0xa005, 0xa004);
        SndUpdateTargetSlots(0xa004);
        SndUpdateTargetVoices(0xa005);
        break;
    case 7:
        SndUpdateTargetSlots(0xa007);
        SndUpdateTargetVoices(0xa007);
        break;
    case 9:
        SndForwardSeqCommand();
        break;
    case 10:
        SndForwardSeqCommand();
        break;
    case 0x10:
        SndSetBankParam(0xa010, 0xa004);
        SndUpdateTargetSlots(0xa004);
        SndUpdateTargetVoices(0xa010);
        break;
    case 0x11:
        SndSetBankParam(0xa011, 0xa004);
        SndUpdateTargetSlots(0xa004);
        SndUpdateTargetVoices(0xa011);
        break;
    case 0x19:
        SndSelectList(0);
        break;
    case 0x1c:
        sndState->mix[sndState->command & 0xF].bankVolume = snd_mix_value_curve[(sndState->command >> 8) & 0x7F];
        SndUpdateMatchingVoices(0xa01c, 0xf);
        break;
    case 0x24:
        if (sndState->commandCallback != NULL) {
            sndState->commandCallback(sndState->command & 0xF, (sndState->command >> 8) & 0x7F);
        }
        break;
    case 0x28:
        SetPartCulling(sndState->command & 0xF, (sndState->command >> 8) & 0x7F, 1);
        break;
    case 0x29:
        SetPartCulling(sndState->command & 0xF, (sndState->command >> 8) & 0x7F, 0);
        break;
    case 0x30:
        sndState->budget = (sndState->command >> 8) & 0x7F;
        break;
    case 0x31:
        sndState->masterLevel = sndState->pendingMasterLevel;
        SndUpdateMatchingVoices(0xa001, 0);
        break;
    case 0x34:
        SndSetBankParam(0xa034, 0xa034);
        SndUpdateTargetVoices(0xa034);
        break;
    case 0x37:
        SndReloadDefaultList();
        break;
    case 0x38:
        SndSelectList(1);
        break;
    case 0x40:
        SndSetBankParam(0xa040, 0xa034);
        SndUpdateTargetVoices(0xa040);
        break;
    }
}

/* Command 0xA000: stops voices and selects the output mode. */
void SndExecModeCommand(void) {
    switch ((sndState->command >> 8) & 0x7F) {
    case 1:
        SndKillVoices(SND_STOP_ALL);
        SndReleaseAllTracks();
        break;
    case 2:
        SndKillVoices(SND_STOP_NOTES);
        break;
    case 3:
        SndKillVoices(SND_STOP_SOUNDS);
        break;
    case 4:
        SndReleaseAllTracks();
        break;
    case 8:
        StopDpl2Reverb();
        sndState->stereo = 1;
        sndState->outputMode = SND_OUTPUT_STEREO;
        if (AXGetMode() != AX_MODE_STEREO) AXSetMode(AX_MODE_STEREO);
        if (MIXGetSoundMode() != MIX_SOUND_MODE_STEREO) MIXSetSoundMode(MIX_SOUND_MODE_STEREO);
        break;
    case 9:
        StopDpl2Reverb();
        sndState->stereo = 0;
        sndState->outputMode = SND_OUTPUT_MONO;
        if (AXGetMode() != AX_MODE_STEREO) AXSetMode(AX_MODE_STEREO);
        if (MIXGetSoundMode() != MIX_SOUND_MODE_STEREO) MIXSetSoundMode(MIX_SOUND_MODE_STEREO);
        break;
    case 0x11:
        SndKillVoices(SND_STOP_ALL_OF_BANK);
        break;
    case 0x12:
        SndKillVoices(SND_STOP_NOTES_OF_BANK);
        break;
    case 0x13:
        SndKillVoices(SND_STOP_SOUNDS_OF_BANK);
        break;
    case 0x18:
    case 0x19:
        if (!(sndState->command & 0x40)) SndExecSeqCommand(sndState->command);
        break;
    case 0x28:
        StopDpl2Reverb();
        sndState->stereo = 1;
        sndState->outputMode = SND_OUTPUT_SURROUND;
        if (AXGetMode() != AX_MODE_SURROUND) AXSetMode(AX_MODE_SURROUND);
        if (MIXGetSoundMode() != MIX_SOUND_MODE_SURROUND) MIXSetSoundMode(MIX_SOUND_MODE_SURROUND);
        break;
    case 0x29:
        sndState->stereo = 1;
        sndState->outputMode = SND_OUTPUT_DPL2;
        if (AXGetMode() != AX_MODE_DPL2) AXSetMode(AX_MODE_DPL2);
        if (MIXGetSoundMode() != MIX_SOUND_MODE_DPL2) MIXSetSoundMode(MIX_SOUND_MODE_DPL2);
        break;
    }
}
#endif

/* Command 0xA000: stops the voices a command names. */
void SndKillVoices(u32 event) {
    u8 i;
    u32 bankIndex = sndState->command & 0x1F;

    for (i = 0; i < 64; i++) {
        if (event == SND_STOP_ALL) {
            if (!(sndState->voice[i].prio & 0x80)) {
                SndKillVoice(i);
            }
        } else if (event == SND_STOP_NOTES) {
            if (sndState->voice[i].type == SND_VOICE_NOTE) {
                SndKillVoice(i);
            }
        } else if (event == SND_STOP_SOUNDS) {
            if (sndState->voice[i].type == SND_VOICE_NOTE_OWN_LEVEL && !(sndState->voice[i].prio & 0x80)) {
                SndKillVoice(i);
            }
        } else if (event == SND_STOP_ALL_OF_BANK) {
            if ((sndState->voice[i].startCommand & 0xF) == bankIndex && !(sndState->voice[i].prio & 0x80)) {
                SndKillVoice(i);
            }
        } else if (event == SND_STOP_NOTES_OF_BANK) {
            if (sndState->voice[i].type == SND_VOICE_NOTE && (sndState->voice[i].startCommand & 0xF) == bankIndex) {
                SndKillVoice(i);
            }
        } else if (event == SND_STOP_SOUNDS_OF_BANK) {
            if (sndState->voice[i].type == SND_VOICE_NOTE_OWN_LEVEL && (sndState->voice[i].startCommand & 0xF) == bankIndex &&
                !(sndState->voice[i].prio & 0x80)) {
                SndKillVoice(i);
            }
        }
    }
    if (event == SND_STOP_ALL) {
        SndUpdateAllSlots(1);
    } else if (event == SND_STOP_ALL_OF_BANK) {
        SndUpdateBankSlots(17, bankIndex);
    }
    if (!(sndState->command & 0x40)) {
        SndExecSeqCommand(sndState->command);
    }
}

void SndUpdateVoiceVolume(u32 voiceIndex) {
    SndNote *info;
    s32 result;
    f32 db;
    s16 level;
    s16 left;
    s16 right;
    u8 v;
    u8 slot;
    u32 velocity;

    velocity = sndState->voice[voiceIndex].startCommand;
    velocity = (velocity >> 8) & 0xFF;
    info = sndState->voice[voiceIndex].note;
    result = SndCalcSlotVolume(sndState->voice[voiceIndex].layer, info, sndState->voice[voiceIndex].slot,
                         velocity, &db, &level);
    if (sndState->voice[voiceIndex].link0 != 0xFF || sndState->voice[voiceIndex].link1 != 0xFF) {
        v = info->pan;
        slot = sndState->voice[voiceIndex].slot;
        if (v & 0x80) {
            v = sndState->slot[slot].pan;
        }
        SndCalcStereoVolumes(snd_pan_curve[v], db, level, &left, &right);
        if (sndState->voice[voiceIndex].link0 == voiceIndex) {
            result = left;
        } else {
            result = right;
        }
    }
    sndState->voice[voiceIndex].volArt.attenuation = (result - (sndState->voice[voiceIndex].volModArt.attenuation >> 16)) << 16;
    sndState->voice[voiceIndex].vol = result;
}

void SndUpdateVoicePan(u32 voiceIndex) {
    SndNote *info;
    s32 result;
    f32 db;
    s16 level;
    s16 left;
    s16 right;
    u8 v;
    u8 slot;
    s16 pan;
    u32 velocity;

    velocity = sndState->voice[voiceIndex].startCommand;
    velocity = (velocity >> 8) & 0xFF;
    info = sndState->voice[voiceIndex].note;
    SndCalcSlotVolume(sndState->voice[voiceIndex].layer, info, sndState->voice[voiceIndex].slot,
                velocity, &db, &level);
    v = info->pan;
    slot = sndState->voice[voiceIndex].slot;
    if (v & 0x80) {
        v = sndState->slot[slot].pan;
    }
    pan = snd_pan_curve[v];
    if (sndState->voice[voiceIndex].link0 != 0xFF || sndState->voice[voiceIndex].link1 != 0xFF) {
        SndCalcStereoVolumes(pan, db, level, &left, &right);
        if (sndState->voice[voiceIndex].link0 == voiceIndex) {
            result = left;
        } else {
            result = right;
        }
        sndState->voice[voiceIndex].volArt.attenuation = (result - (sndState->voice[voiceIndex].volModArt.attenuation >> 16)) << 16;
        sndState->voice[voiceIndex].vol = result;
    } else {
        sndState->voice[voiceIndex].panArt.pan = pan;
    }
}

#if VERSION == VERSION_PAL
/* Updates a voice's surround pan. */
void SndUpdateVoiceSurroundPan(u32 voiceIndex) {
    SndNote *note = sndState->voice[voiceIndex].note;
    u8 slot = sndState->voice[voiceIndex].slot;
    u8 v = note->surroundPan & 0x80 ? sndState->slot[slot].surroundPan : note->surroundPan;

    sndState->voice[voiceIndex].panArt.span = snd_pan_curve[v];
}

#endif

void SndUpdateVoiceSends(s32 voiceIndex) {
    u8 *ptr = sndState->slot[sndState->voice[voiceIndex].slot].program;
    SndNote *info;
    s32 auxA;
    s32 auxB;
    u8 v;
    u8 idx;

    if (ptr == NULL) {
        return;
    }
    info = sndState->voice[voiceIndex].note;
    v = *ptr;
    if (info->useSlotSends != 0 || v == 0) {
        idx = sndState->voice[voiceIndex].slot;
        LEVEL(auxA, sndState->slot[idx].auxA);
        LEVEL(auxB, sndState->slot[idx].auxB);
    } else {
        LEVEL(auxA, info->auxA);
        LEVEL(auxB, info->auxB);
    }
    sndState->voice[voiceIndex].auxAArt.attenuation = SEND_LEVEL(auxA);
    sndState->voice[voiceIndex].auxBArt.attenuation = SEND_LEVEL(auxB);
}

void SndUpdateVoicePitch(u32 voice) {
    u8 slot;
    u8 *program;
    SndNote *note;
    SndLayer *layer;

    slot = sndState->voice[voice].slot;
    program = sndState->slot[slot].program;
    if (program == NULL) {
        return;
    }
    layer = sndState->voice[voice].layer;
    note = sndState->voice[voice].note;
    sndState->voice[voice].pitchArt.cents = Pitch(slot, program, sndState->voice[voice].startCommand >> 16, layer, &sndState->voice[voice].rnd, note) << 16;
}

void SndUpdateVoiceModDepth(s32 id, u8 mode) {
    SndNote *note;
    SndSlot *slot;
    SndState *state;
    SndLayer *layer;
    s32 t;

    state = sndState;
    slot = &((SndSlot *)state->slot)[(u8)state->voice[id].slot];
    if (slot->program == 0) {
        return;
    }
    layer = state->voice[id].layer;
    note = state->voice[id].note;
    if (mode != 1) {
        return;
    }
    sndState->voice[id].pitchModArt.cents = PitchModDepth(layer, note, sndState->voice[id].slot) << 16;
    t = VolModDepth(layer, note, sndState->voice[id].slot);
    sndState->voice[id].volModArt.attenuation = t << 16;
    sndState->voice[id].volArt.attenuation = (sndState->voice[id].vol - t) << 16;
}
