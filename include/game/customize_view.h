#ifndef GAME_CUSTOMIZE_VIEW_H
#define GAME_CUSTOMIZE_VIEW_H

#include "types.h"

/* One of the customize screens' model views (0x64 bytes), which car.c's fn_1_8CED0..fn_1_8D3F8 set up and draw. */
typedef struct CustomizeView {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x10];
    f32 unk_20;
    f32 unk_24;
    u8 pad_28[0x10];
    u8 unk_38;
    u8 pad_39[0xF];
    f32 unk_48;
    u8 pad_4C[0xC];
    u32 unk_58;
    u8 pad_5C[0x8];
} CustomizeView;

extern CustomizeView lbl_3_bss_241E0[4];

#endif
