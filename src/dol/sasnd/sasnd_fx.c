#include "sasnd/sasnd.h"
#include "dolphin/os/OSAlloc.h"

extern void AXRegisterAuxACallback(void *, void *);
extern void AXRegisterAuxBCallback(void *, void *);
extern u32 AXFXReverbStdShutdown(void *);
extern u32 AXFXReverbHiShutdown(void *);
extern s32 AXFXChorusShutdown(void *);
extern s32 AXFXDelayShutdown(void *);
extern u32 AXFXReverbStdInit(void *);
extern void AXFXReverbStdCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_REVERBSTD* reverb);
extern u32 AXFXReverbHiInit(void *);
extern void AXFXReverbHiCallback(void *, void *);
extern s32 AXFXChorusInit(void *);
extern void AXFXChorusCallback(void *arg0, void *arg1);
extern void AXFXDelayInit(void *);
extern void AXFXDelayCallback(void *, void *);
#if VERSION == VERSION_PAL
extern s32 AXFXReverbHiInitDpl2(void *);
extern s32 AXFXReverbHiShutdownDpl2(void *);
extern void AXFXReverbHiCallbackDpl2(void *, void *);

void fn_8006331C(u8 id, u8 index);
#else

/* The AXFX library's work areas come from the sound heap; 1.30 no longer checks that they fit. */
static inline s32 AvailableHeap(void) {
    if (lbl_801A6C80->unk_5B20 == -1) {
        return OSCheckHeap(__OSCurrHeap);
    }
    return OSCheckHeap(lbl_801A6C80->unk_5B20);
}

static inline void FailAuxA(s32 required, s32 available) {
    lbl_801A6C80->unk_470 = 255;
    if (lbl_801A6C80->callback != NULL) {
        lbl_801A6C80->callback(-1, required - available);
    }
}

static inline void FailAuxB(s32 required, s32 available) {
    lbl_801A6C80->unk_471 = 255;
    if (lbl_801A6C80->callback != NULL) {
        lbl_801A6C80->callback(-2, required - available);
    }
}
#endif

/* Effect parameters are stored in thousandths, after the record's type word. */
static inline void SetReverbStd(AXFX_REVERBSTD *fx, u32 *param) {
    fx->tempDisableFX = 0;
    fx->time = param[1] / 1000.0f;
    fx->preDelay = param[2] / 1000.0f;
    fx->damping = param[3] / 1000.0f;
    fx->coloration = param[4] / 1000.0f;
    fx->mix = param[5] / 1000.0f;
}

static inline void SetReverbHi(AXFX_REVERBHI *fx, u32 *param) {
    fx->tempDisableFX = 0;
    fx->time = param[1] / 1000.0f;
    fx->preDelay = param[2] / 1000.0f;
    fx->damping = param[3] / 1000.0f;
    fx->coloration = param[4] / 1000.0f;
    fx->mix = param[5] / 1000.0f;
    fx->crosstalk = param[6] / 1000.0f;
}

static inline void SetChorus(AXFX_CHORUS *fx, u32 *param) {
    fx->baseDelay = param[1];
    fx->variation = param[2];
    fx->period = param[3];
}

static inline void SetDelay(AXFX_DELAY *fx, u32 *param) {
    fx->delay[0] = param[1];
    fx->delay[1] = param[2];
    fx->delay[2] = param[3];
    fx->feedback[0] = param[4];
    fx->feedback[1] = param[5];
    fx->feedback[2] = param[6];
    fx->output[0] = param[7];
    fx->output[1] = param[8];
    fx->output[2] = param[9];
}

#if VERSION == VERSION_PAL
static inline void SetReverbHiDpl2(AXFX_REVERBHI_DPL2 *fx, u32 *param) {
    fx->tempDisableFX = 0;
    fx->time = param[1] / 1000.0f;
    fx->preDelay = param[2] / 1000.0f;
    fx->damping = param[3] / 1000.0f;
    fx->coloration = param[4] / 1000.0f;
    fx->mix = param[5] / 1000.0f;
}
#else
static inline s32 DelaySize(u32 *param) {
    return ((param[1] * 32 - 1) / 160 + (param[2] * 32 - 1) / 160 + (param[3] * 32 - 1) / 160) * 640;
}
#endif

