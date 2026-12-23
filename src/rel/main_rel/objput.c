#include "dol/av_model_archive.h"
#include "types.h"
#include "rel/main_rel/load_api.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"

/* Object put: queues model draws into the depth ordering table (ord_tbl.c) together with the render
 * state and light matrices that were current when they were queued. */

typedef struct {
    f32 x, y, z;
} ObjPutVec;

typedef f32 ObjPutMtx[3][4];

/* The game's shared work block; only the fields this TU uses are named. */





typedef struct {
    u8 r, g, b, a;
} ObjPutColor;

/* Render state applied to every queued draw (0x28 bytes). */
typedef struct {
    ObjPutColor color;
    ObjPutColor color2;
    f32 scale;
    s8 zCompareEnable; /* z mode (fn_80074918, called with 1, 3, 1 = enable, LEQUAL, update) */
    u8 zCompareFunc;
    s8 zUpdateEnable;
    u8 unk_F;
    u8 dstAlphaEnable;
    u8 dstAlpha;
    u8 fogEnable;
    u8 fogType;
    ObjPutColor fogColor;
    f32 fogStart;
    f32 fogEnd;
    uintptr_t unk_20;
    uintptr_t unk_24;
} ObjPutState;

/* The object being drawn: a sphere tested against the frustum. */
typedef struct {
    u8 unk_0[8];
    ObjPutVec pos;
    f32 radius;
    u8 unk_18[2];
    u16 unk_1A;
    u16 unk_1C;
} ObjPutObject;

/* A queued draw: an ord_tbl node followed by the state captured when it was queued. */
typedef struct ObjPutNode {
    struct ObjPutNode *next;
    void (*drawFunc)(struct ObjPutNode *);
    ObjPutObject *obj;
    ObjPutMtx mtx;
    u16 unk_3C;
    ObjPutState state;
    ObjPutMtx *lights[4];
} ObjPutNode;

typedef void (*ObjPutCallback)(ObjPutObject *obj, void *arg0, void *arg1);

/* A queued draw that calls back into the caller. */
typedef struct {
    ObjPutNode node;
    void *arg0;
    void *arg1;
    ObjPutCallback callback;
} ObjPutCallbackNode;

typedef struct {
    u32 lightMask;
    u8 unk_4[0xC];
} ObjPutLights;

#include "game/scene_work.h"
extern void fn_800777D4(void);
extern void fn_80072808(void);
extern void fn_800749B0(s32 index, void *mtx);
extern void fn_800780A4(ObjPutObject *obj);
extern void *ord_tbl_get_entry_for_pos(ObjPutVec *pos);
extern void *ord_tbl_get_entry(s32 index);
extern void *ord_tbl_alloc_node(s32 size);
extern void ord_tbl_insert_node(void *entry, void *node);
extern u16 light_get_cur_set(void);
extern void light_apply_set(u16 value);
extern s32 test_scaled_sphere_in_frustum(ObjPutVec *center, f32 radius, f32 scale);
extern void fn_80077E7C(ObjPutObject *obj);
extern void fn_80077F8C(ObjPutObject *obj);
extern void fn_800781B8(ObjPutObject *obj);
extern void fn_80074CF4(f32 r, f32 g, f32 b);
extern void fn_80074B40(ObjPutColor *color);
extern void fn_80074C74(ObjPutColor *color);
extern void fn_80077B04(f32 value);
extern void fn_80077BBC(s32 value);
extern void GXSetDstAlpha(u8 enable, u8 alpha); /* GXSetDstAlpha */
extern void (*fn_80074A7C(void (*)(void)))(void);
#ifdef __MWERKS__
extern uintptr_t fn_80077BAC(uintptr_t callback);
#else
struct AvDrawCall;
extern s32 (*fn_80077BAC(s32 (*callback)(struct AvDrawCall *)))(struct AvDrawCall *);
#define fn_80077BAC(cb) ((uintptr_t)(fn_80077BAC)((s32 (*)(struct AvDrawCall *))(cb)))
#endif
#ifdef __MWERKS__
extern void fn_80071ED4(u8 type, f32 start, f32 end); /* fog parameters (avdisp) */
#else
extern void fn_80071ED4(f32 start, f32 end, s32 type); /* fog parameters (avdisp) */
#define fn_80071ED4(type, start, end) (fn_80071ED4)((start), (end), (s32)(type))
#endif
extern void fn_80072014(ObjPutColor color);

