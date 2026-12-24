#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "msl/math.h"

extern f32 cosf(f32);
extern f32 sinf(f32);
extern void GXSetVtxDesc(GXAttr attr, GXAttrType type);
extern void GXGetVtxDesc(GXAttr attr, GXAttrType *type);
extern void GXSetVtxDescv(GXVtxDescList *list);
extern void GXGetVtxDescv(GXVtxDescList *attrPtr);
extern void GXClearVtxDesc(void);
extern void GXSetVtxAttrFmt(GXVtxFmt fmt, GXAttr attr, GXCompCnt cnt, GXCompType type, u8 frac);
extern void GXSetVtxAttrFmtv(GXVtxFmt fmt, GXVtxAttrFmtList *list);
extern void GXGetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *vat);
extern void GXBegin(GXPrimitive type, GXVtxFmt fmt, u16 vert_num);

static GXVtxDescList gx_draw_vtx_desc_save[27];
static GXVtxAttrFmtList gx_draw_vtx_attr_fmt_save[27];

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXNormal3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXEnd(void) {}

static inline void GetVertState(void) {
    GXGetVtxDescv(gx_draw_vtx_desc_save);
    GXGetVtxAttrFmtv(GX_VTXFMT3, gx_draw_vtx_attr_fmt_save);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
}

static inline void RestoreVertState(void) {
    GXSetVtxDescv(gx_draw_vtx_desc_save);
    GXSetVtxAttrFmtv(GX_VTXFMT3, gx_draw_vtx_attr_fmt_save);
}

/* Follows zeldaret/tp (CC0, dcb97bed, libs/dolphin/src/gx/GXDraw.c), where it precedes GXDrawCylinder. The
 * polyhedra that call it are not in this game and the linker strips it. REVIEW NOTE: that this build's GXDraw.c
 * had it is inferred from the 0.0f that opens the literal pool, which is sqrtf's. */
static void normalize(f32 v[3]) {
    f32 d = sqrtf((v[0] * v[0]) + (v[1] * v[1]) + (v[2] * v[2]));

    v[0] /= d;
    v[1] /= d;
    v[2] /= d;
}

void GXDrawCylinder(u8 numEdges) {
    f32 angle;
    f32 bottom;
    f32 top;
    s32 i;
    f32 vx[100];
    f32 vy[100];
    top = 1.0f;
    bottom = -top;
    GetVertState();
    for (i = 0; i <= numEdges; i++) {
        angle = (i * 2.0f * 3.1415927410125732f) / numEdges;
        vx[i] = cosf(angle);
        vy[i] = sinf(angle);
    }
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT3, (numEdges + 1) * 2);
    for (i = 0; i <= numEdges; i++) {
        GXPosition3f32(vx[i], vy[i], bottom);
        GXNormal3f32(vx[i], vy[i], 0.0f);
        GXPosition3f32(vx[i], vy[i], top);
        GXNormal3f32(vx[i], vy[i], 0.0f);
    }
    GXEnd();
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT3, numEdges + 2);
    GXPosition3f32(0.0f, 0.0f, top);
    GXNormal3f32(0.0f, 0.0f, 1.0f);
    for (i = 0; i <= numEdges; i++) {
        GXPosition3f32(vx[i], -vy[i], top);
        GXNormal3f32(0.0f, 0.0f, 1.0f);
    }
    GXEnd();
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT3, numEdges + 2);
    GXPosition3f32(0.0f, 0.0f, bottom);
    GXNormal3f32(0.0f, 0.0f, -1.0f);
    for (i = 0; i <= numEdges; i++) {
        GXPosition3f32(vx[i], vy[i], bottom);
        GXNormal3f32(0.0f, 0.0f, -1.0f);
    }
    GXEnd();
    RestoreVertState();
}

#define PI 3.14159265358979323846F

void GXDrawSphere(u8 numMajor, u8 numMinor) {
    GXAttrType ttype;
    f32 radius = 1.0F;
    f32 majorStep = PI / numMajor;
    f32 minorStep = 2.0F * PI / numMinor;
    s32 i;
    s32 j;
    f32 a;
    f32 b;
    f32 ring_radius0;
    f32 ring_radius1;
    f32 z0;
    f32 z1;
    f32 c;
    f32 x;
    f32 y;

    GXGetVtxDesc(GX_VA_TEX0, &ttype);
    GXGetVtxDescv(gx_draw_vtx_desc_save);
    GXGetVtxAttrFmtv(GX_VTXFMT3, gx_draw_vtx_attr_fmt_save);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    if (ttype != GX_NONE) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT3, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    }

    for (i = 0; i < numMajor; i++) {
        a = i * majorStep;
        b = a + majorStep;

        ring_radius0 = radius * sinf(a);
        ring_radius1 = radius * sinf(b);
        z0 = radius * cosf(a);
        z1 = radius * cosf(b);

        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT3, ((numMinor + 1) * 2));
        for (j = 0; j <= numMinor; j++) {
            c = j * minorStep;
            x = cosf(c);
            y = sinf(c);

            GXWGFifo.f32 = x * ring_radius1;
            GXWGFifo.f32 = y * ring_radius1;
            GXWGFifo.f32 = z1;
            GXWGFifo.f32 = (x * ring_radius1) / radius;
            GXWGFifo.f32 = (y * ring_radius1) / radius;
            GXWGFifo.f32 = z1 / radius;
            if (ttype != GX_NONE) {
                GXWGFifo.f32 = (f32)j / (f32)numMinor;
                GXWGFifo.f32 = (f32)(i + 1) / (f32)numMajor;
            }

            GXWGFifo.f32 = x * ring_radius0;
            GXWGFifo.f32 = y * ring_radius0;
            GXWGFifo.f32 = z0;
            GXWGFifo.f32 = (x * ring_radius0) / radius;
            GXWGFifo.f32 = (y * ring_radius0) / radius;
            GXWGFifo.f32 = z0 / radius;
            if (ttype != GX_NONE) {
                GXWGFifo.f32 = (f32)j / (f32)numMinor;
                GXWGFifo.f32 = (f32)i / (f32)numMajor;
            }
        }
    }

    GXSetVtxDescv(gx_draw_vtx_desc_save);
    GXSetVtxAttrFmtv(GX_VTXFMT3, gx_draw_vtx_attr_fmt_save);
}
