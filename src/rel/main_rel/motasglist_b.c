/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "types.h"
#include "msl/math.h"
#include "dolphin/hw_regs.h"
#include "mathutil.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_set_translate_at.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_vec_cross_prod.h"
#include "psvec.h"
#include "psvec_set_xyz.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/motasglist.h"

extern void fn_1_41328(void *arg0);
extern void lbl_8006D758(void);
extern void lbl_8006D784(void *);
extern void lbl_8006D7B0(void);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006D5A4(void *a, void *b, void *out, f32 t);
extern void lbl_8006D668(void *vector);
extern void lbl_8006DBAC(void *value);
extern void lbl_8006DB74(void *value);
extern void lbl_8006DD7C(void);
extern void lbl_8006DFC4(void *mtx);
extern void lbl_8006E15C(f32, f32, f32);
extern void lbl_8006E1B0(void *src, void *dst);
extern void lbl_8006E1F0(void *, f32, f32, f32);
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D188(s32);
extern void fn_8006E250(void *src, void *dst);
extern void fn_8006E5FC(void *);
extern void fn_8006E8DC(void *);
extern void fn_8006E978(void *out, void *a, void *b);
extern void fn_8006EB4C(void *, void *, void *, f32);
extern void mathutil_mtxA_from_quat(void *q);
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_rotate_z(s32 angle);
extern u32 strlen(const char *);
extern f32 *lbl_801A6D00;

typedef Vec3 MotVec3;

typedef struct MotQuat {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} MotQuat;

typedef struct MotPair {
    u32 a;
    u32 b;
} MotPair;

typedef struct MotKey {
    u16 flags;
    u16 frame;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} MotKey;

typedef struct MotTrackState {
    u16 flags;
    u16 start;
    u16 end;
    u16 restart;
    f32 speed;
    f32 position;
    f32 unk_10;
    u16 count;
    u16 pad_16;
} MotTrackState;

typedef struct Object4247C {
    u16 count;
    u16 flags;
    f32 value4;
    u8 *entries;
    f32 valueC, value10, value14;
    f32 value18, value1C, value20;
    u32 value24;
    f32 value28, value2C, value30, value34, value38;
    u32 value3C;
    u8 value40[0x18];
    u8 value58[0x18];
} Object4247C;

typedef struct Fn1426ACObject {
    u16 count;
    u8 pad2[6];
    u8 *entries;
    u8 padC[0x30];
    void *value;
} Fn1426ACObject;

typedef struct Fn1426E4Object {
    u8 pad0[0x24];
    void *value;
} Fn1426E4Object;

typedef struct Fn14270CEntry {
    u8 pad0[0xD4];
    u16 counts0[6];
    u16 counts1[6];
    u16 counts2[6];
    u16 cursors0[6];
    u16 cursors1[6];
    u16 cursors2[6];
    u32 pointers0[6];
    u32 pointers1[6];
    u32 pointers2[6];
    u8 pad164[0x28];
} Fn14270CEntry;

struct fn_1_4270C_Arg1 {
    u8 pad_0[0x2];
    u16 unk_2;
    u16 unk_4;
    u16 unk_6;
};

typedef struct Fn1_42AD0_Key16 {
    u16 cur[3];
    u16 prev[3];
} Fn1_42AD0_Key16;

typedef struct Fn1_42AD0_Key32 {
    s32 cur[3];
    s32 prev[3];
} Fn1_42AD0_Key32;

typedef struct Fn1_42AD0_Bone {
    u8 pad_0[0x88];
    f32 mtx[3][4];
    MotVec3 pos;
    MotVec3 scale;
    u8 pad_D0[0x4];
    Fn1_42AD0_Key16 rot[3];
    Fn1_42AD0_Key16 rot2[3];
    Fn1_42AD0_Key32 trans[3];
    u8 pad_164[0x10];
    MotVec3 prev_pos;
    MotVec3 prev_scale;
} Fn1_42AD0_Bone;

typedef struct Fn1_42AD0_Anim {
    u16 unk_0;
    u16 start;
    u16 end;
    u16 unk_6;
    f32 speed;
    f32 frame;
    f32 unk_10;
    u8 pad_14[0x4];
} Fn1_42AD0_Anim;

typedef struct Fn1_42AD0_Skel {
    u16 count;
    u16 flags;
    u8 pad_4[0x4];
    Fn1_42AD0_Bone *bones;
    u8 pad_C[0x20];
    f32 blend_frames;
    MotVec3 root;
    u8 pad_3C[0x4];
    Fn1_42AD0_Anim anim;
    Fn1_42AD0_Anim prev_anim;
} Fn1_42AD0_Skel;

typedef struct Fn142E74Entry {
    u8 pad0[0xB8];
    MotPair sourceB8;
    u32 sourceC0;
    MotPair sourceC4;
    u32 sourceCC;
    u8 padD0[0xA4];
    MotPair value174;
    u32 value17C;
    MotPair value180;
    u32 value188;
} Fn142E74Entry;

typedef struct Fn142E74Object {
    u16 count;
    u16 flags;
    u8 pad4[4];
    Fn142E74Entry *entries;
    u8 padC[0x0C];
    f32 value0;
    f32 value1;
    f32 value2;
    u8 pad24[0x1C];
    u16 flags40;
} Fn142E74Object;

typedef struct Fn14300CObject {
    u8 pad0[2];
    u16 flags;
    f32 value;
    u8 pad1[0x38];
} Fn14300CObject;

typedef struct Fn143058Entry {
    u8 pad0[0x94];
    f32 value0;
    u8 pad98[0x0C];
    f32 value1;
    u8 padA8[0x0C];
    f32 value2;
} Fn143058Entry;

typedef struct Fn143058Object {
    u16 count;
    u16 flags;
    u8 pad4[4];
    u8 *entries;
    u8 padC[0xC];
    f32 value0;
    f32 value1;
    f32 value2;
} Fn143058Object;

typedef struct Fn143120Entry {
    u8 pad0[0x88];
    u8 value0[8];
    f32 x;
    u8 pad94[0x0C];
    f32 y;
    u8 padA4[0x0C];
    f32 z;
} Fn143120Entry;

typedef struct Fn143120Object {
    u8 pad0[8];
    Fn143120Entry *entries;
} Fn143120Object;

typedef enum Fn1431B8Index {
    FN1431B8_INVALID = -1
} Fn1431B8Index;

typedef struct Fn1431B8Object {
    u8 pad0[4];
    u16 flags;
    u16 index;
    u8 pad8[0xD8];
    u16 value0;
    u16 value1;
    u16 value2;
} Fn1431B8Object;

struct fn_1_4322C_Arg0 {
    u16 unk_0;
    u16 unk_2;
    u16 unk_4;
    u16 unk_6;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
};

