/* dol/av is one GC/2.5 library; this file and gxutil.c need it. fn_800747D0's early return keeps it over the
 * 30-statement automatic-inlining limit. */
/* GX state cache: setters that skip GX calls which would not change the state. */
#include "types.h"
#include "msl/string.h"
#include "dol/gx_state_cache.h"

GXStateCache *lbl_801A6D38;

extern void fn_800794F0(void *dst, const void *src, s32 size);
extern void fn_80072270(void *projection);

extern void GXSetCullMode(u32 mode);
extern void GXSetDispCopyDst(u16 width, u16 height);
extern void GXSetTexCopyDst(u16 width, u16 height, s32 format, u8 mipmap);
extern void GXSetNumChans(u8 count);
extern void GXSetChanCtrl(u32 channel, u8 enable, s32 ambient, s32 material, u32 lights, s32 diffuse, s32 attenuation);
extern void GXSetIndTexMtx(s32 id, const void *offset, s8 exponent);
extern void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
extern void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
extern void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
extern void GXSetTevKColor(s32 index, GXStateColor color);
extern void GXSetBlendMode(s32 type, s32 source, s32 dest, s32 op);
extern void GXSetColorUpdate(u8 enable);
extern void GXSetAlphaUpdate(u8 enable);
extern void GXSetZMode(u8 enable, s32 func, u8 update);
extern void GXLoadTexObj(void *obj, u32 id);
extern void GXSetCopyClear(GXStateColor color, u32 z);
extern void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
extern void GXSetIndTexCoordScale(u32 ind_state, u32 scale_s, u32 scale_t);
extern void GXSetIndTexOrder(u32 ind_stage, u32 tex_coord, u32 tex_map);
extern void GXSetLineWidth(u8 width, u32 texOffsets);
extern void GXSetNumIndStages(u8 count);
extern void GXSetNumTevStages(u8 count);
extern void GXSetNumTexGens(u8 count);
extern void GXSetPointSize(u8 pointSize, u32 texOffsets);
extern void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
extern void GXSetTevIndirect(s32 stage, s32 indStage, s32 format, s32 bias, s32 matrix, s32 wrapS, s32 wrapT,
                             u8 addPrevious, u8 unmodifiedLod, s32 alpha);
extern void GXSetTevKAlphaSel(u32 stage, u32 sel);
extern void GXSetTevKColorSel(u32 stage, u32 sel);
extern void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
extern void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);
extern void GXSetTevSwapModeTable(u32 table, u32 red, u32 green, u32 blue, u32 alpha);
extern void GXSetTexCoordGen2(u32 coord, s32 func, s32 source, u32 matrix, u8 normalize, u32 postMatrix);
extern void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
extern void GXSetZCompLoc(u8 beforeTexture);
extern u16 GXGetTexObjHeight(void *object);
extern u16 GXGetTexObjWidth(void *object);

s32 fn_80072778(void) {
    memset(lbl_801A6D38, 0xFF, sizeof(*lbl_801A6D38));
    fn_80072A50(0, 0, 1, 2, 3);
    fn_80072A50(1, 0, 1, 2, 0);
    fn_80072A50(2, 0, 1, 2, 1);
    fn_80072A50(3, 0, 1, 2, 2);
    return 1;
}

void fn_80072808(void) {
    memset(lbl_801A6D38, 0xFF, sizeof(*lbl_801A6D38));
    fn_80072A50(0, 0, 1, 2, 3);
    fn_80072A50(1, 0, 1, 2, 0);
}

void fn_80072864(s32 mode) {
    if (mode != lbl_801A6D38->cullMode) {
        GXSetCullMode(mode);
        lbl_801A6D38->cullMode = mode;
    }
}

void fn_800728A8(s32 type, s32 source, s32 dest, s32 op) {
    if (type == 2) {
        if (lbl_801A6D38->blendType == 2 && lbl_801A6D38->blendOp == op) {
            return;
        }
        GXSetBlendMode(2, source, dest, op);
        lbl_801A6D38->blendType = 2;
        lbl_801A6D38->blendSource = source;
        lbl_801A6D38->blendDest = dest;
        lbl_801A6D38->blendOp = op;
        return;
    }

    if (lbl_801A6D38->blendType == type && lbl_801A6D38->blendSource == source &&
        lbl_801A6D38->blendDest == dest) {
        return;
    }
    GXSetBlendMode(type, source, dest, op);
    lbl_801A6D38->blendType = type;
    lbl_801A6D38->blendSource = source;
    lbl_801A6D38->blendDest = dest;
    lbl_801A6D38->blendOp = op;
}

