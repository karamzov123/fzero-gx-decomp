#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/name_tables.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/face.h"
#include "dol/av_model_archive.h"

/* the faces: entries, model archive and texture list per car, car count, entry count, players-only flag */
FaceListEntry *face_entries = 0;
void **face_models = 0;
void **face_textures = 0;
u8 face_car_num = 0;
u8 face_entry_count = 0;
u32 face_players_only = 0;
u32 face_heap_size;
uintptr_t face_heap_memory;

extern u32 OSCreateSubHeap(void *start, void *end);
extern void face_switch_to_heap(void);
extern void av_load_free_texture_list(struct AvTextureList *list);
extern void av_load_free_model_archive(void *archive);
extern void face_restore_heap(void);
extern s16 game_get_submode();
extern u32 car_get_flags(s32 value);
extern u8 car_get_rank(u32);
#include "msl/stdlib.h"
extern s32 face_compare_rank(u8*, u8*);
/* link state names: a static table of a header that many translation units include (unread here) */
static char *face_link_state_names[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND", "SETUP",
    "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT", "CHALLENGER",
    "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK", "COURSE", "COURSE_OK",
    "COURSE_DATA", "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST",
    "LINKWAIT", "LINKWAITOK", "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK",
    "COURSEVIEW", "COURSEVIEW_OK", "LINKREQ", "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR"
};
u32 face_heap = -1; /* the face heap */
static u32 face_prev_heap = -1; /* the heap that was current before it */

/* fzgx:begin face_load */
typedef struct {
    u32 flags;
    s32 id;
    u32 addr;
    u32 size;
} LoadEntry;

typedef struct {
    u32 kind;
    u8 pad_4[0x48];
    LoadEntry entry;
} LoadResult;

typedef struct FaceCarData {
    u8 pad_0[0x3B8];
    s16 cv;
} FaceCarData;

extern s16 sels_get_stock_car(s16 car);
extern s16 sels_get_car_chara_id(s16 car);
extern s8 car_get_kind(s8 index);
extern void *car_get_data(s8 index);
extern void av_file_change_dir(const char *path);
#include "game/story_progress.h"

