#include "msl/decimal_internal.h"


/* --- dol/__timesdec.c --- */
#define SIGDIGLEN 36

/* MSL ansi_fp.c __timesdec: decimal significand multiplication with round-half-even */
void __timesdec(decimal *result, const decimal *x, const decimal *y);

/* --- dol/div.c --- */
typedef struct DivResult {
    s32 quot;
    s32 rem;
} DivResult;

DivResult div(s32 numer, s32 denom) {
    s32 quotient;
    s32 numer_sign = 1;
    s32 denom_sign = 1;
    DivResult result;

    if (numer < 0) {
        numer = -numer;
        numer_sign = -1;
    }
    if (denom < 0) {
        denom = -denom;
        denom_sign = -1;
    }

    quotient = numer_sign * denom_sign * (numer / denom);
    result.quot = quotient;
    result.rem = numer * numer_sign - denom_sign * (quotient * denom);
    return result;
}
