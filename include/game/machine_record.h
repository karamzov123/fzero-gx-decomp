#ifndef GAME_MACHINE_RECORD_H
#define GAME_MACHINE_RECORD_H

#include "types.h"
#include "game/vec3.h"

/* What a race needs to know about an entrant's machine. Replays store this block without the rest of the record. */
typedef struct MachineEntrant {
    u8 cleared_lead_byte;
    u8 car;           /* 0x1: selected machine number, 41 and up for garage machines */
    u8 color;         /* 0x2: one bit, colour n is 1 << n */
    u8 emblem_count;  /* 0x3: at most 4 */
    u8 part_count;
    u8 cleared_byte;
    u8 name[5];       /* 0x6 */
    u8 balance;         /* 0xB */
} MachineEntrant;     /* 0xC */

/* A viewpoint, used both for a camera and for the direction an emblem is projected from. */
typedef struct EmblemView {
    Vec3 eye;
    Vec3 target;
} EmblemView;

/* MachineEmblem.flags */
#define EMBLEM_IN_USE 0x80000000

/* MachineRecord.flags */
#define MACHINE_IN_USE 0x80000000
#define MACHINE_FROM_PARTS 0x40000000  /* without it `car` is the number of a stock machine */

typedef struct MachineEmblem {
    s16 part;
    u8 pad_2[2];
    u32 flags;            /* 0x04: EMBLEM_* */
    S16Vec3 rot;          /* 0x08 */
    u8 pad_E[2];
    f32 facing_mask_scale;
    f32 facing_mask_offset;
    u8 pad_18[0xD];
    u8 unused_byte;
    u8 pad_26[2];
    EmblemView view;      /* 0x28 */
    f32 size_x;
    f32 size_y;
    u8 pad_48[0x18];
    u8 image[0x2000];     /* 0x60 */
} MachineEmblem;          /* 0x2060 */

typedef struct MachinePart {
    u8 id;
    u8 pad_1[3];
    u32 colors[1];
} MachinePart;

/* A garage machine (0x81C0 bytes). game_get_machine_records_ptr returns the four players' machines, sels_get_machine_records those or the garage's
 * nine. */
typedef struct MachineRecord {
    u32 flags;                 /* 0x0000: MACHINE_* */
    MachineEntrant entrant;    /* 0x0004 */
    u8 pad_10[0x10];
    MachineEmblem emblems[4];  /* 0x0020 */
    u8 car;                    /* 0x81A0 */
    u8 pad_81A1[3];
    MachinePart parts[3];      /* 0x81A4: body, cockpit, booster */
    u8 pad_81BC[4];
} MachineRecord;

#endif
