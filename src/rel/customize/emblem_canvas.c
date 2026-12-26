/* Drawing into an emblem image: pixels as RGB565 or RGB5A3 in 4 x 4 tiles. */
#include "dolphin/gx/GXEnum.h"
#include "types.h"
#include "msl/string.h"
#include "dolphin/gx/GXStruct.h"
#include "ppc_intrinsics.h"

void emblem_canvas_draw_hline(u8 *canvas, s16 x, s16 y, s16 n, GXColor color);
GXColor emblem_canvas_get_pixel(u8 *canvas, s16 x, s16 y);
void emblem_canvas_swap_pixels(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);

/* canvas state: file-scope objects of this TU (width, height, a flag byte, texture format) */
u16 emblem_canvas_width;
u16 emblem_canvas_height;
u8 emblem_canvas_bits_per_pixel;
u32 emblem_canvas_format;

/* emblem_canvas_draw_hline clipped to the canvas without its border */
void emblem_canvas_draw_hline_clipped(u8 *canvas, s16 x, s16 y, s16 n, GXColor color) {
    if (x <= 0) {
        if (x + n <= 0) {
            return;
        }
        n = n - PPC_ABS(x - 1);
        x = 1;
    } else {
        if (x + n >= emblem_canvas_width - 1) {
            n = emblem_canvas_width - 1 - x;
        }
    }
    if (y <= 0 || y >= emblem_canvas_height - 1) {
        return;
    }
    emblem_canvas_draw_hline(canvas, x, y, n, color);
}

void emblem_canvas_init(u16 width, u16 height, u8 bits_per_pixel, u32 format) {
    emblem_canvas_width = width;
    emblem_canvas_height = height;
    emblem_canvas_bits_per_pixel = bits_per_pixel;
    emblem_canvas_format = format;
}

/* colour (r, g, b, a) as a texel: RGB565, or RGB5A3 (opaque with 5 bits per colour from alpha 0xE0 up, otherwise
 * 3 bits of alpha and 4 bits per colour) */
#define RGB565(r, g, b) ((u16)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3)))
#define RGB5A3(r, g, b, a)                                                                 \
    (a >= 0xE0 ? (((r) & 0xF8) << 7) | (((g) & 0xF8) << 2) | (((b) & 0xF8) >> 3) | 0x8000 \
                 : (((r) & 0xF0) << 4) | ((g) & 0xF0) | (((b) & 0xF0) >> 4) | (((a) & 0xE0) << 7))

/* writes a colour into the canvas pixel at (x, y); emblem_canvas_width holds the canvas width and emblem_canvas_format its
 * texture format (4 RGB565, 5 RGB5A3), pixels in 4 x 4 tiles of 16-bit texels.
 * The local order and the two-byte texel buffer follow F-Zero AX (GFZJ8P Rev C, customize module, 0x90009640). */
void emblem_canvas_set_pixel(u8 *canvas, s16 x, s16 y, GXColor color) {
    s16 offset;
    s16 tile;
    s16 tiles_per_row;
    s16 tile_x;
    s16 tile_y;
    s16 in_tile_x;
    s16 in_tile_y;
    u8 texel[2];

    switch (emblem_canvas_format) {
    case GX_TF_RGB565:
        tile_x = x / 4;
        tile_y = y / 4;
        in_tile_x = x % 4;
        in_tile_y = y % 4;
        tiles_per_row = emblem_canvas_width / 4;
        tile = tile_x + tile_y * tiles_per_row;
        offset = tile * 32 + (in_tile_x + in_tile_y * 4) * 2;
        texel[0] = RGB565(color.r, color.g, color.b) >> 8;
        texel[1] = RGB565(color.r, color.g, color.b) & 0xFF;
        memset(&canvas[offset], texel[0], 1);
        memset(&canvas[offset + 1], texel[1], 1);
        break;
    case GX_TF_RGB5A3:
        tile_x = x >> 2;
        tile_y = y >> 2;
        in_tile_x = x & 3;
        in_tile_y = y & 3;
        tiles_per_row = emblem_canvas_width >> 2;
        tile = tile_x + tile_y * tiles_per_row;
        offset = tile * 32 + (in_tile_x + in_tile_y * 4) * 2;
        canvas[offset] = (u16)RGB5A3(color.r, color.g, color.b, color.a) >> 8;
        canvas[offset + 1] = RGB5A3(color.r, color.g, color.b, color.a);
        break;
    case GX_TF_RGBA8:
        break;
    }
}

