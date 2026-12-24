#include "types.h"
#include "rel/main_rel/load_handle.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "dol/av_material.h"
#include "dol/av_model.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "psvec_set_xyz.h"






typedef struct {
    AvModelArchive *archive;
    u32 unused_word;
} ColiModelSet;






















extern void av_copy_memset_lc(void *, int, u32);
extern void background_load_skeletons(CourseObject *objects, s32 count);
extern void background_free_skeletons(CourseObject *objects, s32 count);
extern u8 som_lz_header[32];
extern f32 enemy_ctrl_line_step;
extern f32 enemy_ctrl_line_scale;

void stcoli_adjust_node_ptrs(CourseTrackNode *node, intptr_t base);
void stcoli_patch_sect_joins(s32 index);

CourseFile *stcoli_data;
CourseCellState *stcoli_cell_states;

static s8 stcoli_debug_course = -1;

u8 stcoli_pad_1[24];

static inline AvModel *stcoli_find_model(CourseModelLod *elem, ColiModelSet **list) {
    u8 *str;
    ColiModelSet **tab;
    u8 *name;
    s32 k;
    s32 isMV;
    str = (u8 *)elem->name;
    for (tab = list; tab[0] != 0; tab++) {
        if (tab[0]->archive == 0) {
            continue;
        }
        k = 0;
        for (; k < (s32)tab[0]->archive->count; k++) {
            name = (u8 *)tab[0]->archive->entries[k].name;
            isMV = 0;
            if (name[0] == 'M' && name[1] == 'V' && name[2] == '_') {
                isMV = 1;
            }
            if ((isMV && strcmp((char *)name + 3, (char *)str) == 0) || (!isMV && strcmp((char *)name, (char *)str) == 0)) {
                return tab[0]->archive->entries[k].model;
            }
        }
    }
    return 0;
}

void stcoli_bind_groups(ColiModelSet **model_sets) {
    AvTexture *bits;
    u16 *idx;
    AvMaterial *material;
    s32 n;
    s32 i;
    AvModel *found;
    CourseModelSet *g;
    CourseModelLod *e;
    s32 j;
    g = stcoli_data->model_sets;
    for (i = 0; i < stcoli_data->model_set_count; i++, g++) {
        e = g->lods;
        for (j = 0; j < g->count; j++, e++) {
            e->model = found = stcoli_find_model(e, model_sets);
            if (found != 0 && found->opaqueCount == 1 && found->translucentCount == 0) {
                bits = (AvTexture *)(found + 1);
                material = (AvMaterial *)((u8 *)found + found->materialOffset);
                n = material->textureCount;
                idx = material->textures;
                for (; n > 0; n--) {
                    if (bits[*idx].flags & 1) {
                        e->flags |= 0x10;
                    } else {
                        e->flags |= 8;
                    }
                    idx++;
                }
            }
        }
    }
}

