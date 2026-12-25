#ifndef GAME_MAIN_REL_PARTS_H
#define GAME_MAIN_REL_PARTS_H

#include "dol/av_model_archive.h"
#include "types.h"
#include "game/main_rel/car_fmi.h"

/* Body, cockpit and booster indices. The loader skips -1 and uses one bit
 * per level of detail. Consecutive requests are 0x10 bytes apart. */
typedef struct PartSelection {
    s16 indices[3];
    u32 lod_mask;
    u8 pad_C[4];
} PartSelection;

/* The model that carries a machine's emblems, at one level of detail. A stock machine has one row of six,
 * a custom machine one row per part. */
typedef struct CarEmblemModel {
    AvModelArchive *model;
    struct AvTextureList *textures;
} CarEmblemModel;

/* Three 0x360-byte records per vehicle. car_load_race_cars assigns each machine
 * 0xA20 bytes of car_part_buffers. The loader fills the first four LODs. */
typedef struct CarPart {
    s16 index;
    u8 pad_2[0x1E];
    CarFmi fmi;
    struct AvTextureList *textures;
    AvModelArchive *lods[6];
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

void parts_load_car(PartSelection *selection, CarPart *parts);
void parts_load_cars(PartSelection *selections, CarPart *parts, s16 count);
void parts_load_all(CarPart *parts, u32 lod_mask, int parts_load_common_texture);
void parts_load_custom_car(struct MachineRecord *record, CarPart *parts, u32 lod_mask);
void parts_free_car(CarPart *parts);
void parts_free_cars(CarPart *parts, s16 count);
/* The attachment points in the body's model: the first and the second of them. */
Vec3 *parts_get_cockpit_point(CarPart *parts);
Vec3 *parts_get_booster_point(CarPart *parts);
/* Drawing: the body supplies the cockpit and booster attachment points. */
void parts_draw_body(CarPart *parts, void **cockpit, void **booster, s16 index, f32 alpha);
void parts_draw_body_immediate(CarPart *parts, void **cockpit, void **booster, s16 index, f32 alpha);
void parts_draw_cockpit(CarPart *parts, void *origin, s16 index, f32 alpha);
void parts_draw_cockpit_immediate(CarPart *parts, Vec3 *origin, s16 index, f32 alpha);
void parts_draw_booster(CarPart *parts, void *origin, s16 index, f32 alpha);
void parts_draw_booster_immediate(CarPart *parts, Vec3 *origin, s16 index, f32 alpha);
void parts_draw_car(CarPart *parts, s16 lod, f32 alpha);
void parts_draw_car_immediate(CarPart *parts, s16 lod, f32 alpha);

#endif
