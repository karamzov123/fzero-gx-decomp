#include "dolphin/gx/GXStruct.h"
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






/* Render state applied to every queued draw (0x28 bytes). */
typedef struct {
    GXColor mulColor;
    GXColor addColor;
    f32 alpha;
    s8 zCompareEnable; /* z mode (gx_cache_set_z_mode, called with 1, 3, 1 = enable, LEQUAL, update) */
    u8 zCompareFunc;
    s8 zUpdateEnable;
    u8 cullFlip;
    u8 dstAlphaEnable;
    u8 dstAlpha;
    u8 fogEnable;
    u8 fogType;
    GXColor fogColor;
    f32 fogStart;
    f32 fogEnd;
    uintptr_t materialCallback;
    uintptr_t drawCallback;
} ObjPutState;

/* The object being drawn: a sphere tested against the frustum. */
typedef struct {
    u8 head_and_flags[8];
    ObjPutVec pos;
    f32 radius;
    u8 textureCount[2];
    u16 opaqueCount;
    u16 translucentCount;
} ObjPutObject;

/* A queued draw: an ord_tbl node followed by the state captured when it was queued. */
typedef struct ObjPutNode {
    struct ObjPutNode *next;
    void (*drawFunc)(struct ObjPutNode *);
    ObjPutObject *obj;
    ObjPutMtx mtx;
    u16 lightSet;
    ObjPutState state;
    ObjPutMtx *texMtxs[4];
} ObjPutNode;

typedef void (*ObjPutCallback)(ObjPutObject *obj, void *arg0, void *arg1);

/* A queued draw that calls back into the caller. */
typedef struct {
    ObjPutNode node;
    void *first_arg;
    void *second_arg;
    ObjPutCallback callback;
} ObjPutCallbackNode;

typedef struct {
    u32 texMtxMask;
    u8 unused_tail[0xC];
} ObjPutTexMtxState;

#include "game/scene_work.h"
extern void av_disp_init(void);
extern void gx_cache_invalidate(void);
extern void av_material_set_tex_mtx(s32 index, void *mtx);
extern void av_disp_draw_model_opaque(ObjPutObject *obj);
extern void *ord_tbl_get_entry_for_pos(ObjPutVec *pos);
extern void *ord_tbl_get_entry(s32 index);
extern void *ord_tbl_alloc_node(s32 size);
extern void ord_tbl_insert_node(void *entry, void *node);
extern u16 light_get_cur_set(void);
extern void light_apply_set(u16 value);
extern s32 test_scaled_sphere_in_frustum(ObjPutVec *center, f32 radius, f32 scale);
extern void av_disp_draw_model_geometry(ObjPutObject *obj);
extern void av_disp_draw_model(ObjPutObject *obj);
extern void av_disp_draw_model_translucent(ObjPutObject *obj);
extern void av_material_set_ambient_color(f32 r, f32 g, f32 b);
extern void av_material_set_mul_color_u8(GXColor *color);
extern void av_material_set_add_color_u8(GXColor *color);
extern void av_disp_set_alpha(f32 value);
extern void av_disp_set_cull_flip(s32 value);
extern void GXSetDstAlpha(u8 enable, u8 alpha); /* GXSetDstAlpha */
extern void (*av_material_set_callback(void (*)(void)))(void);
#ifdef __MWERKS__
extern uintptr_t av_disp_set_draw_callback(uintptr_t callback);
#else
struct AvDrawCall;
extern s32 (*av_disp_set_draw_callback(s32 (*callback)(struct AvDrawCall *)))(struct AvDrawCall *);
#define av_disp_set_draw_callback(cb) ((uintptr_t)(av_disp_set_draw_callback)((s32 (*)(struct AvDrawCall *))(cb)))
#endif
#ifdef __MWERKS__
extern void gxutil_set_fog(u8 type, f32 start, f32 end); /* fog parameters (avdisp) */
#else
extern void gxutil_set_fog(f32 start, f32 end, s32 type); /* fog parameters (avdisp) */
#define gxutil_set_fog(type, start, end) (gxutil_set_fog)((start), (end), (s32)(type))
#endif
extern void gxutil_set_fog_color(GXColor color);

