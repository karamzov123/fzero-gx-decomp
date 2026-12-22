#include "types.h"

typedef unsigned char CFTConvTable[256];

typedef float CFTMtx3D[3][3];


typedef struct MwsYccPlane {
    void *y;
    void *cb;
    void *cr;
    int y_pitch;
    int cb_pitch;
    int cr_pitch;
} MwsYccPlane;

typedef struct CFTYcc420Planar {
    const u8 *y;
    const u8 *cb;
    const u8 *cr;
    s32 y_stride;
    s32 cb_stride;
    s32 cr_stride;
} CFTYcc420Planar;

typedef struct CFTArgb8888Output {
    u8 *data;
    s32 width;
    s32 height;
    s32 stride;
} CFTArgb8888Output;
extern void CFT_BuildColorAdjTables(CFTConvTable luma, CFTConvTable chroma_u, CFTConvTable chroma_v);
extern void CFT_InvertMtx3D(CFTMtx3D matrix, CFTMtx3D inverse);
CFTMtx3D lbl_12_data_EA0 = {
    { 0.30078125f, 0.5859375f, 0.11328125f },
    { -0.171875f, -0.33984375f, 0.51171875f },
    { 0.51171875f, -0.4296875f, -0.08203125f }
};
CFTMtx3D lbl_12_data_EC4 = {
    { 0.256999999f, 0.504000008f, 0.0979999974f },
    { -0.148000002f, -0.291000009f, 0.43900001f },
    { 0.43900001f, -0.368000001f, -0.0710000023f }
};
extern void CFT_Mat3Mul(CFTMtx3D left, CFTMtx3D right, CFTMtx3D product);
void CFT_MakeArgb8888ColAdjTbl(void *table);
void CFT_MakeYcc422ColAdjTbl(void *table);
void mwPlyCalcYccPlane(void *buffer, int width, int height, MwsYccPlane *output);
extern CFTMtx3D cft_rgb_yuv_coeff;
extern CFTMtx3D cft_rgb_yuv_ccir601;
extern CFTConvTable cft_conv_y_itbl;
extern CFTConvTable cft_conv_u_itbl;
extern CFTConvTable cft_conv_v_itbl;
extern float *cft_ptr_y__rgb;
extern float *cft_ptr_cb_rgb;
extern float *cft_ptr_cr_rgb;
extern CFTMtx3D cft_yuv_rgb_coeff;
extern CFTMtx3D cft_basic_ccir601;
extern void CFTFX_Ycc420ToYuyv(const void *, void *, s32, s32);
void mwPlyCalcYccPlaneFromBuf(void *buffer, int width, int height, MwsYccPlane *output);

/* The functions are in reverse order because the unit is built with -inline auto,deferred, which emits them from the
 * last one to the first and lays .bss out the same way. With the objects in this order that gives retail's layout, as
 * in the CC0 MK Deception decomp (cftfx.c), whose order and declarations these are. */
CFTConvTable lbl_12_bss_1E2DC;
CFTConvTable lbl_12_bss_1E1DC;
CFTConvTable lbl_12_bss_1E0DC;
float *lbl_12_bss_1E0D8;
float *lbl_12_bss_1E0D4;
float *lbl_12_bss_1E0D0;
CFTMtx3D lbl_12_bss_1E0AC;
CFTMtx3D lbl_12_bss_1E088;

#define cft_rgb_yuv_coeff lbl_12_data_EA0
#define cft_basic_ccir601 lbl_12_bss_1E088
#define cft_yuv_rgb_coeff lbl_12_bss_1E0AC
#define cft_ptr_cr_rgb lbl_12_bss_1E0D0
#define cft_ptr_cb_rgb lbl_12_bss_1E0D4
#define cft_ptr_y__rgb lbl_12_bss_1E0D8
#define cft_conv_v_itbl lbl_12_bss_1E0DC
#define cft_conv_u_itbl lbl_12_bss_1E1DC
#define cft_conv_y_itbl lbl_12_bss_1E2DC

