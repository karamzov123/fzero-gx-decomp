#include "version.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_lig.h"

/* bg_lig_b.c: stage particle spawners (main.rel, one translation unit) */

/* the 0xE8-byte record fn_1_58E3C copies into a free effect slot */
typedef struct ParticleDesc {
    u8 pad_0[0xC];
    s16 unk_C;
    u8 pad_E[2];
    s32 unk_10;
    u8 pad_14[4];
    s16 unk_18;
    u16 unk_1A;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    u32 unk_34;
    u8 pad_38[4];
    Vec3 unk_3C;
    Vec3 unk_48;
    u8 pad_54[0x1C];
    Vec3 unk_70;
    u8 pad_7C[0xC];
    Vec3 unk_88;
    Vec3 unk_94;
    u8 pad_A0[0xC];
    s16 unk_AC;
    u8 pad_AE[4];
    u16 unk_B2;
    u8 pad_B4[0x34];
} ParticleDesc;

extern u32 lbl_801A66A0;
extern u32 lbl_801A63C0;

extern s32 fn_1_66B8(void *arg0, f32 arg1);
extern s32 fn_1_58C4(void);
extern void fn_1_681C(u8 index, void *out);
extern u32 fn_1_584AC(void);
extern s16 fn_1_58E3C(void *source);
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D668(void *);
extern void *memset(void *dst, int value, u32 size);

/* one step of the executable's random generator, lbl_801A63C0 */
static inline s32 rand15(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

static inline f32 dist2(Vec3 *a, Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;

    dx -= b->x;
    dy -= b->y;
    dz -= b->z;
    dx *= dx;
    dx += dy * dy;
    dx += dz * dz;
    return dx;
}

/* distance from p to the nearest viewport camera (fn_1_58C4 viewports, fn_1_681C positions) */
static inline f32 nearest_camera(Vec3 *p) {
    Vec3 cam;
    u32 n;
    u32 i;
    f32 best;

    n = fn_1_58C4();
    fn_1_681C(0, &cam);
    best = lbl_8006D0B4(dist2(p, &cam));
    for (i = 1; i < n; i++) {
        fn_1_681C(i, &cam);
        best = best < lbl_8006D0B4(dist2(p, &cam)) ? best : lbl_8006D0B4(dist2(p, &cam));
    }
    return best;
}

void fn_1_D6748(Vec3 *a, Vec3 *b, s16 kind) {
    ParticleDesc desc;
    f32 s;

    if (fn_1_66B8(a, 4.0f) == 0 && fn_1_66B8(b, 4.0f) == 0) {
        return;
    }
    if (nearest_camera(a) < 2000.0f || nearest_camera(b) < 2000.0f) {
        return;
    }
    memset(&desc, 0, 0xE8);
    desc.unk_18 = 0;
    desc.unk_C = 0x13;
    desc.unk_1A = 0xFFFF;
    desc.unk_88 = *a;
    desc.unk_94 = *b;
    desc.unk_3C = *b;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        desc.unk_48 = zero;
    }
    /* the casts keep each product unfused: retail has fmul/fadd here, no fmadd */
    desc.unk_28 = 1.0 + (f64)(0.2 * (rand15() / 32767.0f - 0.5));
    desc.unk_30 = 1.0 + (f64)(0.2 * (rand15() / 32767.0f - 0.5));
    desc.unk_B2 = kind;
    s = 0.8f + (f32)(0.2f * ((u16)fn_1_584AC() / 32767.0f));
    desc.unk_1C = 255.0f * (0.5f * (1.0f + s)) / 255.0f;
    desc.unk_20 = 224.0f * s / 255.0f;
    desc.unk_24 = 176.0f * s / 255.0f;
    desc.unk_70.x = 0.8f * ((u16)fn_1_584AC() / 32767.0f - 0.5f);
    desc.unk_70.y = 0.8f * ((u16)fn_1_584AC() / 32767.0f - 0.5f);
    desc.unk_70.z = 0.8f * ((u16)fn_1_584AC() / 32767.0f - 0.5f);
    lbl_8006D668(&desc.unk_70);
    desc.unk_AC = 20;
    fn_1_58E3C(&desc);
}

