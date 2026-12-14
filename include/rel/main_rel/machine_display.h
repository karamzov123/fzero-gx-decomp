#ifndef REL_MAIN_REL_MACHINE_DISPLAY_H
#define REL_MAIN_REL_MACHINE_DISPLAY_H

#include "types.h"

extern const s16 lbl_1_rodata_8558[42]; /* Vertical offsets by machine */
extern const u32 lbl_1_rodata_85AC[15]; /* Image IDs */
extern const u32 lbl_1_rodata_9194[10];

void fn_1_135894(s16 x, s16 y, u32 format, s16 index, s16 language, s16 slot,
                 int variant, f32 scale_x, f32 scale_y);
void fn_1_1358BC(s16 x, s16 y, int format, s16 index, f32 scale_x, f32 scale_y,
                 s16 language, s16 body, s16 cockpit, s16 booster, f32 z);
void fn_1_135D7C(s16 x, s16 y, u32 format, s16 index, f32 scale_x, f32 scale_y,
                 s16 language, s16 slot, int variant, f32 z);
void fn_1_13EDDC(s16 x, s16 y, s16 index, s16 slot, s32 cached);

#endif