void objput_draw_model(ObjPutObject *obj);
void objput_draw_model_immediate(ObjPutObject *obj);
void objput_queue_model(ObjPutObject *obj);
void objput_queue_model_at_entry(ObjPutObject *obj, s32 index);
void objput_draw_model_node(ObjPutNode *node);
void objput_draw_func_node(ObjPutCallbackNode *node);
void objput_draw_translucent_node(ObjPutNode *node);
void objput_apply_immediate_state(ObjPutState *state);
void objput_apply_state(ObjPutState *state);
void objput_reset_draw_params(void);
void objput_restore_state(void);
u8 *objput_get_handle(void);
void objput_after_close(void);
void objput_set_file_funcs(void);
void *objput_alloc(u32 size);
void objput_free(void *ptr);
void objput_set_dst_alpha(int enable, u8 alpha);

OSHeapHandle objput_heap;
u32 objput_mtx_buffer_count;
f32 objput_cull_radius_scale;
ObjPutState objput_state;
ObjPutTexMtxState objput_tex_mtx_state;
u8 objput_file_handle[100];

static inline void objput_init_state(ObjPutState *state) {
    memset(state, 0, sizeof(ObjPutState));
    state->mulColor.r = 255;
    state->mulColor.g = 255;
    state->mulColor.b = 255;
    state->mulColor.a = 255;
    state->addColor.r = 0;
    state->addColor.g = 0;
    state->addColor.b = 0;
    state->addColor.a = 0;
    state->alpha = 1.0f;
    state->zCompareEnable = 1;
    state->zCompareFunc = 3;
    state->zUpdateEnable = 1;
    state->cullFlip = 0;
    state->dstAlphaEnable = 0;
    state->dstAlpha = 0;
}

/* Initialises the module (called by _prolog). */
void objput_init(void) {
    objput_heap = __OSCurrHeap;
    av_disp_init();
    objput_set_file_funcs();
    gx_cache_invalidate();
    av_load_set_alloc_func(objput_alloc);
    av_load_set_free_func(objput_free);
    objput_mtx_buffer_count = 0x60;
    objput_cull_radius_scale = 1.0f;
    objput_init_state(&objput_state);
    objput_set_dst_alpha(0, 0);
    av_material_set_tex_mtx(0, 0);
    objput_tex_mtx_state.texMtxMask = 0;
}

void objput_draw_model(ObjPutObject *obj) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    if (1.0f == objput_state.alpha) {
        if (obj->translucentCount == 0) {
            objput_draw_model_immediate(obj);
            return;
        }
        if (obj->opaqueCount != 0) {
            objput_apply_immediate_state(&objput_state);
            av_disp_draw_model_opaque(obj);
        }
        entry = ord_tbl_get_entry_for_pos(&obj->pos);
        node = ord_tbl_alloc_node(sizeof(ObjPutNode));
        if (node != NULL) {
            node->drawFunc = objput_draw_translucent_node;
            node->obj = obj;
            ok = 1;
            mathutil_mtxA_to_mtx(node->mtx);
            node->lightSet = light_get_cur_set();
            node->state = objput_state;
            for (i = 0; i < 4; i++) {
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31) != 0) {
                    node->texMtxs[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                    if (node->texMtxs[i] != NULL) {
                        mathutil_mtx_copy(&game_scene_work->texMtxs[i], node->texMtxs[i]);
                    } else {
                        ok = 0;
                    }
                } else {
                    node->texMtxs[i] = NULL;
                }
            }
            if (ok != 0) {
                ord_tbl_insert_node(entry, node);
            }
        }
        objput_reset_draw_params();
    } else {
        objput_queue_model(obj);
    }
}

void objput_draw_model_at_entry(ObjPutObject *obj, s32 index) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    if (1.0f == objput_state.alpha) {
        if (obj->translucentCount == 0) {
            objput_draw_model_immediate(obj);
            return;
        }
        if (obj->opaqueCount != 0) {
            objput_apply_immediate_state(&objput_state);
            av_disp_draw_model_opaque(obj);
        }
        entry = ord_tbl_get_entry(index);
        node = ord_tbl_alloc_node(sizeof(ObjPutNode));
        if (node != NULL) {
            node->drawFunc = objput_draw_translucent_node;
            node->obj = obj;
            ok = 1;
            mathutil_mtxA_to_mtx(node->mtx);
            node->lightSet = light_get_cur_set();
            node->state = objput_state;
            for (i = 0; i < 4; i++) {
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31) != 0) {
                    node->texMtxs[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                    if (node->texMtxs[i] != NULL) {
                        mathutil_mtx_copy(&game_scene_work->texMtxs[i], node->texMtxs[i]);
                    } else {
                        ok = 0;
                    }
                } else {
                    node->texMtxs[i] = NULL;
                }
            }
            if (ok != 0) {
                ord_tbl_insert_node(entry, node);
            }
        }
        objput_reset_draw_params();
    } else {
        objput_queue_model_at_entry(obj, index);
    }
}

