#include "types.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "dolphin/hw_regs.h"
#include "dolphin/gx.h"
#include "fpscr.h"

typedef struct { f32 x, y, z; } CasVec;
typedef struct { u8 pad_0[0x4]; u32 unk_4; u8 pad_8[0x18]; u32 unk_20; } CasObj;
typedef struct { CasVec v; u8 pad_C[0x34]; } CasMtx;
typedef struct { f32 x, y, z; } fn_1_1018BC_Vec;
typedef struct { u8 r, g, b, a; } fn_1_1018BC_Color;
typedef struct { fn_1_1018BC_Vec unk_0; fn_1_1018BC_Color unk_C; } fn_1_1018BC_Vertex;
typedef struct { u8 pad_0[0x10]; fn_1_1018BC_Vec unk_10; } fn_1_1018BC_Camera;
typedef struct { u8 pad_0[0x4]; u32 unk_4; } fn_1_1018BC_Model;
typedef struct { u32 unk_0; char unk_4[0x100]; } fn_1_1018BC_Entry;
typedef struct { u8 unk_0; u8 pad_1[0xF]; fn_1_1018BC_Vec unk_10; } fn_1_1018BC_Node;
typedef struct { fn_1_1018BC_Node *unk_0; fn_1_1018BC_Node *unk_4; u8 pad_8[0x10]; } fn_1_1018BC_Edge;
typedef struct { u8 pad_0[0x8]; fn_1_1018BC_Model **unk_8; } fn_1_1018BC_Table;
typedef struct {
    s32 unk_0; u32 unk_4; u32 unk_8; u32 unk_C;
    fn_1_1018BC_Table *unk_10; u32 unk_14; u32 unk_18; u32 unk_1C;
    fn_1_1018BC_Edge *unk_20; u32 unk_24;
} fn_1_1018BC_State;

typedef struct { u8 pad_0[0x8]; u32 unk_8; } Obj_1_bss_85250_At10;
typedef struct {
    u8 unk_0; u8 unk_1; u8 unk_2; u8 pad_3[0x1]; u16 unk_4; u8 pad_6[0x2];
    u32 unk_8; u8 pad_C[0x4]; u32 unk_10; f32 unk_14; f32 unk_18;
    u32 unk_1C; u32 unk_20; u32 unk_24; u32 unk_28; u32 unk_2C; u32 unk_30;
    f32 unk_34; f32 unk_38; f32 unk_3C; f32 unk_40;
    u8 pad_44[0x1]; u8 unk_45; u8 pad_46[0x12]; f32 unk_58;
} Obj_1_bss_85250_At18;
typedef struct { u32 unk_0; u32 unk_4; f32 unk_8; } Obj_1_bss_85250_At20;
typedef struct {
    u32 unk_0; u32 unk_4; u32 unk_8; u32 unk_C;
    Obj_1_bss_85250_At10 *unk_10; u32 unk_14;
    Obj_1_bss_85250_At18 *unk_18; u32 unk_1C;
    Obj_1_bss_85250_At20 *unk_20; u32 unk_24;
    u32 unk_28; u32 unk_2C;
} Obj_1_bss_85250;

typedef struct { u8 pad_0[0x8]; u16 unk_8; u8 pad_A[0xE]; } Obj_1_bss_D58_Cloth;
typedef struct { u8 pad_0[0x20]; void *unk_20; } Obj_1_bss_38454_Sub;
typedef struct { u8 pad_0[0x8]; Obj_1_bss_38454_Sub *unk_8; } Obj_1_bss_38454_Cloth;

typedef struct Point1024C4 { u8 pad[0x10]; f32 v[3]; } Point1024C4;
struct fn_1_10240C_lbl_801A6410 { u32 unk_0; };
struct fn_1_101AE8_lbl_801A6410 { u32 unk_0; };
struct fn_1_101BC4_Copy12 { u32 a[3]; };
struct Obj1024F8 { u8 pad_0[0x4]; u32 unk_4; u8 pad_8[0x18]; u32 unk_20; };
struct fn_1_101BC4_Sig_fn_80077B14_fn_80077B14_Arg0 { u8 pad_0[4]; u32 unk_4; u8 pad_8[0x18]; u32 unk_20; };
struct Sig_fn_80077B64_fn_80077B64_Arg0 { u8 pad_0[4]; u32 unk_4; };
typedef struct { f32 x, y, z; } fn_1_102750_Vec;
typedef struct { u8 pad_0[0x10]; fn_1_102750_Vec unk_10; } fn_1_102750_Camera;
typedef struct { f32 x, y, z; } fn_1_102C08_Vec;

extern u32 lbl_801A6410;
extern void fn_80008BA8(u32, u32, u32);
extern Obj_1_bss_D58_Cloth lbl_1_bss_D58;
extern Obj_1_bss_38454_Cloth *lbl_1_bss_38454;
extern f32 lbl_1_bss_BF0[32];
extern u32 lbl_801A66A0;