/* Loads the face texture and model of one car. */
s32 face_load(u8 car_index) {
    char buf[0x78];
    LoadResult res;
    s32 sid;
    FaceCarData *ptr;
    s16 f;
    char *chara_name;
    u8 stock_car;
    u8 color_variant;
    u32 *entry;
    u32 *aligned;
    u32 size;
    u32 *aligned2;
    u32 size2;
    AvModelArchive *archive;

    av_file_change_dir("chara");
    sid = (s8)car_index;
    stock_car = sels_get_stock_car(car_get_kind(sid));
    ptr = (FaceCarData *)car_get_data(sid);
    chara_name = rob_chara_file_names[(s16)sels_get_car_chara_id(stock_car)];
    f = ptr->cv;
    color_variant = f;
    color_variant %= 4;
    if (color_variant != 0 && color_variant != 4) {
        sprintf(buf, "%s_face_cv%d.tpl", chara_name, color_variant);
        if (load_open(buf, &res) == 0) {
            sprintf(buf, "%s_face.tpl", chara_name);
            OSReport("Can't open face color valiation! type:%2d col:%2d\n", stock_car, color_variant);
        }
        load_close(&res);
    } else {
        sprintf(buf, "%s_face.tpl", chara_name);
    }
    if (mode_current == 9) {
        switch (story_progress.chapter) {
        case 3:
            if (stock_car == 6) sprintf(buf, "falcon_face_st3.tpl");
            break;
        case 5:
            if (stock_car == 6) sprintf(buf, "falcon_face_st5.tpl");
            break;
        case 4:
            if (stock_car == 0x17 && color_variant != 0) {
                switch (car_index % 5) {
                case 0: sprintf(buf, "michael_face_st4_1.tpl"); break;
                case 1: sprintf(buf, "michael_face_st4_2.tpl"); break;
                case 2: sprintf(buf, "michael_face_st4_3.tpl"); break;
                case 3: sprintf(buf, "michael_face_st4_4.tpl"); break;
                default: sprintf(buf, "michael_face_st4_5.tpl"); break;
                }
            }
            break;
        }
    }
    if (load_open(buf, &res) == 0) {
        av_file_change_dir("..");
        return 0;
    }
    size = load_get_size(&res);
    if (face_textures[car_index] != 0) {
        entry = (u32 *)face_textures[car_index];
    } else {
        entry = alloc_from_heap(__OSCurrHeap, ((size + 0x1F) & ~0x1F) + 0x20, "face.c", 0xD2);
    }
    aligned = (u32 *)(((uintptr_t)entry + 0x3F) & ~0x1F);
    DCInvalidateRange(aligned, size);
    load_read(&res, aligned, size, 0);
    entry[0] = aligned[0];
    ((u32 **)entry)[1] = &aligned[1];
    ((u32 **)entry)[2] = aligned;
    entry[3] = 0;
    face_textures[car_index] = entry;
    sprintf(buf, "%s_face.gma", chara_name);
    if (mode_current == 9) {
        switch (story_progress.chapter) {
        case 3:
            if (stock_car == 6) sprintf(buf, "falcon_face_st3.gma");
            break;
        case 5:
            if (stock_car == 6) sprintf(buf, "falcon_face_st5.gma");
            break;
        case 4:
            if (stock_car == 0x17 && color_variant != 0) {
                switch (car_index % 5) {
                case 0: sprintf(buf, "michael_face_st4_1.gma"); break;
                case 1: sprintf(buf, "michael_face_st4_2.gma"); break;
                case 2: sprintf(buf, "michael_face_st4_3.gma"); break;
                case 3: sprintf(buf, "michael_face_st4_4.gma"); break;
                default: sprintf(buf, "michael_face_st4_5.gma"); break;
                }
            }
            break;
        }
    }
    if (load_open(buf, &res) == 0) {
        av_file_change_dir("..");
        return 0;
    }
    size2 = load_get_size(&res);
    if (face_models[car_index] != 0) {
        archive = (AvModelArchive *)face_models[car_index];
    } else {
        archive = alloc_from_heap(__OSCurrHeap, ((size2 + 0x1F) & ~0x1F) + 0x20, "face.c", 0x121);
    }
    aligned2 = (u32 *)((u8 *)archive + 0x20);
    DCInvalidateRange(aligned2, size2);
    load_read(&res, aligned2, size2, 0);
    av_load_model_archive_from_memory(aligned2, archive, face_textures[car_index]);
    archive->flags &= ~AV_MODEL_ARCHIVE_CALLER_STORAGE;
    face_models[car_index] = archive;
    av_file_change_dir("..");
    return 1;
}
/* fzgx:end face_load */

/* fzgx:begin face_create_heap */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
void face_create_heap(void) {
    uintptr_t result;

    face_heap_size = 0x40000;
    result = (uintptr_t)alloc_from_heap(__OSCurrHeap, 0x40000, "face.c", 0x14a);
    face_heap_memory = result;
    face_heap = OSCreateSubHeap((void *)result, (void *)(result + face_heap_size));
}
/* fzgx:end face_create_heap */

/* fzgx:begin face_destroy_heap */
void face_destroy_heap(void) {
    OSDestroyHeap(face_heap);
    alloc_free_to_heap(__OSCurrHeap, (void *)face_heap_memory, "face.c", 0x152);
    face_heap = -1;
}
/* fzgx:end face_destroy_heap */

/* fzgx:begin face_init */
extern u8 car_get_count(void);
typedef u8 TexBufferMipFlag;
extern u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);

void face_init(void) {
    u32 texsize;
    s32 i;
    FaceListEntry *obj;
    u8 idx;

    
    face_switch_to_heap();
    face_entries = (FaceListEntry *)alloc_zeroed_from_heap(__OSCurrHeap, 6 * sizeof(*obj), "face.c", 0x15F);
    face_players_only = 0;
    idx = car_get_count();
    face_car_num = idx;
    face_models = (void **)alloc_zeroed_from_heap(__OSCurrHeap, idx * sizeof(void *), "face.c", 0x173);
    face_textures = (void **)alloc_zeroed_from_heap(__OSCurrHeap, face_car_num * sizeof(void *), "face.c", 0x174);
    texsize = GXGetTexBufferSize(0x40, 0x40, 5, 0, 0);
    obj = face_entries;
    for (i = 0; i < 6; i++) {
        FaceInit init = { 0.0f, 0.0f, 1.8f };
        obj->pos = init;
        obj->change_delay = 0;
        obj->car_index = 0xFF;
        obj->flags &= 0x7FFFFFFFu;
        obj->flags &= ~0x40000000;
        obj->texture = alloc_from_heap(__OSCurrHeap, texsize, "face.c", 0x18A);
        memset(obj->texture, 0, 4);
        obj++;
    }
    face_restore_heap();
}
/* fzgx:end face_init */

