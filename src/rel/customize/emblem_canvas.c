#include "rel/customize/emblem_color.h"

extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);

void fn_3_14BBC(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color);
u32 fn_3_149AC(u8 *data, s16 x, s16 y);
void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);

/* canvas state: file-scope objects of this TU (width, height, a flag byte, texture format) */
u16 lbl_3_bss_A23D8;
u16 lbl_3_bss_A23DA;
u8 lbl_3_bss_A23DC;
u32 lbl_3_bss_A23E0;

void fn_3_146C0(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color) {
    s32 offset;
    EmbColor c;
    s16 m;

    if (x <= 0) {
        m = n;
        if (x + m <= 0) {
            return;
        }
        offset = x - 1;
        offset = ((offset >> 31) ^ offset) - (offset >> 31);
        n = m - offset;
        x = 1;
    } else {
        if (x + n >= lbl_3_bss_A23D8 - 1) {
            n = lbl_3_bss_A23D8 - 1 - x;
        }
    }

    if (y <= 0 || y >= lbl_3_bss_A23DA - 1) {
        return;
    }
    c = *color;
    fn_3_14BBC(canvas, x, y, n, &c);
}

void fn_3_14778(u16 width, u16 height, u8 arg2, u32 format) {
    lbl_3_bss_A23D8 = width;
    lbl_3_bss_A23DA = height;
    lbl_3_bss_A23DC = arg2;
    lbl_3_bss_A23E0 = format;
}

/* colour (r, g, b, a) as a texel: RGB565, or RGB5A3 (opaque with 5 bits per colour from alpha 0xE0 up, otherwise
 * 3 bits of alpha and 4 bits per colour) */
#define RGB565(r, g, b) ((u16)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3)))
#define RGB5A3(r, g, b, a)                                                                 \
    (a >= 0xE0 ? (((r) & 0xF8) << 7) | (((g) & 0xF8) << 2) | (((b) & 0xF8) >> 3) | 0x8000 \
                 : (((r) & 0xF0) << 4) | ((g) & 0xF0) | (((b) & 0xF0) >> 4) | (((a) & 0xE0) << 7))

/* WARNING: compiler-diff device, not original code (__restrict canvas: the alpha byte is read again before the
 * first texel store) */
/* writes colour (r, g, b, a bytes) into the canvas pixel at (x, y); lbl_3_bss_A23D8 holds the canvas width and
 * lbl_3_bss_A23E0 its texture format (4 RGB565, 5 RGB5A3), pixels in 4 x 4 tiles of 16-bit texels.
 * canvas is __restrict: retail reads the alpha byte again before it stores the texel's high byte */
void fn_3_14794(u8 *__restrict canvas, s16 x, s16 y, const u8 *color) {
    s16 offset;
    s16 bx;
    s16 by;
    s16 bw;
    s16 px;
    s16 py;
    s16 blk;
    u8 hi;
    u8 lo;

    switch (lbl_3_bss_A23E0) {
    case 4:
        bx = x / 4;
        by = y / 4;
        bw = lbl_3_bss_A23D8 / 4;
        px = x % 4;
        py = y % 4;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        hi = RGB565(color[0], color[1], color[2]) >> 8;
        lo = RGB565(color[0], color[1], color[2]) & 0xFF;
        memset(&canvas[offset], hi, 1);
        memset(&canvas[offset + 1], lo, 1);
        break;
    case 5:
        bx = x >> 2;
        by = y >> 2;
        bw = lbl_3_bss_A23D8 >> 2;
        blk = bx + by * bw;
        offset = blk * 32 + ((x & 3) + (y & 3) * 4) * 2;
        canvas[offset] = (u16)RGB5A3(color[0], color[1], color[2], color[3]) >> 8;
        canvas[offset + 1] = RGB5A3(color[0], color[1], color[2], color[3]);
        break;
    case 6: /* empty in retail too: its compare tree tests 4, 5 and 6 */
        break;
    }
}

/* reads one texel of the canvas (4 x 4 tiles) as an RGBA8 colour */
/* Reads one texel of the emblem texture (4x4 tiles) as an RGBA8 color. */
u32 fn_3_149AC(u8 *data, s16 x, s16 y) {
    u16 pix;
    EmbColor color;
    s16 tileX;
    s16 tileY;
    s16 tilesW;
    s16 tile;
    s16 px;
    s16 py;
    s16 offset;
    u8 hi;
    u8 lo;

    switch (lbl_3_bss_A23E0) {
    default:
    case 6:
        /* All unsupported formats share the common return. */
        goto done;
    case 4:
        tileX = x / 4;
        tileY = y / 4;
        tilesW = (lbl_3_bss_A23D8 + 1) / 4;
        tile = tileX + tileY * tilesW;
        px = x % 4;
        py = y % 4;
        hi = data[(offset = (tile << 5) + ((px + (py << 2)) << 1))];
        lo = data[offset + 1];
        pix = hi << 8;
        pix |= lo;
        color.r = ((((pix & 0xF800) >> 8)) | ((pix & 7)));
        color.g = ((pix & 0x7E0) >> 3) | (pix & 3);
        color.b = (pix & 7) | ((pix & 0x1F) << 3);
        break;
    case 5:
        tileX = x / 4;
        tileY = y / 4;
        tilesW = (lbl_3_bss_A23D8 + 1) / 4;
        tile = tileX + tileY * tilesW;
        px = x % 4;
        py = y % 4;
        offset = (tile << 5) + ((px + (py << 2)) << 1);
        memcpy(&pix, data + offset, 2);
        if (pix & 0x8000) {
            color.a = 0xFF;
            color.r = (pix >> 7) & 0xF8;
            color.g = (pix >> 2) & 0xF8;
            color.b = (pix & 0x1F) << 3;
        } else {
            color.a = (pix >> 8) & 0x70;
            color.r = (pix >> 4) & 0xF0;
            color.g = pix & 0xF0;
            color.b = (pix & 0xF) << 4;
        }
        break;
    }
done:
    return *(u32 *)&color;
}

