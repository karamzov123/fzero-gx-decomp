#ifndef REL_CUSTOMIZE_CUSTOMIZE_STATE_H
#define REL_CUSTOMIZE_CUSTOMIZE_STATE_H

#include "types.h"
#include "game/main_rel/parts.h"

/* The customize scene's shared state, defined in customize.c. */
typedef struct CustomizeState {
    u32 flags;
    s16 unk_4;
    s16 controller;
    s16 index;
    s16 language; /* 5 is Japanese, 0 English */
    s16 unk_C;
    s16 choice[11]; /* indexed by unk_C */
    u32 status;     /* 0x80000000 while a transition runs, the lower bits say which */
    s16 unk_28;
    s16 timer; /* of the transition, out of duration; negative for one that moves back */
    s16 duration;
    u8 pad_2E[2];
} CustomizeState;

/* an entry record */
typedef struct CustomizeEntry {
    u8 pad_0[0x324];
    s32 value;
    u8 pad_328[0x68];
    u32 flags;
    u8 pad_394[0xC];
    CarPart *unk_3A0;
    void *unk_3A4;
    u8 pad_3A8[0x12];
    s16 unk_3BA;
    u8 pad_3BC[0x84];
} CustomizeEntry;

/* a machine model being shown */
typedef struct CustomizeModel {
    CustomizeEntry *entry;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_C;
    u8 pad_10[0x10420 - 0x10];
    u32 unk_10420;
    int (*unk_10424)(void *);
    void (*unk_10428)(void *, void *, f32);
    void (*unk_1042C)(void *, void *);
    u8 pad_10430[0x10];
} CustomizeModel;

/* a part record of the shop, filled by fn_1_14E9E4 */
typedef struct CustomizeItem {
    s16 id;
    s16 kind;
    f32 weight;
    s16 grade;
    s16 cost;
    u8 pad_C[4];
} CustomizeItem;

extern CustomizeState lbl_3_bss_F0;
extern CustomizeEntry *lbl_3_bss_20854;
extern CustomizeEntry lbl_3_bss_20860[4];
extern CustomizeModel lbl_3_bss_2C7C0[4];
extern CustomizeItem lbl_3_bss_6D8C0[75];
extern CustomizeItem lbl_3_bss_7E6F0[75];

#endif
