#include "types.h"
#include "msl/double_words.h"


/* --- dol/floor.c --- */
extern double j0(double);

static const double huge = 1.0e300;

double floor(double x) {
    int hi_word;
    int lo_word;
    int exponent;
    unsigned int i;
    unsigned int j;
    hi_word = DOUBLE_HI(int, x);
    lo_word = DOUBLE_LO(int, x);
    exponent = ((hi_word >> 20) & 0x7ff) - 0x3ff;
    if (exponent < 20) {
        if (exponent < 0) {
            if (huge + x > 0.0) {
                if (hi_word >= 0) {
                    hi_word = lo_word = 0;
                } else if (((hi_word & 0x7fffffff) | lo_word) != 0) {
                    hi_word = 0xbff00000;
                    lo_word = 0;
                }
            }
        } else {
            i = 0x000fffff >> exponent;
            if (((hi_word & i) | lo_word) == 0)
                return x;
            if (huge + x > 0.0) {
                if (hi_word < 0)
                    hi_word += 0x00100000 >> exponent;
                hi_word &= ~i;
                lo_word = 0;
            }
        }
    } else if (exponent > 51) {
        if (exponent == 0x400)
            return x + x;
        return x;
    } else {
        i = 0xffffffffU >> (exponent - 20);
        if ((lo_word & i) == 0)
            return x;
        if (huge + x > 0.0) {
            if (hi_word < 0) {
                if (exponent == 20) {
                    hi_word += 1;
                } else {
                    j = lo_word + (1 << (52 - exponent));
                    if (j < (unsigned int)lo_word)
                        hi_word += 1;
                    lo_word = j;
                }
            }
            lo_word &= ~i;
        }
    }
    DOUBLE_HI(int, x) = hi_word;
    DOUBLE_LO(int, x) = lo_word;
    return x;
}
