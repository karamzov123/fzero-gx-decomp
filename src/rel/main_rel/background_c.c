/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "game/spot_light.h"
#include "dolphin/gx/GXFunc.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background.h"

extern void GXPeekZ(u16 x, u16 y, u32 *z);
extern void GXPokeAlphaRead(u32 mode);
extern void GXPeekARGB(u16 x, u16 y, u32 *color);

PeekZNode *lbl_1_bss_6EA80;
PeekZNode **lbl_1_bss_6EA84;

f32 bg_curve_eval(f32 t, s32 count, BackgroundCurveKey *keys) {
    return eval_background_curve(count, keys, 0, t);
}

f32 bg_curve_eval_cursor(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t) {
    return eval_background_curve_cached(count, keys, cursor, 0, t);
}

f32 bg_curve_eval_one(f32 t, s32 count, BackgroundCurveKey *keys) {
    return eval_background_curve(count, keys, 1, t);
}

void peek_z_init(void) {
    lbl_1_bss_6EA80 = NULL;
    lbl_1_bss_6EA84 = &lbl_1_bss_6EA80;
}

void peek_z_exec(void) {
    s32 count;
    PeekZNode *node;
    PeekZPoint *point;
    u32 result;

    node = lbl_1_bss_6EA80;
    while (node != NULL) {
        point = node->points;
        count = node->count;
        while (count > 0) {
            if (point->depth == 0) {
                GXPeekZ((u16)point->x, (u16)point->y, &point->depth);
                GXPokeAlphaRead(2);
                GXPeekARGB((u16)point->x, (u16)point->y, &result);
                point->alpha = (result >> 24);
            }
            count--;
            point++;
        }
        node = node->next;
    }
    lbl_1_bss_6EA80 = NULL;
    lbl_1_bss_6EA84 = &lbl_1_bss_6EA80;
}


/* Projects camera-space points to clamped screen coordinates. */
void project_points_to_screen(s32 count, const Vec3 *src, PeekZPoint *dst) {
    Vec3 p;
    f32 proj[7];
    f32 vp[6];
    f32 halfW, halfH;
    f32 dxmax, dymax, cx, cy, xmax, ymax;
    f32 nx, ny;
    f32 t;
    s32 i;

    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    halfW = 0.5f * vp[2];
    halfH = 0.5f * vp[3];
    cx = vp[0] + halfW;
    cy = vp[1] + halfH;
    xmax = (vp[0] + vp[2]) - 1.0f;
    ymax = (vp[1] + vp[3]) - 1.0f;
    dxmax = xmax - cx;
    dymax = ymax - cy;

    for (i = 0; i < count; i++) {
        p = src[i];
        dst[i].depth = 0x1000000;
        if (p.z < 0.0f) {
            t = 1.0f / p.z;
            ny = proj[4] + t * (p.y * proj[3]);
            nx = proj[2] + t * (p.x * proj[1]);
            nx = 0.5f * (1.0f + nx);
            p.x = vp[0] + vp[2] * (1.0f - nx);
            p.y = vp[1] + vp[3] * (0.5f * (1.0f + ny));
            if (p.x < vp[0]) {
                t = (vp[0] - cx) / (p.x - cx);
                p.x = vp[0];
                p.y = cy + t * (p.y - cy);
            } else if (p.x > xmax) {
                t = dxmax / (p.x - cx);
                p.x = xmax;
                p.y = cy + t * (p.y - cy);
            }
            if (p.y < vp[1]) {
                t = (vp[1] - cy) / (p.y - cy);
                p.y = vp[1];
                p.x = cx + t * (p.x - cx);
            } else if (p.y > ymax) {
                t = dymax / (p.y - cy);
                p.y = ymax;
                p.x = cx + t * (p.x - cx);
            }
            dst[i].x = p.x;
            dst[i].y = p.y;
            dst[i].depth = 0;
        }
    }
}

typedef struct {
    u8 unk_00[0x14];
    f32 unk_14;
    f32 unk_18;
} Fn_1_9E514_Data;

s32 project_z_to_depth24(f32 arg0) {
    Fn_1_9E514_Data data;
    f32 prod;
    f32 value;

    GXGetProjectionv((f32 *)&data);
    prod = data.unk_14 * arg0;
    value = data.unk_18 + prod;
    value /= arg0;
    value = (1.0f - value) * 16777216.0f;
    if (value < 0.0f) {
        return 0;
    }
    return (u32)value;
}

// Append a node to the linked-list tail and terminate the new tail.
void peek_z_add_node(PeekZNode *node) {
    *lbl_1_bss_6EA84 = node;
    node->next = NULL;
    lbl_1_bss_6EA84 = &node->next;
}

// Removes a node from the background-node chain and updates its tail link.
void peek_z_remove_node(PeekZNode *node) {
    PeekZNode **link;

    link = &lbl_1_bss_6EA80;
    while (*link != NULL && *link != node) {
        link = &(*link)->next;
    }
    if (*link == NULL) {
        return;
    }
    *link = node->next;
    if (lbl_1_bss_6EA84 == &node->next) {
        lbl_1_bss_6EA84 = link;
    }
}

