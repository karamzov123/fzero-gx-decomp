#include "game/mtx34.h"
#include "dol/mtx.h"
#include "game/quat.h"
#include "msl/math_functions.h"
#include "game/vec3.h"
#include "types.h"

/* Dolphin SDK mtx/mtx.c. The paired-single matrix routines are CodeWarrior asm functions in
 * the original (psq_l/psq_st and ps_* arithmetic, no compiler frame); the light projection
 * matrices are C. */

/* C_MTXIdentity and __PSMTXRotAxisRadInternal follow zeldaret/tp (CC0, dcb97bed, libs/dolphin/src/mtx/mtx.c).
 * Nothing in this game calls them and the linker strips both. REVIEW NOTE: that this build's mtx.c had them is
 * inferred from the order of its constants, 1.0f, 0.0f, 0.5f, 2.0f: the first two in C_MTXIdentity's order, then
 * 0.5f from the rotation. The 3.0f the rotation also uses has no other user, so it is stripped too. */
void C_MTXIdentity(Mtx m) {
    m[0][0] = 1;
    m[0][1] = 0;
    m[0][2] = 0;
    m[0][3] = 0;
    m[1][0] = 0;
    m[1][1] = 1;
    m[1][2] = 0;
    m[1][3] = 0;
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = 1;
    m[2][3] = 0;
}

#ifdef __MWERKS__
asm void PSMTXIdentity(register Mtx m) {
    nofralloc
    lfs f0, 0.0f
    lfs f1, 1.0f
    psq_st f0, 0x8(r3), 0, 0
    ps_merge01 f2, f0, f1
    psq_st f0, 0x18(r3), 0, 0
    ps_merge10 f1, f1, f0
    psq_st f0, 0x20(r3), 0, 0
    psq_st f2, 0x10(r3), 0, 0
    psq_st f1, 0x0(r3), 0, 0
    psq_st f1, 0x28(r3), 0, 0
    blr
}
#else
void PSMTXIdentity(Mtx m) { s32 i, j; for (i = 0; i < 3; i++) for (j = 0; j < 4; j++) m[i][j] = (i == j) ? 1.0f : 0.0f; }
#endif

