#include "types.h"

typedef struct Sig_fn_12_4F18_MovieModule {
    u8 pad_28[0x28];
    void *field_28;
} Sig_fn_12_4F18_MovieModule;
extern void fn_12_4F18(Sig_fn_12_4F18_MovieModule *);

typedef struct Req {
    u8 pad[0x1c];
    void *buf;
} Req;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x44];
    Req req;
    void *f64;
    s32 f68;
    u8 pad2[0x74 - 0x6c];
    s32 f74;
    u8 flags[8];
    u8 pad3[0xa0 - 0x80];
    s32 fa0;
    u8 pad4[0x2bc - 0xa4];
    s32 f2bc;
    u8 pad5[0x314 - 0x2c0];
    s32 f314;
    u8 pad6[0x640 - 0x318];
    s8 bufs[6][0x100];
    u8 pad7[0x12ec - 0xc40];
    u8 (*cb)(Obj *, Req *);
};

s32 fn_12_72F4(Obj *o) {
    u32 mask;
    s32 i;
    Req *req;
    u8 *flags;
    Obj * base;

    flags = (u8 *)((u32)o + 0x78);
    req = &o->req;
    base = o;
    i = 0;
    o->f68 = o->f2bc;
    *(void **)((u8 *)req + 0x20) = (u8 *)o + 0xc80;
    o->f74 = 1;
    mask = o->f314 << 2;
    o->fa0 = mask;
    for (i = 0; i < 6; i++) {
        if ((s32)mask < 0) {
            req->buf = base->bufs[i];
            flags[i] = o->cb(o, req);
        }
        mask <<= 1;
    }
    fn_12_4F18((Sig_fn_12_4F18_MovieModule *)flags);
    return 0;
}

typedef struct DctFsriParams {
    union {
        unsigned char padding_extent[84];
        struct {
            s8 block_nonzero[6];
        } view_block_nonzero;
        struct {
            unsigned char padding_coefficients[44];
            float *coefficients;
        } view_coefficients;
    } fields;
} DctFsriParams;

typedef struct MPVContext MPVContext;

typedef union MPVDctState {
    union {
        unsigned char padding_extent[84];
        struct {
            DctFsriParams params;
        } view_params;
    } fields;
} MPVDctState;

typedef union MPVTransformWorkspace {
    union {
        unsigned char padding_extent[2304];
        struct {
            float coefficients[9][64];
        } view_coefficients;
    } fields;
} MPVTransformWorkspace;

typedef struct MPVCodingBlock {
    union {
        unsigned char padding_extent[48];
        struct {
            unsigned char padding_coefficients[28];
            void *coefficients;
        } view_coefficients;
        struct {
            unsigned char padding_quant_matrix[32];
            const u8 *quant_matrix;
        } view_quant_matrix;
        struct {
            unsigned char padding_quantizer_scale[36];
            s32 quantizer_scale;
        } view_quantizer_scale;
        struct {
            unsigned char padding_dc_predictor[40];
            s32 *dc_predictor;
        } view_dc_predictor;
        struct {
            unsigned char padding_dc_size_lut[44];
            const u8 *dc_size_lut;
        } view_dc_size_lut;
    } fields;
} MPVCodingBlock;

typedef struct MPVCodingWorkspace {
    union {
        unsigned char padding_extent[52];
        struct {
            MPVCodingBlock block;
        } view_block;
        struct {
            unsigned char padding_non_intra_mode[48];
            s32 non_intra_mode;
        } view_non_intra_mode;
    } fields;
} MPVCodingWorkspace;

