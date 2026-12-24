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

extern u32 game_rand_seed;
#include "game/game_main.h"
#include "mathutil_data.h"
extern u8 som_lz_header[32];

extern f32 mathutil_sin(s32 angle);
/* SMB1 mathutil_vec_normalize_len (DOL mathutil asm) */
/* SMB1 mathutil_mtxA_tf_vec (DOL mathutil asm) */
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);
extern void gx_cache_set_ind_tex_order(s32, s32, s32);
extern void gx_cache_set_ind_tex_coord_scale(s32, s32, s32);
extern void gx_cache_set_tev_ind_tile(s32, s32, u16, u16, u16, u16, s32, s32, s32, s32);
extern void camera_reset_viewport(s32 index);
extern s32 camera_is_sphere_visible(void *pos, f32 radius);
extern void camera_get_view_prev_pos(u8 index, void *out);
extern void camera_get_view_interest(u8 index, void *out);
extern void camera_get_view_up(u8 index, void *out);
extern s32 camera_is_view_driving(u8 index);
extern s32 camera_is_live_stage_shot(void);
extern s32 coli_get_trigger_area_flags(void *data, s32 mode);
extern s16 game_get_submode(void);
extern void car_get_ground_normal(s32 car_index, Vec3 *out);
extern void car_get_body_mtx(s32 car_index, void *out);
extern u32 car_get_flags(s32 car_index);
extern f32 car_get_speed(s32 car_index);
extern void background_init_common(void);
extern void background_set_add_color(GXColor *color);
extern void background_update_common(void);
extern void background_draw_common(void);
extern u32 background_get_view_count_mask(void);
extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern f32 get_perspective_tan(void);
extern void bg_lig_spawn_thunder(Vec3 *a, Vec3 *b, s16 kind);

void *mdlload_count_archive_models(AvModelArchive *model);
void mdlload_count_model(void *resource);
void bg_lig_init_spot_lights(BgLigWork *work);
void bg_lig_exit_spot_lights(BgLigWork *work);
s32 bg_lig_is_rain_hidden(void);
void bg_lig_draw_spot_lights(BgLigWork *work, u32 view_count_mask);
void bg_lig_reset_saved_fog(BgLigWork *work, s32 view);
void bg_lig_init_flash(BgLigWork *work);
void bg_lig_init_rain_road_textures(BgLigWork *work);
void bg_lig_init_undrawn_clouds(BgLigWork *work);
void bg_lig_calc_view_move_sq(BgLigWork *work, int view);
void bg_lig_select_rain_road_drops(BgLigWork *work, u32 view);
void bg_lig_update_flash_fog(BgLigWork *work, u32 view);
void bg_lig_update_undrawn_clouds(BgLigWork *work);
void bg_lig_update_flash(BgLigWork *work);
void bg_lig_spawn_random_thunder(void);
void bg_lig_update_spot_lights(BgLigWork *work, u32 view_count_mask);
void bg_lig_append_rain_road_stages(void *state);
void bg_lig_spawn_undrawn_cloud(BgLigCloud *e);

extern u8 mdlload_model_count;
s32 bg_lig_rain_road_last_tex_coord;
s32 bg_lig_rain_road_last_tex_map;
s32 bg_lig_rain_road_last_tex_mtx;
s32 bg_lig_rain_road_last_tev_stage;
s32 bg_lig_rain_road_last_ind_stage;

void *mdlload_model_archive(const char *path, void *texture) {
    return mdlload_count_archive_models(av_load_model_archive(path, texture));
}

void *mdlload_model_archive_from_memory(void *data, void *base, void *texture) {
    return mdlload_count_archive_models(av_load_model_archive_from_memory(data, base, texture));
}

