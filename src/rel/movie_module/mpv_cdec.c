#include "types.h"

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


void fn_12_86B8(void *arg0) {
    u32 temp_r3;
    s32 sp8;
    void *temp_r31;
    void *temp_r30;
    u32 field_118;
    void * lab_t2;
    void * lab_t2_;

    temp_r31 = (void *)((u8 *)(arg0) + 0x234);
    temp_r30 = (void *)((u8 *)(arg0) + 0x110);
    lab_t2 = (void *)(&sp8);
    lab_t2_ = lab_t2;
    fn_12_847C((void *)(arg0), (u32)(*(u32 *)((u8 *)(arg0) + 280)), (s32 *)(void *)(lab_t2_), (u8 *)((void *)(temp_r31)), (s32 *)((void *)((u8 *)(arg0) + 0x2C0)));
    lab_t2 = (void *)(&sp8);
    lab_t2_ = lab_t2;
    fn_12_847C((void *)(arg0), (u32)(*(u32 *)((u8 *)(temp_r30) + 12)), (s32 *)(void *)(lab_t2_), (u8 *)((void *)((u8 *)(temp_r31) + 0x10)), (s32 *)((void *)((u8 *)(arg0) + 0x2E4)));
    temp_r3 = *(u32 *)((u8 *)(arg0) + 596);
    (*(u32 *)((u8 *)(arg0) + 596)) = (u32) (temp_r3 + 0x180);
    fn_12_80BC( (f64 *)((u32)(temp_r3)), (MovieDecodeContext *)((void *)(temp_r30)), (u32)(*(u32 *)((u8 *)(arg0) + 788)));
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
