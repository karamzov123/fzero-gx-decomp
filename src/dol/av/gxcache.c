/* dol/av is one GC/2.5 library; this file and gxutil.c need it. gx_cache_set_chan_ctrl's early return keeps it over the
 * 30-statement automatic-inlining limit. */
/* GX state cache: setters that skip GX calls which would not change the state. */
#include "dolphin/gx/GXEnum.h"
#include "types.h"
#include "msl/string.h"
#include "dol/gx_state_cache.h"

GXStateCache *gx_cache;

extern void av_copy_memcpy_words(void *dst, const void *src, s32 size);
extern void gxutil_set_projectionv(void *projection);

extern void GXSetCullMode(u32 mode);
extern void GXSetDispCopyDst(u16 width, u16 height);
extern void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
extern void GXSetNumChans(u8 count);
extern void GXSetChanCtrl(u32 chan, u8 enable, u32 amb_src, u32 mat_src, u32 light_mask, u32 diff_fn, u32 attn_fn);
extern void GXSetIndTexMtx(s32 id, const void *offset, s8 exponent);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
extern void GXSetTevKColor(s32 id, GXStateColor color);
extern void GXSetBlendMode(s32 type, s32 source, s32 dest, s32 op);
extern void GXSetColorUpdate(u8 enable);
extern void GXSetAlphaUpdate(u8 enable);
extern void GXSetZMode(u8 enable, s32 func, u8 update);
extern void GXLoadTexObj(void *obj, u32 id);
extern void GXSetCopyClear(GXStateColor clear_clr, u32 clear_z);
extern void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
extern void GXSetIndTexCoordScale(u32 ind_state, u32 scale_s, u32 scale_t);
extern void GXSetIndTexOrder(u32 ind_stage, u32 tex_coord, u32 tex_map);
extern void GXSetLineWidth(u8 width, u32 texOffsets);
extern void GXSetNumIndStages(u8 count);
extern void GXSetNumTevStages(u8 count);
extern void GXSetNumTexGens(u8 count);
extern void GXSetPointSize(u8 pointSize, u32 texOffsets);
extern void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
extern void GXSetTevIndirect(u32 tev_stage, u32 ind_stage, u32 format, u32 bias_sel, u32 matrix_sel, u32 wrap_s, u32 wrap_t, u8 add_prev, u8 utc_lod, u32 alpha_sel);
extern void GXSetTevKAlphaSel(u32 stage, u32 sel);
extern void GXSetTevKColorSel(u32 stage, u32 sel);
extern void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
extern void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);
extern void GXSetTevSwapModeTable(u32 table, u32 red, u32 green, u32 blue, u32 alpha);
extern void GXSetTexCoordGen2(u32 dst_coord, u32 func, u32 src_param, u32 mtx, u8 normalize, u32 pt_texmtx);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
extern void GXSetZCompLoc(u8 before_tex);
extern u16 GXGetTexObjHeight(void *object);
extern u16 GXGetTexObjWidth(void *object);

s32 gx_cache_init(void) {
    memset(gx_cache, 0xFF, sizeof(*gx_cache));
    gx_cache_force_tev_swap_mode_table(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    gx_cache_force_tev_swap_mode_table(GX_TEV_SWAP1, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_RED);
    gx_cache_force_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_GREEN);
    gx_cache_force_tev_swap_mode_table(GX_TEV_SWAP3, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_BLUE);
    return 1;
}

