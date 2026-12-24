#include "types.h"
#include "msl/string.h"

/* ADXERR_ItoA2, from the CC0 MK Deception decomp (adx_errs.c) */

extern char *strncat(char *destination, const char *source, unsigned long size);
typedef void (*AdxErrCallback)(void *, const char *);
static AdxErrCallback adxerr_func = 0;
static void *adxerr_obj = 0;
static signed char adxerr_tmp[32];
static char adxerr_msg[256];

static inline void adxerr_itoa(int value, signed char* string, int length)
{
    int i;
    int n;
    int l;

    for (i = 0; i < 32; i++) {
        string[i] = value % 10;
        value /= 10;
        if (value == 0) {
            string[i] = '\0';
            break;
        }
    }

    l = strlen((const char*)adxerr_tmp);
    n = length - 1;
    if (l < n) {
        n = l;
    }
    for (i = 0; i < n; i++) {
        string[i] = adxerr_tmp[n - 1 - i];
    }
    string[i] = '\0';
}

void ADXERR_ItoA2(int first_number, int second_number, signed char* string, int length)
{
    adxerr_itoa(first_number, string, length);
    strncat((char*)string, " ", length - strlen((const char*)string) - 1);
    adxerr_itoa(second_number, string + strlen((const char*)string),
                4 - strlen((const char*)string));
}

extern void SVM_CallErr(const char *, ...);
extern void SVM_SetCbErr(void (*)(void *, const char *), void *);
void ADXERR_CallErrFunc2(const char *message1, const char *message2) {
    strncpy(adxerr_msg, message1, 255);
    strncat(adxerr_msg, message2, 255);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

void ADXERR_CallErrFunc1(const char *message) {
    strncpy(adxerr_msg, message, 255);
    if (adxerr_func != 0) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
    SVM_CallErr(adxerr_msg);
}

/* ADXERR_EntryErrFunc */
void ADXERR_EntryErrFunc(AdxErrCallback callback, void *object) {
    adxerr_func = callback;
    adxerr_obj = object;
    SVM_SetCbErr(callback, object);
}

void ADXERR_Finish(void) {
    memset(adxerr_msg, 0, 256);
    adxerr_func = 0;
    adxerr_obj = 0;
}

void ADXERR_Init(void) {
    memset(adxerr_msg, 0, 256);
    adxerr_func = 0;
    adxerr_obj = 0;
}
