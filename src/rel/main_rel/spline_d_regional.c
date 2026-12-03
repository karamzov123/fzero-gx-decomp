/* Previously matched Japan/PAL units of spline_d.c (formerly the back of spline_c.c), retained until that TU matches those releases as one unit. */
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

/* fzgx:begin fn_1_F7B2C */
void fn_1_F7B2C(void) {
    s16 i;

    for (i = 0; i < 0x29; i++) {
        if (fn_1_8D5F0(i) & (1u << 31)) {
            fn_1_F7CAC(i);
        }
    }
}
/* fzgx:end fn_1_F7B2C */

/* fzgx:begin fn_1_F7B80 */
s16 fn_1_F7B80(void) {
    s16 i;
    s16 count;

    count = 0;
    for (i = 0; i < 0x29; i++) {
        if (fn_1_F7BE4(i) != 0) {
            count++;
        }
    }
    return count;
}
/* fzgx:end fn_1_F7B80 */

/* fzgx:begin fn_1_F7BE4 */
s32 fn_1_F7BE4(s16 arg0) {
    u64 t0;
    u64 flags;
    s32 v1;
    t0 = 1ULL << arg0;
    flags = lbl_1_bss_7F0C0.unk_0;
    if ((flags & t0) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    return v1;
}
/* fzgx:end fn_1_F7BE4 */

/* fzgx:begin fn_1_F7C48 */
extern u64 __shl2i(u32, u32, s32);

s16 fn_1_F7C48(s16 arg) {
    u64 mask = (u64)1 << arg;
    u64 bits = lbl_1_bss_7F0C0.unk_48;
    s16 ret;

    if (bits & mask) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
/* fzgx:end fn_1_F7C48 */

/* fzgx:begin fn_1_F7CAC */
extern u64 __shl2i(u32, u32, s32);

void fn_1_F7CAC(s16 value) {
    u64 mask = (u64)1 << value;

    lbl_1_bss_7F0C0.unk_0 |= mask;
    lbl_1_bss_7F0C0.unk_48 &= ~mask;
}
/* fzgx:end fn_1_F7CAC */

/* fzgx:begin fn_1_F7D18 */
void fn_1_F7D18(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (!(fn_1_8D5F0(i) & 0x10000000)) {
            fn_1_F7F48(i);
        }
    }
}
/* fzgx:end fn_1_F7D18 */

/* fzgx:begin fn_1_F7D6C */
void fn_1_F7D6C(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (fn_1_8D5F0(i) & 0x10000000) {
            fn_1_F7F48(i);
        }
    }
}
/* fzgx:end fn_1_F7D6C */

/* fzgx:begin fn_1_F7DC0 */
enum {
    SIGN_BIT = (u32)1 << 31
};

void fn_1_F7DC0(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (!(fn_1_14D6D8(i) & SIGN_BIT) &&
            !(fn_1_14D6D8(i) & 0x10000000)) {
            fn_1_F83F0(i);
        }
    }
}
/* fzgx:end fn_1_F7DC0 */

/* fzgx:begin fn_1_F7E24 */
void fn_1_F7E24(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & ((u32)1 << 31)) {
            if (!(fn_1_14D6D8(i) & 0x10000000)) {
                fn_1_F83F0(i);
            }
        }
    }
}
/* fzgx:end fn_1_F7E24 */

/* fzgx:begin fn_1_F7E88 */
void fn_1_F7E88(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (fn_1_8D5F0(i) & 0x20000000) {
            fn_1_F7F48(i);
        }
    }
}
/* fzgx:end fn_1_F7E88 */

/* fzgx:begin fn_1_F7EDC */
s32 fn_1_F7EDC(s16 value) {
    u64 result;
    u64 mask;

    result = (u64)1 << value;
    mask = lbl_1_bss_7F0C0.unk_0 | lbl_1_bss_7F0C0.unk_18;
    return (mask & result) != 0;
}
/* fzgx:end fn_1_F7EDC */

/* fzgx:begin fn_1_F7F48 */
extern int fn_1_8D5F0(s16 value);

void fn_1_F7F48(s16 value) {
    Obj_1_bss_7F0C0 *p;
    u64 mask;
    u64 bit;
    /* WARNING: compiler-diff device, not original code: one-field flag; a plain s32 changes 337 disassembly lines */
    struct { s32 value; } cond;

    bit = (u64)1 << value;
    p = (Obj_1_bss_7F0C0 *)&lbl_1_bss_7F0C0;
    mask = p->unk_0 | p->unk_18;
    cond.value = 0;
    if (mask & bit) {
        cond.value = 1;
    }
    if (((0) == cond.value)) {
        if ((fn_1_8D5F0(value) & 0x20000000) == 0) {
            lbl_1_bss_7F0C0.unk_48 |= bit;
        }
    }
    p->unk_18 |= bit;
}
/* fzgx:end fn_1_F7F48 */

/* fzgx:begin fn_1_F8030 */
// Clears the spline state counters.
void fn_1_F8030(void) {
    lbl_1_bss_7F0C0.unk_48 = 0;
}
/* fzgx:end fn_1_F8030 */

