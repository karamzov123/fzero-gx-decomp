/* Splines through points and through rotations. */
#include "dol/mathutil_quat.h"
#include "game/quat.h"
#include "dol/av.h"
#include "msl/math_functions.h"
#include "dol/runtime.h"
#include "types.h"
#include "dol/mathutil.h"
#include "rel/main_rel/heap.h"
#include "msl/math.h"

void spline_quat_squad_tangent(Quat *out, Quat *prev, Quat *in, Quat *next);
void spline_quat_log(Quat *out, Quat *in);
void spline_quat_exp(Quat *out, Quat *in);
void spline_quat_slerp(Quat *out, Quat *a, Quat *b, f32 t);
void spline_quat_nlerp(Quat *dst, Quat *a, Quat *b, f32 t);

f32 spline_eval(f32 value, s32 count, f32 *times, f32 *points, f32 *coefs) {
    s32 low;
    s32 high;
    s32 mid;
    f32 time_lo;
    f32 coef_lo;
    f32 coef_hi;
    f32 time_hi;
    f32 value_lo;
    f32 value_hi;
    f32 elapsed;
    f32 double_coef;
    f32 coef_step;
    f32 time_step;
    f32 triple_coef;
    f32 coef_product;
    f32 value_step;
    f32 coef_term;
    f32 coef_sum;
    f32 slope;
    f32 quadratic_sum;
    f32 scaled_coef_sum;
    f32 quadratic_term;
    f32 linear_term;
    f32 sum;

    high = count - 1;
    low = 0;
    while (low < high) {
        mid = (low + high) / 2;
        if (times[mid] < value) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (low > 0) {
        low--;
    }

    time_lo = times[low];
    coef_lo = coefs[low];
    coef_hi = coefs[low + 1];
    time_hi = times[low + 1];
    value_lo = points[low];
    value_hi = points[low + 1];

    elapsed = value - time_lo;
    double_coef = 2.0f * coef_lo;
    coef_step = coef_hi - coef_lo;
    time_step = time_hi - time_lo;
    coef_product = elapsed * coef_step;
    triple_coef = 3.0f * coef_lo;
    value_step = value_hi - value_lo;
    coef_term = coef_product / time_step;
    coef_sum = double_coef + coef_hi;
    slope = value_step / time_step;
    quadratic_sum = triple_coef + coef_term;
    scaled_coef_sum = time_step * coef_sum;
    quadratic_term = elapsed * quadratic_sum;
    linear_term = slope - scaled_coef_sum;
    sum = quadratic_term + linear_term;
    sum = elapsed * sum;
    return value_lo + sum;
}

void spline_init(u32 count, f32 *times, f32 *points, f32 *coefs) {
    s32 array_size;
    f32 *diff;
    f32 *slope;
    s32 i;

    array_size = count * 4;

    diff = alloc_zeroed_from_heap(__OSCurrHeap, array_size, "spline.c", 0x37);
    slope = alloc_zeroed_from_heap(__OSCurrHeap, array_size, "spline.c", 0x38);

    coefs[count - 1] = 0.0f;
    coefs[0] = 0.0f;

    for (i = 0; i < count - 1; i++) {
        diff[i] = times[i + 1] - times[i];
        slope[i + 1] = (points[i + 1] - points[i]) / diff[i];
    }

    coefs[1] = (slope[2] - slope[1]) - (diff[0] * coefs[0]);
    slope[1] = 2.0f * (times[2] - times[0]);

    for (i = 1; i < count - 2; i++) {
        f32 q = diff[i] / slope[i];
        coefs[i + 1] = (slope[i + 2] - slope[i + 1]) - (q * coefs[i]);
        slope[i + 1] = (2.0f * (times[i + 2] - times[i])) - (q * diff[i]);
    }

    coefs[count - 2] -= diff[count - 2] * coefs[count - 1];

    for (i = count - 2; i > 0; i--) {
        coefs[i] = (coefs[i] - (diff[i] * coefs[i + 1])) / slope[i];
    }

    alloc_free_to_heap(__OSCurrHeap, diff, "spline.c", 0x4c);
    alloc_free_to_heap(__OSCurrHeap, slope, "spline.c", 0x4d);
}

void spline_squad_eval(Quat *out, u32 count, f32 value, f32 *times, Quat *quats) {
    u32 i;
    u32 index;
    f32 lower;
    f32 upper;
    f32 ratio;
    Quat tangent;
    Quat next_tangent;
    Quat point_slerp;
    Quat tangent_slerp;

    /* index is the last key that is not after value */
    for (i = 0, index = 0; i < count; i++, index++) {
        if (times[i] > value) {
            index -= 1;
            break;
        }
    }

    /* Before the first key index is -1: the console reads times[-1], so a 64-bit machine must not zero-extend it. */
    lower = times[index];
    upper = times[index + 1];
    ratio = (value - lower) / (upper - lower);

    if (index >= count - 1) {
        ratio = 1.0f;
        index = count - 2;
    }

    if (index < 1 || count - 3 < index) {
        mathutil_quat_slerp(out, (quats + index), (quats + index + 1), ratio);
    } else {
        spline_quat_squad_tangent(&next_tangent, (quats + index), (quats + index + 1), (quats + index + 2));
        spline_quat_squad_tangent(&tangent, (quats + index - 1), (quats + index), (quats + index + 1));
        spline_quat_slerp(&point_slerp, (quats + index), (quats + index + 1), ratio);
        spline_quat_slerp(&tangent_slerp, &tangent, &next_tangent, ratio);
        spline_quat_slerp(out, &point_slerp, &tangent_slerp, 2.0f * ratio * (1.0f - ratio));
    }
}

void spline_quat_squad_tangent(Quat *out, Quat *prev, Quat *in, Quat *next) {
    Quat log_next;

    log_next.x = -in->x;
    log_next.y = -in->y;
    log_next.z = -in->z;
    log_next.w = in->w;
    mathutil_quat_mult(out, &log_next, prev);
    mathutil_quat_mult(&log_next, &log_next, next);
    spline_quat_log(out, out);
    spline_quat_log(&log_next, &log_next);
    out->x += log_next.x;
    out->y += log_next.y;
    out->z += log_next.z;
    out->w += log_next.w;
    out->x /= -4.0f;
    out->y /= -4.0f;
    out->z /= -4.0f;
    out->w /= -4.0f;
    spline_quat_exp(out, out);
    mathutil_quat_mult(out, in, out);
}

void spline_quat_log(Quat *out, Quat *in) {
    f32 value;
    f32 scale;
    f32 zero;

    value = acos(in->w);
    scale = sin(value);
    zero = 0.0f;
    out->w = zero;
    if (scale > zero) {
        out->x = value * in->x / scale;
        out->y = value * in->y / scale;
        out->z = value * in->z / scale;
    } else {
        out->z = zero;
        out->y = zero;
        out->x = zero;
    }
}

void spline_quat_exp(Quat *out, Quat *in) {
    f32 length;
    f32 scale;
    f32 cos_length;

    length = mathutil_sqrt(in->x * in->x + in->y * in->y + in->z * in->z);
    scale = sin(length);
    cos_length = cos_double(length);
    out->w = cos_length;
    if (length > 0.0f) {
        out->x = scale * in->x / length;
        out->y = scale * in->y / length;
        out->z = scale * in->z / length;
    } else {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
    }
}

void spline_quat_slerp(Quat *out, Quat *a, Quat *b, f32 t) {
    f32 dot;
    f32 angle;
    f32 sin_angle;
    f32 sin_t_angle;
    f32 sin_rem_angle;

    dot = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
    if (dot > -0.95f && dot < 0.95f) {
        angle = acos(dot);
        sin_angle = sin(angle);
        sin_t_angle = sin(angle * t);
        sin_rem_angle = sin(angle * (1.0f - t));
        out->x = (a->x * sin_rem_angle + b->x * sin_t_angle) / sin_angle;
        out->y = (a->y * sin_rem_angle + b->y * sin_t_angle) / sin_angle;
        out->z = (a->z * sin_rem_angle + b->z * sin_t_angle) / sin_angle;
        out->w = (a->w * sin_rem_angle + b->w * sin_t_angle) / sin_angle;
    } else {
        spline_quat_nlerp(out, a, b, t);
    }
}

void spline_quat_nlerp(Quat *dst, Quat *a, Quat *b, f32 t) {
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
