#include "game/main_rel/avline_types.h"
#include "game/main_rel/model_vertex.h"
#include "rel/main_rel/_prolog_d_api.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/main_rel/camera_c_api.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/av_model.h"
#include "dolphin/gx/GXStruct.h"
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

/* ClothNode.flags */
#define CLOTH_NODE_FIXED 0x1  /* held by the model, never moved */

typedef struct { u32 model_count; char name[0x100]; } ClothTestModel;

/* The cloth test's state (cloth_test_state..8527C below): the model table, the cloth's nodes (0x44 bytes: flags, kind,
 * the number of model vertices on the node and their indices, position, previous and rest position, step, inverse
 * mass) and its links */
typedef struct {
    u8 flags;
    u8 region;
    u8 vertex_count;
    u16 vertex_indices[6];
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 rest_pos;
    Vec3 step;
    f32 weight;
} CasNode;
typedef struct { CasNode *a; CasNode *b; f32 len_sq; f32 unread_one; f32 unread_above_one; f32 unread_below_one; } CasEdge;


#include "game/pad_state.h"
#include "rel/main_rel/avline_api.h"
#include "rel/main_rel/driver_api.h"
#include "game/game_main.h"
#include "game/game_camera.h"

extern void avline_queue_seg(AvVertex *a, AvVertex *b);
ClothTestModel cloth_test_models[1] __attribute__((aligned(8))) = { { 0x23, "m_fut2" } };
u32 cloth_unused_u32_one = 1;
char *cloth_test_mode_names[3] = {
    "\x82\xa4\x82\xcb\x82\xa4\x82\xcb\x83\x82\x81[\x83h(\x82\xbb\x82\xa4\x82\xb3\x82\xc8\x82\xb5)",
    "\x82\xd4\x82\xe7\x82\xf1\x82\xd4\x82\xe7\x82\xf1\x83\x82\x81[\x83h(PAD0)",
    "\x82\xae\x82\xe9\x82\xae\x82\xe9\x83\x82\x81[\x83h(PAD1)",
};

/* Twelve separate globals, as in F-Zero AX. The `= 0` definitions give retail's .bss order; the alignment is retail's
 * section start. */
s32 cloth_test_state __attribute__((aligned(16))) = 0;
u32 cloth_test_model_index = 0;
u32 cloth_test_file_index = 0;
struct AvTextureList *cloth_test_textures = 0;
AvModelArchive *cloth_test_archive = 0;
u32 cloth_test_mode = 0;
CasNode *cloth_nodes = 0;
u32 cloth_node_count = 0;
CasEdge *cloth_links = 0;
u32 cloth_link_count = 0;
u32 cloth_column_count = 0;
u32 cloth_row_count = 0;

void cloth_calc_task(void *context);
void cloth_disp_task(void *context);
void cloth_build_mesh(void *model);
void cloth_swap_records(CasNode *record_a, CasNode *record_b, s32 size);
f32 cloth_point_distance_sq(CasNode *a, CasNode *b);
void cloth_update_wave_mode(void);
void cloth_update_dangle_mode(void);
void cloth_update_spin_mode(void);

void cloth_init(TaskManager *calc_manager, TaskManager *disp_manager) {
    char buf[0x108];
    u32 *obj;
    u32 d;
    u32 idx;

    cloth_test_model_index = 14;
    cloth_test_file_index = 0;
    cloth_test_textures = 0;
    cloth_test_archive = 0;
    sprintf(buf, "test_model/%s/%s.tpl", cloth_test_models[0].name, cloth_test_models[0].name);
    cloth_test_textures = av_load_texture_list(buf);
    sprintf(buf, "test_model/%s/%s.gma", cloth_test_models[cloth_test_file_index].name, cloth_test_models[cloth_test_file_index].name);
    cloth_test_archive = av_load_model_archive(buf, cloth_test_textures);
    GXInvalidateTexAll();
    event_set_manager(calc_manager);
    event_set("ClothCalc", cloth_calc_task, 0, 5);
    event_set_manager(disp_manager);
    event_set("ClothDisp", cloth_disp_task, 0, 5);
    cloth_test_mode = 1;
    d = cloth_test_models[cloth_test_file_index].model_count;
    idx = (cloth_test_model_index + d) % d;
    cloth_test_model_index = idx;
    obj = (u32 *)cloth_test_archive->entries[idx].model;
    if (obj != 0 && (obj[1] & 0x10)) {
        cloth_build_mesh(obj);
    }
}








