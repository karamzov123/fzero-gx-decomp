#include "dol/gcci.h"
#include "dol/mfci.h"

static const char s_adx_gcsdk_ver[] = "\nADXGCSDK Ver.05Sep2002Patch2 Build:May  9 2003 17:11:18\n";
static const char *const s_adx_gcsdk_ver_ptr = s_adx_gcsdk_ver;
static const char s_mfs[] = "MFS";
static const char s_gcd[] = "GCD";

extern void cvFsEntryErrFunc(void (*)(u32, u32), u32);
extern void cvFsSetDefDev(const char *);
extern u32 ADXERR_CallErrFunc1(u32, u32);

void adxgc_err_dvd(u32 arg0, u32 arg1);

void ADXGC_SetupDvdFs(u32 *p) {
    /* retail keeps this dead load of the version string pointer: a volatile read reproduces it */
    *(const char *const volatile *)&s_adx_gcsdk_ver_ptr;
    cvFsEntryErrFunc(adxgc_err_dvd, 0);
    cvFsAddDev((char *)s_mfs, mfCiGetInterface, 0);
    cvFsEntryErrFunc(adxgc_err_dvd, 0);
    cvFsAddDev((char *)s_gcd, gcCiGetInterface, 0);
    cvFsSetDefDev(s_gcd);
    if (p) {
        gcCiSetRdMode(0, 0, 0, (s32)*p);
    } else {
        gcCiSetRdMode(0, 0, 0, 0);
    }
}

void adxgc_err_dvd(u32 arg0, u32 arg1) {
    ADXERR_CallErrFunc1(arg1, arg1);
}
