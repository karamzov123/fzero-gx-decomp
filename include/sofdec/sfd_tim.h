#ifndef SOFDEC_SFD_TIM_H
#define SOFDEC_SFD_TIM_H

#include "types.h"

typedef struct SfdTimeCode {
    s32 frame_rate_code;
    s32 drop_frame;
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 frames;
    s32 frame_offset;
} SfdTimeCode;

extern const s32 lbl_12_rodata_E10[9];
void SFTIM_Tc2Time(SfdTimeCode *timecode, s32 *value, s32 *scale);

#endif
