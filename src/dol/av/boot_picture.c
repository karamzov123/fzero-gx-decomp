/* Boot picture: drawn for a few frames at start-up. */
#include "dolphin/gx/GXEnum.h"
#include "dol/mtx.h"
#include "dolphin/gx/GXTexObj.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/av.h"
#include "dol/gx_state_cache.h"
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dol/boot_picture.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dolphin/gx.h"


typedef f32 Mtx44[4][4];

#include "mathutil_data.h"

s32 boot_picture_busy_wait(void);
void boot_picture_init_tex_obj(GXTexObj *tex_obj);
void boot_picture_draw(GXTexObj *tex_obj);

/* Boot picture, loaded as a 640x480 CMPR texture; extracted from the disc at split time. */
u8 boot_picture_image[0x8C000] __attribute__((aligned(32))) = {
#include "assets/boot_picture_image.inc"
};

void *boot_picture_image_ptr = boot_picture_image;
GXTexObj boot_picture_tex_obj;
u8 boot_picture_busy_wait_buffer[8];

void boot_picture_show(void) {
    s32 wait_after;
    s32 frame;
    s32 wait_before;
    void *arena_lo;
    void *arena_hi;

    arena_lo = OSGetArenaLo();
    arena_hi = OSGetArenaHi();
    boot_picture_init_tex_obj(&boot_picture_tex_obj);
    wait_before = 0;
    do {
        boot_picture_busy_wait();
        wait_before += 1;
    } while (wait_before < 0x14);
    frame = 0;
    do {
        av_frame_begin();
        boot_picture_draw(&boot_picture_tex_obj);
        boot_picture_busy_wait();
        boot_picture_busy_wait();
        av_frame_wait_draw_done();
        av_frame_show_buffer();
        frame += 1;
    } while (frame < 5);
    wait_after = 0;
    do {
        boot_picture_busy_wait();
        wait_after += 1;
    } while (wait_after < 0x14);
    OSSetArenaLo(arena_lo);
    OSSetArenaHi(arena_hi);
}

void boot_picture_init_tex_obj(GXTexObj *tex_obj) {
    GXInitTexObj(tex_obj, boot_picture_image_ptr, 640, 480, GX_TF_CMPR, GX_CLAMP, GX_CLAMP, 0);
    GXInvalidateTexAll();
}

void boot_picture_draw(GXTexObj *tex_obj) {
    Mtx44 mtx;
    GXColor color = {0, 255, 0, 255};
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f64 l, t, r, b;

    gxutil_reset_vtx_desc_cache();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    gxutil_reset_vtx_desc_cache();
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_op(GX_TEVSTAGE0, GX_MODULATE);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_C1);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_A1);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetTevColor(GX_TEVREG0, color);
    gx_cache_set_z_mode(1, GX_LESS, 1);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    {
        GXColor fog = {0, 0, 0, 0};

        GXSetFog(0, 0.0f, 100.0f, 0.0f, 100.0f, fog);
    }
    gx_cache_set_cull_mode(GX_CULL_BACK);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    C_MTXOrtho(mtx, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 20000.0f);
    gx_cache_set_projection(mtx, GX_ORTHOGRAPHIC);
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = 255;
    GXSetTevColor(GX_TEVREG0, color);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    GXSetTevColor(GX_TEVREG1, color);
    gx_cache_load_tex_obj(tex_obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);

    l = cx - 320.0;
    r = 320.0 + cx;
    t = cy - 240.0;
    b = 240.0 + cy;

    GX_WRITE_F32(l);
    GX_WRITE_F32(t);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(r);
    GX_WRITE_F32(t);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(1.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(r);
    GX_WRITE_F32(b);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(1.0f);
    GX_WRITE_F32(1.0f);
    GX_WRITE_F32(l);
    GX_WRITE_F32(b);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(1.0f);
}

/* The cache/paired-single timing loop is a CodeWarrior asm function in the original
 * (mfibatu and ps_sub in counted loops over a small-data buffer, no compiler frame). */
#ifdef __MWERKS__
asm s32 boot_picture_busy_wait(void) {
    nofralloc
    la r3, boot_picture_busy_wait_buffer(r13)
    li r0, 0x32
    addis r3, r3, 0x4000
    li r4, 0x0
    mtctr r0
outer_loop:
    mr r0, r3
    li r5, 0xc8
store_loop:
    stw r5, 0x0(r3)
    subic. r5, r5, 0x1
    bne store_loop
    li r5, 0x76c
add_loop:
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    subic. r5, r5, 0x1
    bne add_loop
    li r5, 0x76c
ibat_read_loop:
    mfibatu r0, 0
    ps_sub f0, f0, f0
    mfibatu r0, 0
    ps_sub f1, f1, f1
    subic. r5, r5, 0x1
    bne- ibat_read_loop
    mr r0, r3
    li r5, 0xc8
second_store_loop:
    stw r5, 0x0(r3)
    subic. r5, r5, 0x1
    bne second_store_loop
    li r5, 0x76c
second_add_loop:
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    subic. r5, r5, 0x1
    bne second_add_loop
    li r5, 0x76c
second_ibat_read_loop:
    mfibatu r0, 0
    ps_sub f0, f0, f0
    mfibatu r0, 0
    ps_sub f1, f1, f1
    subic. r5, r5, 0x1
    bne- second_ibat_read_loop
    addi r4, r4, 0x1
    bdnz outer_loop
    blr
}
#else
s32 boot_picture_busy_wait(void) {
    return 0;
}
#endif

