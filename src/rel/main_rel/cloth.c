#include "dol/av_model_archive.h"
#include "game/scene_models.h"
#include "rel/main_rel/objput_api.h"
#include "dol/gxutil.h"
#include "psvec_set_xyz.h"
#include "font.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "types.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "game/pad.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "rel/main_rel/globals.h"
#include "dolphin/gx.h"
#include "fpscr.h"
#include "rel/main_rel/task_manager.h"

typedef Vec3 CasVec;
typedef struct { u8 pad_0[0x4]; u32 unk_4; u8 pad_8[0x18]; u32 unk_20; } CasObj;
typedef struct { CasVec v; u8 pad_C[0x34]; } CasMtx;
typedef Vec3 fn_1_1018BC_Vec;
typedef struct { u8 r, g, b, a; } fn_1_1018BC_Color;
typedef struct { fn_1_1018BC_Vec unk_0; fn_1_1018BC_Color unk_C; } fn_1_1018BC_Vertex;
typedef struct { u8 pad_0[0x10]; fn_1_1018BC_Vec unk_10; } fn_1_1018BC_Camera;
typedef struct { u32 unk_0; char unk_4[0x100]; } fn_1_1018BC_Entry;

/* The cloth test's state (lbl_1_bss_85250..8527C below): the model table, the cloth's nodes (0x44 bytes: flags, kind,
 * the number of model vertices on the node and their indices, position, previous and rest position, step, inverse
 * mass) and its edges */
typedef struct { u8 pad_0[0x8]; CasObj **unk_8; } CasTable;
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u16 unk_4[6];
    CasVec unk_10;
    CasVec unk_1C;
    CasVec unk_28;
    CasVec unk_34;
    f32 unk_40;
} CasNode;
typedef struct { CasNode *unk_0; CasNode *unk_4; f32 unk_8; f32 unk_C; f32 unk_10; f32 unk_14; } CasEdge;

typedef struct Point1024C4 { u8 pad[0x10]; Vec3 pos; } Point1024C4;
struct fn_1_101BC4_Copy12 { u32 a[3]; };
struct Obj1024F8 { u8 pad_0[0x4]; u32 unk_4; u8 pad_8[0x18]; u32 unk_20; };
struct fn_1_101BC4_Sig_fn_80077B14_fn_80077B14_Arg0 { u8 pad_0[4]; u32 unk_4; u8 pad_8[0x18]; u32 unk_20; };
struct Sig_fn_80077B64_fn_80077B64_Arg0 { u8 pad_0[4]; u32 unk_4; };
typedef Vec3 fn_1_102750_Vec;
typedef struct { u8 pad_0[0x10]; fn_1_102750_Vec unk_10; } fn_1_102750_Camera;
typedef Vec3 fn_1_102C08_Vec;

#include "game/pad_state.h"
#include "game/game_main.h"

extern void fn_1_3F8C(char *, void *, void *, s32);
extern void fn_1_41A8(void);
extern void fn_800711A8(void *);
extern void fn_80071718(void *);
extern uintptr_t fn_80077B14(void *);
extern void *fn_80077B64(void *);
extern void fn_1_A8EB0(s32, s32);
extern void fn_1_A8DD4(const char *, ...);
extern void avline_set_zmode(u32);
extern void avline_set_blend(u32, u32, u32, u32);
extern void avline_queue_seg(fn_1_1018BC_Vertex *, fn_1_1018BC_Vertex *);
extern void *camera_get_state_object(void);
extern f32 lbl_8006D188(u32);
extern f32 lbl_8006D118(f32, f32 *);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
fn_1_1018BC_Entry lbl_1_data_3EFB8[1] __attribute__((aligned(8))) = { { 0x23, "m_fut2" } };
u32 lbl_1_data_3F0BC = 1;
char *lbl_1_data_3F110[3] = {
    "\x82\xa4\x82\xcb\x82\xa4\x82\xcb\x83\x82\x81[\x83h(\x82\xbb\x82\xa4\x82\xb3\x82\xc8\x82\xb5)",
    "\x82\xd4\x82\xe7\x82\xf1\x82\xd4\x82\xe7\x82\xf1\x83\x82\x81[\x83h(PAD0)",
    "\x82\xae\x82\xe9\x82\xae\x82\xe9\x83\x82\x81[\x83h(PAD1)",
};

/* Twelve separate globals, as in F-Zero AX. The `= 0` definitions give retail's .bss order; the alignment is retail's
 * section start. */