typedef struct Fn1433A4Object {
    u16 value0;
    u16 value1;
    u16 value2;
    u16 value3;
    f32 value4;
    f32 value5;
    f32 value6;
} Fn1433A4Object;

typedef struct Fn1433E0Entry {
    u8 pad0[4];
    u16 flags;
    u16 parent;
    u8 pad8[0xC];
    f32 value14;
    MotVec3 offset18;
    f32 value24;
    u8 pad28[0x60];
    u8 mtx[0x30];
    MotVec3 scale;
    MotVec3 offsetC4;
    u8 padD0[0x94];
    MotQuat quat;
    MotVec3 value174;
    MotVec3 value180;
} Fn1433E0Entry;

typedef struct Fn1433E0Object {
    u16 count;
    u16 flags;
    u8 pad4[4];
    Fn1433E0Entry *entries;
    MotVec3 scale;
    MotVec3 offset;
    u8 pad24[4];
    f32 frame;
    f32 duration;
    MotVec3 prev;
} Fn1433E0Object;

typedef struct Fn143E08Entry {
    u8 pad0[4];
    u16 flags;
    u16 parent;
    MotVec3 pos;
    u8 pad14[0x14];
    u8 rot28[0x30];
    u8 rot58[0x30];
    u8 mtx[0x30];
    MotVec3 scale;
    MotVec3 offsetC4;
} Fn143E08Entry;

typedef struct Fn143E08Obj {
    u16 count;
    u16 flags;
    u8 pad4[4];
    u8 *entries;
} Fn143E08Obj;

struct fn_1_442D8_Arg1 {
    u8 pad_0[0xD4];
    u16 unk_D4[36];
    MotKey *unk_11C[1];
};

typedef struct TmpMtx {
    u8 data[56];
} TmpMtx;

/* one 0x18C-byte entry of the object's table at +0x8 */
typedef struct Node44A74 {
    u8 pad_0[4];
    u16 unk_4;
    u16 unk_6;
    u8 pad_8[0xC];
    f32 unk_14;
    u8 pad_18[0x70];
    f32 unk_88[3][4];
    u8 pad_B8[0x18C - 0xB8];
} Node44A74;

typedef struct Obj44A74 {
    u8 pad_0[8];
    Node44A74 *unk_8;
} Obj44A74;

void fn_1_4270C(void *arg0, struct fn_1_4270C_Arg1 *arg1, u32 arg2);
void fn_1_4300C(void *arg);
s32 fn_1_431B8(void *base_, void *object_);
void fn_1_4322C(struct fn_1_4322C_Arg0 *arg0);
void fn_1_43264(MotTrackState *arg0, f32 arg1);
void fn_1_433A4(Fn1433A4Object *dst, Fn1433A4Object *src);
void fn_1_433E0(void *arg);
void fn_1_438AC(Fn142E74Object *arg0, Fn142E74Entry *arg1, s32 arg2);
void fn_1_43E08(Fn143E08Obj *object, Fn143E08Entry *entry, u16 frameA, u16 frameB, f32 value);
s32 fn_1_442D8(void *arg0_, void *arg1_, u16 arg2, f32 arg3, s32 arg4);
void fn_1_44884(MotVec3 *dir);
void fn_1_449A8(void *vector);
void fn_1_44A74(void *object_, void *entry_);

#define MTXA ((f32 *)(LC_BASE + 0x0))

