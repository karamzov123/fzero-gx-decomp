#include "types.h"
#include "version.h"

typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[0x1D];
    s8 unk_22;
    u8 pad_23[0x25];
} Obj_4_bss_5630;

extern void fn_1_B9BE0(void);
extern void fn_1_B9DE8(Obj_4_bss_5630 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1380F0(void* arg0);
extern void fn_1_13ABA8(u32 arg0);
extern u8 fn_1_B7C00(void);
extern s32 fn_1_BA144(Obj_4_bss_5630 *);
extern void fn_1_BC310(Obj_4_bss_5630 *);
extern void fn_1_C0510(Obj_4_bss_5630 *);
extern void fn_1_C1394(Obj_4_bss_5630 *);
#include "game/game_main.h"

void option_b_state0_update(void);
void option_b_state1_update(void);
void option_b_state2_update(void);
void option_b_state0_draw(void);
void option_b_state1_draw(void);
void option_b_state2_draw(void);

/* per state: the update handlers (option_b_update) and the draw handlers (option_b_draw) */
void (*lbl_4_data_2F00[3])(void) = {option_b_state0_update, option_b_state1_update, option_b_state2_update};
void (*lbl_4_data_2F0C[3])(void) = {option_b_state0_draw, option_b_state1_draw, option_b_state2_draw};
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
void option_b_init(void) {
    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_4_bss_5630);
    lbl_4_bss_5630.unk_0 = 4;
    lbl_4_bss_5630.unk_0 |= 0x10;
    lbl_4_bss_5630.unk_0 |= 0x20;
    lbl_4_bss_5630.unk_4 = 0xc;
    lbl_4_data_2F1C = 0;
}

void option_b_finish(void) {
    fn_1_B9C0C();
}

u32 option_b_update(void) {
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

void option_b_draw(void) {
    fn_1_1380F0(lbl_4_data_2F60[lbl_801A66B4]);
#if VERSION == VERSION_JPN
    fn_1_13ABA8(0x28000000);
#else
    if (fn_1_B7C00() || lbl_4_bss_5630.unk_22 == 2) {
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

void option_b_state0_update(void) {
    s8 result = fn_1_BA144(&lbl_4_bss_5630);

    if (result == 0) {
        lbl_4_data_2F1C = 1;
    } else if (result == 1) {
        lbl_4_bss_5678 = 78;
    }
}

void option_b_state0_draw(void) {
    if (fn_1_B7C00() == 0) {
        fn_1_BC310(&lbl_4_bss_5630);
    }
}

void option_b_state1_update(void) {
    fn_1_C0510(&lbl_4_bss_5630);
    lbl_4_data_2F1C = 2;
}

// option_b_state1_draw: empty in retail (single blr).
void option_b_state1_draw(void) {
}

void option_b_state2_update(void) {
    if (fn_1_B7C00() == 0) {
        lbl_4_data_2F1C = 0;
        fn_1_C1394(&lbl_4_bss_5630);
    }
}

// option_b_state2_draw: empty in retail (single blr).
void option_b_state2_draw(void) {
}
