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

typedef Vec3 ClothVec;
typedef struct { u8 pad_0[0x4]; u32 flags; u8 pad_8[0x18]; u32 material_offset; } ClothObj;
typedef struct { ClothVec v; u8 pad_C[0x34]; } ClothCalcVertex;
typedef Vec3 ClothLineVec;
typedef struct { ClothLineVec pos; GXColor color; } ClothLineVertex;
typedef struct { u8 pad_0[0x10]; ClothLineVec intr; } ClothCamera;
typedef struct { u32 model_count; char name[0x100]; } ClothTestModel;

/* The cloth test's state (cloth_test_state..8527C below): the model table, the cloth's nodes (0x44 bytes: flags, kind,
 * the number of model vertices on the node and their indices, position, previous and rest position, step, inverse
 * mass) and its links */
typedef struct { u8 pad_0[0x8]; ClothObj **entries; } ClothTable;
typedef struct {
    u8 flags;
    u8 region;
    u8 vertex_count;
    u16 vertex_indices[6];
    ClothVec pos;
    ClothVec prev_pos;
    ClothVec rest_pos;
    ClothVec step;
    f32 weight;
} CasNode;
typedef struct { CasNode *a; CasNode *b; f32 len_sq; f32 unread_one; f32 unread_above_one; f32 unread_below_one; } CasEdge;

typedef struct ClothPoint { u8 pad[0x10]; Vec3 pos; } ClothPoint;
struct ClothVecWords { u32 a[3]; };
struct ClothModel { u8 pad_0[0x4]; u32 flags; u8 pad_8[0x18]; u32 material_offset; };
struct ClothVerticesModel { u8 pad_0[4]; u32 flags; u8 pad_8[0x18]; u32 material_offset; };
struct ClothHeaderModel { u8 pad_0[4]; u32 flags; };
typedef Vec3 ClothDangleVec;
typedef struct { u8 pad_0[0x10]; ClothDangleVec intr; } ClothDangleCamera;
typedef Vec3 ClothSpinVec;

#include "game/pad_state.h"
#include "game/game_main.h"

extern void event_exit(void);
extern void av_load_free_model_archive(void *);
extern void av_load_free_texture_list(void *);
extern void *av_disp_get_effective_vertices(void *);
extern void *av_disp_get_effective_header(void *);
extern void debug_text_set_pos_in_cells(s32, s32);
extern void debug_text_printf(const char *, ...);
extern void avline_set_line_width(u8);
extern void avline_set_blend(u32, u32, u32, u32);
extern void avline_queue_seg(ClothLineVertex *, ClothLineVertex *);
extern void *free_camera_get(void);
extern f32 mathutil_sin(u32);
extern f32 mathutil_rsqrt_and_sqrt(f32, f32 *);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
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
void *cloth_test_textures = 0;
ClothTable *cloth_test_archive = 0;
u32 cloth_test_mode = 0;
CasNode *cloth_nodes = 0;
u32 cloth_node_count = 0;
CasEdge *cloth_links = 0;
u32 cloth_link_count = 0;
u32 cloth_column_count = 0;
u32 cloth_row_count = 0;

void cloth_calc_task(void);
void cloth_disp_task(void);
extern void GXInvalidateTexAll(void);
void cloth_build_mesh(void *model);
void cloth_swap_records(uintptr_t record_a, uintptr_t record_b, s32 size);
f32 cloth_point_distance_sq(ClothPoint *a, ClothPoint *b);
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
    sprintf(buf, "test_model/%s/%s.tpl", ((u8 *)cloth_test_models) + 4, ((u8 *)cloth_test_models) + 4);
    cloth_test_textures = av_load_texture_list(buf);
    sprintf(buf, "test_model/%s/%s.gma", ((u8 *)cloth_test_models) + cloth_test_file_index * 0x104 + 4, ((u8 *)cloth_test_models) + cloth_test_file_index * 0x104 + 4);
    cloth_test_archive = (ClothTable *)av_load_model_archive(buf, (void *)cloth_test_textures);
    GXInvalidateTexAll();
    event_set_manager(calc_manager);
    event_set("ClothCalc", (TaskCallback)cloth_calc_task, 0, 5);
    event_set_manager(disp_manager);
    event_set("ClothDisp", (TaskCallback)cloth_disp_task, 0, 5);
    cloth_test_mode = 1;
    d = *(u32 *)(((u8 *)cloth_test_models) + cloth_test_file_index * 0x104);
    idx = (cloth_test_model_index + d) % d;
    cloth_test_model_index = idx;
    obj = (u32 *)((ClothTable *)cloth_test_archive)->entries;
    obj = *(u32 **)((u8 *)obj + idx * 8);
    if (obj != 0 && (obj[1] & 0x10)) {
        cloth_build_mesh(obj);
    }
}