void fn_1_55210(ObjPutObject *obj);
void fn_1_556B8(ObjPutObject *obj);
void fn_1_557C4(ObjPutObject *obj);
void fn_1_55924(ObjPutObject *obj, s32 index);
void fn_1_55C48(ObjPutNode *node);
void fn_1_55D6C(ObjPutCallbackNode *node);
void fn_1_55EA0(ObjPutNode *node);
void fn_1_563E4(ObjPutState *state);
void fn_1_56470(ObjPutState *state);
void fn_1_56530(void);
void fn_1_56554(void);
u8 *fn_1_565E8(void);
void fn_1_565F4(void);
void fn_1_565F8(void);
void *fn_1_56664(u32 size);
void fn_1_566A0(void *ptr);
void fn_1_566EC(int enable, u8 alpha);

OSHeapHandle lbl_1_bss_6C798;
u32 lbl_1_bss_6C79C;
f32 lbl_1_bss_6C7A0;
ObjPutState lbl_1_bss_6C7A4;
ObjPutLights lbl_1_bss_6C7CC;
u8 lbl_1_bss_6C7DC[100];

static inline void init_state(ObjPutState *state) {
    memset(state, 0, sizeof(ObjPutState));
    state->color.r = 255;
    state->color.g = 255;
    state->color.b = 255;
    state->color.a = 255;
    state->color2.r = 0;
    state->color2.g = 0;
    state->color2.b = 0;
    state->color2.a = 0;
    state->scale = 1.0f;
    state->zCompareEnable = 1;
    state->zCompareFunc = 3;
    state->zUpdateEnable = 1;
    state->unk_F = 0;
    state->dstAlphaEnable = 0;
    state->dstAlpha = 0;
}

/* Initialises the module (called by _prolog). */
void fn_1_55118(void) {
    lbl_1_bss_6C798 = __OSCurrHeap;
    fn_800777D4();
    fn_1_565F8();
    fn_80072808();
    fn_80070DE0(fn_1_56664);
    fn_80070DF0(fn_1_566A0);
    lbl_1_bss_6C79C = 0x60;
    lbl_1_bss_6C7A0 = 1.0f;
    init_state(&lbl_1_bss_6C7A4);
    fn_1_566EC(0, 0);
    fn_800749B0(0, 0);
    lbl_1_bss_6C7CC.lightMask = 0;
}

void fn_1_55210(ObjPutObject *obj) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    if (1.0f == lbl_1_bss_6C7A4.scale) {
        if (obj->unk_1C == 0) {
            fn_1_556B8(obj);
            return;
        }
        if (obj->unk_1A != 0) {
            fn_1_563E4(&lbl_1_bss_6C7A4);
            fn_800780A4(obj);
        }
        entry = ord_tbl_get_entry_for_pos(&obj->pos);
        node = ord_tbl_alloc_node(sizeof(ObjPutNode));
        if (node != NULL) {
            node->drawFunc = fn_1_55EA0;
            node->obj = obj;
            ok = 1;
            lbl_8006DB74(node->mtx);
            node->unk_3C = light_get_cur_set();
            node->state = lbl_1_bss_6C7A4;
            for (i = 0; i < 4; i++) {
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31) != 0) {
                    node->lights[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                    if (node->lights[i] != NULL) {
                        lbl_8006DD14(&lbl_801A66CC->lights[i], node->lights[i]);
                    } else {
                        ok = 0;
                    }
                } else {
                    node->lights[i] = NULL;
                }
            }
            if (ok != 0) {
                ord_tbl_insert_node(entry, node);
            }
        }
        fn_1_56530();
    } else {
        fn_1_557C4(obj);
    }
}