#define cft_rgb_yuv_ccir601 lbl_12_data_EC4

/* --- rel/movie_module/CFTFX_Ycc420ToYuyv.c --- */


static inline u32 cftPackEvenPixels(u32 luma, u16 chroma) {
    return (luma & 0xFF000000) | ((luma >> 8) & 0x0000FF00) | (((u32)chroma << 8) & 0x00FF0000) |
           ((u32)chroma >> 8);
}

static inline u32 cftPackOddPixels(u32 luma, u16 chroma) {
    return ((luma << 16) & 0xFF000000) | ((luma << 8) & 0x0000FF00) |
           (((u32)chroma << 16) & 0x00FF0000) | ((u32)chroma & 0xFF);
}

static inline void cftStorePixelQuad(u32 *first_output, u32 *second_output, u32 first_luma, u32 second_luma, u16 first_chroma, u16 second_chroma) { first_output[1] = cftPackOddPixels(first_luma, first_chroma);
    second_output[1] = cftPackOddPixels(second_luma, second_chroma);
    first_output[0] = cftPackEvenPixels(first_luma, first_chroma);
    second_output[0] = cftPackEvenPixels(second_luma, second_chroma);
}

void CFTFX_Ycc420ToYuyv(const void *source, void *destination, s32 width, s32 height) {
    MwsYccPlane planes;
    u8 *y0;
    u8 *y1;
    u16 *cb;
    u16 *cr;
    u32 *output0;
    u32 *output1;
    s32 y_step;
    s32 c_step;
    s32 y_rewind;
    s32 block_y;
    s32 blocks_across;
    s32 blocks_down;
    u16 *chroma_base;
    u16 *cb_next;
    u16 chroma_u;
    u16 chroma_v;
    mwPlyCalcYccPlaneFromBuf((void *)source, width, height, &planes);
    blocks_across = width / 4;
    y0 = planes.y;
    chroma_base = planes.cb;
    y1 = (u8 *)planes.y + ((((unsigned long)chroma_base - (unsigned long)planes.y) >> 1) & ~3UL);
    cb = chroma_base;
    cr = planes.cr;
    output0 = destination;
    blocks_down = height / 4;
    output1 = output0 + 8;
    y_step = planes.y_pitch & ~3;
    c_step = planes.cb_pitch & ~1;
    y_rewind = y_step * 2;
    for (block_y = 0; block_y < blocks_down; block_y++) {
        u16 *cr_next = (u16 *)(c_step + (uintptr_t)cr);
        s32 block_x;
        cb_next = (u16 *)(c_step + (uintptr_t)cb);
        for (block_x = 0; block_x < blocks_across; block_x++) {
            if (block_x >= 0 && block_x < blocks_across) {
                u32 first_luma = *(u32 *)y1;
                u32 second_luma = *(u32 *)y0;
                u16 first_chroma = *cb;
                u16 second_chroma = *cr;
                cftStorePixelQuad(output0, output1, first_luma, second_luma, first_chroma,
                                  second_chroma);
                chroma_u = *cb;
                chroma_v = *cr;
                cftStorePixelQuad(output0 + 2, output1 + 2, *(u32 *)y1, *(u32 *)y0, chroma_u,
                                  chroma_v);
            } else {
                output1[0] = output0[0] = 0;
                output1[1] = output0[1] = 0;
                output1[2] = output0[2] = 0;
                output1[3] = output0[3] = 0;
            }
            y0 += y_step;
            y1 += y_step;
            if (block_x >= 0 && block_x < blocks_across) {
                cftStorePixelQuad(output0 + 4, output1 + 4, *(u32 *)y1, *(u32 *)y0, *cb_next,
                                  *cr_next);
                cftStorePixelQuad(output0 + 6, output1 + 6, *(u32 *)y1, *(u32 *)y0, *cb, *cr);
            } else {
                output1[4] = output0[4] = 0;
                output1[5] = output0[5] = 0;
                output1[6] = output0[6] = 0;
                output1[7] = output0[7] = 0;
            }
            y0 += y_step;
            y1 += y_step;
            y0 += 4;
            y1 += 4;
            y0 -= y_rewind;
            output0 += 16;
            output1 += 16;
            cb++;
            cb_next++;
            cr++;
            cr_next++;
            y1 -= y_rewind;
        }
        y0 += y_step;
        y1 += y_step;
        cb = (u16 *)((u8 *)cb + c_step);
        cr = (u16 *)((u8 *)cr + c_step);
    }
}


