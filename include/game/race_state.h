#ifndef GAME_RACE_STATE_H
#define GAME_RACE_STATE_H

#include "types.h"
#include "layout_check.h"
#include "game/race_result.h"
#include "game/game_progress.h"

/* The running race (lbl_1_bss_3C30, main_rel .bss, owned by game.c): the rules the mode chose, the racers' order and
 * records, and the steps the mode installs. fn_1_3EFF0 registers the function that installs them; fn_1_3EF14 copies
 * the whole state out. It holds pointers, so a copy or view must use this type. */

struct CarBody;
typedef struct RaceState RaceState;
typedef u32 (*GameStepFn)(void *gs);
typedef int (*GameModeFn)(RaceState *gs);

struct RaceState {
    u32 unk_0;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E[30];
    void *unk_2C[30];
    u16 unk_A4;
    u8 unk_A6;
    u8 unk_A7;
    GameStepFn unk_A8;
    GameStepFn unk_AC;
    GameStepFn unk_B0;
    GameStepFn unk_B4;
    GameStepFn unk_B8;
    GameStepFn unk_BC;
    u32 (*unk_C0)();
    s32 (*unk_C4)(void);
    GameStepFn unk_C8;
    GameModeFn unk_CC;
    void (*unk_D0)(struct RaceState *, struct CarBody *);
    GamePlayer unk_D4[30];
    u8 unk_1394[32];
    u32 unk_13B4[8];
    u32 unk_13D4[8];
    u8 unk_13F4;
    u8 unk_13F5;
    u8 unk_13F6;
    u8 pad_13F7[0x1];
    u16 unk_13F8[5];
    u8 unk_1402;
    u8 unk_1403;
    u8 unk_1404;
    u8 unk_1405;
    u8 pad_1406[0x3E];
    TimeRecord unk_1444;
    u32 unk_1464;
    u8 unk_1468[4];
    u8 unk_146C;
    u8 unk_146D;
    u16 unk_146E;
    u8 unk_1470;
    u8 unk_1471;
    u8 unk_1472;
    u8 unk_1473;
    u32 unk_1474;
    u16 unk_1478[4];
    u32 unk_1480[4];
    s64 unk_1490;
    s64 unk_1498;
    s64 unk_14A0;
    u32 unk_14A8;
    u8 pad_14AC[0xC];
};

CHECK_OFFSET(RaceState, unk_A8, 0xA8);
CHECK_OFFSET(RaceState, unk_D4, 0xD4);
CHECK_SIZE(RaceState, 0x14B8);

#endif
