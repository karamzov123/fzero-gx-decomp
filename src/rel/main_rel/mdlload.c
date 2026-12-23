#include "game/fog_channel.h"
#include "dol/av_model_archive.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the squared distances and the cross product of the math library's inline-asm kernels. */
#include "types.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/sprite_color.h"
#include "rel/main_rel/archive_load.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "game/rand.h"

typedef struct { u32 dummy[8]; } MdlTexObj;

extern u32 lbl_801A63C0;
#include "game/game_main.h"
#include "mathutil_data.h"
extern u8 lbl_1_bss_3BC0[32];

extern f32 lbl_8006D188(s32 angle);
/* SMB1 mathutil_vec_normalize_len (DOL mathutil asm) */
/* SMB1 mathutil_mtxA_tf_vec (DOL mathutil asm) */
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern void fn_800738E0(s32, s32, s32);
extern void fn_800739E0(s32, s32, s32);
#ifdef __MWERKS__
extern void fn_80073E8C(s32, s32, u16, s32, s32, s32, s32, s32, s32, s32);
#else
extern void fn_80073E8C(s32, s32, u16, u16, u16, u16, s32, s32, s32, s32);
#endif
extern void fn_1_627C(s32 index);
extern s32 fn_1_66B8(void *pos, f32 radius);
extern void fn_1_6898(u8 index, void *out);
extern void fn_1_6914(u8 index, void *out);
extern void fn_1_6990(u8 index, void *out);
extern s32 fn_1_6EC0(u8 index);
extern s32 fn_1_7000(void);
extern s32 fn_1_1FB80(void *data, s32 mode);
extern s16 fn_1_3F0C8(void);
extern void fn_1_862A8(s32 mode, Vec3 *out);
extern void fn_1_8636C(s32 mode, void *out);
extern u32 fn_1_864E8(s32 mode);
extern f32 fn_1_8652C(s32 mode);
extern void fn_1_9A508(void);
extern void fn_1_9A7A8(GXColor *color);
extern void fn_1_9AD54(void);
extern void fn_1_9AD88(Obj_1_data_2A7E0 *obj);
extern u32 fn_1_9D260(void);
extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern f32 get_perspective_tan(void);
extern void bg_lig_spawn_line_particle(Vec3 *a, Vec3 *b, s16 kind);

void *fn_1_D3B6C(AvModelArchive *model);
void fn_1_D3BE8(void *resource);
void fn_1_D3F24(BgLigWork *work);
void fn_1_D3F88(BgLigWork *work);
s32 fn_1_D3E90(void);
void fn_1_D4174(BgLigWork *work, u32 arg);
void fn_1_D47D8(BgLigWork *work, s32 view);
void fn_1_D4360(BgLigWork *work);
void fn_1_D4964(BgLigWork *work);
void fn_1_D5958(BgLigWork *work);
void fn_1_D42A8(BgLigWork *work, int view);
void fn_1_D4FFC(BgLigWork *work, u32 view);
void fn_1_D47F0(BgLigWork *work, u32 view);
void fn_1_D59A8(BgLigWork *work);
void fn_1_D4370(BgLigWork *work);
void fn_1_D41D8(void);
void fn_1_D3FDC(BgLigWork *work, u32 arg);
void fn_1_D523C(void *state);
void fn_1_D550C(MdlSpark *e);

extern u8 lbl_1_bss_7AD58;
s32 lbl_1_bss_7AD60;
s32 lbl_1_bss_7AD64;
s32 lbl_1_bss_7AD68;
s32 lbl_1_bss_7AD6C;
s32 lbl_1_bss_7AD70;

void *fn_1_D358C(const char *path, void *texture) {
    return fn_1_D3B6C(fn_80070F44(path, texture));
}

void *fn_1_D35B0(void *data, void *base, void *texture) {
    return fn_1_D3B6C(fn_80071100(data, base, texture));
}

