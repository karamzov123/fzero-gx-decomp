/* Course scenery: which group of functions runs for a course, and what they share. */
#include "game/result_mode.h"
#include "game/load_command.h"
#include "game/game_camera.h"
#include "game/sound_id.h"
#include "dolphin/gx/GXEnum.h"
#include "game/main_rel/car_flags.h"
#include "game/course_id.h"
#include "game/flag_bit.h"
#include "game/float_constants.h"
#include "game/skeleton.h"
#include "rel/main_rel/car_api.h"
#include "dol/av.h"
#include "rel/main_rel/bg_san_api.h"
#include "rel/main_rel/bg_san_b_api.h"
#include "rel/main_rel/bg_san_d_api.h"
#include "rel/main_rel/bg_cas_api.h"
#include "rel/main_rel/bg_cas_d_api.h"
#include "rel/main_rel/bg_tow_api.h"
#include "rel/main_rel/ranking_d_api.h"
#include "game/mtx34.h"
#include "game/main_rel/background_name_rule.h"
#include "rel/main_rel/bg_san_c_api.h"
#include "rel/main_rel/bg_lig_api.h"
#include "rel/main_rel/game_api.h"
#include "dol/render.h"
#include "rel/main_rel/game_b_api.h"
#include "rel/main_rel/bg_common_api.h"
#include "rel/main_rel/mdlload_api.h"
#include "rel/main_rel/screen_effect_b_api.h"
#include "rel/main_rel/frustum_api.h"
#include "rel/main_rel/live_camera_api.h"
#include "rel/main_rel/bg_for_api.h"
#include "rel/main_rel/spline_b_api.h"
#include "rel/main_rel/bg_aur_api.h"
#include "rel/main_rel/ranking_c_api.h"
#include "rel/main_rel/bg_win_api.h"
#include "dol/avfile.h"
#include "game/vec3.h"
#include "game/main_rel/car_progress.h"
#include "game/main_rel/car_types.h"
#include "dolphin/os_address.h"
#include "rel/main_rel/course_background.h"
#include "game/mode.h"
#include "game/scene_models.h"
#include "game/name_tables.h"
#include "rel/main_rel/load_api.h"
#include "game/load_handle.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "game/light.h"
#include "game/hud_source.h"
#include "psvec.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/globals.h"
#include "game/main_rel/course_work.h"
#include "dol/av_model.h"
#include "rel/main_rel/background_curve.h"
#include "fpscr.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/screen_effect.h"
#include "mathutil_lc.h"
#include "mathutil.h"
#include "version.h"
#include "game/rand.h"
#include "rel/main_rel/coli_api.h"
#include "rel/main_rel/screen_effect_api.h"
#include "rel/main_rel/camera_api.h"

/* draw_area_mask: one bit for each part of a course */
#define DRAW_AREA_ALWAYS 0x80000000

#include "game/main_rel/background_tables.h"
#include "minmax.h"
#include "rel/main_rel/light_api.h"

typedef struct {
    char *name;
    s32 center_joint;
    u8 *joints;
} BackgroundAnimModel;

extern AvModelArchive *background_model_archive;
extern struct AvTextureList *background_texture_list;
extern void background_for_each_named_object(
    CourseObject *objects, s32 count, BackgroundNameRule *rules, s32 (*filter)(s32, CourseObject *));
extern void background_draw_start_grid(void);
extern s32 background_is_3p_or_4p();

extern void background_update_object_anims(CourseObject *obj, s32 count, s32 reset);
extern void background_draw_objects(CourseObject *objects, s32 object_count);
extern s32 mathutil_atan2(f32, f32);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x(s16);
#else
extern void mathutil_mtxA_rotate_x(s32);
#endif
extern void mathutil_mtxA_rotate_y(s32);
extern u32 background_get_view_count_mask(void);
extern u8 result_mode;
#include "game/scene_work.h"
extern void car_get_pos(u32 index, void *out);
#include "game/game_main.h"
#include "game/story_progress.h"
extern void background_init_start_grid(void);
extern void background_reset_object_anims(void);
extern void background_update_common(void);
extern void background_draw_common(void);
extern void background_free_model_files(void);
extern u32 av_disp_calc_tex_size(struct AvTextureList *list);
extern void background_for_each_named_model(BackgroundNameRule *name_rules, NamedModelCallback callback);
extern void background_find_start_models(int);
extern void mathutil_sin_cos_split(s32, f32 *, f32 *);
extern void mathutil_mtxA_rotate_z(s32 angle);
extern void background_apply_billboard(s32 mode);
extern void background_pull_mtx_toward_view(Vec3 *center, f32 radius);
extern void background_draw_joint_model(AvModel *model, Skeleton *skeleton, void *joint_indices);
extern CarProgress *car_get_progress(s32 index);
#include "mathutil_data.h"