void objput_draw_model_culled(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, objput_cull_radius_scale)) {
        objput_draw_model(obj);
        return;
    }
    objput_reset_draw_params();
}

void objput_draw_model_culled_mtxA(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, objput_cull_radius_scale)) {
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model(obj);
        return;
    }
    objput_reset_draw_params();
}

void objput_draw_model_unsplit(ObjPutObject *obj) {
    if (obj->translucentCount != 0 || 1.0f != objput_state.alpha) {
        objput_queue_model(obj);
    } else {
        objput_draw_model_immediate(obj);
    }
}

void objput_draw_model_geometry(ObjPutObject *obj) {
    objput_apply_immediate_state(&objput_state);
    av_disp_draw_model_geometry(obj);
    objput_reset_draw_params();
}

/* Draws the object at once. */
void objput_draw_model_immediate(ObjPutObject *obj) {
    objput_apply_immediate_state(&objput_state);
    av_disp_draw_model(obj);
    objput_reset_draw_params();
}

void objput_draw_model_immediate_culled(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, objput_cull_radius_scale)) {
        objput_apply_immediate_state(&objput_state);
        av_disp_draw_model(obj);
        objput_reset_draw_params();
        return;
    }
    objput_reset_draw_params();
}

void objput_draw_model_immediate_culled_mtxA(ObjPutObject *obj) {
    if (test_scaled_sphere_in_frustum(&obj->pos, obj->radius, objput_cull_radius_scale)) {
        gxutil_load_pos_nrm_mtxA();
        objput_apply_immediate_state(&objput_state);
        av_disp_draw_model(obj);
        objput_reset_draw_params();
        return;
    }
    objput_reset_draw_params();
}

/* Queues the object in the depth ordering table at its view depth. */
void objput_queue_model(ObjPutObject *obj) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    entry = ord_tbl_get_entry_for_pos(&obj->pos);
    node = ord_tbl_alloc_node(sizeof(ObjPutNode));
    if (node != NULL) {
        ok = 1;
        node->drawFunc = objput_draw_model_node;
        node->obj = obj;
        mathutil_mtxA_to_mtx(node->mtx);
        node->lightSet = light_get_cur_set();
        node->state = objput_state;
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31) != 0) {
                node->texMtxs[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                if (node->texMtxs[i] != NULL) {
                    mathutil_mtx_copy(&game_scene_work->texMtxs[i], node->texMtxs[i]);
                } else {
                    ok = 0;
                }
            } else {
                node->texMtxs[i] = NULL;
            }
        }
        if (ok != 0) {
            ord_tbl_insert_node(entry, node);
        }
    }
    objput_reset_draw_params();
}

/* Queues the object in the given entry of the depth ordering table. */
void objput_queue_model_at_entry(ObjPutObject *obj, s32 index) {
    ObjPutNode *node;
    void *entry;
    s32 ok;
    s32 i;

    entry = ord_tbl_get_entry(index);
    node = ord_tbl_alloc_node(sizeof(ObjPutNode));
    if (node != NULL) {
        node->drawFunc = objput_draw_model_node;
        node->obj = obj;
        ok = 1;
        mathutil_mtxA_to_mtx(node->mtx);
        node->lightSet = light_get_cur_set();
        node->state = objput_state;
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31)) {
                node->texMtxs[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                if (node->texMtxs[i] != NULL) {
                    mathutil_mtx_copy(&game_scene_work->texMtxs[i], node->texMtxs[i]);
                } else {
                    ok = 0;
                }
            } else {
                node->texMtxs[i] = NULL;
            }
        }
        if (ok != 0) {
            ord_tbl_insert_node(entry, node);
        }
    }
    objput_reset_draw_params();
}