void *fn_1_D35D4(void *name, void *user) {
    u8 local[0x58];
    u32 size1;
    u32 size0;
    void *buffer1;
    u8 *data;
    void *buffer0;
    AvModelArchive *object;

    if (fn_1_45730(name, local) == 0) {
        return 0;
    }
    if (fn_1_458A0(local, lbl_1_bss_3BC0, 32, 0) < 0) {
        return 0;
    }

    size0 = (PPC_LWBRX(lbl_1_bss_3BC0, 0) + 39) & ~31;
    size1 = (PPC_LWBRX(lbl_1_bss_3BC0, 4) + 31) & ~31;

    buffer0 = fn_1_45D0(__OSCurrHeap, ((size1 + 31) & ~31) + 32, "mdlload.c", 0x7a);
    data = (u8 *)buffer0 + 32;
    if (data == 0) {
        return 0;
    }
    buffer1 = fn_1_45D0(__OSCurrHeap, size0, "mdlload.c", 0x80);
    if (buffer1 == 0) {
        return 0;
    }
    if (fn_1_458A0(local, buffer1, size0, 0) < 0) {
        return 0;
    }
    if (fn_1_45850(local) == 0) {
        return 0;
    }
    som_decode_mem(buffer1, data);
    fn_1_46B4(__OSCurrHeap, buffer1, "mdlload.c", 0x8e);
    DCFlushRange(data, size1);
    object = fn_80071100(data, buffer0, user);
    object->flags &= ~AV_MODEL_ARCHIVE_CALLER_STORAGE;
    return fn_1_D3B6C(object);
}

// Loads, prepares, and submits the owner's model payload.
void *fn_1_D3768(void *name, void *user) {
    u8 buffer[0x58];
    u32 data_size;
    AvModelArchive *result;
    u32 aligned_size;
    void *data;

    if (fn_1_45730(name, buffer) == 0) {
        return 0;
    }
    if (fn_1_458A0(buffer, lbl_1_bss_3BC0, 32, 0) < 0) {
        return 0;
    }

    (void)PPC_LWBRX(lbl_1_bss_3BC0, 0);
    data_size = PPC_LWBRX(lbl_1_bss_3BC0, 4);
    aligned_size = (data_size + 0x1f) & ~0x1f;
    data = fn_1_45D0(__OSCurrHeap, ((aligned_size + 0x1f) & ~0x1f) + 0x20, "mdlload.c", 0x7a);
    result = (AvModelArchive *)((u8 *)data + 0x20);
    if (result == 0) {
        return 0;
    }
    if (fn_1_45850(buffer) == 0) {
        return 0;
    }

    som_decode_file_async(name, result);
    DCFlushRange(result, aligned_size);
    result = fn_80071100(result, data, user);
    result->flags &= ~AV_MODEL_ARCHIVE_CALLER_STORAGE;
    return fn_1_D3B6C(result);
}

void *fn_1_D3884(void *name) {
    return fn_80071484(name);
}

void *fn_1_D38A4(void *data, void *base) {
    return fn_80071678(data, base);
}

void *fn_1_D38C4(void *name) {
    u8 path[96];
    u32 size2;
    u32 size;
    void *data2;
    s32 *aligned;
    void *data;
    struct AvTextureList *result;

    if (fn_1_45730(name, path) == 0) {
        return 0;
    }
    if (fn_1_458A0(path, lbl_1_bss_3BC0, 0x20, 0) < 0) {
        return 0;
    }

    size = (PPC_LWBRX(lbl_1_bss_3BC0, 0) + 0x27) & ~0x1f;
    size2 = (PPC_LWBRX(lbl_1_bss_3BC0, 4) + 0x1f) & ~0x1f;

    data = fn_1_45D0(__OSCurrHeap, ((size2 + 0x1f) & ~0x1f) + 0x20, "mdlload.c", 0x1d6);
    aligned = (s32 *)(((uintptr_t)data + 0x3f) & ~(uintptr_t)0x1f);
    if (aligned == 0) {
        return 0;
    }
    data2 = fn_1_45D0(__OSCurrHeap, size, "mdlload.c", 0x1dc);
    if (data2 == 0) {
        return 0;
    }
    if (fn_1_458A0(path, data2, size, 0) < 0) {
        return 0;
    }
    if (fn_1_45850(path) == 0) {
        return 0;
    }

    som_decode_mem(data2, aligned);
    fn_1_46B4(__OSCurrHeap, data2, "mdlload.c", 0x1ea);
    DCFlushRange(aligned, size2);

    result = fn_80071678(aligned, data);
    result->flags = 0;
    return result;
}