static void __PSMTXRotAxisRadInternal(register Mtx m, const register Vec3 * axis, register f32 sT, register f32 cT) {
    register f32 tT, fc0;
    register f32 axis_xy_work, axis_z, row0_xy_work, row1_xy_work, row2_xy_work;
    register f32 row2_zw_work, row1_zw_work, row1_x_work, row0_zw_work, half_or_sin_axis;
    half_or_sin_axis = 0.5f;
    row0_zw_work = 3.0f;

#ifdef __MWERKS__
    asm {
        frsp cT, cT;
        psq_l axis_xy_work, 0(axis), 0, 0;
        frsp sT, sT;
        lfs axis_z, 8(axis);
        ps_mul row0_xy_work, axis_xy_work, axis_xy_work;
        fadds row1_x_work, half_or_sin_axis, half_or_sin_axis;
        ps_madd row1_xy_work, axis_z, axis_z, row0_xy_work;
        fsubs fc0, half_or_sin_axis, half_or_sin_axis;
        ps_sum0 row2_xy_work, row1_xy_work, axis_z, row0_xy_work;
        fsubs tT, row1_x_work, cT;
        frsqrte row2_zw_work, row2_xy_work;
        fmuls row0_xy_work, row2_zw_work, row2_zw_work;
        fmuls row1_xy_work, row2_zw_work, half_or_sin_axis;
        fnmsubs row0_xy_work, row0_xy_work, row2_xy_work, row0_zw_work;
        fmuls row2_zw_work, row0_xy_work, row1_xy_work;
        ps_merge00  cT, cT, cT;
        ps_muls0 axis_xy_work, axis_xy_work, row2_zw_work;
        ps_muls0 axis_z, axis_z, row2_zw_work;
        ps_muls0 row2_xy_work, axis_xy_work, tT;
        ps_muls0 half_or_sin_axis, axis_xy_work, sT;
        ps_muls0 row2_zw_work, axis_z, tT;
        ps_muls1 row1_xy_work, row2_xy_work, axis_xy_work;
        ps_muls0 row0_xy_work, row2_xy_work, axis_xy_work;
        ps_muls0 row2_xy_work, row2_xy_work, axis_z;
        fnmsubs row1_zw_work, axis_z, sT, row1_xy_work;
        fmadds row1_x_work, axis_z, sT, row1_xy_work;
        ps_neg axis_xy_work, half_or_sin_axis;
        ps_sum0 row0_zw_work, row2_xy_work, fc0, half_or_sin_axis;
        ps_sum0 row0_xy_work, row0_xy_work, row1_zw_work, cT;
        ps_sum1 row1_xy_work, cT, row1_x_work, row1_xy_work;
        ps_sum0 row1_zw_work, axis_xy_work, fc0, row2_xy_work;
        psq_st row0_zw_work, 8(m), 0, 0;
        ps_sum0 axis_xy_work, row2_xy_work, row2_xy_work, axis_xy_work;
        psq_st row0_xy_work, 0(m), 0, 0;
        ps_muls0 row2_zw_work, row2_zw_work, axis_z;
        psq_st row1_xy_work, 16(m), 0, 0;
        ps_sum1 row2_xy_work, half_or_sin_axis, axis_xy_work, row2_xy_work;
        psq_st row1_zw_work, 24(m), 0, 0;
        ps_sum0 row2_zw_work, row2_zw_work, fc0, cT;
        psq_st row2_xy_work, 32(m), 0, 0;
        psq_st row2_zw_work, 40(m), 0, 0;
    }
#else
    extern f32 sqrtf(f32);

    axis_xy_work = axis->x;
    axis_z = axis->y;
    row0_xy_work = axis->z;
    row1_xy_work = 1.0f / sqrtf(axis_xy_work * axis_xy_work + axis_z * axis_z + row0_xy_work * row0_xy_work);
    axis_xy_work *= row1_xy_work;
    axis_z *= row1_xy_work;
    row0_xy_work *= row1_xy_work;
    tT = 1.0f - cT;
    m[0][0] = tT * axis_xy_work * axis_xy_work + cT;
    m[0][1] = tT * axis_xy_work * axis_z - sT * row0_xy_work;
    m[0][2] = tT * axis_xy_work * row0_xy_work + sT * axis_z;
    m[0][3] = 0.0f;
    m[1][0] = tT * axis_xy_work * axis_z + sT * row0_xy_work;
    m[1][1] = tT * axis_z * axis_z + cT;
    m[1][2] = tT * axis_z * row0_xy_work - sT * axis_xy_work;
    m[1][3] = 0.0f;
    m[2][0] = tT * axis_xy_work * row0_xy_work - sT * axis_z;
    m[2][1] = tT * axis_z * row0_xy_work + sT * axis_xy_work;
    m[2][2] = tT * row0_xy_work * row0_xy_work + cT;
    m[2][3] = 0.0f;
    (void)fc0; (void)row2_xy_work; (void)row2_zw_work; (void)row1_zw_work; (void)row1_x_work; (void)row0_zw_work; (void)half_or_sin_axis;
#endif
}

#ifdef __MWERKS__
asm void PSMTXScale(register Mtx m, register f32 xS, register f32 yS, register f32 zS) {
    nofralloc
    lfs f0, 0.0f
    stfs f1, 0x0(r3)
    psq_st f0, 0x4(r3), 0, 0
    psq_st f0, 0xc(r3), 0, 0
    stfs f2, 0x14(r3)
    psq_st f0, 0x18(r3), 0, 0
    psq_st f0, 0x20(r3), 0, 0
    stfs f3, 0x28(r3)
    stfs f0, 0x2c(r3)
    blr
}
#else
void PSMTXScale(Mtx m, f32 xS, f32 yS, f32 zS) {
    m[0][0] = xS;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = yS;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = zS;
    m[2][3] = 0.0f;
}
#endif