s32 lbl_1_bss_85250 __attribute__((aligned(16))) = 0;
u32 lbl_1_bss_85254 = 0;
u32 lbl_1_bss_85258 = 0;
void *lbl_1_bss_8525C = 0;
CasTable *lbl_1_bss_85260 = 0;
u32 lbl_1_bss_85264 = 0;
CasNode *lbl_1_bss_85268 = 0;
u32 lbl_1_bss_8526C = 0;
CasEdge *lbl_1_bss_85270 = 0;
u32 lbl_1_bss_85274 = 0;
u32 lbl_1_bss_85278 = 0;
u32 lbl_1_bss_8527C = 0;

void cloth_calc_task(void);
void cloth_disp_task(void);
extern void GXInvalidateTexAll(void);
void cloth_build_mesh(void *arg0);
void cloth_swap_records(uintptr_t arg0, uintptr_t arg1, s32 arg2);
f32 cloth_point_distance_sq(Point1024C4 *a, Point1024C4 *b);
void cloth_update_wave_mode(void);
void cloth_update_dangle_mode(void);
void cloth_update_spin_mode(void);

void cloth_init(TaskManager *arg0, TaskManager *arg1) {
    char buf[0x108];
    u32 *obj;
    u32 d;
    u32 idx;

    lbl_1_bss_85254 = 14;
    lbl_1_bss_85258 = 0;
    lbl_1_bss_8525C = 0;
    lbl_1_bss_85260 = 0;
    sprintf(buf, "test_model/%s/%s.tpl", ((u8 *)lbl_1_data_3EFB8) + 4, ((u8 *)lbl_1_data_3EFB8) + 4);
    lbl_1_bss_8525C = fn_80071484(buf);
    sprintf(buf, "test_model/%s/%s.gma", ((u8 *)lbl_1_data_3EFB8) + lbl_1_bss_85258 * 0x104 + 4, ((u8 *)lbl_1_data_3EFB8) + lbl_1_bss_85258 * 0x104 + 4);
    lbl_1_bss_85260 = (CasTable *)fn_80070F44(buf, (void *)lbl_1_bss_8525C);
    GXInvalidateTexAll();
    fn_1_435C(arg0);
    fn_1_3F8C( "ClothCalc", (void *)(u32 (*)(void))(cloth_calc_task), (void *)(u32)(0), 5);
    fn_1_435C(arg1);
    fn_1_3F8C( "ClothDisp", (void *)(u32 (*)(void))(cloth_disp_task), (void *)(u32)(0), 5);
    lbl_1_bss_85264 = 1;
    d = *(u32 *)(((u8 *)lbl_1_data_3EFB8) + lbl_1_bss_85258 * 0x104);
    idx = (lbl_1_bss_85254 + d) % d;
    lbl_1_bss_85254 = idx;
    obj = *(u32 **)(((u8 *)lbl_1_bss_85260) + 8) ;
    obj = *(u32 **)((u8 *)obj + idx * 8);
    if (obj != 0 && (obj[1] & 0x10)) {
        cloth_build_mesh(obj);
    }
}








/* F-Zero AX's counterpart (main.dol 80109ef0) reads these state words as separate globals too. The pad tests are
 * PAD_BIT, as in cloth_disp_task: retail loads the pad word again after the `^= 1` store. */
void cloth_calc_task(void) {
CasObj *obj;
CasMtx *mtx;
obj = lbl_1_bss_85260->unk_8[lbl_1_bss_85254 * 2];
if (obj == ((void *)0) ) {
return;
}
mtx = (CasMtx *)fn_80077B14(obj);
if (PAD_BIT(lbl_1_bss_D58.pressed.buttons, 4)) {
lbl_1_bss_85250 ^= 1;
}
if (PAD_BIT(lbl_1_bss_D58.pressed.buttons, 3)) {
lbl_1_bss_85264 = ((u32)lbl_1_bss_85264 + 4) % 3;
if (obj->unk_4 & 0x10) {
u32 i;
u32 j;
for (i = 0; i < lbl_1_bss_8526C; i++) {
lbl_1_bss_85268[i].unk_10 = lbl_1_bss_85268[i].unk_28;
for (j = 0; j < lbl_1_bss_85268[i].unk_2; j++) {
mtx[lbl_1_bss_85268[i].unk_4[j]].v = lbl_1_bss_85268[i].unk_10;
}
{ CasVec z = { 0.0f, 0.0f, 0.0f }; lbl_1_bss_85268[i].unk_34 = z; }
}
}
} else if (PAD_BIT(lbl_1_bss_D58.pressed.buttons, 2)) {
lbl_1_bss_85264 = ((u32)lbl_1_bss_85264 + 2) % 3;
if (obj->unk_4 & 0x10) {
u32 i;
u32 j;
for (i = 0; i < lbl_1_bss_8526C; i++) {
lbl_1_bss_85268[i].unk_10 = lbl_1_bss_85268[i].unk_28;
for (j = 0; j < lbl_1_bss_85268[i].unk_2; j++) {
mtx[lbl_1_bss_85268[i].unk_4[j]].v = lbl_1_bss_85268[i].unk_10;
}
{ CasVec z = { 0.0f, 0.0f, 0.0f }; lbl_1_bss_85268[i].unk_34 = z; }
}
}
}
if (obj->unk_4 & 0x10) {
switch (lbl_1_bss_85264) {
case 0:
default:
cloth_update_wave_mode();
break;
case 1:
cloth_update_dangle_mode();
break;
case 2:
cloth_update_spin_mode();
break;
}
}
}

