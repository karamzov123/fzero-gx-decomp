#ifndef MATHUTIL_H
#define MATHUTIL_H

#include "types.h"
#include "game/vec3.h"
#include "mathutil_lc.h"


/* Inline-asm kernels of the engine's math library (Amusement Vision's mathutil,
 * shared with Super Monkey Ball).
 *
 * In the Super Monkey Ball decomp, the same engine's mathutil.c is hand-written
 * assembly and its header kernels are inline asm, so the GX kernels are written the
 * same way. Each kernel below is validated against retail. */

#ifdef __MWERKS__

/* a*a + b*b + c*c in one accumulator register (fmuls; fmadds; fmadds).
 * Validated 2026-11-07 (GC/1.3.2 -O4,p): retail main_rel bg_san_init_flag squares a
 * literal 0.0f z with `fmadds f1, K, K, f1`, K a pool load. In C, MWCC always folds
 * a product of two constants, so only this asm form keeps the multiply. */
static inline f32 mathutil_sum_of_sq_3(register f32 a, register f32 b, register f32 c) {
    asm {
        fmuls a, a, a
        fmadds a, b, b, a
        fmadds a, c, c, a
    }
    return a;
}

#else

/* Other compilers (ports). */
static inline f32 mathutil_sum_of_sq_3(f32 a, f32 b, f32 c) { return a * a + b * b + c * c; }

#endif  /* __MWERKS__ */

/* Cross product of the engine's math library with the second operand already in
 * registers: out = a x b, `fmuls x, ay, bz; fmuls y, az, bx; fmuls z, ax, by;
 * fnmsubs x, az, by, x; fnmsubs y, ax, bz, y; fnmsubs z, ay, bx, z`, each result
 * accumulating in the register of its first product.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): SMB1 src/mathutil.h and our
 * mathutil_vec_cross_prod have this fmuls/fnmsubs body and the a.y, b.z, a.z, b.x, a.x,
 * b.y operand order, but load both vectors from memory; retail effect_car effect_car_spawn_thunder02 and
 * effect_car_spawn_ufo_thunder02 load both vectors in this operand order, the b loads scheduled apart from the a loads
 * (a C kernel, not one contiguous asm block); the results stay in place. An `__fnmsubs` chain in C allocates the results to
 * freed operand registers instead of in place.
 * The result registers are declared after the operands: MWCC numbers the last-declared
 * local of an inline highest, so the results are coloured first, as in retail. */

#ifdef __MWERKS__