extern int sprintf(char *, const char *, ...);
extern void *fn_80071484(u32);
extern void *fn_80070F44(char *, void *);
extern u32 fn_1_435C(u32 value);
extern void fn_1_3F8C(char *, void *, void *, s32);
extern u32 fn_1_46B4(u32, u32, void *, u32);
extern u32 fn_1_45D0(u32, u32, void *, u32);
extern u32 fn_1_4630();
extern void fn_1_41A8(void);
extern void fn_800711A8(void *);
extern void fn_80071718(void *);
extern u32 fn_80077B14(void *);
extern void *fn_80077B64(void *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_49410(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_A8EB0(s32, s32);
extern void fn_1_A8DD4(const char *, ...);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(fn_1_1018BC_Vec *);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern void fn_1_556B8(void *);
extern void fn_1_57714(u32);
extern void fn_1_57720(u32, u32, u32, u32);
extern void fn_1_57BBC(fn_1_1018BC_Vertex *, fn_1_1018BC_Vertex *);
extern void *camera_get_state_object(void);
extern f32 lbl_8006D188(u32);
extern f32 lbl_8006D118(f32, f32 *);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006D758(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void lbl_8006DB74(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(fn_1_102C08_Vec *, fn_1_102C08_Vec *);

fn_1_1018BC_Entry lbl_1_data_3EFB8[1] __attribute__((aligned(8))) = { { 0x23, "m_fut2" } };
u32 lbl_1_data_3F0BC = 1;
char *lbl_1_data_3F110[3] = {
    "\x82\xa4\x82\xcb\x82\xa4\x82\xcb\x83\x82\x81[\x83h(\x82\xbb\x82\xa4\x82\xb3\x82\xc8\x82\xb5)",
    "\x82\xd4\x82\xe7\x82\xf1\x82\xd4\x82\xe7\x82\xf1\x83\x82\x81[\x83h(PAD0)",
    "\x82\xae\x82\xe9\x82\xae\x82\xe9\x83\x82\x81[\x83h(PAD1)",
};

Obj_1_bss_85250 lbl_1_bss_85250 __attribute__((aligned(16)));

void fn_1_10161C(void);
void fn_1_1018BC(void);
void fn_1_101BC4(u32 arg0);
void fn_1_10240C(u32 arg0, u32 arg1, s32 arg2);
f32 fn_1_1024C4(const Point1024C4 *a, const Point1024C4 *b);
void fn_1_1024F8(void);
void fn_1_102750(void);
void fn_1_102C08(void);

void fn_1_1014B4(u32 arg0, u32 arg1) {
    Obj_1_bss_85250 *p = (Obj_1_bss_85250 *)&lbl_1_bss_85250;
    
    char buf[0x108];
    u32 *obj;
    u32 d;
    u32 idx;

    p->unk_4 = 14;
    p->unk_8 = 0;
    p->unk_C = 0;
    p->unk_10 = 0;
    sprintf(buf, "test_model/%s/%s.tpl", ((u8 *)lbl_1_data_3EFB8) + 4, ((u8 *)lbl_1_data_3EFB8) + 4);
    p->unk_C = (u32)fn_80071484((u32)buf);
    sprintf(buf, "test_model/%s/%s.gma", ((u8 *)lbl_1_data_3EFB8) + p->unk_8 * 0x104 + 4, ((u8 *)lbl_1_data_3EFB8) + p->unk_8 * 0x104 + 4);
    p->unk_10 = (Obj_1_bss_85250_At10 *)fn_80070F44(buf, (void *)p->unk_C);
    GXInvalidateTexAll();
    fn_1_435C(arg0);
    fn_1_3F8C( "ClothCalc", (void *)(u32 (*)(void))(fn_1_10161C), (void *)(u32)(0), 5);
    fn_1_435C(arg1);
    fn_1_3F8C( "ClothDisp", (void *)(u32 (*)(void))(fn_1_1018BC), (void *)(u32)(0), 5);
    p->unk_14 = 1;
    d = *(u32 *)(((u8 *)lbl_1_data_3EFB8) + p->unk_8 * 0x104);
    idx = (p->unk_4 + d) % d;
    p->unk_4 = idx;
    obj = *(u32 **)(((u8 *)p->unk_10) + 8) ;
    obj = *(u32 **)((u8 *)obj + idx * 8);
    if (obj != 0 && (obj[1] & 0x10)) {
        fn_1_101BC4( (u32)(void *)(obj));
    }
}

typedef struct {
u8 pad_0[0x8];
u32 unk_8;
} fn_1_10161C_Obj_1_bss_85250_At10;
typedef struct {
u8 unk_0;
u8 unk_1;
u8 unk_2;
u8 pad_3[0x1];
u16 unk_4;
u8 pad_6[0x2];
u32 unk_8;
u8 pad_C[0x4];
u32 unk_10;
f32 unk_14;
f32 unk_18;
u32 unk_1C;
u32 unk_20;
u32 unk_24;
u32 unk_28;
u32 unk_2C;
u32 unk_30;
f32 unk_34;
f32 unk_38;
f32 unk_3C;
f32 unk_40;
u8 pad_44[0x1];
u8 unk_45;
u8 pad_46[0x12];
f32 unk_58;
} fn_1_10161C_Obj_1_bss_85250_At18;
typedef struct {
u32 unk_0;
u32 unk_4;
f32 unk_8;
} fn_1_10161C_Obj_1_bss_85250_At20;
typedef struct {
u32 unk_0;
u32 unk_4;
u32 unk_8;
u32 unk_C;
fn_1_10161C_Obj_1_bss_85250_At10 *unk_10;
u32 unk_14;
fn_1_10161C_Obj_1_bss_85250_At18 *unk_18;
u32 unk_1C;
fn_1_10161C_Obj_1_bss_85250_At20 *unk_20;
u32 unk_24;
u32 unk_28;
u32 unk_2C;
} fn_1_10161C_Obj_1_bss_85250;


typedef struct {
u16 unk_0;
u16 unk_2;
u8 pad_4[0x4];
u16 unk_8;
u16 unk_A;
u8 pad_C[0x4];
u16 unk_10;
u16 unk_12;
u8 pad_14[0x4];
} fn_1_10161C_Obj_1_bss_D58;






typedef struct {
u8 pad_0[0x8];
CasObj **unk_8;
} CasTable;
typedef struct {
u8 unk_0;
u8 unk_1;
u8 unk_2;
u8 pad_3;
u16 unk_4[6];
CasVec unk_10;
u8 pad_1C[0xC];
CasVec unk_28;
CasVec unk_34;
u8 pad_40[0x4];
} fn_1_10161C_CasEntry;
typedef struct {
u32 unk_0;
u32 unk_4;
u32 unk_8;
u32 unk_C;
CasTable *unk_10;
s32 unk_14;
fn_1_10161C_CasEntry *unk_18;
u32 unk_1C;
} CasState;
typedef struct {
u8 pad_0[0x8];
u16 unk_8;
} CasInput;
void fn_1_10161C(void) {
CasState *st = &(*((CasState *)&(*((fn_1_10161C_Obj_1_bss_85250 *)&lbl_1_bss_85250))));
CasObj *obj;
CasMtx *mtx;
obj = st->unk_10->unk_8[st->unk_4 * 2];
if (obj == ((void *)0) ) {
return;
}
mtx = (CasMtx *)fn_80077B14(obj);
if (((*((CasInput *)&(*((fn_1_10161C_Obj_1_bss_D58 *)&lbl_1_bss_D58)))).unk_8 >> 4) & 1) {
st->unk_0 ^= 1;
}
if (((*((CasInput *)&(*((fn_1_10161C_Obj_1_bss_D58 *)&lbl_1_bss_D58)))).unk_8 >> 3) & 1) {
st->unk_14 = ((u32)st->unk_14 + 4) % 3;
if (obj->unk_4 & 0x10) {
u32 i;
u32 j;
for (i = 0; i < st->unk_1C; i++) {
st->unk_18[i].unk_10 = st->unk_18[i].unk_28;
for (j = 0; j < st->unk_18[i].unk_2; j++) {
mtx[st->unk_18[i].unk_4[j]].v = st->unk_18[i].unk_10;
}
{ CasVec z = { 0.0f, 0.0f, 0.0f }; st->unk_18[i].unk_34 = z; }
}
}
} else if (((*((CasInput *)&(*((fn_1_10161C_Obj_1_bss_D58 *)&lbl_1_bss_D58)))).unk_8 >> 2) & 1) {
st->unk_14 = ((u32)st->unk_14 + 2) % 3;
if (obj->unk_4 & 0x10) {
u32 i;
u32 j;
for (i = 0; i < st->unk_1C; i++) {
st->unk_18[i].unk_10 = st->unk_18[i].unk_28;
for (j = 0; j < st->unk_18[i].unk_2; j++) {
mtx[st->unk_18[i].unk_4[j]].v = st->unk_18[i].unk_10;
}
{ CasVec z = { 0.0f, 0.0f, 0.0f }; st->unk_18[i].unk_34 = z; }
}
}
}
if (obj->unk_4 & 0x10) {
switch (st->unk_14) {
case 0:
default:
fn_1_1024F8();
break;
case 1:
fn_1_102750();
break;
case 2:
fn_1_102C08();
break;
}
}
}

#pragma opt_common_subs off
void fn_1_1018BC(void) {
    fn_1_1018BC_State *st = (fn_1_1018BC_State *)&lbl_1_bss_85250;
    fn_1_1018BC_Camera *cam;
    fn_1_1018BC_Table *table;
    fn_1_1018BC_Model *model;
    fn_1_1018BC_Vertex v[2];
    u32 i;

    cam = camera_get_state_object();
    table = st->unk_10;
    if (table == NULL) {
        return;
    }
    if ((lbl_1_bss_D58.unk_8 & 1) || ((lbl_1_bss_D58.unk_8 >> 1) & 1)) {
        return;
    }
    model = table->unk_8[st->unk_4 * 2];
    if (model == NULL) {
        return;
    }
    fn_80077B14( (CasObj *)(fn_1_1018BC_Model *)(model));
    fn_1_49410();
    fn_1_496FC(20.0f, 50.0f);
    fn_1_4AE0C("%s", lbl_1_data_3F110[st->unk_14]);
    fn_1_A8EB0(3, 3);
    fn_1_A8DD4("Cloth Test [%s] %d\n", lbl_1_data_3EFB8[st->unk_8].unk_4, st->unk_4);
    lbl_8006DCA4();
    lbl_8006E0A4(&cam->unk_10);
    lbl_8006E14C(0.5f);
    fn_80072558();
    fn_1_556B8(lbl_1_bss_38454->unk_8->unk_20);
    lbl_8006DCA4();
    fn_80072558();
    fn_1_556B8(model);
    if (!(model->unk_4 & 0x10)) {
        return;
    }
    if (st->unk_0 == 0) {
        return;
    }
    fn_1_57714(0xC);
    fn_1_57720(1, 1, 1, 0);
    lbl_8006DCA4();
    lbl_8006E14C(0.9999f);
    fn_80072558();
    for (i = 0; i < st->unk_24; i++) {
        v[0].unk_0 = st->unk_20[i].unk_0->unk_10;
        if (st->unk_20[i].unk_0->unk_0 & 1) {
            { static const fn_1_1018BC_Color c = { 0xFF, 0x00, 0x00, 0xFF }; v[0].unk_C = c; }
        } else {
            { static const fn_1_1018BC_Color c = { 0x00, 0xFF, 0x00, 0xFF }; v[0].unk_C = c; }
        }
        v[1].unk_0 = st->unk_20[i].unk_4->unk_10;
        if (st->unk_20[i].unk_4->unk_0 & 1) {
            { static const fn_1_1018BC_Color c = { 0xFF, 0x00, 0x00, 0xFF }; v[1].unk_C = c; }
        } else {
            { static const fn_1_1018BC_Color c = { 0x00, 0xFF, 0x00, 0xFF }; v[1].unk_C = c; }
        }
        fn_1_57BBC(&v[0], &v[1]);
    }
}
#pragma opt_common_subs reset

struct fn_1_101AE8_lbl_1_bss_85250 {
    u8 pad_0[0xC];
    u32 unk_C;
    u32 unk_10;
    u8 pad_14[0x4];
    u32 unk_18;
    u8 pad_1C[0x4];
    u32 unk_20;
};


void fn_1_101AE8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    struct fn_1_101AE8_lbl_1_bss_85250 *p_lbl_1_bss_85250;
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;
    u32 t6, t7;
    p_lbl_1_bss_85250 = (struct fn_1_101AE8_lbl_1_bss_85250 *)&(*((struct fn_1_101AE8_lbl_1_bss_85250 *)&lbl_1_bss_85250));
    fn_1_435C(arg0);
    fn_1_41A8();
    fn_1_435C(arg1);
    fn_1_41A8();
    v0 = p_lbl_1_bss_85250->unk_C;
    if (v0 != 0) {
    fn_80071718((void *)v0);
    p_lbl_1_bss_85250->unk_C = 0;
    }
    v1 = p_lbl_1_bss_85250->unk_10;
    if (v1 != 0) {
    fn_800711A8((void *)v1);
    p_lbl_1_bss_85250->unk_10 = 0;
    }
    v2 = p_lbl_1_bss_85250->unk_18;
    v5 = arg3;
    if (v2 != 0) {
    v4 = lbl_801A6410;
    v5 = 257;
    t6 = fn_1_46B4(v4, v2, "cloth.c", v5);
    v4 = t6;
    p_lbl_1_bss_85250->unk_18 = 0;
    }
    v6 = p_lbl_1_bss_85250->unk_20;
    v7 = v4;
    if (v6 != 0) {
    v7 = lbl_801A6410;
    t7 = fn_1_46B4(v7, v6, "cloth.c", 258);
    v7 = t7;
    p_lbl_1_bss_85250->unk_20 = 0;
    }
}

/* begin game/main_rel/cloth_types.h (fork-deltawave784/windows-and-types@8c8d7cc3) */
#ifndef GAME_MAIN_REL_CLOTH_TYPES_H
#define GAME_MAIN_REL_CLOTH_TYPES_H

// Types (and the externs that name them) of cloth.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).




#endif  // GAME_MAIN_REL_CLOTH_TYPES_H

/* end game/main_rel/cloth_types.h */







typedef struct Sig_fn_1_1024C4_Point1024C4 {
    u8 pad[0x10]; f32 v[3];
} Sig_fn_1_1024C4_Point1024C4;

/* Preserve the ordered accesses of the chained vector copies. */
static inline void fn_1_101BC4_copy12(volatile struct fn_1_101BC4_Copy12 *dst, const volatile struct fn_1_101BC4_Copy12 *src) {
    *dst = *src;
}

void fn_1_101BC4(u32 arg0) {
    Obj_1_bss_85250 *p_lbl_1_bss_85250;
    u32 v0;
    u32 v4;
    u32 v2;
    f64 v3;
    f64 v5;
    u32 v6;
    struct { u32 value; } v1;
    u32 v6_2;
#define v1 v1.value
    u32 v7;
    u32 v8;
    u32 v11;
    s32 v14;
    u32 v12;
    u32 v13;
    u32 v10;
    f32 v15;
    f32 v16;
    u32 v17;
    u32 v20;
    u32 v26;
    u32 v27;
    f32 v28;
    f64 v29;
    u32 v33;
    u32 v35;
    u32 v37;
    u32 v39;
    f64 v40;
    u32 v41;
    u32 v44;
    f32 v46;
    f32 v45;
    u32 v47;
    u32 v48;
    u32 v49;
    f32 v50;
    u32 v51;
    u32 v52;
    f32 v53;
    u32 v59;
    u32 v60;
    f32 v62;
    f32 dz, dy, dx;
    p_lbl_1_bss_85250 = &lbl_1_bss_85250;
    if (arg0 != 0) {
        v7 = (u32)p_lbl_1_bss_85250->unk_18;
        if (v7 != 0) {
            fn_1_46B4(lbl_801A6410, v7, "cloth.c", 281);
            p_lbl_1_bss_85250->unk_18 = 0;
        }
        v8 = (u32)p_lbl_1_bss_85250->unk_20;
        if (v8 != 0) {
            fn_1_46B4(lbl_801A6410, v8, "cloth.c", 282);
            p_lbl_1_bss_85250->unk_20 = 0;
        }
        v1 = (u32)fn_80077B64((struct Sig_fn_80077B64_fn_80077B64_Arg0 *)arg0);
        v2 = fn_80077B14( (struct Obj1024F8 *)((struct fn_1_101BC4_Sig_fn_80077B14_fn_80077B14_Arg0 *)arg0));
        p_lbl_1_bss_85250->unk_18 = (Obj_1_bss_85250_At18 *)
            fn_1_4630(lbl_801A6410, *(u32 *)v1 * 68, "cloth.c", 287);
        v3 = 1e-07;
        v4 = 0;
        p_lbl_1_bss_85250->unk_1C = 0;
        while (v4 < *(u32 *)v1) {
            v10 = (u32)p_lbl_1_bss_85250->unk_18;
            v0 = p_lbl_1_bss_85250->unk_1C;
            v14 = -1;
            v13 = v10;
            for (v12 = 0; v12 < v0; v12++, v13 += 68) {
                dx = *(f32 *)(v13 + 16);
                dy = *(f32 *)(v13 + 20);
                dz = *(f32 *)(v13 + 24);
                dx -= *(f32 *)v2;
                dy -= *(f32 *)(v2 + 4);
                dz -= *(f32 *)(v2 + 8);
                dx *= dx;
                dx = dy * dy + dx;
                dx = dz * dz + dx;
                if (dx < v3) {
                    v14 = v12;
                    break;
                }
            }
            if ((v14 + 0x10000U) != 65535) {
                v17 = v10 + v14 * 68;
                v0 = ((Obj_1_bss_85250_At18 *)v17)->unk_2 << 1;
                *(u16 *)(v17 + v0 + 4) = v4;
                ((Obj_1_bss_85250_At18 *)((u8 *)p_lbl_1_bss_85250->unk_18 + v14 * 68))->unk_2++;
            } else {
                v20 = v0 * 68;
                v6 = v10 + v20;
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 40), (struct fn_1_101BC4_Copy12 *)v2);
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 28), (struct fn_1_101BC4_Copy12 *)(v6 + 40));
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 16), (struct fn_1_101BC4_Copy12 *)(v6 + 28));
                { struct fn_1_101BC4_Copy12 z = { 0, 0, 0 }; fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 52), &z); }
                ((Obj_1_bss_85250_At18 *)v6)->unk_0 = *(u8 *)(v2 + 53);
                ((Obj_1_bss_85250_At18 *)v6)->unk_2 = 1;
                fn_80008BEC((void *)(v6 + 4), 255, 10);
                ((Obj_1_bss_85250_At18 *)v6)->unk_4 = v4;
                ((Obj_1_bss_85250_At18 *)v6)->unk_40 = -1.0f;
                p_lbl_1_bss_85250->unk_1C++;
            }
            v4++;
            v2 += 64;
        }
        v26 = (u32)p_lbl_1_bss_85250->unk_18;
        v27 = 0;
        while (v27 < p_lbl_1_bss_85250->unk_1C) {
            if ((((Obj_1_bss_85250_At18 *)v26)->unk_0 & 1) != 0) {
                ((Obj_1_bss_85250_At18 *)v26)->unk_0 = 1;
                v28 = 0.0f;
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 0;
                ((Obj_1_bss_85250_At18 *)v26)->unk_40 = v28;
            } else if (*(f32 *)(v26 + 16) > 16.95f) {
                v29 = 1.95;
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 1;
                v5 = ((Obj_1_bss_85250_At18 *)v26)->unk_18;
                if (v5 > v29 || v5 < -1.95) {
                    v28 = 0.0f;
                    ((Obj_1_bss_85250_At18 *)v26)->unk_0 = 1;
                    ((Obj_1_bss_85250_At18 *)v26)->unk_40 = v28;
                }
                if (((Obj_1_bss_85250_At18 *)v26)->unk_14 > 1.5f) {
                    v5 = PPC_FABS(((Obj_1_bss_85250_At18 *)v26)->unk_18);
                    if (v5 > 0.5 && v5 < 0.6) {
                        v28 = 0.0f;
                        ((Obj_1_bss_85250_At18 *)v26)->unk_0 = 1;
                        ((Obj_1_bss_85250_At18 *)v26)->unk_40 = v28;
                    }
                }
            } else if (((Obj_1_bss_85250_At18 *)v26)->unk_14 > 1.5f) {
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 2;
            } else if (((Obj_1_bss_85250_At18 *)v26)->unk_18 > 0.0f) {
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 3;
            } else {
                ((Obj_1_bss_85250_At18 *)v26)->unk_1 = 4;
            }
            v27++;
            v26 += 68;
        }
        v2 = 0;
        v33 = (u32)p_lbl_1_bss_85250->unk_18;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v12 = v2 + 1;
            v1 = (u32)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            while (v12 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v33)->unk_1 > ((Obj_1_bss_85250_At18 *)v1)->unk_1)
                    fn_1_10240C(v33, v1, 68);
                v12++;
                v1 += 68;
            }
            v2++;
            v33 += 68;
        }
        v2 = 0;
        v1 = (u32)p_lbl_1_bss_85250->unk_18;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v35 = (u32)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v1)->unk_1 == ((Obj_1_bss_85250_At18 *)v35)->unk_1 &&
                    ((Obj_1_bss_85250_At18 *)v1)->unk_14 > ((Obj_1_bss_85250_At18 *)v35)->unk_14)
                    fn_1_10240C(v1, v35, 68);
                v6++;
                v35 += 68;
            }
            v2++;
            v1 += 68;
        }
        v2 = 0;
        v1 = (u32)p_lbl_1_bss_85250->unk_18;
        v3 = 0.00009999999747378752;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v37 = (u32)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v1)->unk_1 == ((Obj_1_bss_85250_At18 *)v37)->unk_1 &&
                    PPC_FABS((((Obj_1_bss_85250_At18 *)v1)->unk_14 - ((Obj_1_bss_85250_At18 *)v37)->unk_14)) < v3 &&
                    ((Obj_1_bss_85250_At18 *)v1)->unk_18 > ((Obj_1_bss_85250_At18 *)v37)->unk_18)
                    fn_1_10240C(v1, v37, 68);
                v6++;
                v37 += 68;
            }
            v2++;
            v1 += 68;
        }
        v2 = 0;
        v1 = (u32)p_lbl_1_bss_85250->unk_18;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v39 = (u32)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < p_lbl_1_bss_85250->unk_1C) {
                if (((Obj_1_bss_85250_At18 *)v1)->unk_1 == ((Obj_1_bss_85250_At18 *)v39)->unk_1) {
                    v40 = 0.00009999999747378752;
                    if (PPC_FABS((((Obj_1_bss_85250_At18 *)v1)->unk_14 - ((Obj_1_bss_85250_At18 *)v39)->unk_14)) < v40 &&
                        PPC_FABS((((Obj_1_bss_85250_At18 *)v1)->unk_18 - ((Obj_1_bss_85250_At18 *)v39)->unk_18)) < v40 &&
                        *(f32 *)(v1 + 16) > *(f32 *)(v39 + 16))
                        fn_1_10240C(v1, v39, 68);
                }
                v6++;
                v39 += 68;
            }
            v2++;
            v1 += 68;
        }
        v41 = p_lbl_1_bss_85250->unk_1C;
        p_lbl_1_bss_85250->unk_28 = 0;
        v44 = (u32)p_lbl_1_bss_85250->unk_18;
        p_lbl_1_bss_85250->unk_2C = 0;
        for (v11 = 0; v11 < v41 - 1; v11++) {
            if (((Obj_1_bss_85250_At18 *)v44)->unk_1 == 1 && ((Obj_1_bss_85250_At18 *)v44)->unk_45 == 1) {
                v45 = ((Obj_1_bss_85250_At18 *)v44)->unk_14;
                v46 = ((Obj_1_bss_85250_At18 *)v44)->unk_58;
                v5 = 0.00009999999747378752;
                if (PPC_FABS((v45 - v46)) < v5) {
                    if (PPC_FABS(v45) < v5 && PPC_FABS(v46) < v5)
                        p_lbl_1_bss_85250->unk_28++;
                    p_lbl_1_bss_85250->unk_2C++;
                }
            }
            v44 += 68;
        }
        v47 = p_lbl_1_bss_85250->unk_28;
        v48 = p_lbl_1_bss_85250->unk_2C / v47 - 1;
        p_lbl_1_bss_85250->unk_2C = v48;
        v49 = v47 * (v48 + 1) + v48 * (v47 + 1);
        p_lbl_1_bss_85250->unk_24 = v49;
        p_lbl_1_bss_85250->unk_20 = (Obj_1_bss_85250_At20 *)
            fn_1_4630(lbl_801A6410, v49 * 24, "cloth.c", 433);
        v2 = 0;
        v4 = (u32)p_lbl_1_bss_85250->unk_18;
        v6_2 = 0;
        while (v2 < p_lbl_1_bss_85250->unk_1C - 1) {
            if (((Obj_1_bss_85250_At18 *)v4)->unk_1 == 1 && ((Obj_1_bss_85250_At18 *)v4)->unk_45 == 1) {
                v50 = ((Obj_1_bss_85250_At18 *)v4)->unk_14;
                if (PPC_FABS((v50 - ((Obj_1_bss_85250_At18 *)v4)->unk_58)) < 0.00009999999747378752) {
                    v51 = v4 + 68;
                    *(u32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24) = v4;
                    *(u32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24 + 4) = v51;
                    v15 = fn_1_1024C4( (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v4), (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v51));
                    v0 = (u32)p_lbl_1_bss_85250->unk_20;
                    v53 = 1.0f;
                    *(f32 *)(v0 + v6_2 * 24 + 8) = v15;
                    v16 = 1.1f;
                    v52 = (u32)p_lbl_1_bss_85250->unk_20;
                    v28 = 0.95f;
                    *(f32 *)(v52 + v6_2 * 24 + 12) = v53;
                    *(f32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24 + 16) = v16;
                    *(f32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24 + 20) = v28;
                    v6_2++;
                }
            }
            v2++;
            v4 += 68;
        }
        v2 = 0;
        v4 = (u32)p_lbl_1_bss_85250->unk_18;
        v3 = 0.00009999999747378752;
        while (v2 < p_lbl_1_bss_85250->unk_1C) {
            v60 = v2 + 1;
            v59 = (u32)p_lbl_1_bss_85250->unk_18 + v2 * 68 + 68;
            for (; v60 < p_lbl_1_bss_85250->unk_1C; v60++, v59 += 68) {
                if (((Obj_1_bss_85250_At18 *)v4)->unk_1 == 1 && ((Obj_1_bss_85250_At18 *)v59)->unk_1 == 1 &&
                    PPC_FABS((((Obj_1_bss_85250_At18 *)v4)->unk_18 - ((Obj_1_bss_85250_At18 *)v59)->unk_18)) < v3) {
                    *(u32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24) = v4;
                    *(u32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24 + 4) = v59;
                    v15 = fn_1_1024C4( (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v4), (const Point1024C4 *)((const Sig_fn_1_1024C4_Point1024C4 *)v59));
                    v0 = (u32)p_lbl_1_bss_85250->unk_20;
                    v62 = 1.0f;
                    *(f32 *)(v0 + v6_2 * 24 + 8) = v15;
                    v16 = 1.1f;
                    v52 = (u32)p_lbl_1_bss_85250->unk_20;
                    v28 = 0.95f;
                    *(f32 *)(v52 + v6_2 * 24 + 12) = v62;
                    *(f32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24 + 16) = v16;
                    *(f32 *)((u32)p_lbl_1_bss_85250->unk_20 + v6_2 * 24 + 20) = v28;
                    v6_2++;
                    break;
                }
            }
            v2++;
            v4 += 68;
        }
    }
}