/* fzgx:begin face_preload */

extern u8 car_get_count(void);


void face_preload(u8 *racer_colors) {
    s32 color_bit;
    char *chara_name;
    u8 color_variant;
    s8 chapter;
    s32 i;
    char path[0x80];
    char story_path[0x80];

    av_file_change_dir("chara");

    load_queue_file("face_gma.arc", 3);
    load_queue_file("face_tpl.arc", 3);
    i = 0;
    while (i < (s8)car_get_count()) {
        chara_name = rob_chara_file_names[(s16)sels_get_car_chara_id((s8)sels_get_stock_car(car_get_kind(i)))];
        car_get_data(i);
        color_bit = 31 - PPC_CNTLZW((s8)*racer_colors);
        color_variant = color_bit;
        color_variant %= 4;
        if (color_variant != 0 && color_variant != 4) {
            sprintf(path, "%s_face_cv%d.tpl", chara_name, color_variant);
            load_queue_file(path, 1);
        }
        i++;
        racer_colors++;
    }

    if (mode_current == 9) {
        chapter = (u8)story_progress.chapter;
        switch (chapter) {
        case 3:
            sprintf(story_path, "falcon_face_st3.gma");
            load_queue_file(story_path, 1);
            sprintf(story_path, "falcon_face_st3.tpl");
            load_queue_file(story_path, 1);
            break;
        case 5:
            sprintf(story_path, "falcon_face_st5.gma");
            load_queue_file(story_path, 1);
            sprintf(story_path, "falcon_face_st5.tpl");
            load_queue_file(story_path, 1);
            break;
        case 4:
            sprintf(story_path, "michael_face_st4_1.gma");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_1.tpl");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_2.gma");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_2.tpl");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_3.gma");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_3.tpl");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_4.gma");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_4.tpl");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_5.gma");
            load_queue_file(story_path, 1);
            sprintf(story_path, "michael_face_st4_5.tpl");
            load_queue_file(story_path, 1);
            break;
        }
    }

    av_file_change_dir("..");
}
/* fzgx:end face_preload */

/* fzgx:begin face_load_all */


typedef struct {
    u32 flags;
    u32 car_index;
    u32 stock_car;
    u8 pad_C[0x4];
    u32 shown_rank;
    u32 rank;
    u32 player;
    u32 change_delay;
    u8 pad_20[0x18];
    u32 shake_timer;
    u32 hop_timer;
    u8 pad_40[0x24];
} Ent;

extern u8 face_get_rank(u32);
extern u32 game_get_player_at_rank(u8);
extern void face_switch_to_heap(void);
extern void face_restore_heap(void);
extern void av_load_free_texture_list(struct AvTextureList *list);
extern void av_load_free_model_archive(void *archive);