void stcoli_adjust_node_ptrs(CourseTrackNode *node, intptr_t base) {
    CourseTrackCurves *curves;

    if (node->curves != 0) {
        node->curves = (CourseTrackCurves *)((u8 *)node->curves + base);
    }
    if (node->wall_frame != 0) {
        node->wall_frame = (CourseWallFrame *)((u8 *)node->wall_frame + base);
    }
    if (node->children != 0) {
        node->children = (CourseTrackNode *)((u8 *)node->children + base);
    }

    curves = node->curves;
    if (curves->scale_x_keys != 0) {
        curves->scale_x_keys = (BackgroundCurveKey *)((u8 *)curves->scale_x_keys + base);
    }
    if (curves->scale_y_keys != 0) {
        curves->scale_y_keys = (BackgroundCurveKey *)((u8 *)curves->scale_y_keys + base);
    }
    if (curves->scale_z_keys != 0) {
        curves->scale_z_keys = (BackgroundCurveKey *)((u8 *)curves->scale_z_keys + base);
    }
    if (curves->rot_x_keys != 0) {
        curves->rot_x_keys = (BackgroundCurveKey *)((u8 *)curves->rot_x_keys + base);
    }
    if (curves->rot_y_keys != 0) {
        curves->rot_y_keys = (BackgroundCurveKey *)((u8 *)curves->rot_y_keys + base);
    }
    if (curves->rot_z_keys != 0) {
        curves->rot_z_keys = (BackgroundCurveKey *)((u8 *)curves->rot_z_keys + base);
    }
    if (curves->pos_x_keys != 0) {
        curves->pos_x_keys = (BackgroundCurveKey *)((u8 *)curves->pos_x_keys + base);
    }
    if (curves->pos_y_keys != 0) {
        curves->pos_y_keys = (BackgroundCurveKey *)((u8 *)curves->pos_y_keys + base);
    }
    if (curves->pos_z_keys != 0) {
        curves->pos_z_keys = (BackgroundCurveKey *)((u8 *)curves->pos_z_keys + base);
    }

    if (node->child_count > 0) {
        s32 i;
        CourseTrackNode *entry = node->children;
        for (i = 0; i < node->child_count; entry += 1) {
            stcoli_adjust_node_ptrs(entry, base);
            i++;
        }
    }
}

#define OFFSET_TO_PTR(base, offset) (void *)((uintptr_t)(offset) + (uintptr_t)(base))

static inline void adjust_anim_ptrs(BackgroundCurve **pAnim, CourseFile *base) {
    *pAnim = OFFSET_TO_PTR(base, *pAnim);
    if ((*pAnim)[0].keys != NULL)
        (*pAnim)[0].keys = OFFSET_TO_PTR(base, (*pAnim)[0].keys);
    if ((*pAnim)[1].keys != NULL)
        (*pAnim)[1].keys = OFFSET_TO_PTR(base, (*pAnim)[1].keys);
    if ((*pAnim)[2].keys != NULL)
        (*pAnim)[2].keys = OFFSET_TO_PTR(base, (*pAnim)[2].keys);
    if ((*pAnim)[3].keys != NULL)
        (*pAnim)[3].keys = OFFSET_TO_PTR(base, (*pAnim)[3].keys);
    if ((*pAnim)[4].keys != NULL)
        (*pAnim)[4].keys = OFFSET_TO_PTR(base, (*pAnim)[4].keys);
    if ((*pAnim)[5].keys != NULL)
        (*pAnim)[5].keys = OFFSET_TO_PTR(base, (*pAnim)[5].keys);
}

static inline void adjust_object_anim(CourseObjectAnim **pAnim, CourseFile *base) {
    *pAnim = OFFSET_TO_PTR(base, *pAnim);
    if ((*pAnim)->scale[0].keys != NULL) (*pAnim)->scale[0].keys = OFFSET_TO_PTR(base, (*pAnim)->scale[0].keys);
    if ((*pAnim)->scale[1].keys != NULL) (*pAnim)->scale[1].keys = OFFSET_TO_PTR(base, (*pAnim)->scale[1].keys);
    if ((*pAnim)->scale[2].keys != NULL) (*pAnim)->scale[2].keys = OFFSET_TO_PTR(base, (*pAnim)->scale[2].keys);
    if ((*pAnim)->rot[0].keys != NULL) (*pAnim)->rot[0].keys = OFFSET_TO_PTR(base, (*pAnim)->rot[0].keys);
    if ((*pAnim)->rot[1].keys != NULL) (*pAnim)->rot[1].keys = OFFSET_TO_PTR(base, (*pAnim)->rot[1].keys);
    if ((*pAnim)->rot[2].keys != NULL) (*pAnim)->rot[2].keys = OFFSET_TO_PTR(base, (*pAnim)->rot[2].keys);
    if ((*pAnim)->pos[0].keys != NULL) (*pAnim)->pos[0].keys = OFFSET_TO_PTR(base, (*pAnim)->pos[0].keys);
    if ((*pAnim)->pos[1].keys != NULL) (*pAnim)->pos[1].keys = OFFSET_TO_PTR(base, (*pAnim)->pos[1].keys);
    if ((*pAnim)->pos[2].keys != NULL) (*pAnim)->pos[2].keys = OFFSET_TO_PTR(base, (*pAnim)->pos[2].keys);
    if ((*pAnim)->visible.keys != NULL) (*pAnim)->visible.keys = OFFSET_TO_PTR(base, (*pAnim)->visible.keys);
    if ((*pAnim)->transparency.keys != NULL) (*pAnim)->transparency.keys = OFFSET_TO_PTR(base, (*pAnim)->transparency.keys);
}

