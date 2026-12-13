#include "types.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "mathutil_lc.h"
#include "mathutil_mtxA_translate_col.h"

typedef struct {
    u8 r, g, b, a;
} CasColor;

typedef struct {
    f32 x, y, z;
} CasVec;

typedef struct {
    f32 m[12];
} CasMtx;

/* A source entry's texture descriptor (at +0x20 of each 0x2060-byte entry). */
typedef struct {
    s16 mode;            /* 0x0 */
    u8 pad_2[2];
    u32 flags;           /* 0x4 */
    s16 rot_x;           /* 0x8 */
    s16 rot_y;           /* 0xA */
    u8 pad_C[4];
    f32 unk_10;          /* 0x10 */
    f32 unk_14;          /* 0x14 */
    u8 pad_18[0x10];
    CasVec eye;          /* 0x28 */
    CasVec target;       /* 0x34 */
    f32 unk_40;          /* 0x40 */
    f32 unk_44;          /* 0x44 */
    u8 pad_48[0x18];
    u8 image[0x1FE0];    /* 0x60 */
} CasTex;

typedef struct {
    u8 pad_0[0x20];
    CasTex tex;          /* 0x20 */
} CasSrc;                /* 0x2060 bytes */

/* One shadow-texture view (0x4100 bytes). */
typedef struct {
    u8 texobj[0x20];     /* 0x0 */
    u8 texobj2[0x20];    /* 0x20 */
    CasMtx unk_40;       /* 0x40 */
    CasMtx unk_70;       /* 0x70 */
    CasMtx unk_A0;       /* 0xA0 */
    u8 unk_D0[0x10];
    u8 unk_E0[0x4000];   /* 0xE0 */
    f32 unk_40E0;
    f32 unk_40E4;
    f32 unk_40E8;
    void *obj;           /* 0x40EC */
    CasTex *tex;         /* 0x40F0 */
    void *sel;           /* 0x40F4 */
    u8 pad_40F8[8];
} CasView;

typedef struct CasManager {
    void *obj;           /* 0x0 */
    u8 count;            /* 0x4 */
    u8 pad_5[7];
    u32 flags;           /* 0xC */
    u8 pad_10[0x10];
    CasView views[4];    /* 0x20 */
    s32 (*unk_10420)(void *);
    s32 (*unk_10424)(void *);
    void (*render)(struct CasManager *, CasView *);    /* 0x10428 */
    void (*draw)(struct CasManager *, CasView *);      /* 0x1042C */
    u8 pad_10430[0x10];
} CasManager;            /* 0x10440 bytes */

/* One entry of the selection table that fn_1_FE5C4 installs (8 bytes). */
typedef struct {
    u8 unk_0;
    u8 pad_1[7];
} CasSelEntry;

/* bg_cas state: retail places these `= 0` objects first in .bss. */
u32 lbl_1_bss_850C0 = 0;
u8 lbl_1_bss_850C4 = 0;
u8 lbl_1_bss_850C5 = 0;
u8 lbl_1_bss_850C6 = 0;
CasSelEntry *lbl_1_bss_850C8 = 0;
u8 *lbl_1_bss_850CC = 0;
u32 lbl_1_bss_850D0 = 0;
f32 lbl_1_bss_850D4;
f32 lbl_1_bss_850D8;
u8 lbl_1_bss_850E0[0x100] __attribute__((aligned(32)));
u8 lbl_1_bss_851E0[0x20] __attribute__((aligned(32)));
u32 lbl_1_bss_85200;
u8 lbl_1_bss_85204[0x20];
u8 lbl_1_bss_85224[0x20];

CasView *lbl_1_data_3EFA8[2] = {0};
u8 lbl_1_data_3EFB0[4] = {0};

