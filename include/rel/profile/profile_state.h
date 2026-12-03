#ifndef REL_PROFILE_PROFILE_STATE_H
#define REL_PROFILE_PROFILE_STATE_H

#include "types.h"

struct ProfileSub {
    u8 *handle;
    s16 id;
    u8 pad6[0x4E8 - 6];
};

struct ProfileState {
    u16 unk_0;
    u16 unk_2;
    u32 flags;
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0x30 - 0xE];
    s16 unk_30;
    u8 pad_32[0x4C - 0x32];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 busy;
    s16 cursor;
    u32 unk_5C;
    u32 unk_60;
    void *(*unk_64)(void);
    u32 unk_68;
    struct ProfileSub subs[3];
    u8 pad_F24[0x140C - 0xF24];
};

extern struct ProfileState lbl_1_bss_8B614;
void fn_16_96C(void);

#endif