static BackgroundNameRule background_big_model_rules[] = {
    {NAME_IS, "OCE_LIGHTMAP_A"},
    {NAME_IS, "OCE_WAVE_PAT_B"},
    {NAME_BEGINS_WITH, "OCE_NAMI_"},
    {NAME_BEGINS_WITH, "OCN_POOL"},
    {NAME_BEGINS_WITH, "BIGBLUE_RENZ_FREA01"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_big_entry_rules[] = {
    {NAME_ENDS_WITH, "_ltmp"},
    {NAME_ENDS_WITH, "_ltmp2"},
    {NAME_BEGINS_WITH, "OCE_CASCADE_"},
    {NAME_BEGINS_WITH, "OCE_C27_CASCADE"},
    {NAME_BEGINS_WITH, "OCN_POOL"},
    {NAME_BEGINS_WITH, "CUBE_GATE_A_LOD"},
    {NAME_BEGINS_WITH, "CUBE_B_A_LOD"},
    {NAME_BEGINS_WITH, "CUBE_D_A_LOD"},
    {NAME_BEGINS_WITH, "BIGBLUE_SUN01"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_lig_model_rules[] = {
    {NAME_IS, "___"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_lig_entry_rules[] = {
    {NAME_BEGINS_WITH, "PATLAMP_A"},
    {NAME_BEGINS_WITH, "PATLAMP_B"},
    {NAME_BEGINS_WITH, "PATLAMP_C"},
    {NAME_BEGINS_WITH, "PATLAMP_D"},
    {NAME_BEGINS_WITH, "BNS_SKY_KUMO_"},
    {NAME_BEGINS_WITH, "LIG_GROUND_A"},
    {NAME_BEGINS_WITH, "C08_RAINROAD"},
    {NAME_BEGINS_WITH, "C09_RAINROAD"},
    {NAME_BEGINS_WITH, "C23_RAINROAD"},
    {NAME_BEGINS_WITH, "C34_RAINROAD"},
    {NAME_BEGINS_WITH, "REPAIRPOINT"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_empty_model_rules[] = {
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_flag_entry_rules[] = {
    {NAME_BEGINS_WITH, "FLAG"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_for_model_rules[] = {
    {NAME_IS, "FOR_EFF_HA01"},
    {NAME_BEGINS_WITH, "FOR_RENZ_FREA"},
    {NAME_BEGINS_WITH, "FOR_EFF_GRNLIG"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_for_entry_rules[] = {
    {NAME_BEGINS_WITH, "FOR_SUN"},
    {NAME_BEGINS_WITH, "PATLAMP_A"},
    {NAME_BEGINS_WITH, "PATLAMP_B"},
    {NAME_BEGINS_WITH, "PATLAMP_C"},
    {NAME_BEGINS_WITH, "PATLAMP_D"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_por_model_rules[] = {
    {NAME_IS, "___"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_por_entry_rules[] = {
    {NAME_BEGINS_WITH, "S_SHIP"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_san_model_rules[] = {
    {NAME_IS, "SAN_WAVE_PAT_M"},
    {NAME_IS, "SAN_WAVE_PAT_S"},
    {NAME_IS, "GOROFRAG_vtx"},
    {NAME_IS, "GOROFRAG2_vtx"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_san_entry_rules[] = {
    {NAME_BEGINS_WITH, "PATLAMP_A"},
    {NAME_BEGINS_WITH, "PATLAMP_B"},
    {NAME_BEGINS_WITH, "PATLAMP_C"},
    {NAME_BEGINS_WITH, "PATLAMP_D"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_fir_model_rules[] = {
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_fir_entry_rules[] = {
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_cas_model_rules[] = {
    {NAME_BEGINS_WITH, "DICE"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_cas_entry_rules[] = {
    {NAME_BEGINS_WITH, "COIN"},
    {NAME_BEGINS_WITH, "DICE"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_met_model_rules[] = {
    {NAME_IS, "MET_COMET02"},
    {NAME_IS, "EFF_ROCKFIRE_A_R2S1"},
    {NAME_IS, "EFF_ROCKFIRE_B_R2S1"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_met_entry_rules[] = {
    {NAME_BEGINS_WITH, "MET_BIGSTAR01"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_ele_model_rules[] = {
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_ele_entry_rules[] = {
    {NAME_BEGINS_WITH, "PATLAMP_A"},
    {NAME_BEGINS_WITH, "PATLAMP_B"},
    {NAME_BEGINS_WITH, "PATLAMP_C"},
    {NAME_BEGINS_WITH, "PATLAMP_D"},
    {NAME_BEGINS_WITH, "ELV_TOP"},
    {NAME_BEGINS_WITH, "ELV_COLONY"},
    {NAME_BEGINS_WITH, "ELV_TOWERBASE01_A_LOD"},
    {NAME_BEGINS_WITH, "ELV_CARGO01_A_LOD"},
    {NAME_BEGINS_WITH, "ELV_BOX01_A_LOD"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_tow_model_rules[] = {
    {NAME_BEGINS_WITH, "WINDOW01"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_tow_entry_rules[] = {
    {NAME_BEGINS_WITH, "WINDOW01"},
    {NAME_BEGINS_WITH, "SEARCH01"},
    {NAME_BEGINS_WITH, "SEARCH_ARM01"},
    {NAME_BEGINS_WITH, "SEARCH_ARM02"},
    {NAME_BEGINS_WITH, "SCAMPOINT01"},
    {NAME_BEGINS_WITH, "FLASH01"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_rai_model_rules[] = {
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_rai_entry_rules[] = {
    {NAME_BEGINS_WITH, "CUBE"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_win_gx_model_rules[] = {
    {NAME_BEGINS_WITH, "FTV_LOGO"},
    {NAME_IS, "FTV_RING"},
    {NAME_IS, "FTV_RING_F"},
    {NAME_BEGINS_WITH, "FTV_EARTH"},
    {NAME_IS, "FTV_RING_T"},
    {NAME_RULES_END, NULL},
};
static BackgroundNameRule background_win_gx_entry_rules[] = {
    {NAME_BEGINS_WITH, "CARDISP"},
    {NAME_BEGINS_WITH, "GALDISP"},
    {NAME_BEGINS_WITH, "WINNER01"},
    {NAME_BEGINS_WITH, "WINNER02"},
    {NAME_BEGINS_WITH, "WINNER03"},
    {NAME_BEGINS_WITH, "WINNER04"},
    {NAME_BEGINS_WITH, "HYOUSYOUSPOT"},
    {NAME_BEGINS_WITH, "HYOUSYOU"},
    {NAME_BEGINS_WITH, "MUT_GROUND"},
    {NAME_BEGINS_WITH, "MUT_STARS"},
    {NAME_BEGINS_WITH, "MUT_CITY_LIGHTS"},
    {NAME_RULES_END, NULL},
};
BackgroundState current_background __attribute__((aligned(32))) = {0, {0x80, 0x80, 0x80, 0x00}};
GXColor background_add_colors[21] = {
    {0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
    {0x00, 0x00, 0x00, 0xFF},
};
LightPair *background_course_lights[21] = {
    &light_scene_pair_00_null,
    &light_scene_pair_01_mute_city,
    &light_scene_pair_02_port_town,
    &light_scene_pair_03_port_town,
    &light_scene_pair_04_big_blue,
    &light_scene_pair_05_big_blue,
    &light_scene_pair_06_lightning,
    &light_scene_pair_07_lightning,
    &light_scene_pair_08_sand_ocean,
    &light_scene_pair_09_sand_ocean,
    &light_scene_pair_10_green_plant,
    &light_scene_pair_11_fire_field,
    &light_scene_pair_12_fire_field,
    &light_scene_pair_13_casino_palace,
    &light_scene_pair_14_outer_space,
    &light_scene_pair_15_aeropolis,
    &light_scene_pair_16_cosmo_terminal,
    &light_scene_pair_17_mute_city,
    &light_scene_pair_18_mute_city,
    &light_scene_pair_19_phantom_road,
    &light_scene_pair_20_mute_city,
};
LightPair *background_car_lights[21] = {
    &light_car_pair_00_null,
    &light_car_pair_01_mute_city,
    &light_car_pair_02_port_town,
    &light_car_pair_03_port_town,
    &light_car_pair_04_big_blue,
    &light_car_pair_05_big_blue,
    &light_car_pair_06_lightning,
    &light_car_pair_07_lightning,
    &light_car_pair_08_sand_ocean,
    &light_car_pair_09_sand_ocean,
    &light_car_pair_10_green_plant,
    &light_car_pair_11_fire_field,
    &light_car_pair_12_fire_field,
    &light_car_pair_13_casino_palace,
    &light_car_pair_14_outer_space,
    &light_car_pair_15_aeropolis,
    &light_car_pair_16_cosmo_terminal,
    &light_car_pair_17_mute_city,
    &light_car_pair_18_mute_city,
    &light_car_pair_19_phantom_road,
    &light_car_pair_20_mute_city,
};
char *background_venue_names[22] = {
    "NULL",
    "MUTE CITY",
    "PORT TOWN",
    "PORT TOWN",
    "BIG BLUE",
    "BIG BLUE",
    "LIGHTNING",
    "LIGHTNING",
    "SAND OCEAN",
    "SAND OCEAN",
    "GREEN PLANT",
    "FIRE FIELD",
    "FIRE FIELD",
#if VERSION == VERSION_JPN
    "VEGAS PALACE",
#else
    "CASINO PALACE",
#endif
    "OUTER SPACE",
    "AEROPOLIS",
    "COSMO TERMINAL",
    "MUTE CITY",
    "MUTE CITY",
    "PHANTOM ROAD",
    "MUTE CITY",
    NULL,
};
char *background_venue_names_jp[22] = {
    "NULL",
    "\203~\203\205\201[\203g \203V\203e\203B",
    "\203|\201[\203g \203^\203E\203\223",
    "\203|\201[\203g \203^\203E\203\223",
    "\203r\203b\203O \203u\203\213\201[",
    "\203r\203b\203O \203u\203\213\201[",
    "\203\211\203C\203g\203j\203\223\203O",
    "\203\211\203C\203g\203j\203\223\203O",
    "\203T\203\223\203h \203I\201[\203V\203\203\203\223",
    "\203T\203\223\203h \203I\201[\203V\203\203\203\223",
    "\203O\203\212\201[\203\223 \203v\203\211\203\223\203g",
    "\203t\203@\203C\203A \203t\203B\201[\203\213\203h",
    "\203t\203@\203C\203A \203t\203B\201[\203\213\203h",
#if VERSION == VERSION_JPN
    "\203x\203K\203X \203p\203\214\203X",
#else
    "\203J\203W\203m \203p\203\214\203X",
#endif
    "\203A\203E\203^\201[ \203X\203y\201[\203X",
    "\203G\203A\203\215\203|\203\212\203X",
    "\203R\203X\203\202 \203^\201[\203~\203i\203\213",
    "\203~\203\205\201[\203g \203V\203e\203B",
    "\203~\203\205\201[\203g \203V\203e\203B",
    "\203t\203@\203\223\203g\203\200 \203\215\201[\203h",
    "\203~\203\205\201[\203g \203V\203e\203B",
    NULL,
};
BackgroundHandlers background_handlers[22] = {
    {0},
    {bg_mut_load, bg_mut_init, bg_mut_start, bg_mut_update, bg_mut_exit, bg_mut_draw, bg_mut_noop,
        bg_mut_register_model, bg_mut_register_entry},
    {bg_por_load, bg_por_init, bg_por_start, bg_por_update, bg_por_exit, bg_por_draw, bg_por_noop,
        bg_por_register_model, bg_por_register_entry},
    {bg_por_load, bg_por_init, bg_por_start, bg_por_update, bg_por_exit, bg_por_draw, bg_por_noop,
        bg_por_register_model, bg_por_register_entry},
    {bg_big_load, bg_big_init, bg_big_start, bg_big_update, bg_big_exit, bg_big_draw, bg_big_noop,
        bg_big_register_model, bg_big_register_entry},
    {bg_big_load, bg_big_init, bg_big_start, bg_big_update, bg_big_exit, bg_big_draw, bg_big_noop,
        bg_big_register_model, bg_big_register_entry},
    {bg_lig_load, bg_lig_init, bg_lig_start, bg_lig_update, bg_lig_exit, bg_lig_draw, bg_lig_noop,
        bg_lig_register_model, bg_lig_register_entry},
    {bg_lig_load, bg_lig_init, bg_lig_start, bg_lig_update, bg_lig_exit, bg_lig_draw, bg_lig_noop,
        bg_lig_register_model, bg_lig_register_entry},
    {bg_san_load, bg_san_init, bg_san_start, bg_san_update, bg_san_exit, bg_san_draw, bg_san_noop,
        bg_san_register_model, bg_san_register_entry},
    {bg_san_load, bg_san_init, bg_san_start, bg_san_update, bg_san_exit, bg_san_draw, bg_san_noop,
        bg_san_register_model, bg_san_register_entry},
    {bg_for_load, bg_for_init, bg_for_start, bg_for_update, bg_for_exit, bg_for_draw, bg_for_noop,
        bg_for_register_model, bg_for_register_entry},
    {bg_fir_load, bg_fir_init, bg_fir_start, bg_fir_update, bg_fir_exit, bg_fir_draw, bg_fir_noop,
        bg_fir_register_model, bg_fir_register_entry},
    {bg_fir_load, bg_fir_init, bg_fir_start, bg_fir_update, bg_fir_exit, bg_fir_draw, bg_fir_noop,
        bg_fir_register_model, bg_fir_register_entry},
    {bg_cas_load, bg_cas_init, bg_cas_start, bg_cas_update, bg_cas_exit, bg_cas_draw, bg_cas_noop,
        bg_cas_register_model, bg_cas_register_entry},
    {bg_met_load, bg_met_init, bg_met_start, bg_met_update, bg_met_exit, bg_met_draw, bg_met_noop,
        bg_met_register_model, bg_met_register_entry},
    {bg_tow_load, bg_tow_init, bg_tow_start, bg_tow_update, bg_tow_exit, bg_tow_draw, bg_tow_noop,
        bg_tow_register_model, bg_tow_register_entry},
    {bg_aur_load, bg_aur_init, bg_aur_start, bg_aur_update, bg_aur_exit, bg_aur_draw, bg_aur_noop,
        bg_aur_register_model, bg_aur_register_entry},
    {bg_mut_load, bg_mut_init, bg_mut_start, bg_mut_update, bg_mut_exit, bg_mut_draw, bg_mut_noop,
        bg_mut_register_model, bg_mut_register_entry},
    {bg_mut_load, bg_mut_init, bg_mut_start, bg_mut_update, bg_mut_exit, bg_mut_draw, bg_mut_noop,
        bg_mut_register_model, bg_mut_register_entry},
    {bg_rai_load, bg_rai_init, bg_rai_start, bg_rai_update, bg_rai_exit, bg_rai_draw, bg_rai_noop,
        bg_rai_register_model, bg_rai_register_entry},
    {bg_win_gx_load, bg_win_gx_init, bg_win_gx_start, bg_win_gx_update, bg_win_gx_exit, bg_win_gx_draw, bg_win_gx_noop,
        bg_win_gx_register_model, bg_win_gx_register_entry},
    {0},
};
char *background_file_names[22] = {
    NULL,
    "bg_mut",
    "bg_por",
    "bg_por_s",
    "bg_big",
    "bg_big_s",
    "bg_lig",
    "bg_lig",
    "bg_san",
    "bg_san_s",
    "bg_for",
    "bg_fir",
    "bg_fir_s",
    "bg_cas",
    "bg_met",
    "bg_tow",
    "bg_ele",
    "bg_com",
    "bg_com_s",
    "bg_rai",
    "bg_win_gx",
    NULL,
};
u32 background_work_sizes[22] = {
    0x0,
    sizeof(BgMutWork),
    sizeof(BgPorWork),
    sizeof(BgPorWork),
    sizeof(BgBigWork),
    sizeof(BgBigWork),
    sizeof(BgLigWork),
    sizeof(BgLigWork),
    sizeof(BgSanWork),
    sizeof(BgSanWork),
    sizeof(BgForWork),
    sizeof(BgFirWork),
    sizeof(BgFirWork),
    sizeof(BgCasWork),
    sizeof(BgMetWork),
    sizeof(BgTowWork),
    sizeof(BgAurWork),
    sizeof(BgMutWork),
    sizeof(BgMutWork),
    sizeof(BgRaiWork),
    sizeof(BgWinGxWork),
    0x0,
};
BackgroundNameRule *background_model_rules[22] = {
    NULL,
    background_empty_model_rules,
    background_por_model_rules,
    background_por_model_rules,
    background_big_model_rules,
    background_big_model_rules,
    background_lig_model_rules,
    background_lig_model_rules,
    background_san_model_rules,
    background_san_model_rules,
    background_for_model_rules,
    background_fir_model_rules,
    background_fir_model_rules,
    background_cas_model_rules,
    background_met_model_rules,
    background_tow_model_rules,
    background_ele_model_rules,
    background_empty_model_rules,
    background_empty_model_rules,
    background_rai_model_rules,
    background_win_gx_model_rules,
    NULL,
};
BackgroundNameRule *background_entry_rules[22] = {
    NULL,
    background_flag_entry_rules,
    background_por_entry_rules,
    background_por_entry_rules,
    background_big_entry_rules,
    background_big_entry_rules,
    background_lig_entry_rules,
    background_lig_entry_rules,
    background_san_entry_rules,
    background_san_entry_rules,
    background_for_entry_rules,
    background_fir_entry_rules,
    background_fir_entry_rules,
    background_cas_entry_rules,
    background_met_entry_rules,
    background_tow_entry_rules,
    background_ele_entry_rules,
    background_flag_entry_rules,
    background_flag_entry_rules,
    background_rai_entry_rules,
    background_win_gx_entry_rules,
    NULL,
};
u8 background_index_by_course[0x70] = {
    0x08, 0x01, 0x01, 0x01, 0x01, 0x0F, 0x02, 0x02, 0x06, 0x06, 0x0A, 0x0A, 0x06, 0x02, 0x04, 0x0B,
    0x0D, 0x0B, 0x0B, 0x0E, 0x0E, 0x0F, 0x10, 0x06, 0x10, 0x08, 0x08, 0x04, 0x13, 0x0D, 0x08, 0x0F,
    0x0E, 0x02, 0x06, 0x0A, 0x11, 0x12, 0x09, 0x0D, 0x05, 0x07, 0x03, 0x01, 0x0C, 0x13, 0x00, 0x00,
    0x00, 0x14, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
u8 background_venue_ids[0x18] = {
    0x00, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0C,
    0x0D, 0x01, 0x00, 0x00, 0x00,
};
char *background_course_names[111] = {
    "---",
    "Twist Road",
    "---",
    "Serial Gaps",
    "---",
    "Multiplex",
    "---",
    "Aero Dive",
    "Loop Cross",
    "Half Pipe",
    "Intersection",
    "Mobius Ring",
    "---",
    "Long Pipe",
    "Drift Highway",
    "Cylinder Knot",
    "Split Oval",
    "Undulation",
    "---",
    "---",
    "---",
    "Dragon Slope",
    "---",
    "---",
    "Trident",
    "Lateral Shift",
    "Surface Slide",
    "Ordeal",
    "Slim-line Slits",
    "Double Branches",
    "---",
    "Screw Drive",
    "Meteor Stream",
    "Cylinder Wave",
    "Thunder Road",
    "Spiral",
    "Sonic Oval",
    "Sonic Oval",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
    "---",
};
/* GFZE01 and GFZJ01 carry placeholder names ("GER Twist Road") for the four European languages;
   GFZP01 has the real names, which are the English ones, so each column shares one string. */
#if VERSION == VERSION_PAL
#define BG_LANG(lang, name) name
#else
#define BG_LANG(lang, name) lang " " name
#endif
char *background_course_names_by_language[111][6] = {
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Twist Road", BG_LANG("GER", "Twist Road"), BG_LANG("FRE", "Twist Road"), BG_LANG("SPA", "Twist Road"),
        BG_LANG("ITA", "Twist Road"), "\203c\203C\203X\203g\203\215\201[\203h"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Serial Gaps", BG_LANG("GER", "Serial Gaps"), BG_LANG("FRE", "Serial Gaps"), BG_LANG("SPA", "Serial Gaps"),
        BG_LANG("ITA", "Serial Gaps"), "\203V\203\212\203A\203\213\203M\203\203\203b\203v"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Multiplex", BG_LANG("GER", "Multiplex"), BG_LANG("FRE", "Multiplex"), BG_LANG("SPA", "Multiplex"),
        BG_LANG("ITA", "Multiplex"), "\203}\203\213\203`\203v\203\214\203b\203N\203X"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Aero Dive", BG_LANG("GER", "Aero Dive"), BG_LANG("FRE", "Aero Dive"), BG_LANG("SPA", "Aero Dive"),
        BG_LANG("ITA", "Aero Dive"), "\203G\203A\203\215\203_\203C\203u"},
    {"Loop Cross", BG_LANG("GER", "Loop Cross"), BG_LANG("FRE", "Loop Cross"), BG_LANG("SPA", "Loop Cross"),
        BG_LANG("ITA", "Loop Cross"), "\203\213\201[\203v\203N\203\215\203X"},
    {"Half Pipe", BG_LANG("GER", "Half Pipe"), BG_LANG("FRE", "Half Pipe"), BG_LANG("SPA", "Half Pipe"),
        BG_LANG("ITA", "Half Pipe"), "\203n\201[\203t\203p\203C\203v"},
    {"Intersection", BG_LANG("GER", "Intersection"), BG_LANG("FRE", "Intersection"), BG_LANG("SPA", "Intersection"),
        BG_LANG("ITA", "Intersection"), "\203C\203\223\203^\201[\203Z\203N\203V\203\207\203\223"},
    {"Mobius Ring", BG_LANG("GER", "Mobius Ring"), BG_LANG("FRE", "Mobius Ring"), BG_LANG("SPA", "Mobius Ring"),
        BG_LANG("ITA", "Mobius Ring"), "\203\201\203r\203E\203X\203\212\203\223\203O"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Long Pipe", BG_LANG("GER", "Long Pipe"), BG_LANG("FRE", "Long Pipe"), BG_LANG("SPA", "Long Pipe"),
        BG_LANG("ITA", "Long Pipe"), "\203\215\203\223\203O\203p\203C\203v"},
    {"Drift Highway", BG_LANG("GER", "Drift Highway"), BG_LANG("FRE", "Drift Highway"), BG_LANG("SPA", "Drift Highway"),
        BG_LANG("ITA", "Drift Highway"), "\203h\203\212\203t\203g\203n\203C\203E\203F\203C"},
    {"Cylinder Knot", BG_LANG("GER", "Cylinder Knot"), BG_LANG("FRE", "Cylinder Knot"), BG_LANG("SPA", "Cylinder Knot"),
        BG_LANG("ITA", "Cylinder Knot"), "\203V\203\212\203\223\203_\201[\203m\203b\203g"},
    {"Split Oval", BG_LANG("GER", "Split Oval"), BG_LANG("FRE", "Split Oval"), BG_LANG("SPA", "Split Oval"),
        BG_LANG("ITA", "Split oval"), "\203X\203v\203\212\203b\203g\203I\201[\203o\203\213"},
    {"Undulation", BG_LANG("GER", "Undulation"), BG_LANG("FRE", "Undulation"), BG_LANG("SPA", "Undulation"),
        BG_LANG("ITA", "Undulation"), "\203A\203\223\203f\203\205\203\214\201[\203V\203\207\203\223"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Dragon Slope", BG_LANG("GER", "Dragon Slope"), BG_LANG("FRE", "Dragon Slope"), BG_LANG("SPA", "Dragon Slope"),
        BG_LANG("ITA", "Dragon Slope"), "\203h\203\211\203S\203\223\203X\203\215\201[\203v"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Trident", BG_LANG("GER", "Trident"), BG_LANG("FRE", "Trident"), BG_LANG("SPA", "Trident"),
        BG_LANG("ITA", "Trident"), "\203g\203\211\203C\203f\203\223\203g"},
    {"Lateral Shift", BG_LANG("GER", "Lateral Shift"), BG_LANG("FRE", "Lateral Shift"), BG_LANG("SPA", "Lateral Shift"),
        BG_LANG("ITA", "Lateral Shift"), "\203\211\203e\203\211\203\213\203V\203t\203g"},
    {"Surface Slide", BG_LANG("GER", "Surface Slide"), BG_LANG("FRE", "Surface Slide"), BG_LANG("SPA", "Surface Slide"),
        BG_LANG("ITA", "Surface Slide"), "\203T\201[\203t\203F\203X\203X\203\211\203C\203h"},
    {"Ordeal", BG_LANG("GER", "Ordeal"), BG_LANG("FRE", "Ordeal"), BG_LANG("SPA", "Ordeal"), BG_LANG("ITA", "Ordeal"),
        "\203I\201[\203f\203B\201[\203\213"},
    {"Slim-line Slits", BG_LANG("GER", "Slim-line Slits"), BG_LANG("FRE", "Slim-line Slits"),
        BG_LANG("SPA", "Slim-line Slits"), BG_LANG("ITA", "Slim-line Slits"),
        "\203X\203\212\203\200\203\211\203C\203\223\203X\203\212\203b\203g"},
    {"Double Branches", BG_LANG("GER", "Double Branches"), BG_LANG("FRE", "Double Branches"),
        BG_LANG("SPA", "Double Branches"), BG_LANG("ITA", "Double Branches"), "\203_\203u\203\213\203u\203\211\203\223\203`"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Screw Drive", BG_LANG("GER", "Screw Drive"), BG_LANG("FRE", "Screw Drive"), BG_LANG("SPA", "Screw Drive"),
        BG_LANG("ITA", "Screw Drive"), "\203X\203N\203\212\203\205\201[\203h\203\211\203C\203u"},
    {"Meteor Stream", BG_LANG("GER", "Meteor Stream"), BG_LANG("FRE", "Meteor Stream"), BG_LANG("SPA", "Meteor Stream"),
        BG_LANG("ITA", "Meteor Stream"), "\203\201\203e\203I\203X\203g\203\212\201[\203\200"},
    {"Cylinder Wave", BG_LANG("GER", "Cylinder Wave"), BG_LANG("FRE", "Cylinder Wave"), BG_LANG("SPA", "Cylinder Wave"),
        BG_LANG("ITA", "Cylinder Wave"), "\203V\203\212\203\223\203_\201[\203E\203F\201[\203u"},
    {"Thunder Road", BG_LANG("GER", "Thunder Road"), BG_LANG("FRE", "Thunder Road"), BG_LANG("SPA", "Thunder Road"),
        BG_LANG("ITA", "Thunder Road"), "\203T\203\223\203_\201[\203\215\201[\203h"},
    {"Spiral", BG_LANG("GER", "Spiral"), BG_LANG("FRE", "Spiral"), BG_LANG("SPA", "Spiral"), BG_LANG("ITA", "Spiral"),
        "\203X\203p\203C\203\211\203\213"},
    {"Sonic Oval", BG_LANG("GER", "Sonic Oval"), BG_LANG("FRE", "Sonic Oval"), BG_LANG("SPA", "Sonic Oval"),
        BG_LANG("ITA", "Sonic Oval"), "\203\\\203j\203b\203N\203I\201[\203o\203\213"},
    {"Sonic Oval", BG_LANG("GER", "Sonic Oval"), BG_LANG("FRE", "Sonic Oval"), BG_LANG("SPA", "Sonic Oval"),
        BG_LANG("ITA", "Sonic Oval"), "\203\\\203j\203b\203N\203I\201[\203o\203\213"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
};
static u8 background_bigfish_joint_ids[4] = {0x01, 0x02, 0x03, 0x04};
static u8 background_worm_joint_ids[36] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12,
    0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23
};
static u8 background_king_cobra_joint_ids[4] = {0x00, 0x01, 0x02, 0x00};
static u8 background_sand_fish_joint_ids[8] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x00};
static u8 background_sand_bird_joint_ids[8] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
static BackgroundAnimModel background_anim_models[5] = {
    {"BIGFISH01", 3, background_bigfish_joint_ids},
    {"WORM", 9, background_worm_joint_ids},
    {"KING_COBRA", 0, background_king_cobra_joint_ids},
    {"SAND_FISH", 1, background_sand_fish_joint_ids},
    {"SAND_BIRD", 1, background_sand_bird_joint_ids},
};
static char background_lod_empty_name[4] = {0, 0, 0, 0};
static CourseModelLod background_lod_entries_1view[1] = {
    {0, background_lod_empty_name, (struct AvModel *)1, 900.0f},
};
static CourseModelSet background_lod_table_1view = {0x102, 1, background_lod_entries_1view, 0};
static CourseModelLod background_lod_entries_2view[1] = {
    {0, background_lod_empty_name, (struct AvModel *)1, 400.0f},
};
static CourseModelSet background_lod_table_2view = {0x102, 1, background_lod_entries_2view, 0};
static CourseModelLod background_lod_entries_multiview[1] = {
    {0, background_lod_empty_name, (struct AvModel *)1, 200.0f},
};
static CourseModelSet background_lod_table_multiview = {0x102, 1, background_lod_entries_multiview, 0};
static CourseModelLod background_lod_entries_view_lod[2] = {
    {0, background_lod_empty_name, (struct AvModel *)1, 1000.0f},
    {0, background_lod_empty_name, 0, 500.0f},
};
static CourseModelSet background_lod_table_view_lod = {0x3, 2, background_lod_entries_view_lod, 0};
BackgroundViewLod background_default_view_lod = {0, 0, 0.0f, 0.0f};
BackgroundViewLod background_view_lods[37] = {
    {0, 0, 0.0f, 0.0f},
    {1, 1, 200.0f, 300.0f},
    {0, 0, 0.0f, 0.0f},
    {1, 1, 200.0f, 400.0f},
    {0, 0, 0.0f, 0.0f},
    {1, 1, 100.0f, 200.0f},
    {0, 0, 0.0f, 0.0f},
    {0, 1, 1000.0f, 1500.0f},
    {0, 1, 300.0f, 600.0f},
    {1, 1, 500.0f, 1000.0f},
    {1, 1, 200.0f, 400.0f},
    {1, 1, 200.0f, 400.0f},
    {0, 0, 0.0f, 0.0f},
    {1, 1, 500.0f, 700.0f},
    {1, 1, 400.0f, 800.0f},
    {0, 1, 1500.0f, 2500.0f},
    {0, 1, 1000.0f, 1500.0f},
    {0, 1, 1000.0f, 1500.0f},
    {0, 0, 0.0f, 0.0f},
    {0, 0, 0.0f, 0.0f},
    {0, 0, 0.0f, 0.0f},
    {1, 1, 100.0f, 200.0f},
    {0, 0, 0.0f, 0.0f},
    {0, 0, 0.0f, 0.0f},
    {0, 1, 500.0f, 1000.0f},
    {0, 1, 200.0f, 400.0f},
    {0, 1, 500.0f, 1000.0f},
    {1, 1, 1000.0f, 1500.0f},
    {0, 1, 100.0f, 200.0f},
    {1, 1, 100.0f, 300.0f},
    {0, 0, 0.0f, 0.0f},
    {1, 1, 200.0f, 500.0f},
    {1, 1, 500.0f, 1000.0f},
    {0, 1, 2500.0f, 3000.0f},
    {1, 1, 300.0f, 600.0f},
    {1, 1, 200.0f, 300.0f},
    {0, 1, 1000.0f, 2000.0f},
};

Vec3 background_last_car_pos[4];
u32 background_last_draw_areas[4];
u32 background_tex_size;
u32 background_vtx_num;
CourseModelSet background_saved_lod_a;
CourseModelSet background_saved_lod_b;
MotionArchive **background_motions; /* the motions of each kind of skeleton */
void **background_skeletons; /* the skeleton files */

extern void objput_draw_model_with_func(void (*callback)(void), void *obj, void *callback_arg0, void *callback_arg1);

static inline void srand(u32 seed)
{
    game_rand_seed = seed ^ 0xCAE87FB5;
}

static inline Vec3 vec_zero(void)
{
    Vec3 v = {0.0f, 0.0f, 0.0f};
    return v;
}

void background_init(void)
{
    s16 index = current_background.index;
    void *saved_work = current_background.work;
    u32 seed = current_background.rand_seed;
    Mtx *matrices = current_background.grid_mtxs;
    AvModel *saved_grid_model = current_background.grid_model;
    AvModel *saved_board_model = current_background.board_model;
    u8 saved_grid_car_count = current_background.grid_car_count;
    u32 next;
    s16 course;
    BackgroundViewLod *view_lod;
    s32 i;
    u32 view_count;
    s32 mode;

    mem_util_set(&current_background, 0, sizeof(BackgroundState));
    current_background.index = index;
    current_background.work = saved_work;
    current_background.rand_seed = seed;
    current_background.grid_mtxs = matrices;
    current_background.grid_model = saved_grid_model;
    current_background.board_model = saved_board_model;
    current_background.grid_car_count = saved_grid_car_count;
    for (i = 0; i < 4; i++) {
        current_background.steps[i] = 0;
        current_background.frames[i] = 0;
        current_background.frames_f32[i] = 0.0f;
    }
    current_background.add_color = background_add_colors[MAX(current_background.index, 0)];
    for (i = 0; i < 4; i++) {
        background_last_car_pos[i] = vec_zero();
        background_last_draw_areas[i] = 0;
    }
    next = rand15();
    srand(seed);
    current_background.wobble_phase = rand15();
    background_init_start_grid();
    bg_common_init();
    if (current_background.index > 0) {
        background_handlers[current_background.index].init();
    } else {
        background_reset_object_anims();
    }
    current_background.rand_seed = game_frame_count + rand15();
    srand(next);
    course = stage_get_course_id();
    if (current_background.force_4_views != 0) {
        view_count = 4;
    } else {
        view_count = camera_get_view_count();
    }
    current_background.view_count = view_count;
    view_lod = &background_default_view_lod;
    if ((u32)course < 37) {
        view_lod = &background_view_lods[course];
    }
    current_background.view_lod = *view_lod;
    current_background.anim_time_offset = 0.0f;
    mode = mode_current;
    if (mode == MD_STORY && hud_story_source.anim_time_offset != 0) {
        current_background.anim_time_offset = *hud_story_source.anim_time_offset;
        hud_story_source.anim_time_offset = 0;
    }
    current_background.difficulty_mask = ANIM_HIDDEN_ANY;
    if (mode == MD_STORY) {
        switch (story_progress.difficulty) {
        case 0:
            current_background.difficulty_mask = ANIM_HIDDEN_NOVICE;
            break;
        case 1:
            current_background.difficulty_mask = ANIM_HIDDEN_STANDARD;
            break;
        case 2:
            current_background.difficulty_mask = ANIM_HIDDEN_EXPERT;
            break;
        }
    }
}

void background_init_common(void) {
    s32 index = current_background.index;

    background_reset_object_anims();
    background_for_each_named_object(stcoli_data->objects, stcoli_data->object_count, background_entry_rules[index],
        background_handlers[index].register_entry);
}

void background_start(void) {
    if (current_background.index > 0) {
        bg_common_start();
        background_handlers[current_background.index].start();
    }
}

/* The BackGroundCalc task (priority 23). Stores the view count, advances four frame counters (each by its
 * step byte; counter 1 holds while game_get_submode returns 0x27) that wrap at 6885000 and are mirrored as floats,
 * then runs the background's update handler while its index is positive and background_is_3p_or_4p is 0 (fewer than three
 * views), and background_update_common otherwise. */
void BackGroundCalc(void *context) {
    u32 viewports;
    s32 i;

    if (current_background.force_4_views != 0) {
        viewports = 4;
    } else {
        viewports = camera_get_view_count();
    }
    current_background.view_count = viewports;
    background_lod_entries_view_lod[0].threshold = current_background.view_lod.far;
    background_lod_entries_view_lod[1].threshold = current_background.view_lod.near;
    for (i = 0; i < 4; i++) {
        current_background.steps[i] = 0;
        switch (i) {
        case 1:
            if (game_get_submode() != SMD_GAME_COURSE_VIEW) {
                current_background.steps[i] = 1;
            }
            break;
        default:
            current_background.steps[i] = 1;
            break;
        }
        current_background.frames[i] += current_background.steps[i];
        if (current_background.frames[i] >= 6885000) {
            current_background.frames[i] = 0;
        }
        current_background.frames_f32[i] = current_background.frames[i];
    }
    current_background.wobble_phase++;
    if (mode_current == MD_TITLE) {
        current_background.steps[1] = 0;
        current_background.frames[1] = 6885000;
        current_background.frames_f32[1] = 6885000.0f;
    }
    bg_common_update();
    if (current_background.index > 0) {
        background_get_view_count_mask();
        if (background_is_3p_or_4p() == 0) {
            background_handlers[current_background.index].update();
            return;
        }
    }
    background_update_common();
}

void background_call_view_hook(void) {
    void (*callback)(void) = (void (*)(void))current_background.view_hook;

    if (callback != NULL) {
        callback();
    }
}

void background_set_add_color(GXColor color) {
    current_background.add_color = color;
}

void BackGroundDisp(void *context) {
    u32 viewports;
    f32 near;
    f32 far;

    if (current_background.force_4_views != 0) {
        viewports = 4;
    } else {
        viewports = camera_get_view_count();
    }
    far = current_background.view_lod.far;
    near = current_background.view_lod.near;
    current_background.view_count = viewports;
    background_lod_entries_view_lod[0].threshold = far;
    background_lod_entries_view_lod[1].threshold = near;
    bg_common_draw();
    if (current_background.index > 0 && (background_get_view_count_mask(), background_is_3p_or_4p() == 0)) {
        background_handlers[current_background.index].draw();
    } else {
        background_draw_common();
    }
}

void background_unload(void) {
    if (current_background.grid_mtxs != NULL) {
        alloc_free_to_heap(__OSCurrHeap, current_background.grid_mtxs, "background.c", 0x281);
        current_background.grid_mtxs = NULL;
    }
    bg_common_exit();
    if (current_background.index > 0) {
        background_handlers[current_background.index].exit();
    }
    if (current_background.work != NULL) {
        alloc_free_to_heap(__OSCurrHeap, current_background.work, "background.c", 0x28F);
        current_background.work = NULL;
    }
    if (background_texture_list != 0 || background_model_archive != 0) {
        background_free_model_files();
    }
    current_background.view_hook = 0;
    current_background.index = -1;
}

void background_preload(int course_id, int flag) {
    char buffer_a[0x20];
    char buffer_b[0x20];
    int bg = background_index_by_course[course_id];
    char *name;

    if (current_background.index != bg) {
        name = background_file_names[bg];
        if (name != NULL) {
            sprintf(buffer_a, "%s%s.tpl.lz", "bg/", name);
            sprintf(buffer_b, "%s%s.gma.lz", "bg/", name);
            if (flag != 0) {
                load_queue_file(buffer_a, LOAD_CMD_FILE_LOCKED);
                load_queue_file(buffer_b, LOAD_CMD_FILE_LOCKED);
            } else {
                load_queue_file(buffer_a, LOAD_CMD_FILE);
                load_queue_file(buffer_b, LOAD_CMD_FILE);
            }
        }
    }
}

void background_unlock_files(int course_id) {
    char *name = background_file_names[background_index_by_course[course_id]];
    char buffer_b[0x20];
    char buffer_a[0x20];

    if (name != NULL) {
        sprintf(buffer_b, "%s%s.tpl.lz", "bg/", name);
        sprintf(buffer_a, "%s%s.gma.lz", "bg/", name);
        load_unlock_file(buffer_b);
        load_unlock_file(buffer_a);
    }
}

void background_load(int course_id) {
    s32 index = background_index_by_course[course_id];
    char *name;
    char buffer_b[0x20];
    char buffer_a[0x20];

    if (current_background.index == index) {
        return;
    }
    background_unload();
    if (index > 0 && (name = background_file_names[index]) != NULL && !stage_is_file_load_disabled()) {
        sprintf(buffer_b, "%s%s.tpl.lz", "bg/", name);
        sprintf(buffer_a, "%s%s.gma.lz", "bg/", name);
        background_tex_size = av_disp_calc_tex_size(background_texture_list = mdlload_texture_list_lz_unbuffered(buffer_b));
        background_vtx_num = av_disp_calc_vtx_num(
            background_model_archive = mdlload_model_archive_lz_unbuffered(buffer_a, background_texture_list));
        if (background_texture_list == 0 || background_model_archive == 0) {
            background_free_model_files();
            index = 0;
        }
    }
    if (index > 0) {
        if (background_work_sizes[index] != 0) {
            current_background.work = alloc_zeroed_from_heap(__OSCurrHeap, background_work_sizes[index], "background.c", 0x26E);
            background_for_each_named_model(background_model_rules[index], background_handlers[index].register_model);
        }
        background_handlers[index].load();
    }
    current_background.grid_mtxs = alloc_from_heap(__OSCurrHeap, 0x5A0, "background.c", 0x278);
    background_find_start_models(course_id);
    current_background.index = index;
}

void background_reset_object_anims(void) {
    background_update_object_anims(stcoli_data->objects, stcoli_data->object_count, 1);
}

void background_update_common(void) {
    background_update_object_anims(stcoli_data->objects, stcoli_data->object_count, 0);
}

// Claims a black clear colour, then draws the objects of the course.
void background_draw_common(void) {
    GXColor color = {0, 0, 0, 255};

    render_claim_clear_color(color);
    background_draw_objects(stcoli_data->objects, stcoli_data->object_count);
}

void background_start_object_motion(CourseObjectSkeleton *skeleton_set, s32 by_trigger_area) {
    s32 i;
    CourseMotionRange *entry;
    s32 *slotp;
    s32 value;
#ifdef __MWERKS__
    u32 car_pos; /* car_get_pos stores three floats here; the two after it land in unused parts of the frame */
#else
    Vec3 car_pos;
#endif
    char motion_name[3];
    u32 ret;

    entry = skeleton_set->ranges;
    i = 0;
    while (i < skeleton_set->count) {
        if ((entry->lap_flags & current_background.lap_mask) != 0 &&
            (by_trigger_area == 0 || entry->trigger_area >= 0)) {
            slotp = &entry->frame[current_background.view];
            if (*slotp == -1) {
                if (by_trigger_area == 0) {
                    if (entry->trigger_area < 0) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                } else {
                    car_get_pos(current_background.car, &car_pos);
                    if ((1 << (entry->trigger_area + 0x10)) & coli_get_trigger_area_flags(&car_pos, -65536)) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                }
                if (value) {
                    s32 j;
                    Skeleton *skeleton;
                    CourseMotionRange *scan;
                    s32 view;
                    u8 c;

                    scan = skeleton_set->ranges;
                    j = 0;
                    while (j < skeleton_set->count) {
                        view = current_background.view;
                        if (scan->frame[view] >= 0) {
                            if ((scan->lap_flags & 1) != 0) {
                                scan->frame[view] = -2;
                            } else {
                                scan->frame[view] = -1;
                            }
                        }
                        j++;
                        scan++;
                    }
                    *slotp = 0;
                    skeleton = skeleton_set->skeleton;
                    c = entry->motion;
                    motion_name[0] = 0x4d;
                    motion_name[1] = c + 0x30;
                    motion_name[2] = 0;
                    ret = strtable_find(&skeleton->motions->names, motion_name);
                    if (ret == 0xffffffff) {
                        ret = 0;
                    }
                    skl_set_motion(skeleton, 0, ret & 0xffff);
                    return;
                }
            }
        }
        i++;
        entry++;
    }
}

static inline void background_advance_anim_frames(s32 *frame, s32 start, s32 end, s32 wait_trigger, s32 once) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (frame[i] != -1 && frame[i] != -2) {
            frame[i]++;
            if (frame[i] >= end) {
                if (once) {
                    frame[i] = -2;
                } else if (wait_trigger) {
                    frame[i] = -1;
                } else {
                    frame[i] = start;
                }
            }
        }
    }
}

static s32 background_update_playing_motion(CourseObjectSkeleton *list) {
    s32 found = 0;
    s32 j = 0;
    CourseMotionRange *range = list->ranges;
    Skeleton *owner = list->skeleton;
    s32 *frame;

    for (; j < list->count; j++, range++) {
        frame = &range->frame[current_background.view];
        if (*frame >= 0) {
#ifdef __MWERKS__
            owner->motion.frame = (f32)range->lo + (*frame % (range->hi - range->lo));
#else
            /* An empty range divides by zero. The console computes a - a / 0 * 0, so the rest is a. */
            owner->motion.frame = (f32)range->lo + (range->hi == range->lo ? *frame : *frame % (range->hi - range->lo));
#endif
            skl_update(owner);
            found = 1;
            break;
        }
    }
    return found;
}

static inline void background_copy_object_transform(CourseObject *object) {
    CourseObjectMotion *dest = object->motion;

    dest->pos = object->pos;
    dest->rot_x = object->rot_x;
    dest->rot_y = object->rot_y;
    dest->rot_z = object->rot_z;
    dest->scale = object->scale;
}

/* Steps the animations of `count` course objects: triggered ones start when a machine is in their area, the rest
 * advance or restart on `reset`. */
void background_update_object_anims(CourseObject *obj, s32 count, s32 reset) {
    s32 j;
    CourseObject *first;
    CourseObjectAnim *anim;
    CourseObjectSkeleton *list;
    CourseMotionRange *range;
    CourseMesh *mesh;
    u32 mask;
    u32 bit;
    u32 view;
    s32 car;
    s32 car2;
    s32 i;
    s32 done;
    s32 frame;
    s32 *cur;
    u32 loc[3];
    f32 t;
    f32 len;
    f32 now;

    if (!obj) {
        return;
    }
    first = obj;
    mask = background_get_view_count_mask();
    if (reset) {
        s32 n;

        for (n = 0; n < count; n++) {
            obj->flags &= ~(OBJECT_MINE_HIT | OBJECT_MINE_SPENT);
            anim = obj->anim;
            if (anim && (obj->flags & OBJECT_TRIGGERED)) {
                anim->frame[0] = anim->frame[1] = anim->frame[2] = anim->frame[3] = -1;
            }
            list = obj->skeleton;
            if (list) {
                range = list->ranges;
                for (j = 0; j < list->count; j++, range++) {
                    if (range->trigger_area >= 0) {
                        range->frame[0] = range->frame[1] = range->frame[2] = range->frame[3] = -1;
                    }
                }
            }
            obj++;
        }
        obj = first;
    }

    for (i = 0; i < count; i++, obj++) {
        if (count != 1 && (obj->flags & OBJECT_MOVES)) {
            mesh = obj->models->mesh;
            background_copy_object_transform(obj);
            if (obj->flags & OBJECT_MINE_HIT) {
                obj->flags &= ~OBJECT_MINE_HIT;
                obj->flags |= OBJECT_MINE_SPENT;
            }
            if (mesh && (mesh->flags & COLI_MINES) && !(obj->anim_flags & current_background.difficulty_mask)) {
                continue;
            }
        }
        obj->flags &= ~OBJECT_VISIBLE;
        if (!(obj->flags & mask)) {
            continue;
        }
        bit = (obj->models->lods->model != 0) ? OBJECT_VISIBLE : 0;
        if (bit == 0 && !obj->models->mesh) {
            continue;
        }
        anim = obj->anim;
        list = obj->skeleton;
        if (count != 1) {
            done = 0;
            if (obj->flags & OBJECT_TRIGGERED) {
                if (current_background.steps[(obj->anim_flags >> ANIM_CLOCK_SHIFT) & 3] != 0) {
                    background_advance_anim_frames(anim->frame, anim->start, anim->end, 1, obj->anim_flags & ANIM_NO_REPEAT);
                }
                done = 1;
            }
            if (list) {
                range = list->ranges;
                for (j = 0; j < list->count; j++, range++) {
                    if (current_background.steps[(obj->anim_flags >> ANIM_CLOCK_SHIFT) & 3] != 0) {
                        if (list->ranges->lo == 0 && list->ranges->hi == 0) {
                            if (list->skeleton) {
                                frame = (s32)list->skeleton->motion.frame + 1;
                                range->frame[0] = range->frame[1] = range->frame[2] = range->frame[3] = frame;
                            }
                        } else if (anim) {
                            background_advance_anim_frames(
                                range->frame, anim->start, anim->end, range->trigger_area, obj->anim_flags & ANIM_NO_REPEAT);
                        } else {
                            background_advance_anim_frames(
                                range->frame, range->lo, range->hi, range->trigger_area, obj->anim_flags & ANIM_NO_REPEAT);
                        }
                    }
                }
                done = 1;
            }
            if (done) {
                continue;
            }
        }
        obj->flags |= bit;
        view = current_background.view;
        if (list && list->skeleton) {
            car = current_background.car;
            if (car >= 0 && car < (s8)car_get_count() && view < 4) {
                obj->flags &= ~OBJECT_VISIBLE;
                background_start_object_motion(list, 1);
                if (background_update_playing_motion(list)) {
                    obj->flags |= OBJECT_VISIBLE;
                } else {
                    background_start_object_motion(list, 0);
                    if (background_update_playing_motion(list)) {
                        obj->flags |= OBJECT_VISIBLE;
                    }
                }
            }
        }
        if (!anim) {
            continue;
        }
        if (obj->flags & OBJECT_TRIGGERED) {
            car2 = current_background.car;
            if ((obj->flags & OBJECT_LAPS) && !(obj->flags & current_background.lap_mask)) {
                obj->flags &= ~OBJECT_VISIBLE;
            } else if (car2 >= 0 && car2 < (s8)car_get_count() && view < 4) {
                cur = &anim->frame[view];
                if (*cur == -1) {
                    car_get_pos(car2, loc);
                    if (anim->mask & coli_get_trigger_area_flags(loc, VOLUME_ANIMATIONS)) {
                        *cur = 0;
                    }
                }
                if (*cur < 0) {
                    obj->flags &= ~OBJECT_VISIBLE;
                } else {
                    now = *cur;
                }
            } else {
                obj->flags &= ~OBJECT_VISIBLE;
            }
            if (!(obj->flags & OBJECT_VISIBLE)) {
                continue;
            }
        } else {
            now = current_background.frames_f32[(obj->anim_flags >> ANIM_CLOCK_SHIFT) & 3];
        }
        t = now - anim->start;
        len = anim->end - anim->start;
        if (obj->anim_flags & ANIM_NO_REPEAT) {
            if (t > len) {
                t = len;
            }
        } else {
            t -= len * fpscr_floor(t / len);
        }
        t += anim->start;
        t /= 60.0f;
        if (obj->anim_flags & ANIM_SHIFTED) {
            if (mode_current == MD_STORY && hud_story_source.anim_time_offset != 0) {
                current_background.anim_time_offset -= *hud_story_source.anim_time_offset;
                hud_story_source.anim_time_offset = 0;
            }
            t -= current_background.anim_time_offset;
        }
        if (anim->visible.keys &&
            bg_curve_eval_cursor(anim->visible.count, anim->visible.keys, &anim->visible.cursor[view], t) < 0.5) {
            obj->flags &= ~OBJECT_VISIBLE;
            continue;
        }
        if (anim->transparency.keys) {
            obj->transparency =
                bg_curve_eval_cursor(anim->transparency.count, anim->transparency.keys, &anim->transparency.cursor[view], t);
            if (obj->transparency >= 1.0) {
                obj->flags &= ~OBJECT_VISIBLE;
                continue;
            }
        }
        if (anim->scale[0].keys) {
            obj->scale.x = bg_curve_eval_cursor(anim->scale[0].count, anim->scale[0].keys, &anim->scale[0].cursor[view], t);
        }
        if (anim->scale[1].keys) {
            obj->scale.y = bg_curve_eval_cursor(anim->scale[1].count, anim->scale[1].keys, &anim->scale[1].cursor[view], t);
        }
        if (anim->scale[2].keys) {
            obj->scale.z = bg_curve_eval_cursor(anim->scale[2].count, anim->scale[2].keys, &anim->scale[2].cursor[view], t);
        }
        if (anim->rot[0].keys) {
            obj->rot_x = ANGLE_PER_DEGREE * bg_curve_eval_cursor(anim->rot[0].count, anim->rot[0].keys, &anim->rot[0].cursor[view], t);
        }
        if (anim->rot[1].keys) {
            obj->rot_y = ANGLE_PER_DEGREE * bg_curve_eval_cursor(anim->rot[1].count, anim->rot[1].keys, &anim->rot[1].cursor[view], t);
        }
        if (anim->rot[2].keys) {
            obj->rot_z = ANGLE_PER_DEGREE * bg_curve_eval_cursor(anim->rot[2].count, anim->rot[2].keys, &anim->rot[2].cursor[view], t);
        }
        if (anim->pos[0].keys) {
            obj->pos.x = bg_curve_eval_cursor(anim->pos[0].count, anim->pos[0].keys, &anim->pos[0].cursor[view], t);
        }
        if (anim->pos[1].keys) {
            obj->pos.y = bg_curve_eval_cursor(anim->pos[1].count, anim->pos[1].keys, &anim->pos[1].cursor[view], t);
        }
        if (anim->pos[2].keys) {
            obj->pos.z = bg_curve_eval_cursor(anim->pos[2].count, anim->pos[2].keys, &anim->pos[2].cursor[view], t);
        }
    }

    if (reset) {
        obj = first;
        for (i = 0; i < count; i++) {
            if (obj->flags & OBJECT_MOVES) {
                background_copy_object_transform(obj);
            }
            obj++;
        }
    }
}

extern s32 coli_sweep_course(void *, Vec3 *, void *, void *, u32, void *, u32, void *, void *, void *);

/* Draws course objects `first` to `last`: places each one, picks its level of detail, skips those outside the view
 * and applies the material effects of its flags. */
void background_draw_object_range(CourseObject *objects, u32 first, u32 last, Mtx mtx) {
    static CourseModelLod keys_a[4] = {
        {0, background_lod_empty_name, 0, 240.0f},
        {0, background_lod_empty_name, 0, 300.0f},
        {0, background_lod_empty_name, 0, 750.0f},
        {0, background_lod_empty_name, 0, 1000.0f},
    };
    static CourseModelSet fx_a = {0x41, 4, keys_a, 0};
    static CourseModelLod keys_b[4] = {
        {0, background_lod_empty_name, 0, 150.0f},
        {0, background_lod_empty_name, 0, 250.0f},
        {0, background_lod_empty_name, 0, 500.0f},
        {0, background_lod_empty_name, 0, 700.0f},
    };
    static CourseModelSet fx_b = {0x41, 4, keys_b, 0};
    s32 use_view_lod;
    u32 wobble_offset;
    BackgroundState *state;
    u32 object_index;
    s32 texture_active;
    s16 creature_count;
    s32 light_active;
    struct AvModel *previous;
    s32 skinned_flags;
    struct AvModel *model;
    CourseObjectMotion *motion;
    s32 slot_index;
    CourseObject *first_object;
    u32 first_wobble_offset;
    u32 object_flags;
    f32 max_scale;
    void *object_mtx;
    u32 billboard_flags, view_count;
    CourseModelSet *model_set;
    CourseModelSet *lod_table;
    CourseObjectSkeleton *object_skeleton, *creature_skeleton;
    SkeletonJoint *center_joint;
    AvMaterialCallback *light_table;
    u8 *color;
    Vec3 creature_pos;
    Vec3 creature_prev_pos;
    Vec3 sweep_normal;
    f32 draw_alpha;
    u32 lod_id;
    f32 wobble_sin;
    f32 wobble_cos;
    f32 sweep_ratio;
    u32 creature_sect;
    GXColor zero_add_color;
    GXColor zero_add_color_after;
    s32 model_sets_swapped;
    AvMaterialCallback *light;

    previous = 0;
    texture_active = 0;
    creature_count = 0;
    use_view_lod = 0;
    if (current_background.view_lod.use_lod_3p_4p != 0 && background_is_3p_or_4p(objects->flags) != 0) {
        use_view_lod = 1;
    }
    model_sets_swapped = 0;
    objput_set_dst_alpha(1, 255);
    gxutil_set_fog_enable(0);
    if (mtx == 0) {
        GXInvalidateTexAll();
        if (stage_get_course_id() == COURSE_UNDULATION && camera_is_live_course_shot() != 0) {
            /* the pointer is re-read after the first struct store (it may alias) */
            model_sets_swapped = 1;
            keys_a[0].model = stcoli_data->model_sets[25].lods->model;
            keys_b[0].model = stcoli_data->model_sets[42].lods->model;
            background_saved_lod_a = stcoli_data->model_sets[25];
            background_saved_lod_b = stcoli_data->model_sets[42];
            stcoli_data->model_sets[25] = fx_a;
            stcoli_data->model_sets[42] = fx_b;
        }
    }
    first_object = objects + first;
    state = &current_background;
    light_table = state->material_callbacks;
    color = (u8 *)&state->add_color;
    first_wobble_offset = first << 12;
    objects = first_object;
    object_index = first;
    wobble_offset = first_wobble_offset;
    for (; (s32)object_index <= (s32)last; wobble_offset += 0x1000, object_index++, objects++) {
        if ((objects->flags & OBJECT_TRIGGERED) != 0 || objects->skeleton != 0)
            background_update_object_anims(objects, 1, 0);
        object_flags = objects->flags;
        if ((object_flags & OBJECT_VISIBLE) == 0) continue;
        if ((objects->draw_area_mask & (*state).draw_area_mask) == 0) continue;
        if ((object_flags & OBJECT_LAPS) != 0 && (object_flags & (*state).lap_mask) == 0) continue;
        if ((object_flags & OBJECT_HIDDEN) != 0) continue;
        if (mtx != 0) {
            mathutil_mtxA_from_mtxB_mult_right(mtx);
            max_scale = 1.0f;
        } else {
            if ((object_flags & OBJECT_WOBBLES) != 0) {
                mathutil_sin_cos_split((s16)(wobble_offset + ((*state).wobble_phase << 8)), &wobble_sin, &wobble_cos);
                mathutil_mtxA_from_mtxB_translate_xyz(wobble_sin, 0.0f, wobble_cos);
            } else {
                mathutil_mtxA_from_mtxB();
            }
            object_mtx = objects->matrix;
            if (object_mtx != 0) {
                mathutil_mtxA_mult_right(object_mtx);
            } else {
                mathutil_mtxA_translate(&objects->pos);
                mathutil_mtxA_rotate_z(objects->rot_z);
                mathutil_mtxA_rotate_y(objects->rot_y);
                mathutil_mtxA_rotate_x(objects->rot_x);
                mathutil_mtxA_scale(&objects->scale);
            }
            /* the field reads stay expression temporaries (CSE'd by the
               compiler) so the conditional result is copied into max_scale */
            max_scale = MAX(MAX(objects->scale.x, objects->scale.y), objects->scale.z);
            billboard_flags = objects->flags;
            if ((billboard_flags & OBJECT_BILLBOARD) != 0) background_apply_billboard((billboard_flags >> 8) & 3);
        }
        model_set = objects->models;
        if ((model_set->flags & LODS_BY_VIEW_COUNT) != 0) {
            view_count = (*state).view_count;
            if (view_count == 1) lod_table = &background_lod_table_1view;
            else {
                lod_table = &background_lod_table_multiview;
                if (view_count == 2) lod_table = &background_lod_table_2view;
            }
            model = stage_select_lod_model_by_table(model_set, &lod_id, &draw_alpha, lod_table, max_scale);
        } else if ((*state).view_count >= 3) {
            if (use_view_lod != 0 && (objects->flags & OBJECT_ALWAYS_IMMEDIATE) == 0 && (model_set->flags & LODS_SECOND_FADE) == 0) {
                model = stage_select_lod_model_by_table(model_set, &lod_id, &draw_alpha, &background_lod_table_view_lod, max_scale);
            } else if ((model_set->flags & LODS_FADES) != 0) {
                model = stage_select_lod_model_with_fade(model_set, &lod_id, &draw_alpha, (*state).multi_view, max_scale);
            } else {
                model = (struct AvModel *)stage_select_lod_model(model_set, &lod_id, (*state).multi_view, max_scale);
                draw_alpha = 1.0f;
            }
        } else if ((model_set->flags & LODS_FADES) != 0) {
            model = stage_select_lod_model_with_fade(model_set, &lod_id, &draw_alpha, (*state).multi_view, max_scale);
        } else {
            model = (struct AvModel *)stage_select_lod_model(model_set, &lod_id, (*state).multi_view, max_scale);
            draw_alpha = 1.0f;
        }
        model = model;
        if ((objects->flags & OBJECT_MINE_SPENT) != 0)
            model = scene_models[SCENE_MODELS_RACE]->entries[RACE_MODEL_MINE01_MINE_BROKEN].model;
        if (model == 0) continue;
        draw_alpha = (f32)(draw_alpha * (1.0 - objects->transparency));
        if ((objects->flags & OBJECT_TOWARD_VIEW) != 0)
            background_pull_mtx_toward_view(&model->center, model->radius * max_scale);
        motion = objects->motion;
        skinned_flags = model->flags & (AV_MODEL_STITCHED | AV_MODEL_SKINNED);
        if (skinned_flags != 0) {
            object_skeleton = objects->skeleton;
            if (object_skeleton->skeleton == 0) continue;
            mathutil_mtxA_push();
            creature_skeleton = objects->skeleton;
            if (creature_skeleton->kind == 1) {
                if (creature_count < 4) {
                    mathutil_mtxA_push();
                    mathutil_mtxA_mult_right(objects->skeleton->skeleton->joints[29].mtx);
                    psvec_set(&creature_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    mathutil_mtxA_from_mtxB();
                    mathutil_mtxA_rigid_inv_tf_point(&creature_pos, &creature_pos);
                    bg_san_get_creature_prev_pos(&creature_prev_pos, creature_count);
                    creature_sect = coli_find_nearest_sect(&creature_pos, &sweep_ratio);
                    if (coli_sweep_course(&creature_pos, &creature_prev_pos, &sweep_ratio, &sweep_normal,
                            COLI_CRASH | COLI_SECT_OF_START | COLI_BOTH_SIDES, &creature_sect, 1, 0, 0, 0) != 0)
                        bg_san_spawn_dust(&creature_pos, 1.0f);
                    bg_san_set_creature_prev_pos(&creature_pos, creature_count);
                    creature_count++;
                    mathutil_mtxA_pop();
                }
            } else if (creature_skeleton->kind == 3) {
                if (creature_count < 4) {
                    mathutil_mtxA_push();
                    mathutil_mtxA_mult_right(objects->skeleton->skeleton->joints[5].mtx);
                    psvec_set(&creature_pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    mathutil_mtxA_from_mtxB();
                    mathutil_mtxA_rigid_inv_tf_point(&creature_pos, &creature_pos);
                    bg_san_get_creature_prev_pos(&creature_prev_pos, creature_count);
                    creature_sect = coli_find_nearest_sect(&creature_pos, &sweep_ratio);
                    if (coli_sweep_course(&creature_pos, &creature_prev_pos, &sweep_ratio, &sweep_normal,
                            COLI_CRASH | COLI_SECT_OF_START | COLI_BOTH_SIDES, &creature_sect, 1, 0, 0, 0) != 0)
                        bg_san_spawn_dust(&creature_pos, 0.4f);
                    bg_san_set_creature_prev_pos(&creature_pos, creature_count);
                    creature_count++;
                    mathutil_mtxA_pop();
                }
            }
            object_skeleton = objects->skeleton;
            center_joint = object_skeleton->skeleton->joints;
            center_joint = (SkeletonJoint *)center_joint + background_anim_models[object_skeleton->kind].center_joint;
            mathutil_mtxA_mult_right(center_joint->mtx);
            first = test_scaled_sphere_in_frustum(&model->center, model->radius, max_scale);
            mathutil_mtxA_pop();
        } else {
            first = test_scaled_sphere_in_frustum(&model->center, model->radius, max_scale);
        }
        if ((s32)first == 0) continue;
        gxutil_load_pos_nrm_mtxA();
        light_active = 0;
        if ((objects->flags & OBJECT_LIGHTS) != 0) {
            for (slot_index = 0, light = light_table; slot_index < 3; slot_index++, light++) {
                if (*light != 0 && ((BIT_TEST(objects->flags, slot_index + 25))) != 0) {
                    objput_set_material_callback(*light);
                    light_active = 1;
                }
            }
        }
        {
            GXColor *c;
            if ((objects->flags & OBJECT_ADD_COLOR) != 0) {
                c = (GXColor *)color;
            } else {
                {
                    GXColor black = {0, 0, 0, 0};
                    zero_add_color = black;
                }
                c = &zero_add_color;
            }
            objput_set_add_color_u8(c);
        }
        if (motion != 0 && (objects->flags & OBJECT_UV_SCROLL) != 0) {
            f32 factor = 0.016666668f;
            for (slot_index = 0; slot_index < 4; slot_index++) {
                f32 *p = motion->uv_scroll[slot_index];
                if (p != 0) {
                    f32 t = factor * (*state).frames_f32[0];
                    objput_set_tex_mtx_from_translate_xy(slot_index, p[0] * t, p[1] * t);
                }
            }
            texture_active = 1;
        } else if (texture_active != 0) {
            texture_active = 0;
            objput_load_or_clear_tex_mtxs(0);
        }
        if ((objects->flags & OBJECT_NO_Z_WRITE) != 0) objput_set_z_mode(1, GX_LEQUAL, 0);
        objput_set_cull_radius_scale(max_scale);
        objput_set_alpha(draw_alpha);
        object_flags = objects->flags;
        if ((object_flags & OBJECT_IMMEDIATE_FIRST) != 0) {
            objput_set_z_mode(1, GX_LEQUAL, 0);
            if (skinned_flags == 0) objput_draw_model_immediate(model);
            objput_set_z_mode(1, GX_LEQUAL, 1);
            objput_set_cull_radius_scale(max_scale);
            objput_set_alpha(draw_alpha);
            if ((*state).ord_entries_halved != 0)
                objput_draw_model_at_entry(model, (*state).underwater);
            else {
                game_scene_work->depthOffset = 0.0f;
                objput_draw_model(model);
            }
            previous = 0;
        } else if ((object_flags & OBJECT_SEMI_OPAQUE) != 0) {
            objput_set_dst_alpha(1, 128);
            if ((*state).ord_entries_halved != 0)
                game_scene_work->depthOffset = -90000.0f;
            if (skinned_flags != 0) {
                object_skeleton = objects->skeleton;
                background_draw_joint_model(model, object_skeleton->skeleton, background_anim_models[object_skeleton->kind].joints);
            } else objput_draw_model(model);
            objput_set_dst_alpha(1, 255);
            previous = 0;
        } else {
            if ((*state).ord_entries_halved != 0)
                game_scene_work->depthOffset = 0.0f;
            if (model->translucentCount == 0 && (lod_id & 0x18) != 0 && 1.0f == draw_alpha) {
                if (previous != model) av_disp_setup_first_material(model);
                if ((lod_id & 0x10) != 0) av_material_load_sphere_map_mtxs();
                objput_draw_model_geometry(model);
                previous = model;
            } else if (skinned_flags != 0) {
                object_skeleton = objects->skeleton;
                background_draw_joint_model(model, object_skeleton->skeleton, background_anim_models[object_skeleton->kind].joints);
                previous = 0;
            } else if ((objects->flags & OBJECT_ALWAYS_IMMEDIATE) != 0) {
                objput_draw_model_immediate(model);
                previous = 0;
            } else if ((objects->models->flags & LODS_GEOMETRY_ONLY) != 0) {
                av_disp_draw_model_geometry(model);
                previous = 0;
            } else {
                objput_draw_model(model);
                previous = 0;
            }
        }
        if ((objects->flags & OBJECT_ADD_COLOR) != 0) {
            {
                GXColor black = {0, 0, 0, 0};
                zero_add_color_after = black;
            }
            objput_set_add_color_u8(&zero_add_color_after);
        }
        if ((objects->flags & OBJECT_NO_Z_WRITE) != 0) objput_set_z_mode(1, GX_LEQUAL, 1);
        if (light_active != 0) objput_set_material_callback(0);
    }
    if (texture_active != 0) objput_load_or_clear_tex_mtxs(0);
    if ((*state).ord_entries_halved != 0)
        game_scene_work->depthOffset = 0.0f;
    objput_set_dst_alpha(0, 0);
    if (model_sets_swapped != 0) {
        stcoli_data->model_sets[25] = background_saved_lod_a;
        stcoli_data->model_sets[42] = background_saved_lod_b;
    }
}

/* Builds the draw area mask placed objects are tested against (Big Blue swaps its above- and under-water
 * areas by camera height) and records the followed car and view for this frame.
 * REVIEW NOTE: the vec_set_xyz call is inferred. The counterpart in F-Zero AX (disc GFZJ8P Rev C, main.dol, 80008f78)
 * has no branch for this camera mode, so it shows nothing about the call. With plain stores 5 rows differ. */

void background_setup_view(void) {
    static s32 background_view_car = -1;
    Vec3 eye;
    Vec3 pos;
    CarProgress *progress;
    CarBody *car;
    BackgroundState *state;
    u32 view_count;
    s32 slot;
    s32 bits;
    u32 group;
    u32 stored;
    s32 underwater;
    s32 target;
    u32 draw_mask;
    u32 flags;
    u16 restart_timer;
    s32 use_restart_sect;
    s32 index;
    CourseSegment *table;
    CourseTrackNode *part;
    s32 t;
    u32 off;

    view_count = camera_get_view_count();
    slot = camera_get_current_view();
    target = camera_get_current_view_car();
    background_view_car = target;
    if (target == 0xFF) {
        target = -1;
    }
    underwater = 0;
    if (current_background.index == BACKGROUND_BIG) {
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_rigid_inv_tf_origin(&eye);
        mathutil_mtxA_pop();
        if ((stage_get_course_id() == COURSE_DRIFT_HIGHWAY && eye.y < 100.0f) ||
            (stage_get_course_id() == COURSE_ORDEAL && eye.y < -401.0f)) {
            underwater = 1;
        }
    }
    bits = 0x80;
    if (target >= 0 && target < (s8)car_get_count()) {
        t = (car_get_lap(target)) + 1;
        if (t <= 1) {
            bits = 0x20;
        } else if (t == 2) {
            bits = 0x40;
        }
    }
    stored = 0;
    group = 0;
    draw_mask = 0;
    if ((current_background.view_lod.keep_draw_areas == 0 && current_background.view_count >= 3) ||
        camera_is_live_stage_shot() != 0 || target == -1) {
        draw_mask = DRAW_AREA_ALWAYS;
    } else if (stcoli_data != NULL && target >= 0) {
        car = car_get_body(target);
        progress = car_get_progress(target);
        car_get_pos(target, &pos);
        flags = car_get_flags(target);
        restart_timer = car != NULL ? car->restart_timer : 0;
        if (progress != NULL && progress->followed_sects[0] >= 0) {
            table = stcoli_data->segments;
            use_restart_sect = 0;
            if (restart_timer != 0 && progress->restart_sect >= 0) {
                use_restart_sect = 1;
            }
            index = use_restart_sect ? progress->restart_sect : progress->followed_sects[0];
            /* an integer sum: with table[index] the compiler adds the member's offset last (3 words differ) */
            part = ((CourseSegment *)(index * sizeof(CourseSegment) + (uintptr_t)table))->track;
            if (part != NULL) {
                group = part->draw_area_flags;
            }
        }
        if (camera_is_live_course_shot() != 0) {
            if (camera_get_current_view_flags() & CAMERA_CUT) {
                background_last_car_pos[slot] = pos;
                background_last_draw_areas[slot] = group;
            } else if (live_camera_get_course_record_kind() == 3) {
                pos = background_last_car_pos[slot];
                group = background_last_draw_areas[slot];
            } else {
                background_last_draw_areas[slot] |= coli_get_draw_area_flags(&pos, ~DRAW_AREA_ALWAYS);
                background_last_draw_areas[slot] |= group;
                stored = background_last_draw_areas[slot];
            }
        } else if (((s32)camera_is_fix_mode()) != 0) {
            vec_set_xyz(&pos, 0.0f, 1.0f, -0.1f);
            group = stcoli_data->segments->track != NULL ? stcoli_data->segments->track->draw_area_flags : 0;
        } else if (restart_timer == 0 && (flags & BODY_OUT_OF_COURSE)) {
            pos = background_last_car_pos[slot];
            group = background_last_draw_areas[slot];
        } else {
            background_last_car_pos[slot] = pos;
            background_last_draw_areas[slot] = group;
        }
        draw_mask = coli_get_draw_area_flags(&pos, ~DRAW_AREA_ALWAYS);
        if (current_background.index == BACKGROUND_BIG) {
            if (stage_get_course_id() == COURSE_ORDEAL) {
                draw_mask &= 0x7FFFFFF9;
                draw_mask |= underwater ? 4 : 2;
            } else {
                draw_mask &= 0x7FFFFFCF;
                draw_mask |= underwater ? 0x10 : 0x20;
            }
        }
    }
    draw_mask |= group;
    draw_mask |= stored;
    if (draw_mask == 0) {
        draw_mask = DRAW_AREA_ALWAYS;
    }
    current_background.lap_mask = bits;
    current_background.view_count_mask = background_get_view_count_mask();
    state = &current_background;
    state->draw_area_mask = draw_mask;
    state->multi_view = state->view_count > 1;
    state->underwater = underwater;
    state->car = target;
    state->view = slot;
    off = camera_is_live_course_shot() == 0;
    current_background.ord_entries_halved = off;
    current_background.saved_ord_entries = game_scene_work->entries;
    current_background.saved_ord_max = game_scene_work->maxEntries;
    if (off) {
        game_scene_work->maxEntries = game_scene_work->maxEntries >> 1;
        game_scene_work->entries += game_scene_work->maxEntries;
    }
    if (view_count == 1 && game_get_submode() == SMD_GAME_RACE_RESULT) {
        state->multi_view = 1;
    }
}

void background_restore_ord_tbl(void) {
    game_scene_work->entries = current_background.saved_ord_entries;
    game_scene_work->maxEntries = current_background.saved_ord_max;
}

// Sets up the view, then draws the objects of the course.
void background_draw_objects(CourseObject *objects, s32 object_count) {
    if (objects != 0) {
        background_draw_start_grid();
        background_setup_view();
        background_draw_object_range(objects, 0, object_count - 1, 0);
        game_scene_work->entries = current_background.saved_ord_entries;
        game_scene_work->maxEntries = current_background.saved_ord_max;
    }
}

void background_apply_billboard(s32 mode) {
    Vec3 value;
    s32 result;

    switch (mode) {
    case 1:
        mathutil_mtxA_set_3x3_identity();
        break;
    case 2:
        mathutil_mtxA_rigid_inv_tf_origin(&value);
        result = mathutil_atan2(value.z, value.y);
        mathutil_mtxA_rotate_x((result - 0x4000));
        break;
    case 3:
        mathutil_mtxA_rigid_inv_tf_origin(&value);
        result = mathutil_atan2(value.x, value.z);
        mathutil_mtxA_rotate_y(result);
        break;
    default:
        break;
    }
}

void background_pull_mtx_toward_view(Vec3 *center, f32 radius) {
    Vec3 value;
    f32 x;
    f32 y;
    f32 z;
    f32 length;

    mathutil_mtxA_tf_point(center, &value);
    x = value.x;
    y = value.y;
    z = value.z;
    length = mathutil_sqrt(mathutil_sum_of_sq_3(x, y, z));

    if (length > 0.01f + radius) {
        mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
        mathutil_mtxA_from_scale_uniform((length - radius) / length);
        mathutil_mtxA_mult_right(av_system_mathutil_data->scratchMtx);
    }
}

void *background_find_model(const char *name, s32 match_type) {
    AvModelArchive *table;
    AvModelEntry *entries;
    s32 found;
    s32 count;
    const char *entry;
    s32 input_length;
    s32 entry_length;

    table = background_model_archive;
    if (table == 0) {
        return 0;
    }

    entries = table->entries;
    found = 0;

    switch (match_type) {
    case 0:
        count = table->count;
        while (count > 0) {
            entry = entries->name;
            if (mathutil_strn_equal(entry, name, strlen(name)) != 0) {
                found = 1;
                break;
            }
            count--;
            entries++;
        }
        break;
    case 1:
        count = table->count;
        while (count > 0) {
            if (mathutil_str_equal(entries->name, name) != 0) {
                found = 1;
                break;
            }
            count--;
            entries++;
        }
        break;
    default:
        count = table->count;
        while (count > 0) {
            entry = entries->name;
            entry_length = strlen(entry);
            input_length = strlen(name);
            if (input_length <= entry_length &&
                mathutil_strn_equal(entry + (entry_length - input_length), name, input_length) != 0) {
                found = 1;
                break;
            }
            count--;
            entries++;
        }
        break;
    }

    if (found != 0) {
        return entries;
    }
    return 0;
}

void background_for_each_named_model(BackgroundNameRule *name_rules, NamedModelCallback callback) {
    static AvModelArchive **tables[] = {&background_model_archive, NULL};
    s32 n;
    u32 idx;
    AvModelEntry *model_entry;
    AvModelArchive ***p;
    s32 slen;
    BackgroundNameRule *rule;
    const char *s;
    s32 ok;
    AvModelArchive *archive;
    s32 res;

    p = tables;
    ok = 1;
    while (*p != 0) {
        archive = **p;
        if (archive == 0) {
            p++;
            continue;
        }
        model_entry = archive->entries;
        n = archive->count;
        for (; n > 0; n--, model_entry++) {
            s = model_entry->name;
            slen = strlen(s);
            rule = name_rules;
            for (idx = 0; rule->name != 0; idx++, rule++) {
                switch (rule->type) {
                case NAME_BEGINS_WITH:
                    res = mathutil_strn_equal(s, rule->name, strlen(rule->name));
                    break;
                case NAME_IS:
                    res = mathutil_str_equal(s, rule->name);
                    break;
                case NAME_ENDS_WITH: {
                    s32 len = strlen(rule->name);
                    if (len > slen) {
                        res = 0;
                    } else {
                        res = mathutil_strn_equal(s + (slen - len), rule->name, len);
                    }
                    break;
                }
                default:
                    res = 0;
                    break;
                }
                if (res != 0) {
                    ok = callback(idx, model_entry);
                }
                if (ok == 0) {
                    break;
                }
            }
            if (ok == 0) {
                break;
            }
        }
        if (ok == 0) {
            break;
        }
        p++;
    }
}

void background_for_each_named_object(
    CourseObject *objects, s32 object_count, BackgroundNameRule *name_rules, s32 (*filter)(s32, CourseObject *)) {
    s32 len;
    s32 (*cb)(s32, CourseObject *) = filter;
    BackgroundNameRule *rules = name_rules;
    s32 count = object_count;
    s32 i;
    s32 result;
    BackgroundNameRule *rule;
    char *name;

    result = 1;
    while (count > 0) {
        name = objects->models->lods->name;
        len = strlen(name);
        rule = rules;
        i = 0;
        while (rule->name != NULL) {
            s32 ok;
            switch (rule->type) {
            case NAME_BEGINS_WITH:
                ok = mathutil_strn_equal(name, rule->name, strlen(rule->name));
                break;
            case NAME_IS:
                ok = mathutil_str_equal(name, rule->name);
                break;
            case NAME_ENDS_WITH: {
                s32 l = strlen(rule->name);
                if (l > len) {
                    ok = 0;
                } else {
                    ok = mathutil_strn_equal(name + (len - l), rule->name, l);
                }
                break;
            }
            default:
                ok = 0;
                break;
            }
            if (ok) {
                result = cb(i, objects);
                if (!result) {
                    break;
                }
            }
            if (!result) {
                break;
            }
            i++;
            rule++;
        }
        if (!result) {
            break;
        }
        count--;
        objects++;
    }
}

s32 background_is_3p_or_4p(void) {
    return (background_get_view_count_mask() & 0xC) != 0;
}

u32 background_get_view_count_mask(void) {
    u32 mode;
    u32 result;

    mode = current_background.view_count;
    if (mode >= 1 && mode <= 4) {
        result = 1 << (mode - 1);
    } else {
        result = 1;
    }

    if (mode == 1 && game_get_submode() == SMD_GAME_RACE_RESULT &&
        result_mode != RESULT_MODE_NONE && result_mode != RESULT_MODE_TO_MENU) {
        result = 2;
    }

    return result;
}

void background_free_model_files(void) {
    if (!stage_is_file_load_disabled()) {
        av_frame_wait_draw_done();
        if (background_texture_list != 0) {
            av_load_free_texture_list(background_texture_list);
            background_texture_list = 0;
        }
        if (background_model_archive != 0) {
            av_load_free_model_archive(background_model_archive);
            background_model_archive = 0;
        }
    }
}

// Points the model's matrix table at the joints its index list names, then draws it.
void background_draw_joint_model_func(AvModel *model, Skeleton *skeleton, u8 *indices) {
    Mtx **out;
    s32 i;

    out = av_disp_get_mtx_table();
    i = 0;
    while (i < model->matrixCount) {
        *out = &skeleton->joints[indices[i]].mtx;
        out++;
        i++;
    }
    av_disp_draw_model(model);
}

void background_draw_joint_model(AvModel *model, Skeleton *skeleton, void *joint_indices) {
    objput_draw_model_with_func((void (*)(void))background_draw_joint_model_func, model, skeleton, joint_indices);
}

/* looks up the entry named "M<n>" (n from byte 8 of the animator's +0xC record) in its skeleton's +0x24 table
 * and passes its index to skl_set_motion, index 0 when there is no such entry */
static inline void background_start_named_motion(CourseObjectSkeleton *anim) {
    Skeleton *skel;
    char key[3];
    u32 index;
    u8 c;

    c = anim->ranges->motion;
    skel = anim->skeleton;
    key[0] = 'M';
    key[1] = c + '0';
    key[2] = 0;
    index = strtable_find(&skel->motions->names, key);
    if (index == 0xFFFFFFFF) {
        index = 0;
    }
    skl_set_motion(skel, 0, index & 0xFFFF);
}

void background_load_skeletons(CourseObject *object, s32 count) {
    s32 skl_size;
    s32 mta_size;
    LoadHandle info;
    char path[0x80];
    s32 i;
    s32 j;
    char *name;
    u32 diff;
    u32 nlen;
    u32 mlen;
    char *model_name;
    u16 **skl;
    MotionArchive **mta;

    av_file_change_dir("motion");
    background_motions = alloc_zeroed_from_heap(__OSCurrHeap, 5 * sizeof(void *), "background.c", 0x8D3);
    background_skeletons = alloc_zeroed_from_heap(__OSCurrHeap, 5 * sizeof(void *), "background.c", 0x8D4);
    for (i = 0; i < count; i++, object++) {
        if ((object->flags & OBJECT_SKINNED) && object->skeleton != NULL) {
            for (j = 0; j < 5; j++) {
                name = background_anim_models[j].name;
                model_name = object->models->lods->name;
                nlen = strlen(name);
                mlen = strlen(model_name);
                diff = mlen - nlen;
                if (((diff == 5 && mathutil_strn_equal(&model_name[mlen - 5], "_SKL0", strlen("_SKL0")) != 0) ||
                        (diff == 4 && mathutil_strn_equal(&model_name[mlen - 4], "_SKL", strlen("_SKL")) != 0)) &&
                    mathutil_strn_equal(name, model_name, nlen) != 0) {
                    skl = (u16 **)background_skeletons;
                    if (skl[j] == NULL) {
                        sprintf(path, "%s.skl", name);
                        if (load_open(path, &info) != 0) {
                            skl_size = load_get_size(&info);
                            skl_size = OSRoundUp32B(skl_size);
                            skl[j] = alloc_from_heap(__OSCurrHeap, skl_size, "background.c", 0x8F5);
                            load_read(&info, skl[j], skl_size, 0);
                            load_close(&info);
                        }
                    }
                    if (skl[j] != NULL) {
                        object->skeleton->kind = j;
                        object->skeleton->skeleton =
                            alloc_from_heap(__OSCurrHeap, *skl[j] * sizeof(SkeletonJoint) + sizeof(Skeleton), "background.c", 0x8FC);
                        skl_init(object->skeleton->skeleton, (SkeletonJoint *)(object->skeleton->skeleton + 1), skl[j]);
                    }
                    mta = background_motions;
                    if (mta[j] == NULL) {
                        sprintf(path, "%s_test.mta", name);
                        if (load_open(path, &info) != 0) {
                            mta_size = load_get_size(&info);
                            mta_size = OSRoundUp32B(mta_size);
                            mta[j] = alloc_from_heap(__OSCurrHeap, mta_size, "background.c", 0x907);
                            load_read(&info, mta[j], mta_size, 0);
                            load_close(&info);
                        }
                    }
                    if (mta[j] != NULL) {
                        skl_set_motion_table(object->skeleton->skeleton, mta[j]);
                        background_start_named_motion(object->skeleton);
                    }
                    break;
                }
            }
        }
    }
    av_file_change_dir("..");
}

void background_free_skeletons(CourseObject *items, s32 count) {
    s32 i;
    MotionArchive **first;
    u16 **second;

    first = background_motions;
    second = (u16 **)background_skeletons;

    for (i = 0; i < 5; i++) {
        if (background_motions != 0 && first != 0 && *first != 0) {
            alloc_free_to_heap(__OSCurrHeap, *first, "background.c", 0x922);
            *first = 0;
        }
        if (background_skeletons != 0 && second != 0 && *second != 0) {
            alloc_free_to_heap(__OSCurrHeap, *second, "background.c", 0x923);
            *second = 0;
        }
        first++;
        second++;
    }

    i = 0;
    while (i < count) {
        if ((items->flags & OBJECT_SKINNED) != 0 &&
            items->skeleton != 0 &&
            items->skeleton->skeleton != 0) {
            alloc_free_to_heap(__OSCurrHeap, items->skeleton->skeleton, "background.c", 0x92b);
            items->skeleton->skeleton = 0;
        }
        i++;
        items++;
    }

    if (background_motions != 0) {
        alloc_free_to_heap(__OSCurrHeap, background_motions, "background.c", 0x92e);
        background_motions = 0;
    }
    if (background_skeletons != 0) {
        alloc_free_to_heap(__OSCurrHeap, background_skeletons, "background.c", 0x92f);
        background_skeletons = 0;
    }
}

s32 background_register_start_model(s32 rule_index, AvModelEntry *model_entry) {
    s32 result;
    if (rule_index == 0) {
        current_background.board_model = model_entry->model;
    } else {
        current_background.grid_model = model_entry->model;
    }
    result = 0;
    if (current_background.board_model == 0 ||
        current_background.grid_model == 0) {
        result = 1;
    }
    return result;
}

void background_find_start_models(int course_id) {
    static BackgroundNameRule board_rules[] = {
        {1, "S_BOARD"},
        {1, "S_GRID"},
        {3, NULL},
    };
    static BackgroundNameRule board2_rules[] = {
        {1, "S_BOARD2"},
        {1, "S_GRID2"},
        {3, NULL},
    };
    BackgroundNameRule *table;

    current_background.board_model = 0;
    current_background.grid_model = 0;
    table = board_rules;
    if (course_id == COURSE_STORY_7) {
        table = board2_rules;
    }
    background_for_each_named_model(table, background_register_start_model);
}

void background_init_start_grid(void) {
    f32 value;
    s32 i;
    s32 count;
    ColiState *result;

    value = 0.0f;
    current_background.start_board_active = 1;
    if (mode_current == MD_STORY) {
        current_background.grid_car_count = car_get_count();
    } else {
        current_background.grid_car_count = 0x1e;
    }

    if (stcoli_data != 0) {
        result = coli_get_state();
        count = stcoli_data->segment_count;
        if (count > 0) {
            count--;
        } else {
            count = 0;
        }
        coli_calc_road_frames(1.0f, count, 0);
        value = result->probes[0].road_flat_width;
    }

    i = 0;
    while (i < (s8)current_background.grid_car_count) {
        car_calc_mtxA_from_grid_slot(i, value);
        mathutil_mtxA_to_mtx(current_background.grid_mtxs[i]);
        i++;
    }
}

void background_draw_start_grid(void) {
    static BackgroundCurveKey keys[5] = {
        {1, 0.0f, 0.0f, 0.0f, 0.0f},
        {1, 3.0f, 0.0f, 0.0f, 0.0f},
        {1, 5.0f, -60.0f, -20.0f, -20.0f},
        {1, 6.0f, -60.0f, 54.54546f, 54.54546f},
        {1, 6.1f, 0.0f, 0.0f, 0.0f},
    };
    /* REVIEW NOTE: these three locals are inferred from the unread initialisers at .rodata 0x4264 (a green, two zero points). */
    GXColor color = {0, 255, 0, 255};
    Vec3 start = {0.0f, 0.0f, 0.0f};
    Vec3 end = {0.0f, 0.0f, 0.0f};
    Vec3 v;
    f32 arr[30];
    s16 angle;
    s32 i;
    f32 x;

    if ((s32)current_background.start_board_active != 0) {
        x = (f32)(current_background.frames_f32[0] / 60.0);
        if (x > keys[4].time) {
            current_background.start_board_active = 0;
        }
        angle = (s16)(bg_curve_eval(x, 5, keys) * ANGLE_PER_DEGREE);
#if VERSION == VERSION_JPN
        /* GFZJ01 has no game_is_rolling_start gate on this trigger. */
        if (3.0 == x && game_get_submode() == SMD_GAME_RACE_START) {
            sound_se_play(SE_START_GRID);
        }
#else
        if (3.0 == x && game_get_submode() == SMD_GAME_RACE_START && game_is_rolling_start() == 0) {
            sound_se_play(SE_START_GRID);
        }
#endif
    } else {
        angle = 0;
    }

    for (i = 0; i < (s8)current_background.grid_car_count; i++) {
        f32 cmp;
        mathutil_mtxA_from_mtxB_mult_right(current_background.grid_mtxs[i]);
        if (current_background.grid_model != 0) {
            mathutil_mtxA_tf_point(&current_background.grid_model->center, &v);
            cmp = current_background.grid_model->radius;
        } else {
            cmp = 0.0f;
            psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
                mathutilData->mtxA[0][3]);
        }
        if (v.z > cmp) {
            arr[i] = 0.0f;
        } else {
            arr[i] = (400.0f + v.z) / 100.0f;
            if (arr[i] <= 0.0f) {
                continue;
            }
            if (arr[i] > 1.0f) {
                arr[i] = 1.0f;
            }
            if (current_background.grid_model != 0) {
                objput_set_alpha(arr[i]);
                objput_set_dst_alpha(1, 0x80);
                objput_draw_model_culled_mtxA(current_background.grid_model);
                objput_set_dst_alpha(0, 0);
            }
        }
    }

    if (current_background.board_model != 0 && (s32)current_background.start_board_active != 0) {
        for (i = 0; i < (s8)current_background.grid_car_count; i++) {
            if (arr[i] <= 0.0f) {
                continue;
            }
            mathutil_mtxA_from_mtxB_mult_right(current_background.grid_mtxs[i]);
            mathutil_mtxA_translate_xyz(0.0f, 0.05f, 2.75f);
            mathutil_mtxA_rotate_x(angle);
            objput_set_alpha(arr[i]);
            objput_draw_model_culled_mtxA(current_background.board_model);
        }
    }
}
