#ifndef MATHUTIL_MTXA_SET_TRANSLATE_AT_H
#define MATHUTIL_MTXA_SET_TRANSLATE_AT_H

#include "types.h"

/* Store three floats into the translation column of the engine's locked-cache matrix A
 * through the caller's base pointer: `stfs x, 0x0C(mtxA); stfs y, 0x1C(mtxA);
 * stfs z, 0x2C(mtxA)`. Sibling of mathutil_mtxA_set_translate.h, which materializes its own
 * `lis 0xE000`; this one takes the base from the caller, as mathutil_mtxA_get_translate_vec.h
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
 * and the base's registers (16 rows). 0 diff with this kernel.
 * Own header: a landed header never grows (@N numbering). */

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

#endif /* MATHUTIL_MTXA_SET_TRANSLATE_AT_H */
