#include "version.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "types.h"
#include "dol/mem_util.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXPriv.h"
#include "mathutil_vec_cross_prod.h"

typedef Vec3 RenderVec;

typedef struct RenderQuat {
    u8 data[0x10];
} RenderQuat;

typedef union RenderColor {
    GXColor c;
    u32 word;
} RenderColor;

typedef union FloatBits {
    f32 f;
    u32 u;
} FloatBits;

typedef struct RenderRect {
    f32 z;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    s32 mode;
    GXColor color;
    s32 show_corners;
    RenderVec corners[4];
} RenderRect;

extern GXColor render_clear_color;
extern s32 render_clear_color_claimed;
#include "game/game_main.h"
#include "mathutil_data.h"

extern f32 mathutil_sin(s32);
extern void mathutil_mtxA_to_quat(RenderQuat *);
extern void mathutil_quat_slerp(RenderQuat *, RenderQuat *, RenderQuat *, f32);
extern void gxutil_set_mat_color0(GXColor color);
extern void gxutil_set_amb_color0(GXColor color);
extern void gx_cache_set_tev_kcolor(s32 index, GXColor color);
extern void gx_cache_set_copy_clear(GXColor color, u32 z);
extern void gx_cache_set_line_width(u8, u32);
extern void av_copy_memcpy_lc(void *, void *, u32);
extern void av_copy_memset_lc(void *, int, u32);
extern void av_copy_memcpy_words(void *, void *, u32);
extern void PSMTXQuat(void *, RenderQuat *);
void render_fill_view(GXColor *color);
void render_setup_texture_preview(void *texture, RenderRect *rect);
void render_setup_preview_outline(RenderRect *rect);

u32 mathutil_vec_is_nan_or_inf(f32 *vec) {
    u32 flags[2];
    FloatBits bits_x;
    FloatBits bits_y;
    FloatBits bits_z;

    flags[0] = 1;
    flags[1] = flags[0];
    bits_x.f = vec[0];
    if ((bits_x.u & 0x7F800000) != 0x7F800000) {
        bits_y.f = vec[1];
        if ((bits_y.u & 0x7F800000) != 0x7F800000) {
            flags[1] = 0;
        }
    }
    if ((s32)flags[1] == 0) {
        bits_z.f = vec[2];
        if ((bits_z.u & 0x7F800000) != 0x7F800000) {
            flags[0] = 0;
        }
    }
    return flags[0];
}

u32 mathutil_mtx_is_nan_or_inf(f32 *mtx) {
    u32 flags[11];
    FloatBits bits3;
    FloatBits bits7;
    FloatBits bits11;
    FloatBits bits0;
    FloatBits bits1;
    FloatBits bits2;
    FloatBits bits4;
    FloatBits bits5;
    FloatBits bits6;
    FloatBits bits8;
    FloatBits bits9;
    FloatBits bits10;

    flags[0] = 1;
    flags[1] = flags[0];
    flags[2] = flags[0];
    flags[3] = flags[0];
    flags[4] = flags[0];
    flags[5] = flags[0];
    flags[6] = flags[0];
    flags[7] = flags[0];
    flags[8] = flags[0];
    flags[9] = flags[0];
    flags[10] = flags[0];
    bits0.f = mtx[0];
    if ((bits0.u & 0x7F800000) != 0x7F800000) {
        bits1.f = mtx[1];
        if ((bits1.u & 0x7F800000) != 0x7F800000) {
            flags[10] = 0;
        }
    }
    if ((s32)flags[10] == 0) {
        bits2.f = mtx[2];
        if ((bits2.u & 0x7F800000) != 0x7F800000) flags[9] = 0;
    }
    if ((s32)flags[9] == 0) {
        bits4.f = mtx[4];
        if ((bits4.u & 0x7F800000) != 0x7F800000) flags[8] = 0;
    }
    if ((s32)flags[8] == 0) {
        bits5.f = mtx[5];
        if ((bits5.u & 0x7F800000) != 0x7F800000) flags[7] = 0;
    }
    if ((s32)flags[7] == 0) {
        bits6.f = mtx[6];
        if ((bits6.u & 0x7F800000) != 0x7F800000) flags[6] = 0;
    }
    if ((s32)flags[6] == 0) {
        bits8.f = mtx[8];
        if ((bits8.u & 0x7F800000) != 0x7F800000) flags[5] = 0;
    }
    if ((s32)flags[5] == 0) {
        bits9.f = mtx[9];
        if ((bits9.u & 0x7F800000) != 0x7F800000) flags[4] = 0;
    }
    if ((s32)flags[4] == 0) {
        bits10.f = mtx[10];
        if ((bits10.u & 0x7F800000) != 0x7F800000) flags[3] = 0;
    }
    if ((s32)flags[3] == 0) {
        bits3.f = mtx[3];
        if ((bits3.u & 0x7F800000) != 0x7F800000) flags[2] = 0;
    }
    if ((s32)flags[2] == 0) {
        bits7.f = mtx[7];
        if ((bits7.u & 0x7F800000) != 0x7F800000) flags[1] = 0;
    }
    if ((s32)flags[1] == 0) {
        bits11.f = mtx[11];
        if ((bits11.u & 0x7F800000) != 0x7F800000) flags[0] = 0;
    }
    return flags[0];
}

