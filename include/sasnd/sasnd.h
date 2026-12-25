#ifndef SASND_SASND_H
#define SASND_SASND_H

/* sasnd Ver 1.13h: state shared by the library's translation units. Member offsets and widths
 * are measured from retail accesses; names stay offset-based until a role is established. */

#include "dolphin/axart.h"
#include "dolphin/axfx.h"
#include "types.h"
#include "layout_check.h"
#include "version.h"

/* SndSlot.flags */
#define SND_SLOT_OWN_LEVEL 0x1  /* the bank volume, sequence fades and the stop command do not change it */
#define SND_SLOT_COMMON_PROGRAM 0x2  /* plays from the common list of the bank */
#define SND_SLOT_IN_USE 0x80

/* SndVoice.type */
#define SND_VOICE_NOTE 1
#define SND_VOICE_NOTE_OWN_LEVEL 2  /* of a slot with SND_SLOT_OWN_LEVEL */
#define SND_VOICE_TRACK 3
#define SND_VOICE_UNUSED_KIND 4  /* nothing sets it */
#define SND_VOICE_FREE 0xFF

/* SndVoice.flags */
#define SND_VOICE_SUSTAINED 0x1  /* the pedal holds it */
#define SND_VOICE_RELEASE_WAITS 0x2  /* released when the pedal goes up */
#define SND_VOICE_IGNORES_KEY_OFF 0x8
#define SND_VOICE_HAS_OWN_LEVEL 0x40  /* nothing reads it */
#define SND_VOICE_IN_USE 0x80  /* nothing reads it */

/* SndSeq.flags */
#define SND_SEQ_PAUSED 0x1
#define SND_SEQ_FADES 0x2  /* volStep is added to the volume */
#define SND_SEQ_FADES_OUT 0x4
#define SND_SEQ_FADES_IN 0x8  /* it starts with the first notes */
#define SND_SEQ_SETS_VOLUME 0x10  /* the full volume is sent with the first notes */
#define SND_SEQ_ACTIVE 0x80

/* SndSeq.headerFlags, the first byte of a sequence */
#define SND_SEQ_ONE_SHOT 0x80  /* no order list; several play at once */
#define SND_SEQ_EXCLUSIVE 0x10  /* replaces the one of the same group */
#define SND_SEQ_GROUP 0xF

/* Offsets in the bank header are from its start. PAL's version 1.30 has 0x40 more bytes ahead
 * of them. */
typedef struct SndBank {
#if VERSION == VERSION_PAL
    u8 pad_0[0x58];
#else
    u8 pad_0[0x18];
#endif
    u32 listOffset;
    u32 programOffset;
    u32 levelOffset;
    u32 seqOffset;
    u32 commonOffset;
    u32 trackOffset;
    u32 fxOffset;
    u8 pad_34[4];
    u32 waveOffset;
    u16 list[2]; /* [0] holds the count in its high byte, [1] the default list */
} SndBank;

typedef struct SndBankState {
    u32 loadedId;
    u32 base;
    SndBank *bank;
    u8 slotCount;
    u8 id;
    u8 fxBankId;
    u8 unusedByte;
} SndBankState;

typedef struct SndMix {
    u8 *selectedList;
    u8 *defaultList;
    u8 selectedIndex;
    u8 bankVolume;
    u8 selectedVolume;
    u8 defaultVolume;
    u8 selectedVolumeBias;
    u8 defaultVolumeBias;
    u8 volume;
    u8 pan;
} SndMix;

/* key zone: split point, base value and slope (8.8 fixed point per key) */
typedef struct SndZone {
    u8 key;
    u8 val;
    s16 slope;
} SndZone;

typedef struct SndZoneList {
    u8 count;
    u8 offset;
} SndZoneList;

