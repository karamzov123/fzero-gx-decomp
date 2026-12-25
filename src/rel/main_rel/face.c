#include "game/load_command.h"
#include "dolphin/gx/GXEnum.h"
#include "game/main_rel/car_flags.h"
#include "dol/av.h"
#include "dol/mtx.h"
#include "game/main_rel/face_types.h"
#include "dolphin/os/OSInternal.h"
#include "dolphin/gx/GXInternal.h"
#include "rel/main_rel/frustum_api.h"
#include "dol/render.h"
#include "rel/main_rel/game_api.h"
#include "dolphin/os_address.h"
#include "game/main_rel/car_types.h"
#include "game/mode.h"
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/load_handle.h"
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

/* flags of the entries of face_entries */
#define FACE_UNUSED_FLAG 0x40000000  /* only cleared */
#define FACE_NO_IMAGE 0x80000000  /* the picture did not load; nothing reads it */

/* the faces: entries, model archive and texture list per car, car count, entry count, players-only flag */
FaceListEntry *face_entries = 0;
void **face_models = 0;
void **face_textures = 0;
u8 face_car_num = 0;
u8 face_entry_count = 0;
u32 face_players_only = 0;
u32 face_heap_size;
uintptr_t face_heap_memory;

extern void face_switch_to_heap(void);
extern void face_restore_heap(void);
extern u32 car_get_flags(int index);
extern u8 car_get_rank(u32);
#include "msl/stdlib.h"
#include "dol/avfile.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/effect_api.h"
#include "game/car_id.h"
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

extern s8 car_get_kind(s8 index);
extern void *car_get_data(s8 index);
#include "game/story_progress.h"
#include "minmax.h"

