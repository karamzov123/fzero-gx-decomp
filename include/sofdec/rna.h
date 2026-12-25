#ifndef SOFDEC_RNA_H
#define SOFDEC_RNA_H

#include "types.h"
#include "sofdec/adxt.h"
#include "sofdec/sj.h"

typedef void (*RNAErrCallback)(void *object, const char *message);

/* dol/adx/ax_rna.c */
void AXRNA_SetAdjsfreqFlg(AXRNAHandle *handle, int enabled);
int AXRNA_DiscardData(AXRNAHandle *handle, int samples);
int AXRNA_SetStmHdInfo(AXRNAHandle *handle, void *info);
void AXRNA_SetBitPerSmpl(AXRNAHandle *handle, int bits);
void AXRNA_SetOutPan(AXRNAHandle *handle, int channel, int pan);
void AXRNA_SetOutVol(AXRNAHandle *handle, s32 volume);
void AXRNA_SetSfreq(AXRNAHandle *p, s32 rate);
void AXRNA_SetNumChan(AXRNAHandle *handle, int channels);
void AXRNA_ExecServer(void);
int AXRNA_GetNumRoom(AXRNAHandle *handle);
int AXRNA_GetNumData(AXRNAHandle *handle);
void AXRNA_SetPlaySw(AXRNAHandle *handle, int enabled);
void AXRNA_SetTransSw(AXRNAHandle *handle, int enabled);
void AXRNA_Destroy(AXRNAHandle *handle);
AXRNAHandle *AXRNA_Create(SJ **inputs, s32 max_channels);
void AXRNA_Finish(void);
void AXRNA_Init(void);
/* dol/adx/rna_crs.c */
void GCRNA_UnlockCs(void);
void GCRNA_LockCs(void);
/* dol/adx/rna_err.c */
void RNAERR_CallErrFunc(const char *message);
/* dol/adx/rna_res.c */
void RNARES_Finish(void);
void RNARES_Init(void);

/* dol/adx/rna_err.c */
void RNAERR_EntryErrFunc(RNAErrCallback callback, void *object);

#endif
