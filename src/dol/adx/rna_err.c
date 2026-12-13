#include "types.h"

/* --- dol/RNAERR_CallErrFunc.c --- */
typedef void (*fn_8005A5BC_Fn0)(u32, u32);
struct fn_8005A5BC_lbl_80190B70 {
    u32 unk_0;
    u32 unk_4;
    char buffer[1];
};

u32 lbl_80190B70[1];
extern void strncpy(void *, void *, int);

void RNAERR_CallErrFunc(u32 arg0) {
    struct fn_8005A5BC_lbl_80190B70 *p_lbl_80190B70;

    p_lbl_80190B70 = (struct fn_8005A5BC_lbl_80190B70 *)&lbl_80190B70;
    strncpy(((u8 *)p_lbl_80190B70 + 8), (void *)arg0, 255);
    if (p_lbl_80190B70->unk_0 != 0) {
        ((fn_8005A5BC_Fn0)p_lbl_80190B70->unk_0)(
            p_lbl_80190B70->unk_4, (u32)((u32)p_lbl_80190B70 + 8));
    }
}

/* --- dol/RNAERR_EntryErrFunc.c --- */
u32 lbl_80190B74[65];

void RNAERR_EntryErrFunc(u32 arg0, u32 arg1) {
    lbl_80190B70[0] = arg0;
    lbl_80190B74[0] = arg1;
}