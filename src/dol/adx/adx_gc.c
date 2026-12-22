#include "types.h"


/* --- dol/adxgc_err_dvd.c --- */

/* --- dol/ADXGC_SetAdjsfreqFlg.c --- */
extern void ADXRNA_SetAdjsfreqFlg(void *rna, s32 enabled);

struct fn_8004ED18_Arg0 {
    u8 pad_0[0xC];
    void *unk_C;
};

void ADXGC_SetAdjsfreqFlg(struct fn_8004ED18_Arg0 *arg0, s32 enabled) {
    ADXRNA_SetAdjsfreqFlg(arg0->unk_C, enabled);
}
