#include "dol/gcci.h"
#include "dol/mfci.h"

static const char s_adx_gcsdk_ver[] = "\nADXGCSDK Ver.05Sep2002Patch2 Build:May  9 2003 17:11:18\n";
static const char *const s_adx_gcsdk_ver_ptr = s_adx_gcsdk_ver;
static const char s_mfs[] = "MFS";
static const char s_gcd[] = "GCD";

extern void cvFsEntryErrFunc(CvFsErrorCallback, void *);
extern void cvFsSetDefDev(const char *);
extern void ADXERR_CallErrFunc1(const char *, const char *);

void adxgc_err_dvd(void *object, const char *message, void *handle);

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

void adxgc_err_dvd(void *object, const char *message, void *handle) {
    ADXERR_CallErrFunc1(message, message);
}
