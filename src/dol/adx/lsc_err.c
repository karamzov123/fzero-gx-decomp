#include "types.h"
#include "runtime/va_list.h"

typedef void (*LscErrFn)(u32, char *);
LscErrFn lbl_80188970 = 0;
u32 lbl_80188974 = 0;
char lbl_80188978[256];
#ifdef __MWERKS__
extern void vsprintf(char *, const char *, void *);
#else
extern int vsprintf(char *, const char *, va_list);
#endif

void LSC_CallErrFunc(const char *fmt, ...) {
    __va_list ap;

    PPC_VA_START(ap, fmt);
    vsprintf(lbl_80188978, fmt, ap);
    PPC_VA_END(ap);
    if (lbl_80188970 != 0) {
        lbl_80188970(lbl_80188974, lbl_80188978);
    }
}

void LSC_EntryErrFunc(u32 arg0, u32 arg1) {
    if (arg0 == 0) {
        lbl_80188970 = 0;
        lbl_80188974 = 0;
    } else {
        lbl_80188970 = (LscErrFn)arg0;
        lbl_80188974 = arg1;
    }
}
