/* Counts and loads the models and textures of a scene; rain, lightning and lights of the group bg_lig. */
#include "dolphin/gx/GXEnum.h"
#include "game/main_rel/car_flags.h"
#include "game/float_constants.h"
#include "rel/main_rel/camera_api.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/av_material.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/main_rel/bg_lig_b_api.h"
#include "rel/main_rel/coli_api.h"
#include "dolphin/os_address.h"
#include "game/fog_channel.h"
#include "game/mode.h"
#include "dol/av_model_archive.h"
#include "rel/main_rel/load_api.h"
#include "game/load_handle.h"
#include "rel/main_rel/som_api.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/sprite_color.h"
#include "rel/main_rel/archive_load.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "game/rand.h"

#include "game/game_main.h"
#include "mathutil_data.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/game_api.h"
#include "minmax.h"
#include "rel/main_rel/reset_api.h"
extern u8 som_lz_header[0x20];

/* SMB1 mathutil_vec_normalize_len (DOL mathutil asm) */
/* SMB1 mathutil_mtxA_tf_vec (DOL mathutil asm) */
extern void car_get_ground_normal(int index, Vec3 *out);

AvModelArchive *mdlload_count_archive_models(AvModelArchive *model);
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
void bg_lig_append_rain_road_stages(AvMaterialCall *state);
void bg_lig_spawn_undrawn_cloud(BgLigCloud *cloud);

s32 bg_lig_rain_road_last_tex_coord;
s32 bg_lig_rain_road_last_tex_map;
s32 bg_lig_rain_road_last_tex_mtx;
s32 bg_lig_rain_road_last_tev_stage;
s32 bg_lig_rain_road_last_ind_stage;

AvModelArchive *mdlload_model_archive(const char *path, struct AvTextureList *textures) {
    return mdlload_count_archive_models(av_load_model_archive(path, textures));
}

AvModelArchive *mdlload_model_archive_from_memory(void *data, AvModelArchive *archive, struct AvTextureList *textures) {
    return mdlload_count_archive_models(av_load_model_archive_from_memory(data, archive, textures));
}

