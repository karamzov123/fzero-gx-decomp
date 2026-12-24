#include "types.h"
#include "game/light.h"
#include "dolphin/os/OSError.h"
#include "ppc_intrinsics.h"


/* A loaded hardware light object (GXLightObj, 0x40 bytes). */
typedef struct {
    u32 data[16];
} LightObj;

/* A specular light setup (0xC bytes). */
typedef struct {
    u32 data[3];
} LightSpec;

/* A light set: its mask, its specular light and the light object of each of the 8 channels. */
typedef struct {
    u16 mask;
    u16 spec;
    u16 lights[8];
} LightSet;

extern void av_copy_memset_lc(void *dst, int value, u32 size);
extern void GXLoadLightObjImm(void *obj, u32 mask);
extern void av_material_set_specular_light_dir(void *spec);
extern u32 av_material_set_light_mask(u32 mask);

LightDef light_scene_def_null = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_base_def = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_menu_def = {{0.0f, 0.0f, 0.0f}, {-2.0f, -1.0f, -1.5f}, {0x87, 0x87, 0x87, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_mute_city = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_port_town_02 = {{0.0f, 0.0f, 0.0f}, {-4.0f, -6.0f, 1.0f}, {0x55, 0x55, 0x5A, 0xFF}, {0xFF, 0xEB, 0xC8, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_port_town_03 = {{0.0f, 0.0f, 0.0f}, {-4.0f, 5.0f, -1.0f}, {0x55, 0x46, 0x37, 0xFF}, {0x64, 0x6E, 0x78, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_big_blue = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_lightning_06 = {{0.0f, 0.0f, 0.0f}, {-2.5f, 3.0f, -2.5f}, {0x1C, 0x15, 0x23, 0xFF}, {0xFF, 0x32, 0x00, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_lightning_07 = {{0.0f, 0.0f, 0.0f}, {-2.5f, 3.0f, -2.5f}, {0x1C, 0x15, 0x4B, 0xFF}, {0xFF, 0x32, 0x00, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_sand_ocean_08 = {{0.0f, 0.0f, 0.0f}, {-22.5f, -30.8f, 31.5f}, {0x9B, 0x87, 0x50, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_sand_ocean_09 = {{0.0f, 0.0f, 0.0f}, {-35.0f, -50.0f, -30.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_green_plant = {{0.0f, 0.0f, 0.0f}, {0.5f, -1.5f, 0.5f}, {0x5F, 0x69, 0x4A, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_fire_field_11 = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0xB4, 0x69, 0x50, 0xFF}, {0x55, 0x46, 0x40, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_fire_field_12 = {{0.0f, 0.0f, 0.0f}, {3.0f, 4.5f, -1.0f}, {0x73, 0x69, 0x4B, 0xFF}, {0x8C, 0x46, 0x40, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_casino_palace = {{0.0f, 250.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {0xA0, 0xA0, 0xAC, 0xFF}, {0xC0, 0xF0, 0x90, 0xFF}, 1, 1000.0f, 0.5f, 0.0f, 90.0f};
LightDef light_scene_def_outer_space = {{0.0f, 0.0f, 0.0f}, {-2.5f, -5.0f, -2.5f}, {0x50, 0x5A, 0x50, 0xFF}, {0xBE, 0x78, 0x5A, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_aeropolis = {{0.0f, 0.0f, 0.0f}, {35.0f, -30.0f, 9.0f}, {0x46, 0x46, 0x46, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_course_05_21 = {{0.0f, 0.0f, 0.0f}, {35.0f, -30.0f, 9.0f}, {0x78, 0x78, 0x78, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_cosmo_terminal = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_scene_def_phantom_road = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x3C, 0x3C, 0x3C, 0xFF}, {0x5A, 0x5A, 0x5A, 0xFF}, 1, 1000.0f, 0.95f, 0.0f, 90.0f};
LightPair light_scene_pair_00_null = {&light_scene_def_null, &light_base_def, 0};
LightPair light_scene_pair_01_mute_city = {&light_scene_def_mute_city, &light_base_def, 0};
LightPair light_scene_pair_02_port_town = {&light_scene_def_port_town_02, &light_base_def, 0};
LightPair light_scene_pair_03_port_town = {&light_scene_def_port_town_03, &light_base_def, 0};
LightPair light_scene_pair_04_big_blue = {&light_scene_def_big_blue, &light_base_def, 0};
LightPair light_scene_pair_05_big_blue = {&light_scene_def_big_blue, &light_base_def, 0};
LightPair light_scene_pair_06_lightning = {&light_scene_def_lightning_06, &light_base_def, 0};
LightPair light_scene_pair_07_lightning = {&light_scene_def_lightning_07, &light_base_def, 0};
LightPair light_scene_pair_08_sand_ocean = {&light_scene_def_sand_ocean_08, &light_base_def, 0};
LightPair light_scene_pair_09_sand_ocean = {&light_scene_def_sand_ocean_09, &light_base_def, 0};
LightPair light_scene_pair_10_green_plant = {&light_scene_def_green_plant, &light_base_def, 0};
LightPair light_scene_pair_11_fire_field = {&light_scene_def_fire_field_11, &light_base_def, 0};
LightPair light_scene_pair_12_fire_field = {&light_scene_def_fire_field_12, &light_base_def, 0};
LightPair light_scene_pair_13_casino_palace = {&light_scene_def_casino_palace, &light_base_def, 0};
LightPair light_scene_pair_14_outer_space = {&light_scene_def_outer_space, &light_base_def, 0};
LightPair light_scene_pair_15_aeropolis = {&light_scene_def_aeropolis, &light_base_def, 0};
LightPair light_scene_pair_course_05_21 = {&light_scene_def_course_05_21, &light_base_def, 0};
LightPair light_scene_pair_16_cosmo_terminal = {&light_scene_def_cosmo_terminal, &light_base_def, 0};
LightPair light_scene_pair_17_mute_city = {&light_scene_def_mute_city, &light_base_def, 0};
LightPair light_scene_pair_18_mute_city = {&light_scene_def_mute_city, &light_base_def, 0};
LightPair light_scene_pair_19_phantom_road = {&light_scene_def_phantom_road, &light_base_def, 0};
LightPair light_scene_pair_20_mute_city = {&light_scene_def_mute_city, &light_base_def, 0};
LightDef light_car_def_null = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_mute_city = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_port_town_02 = {{0.0f, 0.0f, 0.0f}, {-4.0f, -6.0f, 1.0f}, {0x73, 0x73, 0x78, 0xFF}, {0xFF, 0xEB, 0xC8, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_port_town_03 = {{0.0f, 0.0f, 0.0f}, {-4.0f, -1.0f, -1.0f}, {0x55, 0x46, 0x37, 0xFF}, {0xFA, 0xC8, 0x64, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_big_blue_04 = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_big_blue_05 = {{0.0f, 0.0f, 0.0f}, {-1.0f, -5.0f, -1.0f}, {0xE1, 0xB4, 0x96, 0xFF}, {0xFF, 0xE6, 0x64, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_lightning = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x5A, 0x50, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_sand_ocean = {{0.0f, 0.0f, 0.0f}, {-22.5f, -30.8f, 31.5f}, {0x9B, 0x87, 0x50, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_green_plant = {{0.0f, 0.0f, 0.0f}, {0.5f, -1.5f, 0.5f}, {0x5F, 0x69, 0x4A, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_fire_field = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0xF0, 0xA0, 0x50, 0xFF}, {0x87, 0x78, 0x69, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_casino_palace = {{0.0f, 250.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {0xA0, 0xA0, 0xAC, 0xFF}, {0xC0, 0xF0, 0x90, 0xFF}, 1, 1000.0f, 0.5f, 0.0f, 90.0f};
LightDef light_car_def_outer_space = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0xCD, 0xB4, 0xA0, 0xFF}, {0x55, 0x46, 0x40, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_aeropolis = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightDef light_car_def_cosmo_terminal = {{0.0f, 0.0f, 0.0f}, {-1.0f, -1.0f, -1.0f}, {0x64, 0x64, 0x64, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0, 0.0f, 0.95f, 0.0f, 90.0f};
LightPair light_car_pair_00_null = {&light_car_def_null, &light_base_def, 0};
LightPair light_car_pair_01_mute_city = {&light_car_def_mute_city, &light_base_def, 0};
LightPair light_car_pair_02_port_town = {&light_car_def_port_town_02, &light_base_def, 0};
LightPair light_car_pair_03_port_town = {&light_car_def_port_town_03, &light_base_def, 0};
LightPair light_car_pair_04_big_blue = {&light_car_def_big_blue_04, &light_base_def, 0};
LightPair light_car_pair_05_big_blue = {&light_car_def_big_blue_05, &light_base_def, 0};
LightPair light_car_pair_06_lightning = {&light_car_def_lightning, &light_base_def, 0};
LightPair light_car_pair_07_lightning = {&light_car_def_lightning, &light_base_def, 0};
LightPair light_car_pair_08_sand_ocean = {&light_car_def_sand_ocean, &light_base_def, 0};
LightPair light_car_pair_09_sand_ocean = {&light_car_def_sand_ocean, &light_base_def, 0};
LightPair light_car_pair_10_green_plant = {&light_car_def_green_plant, &light_base_def, 0};
LightPair light_car_pair_11_fire_field = {&light_car_def_fire_field, &light_base_def, 0};
LightPair light_car_pair_12_fire_field = {&light_car_def_fire_field, &light_base_def, 0};
LightPair light_car_pair_13_casino_palace = {&light_car_def_casino_palace, &light_base_def, 0};
LightPair light_car_pair_14_outer_space = {&light_car_def_outer_space, &light_base_def, 0};
LightPair light_car_pair_15_aeropolis = {&light_car_def_aeropolis, &light_base_def, 0};
LightPair light_car_pair_16_cosmo_terminal = {&light_car_def_cosmo_terminal, &light_base_def, 0};
LightPair light_car_pair_17_mute_city = {&light_car_def_mute_city, &light_base_def, 0};
LightPair light_car_pair_18_mute_city = {&light_car_def_mute_city, &light_base_def, 0};
LightPair light_car_pair_19_phantom_road = {&light_car_def_mute_city, &light_base_def, 0};
LightPair light_car_pair_20_mute_city = {&light_car_def_mute_city, &light_base_def, 0};

/* light manager state: capacities, buffer sizes, counts, buffers, channel map, current mask */
static u16 light_max_objects; /* light objects */
static u16 light_max_specs; /* specular setups */
static u16 light_max_sets; /* light sets */
static u32 light_objects_size;
static u32 light_specs_size;
static u32 light_sets_size;
static u16 light_object_count;
static u16 light_spec_count;
static u16 light_set_count;
static LightObj *light_objects;
static LightSpec *light_specs;
static LightSet *light_sets;
static u16 light_loaded_objects[8];
static s32 light_current_mask;

static inline s32 light_highest_bit(u32 mask) {
    s32 bit = 31 - PPC_CNTLZW(mask);
    if (bit > 7 || bit < 0) {
        OSPanic("light.c", 48, "illegal light mask.");
    }
    return bit;
}

u32 light_calc_buf_size(u16 maxLights, u16 maxSpecs, u16 maxSets) {
    light_max_objects = maxLights;
    light_max_specs = maxSpecs;
    light_max_sets = maxSets;
    light_objects_size = maxLights * 64;
    light_specs_size = maxSpecs * 12;
    light_sets_size = maxSets * 20;
    return light_objects_size + light_specs_size + light_sets_size;
}

void light_init_buf(u8 *buf) {
    int i;

    av_copy_memset_lc(buf, 0, light_objects_size + light_specs_size + light_sets_size);
    light_object_count = light_spec_count = light_set_count = 0;
    light_objects = (LightObj *)buf;
    light_specs = (LightSpec *)(buf + light_objects_size);
    light_sets = (LightSet *)((u8 *)light_specs + light_specs_size);
    for (i = 0; i < 8; i++) {
        light_loaded_objects[i] = 0xFFFF;
    }
    light_current_mask = 0;
}

void LightMain(void *context) {
    u8 *buf = context;
    int i;

    av_copy_memset_lc(buf, 0, light_objects_size + light_specs_size + light_sets_size);
    light_object_count = light_spec_count = light_set_count = 0;
    for (i = 0; i < 8; i++) {
        light_loaded_objects[i] = 0xFFFF;
    }
    light_current_mask = 0;
}

void light_load_obj(LightObj *obj, u32 mask) {
    s32 bit;

    if (light_object_count >= light_max_objects) {
        OSPanic("light.c", 121, "light obj over.");
    }
    light_objects[light_object_count] = *obj;
    bit = light_highest_bit(mask);
    light_loaded_objects[bit] = light_object_count;
    GXLoadLightObjImm(obj, mask);
    light_object_count++;
}

void light_load_spec(LightSpec *spec) {
    if (light_spec_count >= light_max_specs) {
        OSPanic("light.c", 143, "spec light over.");
    }
    light_specs[light_spec_count] = *spec;
    av_material_set_specular_light_dir(spec);
    light_spec_count++;
}

u32 light_set_mask(s32 mask) {
    s32 bit;
    s32 i;
    LightSet *set;
    u32 result;

    if (light_set_count >= light_max_sets) {
        OSPanic("light.c", 165, "light mask over.");
    }
    set = &light_sets[light_set_count];
    set->mask = mask;
    set->spec = light_spec_count - 1;
    light_current_mask = mask;
    result = av_material_set_light_mask(mask);
    bit = light_highest_bit(mask);
    i = bit;
    bit = 1; /* bit now holds the mask step */
    while (i >= 0) {
        if (light_loaded_objects[i] == 0xFFFF) {
            OSPanic("light.c", 177, "no set light has used.");
        }
        set->lights[i] = light_loaded_objects[i];
        mask &= ~(bit << i);
        i = 31 - PPC_CNTLZW(mask);
    }
    light_set_count++;
    return result;
}

u16 light_get_cur_set(void) {
    return light_set_count - 1;
}

void light_apply_set(u16 index) {
    u32 i;
    LightSet *set = &light_sets[index];
    s32 changed = 0;

    for (i = 0; i < 8; i++) {
        if (set->lights[i] != light_loaded_objects[i]) {
            GXLoadLightObjImm(&light_objects[set->lights[i]], 1 << i);
            changed = 1;
            light_loaded_objects[i] = set->lights[i];
        }
    }
    if (light_spec_count != set->spec && light_spec_count != 0) {
        av_material_set_specular_light_dir(&light_specs[set->spec]);
        light_spec_count = set->spec;
    }
    if (light_current_mask != set->mask || changed != 0) {
        av_material_set_light_mask(set->mask);
        light_current_mask = set->mask;
    }
}