void fn_1_10240C(u32 arg0, u32 arg1, s32 arg2) {
    u32 t0;
    t0 = fn_1_45D0((u32)lbl_801A6410, arg2, "cloth.c", 561);
    fn_80008BA8(t0, arg0, arg2);
    fn_80008BA8(arg0, arg1, arg2);
    fn_80008BA8(arg1, t0, arg2);
    fn_1_46B4(lbl_801A6410, t0, "cloth.c", 565);
}


f32 fn_1_1024C4(const Point1024C4 *a, const Point1024C4 *b) {
    f32 dz = a->v[2] - b->v[2];
    f32 dy = a->v[1] - b->v[1];
    f32 dx = a->v[0] - b->v[0];
    f32 result = dx * dx;
    result += dy * dy;
    result += dz * dz;
    return result;
}


struct Slot8 {
    struct Obj1024F8 *ptr;
    u32 pad_4;
};

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} W3_1024F8;

typedef struct {
    W3_1024F8 v;
    u8 pad[0x34];
} Dst1024F8;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u16 unk_4[6];
    W3_1024F8 pos;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    W3_1024F8 vel;
    u8 pad_34[0x10];
} Node1024F8;

typedef struct {
    u8 pad_0[0x10];
    f32 x;
    f32 y;
    f32 z;
} NodeF1024F8;


