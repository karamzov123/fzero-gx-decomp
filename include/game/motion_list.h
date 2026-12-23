#ifndef GAME_MOTION_LIST_H
#define GAME_MOTION_LIST_H

#include "types.h"
#include "game/skeleton.h"

/* Recovered from motasglist_eval_node construction and motasglist_bind_data name binding.
 * MotaList is the accessed 0x50-byte prefix of a 0x60-byte allocation. */
typedef struct MotaSignal {
    u16 value0;
    u16 value2;
    s16 value4;
    u16 pad6;
    u32 value8;
} MotaSignal;

typedef struct MotaEntry {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u16 unk_10;
    u16 unk_12;
    f32 unk_14;
    f32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 *unk_28;
    u32 unk_2C;
    u32 unk_30;
} MotaEntry;

typedef struct MotaTrack {
    u8 *unk_00;
    MotaEntry *unk_04;
    u16 unk_08;
    u16 unk_0A;
} MotaTrack;

typedef struct MotaList {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    MotionArchive *motions;
    Skeleton *skeleton;
    MotaEntry *unk_0C;
    u16 unk_10;
    u16 unk_12;
    u8 *unk_14;
    u32 unk_18;
    u16 *skeleton_file;
    u8 *unk_20;
    u16 unk_24;
    u8 unk_26;
    u8 unk_27;
    MotaTrack *unk_28;
    MotaSignal *unk_2C;
    MotaSignal *unk_30;
    MotaTrack *unk_34;
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
    u32 unk_44;
    u16 unk_48;
    u16 unk_4A;
    u8 unk_4C;
} MotaList;

#endif  // GAME_MOTION_LIST_H
