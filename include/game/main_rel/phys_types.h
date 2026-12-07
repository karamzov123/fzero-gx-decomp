#ifndef GAME_MAIN_REL_PHYS_TYPES_H
#define GAME_MAIN_REL_PHYS_TYPES_H

// Record layouts of phys.c that more than one of its blocks needs (the noprologue blocks cannot
// see the file prologue, so each used to carry an identical private copy). Hand-owned (librarian).

#include "types.h"
#include "game/vec3.h"
#include "game/main_rel/car_types.h"

/* One 0x1A8-byte entry of the six physics tables at lbl_1_bss_7AE88. Every phys.c view of it (the
 * collision, landing, hit and debug blocks) is this record; fields are named by offset. */
typedef struct PhysObj {
    u32 unk_0;
    f32 unk_4;
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10[4];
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
    Vec3 unk_94;
    Vec3 unk_A0;
    s32 unk_AC[4];
    u32 unk_BC;
    u32 unk_C0;
    f32 unk_C4[3][4];
    Vec3 unk_F4;
    s32 unk_100[4];
    Vec3 unk_110;
    Vec3 unk_11C;
    Vec3 unk_128;
    u8 pad_134[0x4];
    u64 unk_138;
    u32 unk_140;
    void *unk_144;
    u32 unk_148;
    u32 unk_14C;
    u32 unk_150;
    u32 unk_154;
    u32 unk_158;
    s32 unk_15C;
    s32 *unk_160;
    Vec3 *unk_164;
    Vec3 *unk_168;
    Vec3 *unk_16C;
    Vec3 unk_170;
    u8 pad_17C[0x24];
    f32 unk_1A0;
    f32 unk_1A4;
} PhysObj;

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

/* Callees whose retail definitions live outside phys.c; one declaration for every block. */
typedef void (*Cb)(const char *, ...);
extern void fn_80008BEC(void *dest, int value, u32 size);
/* fn_8006F828 takes (point, out, f32 scale) but phys.c's callers leave f1 alone, and lbl_8006DCA4 (an
 * asm kernel reading the locked cache) takes nothing while its callers still pass r3/r4: both stay
 * unprototyped, as retail calls them. */
extern void fn_8006F828();
extern void lbl_8006DCA4();
extern void fn_1_E4A38(PhysObj *base, u16 x, u16 y, Cb cb);

/* Views over the retail .bss objects of the phys TU, 0x7AE88..0x7B14C. Retail holds these as separate
 * scalars (lbl_1_bss_7AE88 .. lbl_1_bss_7AEB4: six {table pointer u32, entry count s16} pairs, then the
 * lbl_1_bss_7AEB8 flag word and the 0x290-byte lbl_1_bss_7AEBC block) addressed off one base register.
 * The units that are not yet merged into the TU reach them through these overlays of the first object. */
typedef struct {
    u8 pad_0[0x554];
    f32 unk_554;
    u8 pad_558[0x24];
    f32 unk_57C;
    u8 pad_580[0x6C];
    f32 unk_5EC;
    u8 pad_5F0[0x14EC];
    f32 unk_1ADC;
    u8 pad_1AE0[0x24];
    f32 unk_1B04;
    u8 pad_1B08[0x6C];
    f32 unk_1B74;
    u8 pad_1B78[0xAFC];
    f32 unk_2674;
    u8 pad_2678[0x24];
    f32 unk_269C;
    u8 pad_26A0[0x6C];
    f32 unk_270C;
    u8 pad_2710[0x508C];
    f32 unk_779C;
    u8 pad_77A0[0x24];
    f32 unk_77C4;
    u8 pad_77C8[0x6C];
    f32 unk_7834;
} Obj_1_bss_7AE88_At10;

typedef struct {
    u32 unk_0;
    s16 unk_4;
    u8 pad_6[0x2];
    u32 unk_8;
    s16 unk_C;
    u8 pad_E[0x2];
    Obj_1_bss_7AE88_At10 *unk_10;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    s16 unk_1C;
    u8 pad_1E[0x2];
    u32 unk_20;
    s16 unk_24;
    u8 pad_26[0x2];
    u32 unk_28;
    s16 unk_2C;
    u8 pad_2E[0x2];
} Obj_1_bss_7AE88;

/* lbl_1_bss_7AEBC: the 0x290-byte block behind the lbl_1_bss_7AEB8 flag word. */
typedef struct PhysScreenBlock {
    f32 mtx[10][12];
    s16 count;
    u8 pad_1E2[0x6];
    f32 unk_1E8;
    f32 unk_1EC;
    f32 unk_1F0;
    f32 unk_1F4;
    f32 unk_1F8;
    f32 unk_1FC;
    f32 unk_200;
    f32 unk_204;
    f32 unk_208;
    u8 unk_20C[0x30];
    u16 unk_23C;
    u16 unk_23E;
    u32 unk_240;
    u8 pad_244[0xC];
    f32 unk_250;
    f32 unk_254;
    f32 unk_258;
    f32 unk_25C;
    u8 pad_260[0xC];
    u32 unk_26C;
    u8 unk_270[0x20];
} PhysScreenBlock;

/* The flag word and the block as one object, for the units that are not yet merged into the TU. */
typedef struct PhysScreenState {
    u32 flags;
    PhysScreenBlock block;
} PhysScreenState;

#endif  // GAME_MAIN_REL_PHYS_TYPES_H
