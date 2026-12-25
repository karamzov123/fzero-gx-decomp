#include "game/screen_effect_mode.h"
#include "dolphin/gx/GXEnum.h"
#include "game/image_id.h"
#include "game/screen_rect.h"
#include "dolphin/gx/GXInternal.h"
#include "game/mtx34.h"
#include "dolphin/gx/GXPriv.h"
#include "rel/main_rel/screen.h"
#include "minmax.h"
#include "dolphin/gx/GXStruct.h"
#include "ppc_intrinsics.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "types.h"
#include "game/spot_light.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "game/screen_capture_rect.h"
#include "font.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
#include "dolphin/hw_regs.h"
#include "dolphin/GXVert.h"
#include "game/rand.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/sprite_api.h"

typedef u8 TexBufferMipFlag;

typedef enum ScreenEffectTexFmt {
    SCREEN_GX_TF_I4 = 0x0,
    SCREEN_GX_TF_I8 = 0x1,
    SCREEN_GX_TF_IA4 = 0x2,
    SCREEN_GX_TF_IA8 = 0x3,
    SCREEN_GX_TF_RGB565 = 0x4,
    SCREEN_GX_TF_RGB5A3 = 0x5,
    SCREEN_GX_TF_RGBA8 = 0x6,
    SCREEN_GX_TF_CMPR = 0xE,
    SCREEN_GX_CTF_R4 = 0x0 | 0x20,
    SCREEN_GX_CTF_RA4 = 0x2 | 0x20,
    SCREEN_GX_CTF_RA8 = 0x3 | 0x20,
    SCREEN_GX_CTF_YUVA8 = 0x6 | 0x20,
    SCREEN_GX_CTF_A8 = 0x7 | 0x20,
    SCREEN_GX_CTF_R8 = 0x8 | 0x20,
    SCREEN_GX_CTF_G8 = 0x9 | 0x20,
    SCREEN_GX_CTF_B8 = 0xA | 0x20,
    SCREEN_GX_CTF_RG8 = 0xB | 0x20,
    SCREEN_GX_CTF_GB8 = 0xC | 0x20,
    SCREEN_GX_TF_Z8 = 0x1 | 0x10,
    SCREEN_GX_TF_Z16 = 0x3 | 0x10,
    SCREEN_GX_TF_Z24X8 = 0x6 | 0x10,
    SCREEN_GX_CTF_Z4 = 0x0 | 0x10 | 0x20,
    SCREEN_GX_CTF_Z8M = 0x9 | 0x10 | 0x20,
    SCREEN_GX_CTF_Z8L = 0xA | 0x10 | 0x20,
    SCREEN_GX_CTF_Z16L = 0xC | 0x10 | 0x20,
    SCREEN_GX_TF_A8 = SCREEN_GX_CTF_A8,
} ScreenEffectTexFmt;

typedef enum ScreenEffectTexWrapMode {
    SCREEN_GX_CLAMP,
    SCREEN_GX_REPEAT,
    SCREEN_GX_MIRROR,
    SCREEN_GX_MAX_TEXWRAPMODE,
} ScreenEffectTexWrapMode;

/* One of the eight screen effects, screen_effects. */
typedef struct ScreenEffect {
    GXTexObj tex[5];
    void *images[5];      /* 0xA0 */
    u32 image_sizes[5];   /* 0xB4 */
    s32 image_borrowed[5]; /* 0xC8: the image belongs to the caller and is not freed */
    s32 mode;             /* 0xDC: 0 when the entry is free */
    s32 frame;            /* 0xE0 */
    f32 scale;
    ScreenCaptureRect capture; /* 0xE8 */
    ScreenRect copy;      /* 0xF8 */
    s16 texture_width, texture_height;
    void (*callback)(void *); /* 0x104 */
    u8 capture_disabled;
} ScreenEffect;

CHECK_OFFSET(ScreenEffect, capture, 0xE8);
CHECK_SIZE(ScreenEffect, 0x10C);

typedef enum ScreenEffectTexFilterTag {
    SCREEN_GX_NEAR,
    SCREEN_GX_LINEAR,
    SCREEN_GX_NEAR_MIP_NEAR,
    SCREEN_GX_LIN_MIP_NEAR,
    SCREEN_GX_NEAR_MIP_LIN,
    SCREEN_GX_LIN_MIP_LIN,
} ScreenEffectTexFilter;

typedef u8 ScreenEffectGXBool;

typedef enum ScreenEffectAnisotropyTag {
    SCREEN_GX_ANISO_1,
    SCREEN_GX_ANISO_2,
    SCREEN_GX_ANISO_4,
    SCREEN_GX_MAX_ANISOTROPY,
} ScreenEffectAnisotropy;

extern void screen_effect_reset(ScreenEffect *effect);
extern void screen_effect_load_tex_objs(ScreenEffect *effect);
extern void * screen_effect_draw(ScreenEffect *);
#include "mathutil_data.h"
#include "game/game_main.h"
extern void draw_quad(const Vec3 *corners, const ScreenCaptureRect *rect, ScreenRect *copy_rect);
extern void screen_effect_advance_frame(ScreenEffect *, u32);
extern void screen_effect_free(ScreenEffect *effect);
extern void screen_effect_draw_glow(void);
extern void screen_effect_setup_noise(ScreenEffect *effect);
extern void screen_effect_draw_depth_grid(const Vec3 *corners, const ScreenCaptureRect *rect, const ScreenRect *copy_rect);
extern void mathutil_mtxA_rotate_z(s32);
extern void gx_cache_invalidate(void);
extern void gx_cache_set_tev_swap_mode_table(s32 index, s32 red, s32 green, s32 blue, s32 alpha);
extern void gx_cache_set_tev_kcolor(s32 index, GXColor color);
extern void gx_cache_set_ind_tex_order(s32 stage, s32 coord, s32 map);
extern void gx_cache_set_ind_tex_coord_scale(s32 index, s32 s, s32 t);
extern void gx_cache_set_ind_tex_mtx(s32 id, const void *offset, s8 exponent);
extern void gx_cache_set_tev_ind_warp(s32 stage, s32 indStage, u8 signedOffset, u8 replace, s32 matrix);
extern void screen_effect_capture_image(ScreenEffect *, u32);
extern void screen_effect_draw_sphere_cull_front(void);
extern void screen_effect_draw_sphere_cull_back(void);
extern void gx_cache_set_tex_copy_src(u16 left, u16 top, u16 width, u16 height);
#ifdef __MWERKS__
extern void gx_cache_set_tex_copy_dst(u16 width, u16 height, u32 format, u32 mipmap);
#else
extern void gx_cache_set_tex_copy_dst(u16 width, u16 height, s32 format, u8 mipmap);
#endif
extern void screen_effect_init_glow(s32);
extern f32 ScrefcSetModeLocsize(ScreenEffect *effect, const ScreenCaptureRect *rect);
extern void screen_effect_calc_image_sizes(ScreenEffect *obj);
extern void screen_effect_alloc_image(ScreenEffect *effect, u8 index);
extern void screen_effect_init_tex_obj(ScreenEffect *, u8);
extern void screen_effect_image_noop(void);
extern void screen_effect_setup_noise_tev(void);
extern void screen_effect_load_noise_mtx(void);
extern void noise_update(ScreenEffect *work);
#ifdef __MWERKS__
extern s32 mathutil_atan(f32);
#else
extern s16 mathutil_atan(f32);
#endif
extern f32 mathutil_sin(s32);
extern s16 mathutil_asin(f32 x);
extern u8 screen_effect_depth_to_alpha(u32);
extern void screen_effect_check_image_index(u8 slot, u8 index);
extern s32 av_frame_wait_draw_done(void);
extern void av_frame_show_buffer(void);
extern void av_frame_begin(void);
extern void stage_init_objects(void);
extern void stage_init_fog(void);
extern void stage_find_course_map_model(void);

/* Japan's screen_effect_draw is seven source lines shorter (cases 29 and 32), so every later assert line is seven lower. */
#define SCREEN_EFFECT_LINE(usa) ((usa) - VERSION_SELECT(0, 0, 7))