/* --- rel/movie_module/CFTFX_Ycc420ToArgb8888.c --- */
/* CFTFX_Ycc420ToArgb8888, from the CC0 MK Deception decomp (cftfx.c) */


void CFTFX_Ycc420ToArgb8888(const CFTYcc420Planar *source, const CFTArgb8888Output *destination) {
    s32 block_y;
    s32 block_x;
    s32 width_in_blocks = destination->width / 4;
    s32 y_step = source->y_stride / sizeof(u32);
    s32 height_in_blocks = destination->height / 4;
    s32 output_skip = (u32)(destination->stride - destination->width) / 4 * 16;
    u32 *output = (u32 *)destination->data;
    u32 *y = (u32 *)source->y;
    u32 pixels;
    uintptr_t low = 0;
    for (block_y = 0; block_y < height_in_blocks; block_y++) {
        for (block_x = 0; block_x < width_in_blocks; block_x++) {
            pixels = *y;
            y += y_step;
            (low) = (((pixels) << 16) & 0xFF000000) | (((pixels) & 0xFF) << 8);
            (output)[0] &= (((pixels) & 0xFF000000) | (((pixels) >> 8) & 0x0000FF00)) | 0x00FF00FF;
            (output)[1] &= (low) | 0x00FF00FF;
            pixels = *y;
            y += y_step;
            (low) = (((pixels) << 16) & 0xFF000000) | (((pixels) & 0xFF) << 8);
            (output + 2)[0] &=
                (((pixels) & 0xFF000000) | (((pixels) >> 8) & 0x0000FF00)) | 0x00FF00FF;
            (output + 2)[1] &= (low) | 0x00FF00FF;
            pixels = *y;
            y += y_step;
            (low) = (((pixels) << 16) & 0xFF000000) | (((pixels) & 0xFF) << 8);
            (output + 4)[0] &=
                (((pixels) & 0xFF000000) | (((pixels) >> 8) & 0x0000FF00)) | 0x00FF00FF;
            (output + 4)[1] &= (low) | 0x00FF00FF;
            pixels = *y;
            y += y_step;
            (low) = (((pixels) << 16) & 0xFF000000) | (((pixels) & 0xFF) << 8);
            (output + 6)[0] &=
                (((pixels) & 0xFF000000) | (((pixels) >> 8) & 0x0000FF00)) | 0x00FF00FF;
            (output + 6)[1] &= (low) | 0x00FF00FF;
            y -= y_step * 4;
            low = (uintptr_t)y + 4;
            y = (u32 *)low;
            low = (uintptr_t)output + 64;
            output = (u32 *)low;
        }
        y += y_step * 3;
        output += output_skip;
    }
}


/* --- rel/movie_module/CFTFX_Ycc420ToArgb8888Tbl.c --- */
/* CFTFX_Ycc420ToArgb8888Tbl, from the CC0 MK Deception decomp (cftfx.c) */

typedef float CFTArgbTable[3][256][4];

