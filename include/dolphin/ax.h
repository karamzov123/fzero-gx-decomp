#ifndef DOLPHIN_AX_H
#define DOLPHIN_AX_H

#include "dolphin/axart.h"
#include "types.h"
#include "version.h"
#include "dolphin/os/OSTime.h"

/* Dolphin SDK AX library. Names and layouts follow zeldaret/tp (CC0,
   state/sdkimports/licenses/tp.txt); the PAL library adds the low-pass filter to the voice. */

typedef struct _AXPBMIX {
    u16 vL;
    u16 vDeltaL;
    u16 vR;
    u16 vDeltaR;
    u16 vAuxAL;
    u16 vDeltaAuxAL;
    u16 vAuxAR;
    u16 vDeltaAuxAR;
    u16 vAuxBL;
    u16 vDeltaAuxBL;
    u16 vAuxBR;
    u16 vDeltaAuxBR;
    u16 vAuxBS;
    u16 vDeltaAuxBS;
    u16 vS;
    u16 vDeltaS;
    u16 vAuxAS;
    u16 vDeltaAuxAS;
} AXPBMIX;

typedef struct _AXPBITD {
    u16 flag;
    u16 bufferHi;
    u16 bufferLo;
    u16 shiftL;
    u16 shiftR;
    u16 targetShiftL;
    u16 targetShiftR;
} AXPBITD;

typedef struct _AXPBUPDATE {
    u16 updNum[5];
    u16 dataHi;
    u16 dataLo;
} AXPBUPDATE;

typedef struct _AXPBDPOP {
    s16 aL;
    s16 aAuxAL;
    s16 aAuxBL;
    s16 aR;
    s16 aAuxAR;
    s16 aAuxBR;
    s16 aS;
    s16 aAuxAS;
    s16 aAuxBS;
} AXPBDPOP;

typedef struct _AXPBVE {
    u16 currentVolume;
    s16 currentDelta;
} AXPBVE;

typedef struct _AXPBFIR {
    u16 numCoefs;
    u16 coefsHi;
    u16 coefsLo;
} AXPBFIR;

typedef struct _AXPBADDR {
    u16 loopFlag;
    u16 format;
    u16 loopAddressHi;
    u16 loopAddressLo;
    u16 endAddressHi;
    u16 endAddressLo;
    u16 currentAddressHi;
    u16 currentAddressLo;
} AXPBADDR;

typedef struct _AXPBADPCM {
    u16 a[8][2];
    u16 gain;
    u16 pred_scale;
    u16 yn1;
    u16 yn2;
} AXPBADPCM;

typedef struct _AXPBSRC {
    u16 ratioHi;
    u16 ratioLo;
    u16 currentAddressFrac;
    u16 last_samples[4];
} AXPBSRC;

typedef struct _AXPBADPCMLOOP {
    u16 loop_pred_scale;
    u16 loop_yn1;
    u16 loop_yn2;
} AXPBADPCMLOOP;

/* PAL library */
typedef struct _AXPBLPF {
    u16 on;
    u16 yn1;
    u16 a0;
    u16 b0;
} AXPBLPF;

typedef struct _AXPB {
    u16 nextHi;
    u16 nextLo;
    u16 currHi;
    u16 currLo;
    u16 srcSelect;
    u16 coefSelect;
    u16 mixerCtrl;
    u16 state;
    u16 type;
    AXPBMIX mix;
    AXPBITD itd;
    AXPBUPDATE update;
    AXPBDPOP dpop;
    AXPBVE ve;
    AXPBFIR fir;
    AXPBADDR addr;
    AXPBADPCM adpcm;
    AXPBSRC src;
    AXPBADPCMLOOP adpcmLoop;
#if VERSION == VERSION_PAL
    AXPBLPF lpf;
#endif
    u16 pad[25];
} AXPB;

