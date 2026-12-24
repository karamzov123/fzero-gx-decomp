#include "types.h"
#include "ppc_intrinsics.h"
#include "msl/double_words.h"


/* --- dol/__kernel_tan.c --- */
static const double one = 1.00000000000000000000e+00;

static const double pio4 = 7.85398163397448278999e-01;

static const double pio4lo = 3.06161699786838301793e-17;


static inline double fabs(double x) {
    return PPC_FABS(x);
}

double __kernel_tan(double x, double y, int iy);

/* --- dol/copysign.c --- */
/* --- dol/copysign.c --- */
typedef union {
    f64 value;
    DOUBLE_WORDS(u32, u32) words;
} DoubleBits;

f64 copysign(f64 a, f64 b) {
    DoubleBits other;
    DoubleBits result;

    result.value = a;
    other.value = b;
    result.words.hi = (result.words.hi & 0x7FFFFFFF) | (other.words.hi & 0x80000000);
    return result.value;
}