u32 CFTFX_Ycc420ToArgb8888Tbl(const CFTYcc420Planar *source, const CFTArgb8888Output *destination, const u8 *table) { s32 rewind;
    s32 output_skip;
    const u8 *y = source->y;
    const u8 *row4;
    const u8 *row3;
    s32 block_y;
    s32 block_x;
    s32 width_in_blocks = destination->width / 4;
    s32 height_in_blocks = destination->height / 4;
    s32 y_stride = source->y_stride;
    u32 *output = (u32 *)destination->data;
    const u8 *row2;
    s32 y_skip;
    u32 v0;
    u32 v1;
    rewind = y_stride * 4;
    y_skip = y_stride * 3;
    output_skip = ((destination->stride - destination->width) << 4) & 0xFFFFFFC0;
    for (block_y = 0; block_y < height_in_blocks; block_y++) {
        for (block_x = 0; block_x < width_in_blocks; block_x++) {
            row2 = (u8 *)(y_stride - 4);
            row3 = row2;
            row4 = row2;
            v0 = (((u32)(table)[(y)[0] & 0xFF] & 0xFF) << 24);
            v0 |= (u32)(table)[(y)[1] & 0xFF] << 8;
            v1 = (((u32)(table)[(y)[2] & 0xFF] & 0xFF) << 24);
            v1 |= (u32)(table)[((y) += 4)[-1] & 0xFF] << 8;
            (output)[0] &= v0 | 0x00FF00FF;
            (output)[1] &= v1 | 0x00FF00FF;
            row2 += (u32)(y + 4) - 4;
            v0 = (((u32)(table)[(row2)[0] & 0xFF] & 0xFF) << 24);
            v0 |= (u32)(table)[(row2)[1] & 0xFF] << 8;
            v1 = (((u32)(table)[(row2)[2] & 0xFF] & 0xFF) << 24);
            v1 |= (u32)(table)[((row2) += 4)[-1] & 0xFF] << 8;
            (output + 2)[0] &= v0 | 0x00FF00FF;
            (output + 2)[1] &= v1 | 0x00FF00FF;
            row3 += (u32)(row2 + 4) - 4;
            v0 = (((u32)(table)[(row3)[0] & 0xFF] & 0xFF) << 24);
            v0 |= (u32)(table)[(row3)[1] & 0xFF] << 8;
            v1 = (((u32)(table)[(row3)[2] & 0xFF] & 0xFF) << 24);
            v1 |= (u32)(table)[((row3) += 4)[-1] & 0xFF] << 8;
            (output + 4)[0] &= v0 | 0x00FF00FF;
            (output + 4)[1] &= v1 | 0x00FF00FF;
            row4 += (u32)(row3 + 4) - 4;
            v0 = (((u32)(table)[(row4)[0] & 0xFF] & 0xFF) << 24);
            v0 |= (u32)(table)[(row4)[1] & 0xFF] << 8;
            v1 = (((u32)(table)[(row4)[2] & 0xFF] & 0xFF) << 24);
            v1 |= (u32)(table)[((row4) += 4)[-1] & 0xFF] << 8;
            (output + 6)[0] &= v0 | 0x00FF00FF;
            (output + 6)[1] &= v1 | 0x00FF00FF;
            row3 = (u8 *)(y_stride - 4);
            row3 += (u32)(row4 + 4) - 4;
            y = row3 - rewind + 4;
            output += 16;
        }
        y += y_skip;
        output = (u32 *)((u8 *)output + output_skip);
    }
    return (u32)y_skip;
}


/* --- rel/movie_module/CFTFX_NoopA.c --- */
// CFTFX_NoopA: empty in retail (single blr).
void CFTFX_NoopA(void) {
}


/* --- rel/movie_module/CFTFX_Ycc420ToRgba8Tile.c --- */
typedef struct MovieDst {
    u32 pad0;
    u8 *data;
    s32 stride;
    s32 height;
    s32 width;
} MovieDst;

/* WARNING: compiler-diff device, not original code: helper used at one of two equal sites, so that its locals get
 * their own registers; written out here 54 diff lines, 34 in the best body without it; at both sites 72 */