typedef struct _AXSPB {
    u16 dpopLHi;
    u16 dpopLLo;
    s16 dpopLDelta;
    u16 dpopRHi;
    u16 dpopRLo;
    s16 dpopRDelta;
    u16 dpopSHi;
    u16 dpopSLo;
    s16 dpopSDelta;
    u16 dpopALHi;
    u16 dpopALLo;
    s16 dpopALDelta;
    u16 dpopARHi;
    u16 dpopARLo;
    s16 dpopARDelta;
    u16 dpopASHi;
    u16 dpopASLo;
    s16 dpopASDelta;
    u16 dpopBLHi;
    u16 dpopBLLo;
    s16 dpopBLDelta;
    u16 dpopBRHi;
    u16 dpopBRLo;
    s16 dpopBRDelta;
    u16 dpopBSHi;
    u16 dpopBSLo;
    s16 dpopBSDelta;
} AXSPB;

typedef struct _AXVPB {
    void* next;
    void* prev;
    void* next1;
    u32 priority;
    void (*callback)(void*);
    u32 userContext;
    u32 index;
    u32 sync;
    u32 depop;
    u32 updateMS;
    u32 updateCounter;
    u32 updateTotal;
    u16* updateWrite;
    u16 updateData[128];
    void* itdBuffer;
    AXPB pb;
} AXVPB;

typedef struct _AXPBITDBUFFER {
    s16 data[32];
} AXPBITDBUFFER;

typedef struct _AXPBU {
    u16 data[128];
} AXPBU;

typedef struct _AXPROFILE {
    OSTime axFrameStart;
    OSTime auxProcessingStart;
    OSTime auxProcessingEnd;
    OSTime userCallbackStart;
    OSTime userCallbackEnd;
    OSTime axFrameEnd;
    u32 axNumVoices;
} AXPROFILE;

#define AX_MAX_VOICES 64

#define AX_SRC_TYPE_NONE     0
#define AX_SRC_TYPE_LINEAR   1
#define AX_SRC_TYPE_4TAP_8K  2
#define AX_SRC_TYPE_4TAP_12K 3
#define AX_SRC_TYPE_4TAP_16K 4