/* fzgx:begin fn_1_F8048 */
void fn_1_F8048(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & 0x40000000) {
            fn_1_F8214(i);
        }
    }
}
/* fzgx:end fn_1_F8048 */

/* fzgx:begin fn_1_F809C */
s32 fn_1_F809C(s32 value) {
    s16 index;
    u64 mask;
    s32 result;

    index = value;
    if (index > 63) {
        index = value - 64;
        mask = (u64)1 << index;
        if (lbl_1_bss_7F0C0.unk_10 & mask) {
            return 1;
        }
        result = 0;
    } else {
        mask = (u64)1 << index;
        if (lbl_1_bss_7F0C0.unk_8 & mask) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}
/* fzgx:end fn_1_F809C */

/* fzgx:begin fn_1_F8158 */
s32 fn_1_F8158(s32 value) {
    u64 mask;
    if ((s16)value > 63) {
        mask = __shl2i(0, 1, (s16)(value - 64));
        return (lbl_1_bss_7F0C0.unk_58 & mask) ? 1 : 0;
    }
    mask = __shl2i(0, 1, (s16)value);
    return (lbl_1_bss_7F0C0.unk_50 & mask) ? 1 : 0;
}
/* fzgx:end fn_1_F8158 */

/* fzgx:begin fn_1_F8214 */
void fn_1_F8214(s16 value) {
    u64 mask;
    if (value > 63) {
        mask = 1ULL << (s16)(value - 64);
        lbl_1_bss_7F0C0.unk_10 |= mask;
        lbl_1_bss_7F0C0.unk_58 &= ~mask;
    } else {
        mask = 1ULL << value;
        lbl_1_bss_7F0C0.unk_8 |= mask;
        lbl_1_bss_7F0C0.unk_50 &= ~mask;
    }
}
/* fzgx:end fn_1_F8214 */

/* fzgx:begin fn_1_F82E0 */
void fn_1_F82E0(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & 0x20000000) {
            fn_1_F83F0(i);
        }
    }
}
/* fzgx:end fn_1_F82E0 */

/* fzgx:begin fn_1_F8334 */
int fn_1_F8334(s16 value) {
    u64 mask;

    if (value > 0x3f) {
        mask = 1ULL << (s16)(value - 0x40);
        return (lbl_1_bss_7F0C0.unk_28 & mask) != 0 ? 1 : 0;
    }

    mask = 1ULL << value;
    return (lbl_1_bss_7F0C0.unk_20 & mask) != 0 ? 1 : 0;
}
/* fzgx:end fn_1_F8334 */

/* fzgx:begin fn_1_F83F0 */
extern int fn_1_14D6D8(s16);

static inline int test_bits(u64 bits) {
    if (bits != 0) {
        return 1;
    }
    return 0;
}

void fn_1_F83F0(s16 arg0) {
    int v5 = 0;
    int v0;
    u64 mask;

    if (arg0 > 63) {
        mask = 1ULL << (s16)(arg0 - 64);
        v0 = test_bits(lbl_1_bss_7F0C0.unk_28 & mask);
    } else {
        mask = 1ULL << arg0;
        v0 = test_bits(lbl_1_bss_7F0C0.unk_20 & mask);
    }
    if (v0 == 0) {
        if ((fn_1_14D6D8(arg0) & 0x20000000) == 0) {
            v5 = 1;
        }
    }
    if (arg0 > 63) {
        mask = 1ULL << (s16)(arg0 - 64);
        lbl_1_bss_7F0C0.unk_28 |= mask;
        if (v5 == 1) {
            lbl_1_bss_7F0C0.unk_58 |= mask;
        }
    } else {
        mask = 1ULL << arg0;
        lbl_1_bss_7F0C0.unk_20 |= mask;
        if (v5 == 1) {
            lbl_1_bss_7F0C0.unk_50 |= mask;
        }
    }
}
/* fzgx:end fn_1_F83F0 */

/* fzgx:begin fn_1_F8580 */
void fn_1_F8580(void) {
    lbl_1_bss_7F0C0.unk_58 = 0;
    lbl_1_bss_7F0C0.unk_50 = 0;
}
/* fzgx:end fn_1_F8580 */

/* fzgx:begin fn_1_F85A0 */
extern u32 OSGetTick(void);
extern u32 lbl_801A63C0;

static inline s32 next_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
    return (lbl_801A63C0 >> 16) & 0x7fff;
}

/* as a helper the shuffle body is large enough that MWCC unrolls its 100 passes by 2, as retail does */
static inline s32 rand_index(void) {
    return next_rand() % 32;
}

/* Encodes the block into dst: a key made from the time base is stored at +0x60 with its 32 bits in a shuffled
 * order, and every other byte is XORed with the generator seeded from it. fn_1_F8918 reverses it. */