void face_load_all(void) {
    Ent *obj;
    s32 count;
    u32 mask;
    s32 i;
    s32 n;

    if ((s32)face_heap != -1) {
        face_switch_to_heap();
        if ((s32)face_players_only != 0) {
            u8 c = face_car_num;
            face_entry_count = c;
            if (c > 4) {
                face_entry_count = 4;
            }
        } else {
            face_entry_count = 0;
            mask = 0x20000880;
            n = 0;
            while ((u32)n < face_car_num) {
                if ((car_get_flags(n) & mask) == 0) {
                    face_entry_count++;
                }
                n++;
            }
            if (face_entry_count > 6) {
                face_entry_count = 6;
            }
        }

        obj = (Ent *)face_entries;
        i = 0;
        while ((u32)i < face_entry_count) {
            if (obj == 0) {
                face_restore_heap();
                return;
            }
            if (obj->car_index != 0xff) {
                u32 off = obj->car_index & 0xFF;
                if (face_textures[off] != NULL) {
                    av_load_free_texture_list(face_textures[off]);
                    face_textures[off] = NULL;
                }
                if (face_models[off] != NULL) {
                    av_load_free_model_archive(face_models[off]);
                    face_models[off] = NULL;
                }
            }
            i++;
            obj++;
        }

        count = 0;
        if ((s32)face_players_only != 0) {
            i = 0;
            obj = (Ent *)face_entries;
            while ((u32)i < face_entry_count) {
                u8 res = face_get_rank(i);
                if (obj == 0) {
                    face_restore_heap();
                    return;
                }
                if ((u32)count <= (face_entry_count - 1)) {
                    u32 v = res;
                    obj->shown_rank = v;
                    obj->rank = v;
                    obj->player = i;
                    obj->car_index = i;
                    obj->stock_car = sels_get_stock_car(car_get_kind(i));
                    obj->hop_timer = 0;
                    obj->shake_timer = 0;
                    obj->change_delay = 20;
                    if (face_load(obj->car_index) != 0) {
                        obj->flags &= 0x7FFFFFFF;
                    } else {
                        obj->flags |= 0x80000000;
                    }
                    count++;
                    obj++;
                }
                i++;
            }
        } else {
            obj = (Ent *)face_entries;
            n = 0;
            while ((u32)n < face_car_num) {
                u8 res = face_get_rank(n);
                s32 lim;
                if (obj == 0) {
                    face_restore_heap();
                    return;
                }
                lim = face_entry_count - 1;
                if ((s32)(res & 0xFF) <= lim && (u32)count <= lim) {
                    u32 v = res;
                    obj->shown_rank = v;
                    obj->rank = v;
                    obj->player = game_get_player_at_rank(res);
                    obj->car_index = n;
                    obj->stock_car = sels_get_stock_car(car_get_kind(n));
                    obj->hop_timer = 0;
                    obj->shake_timer = 0;
                    obj->change_delay = 20;
                    if (face_load(obj->car_index) != 0) {
                        obj->flags &= 0x7FFFFFFF;
                    } else {
                        obj->flags |= 0x80000000;
                    }
                    count++;
                    obj++;
                }
                n++;
            }
        }
        face_restore_heap();
    }
}
/* fzgx:end face_load_all */

/* fzgx:begin face_free_all */
void face_free_all(void) {
    s32 i;
    FaceListEntry* obj;
    u32 index;

    if ((s32)face_heap != -1) {
        face_switch_to_heap();
        i = 0;
        obj = face_entries;
        for (; i < 6; i++, obj++) {
            if (obj->texture != NULL) {
                alloc_free_to_heap(__OSCurrHeap, obj->texture, "face.c", 0x271);
                obj->texture = NULL;
            }
            if (i < face_entry_count) {
                index = obj->car_index & 0xFF;
                if (face_textures[index] != NULL) {
                    av_load_free_texture_list(face_textures[index]);
                    face_textures[index] = NULL;
                }
                if (face_models[index] != NULL) {
                    av_load_free_model_archive(face_models[index]);
                    face_models[index] = NULL;
                }
            }
        }
        if (face_models != 0) {
            alloc_free_to_heap(__OSCurrHeap, face_models, "face.c", 0x277);
            face_models = 0;
        }
        if (face_textures != 0) {
            alloc_free_to_heap(__OSCurrHeap, face_textures, "face.c", 0x278);
            face_textures = 0;
        }
        if (face_entries != 0) {
            alloc_free_to_heap(__OSCurrHeap, face_entries, "face.c", 0x27B);
            face_entries = 0;
        }
        face_restore_heap();
    }
}
/* fzgx:end face_free_all */

/* fzgx:begin face_update_pos */
extern u32 OSCreateSubHeap(void *start, void *end);
extern void face_switch_to_heap(void);
extern void av_load_free_texture_list(struct AvTextureList *list);
extern void av_load_free_model_archive(void *archive);
extern void face_restore_heap(void);
extern s16 game_get_submode();
extern u32 car_get_flags(s32 value);
extern u8 car_get_rank(u32);
extern s32 face_compare_rank(u8*, u8*);
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} FaceVec;

typedef struct {
    u8 pad_0[0x20];
    FaceVec eye_pos;  /* 0x20 */
    FaceVec pos;   /* 0x2C */
    u32 shake_timer;     /* 0x38 */
    u32 hop_timer;     /* 0x3C */
} FaceObj;

