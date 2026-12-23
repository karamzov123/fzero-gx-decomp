#include "types.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "dol/av_model.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "psvec_set_xyz.h"






typedef struct {
    u32 unk_0;
    u8 pad_4[0x1C];
} Fn1_1384C_Bit;

typedef struct {
    AvModelArchive *unk_0;
    u32 unk_4;
} Fn1_1384C_List;






















extern void fn_800793D4(void *, int, u32);
extern void fn_1_9D420(CourseObject *objects, s32 count);
extern void fn_1_9D77C(CourseObject *objects, s32 count);
extern u8 lbl_1_bss_3BC0[32];
extern f32 lbl_1_bss_7AC88;
extern f32 lbl_1_bss_7AC9C;

void adjust_model_tree_ptrs(CourseTrackNode *arg0, intptr_t arg1);
void stcoli_patch_course_models(s32 index);

CourseFile *lbl_1_bss_3BE0;
CourseCellState *lbl_1_bss_3BE4;

static s8 stcoli_debug_course = -1;

u8 lbl_1_bss_3BE8[24];

static inline AvModel *fn_1_1384C_find(CourseModelLod *elem, Fn1_1384C_List **list) {
    u32 boff;
    u8 *str;
    Fn1_1384C_List **tab;
    u8 *name;
    s32 k;
    s32 isMV;
    str = (u8 *)elem->name;
    for (tab = list; tab[0] != 0; tab++) {
        if (tab[0]->unk_0 == 0) {
            continue;
        }
        k = 0;
        boff = 0;
        for (; k < (s32)tab[0]->unk_0->count; boff += 8, k++) {
            name = *(u8 **)((u8 *)tab[0]->unk_0->entries + boff + 4);
            isMV = 0;
            if (name[0] == 'M' && name[1] == 'V' && name[2] == '_') {
                isMV = 1;
            }
            if ((isMV && strcmp((char *)name + 3, (char *)str) == 0) || (!isMV && strcmp((char *)name, (char *)str) == 0)) {
                return tab[0]->unk_0->entries[k].model;
            }
        }
    }
    return 0;
}

