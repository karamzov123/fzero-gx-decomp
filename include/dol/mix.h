#ifndef DOL_MIX_H
#define DOL_MIX_H

#include "types.h"
#include "dolphin/axart.h"

/* dol/mix/mix.c */
void MIXInit(void);
void MIXQuit(void);
void MIXSetSoundMode(u32 mode);
u32 MIXGetSoundMode(void);
void MIXInitChannel(AXVPB *voice, u32 mode, int input, int aux_a, int aux_b, int pan, int surround_pan, int fader);
void MIXReleaseChannel(AXVPB *p);
void MIXSetInput(AXVPB *p, s32 dB);
s32 MIXGetInput(AXVPB *p);
void MIXAuxAPostFader(AXVPB *p);
void MIXAuxAPreFader(AXVPB *p);
void MIXSetAuxA(AXVPB *p, s32 dB);
void MIXAuxBPostFader(AXVPB *p);
void MIXAuxBPreFader(AXVPB *p);
void MIXSetAuxB(AXVPB *p, s32 dB);
void MIXSetPan(AXVPB *p, s32 pan);
void MIXSetSPan(AXVPB *p, s32 pan);
void MIXSetFader(AXVPB *p, s32 dB);
void MIXUpdateSettings(void);

#endif
