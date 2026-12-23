#include "types.h"

u8 lbl_801A5650[8];

u8 GetUseSerialIO(void) {
    return lbl_801A5650[0];
}

void SetUseSerialIO(u32 arg0) {
    lbl_801A5650[0] = arg0;
}