static inline void adjust_object_motion(CourseObjectMotion **pPtrs, CourseFile *base) {
    *pPtrs = OFFSET_TO_PTR(base, *pPtrs);
    if ((*pPtrs)->uv_scroll[0] != NULL) (*pPtrs)->uv_scroll[0] = (void *)((uintptr_t)base + (uintptr_t)(*pPtrs)->uv_scroll[0]);
    if ((*pPtrs)->uv_scroll[1] != NULL) (*pPtrs)->uv_scroll[1] = (void *)((uintptr_t)base + (uintptr_t)(*pPtrs)->uv_scroll[1]);
    if ((*pPtrs)->uv_scroll[2] != NULL) (*pPtrs)->uv_scroll[2] = (void *)((uintptr_t)base + (uintptr_t)(*pPtrs)->uv_scroll[2]);
    if ((*pPtrs)->uv_scroll[3] != NULL) (*pPtrs)->uv_scroll[3] = (void *)((uintptr_t)base + (uintptr_t)(*pPtrs)->uv_scroll[3]);
}

static inline void adjust_object_skeleton(CourseObjectSkeleton **pC, CourseFile *base) {
    *pC = OFFSET_TO_PTR(base, *pC);
    if ((*pC)->ranges != NULL) (*pC)->ranges = OFFSET_TO_PTR(base, (*pC)->ranges);
}

#define RELOC(field) if ((field) != NULL) (field) = OFFSET_TO_PTR(stcoli_data, (field))

static inline void init_runtimes(void) {
    u32 saved;
    CourseCellState *rt = stcoli_cell_states;
    CourseCell *obj;
    s32 i;

        for (i = 0, obj = stcoli_data->cells; i < stcoli_data->cell_count; i++, obj++, rt++) {
            saved = rt->kept_on_reset;
            mem_util_set(rt, 0, sizeof(CourseCellState));
            rt->kept_on_reset = saved;
            rt->pos.x = obj->pos.x;
            rt->pos.y = obj->pos.y;
            rt->pos.z = obj->pos.z;
            rt->previous_offset.x = obj->pos.x - obj->origin.x;
            rt->previous_offset.y = obj->pos.y - obj->origin.y;
            rt->previous_offset.z = obj->pos.z - obj->origin.z;
            rt->rot_x = obj->rot_x;
            rt->rot_y = obj->rot_y;
            rt->rot_z = obj->rot_z;
            rt->previous_rot_x = obj->rot_x;
            rt->previous_rot_y = obj->rot_y;
            rt->previous_rot_z = obj->rot_z;
            mathutil_mtxA_from_identity();
            mathutil_mtxA_to_mtx(rt->matrix);
            mathutil_mtxA_translate_neg(&obj->origin.x);
            mathutil_mtxA_to_mtx(rt->previous_matrix);
            if (obj->extra != NULL) {
                rt->radius = obj->extra->radius;
            }
            rt->flags |= obj->flags;
        }
}

