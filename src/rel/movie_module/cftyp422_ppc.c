#include "types.h"
#include "byte_order.h"
#include "sofdec/cft_ycc.h"
#include "sofdec/cft_y84c44_ppc.h"
#include "sofdec/cft_yuyv_ppc.h"

const char cft_version_string[] = "\nCRI CFT/GC Ver.1.29 Build:May  9 2003 15:17:25\n";

/* Split the luma range into two ramps with half and full opacity. */
void CFT_InitSplitLumaArgbTable(CFTArgbTable *table) {
    s32 chroma;
    s32 lower;
    s32 upper;
    f32 *cb = (f32 *)&table->planes.cb;
    f32 *cr = (f32 *)&table->planes.cr;
    f32 *y = (f32 *)&table->planes.y;
    f32 luma;
    s32 level;

    for (chroma = 0; chroma < 256; chroma++) {
        cb[chroma * CFT_CHANNELS + CFT_BLUE] = 0.5f + 2.017f * (f32)(chroma - 128);
        cb[chroma * CFT_CHANNELS + CFT_GREEN] = 0.5f + -0.392f * (f32)(chroma - 128);
        cb[chroma * CFT_CHANNELS + CFT_RED] = 0.0f;
        cb[chroma * CFT_CHANNELS + CFT_ALPHA] = 0.0f;
        cr[chroma * CFT_CHANNELS + CFT_BLUE] = 0.0f;
        cr[chroma * CFT_CHANNELS + CFT_GREEN] = 0.5f + -0.813f * (f32)(chroma - 128);
        cr[chroma * CFT_CHANNELS + CFT_RED] = 0.5f + 1.596f * (f32)(chroma - 128);
        cr[chroma * CFT_CHANNELS + CFT_ALPHA] = 0.0f;
    }
    for (lower = 0; lower < 16; lower++) {
        y[lower * CFT_CHANNELS + CFT_BLUE] = 0.0f;
        y[lower * CFT_CHANNELS + CFT_GREEN] = 0.0f;
        y[lower * CFT_CHANNELS + CFT_RED] = 0.0f;
        y[lower * CFT_CHANNELS + CFT_ALPHA] = 0.0f;
    }
    for (lower = 16; lower < 128; lower++) {
        level = ((lower - 16) << 8) / 112;
        luma = 0.5f + 1.164f * (f32)(level - 16);
        y[lower * CFT_CHANNELS + CFT_BLUE] = luma;
        y[lower * CFT_CHANNELS + CFT_GREEN] = luma;
        y[lower * CFT_CHANNELS + CFT_RED] = luma;
        y[lower * CFT_CHANNELS + CFT_ALPHA] = 127.0f;
    }
    for (upper = 128; upper < 144; upper++) {
        y[upper * CFT_CHANNELS + CFT_BLUE] = 278.696f;
        y[upper * CFT_CHANNELS + CFT_GREEN] = 278.696f;
        y[upper * CFT_CHANNELS + CFT_RED] = 278.696f;
        y[upper * CFT_CHANNELS + CFT_ALPHA] = 255.0f;
    }
    for (upper = 144; upper < 256; upper++) {
        level = 255 - (((upper - 144) << 8) / 112);
        luma = 0.5f + 1.164f * (f32)(level - 16);
        y[upper * CFT_CHANNELS + CFT_BLUE] = luma;
        y[upper * CFT_CHANNELS + CFT_GREEN] = luma;
        y[upper * CFT_CHANNELS + CFT_RED] = luma;
        y[upper * CFT_CHANNELS + CFT_ALPHA] = 255.0f;
    }
}

/* YCbCr -> RGB conversion tables (Y, Cb, Cr) plus an alpha ramp in column 0. */
void CFT_InitAlphaRampArgbTable(s32 reverse, s32 lo, s32 hi, CFTArgbTable *table) {
    s32 i;
    s32 j;
    f32 scale;
    CFTArgbEntry *t = (CFTArgbEntry *)table;
    s32 k;
    s32 m;

    for (i = 0, k = 256, m = 512; i < 256; i++, k++, m++) {
        f32 y = 1.164f * (f32)(i - 16) + 0.5f;
        t[i][CFT_BLUE] = y;
        t[i][CFT_GREEN] = y;
        t[i][CFT_RED] = y;
        t[k][CFT_BLUE] = 2.017f * (f32)(i - 128) + 0.5f;
        t[k][CFT_GREEN] = -0.392f * (f32)(i - 128) + 0.5f;
        t[k][CFT_RED] = 0.0f;
        t[k][CFT_ALPHA] = 0.0f;
        t[m][CFT_BLUE] = 0.0f;
        t[m][CFT_GREEN] = -0.813f * (f32)(i - 128) + 0.5f;
        t[m][CFT_RED] = 1.596f * (f32)(i - 128) + 0.5f;
        t[m][CFT_ALPHA] = 0.0f;
    }

    scale = 255.0f / (f32)(hi - lo);
    if (reverse == 1) {
        for (i = 0, j = 255; i < 256; i++, j--) {
            if (i < lo) {
                t[i][CFT_ALPHA] = 255.0f;
            } else if (i > hi) {
                t[i][CFT_ALPHA] = 0.0f;
            } else {
                t[i][CFT_ALPHA] = scale * (f32)(hi - j);
            }
        }
    } else {
        for (i = 0; i < 256; i++) {
            if (i < lo) {
                t[i][CFT_ALPHA] = 0.0f;
            } else if (i > hi) {
                t[i][CFT_ALPHA] = 255.0f;
            } else {
                t[i][CFT_ALPHA] = scale * (f32)(i - lo);
            }
        }
    }
}

/* CRI CFT/GC: Ycc420 planar -> Y8 + C44 tiles (CFT_Ycc420plnToY84C44 in CRI's library). The luma plane
 * becomes 8x4 tiles (four 8-byte rows per tile), the two chroma planes become tiles of four rows of two
 * words, each word interleaving two Cb and two Cr samples. Cache control and the luma tile store are the
 * inline-assembly macros of sofdec/cft_y84c44_ppc.h, which is why their operands are register variables.
 *
 * The rows of a tile are read at a variable offset from the first row's pointer; the compiler turns the
 * three offsets of each plane into pointers of their own. stride, stride2 and stride3 are used by both
 * halves, in bytes for luma and in words for chroma. */
