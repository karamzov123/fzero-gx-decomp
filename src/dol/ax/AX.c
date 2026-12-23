/* dol/ax is built with the default flags: no per-unit extra_cflags (the five -inline on,noauto units match without it). */
#include "version.h"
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

extern void OSRegisterVersion(const char *id);
extern void __AXAllocInit(void);
extern void __AXAuxInit(void);
extern void __AXClInit(void);
#if VERSION == VERSION_PAL
extern void __AXOutInit(u32 outputBufferMode);
#else
extern void __AXOutInit(void);
#endif
extern void __AXSPBInit(void);
extern void __AXVPBInit(void);
#if VERSION == VERSION_PAL
const char *__AXVersion = "<< Dolphin SDK - AX\trelease build: Jul 29 2003 16:15:36 (0x2301) >>";
#else
const char *__AXVersion = "<< Dolphin SDK - AX\trelease build: Mar 11 2003 11:19:39 (0x2301) >>";
#endif

#if VERSION == VERSION_PAL
void AXInitEx(u32 outputBufferMode);

void AXInit(void) {
    AXInitEx(0);
}

void AXInitEx(u32 outputBufferMode) {
    OSRegisterVersion(__AXVersion);
    __AXAllocInit();
    __AXVPBInit();
    __AXSPBInit();
    __AXAuxInit();
    __AXClInit();
    __AXOutInit(outputBufferMode);
}
#else
void AXInit(void) {
    OSRegisterVersion(__AXVersion);
    __AXAllocInit();
    __AXVPBInit();
    __AXSPBInit();
    __AXAuxInit();
    __AXClInit();
    __AXOutInit();
}
#endif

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
