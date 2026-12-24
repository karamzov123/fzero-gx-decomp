/* dol/ax is built with the default flags: no per-unit extra_cflags (the five -inline on,noauto units match without it). */
#include "version.h"
#include <types.h>
#include <dolphin/os/OSInterrupt.h>
#include "types.h"

u8 ax_cleared_bytes_00[8];
u8 ax_cleared_bytes_01[8];
u8 ax_cleared_bytes_02[8];
u8 ax_cleared_bytes_03[8];
u8 ax_cleared_bytes_04[8];
u8 ax_cleared_bytes_05[8];
u8 ax_cleared_bytes_06[8];
u8 ax_cleared_bytes_07[8];
u8 ax_cleared_bytes_08[8];
u8 ax_cleared_bytes_09[8];
u8 ax_cleared_bytes_10[8];
u8 ax_cleared_bytes_11[8];
u8 ax_cleared_bytes_12[8];
u8 ax_cleared_bytes_13[8];
u8 ax_cleared_bytes_14[8];
u8 ax_cleared_bytes_15[8];
u8 ax_cleared_bytes_16[8];
u8 ax_cleared_bytes_17[8];

void AXClearUnreadBytes(void) {
    ax_cleared_bytes_00[0] = 0;
    ax_cleared_bytes_00[0] = 0;
    ax_cleared_bytes_01[0] = 0;
    ax_cleared_bytes_02[0] = 0;
    ax_cleared_bytes_03[0] = 0;
    ax_cleared_bytes_04[0] = 0;
    ax_cleared_bytes_05[0] = 0;
    ax_cleared_bytes_06[0] = 0;
    ax_cleared_bytes_07[0] = 0;
    ax_cleared_bytes_08[0] = 0;
    ax_cleared_bytes_09[0] = 0;
    ax_cleared_bytes_10[0] = 0;
    ax_cleared_bytes_11[0] = 0;
    ax_cleared_bytes_12[0] = 0;
    ax_cleared_bytes_13[0] = 0;
    ax_cleared_bytes_14[0] = 0;
    ax_cleared_bytes_15[0] = 0;
    ax_cleared_bytes_16[0] = 0;
    ax_cleared_bytes_17[0] = 0;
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
