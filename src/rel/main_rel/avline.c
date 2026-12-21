#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} AvColor;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AvVec;

/* A line vertex (0x10 bytes). */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    AvColor color;
} AvVertex;

/* The line render state (0x1C bytes). */
typedef struct {
    u8 zMode;
    u32 blendType; /* 0x04 */
    u32 blendSrc; /* 0x08 */
    u32 blendDst; /* 0x0C */
    u32 blendOp; /* 0x10 */
    u32 zFunc; /* 0x14 */
    u32 unk_18;
} AvLineState;

/* A line draw of the draw list (0x60 bytes). */
typedef struct AvLineDraw {
    void *next;
    void (*draw)(struct AvLineDraw *);
    f32 mtx[3][4]; /* 0x08 */
    u32 prim; /* 0x38 */
    u16 count; /* 0x3C */
    AvVertex *verts; /* 0x40 */
    AvLineState state; /* 0x44 */
} AvLineDraw;

/* A queued line strip (0x104 bytes). */
typedef struct {
    u16 zMode;
    u16 count;
    AvVertex verts[16];
} AvLine;

#include "mathutil_data.h"

extern void fn_800746A8(u8, u32);
extern void *ord_tbl_get_entry_for_pos(void *);
extern void ord_tbl_insert_node(void *, void *);
extern void *ord_tbl_alloc_node(u32 size);

void avline_apply_state(void);
void avline_render_item(AvLineDraw *draw);

AvLineState lbl_1_data_1C670 = {6, 0, 1, 0, 0, 0, 0};
AvLine *lbl_1_bss_6C840;
u16 lbl_1_bss_6C844;

// Updates the shadow-map enable flag.
void avline_set_zmode(u8 zMode) {
    lbl_1_data_1C670.zMode = zMode;
}

void avline_set_blend(u32 type, u32 src, u32 dst, u32 op) {
    lbl_1_data_1C670.blendType = type;
    lbl_1_data_1C670.blendSrc = src;
    lbl_1_data_1C670.blendDst = dst;
    lbl_1_data_1C670.blendOp = op;
}

void avline_draw_seg_color(AvVec *a, AvVec *b, AvColor *color) {
    AvColor c;

    avline_apply_state();
    c = *color;
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    GXBegin(0xA8, 0, 2);
    GXPosition3f32(a->x, a->y, a->z);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(b->x, b->y, b->z);
    GXColor4u8(c.r, c.g, c.b, c.a);
}

void avline_draw_strip_color(u16 n, AvVec *verts, AvColor *color) {
    AvColor c;
    int i;
    AvVec *p;

    if (n < 2) {
        return;
    }
    avline_apply_state();
    c = *color;
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    GXBegin(0xB0, 0, n);
    p = verts;
    for (i = n; i > 0; i--) {
        GXPosition3f32(p->x, p->y, p->z);
        GXColor4u8(c.r, c.g, c.b, c.a);
        p++;
    }
}

void avline_draw_seg_vtx(AvVertex *a, AvVertex *b) {
    avline_apply_state();
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    GXBegin(0xA8, 0, 2);
    GXPosition3f32(a->x, a->y, a->z);
    GXColor4u8(a->color.r, a->color.g, a->color.b, a->color.a);
    GXPosition3f32(b->x, b->y, b->z);
    GXColor4u8(b->color.r, b->color.g, b->color.b, a->color.a);
}

void avline_draw_strip_vtx(u16 n, AvVertex *verts) {
    s32 i;
    AvVertex *p;

    if (n < 2) {
        return;
    }
    avline_apply_state();
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    GXBegin(0xB0, 0, n);
    p = verts;
    for (i = n; i > 0; i--) {
        GXPosition3f32(p->x, p->y, p->z);
        GXColor4u8(p->color.r, p->color.g, p->color.b, p->color.a);
        p++;
    }
}

void avline_queue_seg(AvVertex *a, AvVertex *b) {
    AvLineDraw *draw;
    AvVertex *verts;
    void *list;

    draw = ord_tbl_alloc_node(sizeof(AvLineDraw));
    if (draw == NULL) {
        return;
    }
    verts = ord_tbl_alloc_node(2 * sizeof(AvVertex));
    if (verts == NULL) {
        return;
    }
    list = ord_tbl_get_entry_for_pos(a);
    draw->draw = avline_render_item;
    draw->prim = 0xA8;
    draw->count = 2;
    draw->state = lbl_1_data_1C670;
    verts[0] = *a;
    verts[1] = *b;
    draw->verts = verts;
    lbl_8006DB74(draw->mtx);
    ord_tbl_insert_node(list, draw);
}