/* WARNING: compiler-diff device, not original code.
 * Retail .rodata 0x63C8..0x643B holds pooled aggregates and literals from dead-stripped
 * particle spawner(s) between fn_1_D6748 and fn_1_D6C10 (800.0f, 60.0f and 182.04444885253906
 * are reused by fn_1_D6C10). The linker strips these functions (strip_allow.txt). */
void bg_lig_b_stripped_spawner_a(Vec3 *out_up, Vec3 *out_zero, f64 *out_d, f32 *out_f) {
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 zero = {0.0f, 0.0f, 0.0f};

    *out_up = up;
    *out_zero = zero;
    out_f[0] = 800.0f;
    out_d[0] = 0.008;
    out_d[1] = 10.0;
    out_d[2] = 50.0;
    out_f[1] = 60.0f;
    out_f[2] = 2.5f;
    out_f[3] = 85.0f;
    out_f[4] = 21.0f;
    out_d[3] = 0.04;
    out_f[5] = 0.08f;
    out_d[4] = 182.04444885253906;
    out_d[5] = 1.5;
}

/* WARNING: compiler-diff device, not original code (see bg_lig_b_stripped_spawner_a). */
void bg_lig_b_stripped_spawner_b(Vec3 *out_up) {
    Vec3 up = {0.0f, 1.0f, 0.0f};

    *out_up = up;
}

static inline Vec3 zero_vec(void) {
    Vec3 v = {0.0f, 0.0f, 0.0f};
    return v;
}

/* WARNING: compiler-diff device, not original code.
 * Places fn_1_D6C10's 0.05 at 0x6480 before 0.02 at 0x6488 while sharing zero_vec at 0x643C. */
void bg_lig_b_stripped_tail_order(Vec3 *out_zero, f64 *out_d, f32 *out_f) {
    *out_zero = zero_vec();
    out_f[0] = 20.0f;
    out_d[0] = 0.09;
    out_d[1] = 30.0;
    out_f[1] = 10.0f;
    out_f[2] = 1.5f;
    out_f[3] = 0.02f;
    out_d[2] = 0.1;
    out_f[4] = 221.0f;
    out_d[3] = 0.05;
}

static inline f32 dist_to_cam(Vec3 *a, f32 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;
    dx -= b[0];
    dy -= b[1];
    dz -= b[2];
    dx *= dx;
    dx += dy * dy;
    dx += dz * dz;
    return lbl_8006D0B4(dx);
}

static inline f32 nearest_cam_impl(f32 best, Vec3 *a, f32 *b) {
    if (best < dist_to_cam(a, b)) {
        return best;
    }
    return dist_to_cam(a, b);
}