/* squared length of a vector */
static inline f32 mot_vec_sq_len(const MotVec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

/* WARNING: compiler-diff device, not original code: opt_propagation off (about 25 instructions of fn_1_4247C
 * differ without it). What the pragma stands for, measured with GC/1.3.2:
 * - The cursor advances at the top of the loop. MWCC folds `p += constant` into the reads that follow it (here
 *   into one `p += 48`) unless the value of the advance is itself used. With `quat = p += 4; quat2 = p += 0x10;`
 *   and no pragma, only the last three instructions of the loop still differ.
 * - The end of the loop. Retail adds 1 to the padded length in a register of its own and then adds that to p
 *   (addi, add). Inside one expression the code generator keeps `x + 1` as register plus offset and adds the 1
 *   last (add, addi), whatever the grouping in the source. So the original had the sum in a variable of its own
 *   that the optimizer did not forward into `p += ...`; a local with one use is always forwarded, and no form
 *   that stops this without the pragma was found. The 3 and the 1 are also not folded into 4, so they were not
 *   in one expression.
 * - Reader forms were measured too (no second caller exists: nothing else in the file advances a byte cursor, so none
 *   of them can be justified as a shared helper). `p += 4` as a plain statement folds whatever the form; a macro or an
 *   inline taking `u8 **` that returns the advanced cursor (`quat = SKIP(p, 4); quat2 = SKIP(p, 0x10);`) closes the
 *   top of the loop (6 lines left, the same as the plain `quat = p += 4`); a take-and-return-old reader, a call
 *   argument `from_quat(p += 4)`, a cursor kept in a struct (90 lines) and an integer cursor (50 lines) do not. The
 *   three-instruction tail does not change under any reader, macro, cast, `-~length` or type form.
 * - Compiler-log evidence (tools/capture/irolog.py; its GC 2.6 build gives this function's GC/1.3.2 bytes): the
 *   forward is IRO_ExpressionPropagation (`Found expression propagation`), and the code generator's combine
 *   (Operands.c) keeps `x + 1` as register plus offset, so the 1 is added last. The pass skips a definition
 *   whose value is used, a local that is not a register candidate, a second use, or a use in another basic block;
 *   each of those changes other code here. `-opt nopropagation` for the whole file changes fn_1_4270C,
 *   fn_1_42AD0, fn_1_42E74 and fn_1_442D8. */
#pragma opt_propagation off
static inline void fn_1_4247C_set(MotVec3 *v) {
    v->x = 1.0f;
    v->y = 1.0f;
    v->z = 1.0f;
}

void fn_1_4247C(Object4247C *object, u8 *entries, u8 *data) {
    MotVec3 *v;
    u32 offset;
    u8 *p;
    u32 i;
    u32 length;
    u32 adv;
    u32 next;
    u8 *quat;

    object->value4 = 1.0f;
    object->count = *(u16 *)data;
    object->entries = entries;
    object->valueC = 1.0f;
    object->value10 = 1.0f;
    object->value14 = 1.0f;
    object->value24 = 0;
    object->flags = 0x100;
    object->value28 = 0.0f;
    object->value2C = 0.0f;
    object->value18 = 0.0f;
    object->value1C = 0.0f;
    object->value20 = 0.0f;
    object->value30 = 0.0f;
    object->value34 = 0.0f;
    object->value38 = 0.0f;
    fn_1_4322C((struct fn_1_4322C_Arg0 *)object->value40);
    fn_1_4322C((struct fn_1_4322C_Arg0 *)object->value58);

    p = data + 4;
    i = 0;
    offset = 0;
    while (i < object->count) {
        *(u16 *)(object->entries + offset + 6) = *(u16 *)p;
        *(u16 *)(object->entries + offset + 4) = *(u16 *)(p + 2);
        p += 4;
        quat = p;
        p += 0x10;
        mathutil_mtxA_from_quat(quat);
        lbl_8006DB74(object->entries + offset + 0x28);
        quat = p;
        mathutil_mtxA_from_quat(quat);
        lbl_8006DB74(object->entries + offset + 0x58);
        *(f32 *)(object->entries + offset + 8) = *(f32 *)(p + 0x10);
        *(f32 *)(object->entries + offset + 0xC) = *(f32 *)(p + 0x14);
        *(f32 *)(object->entries + offset + 0x10) = *(f32 *)(p + 0x18);
        p += 0x1C;
        v = (MotVec3 *)(object->entries + offset + 8);
        *(f32 *)(object->entries + offset + 0x14) = lbl_8006D0B4(mot_vec_sq_len(v));
        *(MotVec3 *)(object->entries + offset + 0x18) = *(MotVec3 *)(object->entries + offset + 8);
        *(f32 *)(object->entries + offset + 0x24) = 1.0f;
        *(u8 **)(object->entries + offset) = p;
        *(u32 *)(object->entries + offset + 0xD0) = 0;
        fn_1_4247C_set((MotVec3 *)(object->entries + offset + 0xB8));
        lbl_8006D784(object->entries + offset + 0x88);
        length = strlen((char *)p);
        adv = length + (3 - (length & 3));
        next = adv + 1;
        p += next;
        offset += 0x18C;
        i++;
    }
}
#pragma opt_propagation reset

void fn_1_426AC(Fn1426ACObject *object, void *value) {
    u32 offset;
    s32 i;

    object->value = value;
    i = 0;
    offset = 0;
    for (; i < object->count; i++) {
        *(void **)(object->entries + 0xD0 + offset) = value;
        offset += 0x18C;
        value = (u8 *)value + 8;
    }
}

void fn_1_426E4(Fn1426E4Object *object, void *value) {
    object->value = value;
    fn_1_41328(value);
}

void fn_1_4270C(void *arg0, struct fn_1_4270C_Arg1 *arg1, u32 arg2) {
    u32 v26_2;
    u32 v2;
    s32 v4;
    u32 v5;
    s32 v6;
    u16 v7;
    u32 v8;
    s32 v9;
    s32 v10;
    u32 v11;
    u32 v12;
    u16 v13;
    u32 v15;
    s32 v16;
    s32 v17;
    u32 v18;
    u32 v19;
    u16 v20;
    u32 v22;
    s32 v23;
    s32 v24;
    u32 v26;
    u16 v27;
    u32 v32;
    u32 v33;

    v5 = *(u32 *)((((*(u32 *)((u8 *)arg0 + 36)) + 8) + (((arg2 & 0xFFFF) << 2))));
    *(f32 *)((u8 *)arg0 + 40) = 0.0f;
    *(f32 *)((u8 *)arg0 + 44) = 0.0f;
    *(u16 *)((u8 *)arg0 + 2) &= 778;
    *(f32 *)((u8 *)arg0 + 48) = 0.0f;
    *(f32 *)((u8 *)arg0 + 52) = 0.0f;
    *(f32 *)((u8 *)arg0 + 56) = 0.0f;
    if (0 != arg1) {
        if (*(u16 *)((u8 *)arg0 + 68) >= arg1->unk_4) {
            *(u16 *)((u8 *)arg0 + 68) = arg1->unk_4;
        } else {
            *(u16 *)((u8 *)arg0 + 68) = *(u16 *)((u8 *)v5);
        }
        *(u16 *)((u8 *)arg0 + 66) = arg1->unk_2;
        *(u16 *)((u8 *)arg0 + 70) = arg1->unk_6;
        *(u16 *)((u8 *)arg0 + 84) = 0;
    } else {
        *(u16 *)((u8 *)arg0 + 68) = *(u16 *)((u8 *)v5);
        *(u16 *)((u8 *)arg0 + 66) = 0;
        *(u16 *)((u8 *)arg0 + 70) = 0;
        *(u16 *)((u8 *)arg0 + 84) = 0;
    }
    *(u16 *)((u8 *)arg0 + 64) = 0;
    *(f32 *)((u8 *)arg0 + 80) = (f32)(u32)*(u16 *)((u8 *)v5);
    *(f32 *)((u8 *)arg0 + 76) = (f32)(u32)*(u16 *)((u8 *)arg0 + 66);
    v2 = *(u16 *)(v5 + 2);
    if (*(u16 *)arg0 < v2) {
        v2 = *(u16 *)arg0;
    }
    v6 = 0;
    v4 = 0;
    v5 += 4;
    while (v6 < v2) {
        v7 = *(u16 *)(v5);
        v9 = 0;
        v10 = 0;
        v11 = v7;
        v5 += 4;
        {
            u32 fzgx_loop_v8_2766;
            for (fzgx_loop_v8_2766 = 3; 0 != fzgx_loop_v8_2766; fzgx_loop_v8_2766--) {
                if (1 & v11) {
                    v12 = v5;
                    v12 = v12 + 4;
                    v13 = *(u16 *)(v5);
                    v5 += 2;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts0[v9] = v13;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].pointers0[v10] = v12;
                    v5 += ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts0[v9] << 4;
                    v5 += 2;
                } else {
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts0[v9] = 0;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].pointers0[v10] = 0;
                }
                v11 = 0x7FFF & (v11 >> 1);
                v10++;
                ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].cursors0[v9] = 0;
                v9++;
            }
            v8 = fzgx_loop_v8_2766;
        }
        v16 = 0;
        v17 = 0;
        v18 = v11;
        {
            u32 fzgx_loop_v15_3672;
            for (fzgx_loop_v15_3672 = 3; 0 != fzgx_loop_v15_3672; fzgx_loop_v15_3672--) {
                if (1 & v18) {
                    v19 = v5 + 4;
                    v20 = *(u16 *)(v5);
                    v5 += 2;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts1[v17] = v20;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].pointers1[v16] = v19;
                    v5 += ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts1[v17] << 4;
                    v5 += 2;
                } else {
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts1[v17] = 0;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].pointers1[v16] = 0;
                }
                v18 = 0x7FFF & (v18 >> 1);
                v16++;
                ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].cursors1[v17] = 0;
                v17++;
            }
            v15 = fzgx_loop_v15_3672;
        }
        v23 = 0;
        v24 = 0;
        {
            u32 fzgx_loop_v22_4540;
            for (fzgx_loop_v22_4540 = 3; fzgx_loop_v22_4540 != 0; fzgx_loop_v22_4540--) {
                if (v18 & 1) {
                    v26 = v5 + 4;
                    v27 = *(u16 *)(v5);
                    v5 += 2;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts2[v24] = v27;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].pointers2[v23] = v26;
                    v5 += ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts2[v24] << 4;
                    v5 += 2;
                } else {
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].counts2[v24] = 0;
                    ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].pointers2[v23] = 0;
                }
                v18 = (v18 >> 1) & 0x7FFF;
                v23++;
                ((Fn14270CEntry *)*(u32 *)((u8 *)arg0 + 8))[v6].cursors2[v24] = 0;
                v24++;
            }
            v22 = fzgx_loop_v22_4540;
        }
        v4 += 396;
        v6++;
    }
    v6 = 0;
    while ((u32)v6 < *(u16 *)arg0) {
        v26_2 = *(u32 *)((u8 *)arg0 + 8);
        v32 = v26_2;
        v33 = v32 + v6 * 396;
        if ((*(u16 *)((u8 *)v33 + 4) & 1) && *(u16 *)(v33 + 236) == 0 && *(u16 *)(v33 + 238) == 0 &&
            *(u16 *)(v33 + 240) == 0 && fn_1_431B8((void *)v32, (void *)v33)) {
            *(u16 *)((u8 *)v33 + 4) |= 256;
        }
        v6++;
    }
}

