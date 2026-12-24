
#include "types.h"
#include "ppc_intrinsics.h"
#include "msl/double_words.h"

extern int __kernel_rem_pio2(double *, double *, int, int, int, const int *);
static const int two_over_pi[66] = {
    10680707, 7228996, 1387004, 2578385, 16069853, 12639074, 9804092, 4427841, 16666979, 11263675, 12935607, 2387514, 4345298, 14681673, 3074569, 13734428, 16653803, 1880361, 10960616, 8533493, 3062596, 8710556, 7349940, 6258241, 3772886, 3769171, 3798172, 8675211, 12450088, 3874808, 9961438, 366607, 15675153, 9132554, 7151469, 3571407, 2607881, 12013382, 4155038, 6285869, 7677882, 13102053, 15825725, 473591, 9065106, 15363067, 6271263, 9264392, 5636912, 4652155, 7056368, 13614112, 10155062, 1944035, 9527646, 15080200, 6658437, 6231200, 6832269, 16767104, 5075751, 3212806, 1398474, 7579849, 6349435, 12618859
};

static const int npio2_hw[32] = {
    1073291771, 1074340347, 1074977148, 1075388923, 1075800698, 1076025724, 1076231611, 1076437499, 1076643386, 1076849274, 1076971356, 1077074300, 1077177244, 1077280187, 1077383131, 1077486075, 1077589019, 1077691962, 1077794906, 1077897850, 1077968460, 1078019932, 1078071404, 1078122876, 1078174348, 1078225820, 1078277292, 1078328763, 1078380235, 1078431707, 1078483179, 1078534651
};

static const double zero = 0.0;

static const double half = 0.5;

static const double two24 = 1.67772160000000000000e+07;

static const double invpio2 = 6.36619772367581382433e-01;

static const double pio2_1 = 1.57079632673412561417e+00;

static const double pio2_1t = 6.07710050650619224932e-11;

static const double pio2_2 = 6.07710050630396597660e-11;

static const double pio2_2t = 2.02226624879595063154e-21;

static const double pio2_3 = 2.02226624871116645580e-21;

static const double pio2_3t = 8.47842766036889956997e-32;

int __ieee754_rem_pio2(double x, double *y) {
    double z, w, t, r, fn;
    double tx[3];
    int x_exponent, i, j, nx, n, ix, hx;
    hx = DOUBLE_HI(int, x);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3fe921fb) {
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4002d97c) {
        if (hx > 0) {
            z = x - pio2_1;
            if (ix != 0x3ff921fb) {
                y[0] = z - pio2_1t;
                y[1] = (z - y[0]) - pio2_1t;
            } else {
                z -= pio2_2;
                y[0] = z - pio2_2t;
                y[1] = (z - y[0]) - pio2_2t;
            }
            return 1;
        } else {
            z = x + pio2_1;
            if (ix != 0x3ff921fb) {
                y[0] = z + pio2_1t;
                y[1] = (z - y[0]) + pio2_1t;
            } else {
                z += pio2_2;
                y[0] = z + pio2_2t;
                y[1] = (z - y[0]) + pio2_2t;
            }
            return -1;
        }
    }
    if (ix <= 0x413921fb) {
        t = PPC_FABS(x);
        n = (int)(t * invpio2 + half);
        fn = (double)n;
        r = t - fn * pio2_1;
        w = fn * pio2_1t;
        if (n < 32 && ix != npio2_hw[n - 1]) {
            y[0] = r - w;
        } else {
            j = ix >> 20;
            y[0] = r - w;
            i = j - ((DOUBLE_HI(int, y[0]) >> 20) & 0x7ff);
            if (i > 16) {
                t = r;
                r = t - fn * pio2_2;
                w = fn * pio2_2t - ((t - r) - fn * pio2_2);
                y[0] = r - w;
                i = j - ((DOUBLE_HI(int, y[0]) >> 20) & 0x7ff);
                if (i > 49) {
                    t = r;
                    w = fn * pio2_3;
                    r = t - w;
                    w = fn * pio2_3t - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        }
        return n;
    }
    if (ix >= 0x7ff00000) {
        y[0] = y[1] = x - x;
        return 0;
    }
    DOUBLE_LO(int, z) = DOUBLE_LO(int, x);
    x_exponent = (ix >> 20) - 1046;
    DOUBLE_HI(int, z) = ix - (x_exponent << 20);
    for (i = 0; i < 2; i++) {
        tx[i] = (double)(int)z;
        z = (z - tx[i]) * two24;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == zero)
        nx--;
    n = __kernel_rem_pio2(tx, y, x_exponent, nx, 2, two_over_pi);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