void fn_1_553C4(ObjPutObject *obj, s32 index) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    if (1.0f == lbl_1_bss_6C7A4.scale) {
        if (obj->unk_1C == 0) {
            fn_1_556B8(obj);
            return;
        }
        if (obj->unk_1A != 0) {
            fn_1_563E4(&lbl_1_bss_6C7A4);
            fn_800780A4(obj);
        }
        entry = ord_tbl_get_entry(index);
        node = ord_tbl_alloc_node(sizeof(ObjPutNode));
        if (node != NULL) {
            node->drawFunc = fn_1_55EA0;
            node->obj = obj;
            ok = 1;
            lbl_8006DB74(node->mtx);
            node->unk_3C = light_get_cur_set();
            node->state = lbl_1_bss_6C7A4;
            for (i = 0; i < 4; i++) {
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31) != 0) {
                    node->lights[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                    if (node->lights[i] != NULL) {
                        lbl_8006DD14(&lbl_801A66CC->lights[i], node->lights[i]);
                    } else {
                        ok = 0;
                    }
                } else {
                    node->lights[i] = NULL;
                }
            }
            if (ok != 0) {
                ord_tbl_insert_node(entry, node);
            }
        }
        fn_1_56530();
    } else {
        fn_1_55924(obj, index);
    }
}

void fn_1_5557C(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, lbl_1_bss_6C7A0)) {
        fn_1_55210(obj);
        return;
    }
    fn_1_56530();
}

void fn_1_555D0(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, lbl_1_bss_6C7A0)) {
        fn_80072558();
        fn_1_55210(obj);
        return;
    }
    fn_1_56530();
}

void fn_1_55628(ObjPutObject *obj) {
    if (obj->unk_1C != 0 || 1.0f != lbl_1_bss_6C7A4.scale) {
        fn_1_557C4(obj);
    } else {
        fn_1_556B8(obj);
    }
}

void fn_1_55678(ObjPutObject *obj) {
    fn_1_563E4(&lbl_1_bss_6C7A4);
    fn_80077E7C(obj);
    fn_1_56530();
}

/* Draws the object at once. */
void fn_1_556B8(ObjPutObject *obj) {
    fn_1_563E4(&lbl_1_bss_6C7A4);
    fn_80077F8C(obj);
    fn_1_56530();
}

void fn_1_556F8(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, lbl_1_bss_6C7A0)) {
        fn_1_563E4(&lbl_1_bss_6C7A4);
        fn_80077F8C(obj);
        fn_1_56530();
        return;
    }
    fn_1_56530();
}

void fn_1_5575C(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, lbl_1_bss_6C7A0)) {
        fn_80072558();
        fn_1_563E4(&lbl_1_bss_6C7A4);
        fn_80077F8C(obj);
        fn_1_56530();
        return;
    }
    fn_1_56530();
}

/* Queues the object in the depth ordering table at its view depth. */
void fn_1_557C4(ObjPutObject *obj) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    entry = ord_tbl_get_entry_for_pos(&obj->pos);
    node = ord_tbl_alloc_node(sizeof(ObjPutNode));
    if (node != NULL) {
        ok = 1;
        node->drawFunc = fn_1_55C48;
        node->obj = obj;
        lbl_8006DB74(node->mtx);
        node->unk_3C = light_get_cur_set();
        node->state = lbl_1_bss_6C7A4;
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31) != 0) {
                node->lights[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                if (node->lights[i] != NULL) {
                    lbl_8006DD14(&lbl_801A66CC->lights[i], node->lights[i]);
                } else {
                    ok = 0;
                }
            } else {
                node->lights[i] = NULL;
            }
        }
        if (ok != 0) {
            ord_tbl_insert_node(entry, node);
        }
    }
    fn_1_56530();
}

/* Queues the object in the given entry of the depth ordering table. */
void fn_1_55924(ObjPutObject *obj, s32 index) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    entry = ord_tbl_get_entry(index);
    node = ord_tbl_alloc_node(sizeof(ObjPutNode));
    if (node != NULL) {
        node->drawFunc = fn_1_55C48;
        node->obj = obj;
        ok = 1;
        lbl_8006DB74(node->mtx);
        node->unk_3C = light_get_cur_set();
        node->state = lbl_1_bss_6C7A4;
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31)) {
                node->lights[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                if (node->lights[i] != NULL) {
                    lbl_8006DD14(&lbl_801A66CC->lights[i], node->lights[i]);
                } else {
                    ok = 0;
                }
            } else {
                node->lights[i] = NULL;
            }
        }
        if (ok != 0) {
            ord_tbl_insert_node(entry, node);
        }
    }
    fn_1_56530();
}