extern u16 effect_rand15(void);

void face_update_pos(FaceObj *o) {
    FaceVec d = { 0.0f, 0.0f, 0.0f };
    f32 tz;
    f32 tx;
    f32 ty;
    f32 s;
    u32 lab_v;

    lab_v = o->hop_timer;
    if (lab_v != 0) {
        if (lab_v > 35 && lab_v < 40) {
            d.y = 0.08f;
        }
        if (lab_v > 25 && lab_v < 30) {
            d.y = 0.08f;
        }
        if (lab_v < 20) {
            d.y = 0.08f;
        }
    }
    o->pos.x += d.x;
    o->pos.y -= d.y;
    o->pos.z -= d.z;
    if (o->hop_timer != 0) {
        o->pos.x += 0.1 * -o->pos.x;
        o->pos.y += 0.1 * -o->pos.y;
        o->pos.z += 0.1 * (1.8f - o->pos.z);
    } else if (o->shake_timer != 0) {
        s = o->shake_timer / 10.0f;
        tx = 0.5 * (s * ((u16)effect_rand15() / 32767.0f - 0.5));
        ty = s * ((u16)effect_rand15() / 32767.0f - 0.5);
        tz = 1.8f + s * ((u16)effect_rand15() / 32767.0f - 0.5);
        o->pos.x += 0.2 * (tx - o->pos.x);
        o->pos.y += 0.2 * (ty - o->pos.y);
        o->pos.z += 0.2 * (tz - o->pos.z);
    } else {
        o->pos.x += 0.1 * -o->pos.x;
        o->pos.y += 0.1 * -o->pos.y;
        o->pos.z += 0.1 * (1.8f - o->pos.z);
    }
    o->eye_pos = o->pos;
}
/* fzgx:end face_update_pos */

/* fzgx:begin Face */

typedef struct FaceEntry {
    u32 flags;
    u32 car_index;
    s32 stock_car;
    u8 padC[4];
    u32 shown_rank;
    u32 rank;
    u32 player;
    u32 change_delay;
    u8 pad20[0x18];
    u32 shake_timer;
    u32 hop_timer;
    u8 pad40[0x20];
    void *texture;
} FaceEntry;



extern void face_switch_to_heap(void);
extern void face_restore_heap(void);

void Face(void) {
    s8 index;
    s32 id;
    u8 j;
    FaceEntry *entry;
    FaceEntry *g;
    u32 idx;
    u8 m;
    FaceEntry *f;
    FaceEntry *e;
    u8 i;
    u8 n;
    u8 slot;
    s32 found;
    s32 pending;
    u8 q;
    u8 k;

    if (camera_get_view_count() <= 1 && (s32)face_heap != -1) {
        face_switch_to_heap();
        e = (FaceEntry *)face_entries;
        for (i = 0; i < face_entry_count; i++, e++) {
            e->rank = face_get_rank((u8)e->car_index);
        }
        entry = (FaceEntry *)face_entries;
        for (j = 0; j < face_entry_count; j++, entry++) {
            face_update_pos((void *)entry);
            if (entry->hop_timer != 0) {
                entry->hop_timer--;
            }
            if (entry->shake_timer != 0) {
                entry->shake_timer--;
            }
            if ((car_get_flags(entry->car_index) & 0x2800000) && game_get_submode() == 41) {
                entry->shake_timer = 10;
            }
            if (entry->shown_rank != entry->rank) {
                entry->change_delay--;
            } else {
                entry->change_delay = 20;
            }
            if (entry->change_delay != 0) {
                continue;
            }
            f = (FaceEntry *)face_entries;
            for (k = 0; k < face_entry_count; k++, f++) {
                if ((s32)face_players_only == 0 && f->shown_rank < 6 && f->rank >= 6) {
                    idx = (u8)f->car_index;
                    if (face_textures[idx] != NULL) {
                        av_load_free_texture_list(face_textures[idx]);
                        face_textures[idx] = NULL;
                    }
                    if (face_models[idx] != NULL) {
                        av_load_free_model_archive(face_models[idx]);
                        face_models[idx] = NULL;
                    }
                }
                if (f->shown_rank != 0 && f->rank == 0 && game_get_submode() == 41) {
                    f->hop_timer = 70;
                } else {
                    f->hop_timer = 0;
                }
                f->shown_rank = f->rank;
                if ((s32)face_players_only != 0) {
                    f->player = f->car_index;
                } else {
                    f->player = game_get_player_at_rank(f->rank);
                }
            }
            if ((s32)face_players_only != 0) {
                continue;
            }
            index = j;
            for (m = 0; m < face_car_num; m++) {
                id = m;
                slot = face_get_rank((u8)id);
                if (slot >= 6) {
                    continue;
                }
                g = (FaceEntry *)face_entries;
                found = 1;
                f = g;
                for (n = 0; n < face_entry_count; n++, f++) {
                    if (f->shown_rank < 6 && found && m == f->car_index) {
                        found = 0;
                    }
                }
                if (!found) {
                    continue;
                }
                pending = 1;
                for (q = 0; q < face_entry_count; q++, g++) {
                    if (g->shown_rank >= 6 && pending) {
                        g->shown_rank = slot;
                        g->rank = slot;
                        g->car_index = id;
                        g->stock_car = sels_get_stock_car(car_get_kind(index));
                        if ((s32)face_players_only != 0) {
                            g->player = m;
                        } else {
                            g->player = game_get_player_at_rank(g->rank);
                        }
                        if (face_load(m)) {
                            g->flags &= ~0x80000000;
                        } else {
                            g->flags |= 0x80000000;
                        }
                        if (g->rank == 0) {
                            g->hop_timer = 70;
                        } else {
                            g->hop_timer = 0;
                        }
                        pending = 0;
                    }
                }
            }
        }
        face_restore_heap();
    }
}
/* fzgx:end Face */