void fn_800729B0(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    GXStateSwapTable *table = &lbl_801A6D38->swapTable[index];

    if (table->red == red && table->green == green && table->blue == blue && table->alpha == alpha) {
        return;
    }
    GXSetTevSwapModeTable(index, red, green, blue, alpha);
    table->red = red;
    table->green = green;
    table->blue = blue;
    table->alpha = alpha;
}

void fn_80072A50(s32 index, s32 red, s32 green, s32 blue, s32 alpha) {
    GXStateSwapTable *table = &lbl_801A6D38->swapTable[index];

    GXSetTevSwapModeTable(index, red, green, blue, alpha);
    table->red = red;
    table->green = green;
    table->blue = blue;
    table->alpha = alpha;
}

void fn_80072AB0(s32 stage, s32 ras, s32 tex) {
    GXStateSwapMode *mode = &lbl_801A6D38->swapMode[stage];

    if (mode->ras != ras || mode->tex != tex) {
        GXSetTevSwapMode(stage, ras, tex);
        mode->ras = ras;
        mode->tex = tex;
    }
}

void fn_80072B28(u8 enable) {
    if (lbl_801A6D38->colorUpdate == 0xFF || lbl_801A6D38->colorUpdate != enable) {
        GXSetColorUpdate(enable);
        lbl_801A6D38->colorUpdate = enable;
    }
}

void fn_80072B7C(u8 enable) {
    if (lbl_801A6D38->alphaUpdate == 0xFF || lbl_801A6D38->alphaUpdate != enable) {
        GXSetAlphaUpdate(enable);
        lbl_801A6D38->alphaUpdate = enable;
    }
}

void fn_80072BD0(u8 beforeTexture) {
    if (lbl_801A6D38->zCompareLocation == 0xFF || lbl_801A6D38->zCompareLocation != beforeTexture) {
        GXSetZCompLoc(beforeTexture);
        lbl_801A6D38->zCompareLocation = beforeTexture;
    }
}

static inline void SetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    GXStateTevInput *in = &lbl_801A6D38->colorIn[stage];

    if (in->a == a && in->b == b && in->c == c && in->d == d) {
        return;
    }
    GXSetTevColorIn(stage, a, b, c, d);
    in->a = a;
    in->b = b;
    in->c = c;
    in->d = d;
}

void fn_80072C24(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    SetTevColorIn(stage, a, b, c, d);
}

static inline void SetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    GXStateTevInput *in = &lbl_801A6D38->alphaIn[stage];

    if (in->a == a && in->b == b && in->c == c && in->d == d) {
        return;
    }
    GXSetTevAlphaIn(stage, a, b, c, d);
    in->a = a;
    in->b = b;
    in->c = c;
    in->d = d;
}

void fn_80072CC4(s32 stage, s32 a, s32 b, s32 c, s32 d) {
    SetTevAlphaIn(stage, a, b, c, d);
}

static inline void SetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    GXStateTevOp *state = &lbl_801A6D38->colorOp[stage];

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

void fn_80072D64(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    SetTevColorOp(stage, op, bias, scale, clamp, out);
}

static inline void SetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    GXStateTevOp *state = &lbl_801A6D38->alphaOp[stage];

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

void fn_80072E20(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out) {
    SetTevAlphaOp(stage, op, bias, scale, clamp, out);
}