void CFT_Ycc420plnToY84C44(CFTYcc420Planar *src, u8 *dst_y, register u32 *c_output, s32 width, s32 height) {
    register f64 *y_output = (f64 *)dst_y;
    register const f64 *y_row;
    const u32 *cb_row;
    const u32 *cr_row;
    register s32 next;
    s32 stride;
    s32 stride2;
    s32 stride3;
    s32 cb_stride;
    s32 count;
    s32 rows;
    s32 advance;
    s32 y_skip;
    s32 skip;
    s32 tile_x;
    s32 tile_y;
    u32 cb;
    u32 cr;

    y_output--;
    next = sizeof(f64);
    stride = src->y_stride;
    y_row = (const f64 *)src->y;
    stride2 = stride * 2;
    stride3 = stride * 3;
    advance = stride3 / 8;
    count = stride / 8;
    rows = height / 4;
    y_skip = (width - stride) / 8;
    for (tile_y = 0; tile_y < rows; tile_y++) {
        for (tile_x = 0; tile_x < count; tile_x++) {
            register f64 row0, row1, row2, row3;

            CFT_CACHE_ZERO(y_output, next);
            row0 = *y_row;
            row1 = *(const f64 *)((const u8 *)y_row + stride);
            row2 = *(const f64 *)((const u8 *)y_row + stride2);
            row3 = *(const f64 *)((const u8 *)y_row + stride3);
            CFT_CACHE_TOUCH(y_row, next);
            y_row++;
            CFT_STORE_Y8_TILE(y_output, row0, row1, row2, row3);
        }
        y_output += y_skip * 4;
        y_row += advance;
    }

    c_output--;
    next = sizeof(u32);
    cb_stride = src->cb_stride;
    cb_row = (const u32 *)src->cb;
    cr_row = (const u32 *)src->cr;
    count = src->y_stride / 2 / 4;
    skip = (cb_stride - src->y_stride / 2) / 4;
    rows = height / 2 / 4;
    stride = cb_stride / 4;
    stride2 = stride * 2;
    stride3 = stride * 3;
    for (tile_y = 0; tile_y < rows; tile_y++) {
        for (tile_x = 0; tile_x < count; tile_x++) {
            CFT_CACHE_ZERO(c_output, next);
#define STORE_CHROMA_ROW(offset)                                              \
    cr = BE32(cr_row[offset]);                                                \
    cb = BE32(cb_row[offset]);                                                \
    *++c_output = BE32((cb & 0xff000000) | ((cr >> 8) & 0x00ff0000) |         \
                       ((cb >> 8) & 0x0000ff00) | ((cr >> 16) & 0x000000ff)); \
    *++c_output = BE32(((cb << 16) & 0xff000000) | ((cr << 8) & 0x00ff0000) | \
                       ((cb << 8) & 0x0000ff00) | (cr & 0x000000ff))
            STORE_CHROMA_ROW(0);
            STORE_CHROMA_ROW(stride);
            STORE_CHROMA_ROW(stride2);
            STORE_CHROMA_ROW(stride3);
#undef STORE_CHROMA_ROW
            cb_row++;
            cr_row++;
        }
        c_output += skip * 8;
        cb_row += stride3 + skip;
        cr_row += stride3 + skip;
    }
}



/* CRI CFT/GC: Ycc420 planar -> Ycc422 (YUYV) packed through lookup tables. `y_hi` points at four
 * consecutive 256-entry tables (luma in the high byte position of a pixel pair, luma in the low one,
 * Cb, Cr), each entry already shifted into place, so one output word is the OR of four lookups.
 * Each pass of the outer loop converts two luma rows, which share one chroma row, into two output
 * rows; the inner loop consumes two words of Cb and Cr and four words of each luma row (16 pixels),
 * as eight pixel pairs.
 *
 * The prefetch is CFT_CACHE_TOUCH from sofdec/cft_y84c44_ppc.h (inline assembly, as in the
 * neighbouring converters). That keeps the IR optimiser off for the whole function, so every
 * statement below reaches the back end as written: fields are reloaded, and statement and
 * declaration order decide the registers. `prefetch`, `y0` and `y1` are `register` because they are
 * operands of the assembly statement.
 *
 * The statement order inside a pixel pair carries the match in two ways:
 * - The back end starts a new block at the first statement after a block has passed 100
 *   instructions, and it merges an index extraction with its table scaling only inside one block.
 *   Retail has exactly two unmerged extractions (the Cb index of pair 4 and the row-0 low index of
 *   pair 7). That fixes how much code comes before each of them, hence `j` first and `k` and the
 *   row-0 low index before the chroma lookups.
 * - Pairs 2 and 6 are written chroma first, then row 0, then row 1, and they take the address of
 *   row 1's low-table entry before `i` is reused for the row-1 high lookup. The compiler numbers its
 *   scaled-index temporaries in source order and colours them in reverse; retail's registers in
 *   these two pairs (row 1's high index in r3, row 0's in r4) need row 1's low index scaled before
 *   its high index. With `d1 |= y_lo[i]` after the store instead, 59 of 265 words differ. */
