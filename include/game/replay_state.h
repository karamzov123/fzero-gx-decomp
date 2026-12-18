#ifndef GAME_REPLAY_STATE_H
#define GAME_REPLAY_STATE_H

#include "types.h"
#include "game/vec3.h"

#define REPLAY_INPUT_MAX 9300

typedef struct ReplayDriver {
    u8 human;
    u8 machine;
    u8 color;
    u8 level;
    u8 unk_4;
} ReplayDriver;

/* One recorded input run: a PadControl plus how many frames it repeats; requests holds the racer slot in its low bits. */
typedef struct ReplayInput {
    u8 requests;
    s8 steer;
    s8 accel;
    s8 brake;
    u8 pitch;
    u8 side;
    u8 count;
} ReplayInput;

/* Something worth showing that happened between two frames, with the racers' positions at both. */
typedef struct ReplayEvent {
    u32 first_frame : 15;
    u32 kind : 3;
    u32 index : 5;
    u32 value : 5;
    u32 : 4;
    u32 last_frame : 15;
    u32 count : 5;
    u32 result : 5;
    u32 stage : 5;
    u32 : 2;
    Vec3 begin[4];   /* 0x08 */
    Vec3 end[4];     /* 0x38 */
    Vec3 stage_begin; /* 0x68 */
    Vec3 stage_end;  /* 0x74 */
} ReplayEvent;       /* 0x80 */

/* A ReplayEvent unpacked by fn_1_F45CC. */
typedef struct ReplayEventInfo {
    u16 first_frame;
    u16 last_frame;
    u8 kind;
    u8 index;
    u8 count;
    u8 result;
    u8 stage;
    u8 pad_9[3];
    Vec3 begin[4];   /* 0x0C */
    Vec3 end[4];     /* 0x3C */
    Vec3 stage_begin; /* 0x6C */
    Vec3 stage_end;  /* 0x78 */
} ReplayEventInfo;   /* 0x84 */

typedef struct ReplayBuffer {
    ReplayDriver drivers[30];
    u32 unk_98;
    u32 unk_9C;
    u16 index;                             /* 0x000A0: input being written or played */
    u16 end;                               /* 0x000A2 */
    ReplayInput inputs[REPLAY_INPUT_MAX];  /* 0x000A4 */
    u16 event_count;                       /* 0x0FEF0 */
    u8 last[30];                           /* 0x0FEF2: each racer's fn_1_86810 value */
    u16 slots[30];                         /* 0x0FF10: each racer's latest event, 0xFFFF when none */
    ReplayEvent events[4];                 /* 0x0FF4C */
} ReplayBuffer;                            /* 0x1014C */

typedef struct ReplayState {
    u32 task;         /* 0x00: the ReplayInfoEncode or ReplayInfoDecode task */
    u32 frame;        /* 0x04 */
    u32 missed;       /* 0x08 */
    u32 unk_C;
    u32 capacity;     /* 0x10 */
    u32 unk_14;
    u8 player_count;  /* 0x18 */
    u8 playing;       /* 0x19 */
    u8 record_all;    /* 0x1A */
    u8 desynced;      /* 0x1B: a decoded event's position differs from the race */
    u8 repeat[4];     /* 0x1C */
    u8 buttons[4];    /* 0x20: last frame's requests */
    u8 done[4];       /* 0x24 */
    s32 active[4];    /* 0x28 */
    u8 unk_38[4];
    u8 unk_3C[4];
    ReplayBuffer *buffer;  /* 0x40 */
} ReplayState;        /* 0x44 */

extern ReplayState lbl_1_bss_7EFD8;

#endif