void *fn_1_D3A4C(void *name) {
    u8 buffer[96];
    s32 *aligned;
    u32 size;
    struct AvTextureList *list;
    u32 value0;
    u32 value1;

    if (fn_1_45730(name, buffer) == 0) {
        return 0;
    }
    if (fn_1_458A0(buffer, lbl_1_bss_3BC0, 32, 0) < 0) {
        return 0;
    }

    value0 = PPC_LWBRX(lbl_1_bss_3BC0, 0);
    value1 = PPC_LWBRX(lbl_1_bss_3BC0, 4);
    size = (value1 + 31) & ~31;
    list = fn_1_45D0(__OSCurrHeap, (((size + 31) & ~31) + 32), "mdlload.c", 470);
    aligned = (s32 *)(((uintptr_t)list + 63) & ~(uintptr_t)31);
    if (aligned == NULL) {
        return 0;
    }
    if (fn_1_45850(buffer) == 0) {
        return 0;
    }

    som_decode_file_async(name, aligned);
    DCFlushRange(aligned, size);
    list = fn_80071678(aligned, list);
    list->flags = 0;
    return list;
}

void *fn_1_D3B6C(AvModelArchive *model) {
    s32 index;

    if (model != 0 && model > (AvModelArchive *)OSGetArenaHi()) {
        for (index = 0; index < (s32)model->count; index++) {
            fn_1_D3BE8(model->entries[index].name);
        }
    }

    return model;
}

// Increment the model-loader byte counter.
void fn_1_D3BE8(void *resource) {
    lbl_1_bss_7AD58++;
}

// fn_1_D3C00: empty in retail (single blr).
void fn_1_D3C00(void) {
}


void fn_1_D3C04(void) {
    BgLigWork *state = (BgLigWork *)lbl_1_data_2A7E0.unk_3C;

    state->spots.count = 0;
    fn_1_9A508();
    fn_1_D3F24(state);
    state->object_index = -1;
}

/* Initializes the model-loader state for every available entry. */
void fn_1_D3C58(void) {
    BgLigWork *work = (BgLigWork *)lbl_1_data_2A7E0.unk_3C;
    s32 count = fn_1_58C4();
    s32 view;

    for (view = 0; view < count; view++) {
        fn_1_5948(view);
        fn_1_105AB8(&work->rain, view);
        fn_1_D47D8(work, view);
        fn_1_627C(view);
    }
    fn_1_D5958(work);
    fn_1_D4360(work);
    fn_1_D4964(work);
}

void fn_1_D3CF4(void) {
    int count;
    int view;
    BgLigWork *work;
    u32 arg;

    work = (BgLigWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    arg = fn_1_9D260();
    count = fn_1_58C4();
    for (view = 0; view < count; view++) {
        fn_1_5948(view);
        fn_1_D42A8(work, view);
        if (fn_1_D3E90() == 0) {
            fn_1_106084(&work->rain, view, work->lightning.brightness, work->view_distance[view], 30.0f);
        }
        fn_1_D4FFC(work, view);
        fn_1_D47F0(work, view);
        fn_1_627C(view);
    }
    fn_1_D59A8(work);
    fn_1_D4370(work);
    fn_1_D41D8();
    fn_1_D3FDC(work, arg);
}

void fn_1_D3DDC(void) {
    fn_1_D3F88((BgLigWork *)lbl_1_data_2A7E0.unk_3C);
}

/* Refreshes the model state and applies the indexed limit when loading is inactive. */
void fn_1_D3E08(void) {
    u32 view;
    BgLigWork *work;
    u32 arg;

    view = fn_1_5910();
    work = (BgLigWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD88(&lbl_1_data_2A7E0);
    arg = fn_1_9D260();

    if (fn_1_D3E90() == 0) {
        fn_1_1067A8(&work->rain, work->view_distance[view], 30.0f);
    }

    fn_1_D4174(work, arg);
}

// fn_1_D3E8C: empty in retail (single blr).
void fn_1_D3E8C(void) {
}

s32 fn_1_D3E90(void) {
    s16 value;
    u8 data[8];

    value = camera_get_mode();
    if (value != -1 && fn_1_6EC0(fn_1_5910()) != 0 &&
        (fn_1_864E8(value) & 0x20) != 0) {
        return 1;
    }

    if (fn_1_7000() != 0) {
        return 1;
    }

    fn_1_681C(fn_1_5910(), data);
    return fn_1_1FB80(data, 1);
}



void fn_1_D3F24(BgLigWork *work) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    count = work->spots.count;
    while (count > 0) {
        light->point_count = 1;
        fn_1_103090(light);
        count--;
        light++;
    }
}

// Iterate through items in a structure, calling fn_1_1030A4 on each.
void fn_1_D3F88(BgLigWork *work) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    count = work->spots.count;
    while (count > 0) {
        fn_1_1030A4(light);
        count--;
        light++;
    }
}