typedef struct SndRegion {
    u8 size;
    u8 mode;
    u16 sample;
    u8 lo;
    u8 hi;
#if VERSION == VERSION_PAL
    u8 pad_6[2];
    u16 release;
    u8 fader;
    u8 flags;
    u8 srcType;
    u8 pad_D[3];
#else
    u8 pad_6;
    u8 release;
    u8 fader;
    u8 pad_9;
    u8 flags;
    u8 pad_B;
#endif
    SndZoneList zone[6]; /* volume, pan, surround pan, pitch, aux A, aux B */
} SndRegion;

/* One step of a track's current record, indexed by the SND_STEP_* fields. */
enum {
    SND_REGION_STATE,
    SND_REGION_FLAGS,
    SND_REGION_VOICE,
    SND_REGION_VOICE2,
    SND_REGION_SIZE
};

typedef struct SndTrack {
    u8 bank;
    u8 active;
    u8 bankId;
    u8 volume;
    u8 pan;
    u8 surroundPan;
    u8 auxA;
    u8 auxB;
    u8 unusedByte;
    u8 coarse;
    u8 fine;
    u8 key;
    u8 lastRegion;
    u8 unreadRecordByte;
    u8 fader;
    u8 prio;
    SndRegion *regions;
    u8 voices[16][SND_REGION_SIZE];
} SndTrack;

#if VERSION == VERSION_PAL
typedef struct SndLpf { /* AXPBLPF, a voice's low-pass filter */
    u16 on;
    u16 yn1;
    u16 a0;
    u16 b0;
} SndLpf;
#endif

typedef struct SndNote {
    u8 key;
    u8 flags;
    u16 sample;
    u8 pad_4[2];
    u8 pan;
    u8 surroundPan;
    u8 fader;
    u8 volume;
    s8 coarse;
    s8 fine;
    s16 attackRate;
    s16 decayRate;
    s16 sustainLevel;
    s16 releaseRate;
    u8 pitchRandom;
    u8 useSlotSends;
    u8 auxFlags;
    u8 auxA;
    u8 auxB;
    u8 pad_19[2];
    u8 exclusiveMode;
    u8 exclusiveGroup;
    u8 prio;
    u8 pitchLfoWave;
    u8 volLfoWave;
    f32 pitchLfoRate;
    f32 volLfoRate;
    u16 pitchModDepth;
    u16 volModDepth;
    u8 levelCurve;
#if VERSION == VERSION_PAL
    u8 pad_2D[2];
    u8 srcType;
    SndLpf lpf;
    u8 pad_38[8];
#else
    u8 pad_2D[3];
#endif
} SndNote;

typedef struct SndLayer {
    u16 count;
    u8 lo;
    u8 hi;
    u8 pad_4[2];
    u8 levelCurve;
    u8 pad_7[6];
    s8 pitchModRange;
    u8 pad_E;
    s8 volModRange;
    u8 pad_10[9];
    u8 bendUp;
    u8 bendDown;
    u8 pad_1B[5];
    u8 min;
    u8 max;
    u16 offs[1];
} SndLayer;

/* A 16-byte record of a bank's list, copied into a slot when the list is loaded. */
typedef struct SndListRecord {
    u8 flags;
    u8 part;
    u8 programBank;
    u8 program;
    u8 pad_4[2];
    u8 auxFlags;
    u8 auxA;
    u8 auxB;
    u8 volume;
    u8 fader;
    u8 pan;
    u8 surroundPan;
    u8 coarse;
    u8 fine;
    u8 pad_F;
} SndListRecord;

typedef struct SndSlot {
    u8 used;
    u8 flags;
    u8 cullWhenSilent;
    u8 partAndProgram[3];
    u8 fader;
    u8 volume;
    s8 pan;
    u8 surroundPan;
    u8 auxFlags;
    u8 auxA;
    u8 auxB;
    u8 baseCoarse;
    s8 coarse;
    s8 fine;
    u8 mixVolume;
    u8 pitchBend;
    u8 sustain;
    u8 modulation;
    u8 unreadController2;
    u8 clearedByte;
    u8 pad_16[2];
    SndListRecord *listRecord;
    u8 *program;
} SndSlot;