/* F-Zero AX's counterpart (main.dol 80109ef0) reads these state words as separate globals too. The pad tests are
 * PAD_BIT, as in cloth_disp_task: retail loads the pad word again after the `^= 1` store. */
void cloth_calc_task(void) {
ClothObj *obj;
ClothCalcVertex *vertices;
obj = cloth_test_archive->entries[cloth_test_model_index * 2];
if (obj == ((void *)0) ) {
return;
}
vertices = (ClothCalcVertex *)av_disp_get_effective_vertices(obj);
if (PAD_BIT(pad_any_buttons.pressed.buttons, 4)) {
cloth_test_state ^= 1;
}
if (PAD_BIT(pad_any_buttons.pressed.buttons, 3)) {
cloth_test_mode = ((u32)cloth_test_mode + 4) % 3;
if (obj->flags & 0x10) {
u32 i;
u32 j;
for (i = 0; i < cloth_node_count; i++) {
cloth_nodes[i].pos = cloth_nodes[i].rest_pos;
for (j = 0; j < cloth_nodes[i].vertex_count; j++) {
vertices[cloth_nodes[i].vertex_indices[j]].v = cloth_nodes[i].pos;
}
{ ClothVec z = { 0.0f, 0.0f, 0.0f }; cloth_nodes[i].step = z; }
}
}
} else if (PAD_BIT(pad_any_buttons.pressed.buttons, 2)) {
cloth_test_mode = ((u32)cloth_test_mode + 2) % 3;
if (obj->flags & 0x10) {
u32 i;
u32 j;
for (i = 0; i < cloth_node_count; i++) {
cloth_nodes[i].pos = cloth_nodes[i].rest_pos;
for (j = 0; j < cloth_nodes[i].vertex_count; j++) {
vertices[cloth_nodes[i].vertex_indices[j]].v = cloth_nodes[i].pos;
}
{ ClothVec z = { 0.0f, 0.0f, 0.0f }; cloth_nodes[i].step = z; }
}
}
}
if (obj->flags & 0x10) {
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

void cloth_disp_task(void) {
    ClothCamera *cam;
    ClothTable *table;
    ClothObj *model;
    ClothLineVertex v[2];
    u32 i;

    cam = free_camera_get();
    table = cloth_test_archive;
    if (table == NULL) {
        return;
    }
    if (PAD_BIT(pad_any_buttons.pressed.buttons, 0) || PAD_BIT(pad_any_buttons.pressed.buttons, 1)) {
        return;
    }
    model = table->entries[cloth_test_model_index * 2];
    if (model == NULL) {
        return;
    }
    av_disp_get_effective_vertices( (ClothObj *)(ClothObj *)(model));
    font_reset();
    font_set_pos(20.0f, 50.0f);
    font_printf("%s", cloth_test_mode_names[cloth_test_mode]);
    debug_text_set_pos_in_cells(3, 3);
    debug_text_printf("Cloth Test [%s] %d\n", cloth_test_models[cloth_test_file_index].name, cloth_test_model_index);
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&cam->intr);
    mathutil_mtxA_scale_uniform(0.5f);
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(common_models->entries[4].model);
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(model);
    if (!(model->flags & 0x10)) {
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
        if (cloth_links[i].a->flags & 1) {
            { static const GXColor c = { 0xFF, 0x00, 0x00, 0xFF }; v[0].color = c; }
        } else {
            { static const GXColor c = { 0x00, 0xFF, 0x00, 0xFF }; v[0].color = c; }
        }
        v[1].pos = cloth_links[i].b->pos;
        if (cloth_links[i].b->flags & 1) {
            { static const GXColor c = { 0xFF, 0x00, 0x00, 0xFF }; v[1].color = c; }
        } else {
            { static const GXColor c = { 0x00, 0xFF, 0x00, 0xFF }; v[1].color = c; }
        }
        avline_queue_seg(&v[0], &v[1]);
    }
}



void cloth_free(TaskManager *calc_manager, TaskManager *disp_manager, u32 unused_third_arg, u32 unused_fourth_arg) {
    uintptr_t textures;
    uintptr_t archive;
    uintptr_t nodes;
    uintptr_t links;
    event_set_manager(calc_manager);
    event_exit();
    event_set_manager(disp_manager);
    event_exit();
    textures = (uintptr_t)cloth_test_textures;
    if (textures != 0) {
    av_load_free_texture_list((void *)textures);
    cloth_test_textures = 0;
    }
    archive = (uintptr_t)cloth_test_archive;
    if (archive != 0) {
    av_load_free_model_archive((void *)archive);
    cloth_test_archive = 0;
    }
    nodes = (uintptr_t)cloth_nodes;
    if (nodes != 0) {
    alloc_free_to_heap(__OSCurrHeap, (void *)nodes, "cloth.c", 257);
    cloth_nodes = 0;
    }
    links = (uintptr_t)cloth_links;
    if (links != 0) {
    alloc_free_to_heap(__OSCurrHeap, (void *)links, "cloth.c", 258);
    cloth_links = 0;
    }
}








/* Preserve the ordered accesses of the chained vector copies. */
static inline void cloth_copy_vec(struct ClothVecWords *dst, const struct ClothVecWords *src) {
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

struct ClothModelVertex { u8 pad_0[0x35]; u8 cloth_flags; };

void cloth_build_mesh(void *model) {
    uintptr_t scratch_word;
    uintptr_t vertex_index_or_node;
    uintptr_t vertex_or_index;
    f64 epsilon;
    f64 scratch;
    uintptr_t new_node_or_index;
    u32 *count;
    uintptr_t sort_node;
    u32 link_index;
    uintptr_t old_nodes;
    uintptr_t old_links;
    u32 k;
    intptr_t found_index;
    uintptr_t other_index;
    uintptr_t search_node;
    uintptr_t nodes;
    f32 len_sq;
    f32 link_over_unit;
    uintptr_t found_node;
    u32 node_offset;
    uintptr_t node;
    u32 i;
    f32 scratch_float;
    f64 limit_z;
    uintptr_t first_node;
    uintptr_t y_node;
    uintptr_t z_node;
    uintptr_t x_node;
    f64 tolerance;
    u32 node_count;
    uintptr_t row_node;
    f32 next_y;
    f32 y;
    u32 column_count;
    u32 row_count;
    u32 total_links;
    f32 row_y;
    uintptr_t next_node;
    uintptr_t links;
    f32 link_unit;
    uintptr_t column_node;
    uintptr_t column_node_index;
    f32 column_link_unit;
    if (model != 0) {
        old_nodes = (uintptr_t)cloth_nodes;
        if (old_nodes != 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)old_nodes, "cloth.c", 281);
            cloth_nodes = 0;
        }
        old_links = (uintptr_t)cloth_links;
        if (old_links != 0) {
            alloc_free_to_heap(__OSCurrHeap, (void *)old_links, "cloth.c", 282);
            cloth_links = 0;
        }
        count = av_disp_get_effective_header((struct ClothHeaderModel *)model);
        vertex_or_index = (uintptr_t)av_disp_get_effective_vertices( (struct Obj1024F8 *)((struct ClothVerticesModel *)model));
        cloth_nodes = (CasNode *)
            alloc_zeroed_from_heap(__OSCurrHeap, *count * 68, "cloth.c", 287);
        epsilon = 1e-07;
        vertex_index_or_node = 0;
        cloth_node_count = 0;
        while (vertex_index_or_node < *count) {
            nodes = (uintptr_t)cloth_nodes;
            scratch_word = cloth_node_count;
            found_index = -1;
            search_node = nodes;
            for (other_index = 0; other_index < scratch_word; other_index++, search_node += 68) {
                if (mathutil_vec_distance_sq((Vec3 *)(search_node + 16), (Vec3 *)vertex_or_index) < epsilon) {
                    found_index = other_index;
                    break;
                }
            }
            if ((found_index + 0x10000U) != 65535) {
                found_node = nodes + found_index * 68;
                scratch_word = ((CasNode *)found_node)->vertex_count << 1;
                ((CasNode *)found_node)->vertex_indices[((CasNode *)found_node)->vertex_count] = vertex_index_or_node;
                ((CasNode *)((u8 *)cloth_nodes + found_index * 68))->vertex_count++;
            } else {
                node_offset = (u32)(scratch_word * 68);
                new_node_or_index = nodes + node_offset;
                cloth_copy_vec((struct ClothVecWords *)(new_node_or_index + 40), (struct ClothVecWords *)vertex_or_index);
                cloth_copy_vec((struct ClothVecWords *)(new_node_or_index + 28), (struct ClothVecWords *)(new_node_or_index + 40));
                cloth_copy_vec((struct ClothVecWords *)(new_node_or_index + 16), (struct ClothVecWords *)(new_node_or_index + 28));
                { struct ClothVecWords z = { 0, 0, 0 }; cloth_copy_vec((struct ClothVecWords *)(new_node_or_index + 52), &z); }
                ((CasNode *)new_node_or_index)->flags = ((struct ClothModelVertex *)vertex_or_index)->cloth_flags;
                ((CasNode *)new_node_or_index)->vertex_count = 1;
                mem_util_set((void *)(new_node_or_index + 4), 255, 10);
                ((CasNode *)new_node_or_index)->vertex_indices[0] = vertex_index_or_node;
                ((CasNode *)new_node_or_index)->weight = -1.0f;
                cloth_node_count++;
            }
            vertex_index_or_node++;
            vertex_or_index += 64;
        }
        node = (uintptr_t)cloth_nodes;
        i = 0;
        while (i < cloth_node_count) {
            if ((((CasNode *)node)->flags & 1) != 0) {
                ((CasNode *)node)->flags = 1;
                scratch_float = 0.0f;
                ((CasNode *)node)->region = 0;
                ((CasNode *)node)->weight = scratch_float;
            } else if (((CasNode *)node)->pos.x > 16.95f) {
                limit_z = 1.95;
                ((CasNode *)node)->region = 1;
                scratch = ((CasNode *)node)->pos.z;
                if (scratch > limit_z || scratch < -1.95) {
                    scratch_float = 0.0f;
                    ((CasNode *)node)->flags = 1;
                    ((CasNode *)node)->weight = scratch_float;
                }
                if (((CasNode *)node)->pos.y > 1.5f) {
                    scratch = PPC_FABS(((CasNode *)node)->pos.z);
                    if (scratch > 0.5 && scratch < 0.6) {
                        scratch_float = 0.0f;
                        ((CasNode *)node)->flags = 1;
                        ((CasNode *)node)->weight = scratch_float;
                    }
                }
            } else if (((CasNode *)node)->pos.y > 1.5f) {
                ((CasNode *)node)->region = 2;
            } else if (((CasNode *)node)->pos.z > 0.0f) {
                ((CasNode *)node)->region = 3;
            } else {
                ((CasNode *)node)->region = 4;
            }
            i++;
            node += 68;
        }
        vertex_or_index = 0;
        first_node = (uintptr_t)cloth_nodes;
        while (vertex_or_index < cloth_node_count) {
            other_index = vertex_or_index + 1;
            sort_node = (uintptr_t)cloth_nodes + vertex_or_index * 68 + 68;
            while (other_index < cloth_node_count) {
                if (((CasNode *)first_node)->region > ((CasNode *)sort_node)->region)
                    cloth_swap_records(first_node, sort_node, 68);
                other_index++;
                sort_node += 68;
            }
            vertex_or_index++;
            first_node += 68;
        }
        vertex_or_index = 0;
        sort_node = (uintptr_t)cloth_nodes;
        while (vertex_or_index < cloth_node_count) {
            y_node = (uintptr_t)cloth_nodes + vertex_or_index * 68 + 68;
            new_node_or_index = vertex_or_index + 1;
            while (new_node_or_index < cloth_node_count) {
                if (((CasNode *)sort_node)->region == ((CasNode *)y_node)->region &&
                    ((CasNode *)sort_node)->pos.y > ((CasNode *)y_node)->pos.y)
                    cloth_swap_records(sort_node, y_node, 68);
                new_node_or_index++;
                y_node += 68;
            }
            vertex_or_index++;
            sort_node += 68;
        }
        vertex_or_index = 0;
        sort_node = (uintptr_t)cloth_nodes;
        epsilon = 0.00009999999747378752;
        while (vertex_or_index < cloth_node_count) {
            z_node = (uintptr_t)cloth_nodes + vertex_or_index * 68 + 68;
            new_node_or_index = vertex_or_index + 1;
            while (new_node_or_index < cloth_node_count) {
                if (((CasNode *)sort_node)->region == ((CasNode *)z_node)->region &&
                    PPC_FABS((((CasNode *)sort_node)->pos.y - ((CasNode *)z_node)->pos.y)) < epsilon &&
                    ((CasNode *)sort_node)->pos.z > ((CasNode *)z_node)->pos.z)
                    cloth_swap_records(sort_node, z_node, 68);
                new_node_or_index++;
                z_node += 68;
            }
            vertex_or_index++;
            sort_node += 68;
        }
        vertex_or_index = 0;
        sort_node = (uintptr_t)cloth_nodes;
        while (vertex_or_index < cloth_node_count) {
            x_node = (uintptr_t)cloth_nodes + vertex_or_index * 68 + 68;
            new_node_or_index = vertex_or_index + 1;
            while (new_node_or_index < cloth_node_count) {
                if (((CasNode *)sort_node)->region == ((CasNode *)x_node)->region) {
                    tolerance = 0.00009999999747378752;
                    if (PPC_FABS((((CasNode *)sort_node)->pos.y - ((CasNode *)x_node)->pos.y)) < tolerance &&
                        PPC_FABS((((CasNode *)sort_node)->pos.z - ((CasNode *)x_node)->pos.z)) < tolerance &&
                        ((CasNode *)sort_node)->pos.x > ((CasNode *)x_node)->pos.x)
                        cloth_swap_records(sort_node, x_node, 68);
                }
                new_node_or_index++;
                x_node += 68;
            }
            vertex_or_index++;
            sort_node += 68;
        }
        node_count = cloth_node_count;
        cloth_column_count = 0;
        row_node = (uintptr_t)cloth_nodes;
        cloth_row_count = 0;
        for (k = 0; k < node_count - 1; k++) {
            if (((CasNode *)row_node)->region == 1 && ((CasNode *)row_node)[1].region == 1) {
                y = ((CasNode *)row_node)->pos.y;
                next_y = ((CasNode *)row_node)[1].pos.y;
                scratch = 0.00009999999747378752;
                if (PPC_FABS((y - next_y)) < scratch) {
                    if (PPC_FABS(y) < scratch && PPC_FABS(next_y) < scratch)
                        cloth_column_count++;
                    cloth_row_count++;
                }
            }
            row_node += 68;
        }
        column_count = cloth_column_count;
        row_count = cloth_row_count / column_count - 1;
        cloth_row_count = row_count;
        total_links = column_count * (row_count + 1) + row_count * (column_count + 1);
        cloth_link_count = total_links;
        cloth_links = (CasEdge *)
            alloc_zeroed_from_heap(__OSCurrHeap, total_links * sizeof(CasEdge), "cloth.c", 433);
        vertex_or_index = 0;
        vertex_index_or_node = (uintptr_t)cloth_nodes;
        link_index = 0;
        while (vertex_or_index < cloth_node_count - 1) {
            if (((CasNode *)vertex_index_or_node)->region == 1 && ((CasNode *)vertex_index_or_node)[1].region == 1) {
                row_y = ((CasNode *)vertex_index_or_node)->pos.y;
                if (PPC_FABS((row_y - ((CasNode *)vertex_index_or_node)[1].pos.y)) < 0.00009999999747378752) {
                    next_node = vertex_index_or_node + 68;
                    cloth_links[link_index].a = (CasNode *)vertex_index_or_node;
                    cloth_links[link_index].b = (CasNode *)next_node;
                    len_sq = cloth_point_distance_sq( (ClothPoint *)vertex_index_or_node, (ClothPoint *)next_node);
                    link_unit = 1.0f;
                    cloth_links[link_index].len_sq = len_sq;
                    link_over_unit = 1.1f;
                    scratch_float = 0.95f;
                    cloth_links[link_index].unread_one = link_unit;
                    cloth_links[link_index].unread_above_one = link_over_unit;
                    cloth_links[link_index].unread_below_one = scratch_float;
                    link_index++;
                }
            }
            vertex_or_index++;
            vertex_index_or_node += 68;
        }
        vertex_or_index = 0;
        vertex_index_or_node = (uintptr_t)cloth_nodes;
        epsilon = 0.00009999999747378752;
        while (vertex_or_index < cloth_node_count) {
            column_node_index = vertex_or_index + 1;
            column_node = (uintptr_t)cloth_nodes + vertex_or_index * 68 + 68;
            for (; column_node_index < cloth_node_count; column_node_index++, column_node += 68) {
                if (((CasNode *)vertex_index_or_node)->region == 1 && ((CasNode *)column_node)->region == 1 &&
                    PPC_FABS((((CasNode *)vertex_index_or_node)->pos.z - ((CasNode *)column_node)->pos.z)) < epsilon) {
                    cloth_links[link_index].a = (CasNode *)vertex_index_or_node;
                    cloth_links[link_index].b = (CasNode *)column_node;
                    len_sq = cloth_point_distance_sq( (ClothPoint *)vertex_index_or_node, (ClothPoint *)column_node);
                    column_link_unit = 1.0f;
                    cloth_links[link_index].len_sq = len_sq;
                    link_over_unit = 1.1f;
                    scratch_float = 0.95f;
                    cloth_links[link_index].unread_one = column_link_unit;
                    cloth_links[link_index].unread_above_one = link_over_unit;
                    cloth_links[link_index].unread_below_one = scratch_float;
                    link_index++;
                    break;
                }
            }
            vertex_or_index++;
            vertex_index_or_node += 68;
        }
    }
}