GXColor color_pulse_at_frame(GXColor from, GXColor to, f32 speed, s32 counter) {
    GXColor result;
    f32 blend;
    f32 r, g, b, a;
    u8 swap_byte;

    blend = 0.5f * (1.0f + mathutil_sin((s16)(speed * ((counter & 63) << 10))));
    if (from.r < to.r) {
        swap_byte = to.r; to.r = from.r; from.r = swap_byte;
        r = 1.0 - blend;
    } else r = blend;
    if (from.g < to.g) {
        swap_byte = to.g; to.g = from.g; from.g = swap_byte;
        g = 1.0 - blend;
    } else g = blend;
    if (from.b < to.b) {
        swap_byte = to.b; to.b = from.b; from.b = swap_byte;
        b = 1.0 - blend;
    } else b = blend;
    if (from.a < to.a) {
        swap_byte = to.a; to.a = from.a; from.a = swap_byte;
        a = 1.0 - blend;
    } else a = blend;
    result.r = from.r - (u8)(r * ((f32)from.r - to.r));
    result.g = from.g - (u8)(g * ((f32)from.g - to.g));
    result.b = from.b - (u8)(b * ((f32)from.b - to.b));
    result.a = from.a - (u8)(a * ((f32)from.a - to.a));
    return result;
}

GXColor color_pulse(GXColor from, GXColor to, f32 speed) {
    return color_pulse_at_frame(from, to, speed, game_frame_count);
}

static inline void render_put_pos(f32 x, f32 y, f32 z) {
    GX_WRITE_F32(x);
    GX_WRITE_F32(y);
    GX_WRITE_F32(z);
}

static inline void render_put_tex_coord(f32 s, f32 t) {
    GX_WRITE_F32(s);
    GX_WRITE_F32(t);
}

/* A plain static helper: its literals take their pool position here, before render_fill_view's, and every call is inlined. */
static void render_put_textured_quad(RenderRect *rect, f32 left, f32 top, f32 right, f32 bottom) {
    render_put_pos(left, top, rect->z);
    render_put_tex_coord(0.0f, 0.0f);
    render_put_pos(right, top, rect->z);
    render_put_tex_coord(1.0f, 0.0f);
    render_put_pos(right, bottom, rect->z);
    render_put_tex_coord(1.0f, 1.0f);
    render_put_pos(left, bottom, rect->z);
    render_put_tex_coord(0.0f, 1.0f);
}

