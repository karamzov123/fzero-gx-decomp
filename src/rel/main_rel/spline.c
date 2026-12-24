/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "dol/mathutil.h"
#include "rel/main_rel/heap.h"
#include "msl/math.h"

extern void mathutil_quat_slerp(void *dest, void *from, void *to, f32 t);
extern void mathutil_quat_mult(f32 *, f32 *, f32 *);
extern f64 acos(f64 x);
extern f64 sin(f64 angle);
extern f64 cos_double(f64 value);
extern void mathutil_quat_normalize(void *);

void spline_quat_squad_tangent(f32 *out, f32 *prev, f32 *in, f32 *next);
void spline_quat_log(f32 *out, f32 *in);
void spline_quat_exp(f32 *out, f32 *in);
void spline_quat_slerp(f32 *out, f32 *a, f32 *b, f32 t);
void spline_quat_nlerp(void *dst_p, void *a_p, void *b_p, f32 t);

f32 spline_eval(s32 count, f32 *times, f32 *points, f32 *coefs, f32 value) {
    s32 lo;
    s32 hi;
    s32 mid;
    f32 time_lo;
    f32 coef_lo;
    f32 coef_hi;
    f32 time_hi;
    f32 value_lo;
    f32 value_hi;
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
    f32 scaled_coef_sum;
    f32 quadratic_term;
    f32 r;
    f32 sum;

    hi = count - 1;
    lo = 0;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (times[mid] < value) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo > 0) {
        lo--;
    }

    time_lo = times[lo];
    coef_lo = coefs[lo];
    coef_hi = coefs[lo + 1];
    time_hi = times[lo + 1];
    value_lo = points[lo];
    value_hi = points[lo + 1];

    t = value - time_lo;
    two = 2.0f * coef_lo;
    dy = coef_hi - coef_lo;
    dx = time_hi - time_lo;
    tdy = t * dy;
    thr = 3.0f * coef_lo;
    dz = value_hi - value_lo;
    u = tdy / dx;
    s = two + coef_hi;
    v = dz / dx;
    w = thr + u;
    scaled_coef_sum = dx * s;
    quadratic_term = t * w;
    r = v - scaled_coef_sum;
    sum = quadratic_term + r;
    sum = t * sum;
    return value_lo + sum;
}

void spline_init(u32 count, f32 *times, f32 *points, f32 *coefs) {
    s32 array_size;
    f32 *diff;
    f32 *slope;
    s32 i;

    array_size = count * 4;

    diff = (f32 *)alloc_zeroed_from_heap(__OSCurrHeap, array_size, "spline.c", 0x37);
    slope = (f32 *)alloc_zeroed_from_heap(__OSCurrHeap, array_size, "spline.c", 0x38);

    coefs[count - 1] = 0.0f;
    coefs[0] = 0.0f;

    for (i = 0; i < count - 1; i++) {
        diff[i] = times[i + 1] - times[i];
        slope[i + 1] = (points[i + 1] - points[i]) / diff[i];
    }

    coefs[1] = (slope[2] - slope[1]) - (f32)(diff[0] * coefs[0]);
    slope[1] = 2.0f * (times[2] - times[0]);

    for (i = 1; i < count - 2; i++) {
        f32 q = diff[i] / slope[i];
        coefs[i + 1] = (slope[i + 2] - slope[i + 1]) - (f32)(q * coefs[i]);
        slope[i + 1] = (f32)(2.0f * (times[i + 2] - times[i])) - (f32)(q * diff[i]);
    }

    coefs[count - 2] -= (f32)(diff[count - 2] * coefs[count - 1]);

    for (i = count - 2; i > 0; i--) {
        coefs[i] = (coefs[i] - (f32)(diff[i] * coefs[i + 1])) / slope[i];
    }

    alloc_free_to_heap(__OSCurrHeap, diff, "spline.c", 0x4c);
    alloc_free_to_heap(__OSCurrHeap, slope, "spline.c", 0x4d);
}

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

void spline_squad_eval(void *out, u32 count, f32 value, f32 *times, void *table) {
    u32 index;
    f32 lower;
    f32 upper;
    f32 ratio;
    f32 tangent[4];
    f32 next_tangent[4];
    f32 point_slerp[4];
    f32 tangent_slerp[4];
    Vec4 *q = table;
    /* WARNING: compiler-diff device, not original code: f64 argument carrier. The honest form passes the expression
     * itself and is 2 rows off (`li r8, 0` before `mr r3, r5`). The redundant narrowing only triggers one more copy
     * propagation, see docs/MWCC_IDIOMS.md, "One more copy propagation". */
    f64 weight;

    index = 0;
    while (index < count) {
        if (times[index] > value) {
            index -= 1;
            break;
        }
        index++;
    }

    /* Before the first key index is -1: the console reads times[-1], so a 64-bit machine must not zero-extend it. */
    lower = times[(s32)index];
    upper = times[index + 1];
    ratio = (value - lower) / (upper - lower);

    if (index >= count - 1) {
        ratio = 1.0f;
        index = count - 2;
    }

    if (index < 1 || count - 3 < index) {
        mathutil_quat_slerp(out, (f32 *)(q + index), (f32 *)(q + index + 1), ratio);
    } else {
        spline_quat_squad_tangent(next_tangent, (f32 *)(q + index), (f32 *)(q + index + 1), (f32 *)(q + index + 2));
        spline_quat_squad_tangent(tangent, (f32 *)(q + index - 1), (f32 *)(q + index), (f32 *)(q + index + 1));
        spline_quat_slerp(point_slerp, (f32 *)(q + index), (f32 *)(q + index + 1), ratio);
        spline_quat_slerp(tangent_slerp, tangent, next_tangent, ratio);
        weight = (2.0f * ratio) * (1.0f - ratio);
        spline_quat_slerp(out, point_slerp, tangent_slerp, weight);
    }
}

void spline_quat_squad_tangent(f32 *out, f32 *prev, f32 *in, f32 *next) {
    f32 scratch_quat[4];

    scratch_quat[0] = -in[0];
    scratch_quat[1] = -in[1];
    scratch_quat[2] = -in[2];
    scratch_quat[3] = in[3];
    mathutil_quat_mult(out, scratch_quat, prev);
    mathutil_quat_mult(scratch_quat, scratch_quat, next);
    spline_quat_log(out, out);
    spline_quat_log(scratch_quat, scratch_quat);
    out[0] += scratch_quat[0];
    out[1] += scratch_quat[1];
    out[2] += scratch_quat[2];
    out[3] += scratch_quat[3];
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
    f32 cos_length;

    length = mathutil_sqrt(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
    scale = sin(length);
    cos_length = cos_double(length);
    out[3] = cos_length;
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

void spline_quat_nlerp(void *dst_p, void *a_p, void *b_p, f32 t) {
    Vec4 *dst = (Vec4 *)dst_p;
    Vec4 *a = (Vec4 *)a_p;
    Vec4 *b = (Vec4 *)b_p;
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
    mathutil_quat_normalize(dst);
}