struct MPVContext {
    union {
        unsigned char padding_extent[4992];
        struct {
            unsigned char padding_coding[68];
            MPVCodingWorkspace coding;
        } view_coding;
        struct {
            unsigned char padding_dct_state[120];
            MPVDctState dct_state;
        } view_dct_state;
        struct {
            unsigned char padding_quantizer_scale[700];
            u32 quantizer_scale;
        } view_quantizer_scale;
        struct {
            unsigned char padding_dc_predictor_y[792];
            s32 dc_predictor_y;
        } view_dc_predictor_y;
        struct {
            unsigned char padding_dc_predictor_cb[796];
            s32 dc_predictor_cb;
        } view_dc_predictor_cb;
        struct {
            unsigned char padding_dc_predictor_cr[800];
            s32 dc_predictor_cr;
        } view_dc_predictor_cr;
        struct {
            unsigned char padding_transform[832];
            MPVTransformWorkspace transform;
        } view_transform;
        struct {
            unsigned char padding_intra_quant_matrix[3136];
            s8 intra_quant_matrix[64];
        } view_intra_quant_matrix;
        struct {
            unsigned char padding_decode_intra_block[4840];
            int (*decode_intra_block)(void *, void *);
        } view_decode_intra_block;
        struct {
            unsigned char padding_y_dc_size[4856];
            u8 *y_dc_size;
        } view_y_dc_size;
        struct {
            unsigned char padding_chroma_dc_size[4860];
            u8 *chroma_dc_size;
        } view_chroma_dc_size;
    } fields;
};

typedef union MPVCDECIntraCoefficients {
    union {
        unsigned char padding_extent[1536];
        struct {
            f64 pairs[192];
        } view_pairs;
    } fields;
} MPVCDECIntraCoefficients;

extern void fn_12_52C4(DctFsriParams *params);

static inline void MPVCDEC_ClearCoefficients(f64 **cursor) {
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
    *(*cursor)++ = 0.0;
}

s32 MPVCDEC_IntraBlocks(MPVContext *context) {
    MPVCodingBlock *block;
    DctFsriParams *params;
    {
        MPVCDECIntraCoefficients *coefficients =
            (MPVCDECIntraCoefficients *)&context->fields.view_transform.transform.fields
                .view_coefficients.coefficients[3];
        f64 *cursor = coefficients->fields.view_pairs.pairs;
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
        MPVCDEC_ClearCoefficients(&cursor);
    }
    block = &context->fields.view_coding.coding.fields.view_block.block;
    params = &context->fields.view_dct_state.dct_state.fields.view_params.params;
    block->fields.view_quantizer_scale.quantizer_scale =
        context->fields.view_quantizer_scale.quantizer_scale;
    block->fields.view_quant_matrix.quant_matrix =
        (const u8 *)context->fields.view_intra_quant_matrix.intra_quant_matrix;
    context->fields.view_coding.coding.fields.view_non_intra_mode.non_intra_mode = 0;
    block->fields.view_dc_size_lut.dc_size_lut = context->fields.view_y_dc_size.y_dc_size;
    block->fields.view_dc_predictor.dc_predictor =
        &context->fields.view_dc_predictor_y.dc_predictor_y;
    block->fields.view_coefficients.coefficients =
        context->fields.view_transform.transform.fields.view_coefficients.coefficients[3];
    params->fields.view_block_nonzero.block_nonzero[0] =
        context->fields.view_decode_intra_block.decode_intra_block(context, block);
    block->fields.view_coefficients.coefficients =
        context->fields.view_transform.transform.fields.view_coefficients.coefficients[4];
    params->fields.view_block_nonzero.block_nonzero[1] =
        context->fields.view_decode_intra_block.decode_intra_block(context, block);
    block->fields.view_coefficients.coefficients =
        context->fields.view_transform.transform.fields.view_coefficients.coefficients[5];
    params->fields.view_block_nonzero.block_nonzero[2] =
        context->fields.view_decode_intra_block.decode_intra_block(context, block);
    block->fields.view_coefficients.coefficients =
        context->fields.view_transform.transform.fields.view_coefficients.coefficients[6];
    params->fields.view_block_nonzero.block_nonzero[3] =
        context->fields.view_decode_intra_block.decode_intra_block(context, block);
    block->fields.view_dc_size_lut.dc_size_lut = context->fields.view_chroma_dc_size.chroma_dc_size;
    block->fields.view_dc_predictor.dc_predictor =
        &context->fields.view_dc_predictor_cb.dc_predictor_cb;
    block->fields.view_coefficients.coefficients =
        context->fields.view_transform.transform.fields.view_coefficients.coefficients[7];
    params->fields.view_block_nonzero.block_nonzero[4] =
        context->fields.view_decode_intra_block.decode_intra_block(context, block);
    block->fields.view_dc_predictor.dc_predictor =
        &context->fields.view_dc_predictor_cr.dc_predictor_cr;
    block->fields.view_coefficients.coefficients =
        context->fields.view_transform.transform.fields.view_coefficients.coefficients[8];
    params->fields.view_block_nonzero.block_nonzero[5] =
        context->fields.view_decode_intra_block.decode_intra_block(context, block);
    fn_12_52C4(params);
    return 0;
}