/* .bss */
u32 screen_effect_noise_type = 0;
u8 *screen_effect_heap_block = 0;
u32 screen_effect_heap_size = 0; /* no retained code reads this word */
u32 screen_effect_heap = 0;
u32 screen_effect_prev_heap = 0;
ScreenEffect screen_effects[8];
static u8 sSuspended;
static FontDrawPacket sPacket;
static GXTexObj *screen_effect_distort_tex;
static u16 screen_effect_type30_tev_rg;
static u16 screen_effect_type30_tev_alpha;
static u16 screen_effect_type30_kcolor_r;
static u8 screen_effect_type33_fade;
static BOOL sGridInit;
static PeekZNode sGridNode;
static PeekZPoint sGridElems[66];
static u32 sGridDepth[66];

extern char screen_effect_str_cant_double_create_heap[];

/* REVIEW NOTE: inferred. Every region strips this function, but its message ("Can't Double Create Heap") and its size word
   0x6C8E0 have no other user, screen_effect_free_heap frees the block it allocates, and screen_effect_alloc_image and screen_effect_free run in the heap it
   creates. face_create_heap in face.c is its twin for the face windows. The original line numbers are not known. */
void screen_effect_create_heap(u32 size) {
    if (screen_effect_heap_block != 0) {
        OSPanic((const char *)screen_effect_str_screen_effect_c, 369, screen_effect_str_cant_double_create_heap);
    }
    screen_effect_heap_size = size;
    screen_effect_heap_block = alloc_from_heap(__OSCurrHeap, size, (const char *)screen_effect_str_screen_effect_c, 372);
    {
        extern int OSCreateSubHeap(void *start, void *end);
        screen_effect_heap = OSCreateSubHeap(screen_effect_heap_block, screen_effect_heap_block + screen_effect_heap_size);
    }
}

void screen_effect_free_heap(void) {
    if (screen_effect_heap_block != 0) {
        alloc_free_to_heap(__OSCurrHeap, screen_effect_heap_block, (const char *)screen_effect_str_screen_effect_c, 0xf9);
        screen_effect_heap_block = 0;
    }
}

void screen_effect_set_image(u8 slot, u8 index, void *image) {
    ScreenEffect *effect;

    effect = &screen_effects[slot];
    screen_effect_check_image_index(slot, index);
    effect->images[index] = image;
    effect->image_borrowed[index] = 1;
    screen_effect_init_tex_obj(effect, index);
    screen_effect_image_noop();
}

// Returns the texture object of one image.
GXTexObj *screen_effect_get_tex_obj(u8 slot, u8 index) {
    screen_effect_check_image_index(slot, index);
    return &screen_effects[slot].tex[index];
}

// Sets the function called after the draw.
void screen_effect_set_callback(u8 slot, void (*callback)(void *)) {
    ScreenEffect *effect;

    screen_effect_check_image_index(slot, 0);
    effect = &screen_effects[slot];
    effect->callback = callback;
}

ScreenImageFormat screen_effect_image_formats[11] = {
    {0x1, 0x11},
    {0x1, 0x39},
    {0x1, 0x3A},
    {0x3, 0x3},
    {0x1, 0x1},
    {0x3, 0x13},
    {0x5, 0x5},
    {0x0, 0x0},
    {0x3, 0x3},
    {0x6, 0x6},
    {0x1, 0x27}
};
ScreenEffectImages screen_effect_mode_images[SCREEN_EFFECT_MODES] = {
    {{0, 0, 0, 0, 0}, 0},
    {{6, 0, 0, 0, 0}, 1},
    {{6, 0, 0, 0, 0}, 1},
    {{6, 0, 0, 0, 0}, 1},
    {{6, 0, 0, 0, 0}, 1},
    {{6, 0, 0, 0, 0}, 1},
    {{6, 0, 0, 0, 0}, 1},
    {{6, 0, 0, 0, 0}, 1},
    {{6, 6, 0, 0, 0}, 2},
    {{6, 6, 0, 0, 0}, 2},
    {{6, 6, 0, 0, 0}, 2},
    {{6, 6, 0, 0, 0}, 2},
    {{0, 1, 6, 0, 0}, 3},
    {{0, 1, 6, 0, 0}, 3},
    {{0, 1, 6, 0, 0}, 3},
    {{0, 1, 6, 3, 0}, 4},
    {{0, 0, 0, 0, 0}, 1},
    {{4, 6, 0, 0, 0}, 2},
    {{4, 6, 0, 0, 0}, 2},
    {{4, 6, 0, 0, 0}, 2},
    {{4, 6, 0, 0, 0}, 2},
    {{4, 6, 0, 0, 0}, 2},
    {{4, 6, 0, 0, 0}, 2},
    {{4, 6, 0, 0, 0}, 2},
    {{4, 6, 0, 0, 0}, 2},
    {{6, 6, 0, 0, 0}, 2},
    {{6, 3, 0, 0, 0}, 2},
    {{6, 3, 0, 0, 0}, 2},
    {{5, 0, 0, 0, 0}, 1},
    {{6, 0, 0, 0, 0}, 1},
    {{5, 4, 0, 0, 0}, 2},
    {{9, 0, 0, 0, 0}, 1},
    {{4, 8, 0, 0, 0}, 2},
    {{4, 0, 0, 0, 0}, 1},
    {{1, 1, 6, 0, 0}, 3},
    {{6, 0, 0, 0, 0}, 1},
    {{0, 1, 7, 0, 0}, 3},
    {{4, 0, 0, 0, 0}, 1},
};
GXColor screen_effect_glow_threshold_presets[5] = {
    {0x30, 0x50, 0x60, 0x20}, {0x38, 0x62, 0x34, 0x20}, {0x60, 0x60, 0x50, 0x40}, {0x60, 0x50, 0x50, 0x30}, {0x70, 0x50, 0x40, 0x20},
};
GXColor screen_effect_glow_threshold = {0x30, 0x50, 0x60, 0x20};
f32 screen_effect_glow_scale_x = 1.0f;
f32 screen_effect_glow_scale_y = 1.0f;
u8 screen_effect_noise_size[4] = {0x08,0x00,0x00,0x00};
u8 screen_effect_str_screen_effect_c[] = "screen_effect.c";
char screen_effect_str_cant_double_create_heap[] = "Can't Double Create Heap\n";
void screen_effect_check_image_index(u8 slot, u8 index) {
    u32 slot_index;
    s32 mode;
    s32 image_index;
    s32 last_index;
    ScreenEffect *effect;
    ScreenEffectImages *table;
    s32 valid;
    slot_index = slot & 0xFF;
    effect = &screen_effects[slot_index];
    if (slot_index <= 7) {
        mode = effect->mode;
        image_index = index & 0xFF;
        table = screen_effect_mode_images;
        last_index = table[mode].count - 1;
        valid = image_index <= last_index;
        if (valid != 0U && mode != 0) return;
    }
    OSPanic((const char *)screen_effect_str_screen_effect_c, 394, "Error! : Wrong Value.");
}

void screen_effect_init(void) {
    u8 i;

    // Reset each screen-effect entry before clearing the suspended flag.
    for (i = 0; i < 8; i++) {
        screen_effect_reset(&screen_effects[i]);
    }
    sSuspended = 0;
}

void screen_effect_draw_all(void) {
    u8 i;
    ScreenEffect *effect;
    void *result;

    if (sSuspended == 0) {
        sprite_begin_draw();
        sprite_set_projection(0);
        for (i = 0; i < 8; i++) {
            effect = &screen_effects[i];
            if (effect->mode != 0) {
                if (effect->mode == 0xe && effect->frame == 0) {
                    effect->frame += 1;
                } else {
                    screen_effect_load_tex_objs(effect);
                    result = screen_effect_draw(effect);
                    if (effect->callback != 0) {
                        effect->callback(result);
                    }
                }
            }
        }
        sprite_end_draw();
    }
}

void screen_effect_load_tex_objs(ScreenEffect *effect) {
    int index;
    GXTexObj *tex;
    int i;

    tex = effect->tex;
    i = 0;
    index = 0;
    while (i < screen_effect_mode_images[effect->mode].count) {
        gx_cache_load_tex_obj(tex, index);
        index++;
        tex++;
        i++;
    }
}

/* The four vec3 rows and the colour/scratch words are members of a single
   aggregate each in the original; splitting them changes the stack layout. */

/* From coordinates around the middle of the picture to coordinates from its corner. */
static inline void screen_effect_center_corners(ScreenEffect *effect, Vec3 *corners) {
    corners[0].x = corners[0].x + 0.5f * effect->capture.width;
    corners[1].x = corners[1].x + 0.5f * effect->capture.width;
    corners[2].x = corners[2].x + 0.5f * effect->capture.width;
    corners[3].x = corners[3].x + 0.5f * effect->capture.width;
    corners[0].y = corners[0].y + 0.5f * effect->capture.height;
    corners[1].y = corners[1].y + 0.5f * effect->capture.height;
    corners[2].y = corners[2].y + 0.5f * effect->capture.height;
    corners[3].y = corners[3].y + 0.5f * effect->capture.height;
}