void cloth_swap_records(uintptr_t record_a, uintptr_t record_b, s32 size) {
    uintptr_t swap_buffer;
    swap_buffer = (uintptr_t)alloc_from_heap(__OSCurrHeap, size, "cloth.c", 561);
    mem_util_copy((void *)swap_buffer, (const void *)record_a, size);
    mem_util_copy((void *)record_a, (const void *)record_b, size);
    mem_util_copy((void *)record_b, (const void *)swap_buffer, size);
    alloc_free_to_heap(__OSCurrHeap, (void *)swap_buffer, "cloth.c", 565);
}


f32 cloth_point_distance_sq(ClothPoint *a, ClothPoint *b) {
    return cloth_distance_sq(&a->pos, &b->pos);
}


struct Slot8 {
    struct ClothModel *ptr;
    u32 pad_4;
};

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} ClothWords3;

typedef struct {
    ClothWords3 v;
    u8 pad[0x34];
} ClothWaveVertex;

typedef struct {
    u8 flags;
    u8 region;
    u8 vertex_count;
    u16 vertex_indices[6];
    ClothWords3 pos;
    u32 prev_pos_x;
    u32 prev_pos_y;
    u32 prev_pos_z;
    ClothWords3 rest_pos;
    u8 pad_34[0x10];
} ClothWaveNode;

