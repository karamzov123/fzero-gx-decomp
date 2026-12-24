#include "types.h"
#include "sofdec/adxt.h"

extern void ADXRNA_SetAdjsfreqFlg(AXRNAHandle *rna, s32 enabled);

void ADXGC_SetAdjsfreqFlg(ADXTHandle *adxt, s32 enabled) {
    ADXRNA_SetAdjsfreqFlg(adxt->rna, enabled);
}
