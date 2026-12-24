/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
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
#include "font.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
#include "dolphin/hw_regs.h"
#include "dolphin/GXVert.h"
#include "game/rand.h"
#include "rel/main_rel/background_api.h"




typedef struct {
    s16 x, y;
    s16 width, height;
    s16 offset_x, offset_y;
    s32 half_size;
} ScreenCaptureRect;

CHECK_SIZE(ScreenCaptureRect, 0x10);


typedef struct ScreenQuadRect {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s16 offset_x;
    s16 offset_y;
} ScreenQuadRect;

typedef struct ScreenCopyRect {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} ScreenCopyRect;

typedef struct {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s16 offset_x;
    s16 offset_y;
} DepthGridRect;

typedef struct {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} DepthGridCopyRect;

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

typedef struct ScreenEffectTexObjData {
    u32 texture_filter;
    u32 texture_lod;
    u32 texture_size;
    u32 texture_address;
    u32 user_data;
    u32 texture_format;
    u32 tlut_name;
    u16 texture_tile_count;
    u8 texture_tile_type;
    u8 texture_flags;
} ScreenEffectTexObj;

/* One of the eight screen effects, screen_effects. */
typedef struct ScreenEffect {
    ScreenEffectTexObj tex[5];
    void *images[5];      /* 0xA0 */
    u32 image_sizes[5];   /* 0xB4 */
    s32 image_borrowed[5]; /* 0xC8: the image belongs to the caller and is not freed */
    s32 mode;             /* 0xDC: 0 when the entry is free */
    s32 frame;            /* 0xE0 */
    f32 scale;
    ScreenCaptureRect capture; /* 0xE8 */
    s16 copy_x, copy_y;   /* 0xF8 */
    s16 copy_width, copy_height;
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

typedef struct ScreenEffectNoiseView {
    u8 pad_0[0xA0];
    uintptr_t images[2]; /* two texture buffers, as integers: retail adds the offset to the address */
    u8 pad_A8[0x38];
    s32 frame;
} ScreenEffectNoiseView;


extern void screen_effect_reset(ScreenEffect *effect);
extern void sprite_begin_draw(void);
extern void sprite_set_projection(s32 perspective);
extern void sprite_end_draw(void);
extern void screen_effect_load_tex_objs(ScreenEffect *effect);
extern void * screen_effect_draw(ScreenEffect *);
#include "mathutil_data.h"
#include "game/game_main.h"
extern void draw_quad(const f32 *pos, const ScreenQuadRect *rect, ScreenCopyRect *copy_rect);
extern void screen_effect_advance_frame(ScreenEffect *, u32);
extern void screen_effect_free();
extern void screen_effect_draw_glow(void);
extern void screen_effect_setup_noise(void *effect);
extern void screen_effect_draw_depth_grid(const f32 *pos, const DepthGridRect *rect, const DepthGridCopyRect *copy_rect);
extern void sprite_load_mask_stage(FontDrawPacket *packet, u32 tev_stage, u32 tex_coord, u32 tex_map, u32 tex_mtx);
extern void mathutil_mtxA_rotate_z(s32);
extern void GXSetTevColor(s32 id, GXColor color);
extern void GXSetTevColorS10(s32 id, GXColorS10 color);
extern void gx_cache_invalidate(void);
extern void gx_cache_set_tev_swap_mode_table(s32 index, s32 red, s32 green, s32 blue, s32 alpha);
extern void gx_cache_set_tev_kcolor(s32 index, GXColor color);
extern void gx_cache_set_ind_tex_order(s32 stage, s32 coord, s32 map);
extern void gx_cache_set_ind_tex_coord_scale(s32 index, s32 s, s32 t);
extern void gx_cache_set_ind_tex_mtx(int index, void *offset, s8 value);
extern void gx_cache_set_tev_ind_warp(s32 stage, s32 indStage, u8 signedOffset, u8 replace, s32 matrix);
extern void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
extern u16 screen_get_xfb_height(void);
extern void screen_effect_capture_image(ScreenEffect *, u32);
extern void screen_effect_draw_sphere_cull_front(void);
extern void screen_effect_draw_sphere_cull_back();
extern void GXCopyTex(void* dest, u8 clear);
extern void gx_cache_set_tex_copy_src();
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
extern u16 screen_get_efb_height(void);
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern u32 game_rand_seed;
extern void screen_effect_setup_noise_tev(void);
extern void screen_effect_load_noise_mtx(void);
extern void noise_update(ScreenEffectNoiseView *work);
#ifdef __MWERKS__
extern s32 mathutil_atan(f32);
#else
extern s16 mathutil_atan(f32);
#endif
extern f32 mathutil_sin(s32);
extern s16 mathutil_asin(f32 x);
extern u32 GXGetTexObjFmt(void *obj);
extern u16 GXGetTexObjHeight(ScreenEffectTexObj *obj);
extern u16 GXGetTexObjWidth(ScreenEffectTexObj *obj);
extern u32 GXGetTexObjData(ScreenEffectTexObj *obj);
extern u8 screen_effect_depth_to_alpha(u32);
extern void GXDrawSphere(u8 numMajor, u8 numMinor);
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
uintptr_t screen_effect_heap_block = 0;
u32 screen_effect_heap_size = 0; /* no retained code reads this word */
u32 screen_effect_heap = 0;
u32 screen_effect_prev_heap = 0;
ScreenEffect screen_effects[8];
static u8 sSuspended;
static FontDrawPacket sPacket;
static ScreenEffectTexObj *screen_effect_distort_tex;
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
   (0x6C8E0) have no other user, screen_effect_free_heap frees the block it allocates, and screen_effect_alloc_image and screen_effect_free run in the heap it
   creates. face_create_heap in face.c is its twin for the face windows. The original line numbers are not known. */
void screen_effect_create_heap(u32 size) {
    if (screen_effect_heap_block != 0) {
        OSPanic((const char *)screen_effect_str_screen_effect_c, 369, screen_effect_str_cant_double_create_heap);
    }
    screen_effect_heap_size = size;
    screen_effect_heap_block = (uintptr_t)alloc_from_heap(__OSCurrHeap, size, (const char *)screen_effect_str_screen_effect_c, 372);
    {
        extern int OSCreateSubHeap(void *start, void *end);
        screen_effect_heap = OSCreateSubHeap((void *)screen_effect_heap_block, (void *)(screen_effect_heap_block + screen_effect_heap_size));
    }
}

void screen_effect_free_heap(void) {
    if (screen_effect_heap_block != 0) {
        alloc_free_to_heap(__OSCurrHeap, (void *)screen_effect_heap_block, (const char *)screen_effect_str_screen_effect_c, 0xf9);
        screen_effect_heap_block = 0;
    }
}

void screen_effect_set_image(u8 slot, u8 index, void *image) {
    ScreenEffect *object;

    object = &screen_effects[slot];
    screen_effect_check_image_index(slot, index);
    object->images[index] = image;
    object->image_borrowed[index] = 1;
    screen_effect_init_tex_obj((ScreenEffect *)object, index);
    screen_effect_image_noop();
}

// Returns the texture object of one image.
void *screen_effect_get_tex_obj(u8 slot, u8 index) {
    screen_effect_check_image_index(slot, index);
    return &screen_effects[slot].tex[index];
}

// Sets the function called after the draw.
void screen_effect_set_callback(u8 slot, void (*callback)(void *)) {
    ScreenEffect *entry;

    screen_effect_check_image_index(slot, 0);
    entry = &screen_effects[slot];
    entry->callback = callback;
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
ScreenEffectImages screen_effect_mode_images[38] = {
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
char screen_effect_str_wrong_value[] = "Error! : Wrong Value.";
void screen_effect_check_image_index(u8 slot, u8 index) {
    u32 slot_index;
    s32 mode;
    s32 image_index;
    s32 last_index;
    ScreenEffect *obj;
    ScreenEffectImages *table;
    s32 valid;
    slot_index = (slot & 0xFF);
    obj = &screen_effects[slot_index];
    if (slot_index <= 7) {
        mode = obj->mode;
        image_index = (index & 0xFF);
        table = screen_effect_mode_images;
        last_index = table[mode].count - 1;
        valid = image_index <= last_index;
        if (valid != 0U && mode != 0) return;
    }
    OSPanic((const char *)screen_effect_str_screen_effect_c, 394, screen_effect_str_wrong_value);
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
    u8 *base;
    ScreenEffect *obj;
    void *result;

    if (sSuspended == 0) {
        sprite_begin_draw();
        sprite_set_projection(0);
        base = (u8 *)screen_effects;
        for (i = 0; i < 8; i++) {
            obj = (ScreenEffect *)(base + i * sizeof(ScreenEffect));
            if (obj->mode != 0) {
                if (obj->mode == 0xe && obj->frame == 0) {
                    obj->frame = obj->frame + 1;
                } else {
                    screen_effect_load_tex_objs(obj);
                    result = screen_effect_draw(obj);
                    if (obj->callback != 0) {
                        obj->callback(result);
                    }
                }
            }
        }
        sprite_end_draw();
    }
}

void screen_effect_load_tex_objs(ScreenEffect *effect) {
    int index;
    u8 *entry;
    int i;

    entry = (u8 *)effect;
    i = 0;
    index = 0;
    while (i < screen_effect_mode_images[effect->mode].count) {
        gx_cache_load_tex_obj(entry, index);
        index++;
        entry += 0x20;
        i++;
    }
}

struct ScreenQuadRect;
struct ScreenCopyRect;

/* The four vec3 rows and the colour/scratch words are members of a single
   aggregate each in the original; splitting them changes the stack layout. */
#define top_left vbuf
#define top_right (vbuf + 3)
#define bottom_right (vbuf + 6)
#define bottom_left (vbuf + 9)

void *screen_effect_draw(ScreenEffect *effect)
{
    f32 vbuf[12];
    f32 mode15_identity_mtx[12];
    f32 mode36_identity_mtx[12];
    f32 mode29_tex_mtx[12];
    f32 mode15_ind_mtx[6];
    f32 mode36_ind_mtx[6];
    f32 mode29_ind_mtx[6];
    GXColor work_color = {0xFF,0xFF,0xFF,0xFF};
    GXColor white_or_kcolor;
    s32 step;
    s32 flag;
    s32 i;
    s32 id;

    f32 w;


    step = 0;
    flag = 0;
    i = 0;
    id = 0;


    { const GXColor initial = {0xFF,0xFF,0xFF,0xFF}; white_or_kcolor = initial; }
    bottom_left[0] = 0.0f;
    top_left[0] = 0.0f;
    w = effect->capture.width;
    top_right[1] = 0.0f;
    top_left[1] = 0.0f;
    bottom_right[0] = w;
    top_right[0] = w;
    w = effect->capture.height;
    bottom_left[1] = w;
    bottom_right[1] = w;

    switch (effect->mode) {
    case 0:
    case 37:
        break;
    case 3:
        step = 4;
        goto common012; /* MF: three D-C entry points share this tail in retail. */
    case 2:
        step = 2;
        goto common012; /* MF: same shared tail. */
    case 1:
        step = 1;
    common012:
        work_color.a = (255.0f - (effect->frame * 255) / 40.0f);
        GXSetTevColor(1, work_color);
        screen_effect_advance_frame(effect, step);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 4:
        if (effect->frame == 0)
            effect->scale = 1.0f;
        top_left[0] = bottom_left[0] = -(0.5f * effect->capture.width) * effect->scale;
        top_right[0] = bottom_right[0] = (0.5f * effect->capture.width) * effect->scale;
        top_left[1] = top_right[1] = -(0.5f * effect->capture.height) * effect->scale;
        bottom_right[1] = bottom_left[1] = (0.5f * effect->capture.height) * effect->scale;
        mathutil_mtxA_from_identity();
        top_left[0] = top_left[0] + 0.5f * effect->capture.width;
        top_right[0] = top_right[0] + 0.5f * effect->capture.width;
        bottom_right[0] = bottom_right[0] + 0.5f * effect->capture.width;
        bottom_left[0] = bottom_left[0] + 0.5f * effect->capture.width;
        top_left[1] = top_left[1] + 0.5f * effect->capture.height;
        top_right[1] = top_right[1] + 0.5f * effect->capture.height;
        bottom_right[1] = bottom_right[1] + 0.5f * effect->capture.height;
        bottom_left[1] = bottom_left[1] + 0.5f * effect->capture.height;
        effect->frame++;
        effect->scale -= 0.025f;
        if (effect->scale < 0.025f)
            screen_effect_free(effect);
        GXSetTevColor(1, work_color);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 5:
        if (effect->frame == 0)
            effect->scale = 1.0f;
        top_left[0] = bottom_left[0] = -(0.5f * effect->capture.width) * effect->scale;
        top_right[0] = bottom_right[0] = (0.5f * effect->capture.width) * effect->scale;
        top_left[1] = top_right[1] = -(0.5f * effect->capture.height) * effect->scale;
        bottom_right[1] = bottom_left[1] = (0.5f * effect->capture.height) * effect->scale;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z((-(40.96f * (effect->frame * effect->frame))));
        mathutil_mtxA_tf_point(top_left, top_left);
        mathutil_mtxA_tf_point(top_right, top_right);
        mathutil_mtxA_tf_point(bottom_right, bottom_right);
        mathutil_mtxA_tf_point(bottom_left, bottom_left);
        top_left[0] = top_left[0] + 0.5f * effect->capture.width;
        top_right[0] = top_right[0] + 0.5f * effect->capture.width;
        bottom_right[0] = bottom_right[0] + 0.5f * effect->capture.width;
        bottom_left[0] = bottom_left[0] + 0.5f * effect->capture.width;
        top_left[1] = top_left[1] + 0.5f * effect->capture.height;
        top_right[1] = top_right[1] + 0.5f * effect->capture.height;
        bottom_right[1] = bottom_right[1] + 0.5f * effect->capture.height;
        bottom_left[1] = bottom_left[1] + 0.5f * effect->capture.height;
        effect->frame++;
        effect->scale -= 0.025f;
        if (effect->scale < 0.025f)
            screen_effect_free(effect);
        GXSetTevColor(1, work_color);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 6:
        top_left[0] = bottom_left[0] = effect->frame * ((-effect->capture.width) / 40.0f);
        top_right[0] = bottom_right[0] = effect->capture.width + effect->frame * ((-effect->capture.width) / 40.0f);
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(1, work_color);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 7:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z((-(409.6f * effect->frame)));
        mathutil_mtxA_tf_point(top_left, top_left);
        mathutil_mtxA_tf_point(top_right, top_right);
        mathutil_mtxA_tf_point(bottom_right, bottom_right);
        mathutil_mtxA_tf_point(bottom_left, bottom_left);
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(1, work_color);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 8:
        if (effect->frame == 0)
            effect->scale = 0.0f;
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 0, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        top_left[0] = bottom_left[0] = -(0.5f * effect->capture.width) * effect->scale;
        top_right[0] = bottom_right[0] = (0.5f * effect->capture.width) * effect->scale;
        top_left[1] = top_right[1] = -(0.5f * effect->capture.height) * effect->scale;
        bottom_right[1] = bottom_left[1] = (0.5f * effect->capture.height) * effect->scale;
        top_left[0] = top_left[0] + 0.5f * effect->capture.width;
        top_right[0] = top_right[0] + 0.5f * effect->capture.width;
        bottom_right[0] = bottom_right[0] + 0.5f * effect->capture.width;
        bottom_left[0] = bottom_left[0] + 0.5f * effect->capture.width;
        top_left[1] = top_left[1] + 0.5f * effect->capture.height;
        top_right[1] = top_right[1] + 0.5f * effect->capture.height;
        bottom_right[1] = bottom_right[1] + 0.5f * effect->capture.height;
        bottom_left[1] = bottom_left[1] + 0.5f * effect->capture.height;
        effect->frame++;
        effect->scale += 0.025f;
        if (effect->scale > 1.0f)
            effect->scale = 1.0f;
        if (effect->frame > 40.0f)
            screen_effect_free(effect);
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 1, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 9:
        if (effect->frame == 0)
            effect->scale = 0.0f;
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 0, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        top_left[0] = bottom_left[0] = -(0.5f * effect->capture.width) * effect->scale;
        top_right[0] = bottom_right[0] = (0.5f * effect->capture.width) * effect->scale;
        top_left[1] = top_right[1] = -(0.5f * effect->capture.height) * effect->scale;
        bottom_right[1] = bottom_left[1] = (0.5f * effect->capture.height) * effect->scale;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z((-(40.96f * ((40.0f - effect->frame) * (40.0f - effect->frame)))));
        mathutil_mtxA_tf_point(top_left, top_left);
        mathutil_mtxA_tf_point(top_right, top_right);
        mathutil_mtxA_tf_point(bottom_right, bottom_right);
        mathutil_mtxA_tf_point(bottom_left, bottom_left);
        top_left[0] = top_left[0] + 0.5f * effect->capture.width;
        top_right[0] = top_right[0] + 0.5f * effect->capture.width;
        bottom_right[0] = bottom_right[0] + 0.5f * effect->capture.width;
        bottom_left[0] = bottom_left[0] + 0.5f * effect->capture.width;
        top_left[1] = top_left[1] + 0.5f * effect->capture.height;
        top_right[1] = top_right[1] + 0.5f * effect->capture.height;
        bottom_right[1] = bottom_right[1] + 0.5f * effect->capture.height;
        bottom_left[1] = bottom_left[1] + 0.5f * effect->capture.height;
        effect->frame++;
        effect->scale += 0.025f;
        if (effect->scale > 1.0f)
            effect->scale = 1.0f;
        if (effect->frame > 40.0f)
            screen_effect_free(effect);
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 1, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 10:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 0, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        top_left[0] = bottom_left[0] = (40.0f - effect->frame) * ((-effect->capture.width) / 40.0f);
        top_right[0] = bottom_right[0] = effect->capture.width + (40.0f - effect->frame) * ((-effect->capture.width) / 40.0f);
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 1, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 11:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 0, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_z((-(409.6f * (40.0f - effect->frame))));
        mathutil_mtxA_tf_point(top_left, top_left);
        mathutil_mtxA_tf_point(top_right, top_right);
        mathutil_mtxA_tf_point(bottom_right, bottom_right);
        mathutil_mtxA_tf_point(bottom_left, bottom_left);
        screen_effect_advance_frame(effect, 1);
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_order(0, 0, 1, 255);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 12:
    case 13:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        work_color.a = 0xff;
        flag = (effect->mode == 12);
        GXSetTevColor(2, work_color);
        work_color.a = flag ? 0xfe : 0xff;
        GXSetTevColor(1, work_color);
        mathutil_mtxA_from_identity();
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 30, 1);
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 33, 1);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 36, 1);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 39, 1);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(0x2200);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(5);
        gx_cache_set_num_tev_stages(6);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 30, 0, 125);
        gx_cache_set_tex_coord_gen2(1, 1, 4, 33, 0, 125);
        gx_cache_set_tex_coord_gen2(2, 1, 4, 36, 0, 125);
        gx_cache_set_tex_coord_gen2(3, 1, 4, 39, 0, 125);
        gx_cache_set_tex_coord_gen2(4, 1, 4, 60, 0, 125);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_direct(1);
        gx_cache_set_tev_direct(2);
        gx_cache_set_tev_direct(3);
        gx_cache_set_tev_direct(4);
        gx_cache_set_tev_direct(5);
        gx_cache_set_tev_order(0, 0, 2, 255);
        gx_cache_set_tev_order(1, 1, 2, 255);
        gx_cache_set_tev_order(2, 2, 2, 255);
        gx_cache_set_tev_order(3, 3, 2, 255);
        gx_cache_set_tev_order(4, 4, 0, 255);
        gx_cache_set_tev_order(5, 4, 1, 255);
        gx_cache_set_tev_swap_mode(0, 0, 0);
        gx_cache_set_tev_swap_mode(1, 0, 0);
        gx_cache_set_tev_swap_mode(2, 0, 0);
        gx_cache_set_tev_swap_mode(3, 0, 0);
        gx_cache_set_tev_swap_mode(4, 0, 0);
        gx_cache_set_tev_swap_mode(5, 0, 0);
        gx_cache_set_tev_kcolor_sel(0, 4);
        gx_cache_set_tev_color_in(0, 15, 8, 14, 15);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 0, 0);
        gx_cache_set_tev_kcolor_sel(1, 4);
        gx_cache_set_tev_color_in(1, 15, 8, 14, 0);
        gx_cache_set_tev_color_op(1, 0, 0, 0, 0, 0);
        gx_cache_set_tev_kcolor_sel(2, 4);
        gx_cache_set_tev_color_in(2, 15, 8, 14, 0);
        gx_cache_set_tev_color_op(2, 0, 0, 0, 0, 0);
        gx_cache_set_tev_kcolor_sel(3, 4);
        gx_cache_set_tev_color_in(3, 15, 8, 14, 0);
        gx_cache_set_tev_color_op(3, 0, 0, 3, 1, 0);
        gx_cache_set_tev_kcolor_sel(4, 0);
        gx_cache_set_tev_kalpha_sel(4, 0);
        gx_cache_set_tev_color_in(4, 15, 15, 15, 0);
        gx_cache_set_tev_color_op(4, 0, 0, 0, 1, 0);
        if (flag)
            gx_cache_set_tev_alpha_in(4, 4, 1, 6, 7);
        else
            gx_cache_set_tev_alpha_in(4, 1, 4, 6, 7);
        gx_cache_set_tev_alpha_op(4, 14, 0, 0, 1, 0);
        gx_cache_set_tev_kcolor_sel(5, 0);
        gx_cache_set_tev_kalpha_sel(5, 0);
        gx_cache_set_tev_color_in(5, 15, 15, 15, 0);
        gx_cache_set_tev_color_op(5, 0, 0, 0, 1, 0);
        if (flag)
            gx_cache_set_tev_alpha_in(5, 7, 4, 0, 7);
        else
            gx_cache_set_tev_alpha_in(5, 6, 7, 4, 0);
        gx_cache_set_tev_alpha_op(5, 0, 0, 0, 1, 0);
        gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
        gx_cache_set_z_mode(1, 7, 0);
        gx_cache_set_blend_mode(1, 4, 5, 0);
        gxutil_set_fog_enable(0);
        gx_cache_set_cull_mode(2);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 14:
    case 15:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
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
        GXSetTevColor(2, work_color);
        work_color.a = flag ? 0xfe : 0xff;
        GXSetTevColor(1, work_color);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(0x2200);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_tev_stages(3);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_direct(1);
        gx_cache_set_tev_direct(2);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_tev_order(1, 0, 1, 255);
        gx_cache_set_tev_order(2, 0, 2, 255);
        gx_cache_set_tev_swap_mode(0, 0, 0);
        gx_cache_set_tev_swap_mode(1, 0, 0);
        gx_cache_set_tev_swap_mode(2, 0, 0);
        gx_cache_set_tev_kcolor_sel(0, 0);
        gx_cache_set_tev_kalpha_sel(0, 0);
        gx_cache_set_tev_color_in(0, 15, 15, 15, 14);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        if (flag)
            gx_cache_set_tev_alpha_in(0, 4, 1, 6, 7);
        else
            gx_cache_set_tev_alpha_in(0, 1, 4, 6, 7);
        gx_cache_set_tev_alpha_op(0, 14, 0, 0, 1, 0);
        gx_cache_set_tev_kcolor_sel(1, 0);
        gx_cache_set_tev_kalpha_sel(1, 0);
        gx_cache_set_tev_color_in(1, 15, 15, 15, 14);
        gx_cache_set_tev_color_op(1, 0, 0, 0, 1, 0);
        if (flag)
            gx_cache_set_tev_alpha_in(1, 7, 4, 0, 7);
        else
            gx_cache_set_tev_alpha_in(1, 6, 7, 4, 0);
        gx_cache_set_tev_alpha_op(1, 0, 0, 0, 1, 0);
        gx_cache_set_tev_color_in(2, 15, 15, 15, 8);
        gx_cache_set_tev_color_op(2, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(2, 7, 2, 0, 7);
        gx_cache_set_tev_alpha_op(2, 0, 0, 0, 1, 0);
        gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
        gx_cache_set_z_mode(1, 7, 0);
        gx_cache_set_blend_mode(1, 4, 5, 0);
        gxutil_set_fog_enable(0);
        gx_cache_set_cull_mode(2);
        if (effect->mode == 15) {
            mathutil_mtx_from_identity(mode15_identity_mtx);
            mode15_ind_mtx[0] = 0.5f * mode15_identity_mtx[0];
            mode15_ind_mtx[1] = 0.5f * mode15_identity_mtx[1];
            mode15_ind_mtx[2] = 0.0f;
            mode15_ind_mtx[3] = 0.5f * mode15_identity_mtx[4];
            mode15_ind_mtx[4] = 0.5f * mode15_identity_mtx[5];
            mode15_ind_mtx[5] = 0.0f;
            gx_cache_set_ind_tex_mtx(1, mode15_ind_mtx, 1);
            gx_cache_set_num_ind_stages(1);
            gx_cache_set_ind_tex_order(0, 0, 3);
            gx_cache_set_tev_ind_warp(2, 0, 1, 0, 1);
        }
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_color_in(0, 15, 2, 8, 4);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 1, 4, 2);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        break;

    case 36:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        work_color.a = 0xff;
        GXSetTevColor(2, work_color);
        work_color.a = 0xfe;
        GXSetTevColor(1, work_color);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(0x2200);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_tev_stages(3);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_direct(1);
        gx_cache_set_tev_direct(2);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_tev_order(1, 0, 1, 255);
        gx_cache_set_tev_order(2, 0, 2, 255);
        gx_cache_set_tev_swap_mode(0, 0, 0);
        gx_cache_set_tev_swap_mode(1, 0, 0);
        gx_cache_set_tev_swap_mode(2, 0, 0);
        gx_cache_set_tev_kalpha_sel(0, 0);
        gx_cache_set_tev_color_in(0, 15, 15, 15, 15);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 4, 1, 6, 7);
        gx_cache_set_tev_alpha_op(0, 14, 0, 0, 1, 0);
        gx_cache_set_tev_color_in(1, 15, 15, 15, 15);
        gx_cache_set_tev_color_op(1, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(1, 7, 4, 0, 7);
        gx_cache_set_tev_alpha_op(1, 0, 0, 0, 1, 0);
        gx_cache_set_tev_kcolor_sel(2, 0);
        gx_cache_set_tev_color_in(2, 14, 15, 8, 15);
        gx_cache_set_tev_color_op(2, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(2, 7, 4, 0, 7);
        gx_cache_set_tev_alpha_op(2, 0, 0, 0, 1, 0);
        gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
        gx_cache_set_z_mode(1, 7, 0);
        gx_cache_set_blend_mode(1, 4, 5, 0);
        gxutil_set_fog_enable(0);
        gx_cache_set_cull_mode(2);
        if (effect->mode == 15) {
            mathutil_mtx_from_identity(mode36_identity_mtx);
            mode36_ind_mtx[0] = 0.5f * mode36_identity_mtx[0];
            mode36_ind_mtx[1] = 0.5f * mode36_identity_mtx[1];
            mode36_ind_mtx[2] = 0.0f;
            mode36_ind_mtx[3] = 0.5f * mode36_identity_mtx[4];
            mode36_ind_mtx[4] = 0.5f * mode36_identity_mtx[5];
            mode36_ind_mtx[5] = 0.0f;
            gx_cache_set_ind_tex_mtx(1, mode36_ind_mtx, 1);
            gx_cache_set_num_ind_stages(1);
            gx_cache_set_ind_tex_order(0, 0, 3);
            gx_cache_set_tev_ind_warp(2, 0, 1, 0, 1);
        }
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_color_in(0, 15, 2, 8, 4);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 1, 4, 2);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        break;

    case 16:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        mathutil_mtxA_from_identity();
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 30, 1);
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 33, 1);
        av_system_mathutil_data->mtxA[0][3] = 2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 36, 1);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = -2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 39, 1);
        av_system_mathutil_data->mtxA[0][3] = -2.0f / effect->capture.width;
        av_system_mathutil_data->mtxA[1][3] = 2.0f / effect->capture.height;
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 42, 1);
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(0x2200);
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tev_stages(2);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_swap_mode_table(2, 0, 1, 2, 2);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_swap_mode(0, 0, 2);
        gx_cache_set_tev_direct(1);
        gx_cache_set_tev_swap_mode(1, 0, 2);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_tev_op(0, 3);
        gx_cache_set_tev_order(1, 1, 0, 255);
        gx_cache_set_tev_color_in(1, 15, 15, 15, 15);
        gx_cache_set_tev_color_op(1, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(1, 4, 7, 7, 0);
        gx_cache_set_tev_alpha_op(1, 1, 0, 0, 0, 0);
        GXSetAlphaCompare(4, 1, 0, 1, 255);
        gx_cache_set_z_mode(1, 7, 0);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 30, 0, 125);
        i = 0;
        id = 0x21;
        for (; i < 4; i++) {
            gx_cache_set_tex_coord_gen2(1, 1, 4, id, 0, 125);
            id += 3;
            draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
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
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        gxutil_draw_noop();
        gxutil_set_vtx_desc_direct(0x2200);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_op(0, 3);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_z_mode(1, 7, 0);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 30, 0, 125);
        mathutil_mtxA_from_identity();
        GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 30, 1);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 26:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        screen_effect_setup_noise(effect);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 27:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        screen_effect_setup_noise(effect);
        sprite_load_mask_stage(&sPacket, 1, 1, 2, 33);
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_num_tev_stages(2);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 28:
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_tev_swap_mode(0, 0, 0);
        gx_cache_set_tev_op(0, 3);
        gx_cache_set_tev_swap_mode_table(2, 3, 1, 2, 3);
        gx_cache_set_tev_swap_mode(0, 0, 2);
        work_color.r = 0xf0;
        work_color.g = 0xff;
        gx_cache_set_tev_kcolor(0, work_color);
        gx_cache_set_tev_kcolor_sel(0, 12);
        gx_cache_set_tev_color_in(0, 8, 14, 12, 15);
        gx_cache_set_tev_color_op(0, 10, 0, 0, 1, 0);
        gx_cache_set_blend_mode(1, 3, 3, 0);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 29:
        gx_cache_set_tev_ind_warp(0, 0, 1, 0, 1);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_tev_order(0, 0, 0, 4);
        gx_cache_set_num_ind_stages(1);
        gx_cache_set_ind_tex_order(0, 1, 1);
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tex_coord_gen2(1, 1, 4, 36, 0, 125);
        gx_cache_set_num_chans(1);