/* --- rel/movie_module/fn_12_77F4.c --- */
typedef struct {
    int first;
    int second;
} FnResult;

typedef struct {
    char pad[0x1d8];
    void *value;
} MovieObject;

typedef struct {
    char pad[0xc];
    s16 x;
    s16 y;
} Scale;

extern FnResult div(void *arg0, void *arg1);

void fn_12_77F4(MovieObject *movie, void *arg1, int *out, const Scale *scale) {
    FnResult result;
    s16 x;
    s16 y;
    int first;
    int second;

    result = div(arg1, movie->value);
    first = result.first;
    second = result.second;
    x = scale->x;
    y = scale->y;
    out[0] = (first << 3) * x + (second << 3);
    out[1] = (first << 4) * y + (second << 4);
}

/* MWCC lays out .bss objects defined after the code in reverse definition order. */

struct fn_12_7E58_a {
    f64 v[16];
    f64 w[32];
};

struct fn_12_7E58_b {
    u32 unk_0;
    u32 unk_4;
};

struct fn_12_7E58_c_u0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    s16 unk_C;
    s16 unk_E;
};

typedef struct MovieDecodeContext {
    u8 *lookup;
    s16 *table;
    u8 *data;
    u8 *ref;
} MovieDecodeContext;

typedef struct MovieDecodeContext_u1 {
    u8 *lookup;
    s16 *table;
    u8 *data;
} MovieDecodeContext_u1;
extern void fn_12_7E58(struct fn_12_7E58_a *arg0, struct fn_12_7E58_b *arg1, struct fn_12_7E58_c_u0 *arg2);
extern void fn_12_847C(void *obj, u32 arg1, s32 *arg2, u8 *arg3, s32 *arg4);
extern void fn_12_80BC(f64 *output, MovieDecodeContext *context, s32 mask);
extern void fn_12_8344(f64 *output, MovieDecodeContext_u1 *context, s32 mask);
extern void fn_12_8878(s16 *source, f64 *output, u32 *entries, const u8 *table);

/* --- rel/movie_module/fn_12_7870.c --- */
struct fn_12_7870_Arg2 {
u32 unk_0;
s32 unk_4;
};
struct fn_12_7870_Arg3 {
u8 pad_0[0xC];
s16 unk_C;
s16 unk_E;
};
/* The block position of a macroblock. */
typedef struct MacroblockPos {
    s8 row;
    s8 column;
} MacroblockPos;

typedef struct MacroblockTable {
    u8 unk_0000[0x1344];
    MacroblockPos positions[1];
} MacroblockTable;

/* Gives the offset of a macroblock in a chroma plane (8 lines) and in the luma plane (16 lines). */
void fn_12_7870(MacroblockTable *movie, s32 index, struct fn_12_7870_Arg2 *offset, struct fn_12_7870_Arg3 *stride) {
    MacroblockPos *position;
    s16 column;
    s32 chroma_line;
    s16 luma_stride;
    s16 chroma_stride;
    s32 luma_line;

    position = &movie->positions[index];
    column = position->column;
    chroma_stride = stride->unk_C;
    luma_stride = stride->unk_E;
    chroma_line = position->row * 8;
    luma_line = chroma_line * 2;
    offset->unk_0 = chroma_line * chroma_stride + column * 8;
    offset->unk_4 = luma_line * luma_stride + column * 16;
}

/* --- rel/movie_module/fn_12_78C0.c --- */
/* --- rel/movie_module/fn_12_78C0.c --- */
typedef struct MovieModule_u1 MovieModule_u1;

struct MovieModule_u1 {
    u8 _pad_000[0x2a8];
    void (*update)(MovieModule_u1 *);
    u8 _pad_2ac[0x5c];
    s32 frame_count;
    u8 _pad_30c[0x8];
    s32 field_314;
};

