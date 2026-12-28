/* Drawing lines and strips, at once or queued by depth. */
#include "dolphin/gx/GXEnum.h"
#include "rel/main_rel/ord_tbl_api.h"
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "game/vec3.h"

#include "game/main_rel/avline_types.h"

/* A line draw of the draw list (0x60 bytes). */
typedef struct AvLineDraw {
    OrdTblNode node;
    f32 mtx[3][4]; /* 0x08 */
    u32 prim; /* 0x38 */
    u16 count; /* 0x3C */
    AvVertex *verts; /* 0x40 */
    AvLineState state; /* 0x44 */
} AvLineDraw;

#include "mathutil_data.h"
#include "dol/gx_state_cache.h"

void avline_apply_state(void);
void avline_draw_node(OrdTblNode *node);

AvLineState avline_state = {6, 0, 1, 0, 0, 0, 0};
AvLine *avline_buffered_lines;
u16 avline_buffered_count;

// Sets the width of the lines drawn after this.
void avline_set_line_width(u8 line_width) {
    avline_state.line_width = line_width;
}

void avline_set_blend(s32 type, s32 src, s32 dst, s32 op) {
    avline_state.blendType = type;
    avline_state.blendSrc = src;
    avline_state.blendDst = dst;
    avline_state.blendOp = op;
}

void avline_draw_seg_color(Vec3 *a, Vec3 *b, GXColor *color) {
    GXColor c;

    avline_apply_state();
    c = *color;
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GXPosition3f32(a->x, a->y, a->z);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(b->x, b->y, b->z);
    GXColor4u8(c.r, c.g, c.b, c.a);
}

void avline_draw_strip_color(u16 n, Vec3 *verts, GXColor *color) {
    GXColor c;
    int i;
    Vec3 *p;

    if (n < 2) {
        return;
    }
    avline_apply_state();
    c = *color;
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, n);
    p = verts;
    for (i = n; i > 0; i--) {
        GXPosition3f32(p->x, p->y, p->z);
        GXColor4u8(c.r, c.g, c.b, c.a);
        p++;
    }
}

void avline_draw_seg_vtx(AvVertex *a, AvVertex *b) {
    avline_apply_state();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GXPosition3f32(a->pos.x, a->pos.y, a->pos.z);
    GXColor4u8(a->color.r, a->color.g, a->color.b, a->color.a);
    GXPosition3f32(b->pos.x, b->pos.y, b->pos.z);
    GXColor4u8(b->color.r, b->color.g, b->color.b, a->color.a);
}

void avline_draw_strip_vtx(u16 n, AvVertex *verts) {
    s32 i;
    AvVertex *vertex;

    if (n < 2) {
        return;
    }
    avline_apply_state();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, n);
    vertex = verts;
    for (i = n; i > 0; i--) {
        GXPosition3f32(vertex->pos.x, vertex->pos.y, vertex->pos.z);
        GXColor4u8(vertex->color.r, vertex->color.g, vertex->color.b, vertex->color.a);
        vertex++;
    }
}

void avline_queue_seg(AvVertex *a, AvVertex *b) {
    AvLineDraw *draw;
    AvVertex *verts;
    OrdTblNode *list;

    draw = ord_tbl_alloc_node(sizeof(AvLineDraw));
    if (draw == NULL) {
        return;
    }
    verts = ord_tbl_alloc_node(2 * sizeof(AvVertex));
    if (verts == NULL) {
        return;
    }
    list = ord_tbl_get_entry_for_pos((Vec3 *)a);
    draw->node.drawFunc = avline_draw_node;
    draw->prim = 0xA8;
    draw->count = 2;
    draw->state = avline_state;
    verts[0] = *a;
    verts[1] = *b;
    draw->verts = verts;
    mathutil_mtxA_to_mtx(draw->mtx);
    ord_tbl_insert_node(list, &draw->node);
}