#if VERSION != VERSION_JPN
        gx_cache_set_chan_ctrl(0, 0, 0, 0, 0, 0, 2);
        gx_cache_set_chan_ctrl(2, 0, 0, 1, 0, 0, 2);
#else
        gx_cache_set_chan_ctrl(2, 0, 1, 1, 0, 0, 2);
#endif
        gx_cache_load_tex_obj(screen_effect_distort_tex, 1);
        mode29_ind_mtx[0] = 0.0f;
        mode29_ind_mtx[1] = 0.0f;
        mode29_ind_mtx[2] = 0.003f;
        mode29_ind_mtx[3] = 0.0f;
        mode29_ind_mtx[4] = 0.0f;
        mode29_ind_mtx[5] = 0.003f;
        gx_cache_set_ind_tex_mtx(1, mode29_ind_mtx, 1);
        gx_cache_set_ind_tex_coord_scale(0, 0, 0);
        mathutil_mtx_from_identity(mode29_tex_mtx);
        mode29_tex_mtx[0] = 5.0f;
        mode29_tex_mtx[5] = 15.0f;
        mode29_tex_mtx[3] = 0.0f;
        mode29_tex_mtx[7] = 0.01f * game_frame_count;
        GXLoadTexMtxImm(mode29_tex_mtx, 36, 1);
        gx_cache_set_tev_color_in(0, 15, 15, 15, 8);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 7, 7, 5);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_blend_mode(1, 4, 5, 0);
        gx_cache_set_z_mode(1, 7, 0);
        screen_effect_draw_depth_grid(top_left, (const DepthGridRect *)&effect->capture.x, (const DepthGridCopyRect *)&effect->copy_x);
        break;

    case 30:
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_tev_stages(2);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_direct(1);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_tev_order(1, 0, 1, 255);
        gx_cache_set_tev_swap_mode(0, 0, 0);
        gx_cache_set_tev_swap_mode(1, 0, 0);
        gx_cache_set_tev_swap_mode_table(2, 3, 1, 2, 3);
        gx_cache_set_tev_swap_mode(0, 0, 2);
        work_color.r = screen_effect_type30_tev_rg;
        work_color.g = (screen_effect_type30_tev_rg >> 8) & 0xff;
        work_color.a = screen_effect_type30_tev_alpha;
        GXSetTevColor(1, work_color);
        gx_cache_set_tev_kcolor(0, work_color);
        gx_cache_set_tev_kcolor_sel(0, 12);
        gx_cache_set_tev_color_in(0, 8, 14, 3, 15);
        gx_cache_set_tev_color_op(0, 10, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 7, 7, 7);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        white_or_kcolor.r = screen_effect_type30_kcolor_r;
        gx_cache_set_tev_kcolor(1, white_or_kcolor);
        gx_cache_set_tev_kcolor_sel(1, 13);
        gx_cache_set_tev_color_in(1, 8, 14, 0, 0);
        gx_cache_set_tev_color_op(1, 8, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(1, 7, 7, 7, 7);
        gx_cache_set_tev_alpha_op(1, 0, 0, 0, 1, 0);
        gx_cache_set_blend_mode(1, 1, 5, 0);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 31:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        GXSetTevColor(1, work_color);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 32:
        top_left[0] = bottom_left[0] = 0.0f;
        top_right[0] = bottom_right[0] = effect->capture.width;
        top_left[1] = top_right[1] = 0.0f;
        bottom_right[1] = bottom_left[1] = effect->capture.height;
        gx_cache_set_num_tex_gens(2);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tex_coord_gen2(1, 1, 4, 60, 0, 125);
        gx_cache_set_num_tev_stages(4);
#if VERSION != VERSION_JPN
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_direct(1);
        gx_cache_set_tev_direct(2);
        gx_cache_set_tev_direct(3);
#endif
        gx_cache_set_tev_order(0, 0, 1, 255);
        gx_cache_set_tev_color_in(0, 15, 8, 14, 2);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 0, 0);
        gx_cache_set_tev_alpha_in(0, 7, 4, 6, 1);
        gx_cache_set_tev_alpha_op(0, 1, 0, 0, 0, 0);
        gx_cache_set_tev_kcolor_sel(0, 12);
        gx_cache_set_tev_kalpha_sel(0, 28);
        gx_cache_set_tev_swap_mode(0, 0, 1);
        gx_cache_set_tev_order(1, 1, 0, 255);
        gx_cache_set_tev_color_in(1, 15, 8, 14, 0);
        gx_cache_set_tev_color_op(1, 0, 0, 1, 0, 0);
        gx_cache_set_tev_alpha_in(1, 7, 4, 6, 0);
        gx_cache_set_tev_alpha_op(1, 0, 0, 1, 0, 0);
        gx_cache_set_tev_kcolor_sel(1, 13);
        gx_cache_set_tev_kalpha_sel(1, 29);
        gx_cache_set_tev_swap_mode(1, 0, 0);
        gx_cache_set_tev_order(2, 0, 1, 255);
        gx_cache_set_tev_color_in(2, 15, 8, 14, 0);
        gx_cache_set_tev_color_op(2, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(2, 7, 4, 6, 0);
        gx_cache_set_tev_alpha_op(2, 1, 0, 0, 1, 0);
        gx_cache_set_tev_kcolor_sel(2, 14);
        gx_cache_set_tev_kalpha_sel(2, 30);
        gx_cache_set_tev_swap_mode(2, 0, 2);
        gx_cache_set_tev_order(3, 255, 255, 255);
        gx_cache_set_tev_color_in(3, 0, 1, 14, 15);
        gx_cache_set_tev_color_op(3, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(3, 7, 7, 7, 7);
        gx_cache_set_tev_alpha_op(3, 0, 0, 0, 1, 0);
        gx_cache_set_tev_swap_mode(3, 0, 0);
        gx_cache_set_tev_kcolor_sel(3, 15);
        { GXColorS10 mode32_s10_colors = {-0x6F, 0, -0x8A, 0x44};
        GXSetTevColorS10(1, mode32_s10_colors); }
        { GXColor mode32_kcolor_zero = {0x66,0x00,0xFF,0x32};
        gx_cache_set_tev_kcolor(0, mode32_kcolor_zero); }
        { GXColor mode32_kcolor_one = {0x94,0x00,0x94,0x94};
        gx_cache_set_tev_kcolor(1, mode32_kcolor_one); }
        { GXColor mode32_kcolor_two = {0xCB,0x00,0x05,0xCF};
        gx_cache_set_tev_kcolor(2, mode32_kcolor_two); }
        { GXColor mode32_kcolor_three = {0x00,0xFF,0x00,0x00};
        gx_cache_set_tev_kcolor(3, mode32_kcolor_three); }
        gx_cache_set_tev_swap_mode_table(0, 0, 1, 2, 3);
        gx_cache_set_tev_swap_mode_table(1, 0, 3, 3, 3);
        gx_cache_set_tev_swap_mode_table(2, 0, 0, 3, 0);
        gx_cache_set_num_chans(0);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_blend_mode(1, 1, 0, 0);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        gx_cache_invalidate();
        break;

    case 33:
        work_color.a = (255 - screen_effect_type33_fade);
        {        GXSetTevColor(1, work_color); }
        gx_cache_set_tev_color_in(0, 8, 15, 15, 15);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 7, 7, 1);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;

    case 34:
        gx_cache_set_num_chans(0);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_tev_stages(3);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_tev_direct(0);
        gx_cache_set_tev_direct(1);
        gx_cache_set_tev_direct(2);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
        gx_cache_set_tev_order(0, 0, 0, 255);
        gx_cache_set_tev_order(1, 0, 1, 255);
        gx_cache_set_tev_order(2, 0, 2, 255);
        gx_cache_set_tev_swap_mode(0, 0, 0);
        gx_cache_set_tev_swap_mode(1, 0, 0);
        gx_cache_set_tev_swap_mode(2, 0, 0);
        gx_cache_set_tev_op(0, 3);
        gx_cache_set_tev_color_in(1, 15, 8, 12, 0);
        gx_cache_set_tev_color_op(1, 1, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(1, 7, 7, 7, 7);
        gx_cache_set_tev_alpha_op(1, 0, 0, 0, 1, 0);
        {        gx_cache_set_tev_kcolor(0, work_color); }
        gx_cache_set_tev_kcolor_sel(2, 12);
        gx_cache_set_tev_color_in(2, 0, 14, 8, 15);
        gx_cache_set_tev_color_op(2, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(2, 7, 7, 7, 7);
        gx_cache_set_tev_alpha_op(2, 0, 0, 0, 1, 0);
        gx_cache_set_num_tev_stages(3);
        gx_cache_set_blend_mode(1, 1, 0, 0);
        draw_quad(top_left, (const struct ScreenQuadRect *)&effect->capture.x, (struct ScreenCopyRect *)&effect->copy_x);
        break;
    }
}
u8 screen_effect_str_draw_quad_st_wrong[] = "Error!: draw_quad   (s,t) is wrong\n";

static inline BOOL is_in_unit_range(f32 v) {
    if (v > 1.0f) {
        return FALSE;
    }
    if (v < 0.0f) {
        return FALSE;
    }
    return TRUE;
}
void draw_quad(const f32 *pos, const ScreenQuadRect *rect, ScreenCopyRect *copy_rect) {
    f32 s[4];
    f32 t[4];
    s32 h;
    s32 y;
    s32 i;

    s[0] = s[3] = (rect->x - copy_rect->x) / (f32)copy_rect->width;
    s[1] = s[2] = (rect->x + rect->width - copy_rect->x) / (f32)copy_rect->width;
    t[0] = t[1] = ((s32)((rect->y * screen_get_xfb_height()) / 480.0f) - copy_rect->y) / (f32)copy_rect->height;
    h = ((rect->height * screen_get_xfb_height()) / 480.0f);
    y = ((rect->y * screen_get_xfb_height()) / 480.0f);
    t[2] = t[3] = (y + h - copy_rect->y) / (f32)copy_rect->height;

    for (i = 0; i < 4; i++) {
        if (!is_in_unit_range(s[i]) || !is_in_unit_range(t[i])) {
            OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(1939), (const char *)screen_effect_str_draw_quad_st_wrong);
        }
    }

    GXBegin(0x80, 0, 4);
    GXPosition3f32(pos[0] + rect->offset_x, pos[1] + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[0], t[0]);
    GXPosition3f32(pos[3] + rect->offset_x, pos[4] + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[1], t[1]);
    GXPosition3f32(pos[6] + rect->offset_x, pos[7] + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[2], t[2]);
    GXPosition3f32(pos[9] + rect->offset_x, pos[10] + rect->offset_y, 0.0f);
    GXTexCoord2f32(s[3], t[3]);
}