void gx_cache_invalidate(void) {
    memset(gx_cache, 0xFF, sizeof(*gx_cache));
    gx_cache_force_tev_swap_mode_table(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    gx_cache_force_tev_swap_mode_table(GX_TEV_SWAP1, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_RED);
}

void gx_cache_set_cull_mode(s32 mode) {
    if (mode != gx_cache->cullMode) {
        GXSetCullMode(mode);
        gx_cache->cullMode = mode;
    }
}

void gx_cache_set_blend_mode(s32 type, s32 source, s32 dest, s32 op) {
    if (type == 2) {
        if (gx_cache->blendType == 2 && gx_cache->blendOp == op) {
            return;
        }
        GXSetBlendMode(2, source, dest, op);
        gx_cache->blendType = 2;
        gx_cache->blendSource = source;
        gx_cache->blendDest = dest;
        gx_cache->blendOp = op;
        return;
    }

    if (gx_cache->blendType == type && gx_cache->blendSource == source &&
        gx_cache->blendDest == dest) {
        return;
    }
    GXSetBlendMode(type, source, dest, op);
    gx_cache->blendType = type;
    gx_cache->blendSource = source;
    gx_cache->blendDest = dest;
    gx_cache->blendOp = op;
}

void gx_cache_set_tev_swap_mode_table(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    GXStateSwapTable *table = &gx_cache->swapTable[index];

    if (table->red == red && table->green == green && table->blue == blue && table->alpha == alpha) {
        return;
    }
    GXSetTevSwapModeTable(index, red, green, blue, alpha);
    table->red = red;
    table->green = green;
    table->blue = blue;
    table->alpha = alpha;
}

void gx_cache_force_tev_swap_mode_table(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    GXStateSwapTable *table = &gx_cache->swapTable[index];

    GXSetTevSwapModeTable(index, red, green, blue, alpha);
    table->red = red;
    table->green = green;
    table->blue = blue;
    table->alpha = alpha;
}

void gx_cache_set_tev_swap_mode(s32 stage, s32 ras, s32 tex) {
    GXStateSwapMode *mode = &gx_cache->swapMode[stage];

    if (mode->ras != ras || mode->tex != tex) {
        GXSetTevSwapMode(stage, ras, tex);
        mode->ras = ras;
        mode->tex = tex;
    }
}

void gx_cache_set_color_update(u8 enable) {
    if (gx_cache->colorUpdate == 0xFF || gx_cache->colorUpdate != enable) {
        GXSetColorUpdate(enable);
        gx_cache->colorUpdate = enable;
    }
}

void gx_cache_set_alpha_update(u8 enable) {
    if (gx_cache->alphaUpdate == 0xFF || gx_cache->alphaUpdate != enable) {
        GXSetAlphaUpdate(enable);
        gx_cache->alphaUpdate = enable;
    }
}

void gx_cache_set_z_comp_loc(u8 beforeTexture) {
    if (gx_cache->zCompareLocation == 0xFF || gx_cache->zCompareLocation != beforeTexture) {
        GXSetZCompLoc(beforeTexture);
        gx_cache->zCompareLocation = beforeTexture;
    }
}

static inline void SetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    GXStateTevInput *in = &gx_cache->colorIn[stage];

    if (in->a == a && in->b == b && in->c == c && in->d == d) {
        return;
    }
    GXSetTevColorIn(stage, a, b, c, d);
    in->a = a;
    in->b = b;
    in->c = c;
    in->d = d;
}

void gx_cache_set_tev_color_in(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    SetTevColorIn(stage, a, b, c, d);
}

static inline void SetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    GXStateTevInput *in = &gx_cache->alphaIn[stage];

    if (in->a == a && in->b == b && in->c == c && in->d == d) {
        return;
    }
    GXSetTevAlphaIn(stage, a, b, c, d);
    in->a = a;
    in->b = b;
    in->c = c;
    in->d = d;
}

void gx_cache_set_tev_alpha_in(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    SetTevAlphaIn(stage, a, b, c, d);
}

static inline void SetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    GXStateTevOp *state = &gx_cache->colorOp[stage];

    if (state->out == out && state->scale == scale && state->clamp == clamp && state->op == op &&
        state->bias == bias) {
        return;
    }
    GXSetTevColorOp(stage, op, bias, scale, clamp, out);
    state->op = op;
    state->bias = bias;
    state->scale = scale;
    state->clamp = clamp;
    state->out = out;
}

void gx_cache_set_tev_color_op(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    SetTevColorOp(stage, op, bias, scale, clamp, out);
}

static inline void SetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    GXStateTevOp *state = &gx_cache->alphaOp[stage];

    if (state->out == out && state->scale == scale && state->clamp == clamp && state->op == op &&
        state->bias == bias) {
        return;
    }
    GXSetTevAlphaOp(stage, op, bias, scale, clamp, out);
    state->op = op;
    state->bias = bias;
    state->scale = scale;
    state->clamp = clamp;
    state->out = out;
}

