#include "types.h"
#pragma pack(1)
struct Entry { s32 unk_0; s16 unk_4; };
#pragma pack()
union {
    struct Entry entries[9];
    u8 raw[0x40];
} lbl_80164D20 __attribute__((aligned(32)));
s32 lbl_801A6B58;
s32 lbl_801A6B54;
s32 lbl_801A6B50;
s32 lbl_801A6B4C;
s32 lbl_801A6B48;
s32 lbl_801A6B44;
s32 lbl_801A6B40;
s32 lbl_801A6B3C;
s32 lbl_801A6B38;
/* --- dol/__AXGetStudio.c --- */

u32 __AXGetStudio(void) {
    return (u32)&lbl_80164D20;
}



extern void DCFlushRange(void *, u32);

static inline void update(struct Entry *e, s32 *src) {
    s32 v;
    v = *src / 160;
    if (v != 0) {
        s16 nv;
        if (v > 20) {
            v = 20;
        }
        if (v < -20) {
            v = -20;
        }
        e->unk_0 = *src;
        nv = (-v);
        *src = *src - v * 160;
        e->unk_4 = nv;
    } else {
        *src = 0;
        e->unk_0 = 0;
        e->unk_4 = 0;
    }
}

void __AXPrintStudio(void) {
    struct { struct Entry *value; } p;
    p.value = lbl_80164D20.entries;
    update(p.value + 0, &lbl_801A6B38);
    update(p.value + 1, &lbl_801A6B3C);
    update(p.value + 2, &lbl_801A6B40);
    update(p.value + 3, &lbl_801A6B44);
    update(p.value + 4, &lbl_801A6B48);
    update(p.value + 5, &lbl_801A6B4C);
    update(p.value + 6, &lbl_801A6B50);
    update(p.value + 7, &lbl_801A6B54);
    update(p.value + 8, &lbl_801A6B58);
    DCFlushRange(p.value, 54);
}



/* --- dol/__AXSPBInit.c --- */
/* --- dol/__AXSPBInit.c --- */

void __AXSPBInit(void) {
    lbl_801A6B58 = 0;
    lbl_801A6B54 = 0;
    lbl_801A6B50 = 0;
    lbl_801A6B4C = 0;
    lbl_801A6B48 = 0;
    lbl_801A6B44 = 0;
    lbl_801A6B40 = 0;
    lbl_801A6B3C = 0;
    lbl_801A6B38 = 0;
}

/* --- dol/__AXSPBQuit.c --- */
// __AXSPBQuit: empty in retail (single blr).
void __AXSPBQuit(void) {
}

/* --- dol/__AXDepopVoice.c --- */
struct fn_80022450_Arg0 {
    u8 pad_0[0x52];
    s16 unk_52;
    s16 unk_54;
    s16 unk_56;
    s16 unk_58;
    s16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
    s16 unk_60;
    s16 unk_62;
};

void __AXDepopVoice(struct fn_80022450_Arg0 *arg0) {
    lbl_801A6B38 = (lbl_801A6B38 + arg0->unk_52);
    lbl_801A6B44 = (lbl_801A6B44 + arg0->unk_54);
    lbl_801A6B50 = (lbl_801A6B50 + arg0->unk_56);
    lbl_801A6B3C = (lbl_801A6B3C + arg0->unk_58);
    lbl_801A6B48 = (lbl_801A6B48 + arg0->unk_5A);
    lbl_801A6B54 = (lbl_801A6B54 + arg0->unk_5C);
    lbl_801A6B40 = (lbl_801A6B40 + arg0->unk_5E);
    lbl_801A6B4C = (lbl_801A6B4C + arg0->unk_60);
    lbl_801A6B58 = (lbl_801A6B58 + arg0->unk_62);
}