static inline void ShutdownAuxA(void) {
    switch (lbl_801A6C80->unk_470) {
    case 0:
        AXFXReverbStdShutdown(&lbl_801939B4);
        break;
    case 1:
        AXFXReverbHiShutdown(&lbl_80193680);
        break;
    case 2:
        AXFXChorusShutdown(&lbl_80193404);
        break;
    case 3:
        AXFXDelayShutdown(&lbl_80193308);
        break;
#if VERSION == VERSION_PAL
    case 4:
        AXFXReverbHiShutdownDpl2(&lbl_801964A8);
        break;
#endif
    }
    AXRegisterAuxACallback(NULL, NULL);
}

static inline void ShutdownAuxB(void) {
    switch (lbl_801A6C80->unk_471) {
    case 0:
        AXFXReverbStdShutdown(&lbl_80193860);
        break;
    case 1:
        AXFXReverbHiShutdown(&lbl_801934A0);
        break;
    case 2:
        AXFXChorusShutdown(&lbl_80193368);
        break;
    case 3:
        AXFXDelayShutdown(&lbl_801932A8);
        break;
    }
    AXRegisterAuxBCallback(NULL, NULL);
}

#if VERSION == VERSION_PAL
/* Handles event 0xA4: 0xA47 selects the effect bank, 0xA40 starts one of its effects. */
void fn_80064F74(void) {
    u8 value = (lbl_801A6C80->command >> 8) & 0x7F;

    switch (lbl_801A6C80->command & 0xFF700000) {
    case 0xA4000000:
        fn_8006331C(lbl_801A6C80->unk_474, value);
        break;
    case 0xA4700000:
        lbl_801A6C80->unk_474 = value;
        break;
    }
}
#endif

/* Starts effect `index` of bank `id` on the two aux sends; 127 stops them. */
void fn_8006331C(u8 id, u8 index) {
    u32 i;
    u32 found = 255;
    u32 *cursor;
    u32 *table;
    u32 *record;
    u32 offset;
    SndBank *bank;
#if VERSION != VERSION_PAL
    s32 available;
    s32 required;
#endif

    if (id != 255 || (id == 255 && index == 127)) {
        if (index != 255) {
            if (index != 127) {
                for (i = 0; i < 16; i++) {
                    if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF && id == lbl_801A6C80->chan[i].unk_E) {
                        found = i;
                        break;
                    }
                }
                if (found == 255) {
                    return;
                }
                if (lbl_801A6C80->unk_472 == id && lbl_801A6C80->unk_473 == index) {
                    return;
                }
                bank = lbl_801A6C80->chan[found].bank;
                table = (u32 *)((u8 *)bank + bank->fxOffset);
                cursor = table;
#if VERSION == VERSION_PAL
                if (table[0] < index) {
                    return;
                }
#endif
                for (i = 0; i <= index; i++) {
                    cursor++;
                }
                record = (u32 *)((u8 *)table + *cursor);
                ShutdownAuxA();
                ShutdownAuxB();
                lbl_801A6C80->unk_470 = record[0] >> 24;
                lbl_801A6C80->unk_471 = record[0] >> 16;
                lbl_801A6C80->unk_472 = id;
                lbl_801A6C80->unk_473 = index;

#if VERSION == VERSION_PAL
                switch (lbl_801A6C80->unk_470) {
                case 0:
                    SetReverbStd(&lbl_801939B4, record);
                    AXFXReverbStdInit(&lbl_801939B4);
                    AXRegisterAuxACallback(AXFXReverbStdCallback, &lbl_801939B4);
                    offset = 20;
                    break;
                case 1:
                    SetReverbHi(&lbl_80193680, record);
                    AXFXReverbHiInit(&lbl_80193680);
                    AXRegisterAuxACallback(AXFXReverbHiCallback, &lbl_80193680);
                    offset = 24;
                    break;
                case 2:
                    SetChorus(&lbl_80193404, record);
                    AXFXChorusInit(&lbl_80193404);
                    AXRegisterAuxACallback(AXFXChorusCallback, &lbl_80193404);
                    offset = 12;
                    break;
                case 3:
                    SetDelay(&lbl_80193308, record);
                    AXFXDelayInit(&lbl_80193308);
                    AXRegisterAuxACallback(AXFXDelayCallback, &lbl_80193308);
                    offset = 36;
                    break;
                case 4:
                    /* The four-channel reverb works in Dolby Pro Logic II mode only. */
                    if (lbl_801A6C80->unk_463 == 3) {
                        SetReverbHiDpl2(&lbl_801964A8, record);
                        AXFXReverbHiInitDpl2(&lbl_801964A8);
                        AXRegisterAuxACallback(AXFXReverbHiCallbackDpl2, &lbl_801964A8);
                    } else {
                        lbl_801A6C80->unk_470 = 255;
                        lbl_801A6C80->unk_471 = 255;
                        lbl_801A6C80->unk_472 = 255;
                        lbl_801A6C80->unk_473 = 255;
                    }
                    offset = 20;
                    break;
                }
                switch (lbl_801A6C80->unk_471) {
                case 0: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbStd(&lbl_80193860, param);
                    AXFXReverbStdInit(&lbl_80193860);
                    AXRegisterAuxBCallback(AXFXReverbStdCallback, &lbl_80193860);
                    break;
                }
                case 1: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbHi(&lbl_801934A0, param);
                    AXFXReverbHiInit(&lbl_801934A0);
                    AXRegisterAuxBCallback(AXFXReverbHiCallback, &lbl_801934A0);
                    break;
                }
                case 2: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetChorus(&lbl_80193368, param);
                    AXFXChorusInit(&lbl_80193368);
                    AXRegisterAuxBCallback(AXFXChorusCallback, &lbl_80193368);
                    break;
                }
                case 3: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetDelay(&lbl_801932A8, param);
                    AXFXDelayInit(&lbl_801932A8);
                    AXRegisterAuxBCallback(AXFXDelayCallback, &lbl_801932A8);
                    break;
                }
                }