void avline_queue_strip(u16 n, AvVertex *src) {
    u32 size;
    AvLineDraw *draw;
    void *list;
    AvVertex *verts;

    if (n < 2) {
        return;
    }
    draw = ord_tbl_alloc_node(sizeof(AvLineDraw));
    if (draw == NULL) {
        return;
    }
    size = n * sizeof(AvVertex);
    verts = ord_tbl_alloc_node(size);
    if (verts == NULL) {
        return;
    }
    list = ord_tbl_get_entry_for_pos(src);
    draw->draw = avline_render_item;
    draw->prim = 0xA8;
    draw->count = n;
    draw->state = lbl_1_data_1C670;
    fn_80008BA8(verts, src, size);
    draw->verts = verts;
    lbl_8006DB74(draw->mtx);
    ord_tbl_insert_node(list, draw);
}

void avline_apply_state(void) {
    fn_800746A8(lbl_1_data_1C670.zMode, lbl_1_data_1C670.zFunc);
    fn_8007245C(0xA00);
    fn_800728A8(lbl_1_data_1C670.blendType, lbl_1_data_1C670.blendSrc, lbl_1_data_1C670.blendDst,
                lbl_1_data_1C670.blendOp);
    fn_800720B0(0);
    fn_800747D0(4, 0, 1, 1, 0, 2, 1);
    fn_800734A8(0, 0xFF, 0xFF, 4);
    fn_80072EDC(0, 4);
    fn_80073C6C(0);
    fn_80073678(1);
    fn_80074660(0);
    fn_80073898(0);
    fn_80074788(1);
}

void avline_render_item(AvLineDraw *draw) {
    AvLineState saved;
    AvVertex *v;
    s32 i;
    s32 count;

    saved = lbl_1_data_1C670;
    lbl_1_data_1C670 = draw->state;
    avline_apply_state(); /* retail inlines this same-TU function here */
    fn_80074918(1, 3, 1);
    GXLoadPosMtxImm(draw->mtx, 0);
    GXBegin(draw->prim, 0, draw->count);
    count = draw->count;
    v = draw->verts;
    for (i = 0; i < count; i++) {
        GXPosition3f32(v->x, v->y, v->z);
        GXColor4u8(v->color.r, v->color.g, v->color.b, v->color.a);
        v++;
    }
    lbl_1_data_1C670 = saved;
}

void avline_init_pool(void) {
    lbl_1_bss_6C840 = fn_1_45D0(__OSCurrHeap, 100 * sizeof(AvLine), "avline.c", 0x39F);
}

// avline_free_pool: loads global values and calls fn_1_46B4.
void avline_free_pool(void) {
    fn_1_46B4(__OSCurrHeap, lbl_1_bss_6C840, "avline.c", 0x3A6);
}

void avline_reset_pool(void) {
    lbl_1_bss_6C844 = 0;
}

s32 avline_add_buffered(u16 zMode, u16 count, AvVertex *verts) {
    if (lbl_1_bss_6C844 == 100) {
        return 0;
    }
    lbl_1_bss_6C840[lbl_1_bss_6C844].zMode = zMode;
    lbl_1_bss_6C840[lbl_1_bss_6C844].count = count;
    fn_80008BA8(lbl_1_bss_6C840[lbl_1_bss_6C844].verts, verts, sizeof(lbl_1_bss_6C840->verts));
    lbl_1_bss_6C844++;
    return 1;
}

static inline void AvLine_draw(u16 count, AvVertex *v) {
    s32 i;

    if (count >= 2) {
        GXBegin(0xB0, 0, count);
        for (i = 0; i < count; i++) {
            GXPosition3f32(v->x, v->y, v->z);
            GXColor4u8(v->color.r, v->color.g, v->color.b, v->color.a);
            v++;
        }
    }
}

void avline_flush_buffered(void) {
    s32 i;
    AvLine *line;

    lbl_1_data_1C670.blendType = 1;
    lbl_1_data_1C670.blendSrc = 1;
    lbl_1_data_1C670.blendDst = 1;
    lbl_1_data_1C670.blendOp = 0;
    lbl_8006DCA4();
    fn_80074918(1, 3, 1);
    avline_apply_state();
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    for (i = 0; i < lbl_1_bss_6C844; i++) {
        line = &lbl_1_bss_6C840[i];
        lbl_1_data_1C670.zMode = line->zMode;
        AvLine_draw(line->count, line->verts);
    }
    lbl_1_bss_6C844 = 0;
}
