#include "types.h"

/* Dolphin SDK mtx/mtx.c. The paired-single matrix routines are CodeWarrior asm functions in
 * the original (psq_l/psq_st and ps_* arithmetic, no compiler frame); the light projection
 * matrices are C. */

typedef f32 Mtx[3][4];
typedef struct Quaternion { f32 x, y, z, w; } Quaternion;

extern f32 tanf(f32);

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

typedef struct Vec { f32 x, y, z; } Vec;

static void __PSMTXRotAxisRadInternal(register Mtx m, const register Vec * axis, register f32 sT, register f32 cT) {
    register f32 tT, fc0;
    register f32 tmp0, tmp1, tmp2, tmp3, tmp4;
    register f32 tmp5, tmp6, tmp7, tmp8, tmp9;
    tmp9 = 0.5f;
    tmp8 = 3.0f;

#ifdef __MWERKS__
    asm {
        frsp cT, cT;
        psq_l tmp0, 0(axis), 0, 0;
        frsp sT, sT;
        lfs tmp1, 8(axis);
        ps_mul tmp2, tmp0, tmp0;
        fadds tmp7, tmp9, tmp9;
        ps_madd tmp3, tmp1, tmp1, tmp2;
        fsubs fc0, tmp9, tmp9;
        ps_sum0 tmp4, tmp3, tmp1, tmp2;
        fsubs tT, tmp7, cT;
        frsqrte tmp5, tmp4;
        fmuls tmp2, tmp5, tmp5;
        fmuls tmp3, tmp5, tmp9;
        fnmsubs tmp2, tmp2, tmp4, tmp8;
        fmuls tmp5, tmp2, tmp3;
        ps_merge00  cT, cT, cT;
        ps_muls0 tmp0, tmp0, tmp5;
        ps_muls0 tmp1, tmp1, tmp5;
        ps_muls0 tmp4, tmp0, tT;
        ps_muls0 tmp9, tmp0, sT;
        ps_muls0 tmp5, tmp1, tT;
        ps_muls1 tmp3, tmp4, tmp0;
        ps_muls0 tmp2, tmp4, tmp0;
        ps_muls0 tmp4, tmp4, tmp1;
        fnmsubs tmp6, tmp1, sT, tmp3;
        fmadds tmp7, tmp1, sT, tmp3;
        ps_neg tmp0, tmp9;
        ps_sum0 tmp8, tmp4, fc0, tmp9;
        ps_sum0 tmp2, tmp2, tmp6, cT;
        ps_sum1 tmp3, cT, tmp7, tmp3;
        ps_sum0 tmp6, tmp0, fc0, tmp4;
        psq_st tmp8, 8(m), 0, 0;
        ps_sum0 tmp0, tmp4, tmp4, tmp0;
        psq_st tmp2, 0(m), 0, 0;
        ps_muls0 tmp5, tmp5, tmp1;
        psq_st tmp3, 16(m), 0, 0;
        ps_sum1 tmp4, tmp9, tmp0, tmp4;
        psq_st tmp6, 24(m), 0, 0;
        ps_sum0 tmp5, tmp5, fc0, cT;
        psq_st tmp4, 32(m), 0, 0;
        psq_st tmp5, 40(m), 0, 0;
    }
#else
    (void)m; (void)axis; (void)sT; (void)cT; (void)tT; (void)fc0; (void)tmp0; (void)tmp1; (void)tmp2; (void)tmp3; (void)tmp4; (void)tmp5; (void)tmp6; (void)tmp7; (void)tmp8; (void)tmp9;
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
void PSMTXScale(Mtx m, f32 xS, f32 yS, f32 zS) { m[0][0]=xS; m[0][1]=0.0f; m[0][2]=0.0f; m[0][3]=0.0f; m[1][0]=0.0f; m[1][1]=yS; m[1][2]=0.0f; m[1][3]=0.0f; m[2][0]=0.0f; m[2][1]=0.0f; m[2][2]=zS; m[2][3]=0.0f; }
#endif

#ifdef __MWERKS__
asm void PSMTXQuat(register Mtx m, register const Quaternion *q) {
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
void PSMTXQuat(Mtx m, const Quaternion *q) { f32 s = 2.0f / (q->x*q->x + q->y*q->y + q->z*q->z + q->w*q->w); f32 xs=q->x*s, ys=q->y*s, zs=q->z*s; f32 wx=q->w*xs, wy=q->w*ys, wz=q->w*zs, xx=q->x*xs, xy=q->x*ys, xz=q->x*zs, yy=q->y*ys, yz=q->y*zs, zz=q->z*zs; m[0][0]=1.0f-(yy+zz); m[0][1]=xy-wz; m[0][2]=xz+wy; m[0][3]=0.0f; m[1][0]=xy+wz; m[1][1]=1.0f-(xx+zz); m[1][2]=yz-wx; m[1][3]=0.0f; m[2][0]=xz-wy; m[2][1]=yz+wx; m[2][2]=1.0f-(xx+yy); m[2][3]=0.0f; }
#endif

void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = scaleS * (2.0f * n * tmp);
    m[0][1] = 0.0f;
    m[0][2] = (scaleS * (tmp * (r + l))) - transS;
    m[0][3] = 0.0f;
    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = scaleT * (2.0f * n * tmp);
    m[1][2] = (scaleT * (tmp * (t + b))) - transT;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightPerspective(f32 *out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    f32 inv;

    a = 0.5f * a;
    a = 0.0174532924f * a;
    a = tanf(a);

    inv = 1.0f / a;
    out[0] = c * (inv / b);
    out[1] = 0.0f;
    out[2] = -e;
    out[3] = 0.0f;
    out[4] = 0.0f;
    out[5] = inv * d;
    out[6] = -f;
    out[7] = 0.0f;
    out[8] = 0.0f;
    out[9] = 0.0f;
    out[10] = -1.0f;
    out[11] = 0.0f;
}
