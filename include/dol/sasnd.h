#ifndef DOL_SASND_H
#define DOL_SASND_H

#include "types.h"
#include "version.h"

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
#endif

/* dol/sasnd/sasnd_core.c */
s32 SndInit(u32 externalMemory, u32 bankRamSize, u32 waveRamSize, u32 bankRam, u32 aram_base);
u32 SndExit(void);
void SndUpdate(void);
s32 SndSendCommand(u32 value);
s32 SndSendSystemCommand(u16 id, u32 command, s16 value);
s32 SndSendControlChange(u32 bank, u32 part, u32 command, u32 setting);
s32 SndGetBankVolume(u32 bankIndex, s32 command);
s32 SndAttachBank(u32 bankIndex);
s32 SndLoadBankAndWaves(SndFileHeader *hdr, SndFileHeader *wave, u32 bankIndex);
s32 SndLoadBank(SndFileHeader *data, u32 bankIndex);
s32 SndSetAreaSizes(u32 *bankSize, u32 *waveSize);
s32 SndFreeBank(u32 bankIndex);
void SndPushOutCommand(u32 command);
s32 SndSendFxCommand(s32 command, u32 fx_word);
/* dol/sasnd/sasnd_ctrl.c */
void SndSetCommandCallback(void (*callback)(u32, u32));
void SndSetErrorCallback(void (*callback)(s32, u32));
void SndSetFxHeap(s32 value);
void SndInitBankMix(u8 bankIndex);
void SndSelectList(u32 force);
void SndReloadDefaultList(void);
void SndSetSlotProgram(u8 bankIndex, u8 index);
void SndFreeBankSlots(u8 bankIndex, u8 kind);
void SndUpdateMatchingVoices(u16 event, u32 mask);
s32 SndAllocVoice(u8 priority);
void SndUpdateTargetVoices(u16 event);
void SndExecPartEvent(u32 cmd);
void SndSetBankParam(u16 id, u16 sel);
void SndUpdateTargetSlots(u16 event);
void SndUpdateAllSlots(u16 event);
void SndUpdateBankSlots(u16 event, u8 bankIndex);
s32 SndCalcPitchBend(u8 index, s8 positive, s8 negative);
/* dol/sasnd/sasnd_fx.c */
void SndSetFx(u8 id, u8 index);
void SndExecFxCommand(void);
/* dol/sasnd/sasnd_mix.c */
void SndInitMix(void);
s32 SndExecMixCommand(u32 target, s32 kind, s16 value);
/* dol/sasnd/sasnd_seq.c */
void SndForwardSeqCommand(void);
void SndExecSeqCommand(u32 cmd);
void SndRunSeqs(void);
BOOL SndUpdateSeqTimers(void);
/* dol/sasnd/sasnd_track.c */
void SndInitTracks(void);
s32 SndSendTrackCommand(s32 track, s32 command, s32 setting);
void SndExecTrackCommand(void);
void SndReleaseAllTracks(void);
void SndDetachTrackVoice(u32 voiceIndex);
void SndStopBankTracks(u32 bank);
/* dol/sasnd/sasnd_voice.c */
void SndExecCommand(u32 message);
void SndExecControlChange(void);
void SndExecProgramChange(void);
void SndExecPitchBend(void);
void SndExecNoteOff(void);
void SndExecNoteOn(void);
void SndExecDriverCommand(void);
void SndKillVoice(u32 voiceIndex);
void SndReleaseVoice(u32 index);
void SndStartLayerVoice(u16 *layerOffset, u8 slotIndex);
void SndCalcStereoVolumes(s16 pan, f32 db, s16 level, s16 *left, s16 *right);
void SndKillVoices(u32 event);
void SndUpdateVoiceVolume(u32 voiceIndex);
void SndUpdateVoicePan(u32 voiceIndex);
void SndUpdateVoiceSurroundPan(u32 voiceIndex);
void SndUpdateVoiceSends(s32 voiceIndex);
void SndUpdateVoicePitch(u32 voice);
void SndUpdateVoiceModDepth(s32 id, u8 mode);

/* dol/sasnd/sasnd_table.c */
extern const u16 snd_fade_step_table[132];
extern const s16 *const snd_wave_table_ptr;

#endif