void fn_1_42AD0(Fn1_42AD0_Skel *skel, void *data, u32 arg2, u16 blend, u32 flags) {
    f32 progress;
    f32 length;
    f32 start;
    f32 new_length;
    s32 i;
    Fn1_42AD0_Bone *bone;
    s32 keep;
    u16 mode;

    if (blend == 0 || (skel->flags & 0x100)) {
        fn_1_4270C(skel, (struct fn_1_4270C_Arg1 *)data, arg2);
        return;
    }
    start = skel->anim.start;
    length = skel->anim.end - start;
    progress = (skel->anim.frame - start) / length;
    fn_1_433A4((Fn1433A4Object *)&skel->prev_anim, (Fn1433A4Object *)&skel->anim);
    keep = flags & 2;
    mode = flags;
    if (keep) {
        for (i = 0; i < skel->count; i++) {
            bone = &skel->bones[i];
            bone->rot[0].prev[0] = bone->rot[0].cur[0];
            bone->rot[1].prev[0] = bone->rot[1].cur[0];
            bone->rot[2].prev[0] = bone->rot[2].cur[0];
            bone->trans[0].prev[0] = bone->trans[0].cur[0];
            bone->trans[1].prev[0] = bone->trans[1].cur[0];
            bone->trans[2].prev[0] = bone->trans[2].cur[0];
            bone->rot2[0].prev[0] = bone->rot2[0].cur[0];
            bone->rot2[1].prev[0] = bone->rot2[1].cur[0];
            bone->rot2[2].prev[0] = bone->rot2[2].cur[0];
            bone->rot[0].prev[1] = bone->rot[0].cur[1];
            bone->rot[1].prev[1] = bone->rot[1].cur[1];
            bone->rot[2].prev[1] = bone->rot[2].cur[1];
            bone->trans[0].prev[1] = bone->trans[0].cur[1];
            bone->trans[1].prev[1] = bone->trans[1].cur[1];
            bone->trans[2].prev[1] = bone->trans[2].cur[1];
            bone->rot2[0].prev[1] = bone->rot2[0].cur[1];
            bone->rot2[1].prev[1] = bone->rot2[1].cur[1];
            bone->rot2[2].prev[1] = bone->rot2[2].cur[1];
            bone->rot[0].prev[2] = bone->rot[0].cur[2];
            bone->rot[1].prev[2] = bone->rot[1].cur[2];
            bone->rot[2].prev[2] = bone->rot[2].cur[2];
            bone->trans[0].prev[2] = bone->trans[0].cur[2];
            bone->trans[1].prev[2] = bone->trans[1].cur[2];
            bone->trans[2].prev[2] = bone->trans[2].cur[2];
            bone->rot2[0].prev[2] = bone->rot2[0].cur[2];
            bone->rot2[1].prev[2] = bone->rot2[1].cur[2];
            bone->rot2[2].prev[2] = bone->rot2[2].cur[2];
        }
    } else {
        for (i = 0; i < skel->count; i++) {
            bone = &skel->bones[i];
            lbl_8006DBAC(bone->mtx);
            fn_8006E5FC((u8 *)bone + 0x164);
            bone->prev_pos = bone->pos;
            bone->prev_scale = bone->scale;
        }
    }
    fn_1_4270C(skel, (struct fn_1_4270C_Arg1 *)data, arg2);
    new_length = (skel->anim.end - skel->anim.start);
    if (keep) {
        skel->flags |= 1;
        skel->prev_anim.speed *= length / new_length;
    }
    if (mode & 0x20) {
        skel->flags |= 0x400;
    }
    if (mode & 0x80) {
        skel->flags |= 0x800;
    }
    if (mode & 0x40) {
        skel->flags |= 0x200;
    }
    if (mode & 1) {
        f32 offset = new_length * progress;

        skel->anim.frame = skel->anim.start + offset;
    }
    if (mode & 4) {
        skel->flags |= 0x20;
    }
    if (mode & 8) {
        skel->flags |= 0x40;
    }
    if (mode & 0x10) {
        skel->flags |= 0x80;
    }
    skel->blend_frames = blend;
    skel->root.x = skel->bones->mtx[0][3];
    skel->root.y = skel->bones->mtx[1][3];
    skel->root.z = skel->bones->mtx[2][3];
}

void fn_1_42E74(Fn142E74Object *object) {
    s32 i;
    Fn142E74Entry *entry;

    lbl_8006DAEC();
    if (object->flags & 1) {
        for (i = 0; i < object->count; i++) {
            fn_1_438AC(object, (Fn142E74Entry *)((u8 *)object->entries + i * 0x18C), 1);
        }

        for (i = 0; i < object->count; i++) {
            entry = (Fn142E74Entry *)((u8 *)object->entries + i * 0x18C);
            lbl_8006DBAC((u8 *)entry + 0x88);
            fn_8006E5FC((u8 *)entry + 0x164);
            entry->value174 = entry->sourceB8;
            entry->value17C = entry->sourceC0;
            entry->value180 = entry->sourceC4;
            entry->value188 = entry->sourceCC;
        }
    }

    for (i = 0; i < object->count; i++) {
        fn_1_438AC(object, (Fn142E74Entry *)((u8 *)object->entries + i * 0x18C), 0);
    }
    object->value0 = *(f32 *)((u8 *)object->entries + 0x94);
    object->value1 = *(f32 *)((u8 *)object->entries + 0xA4);
    object->value2 = *(f32 *)((u8 *)object->entries + 0xB4);
    fn_1_433E0(object);
    lbl_8006DB30();
    if (!(object->flags & 0x10)) {
        fn_1_4300C(object);
    }
    if (object->flags40 & 2) {
        object->flags |= 4;
    } else {
        object->flags &= ~4;
    }
    object->flags &= ~0x100;
}