AvModelArchive *mdlload_model_archive_lz(const char *path, struct AvTextureList *textures) {
    LoadHandle local;
    u32 size1;
    u32 size0;
    void *buffer1;
    u8 *data;
    AvModelArchive *buffer0;
    AvModelArchive *object;

    if (load_open(path, &local) == 0) {
        return 0;
    }
    if (load_read(&local, som_lz_header, 32, 0) < 0) {
        return 0;
    }

    size0 = (PPC_LWBRX(som_lz_header, 0) + 39) & ~31;
    size1 = OSRoundUp32B(PPC_LWBRX(som_lz_header, 4));

    buffer0 = alloc_from_heap(__OSCurrHeap, OSRoundUp32B(size1) + AV_ARCHIVE_HEADER_SIZE, "mdlload.c", 0x7a);
    data = (u8 *)buffer0 + AV_ARCHIVE_HEADER_SIZE;
    if (data == 0) {
        return 0;
    }
    buffer1 = alloc_from_heap(__OSCurrHeap, size0, "mdlload.c", 0x80);
    if (buffer1 == 0) {
        return 0;
    }
    if (load_read(&local, buffer1, size0, 0) < 0) {
        return 0;
    }
    if (load_close(&local) == 0) {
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
AvModelArchive *mdlload_model_archive_lz_unbuffered(const char *path, struct AvTextureList *textures) {
    LoadHandle buffer;
    u32 data_size;
    AvModelArchive *result;
    u32 aligned_size;
    AvModelArchive *data;

    if (load_open(path, &buffer) == 0) {
        return 0;
    }
    if (load_read(&buffer, som_lz_header, 32, 0) < 0) {
        return 0;
    }

    (void)PPC_LWBRX(som_lz_header, 0);
    data_size = PPC_LWBRX(som_lz_header, 4);
    aligned_size = OSRoundUp32B(data_size);
    data = alloc_from_heap(__OSCurrHeap, OSRoundUp32B(aligned_size) + AV_ARCHIVE_HEADER_SIZE, "mdlload.c", 0x7a);
    result = (AvModelArchive *)((u8 *)data + AV_ARCHIVE_HEADER_SIZE);
    if (result == 0) {
        return 0;
    }
    if (load_close(&buffer) == 0) {
        return 0;
    }

    som_decode_file_async(path, result);
    DCFlushRange(result, aligned_size);
    result = av_load_model_archive_from_memory(result, data, textures);
    result->flags &= ~AV_MODEL_ARCHIVE_CALLER_STORAGE;
    return mdlload_count_archive_models(result);
}

struct AvTextureList *mdlload_texture_list(const char *path) {
    return av_load_texture_list(path);
}

struct AvTextureList *mdlload_texture_list_from_memory(struct AvTextureFile *data, struct AvTextureList *base) {
    return av_load_texture_list_from_memory(data, base);
}

struct AvTextureList *mdlload_texture_list_lz(const char *path) {
    LoadHandle file;
    u32 size2;
    u32 size;
    void *compressed_data;
    AvTextureFile *aligned;
    struct AvTextureList *data;
    struct AvTextureList *result;

    if (load_open(path, &file) == 0) {
        return 0;
    }
    if (load_read(&file, som_lz_header, 0x20, 0) < 0) {
        return 0;
    }

    size = (PPC_LWBRX(som_lz_header, 0) + 0x27) & ~0x1f;
    size2 = OSRoundUp32B(PPC_LWBRX(som_lz_header, 4));

    data = alloc_from_heap(__OSCurrHeap, OSRoundUp32B(size2) + 0x20, "mdlload.c", 0x1d6);
    aligned = (AvTextureFile *)(((uintptr_t)data + 0x3f) & ~(uintptr_t)0x1f);
    if (aligned == 0) {
        return 0;
    }
    compressed_data = alloc_from_heap(__OSCurrHeap, size, "mdlload.c", 0x1dc);
    if (compressed_data == 0) {
        return 0;
    }
    if (load_read(&file, compressed_data, size, 0) < 0) {
        return 0;
    }
    if (load_close(&file) == 0) {
        return 0;
    }

    som_decode_mem(compressed_data, aligned);
    alloc_free_to_heap(__OSCurrHeap, compressed_data, "mdlload.c", 0x1ea);
    DCFlushRange(aligned, size2);

    result = av_load_texture_list_from_memory(aligned, data);
    result->flags = 0;
    return result;
}

struct AvTextureList *mdlload_texture_list_lz_unbuffered(const char *path) {
    LoadHandle buffer;
    AvTextureFile *aligned;
    u32 size;
    struct AvTextureList *list;
    u32 first_header_word;
    u32 unpacked_size;

    if (load_open(path, &buffer) == 0) {
        return 0;
    }
    if (load_read(&buffer, som_lz_header, 32, 0) < 0) {
        return 0;
    }

    first_header_word = PPC_LWBRX(som_lz_header, 0);
    unpacked_size = PPC_LWBRX(som_lz_header, 4);
    size = OSRoundUp32B(unpacked_size);
    list = alloc_from_heap(__OSCurrHeap, (OSRoundUp32B(size) + 32), "mdlload.c", 470);
    aligned = (AvTextureFile *)(((uintptr_t)list + 63) & ~(uintptr_t)31);
    if (aligned == NULL) {
        return 0;
    }
    if (load_close(&buffer) == 0) {
        return 0;
    }

    som_decode_file_async(path, aligned);
    DCFlushRange(aligned, size);
    list = av_load_texture_list_from_memory(aligned, list);
    list->flags = 0;
    return list;
}

AvModelArchive *mdlload_count_archive_models(AvModelArchive *model) {
    s32 index;

    if (model != 0 && model > OSGetArenaHi()) {
        for (index = 0; index < model->count; index++) {
            mdlload_count_model(model->entries[index].name);
        }
    }

    return model;
}

// Counts one model; nothing reads the counter.
void mdlload_count_model(void *resource) {
    mdlload_model_count++;
}

void bg_lig_load(void) {
}

void bg_lig_init(void) {
    BgLigWork *state = current_background.work;

    state->spots.count = 0;
    background_init_common();
    bg_lig_init_spot_lights(state);
    state->object_index = -1;
}

/* Per view: rain and saved fog; then flash, clouds and rain road. */
void bg_lig_start(void) {
    BgLigWork *work = current_background.work;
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

    work = current_background.work;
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
    bg_lig_exit_spot_lights(current_background.work);
}

/* Draws rain and spot lights. */
void bg_lig_draw(void) {
    u32 view;
    BgLigWork *work;
    u32 view_count_mask;

    view = camera_get_current_view();
    work = current_background.work;
    background_draw_common();
    view_count_mask = background_get_view_count_mask();

    if (bg_lig_is_rain_hidden() == 0) {
        rain_draw_view(&work->rain, work->view_distance[view], 30.0f);
    }

    bg_lig_draw_spot_lights(work, view_count_mask);
}

void bg_lig_noop(void) {
}

s32 bg_lig_is_rain_hidden(void) {
    s16 car_index;
    Vec3 view_pos;

    car_index = camera_get_current_view_car();
    if (car_index != -1 && camera_is_view_driving(camera_get_current_view()) != 0 &&
        (car_get_flags(car_index) & BODY_BOOSTING) != 0) {
        return 1;
    }

    if (camera_is_live_stage_shot() != 0) {
        return 1;
    }

    camera_get_view_pos(camera_get_current_view(), &view_pos);
    return coli_get_trigger_area_flags(&view_pos, 1);
}

void bg_lig_init_spot_lights(BgLigWork *work) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    for (count = work->spots.count; count > 0; count--, light++) {
        light->point_count = 1;
        spot_light_init_peek(light);
    }
}

// Iterate through items in a structure, calling spot_light_exit on each.
void bg_lig_exit_spot_lights(BgLigWork *work) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    for (count = work->spots.count; count > 0; count--, light++) {
        spot_light_exit(light);
    }
}