void *mdlload_model_archive_lz(void *name, void *textures) {
    u8 local[0x58];
    u32 size1;
    u32 size0;
    void *buffer1;
    u8 *data;
    void *buffer0;
    AvModelArchive *object;

    if (load_open(name, local) == 0) {
        return 0;
    }
    if (load_read(local, som_lz_header, 32, 0) < 0) {
        return 0;
    }

    size0 = (PPC_LWBRX(som_lz_header, 0) + 39) & ~31;
    size1 = (PPC_LWBRX(som_lz_header, 4) + 31) & ~31;

    buffer0 = alloc_from_heap(__OSCurrHeap, ((size1 + 31) & ~31) + 32, "mdlload.c", 0x7a);
    data = (u8 *)buffer0 + 32;
    if (data == 0) {
        return 0;
    }
    buffer1 = alloc_from_heap(__OSCurrHeap, size0, "mdlload.c", 0x80);
    if (buffer1 == 0) {
        return 0;
    }
    if (load_read(local, buffer1, size0, 0) < 0) {
        return 0;
    }
    if (load_close(local) == 0) {
        return 0;
    }
    som_decode_mem(buffer1, data);
    alloc_free_to_heap(__OSCurrHeap, buffer1, "mdlload.c", 0x8e);
    DCFlushRange(data, size1);
    object = av_load_model_archive_from_memory(data, buffer0, textures);
    object->flags &= ~AV_MODEL_ARCHIVE_CALLER_STORAGE;
    return mdlload_count_archive_models(object);
}

// Reads the size from the header and decodes the .lz straight from the file.
void *mdlload_model_archive_lz_unbuffered(void *name, void *textures) {
    u8 buffer[0x58];
    u32 data_size;
    AvModelArchive *result;
    u32 aligned_size;
    void *data;

    if (load_open(name, buffer) == 0) {
        return 0;
    }
    if (load_read(buffer, som_lz_header, 32, 0) < 0) {
        return 0;
    }

    (void)PPC_LWBRX(som_lz_header, 0);
    data_size = PPC_LWBRX(som_lz_header, 4);
    aligned_size = (data_size + 0x1f) & ~0x1f;
    data = alloc_from_heap(__OSCurrHeap, ((aligned_size + 0x1f) & ~0x1f) + 0x20, "mdlload.c", 0x7a);
    result = (AvModelArchive *)((u8 *)data + 0x20);
    if (result == 0) {
        return 0;
    }
    if (load_close(buffer) == 0) {
        return 0;
    }

    som_decode_file_async(name, result);
    DCFlushRange(result, aligned_size);
    result = av_load_model_archive_from_memory(result, data, textures);
    result->flags &= ~AV_MODEL_ARCHIVE_CALLER_STORAGE;
    return mdlload_count_archive_models(result);
}

void *mdlload_texture_list(void *name) {
    return av_load_texture_list(name);
}

void *mdlload_texture_list_from_memory(void *data, void *base) {
    return av_load_texture_list_from_memory(data, base);
}

void *mdlload_texture_list_lz(void *name) {
    u8 file[96];
    u32 size2;
    u32 size;
    void *compressed_data;
    s32 *aligned;
    void *data;
    struct AvTextureList *result;

    if (load_open(name, file) == 0) {
        return 0;
    }
    if (load_read(file, som_lz_header, 0x20, 0) < 0) {
        return 0;
    }

    size = (PPC_LWBRX(som_lz_header, 0) + 0x27) & ~0x1f;
    size2 = (PPC_LWBRX(som_lz_header, 4) + 0x1f) & ~0x1f;

    data = alloc_from_heap(__OSCurrHeap, ((size2 + 0x1f) & ~0x1f) + 0x20, "mdlload.c", 0x1d6);
    aligned = (s32 *)(((uintptr_t)data + 0x3f) & ~(uintptr_t)0x1f);
    if (aligned == 0) {
        return 0;
    }
    compressed_data = alloc_from_heap(__OSCurrHeap, size, "mdlload.c", 0x1dc);
    if (compressed_data == 0) {
        return 0;
    }
    if (load_read(file, compressed_data, size, 0) < 0) {
        return 0;
    }
    if (load_close(file) == 0) {
        return 0;
    }

    som_decode_mem(compressed_data, aligned);
    alloc_free_to_heap(__OSCurrHeap, compressed_data, "mdlload.c", 0x1ea);
    DCFlushRange(aligned, size2);

    result = av_load_texture_list_from_memory(aligned, data);
    result->flags = 0;
    return result;
}