void fn_1_4300C(void *arg) {
    Fn14300CObject *object = (Fn14300CObject *)arg;
    fn_1_43264((MotTrackState *)((u8 *)object + 0x40), object->value);
    if (object->flags & 1) {
        fn_1_43264((MotTrackState *)((u8 *)object + 0x58), object->value);
    }
}

void fn_1_43058(Fn143058Object *object, u16 arg2, u16 arg3, f32 value) {
    u32 offset;
    s32 i;

    lbl_8006DAEC();
    i = 0;
    offset = 0;
    for (; i < object->count; i++) {
        fn_1_43E08((Fn143E08Obj *)object, (Fn143E08Entry *)(object->entries + offset), arg2, arg3, value);
        offset += 0x18C;
    }
    object->value0 = ((Fn143058Entry *)object->entries)->value0;
    object->value1 = ((Fn143058Entry *)object->entries)->value1;
    object->value2 = ((Fn143058Entry *)object->entries)->value2;
    fn_1_433E0(object);
    lbl_8006DB30();
    object->flags &= ~0x100;
}

void fn_1_43120(Fn143120Object *object, u32 index, f32 *vector) {
    Fn143120Entry *entry;
    f32 delta[3];

    entry = (Fn143120Entry *)((u8 *)object->entries + (index & 0xFFFF) * 0x18C);
    lbl_8006DAEC();
    delta[0] = vector[0] - entry->x;
    delta[1] = vector[1] - entry->y;
    delta[2] = vector[2] - entry->z;
    lbl_8006D668(delta);
    lbl_8006DBAC(entry->value0);
    fn_1_449A8(delta);
    lbl_8006DB74(entry->value0);
    lbl_8006DB30();
}

s32 fn_1_431B8(void *base_, void *object_) {
    Fn1431B8Object *base = (Fn1431B8Object *)base_;
    Fn1431B8Object *object = (Fn1431B8Object *)object_;
    Fn1431B8Object *entry;
    s32 count;

    entry = (Fn1431B8Object *)((u8 *)base + object->index * 0x18C);
    count = 0;
    while (!(entry->flags & 2)) {
        if (count == 2) {
            // The retail loop shares one exit for both termination checks.
            goto done;
        }
        if (entry->index == FN1431B8_INVALID) {
            // The retail loop shares one exit for both termination checks.
            goto done;
        }
        count++;
        if (entry->value0 != 0 || entry->value1 != 0 || entry->value2 != 0) {
            return 1;
        }
        entry = (Fn1431B8Object *)((u8 *)base + entry->index * 0x18C);
    }
done:
    return 0;
}

void fn_1_4322C(struct fn_1_4322C_Arg0 *arg0) {
    u16 zero;

    zero = 0;
    arg0->unk_0 = zero;
    arg0->unk_8 = 1.0f;
    arg0->unk_C = 0.0f;
    arg0->unk_10 = 0.0f;
    arg0->unk_2 = zero;
    arg0->unk_4 = zero;
    arg0->unk_6 = zero;
}

void fn_1_43264(MotTrackState *arg0, f32 arg1) {
    f32 restart;
    f32 start;
    f32 end;
    f32 step;

    if (arg0->flags & 2) {
        return;
    }
    step = arg1 * arg0->speed;
    start = arg0->start;
    end = arg0->end;
    arg0->flags &= ~4;
    if ((arg0->position += step) > end) {
        if (arg0->flags & 1) {
            arg0->position = end;
            arg0->flags |= 2;
        } else {
            restart = arg0->restart;
            arg0->start = restart;
            arg0->position -= end + step - restart;
            arg0->count++;
            arg0->flags |= 4;
        }
    } else if (arg0->position < start) {
        if (arg0->flags & 1) {
            arg0->position = start;
            arg0->flags |= 2;
        } else {
            arg0->position += end - step - start;
            arg0->start = arg0->restart;
            arg0->count++;
            arg0->flags |= 4;
        }
    }
}

void fn_1_433A4(Fn1433A4Object *dst, Fn1433A4Object *src) {
    dst->value0 = src->value0;
    dst->value5 = src->value5;
    dst->value6 = src->value6;
    dst->value4 = src->value4;
    dst->value1 = src->value1;
    dst->value3 = src->value3;
    dst->value2 = src->value2;
}

static inline void mtxA_clear_translation(void) {
    f32 *m = MTXA;
    mathutil_mtxA_set_translate_at(m, 0.0f, 0.0f, 0.0f);
}

