#ifndef DATA_LBL_17_DATA_63D20_H
#define DATA_LBL_17_DATA_63D20_H

#include "types.h"
#include "rel/interview/cam_params.h"

typedef struct {
    u8 pad_0[0x80];
    CamParams cam;
    u8 pad_A4[0x58];
} Data_lbl_17_data_63D20;
extern Data_lbl_17_data_63D20 lbl_17_data_63D20;

#endif