/* Loads the face texture and model of one car. */
s32 face_load(u8 car_index) {
    char buf[0x78];
    LoadHandle res;
    s32 sid;
    Car *ptr;
    s16 f;
    char *chara_name;
    u8 stock_car;
    u8 color_variant;
    struct AvTextureList *list;
    AvTextureFile *aligned;
    u32 size;
    u32 *aligned2;
    u32 size2;
    AvModelArchive *archive;

    av_file_change_dir("chara");
    sid = (s8)car_index;
    stock_car = sels_get_stock_car(car_get_kind(sid));
    ptr = car_get_data(sid);
    chara_name = rob_chara_file_names[sels_get_car_chara_id(stock_car)];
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
    if (mode_current == MD_STORY) {
        switch (story_progress.chapter) {
        case 3:
            if (stock_car == CAR_BFALCON) sprintf(buf, "falcon_face_st3.tpl");
            break;
        case 5:
            if (stock_car == CAR_BFALCON) sprintf(buf, "falcon_face_st5.tpl");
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
        list = face_textures[car_index];
    } else {
        list = alloc_from_heap(__OSCurrHeap, OSRoundUp32B(size) + 0x20, "face.c", 0xD2);
    }
    aligned = (AvTextureFile *)(((uintptr_t)list + 0x3F) & ~0x1F);
    DCInvalidateRange(aligned, size);
    load_read(&res, aligned, size, 0);
    list->count = aligned->count;
    list->entries = aligned->entries;
    list->file = aligned;
    list->flags = 0;
    face_textures[car_index] = list;
    sprintf(buf, "%s_face.gma", chara_name);
    if (mode_current == MD_STORY) {
        switch (story_progress.chapter) {
        case 3:
            if (stock_car == CAR_BFALCON) sprintf(buf, "falcon_face_st3.gma");
            break;
        case 5:
            if (stock_car == CAR_BFALCON) sprintf(buf, "falcon_face_st5.gma");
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
        archive = face_models[car_index];
    } else {
        archive = alloc_from_heap(__OSCurrHeap, OSRoundUp32B(size2) + AV_ARCHIVE_HEADER_SIZE, "face.c", 0x121);
    }
    aligned2 = (u32 *)((u8 *)archive + AV_ARCHIVE_HEADER_SIZE);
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

void face_init(void) {
    u32 texsize;
    s32 i;
    FaceListEntry *obj;
    u8 idx;

    face_switch_to_heap();
    face_entries = alloc_zeroed_from_heap(__OSCurrHeap, 6 * sizeof(*obj), "face.c", 0x15F);
    face_players_only = 0;
    idx = car_get_count();
    face_car_num = idx;
    face_models = alloc_zeroed_from_heap(__OSCurrHeap, idx * sizeof(void *), "face.c", 0x173);
    face_textures = alloc_zeroed_from_heap(__OSCurrHeap, face_car_num * sizeof(void *), "face.c", 0x174);
    texsize = GXGetTexBufferSize(0x40, 0x40, GX_TF_RGB5A3, 0, 0);
    obj = face_entries;
    for (i = 0; i < 6; i++) {
        Vec3 init = { 0.0f, 0.0f, 1.8f };
        obj->pos = init;
        obj->change_delay = 0;
        obj->car_index = 0xFF;
        obj->flags &= ~FACE_NO_IMAGE;
        obj->flags &= ~FACE_UNUSED_FLAG;
        obj->texture = alloc_from_heap(__OSCurrHeap, texsize, "face.c", 0x18A);
        memset(obj->texture, 0, 4);
        obj++;
    }
    face_restore_heap();
}
/* fzgx:end face_init */

/* fzgx:begin face_preload */

void face_preload(u8 *racer_colors) {
    s32 color_bit;
    char *chara_name;
    u8 color_variant;
    s8 chapter;
    s32 i;
    char path[0x80];
    char story_path[0x80];

    av_file_change_dir("chara");

    load_queue_file("face_gma.arc", LOAD_CMD_ARCHIVE);
    load_queue_file("face_tpl.arc", LOAD_CMD_ARCHIVE);
    for (i = 0; i < (s8)car_get_count(); i++, racer_colors++) {
        chara_name = rob_chara_file_names[sels_get_car_chara_id((s8)sels_get_stock_car(car_get_kind(i)))];
        car_get_data(i);
        color_bit = 31 - PPC_CNTLZW((s8)*racer_colors);
        color_variant = color_bit;
        color_variant %= 4;
        if (color_variant != 0 && color_variant != 4) {
            sprintf(path, "%s_face_cv%d.tpl", chara_name, color_variant);
            load_queue_file(path, LOAD_CMD_FILE);
        }
    }

    if (mode_current == MD_STORY) {
        chapter = story_progress.chapter;
        switch (chapter) {
        case 3:
            sprintf(story_path, "falcon_face_st3.gma");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "falcon_face_st3.tpl");
            load_queue_file(story_path, LOAD_CMD_FILE);
            break;
        case 5:
            sprintf(story_path, "falcon_face_st5.gma");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "falcon_face_st5.tpl");
            load_queue_file(story_path, LOAD_CMD_FILE);
            break;
        case 4:
            sprintf(story_path, "michael_face_st4_1.gma");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_1.tpl");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_2.gma");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_2.tpl");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_3.gma");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_3.tpl");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_4.gma");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_4.tpl");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_5.gma");
            load_queue_file(story_path, LOAD_CMD_FILE);
            sprintf(story_path, "michael_face_st4_5.tpl");
            load_queue_file(story_path, LOAD_CMD_FILE);
            break;
        }
    }

    av_file_change_dir("..");
}
/* fzgx:end face_preload */

/* fzgx:begin face_load_all */

extern u8 face_get_rank(u32);