void CFT_Ycc420plnToYcc422Tbl(CFTYcc420Planar *src, CFTYcc422Output *dst, u32 *y_hi) {
    register s32 prefetch;
    u32 a;
    u32 first_row_word;
    const u32 *y_lo;
    const u32 *cb_tbl;
    const u32 *cr_tbl;
    s32 width;
    u32 row_bytes;
    u32 *out_row;
    u32 *out_next_row;
    u32 *row_end;
    u32 *out_end;
    register const u32 *luma_row;
    register const u32 *luma_next_row;
    const u32 *cb;
    const u32 *cr;
    u32 b;
    u32 u;
    u32 v;
    u32 second_row_word;
    u32 c;
    u32 height;
    u32 buf_width;
    u32 buf_height;
    s32 y_skip;
    s32 c_skip;
    u32 out_skip;
    const u32 *lo1;
    u32 line_step;
    u32 i;
    u32 j;
    u32 k;

    y_lo = y_hi + 256;
    cb_tbl = y_lo + 256;
    cr_tbl = cb_tbl + 256;
    prefetch = 0x20;
    luma_row = (const u32 *)src->y - 1;
    luma_next_row = luma_row + src->y_stride / sizeof(u32);
    cb = (const u32 *)src->cb - 1;
    cr = (const u32 *)src->cr - 1;
    /* All six pointers start one word early: the loop uses pre-increment accesses. */
    out_row = (u32 *)dst->pixels;
    out_row--;
    buf_width = dst->buffer_width;
    if (buf_width == 0) {
        buf_width = 640;
    }
    dst->buffer_width = buf_width;
    buf_height = dst->buffer_height;
    if (buf_height == 0) {
        buf_height = 480;
    }
    dst->buffer_height = buf_height;
    width = src->y_stride;
    if (width > dst->buffer_width) {
        width = dst->buffer_width;
    } else {
        out_row += (dst->buffer_width - dst->width) * 2 / 2 / 4;
    }
    height = dst->height;
    if (height > dst->buffer_height) {
        height = dst->buffer_height;
    } else {
        out_row += dst->buffer_width * (dst->buffer_height - height * dst->line_step) / 4;
    }
    line_step = dst->line_step;
    /* Bytes written per output row: two bytes per pixel, in whole words. */
    row_bytes = width * 2 * sizeof(u16) / 2 / sizeof(u32) * sizeof(u32);
    out_next_row = out_row + dst->buffer_width * line_step / 2;
    y_skip = src->y_stride / 4 * 2 - width / 4;
    c_skip = (src->cb_stride - width / 2) / 4;
    out_skip = (line_step * (dst->buffer_width * 2) - width) / 2;
    out_end = out_row + line_step * (dst->buffer_width / 2 * height);
    while (out_end > out_row) {
        row_end = (u32 *)((u8 *)out_row + row_bytes);
        while (row_end > out_row) {
            CFT_CACHE_TOUCH(luma_row, prefetch);
            u = BE32(*++cb);
            v = BE32(*++cr);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            /* Pair 1: luma bytes 3 and 2 of the first words, chroma byte 3. */
            j = u >> 24;
            i = a >> 24;
            first_row_word = y_hi[i];
            i = b >> 24;
            second_row_word = y_hi[i];
            k = v >> 24;
            i = (a >> 16) & 0xFF;
            c = cb_tbl[j];
            c |= cr_tbl[k];
            first_row_word |= c;
            second_row_word |= c;
            first_row_word |= y_lo[i];
            *++out_row = BE32(first_row_word);
            i = (b >> 16) & 0xFF;
            second_row_word |= y_lo[i];
            *++out_next_row = BE32(second_row_word);
            /* Pair 2: luma bytes 1 and 0, chroma byte 2: chroma, row 0, row 1 (see above). */
            j = (u >> 16) & 0xFF;
            c = cb_tbl[j];
            k = (v >> 16) & 0xFF;
            c |= cr_tbl[k];
            i = (a >> 8) & 0xFF;
            first_row_word = y_hi[i];
            first_row_word |= c;
            i = a & 0xFF;
            first_row_word |= y_lo[i];
            i = b & 0xFF;
            lo1 = &y_lo[i];
            i = (b >> 8) & 0xFF;
            second_row_word = y_hi[i];
            *++out_row = BE32(first_row_word);
            second_row_word |= c;
            second_row_word |= *lo1;
            *++out_next_row = BE32(second_row_word);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            /* Pair 3: luma bytes 3 and 2 of the second words, chroma byte 1. */
            j = (u >> 8) & 0xFF;
            i = a >> 24;
            first_row_word = y_hi[i];
            i = b >> 24;
            second_row_word = y_hi[i];
            k = (v >> 8) & 0xFF;
            i = (a >> 16) & 0xFF;
            c = cb_tbl[j];
            c |= cr_tbl[k];
            first_row_word |= c;
            second_row_word |= c;
            first_row_word |= y_lo[i];
            *++out_row = BE32(first_row_word);
            i = (b >> 16) & 0xFF;
            second_row_word |= y_lo[i];
            *++out_next_row = BE32(second_row_word);
            /* Pair 4: luma bytes 1 and 0, chroma byte 0. */
            j = u & 0xFF;
            i = (a >> 8) & 0xFF;
            first_row_word = y_hi[i];
            i = (b >> 8) & 0xFF;
            second_row_word = y_hi[i];
            k = v & 0xFF;
            i = a & 0xFF;
            c = cb_tbl[j];
            c |= cr_tbl[k];
            first_row_word |= c;
            second_row_word |= c;
            first_row_word |= y_lo[i];
            *++out_row = BE32(first_row_word);
            i = b & 0xFF;
            second_row_word |= y_lo[i];
            *++out_next_row = BE32(second_row_word);
            CFT_CACHE_TOUCH(luma_next_row, prefetch);
            u = BE32(*++cb);
            v = BE32(*++cr);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            /* Pair 5: luma bytes 3 and 2 of the first words, chroma byte 3. */
            j = u >> 24;
            i = a >> 24;
            first_row_word = y_hi[i];
            i = b >> 24;
            second_row_word = y_hi[i];
            k = v >> 24;
            i = (a >> 16) & 0xFF;
            c = cb_tbl[j];
            c |= cr_tbl[k];
            first_row_word |= c;
            second_row_word |= c;
            first_row_word |= y_lo[i];
            *++out_row = BE32(first_row_word);
            i = (b >> 16) & 0xFF;
            second_row_word |= y_lo[i];
            *++out_next_row = BE32(second_row_word);
            /* Pair 6: luma bytes 1 and 0, chroma byte 2: chroma, row 0, row 1 (see above). */
            j = (u >> 16) & 0xFF;
            c = cb_tbl[j];
            k = (v >> 16) & 0xFF;
            c |= cr_tbl[k];
            i = (a >> 8) & 0xFF;
            first_row_word = y_hi[i];
            first_row_word |= c;
            i = a & 0xFF;
            first_row_word |= y_lo[i];
            i = b & 0xFF;
            lo1 = &y_lo[i];
            i = (b >> 8) & 0xFF;
            second_row_word = y_hi[i];
            *++out_row = BE32(first_row_word);
            second_row_word |= c;
            second_row_word |= *lo1;
            *++out_next_row = BE32(second_row_word);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            /* Pair 7: luma bytes 3 and 2 of the second words, chroma byte 1. */
            j = (u >> 8) & 0xFF;
            i = a >> 24;
            first_row_word = y_hi[i];
            i = b >> 24;
            second_row_word = y_hi[i];
            k = (v >> 8) & 0xFF;
            i = (a >> 16) & 0xFF;
            c = cb_tbl[j];
            c |= cr_tbl[k];
            first_row_word |= c;
            second_row_word |= c;
            first_row_word |= y_lo[i];
            *++out_row = BE32(first_row_word);
            i = (b >> 16) & 0xFF;
            second_row_word |= y_lo[i];
            *++out_next_row = BE32(second_row_word);
            /* Pair 8: luma bytes 1 and 0, chroma byte 0. */
            j = u & 0xFF;
            i = (a >> 8) & 0xFF;
            first_row_word = y_hi[i];
            i = (b >> 8) & 0xFF;
            second_row_word = y_hi[i];
            k = v & 0xFF;
            i = a & 0xFF;
            c = cb_tbl[j];
            c |= cr_tbl[k];
            first_row_word |= c;
            second_row_word |= c;
            first_row_word |= y_lo[i];
            *++out_row = BE32(first_row_word);
            i = b & 0xFF;
            second_row_word |= y_lo[i];
            *++out_next_row = BE32(second_row_word);
        }
        out_row += out_skip;
        out_next_row += out_skip;
        luma_row += y_skip;
        luma_next_row += y_skip;
        cb += c_skip;
        cr += c_skip;
    }
}

/* CRI CFT/GC: Ycc420 planar -> Ycc422 (YUYV) packed. Each pass of the outer loop converts two luma rows,
 * which share one chroma row, into two output rows; the inner loop consumes two words of Cb and Cr and
 * four words of each luma row (16 pixels) per iteration. The packing itself is the inline-assembly kernel
 * in sofdec/cft_yuyv_ppc.h, which is why a, b, u, v, row0 and row1 are register variables.
 *
 * The cache prefetch is CFT_CACHE_TOUCH from sofdec/cft_y84c44_ppc.h (inline assembly, as in the sibling
 * converters CFT_Ycc420plnToY84C44 and CFT_Ycc420plnToYcc422Tbl), so prefetch, y0 and y1 are register variables too. Retail shows
 * a function that got no IR-level optimisation: it reloads dst->buffer_width and src->y_stride in every
 * block, keeps the prefetch distance in a register set at entry, and has the scaled pointer steps hoisted
 * by the back end. The declaration order and the order of the five set-up statements before the loop give
 * retail's registers. */