void avline_queue_seg_list(u16 n, AvVertex *src) {
    u32 size;
    AvLineDraw *draw;
    OrdTblNode *list;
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
    list = ord_tbl_get_entry_for_pos((Vec3 *)src);
    draw->node.drawFunc = avline_draw_node;
    draw->prim = 0xA8;
    draw->count = n;
    draw->state = avline_state;
    mem_util_copy(verts, src, size);
    draw->verts = verts;
    mathutil_mtxA_to_mtx(draw->mtx);
    ord_tbl_insert_node(list, &draw->node);
}

void avline_apply_state(void) {
    gx_cache_set_line_width(avline_state.line_width, avline_state.line_tex_offset);
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_CLR0));
    gx_cache_set_blend_mode(avline_state.blendType, avline_state.blendSrc, avline_state.blendDst,
                avline_state.blendOp);
    gxutil_set_fog_enable(0);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_SPOT);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    gx_cache_set_tev_op(GX_TEVSTAGE0, GX_PASSCLR);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_num_chans(1);
}

void avline_draw_node(OrdTblNode *node) {
    AvLineDraw *draw = (AvLineDraw *)node;
    AvLineState saved;
    AvVertex *vertex;
    s32 i;
    s32 count;

    saved = avline_state;
    avline_state = draw->state;
    avline_apply_state(); /* retail inlines this same-TU function here */
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
    GXLoadPosMtxImm(draw->mtx, GX_PNMTX0);
    GXBegin(draw->prim, GX_VTXFMT0, draw->count);
    count = draw->count;
    vertex = draw->verts;
    for (i = 0; i < count; i++) {
        GXPosition3f32(vertex->pos.x, vertex->pos.y, vertex->pos.z);
        GXColor4u8(vertex->color.r, vertex->color.g, vertex->color.b, vertex->color.a);
        vertex++;
    }
    avline_state = saved;
}

void avline_init_pool(void) {
    avline_buffered_lines = alloc_from_heap(__OSCurrHeap, 100 * sizeof(AvLine), "avline.c", 0x39F);
}

// avline_free_pool: loads global values and calls alloc_free_to_heap.
void avline_free_pool(void) {
    alloc_free_to_heap(__OSCurrHeap, avline_buffered_lines, "avline.c", 0x3A6);
}

void avline_reset_pool(void) {
    avline_buffered_count = 0;
}

s32 avline_add_buffered(u16 line_width, u16 count, AvVertex *verts) {
    if (avline_buffered_count == 100) {
        return 0;
    }
    avline_buffered_lines[avline_buffered_count].line_width = line_width;
    avline_buffered_lines[avline_buffered_count].count = count;
    #ifdef __MWERKS__
    mem_util_copy(avline_buffered_lines[avline_buffered_count].verts, verts, sizeof(avline_buffered_lines->verts));
#else
    /* From Thaolia/FZeroGX-nx (M-178): the original always copies 16 vertices, also from callers whose array holds fewer; clamp and zero the tail. */
    {
        u32 bytes = count < 16 ? count * sizeof(*verts) : sizeof(avline_buffered_lines->verts);
        mem_util_copy(avline_buffered_lines[avline_buffered_count].verts, verts, bytes);
        mem_util_set((u8 *)avline_buffered_lines[avline_buffered_count].verts + bytes, 0,
                     sizeof(avline_buffered_lines->verts) - bytes);
    }
#endif
    avline_buffered_count++;
    return 1;
}

static inline void AvLine_draw(u16 count, AvVertex *v) {
    s32 i;

    if (count >= 2) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, count);
        for (i = 0; i < count; i++) {
            GXPosition3f32(v->pos.x, v->pos.y, v->pos.z);
            GXColor4u8(v->color.r, v->color.g, v->color.b, v->color.a);
            v++;
        }
    }
}

void avline_flush_buffered(void) {
    s32 i;
    AvLine *line;

    avline_state.blendType = 1;
    avline_state.blendSrc = 1;
    avline_state.blendDst = 1;
    avline_state.blendOp = 0;
    mathutil_mtxA_from_mtxB();
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
    avline_apply_state();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);
    for (i = 0; i < avline_buffered_count; i++) {
        line = &avline_buffered_lines[i];
        avline_state.line_width = line->line_width;
        AvLine_draw(line->count, line->verts);
    }
    avline_buffered_count = 0;
}