void stcoli_bind_groups(Fn1_1384C_List **arg0) {
    Fn1_1384C_Bit *bits;
    u16 *idx;
    u8 *hdr;
    s32 n;
    s32 i;
    AvModel *found;
    CourseModelSet *g;
    CourseModelLod *e;
    s32 j;
    g = lbl_1_bss_3BE0->model_sets;
    for (i = 0; i < lbl_1_bss_3BE0->model_set_count; i++, g++) {
        e = g->lods;
        for (j = 0; j < g->count; j++, e++) {
            e->model = found = fn_1_1384C_find(e, arg0);
            if (found != 0 && found->opaqueCount == 1 && found->translucentCount == 0) {
                bits = (Fn1_1384C_Bit *)((u8 *)found + 0x40);
                hdr = (u8 *)found + found->materialOffset;
                n = hdr[0x12];
                idx = (u16 *)(hdr + 0x16);
                for (; n > 0; n--) {
                    if (bits[*idx].unk_0 & 1) {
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

void adjust_model_tree_ptrs(CourseTrackNode *arg0, intptr_t arg1) {
    CourseTrackCurves *curves;

    if (arg0->curves != 0) {
        arg0->curves = (CourseTrackCurves *)((u8 *)arg0->curves + arg1);
    }
    if (arg0->unk_08 != 0) {
        arg0->unk_08 = (void *)((u8 *)arg0->unk_08 + arg1);
    }
    if (arg0->children != 0) {
        arg0->children = (CourseTrackNode *)((u8 *)arg0->children + arg1);
    }

    curves = arg0->curves;
    if (curves->keys[0] != 0) {
        curves->keys[0] = (BackgroundCurveKey *)((u8 *)curves->keys[0] + arg1);
    }
    if (curves->keys[1] != 0) {
        curves->keys[1] = (BackgroundCurveKey *)((u8 *)curves->keys[1] + arg1);
    }
    if (curves->keys[2] != 0) {
        curves->keys[2] = (BackgroundCurveKey *)((u8 *)curves->keys[2] + arg1);
    }
    if (curves->keys[3] != 0) {
        curves->keys[3] = (BackgroundCurveKey *)((u8 *)curves->keys[3] + arg1);
    }
    if (curves->keys[4] != 0) {
        curves->keys[4] = (BackgroundCurveKey *)((u8 *)curves->keys[4] + arg1);
    }
    if (curves->keys[5] != 0) {
        curves->keys[5] = (BackgroundCurveKey *)((u8 *)curves->keys[5] + arg1);
    }
    if (curves->keys[6] != 0) {
        curves->keys[6] = (BackgroundCurveKey *)((u8 *)curves->keys[6] + arg1);
    }
    if (curves->keys[7] != 0) {
        curves->keys[7] = (BackgroundCurveKey *)((u8 *)curves->keys[7] + arg1);
    }
    if (curves->keys[8] != 0) {
        curves->keys[8] = (BackgroundCurveKey *)((u8 *)curves->keys[8] + arg1);
    }

    if (arg0->child_count > 0) {
        s32 i;
        CourseTrackNode *entry = arg0->children;
        for (i = 0; i < arg0->child_count; entry += 1) {
            adjust_model_tree_ptrs(entry, arg1);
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
    if ((*pAnim)->alpha.keys != NULL) (*pAnim)->alpha.keys = OFFSET_TO_PTR(base, (*pAnim)->alpha.keys);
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

#define RELOC(field) if ((field) != NULL) (field) = OFFSET_TO_PTR(lbl_1_bss_3BE0, (field))

static inline void init_runtimes(void) {
    u32 saved;
    CourseCellState *rt = lbl_1_bss_3BE4;
    CourseCell *obj;
    s32 i;

        for (i = 0, obj = lbl_1_bss_3BE0->cells; i < lbl_1_bss_3BE0->cell_count; i++, obj++, rt++) {
            saved = rt->unk_9C;
            fn_80008BEC(rt, 0, sizeof(CourseCellState));
            rt->unk_9C = saved;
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
            lbl_8006D758();
            lbl_8006DB74(rt->matrix);
            lbl_8006E0C8(&obj->origin.x);
            lbl_8006DB74(rt->previous_matrix);
            if (obj->extra != NULL) {
                rt->unk_98 = obj->extra->unk_0C;
            }
            rt->flags |= obj->flags;
        }
}

void stcoli_load(s32 course, s32 initModels) {
    char path[32];
    u8 file[0x5C];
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
    if (fn_1_45730(path, file) == 0) {
        fn_1_45730("stage/COLI_COURSE01.lz", file);
    }
    fn_1_458A0(file, lbl_1_bss_3BC0, 0x20, 0);
    compSize = (PPC_LWBRX(lbl_1_bss_3BC0, 0) + 0x27) & ~0x1F;
    uncompSize = (PPC_LWBRX(lbl_1_bss_3BC0, 4) + 0x1F) & ~0x1F;
    uncompData = fn_1_45D0(__OSCurrHeap, uncompSize, "stcoli.c", 0x181);
    compData = fn_1_45D0(__OSCurrHeap, compSize, "stcoli.c", 0x182);
    if (fn_1_458A0(file, compData, compSize, 0) < 0) {
        OSPanic((void *)("stcoli.c"), 0x184, (void *)("cannot Read"));
    }
    if (fn_1_45850(file) == 0) {
        OSPanic((void *)("stcoli.c"), 0x185, (void *)("cannot Close"));
    }
    som_decode_mem(compData, uncompData);
    fn_1_46B4(__OSCurrHeap, compData, "stcoli.c", 0x189);

    lbl_1_bss_3BE0 = uncompData;
    if (lbl_1_bss_3BE0->segments != NULL) {
        CourseSegment *model;
        void *prev = NULL;

        RELOC(lbl_1_bss_3BE0->segments);
        for (i = 0, model = lbl_1_bss_3BE0->segments; i < lbl_1_bss_3BE0->segment_count; i++, model++) {
            RELOC(model->checkpoints);
            RELOC(model->track);
            if (prev != model->track) {
                adjust_model_tree_ptrs(model->track, (intptr_t)lbl_1_bss_3BE0);
            }
            prev = model->track;
        }
    }
    RELOC(lbl_1_bss_3BE0->unk_14);
    lbl_1_bss_3BE0->cells = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->cells);
    {
        CourseCell *obj;

        for (i = 0, obj = lbl_1_bss_3BE0->cells; i < lbl_1_bss_3BE0->cell_count; i++, obj++) {
            s32 j;

            if (0.0f == obj->start && 0.0f == obj->end) {
                obj->start = lbl_1_bss_3BE0->start;
                obj->end = lbl_1_bss_3BE0->end;
            }
            if (obj->anim != NULL) {
                adjust_anim_ptrs(&obj->anim, lbl_1_bss_3BE0);
            }
            RELOC(obj->triangles);
            for (j = 0; j < 14; j++) {
                if (obj->triangle_grids[j] != NULL) {
                    s32 k;
                    s16 **q;

                    obj->triangle_grids[j] = OFFSET_TO_PTR(lbl_1_bss_3BE0, obj->triangle_grids[j]);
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

                    obj->quad_grids[j] = OFFSET_TO_PTR(lbl_1_bss_3BE0, obj->quad_grids[j]);
                    for (k = 0, q = obj->quad_grids[j]; k < obj->columns * obj->rows; k++, q++) {
                        RELOC(*q);
                    }
                }
            }
            RELOC(obj->unk_0B8);
            RELOC(obj->unk_0C0);
            RELOC(obj->unk_0C8);
            RELOC(obj->unk_0D0);
            RELOC(obj->instances);
            RELOC(obj->models);
            RELOC(obj->extra);
            RELOC(obj->unk_0E8);
            for (j = 0; j < 2; j++) {
                RELOC(obj->uv_scroll[j * 2]);
                RELOC(obj->uv_scroll[j * 2 + 1]);
            }
        }
    }
    RELOC(lbl_1_bss_3BE0->unk_20);
    RELOC(lbl_1_bss_3BE0->unk_24);
    RELOC(lbl_1_bss_3BE0->unk_2C);
    RELOC(lbl_1_bss_3BE0->unk_3C);
    RELOC(lbl_1_bss_3BE0->unk_44);
    RELOC(lbl_1_bss_3BE0->model_records);
    for (i = 0; i < lbl_1_bss_3BE0->model_record_count; i++) {
        lbl_1_bss_3BE0->model_records[i].models = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->model_records[i].models);
    }
    RELOC(lbl_1_bss_3BE0->words);
    for (i = 0; i < lbl_1_bss_3BE0->word_count; i++) {
        lbl_1_bss_3BE0->words[i] = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->words[i]);
    }
    if (lbl_1_bss_3BE0->fog_curves != NULL) {
        BackgroundCurve *anim;

        lbl_1_bss_3BE0->fog_curves = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->fog_curves);
        anim = lbl_1_bss_3BE0->fog_curves;
        anim[0].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim[0].keys);
        anim[1].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim[1].keys);
        anim[2].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim[2].keys);
        anim[3].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim[3].keys);
        anim[4].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim[4].keys);
        anim[5].keys = OFFSET_TO_PTR(lbl_1_bss_3BE0, anim[5].keys);
    }
    RELOC(lbl_1_bss_3BE0->fog_type);
    RELOC(lbl_1_bss_3BE0->recordsA0);
    for (i = 0; i < lbl_1_bss_3BE0->recordA0_count; i++) {
        CourseRecordA0 *rec = &lbl_1_bss_3BE0->recordsA0[i];

        RELOC(rec->unk_0C);
        RELOC(rec->unk_14);
        RELOC(rec->unk_1C);
    }
    RELOC(lbl_1_bss_3BE0->records70);
    for (i = 0; i < lbl_1_bss_3BE0->record70_count; i++) {
        CourseRecord70 *rec = &lbl_1_bss_3BE0->records70[i];

        rec->unk_00 = OFFSET_TO_PTR(lbl_1_bss_3BE0, rec->unk_00);
        RELOC(rec->unk_24);
        RELOC(rec->unk_2C);
        RELOC(rec->unk_34);
        RELOC(rec->unk_3C);
        RELOC(rec->unk_44);
        RELOC(rec->unk_4C);
        RELOC(rec->unk_54);
        if (rec->unk_4C != NULL) {
            rec->unk_5C = OFFSET_TO_PTR(lbl_1_bss_3BE0, rec->unk_5C);
        }
    }
    RELOC(lbl_1_bss_3BE0->length);
    RELOC(lbl_1_bss_3BE0->effect_volumes);
    RELOC(lbl_1_bss_3BE0->trigger_volumes);
    RELOC(lbl_1_bss_3BE0->spawns);
    RELOC(lbl_1_bss_3BE0->gates);
    if (lbl_1_bss_3BE0->story_objects != NULL) {
        CourseStoryObject *rec;

        lbl_1_bss_3BE0->story_objects = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->story_objects);
        for (i = 0, rec = lbl_1_bss_3BE0->story_objects; i < lbl_1_bss_3BE0->story_object_count; i++, rec++) {
            if (rec->anim != NULL) {
                adjust_anim_ptrs(&rec->anim, lbl_1_bss_3BE0);
            }
        }
    }
    if (lbl_1_bss_3BE0->segment_grid != NULL) {
        s16 **cell;

        lbl_1_bss_3BE0->segment_grid = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->segment_grid);
        for (i = 0, cell = lbl_1_bss_3BE0->segment_grid; i < lbl_1_bss_3BE0->grid_columns * lbl_1_bss_3BE0->grid_rows; i++, cell++) {
            RELOC(*cell);
        }
    }
    if (lbl_1_bss_3BE0->objects != NULL) {
        CourseObject *object;

        lbl_1_bss_3BE0->objects = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->objects);
        for (i = 0, object = lbl_1_bss_3BE0->objects; i < lbl_1_bss_3BE0->object_count; i++, object++) {
            if (object->anim != NULL) {
                adjust_object_anim(&object->anim, lbl_1_bss_3BE0);
            }
            if (object->motion != NULL) {
                adjust_object_motion(&object->motion, lbl_1_bss_3BE0);
            }
            if (object->skeleton != NULL) {
                adjust_object_skeleton(&object->skeleton, lbl_1_bss_3BE0);
            }
            RELOC(object->matrix);
            object->models = OFFSET_TO_PTR(lbl_1_bss_3BE0, object->models);
        }
    }
    if (lbl_1_bss_3BE0->model_set_count > 0) {
        CourseModelSet *group;

        lbl_1_bss_3BE0->model_sets = OFFSET_TO_PTR(lbl_1_bss_3BE0, lbl_1_bss_3BE0->model_sets);
        for (i = 0, group = lbl_1_bss_3BE0->model_sets; i < lbl_1_bss_3BE0->model_set_count; i++, group++) {
            CourseModelLod *elem;
            s32 j;

            group->lods = OFFSET_TO_PTR(lbl_1_bss_3BE0, group->lods);
            for (j = 0, elem = group->lods; j < group->count; j++, elem++) {
                elem->name = OFFSET_TO_PTR(lbl_1_bss_3BE0, elem->name);
            }
            if (group->mesh != NULL) {
                CourseMesh *c;

                group->mesh = OFFSET_TO_PTR(lbl_1_bss_3BE0, group->mesh);
                c = group->mesh;
                RELOC(c->triangles);
                RELOC(c->quads);
            }
        }
    }

    lbl_1_bss_3BE4 = fn_1_45D0(__OSCurrHeap, lbl_1_bss_3BE0->cell_count * sizeof(CourseCellState), "stcoli.c", 0x2A7);
    fn_800793D4(lbl_1_bss_3BE4, 0, lbl_1_bss_3BE0->cell_count * sizeof(CourseCellState));
    init_runtimes();
    if (initModels != 0 && lbl_1_bss_3BE0->objects != NULL) {
        fn_1_9D420(lbl_1_bss_3BE0->objects, lbl_1_bss_3BE0->object_count);
    }
    lbl_1_bss_7AC88 = *lbl_1_bss_3BE0->length / 512.0f;
    lbl_1_bss_7AC9C = 512.0f / *lbl_1_bss_3BE0->length;
    if (lbl_1_bss_3BE0->segments != NULL) {
        stcoli_patch_course_models(course);
    }
}
#undef OFFSET_TO_PTR
#undef RELOC