/* Queues a callback draw, or calls it at once when the object needs no sorting. */
void fn_1_55A84(ObjPutCallback callback, ObjPutObject *obj, void *arg0, void *arg1) {
    ObjPutCallbackNode *node;
    void *entry;
    s32 ok;
    s32 i;

    if (obj->unk_1C != 0 || 1.0f != lbl_1_bss_6C7A4.scale) {
        entry = ord_tbl_get_entry_for_pos(&obj->pos);
        node = ord_tbl_alloc_node(sizeof(ObjPutCallbackNode));
        if (node != NULL) {
            ok = 1;
            node->node.drawFunc = (void (*)(ObjPutNode *))fn_1_55D6C;
            node->node.obj = obj;
            lbl_8006DB74(node->node.mtx);
            node->node.unk_3C = light_get_cur_set();
            node->node.state = lbl_1_bss_6C7A4;
            for (i = 0; i < 4; i++) {
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31) != 0) {
                    node->node.lights[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                    if (node->node.lights[i] != NULL) {
                        lbl_8006DD14(&lbl_801A66CC->lights[i], node->node.lights[i]);
                    } else {
                        ok = 0;
                    }
                } else {
                    node->node.lights[i] = NULL;
                }
            }
            node->arg0 = arg0;
            node->arg1 = arg1;
            node->callback = callback;
            if (ok != 0) {
                ord_tbl_insert_node(entry, node);
            }
        }
        fn_1_56530();
    } else {
        fn_1_563E4(&lbl_1_bss_6C7A4);
        callback(obj, arg0, arg1);
        fn_1_56530();
    }
}

/* Draw function of a node queued by fn_1_557C4/fn_1_55924. */
void fn_1_55C48(ObjPutNode *node) {
    s32 i;
    s32 j;

    lbl_8006DBAC(node->mtx);
    fn_80072558();
    fn_1_56470(&node->state);
    light_apply_set(node->unk_3C);
    for (i = 0; i < 4; i++) {
        if (node->lights[i] != NULL) {
            fn_800749B0(i, node->lights[i]);
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        } else if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31) != 0) {
            fn_800749B0(i, NULL);
        }
    }
    fn_80077F8C(node->obj);
    fn_1_56554();
    for (j = 0; j < 4; j++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (j + 1) & 31, 31, 31) != 0) {
            fn_800749B0(j, &lbl_801A66CC->lights[j]);
        } else if (node->lights[j] != NULL) {
            fn_800749B0(j, NULL);
        }
    }
}

/* Draw function of a node queued by fn_1_55A84. */
void fn_1_55D6C(ObjPutCallbackNode *node) {
    s32 i;
    s32 j;

    lbl_8006DBAC(node->node.mtx);
    fn_80072558();
    fn_1_56470(&node->node.state);
    light_apply_set(node->node.unk_3C);
    for (i = 0; i < 4; i++) {
        if (node->node.lights[i] != NULL) {
            fn_800749B0(i, node->node.lights[i]);
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        } else if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31) != 0) {
            fn_800749B0(i, NULL);
        }
    }
    node->callback(node->node.obj, node->arg0, node->arg1);
    fn_1_56554();
    for (j = 0; j < 4; j++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (j + 1) & 31, 31, 31) != 0) {
            fn_800749B0(j, &lbl_801A66CC->lights[j]);
        } else if (node->node.lights[j] != NULL) {
            fn_800749B0(j, NULL);
        }
    }
}

/* Draw function of a node queued by fn_1_55210/fn_1_553C4. */
void fn_1_55EA0(ObjPutNode *node) {
    s32 i;
    s32 j;

    lbl_8006DBAC(node->mtx);
    fn_80072558();
    fn_1_56470(&node->state);
    light_apply_set(node->unk_3C);
    for (i = 0; i < 4; i++) {
        if (node->lights[i] != NULL) {
            fn_800749B0(i, node->lights[i]);
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        } else if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31) != 0) {
            fn_800749B0(i, NULL);
        }
    }
    fn_800781B8(node->obj);
    fn_1_56554();
    for (j = 0; j < 4; j++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (j + 1) & 31, 31, 31) != 0) {
            fn_800749B0(j, &lbl_801A66CC->lights[j]);
        } else if (node->lights[j] != NULL) {
            fn_800749B0(j, NULL);
        }
    }
}

