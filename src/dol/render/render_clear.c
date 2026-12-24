#include "types.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXPriv.h"

extern void gx_cache_set_copy_clear(GXColor color, u32 z);
extern void render_fill_view(GXColor *color);

GXColor render_clear_color = {0, 0, 0, 255};
s32 render_clear_color_claimed;

static inline void render_set_clear_color(GXColor color) {
    render_clear_color.r = color.r;
    render_clear_color.g = color.g;
    render_clear_color.b = color.b;
    render_clear_color.a = color.a;
    gx_cache_set_copy_clear(render_clear_color, 0x00FFFFFF);
}

void render_clear_screen_black(void) {
    GXColor black = {0, 0, 0, 0xFF};

    render_set_clear_color(black);
    render_fill_view(&render_clear_color);
    render_clear_color_claimed = 0;
}

void render_claim_clear_color(GXColor color) {
    if (render_clear_color.r != color.r || render_clear_color.g != color.g || render_clear_color.b != color.b ||
        render_clear_color.a != color.a) {
        render_set_clear_color(color);
        render_fill_view(&render_clear_color);
    }
    render_clear_color_claimed = 1;
}

/* The same steps as render_claim_clear_color for black. Calling it inlines the same code but puts the two color copies in the
 * opposite stack slots. */
void render_claim_black_clear_color(void) {
    GXColor compare;
    GXColor next;
    GXColor black = {0, 0, 0, 0xFF};

    compare = black;
    next = black;
    if (render_clear_color.r != compare.r || render_clear_color.g != compare.g || render_clear_color.b != compare.b ||
        render_clear_color.a != compare.a) {
        render_set_clear_color(next);
        render_fill_view(&render_clear_color);
    }
    render_clear_color_claimed = 1;
}

void render_apply_clear_color(void) {
    gx_cache_set_copy_clear(render_clear_color, 0x00FFFFFF);
}

void render_reset_clear_color(s32 force) {
    if (force || !render_clear_color_claimed) {
        GXColor black = {0, 0, 0, 0xFF};

        render_set_clear_color(black);
    }
    render_clear_color_claimed = 0;
}