void fn_1_F85A0(Obj_1_bss_7F0C0 *save, u8 *dst) {
    u8 order[32];
    u8 *src;
    u8 *hdr;
    u8 *out;
    u32 tick;
    u32 key;
    u32 i;
    u32 tmp;  /* u32, not u8: a u8 swaps tmp's and a's registers */
    u8 a;
    u8 b;

    tick = OSGetTick();
    key = (tick >> 14) + (tick << 18);
    lbl_801A63C0 = key ^ 0xcae87fb5;
    for (i = 0; i < 32; i++) {
        order[i] = i;
    }
    for (i = 0; i < 100; i++) {
        a = rand_index();
        b = rand_index();
        tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    /* tick is reused for the shuffled key: a fresh local takes a saved register that retail gives key */
    tick = 0;
    for (i = 0; i < 32; i++) {
        tick += ((key & (1 << order[i])) >> order[i]) << i;
    }
    src = (u8 *)save;
    hdr = src + 0x60;
    *(u32 *)hdr = tick;
    lbl_801A63C0 = tick ^ 0xcae87fb5;
    out = dst;
    for (i = 0; i < 0x5360; i++) {
        if (src < hdr || hdr + 4 <= src) {
            *out = *src ^ (next_rand() % 255 + 1);
        } else {
            *out = *src;
        }
        src++;
        out++;
    }
}
/* fzgx:end fn_1_F85A0 */

/* fzgx:begin fn_1_F8918 */
extern u32 lbl_801A63C0;

void fn_1_F8918(u8 *src, u8 *dst) {
    u8 *hdr = src + 0x60;
    u32 seed = *(u32 *)hdr ^ 0xcae87fb5;
    s32 value;
    u32 i;

    lbl_801A63C0 = seed;
    for (i = 0; i < 0x5360; i++) {
        if (src < hdr || hdr + 4 <= src) {
            seed = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
            lbl_801A63C0 = seed;
            value = (seed >> 16) & 0x7fff;
            *dst = *src ^ (value % 255 + 1);
        } else {
            *dst = *src;
        }
        src++;
        dst++;
    }
}
/* fzgx:end fn_1_F8918 */

/* fzgx:begin fn_1_F89C0 */
void fn_1_F89C0(void) {
    fn_1_F8A04();
    fn_1_F8A90();
}
/* fzgx:end fn_1_F89C0 */

/* fzgx:begin fn_1_F89E4 */
// Returns the selected bit from the rolling flag mask.
u32 fn_1_F89E4(u8 value) {
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4672], (value + 1) & 0x1f, 31, 31);
}
/* fzgx:end fn_1_F89E4 */

/* fzgx:begin fn_1_F8A04 */
// Clears the spline object's reset flag.
void fn_1_F8A04(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4672] = 0;
}
/* fzgx:end fn_1_F8A04 */

/* fzgx:begin fn_1_F8A18 */
void fn_1_F8A18(void) {
    fn_1_F8A7C();
}
/* fzgx:end fn_1_F8A18 */

/* fzgx:begin fn_1_F8A38 */
// Tests the spline flag selected by the low byte of the input.
u32 fn_1_F8A38(u32 value) {
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4673], ((value & 0xff) + 1) & 0x1f, 31, 31);
}
/* fzgx:end fn_1_F8A38 */

/* fzgx:begin fn_1_F8A58 */
// Sets the spline flag selected by the low byte of the input.
void fn_1_F8A58(u32 value) {
    ((u32 *)&lbl_1_bss_7F0C0)[4673] |= 0x80000000u >> (value & 0xff);
}
/* fzgx:end fn_1_F8A58 */

/* fzgx:begin fn_1_F8A7C */
// Clears the spline object's state field.
void fn_1_F8A7C(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4673] = 0;
}
/* fzgx:end fn_1_F8A7C */

/* fzgx:begin fn_1_F8A90 */
void fn_1_F8A90(void) {
    u32 i;

    for (i = 0; (i & 0xff) < 6; i++) {
        fn_1_F8AFC(i);
    }
}
/* fzgx:end fn_1_F8A90 */

/* fzgx:begin fn_1_F8AD4 */
// Sets the spline state bit selected by the caller.
void fn_1_F8AD4(u32 value) {
    u32* state_word = (u32*)((u8*)&lbl_1_bss_7F0C0 + 0x4900);

    *state_word |= 0x80000000u >> ((value & 0xff) + 0x10);
}
/* fzgx:end fn_1_F8AD4 */

/* fzgx:begin fn_1_F8AFC */
struct fn_1_F8AFC_lbl_1_bss_7F0C0 {
    u8 pad_0[0x4900];
    u32 unk_4900;
};