void stcoli_load(s32 course, s32 load_skeletons) {
    char path[32];
    LoadHandle file;
    u32 compSize;
    u32 uncompSize;
    void *compData;
    void *uncompData;
    s32 i;

    if (stcoli_debug_course != -1) {
        course = stcoli_debug_course;
        stcoli_debug_course = -1;
    }
    sprintf((void *)path, (void *)("stage/COLI_COURSE%02d.lz"), course);
    if (load_open(path, &file) == 0) {
        load_open("stage/COLI_COURSE01.lz", &file);
    }
    load_read(&file, som_lz_header, 0x20, 0);
    compSize = (PPC_LWBRX(som_lz_header, 0) + 0x27) & ~0x1F;
    uncompSize = (PPC_LWBRX(som_lz_header, 4) + 0x1F) & ~0x1F;
    uncompData = alloc_from_heap(__OSCurrHeap, uncompSize, "stcoli.c", 0x181);
    compData = alloc_from_heap(__OSCurrHeap, compSize, "stcoli.c", 0x182);
    if (load_read(&file, compData, compSize, 0) < 0) {
        OSPanic((void *)("stcoli.c"), 0x184, (void *)("cannot Read"));
    }
    if (load_close(&file) == 0) {
        OSPanic((void *)("stcoli.c"), 0x185, (void *)("cannot Close"));
    }
    som_decode_mem(compData, uncompData);
    alloc_free_to_heap(__OSCurrHeap, compData, "stcoli.c", 0x189);

    stcoli_data = uncompData;
    if (stcoli_data->segments != NULL) {
        CourseSegment *model;
        void *prev = NULL;

        RELOC(stcoli_data->segments);
        for (i = 0, model = stcoli_data->segments; i < stcoli_data->segment_count; i++, model++) {
            RELOC(model->checkpoints);
            RELOC(model->track);
            if (prev != model->track) {
                stcoli_adjust_node_ptrs(model->track, (intptr_t)stcoli_data);
            }
            prev = model->track;
        }
    }
    RELOC(stcoli_data->cpu_zone_list);
    stcoli_data->cells = OFFSET_TO_PTR(stcoli_data, stcoli_data->cells);
    {
        CourseCell *obj;

        for (i = 0, obj = stcoli_data->cells; i < stcoli_data->cell_count; i++, obj++) {
            s32 j;

            if (0.0f == obj->start && 0.0f == obj->end) {
                obj->start = stcoli_data->start;
                obj->end = stcoli_data->end;
            }
            if (obj->anim != NULL) {
                adjust_anim_ptrs(&obj->anim, stcoli_data);
            }
            RELOC(obj->triangles);
            for (j = 0; j < 14; j++) {
                if (obj->triangle_grids[j] != NULL) {
                    s32 k;
                    s16 **q;

                    obj->triangle_grids[j] = OFFSET_TO_PTR(stcoli_data, obj->triangle_grids[j]);
                    for (k = 0, q = obj->triangle_grids[j]; k < obj->columns * obj->rows; k++, q++) {
                        RELOC(*q);
                    }
                }
            }
            RELOC(obj->quads);
            for (j = 0; j < 14; j++) {
                if (obj->quad_grids[j] != NULL) {
                    s32 k;
                    s16 **q;

                    obj->quad_grids[j] = OFFSET_TO_PTR(stcoli_data, obj->quad_grids[j]);
                    for (k = 0, q = obj->quad_grids[j]; k < obj->columns * obj->rows; k++, q++) {
                        RELOC(*q);
                    }
                }
            }
            RELOC(obj->first_relocated_ptr);
            RELOC(obj->second_relocated_ptr);
            RELOC(obj->third_relocated_ptr);
            RELOC(obj->fourth_relocated_ptr);
            RELOC(obj->instances);
            RELOC(obj->models);
            RELOC(obj->extra);
            RELOC(obj->fifth_relocated_ptr);
            for (j = 0; j < 2; j++) {
                RELOC(obj->uv_scroll[j * 2]);
                RELOC(obj->uv_scroll[j * 2 + 1]);
            }
        }
    }
    RELOC(stcoli_data->relocated_ptr_20);
    RELOC(stcoli_data->min_y);
    RELOC(stcoli_data->relocated_ptr_2C);
    RELOC(stcoli_data->relocated_ptr_3C);
    RELOC(stcoli_data->relocated_ptr_44);
    RELOC(stcoli_data->model_records);
    for (i = 0; i < stcoli_data->model_record_count; i++) {
        stcoli_data->model_records[i].models = OFFSET_TO_PTR(stcoli_data, stcoli_data->model_records[i].models);
    }
    RELOC(stcoli_data->words);
    for (i = 0; i < stcoli_data->word_count; i++) {
        stcoli_data->words[i] = OFFSET_TO_PTR(stcoli_data, stcoli_data->words[i]);
    }
    if (stcoli_data->fog_curves != NULL) {
        BackgroundCurve *anim;

        stcoli_data->fog_curves = OFFSET_TO_PTR(stcoli_data, stcoli_data->fog_curves);
        anim = stcoli_data->fog_curves;
        anim[0].keys = OFFSET_TO_PTR(stcoli_data, anim[0].keys);
        anim[1].keys = OFFSET_TO_PTR(stcoli_data, anim[1].keys);
        anim[2].keys = OFFSET_TO_PTR(stcoli_data, anim[2].keys);
        anim[3].keys = OFFSET_TO_PTR(stcoli_data, anim[3].keys);
        anim[4].keys = OFFSET_TO_PTR(stcoli_data, anim[4].keys);
        anim[5].keys = OFFSET_TO_PTR(stcoli_data, anim[5].keys);
    }
    RELOC(stcoli_data->fog_type);
    RELOC(stcoli_data->recordsA0);
    for (i = 0; i < stcoli_data->recordA0_count; i++) {
        CourseRecordA0 *rec = &stcoli_data->recordsA0[i];

        RELOC(rec->relocated_ptr_0C);
        RELOC(rec->relocated_ptr_14);
        RELOC(rec->relocated_ptr_1C);
    }
    RELOC(stcoli_data->records70);
    for (i = 0; i < stcoli_data->record70_count; i++) {
        CourseRecord70 *rec = &stcoli_data->records70[i];

        rec->relocated_ptr_00 = OFFSET_TO_PTR(stcoli_data, rec->relocated_ptr_00);
        RELOC(rec->relocated_ptr_24);
        RELOC(rec->relocated_ptr_2C);
        RELOC(rec->relocated_ptr_34);
        RELOC(rec->relocated_ptr_3C);
        RELOC(rec->relocated_ptr_44);
        RELOC(rec->relocated_ptr_4C);
        RELOC(rec->relocated_ptr_54);
        if (rec->relocated_ptr_4C != NULL) {
            rec->relocated_ptr_5C = OFFSET_TO_PTR(stcoli_data, rec->relocated_ptr_5C);
        }
    }
    RELOC(stcoli_data->length);
    RELOC(stcoli_data->effect_volumes);
    RELOC(stcoli_data->trigger_volumes);
    RELOC(stcoli_data->spawns);
    RELOC(stcoli_data->gates);
    if (stcoli_data->story_objects != NULL) {
        CourseStoryObject *rec;

        stcoli_data->story_objects = OFFSET_TO_PTR(stcoli_data, stcoli_data->story_objects);
        for (i = 0, rec = stcoli_data->story_objects; i < stcoli_data->story_object_count; i++, rec++) {
            if (rec->anim != NULL) {
                adjust_anim_ptrs(&rec->anim, stcoli_data);
            }
        }
    }
    if (stcoli_data->segment_grid != NULL) {
        s16 **cell;

        stcoli_data->segment_grid = OFFSET_TO_PTR(stcoli_data, stcoli_data->segment_grid);
        for (i = 0, cell = stcoli_data->segment_grid; i < stcoli_data->grid_columns * stcoli_data->grid_rows; i++, cell++) {
            RELOC(*cell);
        }
    }
    if (stcoli_data->objects != NULL) {
        CourseObject *object;

        stcoli_data->objects = OFFSET_TO_PTR(stcoli_data, stcoli_data->objects);
        for (i = 0, object = stcoli_data->objects; i < stcoli_data->object_count; i++, object++) {
            if (object->anim != NULL) {
                adjust_object_anim(&object->anim, stcoli_data);
            }
            if (object->motion != NULL) {
                adjust_object_motion(&object->motion, stcoli_data);
            }
            if (object->skeleton != NULL) {
                adjust_object_skeleton(&object->skeleton, stcoli_data);
            }
            RELOC(object->matrix);
            object->models = OFFSET_TO_PTR(stcoli_data, object->models);
        }
    }
    if (stcoli_data->model_set_count > 0) {
        CourseModelSet *group;

        stcoli_data->model_sets = OFFSET_TO_PTR(stcoli_data, stcoli_data->model_sets);
        for (i = 0, group = stcoli_data->model_sets; i < stcoli_data->model_set_count; i++, group++) {
            CourseModelLod *elem;
            s32 j;

            group->lods = OFFSET_TO_PTR(stcoli_data, group->lods);
            for (j = 0, elem = group->lods; j < group->count; j++, elem++) {
                elem->name = OFFSET_TO_PTR(stcoli_data, elem->name);
            }
            if (group->mesh != NULL) {
                CourseMesh *c;

                group->mesh = OFFSET_TO_PTR(stcoli_data, group->mesh);
                c = group->mesh;
                RELOC(c->triangles);
                RELOC(c->quads);
            }
        }
    }

    stcoli_cell_states = alloc_from_heap(__OSCurrHeap, stcoli_data->cell_count * sizeof(CourseCellState), "stcoli.c", 0x2A7);
    av_copy_memset_lc(stcoli_cell_states, 0, stcoli_data->cell_count * sizeof(CourseCellState));
    init_runtimes();
    if (load_skeletons != 0 && stcoli_data->objects != NULL) {
        background_load_skeletons(stcoli_data->objects, stcoli_data->object_count);
    }
    enemy_ctrl_line_step = *stcoli_data->length / 512.0f;
    enemy_ctrl_line_scale = 512.0f / *stcoli_data->length;
    if (stcoli_data->segments != NULL) {
        stcoli_patch_sect_joins(course);
    }
}
#undef OFFSET_TO_PTR
#undef RELOC

