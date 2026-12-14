#ifndef SASND_SASND_H
#define SASND_SASND_H

/* sasnd Ver 1.13h: state shared by the library's translation units. Member offsets and widths
 * are measured from retail accesses; names stay offset-based until a role is established. */

#include "types.h"
#include "layout_check.h"
#include "version.h"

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
    u32 eventOffset;
    u32 commonOffset;
    u32 trackOffset;
    u32 fxOffset;
    u8 pad_34[4];
    u32 waveOffset;
    u16 list[2]; /* [0] holds the count in its high byte, [1] the default list */
} SndBank;

typedef struct SndChan {
    u32 unk_0;
    u32 base;
    SndBank *bank;
    u8 unk_C;
    u8 id;
    u8 unk_E;
    u8 unk_F;
} SndChan;

typedef struct SndMix {
    u32 unk_0;
    u32 unk_4;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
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
    SND_STEP_STATE,
    SND_STEP_FLAGS,
    SND_STEP_VOICE,
    SND_STEP_VOICE2,
    SND_STEP_SIZE
};

typedef struct SndTrack {
    u8 bank;
    u8 active;
    u8 id;
    u8 volume;
    u8 pan;
    u8 span;
    u8 auxA;
    u8 auxB;
    u8 unk_8;
    u8 coarse;
    u8 fine;
    u8 program;
    u8 count;
    u8 unk_D;
    u8 fader;
    u8 prio;
    SndRegion *regions;
    u8 voices[16][SND_STEP_SIZE];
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
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    s8 unk_A;
    s8 unk_B;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    s16 unk_12;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u8 unk_18;
    u8 pad_19[2];
    u8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    f32 unk_20;
    f32 unk_24;
    u16 unk_28;
    u16 unk_2A;
    u8 unk_2C;
#if VERSION == VERSION_PAL
    u8 pad_2D[2];
    u8 srcType;
    SndLpf lpf;
    u8 pad_38[8];
#else
    u8 pad_2D[3];
#endif
} SndNote;

typedef struct SndHeader {
    u16 count;
    u8 lo;
    u8 hi;
    u8 pad_4[2];
    u8 unk_6;
    u8 pad_7[6];
    s8 unk_D;
    u8 pad_E;
    s8 unk_F;
    u8 pad_10[9];
    u8 unk_19;
    u8 unk_1A;
    u8 pad_1B[5];
    u8 min;
    u8 max;
    u16 offs[1];
} SndHeader;

/* A 16-byte entry of a program's split list, copied into a slot when the program starts. */
typedef struct SndSplit {
    u8 flags;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 pad_4[2];
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 pad_F;
} SndSplit;

