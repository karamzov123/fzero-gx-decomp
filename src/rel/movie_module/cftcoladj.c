#include "types.h"
/* Built with -use_lmw_stmw on, like every CRI unit of movie_module: retail saves 5 or more GPRs with stmw/lmw only. */

/* --- rel/movie_module/CFTFX_NoopB.c --- */
/* --- rel/movie_module/CFTFX_NoopB.c --- */
// CFTFX_NoopB: empty in retail (single blr).
void CFTFX_NoopB(void);

/* --- rel/movie_module/CFTFX_Ycc420plnToZ32.c --- */

/* --- rel/movie_module/CFTFX_NoopA.c --- */
// CFTFX_NoopA: empty in retail (single blr).
void CFTFX_NoopA(void);

/* --- rel/movie_module/CFTFX_YToArgb8888AlphaTbl.c --- */
/* --- rel/movie_module/CFTFX_YToArgb8888AlphaTbl.c --- */
/* CFTFX_YToArgb8888AlphaTbl, from the CC0 MK Deception decomp (cftfx.c) */

void CFT_MakeArgb8888ColAdjTbl(void *table);
void CFT_MakeYcc422ColAdjTbl(void *table);
typedef float CFTMtx3D[3][3];
typedef unsigned char CFTConvTable[256];
extern void CFT_MakeInvConvTableCustom(CFTConvTable luma, CFTConvTable chroma_u,
                                       CFTConvTable chroma_v);

/* --- rel/movie_module/CFTFX_YToArgb8888Alpha.c --- */
/* CFTFX_YToArgb8888Alpha, from the CC0 MK Deception decomp (cftfx.c) */

/* --- rel/movie_module/CFTFX_Ycc420plnToAcbycr8888.c --- */
void CFTFX_Ycc420plnToAcbycr8888(const void *source, void *destination, s32 width, s32 height);

void CFTFX_Ycc420plnToAcbycr8888(const void *source, void *destination, s32 width, s32 height);

/* --- rel/movie_module/CFT_Mat3Mul.c --- */
typedef struct Matrix3 {
    f32 m[9];
} Matrix3;

/* --- rel/movie_module/CFT_InvertMtx3D.c --- */
void CFT_InvertMtx3D(CFTMtx3D matrix, CFTMtx3D inverse);

/* --- rel/movie_module/CFT_BuildColorAdjTables.c --- */
void CFT_BuildColorAdjTables(CFTConvTable luma, CFTConvTable chroma_u, CFTConvTable chroma_v);

void CFT_BuildColorAdjTables(CFTConvTable luma, CFTConvTable chroma_u, CFTConvTable chroma_v) {
    int i;
    int j;
    int v;
    int t;
    j = 0;
    v = 0;
    while (j < 0x10) {
        luma[j++] = v++;
        luma[j++] = v;
        v += 2;
    }
    while (j < 0xB0) {
        luma[j] = v;
        luma[j + 1] = v;
        j += 2;
        v++;
    }
    while (j < 0xC0) {
        luma[j] = v;
        v++;
        j++;
    }
    while (j < 0x100) {
        t = 0xFF;
        if (v < 0xFF) {
            t = v;
        }
        luma[j] = t;
        v += 2;
        j++;
    }
    j = 0x80;
    v = j;
    while (j > 0x68) {
        chroma_u[j] = v;
        chroma_v[j] = v;
        chroma_u[j - 1] = v;
        chroma_v[j - 1] = v;
        chroma_u[j - 2] = v;
        chroma_v[j - 2] = v;
        j -= 3;
        v--;
    }
    for (i = j; i >= 0; i--) {
        chroma_u[i] = i * v / j;
        chroma_v[i] = i * v / j;
    }
    v = 0x80;
    t = v;
    while (v < 0x98) {
        chroma_u[v] = t;
        chroma_v[v] = t;
        chroma_u[v + 1] = t;
        chroma_v[v + 1] = t;
        chroma_u[v + 2] = t;
        chroma_v[v + 2] = t;
        v += 3;
        t++;
    }
    i = v;
    for (; v <= 0xFF; v++) {
        chroma_u[v] = t + (0xFF - t) * (v - i) / (0xFF - i);
        chroma_v[v] = t + (0xFF - t) * (v - i) / (0xFF - i);
    }
}

