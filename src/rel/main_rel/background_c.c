/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background.h"

extern void GXPeekZ(u32, u32, void *);
extern void GXPokeAlphaRead(u32);
extern void GXPeekARGB(u32, u32, u32 *);

Obj_1_bss_6EA80_Target *lbl_1_bss_6EA80;
void *lbl_1_bss_6EA84;

/* The time comes first: fn_1_E2DCC (phys.c) and fn_8_B380 (operation.c) load it before the count and the keys.
   This function's own code is the same for every order. */
f32 fn_1_9E14C(f32 t, s32 count, BackgroundCurveKey *keys) {
    return fn_1_9DDA8(count, keys, 0, t);
}

f32 fn_1_9E170(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t) {
    return fn_1_9DFB8(count, keys, cursor, 0, t);
}

f32 fn_1_9E194(s32 count, BackgroundCurveKey *keys, f32 t) {
    return fn_1_9DDA8(count, keys, 1, t);
}

void fn_1_9E1B8(void) {
    lbl_1_bss_6EA80 = 0;
    lbl_1_bss_6EA84 = &lbl_1_bss_6EA80;
}

typedef struct {
    s16 unk_0;
    s16 unk_2;
    u32 unk_4;
    u8 unk_8;
} Fn_1_9E1D0_Entry;

typedef struct Fn_1_9E1D0_Node {
    struct Fn_1_9E1D0_Node *unk_0;
    s32 unk_4;
    Fn_1_9E1D0_Entry *unk_8;
} Fn_1_9E1D0_Node;

void fn_1_9E1D0(void) {
    s32 count;
    Fn_1_9E1D0_Node *node;
    Fn_1_9E1D0_Entry *entry;
    u32 result;

    node = (Fn_1_9E1D0_Node *)lbl_1_bss_6EA80;
    while (node != 0) {
        entry = node->unk_8;
        count = node->unk_4;
        while (count > 0) {
            if (entry->unk_4 == 0) {
                GXPeekZ((u16)entry->unk_0, (u16)entry->unk_2, &entry->unk_4);
                GXPokeAlphaRead(2);
                GXPeekARGB((u16)entry->unk_0, (u16)entry->unk_2, &result);
                entry->unk_8 = (result >> 24);
            }
            count--;
            entry++;
        }
        node = node->unk_0;
    }
    lbl_1_bss_6EA80 = 0;
    lbl_1_bss_6EA84 = &lbl_1_bss_6EA80;
}

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 x;
    s16 y;
    u32 flags;
    u32 pad;
} ScreenPoint;

extern void GXGetProjectionv(f32 *);
extern void GXGetViewportv(f32 *);

/* Projects camera-space points to clamped screen coordinates. */
#pragma push
void fn_1_9E29C(s32 count, Vec3f *src, ScreenPoint *dst) {
    Vec3f p;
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
        dst[i].flags = 0x1000000;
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
            dst[i].flags = 0;
        }
    }
}
#pragma pop

extern void GXGetProjectionv(f32 *);

typedef struct {
    u8 unk_00[0x14];
    f32 unk_14;
    f32 unk_18;
} Fn_1_9E514_Data;

s32 fn_1_9E514(f32 arg0) {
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

typedef struct Node Node;
struct Node {
    Node *next;
};

// Append a node to the linked-list tail and terminate the new tail.
void fn_1_9E598(Node *node) {
    Node *tail;

    tail = (Node *)lbl_1_bss_6EA84;
    tail->next = node;
    node->next = 0;
    lbl_1_bss_6EA84 = node;
}

// Removes a node from the background-node chain and updates its tail link.
void fn_1_9E5B8(Obj_1_bss_6EA80_Target *node) {
    u32 *link;

    link = (u32 *)&lbl_1_bss_6EA80;
    while (*link != 0 && *link != (u32)node) {
        link = (u32 *)*link;
    }
    if (*link == 0) {
        return;
    }
    *link = node->unk_0;
    if (lbl_1_bss_6EA84 == node) {
        lbl_1_bss_6EA84 = link;
    }
}