#ifdef __MWERKS__
asm void PSMTXQuat(register Mtx m, register const Quat *q) {
    nofralloc
    lfs f1, 1.0f
    psq_l f4, 0x0(r4), 0, 0
    psq_l f5, 0x8(r4), 0, 0
    fsubs f0, f1, f1
    fadds f2, f1, f1
    ps_mul f6, f4, f4
    ps_merge10 f9, f4, f4
    ps_madd f8, f5, f5, f6
    ps_mul f7, f5, f5
    ps_sum0 f3, f8, f8, f8
    ps_muls1 f10, f9, f5
    fres f11, f3
    ps_sum1 f8, f7, f8, f6
    ps_nmsub f3, f3, f11, f2
    ps_muls1 f7, f5, f5
    ps_mul f3, f11, f3
    ps_sum0 f6, f6, f6, f6
    fmuls f3, f3, f2
    ps_madd f11, f4, f9, f7
    ps_msub f7, f4, f9, f7
    psq_st f0, 0xc(r3), 1, 0
    ps_nmsub f6, f6, f3, f1
    ps_nmsub f8, f8, f3, f1
    psq_st f0, 0x2c(r3), 1, 0
    ps_mul f11, f11, f3
    ps_mul f7, f7, f3
    psq_st f6, 0x28(r3), 1, 0
    ps_madds0 f9, f4, f5, f10
    ps_merge00 f5, f11, f8
    ps_nmsub f10, f10, f2, f9
    ps_merge10 f4, f8, f7
    psq_st f5, 0x10(r3), 0, 0
    ps_mul f9, f9, f3
    ps_mul f10, f10, f3
    psq_st f4, 0x0(r3), 0, 0
    psq_st f9, 0x8(r3), 1, 0
    ps_merge10 f7, f10, f0
    ps_merge01 f11, f10, f9
    psq_st f7, 0x18(r3), 0, 0
    psq_st f11, 0x20(r3), 0, 0
    blr
}
#else
void PSMTXQuat(Mtx m, const Quat *q) {
    f32 s = 2.0f / (q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
    f32 xs = q->x * s, ys = q->y * s, zs = q->z * s;
    f32 wx = q->w * xs, wy = q->w * ys, wz = q->w * zs, xx = q->x * xs, xy = q->x * ys, xz = q->x * zs, yy = q->y * ys,
        yz = q->y * zs, zz = q->z * zs;
    m[0][0] = 1.0f - (yy + zz);
    m[0][1] = xy - wz;
    m[0][2] = xz + wy;
    m[0][3] = 0.0f;
    m[1][0] = xy + wz;
    m[1][1] = 1.0f - (xx + zz);
    m[1][2] = yz - wx;
    m[1][3] = 0.0f;
    m[2][0] = xz - wy;
    m[2][1] = yz + wx;
    m[2][2] = 1.0f - (xx + yy);
    m[2][3] = 0.0f;
}
#endif

void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 inv_extent;

    inv_extent = 1.0f / (r - l);
    m[0][0] = scaleS * (2.0f * n * inv_extent);
    m[0][1] = 0.0f;
    m[0][2] = (scaleS * (inv_extent * (r + l))) - transS;
    m[0][3] = 0.0f;
    inv_extent = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = scaleT * (2.0f * n * inv_extent);
    m[1][2] = (scaleT * (inv_extent * (t + b))) - transT;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 inv;

    fovY = 0.5f * fovY;
    fovY = 0.0174532924f * fovY;
    fovY = tanf(fovY);

    inv = 1.0f / fovY;
    m[0][0] = scaleS * (inv / aspect);
    m[0][1] = 0.0f;
    m[0][2] = -transS;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = inv * scaleT;
    m[1][2] = -transT;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}