static inline void cftPackHighPair(const u32 *table, u32 high, u32 low, u32 *output) {
    u32 low_entry;
    u32 high_entry;

    low_entry = *(const u32 *)((const u8 *)table + low);
    high_entry = *(const u32 *)((const u8 *)table + high);
    output[1] = (high_entry & 0xFFFF0000) | (low_entry >> 16);
}

/* Packs the luma of every 4x4 pixel block through a table of 32-bit entries: the high halves go to the first 32 bytes
 * of the GX RGBA8 tile (alpha, red) and the low halves to the second 32 bytes (green, blue). */
void CFTFX_Ycc420ToRgba8Tile(const CFTYcc420Planar *source, const MovieDst *destination, const u32 *table) {
    s32 width;
    u32 offset3;
    s32 x;
    u32 a;
    u32 b;
    s32 y;
    s32 height;
    s32 row;
    const u8 *luma;
    u32 *output0;
    u32 *output1;
    /* WARNING: compiler-diff device, not original code: one-field carriers and their dead zero values; as plain s32
     * 74 diff lines, without the zeros 18. Measured 2026-12-15 (the earlier note, "shift of output_skip too early",
     * was wrong for this body): the row end `y = y - y_step + rewind` is retail's form (`subf r3,y_step,y;
     * add y,r3,rewind`, the sum goes through a temporary in r3). With plain s32 or u32 locals that expression flips the
     * whole allocation (90 to 125 lines: y_step and rewind land in r0 and r3, caller-saved registers); the two-statement form
     * `y -= y_step; y += rewind;` keeps the allocation but writes the difference back into y's register (4 lines).
     * Not changed by: types of the three values, a local for the stride, word steps on a u32 pointer, the sum through
     * a/b/pixels/the four indexes/row/x as the temporary, zeros on plain locals, a parameter copy. One local struct
     * with the three fields behaves exactly like the three one-field carriers (right allocation; 14 to 18 lines without
     * the zeros, 2 with them), so what the carriers supply is struct-field numbering, and the zeros fix the claim order
     * of r26..r28. Nothing here says the original had a struct.
     * Likely original (2026-12-16): r27 and r26 are `(stride >> 2) << 2` and `<< 4` (clrrwi, extlwi), the byte steps of
     * a `const u32 *` luma pointer stepped by `y_step = source->y_stride / sizeof(u32)` (`luma += y_step;`, `luma =
     * luma - y_step * 4 + 1;`, `luma = luma - y_step + y_step * 4;`), with `output0 += output_skip * 4` for
     * output_skip = stride - width, the form of the CC0 MK Deception sibling cnvStaticYcc420plnToA256V. All three steps
     * are then compiler temporaries and no carrier or zero is needed: 9 words, only a rotation of r26..r28 (ours y4 r28,
     * y16 r27, skip r26; retail skip r28, y4 r27, y16 r26). Declaration order, initialisation order, tail statement
     * order, step types, loop form, a dead `low` temporary, an inlined body helper and named byte steps (25-30 words)
     * do not rotate it; the mweppc IR log does not reproduce this function under any 2.x build. */
    struct { s32 value; } output_skip;
    struct { s32 value; } y_step;
    struct { s32 value; } rewind;
    u32 pixels;
    u32 offset1;
    u32 offset0;
    u32 offset2;

    output_skip.value = 0;
    y_step.value = 0;
    rewind.value = 0;
    width = destination->width / 4;
    b = source->y_stride;
    output0 = (u32 *)destination->data;
    luma = source->y;
    height = destination->height / 4;
    output1 = output0 + 8;
    y_step.value = b & ~3;
    rewind.value = (b << 2) & ~15;
    output_skip.value = (destination->stride - destination->width) << 4;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            for (row = 0; row < 4; row++) {
                pixels = *(const u32 *)luma;
                luma += y_step.value;
                offset0 = (pixels >> 22) & 0x3FC;
                offset1 = (pixels >> 14) & 0x3FC;
                offset3 = (pixels << 2) & 0x3FC;
                offset2 = (pixels >> 6) & 0x3FC;
                b = *(const u32 *)((const u8 *)table + offset0);
                a = *(const u32 *)((const u8 *)table + offset1);
                output0[0] = (b & 0xFFFF0000) | (a >> 16);
                cftPackHighPair(table, offset2, offset3, output0);
                output0 += 2;
                a = *(const u32 *)((const u8 *)table + offset0);
                b = *(const u32 *)((const u8 *)table + offset1);
                output1[0] = (a << 16) | (b & 0xFFFF);
                a = *(const u32 *)((const u8 *)table + offset2);
                /* WARNING: compiler-diff device, not original code: volatile view keeps the order of the two table
                 * loads; plain load 8 diff lines */
                b = *(const volatile u32 *)((const u8 *)table + offset3); /* fzgx-allow: S2 volatile view keeps the verified load order */
                output1[1] = (a << 16) | (b & 0xFFFF);
                output1 += 2;
            }
            output0 += 8;
            output1 += 8;
            luma -= rewind.value;
            luma += 4;
        }
        output0 = (u32 *)((u8 *)output0 + output_skip.value);
        output1 = (u32 *)((u8 *)output1 + output_skip.value);
        luma = luma - y_step.value + rewind.value;
    }
}


