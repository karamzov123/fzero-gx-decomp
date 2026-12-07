#include "dol/gcci.h"
#include "dol/mfci.h"

static const char s_adx_gcsdk_ver[] = "\nADXGCSDK Ver.05Sep2002Patch2 Build:May  9 2003 17:11:18\n";
static const char *const s_adx_gcsdk_ver_ptr = s_adx_gcsdk_ver;
static const char s_mfs[] = "MFS";
static const char s_gcd[] = "GCD";

extern void fn_8005466C(void (*)(u32, u32), u32);
extern void fn_800551D0(const char *);
extern u32 fn_800474E4(u32, u32);

void fn_8004ECF4(u32 arg0, u32 arg1);

void fn_8004EC34(u32 *p) {
    /* retail keeps this dead load of the version string pointer: a volatile read reproduces it */
    *(const char *const volatile *)&s_adx_gcsdk_ver_ptr;
    fn_8005466C(fn_8004ECF4, 0);
    fn_80055304((char *)s_mfs, fn_8005A5A8, 0);
    fn_8005466C(fn_8004ECF4, 0);
    fn_80055304((char *)s_gcd, fn_80056584, 0);
    fn_800551D0(s_gcd);
    if (p) {
        fn_800565F0(0, 0, 0, (s32)*p);
    } else {
        fn_800565F0(0, 0, 0, 0);
    }
}

void fn_8004ECF4(u32 arg0, u32 arg1) {
    fn_800474E4(arg1, arg1);
}