void stcoli_unload(void) {
    if (lbl_1_bss_3BE0 != NULL) {
        if (lbl_1_bss_3BE0->objects != NULL) {
            fn_1_9D77C(lbl_1_bss_3BE0->objects, lbl_1_bss_3BE0->object_count);
        }

        fn_1_46B4(__OSCurrHeap, lbl_1_bss_3BE4, "stcoli.c", 0x2c9);
        lbl_1_bss_3BE4 = NULL;
        fn_1_46B4(__OSCurrHeap, lbl_1_bss_3BE0, "stcoli.c", 0x2cb);
        lbl_1_bss_3BE0 = NULL;
    }
}

void stcoli_preload(s32 stage, int arg1) {
    char buffer[32];

    sprintf(buffer, "stage/COLI_COURSE%02d.lz", stage);
    if (arg1 != 0) {
        fn_1_465D0(buffer, 2);
    } else {
        fn_1_465D0(buffer, 1);
    }
}

void *stcoli_get_unk14(void) {
    if (lbl_1_bss_3BE0 != 0) {
        return lbl_1_bss_3BE0->unk_14;
    }
    return 0;
}

typedef struct StcoliEntry {
    s32 unk_0;
    s32 unk_4;
    s8 unk_8;
    s8 unk_9;
} StcoliEntry;