static inline void mathutil_cross_3(const Vec3 *a, const Vec3 *b, f32 *out) {
    register f32 ax, ay, az;
    register f32 bx, by, bz;
    register f32 x, y, z;
    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    ax = a->x;
    by = b->y;
    asm {
        fmuls x, ay, bz
        fmuls y, az, bx
        fmuls z, ax, by
        fnmsubs x, az, by, x
        fnmsubs y, ax, bz, y
        fnmsubs z, ay, bx, z
    }
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

#else

static inline void mathutil_cross_3(const Vec3 *a, const Vec3 *b, f32 *out) {
    out[0] = a->y * b->z - a->z * b->y;
    out[1] = a->z * b->x - a->x * b->z;
    out[2] = a->x * b->y - a->y * b->x;
}

#endif /* __MWERKS__ */

/* The distance between the points (x1, y1) and (x2, y2).
 *
 * Retail site: EnemyControlMain (enemy_ctrl.c). The body is what retail has there: the two differences, the square of the
 * first, a fused add of the square of the second, then the square root call. It is the only fused multiply-add of a
 * file that fuses nothing else (68 separate multiplies), so it does not come from a C expression: C spellings either
 * never fuse here or fuse 20 more places.
 * REVIEW NOTE: the assembly is written from those instructions and the name is ours. Super Monkey Ball 1, which shares
 * the engine's math library, shows only that the library has an inline for this. */

f32 mathutil_sqrt(f32 x); /* square root */

static inline f32 mathutil_distance_2d(register f32 x1, register f32 y1, register f32 x2, register f32 y2) {
#ifdef __MWERKS__
    register f32 dy;

    asm { /* retail accumulates in the register of the first coordinate; a register of its own for it does not match */
        fsubs x1, x1, x2
        fsubs dy, y1, y2
        fmuls x1, x1, x1
        fmadds x1, dy, dy, x1
    }
    return mathutil_sqrt(x1);
#else /* other compilers (ports) */
    f32 dx = x2 - x1;
    f32 dy = y2 - y1;

    return mathutil_sqrt(dx * dx + dy * dy);
#endif
}

/* Register-operand dot product of the engine's math library:
 * `fmuls r, ax, bx; fmadds r, ay, by, r; fmadds r, az, bz, r`, accumulating in place in the
 * caller's own result register. Every argument must be a `register f32` local of the caller.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): SMB1 src/mathutil.h has the same
 * accumulation as mathutil_vec_dot_prod, but with memory operands (it loads the six values
 * itself); retail effect_car effect_car_spawn_drift_ptcl (2 sites), effect_car_spawn_water_jump_ptcl (4) and
 * effect_car_spawn_jump_ptcl (4) feed
 * values that already sit in registers, and the result web is the caller's own named local,
 * numbered below the operands, which `x = __fmadds(c, d, x)` does not reproduce (it makes a
 * new, high-numbered web) and an inline function cannot (its result register is a callee
 * local). A squared length is MATHUTIL_DOT_3(r, x, y, z, x, y, z). */

#ifdef __MWERKS__

#define MATHUTIL_DOT_3(r, ax, ay, az, bx, by, bz) \
    asm { \
        fmuls r, ax, bx; \
        fmadds r, ay, by, r; \
        fmadds r, az, bz, r; \
    }

#else

#define MATHUTIL_DOT_3(r, ax, ay, az, bx, by, bz) ((r) = (ax) * (bx) + (ay) * (by) + (az) * (bz))

#endif /* __MWERKS__ */

/* Load half of the engine math library's mathutil_mtxA_get_translate (SMB1 src/mathutil.h:
 * `lfs x, 0x0C(mtxA); lfs y, 0x1C(mtxA); lfs z, 0x2C(mtxA)`): the three translation entries
 * of the locked-cache matrix are read back to back, x then y then z, before any store.
 * The base register is the caller's (retail materializes `lis r4,0xE000` ahead of the
 * argument setup, which an asm-owned lis cannot reproduce).
 *
 * Evidence (owner approved sibling kernels 2026-12-12): retail main_rel phys phys_draw_obj_vecs
 * (two sites, loads f2/f1/f0 from 0xC/0x1C/0x2C, then three stfs into a local Mtx). Plain C
 * schedules the loads y, z, x. */

#ifdef __MWERKS__

static inline void mathutil_mtxA_get_translate_cols(register f32 *mtxA, f32 *ox, f32 *oy, f32 *oz) {
    register f32 x, y, z;
    asm {
        lfs x, 0x0C(mtxA)
        lfs y, 0x1C(mtxA)
        lfs z, 0x2C(mtxA)
    }
    *ox = x;
    *oy = y;
    *oz = z;
}

#else

static inline void mathutil_mtxA_get_translate_cols(f32 *mtxA, f32 *ox, f32 *oy, f32 *oz) {
    *ox = mtxA[3];
    *oy = mtxA[7];
    *oz = mtxA[11];
}

#endif /* __MWERKS__ */

/* Copy the translation column of the engine's locked-cache matrix A into a Vec3:
 * `lfs x, 0x0C(mtxA); lfs y, 0x1C(mtxA); lfs z, 0x2C(mtxA); ps_merge00 x, x, y;
 * psq_st x, 0(dst); stfs z, 8(dst)`. The base register is the caller's, as in
 * mathutil_mtxA_get_translate_cols.
 *
 * Evidence (sibling kernels with retail call-site evidence, owner 2026-12-12): this exact
 * six-instruction sequence appears at more than 30 retail main_rel sites (coli coli_enter_node
 * and coli_calc_mtxA_on_road, coli_b car_phys_reset/2A694/2BF8C, phys phys_move_obj_by_curves/DF2A4/E2DCC, effect
 * effect_draw_carstab_srip01/5AF28/5D718/5EB98, background, bg_common, rob, get_line, driver, shadowmap,
 * motasglist_b). At coli coli_enter_node the C spelling `psvec_set(dst, m[11], m[7], m[3])` cannot
 * match with propagation on: the constant base is forwarded into a late lowering temp and takes
 * r5 where retail's base is a low-numbered web in r6 (capture: v37 vs v88). Passing the base into
 * an asm operand keeps it one web, and the merge must write the loaded x register (one asm
 * block), which psvec_set fed from mathutil_mtxA_load_translate does not (4 rows left). */

#ifdef __MWERKS__

static inline void mathutil_mtxA_get_translate_vec(register f32 *mtxA, register Vec3 *dst) {
    register f32 x, y, z;
    asm {
        lfs x, 0x0C(mtxA)
        lfs y, 0x1C(mtxA)
        lfs z, 0x2C(mtxA)
        ps_merge00 x, x, y
        psq_st x, 0(dst), 0, 0
        stfs z, 8(dst)
    }
}

#else

static inline void mathutil_mtxA_get_translate_vec(f32 *mtxA, Vec3 *dst) {
    dst->x = mtxA[3];
    dst->y = mtxA[7];
    dst->z = mtxA[11];
}

#endif /* __MWERKS__ */

/* Inline-asm "point along matrix A's z axis": v = column 2 of mtxA * scale + column 3 (the
 * translation), i.e. the point `scale` units along the local z axis.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): SMB1's src/mathutil.h has the
 * identical body as mathutil_unk_inline (same six loads in the same order, three fmadds
 * each followed by its store; its sibling mathutil_mtxA_get_col2_scaled is the same
 * without the translation). Retail shows the loads x, cx, y, cy, z, cz in that order with
 * MWCC's scheduler interleaving the fmadds between them, which it also does to this asm.
 * Retail sites validated (0 diff): main_rel camera_b.c GameCameraExec (two sites, scale read
 * from the camera distance literal) and camera_reset_view (two sites, the look point of a new
 * camera: scale -10.0f, stored into cam->look). */

#ifdef __MWERKS__

static inline void mathutil_mtxA_point_z(register f32 scale, register Vec3 *v) {
    register f32 *mtxA;
    register f32 x, cx, y, cy, z, cz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x08(mtxA)
        lfs cx, 0x0C(mtxA)
        lfs y, 0x18(mtxA)
        lfs cy, 0x1C(mtxA)
        lfs z, 0x28(mtxA)
        lfs cz, 0x2C(mtxA)
        fmadds x, x, scale, cx
        stfs x, v->x
        fmadds y, y, scale, cy
        stfs y, v->y
        fmadds z, z, scale, cz
        stfs z, v->z
    }
}