/* fzgx:begin FaceDisp */
#include "mathutil_mtxA_translate_col.h"

typedef struct FaceVec_2 {
    f32 x;
    f32 y;
    f32 z;
} FaceVec_2;


typedef struct FaceEntry_2 {
    u32 flags;
    u32 car_index;
    s32 stock_car;
    u8 padC[4];
    u32 shown_rank;
    u32 rank;
    u32 player;
    u32 change_delay;
    FaceVec_2 eye_pos;
    FaceVec_2 pos;
    u32 shake_timer;
    u32 hop_timer;
    u8 pad40[0x20];
    void *texture;
} FaceEntry_2;


typedef struct FaceRacer {
    u8 pad0[0x94];
    u32 momentum_x;
    u32 momentum_y;
    u32 momentum_z;
    u32 angular_momentum_x;
    u32 angular_momentum_y;
    u8 padA8[0x190 - 0xA8];
    u32 spin_angle;
    u8 pad194[2];
    u8 spin_dir;
    u8 pad197[0x478 - 0x197];
    f32 drag;
} FaceRacer;


#include "mathutil_data.h"
#include "game/game_main.h"

extern void face_switch_to_heap(void);
extern void face_restore_heap(void);
extern void frustum_save(void);
extern void frustum_restore(void);
extern void objput_set_add_color(f32, f32, f32, f32);
extern f32 car_get_energy(u32);
extern FaceRacer *car_get_body(u32);
extern void C_MTXPerspective(f32 (*)[4], f32, f32, f32, f32);
extern void gx_cache_set_projection(f32 (*)[4], s32);
extern void mathutil_mtxA_from_view_look_at(FaceVec_2 *, FaceVec_2 *);
extern void av_material_set_ambient_color(f32, f32, f32);
extern void gx_cache_set_tex_copy_src(u16, u16, u16, u16);
extern void gx_cache_set_tex_copy_dst(u16, u16, s32, u8);
extern void gx_cache_set_copy_clear(GXColor color, u32 z);
extern void GXCopyTex(void* dest, u8 clear);
extern void render_apply_clear_color(void);
extern void av_disp_get_mtx_table(void);
extern void *av_load_find_model(void *, void *);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x(s16);
#else
extern void mathutil_mtxA_rotate_x(s32);
#endif
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_y(s16);
#else
extern void mathutil_mtxA_rotate_y(s32);
#endif
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_z(s16);
#else
extern void mathutil_mtxA_rotate_z(s32);
#endif
extern void gxutil_set_projectionv(f32 *);