/* --- rel/movie_module/CFTFX_NoopB.c --- */
/* Build setting, not a device: this unit is built with -use_lmw_stmw on, like every other C unit of movie_module
 * (79 units). Retail evidence (2026-12-04, all movie_module objects): all 113 functions that save 5 or more GPRs use
 * stmw/lmw and none saves them with individual stw or _savegpr; functions saving 1-4 GPRs use stw (MWCC's threshold
 * under this flag). In this file: 4 stmw functions (6-11 registers: CFTFX_MakeYcc422ColAdjTbl, CFTFX_Ycc420ToRgba8Tile, CFTFX_Ycc420ToArgb8888Tbl,
 * CFTFX_Ycc420ToYuyv) and 2 functions saving 1-2 registers with stw (CFT_MakeYcc422DefaultTbl, CFTFX_Ycc420ToArgb8888).
 * So the CRI Sofdec objects were built with lmw/stmw on. */

/* --- rel/movie_module/CFTFX_NoopB.c --- */
// CFTFX_NoopB: empty in retail (single blr).
void CFTFX_NoopB(void) {
}


/* --- rel/movie_module/CFTFX_MakeYcc422ColAdjTbl.c --- */
/* CFT_MakeYcc422ColAdjTbl, from the CC0 MK Deception decomp (cftfx.c) */


#define CFT_CLIP255(value)    \
    if ((value) < 0.0f) {     \
        (value) = 0.0f;       \
    }                         \
    if ((value) > 255.0f) {   \
        (value) = 255.0f;     \
    }


void CFTFX_MakeYcc422ColAdjTbl(void* table)
{
    u32* alpha_high = (u32*)table;
    u32* alpha_low = alpha_high + 0x100;
    u32* chroma_high = alpha_low + 0x100;
    u32* chroma_low = chroma_high + 0x100;
    float value;
    float u_offset;
    float v_offset;
    float y_coefficient;
    float u_coefficient;
    float v_coefficient;
    u32 converted;
    s32 index;

    CFT_BuildColorAdjTables(cft_conv_y_itbl, cft_conv_u_itbl,
                               cft_conv_v_itbl);
    CFT_InvertMtx3D(cft_rgb_yuv_coeff, cft_yuv_rgb_coeff);
    CFT_Mat3Mul(cft_rgb_yuv_ccir601, cft_yuv_rgb_coeff,
                  cft_basic_ccir601);
    y_coefficient = cft_basic_ccir601[0][0];
    u_coefficient = cft_basic_ccir601[1][1];
    v_coefficient = cft_basic_ccir601[2][2];
    u_offset = 128.0f * u_coefficient;
    v_offset = 128.0f * v_coefficient;
    for (index = 0; index < 256; index++) {
        value = y_coefficient * (float)cft_conv_y_itbl[index] + 16.5f;
        CFT_CLIP255(value);
        converted = (u32)value;
        alpha_high[index] = converted << 24;
        alpha_low[index] = converted << 8;
        value = 128.5f + (u_coefficient * (float)cft_conv_u_itbl[index] - u_offset);
        CFT_CLIP255(value);
        converted = (u32)value;
        chroma_high[index] = converted << 16;
        value = 128.5f + (v_coefficient * (float)cft_conv_v_itbl[index] - v_offset);
        CFT_CLIP255(value);
        converted = (u32)value;
        chroma_low[index] = converted;
    }
}


