#include "types.h"
#include "runtime/va_list.h"

typedef void (*LscErrFn)(void *, const char *);
LscErrFn lbl_80188970 = 0;
void *lbl_80188974 = NULL;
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

void LSC_EntryErrFunc(LscErrFn callback, void *object) {
    if (callback == NULL) {
        lbl_80188970 = 0;
        lbl_80188974 = NULL;
    } else {
        lbl_80188970 = callback;
        lbl_80188974 = object;
    }
}