/* REVIEW NOTE: face_set_projection and face_draw_model are inferred. Retail inlines both; the order of this unit's float
   literals (5, 0.1, 90000, 0, 1, then -0.02, 4e-5, 65536, 10430.378) is the order of their bodies. */
static void face_set_projection(u32 x, u32 y, u32 width, u32 height) {
    f32 persp[4][4];

    C_MTXPerspective(persp, 5.0f, (f32)width / (f32)height, 0.1f, 90000.0f);
    gx_cache_set_projection(persp, 0);
    GXSetViewport(x, y, width, height, 0.0f, 1.0f);
    gx_cache_set_scissor(x, y, width, height);
}

static void face_draw_model(void *model, u32 id) {
    f32 view[3][4];

    av_disp_get_mtx_table();
    mathutil_mtxA_to_mtx(view);
    model = av_load_find_model(model, "KAO");
    if (model != NULL) {
        mathutil_mtxA_from_mtxB_mult_right(view);
        mathutil_mtxA_rotate_x(-0x4000);
        mathutil_mtxA_rotate_z(-0x4000);
        mathutil_mtxA_translate_z(-0.02f);
        if (game_get_submode() == 41) {
            FaceRacer *racer = car_get_body(id);
            u32 seed;
            f32 a;
            f32 b;
            f32 k;
            f32 rx;
            f32 ry;

            if (racer->spin_angle != 0) {
                if (racer->spin_dir != 0) {
                    mathutil_mtxA_rotate_z(-racer->spin_angle);
                } else {
                    mathutil_mtxA_rotate_z(racer->spin_angle);
                }
            }
            seed = racer->momentum_x ^ racer->momentum_y ^ racer->momentum_z;
            k = 4e-5f * racer->drag;
            a = ((seed ^ racer->angular_momentum_y) & 0xFFFF) / 65536.0f;
            b = ((seed ^ racer->angular_momentum_x) & 0xFFFF) / 65536.0f;
            rx = k * a;
            ry = k * b;
            mathutil_mtxA_rotate_x((s16)(10430.378f * rx) * 2);
            mathutil_mtxA_rotate_y((s16)(10430.378f * ry) * 2);
        }
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(model);
    }
}

static inline void face_set_copy_clear(void) {
    GXColor c = { 0, 0, 0, 0 };
    gx_cache_set_copy_clear(c, 0xFFFFFF);
}

