#ifndef DATA_LBL_17_DATA_63BD0_H
#define DATA_LBL_17_DATA_63BD0_H

#include "types.h"
#include "rel/interview/cam_params.h"

typedef struct {
    u8 pad_0[0xB0];
    CamParams cam;
    u8 pad_D4[0x7C];
} Data_lbl_17_data_63BD0;
extern Data_lbl_17_data_63BD0 lbl_17_data_63BD0;

#endif