void cloth_disp_task(void) {
    fn_1_1018BC_Camera *cam;
    CasTable *table;
    CasObj *model;
    fn_1_1018BC_Vertex v[2];
    u32 i;

    cam = camera_get_state_object();
    table = lbl_1_bss_85260;
    if (table == NULL) {
        return;
    }
    if (PAD_BIT(lbl_1_bss_D58.pressed.buttons, 0) || PAD_BIT(lbl_1_bss_D58.pressed.buttons, 1)) {
        return;
    }
    model = table->unk_8[lbl_1_bss_85254 * 2];
    if (model == NULL) {
        return;
    }
    fn_80077B14( (CasObj *)(CasObj *)(model));
    fn_1_49410();
    fn_1_496FC(20.0f, 50.0f);
    fn_1_4AE0C("%s", lbl_1_data_3F110[lbl_1_bss_85264]);
    fn_1_A8EB0(3, 3);
    fn_1_A8DD4("Cloth Test [%s] %d\n", lbl_1_data_3EFB8[lbl_1_bss_85258].unk_4, lbl_1_bss_85254);
    lbl_8006DCA4();
    lbl_8006E0A4(&cam->unk_10);
    lbl_8006E14C(0.5f);
    fn_80072558();
    fn_1_556B8(lbl_1_bss_38454->entries[4].model);
    lbl_8006DCA4();
    fn_80072558();
    fn_1_556B8(model);
    if (!(model->unk_4 & 0x10)) {
        return;
    }
    if (lbl_1_bss_85250 == 0) {
        return;
    }
    avline_set_zmode(0xC);
    avline_set_blend(1, 1, 1, 0);
    lbl_8006DCA4();
    lbl_8006E14C(0.9999f);
    fn_80072558();
    for (i = 0; i < lbl_1_bss_85274; i++) {
        v[0].unk_0 = lbl_1_bss_85270[i].unk_0->unk_10;
        if (lbl_1_bss_85270[i].unk_0->unk_0 & 1) {
            { static const fn_1_1018BC_Color c = { 0xFF, 0x00, 0x00, 0xFF }; v[0].unk_C = c; }
        } else {
            { static const fn_1_1018BC_Color c = { 0x00, 0xFF, 0x00, 0xFF }; v[0].unk_C = c; }
        }
        v[1].unk_0 = lbl_1_bss_85270[i].unk_4->unk_10;
        if (lbl_1_bss_85270[i].unk_4->unk_0 & 1) {
            { static const fn_1_1018BC_Color c = { 0xFF, 0x00, 0x00, 0xFF }; v[1].unk_C = c; }
        } else {
            { static const fn_1_1018BC_Color c = { 0x00, 0xFF, 0x00, 0xFF }; v[1].unk_C = c; }
        }
        avline_queue_seg(&v[0], &v[1]);
    }
}



void cloth_free(TaskManager *arg0, TaskManager *arg1, u32 arg2, u32 arg3) {
    uintptr_t v0;
    uintptr_t v1;
    uintptr_t v2;
    uintptr_t v6;
    fn_1_435C(arg0);
    fn_1_41A8();
    fn_1_435C(arg1);
    fn_1_41A8();
    v0 = (uintptr_t)lbl_1_bss_8525C;
    if (v0 != 0) {
    fn_80071718((void *)v0);
    lbl_1_bss_8525C = 0;
    }
    v1 = (uintptr_t)lbl_1_bss_85260;
    if (v1 != 0) {
    fn_800711A8((void *)v1);
    lbl_1_bss_85260 = 0;
    }
    v2 = (uintptr_t)lbl_1_bss_85268;
    if (v2 != 0) {
    fn_1_46B4(__OSCurrHeap, (void *)v2, "cloth.c", 257);
    lbl_1_bss_85268 = 0;
    }
    v6 = (uintptr_t)lbl_1_bss_85270;
    if (v6 != 0) {
    fn_1_46B4(__OSCurrHeap, (void *)v6, "cloth.c", 258);
    lbl_1_bss_85270 = 0;
    }
}








