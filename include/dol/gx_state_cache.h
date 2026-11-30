#ifndef DOL_GX_STATE_CACHE_H
#define DOL_GX_STATE_CACHE_H

#include "types.h"

/* Shadow of the GX state set through the fn_800727xx..fn_800749xx setters, which skip redundant GX
 * calls. The display heap allocates it (fn_80070158 in avsystem.c); every byte starts as 0xFF, "not
 * set yet". Offsets and widths follow from the setters. */

typedef enum GXStateTevBias {
    GX_STATE_BIAS_NONE = 0,
    GX_STATE_BIAS_STU = 7
} GXStateTevBias;

typedef enum GXStateTevWrap {
    GX_STATE_WRAP_OFF = 0,
    GX_STATE_WRAP_0 = 6
} GXStateTevWrap;

typedef struct GXStateColor {
    u8 r, g, b, a;
} GXStateColor;

typedef struct GXStateSwapTable {
    s32 red, green, blue, alpha;
} GXStateSwapTable;

typedef struct GXStateSwapMode {
    s32 ras, tex;
} GXStateSwapMode;

typedef struct GXStateTevInput {
    s32 a, b, c, d;
} GXStateTevInput;

typedef struct GXStateTevOp {
    s32 op, bias, scale;
    u8 clamp;
    s32 out;
} GXStateTevOp;

typedef struct GXStateTevOrder {
    s32 coord, map, color;
    u16 width, height; /* of the bound texture when the order was set */
} GXStateTevOrder;

typedef struct GXStateTexture {
    u8 object[0x20];
    u16 width, height;
} GXStateTexture;

typedef struct GXStateIndOrder {
    s32 coord, map;
    u16 width, height;
} GXStateIndOrder;

typedef struct GXStateIndScale {
    s32 s, t;
} GXStateIndScale;

typedef struct GXStateIndMtx {
    f32 offset[2][3];
    s8 exponent;
} GXStateIndMtx;

typedef struct GXStateTevIndirect {
    s32 stage, format, bias, matrix, wrapS, wrapT;
    u8 addPrevious, unmodifiedLod;
    s32 alpha;
} GXStateTevIndirect;

typedef struct GXStateTexGen {
    s32 func, source;
    u32 matrix;
    u8 normalize;
    u32 postMatrix;
    u8 pad_14[0xC];
} GXStateTexGen;

typedef struct GXStateChannel {
    u8 enable;
    s32 ambient, material;
    u32 lights;
    s32 diffuse, attenuation;
} GXStateChannel;

typedef struct GXStateCache {
    /* 0x000 */ u8 zCompare;
    /* 0x004 */ s32 zFunc;
    /* 0x008 */ u8 zUpdate;
    /* 0x009 */ u8 lineWidth;
    /* 0x00C */ s32 lineOffset;
    /* 0x010 */ u8 pointSize;
    /* 0x014 */ s32 pointOffset;
    /* 0x018 */ s32 cullMode;
    /* 0x01C */ s32 blendType, blendSource, blendDest, blendOp;
    /* 0x02C */ GXStateSwapTable swapTable[4];
    /* 0x06C */ GXStateSwapMode swapMode[16];
    /* 0x0EC */ u8 colorUpdate;
    /* 0x0ED */ u8 alphaUpdate;
    /* 0x0EE */ u8 zCompareLocation;
    /* 0x0F0 */ GXStateTevInput colorIn[16];
    /* 0x1F0 */ GXStateTevInput alphaIn[16];
    /* 0x2F0 */ GXStateTevOp colorOp[16];
    /* 0x430 */ GXStateTevOp alphaOp[16];
    /* 0x570 */ GXStateTevOrder tevOrder[16];
    /* 0x670 */ s32 kColorSelect[16];
    /* 0x6B0 */ s32 kAlphaSelect[16];
    /* 0x6F0 */ u8 tevStageCount;
    /* 0x6F4 */ s32 kColorForm[4]; /* 0 after a colour is set */
    /* 0x704 */ GXStateColor kColor[4];
    /* 0x714 */ u8 pad_714[0xC];
    /* 0x720 */ GXStateTexture texture[8];
    /* 0x840 */ u8 indStageCount;
    /* 0x844 */ GXStateIndOrder indOrder[4];
    /* 0x874 */ GXStateIndScale indScale[4];
    /* 0x894 */ GXStateIndMtx indMatrix[3];
    /* 0x8E8 */ GXStateTevIndirect tevIndirect[16];
    /* 0xAE8 */ u32 scissorLeft, scissorTop, scissorWidth, scissorHeight;
    /* 0xAF8 */ u8 pad_AF8[4];
    /* 0xAFC */ u16 dispSrcLeft, dispSrcTop, dispSrcWidth, dispSrcHeight;
    /* 0xB04 */ u16 dispDstWidth, dispDstHeight;
    /* 0xB08 */ u16 texSrcLeft, texSrcTop, texSrcWidth, texSrcHeight;
    /* 0xB10 */ u16 texDstWidth, texDstHeight;
    /* 0xB14 */ s32 texDstFormat;
    /* 0xB18 */ u8 texDstMipmap;
    /* 0xB19 */ u8 pad_B19[7];
    /* 0xB20 */ GXStateColor clearColor;
    /* 0xB24 */ u32 clearZ;
    /* 0xB28 */ GXStateTexGen texGen[8];
    /* 0xC28 */ u8 texGenCount;
    /* 0xC29 */ u8 pad_C29[5];
    /* 0xC2E */ u8 channelCount;
    /* 0xC30 */ GXStateChannel channel[4];
    /* 0xC90 */ u8 pad_C90[0x10];
} GXStateCache; /* 0xCA0 bytes */