/* F-Zero AX's counterpart (main.dol 80109ef0) reads these state words as separate globals too. The pad tests are
 * PAD_BIT, as in cloth_disp_task: retail loads the pad word again after the `^= 1` store. */
void cloth_calc_task(void *context) {
    AvModel *obj;
    ModelVertex *vertices;
    obj = cloth_test_archive->entries[cloth_test_model_index].model;
    if (obj == NULL) {
        return;
    }
    vertices = av_disp_get_effective_vertices(obj);
    if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_Z)) {
        cloth_test_state ^= 1;
    }
    if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_UP)) {
        cloth_test_mode = (cloth_test_mode + 4) % 3;
        if (obj->flags & AV_MODEL_EFFECTIVE) {
            u32 i;
            u32 j;
            for (i = 0; i < cloth_node_count; i++) {
                cloth_nodes[i].pos = cloth_nodes[i].rest_pos;
                for (j = 0; j < cloth_nodes[i].vertex_count; j++) {
                    vertices[cloth_nodes[i].vertex_indices[j]].pos = cloth_nodes[i].pos;
                }
                { Vec3 z = { 0.0f, 0.0f, 0.0f }; cloth_nodes[i].step = z; }
            }
        }
    } else if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_DOWN)) {
        cloth_test_mode = (cloth_test_mode + 2) % 3;
        if (obj->flags & AV_MODEL_EFFECTIVE) {
            u32 i;
            u32 j;
            for (i = 0; i < cloth_node_count; i++) {
                cloth_nodes[i].pos = cloth_nodes[i].rest_pos;
                for (j = 0; j < cloth_nodes[i].vertex_count; j++) {
                    vertices[cloth_nodes[i].vertex_indices[j]].pos = cloth_nodes[i].pos;
                }
                { Vec3 z = { 0.0f, 0.0f, 0.0f }; cloth_nodes[i].step = z; }
            }
        }
    }
    if (obj->flags & AV_MODEL_EFFECTIVE) {
        switch (cloth_test_mode) {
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

void cloth_disp_task(void *context) {
    CameraState *cam;
    AvModelArchive *table;
    AvModel *model;
    AvVertex v[2];
    u32 i;

    cam = free_camera_get();
    table = cloth_test_archive;
    if (table == NULL) {
        return;
    }
    if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_LEFT) || PAD_BIT(pad_any_buttons.pressed.buttons, PAD_RIGHT)) {
        return;
    }
    model = table->entries[cloth_test_model_index].model;
    if (model == NULL) {
        return;
    }
    av_disp_get_effective_vertices(model);
    font_reset();
    font_set_pos(20.0f, 50.0f);
    font_printf("%s", cloth_test_mode_names[cloth_test_mode]);
    debug_text_set_pos_in_cells(3, 3);
    debug_text_printf("Cloth Test [%s] %d\n", cloth_test_models[cloth_test_file_index].name, cloth_test_model_index);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&cam->at);
    mathutil_mtxA_scale_uniform(0.5f);
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(common_models->entries[4].model);
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(model);
    if (!(model->flags & AV_MODEL_EFFECTIVE)) {
        return;
    }
    if (cloth_test_state == 0) {
        return;
    }
    avline_set_line_width(0xC);
    avline_set_blend(1, 1, 1, 0);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_scale_uniform(0.9999f);
    gxutil_load_pos_nrm_mtxA();
    for (i = 0; i < cloth_link_count; i++) {
        v[0].pos = cloth_links[i].a->pos;
        if (cloth_links[i].a->flags & CLOTH_NODE_FIXED) {
            { static const GXColor c = { 0xFF, 0x00, 0x00, 0xFF }; v[0].color = c; }
        } else {
            { static const GXColor c = { 0x00, 0xFF, 0x00, 0xFF }; v[0].color = c; }
        }
        v[1].pos = cloth_links[i].b->pos;
        if (cloth_links[i].b->flags & CLOTH_NODE_FIXED) {
            { static const GXColor c = { 0xFF, 0x00, 0x00, 0xFF }; v[1].color = c; }
        } else {
            { static const GXColor c = { 0x00, 0xFF, 0x00, 0xFF }; v[1].color = c; }
        }
        avline_queue_seg(&v[0], &v[1]);
    }
}



