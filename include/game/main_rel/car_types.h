#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H

// The machine records shared by car_test.c and car.c (both carried identical copies of the model
// and texture types). lbl_1_bss_6D838 points to an array of CarBody, one per machine
// (fn_1_83070 allocates lbl_1_bss_6D84A * 0x620 bytes); lbl_1_bss_6D83C points to an array of
// Car (fn_1_82724 allocates count * 0x440 bytes), whose body member points into the CarBody
// array. car.c's functions used to view the two records (and the progress record a body's
// unk_49C points to) through some sixty private layouts; these are their union. Hand-owned
// (librarian).

#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"

typedef struct CarModelItem {
    u32 unk_0;
    u8 pad_4[0x1C];
} CarModelItem;

/* one model of a machine */
typedef struct CarModel {
    u8 pad_0[8];
    Vec3 center;
    f32 radius;
    u16 ntex;
    u8 pad_1A[0x26];
    CarModelItem items[1];
} CarModel;

typedef struct CarModelEntry {
    CarModel *model;
    char *name;
} CarModelEntry;

typedef struct CarModelInfo {
    s32 count;
    CarModel *model;
    CarModelEntry *entries;
} CarModelInfo;

/* one level of detail of a machine */
typedef struct CarLod {
    CarModel **models;
    CarModelInfo *info;
    s16 unk_8;
    u8 pad_A[0x2];
} CarLod;

typedef struct CarTex {
    u32 flags;
    u32 unk_4;
    u16 width;
    u16 height;
    u16 max_lod;
    u16 pad_e;
} CarTex;

typedef struct CarTexList {
    u32 count;
    CarTex *items;
    u32 unk_8;
} CarTexList;

#include "game/main_rel/parts.h"

/* a lap time: frame count, fraction and the minutes / seconds / milliseconds it reads as */
typedef struct CarTime {
    u32 frames;
    f32 frac;
    u8 min;
    u8 sec;
    u16 ms;
} CarTime;

/* the last two answers of a track query: cur and prev point at results[0] and results[1] and trade places */
typedef struct TrackResult {
    s32 count;
    u32 flags;
    s32 any;
    Vec3 unk_C;
    u32 unk_18;
    void *segments[4];      /* a track segment of any shape */
    f32 times[4];
    u32 masks[4];
    s32 ids[4];
} TrackResult;

CHECK_SIZE(TrackResult, 0x5C);

typedef struct TrackQuery {
    TrackResult *cur;
    TrackResult *prev;
    TrackResult results[2];
} TrackQuery;

/* key positions of the last ten track segments whose curves were evaluated (fn_1_18214) */
typedef struct CurveCache {
    u32 count;
    void *segments[10];
    s32 cursors[10][9];
} CurveCache;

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

/* one of the four corners of a body (0x5C bytes) */
typedef struct CarCorner {
    u32 unk_0;      /* 2: in contact with the ground */
    f32 unk_4;
    Vec3 unk_8;
    Vec3 unk_14;
    Vec3 unk_20;    /* position in the world */
    Vec3 unk_2C;    /* two normals of the track */
    Vec3 unk_38;
    f32 unk_44;     /* compression and length of the suspension */
    f32 unk_48;
    Vec3 unk_4C;    /* its force, and the magnitude */
    f32 unk_58;
} CarCorner;

/* one of four 0x30-byte records at CarBody+0x3B4 */
typedef struct CarSub3B4 {
    Vec3 unk_0;
    Vec3 unk_C;
    Vec3 unk_18;
    Vec3 unk_24;
} CarSub3B4;