typedef struct {
    u8 pad_0[0x10];
    f32 x;
    f32 y;
    f32 z;
} ClothNodePos;


#define ARR ((ClothWaveNode *)cloth_nodes)
#define N (&ARR[i])
#define B ((u8 *)N)
#define NF ((ClothNodePos *)B)

void cloth_update_wave_mode(void) {
    struct Slot8 *tab;
    struct ClothModel *obj;
    ClothWaveVertex *out;
    u32 i;
    u32 j;
    f64 t;

    tab = (struct Slot8 *)cloth_test_archive->entries;
    obj = tab[cloth_test_model_index].ptr;
    if (obj == 0) {
        return;
    }
    out = (ClothWaveVertex *)av_disp_get_effective_vertices(obj);
    if (obj->flags & 0x10) {
        for (i = 0; i < cloth_node_count; i++) {
            ClothWaveNode *n = (ClothWaveNode *)B;
            n->pos = n->rest_pos;
            for (j = 0; j < N->vertex_count; j++) {
                out[N->vertex_indices[j]].v = N->pos;
            }
        }
    }
    for (i = 0; i < cloth_node_count; i++) {
        if (N->region == 1 && (N->flags & 1) == 0) {
            t = 0.01 * mathutil_sin((s16)((game_frame_count + i * i) << 8));
            NF->x += t;
            t = 0.01 * mathutil_sin((s16)(((game_frame_count + i * i + i) << 7) + 0x4000));
            NF->y += t;
            t = 0.01 * mathutil_sin((s16)((game_frame_count + i * i * i) << 9));
            NF->z += t;
            for (j = 0; j < N->vertex_count; j++) {
                out[N->vertex_indices[j]].v = N->pos;
            }
        }
    }
}




