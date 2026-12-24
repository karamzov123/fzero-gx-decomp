#include "types.h"
#include "runtime/va_list.h"

typedef void (*LscErrFn)(void *, const char *);
LscErrFn lsc_error_callback = 0;
void *lsc_error_object = NULL;
char lsc_error_message[256];
#ifdef __MWERKS__
extern void vsprintf(char *, const char *, void *);
#else
extern int vsprintf(char *, const char *, va_list);
#endif

void LSC_CallErrFunc(const char *fmt, ...) {
    __va_list ap;

    PPC_VA_START(ap, fmt);
    vsprintf(lsc_error_message, fmt, ap);
    PPC_VA_END(ap);
    if (lsc_error_callback != 0) {
        lsc_error_callback(lsc_error_object, lsc_error_message);
    }
}

void LSC_EntryErrFunc(LscErrFn callback, void *object) {
    if (callback == NULL) {
        lsc_error_callback = 0;
        lsc_error_object = NULL;
    } else {
        lsc_error_callback = callback;
        lsc_error_object = object;
    }
}