void CFT_InvertMtx3D(CFTMtx3D matrix, CFTMtx3D inverse) {
    float determinant;
    float scale;
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    float h;
    float i;
    a = matrix[0][0];
    b = matrix[0][1];
    c = matrix[0][2];
    d = matrix[1][0];
    e = matrix[1][1];
    f = matrix[1][2];
    g = matrix[2][0];
    h = matrix[2][1];
    i = matrix[2][2];
    scale = 1.0f;
    determinant = (a * e * i + b * f * g + c * d * h) - (a * f * h + b * d * i + c * e * g);
    inverse[0][0] = scale * ((e * i - f * h) / determinant);
    inverse[0][1] = scale * (-(b * i - c * h) / determinant);
    inverse[0][2] = scale * ((b * f - c * e) / determinant);
    inverse[1][0] = scale * (-(d * i - f * g) / determinant);
    inverse[1][1] = scale * ((a * i - c * g) / determinant);
    inverse[1][2] = scale * (-(a * f - c * d) / determinant);
    inverse[2][0] = scale * ((d * h - e * g) / determinant);
    inverse[2][1] = scale * (-(a * h - b * g) / determinant);
    inverse[2][2] = scale * ((a * e - b * d) / determinant);
}

static inline u32 cftPackEvenPixels(u32 luma, u16 chroma) {
    return (luma & 0xFF000000) | ((luma >> 8) & 0x0000FF00) | (((u32)chroma << 8) & 0x00FF0000) |
           ((u32)chroma >> 8);
}

static inline u32 cftPackOddPixels(u32 luma, u16 chroma) {
    return ((luma << 16) & 0xFF000000) | ((luma << 8) & 0x0000FF00) |
           (((u32)chroma << 16) & 0x00FF0000) | ((u32)chroma & 0xFF);
}

static inline void cftStorePixelQuad(u32 *first_output, u32 *second_output, u32 first_luma,
                                     u32 second_luma, u16 first_chroma, u16 second_chroma) {
    first_output[1] = cftPackOddPixels(first_luma, first_chroma);
    second_output[1] = cftPackOddPixels(second_luma, second_chroma);
    first_output[0] = cftPackEvenPixels(first_luma, first_chroma);
    second_output[0] = cftPackEvenPixels(second_luma, second_chroma);
}

void CFT_Mat3Mul(Matrix3 *a, Matrix3 *b, Matrix3 *out) {
    out->m[0] = a->m[0] * b->m[0] + a->m[1] * b->m[3] + a->m[2] * b->m[6];
    out->m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[4] + a->m[2] * b->m[7];
    out->m[2] = a->m[0] * b->m[2] + a->m[1] * b->m[5] + a->m[2] * b->m[8];
    out->m[3] = a->m[3] * b->m[0] + a->m[4] * b->m[3] + a->m[5] * b->m[6];
    out->m[4] = a->m[3] * b->m[1] + a->m[4] * b->m[4] + a->m[5] * b->m[7];
    out->m[5] = a->m[3] * b->m[2] + a->m[4] * b->m[5] + a->m[5] * b->m[8];
    out->m[6] = a->m[6] * b->m[0] + a->m[7] * b->m[3] + a->m[8] * b->m[6];
    out->m[7] = a->m[6] * b->m[1] + a->m[7] * b->m[4] + a->m[8] * b->m[7];
    out->m[8] = a->m[6] * b->m[2] + a->m[7] * b->m[5] + a->m[8] * b->m[8];
}