void cloth_free(TaskManager *calc_manager, TaskManager *disp_manager, u32 unused_third_arg, u32 unused_fourth_arg) {
    event_set_manager(calc_manager);
    event_exit();
    event_set_manager(disp_manager);
    event_exit();
    if (cloth_test_textures != NULL) {
        av_load_free_texture_list(cloth_test_textures);
        cloth_test_textures = NULL;
    }
    if (cloth_test_archive != NULL) {
        av_load_free_model_archive(cloth_test_archive);
        cloth_test_archive = NULL;
    }
    if (cloth_nodes != NULL) {
        alloc_free_to_heap(__OSCurrHeap, cloth_nodes, "cloth.c", 257);
        cloth_nodes = NULL;
    }
    if (cloth_links != NULL) {
        alloc_free_to_heap(__OSCurrHeap, cloth_links, "cloth.c", 258);
        cloth_links = NULL;
    }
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


void cloth_build_mesh(void *model) {
    u32 *count;
    u32 i;
    ModelVertex *vertex;
    u32 found;
    CasNode *first;
    CasNode *other;
    u32 link_index;
    CasNode *new_node;
    u32 j;
    u32 k;
    CasNode *node;

    if (model != NULL) {
        if (cloth_nodes != NULL) {
            alloc_free_to_heap(__OSCurrHeap, cloth_nodes, "cloth.c", 281);
            cloth_nodes = NULL;
        }
        if (cloth_links != NULL) {
            alloc_free_to_heap(__OSCurrHeap, cloth_links, "cloth.c", 282);
            cloth_links = NULL;
        }
        count = av_disp_get_effective_header(model);
        vertex = av_disp_get_effective_vertices(model);
        cloth_nodes = alloc_zeroed_from_heap(__OSCurrHeap, *count * sizeof(CasNode), "cloth.c", 287);
        cloth_node_count = 0;
        for (i = 0; i < *count; i++, vertex++) {
            found = -1;
            for (j = 0, node = cloth_nodes; j < cloth_node_count; j++, node++) {
                if (mathutil_vec_distance_sq(&node->pos, &vertex->pos) < 1e-7) {
                    found = j;
                    break;
                }
            }
            if (found != -1) {
                cloth_nodes[found].vertex_indices[cloth_nodes[found].vertex_count] = i;
                cloth_nodes[found].vertex_count++;
            } else {
                new_node = &cloth_nodes[cloth_node_count];
                new_node->pos = new_node->prev_pos = new_node->rest_pos = vertex->pos;
                { Vec3 z = { 0.0f, 0.0f, 0.0f }; new_node->step = z; }
                new_node->flags = vertex->flags;
                new_node->vertex_count = 1;
                mem_util_set(new_node->vertex_indices, 255, 10);
                new_node->vertex_indices[0] = i;
                new_node->weight = -1.0f;
                cloth_node_count++;
            }
        }
        for (k = 0, node = cloth_nodes; k < cloth_node_count; k++, node++) {
            if (node->flags & CLOTH_NODE_FIXED) {
                node->flags = CLOTH_NODE_FIXED;
                node->region = 0;
                node->weight = 0.0f;
            } else if (node->pos.x > 16.95f) {
                node->region = 1;
                if (node->pos.z > 1.95 || node->pos.z < -1.95) {
                    node->flags = CLOTH_NODE_FIXED;
                    node->weight = 0.0f;
                }
                if (node->pos.y > 1.5f) {
                    if (PPC_FABS(node->pos.z) > 0.5 && PPC_FABS(node->pos.z) < 0.6) {
                        node->flags = CLOTH_NODE_FIXED;
                        node->weight = 0.0f;
                    }
                }
            } else if (node->pos.y > 1.5f) {
                node->region = 2;
            } else if (node->pos.z > 0.0f) {
                node->region = 3;
            } else {
                node->region = 4;
            }
        }
        for (i = 0, first = cloth_nodes; i < cloth_node_count; i++, first++) {
            for (j = i + 1, other = cloth_nodes + i + 1; j < cloth_node_count; j++, other++) {
                if (first->region > other->region)
                    cloth_swap_records(first, other, sizeof(CasNode));
            }
        }
        for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
            for (j = i + 1, other = cloth_nodes + i + 1; j < cloth_node_count; j++, other++) {
                if (node->region == other->region && node->pos.y > other->pos.y)
                    cloth_swap_records(node, other, sizeof(CasNode));
            }
        }
        for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
            for (j = i + 1, other = cloth_nodes + i + 1; j < cloth_node_count; j++, other++) {
                if (node->region == other->region && PPC_FABS(node->pos.y - other->pos.y) < 0.0001f &&
                    node->pos.z > other->pos.z)
                    cloth_swap_records(node, other, sizeof(CasNode));
            }
        }
        for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
            for (j = i + 1, other = cloth_nodes + i + 1; j < cloth_node_count; j++, other++) {
                if (node->region == other->region && PPC_FABS(node->pos.y - other->pos.y) < 0.0001f &&
                    PPC_FABS(node->pos.z - other->pos.z) < 0.0001f && node->pos.x > other->pos.x)
                    cloth_swap_records(node, other, sizeof(CasNode));
            }
        }
        cloth_column_count = 0;
        cloth_row_count = 0;
        for (i = 0, node = cloth_nodes; i < cloth_node_count - 1; i++, node++) {
            if (node[0].region == 1 && node[1].region == 1 && PPC_FABS(node[0].pos.y - node[1].pos.y) < 0.0001f) {
                if (PPC_FABS(node[0].pos.y) < 0.0001f && PPC_FABS(node[1].pos.y) < 0.0001f)
                    cloth_column_count++;
                cloth_row_count++;
            }
        }
        cloth_row_count = cloth_row_count / cloth_column_count - 1;
        cloth_link_count = cloth_column_count * (cloth_row_count + 1) + cloth_row_count * (cloth_column_count + 1);
        cloth_links = alloc_zeroed_from_heap(__OSCurrHeap, cloth_link_count * sizeof(CasEdge), "cloth.c", 433);
        link_index = 0;
        for (i = 0, node = cloth_nodes; i < cloth_node_count - 1; i++, node++) {
            if (node[0].region == 1 && node[1].region == 1 && PPC_FABS(node[0].pos.y - node[1].pos.y) < 0.0001f) {
                cloth_links[link_index].a = node;
                cloth_links[link_index].b = node + 1;
                cloth_links[link_index].len_sq = cloth_point_distance_sq(node, node + 1);
                cloth_links[link_index].unread_one = 1.0f;
                cloth_links[link_index].unread_above_one = 1.1f;
                cloth_links[link_index].unread_below_one = 0.95f;
                link_index++;
            }
        }
        for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
            for (j = i + 1, other = cloth_nodes + i + 1; j < cloth_node_count; j++, other++) {
                if (node->region == 1 && other->region == 1 && PPC_FABS(node->pos.z - other->pos.z) < 0.0001f) {
                    cloth_links[link_index].a = node;
                    cloth_links[link_index].b = other;
                    cloth_links[link_index].len_sq = cloth_point_distance_sq(node, other);
                    cloth_links[link_index].unread_one = 1.0f;
                    cloth_links[link_index].unread_above_one = 1.1f;
                    cloth_links[link_index].unread_below_one = 0.95f;
                    link_index++;
                    break;
                }
            }
        }
    }
}

