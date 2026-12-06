#ifndef GAME_MAIN_REL_PHYS_TYPES_H
#define GAME_MAIN_REL_PHYS_TYPES_H

// Record layouts of phys.c that more than one of its blocks needs (the noprologue blocks cannot
// see the file prologue, so each used to carry an identical private copy). Hand-owned (librarian).

#include "types.h"
#include "game/vec3.h"

typedef struct {
    u8 pad_0[0x7C];
    Vec3 unk_7C;
    u8 pad_88[0x3EC];
    s8 unk_474;
} E3C38Car;

typedef struct {
    u8 pad_0[0x4];
    f32 unk_4;
    u8 pad_8[0x14];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    Vec3 unk_2C;
    Vec3 unk_38;
    Vec3 unk_44;
    f32 unk_50;
    Vec3 unk_54;
    Vec3 unk_60;
    Vec3 unk_6C;
    Vec3 unk_78;
    f32 unk_84;
    u8 pad_88[0xC];
    Vec3 unk_94;
    Vec3 unk_A0;
    u8 unk_AC[0x10];
    u32 unk_BC;
    u32 unk_C0;
    u8 unk_C4[0x30];
    u8 unk_F4[0xC];
    u8 unk_100[0x1C];
    Vec3 unk_11C;
    Vec3 unk_128;
    u8 pad_134[0x4];
    u64 unk_138;
    u8 pad_140[0x4];
    u32 unk_144;
    u32 unk_148;
    u32 unk_14C;
    u32 unk_150;
    u8 pad_154[0x4];
    u32 unk_158;
    u8 pad_15C[0x4C];
} E3C38Obj;

typedef struct {
    u8 pad_0[0x8];
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0xA];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    Vec3 unk_2C;
    Vec3 unk_38;
    Vec3 unk_44;
    f32 unk_50;
    Vec3 unk_54;
    Vec3 unk_60;
    Vec3 unk_6C;
    Vec3 unk_78;
    f32 unk_84;
    Vec3 unk_88;
    u8 pad_94[0x30];
    u8 unk_C4[0x30];
    Vec3 unk_F4;
    u8 pad_100[0x28];
    Vec3 unk_128;
    u8 pad_134[0x4];
    u64 unk_138;
    u8 pad_140[0x4];
    u32 unk_144;
    u32 unk_148;
    u32 unk_14C;
    u32 unk_150;
    u8 pad_154[0x4];
    u32 unk_158;
    u8 pad_15C[0x44];
    f32 unk_1A0;
    f32 unk_1A4;
} E5CC4Obj;

typedef struct LocalStruct {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u8 pad_3C[0x1C];
} LocalStruct;

typedef struct {
    u8 pad[0x138];
    u64 flags;
} Obj;

typedef struct {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0xC];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
} PhysDebugObj;

typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    u32 field_60;
} Sig_fn_1_8D168_Fn1_8D168State;

typedef struct {
    f32 value0;
    f32 value1;
    f32 value2;
} Sig_fn_8006F828_Fn8006F828Data;

typedef struct StringValueEntry {
    u32 value;
    const u8* string;
} StringValueEntry;

typedef struct StringValueTable {
    s32 count;
    u32 unused;
    StringValueEntry* entries;
} StringValueTable;

#endif  // GAME_MAIN_REL_PHYS_TYPES_H
