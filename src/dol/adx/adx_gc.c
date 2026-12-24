#include "sofdec/adx_lib.h"
#include "types.h"
#include "sofdec/adxt.h"


void ADXGC_SetAdjsfreqFlg(ADXTHandle *adxt, s32 enabled) {
    ADXRNA_SetAdjsfreqFlg(adxt->rna, enabled);
}