void gx_cache_set_tev_alpha_op(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    SetTevAlphaOp(stage, op, bias, scale, clamp, out);
}

void gx_cache_set_tev_op(s32 stage, s32 mode) {
    s32 color;
    s32 alpha;

    if (stage == 0) {
        color = 10;
        alpha = 5;
    } else {
        color = 0;
        alpha = 0;
    }
    switch (mode) {
    case 1:
        SetTevColorIn(stage, color, 8, 9, 15);
        SetTevAlphaIn(stage, 7, 7, 7, alpha);
        break;
    case 0:
        SetTevColorIn(stage, 15, 8, color, 15);
        SetTevAlphaIn(stage, 7, 4, alpha, 7);
        break;
    case 3:
        SetTevColorIn(stage, 15, 15, 15, 8);
        SetTevAlphaIn(stage, 7, 7, 7, 4);
        break;
    case 4:
        SetTevColorIn(stage, 15, 15, 15, color);
        SetTevAlphaIn(stage, 7, 7, 7, alpha);
        break;
    case 2:
        SetTevColorIn(stage, color, 15, 8, 8);
        SetTevAlphaIn(stage, 7, 4, alpha, 7);
        break;
    }
    SetTevColorOp(stage, 0, 0, 0, 1, 0);
    SetTevAlphaOp(stage, 0, 0, 0, 1, 0);
}

void gx_cache_set_tev_order(s32 stage, s32 coord, s32 map, s32 color) {
    GXStateTevOrder *order = &gx_cache->tevOrder[stage];
    GXStateTexture *texture;

    if (map >= 8) {
        if (order->coord != coord || order->map != 0xFF || order->color != color) {
            GXSetTevOrder(stage, coord, map, color);
            order->coord = coord;
            order->map = 0xFF;
            order->color = color;
            order->width = 0;
            order->height = 0;
        }
    } else {
        texture = &gx_cache->texture[map];
        if (order->coord != coord || order->map != map || order->color != color ||
            order->width != texture->width || order->height != texture->height) {
            GXSetTevOrder(stage, coord, map, color);
            order->coord = coord;
            order->map = map;
            order->color = color;
            order->width = texture->width;
            order->height = texture->height;
        }
    }
}

void gx_cache_set_tev_kcolor_sel(s32 stage, s32 select) {
    if (gx_cache->kColorSelect[stage] != select) {
        GXSetTevKColorSel(stage, select);
        gx_cache->kColorSelect[stage] = select;
    }
}

void gx_cache_set_tev_kalpha_sel(s32 stage, s32 select) {
    if (gx_cache->kAlphaSelect[stage] != select) {
        GXSetTevKAlphaSel(stage, select);
        gx_cache->kAlphaSelect[stage] = select;
    }
}

void gx_cache_set_num_tev_stages(u8 count) {
    if (gx_cache->tevStageCount != count) {
        GXSetNumTevStages(count);
        gx_cache->tevStageCount = count;
    }
}

void gx_cache_set_tev_kcolor(s32 index, GXColor color) {
    if (gx_cache->kColor[index].r != color.r || gx_cache->kColor[index].g != color.g ||
        gx_cache->kColor[index].b != color.b || gx_cache->kColor[index].a != color.a ||
        gx_cache->kColorForm[index] != 0) {
        GXSetTevKColor(index, color);
        gx_cache->kColorForm[index] = 0;
        gx_cache->kColor[index] = color;
    }
}

void gx_cache_load_tex_obj(void *object, s32 index) {
    GXStateTexture *texture = &gx_cache->texture[index];

    texture->width = GXGetTexObjWidth(object);
    texture->height = GXGetTexObjHeight(object);
    GXLoadTexObj(object, index);
}