/* Preserve the ordered accesses of the chained vector copies. */
static inline void fn_1_101BC4_copy12(struct fn_1_101BC4_Copy12 *dst, const struct fn_1_101BC4_Copy12 *src) {
    *dst = *src;
}

/* squared distance between two points */
static inline f32 cloth_distance_sq(const Vec3 *a, const Vec3 *b) {
    return mathutil_sum_of_sq_3(a->x - b->x, a->y - b->y, a->z - b->z);
}

/* delta = a - b; returns its squared length */
static inline f32 cloth_link_delta(const Vec3 *a, const Vec3 *b, Vec3 *delta) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    vec_set_xyz(delta, x, y, z);
    return mathutil_sum_of_sq_3(x, y, z);
}

struct fn_1_101BC4_Vtx { u8 pad_0[0x35]; u8 unk_35; };

void cloth_build_mesh(void *arg0) {
    uintptr_t v0;
    uintptr_t v4;
    uintptr_t v2;
    f64 v3;
    f64 v5;
    uintptr_t v6;
    u32 *count;
    uintptr_t v1;
    u32 v6_2;
    uintptr_t v7;
    uintptr_t v8;
    u32 v11;
    intptr_t v14;
    uintptr_t v12;
    uintptr_t v13;
    uintptr_t v10;
    f32 v15;
    f32 v16;
    uintptr_t v17;
    u32 v20;
    uintptr_t v26;
    u32 v27;
    f32 v28;
    f64 v29;
    uintptr_t v33;
    uintptr_t v35;
    uintptr_t v37;
    uintptr_t v39;
    f64 v40;
    u32 v41;
    uintptr_t v44;
    f32 v46;
    f32 v45;
    u32 v47;
    u32 v48;
    u32 v49;
    f32 v50;
    uintptr_t v51;
    uintptr_t v52;
    f32 v53;
    uintptr_t v59;
    uintptr_t v60;
    f32 v62;
    if (arg0 != 0) {
        v7 = (uintptr_t)lbl_1_bss_85268;
        if (v7 != 0) {
            fn_1_46B4(__OSCurrHeap, (void *)v7, "cloth.c", 281);
            lbl_1_bss_85268 = 0;
        }
        v8 = (uintptr_t)lbl_1_bss_85270;
        if (v8 != 0) {
            fn_1_46B4(__OSCurrHeap, (void *)v8, "cloth.c", 282);
            lbl_1_bss_85270 = 0;
        }
        count = fn_80077B64((struct Sig_fn_80077B64_fn_80077B64_Arg0 *)arg0);
        v2 = fn_80077B14( (struct Obj1024F8 *)((struct fn_1_101BC4_Sig_fn_80077B14_fn_80077B14_Arg0 *)arg0));
        lbl_1_bss_85268 = (CasNode *)
            fn_1_4630(__OSCurrHeap, *count * 68, "cloth.c", 287);
        v3 = 1e-07;
        v4 = 0;
        lbl_1_bss_8526C = 0;
        while (v4 < *count) {
            v10 = (uintptr_t)lbl_1_bss_85268;
            v0 = lbl_1_bss_8526C;
            v14 = -1;
            v13 = v10;
            for (v12 = 0; v12 < v0; v12++, v13 += 68) {
                if (mathutil_vec_distance_sq((Vec3 *)(v13 + 16), (Vec3 *)v2) < v3) {
                    v14 = v12;
                    break;
                }
            }
            if ((v14 + 0x10000U) != 65535) {
                v17 = v10 + v14 * 68;
                v0 = ((CasNode *)v17)->unk_2 << 1;
                *(u16 *)(v17 + v0 + 4) = v4;
                ((CasNode *)((u8 *)lbl_1_bss_85268 + v14 * 68))->unk_2++;
            } else {
                v20 = v0 * 68;
                v6 = v10 + v20;
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 40), (struct fn_1_101BC4_Copy12 *)v2);
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 28), (struct fn_1_101BC4_Copy12 *)(v6 + 40));
                fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 16), (struct fn_1_101BC4_Copy12 *)(v6 + 28));
                { struct fn_1_101BC4_Copy12 z = { 0, 0, 0 }; fn_1_101BC4_copy12((struct fn_1_101BC4_Copy12 *)(v6 + 52), &z); }
                ((CasNode *)v6)->unk_0 = ((struct fn_1_101BC4_Vtx *)v2)->unk_35;
                ((CasNode *)v6)->unk_2 = 1;
                fn_80008BEC((void *)(v6 + 4), 255, 10);
                ((CasNode *)v6)->unk_4[0] = v4;
                ((CasNode *)v6)->unk_40 = -1.0f;
                lbl_1_bss_8526C++;
            }
            v4++;
            v2 += 64;
        }
        v26 = (uintptr_t)lbl_1_bss_85268;
        v27 = 0;
        while (v27 < lbl_1_bss_8526C) {
            if ((((CasNode *)v26)->unk_0 & 1) != 0) {
                ((CasNode *)v26)->unk_0 = 1;
                v28 = 0.0f;
                ((CasNode *)v26)->unk_1 = 0;
                ((CasNode *)v26)->unk_40 = v28;
            } else if (((CasNode *)v26)->unk_10.x > 16.95f) {
                v29 = 1.95;
                ((CasNode *)v26)->unk_1 = 1;
                v5 = ((CasNode *)v26)->unk_10.z;
                if (v5 > v29 || v5 < -1.95) {
                    v28 = 0.0f;
                    ((CasNode *)v26)->unk_0 = 1;
                    ((CasNode *)v26)->unk_40 = v28;
                }
                if (((CasNode *)v26)->unk_10.y > 1.5f) {
                    v5 = PPC_FABS(((CasNode *)v26)->unk_10.z);
                    if (v5 > 0.5 && v5 < 0.6) {
                        v28 = 0.0f;
                        ((CasNode *)v26)->unk_0 = 1;
                        ((CasNode *)v26)->unk_40 = v28;
                    }
                }
            } else if (((CasNode *)v26)->unk_10.y > 1.5f) {
                ((CasNode *)v26)->unk_1 = 2;
            } else if (((CasNode *)v26)->unk_10.z > 0.0f) {
                ((CasNode *)v26)->unk_1 = 3;
            } else {
                ((CasNode *)v26)->unk_1 = 4;
            }
            v27++;
            v26 += 68;
        }
        v2 = 0;
        v33 = (uintptr_t)lbl_1_bss_85268;
        while (v2 < lbl_1_bss_8526C) {
            v12 = v2 + 1;
            v1 = (uintptr_t)lbl_1_bss_85268 + v2 * 68 + 68;
            while (v12 < lbl_1_bss_8526C) {
                if (((CasNode *)v33)->unk_1 > ((CasNode *)v1)->unk_1)
                    cloth_swap_records(v33, v1, 68);
                v12++;
                v1 += 68;
            }
            v2++;
            v33 += 68;
        }
        v2 = 0;
        v1 = (uintptr_t)lbl_1_bss_85268;
        while (v2 < lbl_1_bss_8526C) {
            v35 = (uintptr_t)lbl_1_bss_85268 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < lbl_1_bss_8526C) {
                if (((CasNode *)v1)->unk_1 == ((CasNode *)v35)->unk_1 &&
                    ((CasNode *)v1)->unk_10.y > ((CasNode *)v35)->unk_10.y)
                    cloth_swap_records(v1, v35, 68);
                v6++;
                v35 += 68;
            }
            v2++;
            v1 += 68;
        }
        v2 = 0;
        v1 = (uintptr_t)lbl_1_bss_85268;
        v3 = 0.00009999999747378752;
        while (v2 < lbl_1_bss_8526C) {
            v37 = (uintptr_t)lbl_1_bss_85268 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < lbl_1_bss_8526C) {
                if (((CasNode *)v1)->unk_1 == ((CasNode *)v37)->unk_1 &&
                    PPC_FABS((((CasNode *)v1)->unk_10.y - ((CasNode *)v37)->unk_10.y)) < v3 &&
                    ((CasNode *)v1)->unk_10.z > ((CasNode *)v37)->unk_10.z)
                    cloth_swap_records(v1, v37, 68);
                v6++;
                v37 += 68;
            }
            v2++;
            v1 += 68;
        }
        v2 = 0;
        v1 = (uintptr_t)lbl_1_bss_85268;
        while (v2 < lbl_1_bss_8526C) {
            v39 = (uintptr_t)lbl_1_bss_85268 + v2 * 68 + 68;
            v6 = v2 + 1;
            while (v6 < lbl_1_bss_8526C) {
                if (((CasNode *)v1)->unk_1 == ((CasNode *)v39)->unk_1) {
                    v40 = 0.00009999999747378752;
                    if (PPC_FABS((((CasNode *)v1)->unk_10.y - ((CasNode *)v39)->unk_10.y)) < v40 &&
                        PPC_FABS((((CasNode *)v1)->unk_10.z - ((CasNode *)v39)->unk_10.z)) < v40 &&
                        ((CasNode *)v1)->unk_10.x > ((CasNode *)v39)->unk_10.x)
                        cloth_swap_records(v1, v39, 68);
                }
                v6++;
                v39 += 68;
            }
            v2++;
            v1 += 68;
        }
        v41 = lbl_1_bss_8526C;
        lbl_1_bss_85278 = 0;
        v44 = (uintptr_t)lbl_1_bss_85268;
        lbl_1_bss_8527C = 0;
        for (v11 = 0; v11 < v41 - 1; v11++) {
            if (((CasNode *)v44)->unk_1 == 1 && ((CasNode *)v44)[1].unk_1 == 1) {
                v45 = ((CasNode *)v44)->unk_10.y;
                v46 = ((CasNode *)v44)[1].unk_10.y;
                v5 = 0.00009999999747378752;
                if (PPC_FABS((v45 - v46)) < v5) {
                    if (PPC_FABS(v45) < v5 && PPC_FABS(v46) < v5)
                        lbl_1_bss_85278++;
                    lbl_1_bss_8527C++;
                }
            }
            v44 += 68;
        }
        v47 = lbl_1_bss_85278;
        v48 = lbl_1_bss_8527C / v47 - 1;
        lbl_1_bss_8527C = v48;
        v49 = v47 * (v48 + 1) + v48 * (v47 + 1);
        lbl_1_bss_85274 = v49;
        lbl_1_bss_85270 = (CasEdge *)
            fn_1_4630(__OSCurrHeap, v49 * 24, "cloth.c", 433);
        v2 = 0;
        v4 = (uintptr_t)lbl_1_bss_85268;
        v6_2 = 0;
        while (v2 < lbl_1_bss_8526C - 1) {
            if (((CasNode *)v4)->unk_1 == 1 && ((CasNode *)v4)[1].unk_1 == 1) {
                v50 = ((CasNode *)v4)->unk_10.y;
                if (PPC_FABS((v50 - ((CasNode *)v4)[1].unk_10.y)) < 0.00009999999747378752) {
                    v51 = v4 + 68;
                    *(u32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24) = v4;
                    *(u32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24 + 4) = v51;
                    v15 = cloth_point_distance_sq( (Point1024C4 *)v4, (Point1024C4 *)v51);
                    v0 = (uintptr_t)lbl_1_bss_85270;
                    v53 = 1.0f;
                    *(f32 *)(v0 + v6_2 * 24 + 8) = v15;
                    v16 = 1.1f;
                    v52 = (uintptr_t)lbl_1_bss_85270;
                    v28 = 0.95f;
                    *(f32 *)(v52 + v6_2 * 24 + 12) = v53;
                    *(f32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24 + 16) = v16;
                    *(f32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24 + 20) = v28;
                    v6_2++;
                }
            }
            v2++;
            v4 += 68;
        }
        v2 = 0;
        v4 = (uintptr_t)lbl_1_bss_85268;
        v3 = 0.00009999999747378752;
        while (v2 < lbl_1_bss_8526C) {
            v60 = v2 + 1;
            v59 = (uintptr_t)lbl_1_bss_85268 + v2 * 68 + 68;
            for (; v60 < lbl_1_bss_8526C; v60++, v59 += 68) {
                if (((CasNode *)v4)->unk_1 == 1 && ((CasNode *)v59)->unk_1 == 1 &&
                    PPC_FABS((((CasNode *)v4)->unk_10.z - ((CasNode *)v59)->unk_10.z)) < v3) {
                    *(u32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24) = v4;
                    *(u32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24 + 4) = v59;
                    v15 = cloth_point_distance_sq( (Point1024C4 *)v4, (Point1024C4 *)v59);
                    v0 = (uintptr_t)lbl_1_bss_85270;
                    v62 = 1.0f;
                    *(f32 *)(v0 + v6_2 * 24 + 8) = v15;
                    v16 = 1.1f;
                    v52 = (uintptr_t)lbl_1_bss_85270;
                    v28 = 0.95f;
                    *(f32 *)(v52 + v6_2 * 24 + 12) = v62;
                    *(f32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24 + 16) = v16;
                    *(f32 *)((uintptr_t)lbl_1_bss_85270 + v6_2 * 24 + 20) = v28;
                    v6_2++;
                    break;
                }
            }
            v2++;
            v4 += 68;
        }
    }
}



