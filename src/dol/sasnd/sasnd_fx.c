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
extern void AXFXChorusCallback(void *bufferUpdate, void *chorus);
extern void AXFXDelayInit(void *);
extern void AXFXDelayCallback(void *, void *);
#if VERSION == VERSION_PAL
extern s32 AXFXReverbHiInitDpl2(void *);
extern s32 AXFXReverbHiShutdownDpl2(void *);
extern void AXFXReverbHiCallbackDpl2(void *, void *);

void SndSetFx(u8 id, u8 index);
#else

/* The AXFX library's work areas come from the sound heap; 1.30 no longer checks that they fit. */
static inline s32 AvailableHeap(void) {
    if (sndState->fxHeap == -1) {
        return OSCheckHeap(__OSCurrHeap);
    }
    return OSCheckHeap(sndState->fxHeap);
}

static inline void FailAuxA(s32 required, s32 available) {
    sndState->auxAFxType = 255;
    if (sndState->errorCallback != NULL) {
        sndState->errorCallback(-1, required - available);
    }
}

static inline void FailAuxB(s32 required, s32 available) {
    sndState->auxBFxType = 255;
    if (sndState->errorCallback != NULL) {
        sndState->errorCallback(-2, required - available);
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
    switch (sndState->auxAFxType) {
    case 0:
        AXFXReverbStdShutdown(&snd_aux_a_reverb_std);
        break;
    case 1:
        AXFXReverbHiShutdown(&snd_aux_a_reverb_hi);
        break;
    case 2:
        AXFXChorusShutdown(&snd_aux_a_chorus);
        break;
    case 3:
        AXFXDelayShutdown(&snd_aux_a_delay);
        break;
#if VERSION == VERSION_PAL
    case 4:
        AXFXReverbHiShutdownDpl2(&snd_aux_a_reverb_hi_dpl2);
        break;
#endif
    }
    AXRegisterAuxACallback(NULL, NULL);
}

static inline void ShutdownAuxB(void) {
    switch (sndState->auxBFxType) {
    case 0:
        AXFXReverbStdShutdown(&snd_aux_b_reverb_std);
        break;
    case 1:
        AXFXReverbHiShutdown(&snd_aux_b_reverb_hi);
        break;
    case 2:
        AXFXChorusShutdown(&snd_aux_b_chorus);
        break;
    case 3:
        AXFXDelayShutdown(&snd_aux_b_delay);
        break;
    }
    AXRegisterAuxBCallback(NULL, NULL);
}

#if VERSION == VERSION_PAL
/* Handles event 0xA4: 0xA47 selects the effect bank, 0xA40 starts one of its effects. */
void SndExecFxCommand(void) {
    u8 value = (sndState->command >> 8) & 0x7F;

    switch (sndState->command & 0xFF700000) {
    case 0xA4000000:
        SndSetFx(sndState->fxBankId, value);
        break;
    case 0xA4700000:
        sndState->fxBankId = value;
        break;
    }
}
#endif

/* Starts effect `index` of bank `id` on the two aux sends; 127 stops them. */
void SndSetFx(u8 id, u8 index) {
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
                    if (sndState->bankState[i].loadedId != 0xFFFFFFFF && id == sndState->bankState[i].fxBankId) {
                        found = i;
                        break;
                    }
                }
                if (found == 255) {
                    return;
                }
                if (sndState->curFxBankId == id && sndState->curFxIndex == index) {
                    return;
                }
                bank = sndState->bankState[found].bank;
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
                sndState->auxAFxType = record[0] >> 24;
                sndState->auxBFxType = record[0] >> 16;
                sndState->curFxBankId = id;
                sndState->curFxIndex = index;

#if VERSION == VERSION_PAL
                switch (sndState->auxAFxType) {
                case 0:
                    SetReverbStd(&snd_aux_a_reverb_std, record);
                    AXFXReverbStdInit(&snd_aux_a_reverb_std);
                    AXRegisterAuxACallback(AXFXReverbStdCallback, &snd_aux_a_reverb_std);
                    offset = 20;
                    break;
                case 1:
                    SetReverbHi(&snd_aux_a_reverb_hi, record);
                    AXFXReverbHiInit(&snd_aux_a_reverb_hi);
                    AXRegisterAuxACallback(AXFXReverbHiCallback, &snd_aux_a_reverb_hi);
                    offset = 24;
                    break;
                case 2:
                    SetChorus(&snd_aux_a_chorus, record);
                    AXFXChorusInit(&snd_aux_a_chorus);
                    AXRegisterAuxACallback(AXFXChorusCallback, &snd_aux_a_chorus);
                    offset = 12;
                    break;
                case 3:
                    SetDelay(&snd_aux_a_delay, record);
                    AXFXDelayInit(&snd_aux_a_delay);
                    AXRegisterAuxACallback(AXFXDelayCallback, &snd_aux_a_delay);
                    offset = 36;
                    break;
                case 4:
                    /* The four-channel reverb works in Dolby Pro Logic II mode only. */
                    if (sndState->outputMode == 3) {
                        SetReverbHiDpl2(&snd_aux_a_reverb_hi_dpl2, record);
                        AXFXReverbHiInitDpl2(&snd_aux_a_reverb_hi_dpl2);
                        AXRegisterAuxACallback(AXFXReverbHiCallbackDpl2, &snd_aux_a_reverb_hi_dpl2);
                    } else {
                        sndState->auxAFxType = 255;
                        sndState->auxBFxType = 255;
                        sndState->curFxBankId = 255;
                        sndState->curFxIndex = 255;
                    }
                    offset = 20;
                    break;
                }
                switch (sndState->auxBFxType) {
                case 0: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbStd(&snd_aux_b_reverb_std, param);
                    AXFXReverbStdInit(&snd_aux_b_reverb_std);
                    AXRegisterAuxBCallback(AXFXReverbStdCallback, &snd_aux_b_reverb_std);
                    break;
                }
                case 1: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbHi(&snd_aux_b_reverb_hi, param);
                    AXFXReverbHiInit(&snd_aux_b_reverb_hi);
                    AXRegisterAuxBCallback(AXFXReverbHiCallback, &snd_aux_b_reverb_hi);
                    break;
                }
                case 2: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetChorus(&snd_aux_b_chorus, param);
                    AXFXChorusInit(&snd_aux_b_chorus);
                    AXRegisterAuxBCallback(AXFXChorusCallback, &snd_aux_b_chorus);
                    break;
                }
                case 3: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetDelay(&snd_aux_b_delay, param);
                    AXFXDelayInit(&snd_aux_b_delay);
                    AXRegisterAuxBCallback(AXFXDelayCallback, &snd_aux_b_delay);
                    break;
                }
                }