/* reads one texel of the canvas (4 x 4 tiles) as an RGBA8 colour.
 * F-Zero AX (GFZJ8P Rev C, customize module, 0x900099AC) also sets the offset inside the first subscript. */
GXColor emblem_canvas_get_pixel(u8 *canvas, s16 x, s16 y) {
    u16 pix;
    GXColor color;
    s16 tileX;
    s16 tileY;
    s16 tilesW;
    s16 tile;
    s16 in_tile_x;
    s16 in_tile_y;
    s16 offset;
    u8 high_byte;
    u8 low_byte;

    switch (emblem_canvas_format) {
    case GX_TF_RGB565:
        tileX = x / 4;
        tileY = y / 4;
        tilesW = (emblem_canvas_width + 1) / 4;
        tile = tileX + tileY * tilesW;
        in_tile_x = x % 4;
        in_tile_y = y % 4;
        high_byte = canvas[offset = tile * 32 + (in_tile_x + in_tile_y * 4) * 2];
        low_byte = canvas[offset + 1];
        pix = high_byte << 8;
        pix |= low_byte;
        color.r = ((pix & 0xF800) >> 8) | (pix & 7);
        color.g = ((pix & 0x7E0) >> 3) | (pix & 3);
        color.b = ((pix & 0x1F) << 3) | (pix & 7);
        break;
    case GX_TF_RGB5A3:
        tileX = x / 4;
        tileY = y / 4;
        tilesW = (emblem_canvas_width + 1) / 4;
        tile = tileX + tileY * tilesW;
        in_tile_x = x % 4;
        in_tile_y = y % 4;
        offset = tile * 32 + (in_tile_x + in_tile_y * 4) * 2;
        memcpy(&pix, &canvas[offset], 2);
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
    case GX_TF_RGBA8:
        break;
    }
    return color;
}

/* writes a colour into n canvas pixels from (x, y) along the row */
void emblem_canvas_draw_hline(u8 *canvas, s16 x, s16 y, s16 n, GXColor color) {
    s16 i;

    for (i = 0; i < n; i++) {
        emblem_canvas_set_pixel(canvas, x + i, y, color);
    }
}

/* swaps the canvas pixels at (x0, y0) and (x1, y1) */
void emblem_canvas_swap_pixels(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1) {
    GXColor second_pixel;
    GXColor first_pixel;

    first_pixel = emblem_canvas_get_pixel(canvas, x0, y0);
    second_pixel = emblem_canvas_get_pixel(canvas, x1, y1);
    emblem_canvas_set_pixel(canvas, x0, y0, second_pixel);
    emblem_canvas_set_pixel(canvas, x1, y1, first_pixel);
}

/* swaps n pixels of a row from (x0, y0) with those from (x1, y1) */
void emblem_canvas_swap_hline(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1) {
    s16 i;

    for (i = 0; i < n; i++) {
        emblem_canvas_swap_pixels(canvas, x0 + i, y0, x1 + i, y1);
    }
}

/* fills the canvas pixels x0 <= x < x1, y0 <= y < y1 with a colour, column by column */
void emblem_canvas_fill_rect(u8 *canvas, s16 y0, s16 x0, s16 y1, s16 x1, GXColor color) {
    s16 x;
    s16 y;

    for (x = x0; x < x1; x++) {
        for (y = y0; y < y1; y++) {
            emblem_canvas_set_pixel(canvas, x, y, color);
        }
    }
}
