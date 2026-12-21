#include "types.h"
#include "ppc_intrinsics.h"
#include "game/scene_models.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ptclput.h"
#include "psvec.h"
#include "dolphin/hw_regs.h"

extern Obj_1_bss_6EA88 lbl_1_bss_6EA88;



Obj_1_bss_6EA88 lbl_1_bss_6EA88 __attribute__((aligned(8)));

#include "mathutil_data.h"
extern void bg_draw_quad_nostate(void *);
extern void bg_draw_sprite_nostate(void *);
extern void lbl_8006D7B0(void);
extern void lbl_8006D848(f32);
extern u16 lbl_1_bss_6EA94;
extern u32 lbl_1_bss_6EA90;

/* fzgx:begin ptclput_init */
struct fn_1_9F7DC_lbl_1_bss_6EA88 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};
void ptclput_init(void) {
    struct fn_1_9F7DC_lbl_1_bss_6EA88 *p_lbl_1_bss_6EA88;
    p_lbl_1_bss_6EA88 = (struct fn_1_9F7DC_lbl_1_bss_6EA88 *)&lbl_1_bss_6EA88;

    p_lbl_1_bss_6EA88->unk_0 =
        (u32)fn_1_45D0(__OSCurrHeap, 0x4000, "ptclput.c", 0x4c1);
    p_lbl_1_bss_6EA88->unk_4 =
        (u32)fn_1_45D0(__OSCurrHeap, 0x4000, "ptclput.c", 0x4c2);
    p_lbl_1_bss_6EA88->unk_8 =
        (u32)fn_1_45D0(__OSCurrHeap, 0x1800, "ptclput.c", 0x4c3);
}
/* fzgx:end ptclput_init */

/* fzgx:begin ptclput_free */
struct fn_1_9F870_lbl_1_bss_6EA88 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

void ptclput_free(void) {
    struct fn_1_9F870_lbl_1_bss_6EA88 *p_lbl_1_bss_6EA88;
    p_lbl_1_bss_6EA88 = (struct fn_1_9F870_lbl_1_bss_6EA88 *)&lbl_1_bss_6EA88;
    fn_1_46B4(__OSCurrHeap, (void *)p_lbl_1_bss_6EA88->unk_0, "ptclput.c", 1226);
    fn_1_46B4(__OSCurrHeap, (void *)p_lbl_1_bss_6EA88->unk_4, "ptclput.c", 1227);
    fn_1_46B4(__OSCurrHeap, (void *)p_lbl_1_bss_6EA88->unk_8, "ptclput.c", 1228);
}
/* fzgx:end ptclput_free */

/* fzgx:begin ptclput_reset */
void ptclput_reset(void) {
    lbl_1_bss_6EA94 = 0;
    lbl_1_bss_6EA96 = 0;
}
/* fzgx:end ptclput_reset */

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u16 unk_C;
    u16 unk_E;
} fn_1_9FA18_Mgr;

/* fzgx:begin ptclput_add_pair */
int ptclput_add_pair(const void *src0, const void *src1) {
    fn_1_9FA18_Mgr *obj = (fn_1_9FA18_Mgr *)&lbl_1_bss_6EA88;

    if (obj->unk_C == 0x100) {
        return 0;
    }
    fn_80008BA8((void *)(obj->unk_0 +
                    (((s16)obj->unk_C & 0xffff) << 6)), src0, 0x40);
    fn_80008BA8((void *)(obj->unk_4 +
                    (obj->unk_C << 6)), src1, 0x40);
    obj->unk_C = obj->unk_C + 1;
    return 1;
}
/* fzgx:end ptclput_add_pair */

/* fzgx:begin ptclput_add_entry */
struct fn_1_9F9A4_Blk {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
    u32 w4;
    u32 w5;
};