void fn_12_78C0(MovieModule_u1 *movie, s32 frame) {
    s32 end;
    s32 current;
    void (*update)(MovieModule_u1 *);

    end = movie->frame_count;
    current = end - frame + 1;
    movie->field_314 = 0;
    update = movie->update;
    while (current < end) {
        movie->frame_count = current;
        update(movie);
        current++;
    }
    movie->frame_count = end;
}

/* --- rel/movie_module/fn_12_7940.c --- */
typedef struct Sig_fn_12_7E58_MovieBlockOffsets {
    u32 luma;
    u32 chroma;
} Sig_fn_12_7E58_MovieBlockOffsets;
typedef struct Sig_fn_12_7E58_MovieFrameBuffer {
    u8 *luma_top;
    u8 *luma_bottom;
    u8 *chroma;
    s16 luma_stride;
    s16 chroma_stride;
} Sig_fn_12_7E58_MovieFrameBuffer;


typedef struct MovieDecoder_u1 MovieDecoder_u1;

struct MovieDecoder_u1 {
    u8 _pad_000[0xe0];
    f64 *dst;
    u8 _pad_0e4[0x4];
    s32 stride;
    u8 _pad_0ec[0x4];
    u8 *src;
    u8 _pad_0f4[0x234 - 0xf4];
    Sig_fn_12_7E58_MovieFrameBuffer in;
    Sig_fn_12_7E58_MovieFrameBuffer out;
    f64 *block_out;
    u8 _pad_258[0x290 - 0x258];
    void (*get_offsets)(MovieDecoder_u1 *, s32, Sig_fn_12_7E58_MovieBlockOffsets *, Sig_fn_12_7E58_MovieFrameBuffer *);
    u8 _pad_294[0x308 - 0x294];
    s32 count;
    u8 _pad_30c[0xcc0 - 0x30c];
    f64 block[48];
};

/* Gathers an 8x8 block of 8-byte rows from m->src (row pitch m->stride). */
static inline u8 * read_block_read_pointer(MovieDecoder_u1 * owner) { return owner->src; }
static inline void read_block(MovieDecoder_u1 *m, f64 *b) {
    u8 * s;
    s32 st = m->stride;
    s = read_block_read_pointer(m);
    st &= ~7;

    b[0] = *(f64 *)s;
    s += st;
    b[1] = *(f64 *)s;
    s += st;
    b[2] = *(f64 *)s;
    s += st;
    b[3] = *(f64 *)s;
    s += st;
    b[4] = *(f64 *)s;
    s += st;
    b[5] = *(f64 *)s;
    s += st;
    b[6] = *(f64 *)s;
    b[7] = *(f64 *)(s + st);
}

/* Appends the block to m->dst and returns the advanced output pointer. */
static inline f64 *write_block(MovieDecoder_u1 *m, f64 *b) {
    f64 *d = m->dst;

    d[0] = b[0];
    d[1] = b[1];
    d[2] = b[2];
    d[3] = b[3];
    d[4] = b[4];
    d[5] = b[5];
    d[6] = b[6];
    d[7] = b[7];
    return d + 8;
}

void fn_12_7940(MovieDecoder_u1 *m, s32 n) {
    s32 skip;
    f64 *blk;
    Sig_fn_12_7E58_MovieFrameBuffer *fb;
    Sig_fn_12_7E58_MovieFrameBuffer *fbout;
    s16 ystride;
    s16 cstride;
    f64 *out;
    Sig_fn_12_7E58_MovieBlockOffsets ofs;

    fb = &m->in;
    blk = m->block;
    fbout = fb + 1;
    out = m->block_out;
    cstride = fb->chroma_stride;
    ystride = fb->luma_stride;
    m->block_out = out + n * 48 - 48;
    skip = (cstride - 1) * 8;
    while (--n != 0) {
        m->get_offsets(m, m->count - n, &ofs, fb);
        m->stride = ystride;
        m->dst = out;
        m->src = fb->luma_top + ofs.luma;
        read_block(m, blk);
        m->dst = write_block(m, blk);
        m->src = fb->luma_bottom + ofs.luma;
        read_block(m, blk + 8);
        {
            f64 *d = m->dst;
            d[0] = blk[8];
            d[1] = blk[9];
            d[2] = blk[10];
            d[3] = blk[11];
            d[4] = blk[12];
            d[5] = blk[13];
            d[6] = blk[14];
            d[7] = blk[15];
            m->stride = cstride;
            m->dst = d + 8;
        }
        (void)ystride;
        m->src = fb->chroma + ofs.chroma;
        read_block(m, blk + 16);
        m->dst = write_block(m, blk + 16);
        m->src += 8;
        read_block(m, blk + 24);
        m->dst = write_block(m, blk + 24);
        m->src += skip;
        read_block(m, blk + 32);
        m->dst = write_block(m, blk + 32);
        m->src += 8;
        read_block(m, blk + 40);
        out = write_block(m, blk + 40);
        blk = m->block;
        fn_12_7E58( (struct fn_12_7E58_a *)(f64 *)(blk), (struct fn_12_7E58_b *)(Sig_fn_12_7E58_MovieBlockOffsets *)(&ofs), (struct fn_12_7E58_c_u0 *)(Sig_fn_12_7E58_MovieFrameBuffer *)(fbout));
    }
}

