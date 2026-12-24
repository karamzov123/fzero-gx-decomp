/* MSL math_api.c, after zeldaret/tp (CC0, state/sdkimports/licenses/tp.txt). Only the Japan link keeps
 * __fpclassifyd: its math library calls it where the other two inline it. */

#include "msl/double_words.h"
#define __HI(x) DOUBLE_HI(int, x)
#define __LO(x) DOUBLE_LO(int, x)

int __fpclassifyd(double x) {
    switch (__HI(x) & 0x7ff00000) {
    case 0x7ff00000:
        if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff))
            return 1;
        return 2;
    case 0:
        if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff))
            return 5;
        return 3;
    }
    return 4;
}
