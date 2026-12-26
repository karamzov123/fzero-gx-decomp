/* Curve helpers, and depth reads from the frame buffer that decide whether a flare is visible. */
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXInternal.h"
#include "types.h"
#include "game/spot_light.h"
#include "dolphin/gx/GXFunc.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background.h"

PeekZNode *peek_z_list;
PeekZNode **peek_z_list_tail;

f32 bg_curve_eval(f32 t, s32 count, BackgroundCurveKey *keys) {
    return bg_curve_eval_key(count, keys, 0, t);
}

f32 bg_curve_eval_cursor(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t) {
    return bg_curve_eval_key_cursor(count, keys, cursor, 0, t);
}

f32 bg_curve_eval_slope(f32 t, s32 count, BackgroundCurveKey *keys) {
    return bg_curve_eval_key(count, keys, 1, t);
}

void peek_z_init(void) {
    peek_z_list = NULL;
    peek_z_list_tail = &peek_z_list;
}

void peek_z_exec(void) {
    s32 count;
    PeekZNode *node;
    PeekZPoint *point;
    u32 result;

    node = peek_z_list;
    while (node != NULL) {
        point = node->points;
        for (count = node->count; count > 0; count--, point++) {
            if (point->depth == 0) {
                GXPeekZ(point->x, point->y, &point->depth);
                GXPokeAlphaRead(GX_READ_NONE);
                GXPeekARGB(point->x, point->y, &result);
                point->alpha = result >> 24;
            }
        }
        node = node->next;
    }
    peek_z_list = NULL;
    peek_z_list_tail = &peek_z_list;
}

/* Projects camera-space points to clamped screen coordinates. */
void project_points_to_screen(s32 count, const Vec3 *src, PeekZPoint *dst) {
    Vec3 point;
    f32 proj[7];
    f32 vp[6];
    f32 halfW, halfH;
    f32 dxmax, dymax, center_x, center_y, xmax, ymax;
    f32 clip_x, clip_y;
    f32 t;
    s32 i;

    GXGetProjectionv(proj);
    GXGetViewportv(vp);
    halfW = 0.5f * vp[2];
    halfH = 0.5f * vp[3];
    center_x = vp[0] + halfW;
    center_y = vp[1] + halfH;
    xmax = (vp[0] + vp[2]) - 1.0f;
    ymax = (vp[1] + vp[3]) - 1.0f;
    dxmax = xmax - center_x;
    dymax = ymax - center_y;

    for (i = 0; i < count; i++) {
        point = src[i];
        dst[i].depth = 0x1000000;
        if (point.z < 0.0f) {
            t = 1.0f / point.z;
            clip_y = proj[4] + t * (point.y * proj[3]);
            clip_x = proj[2] + t * (point.x * proj[1]);
            clip_x = 0.5f * (1.0f + clip_x);
            point.x = vp[0] + vp[2] * (1.0f - clip_x);
            point.y = vp[1] + vp[3] * (0.5f * (1.0f + clip_y));
            if (point.x < vp[0]) {
                t = (vp[0] - center_x) / (point.x - center_x);
                point.x = vp[0];
                point.y = center_y + t * (point.y - center_y);
            } else if (point.x > xmax) {
                t = dxmax / (point.x - center_x);
                point.x = xmax;
                point.y = center_y + t * (point.y - center_y);
            }
            if (point.y < vp[1]) {
                t = (vp[1] - center_y) / (point.y - center_y);
                point.y = vp[1];
                point.x = center_x + t * (point.x - center_x);
            } else if (point.y > ymax) {
                t = dymax / (point.y - center_y);
                point.y = ymax;
                point.x = center_x + t * (point.x - center_x);
            }
            dst[i].x = point.x;
            dst[i].y = point.y;
            dst[i].depth = 0;
        }
    }
}

typedef struct {
    u8 type_and_xy_terms[0x14];
    f32 depth_scale;
    f32 depth_offset;
} ProjectionParams;

s32 project_z_to_depth24(f32 z) {
    ProjectionParams data;
    f32 prod;
    f32 value;

    GXGetProjectionv((f32 *)&data);
    prod = data.depth_scale * z;
    value = data.depth_offset + prod;
    value /= z;
    value = (1.0f - value) * 16777216.0f;
    if (value < 0.0f) {
        return 0;
    }
    return (u32)value;
}

// Append a node to the linked-list tail and terminate the new tail.
void peek_z_add_node(PeekZNode *node) {
    *peek_z_list_tail = node;
    node->next = NULL;
    peek_z_list_tail = &node->next;
}

// Removes a node from the list of depth tests.
void peek_z_remove_node(PeekZNode *node) {
    PeekZNode **link;

    link = &peek_z_list;
    while (*link != NULL && *link != node) {
        link = &(*link)->next;
    }
    if (*link == NULL) {
        return;
    }
    *link = node->next;
    if (peek_z_list_tail == &node->next) {
        peek_z_list_tail = link;
    }
}