/* The corners of the picture at the scale of the effect, around its middle. */
static inline void screen_effect_scale_corners(ScreenEffect *effect, Vec3 *corners) {
    corners[0].x = corners[3].x = -(0.5f * effect->capture.width) * effect->scale;
    corners[1].x = corners[2].x = (0.5f * effect->capture.width) * effect->scale;
    corners[0].y = corners[1].y = -(0.5f * effect->capture.height) * effect->scale;
    corners[2].y = corners[3].y = (0.5f * effect->capture.height) * effect->scale;
}

/* Three colour stages that all read the captured picture. */
static inline void screen_effect_begin_three_stages(void) {
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(3);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_direct(GX_TEVSTAGE1);
    gx_cache_set_tev_direct(GX_TEVSTAGE2);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
    gx_cache_set_tev_order(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP2, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
}

void *screen_effect_draw(ScreenEffect *effect) {
    Vec3 corners[4]; /* top left, top right, bottom right, bottom left */
    Mtx mode15_identity_mtx;
    Mtx mode36_identity_mtx;
    Mtx mode29_tex_mtx;
    f32 mode15_ind_mtx[6];
    f32 mode36_ind_mtx[6];
    f32 mode29_ind_mtx[6];
    GXColor work_color = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor kcolor;
    s32 step;
    s32 flag;
    s32 i;
    s32 id;

    f32 w;

    {
        const GXColor initial = {0xFF, 0xFF, 0xFF, 0xFF};
        kcolor = initial;
    }
    corners[3].x = 0.0f;
    corners[0].x = 0.0f;
    w = effect->capture.width;
    corners[1].y = 0.0f;
    corners[0].y = 0.0f;
    corners[2].x = w;
    corners[1].x = w;
    w = effect->capture.height;
    corners[3].y = w;
    corners[2].y = w;

    switch (effect->mode) {
    case 0:
    case 37:
        break;
    case 3:
        step = 4;
        goto fade; /* the three speeds share one tail, as in retail */
    case 2:
        step = 2;
        goto fade; /* same shared tail */
    case 1:
        step = 1;
    fade:
        work_color.a = 255.0f - (effect->frame * 255) / 40.0f;
        GXSetTevColor(GX_TEVREG0, work_color);
        screen_effect_advance_frame(effect, step);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 4:
        if (effect->frame == 0)
            effect->scale = 1.0f;
        screen_effect_scale_corners(effect, corners);
        mathutil_mtxA_from_identity();
        screen_effect_center_corners(effect, corners);
        effect->frame++;
        effect->scale -= 0.025f;
        if (effect->scale < 0.025f)
            screen_effect_free(effect);
        GXSetTevColor(GX_TEVREG0, work_color);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 5:
        if (effect->frame == 0)
            effect->scale = 1.0f;
        screen_effect_scale_corners(effect, corners);
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z(-(40.96f * (effect->frame * effect->frame)));
        mathutil_mtxA_tf_point(&corners[0], &corners[0]);
        mathutil_mtxA_tf_point(&corners[1], &corners[1]);
        mathutil_mtxA_tf_point(&corners[2], &corners[2]);
        mathutil_mtxA_tf_point(&corners[3], &corners[3]);
        screen_effect_center_corners(effect, corners);
        effect->frame++;
        effect->scale -= 0.025f;
        if (effect->scale < 0.025f)
            screen_effect_free(effect);
        GXSetTevColor(GX_TEVREG0, work_color);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 6:
        corners[0].x = corners[3].x = effect->frame * ((-effect->capture.width) / 40.0f);
        corners[1].x = corners[2].x = effect->capture.width + effect->frame * ((-effect->capture.width) / 40.0f);
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(GX_TEVREG0, work_color);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 7:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z(-(409.6f * effect->frame));
        mathutil_mtxA_tf_point(&corners[0], &corners[0]);
        mathutil_mtxA_tf_point(&corners[1], &corners[1]);
        mathutil_mtxA_tf_point(&corners[2], &corners[2]);
        mathutil_mtxA_tf_point(&corners[3], &corners[3]);
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(GX_TEVREG0, work_color);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 8:
        if (effect->frame == 0)
            effect->scale = 0.0f;
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        screen_effect_scale_corners(effect, corners);
        screen_effect_center_corners(effect, corners);
        effect->frame++;
        effect->scale += 0.025f;
        if (effect->scale > 1.0f)
            effect->scale = 1.0f;
        if (effect->frame > 40.0f)
            screen_effect_free(effect);
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 9:
        if (effect->frame == 0)
            effect->scale = 0.0f;
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        screen_effect_scale_corners(effect, corners);
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z(-(40.96f * ((40.0f - effect->frame) * (40.0f - effect->frame))));
        mathutil_mtxA_tf_point(&corners[0], &corners[0]);
        mathutil_mtxA_tf_point(&corners[1], &corners[1]);
        mathutil_mtxA_tf_point(&corners[2], &corners[2]);
        mathutil_mtxA_tf_point(&corners[3], &corners[3]);
        screen_effect_center_corners(effect, corners);
        effect->frame++;
        effect->scale += 0.025f;
        if (effect->scale > 1.0f)
            effect->scale = 1.0f;
        if (effect->frame > 40.0f)
            screen_effect_free(effect);
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 10:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        corners[0].x = corners[3].x = (40.0f - effect->frame) * ((-effect->capture.width) / 40.0f);
        corners[1].x = corners[2].x = effect->capture.width + (40.0f - effect->frame) * ((-effect->capture.width) / 40.0f);
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 11:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z(-(409.6f * (40.0f - effect->frame)));
        mathutil_mtxA_tf_point(&corners[0], &corners[0]);
        mathutil_mtxA_tf_point(&corners[1], &corners[1]);
        mathutil_mtxA_tf_point(&corners[2], &corners[2]);
        mathutil_mtxA_tf_point(&corners[3], &corners[3]);
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 12:
    case 13:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        work_color.a = 0xff;
        flag = effect->mode == 12;
        GXSetTevColor(GX_TEVREG1, work_color);
        work_color.a = flag ? 0xfe : 0xff;
        GXSetTevColor(GX_TEVREG0, work_color);
        mathutil_mtxA_from_identity();
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX2x4);
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX1, GX_MTX2x4);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX2, GX_MTX2x4);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX3, GX_MTX2x4);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(5);
        gx_cache_set_num_tev_stages(6);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, 0, GX_PTIDENTITY);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, 0, GX_PTIDENTITY);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, 0, GX_PTIDENTITY);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3, 0, GX_PTIDENTITY);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD4, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        gx_cache_set_tev_direct(GX_TEVSTAGE0);
        gx_cache_set_tev_direct(GX_TEVSTAGE1);
        gx_cache_set_tev_direct(GX_TEVSTAGE2);
        gx_cache_set_tev_direct(GX_TEVSTAGE3);
        gx_cache_set_tev_direct(GX_TEVSTAGE4);
        gx_cache_set_tev_direct(GX_TEVSTAGE5);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP2, GX_COLOR_NULL);
        gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
        gx_cache_set_tev_order(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR_NULL);
        gx_cache_set_tev_order(GX_TEVSTAGE3, GX_TEXCOORD3, GX_TEXMAP2, GX_COLOR_NULL);
        gx_cache_set_tev_order(GX_TEVSTAGE4, GX_TEXCOORD4, GX_TEXMAP0, GX_COLOR_NULL);
        gx_cache_set_tev_order(GX_TEVSTAGE5, GX_TEXCOORD4, GX_TEXMAP1, GX_COLOR_NULL);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE4, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE5, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_1_2);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE1, GX_TEV_KCSEL_1_2);
        gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE2, GX_TEV_KCSEL_1_2);
        gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE3, GX_TEV_KCSEL_1_2);
        gx_cache_set_tev_color_in(GX_TEVSTAGE3, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, 1, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE4, GX_TEV_KCSEL_1);
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE4, GX_TEV_KASEL_1);
        gx_cache_set_tev_color_in(GX_TEVSTAGE4, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE4, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        if (flag)
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE4, GX_CA_TEXA, GX_CA_A0, GX_CA_KONST, GX_CA_ZERO);
        else
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE4, GX_CA_A0, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE4, GX_TEV_COMP_RGB8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE5, GX_TEV_KCSEL_1);
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE5, GX_TEV_KASEL_1);
        gx_cache_set_tev_color_in(GX_TEVSTAGE5, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE5, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        if (flag)
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE5, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
        else
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE5, GX_CA_KONST, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE5, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        gxutil_set_fog_enable(0);
        gx_cache_set_cull_mode(GX_CULL_BACK);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 14:
    case 15:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        if (effect->mode == 12) {
            work_color.a = 0xff;
            flag = 1;
        } else if (effect->mode == 13) {
            work_color.a = 0xff;
            flag = 0;
        } else if (effect->mode == 14) {
            work_color.a = 0x80;
            flag = 0;
        } else {
            work_color.a = 0x80;
            flag = 0;
        }
        GXSetTevColor(GX_TEVREG1, work_color);
        work_color.a = flag ? 0xfe : 0xff;
        GXSetTevColor(GX_TEVREG0, work_color);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
        screen_effect_begin_three_stages();
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_1);
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        if (flag)
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_A0, GX_CA_KONST, GX_CA_ZERO);
        else
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_A0, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_COMP_RGB8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE1, GX_TEV_KCSEL_1);
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE1, GX_TEV_KASEL_1);
        gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
        gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        if (flag)
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
        else
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_KONST, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_A1, GX_CA_APREV, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        gxutil_set_fog_enable(0);
        gx_cache_set_cull_mode(GX_CULL_BACK);
        if (effect->mode == 15) {
            mathutil_mtx_from_identity(mode15_identity_mtx);
            mode15_ind_mtx[0] = 0.5f * mode15_identity_mtx[0][0];
            mode15_ind_mtx[1] = 0.5f * mode15_identity_mtx[0][1];
            mode15_ind_mtx[2] = 0.0f;
            mode15_ind_mtx[3] = 0.5f * mode15_identity_mtx[1][0];
            mode15_ind_mtx[4] = 0.5f * mode15_identity_mtx[1][1];
            mode15_ind_mtx[5] = 0.0f;
            gx_cache_set_ind_tex_mtx(GX_ITM_0, mode15_ind_mtx, 1);
            gx_cache_set_num_ind_stages(1);
            gx_cache_set_ind_tex_order(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP3);
            gx_cache_set_tev_ind_warp(GX_TEVSTAGE2, GX_INDTEXSTAGE0, 1, 0, GX_ITM_0);
        }
        draw_quad(corners, &effect->capture, &effect->copy);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_C1);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_A1);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;

    case 36:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        work_color.a = 0xff;
        GXSetTevColor(GX_TEVREG1, work_color);
        work_color.a = 0xfe;
        GXSetTevColor(GX_TEVREG0, work_color);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
        screen_effect_begin_three_stages();
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_A0, GX_CA_KONST, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_COMP_RGB8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE2, GX_TEV_KCSEL_1);
        gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_KONST, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        gxutil_set_fog_enable(0);
        gx_cache_set_cull_mode(GX_CULL_BACK);
        if (effect->mode == 15) {
            mathutil_mtx_from_identity(mode36_identity_mtx);
            mode36_ind_mtx[0] = 0.5f * mode36_identity_mtx[0][0];
            mode36_ind_mtx[1] = 0.5f * mode36_identity_mtx[0][1];
            mode36_ind_mtx[2] = 0.0f;
            mode36_ind_mtx[3] = 0.5f * mode36_identity_mtx[1][0];
            mode36_ind_mtx[4] = 0.5f * mode36_identity_mtx[1][1];
            mode36_ind_mtx[5] = 0.0f;
            gx_cache_set_ind_tex_mtx(GX_ITM_0, mode36_ind_mtx, 1);
            gx_cache_set_num_ind_stages(1);
            gx_cache_set_ind_tex_order(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP3);
            gx_cache_set_tev_ind_warp(GX_TEVSTAGE2, GX_INDTEXSTAGE0, 1, 0, GX_ITM_0);
        }
        draw_quad(corners, &effect->capture, &effect->copy);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_C1);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_A1);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        break;

    case 16:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        mathutil_mtxA_from_identity();
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX2x4);
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX1, GX_MTX2x4);
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX2, GX_MTX2x4);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX3, GX_MTX2x4);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX4, GX_MTX2x4);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tev_stages(2);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_BLUE);
        gx_cache_set_tev_direct(GX_TEVSTAGE0);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP2);
        gx_cache_set_tev_direct(GX_TEVSTAGE1);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP2);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        gx_cache_set_tev_op(GX_TEVSTAGE0, GX_REPLACE);
        gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
        gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
        GXSetAlphaCompare(GX_GREATER, 1, GX_AOP_AND, GX_LESS, 255);
        gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, 0, GX_PTIDENTITY);
        i = 0;
        id = 0x21;
        for (; i < 4; i++) {
            gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, id, 0, GX_PTIDENTITY);
            id += 3;
            draw_quad(corners, &effect->capture, &effect->copy);
        }
        break;

    case 23:
        screen_effect_draw_glow();
        break;

    case 24: {
        if (screen_effect_glow_threshold.r < 255)
            screen_effect_glow_threshold.r++;
        if (screen_effect_glow_threshold.g < 255)
            screen_effect_glow_threshold.g++;
        if (screen_effect_glow_threshold.b < 255)
            screen_effect_glow_threshold.b++;
        if (screen_effect_glow_threshold.a < 255)
            screen_effect_glow_threshold.a++;
        if (screen_effect_glow_threshold.r == 255 && screen_effect_glow_threshold.g == 255 && screen_effect_glow_threshold.b == 255 && screen_effect_glow_threshold.a == 255) {
            screen_effect_free(effect);
        } else {
            screen_effect_glow_scale_x = screen_effect_glow_scale_x + 0.01f * (1.0f - screen_effect_glow_scale_x);
            screen_effect_glow_scale_y = screen_effect_glow_scale_y + 0.01f * (1.0f - screen_effect_glow_scale_x);
            screen_effect_draw_glow();
        }
        break;
    }

    case 25:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_op(GX_TEVSTAGE0, GX_REPLACE);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, 0, GX_PTIDENTITY);
        mathutil_mtxA_from_identity();
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX2x4);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 26:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        screen_effect_setup_noise(effect);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 27:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        screen_effect_setup_noise(effect);
        sprite_load_mask_stage(&sPacket, 1, 1, 2, 33);
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_num_tev_stages(2);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 28:
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_direct(GX_TEVSTAGE0);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_op(GX_TEVSTAGE0, GX_REPLACE);
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_ALPHA, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP2);
        work_color.r = 0xf0;
        work_color.g = 0xff;
        gx_cache_set_tev_kcolor(GX_KCOLOR0, work_color);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_KONST, GX_CC_ONE, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_COMP_GR16_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_INVDSTCLR, GX_BL_INVSRCCLR, GX_LO_CLEAR);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case SCREEN_EFFECT_DISTORT:
        gx_cache_set_tev_ind_warp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, 1, 0, GX_ITM_0);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        gx_cache_set_num_ind_stages(1);
        gx_cache_set_ind_tex_order(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2, 0, GX_PTIDENTITY);
        gx_cache_set_num_chans(1);