void FaceDisp(void) {
    f32 saved[3][4];
    f32 viewport[6];
    f32 proj[7];
    u32 sx;
    u32 sy;
    u32 sw;
    u32 sh;
    void *model;
    s32 i;
    FaceEntry_2 *e;
    f32 energy;
    s32 period;
    f32 t;
    f64 size;

    if (camera_get_view_count() <= 1 && (s32)face_heap != -1) {
        face_switch_to_heap();
        mathutil_mtx_copy(av_system_mathutil_data->mtxB, saved);
        GXGetViewportv(viewport);
        GXGetScissor(&sx, &sy, &sw, &sh);
        GXGetProjectionv(proj);
        frustum_save();
        gx_cache_set_z_mode(1, 7, 0);
        face_set_projection(512, 352, 128, 128);
        e = (FaceEntry_2 *)face_entries;
        for (i = 0; i < face_entry_count; i++, e++) {
            if (e->shown_rank < 6) {
                if (game_get_submode() == 42) {
                    e->shake_timer = e->hop_timer = 0;
                }
                {
                    FaceVec_2 zero = { 0.0f, 0.0f, 0.0f };
                    mathutil_mtxA_from_view_look_at(&e->eye_pos, &zero);
                }
                mathutil_mtxA_to_mtx(av_system_mathutil_data->mtxB);
                if (e->shake_timer != 0 && game_get_submode() == 41) {
                    if (e->shake_timer % 3 == 0) {
                        objput_set_add_color(0.5f, 0.5f, 0.5f, 0.5f);
                    } else {
                        objput_set_add_color(0.1f, 0.1f, 0.1f, 0.5f);
                    }
                } else {
                    objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
                }
                energy = car_get_energy(e->car_index);
                if (energy < 25.0f && game_get_submode() == 41) {
                    period = 30;
                    if (energy < 15.0f) {
                        period = 15;
                    }
                    t = (game_frame_count % period) / (f32)period;
                    t = t < 0.1f ? 0.1f : (t > 1.0f ? 1.0f : t);
                    av_material_set_ambient_color(1.0f, t, t);
                } else {
                    av_material_set_ambient_color(1.0f, 1.0f, 1.0f);
                }
                model = face_models[e->car_index];
                mathutil_mtxA_from_identity();
                gx_cache_set_tex_copy_src(512, 352, 128, 128);
                size = 64.0;
                gx_cache_set_tex_copy_dst(size, size, 5, 1);
                face_set_copy_clear();
                GXCopyTex(e->texture, 1);
                render_apply_clear_color();
                if (model != NULL) {
                    face_draw_model(model, e->car_index);
                    GXCopyTex(e->texture, 1);
                }
                GXInvalidateTexAll();
                objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
        gx_cache_set_z_mode(1, 3, 1);
        frustum_restore();
        mathutil_mtx_copy(saved, av_system_mathutil_data->mtxB);
        GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
        gx_cache_set_scissor(sx, sy, sw, sh);
        gxutil_set_projectionv(proj);
        face_restore_heap();
    }
}
/* fzgx:end FaceDisp */

/* Unknown retail objects: three string literals that nothing reads. Probably a stripped function's, which loaded the
 * face of one story character. */
static char face_str_goroh[] = "goroh";
static char face_str_face_cv4_tpl[] = "%s_face_cv4.tpl";
static char face_str_face_cv5_tpl[] = "%s_face_cv5.tpl";

/* fzgx:begin face_get_entry */
FaceListEntry *face_get_entry(s32 index) {
    return &face_entries[index];
}
/* fzgx:end face_get_entry */

/* fzgx:begin face_is_players_only */
u32 face_is_players_only(void) {
    return face_players_only;
}
/* fzgx:end face_is_players_only */

/* fzgx:begin face_get_entry_count */
u8 face_get_entry_count(void) {
    return face_entry_count;
}
/* fzgx:end face_get_entry_count */

/* fzgx:begin face_find_by_rank */
FaceListEntry *face_find_by_rank(s32 player) {
    s32 i;

    for (i = 0; i < face_entry_count; i++) {
        if (player == face_entries[i].shown_rank) {
            if (game_get_submode(player) == 0x29 &&
                (car_get_flags(face_entries[i].car_index) & 0x20000880) != 0) {
                return 0;
            }
            return &face_entries[i];
        }
    }
    return 0;
}
/* fzgx:end face_find_by_rank */

/* fzgx:begin face_compare_rank */
// face_compare_rank: 3-way byte comparison (a > b returns 1, a < b returns -1, a == b returns 0)
s32 face_compare_rank(u8* a, u8* b) {
    u8 va = *a;
    u8 vb = *b;
    s32 diff_ab;
    s32 diff_ba;
    if (va > vb) {
        return 1;
    }
    diff_ab = va - vb;
    diff_ba = vb - va;
    return (diff_ab | diff_ba) >> 31;
}
/* fzgx:end face_compare_rank */

/* fzgx:begin face_get_rank */
u8 face_get_rank(u32 index) {
    u8 values[4];
    u8 j;
    u32 i;

    if ((s32)face_players_only != 0) {
        if (index >= 4) {
            OSPanic("face.c", 0x4f3, "Not Player CarId!");
        }
        for (i = 0; (u8)i < face_entry_count; i++) {
            values[(u8)i] = car_get_rank((u8)i);
        }
        qsort(values, face_entry_count, 1, (int (*)(const void *, const void *))face_compare_rank);
        for (j = 0; j < face_entry_count; j++) {
            if (values[j] == car_get_rank(index)) {
                return j;
            }
        }
        return values[index];
    }
    return car_get_rank(index);
}
/* fzgx:end face_get_rank */

/* fzgx:begin face_switch_to_heap */
// Makes the face heap current and keeps the old one.
void face_switch_to_heap(void) {
    face_prev_heap = OSSetCurrentHeap(face_heap);
}
/* fzgx:end face_switch_to_heap */

/* fzgx:begin face_restore_heap */
void face_restore_heap(void) {
    OSSetCurrentHeap(face_prev_heap);
}
/* fzgx:end face_restore_heap */

/* fzgx:begin face_get_heap */
u32 face_get_heap(void) {
    return face_heap;
}
/* fzgx:end face_get_heap */
