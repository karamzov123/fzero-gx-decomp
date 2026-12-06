#ifndef REL_INTERVIEW_PAD_STATUS_H
#define REL_INTERVIEW_PAD_STATUS_H

#include "types.h"

/* lbl_1_bss_D58: .bss size 0x18, the button record of the pad (same layout main_rel/game.h declares, same guard) */
#ifndef FZGX_TYPEDEF_Obj_1_bss_D58
#define FZGX_TYPEDEF_Obj_1_bss_D58
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x4];
    u16 unk_10;
    u16 unk_12;
    u8 pad_14[0x4];
} Obj_1_bss_D58;
#endif
extern Obj_1_bss_D58 lbl_1_bss_D58;

#endif