#define ARR ((Node1024F8 *)p->unk_18)
#define N (&ARR[i])
#define B ((u8 *)N)
#define NF ((NodeF1024F8 *)B)

void fn_1_1024F8(void) {
    Obj_1_bss_85250 *p = (Obj_1_bss_85250 *)&lbl_1_bss_85250;
    struct Slot8 *tab;
    struct Obj1024F8 *obj;
    Dst1024F8 *out;
    u32 i;
    u32 j;
    f64 t;

    tab = (struct Slot8 *)p->unk_10->unk_8;
    obj = tab[p->unk_4].ptr;
    if (obj == 0) {
        return;
    }
    out = (Dst1024F8 *)fn_80077B14(obj);
    if (obj->unk_4 & 0x10) {
        for (i = 0; i < p->unk_1C; i++) {
            Node1024F8 *n = (Node1024F8 *)B;
            n->pos = n->vel;
            for (j = 0; j < N->unk_2; j++) {
                out[N->unk_4[j]].v = N->pos;
            }
        }
    }
    for (i = 0; i < p->unk_1C; i++) {
        if (N->unk_1 == 1 && (N->unk_0 & 1) == 0) {
            t = 0.01 * lbl_8006D188((s16)((lbl_801A66A0 + i * i) << 8));
            NF->x += t;
            t = 0.01 * lbl_8006D188((s16)(((lbl_801A66A0 + i * i + i) << 7) + 0x4000));
            NF->y += t;
            t = 0.01 * lbl_8006D188((s16)((lbl_801A66A0 + i * i * i) << 9));
            NF->z += t;
            for (j = 0; j < N->unk_2; j++) {
                out[N->unk_4[j]].v = N->pos;
            }
        }
    }
}


typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u16 unk_4[6];
    fn_1_102750_Vec unk_10;
    fn_1_102750_Vec unk_1C;
    fn_1_102750_Vec unk_28;
    fn_1_102750_Vec unk_34;
    f32 unk_40;
} fn_1_102750_Node;

typedef struct {
    fn_1_102750_Node *unk_0;
    fn_1_102750_Node *unk_4;
    f32 unk_8;
    u8 pad_C[0xC];
} fn_1_102750_Edge;

typedef struct {
    fn_1_102750_Vec unk_0;
    u8 pad_C[0x34];
} fn_1_102750_Vertex;

typedef struct {
    u8 pad_0[0x8];
    struct Sig_fn_80077B14_fn_80077B14_Arg0 **unk_8;
} fn_1_102750_Table;

/* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    fn_1_102750_Table *unk_10;
    u32 unk_14;
    fn_1_102750_Node *unk_18;
    u32 unk_1C;
    fn_1_102750_Edge *unk_20;
    u32 unk_24;
} fn_1_102750_State;


struct Sig_fn_80077B14_fn_80077B14_Arg0;

/* retail .rodata 0x77F8-0x789F ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literal 1.0f (0x7888) */

/* Cloth test mode 1 ("buranburan (dangling) mode" in the mode-name table), run by fn_1_10161C's switch on unk_14:
 * moves the nodes of kind 1 with bit 0 clear by their y velocity, which drops 0.0027 a step, pulls together the
 * two nodes of each edge whose squared length passes unk_8, pushes nodes out to 0.55 from the camera, stores each
 * node's displacement this step in unk_34 and copies the positions into the model's vertices */
