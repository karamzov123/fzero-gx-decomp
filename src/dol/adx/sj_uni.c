#include "types.h"
#include "msl/string.h"

/* The unified stream joint's object table (CRI SJ 6.14 keeps it without locking here). */
s32 lbl_8018F2A8;
u8 lbl_8018F2AC[0xC00];

void SJUNI_Finish(void) {
    if (--lbl_8018F2A8 == 0) {
        memset(lbl_8018F2AC, 0, sizeof(lbl_8018F2AC));
    }
}

void SJUNI_Init(void) {
    if (lbl_8018F2A8 == 0) {
        memset(lbl_8018F2AC, 0, sizeof(lbl_8018F2AC));
    }
    lbl_8018F2A8++;
}
