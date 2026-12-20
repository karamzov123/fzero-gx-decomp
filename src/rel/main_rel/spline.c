/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "dol/mathutil.h"
#include "rel/main_rel/heap.h"
#include "msl/math.h"

extern void fn_8006EB4C(void *arg0, void *arg1, void *arg2, f32 arg3);
extern void mathutil_quat_mult(f32 *, f32 *, f32 *);
extern f64 acos(f32);
extern f64 sin(f32);
extern f64 fn_80087E80(f32);
extern void fn_8006E8DC(void *);

void spline_quat_squad_tangent(f32 *out, f32 *arg1, f32 *in, f32 *arg3);
void spline_quat_log(f32 *out, f32 *in);
void spline_quat_exp(f32 *out, f32 *in);
void spline_quat_slerp(f32 *out, f32 *a, f32 *b, f32 t);
void spline_quat_nlerp(void *dst_p, const void *a_p, const void *b_p, f32 t);

f32 spline_eval(s32 count, f32 *x, f32 *z, f32 *y, f32 value) {
    s32 lo;
    s32 hi;
    s32 mid;
    f32 x0;
    f32 y0;
    f32 y1;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 t;
    f32 two;
    f32 dy;
    f32 dx;
    f32 thr;
    f32 tdy;
    f32 dz;
    f32 u;
    f32 s;
    f32 v;
    f32 w;
    f32 s2;
    f32 w2;
    f32 r;
    f32 sum;

    hi = count - 1;
    lo = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (x[mid] < value) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }

    x0 = x[lo];
    y0 = y[lo];
    y1 = y[lo + 1];
    x1 = x[lo + 1];
    z0 = z[lo];
    z1 = z[lo + 1];

    t = value - x0;
    two = 2.0f * y0;
    dy = y1 - y0;
    dx = x1 - x0;
    tdy = t * dy;
    thr = 3.0f * y0;
    dz = z1 - z0;
    u = tdy / dx;
    s = two + y1;
    v = dz / dx;
    w = thr + u;
    s2 = dx * s;
    w2 = t * w;
    r = v - s2;
    sum = w2 + r;
    sum = t * sum;
    return z0 + sum;
}

void spline_init(u32 count, f32 *x, f32 *z, f32 *y) {
    s32 tmp_cse1;
    f32 *diff;
    f32 *slope;
    s32 i;

    tmp_cse1 = count * 4;

    diff = (f32 *)fn_1_4630(__OSCurrHeap, tmp_cse1, "spline.c", 0x37);
    slope = (f32 *)fn_1_4630(__OSCurrHeap, tmp_cse1, "spline.c", 0x38);

    y[count - 1] = 0.0f;
    y[0] = 0.0f;

    for (i = 0; i < count - 1; i++) {
        diff[i] = x[i + 1] - x[i];
        slope[i + 1] = (z[i + 1] - z[i]) / diff[i];
    }

    y[1] = (slope[2] - slope[1]) - (f32)(diff[0] * y[0]);
    slope[1] = 2.0f * (x[2] - x[0]);

    for (i = 1; i < count - 2; i++) {
        f32 q = diff[i] / slope[i];
        y[i + 1] = (slope[i + 2] - slope[i + 1]) - (f32)(q * y[i]);
        slope[i + 1] = (f32)(2.0f * (x[i + 2] - x[i])) - (f32)(q * diff[i]);
    }

    y[count - 2] -= (f32)(diff[count - 2] * y[count - 1]);

    for (i = count - 2; i > 0; i--) {
        y[i] = (y[i] - (f32)(diff[i] * y[i + 1])) / slope[i];
    }

    fn_1_46B4(__OSCurrHeap, diff, "spline.c", 0x4c);
    fn_1_46B4(__OSCurrHeap, slope, "spline.c", 0x4d);
}