#if VERSION != VERSION_JPN /* GFZJ01 has no table for the courses 0x8B/0x8C */
StcoliEntry lbl_1_data_51F0[] = { {0x8B, 0, 0, 1}, {0x8C, 0, 1, 0}, {-1, 0, 0, 0} };
#endif
StcoliEntry lbl_1_data_5214[] = {
    {0x20, 0, 1, 0}, {0x21, 0, 1, 0}, {0x22, 0, 1, 0}, {0x23, 0, 1, 0}, {0x24, 0, 1, 0}, {0x25, 0, 1, 0},
    {0x26, 0, 1, 0}, {0x27, 0, 1, 0}, {0x28, 0, 1, 0}, {0x29, 0, 1, 0}, {0x2A, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_52A4[] = {
    {0x5E, 0, 0, 1}, {0x5F, 0, 1, 0}, {0x5F, 1, 1, 0}, {0x5F, 2, 1, 0}, {0x79, 0, 0, 1}, {0x79, 1, 0, 1},
    {0x79, 2, 0, 1}, {0x7A, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_5310[] = {
    {0x43, 0, 0, 1}, {0x44, 0, 1, 0}, {0x4F, 0, 0, 1}, {0x50, 0, 1, 0}, {0x5B, 0, 0, 1}, {0x5C, 0, 1, 0},
    {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_5364[] = {
    {0xA, 0, 0, 1}, {0xB, 1, 1, 0}, {0xB, 0, 1, 0}, {0x14, 0, 0, 1}, {0x15, 0, 1, 0}, {-1, 0, 0, 0},
};
StcoliEntry lbl_1_data_53AC[] = {
    {0x73, 0, 0, 1}, {0x74, 0, 1, 0}, {0x74, 1, 1, 0}, {0x74, 2, 1, 0}, {0x90, 0, 0, 1}, {0x90, 1, 0, 1},
    {0x90, 2, 0, 1}, {0x91, 0, 1, 0}, {0xA7, 0, 0, 1}, {0xA8, 0, 1, 0}, {0xA8, 1, 1, 0}, {0xA8, 2, 1, 0},
    {0xC6, 0, 0, 1}, {0xC6, 1, 0, 1}, {0xC6, 2, 0, 1}, {0xC7, 0, 1, 0}, {-1, 0, 0, 0},
};
/* No entry of lbl_1_data_54B4 points to this table. */
StcoliEntry lbl_1_data_5478[] = { {0x9, 0, 0, 1}, {0xA, 0, 1, 0}, {0x13, 0, 0, 1}, {0x14, 0, 1, 0}, {-1, 0, 0, 0} };

StcoliEntry *lbl_1_data_54B4[36] = {
#if VERSION == VERSION_JPN
    NULL, NULL, NULL, NULL,
#else
    NULL, NULL, NULL, lbl_1_data_51F0,
#endif
    NULL, NULL, NULL, lbl_1_data_5214, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, lbl_1_data_52A4, NULL, NULL, NULL, NULL, lbl_1_data_5310, NULL, NULL,
    NULL, NULL, NULL, lbl_1_data_5364, lbl_1_data_53AC, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};


void stcoli_patch_course_models(s32 index) {
    StcoliEntry *entry;
    CourseSegment *record;
    CourseCheckpoint *part;

    if (lbl_1_bss_3BE0 == NULL) {
        return;
    }
    if ((u32)index >= 0x24) {
        return;
    }
    entry = lbl_1_data_54B4[index];
    if (entry == NULL) {
        return;
    }
    while (entry->unk_0 >= 0) {
        record = lbl_1_bss_3BE0->segments + entry->unk_0;
        if (entry->unk_4 >= record->checkpoint_count) {
            return;
        }
        part = record->checkpoints + entry->unk_4;
        if (entry->unk_8) {
            if (index == 7) {
                vec_set_xyz(&part->start_normal, 0.0f, 0.0f, 1.0f);
                part->start_distance = -part->start.z;
            } else if (!part->joins_previous) {
                part->joins_previous = 1;
            }
        }
        if (entry->unk_9) {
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