void fn_1_D3FDC(BgLigWork *work, u32 arg) {
    s32 count;
    SpotLight *light = work->spots.lights;
    count = work->spots.count;
    while (count > 0) {
        if ((light->flags >> 28) & 1) {
            light->color.x = 0.65f;
            light->color.y = 0.75f;
            light->color.z = 1.0f;
        } else if ((light->flags >> 29) & 1) {
            light->color.x = 1.0f;
            light->color.y = 0.0f;
            light->color.z = 0.0f;
        } else {
            light->color.x = PPC_FABS(lbl_8006D188((182.04444885253906f * lbl_801A66A0)));
            light->color.y = PPC_FABS(lbl_8006D188((0.5 * (182.04444885253906f * lbl_801A66A0))));
            light->color.z = PPC_FABS(lbl_8006D188((2.0 * (182.04444885253906f * lbl_801A66A0))));
        }
        fn_1_1030D4(light, arg);
        count--;
        light++;
    }
}

/* Process each model-load entry in the caller-provided table. */
void fn_1_D4174(BgLigWork *work, u32 arg) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    count = work->spots.count;
    while (count > 0) {
        fn_1_103264(light, arg);
        count--;
        light++;
    }
}


void fn_1_D41D8(void) {
    CourseFile **root;
    s32 i;
    CourseSpawn *item;

    if (fn_1_3F0C8() == 0x28) {
        return;
    }

    root = &lbl_1_bss_3BE0;
    i = 0;
    item = (*root)->spawns;
    while (i < (*root)->spawn_count) {
        if (item->flags & 1) {
            s32 random_value;
            s32 divisor;
            s32 remainder;

            random_value = (lbl_801A63C0 * 0x676A4B6B + 0x33CB);
            lbl_801A63C0 = random_value;
            random_value = (random_value >> 16) & 0x7FFF;
            divisor = (u16)item->rot_x;
            remainder = random_value % divisor;
            if ((remainder >> 7) == 0) {
                bg_lig_spawn_line_particle(&item->pos, &item->scale, item->rot_y);
            }
        }
        i++;
        item++;
    }
}

void fn_1_D42A8(BgLigWork *work, int view) {
    Vec3 a;
    Vec3 b;
    fn_1_681C(view, &a);
    fn_1_6898(view, &b);
    work->view_distance[view] = mathutil_vec_distance_sq(&a, &b) < 30.0f ? mathutil_vec_distance_sq(&a, &b) : 30.0f;
}

void fn_1_D4360(BgLigWork *work) {
    work->lightning.pause = 200;
}