void cloth_swap_records(CasNode *record_a, CasNode *record_b, s32 size) {
    void *swap_buffer = alloc_from_heap(__OSCurrHeap, size, "cloth.c", 561);

    mem_util_copy(swap_buffer, record_a, size);
    mem_util_copy(record_a, record_b, size);
    mem_util_copy(record_b, swap_buffer, size);
    alloc_free_to_heap(__OSCurrHeap, swap_buffer, "cloth.c", 565);
}

f32 cloth_point_distance_sq(CasNode *a, CasNode *b) {
    return cloth_distance_sq(&a->pos, &b->pos);
}


void cloth_update_wave_mode(void) {
    AvModel *obj;
    ModelVertex *vertices;
    u32 i;
    u32 j;

    obj = cloth_test_archive->entries[cloth_test_model_index].model;
    if (obj == NULL) {
        return;
    }
    vertices = av_disp_get_effective_vertices(obj);
    if (obj->flags & AV_MODEL_EFFECTIVE) {
        for (i = 0; i < cloth_node_count; i++) {
            cloth_nodes[i].pos = cloth_nodes[i].rest_pos;
            for (j = 0; j < cloth_nodes[i].vertex_count; j++) {
                vertices[cloth_nodes[i].vertex_indices[j]].pos = cloth_nodes[i].pos;
            }
        }
    }
    for (i = 0; i < cloth_node_count; i++) {
        if (cloth_nodes[i].region == 1 && (cloth_nodes[i].flags & CLOTH_NODE_FIXED) == 0) {
            cloth_nodes[i].pos.x += 0.01 * mathutil_sin((s16)((game_frame_count + i * i) << 8));
            cloth_nodes[i].pos.y += 0.01 * mathutil_sin((s16)(((game_frame_count + i * i + i) << 7) + 0x4000));
            cloth_nodes[i].pos.z += 0.01 * mathutil_sin((s16)((game_frame_count + i * i * i) << 9));
            for (j = 0; j < cloth_nodes[i].vertex_count; j++) {
                vertices[cloth_nodes[i].vertex_indices[j]].pos = cloth_nodes[i].pos;
            }
        }
    }
}