void fn_1_F8AFC(u32 arg0) {
    u32 v0;
    v0 = ((struct fn_1_F8AFC_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4900;
    ((struct fn_1_F8AFC_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4900 = (v0 & ~((u32)0x80000000 >> ((arg0 & 0xFF) + 16)));
}
/* fzgx:end fn_1_F8AFC */

/* fzgx:begin fn_1_F8B24 */
void fn_1_F8B24(void) {
    fn_1_F8B64();
    fn_1_F8BA8();
    fn_1_F8B7C();
    fn_1_F8BD4();
}
/* fzgx:end fn_1_F8B24 */

/* fzgx:begin fn_1_F8B50 */
// Mark the spline state as initialized.
void fn_1_F8B50(void) {
    *(u32 *)((u8 *)&lbl_1_bss_7F0C0 + 0x4910) = 1;
}
/* fzgx:end fn_1_F8B50 */

/* fzgx:begin fn_1_F8B64 */
// Clear the spline state counters.
void fn_1_F8B64(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4676] = 0;
    ((u32 *)&lbl_1_bss_7F0C0)[4677] = 0;
}
/* fzgx:end fn_1_F8B64 */

/* fzgx:begin fn_1_F8B7C */
void fn_1_F8B7C(void) {
    fn_1_F8C28(0x80000000u);
    fn_1_F8C28(0x40000000u);
}
/* fzgx:end fn_1_F8B7C */

/* fzgx:begin fn_1_F8BA8 */
void fn_1_F8BA8(void) {
    fn_1_F8CCC(0x80000000u);
    fn_1_F8CCC(0x40000000u);
}
/* fzgx:end fn_1_F8BA8 */

/* fzgx:begin fn_1_F8BD4 */
void fn_1_F8BD4(void) {
    fn_1_F8CA0(0);
    fn_1_F8CA0(1);
}
/* fzgx:end fn_1_F8BD4 */

/* fzgx:begin fn_1_F8C00 */
// Sets the bit corresponding to the spline index.
void fn_1_F8C00(s32 value) {
    value *= 2;
    (&lbl_1_bss_7F0C0.unk_104)[4676 - 65] |= (((u32)1 << 31) >> (31 - value));
}
/* fzgx:end fn_1_F8C00 */

/* fzgx:begin fn_1_F8C28 */
// Clears the bit corresponding to the spline index.
void fn_1_F8C28(s32 value) {
    value *= 2;
    (&lbl_1_bss_7F0C0.unk_104)[4676 - 65] &= ~(((u32)1 << 31) >> (31 - value));
}
/* fzgx:end fn_1_F8C28 */

/* fzgx:begin fn_1_F8C50 */
struct fn_1_F8C50_lbl_1_bss_7F0C0 {
    u8 pad_0[0x4910];
    u32 unk_4910;
};


u8 fn_1_F8C50(s32 arg0) {
    u32 shift = 32 - (arg0 * 2);
    u32 value = ((struct fn_1_F8C50_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4910;
    shift &= 31;
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(value, shift, 31, 31);
}
/* fzgx:end fn_1_F8C50 */

/* fzgx:begin fn_1_F8C74 */
// Sets the bit corresponding to the supplied spline index.
void fn_1_F8C74(s32 value) {
    value *= 2;
    *((u32*)((u8*)&lbl_1_bss_7F0C0 + 0x4910)) |= (((u32)1 << 31) >> (31 - (value + 1)));
}
/* fzgx:end fn_1_F8C74 */

/* fzgx:begin fn_1_F8CA0 */
// Clears the bit corresponding to the spline index.
void fn_1_F8CA0(s32 value) {
    value *= 2;
    ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~(((u32)1 << 31) >> (31 - (value + 1)));
}
/* fzgx:end fn_1_F8CA0 */

/* fzgx:begin fn_1_F8CCC */
// Clears the bit selected by value from the spline state mask.
void fn_1_F8CCC(s32 value) {
    ((u32 *)&lbl_1_bss_7F0C0)[4677] &= ~(((u32)1 << 31) >> (31 - value));
}
/* fzgx:end fn_1_F8CCC */

/* fzgx:begin fn_1_F8CF0 */
struct Spline_Bss_4914 {
    u8 pad[0x4914];
    u32 val;
};

u8 fn_1_F8CF0(s32 shift) {
    u32 val = ((struct Spline_Bss_4914 *)&lbl_1_bss_7F0C0)->val;
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(val, (32 - shift) & 0x1F, 31, 31);
}
/* fzgx:end fn_1_F8CF0 */

/* fzgx:begin fn_1_F8D10 */
// Clamps the spline counter to its maximum permitted value.
u32 fn_1_F8D10(void) {
    u32 value = 99999;

    if (((u32 *)&lbl_1_bss_7F0C0)[4670] > value) {
        ((u32 *)&lbl_1_bss_7F0C0)[4670] = value;
    }
    return ((u32 *)&lbl_1_bss_7F0C0)[4670];
}
/* fzgx:end fn_1_F8D10 */

/* fzgx:begin fn_1_F8D38 */
// Clamps the spline limit and stores it in the shared spline state.
void fn_1_F8D38(u32 value) {
    if (value > 0x1869F) {
        value = 0x1869F;
    }
    ((u32 *)&lbl_1_bss_7F0C0)[4670] = value;
}
/* fzgx:end fn_1_F8D38 */

/* fzgx:begin fn_1_F8D5C */
typedef struct { s16 unk_0, unk_2, unk_4, unk_6, unk_8; } fn_1_F9028_Element;
typedef struct { fn_1_F9028_Element elements[44]; } fn_1_F9028_Table;

extern const fn_1_F9028_Table lbl_1_rodata_6E38;
extern void fn_80008BA8(void *, const void *, u32);

void fn_1_F8D5C(s16 index, fn_1_F9028_Element *dst) {
    fn_1_F9028_Table loc_8;

    loc_8 = lbl_1_rodata_6E38;
    fn_80008BA8(dst, &loc_8.elements[index], 10);
}
/* fzgx:end fn_1_F8D5C */

/* fzgx:begin fn_1_F8DC4 */
struct Table {
    u32 values[4][6];
};

void fn_1_F8DC4(s16 index0, s16 index1, void *arg0) {
    struct Table table;

    table = lbl_1_rodata_6FF0;
    strcpy(arg0, table.values[index0][index1]);
}
/* fzgx:end fn_1_F8DC4 */

/* fzgx:begin fn_1_F8E30 */
typedef struct {
    const char *entries[44][6];
} StringTable;

extern const StringTable lbl_1_rodata_7050;
extern const char *lbl_1_data_2AB54[22];
extern const char *lbl_1_data_2AA24[22];
extern const char *lbl_1_data_2BD54[111][6];

extern char *sprintf(char *buffer, const char *format, ...);

char *fn_1_F8E30(s16 index, s16 category, char *buffer) {
    StringTable table_a = lbl_1_rodata_7050;
    fn_1_F9028_Table table_b = lbl_1_rodata_6E38;
    s16 result[5];
    int idx = index;

    fn_80008BA8(result, &table_b.elements[idx], 10);

    switch (result[1]) {
    case 3:
        switch (category) {
        case 5:
            sprintf(buffer, table_a.entries[idx][category],
                    lbl_1_data_2AB54[result[3]]);
            break;
        default:
            sprintf(buffer, table_a.entries[idx][category],
                    lbl_1_data_2AA24[result[3]]);
            break;
        }
        break;
    case 1:
        sprintf(buffer, table_a.entries[idx][category],
                lbl_1_data_2BD54[result[3]][category]);
        break;
    case 2:
        sprintf(buffer, table_a.entries[idx][category],
                lbl_1_data_2BD54[result[4]][category]);
        break;
    default:
        strcpy(buffer, (u32)(table_a.entries[idx][category]));
        break;
    }
    return buffer;
}
/* fzgx:end fn_1_F8E30 */

/* fzgx:begin fn_1_F9028 */
extern s32 fn_1_F9CA0(s32, u8);
extern s32 fn_1_F21B8(s16);

static inline s16 fn_1_F9028_find_element_by_unk2(s16 unk_2, s16 nth) {
    fn_1_F9028_Element elem;
    s16 i;
    s16 count;

    i = 0;
    count = 0;
    for (; i < 44; i++) {
        fn_1_F8D5C(i, &elem);
        if (elem.unk_2 == unk_2) {
            if (count == nth) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

static inline s16 fn_1_F9028_get_element_index_in_unk2_group(s16 index) {
    fn_1_F9028_Element elem;
    s16 i;

    fn_1_F8D5C(index, &elem);
    for (i = 0; ; i++) {
        if (fn_1_F9028_find_element_by_unk2(elem.unk_2, i) == index) {
            return i;
        }
    }
}

static inline s32 check_case2(s16 arg) {
    return fn_1_F21B8(arg) != 0;
}

s32 fn_1_F9028(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9CA0(0, group_idx);
        break;
    case 1:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4672], ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = check_case2(elem.unk_8);
        break;
    case 3:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4677], (32 - group_idx) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
/* fzgx:end fn_1_F9028 */

/* fzgx:begin fn_1_F9244 */
extern s32 fn_1_F9D44(u8 index);
extern s32 ghost_test_record_flag0(s16 value);



s32 fn_1_F9244(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9D44(group_idx) ? 1 : 0;
        break;
    case 1:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4673], ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = ghost_test_record_flag0(elem.unk_8) ? 1 : 0;
        break;
    case 3:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4676], (32 - group_idx * 2) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
/* fzgx:end fn_1_F9244 */

/* fzgx:begin fn_1_F946C */
extern void fn_1_F9CD0(s32 arg0, u8 arg1);
extern void ghost_set_record_flag2(s16 value);




void fn_1_F946C(s16 arg0) {
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        fn_1_F9CD0(0, group_idx);
        break;
    case 1:
        ((u32 *)&lbl_1_bss_7F0C0)[4672] |= 0x80000000 >> (u8)group_idx;
        break;
    case 2:
        ghost_set_record_flag2(elem.unk_8);
        break;
    case 3:
        ((u32 *)&lbl_1_bss_7F0C0)[4677] |= 0x80000000 >> (31 - group_idx);
        break;
    }
}
/* fzgx:end fn_1_F946C */

/* fzgx:begin fn_1_F965C */
extern s32 fn_1_F9DC4(u8 index);
extern s32 fn_1_F210C(s16 value);



s32 fn_1_F965C(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9DC4(group_idx) ? 1 : 0;
        break;
    case 1:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4672], ((u8)group_idx + 0x11) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = !fn_1_F210C(elem.unk_8);
        break;
    case 3:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4676], (32 - (group_idx * 2 + 1)) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
/* fzgx:end fn_1_F965C */

/* fzgx:begin fn_1_F9888 */
extern void fn_1_F9E10(u8 index);
extern void ghost_set_record_flag1(s16 value);




void fn_1_F9888(s16 arg0) {
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        fn_1_F9E10(group_idx);
        break;
    case 1:
        {
            u32 mask = 0x80000000 >> ((u8)group_idx + 16);
            ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~mask;
        }
        break;
    case 2:
        ghost_set_record_flag1(elem.unk_8);
        break;
    case 3:
        {
            u32 mask = 0x80000000 >> (31 - (group_idx * 2 + 1));
            ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~mask;
        }
        break;
    }
}
/* fzgx:end fn_1_F9888 */

/* fzgx:begin fn_1_F9A80 */
extern void fn_1_F9E38(void);



void fn_1_F9A80(void) {
    s16 i;

    fn_1_F9E38();
    for (i = 0; i < 2; i++) {
        ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~(0x80000000 >> (31 - (i * 2 + 1)));
    }
    for (i = 0; i < 6; i++) {
        ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~(0x80000000 >> (i + 16));
    }
    /* retail stores the word a seventh time with no new bit cleared */
    ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~0xFC00;

    for (i = 0; i < 44; i++) {
        fn_1_F9028_Element elem;
        s16 group_idx;

        fn_1_F8D5C(i, &elem);
        group_idx = fn_1_F9028_get_element_index_in_unk2_group(i);
        switch (elem.unk_2) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            if (ghost_test_record_flag0(elem.unk_8)) {
                ghost_set_record_flag1(elem.unk_8);
            }
            break;
        case 3:
            break;
        }
    }
}
/* fzgx:end fn_1_F9A80 */

/* fzgx:begin fn_1_F9C6C */
void fn_1_F9C6C(void) {
    fn_1_F9D04(0);
    fn_1_F9D04(1);
    fn_1_F9D04(2);
}
/* fzgx:end fn_1_F9C6C */

/* fzgx:begin fn_1_F9CA0 noprologue */
#include "types.h"
extern void fn_1_F5D94(void *);

extern struct fn_1_F9CA0_lbl_1_bss_7F0C0 lbl_1_bss_7F0C0;

struct fn_1_F9CA0_lbl_1_bss_7F0C0_60_E48 {
    u8 pad_0[0x4];
    u16 unk_4;
    u8 pad_6[0x2A];
};
struct fn_1_F9CA0_lbl_1_bss_7F0C0 {
    u8 pad_0[0x60];
    struct fn_1_F9CA0_lbl_1_bss_7F0C0_60_E48 unk_60[1];
};

u32 fn_1_F9CA0(u32 arg0, u32 arg1) {
    return (lbl_1_bss_7F0C0.unk_60[(arg0 & 0xFF)].unk_4 & ((0x10000 + -32768) >> (arg1 & 0xFF)));
}
/* fzgx:end fn_1_F9CA0 */

/* fzgx:begin fn_1_F9CD0 */
// Sets the requested flag in an indexed spline record.
void fn_1_F9CD0(u8 index, u8 shift) {
    u16 *flags = &lbl_1_bss_7F0C0.unk_64;
    flags[index * 0x18] |= 0x8000 >> shift;
}
/* fzgx:end fn_1_F9CD0 */

/* fzgx:begin fn_1_F9D04 */
// Clear the selected spline entry's status field.
void fn_1_F9D04(u8 index) {
    (&lbl_1_bss_7F0C0.unk_64)[index * 0x18] = 0;
}
/* fzgx:end fn_1_F9D04 */

/* fzgx:begin fn_1_F9D24 */
void fn_1_F9D24(void) {
    fn_1_F9D90();
}
/* fzgx:end fn_1_F9D24 */

/* fzgx:begin fn_1_F9D44 */
// Tests the requested spline flag.
u32 fn_1_F9D44(u32 arg) {
    return lbl_1_bss_7F0C0.unk_68 & (0x8000 >> (arg & 0xff));
}
/* fzgx:end fn_1_F9D44 */

/* fzgx:begin fn_1_F9D68 */
void fn_1_F9D68(u32 arg) {
    lbl_1_bss_7F0C0.unk_68 |= 0x8000 >> (arg & 0xff);
}
/* fzgx:end fn_1_F9D68 */

/* fzgx:begin fn_1_F9D90 */
// Clear the spline object's active flags.
void fn_1_F9D90(void) {
    lbl_1_bss_7F0C0.unk_68 = 0;
}
/* fzgx:end fn_1_F9D90 */

/* fzgx:begin fn_1_F9DA4 */
void fn_1_F9DA4(void) {
    fn_1_F9E38();
}
/* fzgx:end fn_1_F9DA4 */

/* fzgx:begin fn_1_F9DC4 */
// Return the bit selected by the low byte of the requested flag index.
u32 fn_1_F9DC4(u32 arg) {
    return lbl_1_bss_7F0C0.unk_6A & (0x8000 >> (arg & 0xff));
}
/* fzgx:end fn_1_F9DC4 */

/* fzgx:begin fn_1_F9DE8 */
void fn_1_F9DE8(u32 param) {
    lbl_1_bss_7F0C0.unk_6A |= 0x8000 >> (param & 0xFF);
}
/* fzgx:end fn_1_F9DE8 */

/* fzgx:begin fn_1_F9E10 */
// Clear the bit selected by the low byte of the shift amount.
void fn_1_F9E10(u32 param) {
    lbl_1_bss_7F0C0.unk_6A &= ~(0x8000 >> (param & 0xFF));
}
/* fzgx:end fn_1_F9E10 */

/* fzgx:begin fn_1_F9E38 */
// Clear the spline object's status field.
void fn_1_F9E38(void) {
    lbl_1_bss_7F0C0.unk_6A = 0;
}
/* fzgx:end fn_1_F9E38 */

/* fzgx:begin fn_1_F9E4C */
void fn_1_F9E4C(void) {
    fn_1_F9EE4(0);
    fn_1_F9EE4(1);
    fn_1_F9EE4(2);
}
/* fzgx:end fn_1_F9E4C */

/* fzgx:begin fn_1_F9E80 noprologue */
#include "types.h"
extern void fn_1_F5D94(void *);

extern struct fn_1_F9E80_lbl_1_bss_7F0C0 lbl_1_bss_7F0C0;

struct fn_1_F9E80_lbl_1_bss_7F0C0_60_E48 {
    u8 pad_0[0x6];
    u16 unk_6;
    u8 pad_8[0x28];
};
struct fn_1_F9E80_lbl_1_bss_7F0C0 {
    u8 pad_0[0x60];
    struct fn_1_F9E80_lbl_1_bss_7F0C0_60_E48 unk_60[1];
};

u32 fn_1_F9E80(u32 arg0, u32 arg1) {
    return (lbl_1_bss_7F0C0.unk_60[(arg0 & 0xFF)].unk_6 & ((0x10000 + -32768) >> (arg1 & 0xFF)));
}
/* fzgx:end fn_1_F9E80 */

/* fzgx:begin fn_1_F9EB0 noprologue */
#include "types.h"
extern void fn_1_F5D94(void *);

extern struct fn_1_F9EB0_lbl_1_bss_7F0C0 lbl_1_bss_7F0C0;

struct fn_1_F9EB0_lbl_1_bss_7F0C0_60_E48 {
    u8 pad_0[0x6];
    u16 unk_6;
    u8 pad_8[0x28];
};
struct fn_1_F9EB0_lbl_1_bss_7F0C0 {
    u8 pad_0[0x60];
    struct fn_1_F9EB0_lbl_1_bss_7F0C0_60_E48 unk_60[1];
};

u32 fn_1_F9EB0(u32 arg0, u32 arg1) {
    u32 v0;
    v0 = (0x10000 + -32768);
    lbl_1_bss_7F0C0.unk_60[(arg0 & 0xFF)].unk_6 = (lbl_1_bss_7F0C0.unk_60[(arg0 & 0xFF)].unk_6 | ((s32)v0 >> (arg1 & 0xFF)));
    return v0;
}
/* fzgx:end fn_1_F9EB0 */

/* fzgx:begin fn_1_F9EE4 */
// Reset one spline slot and clear its working buffer.
void fn_1_F9EE4(s32 arg0) {
    *(u16 *)((u8 *)&lbl_1_bss_7F0C0 + ((arg0 & 0xFF) * 0x30) + 0x66) = 0;
    fn_80008BEC((u8 *)&lbl_1_bss_7F0C0 + ((arg0 & 0xFF) * 0x30) + 0x6C, 0, 0x28);
}
/* fzgx:end fn_1_F9EE4 */

/* fzgx:begin fn_1_F9F2C noprologue */
#include "types.h"
extern void fn_1_F5D94(void *);

extern u8 lbl_1_bss_7F0C0[];

void fn_1_F9F2C(u8 a, u8 b, u8 c, u8 d) {
    s32 index;

    if (a >= 0x29) {
        return;
    }
    if (b >= 4) {
        return;
    }
    if (c >= 5) {
        return;
    }
    if (d >= 5) {
        return;
    }

    index = b * 20 + a * 100 + c * 4 + d;
    lbl_1_bss_7F0C0[0x4956 + index / 8] |= 1 << (index % 8);
}
/* fzgx:end fn_1_F9F2C */

/* fzgx:begin fn_1_F9FB4 */
void fn_1_F9FB4(void) {
    u32 ptr = lbl_1_bss_84420;

    if ((*(u8 *)(ptr + 0x1) & 1) == 0) {
        *(u8 *)(ptr + 0x1) |= 2;
    }

    ptr = lbl_1_bss_84420;
    *(u8 *)(ptr + 0x1) |= 1;
}
/* fzgx:end fn_1_F9FB4 */

/* fzgx:begin fn_1_F9FEC */
// Returns the low flag bit stored in the spline state.
u32 fn_1_F9FEC(void) {
    u32 ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 0x1)) & 1;
}
/* fzgx:end fn_1_F9FEC */

