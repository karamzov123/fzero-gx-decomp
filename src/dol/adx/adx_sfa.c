#include "types.h"

u32 sfa_init_cnt[2];

void SFA_Finish(void) {
    sfa_init_cnt[0]--;
}

u32 SFA_Init(void) {
    u32 count;
    count = sfa_init_cnt[0];
    sfa_init_cnt[0] = count + 1;
    return count;
}
