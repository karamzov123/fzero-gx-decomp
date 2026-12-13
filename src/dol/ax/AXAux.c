#include "types.h"

static u32 __AXBufferAuxA[3][480];
static u32 __AXBufferAuxB[3][480];
u32 lbl_801A6AF0;
u32 lbl_801A6AEC;
u32 lbl_801A6AE8;
u32 lbl_801A6AE4;
u32 lbl_801A6AE0;
u32 lbl_801A6ADC;
u8 *lbl_801A6AD8;
u8 *lbl_801A6AD4;
u8 *lbl_801A6AD0;
u32 lbl_801A6ACC;
u32 lbl_801A6AC8;
void (*lbl_801A6AC4)(void *, u32);
void (*lbl_801A6AC0)(void *, u32);


struct fn_80020D58_entry_a {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;
};

struct fn_80020D58_entry_b {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3C;
};

void __AXAuxInit(void) {
    struct fn_80020D58_entry_a *entry_a;
    struct fn_80020D58_entry_b *entry_b;
    u32 i;

    lbl_801A6AC0 = 0;
    lbl_801A6AC4 = 0;
    lbl_801A6AC8 = 0;
    lbl_801A6ACC = 0;
    lbl_801A6AE0 = 0;
    lbl_801A6AE4 = 1;
    lbl_801A6AE8 = 0;
    lbl_801A6AEC = 1;
    lbl_801A6AF0 = 2;
    entry_a = (struct fn_80020D58_entry_a *)__AXBufferAuxA;
    entry_b = (struct fn_80020D58_entry_b *)__AXBufferAuxB;
    for (i = 0; i < 30; i++) {
        entry_a->unk_0 = 0;
        entry_b->unk_0 = 0;
        entry_a->unk_4 = 0;
        entry_b->unk_4 = 0;
        entry_a->unk_8 = 0;
        entry_b->unk_8 = 0;
        entry_a->unk_C = 0;
        entry_b->unk_C = 0;
        entry_a->unk_10 = 0;
        entry_b->unk_10 = 0;
        entry_a->unk_14 = 0;
        entry_b->unk_14 = 0;
        entry_a->unk_18 = 0;
        entry_b->unk_18 = 0;
        entry_a->unk_1C = 0;
        entry_b->unk_1C = 0;
        entry_a->unk_20 = 0;
        entry_b->unk_20 = 0;
        entry_a->unk_24 = 0;
        entry_b->unk_24 = 0;
        entry_a->unk_28 = 0;
        entry_b->unk_28 = 0;
        entry_a->unk_2C = 0;
        entry_b->unk_2C = 0;
        entry_a->unk_30 = 0;
        entry_b->unk_30 = 0;
        entry_a->unk_34 = 0;
        entry_b->unk_34 = 0;
        entry_a->unk_38 = 0;
        entry_b->unk_38 = 0;
        entry_a->unk_3C = 0;
        entry_b->unk_3C = 0;
        entry_a++;
        entry_b++;
    }
}

void __AXAuxQuit(void) {
    lbl_801A6AC0 = 0;
    lbl_801A6AC4 = 0;
}

struct fn_80020E4C_Arg0 {
    u32 unk_0;
};

u32 __AXGetAuxAInput(struct fn_80020E4C_Arg0 *arg0) {
    if (lbl_801A6AC0 != 0) {
    arg0->unk_0 = (u32)((u8 *)__AXBufferAuxA + (lbl_801A6AE0 * 1920));
    return (u32)arg0;
    }
    arg0->unk_0 = 0;
}


void __AXGetAuxAInputDpl2(u32 *out) {
    *out = (u32)((u8 *)__AXBufferAuxB + lbl_801A6AE0 * 0x780 + 0x500);
}

struct fn_80020EA0_Arg0 {
    u32 unk_0;
};


void __AXGetAuxAOutput(struct fn_80020EA0_Arg0 *arg0) {
    arg0->unk_0 = (u32)((u8 *)__AXBufferAuxA + (lbl_801A6AE4 * 1920));
}

struct fn_80020EBC_Arg0 {
    u32 unk_0;
};


void __AXGetAuxAOutputDpl2R(struct fn_80020EBC_Arg0 *arg0) {
    arg0->unk_0 = (u32)(((u8 *)__AXBufferAuxA + (lbl_801A6AE4 * 1920)) + 640);
}

struct fn_80020EDC_Arg0 {
    u32 unk_0;
};


void __AXGetAuxAOutputDpl2Ls(struct fn_80020EDC_Arg0 *arg0) {
    arg0->unk_0 = (u32)(((u8 *)__AXBufferAuxA + (lbl_801A6AE4 * 1920)) + 1280);
}

struct fn_80020EFC_Arg0 {
    u32 unk_0;
};


void __AXGetAuxAOutputDpl2Rs(struct fn_80020EFC_Arg0 *arg0) {
    arg0->unk_0 = (u32)(((u8 *)__AXBufferAuxB + (lbl_801A6AE4 * 1920)) + 1280);
}

struct fn_80020F1C_Arg0 {
    u32 unk_0;
};