/* Queues a callback draw, or calls it at once when the object needs no sorting. */
void objput_draw_model_with_func(ObjPutCallback callback, ObjPutObject *obj, void *callback_arg0, void *callback_arg1) {
    ObjPutCallbackNode *node;
    void *entry;
    s32 ok;
    s32 i;

    if (obj->translucentCount != 0 || 1.0f != objput_state.alpha) {
        entry = ord_tbl_get_entry_for_pos(&obj->pos);
        node = ord_tbl_alloc_node(sizeof(ObjPutCallbackNode));
        if (node != NULL) {
            ok = 1;
            node->node.drawFunc = (void (*)(ObjPutNode *))objput_draw_func_node;
            node->node.obj = obj;
            mathutil_mtxA_to_mtx(node->node.mtx);
            node->node.lightSet = light_get_cur_set();
            node->node.state = objput_state;
            for (i = 0; i < 4; i++) {
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31) != 0) {
                    node->node.texMtxs[i] = ord_tbl_alloc_node(sizeof(ObjPutMtx));
                    if (node->node.texMtxs[i] != NULL) {
                        mathutil_mtx_copy(&game_scene_work->texMtxs[i], node->node.texMtxs[i]);
                    } else {
                        ok = 0;
                    }
                } else {
                    node->node.texMtxs[i] = NULL;
                }
            }
            node->first_arg = callback_arg0;
            node->second_arg = callback_arg1;
            node->callback = callback;
            if (ok != 0) {
                ord_tbl_insert_node(entry, node);
            }
        }
        objput_reset_draw_params();
    } else {
        objput_apply_immediate_state(&objput_state);
        callback(obj, callback_arg0, callback_arg1);
        objput_reset_draw_params();
    }
}

/* Draw function of a node queued by objput_queue_model/objput_queue_model_at_entry. */
void objput_draw_model_node(ObjPutNode *node) {
    s32 i;
    s32 j;

    mathutil_mtxA_from_mtx(node->mtx);
    gxutil_load_pos_nrm_mtxA();
    objput_apply_state(&node->state);
    light_apply_set(node->lightSet);
    for (i = 0; i < 4; i++) {
        if (node->texMtxs[i] != NULL) {
            av_material_set_tex_mtx(i, node->texMtxs[i]);
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        } else if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31) != 0) {
            av_material_set_tex_mtx(i, NULL);
        }
    }
    av_disp_draw_model(node->obj);
    objput_restore_state();
    for (j = 0; j < 4; j++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (j + 1) & 31, 31, 31) != 0) {
            av_material_set_tex_mtx(j, &game_scene_work->texMtxs[j]);
        } else if (node->texMtxs[j] != NULL) {
            av_material_set_tex_mtx(j, NULL);
        }
    }
}

/* Draw function of a node queued by objput_draw_model_with_func. */
void objput_draw_func_node(ObjPutCallbackNode *node) {
    s32 i;
    s32 j;

    mathutil_mtxA_from_mtx(node->node.mtx);
    gxutil_load_pos_nrm_mtxA();
    objput_apply_state(&node->node.state);
    light_apply_set(node->node.lightSet);
    for (i = 0; i < 4; i++) {
        if (node->node.texMtxs[i] != NULL) {
            av_material_set_tex_mtx(i, node->node.texMtxs[i]);
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        } else if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31) != 0) {
            av_material_set_tex_mtx(i, NULL);
        }
    }
    node->callback(node->node.obj, node->first_arg, node->second_arg);
    objput_restore_state();
    for (j = 0; j < 4; j++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (j + 1) & 31, 31, 31) != 0) {
            av_material_set_tex_mtx(j, &game_scene_work->texMtxs[j]);
        } else if (node->node.texMtxs[j] != NULL) {
            av_material_set_tex_mtx(j, NULL);
        }
    }
}

/* Draw function of a node queued by objput_draw_model/objput_draw_model_at_entry. */
void objput_draw_translucent_node(ObjPutNode *node) {
    s32 i;
    s32 j;

    mathutil_mtxA_from_mtx(node->mtx);
    gxutil_load_pos_nrm_mtxA();
    objput_apply_state(&node->state);
    light_apply_set(node->lightSet);
    for (i = 0; i < 4; i++) {
        if (node->texMtxs[i] != NULL) {
            av_material_set_tex_mtx(i, node->texMtxs[i]);
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        } else if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31) != 0) {
            av_material_set_tex_mtx(i, NULL);
        }
    }
    av_disp_draw_model_translucent(node->obj);
    objput_restore_state();
    for (j = 0; j < 4; j++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (j + 1) & 31, 31, 31) != 0) {
            av_material_set_tex_mtx(j, &game_scene_work->texMtxs[j]);
        } else if (node->texMtxs[j] != NULL) {
            av_material_set_tex_mtx(j, NULL);
        }
    }
}