void face_load_all(void) {
    FaceListEntry *obj;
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
            mask = BODY_NOT_RANKED | BODY_OUT_OF_COURSE | BODY_ENERGY_OUT;
            for (n = 0; (u32)n < face_car_num; n++) {
                if ((car_get_flags(n) & mask) == 0) {
                    face_entry_count++;
                }
            }
            if (face_entry_count > 6) {
                face_entry_count = 6;
            }
        }

        obj = face_entries;
        for (i = 0; (u32)i < face_entry_count; i++, obj++) {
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
        }

        count = 0;
        if ((s32)face_players_only != 0) {
            obj = face_entries;
            for (i = 0; (u32)i < face_entry_count; i++) {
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
                        obj->flags &= ~FACE_NO_IMAGE;
                    } else {
                        obj->flags |= FACE_NO_IMAGE;
                    }
                    count++;
                    obj++;
                }
            }
        } else {
            obj = face_entries;
            for (n = 0; (u32)n < face_car_num; n++) {
                u8 res = face_get_rank(n);
                s32 lim;
                if (obj == 0) {
                    face_restore_heap();
                    return;
                }
                lim = face_entry_count - 1;
                if ((res & 0xFF) <= lim && (u32)count <= lim) {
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
                        obj->flags &= ~FACE_NO_IMAGE;
                    } else {
                        obj->flags |= FACE_NO_IMAGE;
                    }
                    count++;
                    obj++;
                }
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

void face_update_pos(FaceListEntry *face) {
    Vec3 target_offset = { 0.0f, 0.0f, 0.0f };
    f32 target_z;
    f32 target_x;
    f32 target_y;
    f32 shake;
    u32 lab_v;

    lab_v = face->hop_timer;
    if (lab_v != 0) {
        if (lab_v > 35 && lab_v < 40) {
            target_offset.y = 0.08f;
        }
        if (lab_v > 25 && lab_v < 30) {
            target_offset.y = 0.08f;
        }
        if (lab_v < 20) {
            target_offset.y = 0.08f;
        }
    }
    face->pos.x += target_offset.x;
    face->pos.y -= target_offset.y;
    face->pos.z -= target_offset.z;
    if (face->hop_timer != 0) {
        face->pos.x += 0.1 * -face->pos.x;
        face->pos.y += 0.1 * -face->pos.y;
        face->pos.z += 0.1 * (1.8f - face->pos.z);
    } else if (face->shake_timer != 0) {
        shake = face->shake_timer / 10.0f;
        target_x = 0.5 * (shake * (EFFECT_RAND01() - 0.5));
        target_y = shake * (EFFECT_RAND01() - 0.5);
        target_z = 1.8f + shake * (EFFECT_RAND01() - 0.5);
        face->pos.x += 0.2 * (target_x - face->pos.x);
        face->pos.y += 0.2 * (target_y - face->pos.y);
        face->pos.z += 0.2 * (target_z - face->pos.z);
    } else {
        face->pos.x += 0.1 * -face->pos.x;
        face->pos.y += 0.1 * -face->pos.y;
        face->pos.z += 0.1 * (1.8f - face->pos.z);
    }
    face->eye_pos = face->pos;
}
/* fzgx:end face_update_pos */

/* fzgx:begin Face */

void Face(void *context) {
    s8 index;
    s32 car_id;
    u8 entry_index;
    FaceListEntry *entry;
    FaceListEntry *free_entry;
    u32 idx;
    u8 car;
    FaceListEntry *shown;
    FaceListEntry *ranked;
    u8 rank_index;
    u8 shown_index;
    u8 slot;
    s32 found;
    s32 pending;
    u8 free_index;
    u8 refresh_index;

    if (camera_get_view_count() <= 1 && (s32)face_heap != -1) {
        face_switch_to_heap();
        ranked = face_entries;
        for (rank_index = 0; rank_index < face_entry_count; rank_index++, ranked++) {
            ranked->rank = face_get_rank((u8)ranked->car_index);
        }
        entry = face_entries;
        for (entry_index = 0; entry_index < face_entry_count; entry_index++, entry++) {
            face_update_pos(entry);
            if (entry->hop_timer != 0) {
                entry->hop_timer--;
            }
            if (entry->shake_timer != 0) {
                entry->shake_timer--;
            }
            if ((car_get_flags(entry->car_index) & (BODY_HIT_WALL | BODY_HIT_CAR)) && game_get_submode() == SMD_GAME_RACE) {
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
            shown = face_entries;
            for (refresh_index = 0; refresh_index < face_entry_count; refresh_index++, shown++) {
                if ((s32)face_players_only == 0 && shown->shown_rank < 6 && shown->rank >= 6) {
                    idx = (u8)shown->car_index;
                    if (face_textures[idx] != NULL) {
                        av_load_free_texture_list(face_textures[idx]);
                        face_textures[idx] = NULL;
                    }
                    if (face_models[idx] != NULL) {
                        av_load_free_model_archive(face_models[idx]);
                        face_models[idx] = NULL;
                    }
                }
                if (shown->shown_rank != 0 && shown->rank == 0 && game_get_submode() == SMD_GAME_RACE) {
                    shown->hop_timer = 70;
                } else {
                    shown->hop_timer = 0;
                }
                shown->shown_rank = shown->rank;
                if ((s32)face_players_only != 0) {
                    shown->player = shown->car_index;
                } else {
                    shown->player = game_get_player_at_rank(shown->rank);
                }
            }
            if ((s32)face_players_only != 0) {
                continue;
            }
            index = entry_index;
            for (car = 0; car < face_car_num; car++) {
                car_id = car;
                slot = face_get_rank((u8)car_id);
                if (slot >= 6) {
                    continue;
                }
                shown = free_entry = face_entries;
                found = 1;
                for (shown_index = 0; shown_index < face_entry_count; shown_index++, shown++) {
                    if (shown->shown_rank < 6 && found && car == shown->car_index) {
                        found = 0;
                    }
                }
                if (!found) {
                    continue;
                }
                pending = 1;
                for (free_index = 0; free_index < face_entry_count; free_index++, free_entry++) {
                    if (free_entry->shown_rank >= 6 && pending) {
                        free_entry->shown_rank = slot;
                        free_entry->rank = slot;
                        free_entry->car_index = car_id;
                        free_entry->stock_car = sels_get_stock_car(car_get_kind(index));
                        if ((s32)face_players_only != 0) {
                            free_entry->player = (u32)car;
                        } else {
                            free_entry->player = game_get_player_at_rank(free_entry->rank);
                        }
                        if (face_load(car)) {
                            free_entry->flags &= ~FACE_NO_IMAGE;
                        } else {
                            free_entry->flags |= FACE_NO_IMAGE;
                        }
                        if (free_entry->rank == 0) {
                            free_entry->hop_timer = 70;
                        } else {
                            free_entry->hop_timer = 0;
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

#include "mathutil_data.h"
#include "game/game_main.h"

extern f32 car_get_energy(u32);
extern CarBody *car_get_body(int index);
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
    gx_cache_set_projection(persp, GX_PERSPECTIVE);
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
        if (game_get_submode() == SMD_GAME_RACE) {
            CarBody *racer = car_get_body(id);
            u32 seed;
            f32 share_x;
            f32 share_y;
            f32 k;
            f32 angle_x;
            f32 angle_y;

            if (racer->spin_angle != 0) {
                if (racer->spin_dir != 0) {
                    mathutil_mtxA_rotate_z(-racer->spin_angle);
                } else {
                    mathutil_mtxA_rotate_z(racer->spin_angle);
                }
            }
            seed = *(u32 *)&racer->momentum.x ^ *(u32 *)&racer->momentum.y ^ *(u32 *)&racer->momentum.z;
            k = 4e-5f * racer->drag;
            share_x = ((seed ^ *(u32 *)&racer->angular_momentum.y) & 0xFFFF) / 65536.0f;
            share_y = ((seed ^ *(u32 *)&racer->angular_momentum.x) & 0xFFFF) / 65536.0f;
            angle_x = k * share_x;
            angle_y = k * share_y;
            mathutil_mtxA_rotate_x((s16)(10430.378f * angle_x) * 2);
            mathutil_mtxA_rotate_y((s16)(10430.378f * angle_y) * 2);
        }
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(model);
    }
}

static inline void face_set_copy_clear(void) {
    GXColor c = { 0, 0, 0, 0 };
    gx_cache_set_copy_clear(c, 0xFFFFFF);
}

void FaceDisp(void *context) {
    f32 saved[3][4];
    f32 viewport[6];
    f32 proj[7];
    u32 scissor_x;
    u32 scissor_y;
    u32 scissor_w;
    u32 scissor_h;
    void *model;
    s32 i;
    FaceListEntry *face;
    f32 energy;
    s32 period;
    f32 t;
    f64 size;

    if (camera_get_view_count() <= 1 && (s32)face_heap != -1) {
        face_switch_to_heap();
        mathutil_mtx_copy(av_system_mathutil_data->mtxB, saved);
        GXGetViewportv(viewport);
        GXGetScissor(&scissor_x, &scissor_y, &scissor_w, &scissor_h);
        GXGetProjectionv(proj);
        frustum_save();
        gx_cache_set_z_mode(1, GX_ALWAYS, 0);
        face_set_projection(512, 352, 128, 128);
        face = face_entries;
        for (i = 0; i < face_entry_count; i++, face++) {
            if (face->shown_rank < 6) {
                if (game_get_submode() == SMD_GAME_RACE_RESULT) {
                    face->shake_timer = face->hop_timer = 0;
                }
                {
                    Vec3 zero = { 0.0f, 0.0f, 0.0f };
                    mathutil_mtxA_from_view_look_at(&face->eye_pos, &zero);
                }
                mathutil_mtxA_to_mtx(av_system_mathutil_data->mtxB);
                if (face->shake_timer != 0 && game_get_submode() == SMD_GAME_RACE) {
                    if (face->shake_timer % 3 == 0) {
                        objput_set_add_color(0.5f, 0.5f, 0.5f, 0.5f);
                    } else {
                        objput_set_add_color(0.1f, 0.1f, 0.1f, 0.5f);
                    }
                } else {
                    objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
                }
                energy = car_get_energy(face->car_index);
                if (energy < 25.0f && game_get_submode() == SMD_GAME_RACE) {
                    period = 30;
                    if (energy < 15.0f) {
                        period = 15;
                    }
                    t = (game_frame_count % period) / (f32)period;
                    t = CLAMP_LOW_FIRST(t, 0.1f, 1.0f);
                    av_material_set_ambient_color(1.0f, t, t);
                } else {
                    av_material_set_ambient_color(1.0f, 1.0f, 1.0f);
                }
                model = face_models[face->car_index];
                mathutil_mtxA_from_identity();
                gx_cache_set_tex_copy_src(512, 352, 128, 128);
                size = 64.0;
                gx_cache_set_tex_copy_dst(size, size, GX_TF_RGB5A3, 1);
                face_set_copy_clear();
                GXCopyTex(face->texture, 1);
                render_apply_clear_color();
                if (model != NULL) {
                    face_draw_model(model, face->car_index);
                    GXCopyTex(face->texture, 1);
                }
                GXInvalidateTexAll();
                objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
        gx_cache_set_z_mode(1, GX_LEQUAL, 1);
        frustum_restore();
        mathutil_mtx_copy(saved, av_system_mathutil_data->mtxB);
        GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
        gx_cache_set_scissor(scissor_x, scissor_y, scissor_w, scissor_h);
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
s32 face_is_players_only(void) {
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
            if (game_get_submode() == 0x29 &&
                (car_get_flags(face_entries[i].car_index) & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE | BODY_NOT_RANKED)) != 0) {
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
