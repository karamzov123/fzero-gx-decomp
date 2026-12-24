
#include "types.h"
#include "msl/double_words.h"

static const double one = 1.00000000000000000000e+00;

static const double C1 = 4.16666666666666019037e-02;

static const double C2 = -1.38888888888741095749e-03;

static const double C3 = 2.48015872894767294178e-05;

static const double C4 = -2.75573143513906633035e-07;

static const double C5 = 2.08757232129817482790e-09;

static const double C6 = -1.13596475577881948265e-11;

double __kernel_cos(double x, double y) {
    double a;
    double hz;
    double z;
    double r;
    double qx;
    int ix;
    ix = DOUBLE_HI(int, x) & 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((int)x == 0)
            return one;
    }
    z = x * x;
    r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))));
    if (ix < 0x3fd33333)
        return one - (0.5 * z - (z * r - x * y));
    if (ix > 0x3fe90000) {
        qx = 0.28125;
    } else {
        DOUBLE_HI(int, qx) = ix - 0x00200000;
        DOUBLE_LO(int, qx) = 0;
    }
    hz = 0.5 * z - qx;
    a = one - qx;
    return a - (hz - (z * r - x * y));
}