#if VERSION != VERSION_JPN
        gx_cache_set_chan_ctrl(GX_COLOR0, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        gx_cache_set_chan_ctrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
#else
        gx_cache_set_chan_ctrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
#endif
        gx_cache_load_tex_obj(screen_effect_distort_tex, GX_TEXMAP1);
        mode29_ind_mtx[0] = 0.0f;
        mode29_ind_mtx[1] = 0.0f;
        mode29_ind_mtx[2] = 0.003f;
        mode29_ind_mtx[3] = 0.0f;
        mode29_ind_mtx[4] = 0.0f;
        mode29_ind_mtx[5] = 0.003f;
        gx_cache_set_ind_tex_mtx(GX_ITM_0, mode29_ind_mtx, 1);
        gx_cache_set_ind_tex_coord_scale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
        mathutil_mtx_from_identity(mode29_tex_mtx);
        mode29_tex_mtx[0][0] = 5.0f;
        mode29_tex_mtx[1][1] = 15.0f;
        mode29_tex_mtx[0][3] = 0.0f;
        mode29_tex_mtx[1][3] = 0.01f * game_frame_count;
        GXLoadTexMtxImm(mode29_tex_mtx, GX_TEXMTX2, GX_MTX2x4);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        screen_effect_draw_depth_grid(corners, &effect->capture, &effect->copy);
        break;

    case 30:
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_tev_stages(2);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_direct(GX_TEVSTAGE0);
        gx_cache_set_tev_direct(GX_TEVSTAGE1);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_ALPHA, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP2);
        work_color.r = screen_effect_type30_tev_rg;
        work_color.g = (screen_effect_type30_tev_rg >> 8) & 0xff;
        work_color.a = screen_effect_type30_tev_alpha;
        GXSetTevColor(GX_TEVREG0, work_color);
        gx_cache_set_tev_kcolor(GX_KCOLOR0, work_color);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_KONST, GX_CC_A0, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_COMP_GR16_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        kcolor.r = screen_effect_type30_kcolor_r;
        gx_cache_set_tev_kcolor(GX_KCOLOR1, kcolor);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE1, GX_TEV_KCSEL_K1);
        gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_COMP_R8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 31:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        GXSetTevColor(GX_TEVREG0, work_color);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 32:
        corners[0].x = corners[3].x = 0.0f;
        corners[1].x = corners[2].x = effect->capture.width;
        corners[0].y = corners[1].y = 0.0f;
        corners[2].y = corners[3].y = effect->capture.height;
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        gx_cache_set_num_tev_stages(4);
#if VERSION != VERSION_JPN
        gx_cache_set_tev_direct(GX_TEVSTAGE0);
        gx_cache_set_tev_direct(GX_TEVSTAGE1);
        gx_cache_set_tev_direct(GX_TEVSTAGE2);
        gx_cache_set_tev_direct(GX_TEVSTAGE3);
