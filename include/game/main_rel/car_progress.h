#ifndef GAME_MAIN_REL_CAR_PROGRESS_H
#define GAME_MAIN_REL_CAR_PROGRESS_H

#include "types.h"
#include "game/vec3.h"

/* a lap time: frame count, fraction and the minutes / seconds / milliseconds it reads as */
typedef struct CarTime {
    u32 frames;
    f32 frac;
    u8 min;
    u8 sec;
    u16 ms;
} CarTime;

/* the race progress record a body's unk_49C points to (fn_1_83070 allocates 0x1FC bytes) */
typedef struct CarProgress {
    u8 pad_0[0x30];
    f32 unk_30;
    f32 unk_34;
    u8 pad_38[0x4];
    f32 unk_3C;
    f32 unk_40;
    u8 pad_44[0xC];
    Vec3 unk_50;
    Vec3 unk_5C;
    f32 unk_68;
    f32 unk_6C;
    u8 pad_70[0xC];
    u32 unk_7C;
    s32 unk_80;
    f32 unk_84;
    s32 unk_88;
    s32 unk_8C;
    s32 *unk_90;
    f32 *unk_94;
    s32 unk_98;
    s32 unk_9C[4];
    Vec3 unk_AC;
    s32 unk_B8[4];
    f32 unk_C8[4];
    s32 unk_D8[4];
    f32 unk_E8[4];
    f32 unk_F8;
    f32 unk_FC;
    f32 unk_100;
    u16 unk_104;
    u8 pad_106[0x2];
    f32 unk_108;
    s32 unk_10C;
    s32 unk_110;
    s8 unk_114;
    u8 unk_115;
    u8 unk_116;
    u8 unk_117;
    s32 unk_118;
    s32 unk_11C;
    s32 unk_120[4];
    f32 unk_130[4];
    s32 unk_140;
    f32 unk_144;
    Vec3 unk_148;
    s32 unk_154;
    s32 unk_158;
    u32 unk_15C;
    CarTime unk_160[9];
    CarTime unk_1CC;
    CarTime unk_1D8;
    CarTime unk_1E4;
    Vec3 unk_1F0;
} CarProgress;

#endif