void bg_lig_update_spot_lights(BgLigWork *work, u32 view_count_mask) {
    s32 count;
    SpotLight *light = work->spots.lights;
    for (count = work->spots.count; count > 0; count--, light++) {
        if ((light->flags / SPOT_BLUE) & 1) {
            light->color.x = 0.65f;
            light->color.y = 0.75f;
            light->color.z = 1.0f;
        } else if ((light->flags / SPOT_RED) & 1) {
            light->color.x = 1.0f;
            light->color.y = 0.0f;
            light->color.z = 0.0f;
        } else {
            light->color.x = PPC_FABS(mathutil_sin((ANGLE_PER_DEGREE * game_frame_count)));
            light->color.y = PPC_FABS(mathutil_sin((0.5 * (ANGLE_PER_DEGREE * game_frame_count))));
            light->color.z = PPC_FABS(mathutil_sin((2.0 * (ANGLE_PER_DEGREE * game_frame_count))));
        }
        spot_light_update_rot(light, view_count_mask);
    }
}

/* Process each model-load entry in the caller-provided table. */
void bg_lig_draw_spot_lights(BgLigWork *work, u32 view_count_mask) {
    s32 count;
    SpotLight *light;

    light = work->spots.lights;
    for (count = work->spots.count; count > 0; count--, light++) {
        spot_light_draw(light, view_count_mask);
    }
}

void bg_lig_spawn_random_thunder(void) {
    CourseFile **root;
    s32 i;
    CourseSpawn *spawn;

    if (game_get_submode() == SMD_GAME_RACE_START) {
        return;
    }

    root = &stcoli_data;
    spawn = (*root)->spawns;
    for (i = 0; i < (*root)->spawn_count; i++, spawn++) {
        if (spawn->flags & 1) {
            s32 random_value;
            s32 divisor;
            s32 remainder;

            random_value = game_rand_seed * 0x676A4B6B + 0x33CB;
            game_rand_seed = random_value;
            random_value = (random_value >> 16) & 0x7FFF;
            divisor = (u16)spawn->rot_x;
            remainder = random_value % divisor;
            if ((remainder >> 7) == 0) {
                bg_lig_spawn_thunder(&spawn->pos, &spawn->scale, spawn->rot_y);
            }
        }
    }
}