/* fzgx:begin fn_1_FA004 */
// Reads the second status byte and returns its bit-mask value.
u32 fn_1_FA004(void) {
    u32 ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 0x1)) & 2;
}
/* fzgx:end fn_1_FA004 */

/* fzgx:begin fn_1_FA01C */
struct fn_1_FA01C_lbl_1_bss_84420 {
    u32 unk_0;
};

u32 fn_1_FA01C(void) {
    u32 v0;
    v0 = ((struct fn_1_FA01C_lbl_1_bss_84420 *)&lbl_1_bss_84420)->unk_0;
    *(u8 *)((u8 *)v0 + 1) = (*(u8 *)((u8 *)v0 + 1) & 0xFFFFFFFD);
    return v0;
}
/* fzgx:end fn_1_FA01C */

/* fzgx:begin fn_1_FA038 */
void fn_1_FA038(void) {
    u32 ptr = lbl_1_bss_84420;

    if ((*(u8 *)(ptr + 2) & 1) == 0) {
        *(u8 *)(ptr + 2) |= 2;
    }

    ptr = lbl_1_bss_84420;
    *(u8 *)(ptr + 2) |= 1;
}
/* fzgx:end fn_1_FA038 */

/* fzgx:begin fn_1_FA070 */
u32 fn_1_FA070(void) {
    u32 ptr = lbl_1_bss_84420;
    // Test the object's low flag bit.
    return (*(u8 *)(ptr + 2)) & 1;
}
/* fzgx:end fn_1_FA070 */