void objput_set_cull_radius_scale(f32 scale) {
    objput_cull_radius_scale = scale;
}

void objput_set_ambient_color(f32 r, f32 g, f32 b) {
    av_material_set_ambient_color(r, g, b);
}

void objput_set_alpha(f32 alpha) {
    objput_state.alpha = alpha;
}

void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable) {
    objput_state.zCompareEnable = compareEnable;
    objput_state.zCompareFunc = compareFunc;
    objput_state.zUpdateEnable = updateEnable;
}

/* Turns the texture matrices off (enable 0) or loads the set ones again; returns whether any was set. */
u32 objput_load_or_clear_tex_mtxs(s32 enable) {
    s32 i;
    u32 result;

    result = (-objput_tex_mtx_state.texMtxMask | objput_tex_mtx_state.texMtxMask) >> 31;
    if (enable == 0) {
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31)) {
                av_material_set_tex_mtx(0, NULL);
            }
        }
        objput_tex_mtx_state.texMtxMask = 0;
    } else {
        for (i = 0; i < 4; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(objput_tex_mtx_state.texMtxMask, (i + 1) & 31, 31, 31)) {
                av_material_set_tex_mtx(i, &game_scene_work->texMtxs[i]);
            }
        }
    }
    return result;
}

/* Sets texture matrix index, NULL turns it off. */
void objput_set_tex_mtx(s32 index, void *mtx) {
    if (mtx != NULL) {
        objput_tex_mtx_state.texMtxMask |= (1u << 31) >> index;
        mathutil_mtx_copy(mtx, &game_scene_work->texMtxs[index]);
    }
    av_material_set_tex_mtx(index, mtx);
}

/* Sets texture matrix index to a move by (x, y). */
void objput_set_tex_mtx_from_translate_xy(s32 index, f32 x, f32 y) {
    objput_tex_mtx_state.texMtxMask |= (1u << 31) >> index;
    mathutil_mtx_from_identity(&game_scene_work->texMtxs[index]);
    game_scene_work->texMtxs[index][0][3] = x;
    game_scene_work->texMtxs[index][1][3] = y;
    av_material_set_tex_mtx(index, &game_scene_work->texMtxs[index]);
}

void objput_set_mul_color(f32 r, f32 g, f32 b, f32 a) {
    objput_state.mulColor.r = 255.0f * r;
    objput_state.mulColor.g = 255.0f * g;
    objput_state.mulColor.b = 255.0f * b;
    objput_state.mulColor.a = 255.0f * a;
    av_material_set_mul_color_u8(&objput_state.mulColor);
}

void objput_set_add_color(f32 r, f32 g, f32 b, f32 a) {
    objput_state.addColor.r = 255.0f * r;
    objput_state.addColor.g = 255.0f * g;
    objput_state.addColor.b = 255.0f * b;
    objput_state.addColor.a = 255.0f * a;
    av_material_set_add_color_u8(&objput_state.addColor);
}

void objput_set_add_color_u8(GXColor *color) {
    objput_state.addColor = *color;
    av_material_set_add_color_u8(color);
}

void objput_set_fog_enable(u32 enable) {
    objput_state.fogEnable = enable;
}

void objput_set_fog(s32 type, f32 start, f32 end) {
    objput_state.fogType = type;
    objput_state.fogStart = start;
    objput_state.fogEnd = end;
}

void objput_set_fog_color(u8 r, u8 g, u8 b) {
    objput_state.fogColor.r = r;
    objput_state.fogColor.g = g;
    objput_state.fogColor.b = b;
}

/* Sets the material callback, here and for the models drawn later; gives the one the library had. */
uintptr_t objput_set_material_callback(uintptr_t callback) {
    objput_state.materialCallback = callback;
    return (uintptr_t)av_material_set_callback((void (*)(void))callback);
}