void bg_lig_calc_view_move_sq(BgLigWork *work, int view) {
    Vec3 a;
    Vec3 b;
    camera_get_view_pos(view, &a);
    camera_get_view_prev_pos(view, &b);
    work->view_distance[view] = MIN(mathutil_vec_distance_sq(&a, &b), 30.0f);
}

void bg_lig_init_flash(BgLigWork *work) {
    work->lightning.pause = 200;
}

void bg_lig_update_flash(BgLigWork *work) {
    GXColor color;
    GXColor white;
    GXColor pink;
    f32 brightness;
    f32 color_scale;
    LightningWork *lightning = &work->lightning;
    s32 i;

#ifndef __MWERKS__
    /* Before bg_lig_start there is no series yet, and `index` would run past the five flashes. */
    if (lightning->pause == 0 && lightning->count == 0) {
        lightning->timer = 2;
    }
#endif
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
        lightning->brightness = MAX(lightning->brightness - 0.025f, 0.0f);
        if (lightning->index == lightning->count - 1) {
            if (lightning->brightness <= 0.0f) {
                lightning->pause = rand15() % 180 + 120;
                lightning->timer = 0;
                lightning->brightness = 0.0f;
            }
        } else if (lightning->timer <= 0) {
            lightning->index++;
            lightning->timer = lightning->delays[lightning->index];
            lightning->brightness = MIN(lightning->brightness + lightning->strengths[lightning->index], 1.0f);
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
    if (brightness > 0.99f) {
        color = white;
        color.r = color.r * brightness;
        color.g = color.g * brightness;
        color.b = color.b * brightness;
        color.a = color.a * brightness;
    } else {
        color = color_blend(white, pink, (0.5f * lightning->brightness));
        color_scale = lightning->brightness / 1.65f;
        color.r = color.r * color_scale;
        color.g = color.g * color_scale;
        color.b = color.b * color_scale;
        color.a = color.a * color_scale;
    }
    background_set_add_color(color);
}

void bg_lig_reset_saved_fog(BgLigWork *work, s32 view) {
    work->saved_fog[view].key.type = -1;
}

void bg_lig_update_flash_fog(BgLigWork *work, u32 view) {
    Vec3 view_pos;
    u32 result;
    FogChannel *entry = &stage_view_fogs[view];
    FogChannel *cached = &work->saved_fog[view];

    camera_get_view_pos(view, &view_pos);
    result = coli_get_trigger_area_flags(&view_pos, 1);
    if (work->lightning.brightness > 0.0f && !(result & 1)) {
        if (cached->key.type == -1) {
            *cached = *entry;
        }
        entry->key.type = GX_FOG_PERSP_EXP;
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
    int frame, drop, density, y, drop_x;
    mem_util_set(ripples->noise, 0, sizeof(ripples->noise));
    noise = ripples->noise;
    for (block = 0; block < 16; block++) {
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                texel = row * 8 + col;
                byte_index = texel / 2;
                odd = texel % 2;
                if (byte_index + block * 32 < 512) {
                    chance = base_chance[block];
                    slope = slope_x[block];
                    if (slope > 0)
                        chance += col * slope;
                    else
                        chance += (col - 7) * slope;
                    slope = slope_y[block];
                    if (slope > 0)
                        chance += row * slope;
                    else
                        chance += (row - 7) * slope;
                    if (rand15() % 100 < chance) {
                        intensity = rand15() % intensity_range[block];
                        if (odd)
                            noise[block * 32 + byte_index] |= intensity;
                        else
                            noise[block * 32 + byte_index] |= intensity << 4;
                    }
                }
            }
        }
    }
    DCFlushRange(ripples->noise, sizeof(ripples->noise));
    mem_util_set(ripples->frames, 0, sizeof(ripples->frames));
    for (density = 0; density < 4; density++) {
        ripples->densities[density] = density * 3 + 1;
        for (frame = 0; frame < 8; frame++) {
            for (drop = 0; drop < ripples->densities[density]; drop++) {
                drop_x = rand15() % 16;
                y = rand15() % 16;
                ripples->frames[density][frame].pixels[drop_x + y * 16] = 16;
                ripples->frames[density][(frame + 1) % 8].pixels[drop_x + y * 16] = 1;
                ripples->frames[density][(frame + 2) % 8].pixels[drop_x + y * 16] = 17;
            }
        }
    }
    DCFlushRange(ripples->frames, sizeof(ripples->frames));
    GXInitTexObj(&ripples->noise_tex_obj, ripples->noise, 32, 32, GX_TF_I4, GX_REPEAT, GX_REPEAT, 0);
    GXInitTexObjLOD(&ripples->noise_tex_obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    {
        int tex_frame, tex_density;
        for (tex_density = 0; tex_density < 4; tex_density++) {
            for (tex_frame = 0; tex_frame < 8; tex_frame++) {
                GXInitTexObj(&ripples->frames[tex_density][tex_frame].tex_obj,
                             ripples->frames[tex_density][tex_frame].pixels, 16, 16, GX_TF_IA4, GX_REPEAT, GX_REPEAT, 0);
                GXInitTexObjLOD(&ripples->frames[tex_density][tex_frame].tex_obj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
            }
        }
    }
    GXInvalidateTexAll();
    current_background.material_callbacks[0] = bg_lig_append_rain_road_stages;
}

void bg_lig_select_rain_road_drops(BgLigWork *work, u32 view) {
    RainRippleWork *ripples = &work->ripples;
    Vec3 normal;
    Vec3 ref = {0.0f, 1.0f, 0.0f};
    s16 car_index;
    f32 cos_slope;
    s32 i;

    car_index = camera_get_current_view_car();
    if (car_index != -1 && camera_is_view_driving(view) && (car_get_flags(car_index) & BODY_BOOSTING)) {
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
            ripples->offset_s = RAND01();
            ripples->offset_t = RAND01();
        }
    } else {
        ripples->levels[view] = -1;
    }
}

/* Callback stored by bg_lig_init_rain_road_textures in current_background.material_callbacks[0]. Does nothing when the sel entry for camera_get_current_view's view is
 * -1, when state->material->id is 2, or (unless it is 1) when the five state words equal the ones saved last time;
 * otherwise saves them, issues the GX setup calls with a 2x4 texture matrix (GXLoadTexMtxImm) and advances the words. */
void bg_lig_append_rain_road_stages(AvMaterialCall *state) {
    f32 mtx[3][4];
    BgLigWork *work;
    RainRippleWork *ripples;
    s32 used_tex_coord = state->tev.coord + 1;
    s32 end_tex_coord = state->tev.coord + 2;
    s32 first_tex_map = state->tev.map;
    s32 second_tex_map = first_tex_map + 1;
    s32 end_tex_map = first_tex_map + 2;
    s32 used_tex_mtx = state->tev.texMtx + 3;
    s32 end_tex_mtx = state->tev.texMtx + 6;
    s32 tev_stage = state->tev.stage;
    s32 end_tev_stage = tev_stage + 1;
    s32 ind_stage = state->tev.indStage;
    s32 end_ind_stage = ind_stage + 1;
    u32 view;
    u8 mode;
    f32 scale;

    view = camera_get_current_view();
    work = current_background.work;
    ripples = &work->ripples;
    if (ripples->levels[view] == -1) {
        return;
    }
    mode = state->material->id;
    if (mode == 2 ||
        (mode != 1 && bg_lig_rain_road_last_tex_coord == state->tev.coord && bg_lig_rain_road_last_tex_map == state->tev.map &&
         bg_lig_rain_road_last_tex_mtx == state->tev.texMtx && bg_lig_rain_road_last_tev_stage == state->tev.stage &&
         bg_lig_rain_road_last_ind_stage == state->tev.indStage)) {
        return;
    }
    bg_lig_rain_road_last_tex_coord = state->tev.coord;
    bg_lig_rain_road_last_tex_map = state->tev.map;
    bg_lig_rain_road_last_tex_mtx = state->tev.texMtx;
    bg_lig_rain_road_last_tev_stage = state->tev.stage;
    bg_lig_rain_road_last_ind_stage = state->tev.indStage;
    gx_cache_set_tev_op(tev_stage, GX_DECAL);
    gx_cache_set_tev_order(tev_stage, used_tex_coord, second_tex_map, GX_COLOR0A0);
    gx_cache_set_tex_coord_gen2(used_tex_coord, GX_TG_MTX2x4, GX_TG_TEX0, used_tex_mtx, 0, GX_PTIDENTITY);
    gx_cache_load_tex_obj(&ripples->noise_tex_obj, second_tex_map);
    gx_cache_set_tev_swap_mode(tev_stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    mtx[0][0] = ripples->scale_s;
    mtx[0][1] = 0.0f;
    mtx[0][2] = 0.0f;
    mtx[0][3] = ripples->offset_s;
    mtx[1][0] = 0.0f;
    scale = MIN(work->view_distance[view], 23.0f);
    scale = 1.0f - scale / 24.0f;
    mtx[1][1] = ripples->scale_t * scale;
    mtx[1][2] = 0.0f;
    mtx[1][3] = ripples->offset_t;
    GXLoadTexMtxImm(mtx, used_tex_mtx, GX_MTX2x4);
    gx_cache_set_ind_tex_order(ind_stage, used_tex_coord, first_tex_map);
    gx_cache_load_tex_obj(&ripples->frames[ripples->levels[view]][(game_frame_count >> 1) & 7].tex_obj, first_tex_map);
    gx_cache_set_tev_ind_tile(tev_stage, ind_stage, 0x10, 0x10, 0x10, 0x10, 2, 1, 0, 0);
    gx_cache_set_ind_tex_coord_scale(state->tev.indStage, GX_ITS_16, GX_ITS_16);
    state->tev.indStage = end_ind_stage;
    state->tev.stage = end_tev_stage;
    state->tev.coord = end_tex_coord;
    state->tev.map = end_tex_map;
    state->tev.texMtx = end_tex_mtx;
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
void bg_lig_spawn_undrawn_cloud(BgLigCloud *cloud) {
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
    f32 offset;
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;
    s32 car_index;
    f32 base;
    f32 dist;
    f32 depth;
    s32 random;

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
    get_perspective(&fovy, &aspect, &near, &far);
    pos = eye;
    depth = 1.5f * RAND01() - 0.5f;
    base = car_get_speed(car_index) / 10.0f;
    random = rand15();
    dist = base + (near + depth * (100.0f - near));
    bg_lig_cloud_offset(&pos, &dir, dist);
    bg_lig_cloud_rand_range(&offset, (dist / 10.0f) * get_perspective_tan(), random);
    random = rand15();
    bg_lig_cloud_offset(&pos, &up, offset);
    mathutil_vec_cross_prod(&dir, &up, &side);
    bg_lig_cloud_rand_range(&offset, aspect * (dist * get_perspective_tan()), random);
    bg_lig_cloud_offset(&pos, &side, offset);
    cloud->pos = pos;
    size = 136.0f * (1.0f - depth);
    cloud->scale.x = size;
    cloud->scale.y = size;
    cloud->scale.z = size;
    cloud->value = (90.0f + base) * (0.6f + 0.4f * RAND01());
    cloud->phase = rand15();
    cloud->step = 96.0f * (RAND01() - 0.5f);
    cloud->count = 20;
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
        best = MIN(best, mathutil_sqrt(mathutil_vec_distance_sq(pos, &v)));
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

s32 bg_lig_register_model(s32 kind, AvModelEntry *model_entry) {
    return 0;
}