void fn_1_D4370(BgLigWork *work) {
    GXColor color;
    GXColor white;
    GXColor pink;
    GXColor from, to, sp8;
    f32 temp_f4;
    f32 temp_f4_2;
    LightningWork *lightning = &work->lightning;
    s32 i;

    if (lightning->pause != 0) {
        lightning->pause--;
        if (lightning->pause <= 0) {
            lightning->count = rand15() % 3 + 1;
            lightning->index = 0;
            for (i = 0; i < lightning->count; i++) {
                lightning->strengths[i] = rand15() % 2 ? 1.0f : 0.5f;
                lightning->delays[i] = rand15() % 60 + 10;
            }
            lightning->timer = lightning->delays[lightning->index];
            lightning->brightness = lightning->strengths[lightning->index];
        }
    } else {
        lightning->timer--;
        lightning->brightness = lightning->brightness - 0.025f > 0.0f ? lightning->brightness - 0.025f : 0.0f;
        if (lightning->index == lightning->count - 1) {
            if (lightning->brightness <= 0.0f) {
                lightning->pause = rand15() % 180 + 120;
                lightning->timer = 0;
                lightning->brightness = 0.0f;
            }
        } else if (lightning->timer <= 0) {
            lightning->index++;
            lightning->timer = lightning->delays[lightning->index];
            lightning->brightness = lightning->brightness + lightning->strengths[lightning->index] < 1.0f
                                        ? lightning->brightness + lightning->strengths[lightning->index]
                                        : 1.0f;
        }
    }
    temp_f4 = lightning->brightness;
    white.r = 0xFF;
    white.g = 0xFF;
    white.b = 0xFF;
    white.a = 0x80;
    pink.r = 0xEB;
    pink.g = 0xB4;
    pink.b = 0xD2;
    pink.a = 0x80;
    if (temp_f4 > (0.99000001f)) {
        color = white;
        color.r = (color.r * temp_f4);
        color.g = (color.g * temp_f4);
        color.b = (color.b * temp_f4);
        color.a = (color.a * temp_f4);
    } else {
        to = pink;
        from = white;
        color = fn_1_539CC(&from, &to, ((0.5f) * lightning->brightness));
        temp_f4_2 = lightning->brightness / (1.64999998f);
        color.r = (color.r * temp_f4_2);
        color.g = (color.g * temp_f4_2);
        color.b = (color.b * temp_f4_2);
        color.a = (color.a * temp_f4_2);
    }
    sp8 = color;
    fn_1_9A7A8(&sp8);
}

void fn_1_D47D8(BgLigWork *work, s32 view) {
    work->saved_fog[view].key.type = -1;
}

void fn_1_D47F0(BgLigWork *work, u32 view) {
    u8 temp[0x18];
    u32 result;
    FogChannel *entry = &lbl_1_bss_6D620[view];
    FogChannel *cached = &work->saved_fog[view];

    fn_1_681C(view, temp);
    result = fn_1_1FB80(temp, 1);
    if (work->lightning.brightness > 0.0f && !(result & 1)) {
        if (cached->key.type == -1) {
            *cached = *entry;
        }
        entry->key.type = 4;
        entry->key.start = 0.0f;
        entry->key.end = 3000.0f * (1.0f - work->lightning.brightness) + 100.0f * work->lightning.brightness;
        entry->key.r = 0x17;
        entry->key.g = 0x1a;
        entry->key.b = 0x1d;
    } else if (cached->key.type != -1) {
        *entry = *cached;
        cached->key.type = -1;
    }
}