#endif
        gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_C0);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_A0);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
        gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
        gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, 0, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, 0, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE1, GX_TEV_KCSEL_K1);
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE1, GX_TEV_KASEL_K1_A);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_order(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
        gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE2, GX_TEV_KCSEL_K2);
        gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE2, GX_TEV_KASEL_K2_A);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP2);
        gx_cache_set_tev_order(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        gx_cache_set_tev_color_in(GX_TEVSTAGE3, GX_CC_CPREV, GX_CC_APREV, GX_CC_KONST, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_swap_mode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE3, GX_TEV_KCSEL_K3);
        {
            GXColorS10 mode32_s10_colors = {-0x6F, 0, -0x8A, 0x44};
            GXSetTevColorS10(GX_TEVREG0, mode32_s10_colors);
        }
        {
            GXColor mode32_kcolor_zero = {0x66, 0x00, 0xFF, 0x32};
            gx_cache_set_tev_kcolor(GX_KCOLOR0, mode32_kcolor_zero);
        }
        {
            GXColor mode32_kcolor_one = {0x94, 0x00, 0x94, 0x94};
            gx_cache_set_tev_kcolor(GX_KCOLOR1, mode32_kcolor_one);
        }
        {
            GXColor mode32_kcolor_two = {0xCB, 0x00, 0x05, 0xCF};
            gx_cache_set_tev_kcolor(GX_KCOLOR2, mode32_kcolor_two);
        }
        {
            GXColor mode32_kcolor_three = {0x00, 0xFF, 0x00, 0x00};
            gx_cache_set_tev_kcolor(GX_KCOLOR3, mode32_kcolor_three);
        }
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
        gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA, GX_CH_RED);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
        draw_quad(corners, &effect->capture, &effect->copy);
        gx_cache_invalidate();
        break;

    case 33:
        work_color.a = 255 - screen_effect_type33_fade;
        { GXSetTevColor(GX_TEVREG0, work_color); }
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;

    case 34:
        screen_effect_begin_three_stages();
        gx_cache_set_tev_op(GX_TEVSTAGE0, GX_REPLACE);
        gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
        gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        { gx_cache_set_tev_kcolor(GX_KCOLOR0, work_color); }
        gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE2, GX_TEV_KCSEL_K0);
        gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_CPREV, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
        gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        gx_cache_set_num_tev_stages(3);
        gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
        draw_quad(corners, &effect->capture, &effect->copy);
        break;
    }
}

static inline BOOL is_in_unit_range(f32 v) {
    if (v > 1.0f) {
        return FALSE;
    }
    if (v < 0.0f) {
        return FALSE;
    }
    return TRUE;
}
void draw_quad(const Vec3 *corners, const ScreenCaptureRect *rect, ScreenRect *copy_rect) {
    f32 s[4];
    f32 t[4];
    s32 h;
    s32 y;
    s32 i;

    s[0] = s[3] = (rect->x - copy_rect->x) / (f32)copy_rect->width;
    s[1] = s[2] = (rect->x + rect->width - copy_rect->x) / (f32)copy_rect->width;
    t[0] = t[1] = ((s32)((rect->y * screen_get_xfb_height()) / 480.0f) - copy_rect->y) / (f32)copy_rect->height;
    h = (rect->height * screen_get_xfb_height()) / 480.0f;
    y = (rect->y * screen_get_xfb_height()) / 480.0f;
    t[2] = t[3] = (y + h - copy_rect->y) / (f32)copy_rect->height;

    for (i = 0; i < 4; i++) {
        if (!is_in_unit_range(s[i]) || !is_in_unit_range(t[i])) {
            OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(1939), "Error!: draw_quad   (s,t) is wrong\n");
        }
    }

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(corners[0].x + rect->offset_x, corners[0].y + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[0], t[0]);
    GXPosition3f32(corners[1].x + rect->offset_x, corners[1].y + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[1], t[1]);
    GXPosition3f32(corners[2].x + rect->offset_x, corners[2].y + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[2], t[2]);
    GXPosition3f32(corners[3].x + rect->offset_x, corners[3].y + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[3], t[3]);
}

void screen_effect_advance_frame(ScreenEffect *effect, u32 step) {
    u32 frame;
    f32 frame_f;
    frame = effect->frame + step;
    effect->frame = frame;
    frame_f = (s32)effect->frame;
    if (frame_f > 40.0f) {
        screen_effect_free(effect);
    }
}

void screen_effect_capture(s32 after_draw) {
    s32 mode;
    s32 captured;
    u8 i;
    u8 k;
    ScreenEffect *one_shot_effect;
    ScreenEffect *effect;

    captured = 0;
    if (after_draw != 0) {
        for (i = 0; i < 8U; i += 1) {
            one_shot_effect = &screen_effects[i];
            if (one_shot_effect->mode == SCREEN_EFFECT_CAPTURE_ONCE) {
                DCInvalidateRange(one_shot_effect->images[0], one_shot_effect->image_sizes[0]);
                screen_effect_capture_image(one_shot_effect, 0U);
                screen_effect_free(one_shot_effect);
                captured = 1;
            }
                    }
    }
    for (k = 0; k < 8U; k += 1) {
        effect = &screen_effects[k];
        mode = effect->mode;
        if ((mode != 0) && (effect->capture_disabled == 0)) {
            if (after_draw != 0) {
                switch (mode) {
                case 0xE:
                    screen_effect_capture_image(effect, 2U);
                    break;
                case SCREEN_EFFECT_GLOW:
                case SCREEN_EFFECT_GLOW_SMALL:
                    screen_effect_capture_image(effect, 0U);
                    screen_effect_capture_image(effect, 1U);
                    break;
                }
            } else {
                switch (mode) {
                case 16:
                case 25:
                case 26:
                case 27:
                case 28:
                case SCREEN_EFFECT_DISTORT:
                case 33:
                case SCREEN_EFFECT_DICE:
                    screen_effect_capture_image(effect, 0U);
                    break;
                case 14:
                case 30:
                    screen_effect_capture_image(effect, 0U);
                    screen_effect_capture_image(effect, 1U);
                    break;
                case 12:
                case 13:
                case 15:
                case 36:
                    screen_effect_capture_image(effect, 0U);
                    screen_effect_capture_image(effect, 1U);
                    screen_effect_capture_image(effect, 2U);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    if (effect->frame == 0) {
                        screen_effect_capture_image(effect, 0U);
                    }
                    break;
                case 8:
                case 9:
                case 10:
                case 11:
                    if (effect->frame == 0) {
                        screen_effect_capture_image(effect, 0U);
                    }
                    screen_effect_capture_image(effect, 1U);
                    break;
                case 34:
                    screen_effect_capture_image(effect, 2U);
                    screen_effect_draw_sphere_cull_front();
                    screen_effect_capture_image(effect, 0U);
                    screen_effect_draw_sphere_cull_back();
                    screen_effect_capture_image(effect, 1U);
                    break;
                }
            }
            captured = 1;
        }
            }
    if (captured != 0) {
        GXInvalidateTexAll();
    }
}