void *mdlload_texture_list_lz_unbuffered(void *name) {
    u8 buffer[96];
    s32 *aligned;
    u32 size;
    struct AvTextureList *list;
    u32 first_header_word;
    u32 unpacked_size;

    if (load_open(name, buffer) == 0) {
        return 0;
    }
    if (load_read(buffer, som_lz_header, 32, 0) < 0) {
        return 0;
    }

    first_header_word = PPC_LWBRX(som_lz_header, 0);
    unpacked_size = PPC_LWBRX(som_lz_header, 4);
    size = (unpacked_size + 31) & ~31;
    list = alloc_from_heap(__OSCurrHeap, (((size + 31) & ~31) + 32), "mdlload.c", 470);
    aligned = (s32 *)(((uintptr_t)list + 63) & ~(uintptr_t)31);
    if (aligned == NULL) {
        return 0;
    }
    if (load_close(buffer) == 0) {
        return 0;
    }

    som_decode_file_async(name, aligned);
    DCFlushRange(aligned, size);
    list = av_load_texture_list_from_memory(aligned, list);
    list->flags = 0;
    return list;
}

void *mdlload_count_archive_models(AvModelArchive *model) {
    s32 index;

    if (model != 0 && model > (AvModelArchive *)OSGetArenaHi()) {
        for (index = 0; index < (s32)model->count; index++) {
            mdlload_count_model(model->entries[index].name);
        }
    }

    return model;
}

// Counts one model; nothing reads the counter.
void mdlload_count_model(void *resource) {
    mdlload_model_count++;
}

// bg_lig_load: empty in retail (single blr).
void bg_lig_load(void) {
}


void bg_lig_init(void) {
    BgLigWork *state = (BgLigWork *)current_background.work;

    state->spots.count = 0;
    background_init_common();
    bg_lig_init_spot_lights(state);
    state->object_index = -1;
}

/* Per view: rain and saved fog; then flash, clouds and rain road. */
void bg_lig_start(void) {
    BgLigWork *work = (BgLigWork *)current_background.work;
    s32 count = camera_get_view_count();
    s32 view;

    for (view = 0; view < count; view++) {
        camera_setup_view(view);
        rain_init_view(&work->rain, view);
        bg_lig_reset_saved_fog(work, view);
        camera_reset_viewport(view);
    }
    bg_lig_init_undrawn_clouds(work);
    bg_lig_init_flash(work);
    bg_lig_init_rain_road_textures(work);
}

void bg_lig_update(void) {
    int count;
    int view;
    BgLigWork *work;
    u32 view_count_mask;

    work = (BgLigWork *)current_background.work;
    background_update_common();
    view_count_mask = background_get_view_count_mask();
    count = camera_get_view_count();
    for (view = 0; view < count; view++) {
        camera_setup_view(view);
        bg_lig_calc_view_move_sq(work, view);
        if (bg_lig_is_rain_hidden() == 0) {
            rain_update_view(&work->rain, view, work->lightning.brightness, work->view_distance[view], 30.0f);
        }
        bg_lig_select_rain_road_drops(work, view);
        bg_lig_update_flash_fog(work, view);
        camera_reset_viewport(view);
    }
    bg_lig_update_undrawn_clouds(work);
    bg_lig_update_flash(work);
    bg_lig_spawn_random_thunder();
    bg_lig_update_spot_lights(work, view_count_mask);
}

void bg_lig_exit(void) {
    bg_lig_exit_spot_lights((BgLigWork *)current_background.work);
}