void spline_squad_eval(void *arg0, u32 count, f32 value, f32 *samples, void *table) {
    u32 index;
    s32 offset;
    f32 lower;
    f32 upper;
    f32 ratio;
    u8 work3[16];
    u8 work2[16];
    u8 work1[16];
    u8 work0[16];
    /* WARNING: compiler-diff device, not original code: f64 argument carrier; with the expression as the argument the
     * entry block has `li r8, 0` before `mr r3, r5` (2 lines). Measured cause: narrowing the f64 gives an frsp of a value
     * that is already single; MWCC's constant propagation turns it into a copy, and any such change makes the optimizer
     * run copy propagation once more. Only that extra pass forwards `count` from r4 before the first schedule. A (f64)
     * cast on the argument does the same. Which statement of the original caused the extra pass is not known. See
     * docs/MWCC_IDIOMS.md, "One more copy propagation". Also without effect (2 rows or worse): an f32 local, reading the
     * samples through the unused `offset`, a signed index, a second loop variable copied into `index`.
     * Measured 2026-12-15: f64 `ratio` 25 rows, f64 `lower`/`upper`/`value` 27-29 rows (they change the arithmetic to
     * double); `ratio = (f64)(...)` into the f32 local closes it like the carrier does (another redundant widening,
     * not more natural); a typed 16-byte table (`table[index + 1]`, `p[1]`) changes the register allocation (82-91
     * rows). */
    f64 lab_t3;

    index = 0;
    while (index < count) {
        if (samples[index] > value) {
            index -= 1;
            break;
        }
        index++;
    }

    offset = index << 2;
    lower = samples[index];
    upper = samples[index + 1];
    ratio = (value - lower) / (upper - lower);

    if (index >= count - 1) {
        ratio = 1.0f;
        index = count - 2;
    }

    if (index < 1 || count - 3 < index) {
        fn_8006EB4C(arg0, (u8 *)table + (index << 4), (16) + ((u8 *)table + (index << 4)), ratio);
    } else {
        spline_quat_squad_tangent((f32 *)work2, (f32 *)((u8 *)table + (index << 4)), (f32 *)((u8 *)table + (index << 4) + 16),
                   (f32 *)((u8 *)table + (index << 4) + 32));
        spline_quat_squad_tangent((f32 *)work3, (f32 *)((u8 *)table + (index << 4) - 16), (f32 *)((u8 *)table + (index << 4)),
                   (f32 *)((u8 *)table + (index << 4) + 16));
        spline_quat_slerp((f32 *)work1, (f32 *)((u8 *)table + (index << 4)), (f32 *)((u8 *)table + (index << 4) + 16), ratio);
        spline_quat_slerp((f32 *)work0, (f32 *)work3, (f32 *)work2, ratio);
        lab_t3 = (2.0f * ratio) * (1.0f - ratio);
        spline_quat_slerp(arg0, (f32 *)work1, (f32 *)work0, lab_t3);
    }
}

void spline_quat_squad_tangent(f32 *out, f32 *arg1, f32 *in, f32 *arg3) {
    f32 temp[4];

    temp[0] = -in[0];
    temp[1] = -in[1];
    temp[2] = -in[2];
    temp[3] = in[3];
    mathutil_quat_mult(out, temp, arg1);
    mathutil_quat_mult(temp, temp, arg3);
    spline_quat_log(out, out);
    spline_quat_log(temp, temp);
    out[0] += temp[0];
    out[1] += temp[1];
    out[2] += temp[2];
    out[3] += temp[3];
    out[0] /= -4.0f;
    out[1] /= -4.0f;
    out[2] /= -4.0f;
    out[3] /= -4.0f;
    spline_quat_exp(out, out);
    mathutil_quat_mult(out, in, out);
}

void spline_quat_log(f32 *out, f32 *in) {
    f32 value;
    f32 scale;
    f32 zero;

    value = acos(in[3]);
    scale = sin(value);
    zero = 0.0f;
    out[3] = zero;
    if (scale > zero) {
        out[0] = value * in[0] / scale;
        out[1] = value * in[1] / scale;
        out[2] = value * in[2] / scale;
    } else {
        out[2] = zero;
        out[1] = zero;
        out[0] = zero;
    }
}

void spline_quat_exp(f32 *out, f32 *in) {
    f32 length;
    f32 scale;
    f32 angle;

    length = lbl_8006D0B4(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
    scale = sin(length);
    angle = fn_80087E80(length);
    out[3] = angle;
    if (length > 0.0f) {
        out[0] = scale * in[0] / length;
        out[1] = scale * in[1] / length;
        out[2] = scale * in[2] / length;
    } else {
        out[2] = 0.0f;
        out[1] = 0.0f;
        out[0] = 0.0f;
    }
}

void spline_quat_slerp(f32 *out, f32 *a, f32 *b, f32 t) {
    f32 dot;
    f32 angle;
    f32 sin_angle;
    f32 sin_t_angle;
    f32 sin_rem_angle;

    dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
    if (dot > -0.95f && dot < 0.95f) {
        angle = acos(dot);
        sin_angle = sin(angle);
        sin_t_angle = sin(angle * t);
        sin_rem_angle = sin(angle * (1.0f - t));
        out[0] = (a[0] * sin_rem_angle + b[0] * sin_t_angle) / sin_angle;
        out[1] = (a[1] * sin_rem_angle + b[1] * sin_t_angle) / sin_angle;
        out[2] = (a[2] * sin_rem_angle + b[2] * sin_t_angle) / sin_angle;
        out[3] = (a[3] * sin_rem_angle + b[3] * sin_t_angle) / sin_angle;
    } else {
        spline_quat_nlerp(out, a, b, t);
    }
}

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

void spline_quat_nlerp(void *dst_p, const void *a_p, const void *b_p, f32 t) {
    Vec4 *dst = (Vec4 *)dst_p;
    const Vec4 *a = (const Vec4 *)a_p;
    const Vec4 *b = (const Vec4 *)b_p;
    f32 delta;
    f32 product;
    f32 start;

    start = a->x;
    delta = b->x - start;
    product = t * delta;
    dst->x = start + product;
    start = a->y;
    delta = b->y - start;
    product = t * delta;
    dst->y = start + product;
    start = a->z;
    delta = b->z - start;
    product = t * delta;
    dst->z = start + product;
    start = a->w;
    delta = b->w - start;
    product = t * delta;
    dst->w = start + product;
    fn_8006E8DC(dst);
}
