#ifndef REL_MAIN_REL_RANK_ENTRIES_H
#define REL_MAIN_REL_RANK_ENTRIES_H

#include "types.h"

typedef struct {
    u32 total_time;
    u32 best_lap_time;
    char name[0x10];
    u16 max_speed;
    u8 car;
    u8 stock_car;
    u8 balance;
    u8 body;
    u8 cockpit;
    u8 booster;
    u8 copied_byte;
    u8 pad_21[7];
    f64 pad_28;
    u8 flag;
    u8 pad_31[7];
} RankEntry;

typedef struct {
    RankEntry entries[10];
    /* The remaining retail storage has no recovered field layout. */
    u8 unrecovered[0x248];
} SortedRankEntries;

extern SortedRankEntries ranking_sorted_entries;

#endif