extern GXStateCache *lbl_801A6D38;

s32 fn_80072778(void);
void fn_80072808(void);
void fn_80072864(s32 mode);
void fn_800728A8(s32 type, s32 source, s32 dest, s32 op);
void fn_800729B0(s32 index, s32 red, s32 green, s32 blue, s32 alpha);
void fn_80072A50(s32 index, s32 red, s32 green, s32 blue, s32 alpha);
void fn_80072AB0(s32 stage, s32 ras, s32 tex);
void fn_80072B28(u8 enable);
void fn_80072B7C(u8 enable);
void fn_80072BD0(u8 beforeTexture);
void fn_80072C24(s32 stage, s32 a, s32 b, s32 c, s32 d);
void fn_80072CC4(s32 stage, s32 a, s32 b, s32 c, s32 d);
void fn_80072D64(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void fn_80072E20(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void fn_80072EDC(s32 stage, s32 mode);
void fn_800734A8(s32 stage, s32 coord, s32 map, s32 color);
void fn_800735C8(s32 stage, s32 select);
void fn_80073620(s32 stage, s32 select);
void fn_80073678(u8 count);
void fn_800736C0(s32 index, GXStateColor color);
void fn_80073778(void *object, s32 index);
void fn_800737E4(f32 matrix[4][4], s32 type);
void fn_80073898(u8 count);
void fn_800738E0(s32 stage, s32 coord, s32 map);
void fn_800739E0(s32 stage, s32 s, s32 t);
void fn_80073A58(s32 id, const void *offset, s8 exponent);
void fn_80073B50(s32 stage, s32 indStage, s32 format, s32 bias, s32 matrix, s32 wrapS, s32 wrapT, u8 addPrevious,
                 u8 unmodifiedLod, s32 alpha);
void fn_80073C6C(s32 stage);
void fn_80073D60(s32 stage, s32 indStage, u8 signedOffset, u8 replace, s32 matrix);
void fn_80073E8C(s32 stage, s32 indStage, u16 tileS, u16 tileT, u16 spacingS, u16 spacingT, s32 format, s32 matrix,
                 s32 bias, s32 alpha);
void fn_80074188(u32 left, u32 top, u32 width, u32 height);
void fn_8007423C(u16 left, u16 top, u16 width, u16 height);
void fn_80074300(u16 left, u16 top, u16 width, u16 height);
void fn_800743C4(u16 width, u16 height);
void fn_80074438(u16 width, u16 height, s32 format, u8 mipmap);
void fn_800744F8(GXStateColor color, u32 z);
void fn_800745A4(u32 coord, s32 func, s32 source, u32 matrix, u8 normalize, u32 postMatrix);
void fn_80074660(u8 count);
void fn_800746A8(u8 width, s32 offset);
void fn_80074718(u8 size, s32 offset);
void fn_80074788(u8 count);
void fn_800747D0(u32 id, u8 enable, s32 ambient, s32 material, u32 lights, s32 diffuse, s32 attenuation);
void fn_80074918(u8 enable, s32 func, u8 update);

#endif