/* --- rel/movie_module/CFT_MakeYcc422DefaultTbl.c --- */
/* CFT_MakeArgb8888ColAdjTbl, from the CC0 MK Deception decomp (cftfx.c) */


void CFT_MakeYcc422DefaultTbl(void* buffer)
{
    s32 index;

    cft_ptr_y__rgb = (float*)buffer;
    cft_ptr_cb_rgb = (float*)((u8*)buffer + 0x1000);
    cft_ptr_cr_rgb = (float*)((u8*)buffer + 0x2000);
    CFT_BuildColorAdjTables(cft_conv_y_itbl, cft_conv_u_itbl,
                               cft_conv_v_itbl);
    CFT_InvertMtx3D(cft_rgb_yuv_coeff, cft_yuv_rgb_coeff);
    for (index = 0; index < 256; index++) {
        cft_ptr_y__rgb[(index << 2) + 1] = cft_yuv_rgb_coeff[0][0] * (float)cft_conv_y_itbl[index];
        cft_ptr_y__rgb[(index << 2) + 2] = cft_yuv_rgb_coeff[1][0] * (float)cft_conv_y_itbl[index];
        cft_ptr_y__rgb[(index << 2) + 3] = cft_yuv_rgb_coeff[2][0] * (float)cft_conv_y_itbl[index];
        cft_ptr_y__rgb[(index << 2) + 0] = 255.0f;
        cft_ptr_cb_rgb[(index << 2) + 1] = cft_yuv_rgb_coeff[0][1] * ((float)cft_conv_u_itbl[index] - 128.0f);
        cft_ptr_cb_rgb[(index << 2) + 2] = cft_yuv_rgb_coeff[1][1] * ((float)cft_conv_u_itbl[index] - 128.0f);
        cft_ptr_cb_rgb[(index << 2) + 3] = cft_yuv_rgb_coeff[2][1] * ((float)cft_conv_u_itbl[index] - 128.0f);
        cft_ptr_cr_rgb[(index << 2) + 1] = cft_yuv_rgb_coeff[0][2] * ((float)cft_conv_v_itbl[index] - 128.0f);
        cft_ptr_cr_rgb[(index << 2) + 2] = cft_yuv_rgb_coeff[1][2] * ((float)cft_conv_v_itbl[index] - 128.0f);
        cft_ptr_cr_rgb[(index << 2) + 3] = cft_yuv_rgb_coeff[2][2] * ((float)cft_conv_v_itbl[index] - 128.0f);
    }
}


/* --- rel/movie_module/CFTFX_NoopC.c --- */
// CFTFX_NoopC: empty in retail (single blr).
void CFTFX_NoopC(void) {
}


/* --- rel/movie_module/CFTFX_NoopD.c --- */
// CFTFX_NoopD: empty in retail (single blr).
void CFTFX_NoopD(void) {
}


/* --- rel/movie_module/CFTFX_NoopE.c --- */
// CFTFX_NoopE: empty in retail (single blr).
void CFTFX_NoopE(void) {
}


/* --- rel/movie_module/CFTFX_NoopF.c --- */
// CFTFX_NoopF: empty in retail (single blr).
void CFTFX_NoopF(void) {
}