s32 ptclput_add_entry(u32 arg0) {
    u16 v0;
    u32 v1;
    u32 v2;

    v0 = lbl_1_bss_6EA96;
    v1 = arg0;
    if (v0 == 256) {
        v1 = 0;
        return v1;
    }
    v2 = (lbl_1_bss_6EA90 + (v0 * 24));
    *(struct fn_1_9F9A4_Blk *)v2 = *(struct fn_1_9F9A4_Blk *)v1;
    lbl_1_bss_6EA96++;
    return 1;
}
/* fzgx:end ptclput_add_entry */

/* fzgx:begin ptclput_draw */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9FA18_Vec;

typedef struct {
    fn_1_9FA18_Vec pos;
    f32 unk_C;
    u32 unk_10;
    u32 unk_14;
} fn_1_9FA18_Entry;

typedef struct {
    u8 pad_0[0x8];
    fn_1_9FA18_Vec pos;
    u8 pad_14[0x10];
    void *unk_24;
} fn_1_9FA18_Model;




void ptclput_draw(void) {
    fn_1_9FA18_Mgr *mgr;
    s32 i;
    s32 off;
    fn_1_9FA18_Model *model;
    f32 radius;
    f32 len;
    fn_1_9FA18_Vec v;
    fn_1_9FA18_Entry e;
    f32 m[3][4];

    mgr = (fn_1_9FA18_Mgr *)&lbl_1_bss_6EA88;
    fn_80074788(0);
    fn_80072864(0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_800735C8(0, 12);
    fn_80073620(0, 28);
    fn_80073C6C(0);
    fn_80072C24(0, 15, 14, 8, 15);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 6, 4, 7);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80073678(1);
    fn_80074660(1);
    fn_80074918(1, 3, 0);
    fn_800720B0(0);
    fn_800728A8(1, 1, 1, 0);
    lbl_8006D758();
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    fn_800724C8();
    fn_8007245C(0x2200);
    for (i = 0, off = 0; i < mgr->unk_C; off += 0x40, i++) {
        fn_80073778(*(void **)(mgr->unk_4 + off + 0x24), 0);
        bg_draw_quad_nostate((void *)(mgr->unk_0 + off));
    }
    mgr->unk_C = 0;

    fn_80074788(0);
    fn_80072864(0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_800735C8(0, 12);
    fn_80073620(0, 28);
    fn_80073C6C(0);
    fn_80072C24(0, 15, 15, 15, 14);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 6, 4, 7);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80073678(1);
    fn_80074660(1);
    fn_80074918(1, 3, 0);
    fn_800720B0(0);
    fn_800728A8(1, 4, 1, 0);
    if (mgr->unk_E != 0) {
        model = (fn_1_9FA18_Model *)lbl_1_bss_38458->entries[EFFECT_MODEL_20].model;
        fn_80073778(model->unk_24, 0);
    }
    for (i = 0, off = 0; i < mgr->unk_E; off += 0x18, i++) {
        e = *(fn_1_9FA18_Entry *)(mgr->unk_8 + off);
        radius = e.unk_C;
        lbl_8006D9D8(&e);
        lbl_8006D7B0();
        /* translation column of the current matrix in the locked cache */
        psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        len = v.x * v.x;
        len = PPC_FMADDS(v.y, v.y, len);
        len = PPC_FMADDS(v.z, v.z, len);
        len = lbl_8006D0B4(len);
        if (len > 0.1f + radius) {
            lbl_8006DB74(m);
            lbl_8006D848((len - radius) / len);
            lbl_8006DFC4(m);
        }
        e.pos = model->pos;
        e.unk_C = 0.70710677f * radius;
        bg_draw_sprite_nostate(&e);
    }
    mgr->unk_E = 0;
}
/* fzgx:end ptclput_draw */

/* MWCC lays out .bss objects defined after the code in reverse definition order. */
u16 lbl_1_bss_6EA96;
u16 lbl_1_bss_6EA94;
u32 lbl_1_bss_6EA90;