#else


/* Other compilers (ports): v = matrix A's z column * scale + its translation column. */
static inline void mathutil_mtxA_point_z(f32 scale, Vec3 *v) {
    v->x = mathutilData->mtxA[0][2] * scale + mathutilData->mtxA[0][3];
    v->y = mathutilData->mtxA[1][2] * scale + mathutilData->mtxA[1][3];
    v->z = mathutilData->mtxA[2][2] * scale + mathutilData->mtxA[2][3];
}

#endif  /* __MWERKS__ */

/* Inline-asm set-translate of the locked-cache matrix (engine math library, shared with
 * Super Monkey Ball).
 */

#ifdef __MWERKS__

/* mtxA translation = v (SMB1 counterpart: mathutil_mtxA_set_translate). Validated
 * 2026-11-08 (GC/1.3.2 -O4,p) on main_rel burner_flame_draw_node (trail sprites, once per trail).
 * The C spelling (three LC_MTX stores) hoists 0xE000 into a callee-saved register for the
 * whole function, about 80 differing rows. Inside a loop MWCC still hoists the asm's lis,
 * but the asm register is coloured first, which gives retail's register (car.c
 * CarUpdate and car_update_ranking, validated 2026-11-24). */
static inline void mathutil_mtxA_set_translate(register Vec3 *v) {
    register f32 *mtxA;
    register f32 x, y, z;
    asm {
        lfs x, v->x
        lfs y, v->y
        lfs z, v->z
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        stfs x, 0x0C(mtxA)
        stfs y, 0x1C(mtxA)
        stfs z, 0x2C(mtxA)
    }
}

