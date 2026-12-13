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
extern u32 __AXAllocInit(u32);
extern u32 __AXAuxInit(u32);
extern u32 __AXClInit(u32);
extern u32 __AXOutInit(u32);
extern u32 __AXSPBInit(u32);
extern u32 __AXVPBInit(u32);
const char *__AXVersion = "<< Dolphin SDK - AX\trelease build: Mar 11 2003 11:19:39 (0x2301) >>";

u32 AXInit(void) {
    u32 t0, t1, t2, t3, t4, t5;
    t0 = OSRegisterVersion(__AXVersion);
    t1 = __AXAllocInit(t0);
    t2 = __AXVPBInit(t1);
    t3 = __AXSPBInit(t2);
    t4 = __AXAuxInit(t3);
    t5 = __AXClInit(t4);
    return __AXOutInit(t5);
}

extern void __AXAllocQuit(void);
extern void __AXVPBQuit(void);
extern void __AXSPBQuit(void);
extern void __AXAuxQuit(void);
extern void __AXClQuit(void);
extern void __AXOutQuit(void);

void AXQuit(void) {
    __AXAllocQuit();
    __AXVPBQuit();
    __AXSPBQuit();
    __AXAuxQuit();
    __AXClQuit();
    __AXOutQuit();
}