typedef struct SndSlot {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3[3];
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    s8 unk_E;
    s8 unk_F;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[2];
    SndSplit *split;
    u8 *seq;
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

typedef struct SndVoiceParams {
    u16 loop;
    u16 format;
    u16 loop_hi;
    u16 loop_lo;
    u16 end_hi;
    u16 end_lo;
    u16 cur_hi;
    u16 cur_lo;
} SndVoiceParams;

typedef struct SndAdpcm {
    u16 coef[16];
    u16 gain;
    u16 ps;
    u16 yn1;
    u16 yn2;
} SndAdpcm;

typedef struct SndVoice {
    u8 state;
    u8 active;
    u8 slot;
    u8 flags;
    u8 unk_4;
    u8 unk_5;
    u8 track;
    u8 index;
    u8 prio;
    u8 link0;
    u8 link1;
    u8 channel;
    s16 rnd;
    u16 unk_E;
    s32 step;
    s32 vol;
    u32 time;
    SndNote *note;
    SndHeader *hdr;
    u32 unk_24;
    u32 unk_28;
    void *obj;
    u8 env[0x40];
    u8 unk_70[8];
    s32 unk_78;
    u8 unk_7C[8];
    s32 volDelta;
    u8 unk_88[8];
    u8 unk_90;
    u8 unk_91;
    u8 pad_92[2];
    u8 unk_94[8];
    s32 unk_9C;
    u8 unk_A0[8];
    s32 unk_A8;
    u8 unk_AC[8];
    s32 unk_B4;
    s32 unk_B8;
    s32 unk_BC;
    u8 unk_C0[8];
    u8 unk_C8[0x20];
    s32 unk_E8;
    u8 unk_EC[8];
    u8 unk_F4[0x20];
    s32 volEnv;
} SndVoice;

/* One sequence player. */
typedef struct SndSeq {
    u8 flags;
    u8 flags2;
    u8 chan;
    u8 status;
    u32 tempo;
    u32 cmd;
    s32 wait;
    u8 *base;
    u32 loop;
    u8 *cur;
    s32 vol;
    s32 prevVol;
    s32 volStep;
} SndSeq;

typedef struct SndState {
    SndChan chan[16];
    u32 unk_100;
    u32 unk_104[16];
    u32 unk_144[16];
    u8 unk_184[16];
    u32 unk_194;
    u8 *unk_198;
    s32 unk_19C;
    u32 unk_1A0;
    u32 unk_1A4;
    u32 unk_1A8;
    u32 unk_1AC[16];
    u32 unk_1EC[16];
    u8 unk_22C[16];
    u32 unk_23C;
    u32 inQueue[64];
    u32 outQueue[64];
    u8 outCount;
    u8 inCount;
    u8 outRead;
    u8 inWrite;
    u32 command;
    u32 unk_448;
    u32 unk_44C;
    u32 elapsed;
    u32 unk_454;
    u8 unk_458;
    u8 outWrite;
    u8 inRead;
    u8 curChan;
    u8 pad_45C;
    u8 ready;
    u8 budget;
    u8 unk_45F;
    u8 unk_460;
    u8 masterVolume;
    u8 unk_462;
    u8 unk_463;
    s8 busy;
    u8 unk_465;
    u8 pad_466[2];
    u32 frames;
    u32 unk_46C;
    u8 unk_470;
    u8 unk_471;
    u8 unk_472;
    u8 unk_473;
    u8 unk_474;
    u8 pad_475[3];
    u32 unk_478;
    u32 unk_47C;
    u8 pad_480[8];
    SndMix mix[16];
    SndSlot slot[64];
    u8 voiceMap[16][16][4];
    SndSeq seq[16];
    SndVoice voice[64];
    u8 volume;
    u8 pad_5A09[3];
    u32 unk_5A0C;
    s16 unk_5A10;
    s16 unk_5A12;
    s16 chanLevel[16];
    s16 unk_5A34[16];
    s16 unk_5A54[16];
    s16 trackLevel[16];
    s16 unk_5A94[16];
    s16 unk_5AB4[16];
    s16 unk_5AD4[16];
    s16 trackLevelInit[16];
    u32 lastTick;
    void (*unk_5B18)(u32, u32);
#if VERSION != VERSION_PAL
    void (*callback)(s32, u32);
    s32 unk_5B20;
    u8 pad_5B24[4];
#endif
} SndState;

/* The AXFX library's effect work areas; only the parameters sasnd writes are named. */
typedef struct SndFx0 { /* AXFX_REVERBSTD */
    u8 pad_0[0x13C];
    u8 tempDisableFX;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
} SndFx0;

typedef struct SndFx1 { /* AXFX_REVERBHI */
    u8 pad_0[0x1C4];
    u8 tempDisableFX;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
    f32 crosstalk;
} SndFx1;

typedef struct SndFx2 { /* AXFX_CHORUS */
    u8 pad_0[0x90];
    u32 baseDelay;
    u32 variation;
    u32 period;
} SndFx2;

typedef struct SndFx3 { /* AXFX_DELAY */
    u8 pad_0[0x3C];
    u32 delay[3];
    u32 feedback[3];
    u32 output[3];
} SndFx3;

#if VERSION == VERSION_PAL
typedef struct SndFxDpl2 { /* AXFX_REVERBHI_DPL2, the four-channel reverb */
    u8 pad_0[0x254];
    u8 tempDisableFX;
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
} SndFxDpl2;

CHECK_SIZE(SndFxDpl2, 0x26C);
#endif

CHECK_SIZE(SndFx0, 0x154);
CHECK_SIZE(SndFx1, 0x1E0);
CHECK_SIZE(SndFx2, 0x9C);
CHECK_SIZE(SndFx3, 0x60);

CHECK_SIZE(SndChan, 0x10);
CHECK_SIZE(SndMix, 0x10);
CHECK_SIZE(SndTrack, 0x54);
CHECK_SIZE(SndSplit, 0x10);
CHECK_SIZE(SndSlot, 0x20);
CHECK_SIZE(SndWave, 0x44);
CHECK_SIZE(SndVoice, 0x118);
CHECK_SIZE(SndSeq, 0x28);
CHECK_SIZE(SndState, VERSION_SELECT(0x5B28, 0x5B1C, 0x5B28));
CHECK_OFFSET(SndNote, unk_2C, 0x2C);
CHECK_OFFSET(SndHeader, min, 0x20);
CHECK_OFFSET(SndSlot, split, 0x18);
CHECK_OFFSET(SndSlot, seq, 0x1C);
CHECK_OFFSET(SndVoice, env, 0x30);
CHECK_OFFSET(SndVoice, volDelta, 0x84);
CHECK_OFFSET(SndVoice, volEnv, 0x114);
CHECK_OFFSET(SndState, unk_1A4, 0x1A4);
CHECK_OFFSET(SndState, command, 0x444);
CHECK_OFFSET(SndState, curChan, 0x45B);
CHECK_OFFSET(SndState, masterVolume, 0x461);
CHECK_OFFSET(SndState, mix, 0x488);
CHECK_OFFSET(SndState, slot, 0x588);
CHECK_OFFSET(SndState, voiceMap, 0xD88);
CHECK_OFFSET(SndState, seq, 0x1188);
CHECK_OFFSET(SndState, inQueue, 0x240);
CHECK_OFFSET(SndState, outCount, 0x440);
CHECK_OFFSET(SndState, elapsed, 0x450);
CHECK_OFFSET(SndState, busy, 0x464);
CHECK_OFFSET(SndState, frames, 0x468);
CHECK_OFFSET(SndState, unk_478, 0x478);
CHECK_OFFSET(SndState, lastTick, 0x5B14);
CHECK_OFFSET(SndState, voice, 0x1408);
CHECK_OFFSET(SndState, volume, 0x5A08);
CHECK_OFFSET(SndState, chanLevel, 0x5A14);
CHECK_OFFSET(SndState, trackLevel, 0x5A74);
CHECK_OFFSET(SndState, trackLevelInit, 0x5AF4);
#if VERSION != VERSION_PAL
CHECK_OFFSET(SndState, callback, 0x5B1C);
#endif

/* ARAM request block; layout of the SDK's ARQRequest. */
typedef void (*ARQCallback)(u32 pointerToARQRequest);
typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    ARQCallback callback;
} ARQRequest;

/* Effect work areas of the two aux sends, defined in sasnd_core.c. */
#if VERSION == VERSION_PAL
extern SndFxDpl2 lbl_801964A8;
#endif
extern SndFx3 lbl_801932A8;
extern SndFx3 lbl_80193308;
extern SndFx2 lbl_80193368;
extern SndFx2 lbl_80193404;
extern SndFx1 lbl_801934A0;
extern SndFx1 lbl_80193680;
extern SndFx0 lbl_80193860;
extern SndFx0 lbl_801939B4;

extern SndState *lbl_801A6C80;
extern SndTrack lbl_80192D68[16];

#endif