void fn_1_102750(void) {
    fn_1_102750_State *st = (fn_1_102750_State *)&lbl_1_bss_85250;
    struct Sig_fn_80077B14_fn_80077B14_Arg0 *model;
    fn_1_102750_Vertex *out;
    fn_1_102750_Camera *cam;
    fn_1_102750_Edge *e;
    u32 i;
    u32 j;
    fn_1_102750_Node *n;

    model = st->unk_10->unk_8[st->unk_4 * 2];
    if (model == NULL) {
        return;
    }
    out = ((fn_1_102750_Vertex *)fn_80077B14( (struct Obj1024F8 *)(struct Sig_fn_80077B14_fn_80077B14_Arg0 *)(model)));
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            n->unk_1C = n->unk_10;
            n->unk_10.y += n->unk_34.y - 0.0013611111376020642;
            if (n->unk_10.y < 0.01f) {
                n->unk_10.y = 0.01f;
            }
            n->unk_34.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, e = st->unk_20; i < st->unk_24; i++, e++) {
        fn_1_102750_Node *a;
        fn_1_102750_Node *b;
        fn_1_102750_Vec delta;
        f32 len;
        fn_1_102750_Vec *dp = &delta;
        f32 y, z, x;
        f32 d;
        a = e->unk_0;
        b = e->unk_4;
        x = a->unk_10.x - b->unk_10.x;
        y = a->unk_10.y - b->unk_10.y;
        z = a->unk_10.z - b->unk_10.z;
        dp->x = x;
        dp->y = y;
        dp->z = z;
        d = x * x;
        d += y * y;
        d += z * z;
        len = d;
        if (len - 0.0001f > e->unk_8) {
            f32 inv, r, s, k, wa, wb;
            inv = lbl_8006D118(len, &len);
            r = lbl_8006D0B4(e->unk_8);
            s = inv * (len - r);
            len = s;
            dp->x *= s;
            dp->y *= s;
            dp->z *= s;
            k = 1.0f / (a->unk_40 + b->unk_40);
            wa = a->unk_40 * k;
            wb = b->unk_40 * k;
            a->unk_10.x -= (f32)(dp->x * wa);
            a->unk_10.y -= (f32)(dp->y * wa);
            a->unk_10.z -= (f32)(dp->z * wa);
            b->unk_10.x += (f32)(dp->x * wb);
            b->unk_10.y += (f32)(dp->y * wb);
            b->unk_10.z += (f32)(dp->z * wb);
        }
    }
    cam = camera_get_state_object();
    for (i = 0, e = st->unk_20; i < st->unk_24; i++, e++) {
        fn_1_102750_Node *a;
        fn_1_102750_Node *b;
        fn_1_102750_Vec v;
        f32 x, y, z, d;
        f32 da, db;
        s32 near;
        a = e->unk_0;
        b = e->unk_4;
        near = 0;
        z = a->unk_10.z - cam->unk_10.z;
        y = a->unk_10.y - cam->unk_10.y;
        x = a->unk_10.x - cam->unk_10.x;
        d = x * x;
        d += y * y;
        d += z * z;
        da = lbl_8006D0B4(d);
        z = b->unk_10.z - cam->unk_10.z;
        /* a compound subtraction here: it gives retail's float registers for this distance */
        y = b->unk_10.y;
        y -= cam->unk_10.y;
        x = b->unk_10.x - cam->unk_10.x;
        d = x * x;
        d += y * y;
        d += z * z;
        db = lbl_8006D0B4(d);
        if (da < 0.55f || db < 0.55f) {
            near = 1;
        }
        if (near) {
            da = 0.55f / da;
            db = 0.55f / db;
            if ((a->unk_0 & 1) == 0 && da > 1.0f) {
                v.x = a->unk_10.x - cam->unk_10.x;
                v.y = a->unk_10.y - cam->unk_10.y;
                v.z = a->unk_10.z - cam->unk_10.z;
                v.x *= da;
                v.y *= da;
                v.z *= da;
                a->unk_10.x = v.x + cam->unk_10.x;
                a->unk_10.y = v.y + cam->unk_10.y;
                a->unk_10.z = v.z + cam->unk_10.z;
            }
            if ((b->unk_0 & 1) == 0 && db > 1.0f) {
                v.x = b->unk_10.x - cam->unk_10.x;
                v.y = b->unk_10.y - cam->unk_10.y;
                v.z = b->unk_10.z - cam->unk_10.z;
                v.x *= db;
                v.y *= db;
                v.z *= db;
                b->unk_10.x = v.x + cam->unk_10.x;
                b->unk_10.y = v.y + cam->unk_10.y;
                b->unk_10.z = v.z + cam->unk_10.z;
            }
        }
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        n->unk_34.x = n->unk_10.x - n->unk_1C.x;
        n->unk_34.y = n->unk_10.y - n->unk_1C.y;
        n->unk_34.z = n->unk_10.z - n->unk_1C.z;
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            for (j = 0; j < n->unk_2; j++) {
                out[n->unk_4[j]].unk_0 = n->unk_10;
            }
        }
    }
}


typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u16 unk_4[6];
    fn_1_102C08_Vec unk_10;
    fn_1_102C08_Vec unk_1C;
    fn_1_102C08_Vec unk_28;
    fn_1_102C08_Vec unk_34;
    f32 unk_40;
} fn_1_102C08_Node;

typedef struct {
    fn_1_102C08_Node *unk_0;
    fn_1_102C08_Node *unk_4;
    f32 unk_8;
    u8 pad_C[0xC];
} fn_1_102C08_Edge;

typedef struct {
    fn_1_102C08_Vec unk_0;
    u8 pad_C[0x34];
} fn_1_102C08_Vertex;

typedef struct {
    u8 pad_0[0x8];
    struct Sig_fn_80077B14_fn_80077B14_Arg0 **unk_8;
} fn_1_102C08_Table;

/* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    fn_1_102C08_Table *unk_10;
    u32 unk_14;
    fn_1_102C08_Node *unk_18;
    u32 unk_1C;
    fn_1_102C08_Edge *unk_20;
    u32 unk_24;
} fn_1_102C08_State;

struct Sig_fn_80077B14_fn_80077B14_Arg0;


/* retail .rodata 0x77F8-0x78B7 ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literals 0.0f (0x784C) and 1.0f (0x7888) and fn_1_102750's constants (0x78A0-0x78B4) */

