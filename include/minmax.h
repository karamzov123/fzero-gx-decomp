#ifndef MINMAX_H
#define MINMAX_H

/* The order of the two bound tests changes the compiled code, hence two clamps. */
#define CLAMP_LOW_FIRST(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#define CLAMP_HIGH_FIRST(x, lo, hi) ((x) > (hi) ? (hi) : ((x) < (lo) ? (lo) : (x)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ABS(x) ((x) < 0 ? -(x) : (x))

#endif