void fn_1_433E0(void *arg) {
    Fn1433E0Object *object = (Fn1433E0Object *)arg;
    f32 *mtxA;
    Fn1433E0Entry *entry;
    Fn1433E0Entry *entries;
    s32 i;
    Fn1433E0Entry *parent;
    f32 t;
    MotVec3 tmp;
    u8 mtx[0x30];
    MotVec3 vec;
    MotQuat q1;
    MotQuat q0;
    f32 base;
    f32 z;
    f32 y;
    f32 x;

    if (object->frame < object->duration) {
        t = object->frame / object->duration;
        if (object->flags & 0xC00) {
            t = lbl_8006D188((182.044449f * (90.0f * t)));
            if (object->flags & 0x800) {
                t = t * t;
            }
        }
        object->frame += 1.0f;
    } else {
        t = 1.0f;
        object->frame = 0.0f;
        object->duration = 0.0f;
        object->flags &= ~1;
    }

    entries = object->entries;
    entry = entries;
    for (i = 0; i < object->count; i++) {
        parent = NULL;
        if (i == 0) {
            vec.x = object->offset.x * object->scale.x;
            vec.y = object->offset.y * object->scale.y;
            vec.z = object->offset.z * object->scale.z;
            if (!(object->flags & 0x20)) {
                base = object->prev.x;
                vec.x = base + t * (vec.x - base);
            }
            if (!(object->flags & 0x40)) {
                base = object->prev.y;
                vec.y = base + t * (vec.y - base);
            }
            if (!(object->flags & 0x80)) {
                base = object->prev.z;
                vec.z = base + t * (vec.z - base);
            }
        } else {
            if (entry->parent == 0xFFFF) {
                lbl_8006D758();
            } else {
                parent = (Fn1433E0Entry *)((u8 *)entries + entry->parent * 0x18C);
                lbl_8006DBAC(parent->mtx);
            }
            if (entry->flags & 0x11) {
                base = entry->value14 * object->scale.x;
                vec.y = 0.0f;
                vec.x = base;
                vec.z = 0.0f;
                if (object->flags & 8) {
                    vec.x = base * entry->value24;
                }
            } else {
                if (object->flags & 8) {
                    tmp = entry->offset18;
                } else {
                    tmp = entry->offsetC4;
                }
                vec = tmp;
                if (t < 1.0f && (entry->flags & 0x40)) {
                    base = entry->value180.x * (entry->value174.x / entry->scale.x);
                    vec.x = base + t * (vec.x - base);
                    base = entry->value180.y * (entry->value174.y / entry->scale.y);
                    vec.y = base + t * (vec.y - base);
                    base = entry->value180.z * (entry->value174.z / entry->scale.z);
                    vec.z = base + t * (vec.z - base);
                }
            }
            lbl_8006E1B0(&vec, &vec);
        }

        entry->scale.x = entry->scale.x * object->scale.x;
        entry->scale.y = entry->scale.y * object->scale.y;
        entry->scale.z = entry->scale.z * object->scale.z;

        if (t < 1.0f) {
            if ((object->flags & 0x200) && parent != NULL && entry->parent != 0) {
                mathutil_mtxA_from_quat(&entry->quat);
                lbl_8006DB74(mtx);
                mathutil_mtxA_from_quat(&parent->quat);
                lbl_8006DD7C();
                lbl_8006DFC4(mtx);
                fn_8006E5FC(&q0);
                lbl_8006DBAC(parent->mtx);
                mtxA_clear_translation();
                lbl_8006DD7C();
                lbl_8006DFC4(entry->mtx);
                mtxA_clear_translation();
                fn_8006E5FC(&q1);
                fn_8006E8DC(&q1);
                fn_8006E8DC(&q0);
                fn_8006EB4C(&q1, &q0, &q1, t);
                fn_8006E8DC(&q1);
                mathutil_mtxA_from_quat(&q1);
                lbl_8006DB74(mtx);
                lbl_8006DBAC(parent->mtx);
                mtxA_clear_translation();
                lbl_8006DFC4(mtx);
            } else {
                lbl_8006DBAC(entry->mtx);
                fn_8006E5FC(&q1);
                fn_8006EB4C(&q1, &entry->quat, &q1, t);
                mathutil_mtxA_from_quat(&q1);
            }
        } else {
            lbl_8006DBAC(entry->mtx);
        }

        x = vec.x;
        y = vec.y;
        z = vec.z;
        mtxA = MTXA;
        mathutil_mtxA_set_translate_at(mtxA, z, y, x);
        lbl_8006E15C(entry->scale.x, entry->scale.y, entry->scale.z);
        lbl_8006DB74(entry->mtx);
        entry++;
    }
}

/* REVIEW NOTE: the vec_set_xyz call is inferred. F-Zero AX (disc GFZJ8P Rev C, main.dol, 80088dc4) sets this vector too, but x, y and z
 * share one constant, so its code fits plain stores as well. With plain stores 13 rows differ here: the register of
 * the zero. */
void fn_1_438AC(Fn142E74Object *arg0, Fn142E74Entry *arg1, s32 arg2) {
    u32 v1;
    u16 v2;
    void *v3;
    Fn142E74Entry *v5 = arg1;
    u8 *v6;
    MotVec3 scale;
    MotVec3 rot;
    MotVec3 loc_8;
    {
        f32 v0;
        if (arg2 != 0) {
            v0 = *(f32 *)((u8 *)arg0 + 100);
            v1 = 3;
        } else {
            v1 = 0;
            v0 = *(f32 *)((u8 *)arg0 + 76);
        }
        v2 = *(u16 *)((u8 *)arg1 + 6);
        if (v2 == 65535) {
            lbl_8006D758();
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
        } else if ((*(u16 *)((u8 *)arg1 + 4) & 4) != 0) {
            lbl_8006D7B0();
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
        } else {
            v3 = (u8 *)arg0->entries + v2 * 396;
            lbl_8006DBAC((u8 *)v3 + 136);
            scale = *(MotVec3 *)((u8 *)v3 + 184);
        }
        if ((arg0->flags & 2) != 0) {
            v6 = *(u8 **)((u8 *)arg1 + 208);
            if ((v6[0] & 64) == 0) {
                v5 = (Fn142E74Entry *)((u8 *)arg0->entries + *(u16 *)(v6 + 4) * 396);
            }
        }
        if ((*(u16 *)((u8 *)arg1 + 4) & 1) != 0) {
            lbl_8006E1B0((MotVec3 *)((u8 *)arg1 + 8), &loc_8);
            fn_1_442D8(&loc_8, v5, (u16)(v1 + 12), v0, arg2);
            if ((arg0->flags & 2) != 0) {
                if ((**(u8 **)((u8 *)arg1 + 208) & 1) != 0) loc_8.x = -loc_8.x;
                if ((**(u8 **)((u8 *)arg1 + 208) & 2) != 0) loc_8.y = -loc_8.y;
                if ((**(u8 **)((u8 *)arg1 + 208) & 4) != 0) loc_8.z = -loc_8.z;
            }
        } else {
            loc_8 = *(MotVec3 *)((u8 *)arg1 + 8);
            fn_1_442D8(&loc_8, v5, (u16)(v1 + 12), v0, arg2);
            if ((arg0->flags & 2) != 0) {
                if ((**(u8 **)((u8 *)arg1 + 208) & 1) != 0) loc_8.x = -loc_8.x;
                if ((**(u8 **)((u8 *)arg1 + 208) & 2) != 0) loc_8.y = -loc_8.y;
                if ((**(u8 **)((u8 *)arg1 + 208) & 4) != 0) loc_8.z = -loc_8.z;
            }
            lbl_8006E1B0(&loc_8, &loc_8);
        }
        mathutil_mtxA_set_translate_at(MTXA, loc_8.z, loc_8.y, loc_8.x);
        psvec_set(&((struct { u8 pad[196]; MotVec3 v; } *)arg1)->v, MTXA[11], MTXA[7], MTXA[3]);
        vec_set_xyz(&rot, 0.0f, 0.0f, 0.0f);
        lbl_8006DFC4((u8 *)arg1 + 40);
        if ((arg0->flags & 2) != 0) {
            mathutil_mtxA_rotate_z((182.044449f * ((s8)(*(u8 **)((u8 *)arg1 + 208))[3] * 45)));
            mathutil_mtxA_rotate_y((182.044449f * ((s8)(*(u8 **)((u8 *)arg1 + 208))[2] * 45)));
            mathutil_mtxA_rotate_x((182.044449f * ((s8)(*(u8 **)((u8 *)arg1 + 208))[1] * 45)));
        }
        if ((*(u16 *)((u8 *)arg1 + 4) & 1) != 0) {
            lbl_8006DB74((u8 *)arg1 + 136);
            fn_1_44A74(arg0, arg1);
        }
        if (fn_1_442D8(&rot, v5, (u16)(v1 + 6), v0, arg2)) {
            if ((arg0->flags & 2) != 0) {
                if ((**(u8 **)((u8 *)arg1 + 208) & 8) != 0) rot.x = -rot.x;
                if ((**(u8 **)((u8 *)arg1 + 208) & 16) != 0) rot.y = -rot.y;
                if ((**(u8 **)((u8 *)arg1 + 208) & 32) != 0) rot.z = -rot.z;
            }
            mathutil_mtxA_rotate_z((182.044449f * rot.z));
            mathutil_mtxA_rotate_y((182.044449f * rot.y));
            mathutil_mtxA_rotate_x((182.044449f * rot.x));
        } else if ((*(u16 *)((u8 *)arg1 + 4) & 4) == 0) {
            lbl_8006DFC4((u8 *)arg1 + 88);
        }
        *(f32 *)((u8 *)arg1 + 184) = 1.0f;
        *(f32 *)((u8 *)arg1 + 188) = 1.0f;
        *(f32 *)((u8 *)arg1 + 192) = 1.0f;
        fn_1_442D8((u8 *)arg1 + 184, v5, (u16)v1, v0, arg2);
        ((struct { u8 pad[184]; f32 x, y, z; } *)arg1)->x *= scale.x;
        *(f32 *)((u8 *)arg1 + 188) *= scale.y;
        *(f32 *)((u8 *)arg1 + 192) *= scale.z;
        lbl_8006DB74((u8 *)arg1 + 136);
        if ((*(u16 *)((u8 *)arg1 + 4) & 1) == 0) {
            v2 = *(u16 *)((u8 *)arg1 + 6);
            if (v2 != 65535) {
                lbl_8006DBAC((u8 *)arg0->entries + v2 * 396 + 136);
                fn_8006E250((MotVec3 *)((u8 *)arg1 + 196), (MotVec3 *)((u8 *)arg1 + 196));
            }
        }
    }
}