void gx_cache_set_projection(f32 matrix[4][4], s32 type) {
    f32 projection[7];

    projection[0] = type;
    switch (type) {
    case 0:
        projection[1] = matrix[0][0];
        projection[2] = matrix[0][2];
        projection[3] = matrix[1][1];
        projection[4] = matrix[1][2];
        projection[5] = matrix[2][2];
        projection[6] = matrix[2][3];
        break;
    default:
        projection[1] = matrix[0][0];
        projection[2] = matrix[0][3];
        projection[3] = matrix[1][1];
        projection[4] = matrix[1][3];
        projection[5] = matrix[2][2];
        projection[6] = matrix[2][3];
        break;
    }
    gxutil_set_projectionv(projection);
}

void gx_cache_set_num_ind_stages(u8 count) {
    if (gx_cache->indStageCount != count) {
        GXSetNumIndStages(count);
        gx_cache->indStageCount = count;
    }
}

void gx_cache_set_ind_tex_order(s32 stage, s32 coord, s32 map) {
    GXStateIndOrder *order = &gx_cache->indOrder[stage];
    GXStateTexture *texture;

    /* Retail compares the cached coordinate with the stage number. */
    if (map >= 8) {
        if (order->coord != stage || order->map != map) {
            GXSetIndTexOrder(stage, coord, map);
            order->coord = coord;
            order->map = map;
            order->width = 0;
            order->height = 0;
        }
    } else {
        texture = &gx_cache->texture[map];
        if (order->coord != stage || order->map != map || order->width != texture->width ||
            order->height != texture->height) {
            GXSetIndTexOrder(stage, coord, map);
            order->coord = coord;
            order->map = map;
            order->width = texture->width;
            order->height = texture->height;
        }
    }
}

void gx_cache_set_ind_tex_coord_scale(s32 stage, s32 s, s32 t) {
    GXStateIndScale *scale = &gx_cache->indScale[stage];

    if (scale->s != s || scale->t != t) {
        GXSetIndTexCoordScale(stage, s, t);
        scale->s = s;
        scale->t = t;
    }
}

static inline void SetIndTexMtx(s32 id, const void *offset, s8 exponent) {
    GXStateIndMtx *matrix;

    if (id == 0) {
        return;
    }
    if (id <= 3) {
        matrix = &gx_cache->indMatrix[id - 1];
    } else if (id <= 7) {
        matrix = &gx_cache->indMatrix[id - 5];
    } else if (id <= 11) {
        matrix = &gx_cache->indMatrix[id - 9];
    }
    if (matrix->exponent != exponent || memcmp(matrix, offset, sizeof(matrix->offset)) != 0) {
        GXSetIndTexMtx(id, offset, exponent);
        av_copy_memcpy_words(matrix, offset, sizeof(matrix->offset));
        matrix->exponent = exponent;
    }
}

void gx_cache_set_ind_tex_mtx(s32 id, const void *offset, s8 exponent) {
    SetIndTexMtx(id, offset, exponent);
}

static inline void SetTevIndirect(s32 stage, s32 indStage, s32 format, s32 bias, s32 matrix, s32 wrapS, s32 wrapT,
                                  u8 addPrevious, u8 unmodifiedLod, s32 alpha) {
    GXStateTevIndirect *state = &gx_cache->tevIndirect[stage];

    if (state->indStage != indStage || state->format != format || state->bias != bias || state->matrix != matrix ||
        state->wrapS != wrapS || state->wrapT != wrapT || state->addPrevious != addPrevious ||
        state->unmodifiedLod != unmodifiedLod || state->alpha != alpha) {
        GXSetTevIndirect(stage, indStage, format, bias, matrix, wrapS, wrapT, addPrevious, unmodifiedLod, alpha);
        state->indStage = indStage;
        state->format = format;
        state->bias = bias;
        state->matrix = matrix;
        state->wrapS = wrapS;
        state->wrapT = wrapT;
        state->addPrevious = addPrevious;
        state->unmodifiedLod = unmodifiedLod;
        state->alpha = alpha;
    }
}

void gx_cache_set_tev_indirect(s32 stage, s32 indStage, s32 format, s32 bias, s32 matrix, s32 wrapS, s32 wrapT, u8 addPrevious,
                 u8 unmodifiedLod, s32 alpha) {
    SetTevIndirect(stage, indStage, format, bias, matrix, wrapS, wrapT, addPrevious, unmodifiedLod, alpha);
}