/* Likewise the draw callback. */
uintptr_t objput_set_draw_callback(uintptr_t callback) {
    objput_state.drawCallback = callback;
    return av_disp_set_draw_callback(callback);
}

/* Applies part of a render state (alpha, z mode and, when drawCallback is 0, the fog). */
void objput_apply_immediate_state(ObjPutState *state) {
    GXColor color;

    av_disp_set_alpha(state->alpha);
    gx_cache_set_z_mode(state->zCompareEnable, state->zCompareFunc, state->zUpdateEnable);
    if (state->drawCallback == 0) {
        if (state->fogEnable != 0) {
            gxutil_set_fog(state->fogType, state->fogStart, state->fogEnd);
            color = state->fogColor;
            gxutil_set_fog_color(color);
            gxutil_set_fog_enable(1);
        } else {
            gxutil_set_fog_enable(0);
        }
    }
}

/* Applies a whole render state. */
void objput_apply_state(ObjPutState *state) {
    GXColor color;

    av_disp_set_alpha(state->alpha);
    av_material_set_mul_color_u8(&state->mulColor);
    av_material_set_add_color_u8(&state->addColor);
    gx_cache_set_z_mode(state->zCompareEnable, state->zCompareFunc, state->zUpdateEnable);
    av_disp_set_cull_flip(state->cullFlip);
    GXSetDstAlpha(state->dstAlphaEnable, state->dstAlpha);
    av_material_set_callback((void (*)(void))state->materialCallback);
    av_disp_set_draw_callback(state->drawCallback);
    if (state->drawCallback == 0) {
        if (state->fogEnable != 0) {
            gxutil_set_fog(state->fogType, state->fogStart, state->fogEnd);
            color = state->fogColor;
            gxutil_set_fog_color(color);
            gxutil_set_fog_enable(1);
        } else {
            gxutil_set_fog_enable(0);
        }
    }
}

/* Resets the cull radius scale and the alpha to 1. */
void objput_reset_draw_params(void) {
    objput_cull_radius_scale = 1.0f;
    objput_state.alpha = 1.0f;
}

/* Reapplies the current render state (except the alpha and the fog). */
void objput_restore_state(void) {
    av_material_set_mul_color_u8(&objput_state.mulColor);
    av_material_set_add_color_u8(&objput_state.addColor);
    gx_cache_set_z_mode(objput_state.zCompareEnable, objput_state.zCompareFunc, objput_state.zUpdateEnable);
    av_disp_set_cull_flip(objput_state.cullFlip);
    GXSetDstAlpha(objput_state.dstAlphaEnable, objput_state.dstAlpha);
    av_material_set_callback((void (*)(void))objput_state.materialCallback);
    av_disp_set_draw_callback(objput_state.drawCallback);
}

u8 *objput_get_handle(void) {
    return objput_file_handle;
}

void objput_after_close(void) {
}

/* Registers the module's callbacks. */
void objput_set_file_funcs(void) {
    AvFileCallbacks callbacks;

    callbacks.getHandle = (struct DVDFileInfo *(*)(void))objput_get_handle;
    callbacks.open = (s32 (*)(const char *, struct DVDFileInfo *))load_open;
    callbacks.getSize = (u32 (*)(struct DVDFileInfo *))load_get_size;
    callbacks.read = (s32 (*)(struct DVDFileInfo *, void *, s32, s32))load_read;
    callbacks.close = (s32 (*)(struct DVDFileInfo *))load_close;
    callbacks.release = (void (*)(struct DVDFileInfo *))objput_after_close;
    av_load_set_file_funcs(&callbacks);
}

/* Allocation callback: allocates from the module heap. */
void *objput_alloc(u32 size) {
    return alloc_from_heap(__OSCurrHeap, size, "objput.c", 1273);
}

/* Free callback. */
void objput_free(void *ptr) {
    alloc_free_to_heap(__OSCurrHeap, ptr, "objput.c", 1281);
}

u32 objput_get_mtx_buffer_count(void) {
    return objput_mtx_buffer_count;
}

void objput_set_dst_alpha(int enable, u8 alpha) {
    objput_state.dstAlphaEnable = enable;
    objput_state.dstAlpha = alpha;
    GXSetDstAlpha(enable, alpha);
}

int objput_keep_material(void) {
    return 1;
}
