#include "types.h"
#include "msl/string.h"

/* --- dol/ADXERR_ItoA2.c --- */
/* --- dol/ADX_DecodeInfoExLoop.c --- */
/* --- dol/ADX_DecodeInfoExLoop.c --- */
typedef union AdxHeaderMagic {
    unsigned short value;
    struct {
        unsigned char high;
        unsigned char low;
    } bytes;
} AdxHeaderMagic;

typedef union AdxHeaderOffset {
    short value;
} AdxHeaderOffset;

typedef struct AdxHeader {
    AdxHeaderMagic magic;
    AdxHeaderOffset copyright_offset;
    unsigned char encoding;
    unsigned char block_size;
    unsigned char bits_per_sample;
    unsigned char channel_count;
    unsigned char sample_rate_0;
    unsigned char sample_rate_1;
    unsigned char sample_rate_2;
    unsigned char sample_rate_3;
    unsigned char total_samples_0;
    unsigned char total_samples_1;
    unsigned char total_samples_2;
    unsigned char total_samples_3;
    unsigned short highpass_frequency;
    unsigned char version;
    unsigned char flags;
    unsigned char reserved[4];
    unsigned short delay[4];
} AdxHeader;

static inline int decode_info_header(AdxHeader *header, int buffer_len, unsigned int *version) {
    int result = 0;
    if (buffer_len < 0x14) {
        result = -1;
    } else if (header->magic.value != 0x8000) {
        result = -2;
    } else if (header->copyright_offset.value < 0x10) {
        result = -1;
    } else {
        *version = header->version;
    }
    return result;
}

int ADX_DecodeInfoExLoop(signed char *buffer, int buffer_len, int *inserted_samples, short *num_loops,
                short *loop_type, int *start_sample, int *start_offset, int *end_sample,
                int *end_offset);

/* --- dol/ADX_DecodeInfoExIdly.c --- */
/* --- dol/ADX_DecodeInfoExIdly.c --- */
/* --- dol/ADX_DecodeInfoExIdly.c --- */

/* --- dol/ADX_DecodeInfoExVer.c --- */

/* --- dol/ADX_DecodeInfoExADPCM2.c --- */

/* --- dol/ADX_DecodeInfo.c --- */

/* --- dol/ADX_ScanInfoCode.c --- */
int ADX_ScanInfoCode(signed char *buffer, int buffer_len, short *data_len);

/* --- dol/ADX_GetCoefficient.c --- */
/* ADX_GetCoefficient (adx_dcd.c, CRI ADX): IIR prediction coefficients for a cutoff. */

extern f64 fn_80087E80(f64 value);

void ADX_GetCoefficient(s32 arg0, s32 arg1, short *arg2, short *arg3);

/* --- dol/fn_80046F7C.c --- */
void fn_80046F7C(u32 value);

/* --- dol/ADXERR_ItoA2.c --- */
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

void ADXERR_ItoA2(int value1, int value2, signed char* string, int length)
{
    adxerr_itoa(value1, string, length);
    strncat((char*)string, " ", length - strlen((const char*)string) - 1);
    adxerr_itoa(value2, string + strlen((const char*)string),
                4 - strlen((const char*)string));
}

/* --- dol/adx/adx_errs.c --- */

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
void fn_80047548(AdxErrCallback callback, void *object) {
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