/* --- rel/movie_module/fn_12_7E58.c --- */



/* Copies a decoded macroblock (six 8x8 blocks of 8-byte rows, read in order) to the frame: the two
 * 8-row blocks at unk_0/unk_4, then the 16x16 area at unk_8 as left/right halves. */
void fn_12_7E58(struct fn_12_7E58_a *arg0, struct fn_12_7E58_b *arg1, struct fn_12_7E58_c_u0 *arg2) {
    u32 stride;
    u8 *dst;
    u8 *dst_right;
    s32 i;
    f64 *src;
    f64 *src_right;

    stride = arg2->unk_C & ~7;
    dst = (u8 *)(arg2->unk_0 + arg1->unk_0);
    src = arg0->v;
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        dst += stride;
    }
    dst = (u8 *)(arg2->unk_4 + arg1->unk_0);
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        dst += stride;
    }
    stride = arg2->unk_E & ~7;
    dst = (u8 *)(arg2->unk_8 + arg1->unk_4);
    dst_right = dst + 8;
    src_right = src + 8;
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        *(f64 *)dst_right = *src_right++;
        dst += stride;
        dst_right += stride;
    }
    src += 8;
    src_right += 8;
    for (i = 0; i < 8; i++) {
        *(f64 *)dst = *src++;
        *(f64 *)dst_right = *src_right++;
        dst += stride;
        dst_right += stride;
    }
}

/* --- rel/movie_module/fn_12_80BC.c --- */
/* --- rel/movie_module/fn_12_80BC.c --- */
/* --- rel/movie_module/fn_12_80BC.c --- */

void fn_12_80BC(f64 *output, MovieDecodeContext *context, s32 mask) {
    u8 *data;
    u8 *ref;
    s16 *table;
    u8 *lookup;
    s32 count;
    s32 i;
    u8 last;

    table = context->table;
    data = context->data;
    ref = context->ref;
    lookup = context->lookup;
    count = 0;
    do {
        if (mask >= 0) {
            table += 0x40;
            for (i = 0; i < 8; i++) {
                data[0] = (data[0] + ref[0] + 1) >> 1;
                data[1] = (data[1] + ref[1] + 1) >> 1;
                data[2] = (data[2] + ref[2] + 1) >> 1;
                data[3] = (data[3] + ref[3] + 1) >> 1;
                data[4] = (data[4] + ref[4] + 1) >> 1;
                data[5] = (data[5] + ref[5] + 1) >> 1;
                data[6] = (data[6] + ref[6] + 1) >> 1;
                last = ref[7];
                data[7] = (data[7] + last + 1) >> 1;
                ref += 8;
                data += 8;
            }
        } else {
            for (i = 0; i < 8; i++) {
                data[0] = lookup[((data[0] + ref[0] + 1) >> 1) + table[0]];
                data[1] = lookup[((data[1] + ref[1] + 1) >> 1) + table[1]];
                data[2] = lookup[((data[2] + ref[2] + 1) >> 1) + table[2]];
                data[3] = lookup[((data[3] + ref[3] + 1) >> 1) + table[3]];
                data[4] = lookup[((data[4] + ref[4] + 1) >> 1) + table[4]];
                data[5] = lookup[((data[5] + ref[5] + 1) >> 1) + table[5]];
                data[6] = lookup[((data[6] + ref[6] + 1) >> 1) + table[6]];
                last = ref[7];
                data[7] = lookup[((data[7] + last + 1) >> 1) + table[7]];
                ref += 8;
                data += 8;
                table += 8;
            }
        }
        {
            s32 j;
            for (j = 0; j < 8; j++) {
                output[j] = ((f64 *)data)[j - 8];
            }
        }
        output += 8;
        mask <<= 1;
        count++;
    } while (count < 6);
}

