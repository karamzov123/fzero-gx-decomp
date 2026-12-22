#include "types.h"


/* --- dol/adxgc_err_dvd.c --- */

/* --- dol/ADXGC_SetAdjsfreqFlg.c --- */
extern u32 ADXRNA_SetAdjsfreqFlg(u32);

struct fn_8004ED18_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

void ADXGC_SetAdjsfreqFlg(struct fn_8004ED18_Arg0 *arg0) {
    ADXRNA_SetAdjsfreqFlg(arg0->unk_C);
}
