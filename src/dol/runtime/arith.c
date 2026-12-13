#include "types.h"

/* MSL arith.c (Metrowerks runtime library). */
typedef struct DivResult {
    s32 quot;
    s32 rem;
} DivResult;

DivResult div(s32 numer, s32 denom) {
    DivResult result;
    s32 numer_sign = 1;
    s32 denom_sign = 1;

    if (numer < 0) {
        numer = -numer;
        numer_sign = -1;
    }

    if (denom < 0) {
        denom = -denom;
        denom_sign = -1;
    }

    result.quot = (numer / denom) * (numer_sign * denom_sign);
    result.rem = numer * numer_sign - denom_sign * (result.quot * denom);
    return result;
}