void screen_effect_capture_image(ScreenEffect *effect, u32 index) {
    u32 image_index = index & 0xFF;
    ScreenImageFormat *format = &screen_effect_image_formats[screen_effect_mode_images[effect->mode].format[image_index]];

    gx_cache_set_tex_copy_src(effect->copy.x, effect->copy.y, effect->copy.width, effect->copy.height);
    gx_cache_set_tex_copy_dst(effect->texture_width, effect->texture_height, format->copy, effect->capture.half_size & 0xFF);
    GXCopyTex(effect->images[image_index], 0);
}

u8 ScrefcSetMode(s32 mode, const ScreenCaptureRect *rect, s32 alloc_images) {
    ScreenEffect *effect;
    u8 i;
    u8 j;

    if (sSuspended != 0) {
        return 0xFF;
    }
    if (mode == 0 || mode >= SCREEN_EFFECT_MODES) {
        return 0xFF;
    }
    for (i = 0; i < 8; i++) {
        effect = &screen_effects[i];
        if (effect->mode == 0) {
            goto found;  /* fzgx-allow: S1 retail falls from the exhausted loop straight into OSPanic */
        }
    }
    OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2169), "Error!: ScrefcSetMode   Manager is Full\n");
found:
    screen_effect_reset(effect);
    effect->mode = mode;
    screen_effect_init_glow(effect->mode);
    ScrefcSetModeLocsize(effect, rect);
    screen_effect_calc_image_sizes(effect);
    for (j = 0; j < screen_effect_mode_images[effect->mode].count; j++) {
        if (alloc_images != 0) {
            screen_effect_alloc_image(effect, j);
            screen_effect_init_tex_obj(effect, j);
        } else {
            effect->images[j] = 0;
        }
    }
    screen_effect_image_noop();
    return i;
}

void screen_effect_reset(ScreenEffect *effect) {
    s32 value;

    effect->capture.offset_y = 0;
    effect->capture.offset_x = 0;
    effect->capture.y = 0;
    effect->capture.x = 0;
    effect->capture.width = 0x280;
    effect->capture.height = 0x1e0;
    effect->capture.half_size = 0;
    effect->copy.y = 0;
    effect->copy.x = 0;
    effect->texture_width = 0x280;
    effect->copy.width = 0x280;
    value = screen_get_efb_height();
    effect->texture_height = value;
    effect->copy.height = value;
    effect->mode = 0;
    effect->frame = 0;
    effect->scale = 1.0f;
    effect->callback = 0;
    effect->capture_disabled = 0;
    effect->images[0] = 0;
    effect->image_borrowed[0] = 0;
    effect->images[1] = 0;
    effect->image_borrowed[1] = 0;
    effect->images[2] = 0;
    effect->image_borrowed[2] = 0;
    effect->images[3] = 0;
    effect->image_borrowed[3] = 0;
    effect->images[4] = 0;
    effect->image_borrowed[4] = 0;
}

f32 ScrefcSetModeLocsize(ScreenEffect *effect, const ScreenCaptureRect *rect) {
    s32 a;
    s32 b;
    f32 scaled_height;
    s16 width;
    s16 height;
    if (rect != NULL) {
        if (rect->width <= 1 || rect->height <= 1) {
            OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2262), "Error!: ScrefcSetModeLocsize   Copy size is zero.\n");
        }
        effect->capture = *rect;
    } else {
        effect->capture.x = 0;
        effect->capture.y = 0;
        effect->capture.width = 640;
        effect->capture.height = 480;
        effect->capture.offset_x = 0;
        effect->capture.offset_y = 0;
        effect->capture.half_size = 0;
    }
    effect->copy.x = effect->capture.x;
    effect->copy.y = (s32)((effect->capture.y * ((screen_get_xfb_height()) & 0xFFFF)) / 480.0f);
    a = effect->copy.x;
    a = a - (((a & 1) ^ ((u32)a >> 31)) - ((u32)a >> 31));
    effect->copy.x = a;
    b = effect->copy.y;
    b = b - (((b & 1) ^ ((u32)b >> 31)) - ((u32)b >> 31));
    effect->copy.y = b;
    effect->copy.width = (effect->capture.width + effect->capture.x) - effect->copy.x;
    scaled_height = ((effect->capture.height + effect->capture.y) - effect->copy.y) * (((screen_get_xfb_height())) & 0xFFFF);
    effect->copy.height = (s32)(scaled_height / 480.0f);
    width = effect->copy.width;
    if ((width % 8) > 0) {
        width = (width / 8 + 1) * 8;
        effect->copy.width = width;
    }
    height = effect->copy.height;
    if ((height % 8) > 0) {
        height = (height / 8 + 1) * 8;
        effect->copy.height = height;
    }
    if (effect->capture.half_size != 0) {
        effect->texture_width = effect->copy.width / 2;
        effect->texture_height = effect->copy.height / 2;
    } else {
        effect->texture_width = effect->copy.width;
        effect->texture_height = effect->copy.height;
    }
    return scaled_height;
}

void screen_effect_calc_image_sizes(ScreenEffect *effect) {
    int i;

    for (i = 0; i < screen_effect_mode_images[effect->mode].count; i++) {
        effect->image_sizes[i] = GXGetTexBufferSize(
            effect->texture_width,
            effect->texture_height,
            screen_effect_image_formats[screen_effect_mode_images[effect->mode].format[i]].texture,
            0,
            0);
    }
}

void screen_effect_alloc_image(ScreenEffect *effect, u8 index)
{
    screen_effect_prev_heap = OSSetCurrentHeap(screen_effect_heap);

    effect->images[index] =
        alloc_from_heap(__OSCurrHeap, effect->image_sizes[index], (const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2329));

    effect->image_borrowed[index] = 0;

    OSSetCurrentHeap(screen_effect_prev_heap);
}

void screen_effect_init_tex_obj(ScreenEffect *effect, u8 index) {
    u32 i;
    u32 fmt;
    u32 w;
    u32 h;
    ScreenImageFormat *format;

    i = index & 0xFF;
    fmt = screen_effect_mode_images[effect->mode].format[i];
    format = &screen_effect_image_formats[fmt];
    if (fmt == 3) {
        w = 64;
        h = 64;
    } else if (fmt == 8) {
        w = effect->texture_width / 2;
        h = effect->texture_height / 2;
    } else {
        w = effect->texture_width;
        h = effect->texture_height;
    }
    if (fmt != 3) {
        GXInitTexObj(&effect->tex[i], effect->images[i], w, h, format->texture, SCREEN_GX_CLAMP, SCREEN_GX_CLAMP, 0);
    } else {
        GXInitTexObj(&effect->tex[i], effect->images[i], w, h, format->texture, SCREEN_GX_REPEAT, SCREEN_GX_REPEAT, 0);
    }
    GXInitTexObjLOD(&effect->tex[i], SCREEN_GX_LINEAR, SCREEN_GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, SCREEN_GX_ANISO_1);
}

void screen_effect_set_capture_disabled(u8 slot, u8 value) {
    ScreenEffect *effect =
        &screen_effects[slot];

    if (effect->mode != 0) {
        effect->capture_disabled = value;
    }
}

void screen_effect_free_all(void) {
    u8 i;
    ScreenEffect *effect;

    for (i = 0; i < 8; i++) {
        effect = &screen_effects[i];
        if (effect->mode != 0) {
            screen_effect_free(effect);
        }
    }
}

// Clears the active screen-effect state and resets its rendering parameters.
void screen_effect_free(ScreenEffect *effect) {
    u8 i;

    screen_effect_prev_heap = OSSetCurrentHeap(screen_effect_heap);
    for (i = 0; i < screen_effect_mode_images[effect->mode].count; i++) {
        if (effect->image_borrowed[i] == 0) {
            alloc_free_to_heap(__OSCurrHeap, effect->images[i], (const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2465));
            effect->images[i] = 0;
        }
    }
    OSSetCurrentHeap(screen_effect_prev_heap);
    screen_effect_reset(effect);
    screen_effect_image_noop();
}

void screen_effect_image_noop(void) {
}