// sync flags
#define AX_SYNC_FLAG_COPYALL       (1 << 31)
#define AX_SYNC_FLAG_COPYLPFCOEFS  (1 << 22) /* PAL library */
#define AX_SYNC_FLAG_COPYLPF       (1 << 21) /* PAL library */
#define AX_SYNC_FLAG_COPYADPCMLOOP (1 << 20)
#define AX_SYNC_FLAG_COPYRATIO     (1 << 19)
#define AX_SYNC_FLAG_COPYSRC       (1 << 18)
#define AX_SYNC_FLAG_COPYADPCM     (1 << 17)
#define AX_SYNC_FLAG_COPYCURADDR   (1 << 16)
#define AX_SYNC_FLAG_COPYENDADDR   (1 << 15)
#define AX_SYNC_FLAG_COPYLOOPADDR  (1 << 14)
#define AX_SYNC_FLAG_COPYLOOP      (1 << 13)
#define AX_SYNC_FLAG_COPYADDR      (1 << 12)
#define AX_SYNC_FLAG_COPYFIR       (1 << 11)
#define AX_SYNC_FLAG_SWAPVOL       (1 << 10)
#define AX_SYNC_FLAG_COPYVOL       (1 << 9)
#define AX_SYNC_FLAG_COPYDPOP      (1 << 8)
#define AX_SYNC_FLAG_COPYUPDATE    (1 << 7)
#define AX_SYNC_FLAG_COPYTSHIFT    (1 << 6)
#define AX_SYNC_FLAG_COPYITD       (1 << 5)
#define AX_SYNC_FLAG_COPYAXPBMIX   (1 << 4)
#define AX_SYNC_FLAG_COPYTYPE      (1 << 3)
#define AX_SYNC_FLAG_COPYSTATE     (1 << 2)
#define AX_SYNC_FLAG_COPYMXRCTRL   (1 << 1)
#define AX_SYNC_FLAG_COPYSELECT    (1 << 0)
/* dol/ax/AX.c */
void AXClearUnreadBytes(void);
void AXQuit(void);
/* dol/ax/AXAlloc.c */
void __AXServiceCallbackStack(void);
void __AXAllocInit(void);
void __AXAllocQuit(void);
/* dol/ax/AXAux.c */
void __AXAuxInit(void);
void __AXAuxQuit(void);
void __AXGetAuxAInput(uintptr_t *address);
void __AXGetAuxAInputDpl2(uintptr_t *address);
void __AXGetAuxAOutput(uintptr_t *address);
void __AXGetAuxAOutputDpl2R(uintptr_t *address);
void __AXGetAuxAOutputDpl2Ls(uintptr_t *address);
void __AXGetAuxAOutputDpl2Rs(uintptr_t *address);
void __AXGetAuxBInput(uintptr_t *address);
void __AXGetAuxBOutput(uintptr_t *address);
void __AXGetAuxBForDPL2(uintptr_t *address);
void __AXGetAuxBOutputDPL2(uintptr_t *address);
void __AXProcessAux(void);
void AXRegisterAuxACallback(void (*callback)(void *data, void *context), void *context);
void AXRegisterAuxBCallback(void (*callback)(void *data, void *context), void *context);
/* dol/ax/AXCL.c */
u32 __AXGetCommandListCycles(void);
u8 *__AXGetCommandListAddress(void);
void __AXNextFrame(void *sbuffer, void *buffer);
void __AXClInit(void);
void __AXClQuit(void);
void AXSetMode(u32 mode);
u32 AXGetMode(void);
/* dol/ax/AXOut.c */
void __AXOutQuit(void);
/* dol/ax/AXProf.c */
uintptr_t __AXGetCurrentProfile(void);
void AXInitProfile(uintptr_t buffer, u32 count);
u32 AXGetProfile(void);
/* dol/ax/AXSPB.c */
uintptr_t __AXGetStudio(void);
void __AXPrintStudio(void);
void __AXSPBInit(void);
void __AXSPBQuit(void);
void __AXDepopVoice(AXPB *p);
/* dol/ax/AXVPB.c */
u32 __AXGetNumVoices(void);
void __AXSyncPBs(u32 lessDspCycles);
AXPB* __AXGetPBs(void);
void __AXVPBInit(void);
void __AXVPBQuit(void);

/* dol/ax/AX.c */
void AXInit(void);
/* dol/ax/AXAlloc.c */
void AXSetVoicePriority(AXVPB *voice, u32 priority);
AXVPB *__AXGetStackHead(u32 priority);
void __AXPushCallbackStack(AXVPB *voice);
void __AXPushFreeStack(AXVPB *voice);
/* dol/ax/AXCL.c */
extern u32 __AXClMode;
/* dol/ax/AXComp.c */
extern u16 __AXCompressorTable[3360];
/* dol/ax/AXVPB.c */
void AXSetVoiceState(AXVPB* p, u16 state);
void AXSetVoiceSrcRatio(AXVPB* p, float ratio);
void AXSetVoiceItdTarget(AXVPB* p, u16 lShift, u16 rShift);
void AXSetVoiceItdOn(AXVPB* p);
void __AXSetPBDefault(AXVPB* p);
/* dol/ax/DSPCode.c */
extern u16 axDspSlaveLength;

/* dol/ax/AXVPB.c */
void AXSetVoiceSrc(AXVPB* p, AXPBSRC* src_);
void AXSetVoiceAdpcmLoop(AXVPB* p, AXPBADPCMLOOP* adpcmloop);
void AXSetVoiceAddr(AXVPB* p, AXPBADDR* addr);
void AXSetVoiceAdpcm(AXVPB* p, AXPBADPCM* adpcm);

/* dol/ax/AXAlloc.c */
void AXFreeVoice(AXVPB *voice);

/* dol/ax/AXAux.c */
void AXRegisterAuxACallback(void (*callback)(void *data, void *context), void *context);
void AXRegisterAuxBCallback(void (*callback)(void *data, void *context), void *context);

/* dol/ax/AXVPB.c */
void AXSetVoiceSrcType(AXVPB* p, u32 type);

#endif
