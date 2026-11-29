#include "types.h"

struct SjUniCounter {
    u32 unk_0;
};

extern struct SjUniCounter lbl_8018F2A8[];
extern u32 lbl_8018F2AC[];
extern void *memset(void *, int, u32);

void fn_8005870C(void) {
    struct SjUniCounter *p;

    p = (struct SjUniCounter *)&lbl_8018F2A8;
    if (--p->unk_0 == 0) {
        memset(lbl_8018F2AC, 0, 3072);
    }
}

u32 fn_80058754(u32 arg0, u32 arg1) {
    u32 v0;
    if ((s32)lbl_8018F2A8[0].unk_0 == 0) {
        memset(lbl_8018F2AC, 0, 3072);
    }
    v0 = lbl_8018F2A8[0].unk_0;
    lbl_8018F2A8[0].unk_0 = v0 + 1;
    return v0;
}
