#include "types.h"


/* --- dol/adxgc_err_dvd.c --- */

/* --- dol/ADXGC_SetAdjsfreqFlg.c --- */
extern void ADXRNA_SetAdjsfreqFlg(void *rna, s32 enabled);

struct AdxgcTalkView {
    u8 pad_0[0xC];
    void *rna;
};

void ADXGC_SetAdjsfreqFlg(struct AdxgcTalkView *adxt, s32 enabled) {
    ADXRNA_SetAdjsfreqFlg(adxt->rna, enabled);
}