void fn_1_55FC4(f32 scale) {
    lbl_1_bss_6C7A0 = scale;
}

void fn_1_55FD0(f32 r, f32 g, f32 b) {
    fn_80074CF4(r, g, b);
}

void fn_1_55FF0(f32 scale) {
    lbl_1_bss_6C7A4.scale = scale;
}

void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable) {
    lbl_1_bss_6C7A4.zCompareEnable = compareEnable;
    lbl_1_bss_6C7A4.zCompareFunc = compareFunc;
    lbl_1_bss_6C7A4.zUpdateEnable = updateEnable;
}

/* Turns all lights off (enable 0) or reloads the enabled ones; returns whether any light was enabled. */
u32 fn_1_56018(s32 enable) {
    s32 i;
    u32 result;

    result = (-lbl_1_bss_6C7CC.lightMask | lbl_1_bss_6C7CC.lightMask) >> 31;
    if (enable == 0) {
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31)) {
                fn_800749B0(0, NULL);
            }
        }
        lbl_1_bss_6C7CC.lightMask = 0;
    } else {
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(lbl_1_bss_6C7CC.lightMask, (i + 1) & 31, 31, 31)) {
                fn_800749B0(i, &lbl_801A66CC->lights[i]);
            }
        }
    }
    return result;
}

/* Enables light index with the matrix mtx. */
void fn_1_560F0(s32 index, void *mtx) {
    if (mtx != NULL) {
        lbl_1_bss_6C7CC.lightMask |= (1u << 31) >> index;
        lbl_8006DD14(mtx, &lbl_801A66CC->lights[index]);
    }
    fn_800749B0(index, mtx);
}

/* Enables light index with the current matrix moved to (x, y). */
void fn_1_5616C(s32 index, f32 x, f32 y) {
    lbl_1_bss_6C7CC.lightMask |= (1u << 31) >> index;
    lbl_8006D784(&lbl_801A66CC->lights[index]);
    lbl_801A66CC->lights[index][0][3] = x;
    lbl_801A66CC->lights[index][1][3] = y;
    fn_800749B0(index, &lbl_801A66CC->lights[index]);
}

void fn_1_5621C(f32 r, f32 g, f32 b, f32 a) {
    lbl_1_bss_6C7A4.color.r = 255.0f * r;
    lbl_1_bss_6C7A4.color.g = 255.0f * g;
    lbl_1_bss_6C7A4.color.b = 255.0f * b;
    lbl_1_bss_6C7A4.color.a = 255.0f * a;
    fn_80074B40(&lbl_1_bss_6C7A4.color);
}

void fn_1_56298(f32 r, f32 g, f32 b, f32 a) {
    lbl_1_bss_6C7A4.color2.r = 255.0f * r;
    lbl_1_bss_6C7A4.color2.g = 255.0f * g;
    lbl_1_bss_6C7A4.color2.b = 255.0f * b;
    lbl_1_bss_6C7A4.color2.a = 255.0f * a;
    fn_80074C74(&lbl_1_bss_6C7A4.color2);
}

void fn_1_5631C(ObjPutColor *color) {
    lbl_1_bss_6C7A4.color2 = *color;
    fn_80074C74(color);
}

void fn_1_5634C(u8 enable) {
    lbl_1_bss_6C7A4.fogEnable = enable;
}

void fn_1_5635C(u8 type, f32 start, f32 end) {
    lbl_1_bss_6C7A4.fogType = type;
    lbl_1_bss_6C7A4.fogStart = start;
    lbl_1_bss_6C7A4.fogEnd = end;
}

void fn_1_56374(u8 r, u8 g, u8 b) {
    lbl_1_bss_6C7A4.fogColor.r = r;
    lbl_1_bss_6C7A4.fogColor.g = g;
    lbl_1_bss_6C7A4.fogColor.b = b;
}

/* Sets the material callback, here and for the models drawn later; gives the one the library had. */
uintptr_t fn_1_5638C(uintptr_t callback) {
    lbl_1_bss_6C7A4.unk_20 = callback;
    return (uintptr_t)fn_80074A7C((void (*)(void))callback);
}

/* Likewise the draw callback. */
uintptr_t fn_1_563B8(uintptr_t callback) {
    lbl_1_bss_6C7A4.unk_24 = callback;
    return fn_80077BAC(callback);
}