void fn_80072EDC(s32 stage, s32 mode) {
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

void fn_800734A8(s32 stage, s32 coord, s32 map, s32 color) {
    GXStateTevOrder *order = &lbl_801A6D38->tevOrder[stage];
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
        texture = &lbl_801A6D38->texture[map];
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

void fn_800735C8(s32 stage, s32 select) {
    if (lbl_801A6D38->kColorSelect[stage] != select) {
        GXSetTevKColorSel(stage, select);
        lbl_801A6D38->kColorSelect[stage] = select;
    }
}

void fn_80073620(s32 stage, s32 select) {
    if (lbl_801A6D38->kAlphaSelect[stage] != select) {
        GXSetTevKAlphaSel(stage, select);
        lbl_801A6D38->kAlphaSelect[stage] = select;
    }
}

void fn_80073678(u8 count) {
    if (lbl_801A6D38->tevStageCount != count) {
        GXSetNumTevStages(count);
        lbl_801A6D38->tevStageCount = count;
    }
}

void fn_800736C0(s32 index, GXStateColor color) {
    if (lbl_801A6D38->kColor[index].r != color.r || lbl_801A6D38->kColor[index].g != color.g ||
        lbl_801A6D38->kColor[index].b != color.b || lbl_801A6D38->kColor[index].a != color.a ||
        lbl_801A6D38->kColorForm[index] != 0) {
        GXSetTevKColor(index, color);
        lbl_801A6D38->kColorForm[index] = 0;
        lbl_801A6D38->kColor[index] = color;
    }
}

void fn_80073778(void *object, s32 index) {
    GXStateTexture *texture = &lbl_801A6D38->texture[index];

    texture->width = GXGetTexObjWidth(object);
    texture->height = GXGetTexObjHeight(object);
    GXLoadTexObj(object, index);
}

void fn_800737E4(f32 matrix[4][4], s32 type) {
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
    fn_80072270(projection);
}

void fn_80073898(u8 count) {
    if (lbl_801A6D38->indStageCount != count) {
        GXSetNumIndStages(count);
        lbl_801A6D38->indStageCount = count;
    }
}

void fn_800738E0(s32 stage, s32 coord, s32 map) {
    GXStateIndOrder *order = &lbl_801A6D38->indOrder[stage];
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
        texture = &lbl_801A6D38->texture[map];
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

void fn_800739E0(s32 stage, s32 s, s32 t) {
    GXStateIndScale *scale = &lbl_801A6D38->indScale[stage];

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
        matrix = &lbl_801A6D38->indMatrix[id - 1];
    } else if (id <= 7) {
        matrix = &lbl_801A6D38->indMatrix[id - 5];
    } else if (id <= 11) {
        matrix = &lbl_801A6D38->indMatrix[id - 9];
    }
    if (matrix->exponent != exponent || memcmp(matrix, offset, sizeof(matrix->offset)) != 0) {
        GXSetIndTexMtx(id, offset, exponent);
        fn_800794F0(matrix, offset, sizeof(matrix->offset));
        matrix->exponent = exponent;
    }
}

void fn_80073A58(s32 id, const void *offset, s8 exponent) {
    SetIndTexMtx(id, offset, exponent);
}

static inline void SetTevIndirect(s32 stage, s32 indStage, s32 format, s32 bias, s32 matrix, s32 wrapS, s32 wrapT,
                                  u8 addPrevious, u8 unmodifiedLod, s32 alpha) {
    GXStateTevIndirect *state = &lbl_801A6D38->tevIndirect[stage];

    if (state->stage != indStage || state->format != format || state->bias != bias || state->matrix != matrix ||
        state->wrapS != wrapS || state->wrapT != wrapT || state->addPrevious != addPrevious ||
        state->unmodifiedLod != unmodifiedLod || state->alpha != alpha) {
        GXSetTevIndirect(stage, indStage, format, bias, matrix, wrapS, wrapT, addPrevious, unmodifiedLod, alpha);
        state->stage = indStage;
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

void fn_80073B50(s32 stage, s32 indStage, s32 format, s32 bias, s32 matrix, s32 wrapS, s32 wrapT, u8 addPrevious,
                 u8 unmodifiedLod, s32 alpha) {
    SetTevIndirect(stage, indStage, format, bias, matrix, wrapS, wrapT, addPrevious, unmodifiedLod, alpha);
}

void fn_80073C6C(s32 stage) {
    SetTevIndirect(stage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void fn_80073D60(s32 stage, s32 indStage, u8 signedOffset, u8 replace, s32 matrix) {
    GXStateTevBias bias;
    GXStateTevWrap wrap;

    wrap = replace ? GX_STATE_WRAP_0 : GX_STATE_WRAP_OFF;
    bias = signedOffset ? GX_STATE_BIAS_STU : GX_STATE_BIAS_NONE;
    SetTevIndirect(stage, indStage, 0, bias, matrix, wrap, wrap, 0, 0, 0);
}

void fn_80073E8C(s32 stage, s32 indStage, u16 tileS, u16 tileT, u16 spacingS, u16 spacingT, s32 format, s32 matrix,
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

void fn_80074188(u32 left, u32 top, u32 width, u32 height) {
    if (lbl_801A6D38->scissorLeft != left || lbl_801A6D38->scissorTop != top ||
        lbl_801A6D38->scissorWidth != width || lbl_801A6D38->scissorHeight != height) {
        GXSetScissor(left, top, width, height);
        lbl_801A6D38->scissorLeft = left;
        lbl_801A6D38->scissorTop = top;
        lbl_801A6D38->scissorWidth = width;
        lbl_801A6D38->scissorHeight = height;
    }
}

void fn_8007423C(u16 left, u16 top, u16 width, u16 height) {
    if (lbl_801A6D38->dispSrcLeft != left || lbl_801A6D38->dispSrcTop != top ||
        lbl_801A6D38->dispSrcWidth != width || lbl_801A6D38->dispSrcHeight != height) {
        GXSetDispCopySrc(left, top, width, height);
        lbl_801A6D38->dispSrcLeft = left;
        lbl_801A6D38->dispSrcTop = top;
        lbl_801A6D38->dispSrcWidth = width;
        lbl_801A6D38->dispSrcHeight = height;
    }
}

void fn_80074300(u16 left, u16 top, u16 width, u16 height) {
    if (lbl_801A6D38->texSrcLeft != left || lbl_801A6D38->texSrcTop != top ||
        lbl_801A6D38->texSrcWidth != width || lbl_801A6D38->texSrcHeight != height) {
        GXSetTexCopySrc(left, top, width, height);
        lbl_801A6D38->texSrcLeft = left;
        lbl_801A6D38->texSrcTop = top;
        lbl_801A6D38->texSrcWidth = width;
        lbl_801A6D38->texSrcHeight = height;
    }
}

void fn_800743C4(u16 width, u16 height) {
    if (lbl_801A6D38->dispDstWidth != width || lbl_801A6D38->dispDstHeight != height) {
        GXSetDispCopyDst(width, height);
        lbl_801A6D38->dispDstWidth = width;
        lbl_801A6D38->dispDstHeight = height;
    }
}

void fn_80074438(u16 width, u16 height, s32 format, u8 mipmap) {
    if (lbl_801A6D38->texDstWidth != width || lbl_801A6D38->texDstHeight != height ||
        lbl_801A6D38->texDstFormat != format || lbl_801A6D38->texDstMipmap != mipmap) {
        GXSetTexCopyDst(width, height, format, mipmap);
        lbl_801A6D38->texDstWidth = width;
        lbl_801A6D38->texDstHeight = height;
        lbl_801A6D38->texDstFormat = format;
        lbl_801A6D38->texDstMipmap = mipmap;
    }
}

void fn_800744F8(GXStateColor color, u32 z) {
    if (lbl_801A6D38->clearColor.r != color.r || lbl_801A6D38->clearColor.g != color.g ||
        lbl_801A6D38->clearColor.b != color.b || lbl_801A6D38->clearColor.a != color.a ||
        lbl_801A6D38->clearZ != z) {
        GXSetCopyClear(color, z);
        lbl_801A6D38->clearColor = color;
        lbl_801A6D38->clearZ = z;
    }
}

void fn_800745A4(u32 coord, s32 func, s32 source, u32 matrix, u8 normalize, u32 postMatrix) {
    GXStateTexGen *gen = &lbl_801A6D38->texGen[coord];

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

void fn_80074660(u8 count) {
    if (lbl_801A6D38->texGenCount != count) {
        GXSetNumTexGens(count);
        lbl_801A6D38->texGenCount = count;
    }
}

void fn_800746A8(u8 width, s32 offset) {
    if (lbl_801A6D38->lineWidth != width || lbl_801A6D38->lineOffset != offset) {
        GXSetLineWidth(width, offset);
        lbl_801A6D38->lineWidth = width;
        lbl_801A6D38->lineOffset = offset;
    }
}

void fn_80074718(u8 size, s32 offset) {
    if (lbl_801A6D38->pointSize != size || lbl_801A6D38->pointOffset != offset) {
        GXSetPointSize(size, offset);
        lbl_801A6D38->pointSize = size;
        lbl_801A6D38->pointOffset = offset;
    }
}

void fn_80074788(u8 count) {
    if (lbl_801A6D38->channelCount != count) {
        GXSetNumChans(count);
        lbl_801A6D38->channelCount = count;
    }
}

void fn_800747D0(u32 id, u8 enable, s32 ambient, s32 material, u32 lights, s32 diffuse, s32 attenuation) {
    GXStateChannel *channel;

    switch (id) {
    case 0:
        channel = &lbl_801A6D38->channel[0];
        break;
    case 1:
        channel = &lbl_801A6D38->channel[1];
        break;
    case 2:
        channel = &lbl_801A6D38->channel[2];
        break;
    case 3:
        break;
    case 4:
        fn_800747D0(0, enable, ambient, material, lights, diffuse, attenuation);
        id = 2;
        channel = &lbl_801A6D38->channel[2];
        break;
    case 5:
        fn_800747D0(1, enable, ambient, material, lights, diffuse, attenuation);
        id = 3;
        channel = &lbl_801A6D38->channel[3];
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

void fn_80074918(u8 enable, s32 func, u8 update) {
    if (lbl_801A6D38->zCompare == enable && lbl_801A6D38->zFunc == func && lbl_801A6D38->zUpdate == update) {
        return;
    }
    GXSetZMode(enable, func, update);
    lbl_801A6D38->zCompare = enable;
    lbl_801A6D38->zFunc = func;
    lbl_801A6D38->zUpdate = update;
}