/* the body state of a machine (0x620 bytes) */
typedef struct CarBody {
    u32 unk_0;
    s16 index;
    s16 unk_6;
    f32 mass;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    char name[0x20];
    u8 pad_5C[0x20];
    Vec3 pos;
    Vec3 unk_88;
    Vec3 vel;
    Vec3 unk_A0;
    f32 unk_AC;
    f32 unk_B0;
    f32 unk_B4;
    f32 unk_B8;
    f32 unk_BC;
    f32 unk_C0;
    f32 unk_C4;
    f32 unk_C8;
    f32 unk_CC;
    f32 unk_D0;
    f32 unk_D4;
    f32 unk_D8;
    f32 unk_DC;
    f32 unk_E0;
    f32 unk_E4;
    f32 unk_E8;
    f32 unk_EC[3][4];
    f32 unk_11C[3][4];
    f32 mtx[3][4];
    f32 unk_17C;
    f32 unk_180;
    f32 unk_184;
    s16 unk_188;
    u8 unk_18A;
    u8 unk_18B;
    f32 unk_18C;
    u32 unk_190;
    u16 unk_194;
    u8 unk_196;
    u8 unk_197;
    Vec3 unk_198;
    Vec3 unk_1A4;
    Vec3 unk_1B0;
    Vec3 unk_1BC;
    f32 unk_1C8;
    s32 unk_1CC;
    f32 unk_1D0;
    Vec3 unk_1D4;
    Vec3 unk_1E0;
    f32 unk_1EC;
    f32 unk_1F0;
    f32 unk_1F4;
    f32 unk_1F8;
    f32 unk_1FC;
    f32 unk_200;
    f32 unk_204;
    f32 unk_208;
    f32 unk_20C;
    u16 unk_210;
    u8 unk_212;
    u8 unk_213;
    u16 unk_214;
    u8 unk_216;
    u8 unk_217;
    u32 unk_218;
    u32 unk_21C;
    f32 unk_220;
    f32 unk_224;
    f32 unk_228;
    f32 unk_22C;
    f32 unk_230;
    f32 unk_234;
    f32 unk_238;
    f32 unk_23C;
    u8 unk_240;
    u8 unk_241;
    u8 pad_242[0x2];
    CarCorner unk_244[4];
    CarSub3B4 unk_3B4[4];
    s8 unk_474;
    s8 unk_475;             /* the player who drives it, -1 for the CPU */
    u8 unk_476;
    u8 unk_477;
    f32 unk_478;
    u32 unk_47C;
    u8 unk_480;
    u8 unk_481;
    u8 unk_482;
    u8 unk_483;
    void *unk_484;  /* the CPU driver's state */
    TrackQuery *unk_488[4];  /* one per corner */
    CurveCache *unk_498;
    CarProgress *unk_49C;
    u32 unk_4A0;
    u32 unk_4A4;
    u32 unk_4A8;
    f32 unk_4AC;
    s16 unk_4B0;
    u8 unk_4B2;
    u8 unk_4B3;
    Vec3 unk_4B4;
    u8 unk_4C0;
    u8 unk_4C1;
    u8 unk_4C2;
    u8 unk_4C3;
    u8 unk_4C4;
    u8 unk_4C5;
    u16 unk_4C6;
    Vec3 unk_4C8;
    f32 unk_4D4;
    f32 unk_4D8;
    f32 unk_4DC;
    u16 unk_4E0;
    u8 pad_4E2[0x2];
    Vec3 unk_4E4;
    Vec3 unk_4F0;
    u32 unk_4FC;
    Vec3 unk_500;
    u8 unk_50C;
    u8 unk_50D;
    u8 unk_50E;
    u8 unk_50F;
    f32 unk_510;
    u32 unk_514;
    f32 unk_518;
    f32 unk_51C;
    f32 unk_520[3][4];
    f32 unk_550[3][4];
    f32 unk_580;
    f32 unk_584;
    f32 unk_588;
    u32 unk_58C;
    u8 unk_590;
    u8 unk_591;
    u8 unk_592;
    u8 unk_593;
    f32 unk_594[3][4];
    f32 unk_5C4[4];
    f32 unk_5D4;
    u8 unk_5D8;
    u8 unk_5D9;
    u16 unk_5DA;
    u8 pad_5DC[0x4];
    f32 unk_5E0[3][4];
    f32 unk_610;
    s8 unk_614;
    u8 pad_615[0x7];
    u32 unk_61C;
} CarBody;

CHECK_SIZE(CarBody, 0x620);

/* run on each machine as it is set up (fn_1_83858) */
typedef void (*CarHook)(CarBody *car);

/* a 0x14-byte record of a machine; the first 12 bytes are copied out as a vector */
typedef struct CarJoint {
    Vec3 unk_0;
    u8 pad_C[0x8];
} CarJoint;

/* one machine (0x440 bytes) */
typedef struct Car {
    u8 pad_0[2];
    s8 limit;
    u8 pad_3[0x205];
    CarJoint unk_208[14];
    s16 index;
    u8 pad_322[0x2];
    s32 unk_324;
    s8 kind;
    u8 pad_329[3];
    CarBody *body;
    u8 *parts;
    CarLod lods[6];
    CarTexList *tex[4];
    u8 lod_mask;
    u8 pad_38D[0x3];
    u32 unk_390;
    struct Driver *drivers[3];  /* the driver who sits in it comes first (game/driver.h) */
    CarPart *unk_3A0;
    void *unk_3A4;
    u32 unk_3A8;
    f32 unk_3AC;
    u32 unk_3B0;
    f32 unk_3B4;
    s16 cv;
    s16 lod;
    s32 unk_3BC;
    void *unk_3C0[8];
    u32 unk_3E0[8];
    void *unk_400[5];
    u32 unk_414[5];
    u8 pad_428[0x18];
} Car;

#endif  // GAME_MAIN_REL_CAR_TYPES_H