void gx_cache_set_tev_direct(s32 stage) {
    SetTevIndirect(stage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void gx_cache_set_tev_ind_warp(s32 stage, s32 indStage, u8 signedOffset, u8 replace, s32 matrix) {
    GXStateTevBias bias;
    GXStateTevWrap wrap;

    wrap = replace ? GX_STATE_WRAP_0 : GX_STATE_WRAP_OFF;
    bias = signedOffset ? GX_STATE_BIAS_STU : GX_STATE_BIAS_NONE;
    SetTevIndirect(stage, indStage, 0, bias, matrix, wrap, wrap, 0, 0, 0);
}

void gx_cache_set_tev_ind_tile(s32 stage, s32 indStage, u16 tileS, u16 tileT, u16 spacingS, u16 spacingT, s32 format, s32 matrix,
                 s32 bias, s32 alpha) {
    s32 wrapS;
    s32 wrapT;
    f32 offset[2][3];

    switch (tileS) {
    case 256: wrapS = 1; break;
    case 128: wrapS = 2; break;
    case 64: wrapS = 3; break;
    case 32: wrapS = 4; break;
    case 16: wrapS = 5; break;
    default: wrapS = 0; break;
    }
    switch (tileT) {
    case 256: wrapT = 1; break;
    case 128: wrapT = 2; break;
    case 64: wrapT = 3; break;
    case 32: wrapT = 4; break;
    case 16: wrapT = 5; break;
    default: wrapT = 0; break;
    }
    offset[0][0] = spacingS / 1024.0f;
    offset[0][1] = 0.0f;
    offset[0][2] = 0.0f;
    offset[1][0] = 0.0f;
    offset[1][1] = spacingT / 1024.0f;
    offset[1][2] = 0.0f;
    SetIndTexMtx(matrix, offset, 10);
    SetTevIndirect(stage, indStage, format, bias, matrix, wrapS, wrapT, 0, 1, alpha);
}

void gx_cache_set_scissor(u32 left, u32 top, u32 width, u32 height) {
    if (gx_cache->scissorLeft != left || gx_cache->scissorTop != top ||
        gx_cache->scissorWidth != width || gx_cache->scissorHeight != height) {
        GXSetScissor(left, top, width, height);
        gx_cache->scissorLeft = left;
        gx_cache->scissorTop = top;
        gx_cache->scissorWidth = width;
        gx_cache->scissorHeight = height;
    }
}

void gx_cache_set_disp_copy_src(u16 left, u16 top, u16 width, u16 height) {
    if (gx_cache->dispSrcLeft != left || gx_cache->dispSrcTop != top ||
        gx_cache->dispSrcWidth != width || gx_cache->dispSrcHeight != height) {
        GXSetDispCopySrc(left, top, width, height);
        gx_cache->dispSrcLeft = left;
        gx_cache->dispSrcTop = top;
        gx_cache->dispSrcWidth = width;
        gx_cache->dispSrcHeight = height;
    }
}

void gx_cache_set_tex_copy_src(u16 left, u16 top, u16 width, u16 height) {
    if (gx_cache->texSrcLeft != left || gx_cache->texSrcTop != top ||
        gx_cache->texSrcWidth != width || gx_cache->texSrcHeight != height) {
        GXSetTexCopySrc(left, top, width, height);
        gx_cache->texSrcLeft = left;
        gx_cache->texSrcTop = top;
        gx_cache->texSrcWidth = width;
        gx_cache->texSrcHeight = height;
    }
}

void gx_cache_set_disp_copy_dst(u16 width, u16 height) {
    if (gx_cache->dispDstWidth != width || gx_cache->dispDstHeight != height) {
        GXSetDispCopyDst(width, height);
        gx_cache->dispDstWidth = width;
        gx_cache->dispDstHeight = height;
    }
}

void gx_cache_set_tex_copy_dst(u16 width, u16 height, s32 format, u8 mipmap) {
    if (gx_cache->texDstWidth != width || gx_cache->texDstHeight != height ||
        gx_cache->texDstFormat != format || gx_cache->texDstMipmap != mipmap) {
        GXSetTexCopyDst(width, height, format, mipmap);
        gx_cache->texDstWidth = width;
        gx_cache->texDstHeight = height;
        gx_cache->texDstFormat = format;
        gx_cache->texDstMipmap = mipmap;
    }
}

void gx_cache_set_copy_clear(GXColor color, u32 z) {
    if (gx_cache->clearColor.r != color.r || gx_cache->clearColor.g != color.g ||
        gx_cache->clearColor.b != color.b || gx_cache->clearColor.a != color.a ||
        gx_cache->clearZ != z) {
        GXSetCopyClear(color, z);
        gx_cache->clearColor = color;
        gx_cache->clearZ = z;
    }
}

void gx_cache_set_tex_coord_gen2(u32 coord, s32 func, s32 source, u32 matrix, u8 normalize, u32 postMatrix) {
    GXStateTexGen *gen = &gx_cache->texGen[coord];

    if (gen->func != func || gen->source != source || gen->matrix != matrix || gen->normalize != normalize ||
        gen->postMatrix != postMatrix) {
        GXSetTexCoordGen2(coord, func, source, matrix, normalize, postMatrix);
        gen->func = func;
        gen->source = source;
        gen->matrix = matrix;
        gen->normalize = normalize;
        gen->postMatrix = postMatrix;
    }
}

void gx_cache_set_num_tex_gens(u8 count) {
    if (gx_cache->texGenCount != count) {
        GXSetNumTexGens(count);
        gx_cache->texGenCount = count;
    }
}

void gx_cache_set_line_width(u8 width, s32 offset) {
    if (gx_cache->lineWidth != width || gx_cache->lineOffset != offset) {
        GXSetLineWidth(width, offset);
        gx_cache->lineWidth = width;
        gx_cache->lineOffset = offset;
    }
}

void gx_cache_set_point_size(u8 size, s32 offset) {
    if (gx_cache->pointSize != size || gx_cache->pointOffset != offset) {
        GXSetPointSize(size, offset);
        gx_cache->pointSize = size;
        gx_cache->pointOffset = offset;
    }
}

void gx_cache_set_num_chans(u8 count) {
    if (gx_cache->channelCount != count) {
        GXSetNumChans(count);
        gx_cache->channelCount = count;
    }
}

void gx_cache_set_chan_ctrl(u32 id, u8 enable, s32 ambient, s32 material, u32 lights, s32 diffuse, s32 attenuation) {
    GXStateChannel *channel;

    switch (id) {
    case 0:
        channel = &gx_cache->channel[0];
        break;
    case 1:
        channel = &gx_cache->channel[1];
        break;
    case 2:
        channel = &gx_cache->channel[2];
        break;
    case 3:
        break;
    case 4:
        gx_cache_set_chan_ctrl(GX_COLOR0, enable, ambient, material, lights, diffuse, attenuation);
        id = 2;
        channel = &gx_cache->channel[2];
        break;
    case 5:
        gx_cache_set_chan_ctrl(GX_COLOR1, enable, ambient, material, lights, diffuse, attenuation);
        id = 3;
        channel = &gx_cache->channel[3];
        break;
    }
    if (channel->enable == enable && channel->ambient == ambient && channel->material == material &&
        channel->lights == lights && channel->diffuse == diffuse && channel->attenuation == attenuation) {
        return;
    }
    GXSetChanCtrl(id, enable, ambient, material, lights, diffuse, attenuation);
    channel->enable = enable;
    channel->ambient = ambient;
    channel->material = material;
    channel->lights = lights;
    channel->diffuse = diffuse;
    channel->attenuation = attenuation;
}

void gx_cache_set_z_mode(u8 enable, s32 func, u8 update) {
    if (gx_cache->zCompare == enable && gx_cache->zFunc == func && gx_cache->zUpdate == update) {
        return;
    }
    GXSetZMode(enable, func, update);
    gx_cache->zCompare = enable;
    gx_cache->zFunc = func;
    gx_cache->zUpdate = update;
}
