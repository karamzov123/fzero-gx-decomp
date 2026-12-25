#include "types.h"

int UTY_CmpTime(int a, int b, int c, int d) {
    int result;

    if (a * (f64)d <= c * (f64)b) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
