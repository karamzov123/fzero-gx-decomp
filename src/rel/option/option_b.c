#include "types.h"
#include "version.h"

typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[0x1D];
    u8 unk_22;
    u8 pad_23[0x25];
} Obj_4_bss_5630;

extern void fn_1_B9BE0(void);
extern void fn_1_B9DE8(void *);
extern u32 fn_1_B9C0C(void);
extern u32 fn_1_1380F0(char *);
extern u32 fn_1_13ABA8(u32);
extern u32 fn_1_B7C00(void);
extern s8 fn_1_BA144(u32 *);
extern u32 fn_1_BC310(void *);
extern u32 fn_1_C0510(void *);
extern u32 fn_1_C1394(void *);
extern s32 lbl_801A66B4;

void fn_4_ACF0(void);
void fn_4_AD78(void);
void fn_4_ADB0(void);
void fn_4_AD44(void);
void fn_4_ADAC(void);
void fn_4_ADF0(void);

/* per state: the update handlers (fn_4_ABB0) and the draw handlers (fn_4_AC58) */
void (*lbl_4_data_2F00[3])(void) = {fn_4_ACF0, fn_4_AD78, fn_4_ADB0};
void (*lbl_4_data_2F0C[3])(void) = {fn_4_AD44, fn_4_ADAC, fn_4_ADF0};
s32 lbl_4_data_2F18 = -1;  /* current state */
s32 lbl_4_data_2F1C = -1;  /* next state */
char *lbl_4_data_2F60[6] = {
#if VERSION == VERSION_JPN
    "Please choice. ", "", "", "", "",
#else
    "Use \x83\xad or \x83\xb5 to choose. ", "", "", "", "",
#endif
    "\x83\xad\x82\xa9\x83\xb5\x82\xc5\x8d\x80\x96\xda\x82\xf0\x91I\x82\xf1\x82\xc5\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81" "B",
};

u32 lbl_4_bss_5628 = 0;  /* frames left in the current state */
u32 lbl_4_bss_562C = 0;  /* frames of the next state */
Obj_4_bss_5630 lbl_4_bss_5630;
s32 lbl_4_bss_5678;  /* result of the frame */

// Initialize the option state and reset its associated data value.
void fn_4_AB30(void) {
    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_4_bss_5630);
    lbl_4_bss_5630.unk_0 = 4;
    lbl_4_bss_5630.unk_0 |= 0x10;
    lbl_4_bss_5630.unk_0 |= 0x20;
    lbl_4_bss_5630.unk_4 = 0xc;
    lbl_4_data_2F1C = 0;
}

void fn_4_AB90(void) {
    fn_1_B9C0C();
}

u32 fn_4_ABB0(void) {
    lbl_4_bss_5678 = 0;
    if (lbl_4_data_2F1C >= 0 && lbl_4_bss_5628 == 0) {
        lbl_4_data_2F18 = lbl_4_data_2F1C;
        lbl_4_data_2F1C = -1;
        lbl_4_bss_5628 = lbl_4_bss_562C;
        lbl_4_bss_562C = 0;
    }
    if (lbl_4_data_2F18 >= 0) {
        if (lbl_4_bss_5628 != 0) {
            lbl_4_bss_5628--;
        }
        lbl_4_data_2F00[lbl_4_data_2F18]();
    }
    return lbl_4_bss_5678;
}

void fn_4_AC58(void) {
    fn_1_1380F0(lbl_4_data_2F60[lbl_801A66B4]);
#if VERSION == VERSION_JPN
    fn_1_13ABA8(0x28000000);
#else
    if ((u8)fn_1_B7C00() || (s32)lbl_4_bss_5630.unk_22 == 2) {
        fn_1_13ABA8(0);
    } else {
#if VERSION == VERSION_PAL
        fn_1_13ABA8(0x24000000);
#else
        fn_1_13ABA8(0x28000000);
#endif
    }
#endif
    if (lbl_4_data_2F18 >= 0) {
        lbl_4_data_2F0C[lbl_4_data_2F18]();
    }
}

void fn_4_ACF0(void) {
    u32 v0;
    u32 t0;
    t0 = fn_1_BA144((u32 *)&lbl_4_bss_5630);
    v0 = t0;
    if (t0 == 0) {
    lbl_4_data_2F1C = 1;
    } else {
    if ((s8)t0 == 1) {
    lbl_4_bss_5678 = 78;
    }
    }
}

void fn_4_AD44(void) {
    u32 t0;
    t0 = fn_1_B7C00();
    if ((t0 & 0xFF) == 0) {
    fn_1_BC310(&lbl_4_bss_5630);
    }
}

void fn_4_AD78(void) {
    fn_1_C0510(&lbl_4_bss_5630);
    lbl_4_data_2F1C = 2;
}

// fn_4_ADAC: empty in retail (single blr).
void fn_4_ADAC(void) {
}

void fn_4_ADB0(void) {
    u32 t0;
    t0 = fn_1_B7C00();
    if ((t0 & 0xFF) == 0) {
    lbl_4_data_2F1C = 0;
    fn_1_C1394(&lbl_4_bss_5630);
    }
}

// fn_4_ADF0: empty in retail (single blr).
void fn_4_ADF0(void) {
}