/* Cloth test mode 2 ("guruguru (spinning) mode (PAD1)" in the mode-name table), run by fn_1_10161C's switch on
 * unk_14: builds a matrix that turns by port 1's axis values (lbl_1_bss_BF0 port 1, values 2 and 3) between the
 * calls with (16.4, 0.75, 0) and (-16.4, -0.75, 0), steps the nodes of kind 1 with bit 0 clear as mode 1 does,
 * places every other node at its unk_28 point through that matrix, applies the edges, stores each node's
 * displacement this step in unk_34 and copies all positions into the model's vertices */
void fn_1_102C08(void) {
    fn_1_102C08_State *st = (fn_1_102C08_State *)&lbl_1_bss_85250;
    struct Sig_fn_80077B14_fn_80077B14_Arg0 *model;
    fn_1_102C08_Vertex *out;
    fn_1_102C08_Edge *e;
    u32 i;
    u32 j;
    fn_1_102C08_Node *n;
    f32 mtx[3][4];

    lbl_8006D758();
    lbl_8006E0B4(16.4f, 0.75f, 0.0f);
    mathutil_mtxA_rotate_y(32768.0f * lbl_1_bss_BF0[10]);
    mathutil_mtxA_rotate_z(32768.0f * lbl_1_bss_BF0[11]);
    lbl_8006E0B4(-16.4f, -0.75f, 0.0f);
    lbl_8006DB74(mtx);
    model = st->unk_10->unk_8[st->unk_4 * 2];
    if (model == NULL) {
        return;
    }
    out = ((fn_1_102C08_Vertex *)fn_80077B14( (struct Obj1024F8 *)(struct Sig_fn_80077B14_fn_80077B14_Arg0 *)(model)));
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            n->unk_1C = n->unk_10;
            n->unk_10.y += n->unk_34.y - 0.0013611111376020642;
            if (n->unk_10.y < 0.01f) {
                n->unk_10.y = 0.01f;
            }
            n->unk_34.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        if (n->unk_1 != 1 || (n->unk_0 & 1) != 0) {
            lbl_8006D758();
            lbl_8006DFC4(mtx);
            lbl_8006E1B0(&n->unk_28, &n->unk_10);
        }
    }
    for (i = 0, e = st->unk_20; i < st->unk_24; i++, e++) {
        fn_1_102C08_Node *a;
        fn_1_102C08_Node *b;
        fn_1_102C08_Vec delta;
        f32 len;
        fn_1_102C08_Vec *dp = &delta;
        f32 y, z, x;
        f32 d;
        a = e->unk_0;
        b = e->unk_4;
        x = a->unk_10.x - b->unk_10.x;
        y = a->unk_10.y - b->unk_10.y;
        z = a->unk_10.z - b->unk_10.z;
        dp->x = x;
        dp->y = y;
        dp->z = z;
        d = x * x;
        d += y * y;
        d += z * z;
        len = d;
        if (len - 0.0001f > e->unk_8) {
            f32 inv, r, s, k, wa, wb;
            inv = lbl_8006D118(len, &len);
            r = lbl_8006D0B4(e->unk_8);
            s = inv * (len - r);
            len = s;
            dp->x *= s;
            dp->y *= s;
            dp->z *= s;
            k = 1.0f / (a->unk_40 + b->unk_40);
            wa = a->unk_40 * k;
            wb = b->unk_40 * k;
            a->unk_10.x -= (f32)(dp->x * wa);
            a->unk_10.y -= (f32)(dp->y * wa);
            a->unk_10.z -= (f32)(dp->z * wa);
            b->unk_10.x += (f32)(dp->x * wb);
            b->unk_10.y += (f32)(dp->y * wb);
            b->unk_10.z += (f32)(dp->z * wb);
        }
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        n->unk_34.x = n->unk_10.x - n->unk_1C.x;
        n->unk_34.y = n->unk_10.y - n->unk_1C.y;
        n->unk_34.z = n->unk_10.z - n->unk_1C.z;
    }
    for (i = 0, n = st->unk_18; i < st->unk_1C; i++, n++) {
        for (j = 0; j < n->unk_2; j++) {
            out[n->unk_4[j]].unk_0 = n->unk_10;
        }
    }
}


