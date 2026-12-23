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
#include "rel/main_rel/background.h"
#include "dol/av_model.h"
#include "dolphin/hw_regs.h"




BackgroundQuad *lbl_1_bss_6EA88;
AvModel *lbl_1_bss_6EA8C;
BgSprite *lbl_1_bss_6EA90;
u16 lbl_1_bss_6EA94;
u16 lbl_1_bss_6EA96;

#include "mathutil_data.h"
extern void lbl_8006D7B0(void);
extern void lbl_8006D848(f32);

/* fzgx:begin ptclput_init */
void ptclput_init(void) {

    lbl_1_bss_6EA88 = fn_1_45D0(__OSCurrHeap, 0x4000, "ptclput.c", 0x4c1);
    lbl_1_bss_6EA8C = fn_1_45D0(__OSCurrHeap, 0x4000, "ptclput.c", 0x4c2);
    lbl_1_bss_6EA90 = fn_1_45D0(__OSCurrHeap, 0x1800, "ptclput.c", 0x4c3);
}
/* fzgx:end ptclput_init */

/* fzgx:begin ptclput_free */

void ptclput_free(void) {
    fn_1_46B4(__OSCurrHeap, lbl_1_bss_6EA88, "ptclput.c", 1226);
    fn_1_46B4(__OSCurrHeap, lbl_1_bss_6EA8C, "ptclput.c", 1227);
    fn_1_46B4(__OSCurrHeap, lbl_1_bss_6EA90, "ptclput.c", 1228);
}
/* fzgx:end ptclput_free */

/* fzgx:begin ptclput_reset */
void ptclput_reset(void) {
    lbl_1_bss_6EA94 = 0;
    lbl_1_bss_6EA96 = 0;
}
/* fzgx:end ptclput_reset */

/* fzgx:begin ptclput_add_pair */
int ptclput_add_pair(const BackgroundQuad *quad, const AvModel *model) {
    if (lbl_1_bss_6EA94 == 0x100) {
        return 0;
    }
    fn_80008BA8(&lbl_1_bss_6EA88[lbl_1_bss_6EA94], quad, sizeof(*quad));
    fn_80008BA8(&lbl_1_bss_6EA8C[lbl_1_bss_6EA94], model, sizeof(*model));
    lbl_1_bss_6EA94 = lbl_1_bss_6EA94 + 1;
    return 1;
}
/* fzgx:end ptclput_add_pair */

/* fzgx:begin ptclput_add_entry */
s32 ptclput_add_entry(BgSprite *sprite) {
    if (lbl_1_bss_6EA96 == 256) {
        return 0;
    }
    lbl_1_bss_6EA90[lbl_1_bss_6EA96] = *sprite;
    lbl_1_bss_6EA96++;
    return 1;
}
/* fzgx:end ptclput_add_entry */

/* fzgx:begin ptclput_draw */

void ptclput_draw(void) {
    s32 i;
    AvModel *model;
    f32 radius;
    f32 len;
    Vec3 v;
    BgSprite e;
    f32 m[3][4];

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
    for (i = 0; i < lbl_1_bss_6EA94; i++) {
        fn_80073778(lbl_1_bss_6EA8C[i].textureObjects, 0);
        bg_draw_quad_nostate(&lbl_1_bss_6EA88[i]);
    }
    lbl_1_bss_6EA94 = 0;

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
    if (lbl_1_bss_6EA96 != 0) {
        model = (AvModel *)lbl_1_bss_38458->entries[EFFECT_MODEL_20].model;
        fn_80073778(model->textureObjects, 0);
    }
    for (i = 0; i < lbl_1_bss_6EA96; i++) {
        e = lbl_1_bss_6EA90[i];
        radius = e.size;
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
        e.pos = model->center;
        e.size = 0.70710677f * radius;
        bg_draw_sprite_nostate(&e);
    }
    lbl_1_bss_6EA96 = 0;
}
/* fzgx:end ptclput_draw */