/* fzgx:begin fn_1_FA088 */
u32 fn_1_FA088(void) {
    u32 ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 2)) & 2;
}
/* fzgx:end fn_1_FA088 */

/* fzgx:begin fn_1_FA0A0 */
struct fn_1_FA0A0_lbl_1_bss_84420 {
    u32 unk_0;
};

u32 fn_1_FA0A0(void) {
    u32 v0;
    v0 = ((struct fn_1_FA0A0_lbl_1_bss_84420 *)&lbl_1_bss_84420)->unk_0;
    *(u8 *)((u8 *)v0 + 2) = (*(u8 *)((u8 *)v0 + 2) & 0xFFFFFFFD);
    return v0;
}
/* fzgx:end fn_1_FA0A0 */

/* fzgx:begin fn_1_FA0BC */
typedef struct {
    u8 pad_0[0x4900];
    u32 flags;
} SplineGlobalState;


u32 fn_1_FA0BC(s32 mode) {
    if (mode == 1) {
        u32 flags = ((SplineGlobalState *)&lbl_1_bss_7F0C0)->flags;
        s16 i;

        for (i = 1; i < 6; i++) {
            /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
            if (PPC_RLWNM(flags, ((((u8)i) + 1) & 0x1f), 31, 31) == 0) {
                return 0;
            }
        }
        return 1;
    } else {
        u32 flags = ((SplineGlobalState *)&lbl_1_bss_7F0C0)->flags;
        s16 i;

        for (i = 0; i < 6; i++) {
            /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
            if (PPC_RLWNM(flags, ((((u8)i) + 1) & 0x1f), 31, 31) != 0) {
                return 1;
            }
        }
        return 0;
    }
}
/* fzgx:end fn_1_FA0BC */

/* fzgx:begin fn_1_FA154 */
void fn_1_FA154(u32 byte_index, u32 bit_index) {
    u32 index;
    u32 ptr;
    u32 bit;
    u32 addr;
    index = byte_index & 0xff;
    ptr = lbl_1_bss_84420;
    bit = bit_index & 0xff;
    addr = ptr;
    addr = addr + index;
    *(u8 *)(3 + addr) |= 1 << bit;
}
/* fzgx:end fn_1_FA154 */

/* fzgx:begin fn_1_FA180 */
u32 fn_1_FA180(u8 arg0, u8 arg1) {
    u8 *ptr = (u8 *)lbl_1_bss_84420;
    u32 bit = 1 << arg1;
    u32 val = (ptr + arg0)[3];
    return val & bit;
}
/* fzgx:end fn_1_FA180 */

/* fzgx:begin fn_1_FA1A8 noprologue */
#include "types.h"
extern void fn_1_F5D94(void *);

extern u32 fn_1_FA69C(u32);

u32 fn_1_FA1A8(u32 arg0) {
    u32 t0;
    t0 = fn_1_FA69C((s16)arg0);
    return (((-t0) | t0) >> 31);
}
/* fzgx:end fn_1_FA1A8 */