extern u32 GXGetTexBufferSize(u16, u16, u32, u8, u8);
extern void GXInitTexObj(void *, void *, u32, u32, u32, u32, u32, u32);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void GXLoadTexMtxImm(void *, u32, u32);
extern void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height);
extern void GXGetProjectionv(f32 *out);
extern void GXInvalidateTexAll(void);
extern void DCFlushRange(void *, u32);
extern void DCInvalidateRange(void *, u32);
extern void PSMTXScale(void *, f32, f32, f32);
extern void C_MTXFrustum(void *, f32, f32, f32, f32, f32, f32);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_80007C2C(void);
extern void C_MTXLightFrustum(f32 *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern void GXBegin(u32 type, u32 vtxfmt, u16 nverts);
extern void GXCopyTex(void *, u8);
extern u32 GXSetTevColor(u32, void *);
extern void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z);
extern void GXGetViewportv(f32 *out);
extern void fn_8006F1F0(CasVec *, CasVec *, CasVec *);
extern void fn_800720B0(s32 arg0);
extern void fn_80072270(void *);
extern void fn_8007245C(u32 value);
extern void fn_800724C8(void);
extern void fn_80072558(void);
extern void fn_80072864(u32 arg0);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_800735C8(s32 index, s32 value);
extern void fn_80073620(s32 index, s32 value);
extern void fn_80073678(u32 arg0);
extern void fn_800736C0(u32, void *);
extern void fn_80073778(void *obj, s32 index);
extern void fn_800737E4(void *, s32);
extern void fn_80073898(u32 arg0);
extern void fn_80073C6C(s32 index);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80074300();
extern void fn_80074438(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_800744F8(void *, u32);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80074660(u32 arg0);
extern void fn_80074788(u32 arg0);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void lbl_8006D758(void);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006DD7C(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006DFE8(void *);
extern void lbl_8006DFFC(void *, void *, void *);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E14C(f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern CasMtx *lbl_801A6D00;
extern s16 camera_get_output(void);
extern s32 camera_get_state(void);
extern u32 camera_get_status(void);
extern u32 fn_1_3F854(void);
extern void fn_1_55210(void *value);
extern void *fn_1_563B8(void *);
extern void fn_1_566EC(int enable, u8 alpha);
extern void fn_1_57720(u32 type, u32 src, u32 dst, u32 op);
extern void fn_1_7EB8C(void *, f32);
extern void fn_1_7F1E8(void *arg0, u32 arg1, f32 arg2);
extern void fn_1_7F20C(void *arg0, u32 arg1, f32 arg2);
extern void fn_1_7F230(void *arg0, u32 arg1, f32 arg2);
extern f32 fn_1_843BC(void *);
extern void fn_1_87238(void *car, s8, f32);
extern void *fn_1_14DD68(void *arg0);
extern void *fn_1_14DDF4(void *arg0);
extern void fn_1_14DE80(void *, void *, void *, s32, f32);
extern void fn_1_14E054(void *, void *, s32, f32);
extern void fn_1_14E198(void *, void *, s32, f32);

void fn_1_FC4E0(void *arg0, int arg1);
void fn_1_FC51C(void);
void fn_1_FC60C(void);
void fn_1_FC760(CasManager *arg0, CasView *arg1);
void fn_1_FCA10(void);
int fn_1_FCF50(void);
void fn_1_FD3A8(CasTex *arg0, f32 arg1);

void fn_1_FC414(void *arg0, int arg1) {
    u32 size;

    lbl_1_bss_850D4 = 2.0f;
    lbl_1_bss_850D8 = 8.0f;
    size = GXGetTexBufferSize(0x10, 0x10, 1, 0, 0);
    fn_80008BEC(lbl_1_bss_850E0, 0, size);
    fn_80008BEC(lbl_1_bss_851E0, 0, 0x20);
    lbl_1_bss_85200 = GXGetTexBufferSize(0x80, 0x80, 1, 0, 0);
    fn_1_FC4E0(arg0, arg1);
    lbl_1_bss_850D0 = 0;
    fn_1_FC51C();
}

void fn_1_FC4E0(void *arg0, int arg1) {
    if (arg0 != 0) {
        fn_80008BEC(arg0, 0, (arg1 & 0xff) * 0x10440);
    }
}

static inline void cas_set_white(CasColor *c) {
    CasColor white = {0xFF, 0xFF, 0xFF, 0xFF};

    *c = white;
}

void fn_1_FC51C(void) {
    fn_1_FC60C();

    lbl_1_bss_851E0[0] = 0xff;
    lbl_1_bss_851E0[1] = 0xff;
    lbl_1_bss_851E0[2] = 0;
    lbl_1_bss_851E0[3] = 0;
    lbl_1_bss_851E0[4] = 0;
    lbl_1_bss_851E0[5] = 0;
    lbl_1_bss_851E0[6] = 0;
    lbl_1_bss_851E0[7] = 0;

    fn_80008BA8(lbl_1_bss_851E0 + 8, lbl_1_bss_851E0, 8);
    fn_80008BA8(lbl_1_bss_851E0 + 0x10, lbl_1_bss_851E0, 8);
    fn_80008BA8(lbl_1_bss_851E0 + 0x18, lbl_1_bss_851E0, 8);
    DCFlushRange(lbl_1_bss_851E0, 0x20);

    GXInitTexObj(lbl_1_bss_85204, lbl_1_bss_851E0, 8, 4, 1, 0, 0, 0);
    GXInitTexObjLOD(lbl_1_bss_85204, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
}

void fn_1_FC60C(void) {
    u8 *tex;
    u8 *buf;
    u32 size;
    u32 i;

    size = GXGetTexBufferSize(0x10, 0x10, 1, 0, 0);
    tex = lbl_1_bss_85224;
    buf = lbl_1_bss_850E0;

    for (i = 0; i < 0x100; i++) {
        int idx = ((i & 0x80) >> 2) + ((i >> 4) & 7) + ((i & 0xC) << 4) + ((i & 3) << 3);
        if (i >= 0xA) {
            buf[idx] = (u8)i - 0xA;
        } else {
            buf[idx] = 0;
        }
    }

    GXInitTexObj(tex, buf, 0x10, 0x10, 1, 0, 1, 0);
    GXInitTexObjLOD(tex, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    DCFlushRange(buf, size);
}

void fn_1_FC760(CasManager *arg0, CasView *arg1) {
    f32 v0, v1, v2;
    f32 near, far, range;
    f32 scale, ratio;
    f32 loc_B8[16];
    CasMtx loc_88;
    CasMtx loc_58;
    f32 loc_40[6];
    f32 loc_24[7];
    u32 loc_20, loc_1C, loc_18, loc_14;
    CasColor loc_10;

    GXGetViewportv(loc_40);
    GXGetScissor(&loc_20, &loc_1C, &loc_18, &loc_14);
    GXGetProjectionv(loc_24);
    v0 = 0.5f;
    v1 = arg1->unk_40E4;
    v2 = arg1->unk_40E8;
    C_MTXLightFrustum(loc_88.m, -v2, v2, -v1, v1, lbl_1_bss_850D4, v0, v0, v0, v0);
    near = lbl_1_bss_850D4;
    far = lbl_1_bss_850D8;
    range = far - near;
    PSMTXScale(&loc_58, 0.0f, 0.0f, 0.0f);
    ratio = far / range;
    loc_58.m[2] = ratio;
    loc_58.m[3] = (far * near) / range;
    scale = 16.0f;
    loc_58.m[6] = ratio * scale;
    loc_58.m[7] = loc_58.m[3] * scale;
    loc_58.m[10] = 1.0f;
    lbl_8006DFFC(&loc_88, &arg1->unk_A0, &arg1->unk_40);
    lbl_8006DFFC(&loc_58, &arg1->unk_A0, &arg1->unk_70);
    C_MTXFrustum(loc_B8, arg1->unk_40E8, -arg1->unk_40E8, -arg1->unk_40E4, arg1->unk_40E4, lbl_1_bss_850D4, lbl_1_bss_850D8);
    fn_800737E4(loc_B8, 0);
    GXSetViewport(0.0f, 0.0f, 128.0f, 128.0f, 0.0f, 1.0f);
    fn_80074188(0, 0, 128, 128);
    fn_80074300(0, 0, 128, 128);
    fn_80074438(128, 128, 17, 0);
    {
        CasColor black = {0, 0, 0, 0};
        loc_10 = black;
    }
    fn_800744F8(&loc_10, 0xffffff);
    GXCopyTex(arg1->unk_E0, 1);
    fn_80007C2C();
    lbl_8006DBAC(&arg1->unk_A0);
    arg0->render(arg0, arg1);
    DCInvalidateRange(arg1->unk_E0, lbl_1_bss_85200);
    GXCopyTex(arg1->unk_E0, 1);
    GXInitTexObj(arg1, arg1->unk_E0, 128, 128, 1, 0, 0, 0);
    GXInitTexObjLOD(arg1, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXInvalidateTexAll();
    GXSetViewport(loc_40[0], loc_40[1], loc_40[2], loc_40[3], loc_40[4], loc_40[5]);
    fn_80074188(loc_20, loc_1C, loc_18, loc_14);
    fn_80072270(loc_24);
}

#define CAS_VIEW (lbl_1_data_3EFA8[0])

void fn_1_FCA10(void) {
    CasColor color = {0xFF, 0xFF, 0xFF, 0xFF};
    u16 j;
    s32 i;

    fn_800736C0(0, &color);

    for (i = 0; (u16)i < 4; i++) {
        j = i;
        fn_800735C8(j, 12);
        fn_80073620(j, 28);
    }

    fn_80073778(lbl_1_bss_85224, 0);
    fn_80073778(CAS_VIEW->texobj, 1);
    fn_80073778(CAS_VIEW->texobj2, 2);
    fn_80073778(lbl_1_bss_85204, 3);

    GXLoadTexMtxImm(&CAS_VIEW->unk_70, 30, 0);
    GXLoadTexMtxImm(&CAS_VIEW->unk_40, 33, 0);

    lbl_8006DAEC();
    {
        CasVec trans = {0.0f, 0.0f, 0.0f};
        lbl_8006DBAC(&CAS_VIEW->unk_A0);
        lbl_8006E14C(-1.0f);

        mathutilData->mtxA[0][3] = trans.x;
        mathutilData->mtxA[1][3] = trans.y;
        mathutilData->mtxA[2][3] = trans.z;
    }

    GXLoadTexMtxImm(lbl_801A6D00, 0x24, 0);
    lbl_8006D758();

    lbl_801A6D00->m[0] = 0.0f;
    if (CAS_VIEW->tex->unk_10 < 0.5f || CAS_VIEW->tex->unk_10 >= 1.0f) {
        CAS_VIEW->tex->unk_10 = 0.5f;
    }
    if (CAS_VIEW->tex->unk_14 <= 0.0f || CAS_VIEW->tex->unk_14 > 0.5f) {
        CAS_VIEW->tex->unk_14 = 0.5f;
    }

    lbl_801A6D00->m[2] = CAS_VIEW->tex->unk_10;
    lbl_801A6D00->m[3] = CAS_VIEW->tex->unk_14;
    lbl_801A6D00->m[5] = 0.0f;
    lbl_801A6D00->m[10] = 0.0f;
    lbl_801A6D00->m[11] = 1.0f;

    GXLoadTexMtxImm(lbl_801A6D00, 0x46, 0);
    lbl_8006DB30();

    fn_80074660(4);
    fn_800745A4(0, 0, 0, 30, 0, 125);
    fn_800745A4(1, 0, 0, 33, 0, 125);
    fn_800745A4(2, 0, 0, 33, 0, 125);
    fn_80073678(4);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 0, 0, 0xFF);
    fn_80072C24(0, 0xF, 0xF, 0xF, 0xF);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 4);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80073C6C(1);
    fn_80072AB0(1, 0, 0);
    fn_800734A8(1, 1, 1, 0xFF);
    fn_80072C24(1, 0xF, 0xF, 0xF, 0xF);
    fn_80072D64(1, 0, 0, 0, 1, 0);
    fn_80072CC4(1, 4, 0, 6, 7);
    fn_80072E20(1, 14, 0, 0, 0, 0);
    fn_80073C6C(2);
    fn_80072AB0(2, 0, 0);
    fn_800734A8(2, 2, 2, 4);
    fn_80072C24(2, 0xF, 0xF, 0xF, 8);
    fn_80072D64(2, 0, 0, 0, 1, 0);
    fn_80072CC4(2, 7, 0, 4, 7);
    fn_80072E20(2, 0, 0, 1, 1, 0);
    fn_80073C6C(3);
    fn_80072AB0(3, 0, 0);
    fn_800745A4(3, 0, 1, 36, 1, 70);
    fn_800734A8(3, 3, 3, 4);
    fn_80072C24(3, 0xF, 0xF, 0xF, 0);
    fn_80072D64(3, 0, 0, 0, 1, 0);
    fn_80072CC4(3, 7, 4, 0, 7);
    fn_80072E20(3, 0, 0, 0, 1, 0);
}

int fn_1_FCF50(void) {
    fn_1_FCA10();
    return 1;
}

void fn_1_FCF74(void) {
    fn_80008BEC(lbl_1_data_3EFB0, 0, 4);
}

typedef struct {
    u8 pad_0[0x320];
    s16 unk_320;
} CasRacer;

/* WARNING: compiler-diff device, not original code. Stub for a function retail stripped: it creates the unread literal of .rodata 0x7638 in retail order (strip_allow.txt). */
static void bg_cas_c_stripped_0(CasColor *c) {
    CasColor white = {0xFF, 0xFF, 0xFF, 0xFF};

    *c = white;
}

void fn_1_FCFA4(CasManager *m) {
    s32 tmp_call4;
    s32 (*f0)(void *);
    s32 (*f1)(void *);
    u8 cur;
    u32 status;
    u8 state;
    u8 lim;
    CasRacer *p;
    u8 ok;
    CasColor c;
    s32 i;

    if (m == 0) {
        return;
    }
    f0 = m->unk_10420;
    if (f0 != 0 && f0((u8 *)m + 0x10000) != 0) {
        return;
    }
    if (lbl_1_bss_850C6 != 0) {
        return;
    }
    if ((m->flags & 0x40000000) != 0) {
        p = m->obj;
        status = camera_get_status();
        state = camera_get_state();
        lim = (u8)fn_1_3F854();
        if (p == 0) {
            ok = 0;
        } else {
            cur = lbl_1_data_3EFB0[p->unk_320];
            if ((s16)status == 2 && state == 6) {
                tmp_call4 = camera_get_output();
                if (!(tmp_call4 == p->unk_320)) {
                    ok = 0;
                } else {
                    goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
                }
            } else if ((s16)status == 2) {
                goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
            } else {
                if (++lbl_1_data_3EFB0[p->unk_320] >= lim) {
                    lbl_1_data_3EFB0[p->unk_320] = 0;
                }
                if (!(cur == p->unk_320)) {
                    ok = 0;
                } else {
                    goto allowed; /* fzgx-allow: S1 shared success block matches retail control flow */
                }
            }
        }
    } else {
        if (!((m->flags & 0x80000000) == 0)) {
            ok = 0;
        } else {
allowed:
            ok = 1;
        }
    }
    if (ok == 0) {
        return;
    }
    f1 = m->unk_10424;
    if (f1 != 0 && f1(m) == 0) {
        return;
    }
    fn_800724C8();
    fn_8007245C(0x2200);
    {
        CasColor white;

        cas_set_white(&white);
        fn_80074788(1);
        fn_800747D0(4, 0, 0, 0, 0, 2, 2);
        c = white;
    }
    GXSetTevColor(0, &c);
    fn_80074918(1, 7, 0);
    fn_800720B0(0);
    fn_80072864(2);
    for (i = 0; (s16)i < m->count; i++) {
        if (m->views[i].tex != 0) {
            lbl_1_data_3EFA8[0] = &m->views[i];
            m->draw(m, &m->views[i]);
        }
    }
}

typedef struct {
    void *value;
} CasModelRef;

void fn_1_FD1D4(CasModelRef *arg0, CasView *arg1) {
    CasView *persistent;
    void *value;
    void *result;
    s16 mode;
    u8 local[0x30];

    persistent = arg1;
    value = arg0->value;
    lbl_8006DB74(local);
    if (persistent->tex != 0 && (persistent->tex->flags & ~0x7fffffffU) != 0) {
        result = fn_1_563B8(fn_1_FCF50);
        mode = persistent->tex->mode;
        if (mode == 0) {
            fn_1_7EB8C(value, 1.0f);
        } else {
            fn_1_7F230(value, mode, 1.0f);
        }
        lbl_8006DBAC(local);
        fn_1_563B8(result);
    }
}

void fn_1_FD27C(CasModelRef *arg0, CasView *arg1) {
    CasView *persistent;
    void *value;
    void *result;
    s16 mode;
    u8 local[0x30];

    persistent = arg1;
    value = arg0->value;
    lbl_8006DB74(local);
    if (persistent->tex != 0 && (persistent->tex->flags & ~0x7fffffffU) != 0) {
        result = fn_1_563B8(fn_1_FCF50);
        mode = persistent->tex->mode;
        if (mode == 0) {
            fn_1_7EB8C(value, 1.0f);
        } else {
            fn_1_7F20C(value, mode, 1.0f);
        }
        lbl_8006DBAC(local);
        fn_1_563B8(result);
    }
}

typedef struct {
    u8 pad390[0x390];
    u32 a;
    u8 pad3a0[0xC];
    u32 b;
    u32 c;
} Obj_fd324;

int fn_1_FD324(void *arg0) {
    Obj_fd324 *p;

    if (arg0 == 0) {
        return 0;
    }
    p = *(Obj_fd324 **)arg0;
    if (p == 0) {
        return 0;
    }
    if ((PPC_RLWNM(p->a, 6, 31, 31) != 0 && p->b == 0)) {
        return 0;
    }
    if (p->c == 0) {
        return 0;
    }
    return 1;
}

void fn_1_FD388(CasTex *arg0, f32 arg1) {
    fn_1_FD3A8(arg0, arg1);
}

#include "dolphin/GXVert.h"

static inline void cas_up_vector(CasVec *up) {
    CasVec v = {0.0f, 1.0f, 0.0f};

    *up = v;
}

static inline f32 cas_depth(f32 t) {
    f32 d = lbl_1_bss_850D8 - lbl_1_bss_850D4;
    f32 m = t * d;

    return lbl_1_bss_850D4 + m;
}

void fn_1_FD3A8(CasTex *arg0, f32 arg1) {
    f32 v9;
    f32 v0;
    f32 v1;
    f32 v4;
    f32 v3;
    f32 v5;
    f32 v6;
    CasMtx loc_78, loc_48, loc_18;
    CasColor loc_10[2];

    v0 = arg0->unk_40;
    v1 = arg0->unk_44;
    v3 = v0 * arg1; v4 = (-v0) * arg1; v5 = (-v1) * arg1; v6 = v1 * arg1;
    fn_80072558();
    lbl_8006DB74(&lbl_801A6D00[2]);
    lbl_8006DD7C(); lbl_8006DB74(&loc_78); lbl_8006DCA4(); lbl_8006DFC4(&loc_78);
    fn_80072558(); fn_1_57720(1, 1, 1, 0);
    v9 = cas_depth(0.0f);
    lbl_8006DBAC(&loc_78);
    mathutil_mtxA_translate_z(-v9);
    lbl_8006DB74(&loc_48); lbl_8006DCA4(); lbl_8006DFC4(&loc_48); fn_80072558();
    { f32 h = 0.5f; C_MTXLightFrustum(loc_18.m, v5, v6, v4, v3, lbl_1_bss_850D4, h, h, h, h); }
    lbl_8006DBAC(&loc_18); lbl_8006DFC4(&lbl_801A6D00[2]);
    mathutil_mtxA_translate_z(5.0f - v9);
    GXInitTexObj(lbl_1_data_3EFA8[0]->texobj2, arg0->image, 64, 64, 5, 0, 0, 0);
    GXInitTexObjLOD(lbl_1_data_3EFA8[0]->texobj2, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_800724C8(); fn_8007245C(0x2200);
    {
        CasColor grey = {0x80, 0x80, 0x80, 0x80};
        loc_10[0] = grey;
    }
    fn_80074788(1); fn_800747D0(4, 0, 0, 0, 0, 2, 2); loc_10[1] = loc_10[0]; GXSetTevColor(1, &loc_10[1]);
    fn_80074918(1, 7, 0); fn_800728A8(1, 4, 5, 0); fn_800720B0(0); fn_80072864(2);
    fn_80073778(lbl_1_data_3EFA8[0]->texobj2, 0);
    GXLoadTexMtxImm(lbl_801A6D00, 30, 0);
    fn_80074660(1); fn_800745A4(0, 0, 0, 30, 0, 125); fn_80073678(1); fn_80073898(0); fn_80073C6C(0);
    fn_80072AB0(0, 0, 0); fn_800734A8(0, 0, 0, 4); fn_80072C24(0, 2, 8, 3, 15);
    fn_80072D64(0, 0, 0, 0, 1, 0); fn_80072CC4(0, 7, 4, 1, 7); fn_80072E20(0, 0, 0, 0, 1, 0);
    v9 = cas_depth(v9) / lbl_1_bss_850D4;
    GXBegin(128, 0, 4);
    {
        f32 a = v9 * v4; f32 c = v9 * v6; f32 d = v9 * v3; f32 b = v9 * v5;
        GXPosition3f32(a, b, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(a, c, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(d, c, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(d, b, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
    }
}

typedef struct {
    u32 unk_0;
    u8 pad_4[8];
} CasElem12;

/* the loaded cas object referenced by the manager */
typedef struct {
    u8 pad_0[0x338];
    CasElem12 elems[7];  /* 0x338 */
    u8 pad_38C[4];
    u32 unk_390;
    u8 pad_394[0xC];
    u32 unk_3A0;         /* table base, 0x360-byte entries */
    u8 pad_3A4[0x16];
    s16 unk_3BA;
} CasObj;

int fn_1_FD844(CasSrc *src, CasManager *ctx) {
    u8 i;
    u32 table;
    u8 j;
    CasObj *obj;
    u32 off;
    u8 *texobj;
    CasVec target;
    CasVec eye;

    obj = ctx->obj;
    if (src == NULL) {
        return 0;
    }
    if (ctx == NULL) {
        return 0;
    }
    if (obj == NULL) {
        return 0;
    }
    if (obj->unk_390 & 0x4000000) {
        for (j = 0; j < 3; j++) {
            table = obj->unk_3A0;
            if (table == 0) {
                return 0;
            }
            off = obj->unk_3BA << 2;
            off += j * 0x360;
            if (*(u32 *)(table + off + 0x344) == 0) {
                return 0;
            }
        }
    } else {
        if (obj->elems[obj->unk_3BA].unk_0 == 0) {
            return 0;
        }
    }

    for (i = 0; i < ctx->count; i++) {
        if (!(src[i].tex.flags & 0x80000000)) {
            ctx->views[i].tex = 0;
        } else {
            CasVec up;
            ctx->views[i].obj = ctx->obj;
            cas_up_vector(&up);
            eye = src[i].tex.eye;
            target = src[i].tex.target;
            lbl_1_bss_850D4 = 2.0f;
            lbl_1_bss_850D8 = 8.0f;
            ctx->views[i].tex = &src[i].tex;
            ctx->views[i].sel = (u8 *)src + (src[i].tex.mode << 3) + 0x81A4;
            ctx->views[i].unk_40E4 = ctx->views[i].tex->unk_40;
            ctx->views[i].unk_40E8 = ctx->views[i].tex->unk_44;
            fn_8006F1F0(&eye, &up, &target);
            mathutil_mtxA_rotate_x(ctx->views[i].tex->rot_x);
            mathutil_mtxA_rotate_y(ctx->views[i].tex->rot_y);
            lbl_8006DB74(&ctx->views[i].unk_A0);
            texobj = ctx->views[i].texobj2;
            GXInitTexObj(texobj, ctx->views[i].tex->image, 0x40, 0x40, 5, 0, 0, 0);
            GXInitTexObjLOD(texobj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        }
    }

    for (i = 0; i < ctx->count; i++) {
        CasTex *tex;
        if (ctx->render == 0) {
            break;
        }
        tex = ctx->views[i].tex;
        if (tex != NULL && (tex->flags & 0x80000000)) {
            if (0.0f == tex->unk_40 || 0.0f == tex->unk_44) {
                tex->flags &= 0x7FFFFFFF;
            } else {
                fn_1_FC760(ctx, &ctx->views[i]);
            }
        }
    }
    return 1;
}

typedef struct {
    u32 b0 : 5;
    u32 b5 : 1;
    u32 rest : 26;
} FDB40Bits;


typedef struct {
    u8 pad_0[0x58C];
    u32 unk_58C;
} CasPartOwner;

typedef struct {
    CasPartOwner *unk_0;
    u32 unk_4;
    void **unk_8;
} CasPart;

typedef struct {
    u8 pad_0[0x320];
    s16 unk_320;
    u8 pad_322[6];
    s8 unk_328;
    u8 pad_329[3];
    CasPart parts[8];
    u8 pad_38C[4];
    u32 unk_390;
    u8 pad_394[0xC];
    void *unk_3A0;
    u32 unk_3A4;
    u8 pad_3A8[0x12];
    s16 unk_3BA;
} CasRacerObj;

s32 fn_1_FDB40(void **arg0) {
    CasRacerObj *p;
    CasPartOwner *q;
    if (arg0 == 0) {
        return 0;
    }
    p = *arg0;
    if (p == 0) {
        return 0;
    }
    if (p->unk_320 >= 4) {
        return 0;
    }
    if (p->unk_3A4 == 0) {
        return 0;
    }
    if (p->unk_3BA == 5) {
        return 0;
    }
    if (PPC_RLWNM(p->unk_390, 6, 31, 31) && p->unk_3A0 == 0) {
        return 0;
    }
    if ((p->unk_390 & 0x200000) != 0) {
        return 0;
    }
    q = p->parts[0].unk_0;
    if (q != 0 && (q->unk_58C & 0x10) != 0) {
        return 0;
    }
    return 1;
}

struct fn_1_FDC00_Arg1 { u8 pad_0[0x40F0]; s16 *unk_40F0; };
typedef struct { u32 unk_0; u32 unk_4; u32 unk_8; } CasTriple;
void fn_1_FDC00(CasRacerObj **arg0, struct fn_1_FDC00_Arg1 *arg1, f32 arg2) {
    CasRacerObj *v0;
    void *v1;
    s8 v3;
    s16 v4;
    CasTriple loc_10;
    u32 loc_C;
    u32 loc_8;
    if (arg0 != 0) {
        v0 = *arg0;
        v3 = (s8)v0->unk_3BA;
        if ((v0->unk_390 & 0x4000000) != 0) {
            loc_C = 0;
            loc_8 = 0;
            {
                CasTriple zero = {0, 0, 0};
                loc_10 = zero;
            }
            v4 = *arg1->unk_40F0;
            v1 = v0->unk_3A0;
            switch (v4) {
            case 0:
                fn_1_14DE80(v1, &loc_C, &loc_8, v3, 1.0f);
                break;
            case 1:
                fn_1_14E054(v1, &loc_10, v3, 1.0f);
                break;
            case 2:
                fn_1_14E198(v1, &loc_10, v3, 1.0f);
                break;
            }
        } else {
            v4 = *arg1->unk_40F0;
            if (v4 == 0) {
                fn_1_87238(v0, v3, 1.0f);
            } else if (v0->unk_328 == 4) {
                fn_1_55210(v0->parts[v3].unk_8[v4]);
            } else if (v0->unk_328 == 40) {
                if (v3 == 0) {
                    fn_1_55210(v0->parts[v3].unk_8[v4 + 2]);
                } else {
                    fn_1_55210(v0->parts[v3].unk_8[v4]);
                }
            }
        }
    }
}




typedef struct {
    u8 pad_0[0x32C];
    u8 *unk_32C;
    u8 pad_330[0x60];
    u32 unk_390;
    u8 pad_394[0x26];
    s16 unk_3BA;
} BgCasRacer;

typedef struct {
    u8 pad_0[0x40E0];
    f32 unk_40E0;
    u8 pad_40E4[0xC];
    s16 *unk_40F0;
} BgCasScene;

void fn_1_FDD7C(BgCasRacer **arg0, BgCasScene *scene) {
    s16 index;
    BgCasRacer *racer;
    f32 value;
    void *saved;
    s16 state;
    s32 mode;

    racer = *arg0;
    state = racer->unk_3BA;
    if (state == 3) {
        racer->unk_3BA = 2;
    }
    if (scene->unk_40F0 == NULL) {
        return;
    }
    index = *scene->unk_40F0;
    if (racer->unk_32C == NULL) {
        value = 0.5f;
    } else {
        value = scene->unk_40E0 = fn_1_843BC(racer);
        if (value <= 0.7f) {
            return;
        }
    }
    saved = fn_1_563B8(fn_1_FCF50);
    mode = index;
    fn_1_566EC(1, 0xFF);
    if (racer->unk_32C != NULL) {
        lbl_8006DFE8(racer->unk_32C + 0x14C);
    } else {
        lbl_8006DCA4();
    }
    if (index == 0) {
        fn_1_7EB8C(racer, value);
    } else if (racer->unk_390 & 0x04000000) {
        fn_1_7F20C(racer, mode, value);
    } else {
        fn_1_7F1E8(racer, mode, value);
    }
    fn_1_566EC(0, 0);
    fn_1_563B8(saved);
    racer->unk_3BA = state;
}


typedef struct {
    u8 pad_0[0x32C];
    u8 *unk_32C;
    u8 pad_330[0x60];
    u32 unk_390;
    u8 pad_394[0x26];
    s16 unk_3BA;
} fn_1_FDEC8_Racer;

typedef struct {
    u8 pad_0[0x40F0];
    s16 *unk_40F0;
} fn_1_FDEC8_Scene;

void fn_1_FDEC8(fn_1_FDEC8_Racer **arg0, fn_1_FDEC8_Scene *scene) {
    s16 index;
    u8 mtx[0x30];
    s32 mode;
    fn_1_FDEC8_Racer *racer;
    void *saved;
    s16 state;
    f32 value;

    lbl_8006DB74(mtx);
    racer = *arg0;
    state = racer->unk_3BA;
    if (state == 3) {
        racer->unk_3BA = 2;
    }
    if (scene->unk_40F0 != NULL) {
        index = *scene->unk_40F0;
        if (racer->unk_32C == NULL) {
            value = 0.5f;
        } else {
            value = 1.0f;
        }
        saved = fn_1_563B8(fn_1_FCF50);
        mode = index;
        fn_1_566EC(1, 0xFF);
        if (index == 0) {
            fn_1_7EB8C(racer, value);
        } else if (racer->unk_390 & 0x04000000) {
            fn_1_7F20C(racer, mode, value);
        } else {
            fn_1_7F1E8(racer, mode, value);
        }
        fn_1_566EC(0, 0);
        fn_1_563B8(saved);
        racer->unk_3BA = state;
    }
    lbl_8006DBAC(mtx);
    fn_80072558();
}


// Mark the background-collision object as active.
void fn_1_FDFF4(void) {
    lbl_1_bss_850C6 = 1;
}


void fn_1_FE004(void) {
    lbl_1_bss_850C6 = 0;
}
typedef struct {
s16 unk_0;
u8 pad_2[0x360 - 2];
} CasTableEntry;
typedef struct {
u8 pad_0[0x32C];
u32 unk_32C;
u8 pad_330[0x60];
u32 unk_390;
u8 pad_394[0xC];
CasTableEntry *unk_3A0;
u32 unk_3A4;
u8 pad_3A8[0x12];
s16 unk_3BA;
} CasObject;
typedef struct {
CasObject *value;
} CasObjectRef;
typedef struct {
u8 pad_0[0x40F0];
s16 *view;
} CasContext;
static inline void cas_draw_inner(CasObjectRef *ref, CasContext *ctx) {
u8 inner[0x30];
CasObject *obj;
void *prev;
s16 mode;
s16 saved;
f32 alpha;
lbl_8006DB74(inner);
obj = ref->value; saved = obj->unk_3BA; if (saved == 3) { obj->unk_3BA = 2; } if (ctx->view != ((void *)0)) { mode = *ctx->view; alpha = (obj->unk_32C == 0) ? 0.5f : 1.0f; prev = fn_1_563B8(fn_1_FCF50); fn_1_566EC(1, 0xff); if (mode == 0) { fn_1_7EB8C(obj, alpha); } else if (obj->unk_390 & 0x4000000) { fn_1_7F20C(obj, mode, alpha); } else { fn_1_7F1E8(obj, mode, alpha); } fn_1_566EC(0, 0); fn_1_563B8(prev); obj->unk_3BA = saved; } ;
lbl_8006DBAC(inner);
}
static inline void cas_draw_nested(CasObjectRef *ref, CasContext *ctx) {
u8 outer[0x30];
lbl_8006DB74(outer);
fn_80072558();
cas_draw_inner(ref, ctx);
fn_80072558();
lbl_8006DBAC(outer);
}
static inline void cas_draw_multi(CasObjectRef *ref, CasContext *ctx) {
CasObject *obj;
void *prev;
s16 mode;
s16 saved;
f32 alpha;
obj = ref->value; saved = obj->unk_3BA; if (saved == 3) { obj->unk_3BA = 2; } if (ctx->view != ((void *)0)) { mode = *ctx->view; alpha = (obj->unk_32C == 0) ? 0.5f : 1.0f; prev = fn_1_563B8(fn_1_FCF50); fn_1_566EC(1, 0xff); if (mode == 0) { fn_1_7EB8C(obj, alpha); } else if (obj->unk_390 & 0x4000000) { fn_1_7F230(obj, mode, alpha); } else { fn_1_7F1E8(obj, mode, alpha); } fn_1_566EC(0, 0); fn_1_563B8(prev); obj->unk_3BA = saved; } ;
}
static inline void cas_draw_single(CasObjectRef *ref, CasContext *ctx) {
u8 buf[0x30];
void *res;
s16 kind;
res = ((void *)0) ;
lbl_8006DB74(buf);
kind = *ctx->view;
if (kind != 0) {
if (kind == 1) {
res = fn_1_14DD68(lbl_1_bss_850CC + lbl_1_bss_850C8->unk_0 * 0xa20);
} else if (kind == 2) {
res = fn_1_14DDF4(lbl_1_bss_850CC + lbl_1_bss_850C8->unk_0 * 0xa20);
}
lbl_8006E0A4(res);
}
fn_80072558();
cas_draw_multi(ref, ctx);
lbl_8006DBAC(buf);
}
void fn_1_FE014(CasObjectRef *ref, CasContext *ctx) {
CasObject *obj;
CasTableEntry *tbl;
CasSelEntry *sel;
s16 idx;
s32 b;
s32 a;
obj = ref->value;
if (obj == ((void *)0) || obj->unk_3A4 == 0 || (tbl = obj->unk_3A0) == ((void *)0) || lbl_1_bss_850CC == ((void *)0) ||
(sel = lbl_1_bss_850C8) == ((void *)0) ) {
return;
}
a = tbl[0].unk_0;
b = sel[0].unk_0;
if (a == b && tbl[1].unk_0 == sel[1].unk_0 && tbl[2].unk_0 == sel[2].unk_0 && lbl_1_bss_850C4 == 0) {
if (lbl_1_bss_850C5 == *ctx->view) {
cas_draw_nested(ref, ctx);
}
} else if (lbl_1_bss_850C4 != 0) {
idx = *ctx->view;
if (tbl[idx].unk_0 == sel[idx].unk_0) {
cas_draw_single(ref, ctx);
}
} else {
idx = *ctx->view;
if (lbl_1_bss_850C5 == idx && tbl[idx].unk_0 == sel[idx].unk_0) {
if (a != b) {
cas_draw_single(ref, ctx);
} else {
cas_draw_nested(ref, ctx);
}
}
}
}


void fn_1_FE5C4(u8 arg0, u32 arg1, u32 arg2, u8 arg3) {
    lbl_1_bss_850C4 = arg3;
    lbl_1_bss_850C5 = arg0;
    lbl_1_bss_850C8 = (CasSelEntry *)arg2;
    lbl_1_bss_850CC = (u8 *)arg1;
}

/* WARNING: compiler-diff device, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x7660..0x7688 in retail order (strip_allow.txt). */
static void bg_cas_c_stripped_1(CasVec *v, f32 *f, u32 n) {
    CasVec a = {0.0f, 0.0f, 5.0f};
    CasVec b = {0.0f, 0.0f, 0.0f};

    v[0] = a;
    v[1] = b;
    f[0] = 0.35f;
    f[1] = 0.01f;
    f[2] = n;
}

/* WARNING: compiler-diff device, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x7688..0x76A8 in retail order (strip_allow.txt). */
static void bg_cas_c_stripped_2(CasColor *c, CasVec *v) {
    CasColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    CasVec a = {0.0f, 0.0f, 0.0f};
    CasVec b = {0.0f, 0.0f, 0.0f};
    CasColor black = {0, 0, 0, 0};

    c[0] = white;
    v[0] = a;
    v[1] = b;
    c[1] = black;
}