void fn_1_D4964(BgLigWork *work) {
    RainRippleWork *ripples = &work->ripples;
    u8 *noise;
    s32 loc_C8[16] = {0, 0, 14, 14, 0, 0, 14, 14, 12, 12, 9, 9, 12, 12, 9, 9};
    s32 loc_88[16] = {0, 0, -180, -180, 0, 0, -180, -180, -30, -30, 0, 0, -30, -30, 0, 0};
    s32 loc_48[16] = {0, 0, 20, -20, 0, 0, 20, -20, 10, -10, -10, 10, 10, -10, -10, 10};
    s32 loc_8[16] = {0, 0, 20, 20, 0, 0, -20, -20, 10, 10, -10, -10, -10, -10, 10, 10};
    int v10, v18, v15, v19, v21, v16, v25, v33, slope;
    int v40, v47, v35, y, x, v53;
    fn_80008BEC(ripples->noise, 0, sizeof(ripples->noise));
    noise = ripples->noise;
    for (v10=0; v10<16; v10++) {
        for(v15=0;v15<8;v15++) {
            for(v18=0;v18<8;v18++) {
                v19=v15*8+v18;
                v21=v19/2;
                v16=v19%2;
                if(v21+v10*32<512) {
                    v25=loc_88[v10];
                    slope=loc_48[v10];
                    if(slope>0) v25+=v18*slope;
                    else v25+=(v18-7)*slope;
                    slope=loc_8[v10];
                    if(slope>0) v25+=v15*slope;
                    else v25+=(v15-7)*slope;
                    if(rand15()%100<v25) {
                        v33=rand15()%loc_C8[v10];
                        if(v16) noise[v10*32+v21]|=v33;
                        else noise[v10*32+v21]|=v33<<4;
                    }
                }
            }
        }
    }
    DCFlushRange(ripples->noise, sizeof(ripples->noise));
    fn_80008BEC(ripples->frames, 0, sizeof(ripples->frames));
    for(v35=0;v35<4;v35++) {
        ripples->densities[v35]=v35*3+1;
        for(v40=0;v40<8;v40++) {
            for(v47=0;v47<ripples->densities[v35];v47++) {
                v53=rand15()%16;
                y=rand15()%16;
                ripples->frames[v35][v40].pixels[v53+y*16]=16;
                ripples->frames[v35][(v40+1)%8].pixels[v53+y*16]=1;
                ripples->frames[v35][(v40+2)%8].pixels[v53+y*16]=17;
            }
        }
    }
    DCFlushRange(ripples->frames, sizeof(ripples->frames));
    GXInitTexObj(ripples->noise_tex_obj, ripples->noise,32,32,0,1,1,0);
    GXInitTexObjLOD(ripples->noise_tex_obj,1,1,0.0f,0.0f,0.0f,0,0,0);
    {
    int v58, v56;
    for(v56=0;v56<4;v56++) {
        for(v58=0;v58<8;v58++) {
            GXInitTexObj(ripples->frames[v56][v58].tex_obj,ripples->frames[v56][v58].pixels,16,16,2,1,1,0);
            GXInitTexObjLOD(ripples->frames[v56][v58].tex_obj,0,0,0.0f,0.0f,0.0f,0,0,0);
        }
    }
    }
    GXInvalidateTexAll();
    lbl_1_data_2A7E0.unk_2C[0] = (void *)fn_1_D523C;
}

void fn_1_D4FFC(BgLigWork *work, u32 view) {
    RainRippleWork *ripples = &work->ripples;
    Vec3 pos;
    Vec3 ref = {0.0f, 1.0f, 0.0f};
    s16 mode;
    f32 dist;
    s32 i;

    mode = camera_get_mode();
    if (mode != -1 && fn_1_6EC0(view) && (fn_1_864E8(mode) & 0x20)) {
        ripples->levels[view] = -1;
        return;
    }
    if (mode != -1) {
        fn_1_862A8(camera_get_mode(), &pos);
        dist = lbl_8006D6FC(&pos, &ref);
        ripples->levels[view] = -1;
        for (i = 0; i < 4; i++) {
            if (dist > 0.9f * ripples->densities[i] / ripples->densities[3]) {
                ripples->levels[view] = i;
            }
        }
        if ((lbl_801A66A0 & 7) == 0) {
            ripples->offset_s = rand15() / 32767.0f;
            ripples->offset_t = rand15() / 32767.0f;
        }
    } else {
        ripples->levels[view] = -1;
    }
}

typedef struct {
    u8 pad_0[0x15];
    u8 unk_15;
} D523C_Mode;

typedef struct {
    u8 pad_0[0x4];
    D523C_Mode *unk_4;
    u8 pad_8[0x4];
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
} D523C_State;

/* Callback stored by fn_1_D4964 in lbl_1_data_2A7E0.unk_2C[0]. Does nothing when the sel entry for fn_1_5910's port is
 * -1, when state->unk_4->unk_15 is 2, or (unless it is 1) when the five state words equal the ones saved last time;
 * otherwise saves them, issues the GX setup calls with a 2x4 texture matrix (GXLoadTexMtxImm) and advances the words. */