/* Draws rain and spot lights. */
void bg_lig_draw(void) {
    u32 view;
    BgLigWork *work;
    u32 view_count_mask;

    view = camera_get_current_view();
    work = (BgLigWork *)current_background.work;
    background_draw_common();
    view_count_mask = background_get_view_count_mask();

    if (bg_lig_is_rain_hidden() == 0) {
        rain_draw_view(&work->rain, work->view_distance[view], 30.0f);
    }

    bg_lig_draw_spot_lights(work, view_count_mask);
}

// bg_lig_noop: empty in retail (single blr).
void bg_lig_noop(void) {
}

s32 bg_lig_is_rain_hidden(void) {
    s16 car_index;
    u8 data[8];

    car_index = camera_get_current_view_car();
    if (car_index != -1 && camera_is_view_driving(camera_get_current_view()) != 0 &&
        (car_get_flags(car_index) & 0x20) != 0) {
        return 1;
    }

    if (camera_is_live_stage_shot() != 0) {
        return 1;
    }

    camera_get_view_pos(camera_get_current_view(), data);
    return coli_get_trigger_area_flags(data, 1);
}



void bg_lig_init_spot_lights(BgLigWork *work) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    count = work->spots.count;
    while (count > 0) {
        light->point_count = 1;
        spot_light_init_peek(light);
        count--;
        light++;
    }
}

// Iterate through items in a structure, calling spot_light_exit on each.
void bg_lig_exit_spot_lights(BgLigWork *work) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    count = work->spots.count;
    while (count > 0) {
        spot_light_exit(light);
        count--;
        light++;
    }
}


void bg_lig_update_spot_lights(BgLigWork *work, u32 view_count_mask) {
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
            light->color.x = PPC_FABS(mathutil_sin((182.04444885253906f * game_frame_count)));
            light->color.y = PPC_FABS(mathutil_sin((0.5 * (182.04444885253906f * game_frame_count))));
            light->color.z = PPC_FABS(mathutil_sin((2.0 * (182.04444885253906f * game_frame_count))));
        }
        spot_light_update_rot(light, view_count_mask);
        count--;
        light++;
    }
}

/* Process each model-load entry in the caller-provided table. */
void bg_lig_draw_spot_lights(BgLigWork *work, u32 view_count_mask) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    count = work->spots.count;
    while (count > 0) {
        spot_light_draw(light, view_count_mask);
        count--;
        light++;
    }
}


void bg_lig_spawn_random_thunder(void) {
    CourseFile **root;
    s32 i;
    CourseSpawn *item;

    if (game_get_submode() == 0x28) {
        return;
    }

    root = &stcoli_data;
    i = 0;
    item = (*root)->spawns;
    while (i < (*root)->spawn_count) {
        if (item->flags & 1) {
            s32 random_value;
            s32 divisor;
            s32 remainder;

            random_value = (game_rand_seed * 0x676A4B6B + 0x33CB);
            game_rand_seed = random_value;
            random_value = (random_value >> 16) & 0x7FFF;
            divisor = (u16)item->rot_x;
            remainder = random_value % divisor;
            if ((remainder >> 7) == 0) {
                bg_lig_spawn_thunder(&item->pos, &item->scale, item->rot_y);
            }
        }
        i++;
        item++;
    }
}

void bg_lig_calc_view_move_sq(BgLigWork *work, int view) {
    Vec3 a;
    Vec3 b;
    camera_get_view_pos(view, &a);
    camera_get_view_prev_pos(view, &b);
    work->view_distance[view] = mathutil_vec_distance_sq(&a, &b) < 30.0f ? mathutil_vec_distance_sq(&a, &b) : 30.0f;
}

void bg_lig_init_flash(BgLigWork *work) {
    work->lightning.pause = 200;
}