void screen_effect_advance_frame(ScreenEffect *effect, u32 step) {
    u32 frame;
    f32 frame_f;
    frame = (effect->frame + step);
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
        i = 0;
        while (i < 8U) {
            one_shot_effect = &screen_effects[i];
            if ((s32) one_shot_effect->mode == 0x25) {
                DCInvalidateRange(one_shot_effect->images[0], one_shot_effect->image_sizes[0]);
                screen_effect_capture_image(one_shot_effect, 0U);
                screen_effect_free(one_shot_effect);
                captured = 1;
            }
            i += 1;
                    }
    }
    k = 0;
    while (k < 8U) {
        effect = &screen_effects[k];
        mode = effect->mode;
        if ((mode != 0) && (effect->capture_disabled == 0)) {
            if (after_draw != 0) {
                switch (mode) {
                case 0xE:
                    screen_effect_capture_image(effect, 2U);
                    break;
                case 0x17:
                case 0x18:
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
                case 29:
                case 33:
                case 35:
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
        k += 1;
            }
    if (captured != 0) {
        GXInvalidateTexAll();
    }
}
char screen_effect_str_set_mode_manager_full[] = "Error!: ScrefcSetMode   Manager is Full\n";

void screen_effect_capture_image(ScreenEffect *effect, u32 index) {
    u32 image_index = index & 0xFF;
    ScreenImageFormat *format = &screen_effect_image_formats[screen_effect_mode_images[effect->mode].format[image_index]];

    gx_cache_set_tex_copy_src(effect->copy_x & 0xFFFF, effect->copy_y & 0xFFFF, effect->copy_width & 0xFFFF, effect->copy_height & 0xFFFF);
    gx_cache_set_tex_copy_dst(effect->texture_width & 0xFFFF, effect->texture_height & 0xFFFF, format->copy, effect->capture.half_size & 0xFF);
    GXCopyTex(effect->images[image_index], 0);
}

u8 ScrefcSetMode(s32 mode, const ScreenCaptureRect *rect, s32 alloc_images) {
    ScreenEffect *effect;
    u8 i;
    u8 j;

    if (sSuspended != 0) {
        return 0xFF;
    }
    if (mode == 0 || mode >= 0x26) {
        return 0xFF;
    }
    for (i = 0; i < 8; i++) {
        effect = &screen_effects[i];
        if (effect->mode == 0) {
            goto found;  /* fzgx-allow: S1 retail falls from the exhausted loop straight into OSPanic */
        }
    }
    OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2169), screen_effect_str_set_mode_manager_full);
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
    effect->copy_y = 0;
    effect->copy_x = 0;
    effect->texture_width = 0x280;
    effect->copy_width = 0x280;
    value = screen_get_efb_height();
    effect->texture_height = value;
    effect->copy_height = value;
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

u8 screen_effect_str_set_locsize_copy_size_0[] = "Error!: ScrefcSetModeLocsize   Copy size is zero.\n";
f32 ScrefcSetModeLocsize(ScreenEffect *effect, const ScreenCaptureRect *rect) {
    s32 a;
    s32 b;
    f32 scaled_height;
    s16 width;
    s16 height;
    u32 height_or_even_x;
    if (rect != NULL) {
        if (rect->width <= 1 || rect->height <= 1) {
            OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2262), (const char *)screen_effect_str_set_locsize_copy_size_0);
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
    effect->copy_x = effect->capture.x;
    height_or_even_x = (screen_get_xfb_height());
    effect->copy_y = (s32)((f32)(effect->capture.y * (s32)(height_or_even_x & 0xFFFF)) / 480.0f);
    a = effect->copy_x;
    height_or_even_x = a - (((a & 1) ^ ((u32)a >> 31)) - ((u32)a >> 31));
    a = height_or_even_x;
    effect->copy_x = a;
    b = effect->copy_y;
    b = b - (((b & 1) ^ ((u32)b >> 31)) - ((u32)b >> 31));
    effect->copy_y = b;
    effect->copy_width = (effect->capture.width + effect->capture.x) - effect->copy_x;
    scaled_height = (((effect->capture.height + effect->capture.y) - effect->copy_y) * (((screen_get_xfb_height())) & 0xFFFF));
    effect->copy_height = (s32)(scaled_height / 480.0f);
    width = effect->copy_width;
    if ((width % 8) > 0) {
        width = (width / 8 + 1) * 8;
        effect->copy_width = width;
    }
    height = effect->copy_height;
    if ((height % 8) > 0) {
        height = (height / 8 + 1) * 8;
        effect->copy_height = height;
    }
    if (effect->capture.half_size != 0) {
        effect->texture_width = effect->copy_width / 2;
        effect->texture_height = effect->copy_height / 2;
    } else {
        effect->texture_width = effect->copy_width;
        effect->texture_height = effect->copy_height;
    }
    return scaled_height;
}

void screen_effect_calc_image_sizes(ScreenEffect *obj) {
    int i;

    for (i = 0; i < screen_effect_mode_images[obj->mode].count; i++) {
        obj->image_sizes[i] = GXGetTexBufferSize(
            obj->texture_width,
            obj->texture_height,
            screen_effect_image_formats[screen_effect_mode_images[obj->mode].format[i]].texture,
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

void screen_effect_init_tex_obj(ScreenEffect *obj, u8 index) {
    u32 i;
    u32 fmt;
    u32 w;
    u32 h;
    ScreenImageFormat *format;

    i = index & 0xFF;
    fmt = screen_effect_mode_images[obj->mode].format[i];
    format = &screen_effect_image_formats[fmt];
    if (fmt == 3) {
        w = 64;
        h = 64;
    } else if (fmt == 8) {
        w = obj->texture_width / 2;
        h = obj->texture_height / 2;
    } else {
        w = obj->texture_width;
        h = obj->texture_height;
    }
    if (fmt != 3) {
        GXInitTexObj(&obj->tex[i], obj->images[i], w, h, format->texture, SCREEN_GX_CLAMP, SCREEN_GX_CLAMP, 0);
    } else {
        GXInitTexObj(&obj->tex[i], obj->images[i], w, h, format->texture, SCREEN_GX_REPEAT, SCREEN_GX_REPEAT, 0);
    }
    GXInitTexObjLOD(&obj->tex[i], SCREEN_GX_LINEAR, SCREEN_GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, SCREEN_GX_ANISO_1);
}

void screen_effect_set_capture_disabled(u8 slot, u8 value) {
    ScreenEffect *obj =
        &screen_effects[slot];

    if ((s32)obj->mode != 0) {
        obj->capture_disabled = value;
    }
}

void screen_effect_free_all(void) {
    u8 i;
    ScreenEffect *entry;

    entry = screen_effects;
    for (i = 0; i < 8; i++) {
        entry = &screen_effects[i];
        if (entry->mode != 0) {
            screen_effect_free(entry);
        }
    }
}

// Clears the active screen-effect state and resets its rendering parameters.
void screen_effect_free(ScreenEffect *effect) {
    u8 i;
    u16 value;

    screen_effect_prev_heap = OSSetCurrentHeap(screen_effect_heap);
    i = 0;
    while (i < screen_effect_mode_images[effect->mode].count) {
        if (effect->image_borrowed[i] == 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)effect->images[i], (const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2465));
            effect->images[i] = 0;
        }
        i++;
    }
    OSSetCurrentHeap(screen_effect_prev_heap);
    effect->capture.offset_y = 0;
    effect->capture.offset_x = 0;
    effect->capture.y = 0;
    effect->capture.x = 0;
    effect->capture.width = 0x280;
    effect->capture.height = 0x1e0;
    effect->capture.half_size = 0;
    effect->copy_y = 0;
    effect->copy_x = 0;
    effect->texture_width = 0x280;
    effect->copy_width = 0x280;
    value = screen_get_efb_height();
    effect->texture_height = value;
    effect->copy_height = value;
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
    screen_effect_image_noop();
}

// screen_effect_image_noop: empty in retail (single blr).
void screen_effect_image_noop(void) {
}

void screen_effect_init_glow(s32 mode) {
    
    if (mode == 17) {
        u32 v;
        u32 r;
        r = game_rand_seed * 0x676A4B6B + 0x33CB;
        v = (r >> 16) & 0x7FFF;
        game_rand_seed = r;
        screen_effect_glow_threshold = screen_effect_glow_threshold_presets[v % 5];
        mode = 23;
    } else if (mode >= 18 && mode < 23) {
        u32 v = mode - 18;
        screen_effect_glow_threshold = screen_effect_glow_threshold_presets[v % 5];
        mode = 23;
    }
    if (mode == 23) {
        screen_effect_glow_scale_x = 1.0f;
        screen_effect_glow_scale_y = 1.0f;
    }
    if (mode != 24) return;
    screen_effect_glow_threshold.r = 48;
    screen_effect_glow_scale_x = 0.95f;
    screen_effect_glow_scale_y = 0.95f;
    screen_effect_glow_threshold.g = 48;
    screen_effect_glow_threshold.b = 40;
    screen_effect_glow_threshold.a = 32;
}

void screen_effect_draw_glow(void) {
    s32 lab_t1;
    s32 lab_t2;
    f32 half,half_width,half_height,tex_s0,tex_t0,tex_s1,tex_t1;
    u32 efb_height;
    f32 zero,quad_min,screen_width,screen_height;
    struct { f32 a[6]; } viewport;
    u16 raw_efb_height;
    gx_cache_set_tev_kcolor(0, screen_effect_glow_threshold);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(8704);
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(2);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tex_coord_gen2(0,1,4,60,0,125);
    gx_cache_set_tev_swap_mode(0,0,0);
    gx_cache_set_tev_order(0,0,0,255);
    gx_cache_set_tev_kcolor_sel(0,12);
    gx_cache_set_tev_kalpha_sel(0,28);
    gx_cache_set_tev_color_in(0,14,15,15,8);
    gx_cache_set_tev_color_op(0,1,0,0,1,0);
    gx_cache_set_tev_alpha_in(0,4,7,7,6);
    gx_cache_set_tev_alpha_op(0,0,0,1,1,0);
    gx_cache_set_tev_direct(1);
    gx_cache_set_tev_swap_mode(1,0,0);
    gx_cache_set_tev_order(1,0,1,255);
    gx_cache_set_tev_kalpha_sel(1,0);
    lab_t1 = 15;
    gx_cache_set_tev_color_in(1, lab_t1, 0, 8, 15);
    gx_cache_set_tev_color_op(1,0,0,0,1,0);
    gx_cache_set_tev_alpha_in(1,6,7,0,7);
    gx_cache_set_tev_alpha_op(1,0,0,0,1,0);
    gxutil_set_fog_enable(0);
    lab_t2 = 5;
    gx_cache_set_blend_mode(1, 1, lab_t2, 0);
    gx_cache_set_cull_mode(2);
    half = 0.5f;
    half_width = (half * screen_effect_glow_scale_x);
    half_height = (half * screen_effect_glow_scale_y);
    tex_s0 = (half-half_width);
    tex_t0 = (half-half_height);
    tex_s1 = (half+half_width);
    tex_t1 = (half+half_height);
    GXGetViewportv((f32 *)&viewport);
    raw_efb_height = screen_get_efb_height();
    efb_height = (raw_efb_height & 0xFFFF);
    zero = 0.0f;
    GXSetViewport(zero,zero,640.0f,efb_height,zero,1.0f);
    GXBegin(128,7,4);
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
    GXSetViewport(viewport.a[0],viewport.a[1],viewport.a[2],viewport.a[3],viewport.a[4],viewport.a[5]);
}

struct ScreenEffectNoiseView;
void screen_effect_setup_noise(void *effect) {
    screen_effect_setup_noise_tev();
    screen_effect_load_noise_mtx();
    noise_update(effect);
}

void screen_effect_setup_noise_tev(void) {
    gx_cache_set_cull_mode(2);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 30, 0, 125);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_ind_stages(1);
    gx_cache_set_num_chans(0);
    gx_cache_set_ind_tex_order(0, 0, 1);
    gx_cache_set_tev_ind_warp(0, 0, 1, 0, 1);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_op(0, 3);
}

void screen_effect_load_noise_mtx(void) {
    f32 first[16];
    f32 second[8];
    f32 values[6];

    mathutil_mtx_from_identity(&first[4]);
    values[0] = 0.5f * first[4];
    values[1] = 0.5f * first[5];
    values[2] = 0.0f;
    values[3] = 0.5f * first[8];
    values[4] = 0.5f * first[9];
    values[5] = 0.0f;
    gx_cache_set_ind_tex_mtx(1, values, 1);
    gx_cache_set_ind_tex_coord_scale(0, 0, 0);
    mathutil_mtx_from_identity(second);
    GXLoadTexMtxImm(second, 30, 1);
}

extern u32 screen_effect_noise_type;
char screen_effect_str_noise_update[] = "Error!:noise_update";
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
void noise_update(ScreenEffectNoiseView *work) {
    u16 shift;
    s32 i;
    s32 n;
    s32 y;
    s32 x;
    s32 offset;
    s32 row;
    s8 dx;
    s8 dy;
    f32 depth = 30.0f;

    shift = 0;
    for (i = 1, n = 2; i <= 10; i++, n <<= 1) {
        if (n == 64) {
            shift = i;
        }
    }
    if (shift == 0) {
        OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(2847), screen_effect_str_noise_update);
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
                s32 v = MIN(127.0f, ((work->frame * 2) % 64) * (0.2f * PPC_ABS(y % 16 - 8)));
                if (y % 32 < 16) {
                    dx = v;
                    dy = 0;
                } else {
                    dx = -v;
                    dy = 0;
                }
                break;
            }
            case 4: {
                s8 t = CLAMP((320.0f - x) / 4.0f, -128.0f, 127.0f);
                dx = CLAMP(t * (30 - work->frame) * (0.3 + 0.2f * PPC_ABS(y % 16 - 8)), -128.0, 127.0);
                dy = 0;
                break;
            }
            case 5: {
                s16 size = screen_effect_noise_size[0] * 2;
                s16 cx = size / 2 + size * (x / size);
                s16 cy = size / 2 + size * (y / size);
                s32 tx;
                s32 ty;
                if (cx - x < -128) tx = -128; else tx = (cx - x > 127) ? 127 : cx - x;
                dx = tx;
                if (cy - y < -128) ty = -128; else ty = (cy - y > 127) ? 127 : cy - y;
                dy = ty;
                break;
            }
            case 6: {
                s16 size = screen_effect_noise_size[0];
                s16 cx;
                s16 cy;
                if ((y / size) % 2 != 0) {
                    cx = size / 2 + size * (x / size);
                } else {
                    cx = size * ((x - size / 2) / size);
                }
                cy = size / 2 + size * (y / size);
                dx = cx - x + rand15() % (size * 2) - size;
                dy = cy - y + rand15() % (size * 2) - size;
                break;
            }
            case 7: {
                s16 size = screen_effect_noise_size[0];
                s32 jx = rand15() % (size / 2);
                s32 jy = rand15() % (size / 2);
                s32 quarter = size / 4;
                s16 rx = x + jx - quarter;
                s16 ry = y + jy - quarter;
                s16 cx;
                s16 cy;
                if ((ry / size) % 2 != 0) {
                    cx = size / 2 + size * (rx / size);
                } else {
                    cx = size * ((rx - size / 2) / size);
                }
                cy = size / 2 + size * (ry / size);
                dx = cx - rx;
                dy = cy - ry;
                break;
            }
            case 8: {
                f32 k = -depth / 1024.0f;
                f32 ka = k * (x - 32.0f);
                f32 left_height = depth + ka * (x - 32.0f);
                f32 kb = k * ((x + 1) - 32.0f);
                f32 right_height = depth + kb * ((x + 1) - 32.0f);
                s32 a = mathutil_atan(right_height - left_height);
                dx = -left_height * mathutil_tan((s16)(a - (s32)mathutil_asin(1.46f * mathutil_sin(a))));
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
    DCFlushRange((void *)work->images[1], 0x2000);
}

void screen_effect_set_distort_tex(ScreenEffectTexObj *obj) {
    screen_effect_distort_tex = obj;
    GXInitTexObj(screen_effect_distort_tex, (void *)(uintptr_t)GXGetTexObjData(screen_effect_distort_tex), GXGetTexObjWidth(screen_effect_distort_tex),
                 GXGetTexObjHeight(screen_effect_distort_tex), GXGetTexObjFmt(obj), SCREEN_GX_REPEAT,
                 SCREEN_GX_REPEAT, 0);
    GXInitTexObjLOD(screen_effect_distort_tex, SCREEN_GX_LINEAR, SCREEN_GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0,
                    SCREEN_GX_ANISO_1);
}

void screen_effect_draw_depth_grid(const f32 *pos, const DepthGridRect *rect, const DepthGridCopyRect *copy_rect) {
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
                sGridNode.points[i * 11 + j].x = 639.0f * (pos[0] * (10 - j) / 10.0f + pos[3] * j / 10.0f) / 640.0f;
                sGridNode.points[i * 11 + j].y = (pos[1] * (5 - i) / 5.0f + pos[10] * i / 5.0f) * (screen_get_xfb_height() - 1) / 480.0f;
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
            OSPanic((const char *)screen_effect_str_screen_effect_c, SCREEN_EFFECT_LINE(3108), (const char *)screen_effect_str_draw_quad_st_wrong);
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

    gxutil_set_vtx_desc_direct(0x2A00);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 10; j++) {
            vx[0] = vx[3] = rect->offset_x + pos[0] * (10 - j) / 10.0f + pos[3] * j / 10.0f;
            vx[1] = vx[2] = rect->offset_x + pos[0] * (10 - (j + 1)) / 10.0f + pos[3] * (j + 1) / 10.0f;
            vy[0] = vy[1] = rect->offset_y + pos[1] * (5 - i) / 5.0f + pos[10] * i / 5.0f;
            vy[2] = vy[3] = rect->offset_y + pos[1] * (5 - (i + 1)) / 5.0f + pos[10] * (i + 1) / 5.0f;
            vs[0] = vs[3] = s[0] * (10 - j) / 10.0f + s[1] * j / 10.0f;
            vs[1] = vs[2] = s[0] * (10 - (j + 1)) / 10.0f + s[1] * (j + 1) / 10.0f;
            vt[0] = vt[1] = t[0] * (5 - i) / 5.0f + t[3] * i / 5.0f;
            vt[2] = vt[3] = t[0] * (5 - (i + 1)) / 5.0f + t[3] * (i + 1) / 5.0f;
            top_left_alpha = screen_effect_depth_to_alpha(sGridDepth[i * 11 + j]);
            top_right_alpha = screen_effect_depth_to_alpha(sGridDepth[i * 11 + (j + 1)]);
            bottom_right_alpha = screen_effect_depth_to_alpha(sGridDepth[(i + 1) * 11 + (j + 1)]);
            bottom_left_alpha = screen_effect_depth_to_alpha(sGridDepth[(i + 1) * 11 + j]);
            GXBegin(0x80, 0, 4);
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

    alpha = (0.1422991f * (s32)((depth - 0x1000000) + 2048));
    return (alpha < 0 ? 0 : (alpha <= 255 ? alpha : 0xff));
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
    gx_cache_set_cull_mode(1);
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
    gx_cache_set_cull_mode(2);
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