void CFT_Ycc420plnToYcc422(CFTYcc420Planar *src, CFTYcc422Output *dst) {
    register s32 prefetch;
    u32 *out_row;
    u32 *out_next_row;
    register const u32 *luma_row;
    register const u32 *luma_next_row;
    const u32 *cb;
    const u32 *cr;
    u32 *row_end;
    u32 *out_end;
    register u32 a;
    register u32 b;
    register u32 u;
    register u32 v;
    register u32 row0;
    register u32 row1;
    s32 width;
    u32 height;
    s32 y_skip;
    s32 c_skip;
    u32 out_skip;

    prefetch = 0x20;
    width = src->y_stride;
    luma_row = (const u32 *)src->y - 1;
    luma_next_row = luma_row + width / sizeof(u32);
    cb = (const u32 *)src->cb - 1;
    cr = (const u32 *)src->cr - 1;
    out_row = (u32 *)dst->pixels - 1;
    if (width > dst->buffer_width) {
        width = dst->buffer_width;
    } else {
        out_row += (dst->buffer_width - dst->width) * 2 / 2 / 4;
    }
    if (dst->height > dst->buffer_height) {
        height = dst->buffer_height;
    } else {
        height = dst->height;
        out_row += dst->buffer_width * (dst->buffer_height - dst->height * dst->line_step) / 4;
    }
    out_next_row = out_row + dst->buffer_width * dst->line_step / 2;
    y_skip = src->y_stride / 4 * 2 - width / 4;
    c_skip = (src->cb_stride - width / 2) / 4;
    out_skip = (dst->line_step * (dst->buffer_width * 2) - width) / 2;
    out_end = out_row + dst->line_step * (dst->buffer_width / 2 * height);
    while (out_end > out_row) {
        row_end = out_row + width * 2 * sizeof(u16) / 2 / sizeof(u32);
        while (row_end > out_row) {
            CFT_CACHE_TOUCH(luma_row, prefetch);
            u = BE32(*++cb);
            v = BE32(*++cr);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            CFT_YUYV_PACK_C0_Y01(row0, row1, u, v, a, b);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
            CFT_YUYV_PACK_C1_Y23(row0, row1, u, v, a, b);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
            CFT_YUYV_PACK_C2_Y01(row0, row1, u, v, a, b);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
            CFT_YUYV_PACK_C3_Y23(row0, row1, u, v, a, b);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
            CFT_CACHE_TOUCH(luma_next_row, prefetch);
            u = BE32(*++cb);
            v = BE32(*++cr);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            CFT_YUYV_PACK_C0_Y01(row0, row1, u, v, a, b);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
            CFT_YUYV_PACK_C1_Y23(row0, row1, u, v, a, b);
            a = BE32(*++luma_row);
            b = BE32(*++luma_next_row);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
            CFT_YUYV_PACK_C2_Y01(row0, row1, u, v, a, b);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
            CFT_YUYV_PACK_C3_Y23(row0, row1, u, v, a, b);
            *++out_row = BE32(row0);
            *++out_next_row = BE32(row1);
        }
        out_row += out_skip;
        out_next_row += out_skip;
        luma_row += y_skip;
        luma_next_row += y_skip;
        cb += c_skip;
        cr += c_skip;
    }
}

/* CRI YCC420 to ARGB8888. Both converters program GQR4 for quantized
 * paired stores and clear destination cache lines with dcbz. Retain the
 * verified instruction streams, including the still-unrecovered C loops.
 * This variant uses the caller's conversion table. */
