/* dol/ax is built with the default flags: no per-unit extra_cflags (the five -inline on,noauto units match without it). */
#include <types.h>
#include <dolphin/os/OSInterrupt.h>
#include "types.h"

u8 lbl_801A6AB0[8];
u8 lbl_801A6AA8[8];
u8 lbl_801A6AA0[8];
u8 lbl_801A6A98[8];
u8 lbl_801A6A90[8];
u8 lbl_801A6A88[8];
u8 lbl_801A6A80[8];
u8 lbl_801A6A78[8];
u8 lbl_801A6A70[8];
u8 lbl_801A6A68[8];
u8 lbl_801A6A60[8];
u8 lbl_801A6A58[8];
u8 lbl_801A6A50[8];
u8 lbl_801A6A48[8];
u8 lbl_801A6A40[8];
u8 lbl_801A6A38[8];
u8 lbl_801A6A30[8];
u8 lbl_801A6A28[8];

void fn_80020724(void) {
    lbl_801A6AB0[0] = 0;
    lbl_801A6AB0[0] = 0;
    lbl_801A6AA8[0] = 0;
    lbl_801A6AA0[0] = 0;
    lbl_801A6A98[0] = 0;
    lbl_801A6A90[0] = 0;
    lbl_801A6A88[0] = 0;
    lbl_801A6A80[0] = 0;
    lbl_801A6A78[0] = 0;
    lbl_801A6A70[0] = 0;
    lbl_801A6A68[0] = 0;
    lbl_801A6A60[0] = 0;
    lbl_801A6A58[0] = 0;
    lbl_801A6A50[0] = 0;
    lbl_801A6A48[0] = 0;
    lbl_801A6A40[0] = 0;
    lbl_801A6A38[0] = 0;
    lbl_801A6A30[0] = 0;
    lbl_801A6A28[0] = 0;
}

extern u32 OSRegisterVersion(const char *);
extern u32 fn_80020874(u32);
extern u32 fn_80020D58(u32);
extern u32 fn_800218EC(u32);
extern u32 fn_80021C7C(u32);
extern u32 fn_80022420(u32);
extern u32 fn_80022EA4(u32);
const char *__AXVersion = "<< Dolphin SDK - AX\trelease build: Mar 11 2003 11:19:39 (0x2301) >>";

u32 fn_80020778(void) {
    u32 t0, t1, t2, t3, t4, t5;
    t0 = OSRegisterVersion(__AXVersion);
    t1 = fn_80020874(t0);
    t2 = fn_80022EA4(t1);
    t3 = fn_80022420(t2);
    t4 = fn_80020D58(t3);
    t5 = fn_800218EC(t4);
    return fn_80021C7C(t5);
}

extern void fn_80020928(void);
extern void fn_800230A0(void);
extern void fn_8002244C(void);
extern void fn_80020E3C(void);
extern void fn_80021910(void);
extern void fn_80021FBC(void);

void fn_800207B4(void) {
    fn_80020928();
    fn_800230A0();
    fn_8002244C();
    fn_80020E3C();
    fn_80021910();
    fn_80021FBC();
}
