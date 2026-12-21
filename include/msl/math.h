#ifndef MSL_MATH_H
#define MSL_MATH_H

/* The part of MSL's math.h that the compiled code shows. MWCC does not pool the .rodata objects of a file
 * that defines an extern inline function with static constants, whether or not the function is used:
 * retail files whose literals are loaded one by one include this header (docs/MWCC_IDIOMS.md). */

double cos(double x);
double log(double x);

#ifdef __MWERKS__
extern inline float sqrtf(float x) {
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;

    if (x > 0.0f) {
        double guess = __frsqrte((double)x);

        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#else
static inline float sqrtf(float x) {
    return x > 0.0f ? __builtin_sqrtf(x) : x;
}
#endif

#endif
