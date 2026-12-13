#include "types.h"

u32 lbl_8017B5A0[2];

void SFA_Finish(void) {
    lbl_8017B5A0[0]--;
}

u32 SFA_Init(void) {
    u32 v0;
    v0 = lbl_8017B5A0[0];
    lbl_8017B5A0[0] = v0 + 1;
    return v0;
}
