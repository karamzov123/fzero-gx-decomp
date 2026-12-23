#ifndef GAME_MAIN_REL_PARTS_H
#define GAME_MAIN_REL_PARTS_H

#include "types.h"

/* Body, cockpit and booster indices. The loader skips -1 and uses one bit
 * per level of detail. Consecutive requests are 0x10 bytes apart. */
typedef struct PartSelection {
    s16 indices[3];
    u32 lod_mask;
    u8 pad_C[4];
} PartSelection;

typedef struct CarPartLod {
    u32 unk_0;
    struct CarModel *unk_4;
    struct CarModel **unk_8;
} CarPartLod;

/* Three 0x360-byte records per vehicle. fn_1_818BC assigns each machine
 * 0xA20 bytes of lbl_1_bss_6D840. The loader fills the first four LODs. */
typedef struct CarPart {
    s16 index;
    u8 pad_2[0x1E];
    u8 data[0x320];
    void *unk_340;
    CarPartLod *unk_344[6];
    u8 pad_35C[4];
} CarPart;

/* The body, cockpit and booster of one machine. */
typedef CarPart MachineParts[3];

/* The stock parts, 25 machines. Retail reserves 0x20 bytes more than they need. */
typedef struct CustomizeStockParts {
    MachineParts machines[25];
    u8 pad_FD20[0x20];
} CustomizeStockParts;

struct MachineRecord;

void fn_1_14D728(PartSelection *selection, CarPart *parts);
void fn_1_14D8DC(PartSelection *selections, CarPart *parts, s16 count);
void fn_1_14D994(CarPart *parts, u32 lod_mask, int load_texture);
void fn_1_14DB48(struct MachineRecord *record, CarPart *parts, u32 lod_mask);
void fn_1_14DBCC(CarPart *parts);
void fn_1_14DC68(CarPart *parts, s16 count);
/* The attachment points in the body's model: the first and the second of them. */
void *fn_1_14DD68(CarPart *parts);
void *fn_1_14DDF4(CarPart *parts);
/* Drawing: the body supplies the cockpit and booster attachment points. */
void fn_1_14DE80(CarPart *parts, void **cockpit, void **booster, s16 index, f32 alpha);
void fn_1_14DEA4(CarPart *parts, void **cockpit, void **booster, s16 index, f32 alpha);
void fn_1_14E054(CarPart *parts, void *origin, s16 index, f32 alpha);
void fn_1_14E078(CarPart *parts, void *origin, s16 index, f32 alpha);
void fn_1_14E198(CarPart *parts, void *origin, s16 index, f32 alpha);
void fn_1_14E1BC(CarPart *parts, void *origin, s16 index, f32 alpha);
void fn_1_14E2DC(CarPart *parts, s16 lod, f32 alpha);
void fn_1_14E5E4(CarPart *parts, s16 lod, f32 alpha);

#endif
