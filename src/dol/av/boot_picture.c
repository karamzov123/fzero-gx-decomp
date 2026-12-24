/* Boot picture: drawn for a few frames at start-up. */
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
extern void av_frame_begin(void);
extern s32 av_frame_wait_draw_done(void);
extern void av_frame_show_buffer(void);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void gxutil_reset_vtx_desc_cache(void);
extern void GXSetTevColor(s32, GXColor);
extern void GXSetFog(u32 type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
extern void C_MTXOrtho(void *out, f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far);
extern void gx_cache_set_projection(f32 matrix[4][4], s32 type);
void boot_picture_init_tex_obj(uintptr_t tex_obj);
void boot_picture_draw(void *tex_obj);

/* Boot picture, loaded as a 640x480 CMPR texture; extracted from the disc at split time. */
u8 boot_picture_image[0x8C000] __attribute__((aligned(32))) = {
#include "assets/boot_picture_image.inc"
};

void *boot_picture_image_ptr = boot_picture_image;
u8 boot_picture_tex_obj[0x20]; /* GXTexObj */
u8 boot_picture_busy_wait_buffer[8];

void boot_picture_show(void) {
    s32 wait_after;
    s32 frame;
    s32 wait_before;
    void *arena_lo;
    void *arena_hi;

    arena_lo = OSGetArenaLo();
    arena_hi = OSGetArenaHi();
    boot_picture_init_tex_obj((uintptr_t)(boot_picture_tex_obj));
    wait_before = 0;
    do {
        boot_picture_busy_wait();
        wait_before += 1;
    } while (wait_before < 0x14);
    frame = 0;
    do {
        av_frame_begin();
        boot_picture_draw(boot_picture_tex_obj);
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

void boot_picture_init_tex_obj(uintptr_t tex_obj) {
    u32 unused_word;
    GXInitTexObj((void *)tex_obj, boot_picture_image_ptr, 640, 480, 14, 0, 0, 0);
    GXInvalidateTexAll();
}

void boot_picture_draw(void *tex_obj) {
    Mtx44 mtx;
    GXColor color = {0, 255, 0, 255};
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f64 l, t, r, b;

    gxutil_reset_vtx_desc_cache();
    gxutil_set_vtx_desc_direct(0x2200);
    gxutil_reset_vtx_desc_cache();
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_op(0, 0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_color_in(0, 15, 2, 8, 4);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 1, 4, 2);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
    GXSetTevColor(1, color);
    gx_cache_set_z_mode(1, 1, 1);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    {
        GXColor fog = {0, 0, 0, 0};

        GXSetFog(0, 0.0f, 100.0f, 0.0f, 100.0f, fog);
    }
    gx_cache_set_cull_mode(2);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    C_MTXOrtho(mtx, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 20000.0f);
    gx_cache_set_projection(mtx, 1);
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = 255;
    GXSetTevColor(1, color);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    GXSetTevColor(2, color);
    gx_cache_load_tex_obj(tex_obj, 0);
    GXBegin(128, 7, 4);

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