void fn_1_D6C10(Vec3 *arg0, f32 arg1) {
    u32 v0;
    f32 v1;
    u32 v2;
    u32 v3;
    struct { f32 value; } v4;
    u32 v5;
    f64 v8;
    f32 v32;
    f32 v36;
    u32 v38;
    f32 coefficient;
    ParticleDesc loc_14;
    f32 loc_8[3];
    u32 t0;
    s32 t1;
    u32 t8;
    u32 t9;
    u32 t10;
    u32 t11;
    u32 t12;
    u32 t13;
    u32 t14;
    u32 t15;
    u32 t16;
    u32 t17;
    s16 t18;
    f32 scale_vel = 0.02f;
    f32 scale_pos = 10.0f;

    v0 = lbl_801A66A0;
    v1 = arg1;
    v8 = arg1;
    if (v0 % 20 == 0) {
        v1 = 20.0f * arg1;
        t0 = fn_1_66B8(arg0, v1);
        v3 = t0;
        if ((s32)v3 != 0) {
            t1 = fn_1_58C4();
            v3 = t1;
            v2 = v3;
            v3 = 0;
            fn_1_681C(v3, loc_8);
            v4.value = dist_to_cam(arg0, loc_8);
            v5 = 1;
            while (v5 < v2) {
                v3 = v5 & 0xFF;
                fn_1_681C(v3, loc_8);
                v4.value = nearest_cam_impl(v4.value, arg0, loc_8);
                v5++;
            }
            if (v4.value > 800.0f) {
                return;
            }
            {
                f64 v1;
                memset(&loc_14, 0, sizeof(loc_14));
                {
                    struct { f64 value; } product;
                    v1 = 0.09;
                    loc_14.unk_18 = 0;
                    v1 = v1 * v8;
                    product.value = v1;
                    loc_14.unk_C = 13;
                    v2 = 1;
                    loc_14.unk_1A = 0xFFFF;
                    coefficient = product.value;
                }
                v5 = 0x43300000;
                loc_14.unk_34 = *(u32 *)(lbl_1_bss_38458->unk_8 + VERSION_SELECT(360, 360, 0xA0));
                while ((u8)v2 != 0) {
                    loc_14.unk_3C = *arg0;
                    t8 = fn_1_584AC();
                    v3 = t8;
                    v1 = (f32)(v3 & 0xFFFF);
                    v1 = (f32)v1 / 32767.0f;
                    v1 = (f64)(v1 - 0.5);
                    v1 = (f64)((f64)scale_pos * (f64)v1);
                    loc_14.unk_3C.x = loc_14.unk_3C.x + v1;
                    t9 = fn_1_584AC();
                    v3 = t9;
                    v1 = (f32)(v3 & 0xFFFF);
                    v1 = (f32)v1 / 32767.0f;
                    v1 = (f64)(v1 - 0.5);
                    v1 = (f64)((f64)scale_pos * (f64)v1);
                    loc_14.unk_3C.y = loc_14.unk_3C.y + v1;
                    t10 = fn_1_584AC();
                    v3 = t10;
                    v1 = (f32)(v3 & 0xFFFF);
                    loc_14.unk_48 = zero_vec();
                    v1 = (f32)v1 / 32767.0f;
                    v1 = (f64)(v1 - 0.5);
                    v1 = (f64)((f64)scale_pos * (f64)v1);
                    loc_14.unk_3C.z = loc_14.unk_3C.z + v1;
                    t11 = fn_1_584AC();
                    v3 = t11;
                    v32 = (v3 & 0xFFFF) / 32767.0f;
                    v32 = 0.5f * v32;
                    v32 = 1.5f + v32;
                    v32 = 60.0f * v32;
                    loc_14.unk_10 = v32;
                    t12 = fn_1_584AC();
                    v3 = t12;
                    v1 = (f32)(v3 & 0xFFFF);
                    v1 = (f32)v1 / 32767.0f;
                    v1 = (f64)(v1 - 0.5);
                    v1 = (f64)((f64)scale_vel * (f64)v1);
                    loc_14.unk_48.x = loc_14.unk_48.x + v1;
                    t13 = fn_1_584AC();
                    v3 = t13;
                    v1 = (f32)(v3 & 0xFFFF);
                    v1 = (f32)v1 / 32767.0f;
                    v1 = (f64)(v1 - 0.5);
                    v1 = (f64)((f64)scale_vel * (f64)v1);
                    loc_14.unk_48.z = loc_14.unk_48.z + v1;
                    t14 = fn_1_584AC();
                    {
                        v1 = (t14 & 0xFFFF) / 32767.0f;
                        loc_14.unk_B2 = 14;
                        loc_14.unk_3C.x -= loc_14.unk_48.x;
                        loc_14.unk_48.y += 0.1 + (coefficient * (f32)v1);
                        loc_14.unk_28 = v8;
                        loc_14.unk_2C = 30.0 * v8;
                    }
                    loc_14.unk_3C.y -= loc_14.unk_48.y;
                    loc_14.unk_3C.z -= loc_14.unk_48.z;
                    t15 = fn_1_584AC();
                    v3 = t15;
                    v36 = (v3 & 0xFFFF) / 32767.0f;
                    v36 = 0.2f * v36;
                    v36 = 0.8f + v36;
                    loc_14.unk_1C = (221.0f * (0.5f * (1.0f + v36))) / 255.0f;
                    loc_14.unk_20 = (221.0f * v36) / 255.0f;
                    loc_14.unk_24 = (255.0f * v36) / 255.0f;
                    t16 = fn_1_584AC();
                    v3 = t16;
                    loc_14.unk_88.y = 0.2f;
                    v1 = 0.02 * ((v3 & 0xFFFF) / 32767.0f);
                    loc_14.unk_88.x = 0.05 + v1;
                    t17 = fn_1_584AC();
                    v3 = t17;
                    v38 = v3 & 0xFFFF;
                    v1 = (v38 / 32767.0f) - 0.5;
                    loc_14.unk_AC = 182.04444885253906 * v1;
                    t18 = fn_1_58E3C(&loc_14);
                    v3 = t18;
                    v2--;
                }
            }
        }
    }
}
