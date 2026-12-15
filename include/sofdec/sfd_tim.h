#ifndef SOFDEC_SFD_TIM_H
#define SOFDEC_SFD_TIM_H

typedef struct SfdTimeCode {
    int frame_rate_code;
    int drop_frame;
    int hours;
    int minutes;
    int seconds;
    int frames;
    int frame_offset;
} SfdTimeCode;

extern const int lbl_12_rodata_E10[9];
void SFTIM_Tc2Time(SfdTimeCode *timecode, int *value, int *scale);

#endif