#ifdef __MWERKS__
asm void CFT_Ycc420plnToArgb8888Tbl(const CFTYcc420Planar *src, CFTArgb8888Output *dst, const CFTArgbTable *table) {
    nofralloc
    stwu r1, -0x150(r1)
    stfd f31, 0x140(r1)
    psq_st f31, 0x148(r1), 0, 0
    stfd f30, 0x130(r1)
    psq_st f30, 0x138(r1), 0, 0
    stfd f29, 0x120(r1)
    psq_st f29, 0x128(r1), 0, 0
    stfd f28, 0x110(r1)
    psq_st f28, 0x118(r1), 0, 0
    stfd f27, 0x100(r1)
    psq_st f27, 0x108(r1), 0, 0
    stfd f26, 0xf0(r1)
    psq_st f26, 0xf8(r1), 0, 0
    stfd f25, 0xe0(r1)
    psq_st f25, 0xe8(r1), 0, 0
    stfd f24, 0xd0(r1)
    psq_st f24, 0xd8(r1), 0, 0
    stfd f23, 0xc0(r1)
    psq_st f23, 0xc8(r1), 0, 0
    stfd f22, 0xb0(r1)
    psq_st f22, 0xb8(r1), 0, 0
    stfd f21, 0xa0(r1)
    psq_st f21, 0xa8(r1), 0, 0
    stfd f20, 0x90(r1)
    psq_st f20, 0x98(r1), 0, 0
    stfd f19, 0x80(r1)
    psq_st f19, 0x88(r1), 0, 0
    stfd f18, 0x70(r1)
    psq_st f18, 0x78(r1), 0, 0
    stmw r15, 0x2c(r1)
    li r0, 0x4
    addi r7, r5, 0x1000
    oris r0, r0, 0x4
    addi r8, r5, 0x2000
    mtspr 916, r0
    lwz r12, 0xc(r3)
    lwz r18, 0x0(r4)
    li r17, 0x0
    srawi r0, r12, 2
    lwz r6, 0x4(r3)
    lwz r9, 0xc(r4)
    addze r0, r0
    lwz r10, 0x8(r4)
    mr r19, r18
    stw r0, 0xc(r1)
    mr r0, r6
    srawi r6, r10, 2
    lwz r11, 0x10(r3)
    lwz r4, 0x8(r3)
    subf r9, r12, r9
    lwz r16, 0x0(r3)
    srwi r10, r12, 2
    mr r3, r4
    addze r4, r6
    stw r4, 0x8(r1)
    li r4, 0x0
    srwi r15, r11, 1
    addi r18, r18, 0x20
    stw r4, 0x10(r1)
    extlwi r6, r9, 28, 2
    mulli r4, r10, 0xc
    slwi r12, r10, 2
    slwi r11, r10, 3
    stw r4, 0x18(r1)
    slwi r4, r15, 1
    stw r4, 0x14(r1)
    slwi r4, r15, 2
    stw r4, 0x1c(r1)
    slwi r4, r6, 2
    stw r4, 0x20(r1)
    b table_check_row
table_row:
    lwz r9, 0x14(r1)
    mr r6, r0
    lwz r15, 0xc(r1)
    mr r4, r3
    add r10, r9, r3
    add r9, r9, r0
    mtctr r15
    cmpwi r15, 0x0
    ble table_next_row
table_tile:
    lwz r25, 0x0(r16)
    lhz r15, 0x0(r6)
    lhz r27, 0x0(r4)
    dcbz r19, r17
    dcbz r18, r17
    rlwinm r20, r25, 12, 20, 27
    clrlslwi r30, r25, 24, 4
    rlwinm r22, r27, 28, 20, 27
    add r22, r8, r22
    rlwinm r24, r25, 20, 20, 27
    rlwinm r26, r25, 28, 20, 27
    add r21, r5, r20
    add r25, r5, r24
    clrlslwi r27, r27, 24, 4
    add r28, r8, r27
    rlwinm r23, r15, 28, 20, 27
    add r23, r7, r23
    clrlslwi r27, r15, 24, 4
    add r29, r7, r27
    add r31, r5, r30
    add r27, r5, r26
    lfs f6, 0x4(r21)
    lfs f7, 0x4(r25)
    lfs f12, 0x4(r22)
    ps_merge11 f1, f6, f7
    lfs f10, 0xc(r23)
    lfs f31, 0x8(r22)
    lfs f30, 0x8(r23)
    lfs f8, 0x4(r27)
    ps_add f27, f1, f12
    lfs f9, 0x4(r31)
    ps_add f31, f31, f30
    lfsx f0, r5, r20
    ps_add f23, f1, f10
    lfs f29, 0x8(r28)
    lfs f28, 0x8(r29)
    ps_add f25, f1, f31
    ps_merge11 f2, f8, f9
    lfs f13, 0x4(r28)
    ps_add f29, f29, f28
    lfs f11, 0xc(r29)
    ps_merge00 f19, f25, f23
    lfsx f3, r5, r24
    ps_merge10 f21, f0, f27
    lfsx f4, r5, r26
    ps_add f26, f2, f13
    lfsx f5, r5, r30
    ps_add f22, f2, f11
    ps_add f24, f2, f29
    ps_merge10 f20, f4, f26
    ps_merge11 f27, f3, f27
    ps_merge00 f18, f24, f22
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x0(r19), 0, 4
    psq_st f27, 0x2(r19), 0, 4
    psq_st f20, 0x4(r19), 0, 4
    psq_st f26, 0x6(r19), 0, 4
    psq_st f19, 0x0(r18), 0, 4
    psq_st f23, 0x2(r18), 0, 4
    psq_st f18, 0x4(r18), 0, 4
    psq_st f22, 0x6(r18), 0, 4
    extrwi r24, r15, 8, 16
    lwzx r25, r16, r12
    lfs f12, 0x4(r22)
    rlwinm r20, r25, 12, 20, 27
    lfs f10, 0xc(r23)
    add r15, r5, r20
    lfsx f0, r5, r20
    lfs f6, 0x4(r15)
    extrwi r15, r25, 8, 8
    lfs f31, 0x8(r22)
    slwi r23, r15, 4
    slwi r21, r24, 4
    add r15, r5, r23
    rlwinm r22, r25, 28, 20, 27
    lfs f7, 0x4(r15)
    clrlslwi r20, r25, 24, 4
    add r24, r7, r21
    add r21, r5, r22
    ps_merge11 f1, f6, f7
    add r15, r5, r20
    lfs f30, 0x8(r24)
    lfs f8, 0x4(r21)
    lfs f9, 0x4(r15)
    ps_add f31, f31, f30
    ps_add f27, f1, f12
    lfs f29, 0x8(r28)
    lfs f28, 0x8(r29)
    ps_merge11 f2, f8, f9
    lfs f13, 0x4(r28)
    ps_add f29, f29, f28
    lfs f11, 0xc(r29)
    ps_merge10 f21, f0, f27
    lfsx f3, r5, r23
    ps_add f26, f2, f13
    lfsx f4, r5, r22
    ps_add f25, f1, f31
    lfsx f5, r5, r20
    ps_add f23, f1, f10
    ps_merge10 f20, f4, f26
    ps_add f24, f2, f29
    ps_add f22, f2, f11
    ps_merge00 f19, f25, f23
    ps_merge11 f27, f3, f27
    ps_merge00 f18, f24, f22
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x8(r19), 0, 4
    psq_st f27, 0xa(r19), 0, 4
    psq_st f20, 0xc(r19), 0, 4
    psq_st f26, 0xe(r19), 0, 4
    psq_st f19, 0x8(r18), 0, 4
    psq_st f23, 0xa(r18), 0, 4
    psq_st f18, 0xc(r18), 0, 4
    psq_st f22, 0xe(r18), 0, 4
    add r16, r16, r11
    lwz r25, 0x0(r16)
    lhz r15, 0x0(r9)
    rlwinm r29, r25, 12, 20, 27
    rlwinm r28, r25, 20, 20, 27
    rlwinm r23, r25, 28, 20, 27
    lhz r27, 0x0(r10)
    rlwinm r20, r15, 28, 20, 27
    add r24, r5, r29
    add r20, r7, r20
    rlwinm r21, r27, 28, 20, 27
    add r21, r8, r21
    add r26, r5, r28
    add r22, r5, r23
    lfs f6, 0x4(r24)
    lfsx f0, r5, r29
    clrlwi r24, r15, 24
    lfs f12, 0x4(r21)
    clrlwi r29, r27, 24
    lfs f10, 0xc(r20)
    lfs f31, 0x8(r21)
    lfs f30, 0x8(r20)
    lfs f7, 0x4(r26)
    lfsx f3, r5, r28
    lfs f8, 0x4(r22)
    lfsx f4, r5, r23
    clrlslwi r23, r25, 24, 4
    slwi r22, r29, 4
    add r25, r8, r22
    ps_merge11 f1, f6, f7
    slwi r24, r24, 4
    add r22, r5, r23
    add r24, r7, r24
    lfs f9, 0x4(r22)
    ps_add f27, f1, f12
    ps_add f31, f31, f30
    lfs f29, 0x8(r25)
    lfs f28, 0x8(r24)
    ps_merge11 f2, f8, f9
    lfs f13, 0x4(r25)
    ps_add f29, f29, f28
    lfs f11, 0xc(r24)
    ps_add f26, f2, f13
    ps_merge10 f21, f0, f27
    lfsx f5, r5, r23
    ps_add f25, f1, f31
    ps_add f23, f1, f10
    ps_merge10 f20, f4, f26
    ps_add f24, f2, f29
    ps_add f22, f2, f11
    ps_merge00 f19, f25, f23
    ps_merge11 f27, f3, f27
    ps_merge00 f18, f24, f22
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x10(r19), 0, 4
    psq_st f27, 0x12(r19), 0, 4
    psq_st f20, 0x14(r19), 0, 4
    psq_st f26, 0x16(r19), 0, 4
    psq_st f19, 0x10(r18), 0, 4
    psq_st f23, 0x12(r18), 0, 4
    psq_st f18, 0x14(r18), 0, 4
    psq_st f22, 0x16(r18), 0, 4
    clrlslwi r22, r27, 24, 4
    add r24, r8, r22
    clrlslwi r15, r15, 24, 4
    lwzx r25, r16, r12
    add r23, r7, r15
    lfs f12, 0x4(r21)
    rlwinm r30, r25, 12, 20, 27
    rlwinm r28, r25, 20, 20, 27
    clrlslwi r22, r25, 24, 4
    rlwinm r26, r25, 28, 20, 27
    add r29, r5, r30
    add r27, r5, r28
    add r25, r5, r26
    add r15, r5, r22
    lfs f6, 0x4(r29)
    lfs f7, 0x4(r27)
    lfs f31, 0x8(r21)
    ps_merge11 f1, f6, f7
    lfs f30, 0x8(r20)
    lfs f10, 0xc(r20)
    ps_add f31, f31, f30
    lfs f8, 0x4(r25)
    lfs f9, 0x4(r15)
    lfs f29, 0x8(r24)
    ps_add f27, f1, f12
    lfs f28, 0x8(r23)
    lfsx f0, r5, r30
    ps_merge11 f2, f8, f9
    ps_add f29, f29, f28
    lfs f13, 0x4(r24)
    lfs f11, 0xc(r23)
    ps_add f25, f1, f31
    ps_add f23, f1, f10
    lfsx f3, r5, r28
    ps_merge10 f21, f0, f27
    lfsx f4, r5, r26
    ps_add f26, f2, f13
    lfsx f5, r5, r22
    ps_merge00 f19, f25, f23
    ps_add f24, f2, f29
    ps_add f22, f2, f11
    ps_merge10 f20, f4, f26
    ps_merge11 f27, f3, f27
    ps_merge00 f18, f24, f22
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x18(r19), 0, 4
    psq_st f27, 0x1a(r19), 0, 4
    psq_st f20, 0x1c(r19), 0, 4
    psq_st f26, 0x1e(r19), 0, 4
    psq_st f19, 0x18(r18), 0, 4
    psq_st f23, 0x1a(r18), 0, 4
    psq_st f18, 0x1c(r18), 0, 4
    psq_st f22, 0x1e(r18), 0, 4
    addi r16, r16, 0x4
    addi r18, r18, 0x40
    subf r16, r11, r16
    addi r6, r6, 0x2
    addi r9, r9, 0x2
    addi r4, r4, 0x2
    addi r10, r10, 0x2
    addi r19, r19, 0x40
    bdnz table_tile
table_next_row:
    lwz r4, 0x18(r1)
    add r16, r16, r4
    lwz r4, 0x1c(r1)
    add r0, r0, r4
    add r3, r3, r4
    lwz r4, 0x20(r1)
    add r19, r19, r4
    add r18, r18, r4
    lwz r4, 0x10(r1)
    addi r4, r4, 0x1
    stw r4, 0x10(r1)
table_check_row:
    lwz r6, 0x10(r1)
    lwz r4, 0x8(r1)
    cmpw r6, r4
    blt table_row
    psq_l f31, 0x148(r1), 0, 0
    lfd f31, 0x140(r1)
    psq_l f30, 0x138(r1), 0, 0
    lfd f30, 0x130(r1)
    psq_l f29, 0x128(r1), 0, 0
    lfd f29, 0x120(r1)
    psq_l f28, 0x118(r1), 0, 0
    lfd f28, 0x110(r1)
    psq_l f27, 0x108(r1), 0, 0
    lfd f27, 0x100(r1)
    psq_l f26, 0xf8(r1), 0, 0
    lfd f26, 0xf0(r1)
    psq_l f25, 0xe8(r1), 0, 0
    lfd f25, 0xe0(r1)
    psq_l f24, 0xd8(r1), 0, 0
    lfd f24, 0xd0(r1)
    psq_l f23, 0xc8(r1), 0, 0
    lfd f23, 0xc0(r1)
    psq_l f22, 0xb8(r1), 0, 0
    lfd f22, 0xb0(r1)
    psq_l f21, 0xa8(r1), 0, 0
    lfd f21, 0xa0(r1)
    psq_l f20, 0x98(r1), 0, 0
    lfd f20, 0x90(r1)
    psq_l f19, 0x88(r1), 0, 0
    lfd f19, 0x80(r1)
    psq_l f18, 0x78(r1), 0, 0
    lfd f18, 0x70(r1)
    lmw r15, 0x2c(r1)
    addi r1, r1, 0x150
    blr
}
#else
static inline u8 cft_clamp_u8(f32 v) {
    s32 iv = (s32)v;
    if (iv < 0) {
        return 0;
    }
    if (iv > 255) {
        return 255;
    }
    return (u8)iv;
}