void screen_effect_init_glow(s32 mode) {
    
    if (mode == SCREEN_EFFECT_GLOW_RANDOM) {
        u32 v;
        u32 r;
        r = game_rand_seed * 0x676A4B6B + 0x33CB;
        v = (r >> 16) & 0x7FFF;
        game_rand_seed = r;
        screen_effect_glow_threshold = screen_effect_glow_threshold_presets[v % 5];
        mode = SCREEN_EFFECT_GLOW;
    } else if (mode >= SCREEN_EFFECT_GLOW_PRESET && mode < SCREEN_EFFECT_GLOW) {
        u32 v = mode - SCREEN_EFFECT_GLOW_PRESET;
        screen_effect_glow_threshold = screen_effect_glow_threshold_presets[v % 5];
        mode = SCREEN_EFFECT_GLOW;
    }
    if (mode == SCREEN_EFFECT_GLOW) {
        screen_effect_glow_scale_x = 1.0f;
        screen_effect_glow_scale_y = 1.0f;
    }
    if (mode != SCREEN_EFFECT_GLOW_SMALL) return;
    screen_effect_glow_threshold.r = 48;
    screen_effect_glow_scale_x = 0.95f;
    screen_effect_glow_scale_y = 0.95f;
    screen_effect_glow_threshold.g = 48;
    screen_effect_glow_threshold.b = 40;
    screen_effect_glow_threshold.a = 32;
}

void screen_effect_draw_glow(void) {
    s32 color_a;
    s32 dst_factor;
    f32 half, half_width, half_height, tex_s0, tex_t0, tex_s1, tex_t1;
    u32 efb_height;
    f32 zero, quad_min, screen_width, screen_height;
    f32 viewport[6];
    u16 raw_efb_height;
    gx_cache_set_tev_kcolor(GX_KCOLOR0, screen_effect_glow_threshold);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(2);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_KONST, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, 1, GX_TEVPREV);
    gx_cache_set_tev_direct(GX_TEVSTAGE1);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE1, GX_TEV_KASEL_1);
    color_a = GX_CC_ZERO;
    gx_cache_set_tev_color_in(GX_TEVSTAGE1, color_a, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_KONST, GX_CA_ZERO, GX_CA_APREV, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gxutil_set_fog_enable(0);
    dst_factor = GX_BL_INVSRCALPHA;
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, dst_factor, GX_LO_CLEAR);
    gx_cache_set_cull_mode(GX_CULL_BACK);
    half = 0.5f;
    half_width = half * screen_effect_glow_scale_x;
    half_height = half * screen_effect_glow_scale_y;
    tex_s0 = half - half_width;
    tex_t0 = half - half_height;
    tex_s1 = half + half_width;
    tex_t1 = half + half_height;
    GXGetViewportv(viewport);
    raw_efb_height = screen_get_efb_height();
    efb_height = raw_efb_height & 0xFFFF;
    zero = 0.0f;
    GXSetViewport(zero, zero, 640.0f, efb_height, zero, 1.0f);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    quad_min = 0.0f;
    screen_width = 640.0f;
    screen_height = 480.0f;
    GXPosition3f32(quad_min, quad_min, 0.0f);
    GXTexCoord2f32(tex_s0, tex_t0);
    GXPosition3f32(screen_width, quad_min, 0.0f);
    GXTexCoord2f32(tex_s1, tex_t0);
    GXPosition3f32(screen_width, screen_height, 0.0f);
    GXTexCoord2f32(tex_s1, tex_t1);
    GXPosition3f32(quad_min, screen_height, 0.0f);
    GXTexCoord2f32(tex_s0, tex_t1);
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
}

void screen_effect_setup_noise(ScreenEffect *effect) {
    screen_effect_setup_noise_tev();
    screen_effect_load_noise_mtx();
    noise_update(effect);
}

void screen_effect_setup_noise_tev(void) {
    gx_cache_set_cull_mode(GX_CULL_BACK);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, 0, GX_PTIDENTITY);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(1);
    gx_cache_set_num_chans(0);
    gx_cache_set_ind_tex_order(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP1);
    gx_cache_set_tev_ind_warp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, 1, 0, GX_ITM_0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_op(GX_TEVSTAGE0, GX_REPLACE);
}

void screen_effect_load_noise_mtx(void) {
    Mtx first;
    Mtx second;
    f32 values[6];

    mathutil_mtx_from_identity(first);
    values[0] = 0.5f * first[0][0];
    values[1] = 0.5f * first[0][1];
    values[2] = 0.0f;
    values[3] = 0.5f * first[1][0];
    values[4] = 0.5f * first[1][1];
    values[5] = 0.0f;
    gx_cache_set_ind_tex_mtx(GX_ITM_0, values, 1);
    gx_cache_set_ind_tex_coord_scale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    mathutil_mtx_from_identity(second);
    GXLoadTexMtxImm(second, GX_TEXMTX0, GX_MTX2x4);
}

void noise_update(ScreenEffect *work) {
    u16 shift;
    s32 i;
    s32 texture_size;
    s32 y;
    s32 x;
    s32 offset;
    s32 row;
    s8 dx;
    s8 dy;
    f32 depth = 30.0f;

    shift = 0;
    for (i = 1, texture_size = 2; i <= 10; i++, texture_size <<= 1) {
        if (texture_size == 64) {
            shift = i;
        }
    }
    if (shift == 0) {
        OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2847), "Error!:noise_update");
    }

    for (y = 0; y < 64; y++) {
        {
            s32 range = screen_effect_noise_size[0];
            row = rand15() % (range * 2 + 1) - range;
        }
        for (x = 0; x < 64; x++) {
            switch (screen_effect_noise_type) {
            case 0:
                dx = row;
                dy = 0;
                break;
            case 1:
                dx = row;
                dy = 0;
                break;
            case 2: {
                s32 range = screen_effect_noise_size[0];
                dx = rand15() % (range * 2 + 1) - range;
                dy = rand15() % (range * 2 + 1) - range;
                break;
            }
            case 3: {
                s32 shift_x = MIN(127.0f, ((work->frame * 2) % 64) * (0.2f * PPC_ABS(y % 16 - 8)));
                if (y % 32 < 16) {
                    dx = shift_x;
                    dy = 0;
                } else {
                    dx = -shift_x;
                    dy = 0;
                }
                break;
            }
            case 4: {
                s8 strength = CLAMP_LOW_FIRST((320.0f - x) / 4.0f, -128.0f, 127.0f);
                dx = CLAMP_LOW_FIRST(strength * (30 - work->frame) * (0.3 + 0.2f * PPC_ABS(y % 16 - 8)), -128.0, 127.0);
                dy = 0;
                break;
            }
            case 5: {
                s16 size = screen_effect_noise_size[0] * 2;
                s16 cell_x = size / 2 + size * (x / size);
                s16 cell_y = size / 2 + size * (y / size);
                s32 offset_x;
                s32 offset_y;
                if (cell_x - x < -128) offset_x = -128; else offset_x = MIN(127, cell_x - x);
                dx = offset_x;
                if (cell_y - y < -128) offset_y = -128; else offset_y = MIN(127, cell_y - y);
                dy = offset_y;
                break;
            }
            case 6: {
                s16 size = screen_effect_noise_size[0];
                s16 cell_x;
                s16 cell_y;
                if ((y / size) % 2 != 0) {
                    cell_x = size / 2 + size * (x / size);
                } else {
                    cell_x = size * ((x - size / 2) / size);
                }
                cell_y = size / 2 + size * (y / size);
                dx = cell_x - x + rand15() % (size * 2) - size;
                dy = cell_y - y + rand15() % (size * 2) - size;
                break;
            }
            case 7: {
                s16 size = screen_effect_noise_size[0];
                s32 jitter_x = rand15() % (size / 2);
                s32 jitter_y = rand15() % (size / 2);
                s32 quarter = size / 4;
                s16 moved_x = x + jitter_x - quarter;
                s16 moved_y = y + jitter_y - quarter;
                s16 cell_x;
                s16 cell_y;
                if ((moved_y / size) % 2 != 0) {
                    cell_x = size / 2 + size * (moved_x / size);
                } else {
                    cell_x = size * ((moved_x - size / 2) / size);
                }
                cell_y = size / 2 + size * (moved_y / size);
                dx = cell_x - moved_x;
                dy = cell_y - moved_y;
                break;
            }
            case 8: {
                f32 curvature = -depth / 1024.0f;
                f32 left_slope = curvature * (x - 32.0f);
                f32 left_height = depth + left_slope * (x - 32.0f);
                f32 right_slope = curvature * ((x + 1) - 32.0f);
                f32 right_height = depth + right_slope * ((x + 1) - 32.0f);
                s32 slope_angle = mathutil_atan(right_height - left_height);
                dx = -left_height * mathutil_tan((s16)(slope_angle - (s32)mathutil_asin(1.46f * mathutil_sin(slope_angle))));
                dy = 0;
                break;
            }
            case 9:
            default:
                dx = 0;
                dy = 0;
                break;
            }
            offset = ((((x & 3) | ((x >> 2) << 4)) | ((y & 3) << 2)) | ((y >> 2) << (shift + 2))) * 2;
            ((u8 *)work->images[1])[offset] = dx + 0x80;
            ((u8 *)work->images[1])[offset + 1] = dy + 0x80;
        }
    }
    DCFlushRange(work->images[1], 0x2000);
}