void fn_1_D523C(void *arg) {
    D523C_State *state = arg;
    f32 mtx[3][4];
    BgLigWork *work;
    RainRippleWork *ripples;
    s32 n10_1 = state->unk_10 + 1;
    s32 n10_2 = state->unk_10 + 2;
    s32 n18 = state->unk_18;
    s32 n18_1 = n18 + 1;
    s32 n18_2 = n18 + 2;
    s32 n14_3 = state->unk_14 + 3;
    s32 n14_6 = state->unk_14 + 6;
    s32 nC = state->unk_C;
    s32 nC_1 = nC + 1;
    s32 n1C = state->unk_1C;
    s32 n1C_1 = n1C + 1;
    u32 port;
    u8 mode;
    f32 scale;

    port = fn_1_5910();
    work = (BgLigWork *)lbl_1_data_2A7E0.unk_3C;
    ripples = &work->ripples;
    if (ripples->levels[port] == -1) {
        return;
    }
    mode = state->unk_4->unk_15;
    if (mode == 2 ||
        (mode != 1 && lbl_1_bss_7AD60 == state->unk_10 && lbl_1_bss_7AD64 == state->unk_18 &&
         lbl_1_bss_7AD68 == state->unk_14 && lbl_1_bss_7AD6C == state->unk_C &&
         lbl_1_bss_7AD70 == state->unk_1C)) {
        return;
    }
    lbl_1_bss_7AD60 = state->unk_10;
    lbl_1_bss_7AD64 = state->unk_18;
    lbl_1_bss_7AD68 = state->unk_14;
    lbl_1_bss_7AD6C = state->unk_C;
    lbl_1_bss_7AD70 = state->unk_1C;
    fn_80072EDC(nC, 1);
    fn_800734A8(nC, n10_1, n18_1, 4);
    fn_800745A4(n10_1, 1, 4, n14_3, 0, 0x7D);
    fn_80073778(ripples->noise_tex_obj, n18_1);
    fn_80072AB0(nC, 0, 0);
    mtx[0][0] = ripples->scale_s;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[0][3] = ripples->offset_s;
    mtx[1][0] = 0.0f;
    scale = work->view_distance[port] < 23.0f ? work->view_distance[port] : 23.0f;
    scale = 1.0f - scale / 24.0f;
    mtx[1][1] = ripples->scale_t * scale;
    mtx[1][2] = 0.0f;
    mtx[1][3] = ripples->offset_t;
    GXLoadTexMtxImm(mtx, n14_3, 1);
    fn_800738E0(n1C, n10_1, n18);
    fn_80073778(ripples->frames[ripples->levels[port]][(lbl_801A66A0 >> 1) & 7].tex_obj, n18);
    fn_80073E8C(nC, n1C, 0x10, 0x10, 0x10, 0x10, 2, 1, 0, 0);
    fn_800739E0(state->unk_1C, 4, 4);
    state->unk_1C = n1C_1;
    state->unk_C = nC_1;
    state->unk_10 = n10_2;
    state->unk_18 = n18_2;
    state->unk_14 = n14_6;
}

/* pos += dir * len */
static inline void spark_offset(Vec3 *pos, Vec3 *dir, f32 len) {
    pos->x += dir->x * len;
    pos->y += dir->y * len;
    pos->z += dir->z * len;
}

/* *out = range * a random value in [-0.5, 0.5] */
static inline void spark_rand_range(f32 *out, f32 range, s32 r) {
    *out = range * (r / 32767.0f - 0.5f);
}