void cloth_swap_records(uintptr_t arg0, uintptr_t arg1, s32 arg2) {
    uintptr_t t0;
    t0 = (uintptr_t)fn_1_45D0(__OSCurrHeap, arg2, "cloth.c", 561);
    fn_80008BA8((void *)t0, (const void *)arg0, arg2);
    fn_80008BA8((void *)arg0, (const void *)arg1, arg2);
    fn_80008BA8((void *)arg1, (const void *)t0, arg2);
    fn_1_46B4(__OSCurrHeap, (void *)t0, "cloth.c", 565);
}


f32 cloth_point_distance_sq(Point1024C4 *a, Point1024C4 *b) {
    return cloth_distance_sq(&a->pos, &b->pos);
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


#define ARR ((Node1024F8 *)lbl_1_bss_85268)
#define N (&ARR[i])
#define B ((u8 *)N)
#define NF ((NodeF1024F8 *)B)

void cloth_update_wave_mode(void) {
    struct Slot8 *tab;
    struct Obj1024F8 *obj;
    Dst1024F8 *out;
    u32 i;
    u32 j;
    f64 t;

    tab = (struct Slot8 *)lbl_1_bss_85260->unk_8;
    obj = tab[lbl_1_bss_85254].ptr;
    if (obj == 0) {
        return;
    }
    out = (Dst1024F8 *)fn_80077B14(obj);
    if (obj->unk_4 & 0x10) {
        for (i = 0; i < lbl_1_bss_8526C; i++) {
            Node1024F8 *n = (Node1024F8 *)B;
            n->pos = n->vel;
            for (j = 0; j < N->unk_2; j++) {
                out[N->unk_4[j]].v = N->pos;
            }
        }
    }
    for (i = 0; i < lbl_1_bss_8526C; i++) {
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
    fn_1_102750_Vec unk_0;
    u8 pad_C[0x34];
} fn_1_102750_Vertex;


/* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */


struct Sig_fn_80077B14_fn_80077B14_Arg0;

/* retail .rodata 0x77F8-0x789F ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literal 1.0f (0x7888) */

/* Cloth test mode 1 ("buranburan (dangling) mode" in the mode-name table), run by cloth_calc_task's switch on unk_14:
 * moves the nodes of kind 1 with bit 0 clear by their y velocity, which drops 0.0027 a step, pulls together the
 * two nodes of each edge whose squared length passes unk_8, pushes nodes out to 0.55 from the camera, stores each
 * node's displacement this step in unk_34 and copies the positions into the model's vertices */
void cloth_update_dangle_mode(void) {
    CasObj *model;
    fn_1_102750_Vertex *out;
    fn_1_102750_Camera *cam;
    CasEdge *e;
    u32 i;
    u32 j;
    CasNode *n;

    model = lbl_1_bss_85260->unk_8[lbl_1_bss_85254 * 2];
    if (model == NULL) {
        return;
    }
    out = ((fn_1_102750_Vertex *)fn_80077B14( (struct Obj1024F8 *)(struct Sig_fn_80077B14_fn_80077B14_Arg0 *)(model)));
    for (i = 0, n = lbl_1_bss_85268; i < lbl_1_bss_8526C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            n->unk_1C = n->unk_10;
            n->unk_10.y += n->unk_34.y - 0.0013611111376020642;
            if (n->unk_10.y < 0.01f) {
                n->unk_10.y = 0.01f;
            }
            n->unk_34.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, e = lbl_1_bss_85270; i < lbl_1_bss_85274; i++, e++) {
        CasNode *a;
        CasNode *b;
        Vec3 delta;
        f32 len;
        a = e->unk_0;
        b = e->unk_4;
        len = cloth_link_delta(&a->unk_10, &b->unk_10, &delta);
        if (len - 0.0001f > e->unk_8) {
            f32 inv, r, s, k, wa, wb;
            inv = lbl_8006D118(len, &len);
            r = lbl_8006D0B4(e->unk_8);
            s = inv * (len - r);
            len = s;
            delta.x *= s;
            delta.y *= s;
            delta.z *= s;
            k = 1.0f / (a->unk_40 + b->unk_40);
            wa = a->unk_40 * k;
            wb = b->unk_40 * k;
            a->unk_10.x -= delta.x * wa;
            a->unk_10.y -= delta.y * wa;
            a->unk_10.z -= delta.z * wa;
            b->unk_10.x += delta.x * wb;
            b->unk_10.y += delta.y * wb;
            b->unk_10.z += delta.z * wb;
        }
    }
    cam = camera_get_state_object();
    for (i = 0, e = lbl_1_bss_85270; i < lbl_1_bss_85274; i++, e++) {
        CasNode *a;
        CasNode *b;
        fn_1_102750_Vec v;
        f32 da, db;
        s32 near;
        a = e->unk_0;
        b = e->unk_4;
        near = 0;
        da = lbl_8006D0B4(cloth_distance_sq(&a->unk_10, &cam->unk_10));
        db = lbl_8006D0B4(cloth_distance_sq(&b->unk_10, &cam->unk_10));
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
    for (i = 0, n = lbl_1_bss_85268; i < lbl_1_bss_8526C; i++, n++) {
        n->unk_34.x = n->unk_10.x - n->unk_1C.x;
        n->unk_34.y = n->unk_10.y - n->unk_1C.y;
        n->unk_34.z = n->unk_10.z - n->unk_1C.z;
    }
    for (i = 0, n = lbl_1_bss_85268; i < lbl_1_bss_8526C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            for (j = 0; j < n->unk_2; j++) {
                out[n->unk_4[j]].unk_0 = n->unk_10;
            }
        }
    }
}




typedef struct {
    fn_1_102C08_Vec unk_0;
    u8 pad_C[0x34];
} fn_1_102C08_Vertex;


/* lbl_1_bss_85250 seen from here: node records of 0x44 bytes at unk_18, edges of 0x18 bytes at unk_20 */

struct Sig_fn_80077B14_fn_80077B14_Arg0;


/* retail .rodata 0x77F8-0x78B7 ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literals 0.0f (0x784C) and 1.0f (0x7888) and cloth_update_dangle_mode's constants (0x78A0-0x78B4) */

/* Cloth test mode 2 ("guruguru (spinning) mode (PAD1)" in the mode-name table), run by cloth_calc_task's switch on
 * unk_14: builds a matrix that turns by port 1's C-stick (lbl_1_bss_BF0[1].substickX and substickY) between the
 * calls with (16.4, 0.75, 0) and (-16.4, -0.75, 0), steps the nodes of kind 1 with bit 0 clear as mode 1 does,
 * places every other node at its unk_28 point through that matrix, applies the edges, stores each node's
 * displacement this step in unk_34 and copies all positions into the model's vertices */
void cloth_update_spin_mode(void) {
    CasObj *model;
    fn_1_102C08_Vertex *out;
    CasEdge *e;
    u32 i;
    u32 j;
    CasNode *n;
    f32 mtx[3][4];

    lbl_8006D758();
    lbl_8006E0B4(16.4f, 0.75f, 0.0f);
    mathutil_mtxA_rotate_y(32768.0f * lbl_1_bss_BF0[1].substickX);
    mathutil_mtxA_rotate_z(32768.0f * lbl_1_bss_BF0[1].substickY);
    lbl_8006E0B4(-16.4f, -0.75f, 0.0f);
    lbl_8006DB74(mtx);
    model = lbl_1_bss_85260->unk_8[lbl_1_bss_85254 * 2];
    if (model == NULL) {
        return;
    }
    out = ((fn_1_102C08_Vertex *)fn_80077B14( (struct Obj1024F8 *)(struct Sig_fn_80077B14_fn_80077B14_Arg0 *)(model)));
    for (i = 0, n = lbl_1_bss_85268; i < lbl_1_bss_8526C; i++, n++) {
        if (n->unk_1 == 1 && (n->unk_0 & 1) == 0) {
            n->unk_1C = n->unk_10;
            n->unk_10.y += n->unk_34.y - 0.0013611111376020642;
            if (n->unk_10.y < 0.01f) {
                n->unk_10.y = 0.01f;
            }
            n->unk_34.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, n = lbl_1_bss_85268; i < lbl_1_bss_8526C; i++, n++) {
        if (n->unk_1 != 1 || (n->unk_0 & 1) != 0) {
            lbl_8006D758();
            lbl_8006DFC4(mtx);
            lbl_8006E1B0(&n->unk_28, &n->unk_10);
        }
    }
    for (i = 0, e = lbl_1_bss_85270; i < lbl_1_bss_85274; i++, e++) {
        CasNode *a;
        CasNode *b;
        Vec3 delta;
        f32 len;
        a = e->unk_0;
        b = e->unk_4;
        len = cloth_link_delta(&a->unk_10, &b->unk_10, &delta);
        if (len - 0.0001f > e->unk_8) {
            f32 inv, r, s, k, wa, wb;
            inv = lbl_8006D118(len, &len);
            r = lbl_8006D0B4(e->unk_8);
            s = inv * (len - r);
            len = s;
            delta.x *= s;
            delta.y *= s;
            delta.z *= s;
            k = 1.0f / (a->unk_40 + b->unk_40);
            wa = a->unk_40 * k;
            wb = b->unk_40 * k;
            a->unk_10.x -= delta.x * wa;
            a->unk_10.y -= delta.y * wa;
            a->unk_10.z -= delta.z * wa;
            b->unk_10.x += delta.x * wb;
            b->unk_10.y += delta.y * wb;
            b->unk_10.z += delta.z * wb;
        }
    }
    for (i = 0, n = lbl_1_bss_85268; i < lbl_1_bss_8526C; i++, n++) {
        n->unk_34.x = n->unk_10.x - n->unk_1C.x;
        n->unk_34.y = n->unk_10.y - n->unk_1C.y;
        n->unk_34.z = n->unk_10.z - n->unk_1C.z;
    }
    for (i = 0, n = lbl_1_bss_85268; i < lbl_1_bss_8526C; i++, n++) {
        for (j = 0; j < n->unk_2; j++) {
            out[n->unk_4[j]].unk_0 = n->unk_10;
        }
    }
}