/* --- rel/movie_module/fn_12_8344.c --- */

void fn_12_8344(f64 *output, MovieDecodeContext_u1 *context, s32 mask) {
    u8 *data;
    s16 *table;
    s32 i;
    u8 *lookup;
    s32 count;
    u8 *next;

    table = context->table;
    data = context->data;
    lookup = context->lookup;
    count = 0;
    do {
        if (mask >= 0) {
            table += 0x40;
        } else {
            for (i = 0; i < 8; i++) {
                data[0] = lookup[data[0] + table[0]];
                data[1] = lookup[data[1] + table[1]];
                data[2] = lookup[data[2] + table[2]];
                data[3] = lookup[data[3] + table[3]];
                data[4] = lookup[data[4] + table[4]];
                data[5] = lookup[data[5] + table[5]];
                data[6] = lookup[data[6] + table[6]];
                data[7] = lookup[data[7] + table[7]];
                data += 8;
                table += 8;
            }
            data -= 0x40;
        }
        next = data + 0x40;
        for (i = 0; i < 8; i++) {
            output[i] = ((f64 *)data)[i];
        }
        data = next;
        output += 8;
        mask <<= 1;
        count++;
    } while (count < 6);
}

/* --- rel/movie_module/fn_12_847C.c --- */
typedef struct Fn847C_Dest {
    u8 pad_0[0x18];
    u32 unk_18;
    u8 pad_1c[4];
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
} Fn847C_Dest;

void (*lbl_12_bss_4E40[2][4])(void *) __attribute__((aligned(32)));

void fn_12_847C(void *obj, u32 arg1, s32 *arg2, u8 *arg3, s32 *arg4) {
    s32 ah;
    s32 al;
    s32 h;
    s32 w;
    s32 x;
    s32 y;
    Fn847C_Dest *d;
    void (*f)(void *);
    void (*g)(void *);
    s32 sel;
    s32 a;
    s32 b;
    s32 v;

    sel = *(s32 *)((u8 *)obj + 0x19C);
    w = *(s16 *)(arg3 + 0xE);
    h = *(s16 *)(arg3 + 0xC);
    (*(void (**)(void *, u32))((u8 *)obj + 0x290))((void *)obj, *(u32 *)((u8 *)obj + 0x308));
    a = arg4[6];
    b = arg4[7];
    ah = (a / 2) & 1;
    al = a & 1;
    x = ((((b / 2) >> 1) * h) + ((arg2[0]) + (((a / 2) >> 1))));
    y = (((b >> 1) * w) + ((arg2[1]) + ((a >> 1))));
    f = lbl_12_bss_4E40[sel][(((b / 2) & 1) << 1) + ah];
    g = lbl_12_bss_4E40[sel][((b & 1) << 1) + al];
    d = (Fn847C_Dest *)((u8 *)obj + 0xCC);
    d->unk_20 = h;
    d->unk_18 = arg1;
    v = *(s32 *)arg3 + x;
    d->unk_24 = v;
    d->unk_28 = (h + (ah & (sel != 0 ? -1 : 0))) + v;
    f(d);
    d->unk_18 = arg1 + 0x40;
    v = *(s32 *)(arg3 + 4) + x;
    d->unk_24 = v;
    d->unk_28 = (h + (ah & (sel != 0 ? -1 : 0))) + v;
    f(d);
    d->unk_20 = w;
    d->unk_18 = arg1 + 0x80;
    v = *(s32 *)(arg3 + 8) + y;
    d->unk_24 = v;
    d->unk_28 = (w + (al & (sel != 0 ? -1 : 0))) + v;
    g(d);
    d->unk_18 = arg1 + 0xC0;
    d->unk_24 = d->unk_24 + 8;
    d->unk_28 = d->unk_28 + 8;
    g(d);
    d->unk_18 = arg1 + 0x100;
    d->unk_24 = d->unk_24 + (w - 1) * 8;
    d->unk_28 = d->unk_28 + (w - 1) * 8;
    g(d);
    d->unk_18 = arg1 + 0x140;
    d->unk_24 = d->unk_24 + 8;
    d->unk_28 = d->unk_28 + 8;
    g(d);
}