void screen_effect_set_distort_tex(GXTexObj *obj) {
    screen_effect_distort_tex = obj;
    GXInitTexObj(screen_effect_distort_tex, (void *)(uintptr_t)GXGetTexObjData(screen_effect_distort_tex), GXGetTexObjWidth(screen_effect_distort_tex),
                 GXGetTexObjHeight(screen_effect_distort_tex), GXGetTexObjFmt(obj), SCREEN_GX_REPEAT,
                 SCREEN_GX_REPEAT, 0);
    GXInitTexObjLOD(screen_effect_distort_tex, SCREEN_GX_LINEAR, SCREEN_GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0,
                    SCREEN_GX_ANISO_1);
}

void screen_effect_draw_depth_grid(const Vec3 *corners, const ScreenCaptureRect *rect, const ScreenRect *copy_rect) {
    f32 s[4];
    f32 t[4];
    s32 j;
    s32 i;
    f32 vx[4];
    f32 vy[4];
    f32 vs[4];
    f32 vt[4];
    u8 top_left_alpha;
    u8 top_right_alpha;
    u8 bottom_right_alpha;
    u8 bottom_left_alpha;

    if (!sGridInit) {
        sGridNode.count = 66;
        sGridNode.points = sGridElems;
        for (i = 0; i <= 5; i++) {
            for (j = 0; j <= 10; j++) {
                sGridNode.points[i * 11 + j].x = 639.0f * (corners[0].x * (10 - j) / 10.0f + corners[1].x * j / 10.0f) / 640.0f;
                sGridNode.points[i * 11 + j].y = (corners[0].y * (5 - i) / 5.0f + corners[3].y * i / 5.0f) * (screen_get_xfb_height() - 1) / 480.0f;
                sGridNode.points[i * 11 + j].depth = 0;
            }
        }
        sGridInit = 1;
    }

    peek_z_add_node(&sGridNode);

    s[0] = s[3] = (rect->x - copy_rect->x) / (f32)copy_rect->width;
    s[1] = s[2] = (rect->x + rect->width - copy_rect->x) / (f32)copy_rect->width;
    t[0] = t[1] = ((s32)((rect->y * screen_get_xfb_height()) / 480.0f) - copy_rect->y) / (f32)copy_rect->height;
    t[2] = t[3] = ((s32)((rect->y * screen_get_xfb_height()) / 480.0f) + (s32)((rect->height * screen_get_xfb_height()) / 480.0f) - copy_rect->y) / (f32)copy_rect->height;

    for (i = 0; i < 4; i++) {
        if (!is_in_unit_range(s[i]) || !is_in_unit_range(t[i])) {
            OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(3108), "Error!: draw_quad   (s,t) is wrong\n");
        }
    }

    for (i = 0; i <= 5; i++) {
        for (j = 0; j <= 10; j++) {
            if (i != 5) {
                sGridDepth[i * 11 + j] += 0.2f * (s32)(sGridNode.points[i * 11 + j].depth - sGridDepth[i * 11 + j]);
            } else {
                sGridDepth[i * 11 + j] = 0;
            }
        }
    }

    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_CLR0) | GX_VA_BIT(GX_VA_TEX0));
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 10; j++) {
            vx[0] = vx[3] = rect->offset_x + corners[0].x * (10 - j) / 10.0f + corners[1].x * j / 10.0f;
            vx[1] = vx[2] = rect->offset_x + corners[0].x * (10 - (j + 1)) / 10.0f + corners[1].x * (j + 1) / 10.0f;
            vy[0] = vy[1] = rect->offset_y + corners[0].y * (5 - i) / 5.0f + corners[3].y * i / 5.0f;
            vy[2] = vy[3] = rect->offset_y + corners[0].y * (5 - (i + 1)) / 5.0f + corners[3].y * (i + 1) / 5.0f;
            vs[0] = vs[3] = s[0] * (10 - j) / 10.0f + s[1] * j / 10.0f;
            vs[1] = vs[2] = s[0] * (10 - (j + 1)) / 10.0f + s[1] * (j + 1) / 10.0f;
            vt[0] = vt[1] = t[0] * (5 - i) / 5.0f + t[3] * i / 5.0f;
            vt[2] = vt[3] = t[0] * (5 - (i + 1)) / 5.0f + t[3] * (i + 1) / 5.0f;
            top_left_alpha = screen_effect_depth_to_alpha(sGridDepth[i * 11 + j]);
            top_right_alpha = screen_effect_depth_to_alpha(sGridDepth[i * 11 + (j + 1)]);
            bottom_right_alpha = screen_effect_depth_to_alpha(sGridDepth[(i + 1) * 11 + (j + 1)]);
            bottom_left_alpha = screen_effect_depth_to_alpha(sGridDepth[(i + 1) * 11 + j]);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(vx[0], vy[0], 0.0f);
            GXColor4u8(0, 0, 0, top_left_alpha);
            GXTexCoord2f32(vs[0], vt[0]);
            GXPosition3f32(vx[1], vy[1], 0.0f);
            GXColor4u8(0, 0, 0, top_right_alpha);
            GXTexCoord2f32(vs[1], vt[1]);
            GXPosition3f32(vx[2], vy[2], 0.0f);
            GXColor4u8(0, 0, 0, bottom_right_alpha);
            GXTexCoord2f32(vs[2], vt[2]);
            GXPosition3f32(vx[3], vy[3], 0.0f);
            GXColor4u8(0, 0, 0, bottom_left_alpha);
            GXTexCoord2f32(vs[3], vt[3]);
        }
    }
    gxutil_draw_noop();

    for (i = 0; i <= 5; i++) {
        for (j = 0; j <= 10; j++) {
            sGridNode.points[i * 11 + j].depth = 0;
        }
    }
}

u8 screen_effect_depth_to_alpha(u32 depth) {
    s32 alpha;

    alpha = 0.1422991f * (s32)((depth - 0x1000000) + 2048);
    return alpha < 0 ? 0 : (alpha <= 255 ? alpha : 0xff);
}

void screen_effect_draw_sphere_cull_front(void)
{
    Vec3 pos = { 0.0f, 0.0f, 0.0f };
    Vec3 scale = { 20.0f, 20.0f, 20.0f };

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    scale.x = 20.0f;
    scale.y = 20.0f;
    scale.z = 20.0f;
    gx_cache_set_cull_mode(GX_CULL_FRONT);
    gxutil_load_pos_nrm_mtxA();
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&pos);
    mathutil_mtxA_scale(&scale);
    gxutil_load_pos_nrm_mtxA();
    GXDrawSphere(10, 10);
}

void screen_effect_draw_sphere_cull_back(void)
{
    Vec3 pos = { 0.0f, 0.0f, 0.0f };
    Vec3 scale = { 20.0f, 20.0f, 20.0f };
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    scale.x = 20.0f;
    scale.y = 20.0f;
    scale.z = 20.0f;
    gx_cache_set_cull_mode(GX_CULL_BACK);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&pos);
    mathutil_mtxA_scale(&scale);
    gxutil_load_pos_nrm_mtxA();
    GXDrawSphere(10, 10);
}

// Stops all screen effects and lets two frames pass.
void screen_effect_suspend(void) {
    int i;

    sSuspended = 1;
    for (i = 0; i < 2; i++) {
        av_frame_wait_draw_done();
        av_frame_show_buffer();
        av_frame_begin();
    }
}

// Lets them draw again.
void screen_effect_resume(void) {
    sSuspended = 0;
}

void stage_reset(void) {
    stage_init_objects();
    stage_init_fog();
    stage_find_course_map_model();
    background_init();
    stage_state.frame = 0;
}