#else


/* Other compilers (ports): matrix A's translation column = v. */
static inline void mathutil_mtxA_set_translate(Vec3 *v) {
    f32 x = v->x, y = v->y, z = v->z;
    mathutilData->mtxA[0][3] = x;
    mathutilData->mtxA[1][3] = y;
    mathutilData->mtxA[2][3] = z;
}

#endif  /* __MWERKS__ */

/* Store three floats into the translation column of the engine's locked-cache matrix A
 * through the caller's base pointer: `stfs x, 0x0C(mtxA); stfs y, 0x1C(mtxA);
 * stfs z, 0x2C(mtxA)`. Sibling of mathutil_mtxA_set_translate, which materializes its own
 * `lis 0xE000`; this one takes the base from the caller, as mathutil_mtxA_get_translate_vec
 * does for the read side.
 *
 * Evidence (sibling kernel with retail call-site evidence, owner 2026-12-12): main_rel
 * motasglist_b.c skl_apply_blend_and_scale ends every loop iteration with `lis rB, 0xE000; stfs x, 0x0C(rB);
 * stfs y, 0x1C(rB); stfs z, 0x2C(rB)` and clears the translation three times with the same
 * stores of one zero register (skl_calc_joint and skl_calc_joint_lerp_frames show the same stores). The C spelling
 * `mtxA[3] = x; ...` needed `opt_propagation off`: propagation forwards the constant base into
 * a late lowering temp, so retail's loop-wide base register is coloured last (r26 instead of
 * r31). The base is an asm operand here, so MWCC keeps it one web (IroPropagate.c
 * CodeGen_PropagateIntoAsm only forwards what is a plain copy of the same type; the asm also
 * keeps IRO_SplitLifetimes from splitting it). The parameters are (z, y, x), as in psvec_set,
 * which is the order that numbers x, y, z the way retail's registers fall. 0 diff on
 * skl_apply_blend_and_scale without the pragma.
 * DOL avmaterial.c av_material_append_refraction_stage sets the translation to (0, 0, 1) with the same stores off one
 * `lis rB, 0xE000` (SMB1's mathutil_mtxA_set_translate_xyz); plain C there swaps the constants'
 * and the base's registers (16 rows). 0 diff with this kernel. */

#ifdef __MWERKS__

static inline void mathutil_mtxA_set_translate_at(register f32 *mtxA, register f32 z, register f32 y, register f32 x) {
    asm {
        stfs x, 0x0C(mtxA)
        stfs y, 0x1C(mtxA)
        stfs z, 0x2C(mtxA)
    }
}

#else

static inline void mathutil_mtxA_set_translate_at(f32 *mtxA, f32 z, f32 y, f32 x) {
    mtxA[3] = x;
    mtxA[7] = y;
    mtxA[11] = z;
}

#endif /* __MWERKS__ */

/* Inline-asm translate of the locked-cache matrix along one of its columns
 * (engine math library).
 */

#ifdef __MWERKS__

/* mtxA translation += column 2 of mtxA * d, in place (mtxA is the locked-cache matrix).
 * No exact SMB1 counterpart: SMB1's mathutil_unk_inline computes the same
 * col2 * a + translate with the same load/fmadds order, but stores the result to a Vec;
 * this one stores it back into mtxA[0..2][3]. Validated 2026-11-07 (GC/1.3.2 -O4,p) on
 * main_rel accessory_update_gordon_eri_o (scales 0.025f and 0.057f). With d a register parameter of an
 * opaque kernel, the constant scale is not propagated into the multiply, which is what
 * retail does; no C spelling keeps it (the C form needs opt_lifetimes off and still
 * misses). The same kernel also reproduces the translates of coli_calc_mtxA_on_road, car_phys_calc_draw_mtx,
 * skl_solve_ik and emb_projection_draw_preview_quad without their opt_lifetimes off pragmas. */