typedef struct fn_12_86B8_MovieModule {
    u8 _pad0[0x110];
    MovieDecodeContext decode;
    u8 _pad120[0x114];
    struct fn_12_7E58_c_u0 references[2];
    u32 field_254;
    u8 _pad258[0x68];
    s32 forward_vector[9];
    s32 backward_vector[9];
    u8 _pad308[0xc];
    s32 field_314;
} fn_12_86B8_MovieModule;

void fn_12_86B8(fn_12_86B8_MovieModule *module) {
    struct fn_12_7E58_b block;
    struct fn_12_7E58_c_u0 *references = module->references;
    MovieDecodeContext *context = &module->decode;

    fn_12_847C(module, (u32)context->data, (s32 *)&block, (u8 *)&references[0], module->forward_vector);
    fn_12_847C(module, (u32)context->ref, (s32 *)&block, (u8 *)&references[1], module->backward_vector);
    {
        u32 value = module->field_254;
        module->field_254 = value + 0x180;
        fn_12_80BC((f64 *)value, context, module->field_314);
    }
}

/* --- rel/movie_module/fn_12_873C.c --- */
typedef struct fn_12_873C_MovieModule {
    u8 _pad110[0x110];
    MovieDecodeContext_u1 decode;
    u8 _pad11c[0x128];
    u32 field_244;
    u8 _pad248[0xc];
    u32 field_254;
    u8 _pad258[0x8c];
    u32 field_2e4;
    u8 _pad2e8[0x2c];
    u32 field_314;
} fn_12_873C_MovieModule;


void fn_12_873C(fn_12_873C_MovieModule *module) {
    MovieDecodeContext_u1 *context = &module->decode;
    u32 value;

    fn_12_847C(module, (u32)context->data, (s32 *)&value, (u8 *)&module->field_244, (s32 *)&module->field_2e4);
    {
        u32 old_value = module->field_254;
        module->field_254 = old_value + 0x180;
        fn_12_8344((f64 *)old_value, context, module->field_314);
    }
}


/* --- rel/movie_module/fn_12_879C.c --- */
typedef struct MovieModule_u2 {
    u8 _pad110[0x110];
    MovieDecodeContext_u1 decode;
    u8 _pad11c[0x118];
    u32 field_234;
    u8 _pad238[0x1c];
    u32 field_254;
    u8 _pad258[0x68];
    u32 field_2c0;
    u8 _pad2c4[0x50];
    u32 field_314;
} MovieModule_u2;

void fn_12_879C(MovieModule_u2 *module) {
    MovieDecodeContext_u1 *context = &module->decode;
    u32 value;

    fn_12_847C(module, (u32)context->data, (s32 *)&value, (u8 *)&module->field_234, (s32 *)&module->field_2c0);
    {
        u32 old_value = module->field_254;
        module->field_254 = old_value + 0x180;
        fn_12_8344((f64 *)old_value, context, module->field_314);
    }
}

/* --- rel/movie_module/fn_12_87FC.c --- */
typedef struct fn_12_87FC_MovieModule {
    u8 _pad0[0x110];
    MovieDecodeContext_u1 decode;
    u8 _pad11c[0x118];
    u8 field_234[0x20];
    u32 field_254;
    u8 _pad258[0x68];
    u8 field_2c0[0x54];
    u32 field_314;
} fn_12_87FC_MovieModule;

void fn_12_87FC(fn_12_87FC_MovieModule *module) {
    struct fn_12_7E58_b block;
    u8 *field_234 = module->field_234;
    MovieDecodeContext_u1 *context = &module->decode;

    fn_12_847C(module, (u32)context->data, (s32 *)&block, field_234, (s32 *)module->field_2c0);
    {
        u32 value = module->field_254;
        module->field_254 = value + 0x180;
        fn_12_8344((f64 *)value, context, module->field_314);
    }
    fn_12_7E58((struct fn_12_7E58_a *)context->data, &block, (struct fn_12_7E58_c_u0 *)(field_234 + 0x10));
}