void bg_lig_update_flash(BgLigWork *work) {
    GXColor color;
    GXColor white;
    GXColor pink;
    GXColor from, to, add_color;
    f32 brightness;
    f32 color_scale;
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
    brightness = lightning->brightness;
    white.r = 0xFF;
    white.g = 0xFF;
    white.b = 0xFF;
    white.a = 0x80;
    pink.r = 0xEB;
    pink.g = 0xB4;
    pink.b = 0xD2;
    pink.a = 0x80;
    if (brightness > (0.99000001f)) {
        color = white;
        color.r = (color.r * brightness);
        color.g = (color.g * brightness);
        color.b = (color.b * brightness);
        color.a = (color.a * brightness);
    } else {
        to = pink;
        from = white;
        color = color_blend(&from, &to, ((0.5f) * lightning->brightness));
        color_scale = lightning->brightness / (1.64999998f);
        color.r = (color.r * color_scale);
        color.g = (color.g * color_scale);
        color.b = (color.b * color_scale);
        color.a = (color.a * color_scale);
    }
    add_color = color;
    background_set_add_color(&add_color);
}

void bg_lig_reset_saved_fog(BgLigWork *work, s32 view) {
    work->saved_fog[view].key.type = -1;
}

void bg_lig_update_flash_fog(BgLigWork *work, u32 view) {
    u8 view_pos[0x18];
    u32 result;
    FogChannel *entry = &stage_view_fogs[view];
    FogChannel *cached = &work->saved_fog[view];

    camera_get_view_pos(view, view_pos);
    result = coli_get_trigger_area_flags(view_pos, 1);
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

void bg_lig_init_rain_road_textures(BgLigWork *work) {
    RainRippleWork *ripples = &work->ripples;
    u8 *noise;
    s32 intensity_range[16] = {0, 0, 14, 14, 0, 0, 14, 14, 12, 12, 9, 9, 12, 12, 9, 9};
    s32 base_chance[16] = {0, 0, -180, -180, 0, 0, -180, -180, -30, -30, 0, 0, -30, -30, 0, 0};
    s32 slope_x[16] = {0, 0, 20, -20, 0, 0, 20, -20, 10, -10, -10, 10, 10, -10, -10, 10};
    s32 slope_y[16] = {0, 0, 20, 20, 0, 0, -20, -20, 10, 10, -10, -10, -10, -10, 10, 10};
    int block, col, row, texel, byte_index, odd, chance, intensity, slope;
    int frame, drop, density, y, x, drop_x;
    mem_util_set(ripples->noise, 0, sizeof(ripples->noise));
    noise = ripples->noise;
    for (block=0; block<16; block++) {
        for(row=0;row<8;row++) {
            for(col=0;col<8;col++) {
                texel=row*8+col;
                byte_index=texel/2;
                odd=texel%2;
                if(byte_index+block*32<512) {
                    chance=base_chance[block];
                    slope=slope_x[block];
                    if(slope>0) chance+=col*slope;
                    else chance+=(col-7)*slope;
                    slope=slope_y[block];
                    if(slope>0) chance+=row*slope;
                    else chance+=(row-7)*slope;
                    if(rand15()%100<chance) {
                        intensity=rand15()%intensity_range[block];
                        if(odd) noise[block*32+byte_index]|=intensity;
                        else noise[block*32+byte_index]|=intensity<<4;
                    }
                }
            }
        }
    }
    DCFlushRange(ripples->noise, sizeof(ripples->noise));
    mem_util_set(ripples->frames, 0, sizeof(ripples->frames));
    for(density=0;density<4;density++) {
        ripples->densities[density]=density*3+1;
        for(frame=0;frame<8;frame++) {
            for(drop=0;drop<ripples->densities[density];drop++) {
                drop_x=rand15()%16;
                y=rand15()%16;
                ripples->frames[density][frame].pixels[drop_x+y*16]=16;
                ripples->frames[density][(frame+1)%8].pixels[drop_x+y*16]=1;
                ripples->frames[density][(frame+2)%8].pixels[drop_x+y*16]=17;
            }
        }
    }
    DCFlushRange(ripples->frames, sizeof(ripples->frames));
    GXInitTexObj(ripples->noise_tex_obj, ripples->noise,32,32,0,1,1,0);
    GXInitTexObjLOD(ripples->noise_tex_obj,1,1,0.0f,0.0f,0.0f,0,0,0);
    {
    int tex_frame, tex_density;
    for(tex_density=0;tex_density<4;tex_density++) {
        for(tex_frame=0;tex_frame<8;tex_frame++) {
            GXInitTexObj(ripples->frames[tex_density][tex_frame].tex_obj,ripples->frames[tex_density][tex_frame].pixels,16,16,2,1,1,0);
            GXInitTexObjLOD(ripples->frames[tex_density][tex_frame].tex_obj,0,0,0.0f,0.0f,0.0f,0,0,0);
        }
    }
    }
    GXInvalidateTexAll();
    current_background.material_callbacks[0] = (void *)bg_lig_append_rain_road_stages;
}

void bg_lig_select_rain_road_drops(BgLigWork *work, u32 view) {
    RainRippleWork *ripples = &work->ripples;
    Vec3 normal;
    Vec3 ref = {0.0f, 1.0f, 0.0f};
    s16 car_index;
    f32 cos_slope;
    s32 i;

    car_index = camera_get_current_view_car();
    if (car_index != -1 && camera_is_view_driving(view) && (car_get_flags(car_index) & 0x20)) {
        ripples->levels[view] = -1;
        return;
    }
    if (car_index != -1) {
        car_get_ground_normal(camera_get_current_view_car(), &normal);
        cos_slope = mathutil_vec_cos_between_unchecked(&normal, &ref);
        ripples->levels[view] = -1;
        for (i = 0; i < 4; i++) {
            if (cos_slope > 0.9f * ripples->densities[i] / ripples->densities[3]) {
                ripples->levels[view] = i;
            }
        }
        if ((game_frame_count & 7) == 0) {
            ripples->offset_s = rand15() / 32767.0f;
            ripples->offset_t = rand15() / 32767.0f;
        }
    } else {
        ripples->levels[view] = -1;
    }
}

typedef struct {
    u8 pad_0[0x15];
    u8 id;
} BgLigMaterial;

typedef struct {
    u8 pad_0[0x4];
    BgLigMaterial *material;
    u8 pad_8[0x4];
    s32 tev_stage;
    s32 tex_coord;
    s32 tex_mtx;
    s32 tex_map;
    s32 ind_stage;
} BgLigMaterialCallbackArg;

/* Callback stored by bg_lig_init_rain_road_textures in current_background.unk_2C[0]. Does nothing when the sel entry for camera_get_current_view's view is
 * -1, when state->unk_4->unk_15 is 2, or (unless it is 1) when the five state words equal the ones saved last time;
 * otherwise saves them, issues the GX setup calls with a 2x4 texture matrix (GXLoadTexMtxImm) and advances the words. */
void bg_lig_append_rain_road_stages(void *material_args) {
    BgLigMaterialCallbackArg *state = material_args;
    f32 mtx[3][4];
    BgLigWork *work;
    RainRippleWork *ripples;
    s32 used_tex_coord = state->tex_coord + 1;
    s32 end_tex_coord = state->tex_coord + 2;
    s32 first_tex_map = state->tex_map;
    s32 second_tex_map = first_tex_map + 1;
    s32 end_tex_map = first_tex_map + 2;
    s32 used_tex_mtx = state->tex_mtx + 3;
    s32 end_tex_mtx = state->tex_mtx + 6;
    s32 tev_stage = state->tev_stage;
    s32 end_tev_stage = tev_stage + 1;
    s32 ind_stage = state->ind_stage;
    s32 end_ind_stage = ind_stage + 1;
    u32 view;
    u8 mode;
    f32 scale;

    view = camera_get_current_view();
    work = (BgLigWork *)current_background.work;
    ripples = &work->ripples;
    if (ripples->levels[view] == -1) {
        return;
    }
    mode = state->material->id;
    if (mode == 2 ||
        (mode != 1 && bg_lig_rain_road_last_tex_coord == state->tex_coord && bg_lig_rain_road_last_tex_map == state->tex_map &&
         bg_lig_rain_road_last_tex_mtx == state->tex_mtx && bg_lig_rain_road_last_tev_stage == state->tev_stage &&
         bg_lig_rain_road_last_ind_stage == state->ind_stage)) {
        return;
    }
    bg_lig_rain_road_last_tex_coord = state->tex_coord;
    bg_lig_rain_road_last_tex_map = state->tex_map;
    bg_lig_rain_road_last_tex_mtx = state->tex_mtx;
    bg_lig_rain_road_last_tev_stage = state->tev_stage;
    bg_lig_rain_road_last_ind_stage = state->ind_stage;
    gx_cache_set_tev_op(tev_stage, 1);
    gx_cache_set_tev_order(tev_stage, used_tex_coord, second_tex_map, 4);
    gx_cache_set_tex_coord_gen2(used_tex_coord, 1, 4, used_tex_mtx, 0, 0x7D);
    gx_cache_load_tex_obj(ripples->noise_tex_obj, second_tex_map);
    gx_cache_set_tev_swap_mode(tev_stage, 0, 0);
    mtx[0][0] = ripples->scale_s;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[0][3] = ripples->offset_s;
    mtx[1][0] = 0.0f;
    scale = work->view_distance[view] < 23.0f ? work->view_distance[view] : 23.0f;
    scale = 1.0f - scale / 24.0f;
    mtx[1][1] = ripples->scale_t * scale;
    mtx[1][2] = 0.0f;
    mtx[1][3] = ripples->offset_t;
    GXLoadTexMtxImm(mtx, used_tex_mtx, 1);
    gx_cache_set_ind_tex_order(ind_stage, used_tex_coord, first_tex_map);
    gx_cache_load_tex_obj(ripples->frames[ripples->levels[view]][(game_frame_count >> 1) & 7].tex_obj, first_tex_map);
    gx_cache_set_tev_ind_tile(tev_stage, ind_stage, 0x10, 0x10, 0x10, 0x10, 2, 1, 0, 0);
    gx_cache_set_ind_tex_coord_scale(state->ind_stage, 4, 4);
    state->ind_stage = end_ind_stage;
    state->tev_stage = end_tev_stage;
    state->tex_coord = end_tex_coord;
    state->tex_map = end_tex_map;
    state->tex_mtx = end_tex_mtx;
}

/* pos += dir * len */
static inline void bg_lig_cloud_offset(Vec3 *pos, Vec3 *dir, f32 len) {
    pos->x += dir->x * len;
    pos->y += dir->y * len;
    pos->z += dir->z * len;
}

/* *out = range * a random value in [-0.5, 0.5] */
static inline void bg_lig_cloud_rand_range(f32 *out, f32 range, s32 r) {
    *out = range * (r / 32767.0f - 0.5f);
}

/* one step of the executable's random generator, game_rand_seed */
void bg_lig_spawn_undrawn_cloud(BgLigCloud *e) {
    Vec3 eye;
    Vec3 prev_eye;
    Vec3 interest;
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
    s32 car_index;
    f32 base;
    f32 dist;
    f32 t;
    s32 r;

    camera_get_view_pos(0, &eye);
    camera_get_view_prev_pos(0, &prev_eye);
    camera_get_view_interest(0, &interest);
    camera_get_view_up(0, &up);
    car_index = camera_get_current_view_car();
    if (car_index < 0) {
        return;
    }
    dir = forward;
    car_get_body_mtx(car_index, av_system_mathutil_data->mtxA);
    mathutil_mtxA_tf_vec(&dir, &dir);
    mathutil_vec_normalize_len(&dir);
    get_perspective(&a, &b, &c, &d);
    pos = eye;
    t = 1.5f * (rand15() / 32767.0f) - 0.5f;
    base = car_get_speed(car_index) / 10.0f;
    r = rand15();
    dist = base + (c + t * (100.0f - c));
    bg_lig_cloud_offset(&pos, &dir, dist);
    bg_lig_cloud_rand_range(&s, (dist / 10.0f) * get_perspective_tan(), r);
    r = rand15();
    bg_lig_cloud_offset(&pos, &up, s);
    mathutil_vec_cross_prod(&dir, &up, &side);
    bg_lig_cloud_rand_range(&s, b * (dist * get_perspective_tan()), r);
    bg_lig_cloud_offset(&pos, &side, s);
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

// bg_lig_init_undrawn_clouds: iterate through 4 structures, calling bg_lig_spawn_undrawn_cloud on each.
void bg_lig_init_undrawn_clouds(BgLigWork *work) {
    int i;

    for (i = 0; i < 4; i++) {
        bg_lig_spawn_undrawn_cloud(&work->sparks[i]);
    }
}

/* Distance from pos to the nearest view. */
static inline f32 bg_lig_nearest_view_dist(Vec3 *pos) {
    Vec3 v;
    u32 count;
    u32 j;
    f32 best;

    count = camera_get_view_count();
    camera_get_view_pos(0, &v);
    best = mathutil_sqrt(mathutil_vec_distance_sq(pos, &v));
    for (j = 1; j < count; j++) {
        camera_get_view_pos(j, &v);
        best = best < mathutil_sqrt(mathutil_vec_distance_sq(pos, &v)) ? best : mathutil_sqrt(mathutil_vec_distance_sq(pos, &v));
    }
    return best;
}

/* out = base + dir * len */
static inline void add_scaled(Vec3 *out, Vec3 *base, Vec3 *dir, f32 len) {
    out->x = base->x + dir->x * len;
    out->y = base->y + dir->y * len;
    out->z = base->z + dir->z * len;
}

void bg_lig_update_undrawn_clouds(BgLigWork *work) {
    Vec3 eye;
    Vec3 at;
    Vec3 eye0;
    Vec3 at0;
    Vec3 dir;
    f32 step;
    s32 i;
    f32 best;

    camera_get_view_pos(0, &eye);
    camera_get_view_prev_pos(0, &at);
    step = 0.08f;
    for (i = 0; i < 3; i++) {
        work->sparks[i].count = work->sparks[i].count - 1;
        work->sparks[i].pos.x = work->sparks[i].pos.x + step;
        work->sparks[i].pos.z += 0.1f;
        work->sparks[i].phase = work->sparks[i].phase + work->sparks[i].step;
        best = bg_lig_nearest_view_dist(&work->sparks[i].pos);
        if (camera_is_sphere_visible(&work->sparks[i].pos, 4.0f) == 0) {
            bg_lig_spawn_undrawn_cloud(&work->sparks[i]);
        }
        if (work->sparks[i].count < -180 && best > 30.0f) {
            bg_lig_spawn_undrawn_cloud(&work->sparks[i]);
        }
    }
    work->sparks[i].count = work->sparks[i].count - 1;
    camera_get_view_pos(0, &eye0);
    camera_get_view_interest(0, &at0);
    dir.x = at0.x - eye0.x;
    dir.y = at0.y - eye0.y;
    dir.z = at0.z - eye0.z;
    mathutil_vec_normalize_len(&dir);
    add_scaled(&work->sparks[3].pos, &eye0, &dir, 20.0f);
    work->sparks[3].value = 70.0f;
}

/* sqrt(0.5); nothing in retail references it */
const f32 mdlload_unused_f32_sqrt_half = 0.70710677f;

// bg_lig_register_model: returns a constant.
s32 bg_lig_register_model(u32 kind, void *model) {
    return 0;
}