/* writes colour c into the canvas pixel at (x, y); lbl_3_bss_A23D8 holds the canvas width and lbl_3_bss_A23E0 its
 * texture format (4 RGB565, 5 RGB5A3), pixels in 4 x 4 tiles of 16-bit texels */
static inline void put_pixel(u8 *canvas, s16 x, s16 y, EmbColor c) {
    s16 offset;
    s16 bx;
    s16 by;
    s16 bw;
    s16 px;
    s16 py;
    s16 blk;

    switch (lbl_3_bss_A23E0) {
    case 4:
        bx = x / 4;
        by = y / 4;
        bw = lbl_3_bss_A23D8 / 4;
        px = x % 4;
        py = y % 4;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        memset(&canvas[offset], (u8)(RGB565(c.r, c.g, c.b) >> 8), 1);
        memset(&canvas[offset + 1], (u8)RGB565(c.r, c.g, c.b), 1);
        break;
    case 5:
        bx = x >> 2;
        by = y >> 2;
        bw = lbl_3_bss_A23D8 >> 2;
        px = x & 3;
        py = y & 3;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        canvas[offset] = (u16)RGB5A3(c.r, c.g, c.b, c.a) >> 8;
        canvas[offset + 1] = RGB5A3(c.r, c.g, c.b, c.a);
        break;
    case 6: /* empty in retail too: its compare tree tests 4, 5 and 6 */
        break;
    }
}

/* writes *color into n canvas pixels from (x, y) along the row */
void fn_3_14BBC(u8 *canvas, s16 x, s16 y, s16 n, EmbColor *color) {
    s16 i;

    for (i = 0; i < n; i++) {
        put_pixel(canvas, x + i, y, *color);
    }
}

/* put_pixel with the RGB565 texel held in a variable */
static inline void put_texel(u8 *canvas, s16 x, s16 y, EmbColor c) {
    s16 offset;
    s16 bx;
    s16 by;
    s16 bw;
    s16 px;
    s16 py;
    s16 blk;
    u32 texel; /* u32: as u16 the second call keeps it in another register than retail */

    switch (lbl_3_bss_A23E0) {
    case 4:
        bx = x / 4;
        by = y / 4;
        bw = lbl_3_bss_A23D8 / 4;
        px = x % 4;
        py = y % 4;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        texel = RGB565(c.r, c.g, c.b);
        memset(&canvas[offset], (u8)(texel >> 8), 1);
        memset(&canvas[offset + 1], (u8)texel, 1);
        break;
    case 5:
        bx = x >> 2;
        by = y >> 2;
        bw = lbl_3_bss_A23D8 >> 2;
        px = x & 3;
        py = y & 3;
        blk = bx + by * bw;
        offset = blk * 32 + (px + py * 4) * 2;
        canvas[offset] = (u16)RGB5A3(c.r, c.g, c.b, c.a) >> 8;
        canvas[offset + 1] = RGB5A3(c.r, c.g, c.b, c.a);
        break;
    case 6: /* empty in retail too: its compare tree tests 4, 5 and 6 */
        break;
    }
}

/* swaps the canvas pixels at (x0, y0) and (x1, y1) */
void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1) {
    EmbColor c1;
    EmbColor c0;

    *(u32 *)&c0 = fn_3_149AC(canvas, x0, y0);
    *(u32 *)&c1 = fn_3_149AC(canvas, x1, y1);
    put_texel(canvas, x0, y0, c1);
    put_texel(canvas, x1, y1, c0);
}

void fn_3_15240(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1) {
    s32 i;
    s32 j;
    s32 count;
    s16 k;

    i = x1;
    j = x0;
    count = n;
    k = 0;
    while (k < count) {
        fn_3_14E18(canvas, j, y0, i, y1);
        i++;
        j++;
        k++;
    }
}

/* fills the canvas pixels x0 <= x < x1, y0 <= y < y1 with *color, column by column */
void fn_3_152BC(u8 *canvas, s16 y0, s16 x0, s16 y1, s16 x1, EmbColor *color) {
    s16 x;
    s16 y;

    for (x = x0; x < x1; x++) {
        for (y = y0; y < y1; y++) {
            put_pixel(canvas, x, y, *color);
        }
    }
}
/* fzgx:end fn_3_152BC */