void render_fill_view(GXColor *color) {
    GXColor c = *color;
    f32 proj[7];
    f32 far_z;
    f32 x0;
    f32 sx;
    f32 sy;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 z;
    f32 ortho_scale_x;

    gxutil_set_vtx_desc_direct(0x200);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_kalpha_sel(0, 0x1c);
    gx_cache_set_tev_kcolor_sel(0, 0xc);
    gx_cache_set_tev_kcolor(0, c);
    gx_cache_set_tev_order(0, 0xff, 0xff, 4);
    gxutil_set_mat_color0((GXColor){0, 0, 0, 0});
    gxutil_set_amb_color0((GXColor){0, 0, 0, 0});
    gx_cache_set_tev_color_in(0, 0xf, 0xf, 0xf, 0xe);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 6);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_blend_mode(0, 1, 0, 0);
    gx_cache_set_z_mode(1, 7, 1);
    gxutil_set_fog_enable(0);
    GXGetProjectionv(proj);

    far_z = proj[6] / proj[5];
    switch ((u32)proj[0]) {
    case 0:
        z = -(far_z - (far_z - proj[6] / (proj[5] - 1.0f)) / 16777216.0f);
        sx = z / proj[1];
        x0 = (1.0f - proj[2]) * sx;
        x1 = (-1.0f - proj[2]) * sx;
        sy = z / proj[3];
        y0 = (1.0f - proj[4]) * sy;
        y1 = (-1.0f - proj[4]) * sy;
        break;
    default:
        z = -(far_z - (far_z - -(1.0f + proj[6]) / proj[5]) / 16777216.0f);
        ortho_scale_x = 1.0f / proj[1];
        x0 = (1.0f - proj[2]) * ortho_scale_x;
        x1 = (-1.0f - proj[2]) * ortho_scale_x;
        sy = 1.0f / proj[3];
        y0 = (1.0f - proj[4]) * sy;
        y1 = (-1.0f - proj[4]) * sy;
        break;
    }

    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    mathutil_mtxA_pop();
    GXBegin(0x80, 0, 4);
    GX_WRITE_F32(x1);
    GX_WRITE_F32(y0);
    GX_WRITE_F32(z);
    GX_WRITE_F32(x0);
    GX_WRITE_F32(y0);
    GX_WRITE_F32(z);
    GX_WRITE_F32(x0);
    GX_WRITE_F32(y1);
    GX_WRITE_F32(z);
    GX_WRITE_F32(x1);
    GX_WRITE_F32(y1);
    GX_WRITE_F32(z);
}

void render_draw_texture_preview(void *texture, RenderRect *rect) {
    f32 projection[6];
    f32 sx;
    f32 sy;
    f32 z;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    render_setup_texture_preview(texture, rect);
    mathutil_mtxA_push();
    mathutil_mtxA_from_identity();
    gxutil_load_pos_nrm_mtxA();
    mathutil_mtxA_pop();
    GXGetProjectionv(projection);
    sx = -1.0f / projection[1];
    sy = 1.0f / projection[3];
    left = sx * (rect->left * rect->z);
    right = sx * (rect->right * rect->z);
    top = sy * (rect->top * rect->z);
    bottom = sy * (rect->bottom * rect->z);

    GXBegin(0x80, 0, 4);
    render_put_textured_quad(rect, left, top, right, bottom);

    render_setup_preview_outline(rect);
    z = rect->z;
    GXBegin(0xB0, 0, 5);
    render_put_pos(left, top, z);
    render_put_pos(right, top, z);
    render_put_pos(right, bottom, z);
    render_put_pos(left, bottom, z);
    render_put_pos(left, top, z);

    if (rect->show_corners != 0) {
        GXBegin(0xB0, 0, 5);
        render_put_pos(rect->corners[0].x, rect->corners[0].y, rect->corners[0].z);
        render_put_pos(rect->corners[1].x, rect->corners[1].y, rect->corners[1].z);
        render_put_pos(rect->corners[2].x, rect->corners[2].y, rect->corners[2].z);
        render_put_pos(rect->corners[3].x, rect->corners[3].y, rect->corners[3].z);
        render_put_pos(rect->corners[0].x, rect->corners[0].y, rect->corners[0].z);

        GXBegin(0xA8, 0, 8);
        render_put_pos(rect->corners[0].x, rect->corners[0].y, rect->corners[0].z);
        render_put_pos(left, top, z);
        render_put_pos(rect->corners[1].x, rect->corners[1].y, rect->corners[1].z);
        render_put_pos(right, top, z);
        render_put_pos(rect->corners[2].x, rect->corners[2].y, rect->corners[2].z);
        render_put_pos(right, bottom, z);
        render_put_pos(rect->corners[3].x, rect->corners[3].y, rect->corners[3].z);
        render_put_pos(left, bottom, z);
    }
}