u32 __AXGetAuxBInput(struct fn_80020F1C_Arg0 *arg0) {
    if (lbl_801A6AC4 != 0) {
    arg0->unk_0 = (u32)((u8 *)__AXBufferAuxB + (lbl_801A6AE0 * 1920));
    return (u32)arg0;
    }
    arg0->unk_0 = 0;
}

struct fn_80020F50_Arg0 {
    u32 unk_0;
};


void __AXGetAuxBOutput(struct fn_80020F50_Arg0 *arg0) {
    arg0->unk_0 = (u32)((u8 *)__AXBufferAuxB + (lbl_801A6AE4 * 1920));
}

struct fn_80020F6C_Arg0 {
    u32 unk_0;
};


void __AXGetAuxBForDPL2(struct fn_80020F6C_Arg0 *arg0) {
    arg0->unk_0 = (u32)((u8 *)__AXBufferAuxB + (lbl_801A6AE8 * 1920));
}

struct fn_80020F88_Arg0 {
    u32 unk_0;
};


void __AXGetAuxBOutputDPL2(struct fn_80020F88_Arg0 *arg0) {
    arg0->unk_0 = (u32)((u8 *)__AXBufferAuxB + (lbl_801A6AEC * 1920));
}

extern u32 __AXClMode;
extern void DCInvalidateRange(void *, u32);
extern void DCFlushRangeNoSync(void *, u32);

typedef struct AX_AUX_DATA { s32 *l; s32 *r; s32 *s; } AX_AUX_DATA;
typedef struct AX_AUX_DATA_DPL2 { s32 *l; s32 *r; s32 *ls; s32 *rs; } AX_AUX_DATA_DPL2;

void __AXProcessAux(void) {
    lbl_801A6AD0 = (u8 *)&__AXBufferAuxA[lbl_801A6AE0][0];
    lbl_801A6AD4 = (u8 *)&__AXBufferAuxA[lbl_801A6AE4][0];
    lbl_801A6AD8 = (u8 *)&__AXBufferAuxB[lbl_801A6AE0][0];
    lbl_801A6ADC = (u32)&__AXBufferAuxB[lbl_801A6AE4][0];

    if (lbl_801A6AC0) {
        if (__AXClMode == 2) {
            AX_AUX_DATA_DPL2 auxData;
            auxData.l = (s32 *)&__AXBufferAuxA[lbl_801A6AF0][0];
            auxData.r = (s32 *)&__AXBufferAuxA[lbl_801A6AF0][160];
            auxData.ls = (s32 *)&__AXBufferAuxA[lbl_801A6AF0][320];
            auxData.rs = (s32 *)&__AXBufferAuxB[lbl_801A6AF0][320];
            DCInvalidateRange(auxData.l, sizeof(__AXBufferAuxA[0]));
            DCInvalidateRange(auxData.rs, sizeof(__AXBufferAuxB[0]) / 3);
            lbl_801A6AC0(&auxData, lbl_801A6AC8);
            DCFlushRangeNoSync(auxData.l, sizeof(__AXBufferAuxA[0]));
            DCFlushRangeNoSync(auxData.rs, sizeof(__AXBufferAuxB[0]) / 3);
        } else {
            AX_AUX_DATA auxData;
            auxData.l = (s32 *)&__AXBufferAuxA[lbl_801A6AF0][0];
            auxData.r = (s32 *)&__AXBufferAuxA[lbl_801A6AF0][160];
            auxData.s = (s32 *)&__AXBufferAuxA[lbl_801A6AF0][320];
            DCInvalidateRange(auxData.l, sizeof(__AXBufferAuxA[0]));
            lbl_801A6AC0(&auxData, lbl_801A6AC8);
            DCFlushRangeNoSync(auxData.l, sizeof(__AXBufferAuxA[0]));
        }
    }

    if (lbl_801A6AC4 && __AXClMode != 2) {
        AX_AUX_DATA auxData;
        auxData.l = (s32 *)&__AXBufferAuxB[lbl_801A6AF0][0];
        auxData.r = (s32 *)&__AXBufferAuxB[lbl_801A6AF0][160];
        auxData.s = (s32 *)&__AXBufferAuxB[lbl_801A6AF0][320];
        DCInvalidateRange(auxData.l, sizeof(__AXBufferAuxB[0]));
        lbl_801A6AC4(&auxData, lbl_801A6ACC);
        DCFlushRangeNoSync(auxData.l, sizeof(__AXBufferAuxB[0]));
    }

    lbl_801A6AE0 += 1;
    lbl_801A6AE0 %= 3;
    lbl_801A6AE4 += 1;
    lbl_801A6AE4 %= 3;
    lbl_801A6AE8 += 1;
    lbl_801A6AE8 &= 1;
    lbl_801A6AEC += 1;
    lbl_801A6AEC &= 1;
    lbl_801A6AF0 += 1;
    lbl_801A6AF0 %= 3;
}

void AXRegisterAuxACallback(u32 arg0, u32 arg1) {
    lbl_801A6AC0 = (void (*)(void *, u32))arg0;
    lbl_801A6AC8 = arg1;
}

void AXRegisterAuxBCallback(u32 arg0, u32 arg1) {
    lbl_801A6AC4 = (void (*)(void *, u32))arg0;
    lbl_801A6ACC = arg1;
}
