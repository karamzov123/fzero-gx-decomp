#include "types.h"

extern u32 AXRNA_SetAdjsfreqFlg(void);
extern u32 AXRNA_SetStmHdInfo(void);
extern u32 AXRNA_DiscardData(void);
extern u32 AXRNA_SetBitPerSmpl(void);
extern u32 AXRNA_SetOutPan(void);
struct AXRNAHandle;
extern void AXRNA_SetOutVol(struct AXRNAHandle *, s32);
extern u32 AXRNA_SetSfreq(void);
extern u32 AXRNA_SetNumChan(void);
extern u32 AXRNA_ExecServer(void);
extern u32 AXRNA_GetNumRoom(void);
extern u32 AXRNA_GetNumData(void);
extern u32 AXRNA_SetPlaySw();
extern u32 AXRNA_SetTransSw();
extern u32 AXRNA_Destroy(u32);
extern uintptr_t AXRNA_Create(void);
extern u32 AXRNA_EntryErrFunc(void);
extern u32 AXRNA_Finish(void);
extern u32 AXRNA_Init(void);

void ADXRNA_SetAdjsfreqFlg(void) {
    AXRNA_SetAdjsfreqFlg();
}

s32 ADXRNA_SetStmHdInfo(void) {
    AXRNA_SetStmHdInfo();
    return 0;
}

// ADXRNA_SetTotalNumSmpl: empty in retail (single blr).
void ADXRNA_SetTotalNumSmpl(void) {
}

void ADXRNA_DiscardData(void) {
    AXRNA_DiscardData();
}

void ADXRNA_SetBitPerSmpl(void) {
    AXRNA_SetBitPerSmpl();
}

void ADXRNA_SetOutPan(void) {
    AXRNA_SetOutPan();
}

void ADXRNA_SetOutVol(struct AXRNAHandle *handle, s32 value) {
    AXRNA_SetOutVol(handle, value);
}

void ADXRNA_SetSfreq(void) {
    AXRNA_SetSfreq();
}

void ADXRNA_SetNumChan(void) {
    AXRNA_SetNumChan();
}

void ADXRNA_ExecServer(void) {
    AXRNA_ExecServer();
}

void ADXRNA_GetNumRoom(void) {
    AXRNA_GetNumRoom();
}

void ADXRNA_GetNumData(void) {
    AXRNA_GetNumData();
}

void ADXRNA_SetPlaySw(void) {
    AXRNA_SetPlaySw();
}

void ADXRNA_SetTransSw(void) {
    AXRNA_SetTransSw();
}

void ADXRNA_Destroy(u32 arg0) {
    AXRNA_SetPlaySw(arg0, 0);
    AXRNA_SetTransSw(arg0, 0);
    AXRNA_Destroy(arg0);
}

void ADXRNA_Create(void) {
    AXRNA_Create();
}

void ADXRNA_EntryErrFunc(void) {
    AXRNA_EntryErrFunc();
}

void ADXRNA_Finish(void) {
    AXRNA_Finish();
}

void ADXRNA_Init(void) {
    AXRNA_Init();
}
