#include "types.h"

typedef struct {
    u8 gpr;
    u8 fpr;
    u8 reserved[2];
    u8 *input_arg_area;
    u8 *reg_save_area;
} va_list_t;

typedef void (*LscErrFn)(u32, char *);
LscErrFn lbl_80188970 = 0;
u32 lbl_80188974 = 0;
char lbl_80188978[256];
extern void fn_8008077C(char *, const char *, void *);

void LSC_CallErrFunc(const char *fmt, ...) {
    va_list_t ap;

    __builtin_va_info(&ap);
    fn_8008077C(lbl_80188978, fmt, &ap);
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
