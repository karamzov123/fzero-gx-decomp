#include "types.h"


/* --- dol/__kernel_rem_pio2.c --- */
extern double ldexp(double, int);

extern double floor(double);

const int init_jk[4] = {
    2, 3, 4, 6
};

const double PIo2[8] = {
    1.5707962512969971, 7.5497894158615964e-08, 5.3903025299577648e-15, 3.2820034158079129e-22, 1.2706557530806761e-29, 1.2293330898111133e-36, 2.7337005381646456e-44, 2.1674168387780482e-51
};

static const double zero = 0.0;

static const double one = 1.0;

static const double two24 = 1.67772160000000000000e+07;

static const double twon24 = 5.96046447753906250000e-08;

int __kernel_rem_pio2(double *x, double *y, int x_exponent, int nx, int prec, const int *ipio2) {
    int jz;
    int jx;
    int jv;
    int jp;
    int jk;
    int carry;
    int n;
    int iq[20];
    int i;
    int j;
    int k;
    int m;
    int z_exponent;
    int ih;
    double z;
    double fw;
    double f[20];
    double fq[20];
    double q[20];
    jk = init_jk[prec];
    jp = jk;
    jx = nx - 1;
    jv = (x_exponent - 3) / 24;
    if (jv < 0)
        jv = 0;
    z_exponent = x_exponent - 24 * (jv + 1);
    j = jv - jx;
    m = jx + jk;
    for (i = 0; i <= m; ++i, ++j)
        f[i] = j < 0 ? zero : (double)ipio2[j];
    for (i = 0; i <= jk; ++i) {
        fw = 0.0;
        for (j = 0; j <= jx; ++j)
            fw += x[j] * f[jx + i - j];
        q[i] = fw;
    }
    jz = jk;
    for (;;) {
        for (i = 0, j = jz, z = q[jz]; j > 0; ++i, --j) {
            fw = (double)(int)(twon24 * z);
            iq[i] = (int)(z - two24 * fw);
            z = q[j - 1] + fw;
        }
        z = ldexp(z, z_exponent);
        z -= 8.0 * floor(z * 0.125);
        n = (int)z;
        z -= (double)n;
        ih = 0;
        if (z_exponent > 0) {
            i = iq[jz - 1] >> (24 - z_exponent);
            n += i;
            iq[jz - 1] -= i << (24 - z_exponent);
            ih = iq[jz - 1] >> (23 - z_exponent);
        } else if (z_exponent == 0) {
            ih = iq[jz - 1] >> 23;
        } else if (z >= 0.5) {
            ih = 2;
        }
        if (ih > 0) {
            ++n;
            carry = 0;
            for (i = 0; i < jz; ++i) {
                j = iq[i];
                if (carry == 0) {
                    if (j != 0) {
                        carry = 1;
                        iq[i] = 0x1000000 - j;
                    }
                } else {
                    iq[i] = 0xFFFFFF - j;
                }
            }
            if (z_exponent > 0) {
                switch (z_exponent) {
                case 1:
                    iq[jz - 1] &= 0x7FFFFF;
                    break;
                case 2:
                    iq[jz - 1] &= 0x3FFFFF;
                    break;
                }
            }
            if (ih == 2) {
                z = one - z;
                if (carry != 0)
                    z -= ldexp(one, z_exponent);
            }
        }
        if (z == zero) {
            j = 0;
            for (i = jz - 1; i >= jk; --i)
                j |= iq[i];
            if (j == 0) {
                for (k = 1; iq[jk - k] == 0; ++k) {
                }
                for (i = jz + 1; i <= jz + k; ++i) {
                    f[jx + i] = (double)ipio2[jv + i];
                    fw = 0.0;
                    for (j = 0; j <= jx; ++j)
                        fw += x[j] * f[jx + i - j];
                    q[i] = fw;
                }
                jz += k;
                continue;
            }
        }
        break;
    }
    if (z == 0.0) {
        --jz;
        z_exponent -= 24;
        while (iq[jz] == 0) {
            --jz;
            z_exponent -= 24;
        }
    } else {
        z = ldexp(z, -z_exponent);
        if (z >= two24) {
            fw = (double)(int)(twon24 * z);
            iq[jz] = (int)(z - two24 * fw);
            ++jz;
            z_exponent += 24;
            iq[jz] = (int)fw;
        } else {
            iq[jz] = (int)z;
        }
    }
    fw = ldexp(one, z_exponent);
    for (i = jz; i >= 0; --i) {
        q[i] = fw * (double)iq[i];
        fw *= twon24;
    }
    for (i = jz; i >= 0; --i) {
        fw = 0.0;
        for (k = 0; k <= jp && k <= jz - i; ++k)
            fw += PIo2[k] * q[i + k];
        fq[jz - i] = fw;
    }
    switch (prec) {
    case 0:
        fw = 0.0;
        for (i = jz; i >= 0; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fw : -fw;
        break;
    case 1:
    case 2:
        fw = 0.0;
        for (i = jz; i >= 0; --i)
            fw += fq[i];
        y[0] = ih == 0 ? fw : -fw;
        fw = fq[0] - fw;
        for (i = 1; i <= jz; ++i)
            fw += fq[i];
        y[1] = ih == 0 ? fw : -fw;
        break;
    case 3:
        for (i = jz; i > 0; --i) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        for (i = jz; i > 1; --i) {
            fw = fq[i - 1] + fq[i];
            fq[i] += fq[i - 1] - fw;
            fq[i - 1] = fw;
        }
        fw = 0.0;
        for (i = jz; i >= 2; --i)
            fw += fq[i];
        if (ih == 0) {
            y[0] = fq[0];
            y[1] = fq[1];
            y[2] = fw;
        } else {
            y[0] = -fq[0];
            y[1] = -fq[1];
            y[2] = -fw;
        }
        break;
    }
    return n & 7;
}