void stcoli_unload(void) {
    if (stcoli_data != NULL) {
        if (stcoli_data->objects != NULL) {
            background_free_skeletons(stcoli_data->objects, stcoli_data->object_count);
        }

        alloc_free_to_heap(__OSCurrHeap, stcoli_cell_states, "stcoli.c", 0x2c9);
        stcoli_cell_states = NULL;
        alloc_free_to_heap(__OSCurrHeap, stcoli_data, "stcoli.c", 0x2cb);
        stcoli_data = NULL;
    }
}

void stcoli_preload(s32 stage, int async) {
    char buffer[32];

    sprintf(buffer, "stage/COLI_COURSE%02d.lz", stage);
    if (async != 0) {
        load_queue_file(buffer, 2);
    } else {
        load_queue_file(buffer, 1);
    }
}

void *stcoli_get_cpu_zones(void) {
    if (stcoli_data != 0) {
        return stcoli_data->cpu_zone_list;
    }
    return 0;
}

typedef struct StcoliEntry {
    s32 sect;
    s32 branch;
    s8 joined_prev;
    s8 joined_next;
} StcoliEntry;

#if VERSION != VERSION_JPN /* GFZJ01 has no table for the courses 0x8B/0x8C */
StcoliEntry stcoli_sect_patch_03[] = { {0x8B, 0, 0, 1}, {0x8C, 0, 1, 0}, {-1, 0, 0, 0} };
#endif
StcoliEntry stcoli_sect_patch_07[] = {
    {0x20, 0, 1, 0}, {0x21, 0, 1, 0}, {0x22, 0, 1, 0}, {0x23, 0, 1, 0}, {0x24, 0, 1, 0}, {0x25, 0, 1, 0},
    {0x26, 0, 1, 0}, {0x27, 0, 1, 0}, {0x28, 0, 1, 0}, {0x29, 0, 1, 0}, {0x2A, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry stcoli_sect_patch_16[] = {
    {0x5E, 0, 0, 1}, {0x5F, 0, 1, 0}, {0x5F, 1, 1, 0}, {0x5F, 2, 1, 0}, {0x79, 0, 0, 1}, {0x79, 1, 0, 1},
    {0x79, 2, 0, 1}, {0x7A, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry stcoli_sect_patch_21[] = {
    {0x43, 0, 0, 1}, {0x44, 0, 1, 0}, {0x4F, 0, 0, 1}, {0x50, 0, 1, 0}, {0x5B, 0, 0, 1}, {0x5C, 0, 1, 0},
    {-1, 0, 0, 0},
};
StcoliEntry stcoli_sect_patch_27[] = {
    {0xA, 0, 0, 1}, {0xB, 1, 1, 0}, {0xB, 0, 1, 0}, {0x14, 0, 0, 1}, {0x15, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry stcoli_sect_patch_28[] = {
    {0x73, 0, 0, 1}, {0x74, 0, 1, 0}, {0x74, 1, 1, 0}, {0x74, 2, 1, 0}, {0x90, 0, 0, 1}, {0x90, 1, 0, 1},
    {0x90, 2, 0, 1}, {0x91, 0, 1, 0}, {0xA7, 0, 0, 1}, {0xA8, 0, 1, 0}, {0xA8, 1, 1, 0}, {0xA8, 2, 1, 0},
    {0xC6, 0, 0, 1}, {0xC6, 1, 0, 1}, {0xC6, 2, 0, 1}, {0xC7, 0, 1, 0}, {-1, 0, 0, 0},
};
/* No entry of stcoli_sect_patches points to this table. */
StcoliEntry stcoli_sect_patch_unused[] = { {0x9, 0, 0, 1}, {0xA, 0, 1, 0}, {0x13, 0, 0, 1}, {0x14, 0, 1, 0}, {-1, 0, 0, 0} };

StcoliEntry *stcoli_sect_patches[36] = {
#if VERSION == VERSION_JPN
    NULL, NULL, NULL, NULL,
#else
    NULL, NULL, NULL, stcoli_sect_patch_03,
#endif
    NULL, NULL, NULL, stcoli_sect_patch_07, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, stcoli_sect_patch_16, NULL, NULL, NULL, NULL, stcoli_sect_patch_21, NULL, NULL,
    NULL, NULL, NULL, stcoli_sect_patch_27, stcoli_sect_patch_28, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};


void stcoli_patch_sect_joins(s32 index) {
    StcoliEntry *entry;
    CourseSegment *record;
    CourseCheckpoint *part;

    if (stcoli_data == NULL) {
        return;
    }
    if ((u32)index >= 0x24) {
        return;
    }
    entry = stcoli_sect_patches[index];
    if (entry == NULL) {
        return;
    }
    while (entry->sect >= 0) {
        record = stcoli_data->segments + entry->sect;
        if (entry->branch >= record->checkpoint_count) {
            return;
        }
        part = record->checkpoints + entry->branch;
        if (entry->joined_prev) {
            if (index == 7) {
                vec_set_xyz(&part->start_normal, 0.0f, 0.0f, 1.0f);
                part->start_distance = -part->start.z;
            } else if (!part->joins_previous) {
                part->joins_previous = 1;
            }
        }
        if (entry->joined_next) {
            if (index == 7) {
                vec_set_xyz(&part->end_normal, 0.0f, 0.0f, -1.0f);
                part->end_distance = part->end.z;
            } else if (!part->joins_next) {
                part->joins_next = 1;
            }
        }
        entry++;
    }
}
