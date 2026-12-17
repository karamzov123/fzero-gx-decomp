#ifndef GAME_MACHINE_RECORD_H
#define GAME_MACHINE_RECORD_H

#include "types.h"
#include "game/vec3.h"

/* What a race needs to know about an entrant's machine. Replays store this block without the rest of the record. */
typedef struct MachineEntrant {
    u8 unk_0;
    u8 car;           /* 0x1: selected machine number, 41 and up for garage machines */
    u8 color;         /* 0x2: one bit, colour n is 1 << n */
    u8 emblem_count;  /* 0x3: at most 4 */
    u8 unk_4;
    u8 unk_5;
    u8 name[5];       /* 0x6 */
    u8 level;         /* 0xB */
} MachineEntrant;     /* 0xC */

/* A viewpoint, used both for a camera and for the direction an emblem is projected from. */
typedef struct EmblemView {
    Vec3 eye;
    Vec3 target;
} EmblemView;

typedef struct MachineEmblem {
    s16 part;
    u8 pad_2[2];
    u32 flags;            /* 0x04: bit 31 = used */
    S16Vec3 rot;          /* 0x08 */
    u8 pad_E[2];
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0xD];
    u8 unk_25;
    u8 pad_26[2];
    EmblemView view;      /* 0x28 */
    f32 unk_40;
    f32 unk_44;
    u8 pad_48[0x18];
    u8 image[0x2000];     /* 0x60 */
} MachineEmblem;          /* 0x2060 */

typedef struct MachinePart {
    u8 id;
    u8 pad_1[3];
    u32 colors[1];
} MachinePart;

/* A garage machine (0x81C0 bytes). fn_1_36AD0 returns the four players' machines, fn_1_12F118 those or the garage's
 * nine. flags: 0x80000000 = in use, 0x40000000 = built from parts; without the second one `car` is the number of a
 * stock machine. */
typedef struct MachineRecord {
    u32 flags;                 /* 0x0000 */
    MachineEntrant entrant;    /* 0x0004 */
    u8 pad_10[0x10];
    MachineEmblem emblems[4];  /* 0x0020 */
    u8 car;                    /* 0x81A0 */
    u8 pad_81A1[3];
    MachinePart parts[3];      /* 0x81A4: body, cockpit, booster */
    u8 pad_81BC[4];
} MachineRecord;

#endif