struct ClothArchiveModel;

/* retail .rodata 0x77F8-0x789F ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literal 1.0f (0x7888) */

/* Cloth test mode 1 ("buranburan (dangling) mode" in the mode-name table), run by cloth_calc_task's switch:
 * moves the nodes of kind 1 with bit 0 clear by their y velocity, which drops 0.0027 a step, pulls together the
 * two nodes of each link whose squared length passes len_sq, pushes nodes out to 0.55 from the camera, stores each
 * node's displacement this step in `step` and copies the positions into the model's vertices */
void cloth_update_dangle_mode(void) {
    AvModel *model;
    ModelVertex *out;
    CameraState *cam;
    CasEdge *edge;
    u32 i;
    u32 j;
    CasNode *node;

    model = cloth_test_archive->entries[cloth_test_model_index].model;
    if (model == NULL) {
        return;
    }
    out = av_disp_get_effective_vertices(model);
    for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
        if (node->region == 1 && (node->flags & CLOTH_NODE_FIXED) == 0) {
            node->prev_pos = node->pos;
            node->pos.y += node->step.y - 0.0013611111376020642;
            if (node->pos.y < 0.01f) {
                node->pos.y = 0.01f;
            }
            node->step.y -= 0.0027222224f;
        }
    }
    for (i = 0, edge = cloth_links; i < cloth_link_count; i++, edge++) {
        CasNode *a;
        CasNode *b;
        Vec3 delta;
        f32 length;
        a = edge->a;
        b = edge->b;
        length = cloth_link_delta(&a->pos, &b->pos, &delta);
        if (length - 0.0001f > edge->len_sq) {
            f32 inv, rest_length, stretch, inv_weight, share_a, share_b;
            inv = mathutil_rsqrt_and_sqrt(length, &length);
            rest_length = mathutil_sqrt(edge->len_sq);
            stretch = inv * (length - rest_length);
            length = stretch;
            delta.x *= stretch;
            delta.y *= stretch;
            delta.z *= stretch;
            inv_weight = 1.0f / (a->weight + b->weight);
            share_a = a->weight * inv_weight;
            share_b = b->weight * inv_weight;
            a->pos.x -= delta.x * share_a;
            a->pos.y -= delta.y * share_a;
            a->pos.z -= delta.z * share_a;
            b->pos.x += delta.x * share_b;
            b->pos.y += delta.y * share_b;
            b->pos.z += delta.z * share_b;
        }
    }
    cam = free_camera_get();
    for (i = 0, edge = cloth_links; i < cloth_link_count; i++, edge++) {
        CasNode *a;
        CasNode *b;
        Vec3 from_ball;
        f32 dist_a, dist_b;
        s32 near;
        a = edge->a;
        b = edge->b;
        near = 0;
        dist_a = mathutil_sqrt(cloth_distance_sq(&a->pos, &cam->at));
        dist_b = mathutil_sqrt(cloth_distance_sq(&b->pos, &cam->at));
        if (dist_a < 0.55f || dist_b < 0.55f) {
            near = 1;
        }
        if (near) {
            dist_a = 0.55f / dist_a;
            dist_b = 0.55f / dist_b;
            if ((a->flags & CLOTH_NODE_FIXED) == 0 && dist_a > 1.0f) {
                from_ball.x = a->pos.x - cam->at.x;
                from_ball.y = a->pos.y - cam->at.y;
                from_ball.z = a->pos.z - cam->at.z;
                from_ball.x *= dist_a;
                from_ball.y *= dist_a;
                from_ball.z *= dist_a;
                a->pos.x = from_ball.x + cam->at.x;
                a->pos.y = from_ball.y + cam->at.y;
                a->pos.z = from_ball.z + cam->at.z;
            }
            if ((b->flags & CLOTH_NODE_FIXED) == 0 && dist_b > 1.0f) {
                from_ball.x = b->pos.x - cam->at.x;
                from_ball.y = b->pos.y - cam->at.y;
                from_ball.z = b->pos.z - cam->at.z;
                from_ball.x *= dist_b;
                from_ball.y *= dist_b;
                from_ball.z *= dist_b;
                b->pos.x = from_ball.x + cam->at.x;
                b->pos.y = from_ball.y + cam->at.y;
                b->pos.z = from_ball.z + cam->at.z;
            }
        }
    }
    for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
        node->step.x = node->pos.x - node->prev_pos.x;
        node->step.y = node->pos.y - node->prev_pos.y;
        node->step.z = node->pos.z - node->prev_pos.z;
    }
    for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
        if (node->region == 1 && (node->flags & CLOTH_NODE_FIXED) == 0) {
            for (j = 0; j < node->vertex_count; j++) {
                out[node->vertex_indices[j]].pos = node->pos;
            }
        }
    }
}