static inline void mathutil_mtxA_translate_z(register f32 d) {
    register f32 *mtxA;
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x08(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x18(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x28(mtxA)
        lfs tz, 0x2C(mtxA)
        fmadds x, x, d, tx
        stfs x, 0x0C(mtxA)
        fmadds y, y, d, ty
        stfs y, 0x1C(mtxA)
        fmadds z, z, d, tz
        stfs z, 0x2C(mtxA)
    }
}

/* As mathutil_mtxA_translate_z, along column 0 (no SMB1 counterpart). Validated
 * 2026-11-07 on main_rel accessory_update_gordon_eri_o (scale -0.019f). */
static inline void mathutil_mtxA_translate_x(register f32 d) {
    register f32 *mtxA;
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x00(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x10(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x20(mtxA)
        lfs tz, 0x2C(mtxA)
        fmadds x, x, d, tx
        stfs x, 0x0C(mtxA)
        fmadds y, y, d, ty
        stfs y, 0x1C(mtxA)
        fmadds z, z, d, tz
        stfs z, 0x2C(mtxA)
    }
}

#else


/* Other compilers (ports): matrix A's translation column += column c * d. */
static inline void mathutil_mtxA_translate_col_(int c, f32 d) {
    f32 (*m)[4] = mathutilData->mtxA;
    f32 x = m[0][c] * d + m[0][3], y = m[1][c] * d + m[1][3], z = m[2][c] * d + m[2][3];
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}
static inline void mathutil_mtxA_translate_z(f32 d) { mathutil_mtxA_translate_col_(2, d); }
static inline void mathutil_mtxA_translate_x(f32 d) { mathutil_mtxA_translate_col_(0, d); }

#endif  /* __MWERKS__ */

/* Inline-asm translate of the locked-cache matrix along its column 1 (y axis), the third
 * member of the family in mathutil_mtxA_translate_col (translate_x / translate_z).
 *
 * mtxA translation += column 1 of mtxA * d, in place.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): no SMB1 counterpart (same as
 * translate_x / translate_z). Retail keeps each column value and its fmadds result in one
 * FPR for all three rows (load x, fmadds x, x, d, tx, store); with lifetime splitting on,
 * no C spelling reproduces that (13 spellings measured, EXP/dv4, L1b-L1d), and the C
 * translates needed opt_lifetimes off. Same asm body as translate_x / translate_z with the
 * column offsets 0x04 / 0x14 / 0x24. Retail sites validated (0 diff): main_rel coli.c
 * coli_test_modulated_road, coli_calc_mtxA_on_road, coli_test_modulated_road_tilted_walls, coli_test_capsule_road; coli_b.c
 * car_phys_calc_draw_mtx; accessory_b.c
 * CheckDisp. */

#ifdef __MWERKS__

static inline void mathutil_mtxA_translate_y(register f32 d) {
    register f32 *mtxA;
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x04(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x14(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x24(mtxA)
        lfs tz, 0x2C(mtxA)
        fmadds x, x, d, tx
        stfs x, 0x0C(mtxA)
        fmadds y, y, d, ty
        stfs y, 0x1C(mtxA)
        fmadds z, z, d, tz
        stfs z, 0x2C(mtxA)
    }
}

/* As mathutil_mtxA_translate_y, but the locked-cache base is a parameter: retail
 * accessory_b CheckDisp materializes `lis r3, 0xE000` once and the C reads of mtxA
 * that follow the translate (psvec_set of mtxA[2][3], [1][3], [0][3]) reuse r3, so the
 * base belongs to the caller there. Body is identical to the kernel above. */
static inline void mathutil_mtxA_translate_y_at(register f32 *mtxA, register f32 d) {
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lfs x, 0x04(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x14(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x24(mtxA)
        lfs tz, 0x2C(mtxA)
        fmadds x, x, d, tx
        stfs x, 0x0C(mtxA)
        fmadds y, y, d, ty
        stfs y, 0x1C(mtxA)
        fmadds z, z, d, tz
        stfs z, 0x2C(mtxA)
    }
}

#else


/* Other compilers (ports): matrix A's translation column += column 1 * d. */
static inline void mathutil_mtxA_translate_y(f32 d) {
    f32 (*m)[4] = mathutilData->mtxA;
    f32 x = m[0][1] * d + m[0][3], y = m[1][1] * d + m[1][3], z = m[2][1] * d + m[2][3];
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}

static inline void mathutil_mtxA_translate_y_at(f32 *mtxA, f32 d) {
    f32 (*m)[4] = (f32 (*)[4])mtxA;
    f32 x = m[0][1] * d + m[0][3], y = m[1][1] * d + m[1][3], z = m[2][1] * d + m[2][3];
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}

#endif  /* __MWERKS__ */

/* out = matrix A's y axis (column 1, mtxA[0..2][1] of the locked-cache block at 0xE0000000) times scale.
 *
 * The column 1 form of mathutil_mtxA_z_axis_scaled, used by get_line.c get_line_sample_point (two sites, scale -1.0f and 1.0f).
 * Evidence: F-Zero AX (disc GFZJ8P Rev C, main.dol) is built without scheduling, so its inlined kernels keep their
 * own order. It has this block (base, three loads, then a multiply and a store for each component, always in the same
 * registers) for the y axis at seven places, two of them in the counterpart of get_line_sample_point (address 8010a3dc), and in
 * the same form for the z axis at three places. In GX the C forms leave 12 to 21 differing rows there.
 * REVIEW NOTE: a sibling of the accepted z axis kernel. Its assembly body is inferred from retail and from that
 * sibling; the name is ours. */

#ifdef __MWERKS__

static inline void mathutil_mtxA_y_axis_scaled(register Vec3 *out, register f32 scale) {
    register f32 *mtx;
    register f32 x, y, z;
    asm {
        lis mtx, 0xE000  /* fzgx-allow: A2 locked-cache matrix A */
        lfs x, 0x04(mtx)
        lfs y, 0x14(mtx)
        lfs z, 0x24(mtx)
        fmuls x, x, scale
        fmuls y, y, scale
        fmuls z, z, scale
        stfs x, out->x
        stfs y, out->y
        stfs z, out->z
    }
}

#else


/* Other compilers (ports). */
static inline void mathutil_mtxA_y_axis_scaled(Vec3 *out, f32 scale) {
    out->x = mathutilData->mtxA[0][1] * scale;
    out->y = mathutilData->mtxA[1][1] * scale;
    out->z = mathutilData->mtxA[2][1] * scale;
}

#endif  /* __MWERKS__ */

/* out = matrix A's z axis (column 2, mtxA[0..2][2] of the locked-cache block at 0xE0000000) times scale.
 *
 * Original inline assembly, recovered from retail DOL mathutil_vec.c: lis of the locked-cache base, three
 * lfs at +0x08/+0x18/+0x28, three fmuls by scale, three stfs to out (MWCC schedules the block with its
 * caller, so the order below is the grouped one; mathutil_mtxA_get_z_axis_yaw interleaves it):
 *   0x8006F39C-0x8006F3C8  mathutil_mtxA_get_z_axis_yaw, scale 1.0f, out a stack Vec3
 *   0x8006F418-0x8006F450  mathutil_mtxA_to_yaw_pitch_roll, scale -1.0f
 *   0x8006F504-0x8006F53C  mathutil_mtxA_to_euler_yxz, scale -1.0f
 * Evidence (measured 2026-12-05, GC/1.2.5n, 1.3.2, 1.3.2r, 2.6): in mathutil_mtxA_get_z_axis_yaw the three stores go to a
 * stack Vec3 that is never read back; the call takes x and z from the product registers. MWCC deletes
 * those stores from every C spelling (inline helper, direct member stores, with opt_dead_assignments,
 * opt_propagation, opt_common_subs or opt_lifetimes off: 15 instructions against retail's 20). Only an
 * opaque asm write keeps them (the replaced device needed a volatile Vec3, volatile matrix reads and
 * separate locals for the call).
 */

#ifdef __MWERKS__

static inline void mathutil_mtxA_z_axis_scaled(register Vec3 *out, register f32 scale) {
    register f32 *mtx;
    register f32 x, y, z;
    asm {
        lis mtx, 0xE000  /* fzgx-allow: A2 locked-cache matrix A */
        lfs x, 0x08(mtx)
        lfs y, 0x18(mtx)
        lfs z, 0x28(mtx)
        fmuls x, x, scale
        fmuls y, y, scale
        fmuls z, z, scale
        stfs x, out->x
        stfs y, out->y
        stfs z, out->z
    }
}

#else


/* Other compilers (ports). */
static inline void mathutil_mtxA_z_axis_scaled(Vec3 *out, f32 scale) {
    out->x = mathutilData->mtxA[0][2] * scale;
    out->y = mathutilData->mtxA[1][2] * scale;
    out->z = mathutilData->mtxA[2][2] * scale;
}

#endif  /* __MWERKS__ */

/* Inline-asm a*a + b*b of the engine's math library (Amusement Vision's mathutil,
 * shared with Super Monkey Ball), the two-term sibling of mathutil_sum_of_sq_3 in
 * mathutil.h: one accumulator, `fmuls a, a, a; fmadds a, b, b, a`.
 *
 * Evidence (owner approved sibling kernels 2026-12-12, each noted with its evidence):
 *  - SMB1's src/mathutil.h has mathutil_sum_of_sq_2 with exactly this body.
 *  - Retail sites with this shape: GFZE01 mathutil_mtxA_to_euler_yxz, mathutil_mtxA_to_roll_yaw_pitch, mathutil_mtxA_to_euler_zyx (squared
 *    length of two lanes feeding the sqrt/atan2 helper). They square one lane into the
 *    accumulator and fuse the other lane into it;
 *    C spellings measured fmuls, fmuls, fadds (never fused). */

#ifdef __MWERKS__

static inline f32 mathutil_sum_of_sq_2(register f32 a, register f32 b) {
    asm {
        fmuls a, a, a
        fmadds a, b, b, a
    }
    return a;
}

#else

/* Other compilers (ports). */
static inline f32 mathutil_sum_of_sq_2(f32 a, f32 b) { return a * a + b * b; }

#endif /* __MWERKS__ */

/* Inline-asm vector cross product of the engine's math library (Amusement Vision's
 * mathutil, shared with Super Monkey Ball).
 */

#ifdef __MWERKS__

/* out = a x b, written component by component (SMB1 counterpart:
 * mathutil_vec_cross_prod). Validated 2026-11-07 (GC/1.3.2 -O4,p) on main_rel
 * accessory_update_gordon_eri_o, four calls. The kernel's load order is part of the match: loading
 * a then b component-wise gives 60 differing rows, and the C spelling leaves the
 * block out of MWCC's post-allocation reschedule (the c.x store lands before the
 * following fmuls). */
static inline void mathutil_vec_cross_prod(register Vec3 *a, register Vec3 *b, register Vec3 *out) {
    register f32 ax, ay, az;
    register f32 bx, by, bz;
    register f32 x, y, z;
    asm {
        lfs ay, a->y
        lfs bz, b->z
        lfs az, a->z
        lfs bx, b->x
        lfs ax, a->x
        lfs by, b->y
        fmuls x, ay, bz
        fmuls y, az, bx
        fmuls z, ax, by
        fnmsubs x, az, by, x
        stfs x, out->x
        fnmsubs y, ax, bz, y
        stfs y, out->y
        fnmsubs z, ay, bx, z
        stfs z, out->z
    }
}

#else

/* Other compilers (ports): out = a x b, every input read before out is written. */
static inline void mathutil_vec_cross_prod(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax = a->x, ay = a->y, az = a->z, bx = b->x, by = b->y, bz = b->z;
    out->x = ay * bz - az * by;
    out->y = az * bx - ax * bz;
    out->z = ax * by - ay * bx;
}

#endif  /* __MWERKS__ */

/* Inline-asm squared distance of the engine's math library (Amusement Vision's mathutil,
 * shared with Super Monkey Ball).
 */

#ifdef __MWERKS__

/* (a - b) . (a - b): the loads and differences of SMB1's mathutil_vec_distance kernel
 * (x1, x2, y1, y2, z1, z2, then three fsubs), squared and summed by mathutil_sum_of_sq_3.
 * Validated 2026-11-11 (GC/1.3.2 -O4,p) on main_rel sound_calc_car_doppler_pitch (sound.c), three calls:
 * every load is a register variable of the kernel and the accumulator is the nested
 * kernel's parameter, numbered below all twelve loads of the two back-to-back calls. With C
 * differences the best body differs by 7 rows (four float registers); with the accumulate-in-x1
 * kernel of mathutil_vec_sq_distance by 23. accessory_init_plisia_hair, its user, also
 * matches with this kernel. */
static inline f32 mathutil_vec_distance_sq(register Vec3 *a, register Vec3 *b) {
    register f32 x1, y1, z1, x2, y2, z2;
    asm {
        lfs x1, a->x
        lfs x2, b->x
        lfs y1, a->y
        lfs y2, b->y
        lfs z1, a->z
        lfs z2, b->z
        fsubs x1, x1, x2
        fsubs y1, y1, y2
        fsubs z1, z1, z2
    }
    return mathutil_sum_of_sq_3(x1, y1, z1);
}

#else

/* Other compilers (ports). */
static inline f32 mathutil_vec_distance_sq(Vec3 *a, Vec3 *b) {
    return mathutil_sum_of_sq_3(a->x - b->x, a->y - b->y, a->z - b->z);
}

#endif  /* __MWERKS__ */

/* Inline-asm vector dot product of the engine's math library (Amusement Vision's
 * mathutil, shared with Super Monkey Ball).
 */

#ifdef __MWERKS__

/* a . b accumulated in one register (SMB1 counterpart: mathutil_vec_dot_prod): loads
 * x1, x2, y1, y2, z1, z2, then fmuls/fmadds/fmadds. Validated 2026-11-08 (GC/1.3.2
 * -O4,p) on main_rel phys_calc_cylinder_end_hit, four calls: with a C dot product the best body
 * differs by 47 rows, because retail's dot products keep the kernel's register order. */
static inline f32 mathutil_vec_dot_prod(register Vec3 *a, register Vec3 *b) {
    register f32 result;
    register f32 x1, y1, z1, x2, y2, z2;
    asm {
        lfs x1, a->x
        lfs x2, b->x
        lfs y1, a->y
        lfs y2, b->y
        lfs z1, a->z
        lfs z2, b->z
        fmuls result, x1, x2
        fmadds result, y1, y2, result
        fmadds result, z1, z2, result
    }
    return result;
}

#else

/* Other compilers (ports). */
static inline f32 mathutil_vec_dot_prod(Vec3 *a, Vec3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

#endif  /* __MWERKS__ */

/* Inline-asm squared distance of the engine's math library.
 */

/* (a - b) . (a - b), accumulated in one register. No exact SMB1 counterpart: it is SMB1's
 * mathutil_vec_distance kernel without the final sqrt, with the squares accumulated into
 * the x difference the way mathutil_sum_of_sq_3 does. Validated 2026-11-08 (GC/1.3.2
 * -O4,p) on main_rel accessory_init_plisia_hair (two vertex-coincidence tests against 1e-07). Plain C
 * gives 22 differing rows there; C differences plus mathutil_sum_of_sq_3 give 11. */
#ifdef __MWERKS__
static inline f32 mathutil_vec_sq_distance(register Vec3 *a, register Vec3 *b) {
    register f32 x1, y1, z1, x2, y2, z2;
    asm {
        lfs x1, a->x
        lfs x2, b->x
        lfs y1, a->y
        lfs y2, b->y
        lfs z1, a->z
        lfs z2, b->z
        fsubs x1, x1, x2
        fsubs y1, y1, y2
        fsubs z1, z1, z2
        fmuls x1, x1, x1
        fmadds x1, y1, y1, x1
        fmadds x1, z1, z1, x1
    }
    return x1;
}
#else
static inline f32 mathutil_vec_sq_distance(const Vec3 *a, const Vec3 *b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return __builtin_fmaf(dz, dz, __builtin_fmaf(dy, dy, dx * dx));
}
#endif

#endif /* MATHUTIL_H */