typedef struct SndWave {
    u32 offset;
    u32 loop_start;
    u32 loop_end;
    u16 coef[16];
    u16 gain;
    u16 ps;
    u16 yn1;
    u16 yn2;
    u16 loop_ps;
    u16 loop_yn1;
    u16 loop_yn2;
    u8 format;
    u8 stereo;
    u16 rate;
    u8 pad_3E[2];
    u32 offset2;
} SndWave;

/* Address of a wave's last sample. 1.30 stores the wave's length in loop_end. */
#if VERSION == VERSION_PAL
#define LOOP_END(start, wave) ((wave)->loop_end - 1 + (start))
#else
#define LOOP_END(start, wave) ((start) + (wave)->loop_end)
#endif

typedef struct SndVoice {
    u8 type;
    u8 playState;
    u8 slot;
    u8 flags;
    u8 exclusiveGroup;
    u8 exclusiveMode;
    u8 track;
    u8 index;
    u8 prio;
    u8 link0;
    u8 link1;
    u8 bank;
    s16 rnd;
    u16 releaseCountOrStage;
    s32 step;
    s32 vol;
    u32 startCommand;
    SndNote *note;
    SndLayer *layer;
    u32 serial;
    u32 clearedWord;
    AXVPB *obj;
    AXART_SOUND sound;
    AXART_3D art3d; /* not used by this library; the gap has exactly its size */
    AXART_PITCH pitchArt;
    AXART_VOLUME volArt;
    AXART_PANNING panArt;
    AXART_AUXA_VOLUME auxAArt;
    AXART_AUXB_VOLUME auxBArt;
    AXART_VOLUME_ENV envArt;
    AXART_PITCH_MOD pitchModArt;
    AXART_VOLUME_MOD volModArt;
} SndVoice;

/* One sequence player. */
typedef struct SndSeq {
    u8 flags;
    u8 headerFlags;
    u8 bank;
    u8 status;
    u32 tempo;
    u32 cmd;
    s32 wait;
    u8 *base;
    uintptr_t order;  /* return address of a called sequence, SEQ_NO_ORDER without one */
    u8 *cur;
    s32 vol;
    s32 prevVol;
    s32 volStep;
} SndSeq;

typedef struct SndState {
    SndBankState bankState[16];
    uintptr_t bankRam;
    uintptr_t bankArea[16];
    u32 bankAreaSize[16];
    u8 bankAreaUsed[16];
    u32 bankRamSize;
    u8 *scratch;
    u32 scratchSize;
    u32 aramBase;
    u32 silenceAddr;
    u32 builtinWaveAddr;
    u32 waveArea[16];
    u32 waveAreaSize[16];
    u8 waveAreaUsed[16];
    u32 waveRamSize;
    u32 inQueue[64];
    u32 outQueue[64];
    u8 outCount;
    u8 inCount;
    u8 outRead;
    u8 inWrite;
    u32 command;
    u32 fadeInStep;
    u32 voiceSerial;
    u32 elapsed;
    u32 externalMemory;
    u8 fadeInBank;
    u8 outWrite;
    u8 inRead;
    u8 curBank;
    u8 pad_45C;
    u8 ready;
    u8 budget;
    u8 areasReady;
    u8 slotsInUse;
    u8 masterVolume;
    u8 stereo;
    u8 outputMode;
    s8 busy;
    u8 clearedByte;
    u8 pad_466[2];
    u32 frames;
    u32 rejectedCommand;
    u8 auxAFxType;
    u8 auxBFxType;
    u8 curFxBankId;
    u8 curFxIndex;
    u8 fxBankId;
    u8 pad_475[3];
    u32 firstCopiedHeaderWord;
    u32 secondCopiedHeaderWord;
    u8 pad_480[8];
    SndMix mix[16];
    SndSlot slot[64];
    u8 slotMap[16][16][4];
    SndSeq seq[16];
    SndVoice voice[64];
    u8 volume;
    u8 pad_5A09[3];
    u32 unreadOne;
    s16 masterLevel;
    s16 pendingMasterLevel;
    s16 bankLevel[16];
    s16 unflaggedSlotLevel[16];
    s16 flaggedSlotLevel[16];
    s16 trackLevel[16];
    s16 clearedBankHalfwords[16];
    s16 pendingUnflaggedSlotLevel[16];
    s16 pendingFlaggedSlotLevel[16];
    s16 trackLevelPending[16];
    u32 lastTick;
    void (*commandCallback)(u32, u32);
#if VERSION != VERSION_PAL
    void (*errorCallback)(s32, u32);
    s32 fxHeap;
    u8 pad_5B24[4];
#endif
} SndState;

