#include "types.h"
#include "msl/string.h"

/* The unified stream joint's object table (CRI SJ 6.14 keeps it without locking here). */
s32 sjuni_init_cnt;
u8 sjuni_obj[0xC00];

void SJUNI_Finish(void) {
    if (--sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}

void SJUNI_Init(void) {
    if (sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
    sjuni_init_cnt++;
}