/* --- rel/movie_module/fn_12_8878.c --- */
static inline void decode8(u8 *dst, const s16 *source, const u8 *table) {
    dst[0] = table[source[0]];
    dst[1] = table[source[1]];
    dst[2] = table[source[2]];
    dst[3] = table[source[3]];
    dst[4] = table[source[4]];
    dst[5] = table[source[5]];
    dst[6] = table[source[6]];
    dst[7] = table[source[7]];
}

void fn_12_8878(s16 *source, f64 *output, u32 *entries, const u8 *table) {
    u32 *p;
    s32 groups;
    u8 *base;
    s32 stride;
    u8 *dst;
    s32 rows;
    s32 i;

    p = entries + 1;
    for (groups = 6; groups > 0; groups--) {
        dst = (u8 *)p[0];
        stride = (s32)p[1];
        p += 2;
        base = dst;
        for (rows = 8; rows != 0; rows--) {
            decode8(dst, source, table);
            dst += stride;
            source += 8;
        }
        stride &= ~7;
        for (rows = 0; rows < 8; rows++) {
            *output++ = *(f64 *)base;
            base += stride;
        }
    }
}

/* --- rel/movie_module/fn_12_89D4.c --- */
/* --- rel/movie_module/fn_12_89D4.c --- */
typedef struct fn_12_89D4_MovieModule {
    u8 _pad0[0x40];
    void *field_40;
    u8 _pad44[0x110];
    u8 field_154;
    u8 _pad155[0xff];
    u32 field_254;
    u8 _pad258[0xe8];
    u8 field_340;
} fn_12_89D4_MovieModule;


void fn_12_89D4(fn_12_89D4_MovieModule *module) {
    u32 value = module->field_254;

    module->field_254 = value + 0x180;
    fn_12_8878( (s16 *)(void *)(&module->field_340), (f64 *)(u32)(value), (u32 *)(void *)(&module->field_154), (const u8 *)(void *)(module->field_40));
}

/* --- rel/movie_module/fn_12_8A10.c --- */
typedef u32 (*fn_12_8A10_Fn0)(u32, u32, void *, u32);
struct fn_12_8A10_Arg0 {
    u8 pad_0[0x254];
    u32 unk_254;
    u8 pad_258[0x38];
    u32 unk_290;
    u8 pad_294[0x74];
    u32 unk_308;
};

void fn_12_8A10(struct fn_12_8A10_Arg0 *arg0) {
    u32 v0;
    u32 v1;
    u32 v2;
    s16 v3;
    u32 v4;
    struct { u32 a[2]; } loc_8;
    /* frame */
    v0 = ((u32)arg0 + 288);
    v1 = ((u32)arg0 + 580);
    v2 = arg0->unk_254;
    arg0->unk_254 = (v2 + 384);
    ((fn_12_8A10_Fn0)arg0->unk_290)((u32)arg0, arg0->unk_308, &loc_8, v1);
    v3 = *(s16 *)((u8 *)v1 + 14);
    *(u32 *)((u8 *)v0 + 4) = (*(u32 *)((u8 *)v1 + 0) + loc_8.a[0]);
    *(u32 *)((u8 *)v0 + 12) = (*(u32 *)((u8 *)v1 + 4) + loc_8.a[0]);
    v4 = *(u32 *)((u8 *)v1 + 8);
    *(u32 *)((u8 *)v0 + 20) = (v4 + loc_8.a[1]);
    *(u32 *)((u8 *)v0 + 28) = (*(u32 *)((u8 *)v0 + 20) + 8);
    *(u32 *)((u8 *)v0 + 36) = (*(u32 *)((u8 *)v0 + 20) + (v3 << 3));
    *(u32 *)((u8 *)v0 + 44) = (*(u32 *)((u8 *)v0 + 36) + 8);
    fn_12_8878( (s16 *)((void *)((u32)arg0 + 832)), (f64 *)(u32)(v2), (u32 *)((void *)v0), (const u8 *)((void *)*(u32 *)((u8 *)(u32)arg0 + 64)));
}