/* Applies part of a render state (scale, z mode and, when unk_24 is 0, the fog). */
void fn_1_563E4(ObjPutState *state) {
    ObjPutColor color;

    fn_80077B04(state->scale);
    fn_80074918(state->zCompareEnable, state->zCompareFunc, state->zUpdateEnable);
    if (state->unk_24 == 0) {
        if (state->fogEnable != 0) {
            fn_80071ED4(state->fogType, state->fogStart, state->fogEnd);
            color = state->fogColor;
            fn_80072014(color);
            fn_800720B0(1);
        } else {
            fn_800720B0(0);
        }
    }
}

/* Applies a whole render state. */
void fn_1_56470(ObjPutState *state) {
    ObjPutColor color;

    fn_80077B04(state->scale);
    fn_80074B40(&state->color);
    fn_80074C74(&state->color2);
    fn_80074918(state->zCompareEnable, state->zCompareFunc, state->zUpdateEnable);
    fn_80077BBC(state->unk_F);
    GXSetDstAlpha(state->dstAlphaEnable, state->dstAlpha);
    fn_80074A7C((void (*)(void))state->unk_20);
    fn_80077BAC(state->unk_24);
    if (state->unk_24 == 0) {
        if (state->fogEnable != 0) {
            fn_80071ED4(state->fogType, state->fogStart, state->fogEnd);
            color = state->fogColor;
            fn_80072014(color);
            fn_800720B0(1);
        } else {
            fn_800720B0(0);
        }
    }
}

/* Resets both scales to 1. */
void fn_1_56530(void) {
    lbl_1_bss_6C7A0 = 1.0f;
    lbl_1_bss_6C7A4.scale = 1.0f;
}

/* Reapplies the current render state (except the scale and the fog). */
void fn_1_56554(void) {
    fn_80074B40(&lbl_1_bss_6C7A4.color);
    fn_80074C74(&lbl_1_bss_6C7A4.color2);
    fn_80074918(lbl_1_bss_6C7A4.zCompareEnable, lbl_1_bss_6C7A4.zCompareFunc, lbl_1_bss_6C7A4.zUpdateEnable);
    fn_80077BBC(lbl_1_bss_6C7A4.unk_F);
    GXSetDstAlpha(lbl_1_bss_6C7A4.dstAlphaEnable, lbl_1_bss_6C7A4.dstAlpha);
    fn_80074A7C((void (*)(void))lbl_1_bss_6C7A4.unk_20);
    fn_80077BAC(lbl_1_bss_6C7A4.unk_24);
}

u8 *fn_1_565E8(void) {
    return lbl_1_bss_6C7DC;
}

void fn_1_565F4(void) {
}

/* Registers the module's callbacks. */
void fn_1_565F8(void) {
    AvFileCallbacks callbacks;

    callbacks.getHandle = (struct DVDFileInfo *(*)(void))fn_1_565E8;
    callbacks.open = (s32 (*)(const char *, struct DVDFileInfo *))fn_1_45730;
    callbacks.getSize = (u32 (*)(struct DVDFileInfo *))fn_1_45B2C;
    callbacks.read = (s32 (*)(struct DVDFileInfo *, void *, s32, s32))fn_1_458A0;
    callbacks.close = (s32 (*)(struct DVDFileInfo *))fn_1_45850;
    callbacks.release = (void (*)(struct DVDFileInfo *))fn_1_565F4;
    fn_80070D60(&callbacks);
}

/* Allocation callback: allocates from the module heap. */
void *fn_1_56664(u32 size) {
    return fn_1_45D0(__OSCurrHeap, size, "objput.c", 1273);
}

/* Free callback. */
void fn_1_566A0(void *ptr) {
    fn_1_46B4(__OSCurrHeap, ptr, "objput.c", 1281);
}

u32 fn_1_566DC(void) {
    return lbl_1_bss_6C79C;
}

void fn_1_566EC(int enable, u8 alpha) {
    lbl_1_bss_6C7A4.dstAlphaEnable = enable;
    lbl_1_bss_6C7A4.dstAlpha = alpha;
    GXSetDstAlpha(enable, alpha);
}

int fn_1_56724(void) {
    return 1;
}