typedef struct {
    ClothDangleVec pos;
    u8 pad_C[0x34];
} ClothDangleVertex;


/* cloth_test_state seen from here: node records of 0x44 bytes at unk_18, links of 0x18 bytes at unk_20 */


struct ClothArchiveModel;

/* retail .rodata 0x77F8-0x789F ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literal 1.0f (0x7888) */

/* Cloth test mode 1 ("buranburan (dangling) mode" in the mode-name table), run by cloth_calc_task's switch on unk_14:
 * moves the nodes of kind 1 with bit 0 clear by their y velocity, which drops 0.0027 a step, pulls together the
 * two nodes of each link whose squared length passes unk_8, pushes nodes out to 0.55 from the camera, stores each
 * node's displacement this step in unk_34 and copies the positions into the model's vertices */
void cloth_update_dangle_mode(void) {
    ClothObj *model;
    ClothDangleVertex *out;
    ClothDangleCamera *cam;
    CasEdge *e;
    u32 i;
    u32 j;
    CasNode *n;

    model = cloth_test_archive->entries[cloth_test_model_index * 2];
    if (model == NULL) {
        return;
    }
    out = ((ClothDangleVertex *)av_disp_get_effective_vertices( (struct ClothModel *)(struct ClothArchiveModel *)(model)));
    for (i = 0, n = cloth_nodes; i < cloth_node_count; i++, n++) {
        if (n->region == 1 && (n->flags & 1) == 0) {
            n->prev_pos = n->pos;
            n->pos.y += n->step.y - 0.0013611111376020642;
            if (n->pos.y < 0.01f) {
                n->pos.y = 0.01f;
            }
            n->step.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, e = cloth_links; i < cloth_link_count; i++, e++) {
        CasNode *a;
        CasNode *b;
        Vec3 delta;
        f32 length_or_scale;
        a = e->a;
        b = e->b;
        length_or_scale = cloth_link_delta(&a->pos, &b->pos, &delta);
        if (length_or_scale - 0.0001f > e->len_sq) {
            f32 inv, r, s, k, wa, wb;
            inv = mathutil_rsqrt_and_sqrt(length_or_scale, &length_or_scale);
            r = mathutil_sqrt(e->len_sq);
            s = inv * (length_or_scale - r);
            length_or_scale = s;
            delta.x *= s;
            delta.y *= s;
            delta.z *= s;
            k = 1.0f / (a->weight + b->weight);
            wa = a->weight * k;
            wb = b->weight * k;
            a->pos.x -= delta.x * wa;
            a->pos.y -= delta.y * wa;
            a->pos.z -= delta.z * wa;
            b->pos.x += delta.x * wb;
            b->pos.y += delta.y * wb;
            b->pos.z += delta.z * wb;
        }
    }
    cam = free_camera_get();
    for (i = 0, e = cloth_links; i < cloth_link_count; i++, e++) {
        CasNode *a;
        CasNode *b;
        ClothDangleVec v;
        f32 da, db;
        s32 near;
        a = e->a;
        b = e->b;
        near = 0;
        da = mathutil_sqrt(cloth_distance_sq(&a->pos, &cam->intr));
        db = mathutil_sqrt(cloth_distance_sq(&b->pos, &cam->intr));
        if (da < 0.55f || db < 0.55f) {
            near = 1;
        }
        if (near) {
            da = 0.55f / da;
            db = 0.55f / db;
            if ((a->flags & 1) == 0 && da > 1.0f) {
                v.x = a->pos.x - cam->intr.x;
                v.y = a->pos.y - cam->intr.y;
                v.z = a->pos.z - cam->intr.z;
                v.x *= da;
                v.y *= da;
                v.z *= da;
                a->pos.x = v.x + cam->intr.x;
                a->pos.y = v.y + cam->intr.y;
                a->pos.z = v.z + cam->intr.z;
            }
            if ((b->flags & 1) == 0 && db > 1.0f) {
                v.x = b->pos.x - cam->intr.x;
                v.y = b->pos.y - cam->intr.y;
                v.z = b->pos.z - cam->intr.z;
                v.x *= db;
                v.y *= db;
                v.z *= db;
                b->pos.x = v.x + cam->intr.x;
                b->pos.y = v.y + cam->intr.y;
                b->pos.z = v.z + cam->intr.z;
            }
        }
    }
    for (i = 0, n = cloth_nodes; i < cloth_node_count; i++, n++) {
        n->step.x = n->pos.x - n->prev_pos.x;
        n->step.y = n->pos.y - n->prev_pos.y;
        n->step.z = n->pos.z - n->prev_pos.z;
    }
    for (i = 0, n = cloth_nodes; i < cloth_node_count; i++, n++) {
        if (n->region == 1 && (n->flags & 1) == 0) {
            for (j = 0; j < n->vertex_count; j++) {
                out[n->vertex_indices[j]].pos = n->pos;
            }
        }
    }
}




typedef struct {
    ClothSpinVec pos;
    u8 pad_C[0x34];
} ClothSpinVertex;


/* cloth_test_state seen from here: node records of 0x44 bytes at unk_18, links of 0x18 bytes at unk_20 */

struct ClothArchiveModel;


/* retail .rodata 0x77F8-0x78B7 ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literals 0.0f (0x784C) and 1.0f (0x7888) and cloth_update_dangle_mode's constants (0x78A0-0x78B4) */

/* Cloth test mode 2 ("guruguru (spinning) mode (PAD1)" in the mode-name table), run by cloth_calc_task's switch on
 * unk_14: builds a matrix that turns by port 1's C-stick (pad_axis_values[1].substickX and substickY) between the
 * calls with (16.4, 0.75, 0) and (-16.4, -0.75, 0), steps the nodes of kind 1 with bit 0 clear as mode 1 does,
 * places every other node at its unk_28 point through that matrix, applies the links, stores each node's
 * displacement this step in unk_34 and copies all positions into the model's vertices */
void cloth_update_spin_mode(void) {
    ClothObj *model;
    ClothSpinVertex *out;
    CasEdge *e;
    u32 i;
    u32 j;
    CasNode *n;
    f32 mtx[3][4];

    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(16.4f, 0.75f, 0.0f);
    mathutil_mtxA_rotate_y(32768.0f * pad_axis_values[1].substickX);
    mathutil_mtxA_rotate_z(32768.0f * pad_axis_values[1].substickY);
    mathutil_mtxA_translate_xyz(-16.4f, -0.75f, 0.0f);
    mathutil_mtxA_to_mtx(mtx);
    model = cloth_test_archive->entries[cloth_test_model_index * 2];
    if (model == NULL) {
        return;
    }
    out = ((ClothSpinVertex *)av_disp_get_effective_vertices( (struct ClothModel *)(struct ClothArchiveModel *)(model)));
    for (i = 0, n = cloth_nodes; i < cloth_node_count; i++, n++) {
        if (n->region == 1 && (n->flags & 1) == 0) {
            n->prev_pos = n->pos;
            n->pos.y += n->step.y - 0.0013611111376020642;
            if (n->pos.y < 0.01f) {
                n->pos.y = 0.01f;
            }
            n->step.y -= 0.0027222223579883575f;
        }
    }
    for (i = 0, n = cloth_nodes; i < cloth_node_count; i++, n++) {
        if (n->region != 1 || (n->flags & 1) != 0) {
            mathutil_mtxA_from_identity();
            mathutil_mtxA_mult_right(mtx);
            mathutil_mtxA_tf_point(&n->rest_pos, &n->pos);
        }
    }
    for (i = 0, e = cloth_links; i < cloth_link_count; i++, e++) {
        CasNode *a;
        CasNode *b;
        Vec3 delta;
        f32 length_or_scale;
        a = e->a;
        b = e->b;
        length_or_scale = cloth_link_delta(&a->pos, &b->pos, &delta);
        if (length_or_scale - 0.0001f > e->len_sq) {
            f32 inv, r, s, k, wa, wb;
            inv = mathutil_rsqrt_and_sqrt(length_or_scale, &length_or_scale);
            r = mathutil_sqrt(e->len_sq);
            s = inv * (length_or_scale - r);
            length_or_scale = s;
            delta.x *= s;
            delta.y *= s;
            delta.z *= s;
            k = 1.0f / (a->weight + b->weight);
            wa = a->weight * k;
            wb = b->weight * k;
            a->pos.x -= delta.x * wa;
            a->pos.y -= delta.y * wa;
            a->pos.z -= delta.z * wa;
            b->pos.x += delta.x * wb;
            b->pos.y += delta.y * wb;
            b->pos.z += delta.z * wb;
        }
    }
    for (i = 0, n = cloth_nodes; i < cloth_node_count; i++, n++) {
        n->step.x = n->pos.x - n->prev_pos.x;
        n->step.y = n->pos.y - n->prev_pos.y;
        n->step.z = n->pos.z - n->prev_pos.z;
    }
    for (i = 0, n = cloth_nodes; i < cloth_node_count; i++, n++) {
        for (j = 0; j < n->vertex_count; j++) {
            out[n->vertex_indices[j]].pos = n->pos;
        }
    }
}