/* Stores one pixel of a GX_TF_RGBA8 tile: 4x4 alpha and red pairs, then 4x4 green and blue pairs. */
static inline void cft_store_tile_pixel(u8 *tile, s32 pixel, f32 alpha, f32 red, f32 green, f32 blue) {
    tile[pixel * 2] = cft_clamp_u8(alpha);
    tile[pixel * 2 + 1] = cft_clamp_u8(red);
    tile[pixel * 2 + 0x20] = cft_clamp_u8(green);
    tile[pixel * 2 + 0x21] = cft_clamp_u8(blue);
}

void CFT_Ycc420plnToArgb8888Tbl(const CFTYcc420Planar *src, CFTArgb8888Output *dst, const CFTArgbTable *table) {
    s32 width = src->y_stride / 4 * 4;
    s32 height = dst->plane.height / 4 * 4;
    s32 tile_row_size = (width / 4 + (dst->plane.pitch - src->y_stride) / 4) * 0x40;
    s32 row;
    s32 col;
    for (row = 0; row < height; row++) {
        u8 *tiles = (u8 *)dst->plane.pixels + row / 4 * tile_row_size;
        for (col = 0; col < width; col++) {
            const f32 *y = &table->planes.y[src->y[row * src->y_stride + col] * CFT_CHANNELS];
            const f32 *cb = &table->planes.cb[src->cb[row / 2 * src->cb_stride + col / 2] * CFT_CHANNELS];
            const f32 *cr = &table->planes.cr[src->cr[row / 2 * src->cb_stride + col / 2] * CFT_CHANNELS];
            cft_store_tile_pixel(tiles + col / 4 * 0x40, row % 4 * 4 + col % 4, y[CFT_ALPHA], y[CFT_RED] + cr[CFT_RED],
                                 y[CFT_RED] + (cr[CFT_GREEN] + cb[CFT_GREEN]), y[CFT_RED] + cb[CFT_BLUE]);
        }
    }
}
#endif

extern f32 cft_ycc_cr_r[256];

/* The second converter uses the five static tables initialized below.
 * Its alpha load relocates to the shared 255.0f literal, 0x58 bytes
 * from the CFT banner in this object's read-only section. */