struct ClothArchiveModel;


/* retail .rodata 0x77F8-0x78B7 ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literals 0.0f (0x784C) and 1.0f (0x7888) and cloth_update_dangle_mode's constants (0x78A0-0x78B4) */

/* Cloth test mode 2 ("guruguru (spinning) mode (PAD1)" in the mode-name table), run by cloth_calc_task's switch:
 * builds a matrix that turns by port 1's C-stick (pad_axis_values[1].substickX and substickY) between the
 * calls with (16.4, 0.75, 0) and (-16.4, -0.75, 0), steps the nodes of kind 1 with bit 0 clear as mode 1 does,
 * places every other node at its rest_pos through that matrix, applies the links, stores each node's
 * displacement this step in `step` and copies all positions into the model's vertices */
void cloth_update_spin_mode(void) {
    AvModel *model;
    ModelVertex *out;
    CasEdge *edge;
    u32 i;
    u32 j;
    CasNode *node;
    f32 mtx[3][4];

    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(16.4f, 0.75f, 0.0f);
    mathutil_mtxA_rotate_y(32768.0f * pad_axis_values[1].substickX);
    mathutil_mtxA_rotate_z(32768.0f * pad_axis_values[1].substickY);
    mathutil_mtxA_translate_xyz(-16.4f, -0.75f, 0.0f);
    mathutil_mtxA_to_mtx(mtx);
    model = cloth_test_archive->entries[cloth_test_model_index].model;
    if (model == NULL) {
        return;
    }
    out = av_disp_get_effective_vertices(model);
    for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
        if (node->region == 1 && (node->flags & CLOTH_NODE_FIXED) == 0) {
            node->prev_pos = node->pos;
            node->pos.y += node->step.y - 0.0013611111376020642;
            if (node->pos.y < 0.01f) {
                node->pos.y = 0.01f;
            }
            node->step.y -= 0.0027222224f;
        }
    }
    for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
        if (node->region != 1 || (node->flags & CLOTH_NODE_FIXED) != 0) {
            mathutil_mtxA_from_identity();
            mathutil_mtxA_mult_right(mtx);
            mathutil_mtxA_tf_point(&node->rest_pos, &node->pos);
        }
    }
    for (i = 0, edge = cloth_links; i < cloth_link_count; i++, edge++) {
        CasNode *a;
        CasNode *b;
        Vec3 delta;
        f32 length;
        a = edge->a;
        b = edge->b;
        length = cloth_link_delta(&a->pos, &b->pos, &delta);
        if (length - 0.0001f > edge->len_sq) {
            f32 inv, rest_length, stretch, inv_weight, share_a, share_b;
            inv = mathutil_rsqrt_and_sqrt(length, &length);
            rest_length = mathutil_sqrt(edge->len_sq);
            stretch = inv * (length - rest_length);
            length = stretch;
            delta.x *= stretch;
            delta.y *= stretch;
            delta.z *= stretch;
            inv_weight = 1.0f / (a->weight + b->weight);
            share_a = a->weight * inv_weight;
            share_b = b->weight * inv_weight;
            a->pos.x -= delta.x * share_a;
            a->pos.y -= delta.y * share_a;
            a->pos.z -= delta.z * share_a;
            b->pos.x += delta.x * share_b;
            b->pos.y += delta.y * share_b;
            b->pos.z += delta.z * share_b;
        }
    }
    for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
        node->step.x = node->pos.x - node->prev_pos.x;
        node->step.y = node->pos.y - node->prev_pos.y;
        node->step.z = node->pos.z - node->prev_pos.z;
    }
    for (i = 0, node = cloth_nodes; i < cloth_node_count; i++, node++) {
        for (j = 0; j < node->vertex_count; j++) {
            out[node->vertex_indices[j]].pos = node->pos;
        }
    }
}