CHECK_SIZE(SndBankState, 0x10);
CHECK_SIZE(SndMix, 0x10);
CHECK_SIZE(SndTrack, 0x54);
CHECK_SIZE(SndListRecord, 0x10);
CHECK_SIZE(SndSlot, 0x20);
CHECK_SIZE(SndWave, 0x44);
CHECK_SIZE(SndVoice, 0x118);
CHECK_SIZE(SndSeq, 0x28);
CHECK_SIZE(SndState, VERSION_SELECT(0x5B28, 0x5B1C, 0x5B28));
CHECK_OFFSET(SndNote, levelCurve, 0x2C);
CHECK_OFFSET(SndLayer, min, 0x20);
CHECK_OFFSET(SndSlot, listRecord, 0x18);
CHECK_OFFSET(SndSlot, program, 0x1C);
CHECK_OFFSET(SndVoice, sound, 0x30);
CHECK_OFFSET(SndVoice, volArt.attenuation, 0x84);
CHECK_OFFSET(SndVoice, volModArt.attenuation, 0x114);
CHECK_OFFSET(SndState, silenceAddr, 0x1A4);
CHECK_OFFSET(SndState, command, 0x444);
CHECK_OFFSET(SndState, curBank, 0x45B);
CHECK_OFFSET(SndState, masterVolume, 0x461);
CHECK_OFFSET(SndState, mix, 0x488);
CHECK_OFFSET(SndState, slot, 0x588);
CHECK_OFFSET(SndState, slotMap, 0xD88);
CHECK_OFFSET(SndState, seq, 0x1188);
CHECK_OFFSET(SndState, inQueue, 0x240);
CHECK_OFFSET(SndState, outCount, 0x440);
CHECK_OFFSET(SndState, elapsed, 0x450);
CHECK_OFFSET(SndState, busy, 0x464);
CHECK_OFFSET(SndState, frames, 0x468);
CHECK_OFFSET(SndState, firstCopiedHeaderWord, 0x478);
CHECK_OFFSET(SndState, lastTick, 0x5B14);
CHECK_OFFSET(SndState, voice, 0x1408);
CHECK_OFFSET(SndState, volume, 0x5A08);
CHECK_OFFSET(SndState, bankLevel, 0x5A14);
CHECK_OFFSET(SndState, trackLevel, 0x5A74);
CHECK_OFFSET(SndState, trackLevelPending, 0x5AF4);
#if VERSION != VERSION_PAL
CHECK_OFFSET(SndState, errorCallback, 0x5B1C);
#endif

#include "dolphin/ar.h"

/* Effect work areas of the two aux sends, defined in sasnd_core.c. */
#if VERSION == VERSION_PAL
extern AXFX_REVERBHI_DPL2 snd_aux_a_reverb_hi_dpl2;
#endif
extern AXFX_DELAY snd_aux_b_delay;
extern AXFX_DELAY snd_aux_a_delay;
extern AXFX_CHORUS snd_aux_b_chorus;
extern AXFX_CHORUS snd_aux_a_chorus;
extern AXFX_REVERBHI snd_aux_b_reverb_hi;
extern AXFX_REVERBHI snd_aux_a_reverb_hi;
extern AXFX_REVERBSTD snd_aux_b_reverb_std;
extern AXFX_REVERBSTD snd_aux_a_reverb_std;

extern SndState *sndState;
extern SndTrack sndTracks[16];

#endif