#else
                available = AvailableHeap();
                switch (sndState->auxAFxType) {
                case 0:
                    SetReverbStd(&snd_aux_a_reverb_std, record);
                    required = record[2] * 384 + 52536;
                    if (required <= available) {
                        AXFXReverbStdInit(&snd_aux_a_reverb_std);
                        AXRegisterAuxACallback(AXFXReverbStdCallback, &snd_aux_a_reverb_std);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 20;
                    break;
                case 1:
                    SetReverbHi(&snd_aux_a_reverb_hi, record);
                    required = record[2] * 384 + 81328;
                    if (required <= available) {
                        AXFXReverbHiInit(&snd_aux_a_reverb_hi);
                        AXRegisterAuxACallback(AXFXReverbHiCallback, &snd_aux_a_reverb_hi);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 24;
                    break;
                case 2:
                    SetChorus(&snd_aux_a_chorus, record);
                    required = 5760;
                    if (required <= available) {
                        AXFXChorusInit(&snd_aux_a_chorus);
                        AXRegisterAuxACallback(AXFXChorusCallback, &snd_aux_a_chorus);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 12;
                    break;
                case 3:
                    SetDelay(&snd_aux_a_delay, record);
                    required = DelaySize(record);
                    if (required <= available) {
                        AXFXDelayInit(&snd_aux_a_delay);
                        AXRegisterAuxACallback(AXFXDelayCallback, &snd_aux_a_delay);
                    } else {
                        FailAuxA(required, available);
                    }
                    offset = 36;
                    break;
                }
                available = AvailableHeap();
                switch (sndState->auxBFxType) {
                case 0: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbStd(&snd_aux_b_reverb_std, param);
                    required = param[2] * 384 + 52536;
                    if (required <= available) {
                        AXFXReverbStdInit(&snd_aux_b_reverb_std);
                        AXRegisterAuxBCallback(AXFXReverbStdCallback, &snd_aux_b_reverb_std);
                    } else {
                        FailAuxB(required, available);
                    }
                    break;
                }
                case 1: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetReverbHi(&snd_aux_b_reverb_hi, param);
                    required = param[2] * 384 + 81328;
                    if (required <= available) {
                        AXFXReverbHiInit(&snd_aux_b_reverb_hi);
                        AXRegisterAuxBCallback(AXFXReverbHiCallback, &snd_aux_b_reverb_hi);
                    } else {
                        FailAuxB(required, available);
                    }
                    break;
                }
                case 2: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetChorus(&snd_aux_b_chorus, param);
                    required = 5760;
                    if (required <= available) {
                        AXFXChorusInit(&snd_aux_b_chorus);
                        AXRegisterAuxBCallback(AXFXChorusCallback, &snd_aux_b_chorus);
                    } else {
                        FailAuxB(required, available);
                    }
                    break;
                }
                case 3: {
                    u32 *param = (u32 *)((u8 *)record + offset);

                    SetDelay(&snd_aux_b_delay, param);
                    required = DelaySize(param);
                    if (required <= available) {
                        AXFXDelayInit(&snd_aux_b_delay);
                        AXRegisterAuxBCallback(AXFXDelayCallback, &snd_aux_b_delay);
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
                sndState->auxAFxType = 255;
                sndState->auxBFxType = 255;
                sndState->curFxBankId = 255;
                sndState->curFxIndex = 255;
            }
        }
    }
}