#else
                available = AvailableHeap();
                switch (lbl_801A6C80->unk_470) {
                case 0:
                    SetReverbStd(&lbl_801939B4, record);
                    required = record[2] * 384 + 52536;
                    if (required <= available) {
                        AXFXReverbStdInit(&lbl_801939B4);
                        AXRegisterAuxACallback(AXFXReverbStdCallback, &lbl_801939B4);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 20;
                    break;
                case 1:
                    SetReverbHi(&lbl_80193680, record);
                    required = record[2] * 384 + 81328;
                    if (required <= available) {
                        AXFXReverbHiInit(&lbl_80193680);
                        AXRegisterAuxACallback(AXFXReverbHiCallback, &lbl_80193680);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 24;
                    break;
                case 2:
                    SetChorus(&lbl_80193404, record);
                    required = 5760;
                    if (required <= available) {
                        AXFXChorusInit(&lbl_80193404);
                        AXRegisterAuxACallback(AXFXChorusCallback, &lbl_80193404);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 12;
                    break;
                case 3:
                    SetDelay(&lbl_80193308, record);
                    required = DelaySize(record);
                    if (required <= available) {
                        AXFXDelayInit(&lbl_80193308);
                        AXRegisterAuxACallback(AXFXDelayCallback, &lbl_80193308);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 36;
                    break;
                }
                available = AvailableHeap();
                switch (lbl_801A6C80->unk_471) {
                case 0: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbStd(&lbl_80193860, param);
                    required = param[2] * 384 + 52536;
                    if (required <= available) {
                        AXFXReverbStdInit(&lbl_80193860);
                        AXRegisterAuxBCallback(AXFXReverbStdCallback, &lbl_80193860);
                    } else {
                        FailAuxB(required, available);
                    }
                    break;
                }
                case 1: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbHi(&lbl_801934A0, param);
                    required = param[2] * 384 + 81328;
                    if (required <= available) {
                        AXFXReverbHiInit(&lbl_801934A0);
                        AXRegisterAuxBCallback(AXFXReverbHiCallback, &lbl_801934A0);
                    } else {
                        FailAuxB(required, available);
                    }
                    break;
                }
                case 2: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetChorus(&lbl_80193368, param);
                    required = 5760;
                    if (required <= available) {
                        AXFXChorusInit(&lbl_80193368);
                        AXRegisterAuxBCallback(AXFXChorusCallback, &lbl_80193368);
                    } else {
                        FailAuxB(required, available);
                    }
                    break;
                }
                case 3: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetDelay(&lbl_801932A8, param);
                    required = DelaySize(param);
                    if (required <= available) {
                        AXFXDelayInit(&lbl_801932A8);
                        AXRegisterAuxBCallback(AXFXDelayCallback, &lbl_801932A8);
                    } else {
                        FailAuxB(required, available);
                    }
                    break;
                }
                }
#endif
            } else {
                ShutdownAuxA();
                ShutdownAuxB();
                lbl_801A6C80->unk_470 = 255;
                lbl_801A6C80->unk_471 = 255;
                lbl_801A6C80->unk_472 = 255;
                lbl_801A6C80->unk_473 = 255;
            }
        }
    }
}
