#include "types.h"
#include "ppc_intrinsics.h"
extern void fn_1_F5D94(void *);
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"

extern void mathutil_quat_mult(f32 *, f32 *, f32 *);
extern void fn_1_F56F8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D78;
extern void fn_1_F57A8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D70;
extern f64 fn_80088538(f32);
extern f64 fn_800883E8(f32);
extern f32 lbl_8006D0B4(f32);
extern f64 fn_80087E80(f32);
extern void fn_8006E8DC(void *);
extern void fn_1_9A508(Obj_1_data_2A7E0 *arg0);
extern void fn_1_F5B88(Obj_1_data_2A7E0_At3C *arg0);
extern void fn_1_9AD88(void);
struct fn_1_F65A0_Arg0;
extern void fn_1_F65A0(struct fn_1_F65A0_Arg0 *effect);
extern void fn_1_F7578(void);
extern void fn_8001D32C(u32 *);
extern void fn_80008BEC(void *dst, s32 value, u32 size);
extern void fn_1_F75D8(void *, int, int, int);
extern void fn_1_F8918(u8 *, u8 *);
extern s32 memcmp(u8 *, Obj_1_bss_7F0C0 *, u32);
extern void fn_1_F85A0(Obj_1_bss_7F0C0 *, u8 *);
extern u16 lbl_1_data_414[36];
extern int fn_1_8D5F0(s16 value);
extern void fn_1_F7CAC(s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_1_F7F48(s16 value);
extern int fn_1_14D6D8(s16 value);
extern void fn_1_F83F0(s16 value);
extern void fn_1_F8214(s16 value);
extern void fn_1_F8A04(void);
extern void fn_1_F8A90(void);
extern void fn_1_F8A7C(void);
extern void fn_1_F8AFC(u32 value);
extern void fn_1_F8B64(void);
extern void fn_1_F8BA8(void);
extern void fn_1_F8B7C(void);
extern void fn_1_F8BD4(void);
extern void fn_1_F8C28(s32 value);
extern void fn_1_F8CCC(s32 value);
extern void fn_1_F8CA0(s32 value);
extern struct Table lbl_1_rodata_6FF0;
extern void strcpy(void *arg0, u32 arg1);
extern void fn_1_F9D04(u8 index);
extern void fn_1_F9D90(void);
extern void fn_1_F9E38(void);
extern void fn_1_F9EE4(s32 value);
extern u8 fn_1_FA69C(s32 index);
extern void fn_1_3EF14(void *);
extern s32 fn_1_58C4(void);
extern void fn_1_FA89C(Obj_1_data_2A7E0_At3C *obj);
extern void fn_1_76BF8(void);
extern void fn_1_72648(void);
extern void fn_1_FB0B4(Obj_1_bss_84428 *data);
extern void fn_1_FB180(int *value);
extern void fn_1_9AD54(void);
extern void fn_1_FB18C(void);

extern void fn_1_F8918(u8 *, u8 *);
extern u16 lbl_1_data_414[36];
extern void PADControlMotor(int index, int value);
extern u32 lbl_801A66A0;

/* fzgx:begin fn_1_F4E3C */
extern const f32 lbl_1_rodata_6D6C;
extern const f32 lbl_1_rodata_6D68;

f32 fn_1_F4E3C(s32 count, f32 *x, f32 *z, f32 *y, f32 value) {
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
    two = lbl_1_rodata_6D6C * y0;
    dy = y1 - y0;
    dx = x1 - x0;
    tdy = t * dy;
    thr = lbl_1_rodata_6D68 * y0;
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
/* fzgx:end fn_1_F4E3C */

/* fzgx:begin fn_1_F4F08 */
#include "rel/main_rel/replay.h"

extern u32 lbl_801A6410[];
extern u8 lbl_1_data_3E8E0[];
extern const f32 lbl_1_rodata_6D6C;
extern const f32 lbl_1_rodata_6D70;
extern u32 fn_1_4630(u32, u32, u8 *, u32);
extern void fn_1_46B4(u32, u32, u8 *, u32);

void fn_1_F4F08(u32 count, f32 *x, f32 *z, f32 *y) {
    s32 tmp_cse1;
    f32 *diff;
    f32 *slope;
    s32 i;
tmp_cse1 = count * 4;

    diff = (f32 *)fn_1_4630(lbl_801A6410[0], tmp_cse1, lbl_1_data_3E8E0, 0x37);
    slope = (f32 *)fn_1_4630(lbl_801A6410[0], tmp_cse1, lbl_1_data_3E8E0, 0x38);

    y[count - 1] = lbl_1_rodata_6D70;
    y[0] = lbl_1_rodata_6D70;

    for (i = 0; i < count - 1; i++) {
        diff[i] = x[(i + 1)] - x[i];
        slope[(i + 1)] = (z[(i + 1)] - z[i]) / diff[i];
    }

    y[1] = (slope[2] - slope[1]) - (f32)(diff[0] * y[0]);
    slope[1] = lbl_1_rodata_6D6C * (x[2] - x[0]);

    for (i = 1; i < count - 2; i++) {
        f32 q = diff[i] / slope[i];
        y[(i + 1)] = (slope[i + 2] - slope[(i + 1)]) - (f32)(q * y[i]);
        slope[(i + 1)] = (f32)(lbl_1_rodata_6D6C * (x[i + 2] - x[i])) - (f32)(q * diff[i]);
    }

    y[count - 2] -= (f32)(diff[count - 2] * y[count - 1]);

    for (i = count - 2; i > 0; i--) {
        y[i] = (y[i] - (f32)(diff[i] * y[(i + 1)])) / slope[i];
    }

    fn_1_46B4(lbl_801A6410[0], (u32)diff, lbl_1_data_3E8E0, 0x4c);
    fn_1_46B4(lbl_801A6410[0], (u32)slope, lbl_1_data_3E8E0, 0x4d);
}
/* fzgx:end fn_1_F4F08 */

/* fzgx:begin fn_1_F5458 */
extern const f32 lbl_1_rodata_6D74;
extern const f32 lbl_1_rodata_6D6C;

extern void fn_8006EB4C(void *arg0, void *arg1, void *arg2, f32 arg3);
extern void fn_1_F55C4(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3);
extern void fn_1_F588C(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3);

void fn_1_F5458(void *arg0, u32 count, f32 value, f32 *samples, void *table) {
    u32 index;
    s32 offset;
    f32 lower;
    f32 upper;
    f32 ratio;
    u8 work3[16];
    u8 work2[16];
    u8 work1[16];
    u8 work0[16];
    /* WARNING: compiler-diff device, not original code: f64 argument carrier; the expression as the argument swaps an mr/li pair (4 lines) */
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
        ratio = lbl_1_rodata_6D74;
        index = count - 2;
    }

    if (index < 1 || count - 3 < index) {
        fn_8006EB4C(arg0, (u8 *)table + (index << 4), ((16) + ((u8 *)table + (index << 4))), ratio);
    } else {
        fn_1_F55C4((f32 *)work2, (f32 *)((u8 *)table + (index << 4)), (f32 *)((u8 *)table + (index << 4) + 16),
                   (f32 *)((u8 *)table + (index << 4) + 32));
        fn_1_F55C4((f32 *)work3, (f32 *)((u8 *)table + (index << 4) - 16), (f32 *)((u8 *)table + (index << 4)),
                   (f32 *)((u8 *)table + (index << 4) + 16));
        fn_1_F588C((f32 *)work1, (f32 *)((u8 *)table + (index << 4)), (f32 *)((u8 *)table + (index << 4) + 16), ratio);
        fn_1_F588C((f32 *)work0, (f32 *)work3, (f32 *)work2, ratio);
        lab_t3 = (((lbl_1_rodata_6D6C) * ratio) * ((lbl_1_rodata_6D74 - ratio)));
        fn_1_F588C(arg0, (f32 *)work1, (f32 *)work0, lab_t3);
    }
}
/* fzgx:end fn_1_F5458 */

/* fzgx:begin fn_1_F55C4 */
void fn_1_F55C4(f32 *out, f32 *arg1, f32 *in, f32 *arg3) {
    f32 temp[4];

    temp[0] = -in[0];
    temp[1] = -in[1];
    temp[2] = -in[2];
    temp[3] = in[3];
    mathutil_quat_mult(out, temp, arg1);
    mathutil_quat_mult(temp, temp, arg3);
    fn_1_F56F8(out, out);
    fn_1_F56F8(temp, temp);
    out[0] += temp[0];
    out[1] += temp[1];
    out[2] += temp[2];
    out[3] += temp[3];
    out[0] /= lbl_1_rodata_6D78;
    out[1] /= lbl_1_rodata_6D78;
    out[2] /= lbl_1_rodata_6D78;
    out[3] /= lbl_1_rodata_6D78;
    fn_1_F57A8(out, out);
    mathutil_quat_mult(out, in, out);
}
/* fzgx:end fn_1_F55C4 */

/* fzgx:begin fn_1_F56F8 */
void fn_1_F56F8(f32 *out, f32 *in) {
    f32 value;
    f32 scale;
    f32 zero;

    value = fn_80088538(in[3]);
    scale = fn_800883E8(value);
    zero = lbl_1_rodata_6D70;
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
/* fzgx:end fn_1_F56F8 */

/* fzgx:begin fn_1_F57A8 */
void fn_1_F57A8(f32 *out, f32 *in) {
    f32 length;
    f32 scale;
    f32 angle;

    length = lbl_8006D0B4(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
    scale = fn_800883E8(length);
    angle = fn_80087E80(length);
    out[3] = angle;
    if (length > lbl_1_rodata_6D70) {
        out[0] = scale * in[0] / length;
        out[1] = scale * in[1] / length;
        out[2] = scale * in[2] / length;
    } else {
        out[2] = lbl_1_rodata_6D70;
        out[1] = lbl_1_rodata_6D70;
        out[0] = lbl_1_rodata_6D70;
    }
}
/* fzgx:end fn_1_F57A8 */

/* fzgx:begin fn_1_F588C */
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 333 disassembly lines (spline/fn_1_F4F08.c) */
#pragma fp_contract off

extern const f32 lbl_1_rodata_6D7C;
extern const f32 lbl_1_rodata_6D80;
extern const f32 lbl_1_rodata_6D74;
extern f64 fn_80088538(f32);
extern f64 fn_800883E8(f32);
extern void fn_1_F5A2C(void *, const void *, const void *, f32);

void fn_1_F588C(f32 *out, f32 *a, f32 *b, f32 t) {
    f32 dot;
    f32 angle;
    f32 sin_angle;
    f32 sin_t_angle;
    f32 sin_rem_angle;

    dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
    if (dot > lbl_1_rodata_6D7C && dot < lbl_1_rodata_6D80) {
        angle = fn_80088538(dot);
        sin_angle = fn_800883E8(angle);
        sin_t_angle = fn_800883E8(angle * t);
        sin_rem_angle = fn_800883E8(angle * (lbl_1_rodata_6D74 - t));
        out[0] = (a[0] * sin_rem_angle + b[0] * sin_t_angle) / sin_angle;
        out[1] = (a[1] * sin_rem_angle + b[1] * sin_t_angle) / sin_angle;
        out[2] = (a[2] * sin_rem_angle + b[2] * sin_t_angle) / sin_angle;
        out[3] = (a[3] * sin_rem_angle + b[3] * sin_t_angle) / sin_angle;
    } else {
        fn_1_F5A2C(out, a, b, t);
    }
}
#pragma fp_contract reset
/* fzgx:end fn_1_F588C */

/* fzgx:begin fn_1_F5A2C */
typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

void fn_1_F5A2C(void *dst_p, const void *a_p, const void *b_p, f32 t) {
    Vec4 *dst = (Vec4 *)dst_p; const Vec4 *a = (const Vec4 *)a_p; const Vec4 *b = (const Vec4 *)b_p;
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
/* fzgx:end fn_1_F5A2C */

/* fzgx:begin fn_1_F5AAC */
// fn_1_F5AAC: empty in retail (single blr).
void fn_1_F5AAC(void) {
}
/* fzgx:end fn_1_F5AAC */

/* fzgx:begin fn_1_F5AB0 */
void fn_1_F5AB0(void) {
    Obj_1_data_2A7E0_At3C *arg0 = lbl_1_data_2A7E0.unk_3C;
    fn_1_9A508(&lbl_1_data_2A7E0);
    fn_1_F5B88(arg0);
}
/* fzgx:end fn_1_F5AB0 */

/* fzgx:begin fn_1_F5AEC */
// fn_1_F5AEC: empty in retail (single blr).
void fn_1_F5AEC(void) {
}
/* fzgx:end fn_1_F5AEC */

/* fzgx:begin fn_1_F5AF0 */
// Update the spline state after refreshing the shared data.
void fn_1_F5AF0(void) {
    Obj_1_data_2A7E0_At3C *state;

    state = lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    if ((s32)state->unk_10 != 0) {
        fn_1_F5D94(state);
    }
}
/* fzgx:end fn_1_F5AF0 */

/* fzgx:begin fn_1_F5B38 */
// fn_1_F5B38: empty in retail (single blr).
void fn_1_F5B38(void) {
}
/* fzgx:end fn_1_F5B38 */

/* fzgx:begin fn_1_F5B3C */
void fn_1_F5B3C(void) {
    Obj_1_data_2A7E0_At3C *obj = lbl_1_data_2A7E0.unk_3C;

    fn_1_9AD88();
    if ((s32)obj->unk_10 != 0) {
        fn_1_F65A0((struct fn_1_F65A0_Arg0 *)obj);
    }
}
/* fzgx:end fn_1_F5B3C */

/* fzgx:begin fn_1_F5B84 */
// fn_1_F5B84: empty in retail (single blr).
void fn_1_F5B84(void) {
}
/* fzgx:end fn_1_F5B84 */
