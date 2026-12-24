#include "types.h"
#include "msl/double_words.h"


/* --- dol/ldexp.c --- */
enum { FP_NAN = 1, FP_INFINITE = 2, FP_ZERO = 3, FP_NORMAL = 4, FP_SUBNORMAL = 5 };

extern double copysign(double, double);

static inline int classify_double(double value) {
    switch (DOUBLE_HI(int, value) & 0x7ff00000) {
    case 0x7ff00000:
        if ((DOUBLE_HI(int, value) & 0x000fffff) || DOUBLE_LO(int, value))
            return FP_NAN;
        return FP_INFINITE;
    case 0:
        if ((DOUBLE_HI(int, value) & 0x000fffff) || DOUBLE_LO(int, value))
            return FP_SUBNORMAL;
        return FP_ZERO;
    }
    return FP_NORMAL;
}

static const double two54 = 1.80143985094819840000e+16;

static const double twom54 = 5.55111512312578270212e-17;

static const double big = 1.0e+300;

static const double tiny = 1.0e-300;

double ldexp(double x, int exponent);

/* --- dol/modf.c --- */
/* --- dol/modf.c --- */
extern double j0(double);

static const double one = 1.0;

double modf(double x, double *iptr) {
    int hi_word;
    int lo_word;
    int exponent;
    unsigned int i;
    hi_word = DOUBLE_HI(int, x);
    lo_word = DOUBLE_LO(int, x);
    exponent = ((hi_word >> 20) & 0x7ff) - 0x3ff;
    if (exponent < 20) {
        if (exponent < 0) {
            DOUBLE_HI(int, *iptr) = hi_word & 0x80000000;
            DOUBLE_LO(int, *iptr) = 0;
            return x;
        } else {
            i = 0x000fffff >> exponent;
            if (((hi_word & i) | lo_word) == 0) {
                *iptr = x;
                DOUBLE_HI(int, x) &= 0x80000000;
                DOUBLE_LO(int, x) = 0;
                return x;
            } else {
                DOUBLE_HI(int, *iptr) = hi_word & ~i;
                DOUBLE_LO(int, *iptr) = 0;
                return x - *iptr;
            }
        }
    } else if (exponent > 51) {
        *iptr = x * one;
        DOUBLE_HI(int, x) &= 0x80000000;
        DOUBLE_LO(int, x) = 0;
        return x;
    } else {
        i = (unsigned int)0xffffffff >> (exponent - 20);
        if ((lo_word & i) == 0) {
            *iptr = x;
            DOUBLE_HI(int, x) &= 0x80000000;
            DOUBLE_LO(int, x) = 0;
            return x;
        } else {
            DOUBLE_HI(int, *iptr) = hi_word;
            DOUBLE_LO(int, *iptr) = lo_word & ~i;
            return x - *iptr;
        }
    }
}
