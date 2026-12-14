/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "version.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_lig.h"
#include "mathutil_vec_distance_sq.h"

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

/* a random number in 0..1 */
#define RAND() ((u16)fn_1_584AC() / 32767.0f)

/* distance from p to the nearest viewport camera (fn_1_58C4 viewports, fn_1_681C positions) */
static inline f32 nearest_camera(Vec3 *p) {
    Vec3 cam;
    u32 n;
    u32 i;
    f32 best;

    n = fn_1_58C4();
    fn_1_681C(0, &cam);
    best = lbl_8006D0B4(mathutil_vec_distance_sq(p, &cam));
    for (i = 1; i < n; i++) {
        fn_1_681C(i, &cam);
        best = best < lbl_8006D0B4(mathutil_vec_distance_sq(p, &cam)) ? best : lbl_8006D0B4(mathutil_vec_distance_sq(p, &cam));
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
    desc.unk_28 = 1.0 + 0.2 * (rand15() / 32767.0f - 0.5);
    desc.unk_30 = 1.0 + 0.2 * (rand15() / 32767.0f - 0.5);
    desc.unk_B2 = kind;
    s = 0.8f + 0.2f * RAND();
    desc.unk_1C = 255.0f * (0.5f * (1.0f + s)) / 255.0f;
    desc.unk_20 = 224.0f * s / 255.0f;
    desc.unk_24 = 176.0f * s / 255.0f;
    desc.unk_70.x = 0.8f * (RAND() - 0.5f);
    desc.unk_70.y = 0.8f * (RAND() - 0.5f);
    desc.unk_70.z = 0.8f * (RAND() - 0.5f);
    lbl_8006D668(&desc.unk_70);
    desc.unk_AC = 20;
    fn_1_58E3C(&desc);
}

/* LOST CODE (docs/LOST_CODE.md): a function that seems to spawn particles is gone. Only its vectors and numbers are
 * left.
 * WARNING: compiler-diff device, not original code.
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

/* LOST CODE (docs/LOST_CODE.md): a second function of the same kind is gone. Only one vector is left.
 * WARNING: compiler-diff device, not original code (see bg_lig_b_stripped_spawner_a).
 * Measured: an unused initialised vector in fn_1_D6C10 leaves the same image. With fn_1_D6C10's zero vector it would
 * repeat the up and zero pair of bg_lig_b_stripped_spawner_a, but no function in retail shows such an unused vector. */
void bg_lig_b_stripped_spawner_b(Vec3 *out_up) {
    Vec3 up = {0.0f, 1.0f, 0.0f};

    *out_up = up;
}

static inline Vec3 zero_vec(void) {
    Vec3 v = {0.0f, 0.0f, 0.0f};
    return v;
}


void fn_1_D6C10(Vec3 *pos, f32 scale) {
    ParticleDesc desc;
    f32 pos_range = 10.0f;
    f32 vel_range = 0.02f;
    f32 speed;
    f32 tint;
    f64 rise;
    u8 n;

    if (lbl_801A66A0 % 20 == 0) {
        if (fn_1_66B8(pos, 20.0f * scale) != 0) {
            if (nearest_camera(pos) > 800.0f) {
                return;
            }
            memset(&desc, 0, sizeof(desc));
            desc.unk_18 = 0;
            desc.unk_C = 13;
            desc.unk_1A = 0xFFFF;
            rise = 0.09;
            rise *= scale;
            speed = rise;
            desc.unk_34 = *(u32 *)(lbl_1_bss_38458->unk_8 + VERSION_SELECT(360, 360, 0xA0));
            n = 1;
            while (n != 0) {
                desc.unk_3C = *pos;
                desc.unk_3C.x += pos_range * (RAND() - 0.5);
                desc.unk_3C.y += pos_range * (RAND() - 0.5);
                desc.unk_3C.z += pos_range * (RAND() - 0.5);
                desc.unk_48 = zero_vec();
                desc.unk_10 = 60.0f * (1.5f + 0.5f * RAND());
                desc.unk_48.x += vel_range * (RAND() - 0.5);
                desc.unk_48.z += vel_range * (RAND() - 0.5);
                desc.unk_48.y += 0.1 + speed * RAND();
                desc.unk_B2 = 14;
                desc.unk_3C.x -= desc.unk_48.x;
                desc.unk_3C.y -= desc.unk_48.y;
                desc.unk_3C.z -= desc.unk_48.z;
                desc.unk_28 = 1.0 * scale;
                desc.unk_2C = 30.0 * scale;
                tint = 0.8f + 0.2f * RAND();
                desc.unk_1C = 221.0f * (0.5f * (1.0f + tint)) / 255.0f;
                desc.unk_20 = 221.0f * tint / 255.0f;
                desc.unk_24 = 255.0f * tint / 255.0f;
                desc.unk_88.x = 0.05 + 0.02 * RAND();
                desc.unk_88.y = 0.2f;
                desc.unk_AC = 182.04444885253906 * (RAND() - 0.5);
                fn_1_58E3C(&desc);
                n--;
            }
        }
    }
}
