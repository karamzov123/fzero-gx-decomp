#ifndef REL_MAIN_REL_SEL_STATIC_H
#define REL_MAIN_REL_SEL_STATIC_H

#include "types.h"
#include "rel/main_rel/globals.h"

typedef struct {
    u8 pad_0[0x4];
    s16 player_num;
    u8 pad_6[0x8];
    s16 car;
    u8 pad_10[4];
    u8 color_bit;
    u8 pad_15[0xB];
} MachineMenuSlot;

typedef struct {
    MachineMenuSlot slots[4];
    u8 pad_80[0x14];
    u32 flags;
    u32 player_bits;
    u8 pad_9C[0x3];
    u8 balance[4];
} MachineMenu;

typedef struct {
    s16 state;
    u8 pad_2[0x1A];
} MachinePlayerState;

// Filled by sels_rob_arc_alloc, cleared by sels_rob_arc_free.
typedef struct {
    void *rob;
    s32 id;
} ArchiveHandleEntry;

typedef struct {
    ArchiveHandleEntry entries[12];
} RobArchiveTable;
extern RobArchiveTable load_rob;

typedef struct {
    u32 colors[4][4][3];
} CarColorSets;

extern CarColorSets sels_car_color_sets;
extern struct MachineRecord *sels_machine_records;
extern const char *sels_wait_motion_names[3];
extern char sels_str_task_machine_config_disp[23];
extern char sels_str_task_mini_stage_disp[19];

#endif  // REL_MAIN_REL_SEL_STATIC_H
