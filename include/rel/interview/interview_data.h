#ifndef REL_INTERVIEW_DATA_H
#define REL_INTERVIEW_DATA_H

#include "types.h"
#include "rel/interview/cam_params.h"

/* seventeen s32 frame/state thresholds, read by name at their offsets */
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
} InterviewThresholds;

typedef struct {
    u8 pad_0[0xB0];
    CamParams cam;
    u8 pad_D4[0x7C];
} InterviewCamBlockBD0;

typedef struct {
    u8 pad_0[0x80];
    CamParams cam;
    u8 pad_A4[0x58];
} InterviewCamBlockD20;

typedef struct {
    u8 *at_0;
    void (*at_4)(void);
    void (*at_8)(void);
    void (*at_C)(void);
    u8 *at_10;
    void (*at_14)(void);
    void (*at_18)(void);
    void (*at_1C)(void);
} InterviewSceneTable;

extern InterviewThresholds lbl_17_data_63058;
extern u8 *lbl_4_data_630C0[4];
extern u8 *lbl_4_data_63150[16];
extern u8 *lbl_17_data_63190[656];
extern InterviewCamBlockBD0 lbl_17_data_63BD0;
extern InterviewCamBlockD20 lbl_17_data_63D20;
extern InterviewSceneTable lbl_17_data_63E30;

#endif