/* REVIEW NOTE: the vec_set_xyz calls are inferred. F-Zero AX (disc GFZJ8P Rev C, main.dol, 80088934) sets these vectors too, but x, y
 * and z share one constant, so its code fits plain stores as well. With the members stored directly 8 rows differ; a
 * setter written in C fits here as well. */
void fn_1_43E08(Fn143E08Obj *object, Fn143E08Entry *entry, u16 frameA, u16 frameB, f32 value) {
    MotVec3 scale;
    MotVec3 rot;
    MotVec3 unit;
    MotVec3 pos;
    MotVec3 start;
    u16 parent;

    parent = entry->parent;
    if (parent == 0xFFFF) {
        lbl_8006D758();
        vec_set_xyz(&scale, 1.0f, 1.0f, 1.0f);
    } else if (entry->flags & 4) {
        lbl_8006D7B0();
        vec_set_xyz(&scale, 1.0f, 1.0f, 1.0f);
    } else {
        Fn143E08Entry *parentEntry = (Fn143E08Entry *)(object->entries + parent * 0x18C);
        lbl_8006DBAC(parentEntry->mtx);
        scale = parentEntry->scale;
    }

    if (entry->flags & 1) {
        lbl_8006E1B0(&entry->pos, &pos);
        start = pos;
        fn_1_442D8(&start, entry, 12, frameA, 0);
        fn_1_442D8(&pos, entry, 12, frameB, 0);
        lbl_8006D5A4(&start, &pos, &pos, value);
    } else {
        pos = entry->pos;
        start = pos;
        fn_1_442D8(&start, entry, 12, frameA, 0);
        fn_1_442D8(&pos, entry, 12, frameB, 0);
        lbl_8006D5A4(&start, &pos, &pos, value);
        lbl_8006E1B0(&pos, &pos);
    }

    mathutil_mtxA_set_translate_at(MTXA, pos.z, pos.y, pos.x);
    psvec_set(&entry->offsetC4, MTXA[11], MTXA[7], MTXA[3]);

    lbl_8006DFC4(entry->rot28);
    if (fn_1_442D8(&rot, entry, 6, frameB, 0)) {
        fn_1_442D8(&start, entry, 6, frameA, 0);
        lbl_8006D5A4(&start, &rot, &rot, value);
        if (object->flags & 2) {
            rot.x = -rot.x;
            rot.y = -rot.y;
        }
        mathutil_mtxA_rotate_z((182.044449f * rot.z));
        mathutil_mtxA_rotate_y((182.044449f * rot.y));
        mathutil_mtxA_rotate_x((182.044449f * rot.x));
    } else {
        lbl_8006DFC4(entry->rot58);
    }

    vec_set_xyz(&unit, 1.0f, 1.0f, 1.0f);
    vec_set_xyz(&entry->scale, 1.0f, 1.0f, 1.0f);
    fn_1_442D8(&unit, entry, 0, frameA, 0);
    fn_1_442D8(&entry->scale, entry, 0, frameB, 0);
    lbl_8006D5A4(&unit, &entry->scale, &entry->scale, value);
    entry->scale.x *= scale.x;
    entry->scale.y *= scale.y;
    entry->scale.z *= scale.z;

    if (entry->flags & 1) {
        fn_1_44A74(object, entry);
    } else {
        lbl_8006DB74(entry->mtx);
        if (entry->parent != 0xFFFF) {
            lbl_8006DBAC(((Fn143E08Entry *)(object->entries + entry->parent * 0x18C))->mtx);
            fn_8006E250(&entry->offsetC4, &entry->offsetC4);
        }
    }
}

/* Evaluate a keyframe track: linear (mode 1) or Hermite (mode 0) between the bracketing keys. */
#define EVAL_TRACK(idx, dst)                                                                        \
    {                                                                                               \
        s32 i;                                                                                      \
        u32 count = arg1->unk_D4[idx];                                                              \
        if (count != 0) {                                                                           \
            MotKey *keys = arg1->unk_11C[idx];                                                      \
            MotKey *key;                                                                            \
            u32 start;                                                                              \
            f32 c, b, a, value, duration, t, t3, t2, three, two, negprod;                           \
            if (arg3 < keys[0].frame) {                                                             \
                value = keys[0].value;                                                              \
            } else if (arg3 >= keys[count - 1].frame) {                                             \
                value = keys[count - 1].value;                                                      \
            } else {                                                                                \
                key = keys;                                                                         \
                i = 0;                                                                              \
                while (arg3 >= key[1].frame) {                                                      \
                    key++;                                                                          \
                    i++;                                                                            \
                }                                                                                   \
                keys += i;                                                                          \
                key = keys;                                                                         \
                start = key[0].frame;                                                               \
                duration = (key[1].frame - (s32)start);                                             \
                t = (arg3 - start) / duration;                                                      \
                value = key[0].value;                                                               \
                a = key[1].value;                                                                   \
                b = key[0].tanOut;                                                                  \
                c = key[1].tanIn;                                                                   \
                switch (key[0].flags & 3) {                                                         \
                case 1:                                                                             \
                    value = value + t * (a - value);                                                \
                    break;                                                                          \
                case 0:                                                                             \
                    t2 = t * t;                                                                     \
                    t3 = t2 * t;                                                                    \
                    three = 3.0f * t2;                                                              \
                    two = 2.0f * t3;                                                                \
                    negprod = -2.0f * t3;                                                           \
                    value = value * (1.0f + (two - three)) +                                        \
                            a * (negprod + three);                                                  \
                    value = value + (0.0333333351f * duration) *                                    \
                                        (b * (t + (t3 - 2.0f * t2)) + c * (t3 - t2));               \
                    break;                                                                          \
                }                                                                                   \
            }                                                                                       \
            dst = value;                                                                            \
            result = 1;                                                                             \
        }                                                                                           \
    }

