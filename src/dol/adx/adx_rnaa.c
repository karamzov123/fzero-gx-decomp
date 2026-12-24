#include "sofdec/rna.h"
#include "types.h"
#include "sofdec/adxt.h"
#include "sofdec/sj.h"

/* ADXRNA: the renderer interface of the ADX library, here on the AX renderer (ax_rna.c). */
extern void AXRNA_EntryErrFunc(void (*callback)(void *object, const char *message), void *object);

void ADXRNA_SetAdjsfreqFlg(AXRNAHandle *rna, s32 enabled) {
    AXRNA_SetAdjsfreqFlg(rna, enabled);
}

s32 ADXRNA_SetStmHdInfo(AXRNAHandle *rna, void *info) {
    AXRNA_SetStmHdInfo(rna, info);
    return 0;
}

/* empty in retail */
void ADXRNA_SetTotalNumSmpl(AXRNAHandle *rna, s32 samples) {
}

s32 ADXRNA_DiscardData(AXRNAHandle *rna, s32 samples) {
    return AXRNA_DiscardData(rna, samples);
}

void ADXRNA_SetBitPerSmpl(AXRNAHandle *rna, s32 bits) {
    AXRNA_SetBitPerSmpl(rna, bits);
}

void ADXRNA_SetOutPan(AXRNAHandle *rna, s32 channel, s32 pan) {
    AXRNA_SetOutPan(rna, channel, pan);
}

void ADXRNA_SetOutVol(AXRNAHandle *rna, s32 volume) {
    AXRNA_SetOutVol(rna, volume);
}

void ADXRNA_SetSfreq(AXRNAHandle *rna, s32 rate) {
    AXRNA_SetSfreq(rna, rate);
}

void ADXRNA_SetNumChan(AXRNAHandle *rna, s32 channels) {
    AXRNA_SetNumChan(rna, channels);
}

void ADXRNA_ExecServer(void) {
    AXRNA_ExecServer();
}

s32 ADXRNA_GetNumRoom(AXRNAHandle *rna) {
    return AXRNA_GetNumRoom(rna);
}

s32 ADXRNA_GetNumData(AXRNAHandle *rna) {
    return AXRNA_GetNumData(rna);
}

void ADXRNA_SetPlaySw(AXRNAHandle *rna, s32 enabled) {
    AXRNA_SetPlaySw(rna, enabled);
}

void ADXRNA_SetTransSw(AXRNAHandle *rna, s32 enabled) {
    AXRNA_SetTransSw(rna, enabled);
}

void ADXRNA_Destroy(AXRNAHandle *rna) {
    AXRNA_SetPlaySw(rna, 0);
    AXRNA_SetTransSw(rna, 0);
    AXRNA_Destroy(rna);
}

/* the AX renderer allocates its own buffers and does not use the work area */
AXRNAHandle *ADXRNA_Create(SJ **inputs, s32 max_channels, void *work) {
    return AXRNA_Create(inputs, max_channels);
}

void ADXRNA_EntryErrFunc(void (*callback)(void *object, const char *message), void *object) {
    AXRNA_EntryErrFunc(callback, object);
}

void ADXRNA_Finish(void) {
    AXRNA_Finish();
}

void ADXRNA_Init(void) {
    AXRNA_Init();
}