void render_setup_texture_preview(void *texture, RenderRect *rect) {
    GXColor color;

    gx_cache_load_tex_obj(texture, 0);
    gx_cache_set_blend_mode(0, 1, 0, 0);
    gx_cache_set_z_mode(1, 3, 1);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(0);
    switch (rect->mode) {
    case 0:
        gx_cache_set_tev_direct(0);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 0x3C, 0, 0x7D);
        gx_cache_set_tev_order(0, 0, 0, 0xFF);
        gx_cache_set_tev_kalpha_sel(0, 0);
        gx_cache_set_tev_color_in(0, 0xF, 8, 0xC, 0xF);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 7, 7, 6);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_num_chans(0);
        break;
    case 1:
        gx_cache_set_tev_direct(0);
        gx_cache_set_tex_coord_gen2(0, 1, 4, 0x3C, 0, 0x7D);
        gx_cache_set_tev_order(0, 0, 0, 0xFF);
        color.r = 0xFF;
        color.g = 0;
        color.b = 0;
        gx_cache_set_tev_kcolor(0, color);
        gx_cache_set_tev_kcolor_sel(0, 0xC);
        gx_cache_set_tev_kalpha_sel(0, 0);
        gx_cache_set_tev_color_in(0, 0xE, 0xF, 9, 0xF);
        gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_tev_alpha_in(0, 7, 7, 7, 6);
        gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
        gx_cache_set_num_tev_stages(1);
        gx_cache_set_num_tex_gens(1);
        gx_cache_set_num_ind_stages(0);
        gx_cache_set_num_chans(0);
        break;
    }
    gxutil_set_vtx_desc_direct(0x2200);
}

void render_setup_preview_outline(RenderRect *rect) {
    gx_cache_set_blend_mode(0, 1, 0, 0);
    gx_cache_set_z_mode(1, 3, 1);
    gxutil_set_fog_enable(0);
    gx_cache_set_line_width(6, 0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_kcolor(0, rect->color);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 14);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 6);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_num_chans(0);
    gxutil_set_vtx_desc_direct(512);
}

void mem_util_copy(void *dst, const void *src, u32 size) {
    uintptr_t bits = (uintptr_t)src | (uintptr_t)dst;

    if (bits & 3) {
        memcpy(dst, src, size);
    } else if (bits & 0x1F) {
        av_copy_memcpy_words(dst, (void *)src, size);
    } else {
        av_copy_memcpy_lc(dst, (void *)src, size);
    }
}

void mem_util_set(void *dest, int value, u32 size) {
    if (((uintptr_t)dest & 0x1F) == 0) {
        av_copy_memset_lc(dest, value, size);
    } else {
        memset(dest, (u8)value, size);
    }
}

void mathutil_mtxA_from_look_dir(RenderVec *position, RenderVec *up, RenderVec *dir) {
    RenderVec t;
    RenderVec basis_y;
    RenderVec v;
    f32 *p;

    v.x = -dir->x;
    v.y = -dir->y;
    v.z = -dir->z;
    if (mathutil_vec_normalize_len(&v) == 0.0f) {
        mathutil_mtxA_from_translate(position);
        return;
    }
    mathutil_vec_cross_prod(up, &v, &t);
    if (mathutil_vec_normalize_len(&t) == 0.0f) {
        mathutil_mtxA_from_translate(position);
        return;
    }
    mathutil_vec_cross_prod(&v, &t, &basis_y);
    if (mathutil_vec_normalize_len(&basis_y) == 0.0f) {
        mathutil_mtxA_from_translate(position);
        return;
    }
    p = (f32 *)av_system_mathutil_data->mtxA;
    p[0] = t.x;
    p[1] = basis_y.x;
    p[2] = v.x;
    p[3] = position->x;
    p[4] = t.y;
    p[5] = basis_y.y;
    p[6] = v.y;
    p[7] = position->y;
    p[8] = t.z;
    p[9] = basis_y.z;
    p[10] = v.z;
    p[11] = position->z;
}

void mathutil_mtx_quat_slerp(void *first, f32 amount, void *second, void *out) {
    RenderQuat a;
    RenderQuat b;
    RenderQuat result;

    mathutil_mtxA_from_mtx(first);
    mathutil_mtxA_to_quat(&a);
    mathutil_mtxA_from_mtx(second);
    mathutil_mtxA_to_quat(&b);
    mathutil_quat_slerp(&result, &a, &b, amount);
    PSMTXQuat(out, &result);
}

#if VERSION == VERSION_USA
s32 tv_scale_frame_count(s32 frames) {
    return frames;
}
#elif VERSION == VERSION_PAL
extern u32 OSGetEuRgb60Mode(void);

/* Converts a frame count to 50 Hz unless the 60 Hz mode is on; 1 and -1 stay as they are. */
s32 tv_scale_frame_count(s32 frames) {
    if (OSGetEuRgb60Mode() == 0) {
        if (frames == 1 || frames == -1) {
            return frames;
        }
        return 50.0f * frames / 60.0f;
    }
    return frames;
}
#endif