s32 fn_1_442D8(void *arg0_, void *arg1_, u16 arg2, f32 arg3, s32 arg4) {
    MotVec3 *arg0 = (MotVec3 *)arg0_;
    struct fn_1_442D8_Arg1 *arg1 = (struct fn_1_442D8_Arg1 *)arg1_;
    s32 result = 0;
    (void)arg4;

    EVAL_TRACK(arg2, arg0->x)
    EVAL_TRACK((u16)(arg2 + 1), arg0->y)
    EVAL_TRACK((u16)(arg2 + 2), arg0->z)
    return result;
}

void fn_1_44884(MotVec3 *dir) {
    MotVec3 side;
    MotVec3 up;
    MotVec3 *pu = &up;

    pu->x = lbl_801A6D00[2];
    pu->y = lbl_801A6D00[6];
    pu->z = lbl_801A6D00[10];
    mathutil_vec_cross_prod(pu, dir, &side);
    lbl_8006D668(&side);
    mathutil_vec_cross_prod(dir, &side, pu);
    lbl_801A6D00[0] = dir->x;
    lbl_801A6D00[4] = dir->y;
    lbl_801A6D00[8] = dir->z;
    lbl_801A6D00[1] = side.x;
    lbl_801A6D00[5] = side.y;
    lbl_801A6D00[9] = side.z;
    lbl_801A6D00[2] = pu->x;
    lbl_801A6D00[6] = pu->y;
    lbl_801A6D00[10] = pu->z;
}

void fn_1_449A8(void *vector) {
    MotVec3 src;
    MotVec3 v;
    MotQuat q;
    TmpMtx m;
    MotQuat *p;

    p = (MotQuat *)lbl_801A6D00;
    src.x = p[0].x;
    src.y = p[1].x;
    src.z = p[2].x;

    lbl_8006DB74(&m);

    psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
        mathutilData->mtxA[0][3]);

    fn_8006E978(&q, &src, vector);
    mathutil_mtxA_from_quat(&q);
    lbl_8006DFC4(&m);

    mathutilData->mtxA[0][3] = v.x;
    mathutilData->mtxA[1][3] = v.y;
    mathutilData->mtxA[2][3] = v.z;
}

/* fn_1_44884, which MWCC inlines here */
static inline void fn_1_44884_inlined(MotVec3 *dir) {
    MotVec3 side;
    MotVec3 up;
    MotVec3 *pu = &up;

    pu->x = lbl_801A6D00[2];
    pu->y = lbl_801A6D00[6];
    pu->z = lbl_801A6D00[10];
    mathutil_vec_cross_prod(pu, dir, &side);
    lbl_8006D668(&side);
    mathutil_vec_cross_prod(dir, &side, pu);
    lbl_801A6D00[0] = dir->x;
    lbl_801A6D00[4] = dir->y;
    lbl_801A6D00[8] = dir->z;
    lbl_801A6D00[1] = side.x;
    lbl_801A6D00[5] = side.y;
    lbl_801A6D00[9] = side.z;
    lbl_801A6D00[2] = pu->x;
    lbl_801A6D00[6] = pu->y;
    lbl_801A6D00[10] = pu->z;
}

/* retail translates mtxA in place (each fmadds result in its LC column register) */
void fn_1_44A74(void *object_, void *entry_) {
    Obj44A74 *object = (Obj44A74 *)object_;
    Node44A74 *entry = (Node44A74 *)entry_;
    Node44A74 *chain[3];
    MotVec3 v;
    MotVec3 w;
    MotVec3 p;
    MotVec3 *pp = &p;
    Node44A74 *nodes;
    Node44A74 *node;
    Node44A74 *root;
    s32 n;
    f32 len;
    f32 a;
    f32 b;
    f32 x;
    f32 h;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 bb;
    f32 s;

    nodes = object->unk_8;
    n = 0;
    if (entry->unk_4 & 0x100) {
        return;
    }
    for (node = &nodes[entry->unk_6]; !(node->unk_4 & 2); node = &nodes[node->unk_6]) {
        if (n == 2 || node->unk_6 == -1) {
            break;
        }
        chain[n++] = node;
    }
    if (n == 0 || (n == 1 && chain[0]->unk_14 > 1.1920929e-07f)) {
        chain[n++] = node;
    }
    lbl_8006DBAC(node->unk_88);
    v.x = dx = entry->unk_88[0][3] - lbl_801A6D00[3];
    v.y = dy = entry->unk_88[1][3] - lbl_801A6D00[7];
    v.z = dz = entry->unk_88[2][3] - lbl_801A6D00[11];
    len = lbl_8006D0B4(mathutil_sum_of_sq_3(dx, dy, dz));
    lbl_8006D668(&v);
    fn_1_44884_inlined(&v);
    if (n > 1) {
        a = chain[0]->unk_14;
        b = entry->unk_14;
        bb = b * b;
        x = ((a * a) - bb + len * len) / (2.0f * len);
        if (a > x) {
            h = lbl_8006D0B4((a * a) - x * x);
        } else {
            x = a;
            h = 0.0f;
        }
        if (!(chain[0]->unk_4 & 8)) {
            h = -h;
        }
        lbl_8006E1F0(&w, x, h, 0.0f);
        root = chain[1];
        pp->x = root->unk_88[0][3] + w.x;
        pp->y = root->unk_88[1][3] + w.y;
        pp->z = root->unk_88[2][3] + w.z;
        lbl_8006D668(&w);
        fn_1_44884_inlined(&w);
        lbl_8006DB74(root->unk_88);
        w.x = entry->unk_88[0][3] - p.x;
        w.y = entry->unk_88[1][3] - p.y;
        w.z = entry->unk_88[2][3] - p.z;
        lbl_8006D668(&w);
        fn_1_44884_inlined(&w);
        mathutil_mtxA_set_translate(pp);
        lbl_8006DB74(chain[0]->unk_88);
    } else {
        lbl_8006DB74(chain[0]->unk_88);
    }
    s = entry->unk_14;
    mathutil_mtxA_translate_x(s);
    if (entry->unk_4 & 4) {
        lbl_8006D7B0();
    }
    lbl_8006DB74(entry->unk_88);
}