/* one step of the executable's random generator, lbl_801A63C0 */
void fn_1_D550C(MdlSpark *e) {
    Vec3 eye;
    Vec3 at;
    Vec3 v48;
    Vec3 zero = {0.0f, 0.0f, 0.0f}; /* unused: retail keeps only its .rodata initializer */
    static const Vec3 forward = {0.0f, 0.0f, -1.0f};
    Vec3 dir;
    Vec3 up;
    Vec3 side;
    Vec3 pos;
    f32 size;
    f32 s;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    s32 mode;
    f32 base;
    f32 dist;
    f32 t;
    s32 r;

    fn_1_681C(0, &eye);
    fn_1_6898(0, &at);
    fn_1_6914(0, &v48);
    fn_1_6990(0, &up);
    mode = camera_get_mode();
    if (mode < 0) {
        return;
    }
    dir = forward;
    fn_1_8636C(mode, lbl_801A6D00->mtxA);
    lbl_8006E1C0(&dir, &dir);
    lbl_8006D668(&dir);
    get_perspective(&a, &b, &c, &d);
    pos = eye;
    t = 1.5f * (rand15() / 32767.0f) - 0.5f;
    base = fn_1_8652C(mode) / 10.0f;
    r = rand15();
    dist = base + (c + t * (100.0f - c));
    spark_offset(&pos, &dir, dist);
    spark_rand_range(&s, (dist / 10.0f) * get_perspective_tan(), r);
    r = rand15();
    spark_offset(&pos, &up, s);
    mathutil_vec_cross_prod(&dir, &up, &side);
    spark_rand_range(&s, b * (dist * get_perspective_tan()), r);
    spark_offset(&pos, &side, s);
    e->pos = pos;
    size = 136.0f * (1.0f - t);
    e->scale.x = size;
    e->scale.y = size;
    e->scale.z = size;
    e->value = (90.0f + base) * (0.6f + 0.4f * (rand15() / 32767.0f));
    e->phase = rand15();
    e->step = 96.0f * (rand15() / 32767.0f - 0.5f);
    e->count = 20;
}

// fn_1_D5958: iterate through 4 structures, calling fn_1_D550C on each.
void fn_1_D5958(BgLigWork *work) {
    int i;

    for (i = 0; i < 4; i++) {
        fn_1_D550C(&work->sparks[i]);
    }
}

/* Distance from pos to the nearest player. */
static inline f32 nearest_player_dist(Vec3 *pos) {
    Vec3 v;
    u32 count;
    u32 j;
    f32 best;

    count = fn_1_58C4();
    fn_1_681C(0, &v);
    best = lbl_8006D0B4(mathutil_vec_distance_sq(pos, &v));
    for (j = 1; j < count; j++) {
        fn_1_681C(j, &v);
        best = best < lbl_8006D0B4(mathutil_vec_distance_sq(pos, &v)) ? best : lbl_8006D0B4(mathutil_vec_distance_sq(pos, &v));
    }
    return best;
}

/* out = base + dir * len */
static inline void add_scaled(Vec3 *out, Vec3 *base, Vec3 *dir, f32 len) {
    out->x = base->x + dir->x * len;
    out->y = base->y + dir->y * len;
    out->z = base->z + dir->z * len;
}

void fn_1_D59A8(BgLigWork *work) {
    Vec3 eye;
    Vec3 at;
    Vec3 eye0;
    Vec3 at0;
    Vec3 dir;
    f32 step;
    s32 i;
    f32 best;

    fn_1_681C(0, &eye);
    fn_1_6898(0, &at);
    step = 0.08f;
    for (i = 0; i < 3; i++) {
        work->sparks[i].count = work->sparks[i].count - 1;
        work->sparks[i].pos.x = work->sparks[i].pos.x + step;
        work->sparks[i].pos.z += 0.1f;
        work->sparks[i].phase = work->sparks[i].phase + work->sparks[i].step;
        best = nearest_player_dist(&work->sparks[i].pos);
        if (fn_1_66B8(&work->sparks[i].pos, 4.0f) == 0) {
            fn_1_D550C(&work->sparks[i]);
        }
        if (work->sparks[i].count < -180 && best > 30.0f) {
            fn_1_D550C(&work->sparks[i]);
        }
    }
    work->sparks[i].count = work->sparks[i].count - 1;
    fn_1_681C(0, &eye0);
    fn_1_6914(0, &at0);
    dir.x = at0.x - eye0.x;
    dir.y = at0.y - eye0.y;
    dir.z = at0.z - eye0.z;
    lbl_8006D668(&dir);
    add_scaled(&work->sparks[3].pos, &eye0, &dir, 20.0f);
    work->sparks[3].value = 70.0f;
}

/* sqrt(0.5); nothing in retail references it */
const f32 lbl_1_rodata_6320 = 0.70710677f;

// fn_1_D5C68: returns a constant.
s32 fn_1_D5C68(u32 arg0, void *arg1) {
    return 0;
}
