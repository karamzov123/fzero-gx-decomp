#ifndef GAME_MACHINE_PARAMETERS_H
#define GAME_MACHINE_PARAMETERS_H

#include "types.h"
#include "game/vec3.h"

/* A machine's handling parameters. Custom parts use the same record; fn_1_14F6F8 combines three of them into one. */
typedef struct MachineParameterRecord {
    const char *name;
    f32 weight;          /* 0x04: kg */
    f32 unk_8;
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
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    u8 unk_48;
    u8 unk_49;
    u8 pad_4A[2];
    f32 unk_4C;
    f32 unk_50;
    Vec3 wheel_pos[4];   /* 0x54 */
    Vec3 point_pos[4];   /* 0x84 */
} MachineParameterRecord; /* 0xB4 */

typedef struct MachineParameterTable {
    MachineParameterRecord entries[41];
    u8 tail_1CD4[0x38C]; /* Measured zero-filled storage, not compiler padding. */
} MachineParameterTable;

extern MachineParameterTable lbl_1_data_28060;

#endif