#define CFT_ALPHA_OFFSET 0x58
#ifdef __MWERKS__
asm void CFT_Ycc420plnToArgb8888(const CFTYcc420Planar *src, CFTArgb8888Output *dst) {
    nofralloc
    stwu r1, -0x120(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stfd f27, 0xd0(r1)
    psq_st f27, 0xd8(r1), 0, 0
    stfd f26, 0xc0(r1)
    psq_st f26, 0xc8(r1), 0, 0
    stfd f25, 0xb0(r1)
    psq_st f25, 0xb8(r1), 0, 0
    stfd f24, 0xa0(r1)
    psq_st f24, 0xa8(r1), 0, 0
    stfd f23, 0x90(r1)
    psq_st f23, 0x98(r1), 0, 0
    stfd f22, 0x80(r1)
    psq_st f22, 0x88(r1), 0, 0
    stfd f21, 0x70(r1)
    psq_st f21, 0x78(r1), 0, 0
    stmw r15, 0x2c(r1)
    li r0, 0x4
    lis r5, cft_version_string+CFT_ALPHA_OFFSET@ha
    lis r6, cft_ycc_cr_r@ha
    lfs f21, cft_version_string+CFT_ALPHA_OFFSET@l(r5)
    oris r0, r0, 0x4
    addi r8, r6, cft_ycc_cr_r@l
    mtspr 916, r0
    lwz r6, 0xc(r3)
    li r29, 0x0
    lwz r7, 0x0(r4)
    li r22, 0x0
    srawi r0, r6, 2
    lwz r5, 0xc(r4)
    addze r0, r0
    lwz r21, 0x4(r3)
    stw r0, 0xc(r1)
    subf r5, r6, r5
    lwz r0, 0x8(r4)
    mr r31, r7
    lwz r4, 0x10(r3)
    addi r30, r7, 0x20
    srawi r0, r0, 2
    lwz r20, 0x8(r3)
    addze r0, r0
    lwz r28, 0x0(r3)
    stw r0, 0x8(r1)
    srwi r3, r6, 2
    srwi r10, r4, 1
    extlwi r12, r5, 28, 2
    mulli r0, r3, 0xc
    slwi r4, r3, 2
    addi r11, r8, 0x1000
    addi r9, r8, 0x0
    stw r0, 0x10(r1)
    addi r7, r8, 0x800
    addi r6, r8, 0x400
    addi r5, r8, 0xc00
    slwi r8, r10, 2
    slwi r3, r3, 3
    stw r8, 0x14(r1)
    slwi r8, r12, 2
    slwi r0, r10, 1
    stw r8, 0x18(r1)
    b static_check_row
static_row:
    lwz r8, 0xc(r1)
    mr r27, r21
    mr r26, r20
    add r18, r0, r20
    add r19, r0, r21
    mtctr r8
    cmpwi r8, 0x0
    ble static_next_row
static_tile:
    lwz r25, 0x0(r28)
    lhz r24, 0x0(r27)
    lhz r23, 0x0(r26)
    dcbz r31, r29
    dcbz r30, r29
    rlwinm r12, r25, 10, 22, 29
    rlwinm r10, r23, 26, 22, 29
    rlwinm r8, r24, 26, 22, 29
    clrlslwi r23, r23, 24, 2
    clrlslwi r17, r24, 24, 2
    rlwinm r15, r25, 18, 22, 29
    rlwinm r16, r25, 26, 22, 29
    clrlslwi r25, r25, 24, 2
    lfsx f0, r11, r12
    lfsx f3, r11, r15
    lfsx f8, r9, r10
    ps_merge11 f1, f0, f3
    lfsx f6, r7, r8
    lfsx f10, r6, r10
    lfsx f11, r5, r8
    ps_add f31, f1, f8
    lfsx f4, r11, r16
    lfsx f5, r11, r25
    ps_add f10, f10, f11
    lfsx f12, r6, r23
    ps_add f27, f1, f6
    lfsx f13, r5, r17
    ps_add f29, f1, f10
    ps_merge10 f25, f21, f31
    lfsx f9, r9, r23
    ps_merge11 f2, f4, f5
    lfsx f7, r7, r17
    ps_add f12, f12, f13
    ps_merge00 f23, f29, f27
    ps_add f30, f2, f9
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge10 f24, f21, f30
    ps_merge11 f31, f21, f31
    ps_merge00 f22, f28, f26
    ps_merge11 f30, f21, f30
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x0(r31), 0, 4
    psq_st f31, 0x2(r31), 0, 4
    psq_st f24, 0x4(r31), 0, 4
    psq_st f30, 0x6(r31), 0, 4
    psq_st f23, 0x0(r30), 0, 4
    psq_st f27, 0x2(r30), 0, 4
    psq_st f22, 0x4(r30), 0, 4
    psq_st f26, 0x6(r30), 0, 4
    clrlwi r16, r24, 24
    lwzx r25, r28, r4
    lfsx f8, r9, r10
    rlwinm r15, r25, 10, 22, 29
    rlwinm r12, r25, 18, 22, 29
    lfsx f10, r6, r10
    extrwi r10, r25, 8, 16
    lfsx f0, r11, r15
    lfsx f6, r7, r8
    lfsx f11, r5, r8
    lfsx f3, r11, r12
    ps_merge11 f1, f0, f3
    slwi r12, r10, 2
    slwi r10, r16, 2
    clrlslwi r8, r25, 24, 2
    lfsx f4, r11, r12
    ps_add f10, f10, f11
    lfsx f5, r11, r8
    ps_add f31, f1, f8
    lfsx f12, r6, r23
    ps_add f29, f1, f10
    lfsx f13, r5, r10
    ps_add f27, f1, f6
    ps_merge10 f25, f21, f31
    ps_merge11 f2, f4, f5
    lfsx f9, r9, r23
    ps_add f12, f12, f13
    lfsx f7, r7, r10
    ps_merge00 f23, f29, f27
    ps_add f30, f2, f9
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge10 f24, f21, f30
    ps_merge11 f31, f21, f31
    ps_merge00 f22, f28, f26
    ps_merge11 f30, f21, f30
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x8(r31), 0, 4
    psq_st f31, 0xa(r31), 0, 4
    psq_st f24, 0xc(r31), 0, 4
    psq_st f30, 0xe(r31), 0, 4
    psq_st f23, 0x8(r30), 0, 4
    psq_st f27, 0xa(r30), 0, 4
    psq_st f22, 0xc(r30), 0, 4
    psq_st f26, 0xe(r30), 0, 4
    add r28, r28, r3
    lwz r25, 0x0(r28)
    lhz r24, 0x0(r19)
    lhz r23, 0x0(r18)
    rlwinm r17, r25, 10, 22, 29
    rlwinm r12, r24, 26, 22, 29
    clrlslwi r8, r24, 24, 2
    rlwinm r24, r23, 26, 22, 29
    clrlslwi r10, r23, 24, 2
    rlwinm r23, r25, 18, 22, 29
    rlwinm r16, r25, 26, 22, 29
    clrlslwi r15, r25, 24, 2
    lfsx f0, r11, r17
    lfsx f3, r11, r23
    lfsx f8, r9, r24
    ps_merge11 f1, f0, f3
    lfsx f6, r7, r12
    lfsx f10, r6, r24
    lfsx f11, r5, r12
    ps_add f31, f1, f8
    lfsx f4, r11, r16
    lfsx f5, r11, r15
    ps_add f10, f10, f11
    lfsx f12, r6, r10
    ps_add f27, f1, f6
    lfsx f13, r5, r8
    ps_add f29, f1, f10
    ps_merge10 f25, f21, f31
    lfsx f9, r9, r10
    ps_merge11 f2, f4, f5
    lfsx f7, r7, r8
    ps_add f12, f12, f13
    ps_merge00 f23, f29, f27
    ps_add f30, f2, f9
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge10 f24, f21, f30
    ps_merge11 f31, f21, f31
    ps_merge00 f22, f28, f26
    ps_merge11 f30, f21, f30
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x10(r31), 0, 4
    psq_st f31, 0x12(r31), 0, 4
    psq_st f24, 0x14(r31), 0, 4
    psq_st f30, 0x16(r31), 0, 4
    psq_st f23, 0x10(r30), 0, 4
    psq_st f27, 0x12(r30), 0, 4
    psq_st f22, 0x14(r30), 0, 4
    psq_st f26, 0x16(r30), 0, 4
    lwzx r25, r28, r4
    lfsx f8, r9, r24
    rlwinm r16, r25, 10, 22, 29
    rlwinm r15, r25, 18, 22, 29
    lfsx f0, r11, r16
    rlwinm r16, r25, 26, 22, 29
    lfsx f3, r11, r15
    clrlslwi r15, r25, 24, 2
    lfsx f10, r6, r24
    ps_merge11 f1, f0, f3
    lfsx f11, r5, r12
    lfsx f4, r11, r16
    lfsx f5, r11, r15
    ps_add f10, f10, f11
    ps_add f31, f1, f8
    lfsx f6, r7, r12
    ps_merge11 f2, f4, f5
    lfsx f9, r9, r10
    ps_add f29, f1, f10
    lfsx f7, r7, r8
    ps_add f27, f1, f6
    lfsx f12, r6, r10
    lfsx f13, r5, r8
    ps_add f30, f2, f9
    ps_merge10 f25, f21, f31
    ps_add f12, f12, f13
    ps_merge10 f24, f21, f30
    ps_merge00 f23, f29, f27
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge11 f31, f21, f31
    ps_merge11 f30, f21, f30
    ps_merge00 f22, f28, f26
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x18(r31), 0, 4
    psq_st f31, 0x1a(r31), 0, 4
    psq_st f24, 0x1c(r31), 0, 4
    psq_st f30, 0x1e(r31), 0, 4
    psq_st f23, 0x18(r30), 0, 4
    psq_st f27, 0x1a(r30), 0, 4
    psq_st f22, 0x1c(r30), 0, 4
    psq_st f26, 0x1e(r30), 0, 4
    addi r28, r28, 0x4
    subf r28, r3, r28
    addi r31, r31, 0x40
    addi r30, r30, 0x40
    addi r27, r27, 0x2
    addi r19, r19, 0x2
    addi r26, r26, 0x2
    addi r18, r18, 0x2
    bdnz static_tile
static_next_row:
    lwz r8, 0x10(r1)
    addi r22, r22, 0x1
    add r28, r28, r8
    lwz r8, 0x14(r1)
    add r21, r21, r8
    add r20, r20, r8
    lwz r8, 0x18(r1)
    add r31, r31, r8
    add r30, r30, r8
static_check_row:
    lwz r8, 0x8(r1)
    cmpw r22, r8
    blt static_row
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    psq_l f27, 0xd8(r1), 0, 0
    lfd f27, 0xd0(r1)
    psq_l f26, 0xc8(r1), 0, 0
    lfd f26, 0xc0(r1)
    psq_l f25, 0xb8(r1), 0, 0
    lfd f25, 0xb0(r1)
    psq_l f24, 0xa8(r1), 0, 0
    lfd f24, 0xa0(r1)
    psq_l f23, 0x98(r1), 0, 0
    lfd f23, 0x90(r1)
    psq_l f22, 0x88(r1), 0, 0
    lfd f22, 0x80(r1)
    psq_l f21, 0x78(r1), 0, 0
    lfd f21, 0x70(r1)
    lmw r15, 0x2c(r1)
    addi r1, r1, 0x120
    blr
}

#undef CFT_ALPHA_OFFSET
#else
#undef CFT_ALPHA_OFFSET
extern f32 cft_ycc_y_r[256];
extern f32 cft_ycc_cb_g[256];
extern f32 cft_ycc_cb_b[256];
extern f32 cft_ycc_cr_g[256];
extern f32 cft_ycc_cr_r[256];

void CFT_Ycc420plnToArgb8888(const CFTYcc420Planar *src, CFTArgb8888Output *dst) {
    s32 width = src->y_stride / 4 * 4;
    s32 height = dst->plane.height / 4 * 4;
    s32 tile_row_size = (width / 4 + (dst->plane.pitch - src->y_stride) / 4) * 0x40;
    s32 row;
    s32 col;
    for (row = 0; row < height; row++) {
        u8 *tiles = (u8 *)dst->plane.pixels + row / 4 * tile_row_size;
        for (col = 0; col < width; col++) {
            f32 y = cft_ycc_y_r[src->y[row * src->y_stride + col]];
            u8 cb = src->cb[row / 2 * src->cb_stride + col / 2];
            u8 cr = src->cr[row / 2 * src->cb_stride + col / 2];
            cft_store_tile_pixel(tiles + col / 4 * 0x40, row % 4 * 4 + col % 4, 255.0f, y + cft_ycc_cr_r[cr],
                                 y + (cft_ycc_cb_g[cb] + cft_ycc_cr_g[cr]), y + cft_ycc_cb_b[cb]);
        }
    }
}
#endif

/* Deferred code generation is CRI's build setting, as in cftfx.c and mpv_lib.c: the .bss is in reverse
 * declaration order. */
/* PRAGMA POSITION STRIPPED-FUNCTION STAND-IN, not original code: it starts here because the two converters
 * above are still whole-function asm. It moves to the build flags when they match as C. */
#pragma defer_codegen on
const char *CFT_dummy;                             /* CFT_dummy */
f32 cft_ycc_y_r[256] __attribute__((aligned(32))); /* y__r */
f32 cft_ycc_cb_g[256];                                /* cb_g */
f32 cft_ycc_cb_b[256];                                /* cb_b */
f32 cft_ycc_cr_g[256];                                /* cr_g */
f32 cft_ycc_cr_r[256];  /* cr_r */

const char *cft_version_table[2] = { cft_version_string, 0 };

/* CFT_Ycc420plnToArgb8888Init. Loop based on the CC0 Shadow the Hedgehog
 * reconstruction (src/CRI/cftcnv.c, fn_80409D20).
 * Builds the five tables of the static YCbCr to RGB conversion, one entry per byte value. */
void CFT_Ycc420plnToArgb8888Init(void) {
    s32 i;
    f32 *y;
    f32 *cb_g;
    f32 *cb_b;
    f32 *cr_r;
    f32 *cr_g;
    s32 level;
    f32 luma;

    CFT_dummy = cft_version_table[0];
    y = cft_ycc_y_r;
    cb_g = cft_ycc_cb_g;
    cb_b = cft_ycc_cb_b;
    cr_r = cft_ycc_cr_r;
    cr_g = cft_ycc_cr_g;
    for (i = 0; i < 256; i++, y++, cb_g++, cb_b++, cr_r++, cr_g++) {
        level = i - 16;
        luma = 1.164f * (f32)level;
        level = i - 128;
        *y = luma;
        *cb_g = -0.392f * (f32)level;
        *cb_b = 2.017f * (f32)level;
        *cr_r = 1.596f * (f32)level;
        *cr_g = -0.813f * (f32)level;
    }
}
