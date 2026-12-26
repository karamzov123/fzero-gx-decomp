/* Hair, scarves and other hanging parts of the characters: one set of init, update and draw functions for each. */
#include "game/character_joint.h"
#include "game/float_constants.h"
#include "game/inline_math.h"
#include "dol/av.h"
#include "dol/mathutil_quat.h"
#include "game/mtx34.h"
#include "game/main_rel/model_vertex.h"
#include "game/main_rel/ax_course_record.h"
#include "game/quat.h"
#include "rel/main_rel/spline_c_api.h"
#include "rel/main_rel/accessory_b_api.h"
#include "types.h"
#include "game/mode.h"
#include "game/light.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/frustum.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/part_display.h"
#include "version.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/cloth.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/archive.h"
#include "dolphin/types.h"
#include "game/vec3.h"
#include "psvec.h"
#include "mathutil.h"
#include "font.h"
#include "game/rand.h"
#include "game/accessory.h"
#include "dol/av_model_archive.h"
#include "rel/main_rel/driver_api.h"
#include "game/chara_id.h"

extern f32 mathutil_sin(s32);
#include "game/game_main.h"
extern void mathutil_mtxA_rotate_x(s32);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_y(s16);
#else
extern void mathutil_mtxA_rotate_y(s32);
#endif
extern void mathutil_mtxA_rotate_z(s32);

void accessory_reset_nodes(Accessory *context);
void accessory_calc_normals(Accessory *context, u32 stride);
void accessory_init_nodes(Accessory *obj);
Accessory *accessory_find_free(void);
void accessory_free(Accessory *acc);
void accessory_push_nodes_from_sphere(Accessory *self, s32 idx, f32 radius, f32 cx, f32 cy, f32 cz);
void accessory_push_whole_from_sphere(Accessory *object, s32 joint_index, f32 margin, f32 x, f32 y, f32 z);
void accessory_rotate_from_sphere(Accessory *acc, s32 sphere_joint, s32 pivot_joint, f32 radius, f32 center_x, f32 center_y, f32 center_z);
void accessory_write_vertices(Accessory *self);
void accessory_init_gordon_eri_o(Accessory *acc);
void accessory_update_gordon_eri_o(Accessory *acc);
void accessory_init_gordon_eri_u(Accessory *self);
void accessory_update_gordon_eri_u(Accessory *self);
void accessory_init_eri_o(Accessory *acc);
void accessory_update_eri_o(Accessory *acc);
void accessory_init_eri_u(Accessory *obj);
void accessory_update_eri_u(Accessory *self);
void accessory_init_falcon_james_accessory(Accessory *accessory);
void accessory_update_falcon_james_accessory(Accessory *acc);
void accessory_init_falcon_front_o(Accessory *obj);
void accessory_update_falcon_front_o(Accessory *acc);
void accessory_init_falcon_front_u(Accessory *acc);
void accessory_update_falcon_front_u(Accessory *self);
void accessory_init_james_hair(Accessory *list);
void accessory_update_james_hair(Accessory *acc);
void accessory_init_james_jacket(Accessory *acc);
void accessory_update_james_jacket(Accessory *acc);
void accessory_init_arrow_mant(Accessory *rope);
void accessory_update_arrow_mant(Accessory *acc);
void accessory_init_shadow_mant(Accessory *obj);
void accessory_update_shadow_mant(Accessory *acc);
void accessory_init_boss_mant(Accessory *obj);
void accessory_update_boss_mant(Accessory *acc);
void accessory_init_boss_eri(Accessory *obj);
void accessory_update_boss_eri(Accessory *acc);
void accessory_init_guster_jacket_o(Accessory *rope);
void accessory_update_guster_jacket_o(Accessory *acc);
void accessory_init_scarf_belt(Accessory *obj);
void accessory_update_scarf_belt(Accessory *acc);
void accessory_init_earring(Accessory *obj);
void accessory_update_earring(Accessory *acc);
void accessory_init_jody_hair(Accessory *obj);
void accessory_update_jody_hair(Accessory *acc);
void accessory_init_jody_hair_b(Accessory *obj);
void accessory_update_jody_hair_b(Accessory *acc);
void accessory_init_jack_hair(Accessory *obj);
void accessory_update_jack_hair(Accessory *rope);
void accessory_init_plisia_hair(Accessory *rope);
void accessory_update_plisia_hair(Accessory *rope);
void accessory_init_hige(Accessory *obj);
void accessory_update_hige(Accessory *rope);
void accessory_init_koshi(Accessory *rope);
void accessory_update_koshi(Accessory *acc);
void accessory_init_baba_jacket(Accessory *obj);
void accessory_update_baba_jacket(Accessory *acc);
void accessory_init_neelsen_momo(Accessory *obj);
void accessory_update_neelsen_momo(Accessory *acc);
void accessory_init_momo_sune(Accessory *obj);
void accessory_update_momo_sune(Accessory *acc);
void accessory_init_mrs_hair(Accessory *set);
void accessory_update_mrs_hair(Accessory *acc);
void accessory_init_neelsen_camera(Accessory *obj);
void accessory_update_neelsen_camera(Accessory *acc);
void accessory_init_don_mant(Accessory *obj);
void accessory_update_don_mant(Accessory *acc);
void accessory_init_sherlok_mant_u(Accessory *rope);
void accessory_update_sherlok_mant_u(Accessory *acc);
void accessory_init_sherlok_mant_o(Accessory *obj);
void accessory_update_sherlok_mant_o(Accessory *self);
void accessory_init_spade_mant(Accessory *rope);
void accessory_update_spade_mant(Accessory *acc);
void accessory_init_daigoroh_jacket(Accessory *obj);
void accessory_update_daigoroh_jacket(Accessory *acc);
void accessory_init_lily_jacket(Accessory *obj);
void accessory_update_lily_jacket(Accessory *acc);
void accessory_init_lily_eri(Accessory *data);
void accessory_update_lily_eri(Accessory *acc);
void accessory_init_digiboy_momo(Accessory *obj);
void accessory_update_digiboy_momo(Accessory *acc);
void accessory_init_jacket(Accessory *obj);
void accessory_update_jacket(Accessory *acc);
void accessory_init_kataate(Accessory *obj);
void accessory_update_kataate(Accessory *self);
void accessory_get_random_vec(Vec3 *out);
void accessory_swap(AccessoryNode *acc, AccessoryNode *b, int type);
f32 accessory_calc_node_dist_sq(const AccessoryNode *a, const AccessoryNode *b);
f32 accessory_calc_dist_to_line(Vec3 *a, Vec3 *b, Vec3 *c);
f32 accessory_pow_int(s32 exponent, f32 value);
void ax_get_random_parts_and_car(
    u8 *body0, u8 *body1, u8 *body2, u8 *cockpit0, u8 *cockpit1, u8 *cockpit2, u8 *booster0, u8 *booster1, u8 *booster2, u8 *car);
u8 ax_get_course_index(u8 value);
u8 ax_get_car_number(u8 value);

/* TU A (retail accessory.c 107900..128DD8): .data 3F510..405C0 and .bss 86ED0..8975C. The string literals used by the
   functions (4050C "_vtx" .. 405B8 "WIN_3RD", "accessory.c" at 40530) follow these objects in first-use order. */
typedef struct {
    Vec3 pos;
    Vec3 dir;
    u8 ambient[4];
    u8 color[4];
    f32 kind;
    f32 distance;
    f32 brightness;
    f32 spot_fn;
    f32 cutoff;
} AccessoryLight;

typedef void (*AccessoryFunc)(Accessory *accessory);

/* .data 3F510 / 3F544: the two light records passed to CalcSingleLight */
static AccessoryLight accessory_mant_light = {
    {0.0f, 0.0f, 0.0f}, {2.0f, -1.0f, -1.5f}, {0x87, 0x87, 0x87, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0.0f, 0.0f, 0.95f,
    0.0f, 90.0f
};
static AccessoryLight accessory_spade_mant_light = {
    {0.0f, 0.0f, 0.0f}, {2.0f, -1.0f, 1.5f}, {0x87, 0x87, 0x87, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0.0f, 0.0f, 0.95f,
    0.0f, 90.0f
};

/* .data 3FCAC: model part names (the strings 3F578..3FC98 are the literals of this initializer) */
static char *accessory_vtx_names[98] = {
    "GORDON_MOMO_R_vtx",
    "GORDON_MOMO_L_vtx",
    "GORDON_ERI_O_vtx",
    "GORDON_ERI_U_vtx",
    "FALCON_ERI_O_vtx",
    "FALCON_ERI_U_vtx",
    "FALCON_FRONT_O_vtx",
    "FALCON_FRONT_U_vtx",
    "FALCON_ACCESSORY_vtx",
    "FALCON_KATAATE_vtx",
    "JAMES_HAIR_A_vtx",
    "JAMES_HAIR_B_vtx",
    "JAMES_HAIR_C_vtx",
    "JAMES_JACKET_vtx",
    "JAMES_ACCESSORY_vtx",
    "ARROW_MANT_vtx",
    "SHADOW_MANT_vtx",
    "BOSS_MANT_vtx",
    "BOSS_ERI_vtx",
    "GUSTER_JACKET_O_vtx",
    "GUSTER_ERI_O_vtx",
    "GUSTER_ERI_U_vtx",
    "STEWART_SCARF_vtx",
    "GOMA_SCARF_vtx",
    "GOMA_KOSHI_R_vtx",
    "GOMA_KOSHI_L_vtx",
    "SHIO_SCARF_vtx",
    "SHIO_KOSI_R_vtx",
    "SHIO_KOSI_L_vtx",
    "BLOOD_SCARF_vtx",
    "BLOOD_ERI_O_vtx",
    "BLOOD_ERI_U_vtx",
    "BLOOD_KATAATE_2_vtx",
    "JODY_HAIR_A_U_vtx",
    "JODY_HAIR_A_B_vtx",
    "JODY_HAIR_B_U_vtx",
    "JODY_HAIR_B_B_vtx",
    "JODY_HAIR_C_U_vtx",
    "JODY_HAIR_C_B_vtx",
    "JODY_HAIR_D_U_vtx",
    "JODY_HAIR_D_B_vtx",
    "JODY_HAIR_E_U_vtx",
    "JODY_HAIR_E_B_vtx",
    "JODY_HAIR_F_U_vtx",
    "JODY_HAIR_F_B_vtx",
    "JODY_HAIR_G_vtx",
    "JODY_HAIR_H_vtx",
    "JODY_HAIR_I_vtx",
    "JODY_KATAATE_R_vtx",
    "JODY_KATAATE_L_vtx",
    "KATE_EARRING_R_vtx",
    "KATE_EARRING_L_vtx",
    "JACK_HAIR_A_L_vtx",
    "JACK_HAIR_A_R_vtx",
    "JACK_HAIR_B_L_vtx",
    "JACK_HAIR_B_R_vtx",
    "JACK_HAIR_C_L_vtx",
    "JACK_HAIR_C_R_vtx",
    "JACK__HAIR_MID_vtx",
    "EAD_HIGE_R_vtx",
    "EAD_HIGE_L_vtx",
    "NEELSEN_ERI_O_vtx",
    "NEELSEN_ERI_U_vtx",
    "NEELSEN_MOMO_R_vtx",
    "NEELSEN_MOMO_L_vtx",
    "NEELSEN_CAMERA_vtx",
    "NEELSEN_JACKET_vtx",
    "GOROH_ERI_O_vtx",
    "GOROH_ERI_U_vtx",
    "GOROH_BELT_R_vtx",
    "GOROH_BELT_L_vtx",
    "GOROH_JACKET_vtx",
    "BABA_JACKET_vtx",
    "MRS_HAIR_R_vtx",
    "MRS_HAIR_MID_vtx",
    "MRS_HAIR_L_vtx",
    "DON_MANT_vtx",
    "SHERLOK_MANT_U_vtx",
    "SHERLOK_MANT_O_vtx",
    "SPADE_MANT_vtx",
    "DAI_SCARF_vtx",
    "SAN_SCARF_vtx",
    "GEN_SCARF_vtx",
    "PRISIA_SCARF_vtx",
    "PLISIA_MOMO_R_vtx",
    "PLISIA_MOMO_L_vtx",
    "PLISIA_HAIR_R_vtx",
    "PLISIA_HAIR_L_vtx",
    "DAIGOROH_JACKET_vtx",
    "DAIGOROH_BELT_R_vtx",
    "DAIGOROH_BELT_L_vtx",
    "DIGIBOY_MOMO_R_vtx",
    "DIGIBOY_MOMO_L_vtx",
    "LILY_JACKET_vtx",
    "LILY_ERI_vtx",
    "PJ_SUNE_R_vtx",
    "PJ_SUNE_L_vtx",
    "ROGER_JACKET_vtx",
};

/* .data 3FE34: pilot number of each kind of accessory */
static u32 accessory_chara_ids[98] = {
    15, 15, 15, 15, 6, 6, 6, 6, 6, 6, 9, 9, 9, 9, 9, 19,
    29, 30, 30, 16, 16, 16, 2, 41, 41, 41, 21, 21, 21, 24, 24, 24,
    24, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 11, 11, 13, 13, 13, 13, 13, 13, 13, 8, 8, 22, 22, 22,
    22, 22, 22, 4, 4, 4, 4, 4, 3, 20, 20, 20, 31, 40, 40, 34,
    33, 42, 43, 36, 36, 36, 36, 36, 35, 35, 35, 32, 32, 37, 37, 38,
    38, 27,
};

/* .data 3FFBC: per part bone index (records of 0x18C bytes) */
static u32 accessory_joint_ids[98] = {
    BODY_JOINT_C_MOMO_R, BODY_JOINT_C_MOMO_L, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE,
    BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_KOSI, BODY_JOINT_K_WAKI_R,
    BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_C_MUNE, BODY_JOINT_C_KOSI,
    BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE,
    BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_KOSI,
    BODY_JOINT_C_KOSI, BODY_JOINT_C_MUNE, BODY_JOINT_C_KOSI, BODY_JOINT_C_KOSI, BODY_JOINT_C_MUNE,
    BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_K_WAKI_R, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO,
    BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO,
    BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO,
    BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_WAKI_R, BODY_JOINT_K_WAKI_L,
    BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO,
    BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO,
    BODY_JOINT_K_KAO, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MOMO_R, BODY_JOINT_C_MOMO_L,
    BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_KOSI,
    BODY_JOINT_C_KOSI, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO,
    BODY_JOINT_K_KAO, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_KOSI,
    BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE, BODY_JOINT_C_MOMO_R,
    BODY_JOINT_C_MOMO_L, BODY_JOINT_K_KAO, BODY_JOINT_K_KAO, BODY_JOINT_C_MUNE, BODY_JOINT_C_KOSI,
    BODY_JOINT_C_KOSI, BODY_JOINT_C_MOMO_R, BODY_JOINT_C_MOMO_L, BODY_JOINT_C_MUNE, BODY_JOINT_C_MUNE,
    BODY_JOINT_SUNE_R, BODY_JOINT_SUNE_L, BODY_JOINT_C_MUNE,
};

/* .data 40144: update order of each kind */
static u8 accessory_update_order[98] = {
    0, 1, 2, 3, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 0,
    0, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0, 1, 2, 0, 1, 2,
    3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 0, 1, 0, 1, 2, 3, 4, 5, 6, 0, 1, 0, 1, 2,
    3, 4, 5, 0, 1, 2, 3, 4, 0, 0, 1, 2, 0, 0, 1, 0,
    0, 0, 0, 0, 1, 2, 3, 4, 2, 3, 4, 0, 1, 0, 1, 0,
    1, 0,
};

/* .data 401A8: init function of each kind */
static AccessoryFunc accessory_init_funcs[98] = {
    accessory_init_momo_sune, accessory_init_momo_sune, accessory_init_gordon_eri_o, accessory_init_gordon_eri_u,
    accessory_init_eri_o, accessory_init_eri_u, accessory_init_falcon_front_o, accessory_init_falcon_front_u,
    accessory_init_falcon_james_accessory, accessory_init_kataate, accessory_init_james_hair, accessory_init_james_hair,
    accessory_init_james_hair, accessory_init_james_jacket, accessory_init_falcon_james_accessory, accessory_init_arrow_mant,
    accessory_init_shadow_mant, accessory_init_boss_mant, accessory_init_boss_eri, accessory_init_guster_jacket_o,
    accessory_init_eri_o, accessory_init_eri_u, accessory_init_scarf_belt, accessory_init_scarf_belt,
    accessory_init_koshi, accessory_init_koshi, accessory_init_scarf_belt, accessory_init_koshi,
    accessory_init_koshi, accessory_init_scarf_belt, accessory_init_eri_o, accessory_init_eri_u,
    accessory_init_kataate, accessory_init_jody_hair, accessory_init_jody_hair_b, accessory_init_jody_hair,
    accessory_init_jody_hair_b, accessory_init_jody_hair, accessory_init_jody_hair_b, accessory_init_jody_hair,
    accessory_init_jody_hair_b, accessory_init_jody_hair, accessory_init_jody_hair_b, accessory_init_jody_hair,
    accessory_init_jody_hair_b, accessory_init_jody_hair, accessory_init_jody_hair, accessory_init_jody_hair,
    accessory_init_kataate, accessory_init_kataate, accessory_init_earring, accessory_init_earring,
    accessory_init_jack_hair, accessory_init_jack_hair, accessory_init_jack_hair, accessory_init_jack_hair,
    accessory_init_jack_hair, accessory_init_jack_hair, accessory_init_jack_hair, accessory_init_hige,
    accessory_init_hige, accessory_init_eri_o, accessory_init_eri_u, accessory_init_neelsen_momo,
    accessory_init_neelsen_momo, accessory_init_neelsen_camera, accessory_init_jacket, accessory_init_eri_o,
    accessory_init_eri_u, accessory_init_scarf_belt, accessory_init_scarf_belt, accessory_init_jacket,
    accessory_init_baba_jacket, accessory_init_mrs_hair, accessory_init_mrs_hair, accessory_init_mrs_hair,
    accessory_init_don_mant, accessory_init_sherlok_mant_u, accessory_init_sherlok_mant_o, accessory_init_spade_mant,
    accessory_init_scarf_belt, accessory_init_scarf_belt, accessory_init_scarf_belt, accessory_init_scarf_belt,
    accessory_init_momo_sune, accessory_init_momo_sune, accessory_init_plisia_hair, accessory_init_plisia_hair,
    accessory_init_daigoroh_jacket, accessory_init_scarf_belt, accessory_init_scarf_belt, accessory_init_digiboy_momo,
    accessory_init_digiboy_momo, accessory_init_lily_jacket, accessory_init_lily_eri, accessory_init_momo_sune,
    accessory_init_momo_sune, accessory_init_jacket,
};

/* .data 40330: update function of each kind */
static AccessoryFunc accessory_update_funcs[98] = {
    accessory_update_momo_sune, accessory_update_momo_sune, accessory_update_gordon_eri_o, accessory_update_gordon_eri_u,
    accessory_update_eri_o, accessory_update_eri_u, accessory_update_falcon_front_o, accessory_update_falcon_front_u,
    accessory_update_falcon_james_accessory, accessory_update_kataate, accessory_update_james_hair, accessory_update_james_hair,
    accessory_update_james_hair, accessory_update_james_jacket, accessory_update_falcon_james_accessory, accessory_update_arrow_mant,
    accessory_update_shadow_mant, accessory_update_boss_mant, accessory_update_boss_eri, accessory_update_guster_jacket_o,
    accessory_update_eri_o, accessory_update_eri_u, accessory_update_scarf_belt, accessory_update_scarf_belt,
    accessory_update_koshi, accessory_update_koshi, accessory_update_scarf_belt, accessory_update_koshi,
    accessory_update_koshi, accessory_update_scarf_belt, accessory_update_eri_o, accessory_update_eri_u,
    accessory_update_kataate, accessory_update_jody_hair, accessory_update_jody_hair_b, accessory_update_jody_hair,
    accessory_update_jody_hair_b, accessory_update_jody_hair, accessory_update_jody_hair_b, accessory_update_jody_hair,
    accessory_update_jody_hair_b, accessory_update_jody_hair, accessory_update_jody_hair_b, accessory_update_jody_hair,
    accessory_update_jody_hair_b, accessory_update_jody_hair, accessory_update_jody_hair, accessory_update_jody_hair,
    accessory_update_kataate, accessory_update_kataate, accessory_update_earring, accessory_update_earring,
    accessory_update_jack_hair, accessory_update_jack_hair, accessory_update_jack_hair, accessory_update_jack_hair,
    accessory_update_jack_hair, accessory_update_jack_hair, accessory_update_jack_hair, accessory_update_hige,
    accessory_update_hige, accessory_update_eri_o, accessory_update_eri_u, accessory_update_neelsen_momo,
    accessory_update_neelsen_momo, accessory_update_neelsen_camera, accessory_update_jacket, accessory_update_eri_o,
    accessory_update_eri_u, accessory_update_scarf_belt, accessory_update_scarf_belt, accessory_update_jacket,
    accessory_update_baba_jacket, accessory_update_mrs_hair, accessory_update_mrs_hair, accessory_update_mrs_hair,
    accessory_update_don_mant, accessory_update_sherlok_mant_u, accessory_update_sherlok_mant_o, accessory_update_spade_mant,
    accessory_update_scarf_belt, accessory_update_scarf_belt, accessory_update_scarf_belt, accessory_update_scarf_belt,
    accessory_update_momo_sune, accessory_update_momo_sune, accessory_update_plisia_hair, accessory_update_plisia_hair,
    accessory_update_daigoroh_jacket, accessory_update_scarf_belt, accessory_update_scarf_belt, accessory_update_digiboy_momo,
    accessory_update_digiboy_momo, accessory_update_lily_jacket, accessory_update_lily_eri, accessory_update_momo_sune,
    accessory_update_momo_sune, accessory_update_jacket,
};

static u32 accessory_kind_num = 98;

/* .data 404BC: part names with an extra vertex set (literals shared with accessory_vtx_names) */
static char *accessory_lod2_vtx_names[19] = {
    "GUSTER_JACKET_O_vtx",
    "GOMA_SCARF_vtx",
    "SHIO_SCARF_vtx",
    "SHADOW_MANT_vtx",
    "DAI_SCARF_vtx",
    "SAN_SCARF_vtx",
    "GEN_SCARF_vtx",
    "SPADE_MANT_vtx",
    "BOSS_MANT_vtx",
    "GOROH_BELT_R_vtx",
    "GOROH_BELT_L_vtx",
    "BLOOD_SCARF_vtx",
    "SHERLOK_MANT_U_vtx",
    "SHERLOK_MANT_O_vtx",
    "DAIGOROH_BELT_R_vtx",
    "DAIGOROH_BELT_L_vtx",
    "PRISIA_SCARF_vtx",
    "STEWART_SCARF_vtx",
    "ARROW_MANT_vtx",
};

static u32 accessory_lod2_vtx_name_num = 19;

static Accessory accessory_slots[70];
static Vec3 accessory_random_vec;
static u32 accessory_is_settling;
static Vec3 accessory_saved_node_pos[256];
static Vec3 accessory_jody_hair_center;

void accessory_init(void) {
    mem_util_set(&accessory_slots, 0, sizeof(accessory_slots));
}

void accessory_create_for_rob(Rob *rob) {
    u32 j;
    Rob *obj = rob;
    u32 i;
    u32 k;
    s32 listed;
    s32 missing;
    u32 m;
    AvModelArchive *list;
    AvModel *vtx;
    AvModelEntry *model_entry;
    AvModel *nrm_model;
    AvModelEntry *entry;
    RaceSelect *state;
    s32 skip;
    u32 *p;
    u32 n;
    Accessory *acc;
    char buf[256];

    if (!obj) return;
    if (obj->lod != 0 && (u32)(obj->lod - 1) > 1) return;
    list = obj->models[obj->lod];
    if (!list) return;
    {
        u32 count = accessory_kind_num;
        p = accessory_chara_ids;
        skip = 1;
        for (n = 0; n < count; p++, n++) {
            if (obj->character == (s32)*p) {
                skip = 0;
                break;
            }
        }
    }
    if (skip) return;
    state = &race_select;
    entry = list->entries;
    for (i = 0; i < list->count; i++, entry++) {
        if (!entry) continue;
        if (!strstr(entry->name, "_vtx")) continue;
        if (strcmp(entry->name, "DAI_SCARF_vtx") == 0 && mode_current == MD_SEL && state->player_num == 4) continue;
        if (strcmp(entry->name, "SAN_SCARF_vtx") == 0 && mode_current == MD_SEL && state->player_num == 4) continue;
        if (strcmp(entry->name, "GEN_SCARF_vtx") == 0 && mode_current == MD_SEL && state->player_num == 4) continue;
        if (obj->lod == 2) {
            listed = 0;
            for (k = 0; k < accessory_lod2_vtx_name_num; k++) {
                if (strcmp(entry->name, accessory_lod2_vtx_names[k]) == 0) listed = 1;
            }
        } else listed = 1;
        if (!listed) continue;
        missing = 1;
        for (j = 0; j < accessory_kind_num; j++) {
            if (obj->character == (s32)accessory_chara_ids[j] && strcmp(entry->name, accessory_vtx_names[j]) == 0) {
                missing = 0;
                break;
            }
        }
        if (missing) continue;
        vtx = entry->model;
        if (!vtx) continue;
        nrm_model = 0;
        sprintf(buf, "N_%s", accessory_vtx_names[j]);
        model_entry = list->entries;
        for (m = 0; m < list->count; m++, model_entry++) {
            if (obj->character == (s32)accessory_chara_ids[j] && strcmp(model_entry->name, buf) == 0) {
                nrm_model = model_entry->model;
                break;
            }
        }
        acc = accessory_find_free();
        if (acc) {
            acc->part = j;
            acc->owner = obj;
            acc->model = vtx;
            acc->flags = ACCESSORY_RESTART;
            acc->normal_model = nrm_model;
            acc->lod = obj->lod;
        }
#ifndef __MWERKS__
        if (!acc) {
            continue; /* the original uses the accessory even when the pool is full */
        }
#endif
        accessory_init_funcs[acc->part](acc);
    }
    {
        static const Vec3 zero = {0.0f, 0.0f, 0.0f};
        accessory_random_vec = zero;
    }
}

void accessory_destroy_for_rob(Rob *rob) {
    if (rob != 0) {
        accessory_free_for_rob(rob);
    }
}

static const Vec3 accessory_zero_vec = {0.0f, 0.0f, 0.0f};

void accessory_update_for_rob(Rob *owner) {

    u32 j;
    u32 i;
    u32 k;
    Accessory *acc;
    SkeletonJoint *model;
    Skeleton *range;
    Vec3 b;
    Vec3 a;
    f32 distance;

    if (owner == NULL) {
        return;
    }
    if (owner->lod != owner->prev_lod) {
        owner->prev_lod = owner->lod;
        if (owner != NULL) {
            accessory_free_for_rob(owner);
        }
        accessory_create_for_rob(owner);
        return;
    }
    for (i = 0; i < 64; i++) {
        for (j = 0, acc = accessory_slots; j < 70; j++, acc++) {
            if (acc->owner == NULL || acc->owner != owner ||
                i != accessory_update_order[acc->part]) {
                continue;
            }
            model = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            accessory_is_settling = 0;
            range = owner->slots[ROB_BODY].skeleton;
            if (PPC_FABS(range->motion.frame - range->motion.speed) <= FLT_EPSILON) {
                a = accessory_zero_vec;
                b = a;
                mathutil_mtxA_from_mtx(model->mtx);
                mathutil_mtxA_tf_point(&b, &b);
                mathutil_mtxA_from_mtx(acc->joint_mtx);
                mathutil_mtxA_tf_point(&a, &a);
                b.x -= a.x;
                b.y -= a.y;
                b.z -= a.z;
                distance = mathutil_sum_of_sq_3(b.x, b.y, b.z);
                accessory_is_settling = 1;
                if (distance > 0.01f) {
                    accessory_reset_nodes(acc);
                    for (k = 0; k < 60; k++) {
                        accessory_update_funcs[acc->part](acc);
                    }
                }
                accessory_is_settling = 0;
            }
            accessory_update_funcs[acc->part](acc);
            mathutil_mtx_copy(model->mtx, acc->joint_mtx);
            break;
        }
    }
}

// Put every node back at its rest position on the joint.

void accessory_reset_nodes(Accessory *context) {
    u32 i;
    AccessoryNode *entries;
    SkeletonJoint *background;
    SkeletonJoint *joint;
    u32 *joint_ids;

    i = 0;
    entries = context->nodes;
    joint_ids = &accessory_joint_ids[0];
    background = context->owner->slots[ROB_BODY].skeleton->joints;
    joint = &background[joint_ids[context->part]];
    for (; i < context->node_count; i++, entries++) {
        mathutil_mtxA_from_mtx(joint->mtx);
        mathutil_mtxA_tf_point(&entries->rest, &entries->pos);
    }
}

void accessory_draw_for_rob(Rob *acc) {
    accessory_draw_for_rob_common(acc, 0);
}

void accessory_draw_clip_for_rob(Rob *acc) {
    accessory_draw_for_rob_common(acc, 1);
}

// offsets and widths are facts, names are not. Regenerate rather than hand-edit padding.

// one layout for every TU header that declares this symbol (librarian, typedefs.json)

// typedefs.json decl override

void accessory_draw_for_rob_common(Rob *rob, int flag) {
    u32 i;
    Accessory *acc;
    SkeletonJoint *joint;
    s32 r;
    u32 *ids;
    char **names;
    char **names2;
    Skeleton *model;
    if (rob == NULL) return;
    acc = accessory_slots;
    for (i = 0; i < 70; i++, acc++) {
        if (acc == NULL || acc->owner != rob) continue;
        ids = accessory_joint_ids;
        model = rob->slots[ROB_BODY].skeleton;
        joint = &model->joints[ids[acc->part]];
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_translate(&rob->pos);
        mathutil_mtxA_rotate_z(rob->rot_z);
        mathutil_mtxA_rotate_y(rob->rot_y);
        mathutil_mtxA_rotate_x(rob->rot_x);
        mathutil_mtxA_scale_uniform(rob->scale);
        mathutil_mtxA_mult_right(joint->mtx);
        r = test_sphere_in_frustum(&acc->model->center, acc->model->radius) ? 1 : 0;
        if (flag != 0 && r == 0) continue;
        if (acc->model == NULL) continue;
        if (mode_current != MD_TEST) {
            names = accessory_vtx_names;
            if (strstr(names[acc->part], "SPADE_MANT") != NULL) {
                CalcSingleLight(&accessory_spade_mant_light);
            } else {
                names2 = accessory_vtx_names;
                if (strstr(names2[acc->part], "_MANT") != NULL) {
                    CalcSingleLight(&accessory_mant_light);
                }
            }
        }
        gxutil_load_pos_nrm_mtxA();
        objput_draw_model_immediate(acc->model);
        if (mode_current != MD_TEST) {
            names = accessory_vtx_names;
            if (strstr(names[acc->part], "_MANT") != NULL) {
                CalcSingleLight(&light_menu_def);
            }
        }
    }
}

// Compute a face normal for every (alternating) strip entry and copy it to its vertices.

void accessory_calc_normals(Accessory *context, u32 stride) {
    u32 i;
    ModelVertex *vertices;
    AccessoryNode *node;
    u32 odd;
    u32 j;
    Vec3 a;
    Vec3 b;
    Vec3 n;

// Unit normal of the triangle (center, p0, p1).
#define FACE_NORMAL(p0, p1, center)                                 \
    psvec_sub(p0, center, &a);                                      \
    psvec_sub(p1, center, &b);                                      \
    mathutil_vec_normalize_len(&a);                                               \
    mathutil_vec_normalize_len(&b);                                               \
    mathutil_vec_cross_prod(&a, &b, &n)

    if (context != NULL && context->model != NULL) {
        vertices = av_disp_get_effective_vertices(context->model);
        node = context->nodes;
        odd = (game_frame_count & 1) ^ 1;
        for (i = 0; i < context->node_count; i++, node++) {
            if (odd && (i & 1)) {
                continue;
            }
            if (!odd && !(i & 1)) {
                continue;
            }
            if (i > context->node_count - 1 - stride) {
                if (i + 1 == stride) {
                    FACE_NORMAL(&node[-1].pos, &(node - stride)->pos, &node->pos);
                } else {
                    FACE_NORMAL(&(node - stride)->pos, &node[1].pos, &node->pos);
                }
            } else {
                if (i + 1 == stride) {
                    FACE_NORMAL(&node[stride].pos, &node[-1].pos, &node->pos);
                } else {
                    FACE_NORMAL(&node[1].pos, &node[stride].pos, &node->pos);
                }
            }
            for (j = 0; j < node->vertex_count; j++) {
                vertices[node->vertices[j]].normal = n;
            }
        }
    }
#undef FACE_NORMAL
}

/* model vertex, 0x40 bytes */

void accessory_init_nodes(Accessory *acc) {
    AvModel *model = acc->model;
    u32 *count;
    ModelVertex *verts;
    u32 i;

    if (model == NULL) {
        return;
    }

    if (acc->model != NULL && acc->normal_model != NULL) {
        ModelVertex *dst = av_disp_get_effective_vertices(acc->model);
        u32 *dstCount = av_disp_get_effective_header(acc->model);
        ModelVertex *src = av_disp_get_effective_vertices(acc->normal_model);
        u32 *srcCount = av_disp_get_effective_header(acc->normal_model);
        u32 j;

        ModelVertex *d;
        ModelVertex *s = src;
        for (i = 0; i < *srcCount; i++, s++) {
            if (s->flags & 1) {
                d = dst;
                for (j = 0; j < *dstCount; j++, d++) {
                    if (vec3_distance_sq(&s->pos, &d->pos) < 1e-7) {
                        d->normal = s->normal;
                    }
                }
            }
        }
    }

    acc->node_count = 0;
    acc->link_count = 0;
    if (acc->nodes != NULL) {
        alloc_free_to_heap(__OSCurrHeap, acc->nodes, "accessory.c", 988);
        acc->nodes = NULL;
    }
    if (acc->links != NULL) {
        alloc_free_to_heap(__OSCurrHeap, acc->links, "accessory.c", 989);
        acc->links = NULL;
    }
    if (acc->rest_vertices != NULL) {
        alloc_free_to_heap(__OSCurrHeap, acc->rest_vertices, "accessory.c", 991);
        acc->rest_vertices = NULL;
    }

    count = av_disp_get_effective_header(model);
    verts = av_disp_get_effective_vertices(model);
    acc->nodes = alloc_zeroed_from_heap(__OSCurrHeap, (*count * sizeof(AccessoryNode)), "accessory.c", 998);
    acc->rest_vertices = alloc_zeroed_from_heap(__OSCurrHeap, (*count * sizeof(Vec3)), "accessory.c", 999);
    for (i = 0; i < *count; i++) {
        acc->rest_vertices[i] = verts->pos;
        verts++;
    }

    verts = av_disp_get_effective_vertices(model);
    acc->node_count = 0;
    for (i = 0; i < *count; i++, verts++) {
        AccessoryNode *groups = acc->nodes;
        u32 k;
        u32 found = -1;
        u32 n = acc->node_count;
        AccessoryNode *node = groups;

        for (k = 0; k < n; k++, node++) {
            if (vec3_distance_sq(&node->pos, &verts->pos) < 1e-7) {
                found = k;
                break;
            }
        }

        if (found != -1) {
            node = &groups[found];
            node->vertices[node->vertex_count] = i;
            acc->nodes[found].vertex_count++;
        } else {
            node = &groups[acc->node_count];
            node->rest = verts->pos;
            node->prev = node->rest;
            node->pos = node->prev;
            { Vec3 zero = {0, 0, 0}; node->vel = zero; }
            node->flags = verts->flags;
            mem_util_set(node->vertices, 0xFF, sizeof(node->vertices));
            node->vertex_count = 1;
            node->vertices[0] = i;
            node->kind = 0;
            acc->node_count++;
        }
    }
}
Accessory *accessory_find_free(void) {
    u32 i;

    for (i = 0; i < 0x46; i++) {
        if (accessory_slots[i].owner == NULL) {
            return &accessory_slots[i];
        }
    }
    return 0;
}

void accessory_free_for_rob(Rob *rob) {
    u32 i;

    for (i = 0; i < 0x46; i++) {
        Accessory *acc = accessory_slots + i;
        if (acc->owner == rob) {
            accessory_free(acc);
        }
    }
}

void accessory_free(Accessory *acc) {
    AvModel *model;
    u32 *vertex_count;
    ModelVertex *vertices;
    s32 i;
    Vec3 *positions;
    AccessoryNode *nodes;
    AccessoryLink *links;
    AccessoryNode *nodes2;
    if (acc != NULL) {
        model = acc->model;
        if (model != NULL) {
            vertex_count = av_disp_get_effective_header(model);
            vertices = av_disp_get_effective_vertices(model);
            for (i = 0; i < *vertex_count; i++) {
                vertices[i].pos = acc->rest_vertices[i];
            }
        }
    }
    positions = acc->rest_vertices;
    if (positions != NULL) {
        alloc_free_to_heap(__OSCurrHeap, positions, "accessory.c", 1154);
        acc->rest_vertices = NULL;
    }
    nodes = acc->nodes;
    if (nodes != NULL) {
        alloc_free_to_heap(__OSCurrHeap, nodes, "accessory.c", 1157);
        acc->nodes = NULL;
    }
    links = acc->links;
    if (links != NULL) {
        alloc_free_to_heap(__OSCurrHeap, links, "accessory.c", 1158);
        acc->links = NULL;
    }
    nodes2 = acc->spine;
    if (nodes2 != NULL) {
        alloc_free_to_heap(__OSCurrHeap, nodes2, "accessory.c", 1159);
        acc->spine = NULL;
    }
    mem_util_set(acc, 0, sizeof(Accessory));
}

void accessory_push_nodes_from_sphere(Accessory *self, s32 idx, f32 radius, f32 cx, f32 cy, f32 cz) {
    Accessory *acc = self;
    f32 r = radius;
    f32 sq = r * r;
    u32 i;
    AccessoryNode *node;
    Vec3 center;
    Vec3 d;

    center.x = cx;
    center.y = cy;
    center.z = cz;
    mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[idx].mtx);
    mathutil_mtxA_tf_point(&center, &center);
    i = 0;
    node = acc->nodes;
    while (i < acc->node_count) {
        f32 dz;
        f32 dy;
        f32 dx;
        f32 dist_sq_center;

        /* retail keeps the skip flag test as a branch to the common increment tail */
        if (!((*node).flags & ACCESSORY_NODE_FIXED)) {
            dx = (*node).pos.x - center.x;
            dy = (*node).pos.y;
            dy -= center.y;
            dz = (*node).pos.z;
            dz -= center.z;
            dist_sq_center = mathutil_sum_of_sq_3(dx, dy, dz);
            if (dist_sq_center < sq) {
                psvec_sub_scale_add(&node->pos, &center, r * mathutil_rsqrt(dist_sq_center), &d, &node->pos);
            }
        }
        i += 1;
        node++;
    }
}

void accessory_push_whole_from_sphere(Accessory *object, s32 joint_index, f32 margin, f32 x, f32 y, f32 z) {
    s32 joint = joint_index;
    Accessory *obj = object;
    u32 i;
    AvModelArchive *table;
    AvModelEntry *model_entry;
    f32 radius;
    f32 dist;
    u32 n;
    AccessoryNode *part;

    table = obj->owner->models[obj->owner->lod];
    if (table == 0) {
        return;
    }
    model_entry = table->entries;
    for (i = 0; i < table->count; i++, model_entry++) {
        if (model_entry != 0 && strstr(model_entry->name, accessory_vtx_names[obj->part]) != NULL) {
            radius = 0.5f * model_entry->model->radius;
            break;
        }
    }
    radius *= 0.25f;
    {
        Vec3 pos;

        {
            SkeletonJoint *j = &obj->owner->slots[ROB_BODY].skeleton->joints[joint];
            pos.x = x;
            pos.y = y;
            pos.z = z;
            mathutil_mtxA_from_mtx(j->mtx);
        }
        mathutil_mtxA_tf_point(&pos, &pos);
        {
            Vec3 sum = {0.0f, 0.0f, 0.0f};
            n = 0;
            part = obj->nodes;
            for (i = 0; i < obj->node_count; i++, part++) {
                if (!(part->flags & ACCESSORY_NODE_FIXED)) {
                    n++;
                    sum.x += part->pos.x;
                    sum.y += part->pos.y;
                    sum.z += part->pos.z;
                }
            }
            sum.x /= n;
            sum.y /= n;
            sum.z /= n;
            dist = mathutil_sqrt(mathutil_sum_of_sq_3(sum.x - pos.x, sum.y - pos.y, sum.z - pos.z));
            if (radius + margin > dist) {
                margin = radius + margin - dist;
                sum.x -= pos.x;
                sum.y -= pos.y;
                sum.z -= pos.z;
                mathutil_vec_normalize_len(&sum);
                sum.x *= margin;
                sum.y *= margin;
                sum.z *= margin;
                part = obj->nodes;
                for (i = 0; i < obj->node_count; i++, part++) {
                    if (!(part->flags & ACCESSORY_NODE_FIXED)) {
                        part->pos.x += sum.x;
                        part->pos.y += sum.y;
                        part->pos.z += sum.z;
                    }
                }
            }
        }
    }
}

void accessory_rotate_from_sphere(Accessory *acc, s32 sphere_joint, s32 pivot_joint, f32 radius, f32 center_x, f32 center_y, f32 center_z) {
    SkeletonJoint *pivot;
    u32 i;
    AccessoryNode *node;
    Accessory *self = acc;
    u32 j;
    AccessoryNode *turned;
    SkeletonJoint *sphere;
    f32 radius_sq;
    f32 dist_sq;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;
    Vec3 center;
    Vec3 pushed;
    Vec3 before;
    Quat turn;
    Mtx34 turn_mtx;

    radius_sq = radius * radius;
    sphere = &self->owner->slots[ROB_BODY].skeleton->joints[sphere_joint];
    center.x = center_x;
    center.y = center_y;
    center.z = center_z;
    mathutil_mtxA_from_mtx(sphere->mtx);
    mathutil_mtxA_tf_point(&center, &center);
    pivot = &self->owner->slots[ROB_BODY].skeleton->joints[pivot_joint];
    node = self->nodes;
    i = 0;
    while (i < self->node_count) {
        if (!(node->flags & ACCESSORY_NODE_FIXED)) {
            before = node->pos;
            dx = node->pos.x - center.x;
            pushed.x = dx;
            dy = node->pos.y - center.y;
            pushed.y = dy;
            dz = node->pos.z - center.z;
            pushed.z = dz;
            dist_sq = mathutil_sum_of_sq_3(dx, dy, dz);
            if (dist_sq < radius_sq) {
                scale = radius / mathutil_sqrt(dist_sq);
                pushed.x = pushed.x * scale + center.x;
                pushed.y = pushed.y * scale + center.y;
                pushed.z = pushed.z * scale + center.z;
                mathutil_mtxA_from_mtx(pivot->mtx);
                mathutil_mtxA_rigid_inv_tf_point(&pushed, &pushed);
                mathutil_mtxA_rigid_inv_tf_point(&before, &before);
                mathutil_vec_normalize_len(&pushed);
                mathutil_vec_normalize_len(&before);
                mathutil_quat_from_two_vecs(&turn, &before, &pushed);
                mathutil_mtxA_from_quat(&turn);
                mathutil_mtxA_to_mtx(turn_mtx.m);
                turned = self->nodes;
                j = 0;
                while (j < self->node_count) {
                    pushed = turned->pos;
                    mathutil_mtxA_from_mtx(pivot->mtx);
                    mathutil_mtxA_rigid_inv_tf_point(&pushed, &pushed);
                    mathutil_mtxA_from_mtx(pivot->mtx);
                    mathutil_mtxA_mult_right(turn_mtx.m);
                    mathutil_mtxA_tf_point(&pushed, &turned->pos);
                    j++;
                    turned++;
                }
            }
        }
        i++;
        node++;
    }
}

/* the bone that accessory `w` hangs on */

void accessory_write_vertices(Accessory *self) {
    ModelVertex *base;
    u16 *link;
    s32 i;
    s32 j;
    AccessoryNode *node;

    base = av_disp_get_effective_vertices(self->model);
    mathutil_mtxA_from_mtx(self->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]].mtx);
    /* written with bytes: with &base[link[2]].pos MWCC inlines this function in two callers where retail calls it */
    node = self->nodes;
    i = 0;
    while (i < self->node_count) {
        link = (u16 *)node;
        j = 0;
        while (j < node->vertex_count) {
            mathutil_mtxA_rigid_inv_tf_point(&node->pos, (Vec3 *)((u8 *)base + link[2] * sizeof(ModelVertex)));
            link++;
            j++;
        }
        i++;
        node++;
    }
}

/* Push the free nodes out of a sphere in the space of a bone; `radius_sq` is the square of `radius`.
 * The vec_set_xyz call is inferred: AX (GFZJ8P main.dol 80137ef8) has the three stores in a row, which fits plain stores too. */
static inline void accessory_push_nodes_from_sphere_sq(Accessory *w, s32 joint, f32 x, f32 y, f32 z, f32 radius_sq, f32 radius) {
    Vec3 center;
    Vec3 diff;
    u32 i;
    AccessoryNode *n;

    vec_set_xyz(&center, x, y, z);
    mathutil_mtxA_from_mtx(w->owner->slots[ROB_BODY].skeleton->joints[joint].mtx);
    mathutil_mtxA_tf_point(&center, &center);
    for (i = 0, n = w->nodes; i < w->node_count; i++, n++) {
        if (!(n->flags & ACCESSORY_NODE_FIXED)) {
            f32 dist_sq;
            f32 scale;

            dist_sq = mathutil_vec_distance_sq(&n->pos, &center);
            if (dist_sq < radius_sq) {
                scale = radius * mathutil_rsqrt(dist_sq);
                psvec_sub_scale_add(&n->pos, &center, scale, &diff, &n->pos);
            }
        }
    }
}

/* accessory_push_nodes_from_sphere_sq without the first quarter of the nodes. */
static inline void accessory_push_nodes_from_sphere_sq_skip_first_quarter(
    Accessory *w, s32 joint, f32 x, f32 y, f32 z, f32 radius_sq, f32 radius) {
    u32 count = w->node_count;
    Vec3 center;
    Vec3 diff;
    u32 i;
    AccessoryNode *n;

    vec_set_xyz(&center, x, y, z);
    mathutil_mtxA_from_mtx(w->owner->slots[ROB_BODY].skeleton->joints[joint].mtx);
    mathutil_mtxA_tf_point(&center, &center);
    for (i = count / 4, n = w->nodes; i < count; i++, n++) {
        if (!(n->flags & ACCESSORY_NODE_FIXED)) {
            f32 dist_sq;
            f32 scale;

            dist_sq = mathutil_vec_distance_sq(&n->pos, &center);
            if (dist_sq < radius_sq) {
                scale = radius * mathutil_rsqrt(dist_sq);
                psvec_sub_scale_add(&n->pos, &center, scale, &diff, &n->pos);
            }
        }
    }
}

/* dif = a - b; returns its squared length. */
static inline f32 accessory_calc_link_delta_len_sq(Vec3 *a, Vec3 *b, Vec3 *dif) {
    f32 x;
    f32 y;
    f32 z;

    x = a->x - b->x;
    y = a->y - b->y;
    z = a->z - b->z;
    vec_set_xyz(dif, x, y, z);
    return mathutil_sum_of_sq_3(x, y, z);
}

/* Bring the link back to its length: both ends move along `delta`, each by its weight. */
static inline void accessory_restore_link_length(AccessoryNode *a, AccessoryNode *b, AccessoryLink *l, f32 *len, Vec3 *delta) {
    f32 wb;
    f32 inv;
    f32 s;
    f32 wa;
    f32 fb;
    f32 r;
    f32 fa;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 x;
    inv = mathutil_rsqrt_and_sqrt(*len, len);
    r = mathutil_sqrt(l->length);
    s = inv * (*len - r);
    *len = s;
    cx = delta->x * s; cy = delta->y * s; cz = delta->z * s;
    wa = a->weight; wb = b->weight;
    x = a->pos.x;
    vec_set_xyz(delta, cx, cy, cz);
    r = 1.0f / (wa + wb);
    fa = wa * r; fb = wb * r;
    a->pos.x = x - cx * fa;
    a->pos.y -= cy * fa;
    a->pos.z -= cz * fa;
    b->pos.x += cx * fb;
    b->pos.y += cy * fb;
    b->pos.z += cz * fb;
}

/* Copy the position of every free node into accessory_saved_node_pos. */
static inline void accessory_save_free_node_pos(Accessory *w) {
    AccessoryNode *n;
    u32 i;
    Vec3 *dst;

    for (i = 0, n = w->nodes, dst = accessory_saved_node_pos; i < w->node_count; i++, n++) {
        if (!(n->flags & ACCESSORY_NODE_FIXED)) {
            *dst = n->pos;
            dst++;
        }
    }
}

/* Place every node at its rest position in the space of its bone. */
static inline void accessory_reset_nodes_to_joint(Accessory *w) {
    u32 i;
    AccessoryNode *n;

    mathutil_mtxA_from_mtx(w->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[w->part]].mtx);
    mathutil_mtxA_push();
    for (i = 0, n = w->nodes; i < w->node_count; i++, n++) {
        mathutil_mtxA_peek();
        mathutil_mtxA_tf_point(&n->rest, &n->pos);
    }
    mathutil_mtx_stack_drop();
}

/* Put the fixed (flag 1) nodes back at their rest positions. */
static inline void accessory_place_fixed_nodes(Accessory *w) {
    u32 i;
    SkeletonJoint *model;
    AccessoryNode *n;

    n = w->nodes;
    model = &w->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[w->part]];
    for (i = 0; i < w->node_count; i++, n++) {
        mathutil_mtxA_from_mtx(model->mtx);
        mathutil_mtxA_push();
        if (n->flags & ACCESSORY_NODE_FIXED) {
            mathutil_mtxA_peek();
            mathutil_mtxA_tf_point(&n->rest, &n->pos);
        }
        mathutil_mtx_stack_drop();
    }
}

/* Write each node's position to the vertices it drives. */
static inline void rope_skin(Accessory *w, ModelVertex *vertices) {
    u32 i;
    s32 k;
    AccessoryNode *n;

    for (i = 0, n = w->nodes; i < w->node_count; i++, n++) {
        for (k = 0; k < n->vertex_count; k++) {
            mathutil_mtxA_rigid_inv_tf_point(&n->pos, &vertices[n->vertices[k]].pos);
        }
    }
}
/* The speed of every node from its last two positions. */
static inline void accessory_calc_all_velocities(Accessory *acc) {
    AccessoryNode *node;
    u32 i;

    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        node->vel.x = node->pos.x - node->prev.x;
        node->vel.y = node->pos.y - node->prev.y;
        node->vel.z = node->pos.z - node->prev.z;
    }
}

/* Puts the nodes back to the joint when a restart was asked for. */
static inline void accessory_restart(Accessory *acc) {
    u32 i;
    AccessoryNode *node;

    av_disp_get_effective_vertices(acc->model);
    if (acc->flags & ACCESSORY_RESTART) {
        acc->flags &= ~ACCESSORY_RESTART;
        mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
        mathutil_mtxA_push();
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            mathutil_mtxA_peek();
            mathutil_mtxA_tf_point(&node->rest, &node->pos);
        }
        mathutil_mtx_stack_drop();
    }
}

/* Moves the free nodes by their speed and gravity. */
static inline void accessory_fall(Accessory *acc) {
    u32 i;
    AccessoryNode *node;

    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        if (!(node->flags & ACCESSORY_NODE_FIXED)) {
            node->prev = node->pos;
            node->pos.x += node->vel.x;
            node->pos.y += node->vel.y;
            node->pos.z += node->vel.z;
            node->pos.y -= 0.0013611111376020642;
            node->vel.y -= 0.0027222224f;
        }
    }
}

/* Moves the vertices of the model to the nodes. */
static inline void accessory_skin(Accessory *acc) {
    ModelVertex *vertices = av_disp_get_effective_vertices(acc->model);

    mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
    rope_skin(acc, vertices);
}

/* Gravity step of a rope node: half a step on the position, a full step on the velocity. Plain static: the
   module's -inline auto inlines it at every call and the vertex_idx drops the out-of-line copy. */
static void accessory_apply_node_gravity(Vec3 *pos, Vec3 *vel) {
    pos->y -= 0.0013611111376020642;
    vel->y -= 0.0027222224f;
}

static inline void accessory_swap_fixed_flag_weight_first(AccessoryNode *node) {
    if (node->flags & ACCESSORY_NODE_FIXED) {
        node->weight = -1.0f;
        node->flags = 0;
    } else {
        node->weight = 0.0f;
        node->flags = ACCESSORY_NODE_FIXED;
    }
}

/* Builds the outer collar GORDON_ERI_O: sorts the nodes, pinned ones first, orders them around the neck, and links
 * neighbours. */
void accessory_init_gordon_eri_o(Accessory *acc) {
    Accessory *obj = acc;
    u32 i;
    u32 n;
    f32 dist_sq;
    if (obj != 0) {
        accessory_init_nodes(obj);
        {
            AccessoryNode *node = obj->nodes;
            for (i = 0; i < obj->node_count; i++, node++) {
                accessory_swap_fixed_flag_weight_first(node);
            }
        }
        {
            AccessoryNode *other, *front;
            AccessoryNode *ring_node;
            u32 j_index;
            for (i = 0, front = obj->nodes; i < obj->node_count; i++, front++) {
                other = &obj->nodes[i] + 1;
                for (j_index = i + 1; j_index < obj->node_count; j_index++, other++) {
                    if ((front->flags & ACCESSORY_NODE_FIXED) && !(other->flags & ACCESSORY_NODE_FIXED)) {
                        accessory_swap(front, other, sizeof(AccessoryNode));
                    }
                }
            }
            {
                AccessoryNode *z_other, *z_node;
                u32 k;
                for (i = 0, z_node = obj->nodes; i < obj->node_count; i++, z_node++) {
                    z_other = &obj->nodes[i] + 1;
                    for (k = i + 1; k < obj->node_count; k++, z_other++) {
                        if (z_node->flags == z_other->flags && z_node->pos.z > z_other->pos.z) {
                            accessory_swap(z_node, z_other, sizeof(AccessoryNode));
                        }
                    }
                }
            }
            {
                AccessoryNode *y_other, *y_node;
                u32 m;
                for (i = 0, y_node = obj->nodes; i < obj->node_count; i++, y_node++) {
                    y_other = &obj->nodes[i] + 1;
                    for (m = i + 1; m < obj->node_count; m++, y_other++) {
                        if (y_node->flags == y_other->flags) {
                            if (y_node->pos.y < y_other->pos.y && y_node->pos.z > 0.0f && y_other->pos.z > 0.0f) {
                                accessory_swap(y_node, y_other, sizeof(AccessoryNode));
                            } else if (y_node->pos.y > y_other->pos.y && y_node->pos.z < 0.0f && y_other->pos.z < 0.0f) {
                                accessory_swap(y_node, y_other, sizeof(AccessoryNode));
                            }
                        }
                    }
                }
            }
            n = (obj->node_count - 2) >> 1;
            i = n;
            n = (n - 1) * 2 + 4;
            obj->link_count = i + n;
            obj->links = alloc_zeroed_from_heap(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x666);
            {
                AccessoryNode *boundary_node;
                u32 link_index;
                AccessoryNode *cross_node;
                for (i = 0, link_index = 0, ring_node = obj->nodes; i < obj->node_count - 1; i++, ring_node++) {
                    if (ring_node->flags == ring_node[1].flags) {
                        obj->links[link_index].a = ring_node;
                        obj->links[link_index].b = ring_node + 1;
                        dist_sq = accessory_calc_node_dist_sq(ring_node, ring_node + 1);
                        obj->links[link_index].length = dist_sq;
                        link_index++;
                    }
                }
                boundary_node = obj->nodes;
                for (i = 0; i < obj->node_count; i++, boundary_node++) {
                    if (boundary_node->flags != boundary_node[1].flags) {
                        obj->links[link_index].a = obj->nodes;
                        obj->links[link_index].b = boundary_node + 1;
                        obj->links[link_index].length = accessory_calc_node_dist_sq(obj->nodes, boundary_node + 1);
                        link_index++;
                        obj->links[link_index].a = &obj->nodes[obj->node_count - 1];
                        obj->links[link_index].b = boundary_node;
                        obj->links[link_index].length = accessory_calc_node_dist_sq(&obj->nodes[obj->node_count - 1], boundary_node);
                        cross_node = boundary_node + 2;
                        link_index++;
                        break;
                    }
                }
                for (i = 0, ring_node = obj->nodes; i < obj->node_count; i++, ring_node++, cross_node++) {
                    obj->links[link_index].a = ring_node;
                    obj->links[link_index].b = cross_node;
                    obj->links[link_index].length = accessory_calc_node_dist_sq(ring_node, cross_node);
                    link_index++;
                    if (ring_node->flags != ring_node[1].flags) break;
                }
            }
        }
        {
            f32 new_weight, zero, a_weight, b_weight, b_weight_rev, zero_rev, link_a_weight, link_b_weight;
            AccessoryNode *link_node_a, *link_node_b;
            u8 changed;
            u32 passes;
            zero = 0.0f;
            passes = 10000;
            do {
                i = 0;
                changed = 0;
                for (; i < obj->link_count; i++) {
                    link_node_a = obj->links[i].a;
                    link_node_b = obj->links[i].b;
                    a_weight = link_node_a->weight;
                    if (a_weight >= zero && (b_weight = link_node_b->weight) < zero) {
                        if (a_weight < FLT_EPSILON) {
                            new_weight = -2.0f;
                        } else {
                            new_weight = 2.0f * -a_weight;
                        }
                        if (a_weight > -1.0000001f || new_weight > b_weight) {
                            link_node_b->weight = new_weight;
                        }
                    } else {
                        b_weight_rev = link_node_b->weight;
                        zero_rev = 0.0f;
                        if (b_weight_rev >= zero_rev && a_weight < zero_rev) {
                            if (b_weight_rev < FLT_EPSILON) {
                                new_weight = -2.0f;
                            } else {
                                new_weight = 2.0f * -b_weight_rev;
                            }
                            if (b_weight_rev > -1.0000001f || new_weight > a_weight) {
                                link_node_a->weight = new_weight;
                            }
                        }
                    }
                }
                {
                    AccessoryNode *link_a, *link_b;
                    for (n = 0; n < obj->link_count; n++) {
                        link_a = obj->links[n].a;
                        link_b = obj->links[n].b;
                        link_a_weight = link_a->weight;
                        if (link_a_weight < -1.0000001f) {
                            changed = 1;
                            link_a->weight = -link_a_weight;
                        } else {
                            link_b_weight = link_b->weight;
                            if (link_b_weight < -1.0000001f) {
                                changed = 1;
                                link_b->weight = -link_b_weight;
                            }
                        }
                    }
                }
                if (changed == 0) break;
            } while ((u16)passes-- != 0);
        }
    }
}

/* Moves the outer collar GORDON_ERI_O: free nodes fall, stretched links are pulled back to their length, and the
 * model is skinned to the nodes. */
void accessory_update_gordon_eri_o(Accessory *acc) {
    u32 clamp_idx;
    u32 first_sphere_idx;
    Vec3 v;
    SkeletonJoint *joint;
    f32 inv;
    u32 move_idx;
    AccessoryLink *second_sphere_link;
    u32 second_sphere_idx;
    u32 second_sphere_link_idx;
    AccessoryLink *first_sphere_link;
    AccessoryNode *second_sphere_node;
    u32 link_index;
    AccessoryLink *link;
    AccessoryNode *a;
    AccessoryNode *first_sphere_link_end;
    AccessoryNode *move_node;
    AccessoryNode *b;
    AccessoryNode *first_sphere_node;
    AccessoryNode *first_sphere_neighbor;
    AccessoryNode *second_sphere_neighbor;
    Vec3 gravity;
    u32 first_sphere_link_idx;
    AccessoryNode *clamp_node;
    f32 len;
    Vec3 offset;
    Vec3 target;
    f32 factor;
    AccessoryNode *second_sphere_link_end;
    f32 share_a;
    SkeletonJoint *joints;
    f32 share_b;
    if (acc && acc->model) {
        accessory_restart(acc);
        gravity.x = 0.0f;
        gravity.y = -9.8f / 3600.0f;
        gravity.z = 0.0f;
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x + gravity.x * 0.5f;
                move_node->pos.y += move_node->vel.y + gravity.y * 0.5f;
                move_node->pos.z += move_node->vel.z + gravity.z * 0.5f;
                move_node->vel.x += gravity.x;
                move_node->vel.y += gravity.y;
                move_node->vel.z += gravity.z;
            }
        }accessory_place_fixed_nodes(acc);
        for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
            a = link->a;
            b = link->b;
            if (a && b) {
                f32 x;
                f32 y;
                f32 z;
                x = a->pos.x - b->pos.x;
                v.x = x;
                y = a->pos.y - b->pos.y;
                v.y = y;
                z = a->pos.z - b->pos.z;
                v.z = z;
                len = mathutil_sum_of_sq_3(x, y, z);
                if (len - 0.0001f > link->length) {
                    inv = mathutil_rsqrt_and_sqrt(len, &len);
                    factor = mathutil_sqrt(link->length);
                    len = inv * (len - factor);
                    v.x *= len;
                    v.y *= len;
                    v.z *= len;
                    factor = 1.0f / (a->weight + b->weight);
                    share_a = a->weight * factor;
                    share_b = b->weight * factor;
                    a->pos.x -= v.x * share_a;
                    a->pos.y -= v.y * share_a;
                    a->pos.z -= v.z * share_a;
                    b->pos.x += v.x * share_b;
                    b->pos.y += v.y * share_b;
                    b->pos.z += v.z * share_b;
                    a->vel.x = a->pos.x - a->prev.x;
                    a->vel.y = a->pos.y - a->prev.y;
                    a->vel.z = a->pos.z - a->prev.z;
                    b->vel.x = b->pos.x - b->prev.x;
                    b->vel.y = b->pos.y - b->prev.y;
                    b->vel.z = b->pos.z - b->prev.z;
                }
            }
        }
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            f32 x;
            f32 dist_sq;
            f32 y;
            f32 z;
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            x = clamp_node->pos.x - target.x;
            offset.x = x;
            y = clamp_node->pos.y - target.y;
            offset.y = y;
            z = clamp_node->pos.z - target.z;
            offset.z = z;
            dist_sq = mathutil_sum_of_sq_3(x, y, z);
            len = dist_sq;
            if (len > 0.0004f) {
                len = mathutil_sqrt(0.0004f / len);
                clamp_node->pos.x = target.x + offset.x * len;
                clamp_node->pos.y = target.y + offset.y * len;
                clamp_node->pos.z = target.z + offset.z * len;
                clamp_node->prev = clamp_node->pos;
            }
        }
        joints = acc->owner->slots[ROB_BODY].skeleton->joints;
        {
            Vec3 center = {0.0f, 0.0f, 0.0f};
            v = center;
        }
        mathutil_mtxA_from_mtx(joints[BODY_JOINT_K_KAO].mtx);
        mathutil_mtxA_translate_z(0.025f);
        mathutil_mtxA_tf_point(&v, &v);
        for (first_sphere_idx = 0, first_sphere_node = acc->nodes; first_sphere_idx < acc->node_count;
            first_sphere_idx++, first_sphere_node++) {
            if (!(first_sphere_node->flags & ACCESSORY_NODE_FIXED)) {
                f32 x;
                f32 dist_sq;
                f32 y;
                f32 z;
                x = first_sphere_node->pos.x - v.x;
                offset.x = x;
                y = first_sphere_node->pos.y - v.y;
                offset.y = y;
                z = first_sphere_node->pos.z - v.z;
                offset.z = z;
                dist_sq = mathutil_sum_of_sq_3(x, y, z);
                len = dist_sq;
                if (len < 0.065f * 0.065f) {
                    Vec3 middle;
                    for (first_sphere_link_idx = 0, first_sphere_link = acc->links; first_sphere_link_idx < acc->link_count;
                        first_sphere_link_idx++, first_sphere_link++) {
                        first_sphere_neighbor = first_sphere_link->a;
                        first_sphere_link_end = first_sphere_link->b;
                        if (first_sphere_neighbor && first_sphere_link_end) {
                            if (first_sphere_neighbor == first_sphere_node && (first_sphere_link_end->flags & ACCESSORY_NODE_FIXED)) {
                                first_sphere_neighbor = first_sphere_link_end;
                                break;
                            }
                            if (first_sphere_link_end == first_sphere_node && (first_sphere_neighbor->flags & ACCESSORY_NODE_FIXED)) {
                                break;
                            }
                            first_sphere_neighbor = NULL;
                        }
                    }
                    if (first_sphere_neighbor) {
                        offset.x = first_sphere_neighbor->pos.x - first_sphere_node->pos.x;
                        offset.y = first_sphere_neighbor->pos.y - first_sphere_node->pos.y;
                        offset.z = first_sphere_neighbor->pos.z - first_sphere_node->pos.z;
                        target.x = v.x - first_sphere_node->pos.x;
                        target.y = v.y - first_sphere_node->pos.y;
                        target.z = v.z - first_sphere_node->pos.z;
                        mathutil_vec_normalize_len(&offset);
                        mathutil_vec_normalize_len(&target);
                        mathutil_vec_cross_prod(&offset, &target, &middle);
                        middle.x += first_sphere_node->pos.x;
                        middle.y += first_sphere_node->pos.y;
                        middle.z += first_sphere_node->pos.z;
                        middle.x += first_sphere_neighbor->pos.x;
                        middle.y += first_sphere_neighbor->pos.y;
                        middle.z += first_sphere_neighbor->pos.z;
                        middle.x *= 0.5f;
                        middle.y *= 0.5f;
                        middle.z *= 0.5f;
                        middle.x -= first_sphere_node->pos.x;
                        middle.y -= first_sphere_node->pos.y;
                        middle.z -= first_sphere_node->pos.z;
                        mathutil_vec_normalize_len(&middle);
                        mathutil_vec_cross_prod(&offset, &middle, &target);
                        mathutil_vec_normalize_len(&target);
                        len = 0.065f + 0.01 - mathutil_sqrt(len);
                        len *= 0.3;
                        first_sphere_node->pos.x += target.x * len;
                        first_sphere_node->pos.y += target.y * len;
                        first_sphere_node->pos.z += target.z * len;
                        first_sphere_node->prev = first_sphere_node->pos;
                        first_sphere_idx--;
                        first_sphere_node--;
                    }
                }
            }
        }
        joints = acc->owner->slots[ROB_BODY].skeleton->joints;
        {
            Vec3 center = {0.0f, 0.0f, 0.0f};
            v = center;
        }
        mathutil_mtxA_from_mtx(joints[BODY_JOINT_K_KAO].mtx);
        mathutil_mtxA_translate_x(-0.019f);
        mathutil_mtxA_translate_z(0.057f);
        mathutil_mtxA_tf_point(&v, &v);
        for (second_sphere_idx = 0, second_sphere_node = acc->nodes; second_sphere_idx < acc->node_count;
            second_sphere_idx++, second_sphere_node++) {
            if (!(second_sphere_node->flags & ACCESSORY_NODE_FIXED)) {
                f32 x;
                f32 dist_sq;
                f32 y;
                f32 z;
                x = second_sphere_node->pos.x - v.x;
                offset.x = x;
                y = second_sphere_node->pos.y - v.y;
                offset.y = y;
                z = second_sphere_node->pos.z - v.z;
                offset.z = z;
                dist_sq = mathutil_sum_of_sq_3(x, y, z);
                len = dist_sq;
                if (len < 0.031f * 0.031f) {
                    Vec3 middle;
                    for (second_sphere_link_idx = 0, second_sphere_link = acc->links; second_sphere_link_idx < acc->link_count;
                        second_sphere_link_idx++, second_sphere_link++) {
                        second_sphere_neighbor = second_sphere_link->a;
                        second_sphere_link_end = second_sphere_link->b;
                        if (second_sphere_neighbor && second_sphere_link_end) {
                            if (second_sphere_neighbor == second_sphere_node && (second_sphere_link_end->flags & ACCESSORY_NODE_FIXED)) {
                                second_sphere_neighbor = second_sphere_link_end;
                                break;
                            }
                            if (second_sphere_link_end == second_sphere_node && (second_sphere_neighbor->flags & ACCESSORY_NODE_FIXED)) {
                                break;
                            }
                            second_sphere_neighbor = NULL;
                        }
                    }
                    if (second_sphere_neighbor) {
                        offset.x = second_sphere_neighbor->pos.x - second_sphere_node->pos.x;
                        offset.y = second_sphere_neighbor->pos.y - second_sphere_node->pos.y;
                        offset.z = second_sphere_neighbor->pos.z - second_sphere_node->pos.z;
                        target.x = v.x - second_sphere_node->pos.x;
                        target.y = v.y - second_sphere_node->pos.y;
                        target.z = v.z - second_sphere_node->pos.z;
                        mathutil_vec_normalize_len(&offset);
                        mathutil_vec_normalize_len(&target);
                        mathutil_vec_cross_prod(&offset, &target, &middle);
                        middle.x += second_sphere_node->pos.x;
                        middle.y += second_sphere_node->pos.y;
                        middle.z += second_sphere_node->pos.z;
                        middle.x += second_sphere_neighbor->pos.x;
                        middle.y += second_sphere_neighbor->pos.y;
                        middle.z += second_sphere_neighbor->pos.z;
                        middle.x *= 0.5f;
                        middle.y *= 0.5f;
                        middle.z *= 0.5f;
                        middle.x -= second_sphere_node->pos.x;
                        middle.y -= second_sphere_node->pos.y;
                        middle.z -= second_sphere_node->pos.z;
                        mathutil_vec_normalize_len(&middle);
                        mathutil_vec_cross_prod(&offset, &middle, &target);
                        mathutil_vec_normalize_len(&target);
                        len = 0.031f + 0.01 - mathutil_sqrt(len);
                        len *= 0.3;
                        second_sphere_node->pos.x += target.x * len;
                        second_sphere_node->pos.y += target.y * len;
                        second_sphere_node->pos.z += target.z * len;
                        second_sphere_node->prev = second_sphere_node->pos;
                        second_sphere_idx--;
                        second_sphere_node--;
                    }
                }
            }
        }
        accessory_calc_all_velocities(acc);
        accessory_save_free_node_pos(acc);
        accessory_skin(acc);
    }
}

void accessory_init_gordon_eri_u(Accessory *self) {
    int i;
    int j;
    AccessoryNode *entry_i;
    AccessoryNode *entry_j;

    if (self == NULL) {
        return;
    }

    accessory_init_nodes(self);

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        if (entry_i->flags & ACCESSORY_NODE_FIXED) {
            entry_i->weight = -1.0f;
            entry_i->flags = 0;
        } else {
            entry_i->weight = 0.0f;
            entry_i->flags = ACCESSORY_NODE_FIXED;
        }
    }

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        for (j = i + 1, entry_j = self->nodes + i + 1; j < self->node_count; j++, entry_j++) {
            if ((entry_i->flags & ACCESSORY_NODE_FIXED) && !(entry_j->flags & ACCESSORY_NODE_FIXED)) {
                accessory_swap(entry_i, entry_j, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        for (j = i + 1, entry_j = self->nodes + i + 1; j < self->node_count; j++, entry_j++) {
            if (entry_i->flags == entry_j->flags) {
                if (entry_i->pos.z > entry_j->pos.z) {
                    accessory_swap(entry_i, entry_j, sizeof(AccessoryNode));
                }
            }
        }
    }

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        for (j = i + 1, entry_j = self->nodes + i + 1; j < self->node_count; j++, entry_j++) {
            if (entry_i->flags == entry_j->flags) {
                if (entry_i->pos.y < entry_j->pos.y && entry_i->pos.z > 0.0f && entry_j->pos.z > 0.0f) {
                    accessory_swap(entry_i, entry_j, sizeof(AccessoryNode));
                } else if (entry_i->pos.y > entry_j->pos.y && entry_i->pos.z < 0.0f && entry_j->pos.z < 0.0f) {
                    accessory_swap(entry_i, entry_j, sizeof(AccessoryNode));
                }
            }
        }
    }
}

void accessory_update_gordon_eri_u(Accessory *self)
{
    s32 i;
    s32 n;
    AccessoryNode *part;
    SkeletonJoint *joint;
    s32 j;
    AccessoryNode *delta;

    if (self == 0) {
        return;
    }
    if (self->model == 0) {
        return;
    }
    accessory_restart(self);

    joint = &self->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]];
    n = 0;
    part = self->nodes;
    for (i = 0; i < self->node_count; i++, part++) {
        if (part->flags & ACCESSORY_NODE_FIXED) {
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_tf_point(&part->rest, &part->pos);
        }
        else {
            part->pos = accessory_saved_node_pos[n];
            n++;
        }
    }

    delta = self->nodes;
    for (j = 0; j < self->node_count; j++, delta++) {
        delta->vel.x = delta->pos.x - delta->prev.x;
        delta->vel.y = delta->pos.y - delta->prev.y;
        delta->vel.z = delta->pos.z - delta->prev.z;
    }

    accessory_skin(self);
}

void accessory_init_eri_o(Accessory *acc) {
    u32 k;
    AccessoryNode *b;
    AccessoryNode *link_end;
    u32 j;
    u32 half;
    u32 i;
    AccessoryNode *a;
    AccessoryNode *node;

    if (acc == NULL) {
        return;
    }
    accessory_init_nodes(acc);

    node = acc->nodes;
    for (i = 0; i < acc->node_count; i++, node++) {
        accessory_swap_fixed_flag_weight_first(node);
    }

    /* flagged nodes first */
    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, node = &acc->nodes[i] + 1; j < acc->node_count; j++, node++) {
            if ((a->flags & ACCESSORY_NODE_FIXED) && !(node->flags & ACCESSORY_NODE_FIXED)) {
                accessory_swap(a, node, sizeof(AccessoryNode));
            }
        }
    }

    /* within a flag group, by pos_z descending */
    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = &acc->nodes[i] + 1; j < acc->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.z > b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    /* then by keyA, direction depending on the sign of pos_z */
    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = &acc->nodes[i] + 1; j < acc->node_count; j++, b++) {
            if (a->flags == b->flags) {
                if (a->pos.y < b->pos.y && a->pos.z > 0.0f && b->pos.z > 0.0f) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                } else if (a->pos.y > b->pos.y && a->pos.z < 0.0f && b->pos.z < 0.0f) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }
    }

    /* links inside each half plus the ones joining the halves */
    half = acc->node_count / 2;
    k = (half - 1) * 2;
    acc->link_count = k + half;
    acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x8e1);

    for (i = 0, k = 0, a = acc->nodes; i < acc->node_count - 1; i++, a++) {
        if (a->flags == a[1].flags) {
            acc->links[k].a = a;
            acc->links[k].b = a + 1;
            acc->links[k].length = accessory_calc_node_dist_sq(a, (a + 1));
            k++;
        }
    }

    a = acc->nodes;
    b = a;
    for (i = 0; i < acc->node_count; i++) {
        if (b->flags != b[1].flags) {
            link_end = b + 1;
            break;
        }
        b++;
    }

    for (i = 0; i < acc->node_count; i++, a++, link_end++) {
        acc->links[k].a = a;
        acc->links[k].b = link_end;
        acc->links[k].length = accessory_calc_node_dist_sq(a, link_end);
        k++;
        if (a->flags != a[1].flags) {
            break;
        }
    }

    a = &acc->nodes[acc->node_count / 2];
    for (i = acc->node_count / 2; i < acc->node_count; i++, a++) {
        half = acc->node_count / 2;
        a->weight = -1.0 * PPC_FABS(mathutil_sin((s16)(((i - half) << 15) / half + 0x4000)));
        a->weight *= 0.75f;
        a->weight -= 0.25f;
    }
}

void accessory_update_eri_o(Accessory *acc) {
    u32 move_idx;
    u32 clamp_idx;
    Vec3 delta;
    u32 pull_idx;
    AccessoryNode *clamp_node;
    SkeletonJoint *clamp_joint;
    u32 link_index;
    AccessoryNode *pull_node;
    AccessoryLink *link;
    AccessoryNode *a;
    Vec3 dif;
    SkeletonJoint *pull_joint;
    f32 len;
    AccessoryNode *move_node;
    AccessoryNode *b;
    Vec3 target;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.y += move_node->vel.y - 0.0013611111376020642;
                move_node->vel.y -= 0.0027222224f;
            }
        }
        accessory_place_fixed_nodes(acc);
        for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
            a = link->a;
            b = link->b;
            if (a && b) {
                len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                if (len - 0.0001f > link->length)
                    accessory_restore_link_length(a, b, link, &len, &delta);
            }
        }
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                mathutil_mtxA_from_mtx(pull_joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &target);
                dif.x = 0.5f * ((-0.25f / pull_node->weight) * (target.x - pull_node->pos.x));
                dif.y = (-0.25f / pull_node->weight) * (target.y - pull_node->pos.y);
                dif.z = 0.5f * ((-0.25f / pull_node->weight) * (target.z - pull_node->pos.z));
                pull_node->pos.x += dif.x;
                pull_node->pos.y += dif.y;
                pull_node->pos.z += dif.z;
            }
        }
        clamp_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            mathutil_mtxA_from_mtx(clamp_joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            len = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (len > 0.0004f) {
                len = mathutil_sqrt(0.0004f / len);
                clamp_node->pos.x = target.x + dif.x * len;
                clamp_node->pos.y = target.y + dif.y * len;
                clamp_node->pos.z = target.z + dif.z * len;
                clamp_node->prev = clamp_node->pos;
            }
        }
        accessory_calc_all_velocities(acc);
        accessory_skin(acc);
        accessory_save_free_node_pos(acc);
    }
}

void accessory_init_eri_u(Accessory *acc) {
    u32 i;
    u32 j;
    AccessoryNode *a;
    AccessoryNode *b;
    f32 zero;
    f32 neg;
    AccessoryNode * node_a;
    AccessoryNode * node_b;

    if (acc == 0) {
        return;
    }
    accessory_init_nodes(acc);
    neg = -1.0f;
    zero = 0.0f;
    a = acc->nodes;
    for (i = 0; i < acc->node_count; i++, a++) {
        if ((a->flags & ACCESSORY_NODE_FIXED) != 0) {
            a->weight = neg;
            a->flags = 0;
        } else {
            a->weight = zero;
            a->flags = ACCESSORY_NODE_FIXED;
        }
    }
    node_a = acc->nodes;
    for (i = 0; i < acc->node_count; i++, node_a++) {
        b = acc->nodes + i + 1;
        for (j = i + 1; j < acc->node_count; j++, b++) {
            if ((node_a->flags & ACCESSORY_NODE_FIXED) != 0) {
                if ((b->flags & ACCESSORY_NODE_FIXED) == 0) {
                    accessory_swap(node_a, b, sizeof(AccessoryNode));
                }
            }
        }
    }
    node_a = acc->nodes;
    for (i = 0; i < acc->node_count; i++, node_a++) {
        node_b = acc->nodes + i + 1;
        for (j = i + 1; j < acc->node_count; j++, node_b++) {
            if (node_a->flags == node_b->flags) {
                if (node_a->pos.z > node_b->pos.z) {
                    accessory_swap(node_a, node_b, sizeof(AccessoryNode));
                }
            }
        }
    }
    node_a = acc->nodes;
    for (i = 0; i < acc->node_count; i++, node_a++) {
        node_b = acc->nodes + i + 1;
        for (j = i + 1; j < acc->node_count; j++, node_b++) {
            if (node_a->flags == node_b->flags) {
                if (node_a->pos.y < node_b->pos.y && node_a->pos.z > 0.0f && node_b->pos.z > 0.0f) {
                    accessory_swap(node_a, node_b, sizeof(AccessoryNode));
                } else if (node_a->pos.y > node_b->pos.y && node_a->pos.z < 0.0f && node_b->pos.z < 0.0f) {
                    accessory_swap(node_a, node_b, sizeof(AccessoryNode));
                }
            }
        }
    }
}

void accessory_update_eri_u(Accessory *self)
{
    s32 i;
    s32 n;
    AccessoryNode *part;
    SkeletonJoint *joint;
    s32 j;
    AccessoryNode *delta;

    if (self == 0) {
        return;
    }
    if (self->model == 0) {
        return;
    }
    accessory_restart(self);

    joint = &self->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]];
    n = 0;
    part = self->nodes;
    for (i = 0; i < self->node_count; i++, part++) {
        if (part->flags & ACCESSORY_NODE_FIXED) {
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_tf_point(&part->rest, &part->pos);
        }
        else {
            part->pos = accessory_saved_node_pos[n];
            n++;
        }
    }

    delta = self->nodes;
    for (j = 0; j < self->node_count; j++, delta++) {
        delta->vel.x = delta->pos.x - delta->prev.x;
        delta->vel.y = delta->pos.y - delta->prev.y;
        delta->vel.z = delta->pos.z - delta->prev.z;
    }

    accessory_skin(self);
}

// Initializes accessory data only when an accessory object is present.

void accessory_init_falcon_james_accessory(Accessory *accessory) {
    if (accessory != 0) {
        accessory_init_nodes(accessory);
    }
}

void accessory_update_falcon_james_accessory(Accessory *acc) {
    Vec3 line_start = {-1.0f, 0.0f, 0.0f};
    Vec3 line_end = {1.0f, 0.0f, 0.0f};
    s16 angle;
    s16 d = 0x100;
    ModelVertex *base;
    SkeletonJoint *joint;
    u32 n;
    f32 line_dist;
    f32 lo;
    u32 i;
    u32 j;
    AccessoryNode *node;

    if (acc != 0 && acc->model != 0) {
        base = av_disp_get_effective_vertices(acc->model);
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[BODY_JOINT_C_MOMO_R];

        mathutil_mtxA_from_mtx(joint->mtx);
        mathutil_mtxA_tf_point(&line_start, &line_start);
        mathutil_mtxA_from_mtx(joint->mtx);
        mathutil_mtxA_tf_point(&line_end, &line_end);

        angle = -0x800;
        lo = 0.065f;
        n = 100;
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[BODY_JOINT_C_KOSI];
        do {
            Vec3 probe_point = {0.138f, 0.004f, 0.116f};
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_rotate_y(angle);
            mathutil_mtxA_tf_point(&probe_point, &probe_point);
            line_dist = accessory_calc_dist_to_line(&line_start, &line_end, &probe_point);
            if (line_dist < lo) {
                if (d > 0) {
                    d = -(d / 2);
                }
            } else if (line_dist > 0.06501f) {
                if (d < 0) {
                    d = -(d / 2);
                }
            }
            angle += d;
        } while ((line_dist < lo || 0.06501f < line_dist) && n-- != 0);

        mathutil_mtxA_from_identity();
        mathutil_mtxA_rotate_y(angle);

        node = acc->nodes;
        i = 0;
        while (i < acc->node_count) {
            for (j = 0; j < node->vertex_count; j++) {
                mathutil_mtxA_tf_point(&node->rest, &base[node->vertices[j]].pos);
            }
            i++;
            node++;
        }
    }
}

#define LINK(e, p, q)                                                              \
    obj->links[e].a = p;                                                         \
    obj->links[e].b = q;                                                         \
    obj->links[e].length = accessory_calc_node_dist_sq(p, q)

void accessory_init_falcon_front_o(Accessory *obj) {
    u32 i;
    u32 j;
    u32 k;
    s32 e;
    u32 n;
    AccessoryNode *g;
    AccessoryNode *h;

    if (obj != NULL) {
        accessory_init_nodes(obj);

        for (i = 0, g = obj->nodes; i < obj->node_count; i++, g++) {
            if (g->flags & ACCESSORY_NODE_FIXED) {
                g->weight = -1.0f;
                g->flags = 0;
            } else {
                g->weight = 0.0f;
                g->flags = ACCESSORY_NODE_FIXED;
            }
        }

        /* sort all groups by y */
        g = obj->nodes;
        for (i = 0; i < obj->node_count; i++, g++) {
            h = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, h++) {
                if (g->pos.y > h->pos.y) {
                    accessory_swap(g, h, sizeof(AccessoryNode));
                }
            }
        }

        /* sort each block of four by z */
        g = obj->nodes;
        for (i = 0; i < obj->node_count; i += 4, g += 4) {
            for (j = 0, h = g; j < 4; j++, h++) {
                for (k = j + 1; k < 4; k++) {
                    if (g->pos.z > h->pos.z) {
                        accessory_swap(g, h, sizeof(AccessoryNode));
                    }
                }
            }
        }

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (FLT_EPSILON + obj->nodes[i * 4 + j].weight < 0.0f) {
                    obj->nodes[i * 4 + j].weight = -accessory_pow_int((8.0 - (i + j)), 2.0f);
                    obj->nodes[i * 4 + j].weight *= 0.00390625f;
                }
            }
        }

        n = obj->node_count >> 2;
        obj->link_count = (n - 1) * 4 + n * 3;
        obj->links = alloc_zeroed_from_heap(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0xB4F);

        for (i = 0, e = 0, g = obj->nodes; i < obj->node_count; i += 4, g += 4) {
            LINK(e, g, g + 1);
            e++;
            LINK(e, g + 1, g + 2);
            e++;
            LINK(e, g + 2, g + 3);
            e++;
        }

        g = obj->nodes;
        for (i = 0; i < obj->node_count - 4; i += 4, g += 4) {
            LINK(e, g, g + 4);
            e++;
            LINK(e, g + 1, g + 5);
            e++;
            LINK(e, g + 2, g + 6);
            e++;
            LINK(e, g + 3, g + 7);
            e++;
        }
    }
}
#undef LINK

void accessory_update_falcon_front_o(Accessory *acc) {
    Vec3 delta;
    u32 move_idx;
    u32 link_index;
    AccessoryLink *link;
    AccessoryNode *a;
    u32 clamp_idx;
    AccessoryNode *clamp_node;
    AccessoryNode *b;
    u32 pull_idx;
    AccessoryNode *pull_node;
    f32 len;
    Vec3 *dst;
    Vec3 dif;
    SkeletonJoint *clamp_joint;
    Vec3 target;
    u32 copy_index;
    AccessoryNode *move_node;
    SkeletonJoint *pull_joint;
    AccessoryNode *copy_node;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x;
                move_node->pos.y += move_node->vel.y * -move_node->weight;
                move_node->pos.z += move_node->vel.z;
                move_node->pos.y -= 0.0013611111376020642 * (0.05 / -move_node->weight);
                move_node->vel.y -= 0.0027222223579883575 * (0.05 / -move_node->weight);
            }
        }
        accessory_place_fixed_nodes(acc);
        for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
            a = link->a;
            b = link->b;
            if (a && b) {
                len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                if (len - 0.0001f > link->length)
                    accessory_restore_link_length(a, b, link, &len, &delta);
            }
        }
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            mathutil_mtxA_from_mtx(pull_joint->mtx);
            mathutil_mtxA_tf_point(&pull_node->rest, &target);
            dif.x = 0.25f * (target.x - pull_node->pos.x);
            dif.y = 0.5f * (target.y - pull_node->pos.y);
            if (dif.y < 0.0f) {
                dif.y *= 0.02;
            }
            dif.z = 0.25f * (target.z - pull_node->pos.z);
            pull_node->pos.x += dif.x;
            pull_node->pos.y += dif.y;
            pull_node->pos.z += dif.z;
        }
        clamp_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            mathutil_mtxA_from_mtx(clamp_joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            len = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (len > 0.0004f) {
                len = mathutil_sqrt(0.0004f / len);
                clamp_node->pos.x = target.x + dif.x * len;
                clamp_node->pos.y = target.y + dif.y * len;
                clamp_node->pos.z = target.z + dif.z * len;
                clamp_node->prev = clamp_node->pos;
            }
        }
        accessory_calc_all_velocities(acc);
        for (copy_index = 0, copy_node = acc->nodes; copy_index < acc->node_count; copy_index++, copy_node++) {
            dst = &accessory_saved_node_pos[copy_index];
            *dst = copy_node->pos;
        }
        accessory_skin(acc);
    }
}

void accessory_init_falcon_front_u(Accessory *acc) {
    u32 in_block;
    AccessoryNode *base;
    u32 block_start;
    AccessoryNode *block_node;
    u32 other_in_block;
    u32 i;
    AccessoryNode *node;
    AccessoryNode *other;
    u32 j;
    AccessoryNode *node_a;
    AccessoryNode *node_b;
    u8 changed;
    f32 new_weight;
    u16 limit;

    if (acc == NULL) {
        return;
    }

    accessory_init_nodes(acc);

    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        accessory_swap_fixed_flag_weight_first(node);
    }

    limit = 10000;
    do {
        i = 0;
        changed = 0;
        for (; i < acc->link_count; i++) {
            node_a = acc->links[i].a;
            node_b = acc->links[i].b;
            if (node_a->weight >= 0.0f && node_b->weight < 0.0f) {
                if (node_a->weight < FLT_EPSILON) {
                    new_weight = -2.0f;
                } else {
                    new_weight = 2.0f * -node_a->weight;
                }
                if (node_a->weight > -1.0000001f || new_weight > node_b->weight) {
                    node_b->weight = new_weight;
                }
            } else if (node_b->weight >= 0.0f && node_a->weight < 0.0f) {
                if (node_b->weight < FLT_EPSILON) {
                    new_weight = -2.0f;
                } else {
                    new_weight = 2.0f * -node_b->weight;
                }
                if (node_b->weight > -1.0000001f || new_weight > node_a->weight) {
                    node_a->weight = new_weight;
                }
            }
        }
        for (i = 0; i < acc->link_count; i++) {
            node_a = acc->links[i].a;
            node_b = acc->links[i].b;
            if (node_a->weight < -1.0000001f) {
                node_a->weight = -node_a->weight;
                changed = 1;
            } else if (node_b->weight < -1.0000001f) {
                node_b->weight = -node_b->weight;
                changed = 1;
            }
        }
    } while (changed && limit-- != 0);

    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        other = &acc->nodes[i] + 1;
        for (j = i + 1; j < acc->node_count; j++, other++) {
            if (node->pos.y > other->pos.y) {
                accessory_swap(node, other, sizeof(AccessoryNode));
            }
        }
    }

    base = acc->nodes;
    for (block_start = 0; block_start < acc->node_count; block_start += 4, base += 4) {
        in_block = 0;
        block_node = base;
        for (; in_block < 4; in_block++, block_node++) {
            for (other_in_block = in_block + 1; other_in_block < 4; other_in_block++) {
                if (base->pos.z > block_node->pos.z) {
                    accessory_swap(base, block_node, sizeof(AccessoryNode));
                }
            }
        }
    }
}
void accessory_update_falcon_front_u(Accessory *self) {
    if (self != 0) {
        if (self->model != 0) {
            av_disp_get_effective_vertices(self->model);
            if (self->flags & ACCESSORY_RESTART) {
                AccessoryNode *item;
                u32 i;

                self->flags &= ~ACCESSORY_RESTART;
                mathutil_mtxA_from_mtx(self->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]].mtx);
                mathutil_mtxA_push();
                item = self->nodes;
                i = 0;
                while (i < self->node_count) {
                    mathutil_mtxA_peek();
                    mathutil_mtxA_tf_point(&item->rest, &item->pos);
                    i++;
                    item++;
                }
                mathutil_mtx_stack_drop();
            }

            {
                Vec3 *src;
                u32 j;
                AccessoryNode *dst = self->nodes;
                j = 0;
                src = accessory_saved_node_pos;
                while (j < self->node_count) {
                    dst->pos = src[j];
                    dst->pos.y -= 0.0001;
                    j++;
                    dst++;
                }
            }

            {
                u32 k;
                AccessoryNode *dst = self->nodes;
                for (k = 0; k < self->node_count; k++) {
                    dst->vel.x = dst->pos.x - dst->prev.x;
                    dst->vel.y = dst->pos.y - dst->prev.y;
                    dst->vel.z = dst->pos.z - dst->prev.z;
                    dst++;
                }
            }

            {
                ModelVertex *base = av_disp_get_effective_vertices(self->model);
                AccessoryNode *entry;
                int m;
                u32 n;
                u8 *p;

                mathutil_mtxA_from_mtx(self->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]].mtx);
                entry = self->nodes;
                n = 0;
                while (n < self->node_count) {
                    p = (u8 *)entry;
                    for (m = 0; m < entry->vertex_count; m++) {
                        mathutil_mtxA_rigid_inv_tf_point(&entry->pos, &base[((AccessoryNode *)p)->vertices[0]].pos);
                        p += 2;
                    }
                    n++;
                    entry++;
                }
            }
        }
    }
}

void accessory_init_james_hair(Accessory *list) {
    u32 i;
    AccessoryNode *fixed_node;
    AccessoryNode *node;
    u32 groups;
    u32 n;
    f32 neg;

    if (list == NULL) {
        return;
    }
    accessory_init_nodes(list);

    fixed_node = list->nodes;
    for (i = 0; i < list->node_count; i++, fixed_node++) {
        if (fixed_node->flags & ACCESSORY_NODE_FIXED) {
            fixed_node->weight = -1.0f;
            fixed_node->flags = 0;
        } else {
            fixed_node->weight = 0.0f;
            fixed_node->flags = ACCESSORY_NODE_FIXED;
        }
    }

    /* move entries with bit 0 set to the front */
    node = list->nodes;
    for (i = 0; i < list->node_count; i++, node++) {
        AccessoryNode *fixed_other = list->nodes + i + 1;
        u32 j;
        for (j = i + 1; j < list->node_count; j++, fixed_other++) {
            if (!(node->flags & ACCESSORY_NODE_FIXED) && (fixed_other->flags & ACCESSORY_NODE_FIXED)) {
                accessory_swap(node, fixed_other, sizeof(AccessoryNode));
            }
        }
    }

    /* within equal flags, sort by pos.z descending */
    node = list->nodes;
    for (i = 0; i < list->node_count; i++, node++) {
        AccessoryNode *other = list->nodes + i + 1;
        u32 other_index;
        for (other_index = i + 1; other_index < list->node_count; other_index++, other++) {
            if (node->flags == other->flags && node->pos.z < other->pos.z) {
                accessory_swap(node, other, sizeof(AccessoryNode));
            }
        }
    }

    /* spread the unset values of each group of three over (-1, 0] */
    groups = (list->node_count - 1) / 3;
    for (i = 0; i < groups; i++) {
        neg = -(f32)i;
        for (n = 0; n < 3; n++) {
            if (FLT_EPSILON + list->nodes[i * 3 + n].weight < 0.0f) {
                list->nodes[i * 3 + n].weight = neg / groups;
            }
        }
    }
    list->nodes[groups * 3].weight = -1.0f;
}

/* Moves a JAMES_HAIR strand: free nodes fall but stay within 1 cm of their rest place and outside the head, and
 * each group of three moves as one. */
void accessory_update_james_hair(Accessory *acc) {
    AccessoryNode *falling_node;
    u32 falling_index;
    AccessoryNode *fixed_node;
    f32 head_len_sq;
    f32 head_scale;
    u32 group_index;
    AccessoryNode *moved_node;
    u32 moved_index;
    AccessoryNode *group;
    AccessoryNode *node;
    u32 i;
    SkeletonJoint *base;
    ModelVertex *vertices;
    Vec3 sphere_center, offset, rest_pos;
    f32 vel_scale;
    f32 len, scale;
    f32 dx, dy, dz;
    f32 limit;
    if (acc && acc->model) {
        av_disp_get_effective_vertices(acc->model);
        if (acc->flags & ACCESSORY_RESTART) {
            acc->flags &= ~ACCESSORY_RESTART;
            mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
            mathutil_mtxA_push();
            node = acc->nodes;
            for (i = 0; i < acc->node_count; i++, node++) {
                mathutil_mtxA_peek();
                mathutil_mtxA_tf_point(&node->rest, &node->pos);
            }
            mathutil_mtx_stack_drop();
        }
        falling_node = acc->nodes;
        for (falling_index = 0; falling_index < acc->node_count; falling_index++, falling_node++) {
            if (!(falling_node->flags & ACCESSORY_NODE_FIXED)) {
                falling_node->prev = falling_node->pos;
                falling_node->pos.x += falling_node->vel.x;
                falling_node->pos.y += falling_node->vel.y;
                falling_node->pos.z += falling_node->vel.z;
                falling_node->pos.y = falling_node->pos.y - 0.0013611111376020642;
                falling_node->vel.y -= 0.0027222224f;
            }
        }
        {
            u32 k;
            base = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            fixed_node = acc->nodes;
            for (k = 0; k < acc->node_count; k++, fixed_node++) {
                mathutil_mtxA_from_mtx(base->mtx);
                mathutil_mtxA_push();
                if (fixed_node->flags & ACCESSORY_NODE_FIXED) {
                    mathutil_mtxA_peek();
                    mathutil_mtxA_tf_point(&fixed_node->rest, &fixed_node->pos);
                }
                mathutil_mtx_stack_drop();
            }
        }
        {
            u32 k;
            AccessoryNode *pull_node;
            SkeletonJoint *base_joint;
            base_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            pull_node = acc->nodes;
            limit = 0.0001f;
            for (k = 0; k < acc->node_count; k++, pull_node++) {
                mathutil_mtxA_from_mtx(base_joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &rest_pos);
                dx = pull_node->pos.x - rest_pos.x;
                offset.x = dx;
                dy = pull_node->pos.y - rest_pos.y;
                offset.y = dy;
                dz = pull_node->pos.z - rest_pos.z;
                offset.z = dz;
                len = mathutil_sum_of_sq_3(dx, dy, dz);
                if (len > limit) {
                    scale = mathutil_sqrt(limit / len);
                    pull_node->pos.x = rest_pos.x + offset.x * scale;
                    pull_node->pos.y = rest_pos.y + offset.y * scale;
                    pull_node->pos.z = rest_pos.z + offset.z * scale;
                    pull_node->prev = pull_node->pos;
                }
            }
        }
        {
            static const Vec3 zero = {0.0f, 0.0f, 0.0f};
            SkeletonJoint *joints = acc->owner->slots[ROB_BODY].skeleton->joints;
            sphere_center = zero;
            mathutil_mtxA_from_mtx(joints[BODY_JOINT_K_KAO].mtx);
            mathutil_mtxA_translate_z(0.049f);
            mathutil_mtxA_tf_point(&sphere_center, &sphere_center);
        }
        {
            u32 k;
            AccessoryNode *pull_node;
            base = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            pull_node = acc->nodes;
            for (k = 0; k < acc->node_count; k++, pull_node++) {
                if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                    offset.x = pull_node->pos.x - sphere_center.x;
                    offset.y = pull_node->pos.y - sphere_center.y;
                    offset.z = pull_node->pos.z - sphere_center.z;
                    head_len_sq = mathutil_sum_of_sq_3(offset.x, offset.y, offset.z);
                    if (head_len_sq < 0.0025000002f) {
                        head_scale = 0.05f / mathutil_sqrt(head_len_sq);
                        pull_node->pos.x = sphere_center.x + offset.x * head_scale;
                        pull_node->pos.y = sphere_center.y + offset.y * head_scale;
                        pull_node->pos.z = sphere_center.z + offset.z * head_scale;
                    }
                }
            }
        }
        group = acc->nodes;
        for (group_index = 0; group_index < (acc->node_count - 1) / 3; group_index++, group += 3) {
            mathutil_mtxA_from_mtx(base->mtx);
            mathutil_mtxA_tf_point(&group->rest, &offset);
            group->prev = offset;
            offset.x = group->pos.x - offset.x;
            offset.y = group->pos.y - offset.y;
            offset.z = group->pos.z - offset.z;
            mathutil_mtxA_from_mtx(base->mtx);
            mathutil_mtxA_tf_point(&group[1].rest, &group[1].pos);
            group[1].pos.x += offset.x;
            group[1].pos.y += offset.y;
            group[1].pos.z += offset.z;
            mathutil_mtxA_from_mtx(base->mtx);
            mathutil_mtxA_tf_point(&group[2].rest, &group[2].pos);
            group[2].pos.x += offset.x;
            group[2].pos.y += offset.y;
            group[2].pos.z += offset.z;
            group->prev = group->pos;
            group[1].prev = group[1].pos;
            group[2].prev = group[2].pos;
        }
        group->prev = group->pos;
        vel_scale = -0.125f;
        moved_node = acc->nodes;
        for (moved_index = 0; moved_index < acc->node_count; moved_index++, moved_node++) {
            moved_node->vel.x = (vel_scale / moved_node->weight) * (moved_node->pos.x - moved_node->prev.x);
            moved_node->vel.y = (vel_scale / moved_node->weight) * (moved_node->pos.y - moved_node->prev.y);
            moved_node->vel.z = (vel_scale / moved_node->weight) * (moved_node->pos.z - moved_node->prev.z);
        }
        vertices = av_disp_get_effective_vertices(acc->model);
        mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
        {
            AccessoryNode *pull_node;
            s32 link_index;
            u32 k;
            u16 *link;
            pull_node = acc->nodes;
            for (k = 0; k < acc->node_count; k++, pull_node++) {
                link = (u16 *)pull_node;
                for (link_index = 0; link_index < pull_node->vertex_count; link++, link_index++) {
                    mathutil_mtxA_rigid_inv_tf_point(&pull_node->pos, &vertices[link[2]].pos);
                }
            }
        }
    }
}

/* Builds JAMES_JACKET: sorts the nodes into four kinds by pinning and side, orders each edge, and links
 * neighbours. */
void accessory_init_james_jacket(Accessory *acc) {
    u32 i, j, k, pairs, columns;
    AccessoryNode *node, *other, *first_top, *first_side, *after_edge, *last;

    if (acc != 0) {
        accessory_init_nodes(acc);

        {
            AccessoryNode *initial_p;
            for (i = 0, initial_p = acc->nodes; i < acc->node_count; i++, initial_p++) {
                if (initial_p->flags & ACCESSORY_NODE_FIXED) {
                    initial_p->flags = 0;
                    if (initial_p->pos.x > 0.015) {
                        initial_p->weight = -0.5f;
                        initial_p->kind = 1;
                    } else {
                        initial_p->weight = -1.0f;
                        initial_p->kind = 2;
                    }
                } else {
                    initial_p->weight = 0.0f;
                    initial_p->flags = ACCESSORY_NODE_FIXED;
                    if (initial_p->pos.x > 0.045) {
                        initial_p->kind = 0;
                    } else {
                        initial_p->kind = 3;
                    }
                }
            }
        }

        {
            AccessoryNode *first_e;
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                for (j = i + 1, first_e = &acc->nodes[i] + 1; j < acc->node_count; j++, first_e++) {
                    if (node->kind > first_e->kind) {
                        accessory_swap(node, first_e, sizeof(AccessoryNode));
                    }
                }
            }
        }

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            for (j = i + 1, other = &acc->nodes[i] + 1; j < acc->node_count; j++, other++) {
                if (node->kind == other->kind && node->pos.z < other->pos.z) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            for (j = i + 1, other = &acc->nodes[i] + 1; j < acc->node_count; j++, other++) {
                if (node->kind == other->kind) {
                    if (node->pos.z > 0.0f && other->pos.z > 0.0f) {
                        if (node->pos.y > other->pos.y) {
                            accessory_swap(node, other, sizeof(AccessoryNode));
                        }
                    } else {
                        /* Reload once for both negative-side tests, as retail does. */
                        f32 negative_zero = 0.0f;
                        if (node->pos.z < negative_zero && other->pos.z < negative_zero) {
                            if (node->pos.y < other->pos.y) {
                                accessory_swap(node, other, sizeof(AccessoryNode));
                            }
                        }
                    }
                }
            }
        }

        first_side = acc->nodes;
        first_top = first_side;
        for (k = 0; k < acc->node_count; k++) {
            if (first_top->kind == 1) {
                break;
            }
            first_top++;
        }
        for (k = 0; k < acc->node_count; k++) {
            if (first_side->kind == 3) {
                break;
            }
            first_side++;
        }
        first_top->weight = first_side->weight;
        first_top->flags = first_side->flags;
        first_top->rest = first_side->rest;
        first_top->pos = first_side->pos;
        first_top->prev = first_side->prev;

        after_edge = acc->nodes;
        for (k = 0; k < acc->node_count; k++) {
            if (after_edge->kind == 2) {
                break;
            }
            after_edge += 1;
        }
        last = &acc->nodes[acc->node_count - 1];
        after_edge--;
        after_edge->weight = last->weight;
        after_edge->flags = last->flags;
        after_edge->rest = last->rest;
        after_edge->pos = last->pos;
        after_edge->prev = last->prev;

        columns = acc->node_count >> 2;
        acc->link_count = columns * 3 + (columns - 1) * 4;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0xDF0);

        pairs = 0;
        for (i = 0, node = acc->nodes; i < acc->node_count - 1; i++, node++) {
            if (node->kind == node[1].kind) {
                (*(acc->links + pairs)).a = node;
                (*(acc->links + pairs)).b = node + 1;
                (*(acc->links + pairs)).length = accessory_calc_node_dist_sq(node, (node + 1));
                pairs++;
            }
        }
        for (i = 0, node = acc->nodes; i < acc->node_count - columns; i++, node++) {
            (*(acc->links + pairs)).a = node;
            (*(acc->links + pairs)).b = node + columns;
            (*(acc->links + pairs)).length = accessory_calc_node_dist_sq(node, (node + columns));
            pairs++;
        }
    }
}

void accessory_update_james_jacket(Accessory *acc) {
    u32 clamp_idx;
    u32 link_index;
    Vec3 delta;
    u32 move_idx;
    Vec3 dif;
    u32 speed_index;
    AccessoryNode *speed_node;
    AccessoryLink *link;
    Vec3 target;
    AccessoryNode *clamp_node;
    Vec3 random;
    SkeletonJoint *joint;
    AccessoryNode *a;
    AccessoryNode *move_node;
    AccessoryNode *b;
    f32 len;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x;
                move_node->pos.y += move_node->vel.y * -move_node->weight;
                move_node->pos.z += move_node->vel.z;
                accessory_apply_node_gravity(&move_node->pos, &move_node->vel);
            }
        }
        accessory_place_fixed_nodes(acc);
        for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
            a = link->a;
            b = link->b;
            if (a && b) {
                len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                if (len - 0.0001f > link->length)
                    accessory_restore_link_length(a, b, link, &len, &delta);
            }
        }
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            len = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (len > 0.000225f) {
                len = mathutil_sqrt(0.000225f / len);
                clamp_node->pos.x = target.x + dif.x * len;
                clamp_node->pos.y = target.y + dif.y * len;
                clamp_node->pos.z = target.z + dif.z * len;
                clamp_node->prev = clamp_node->pos;
            }
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            accessory_get_random_vec(&random);
            speed_node->vel.x *= 0.2;
            speed_node->vel.y *= 0.2;
            speed_node->vel.z *= 0.2;
            speed_node->vel.x += 0.8 * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y += 0.8 * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z += 0.8 * (speed_node->pos.z - speed_node->prev.z);
            speed_node->vel.x += 0.5 * random.x;
            speed_node->vel.y += 0.5 * random.y;
            speed_node->vel.z += 0.5 * random.z;
        }
        accessory_skin(acc);
    }
}

/* How many columns of nodes an accessory has: 13, or fewer for a rob at lod 2.
 * REVIEW NOTE: inferred, no retail name shows it, but six functions make this choice (accessory_init_arrow_mant,
 * accessory_update_arrow_mant,
 * accessory_init_guster_jacket_o, accessory_init_sherlok_mant_u, accessory_update_sherlok_mant_u and
 * accessory_init_sherlok_mant_o), and all six match through this one helper. In accessory_init_guster_jacket_o
 * and accessory_init_arrow_mant the count takes the register of a returned value, which the choice written in place does not. */
static inline u32 accessory_get_column_num(Rob *owner, s32 few) {
    return owner->lod == 2 ? few : 13;
}

static inline void accessory_swap_fixed_flag(AccessoryNode *node) {
    if (node->flags & ACCESSORY_NODE_FIXED) {
        node->flags = 0;
        node->weight = -1.0f;
    } else {
        node->flags = ACCESSORY_NODE_FIXED;
        node->weight = 0.0f;
    }
}

/* Builds the cape ARROW_MANT: sorts the nodes into rows and columns, pinned row first, and links neighbours. */
void accessory_init_arrow_mant(Accessory *rope) {
    u32 i;
    u32 other_column;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *row_nodes;
    AccessoryNode *node;
    s32 last;
    u32 column;
    u32 j;
    AccessoryNode *other;
    u32 link_index;
    u32 rows;
    u32 cols;

    if (rope == NULL) {
        return;
    }
    cols = accessory_get_column_num(rope->owner, 7);
    accessory_init_nodes(rope);

    for (i = 0, node = rope->nodes; i < rope->node_count; i++, node++) {
        accessory_swap_fixed_flag(node);
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == 0 && b->flags != 0) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.x < b->pos.x) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = &rope->nodes[3]; i < cols; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols; j++, b++) {
            if (a->pos.z > b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    row_nodes = rope->nodes;
    for (i = 0; i < rope->node_count; i++) {
        if (row_nodes->flags != 0 && row_nodes[1].flags == 0) {
            break;
        }
        row_nodes++;
    }
    row_nodes++;

    rows = (rope->node_count - (row_nodes - rope->nodes)) / cols;
    for (j = 0; j < rows; j++) {
        for (column = 0; column < (s32)cols; column++) {
            row_nodes[column].weight = -(f32)(j + 1) / (rows + 1);
        }
        for (column = 0, node = row_nodes; column < cols; column++, node++) {
            for (other_column = column + 1, other = node + 1; other_column < cols; other_column++, other++) {
                if (node->pos.z > other->pos.z) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }
        row_nodes += (s32)cols;
    }

    rows = (rope->node_count - 3) / cols;
    rope->link_count = rows * (cols - 1) + (rows - 1) * cols + (cols - 1) * 2;
    rope->links = alloc_zeroed_from_heap(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0xF31);

    last = cols - 1;
    for (i = 0, link_index = 0, a = &rope->nodes[3]; i < last; i++, a++) {
        rope->links[link_index].a = a;
        rope->links[link_index].b = a + (s32)cols + 1;
        rope->links[link_index].length = accessory_calc_node_dist_sq(rope->links[link_index].a, rope->links[link_index].b);
        link_index++;
    }
    for (i = 0, a = &rope->nodes[3]; i < last; i++, a++) {
        rope->links[link_index].a = a + 1;
        rope->links[link_index].b = a + (s32)cols;
        rope->links[link_index].length = accessory_calc_node_dist_sq(rope->links[link_index].a, rope->links[link_index].b);
        link_index++;
    }
    for (i = 3, a = &rope->nodes[3]; i < rope->node_count - 1; i++, a++) {
        if ((i - 2) % cols != 0) {
            rope->links[link_index].a = a;
            rope->links[link_index].b = a + 1;
            rope->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 1));
            link_index++;
        }
    }
    for (i = 3, a = &rope->nodes[3]; i < rope->node_count - cols; i++, a++) {
        rope->links[link_index].a = a;
        rope->links[link_index].b = a + cols;
        rope->links[link_index].length = accessory_calc_node_dist_sq(a, (a + cols));
        link_index++;
    }
}

#define LINKFIX { \
 f32 inv; \
 f32 r; \
 f32 wa; \
 inv = mathutil_rsqrt_and_sqrt(len, &len); \
 r = mathutil_sqrt(link->length); \
 len = inv * (len - r); \
 psvec_scale(&delta, len, &delta); \
 wa = a->weight; \
 r = 1.0f / (wa + b->weight); \
 psvec_scale_add(&a->pos, &delta, -wa * r, &a->pos); \
 psvec_scale_add(&b->pos, &delta, b->weight * r, &b->pos); \
}

static inline f32 accessory_randf(f32 scale) {
 return scale * RAND01();
}

/* Moves the cape ARROW_MANT: gravity, link lengths, the spheres of the body, and a wind that depends on the
 * pilot's motion; then recomputes the normals and skins the model. */
void accessory_update_arrow_mant(Accessory *acc) {
    u32 link_index;
    f32 start_weight;
    u32 pull_idx;
    Vec3 delta;
    u32 speed_index;
    f32 len;
    AccessoryLink *link;
    AccessoryNode *speed_node;
    s32 passes;
    ModelVertex *vertices;
    AccessoryNode *a;
    Vec3 random;
    AccessoryNode *b;
    u32 move_idx;
    s32 wind_index;
    Vec3 moved;
    AccessoryNode *move_node;
    f32 gravity;
    Vec3 push;
    Rob *rob;
    f32 end_weight;
    AccessoryNode *wind_node;
    Vec3 target;
    s32 columns;
    s32 pass;
    AccessoryNode *pull_node;
    if (acc && acc->model) {
        av_disp_get_effective_vertices(acc->model);
        columns = accessory_get_column_num(acc->owner, 7);
        if (acc->flags & ACCESSORY_RESTART) {
            acc->flags &= ~ACCESSORY_RESTART;
            accessory_reset_nodes_to_joint(acc);
        }
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                gravity = 0.0027222224f;
                move_node->pos.y -= 0.5 * gravity;
                move_node->vel.y -= gravity;
                if (move_node->pos.y < 0.01f) {
                    move_node->flags |= ACCESSORY_NODE_ON_GROUND;
                    psvec_scale_add(&move_node->pos, &move_node->vel, 0.03f, &move_node->pos);
                } else {
                    move_node->flags &= ~ACCESSORY_NODE_ON_GROUND;
                    psvec_add(&move_node->pos, &move_node->vel, &move_node->pos);
                }
            }
        }
        accessory_place_fixed_nodes(acc);
        passes = (acc->owner->lod == 2) ? 2 : 4;
        for (pass = 0; pass < passes; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    f32 y;
                    psvec_sub(&a->pos, &b->pos, &delta);
                    len = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
                    if (len - 0.0001f > link->length)
                        LINKFIX
                    if (len + 0.001f < link->length && (s32)link_index < (columns - 1) * 2)
                        LINKFIX
                    if ((y = a->pos.y) < 0.01f || b->pos.y < 0.01f) {
                        if (y < 0.01f)
                            a->pos.y = 0.01f;
                        if (b->pos.y < 0.01f)
                            b->pos.y = 0.01f;
                        psvec_sub(&a->pos, &b->pos, &delta);
                        len = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
                        LINKFIX
                    }
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.115f, 0.0f, 0.0f, 0.020164002f, 0.142f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KOSI, 0.0f, 0.0f, 0.0f, 0.017160999f, 0.131f);
            if (acc->owner->lod == 2) {
                accessory_push_nodes_from_sphere_sq_skip_first_quarter(acc, BODY_JOINT_C_MOMO_R, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
                accessory_push_nodes_from_sphere_sq_skip_first_quarter(acc, BODY_JOINT_C_MOMO_L, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
                accessory_push_nodes_from_sphere_sq_skip_first_quarter(acc, BODY_JOINT_SUNE_R, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
                accessory_push_nodes_from_sphere_sq_skip_first_quarter(acc, BODY_JOINT_SUNE_R, 0.2f, 0.0f, 0.0f, 0.040000003f, 0.2f);
                accessory_push_nodes_from_sphere_sq_skip_first_quarter(acc, BODY_JOINT_SUNE_L, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
                accessory_push_nodes_from_sphere_sq_skip_first_quarter(acc, BODY_JOINT_SUNE_L, 0.2f, 0.0f, 0.0f, 0.040000003f, 0.2f);
            } else {
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.298f, 0.0f, 0.0f, 0.0225f, 0.15f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.298f, 0.0f, 0.0f, 0.0225f, 0.15f);
            }
        }
        if (strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "CAR_SEL") == 0 ||
            strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_WAIT") == 0) {
            for (wind_index = 0, wind_node = acc->nodes; wind_index < acc->node_count; wind_index++, wind_node++) {
                if (wind_index >= 3) {
                    s32 column = (wind_index - 3) % columns;
                    end_weight = 0.2f + (0.8f * column) / 9.0f;
                    start_weight = 0.2f + (0.8f * (columns - column)) / 9.0f;
                } else {
                    start_weight = 0.0f;
                }
                wind_node->vel.x *= 0.8;
                wind_node->vel.y *= 0.8;
                wind_node->vel.z *= 0.8;
                wind_node->vel.x += 0.2 * (wind_node->pos.x - wind_node->prev.x);
                wind_node->vel.y += 0.2 * (wind_node->pos.y - wind_node->prev.y);
                wind_node->vel.z += 0.2 * (wind_node->pos.z - wind_node->prev.z);
                wind_node->vel.x -= start_weight * accessory_randf(0.0012f);
                wind_node->vel.y += start_weight * (accessory_randf(0.0048f) - 0.001f);
                wind_node->vel.z +=
                    start_weight *
                    (0.0006f * mathutil_sin((-32768.0f + (65536.0f * ((wind_index + game_frame_count) % 39)) / 39.0f)));
                wind_node->vel.z += end_weight * (0.0012f * rand_unit());
                wind_node->vel.y += end_weight * (0.002f * rand_unit());
                wind_node->vel.x +=
                    end_weight *
                    (0.0006f * mathutil_sin((-32768.0f + (65536.0f * ((wind_index + game_frame_count) % 29)) / 29.0f)));
            }
        } else {
            if (game_frame_count % 60 < 20) {
                rob = acc->owner;
                mathutil_mtxA_from_mtx(rob->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
                mathutil_mtxA_push();
                for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
                    if (!(pull_node->flags & ACCESSORY_NODE_ON_GROUND)) {
                        mathutil_mtxA_peek();
                        mathutil_mtxA_tf_point(&pull_node->rest, &target);
                        psvec_sub(&pull_node->pos, &target, &push);
                        mathutil_vec_normalize_len(&push);
                        psvec_scale_add(&pull_node->vel, &push, -0.001f, &pull_node->vel);
                    }
                }
                mathutil_mtx_stack_drop();
            }
            for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
                accessory_get_random_vec(&random);
                psvec_scale(&speed_node->vel, 0.55f, &speed_node->vel);
                psvec_sub(&speed_node->pos, &speed_node->prev, &moved);
                psvec_scale_add(&speed_node->vel, &moved, 0.4f, &speed_node->vel);
                if (speed_node->flags & ACCESSORY_NODE_ON_GROUND) {
                    psvec_scale_add(&speed_node->vel, &random, 0.1f, &speed_node->vel);
                } else {
                    psvec_scale_add(&speed_node->vel, &random, 0.5f, &speed_node->vel);
                }
            }
        }
        accessory_calc_normals(acc, columns);
        vertices = av_disp_get_effective_vertices(acc->model);
        rob = acc->owner;
        mathutil_mtxA_from_mtx(rob->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
        rope_skin(acc, vertices);
    }
}

#undef LINKFIX

void accessory_init_shadow_mant(Accessory *acc) {
    u32 i;
    u32 j;
    u32 other_column;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *other;
    u32 node_count;
    u32 rows;
    u32 row;
    u32 link_index;
    AccessoryNode *node;

    if (acc != NULL) {
        accessory_init_nodes(acc);

        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag(node);
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count; i++, a++) {
            b = &acc->nodes[i] + 1;
            for (j = i + 1; j < acc->node_count; j++, b++) {
                if (a->flags == 0 && b->flags != 0) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count; i++, a++) {
            b = &acc->nodes[i] + 1;
            for (j = i + 1; j < acc->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = acc->nodes; i < 9; i++, a++) {
            for (j = i + 1, b = a + 1; j < 9; j++, b++) {
                if (a->pos.z > b->pos.z) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = acc->nodes;
        node_count = acc->node_count;
        for (i = 0; i < node_count; i++, a++) {
            if (a->flags != 0 && a[1].flags == 0) {
                break;
            }
        }
        a++;
        rows = (node_count - (a - acc->nodes)) / 9;

        for (row = 0; row < rows; row++, a += 9) {
            for (i = 0; i < 9; i++) {
                a[i].weight = -(f32)(row + 1) / (rows + 1);
            }
            b = a;
            for (i = 0; i < 9; i++, b++) {
                for (other_column = i + 1, other = b + 1; other_column < 9; other_column++, other++) {
                    if (b->pos.z > other->pos.z) {
                        accessory_swap(b, other, sizeof(AccessoryNode));
                    }
                }
            }
        }

        acc->link_count = (acc->node_count / 9) * 8 + (acc->node_count / 9 - 1) * 9;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 4277);

        link_index = 0;
        a = acc->nodes;
        for (i = 0; i < acc->node_count - 1; i++, a++) {
            if ((i + 1) % 9 != 0) {
                acc->links[link_index].a = a;
                acc->links[link_index].b = a + 1;
                acc->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 1));
                link_index++;
            }
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count - 9; i++, a++) {
            acc->links[link_index].a = a;
            acc->links[link_index].b = a + 9;
            acc->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 9));
            link_index++;
        }
    }
}

/* Moves the cape SHADOW_MANT: gravity, link lengths, the floor, the spheres of the body, and a wind that depends
 * on the pilot's motion; then recomputes the normals and skins the model. */
void accessory_update_shadow_mant(Accessory *acc) {
    u32 wind_index;
    ModelVertex *vertices;
    u32 link_index;
    u32 pass;
    AccessoryLink *link;
    AccessoryNode *a;
    u32 speed_index;
    AccessoryNode *speed_node;
    u32 pull_idx;
    AccessoryNode *pull_node;
    SkeletonJoint *joint;
    AccessoryNode *b;
    AccessoryNode *wind_node;
    Rob *owner;
    Vec3 delta;
    Vec3 random;
    Vec3 push;
    Vec3 target;
    f32 len;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (pass = 0; pass < 4; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    f32 y;
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    if ((y = a->pos.y) < 0.0f || b->pos.y < 0.0f) {
                        if (y < 0.0f)
                            a->pos.y = 1e-5f;
                        if (b->pos.y < 0.0f)
                            b->pos.y = 1e-5f;
                        len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    }
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.115f, 0.0f, 0.0f, 0.020164002f, 0.142f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KOSI, 0.0f, 0.0f, 0.0f, 0.017160999f, 0.131f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
        }
        if (strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_DEC") != 0 &&
            strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "WIN_1ST") != 0) {
            for (wind_index = 0, wind_node = acc->nodes; wind_index < acc->node_count; wind_index++, wind_node++) {
                f32 start_weight, end_weight;
                u32 column;
                column = wind_index % 9;
                end_weight = 0.2f + (0.8f * column) / 9.0f;
                start_weight = 0.2f + (0.8f * (9 - column)) / 9.0f;
                wind_node->vel.x *= 0.8;
                wind_node->vel.y *= 0.8;
                wind_node->vel.z *= 0.8;
                wind_node->vel.x += 0.2 * (wind_node->pos.x - wind_node->prev.x);
                wind_node->vel.y += 0.2 * (wind_node->pos.y - wind_node->prev.y);
                wind_node->vel.z += 0.2 * (wind_node->pos.z - wind_node->prev.z);
                wind_node->vel.x -= start_weight * accessory_randf(0.0012f);
                wind_node->vel.y += start_weight * accessory_randf(0.0028f);
                wind_node->vel.z +=
                    start_weight *
                    (0.0006f * mathutil_sin(((-32768.0f) + (65536.0f * ((wind_index + game_frame_count) % 39)) / 39.0f)));
                wind_node->vel.z += end_weight * accessory_randf(0.0012f);
                wind_node->vel.y += end_weight * accessory_randf(0.0023f);
                wind_node->vel.x +=
                    end_weight *
                    (0.0006f * mathutil_sin(((-32768.0f) + (65536.0f * ((wind_index + game_frame_count) % 29)) / 29.0f)));
            }
        } else {
            if (game_frame_count % 60 < 20) {
                owner = acc->owner;
                joint = &owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
                for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
                    mathutil_mtxA_from_mtx(joint->mtx);
                    mathutil_mtxA_tf_point(&pull_node->rest, &target);
                    push.x = pull_node->pos.x - target.x;
                    push.y = pull_node->pos.y - target.y;
                    push.z = pull_node->pos.z - target.z;
                    mathutil_vec_normalize_len(&push);
                    pull_node->vel.x -= 0.001f * push.x;
                    pull_node->vel.y -= 0.001f * push.y;
                    pull_node->vel.z -= 0.001f * push.z;
                }
            }
            for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
                accessory_get_random_vec(&random);
                speed_node->vel.x *= 0.8;
                speed_node->vel.y *= 0.8;
                speed_node->vel.z *= 0.8;
                speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
                speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
                speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
                speed_node->vel.x += 0.5 * random.x;
                speed_node->vel.y += 0.5 * random.y;
                speed_node->vel.z += 0.5 * random.z;
            }
        }
        accessory_calc_normals(acc, 9);
        vertices = av_disp_get_effective_vertices(acc->model);
        owner = acc->owner;
        mathutil_mtxA_from_mtx(owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
        rope_skin(acc, vertices);
    }
}

void accessory_init_boss_mant(Accessory *acc) {
    u32 i;
    u32 j;
    u32 other_column;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *other;
    u32 node_count;
    u32 rows;
    u32 row;
    u32 link_index;
    AccessoryNode *node;

    if (acc != NULL) {
        accessory_init_nodes(acc);

        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag(node);
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count; i++, a++) {
            b = &acc->nodes[i] + 1;
            for (j = i + 1; j < acc->node_count; j++, b++) {
                if (a->flags == 0 && b->flags != 0) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count; i++, a++) {
            b = &acc->nodes[i] + 1;
            for (j = i + 1; j < acc->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = acc->nodes; i < 9; i++, a++) {
            for (j = i + 1, b = a + 1; j < 9; j++, b++) {
                if (a->pos.z > b->pos.z) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = acc->nodes;
        node_count = acc->node_count;
        for (i = 0; i < node_count; i++, a++) {
            if (a->flags != 0 && a[1].flags == 0) {
                break;
            }
        }
        a++;
        rows = (node_count - (a - acc->nodes)) / 9;

        for (row = 0; row < rows; row++, a += 9) {
            for (i = 0; i < 9; i++) {
                a[i].weight = -(f32)(row + 1) / (rows + 1);
            }
            b = a;
            for (i = 0; i < 9; i++, b++) {
                for (other_column = i + 1, other = b + 1; other_column < 9; other_column++, other++) {
                    if (b->pos.z > other->pos.z) {
                        accessory_swap(b, other, sizeof(AccessoryNode));
                    }
                }
            }
        }

        acc->link_count = (acc->node_count / 9) * 8 + (acc->node_count / 9 - 1) * 9;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 4596);

        link_index = 0;
        a = acc->nodes;
        for (i = 0; i < acc->node_count - 1; i++, a++) {
            if ((i + 1) % 9 != 0) {
                acc->links[link_index].a = a;
                acc->links[link_index].b = a + 1;
                acc->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 1));
                link_index++;
            }
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count - 9; i++, a++) {
            acc->links[link_index].a = a;
            acc->links[link_index].b = a + 9;
            acc->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 9));
            link_index++;
        }
    }
}

/* Moves the cape BOSS_MANT with the steps of accessory_update_shadow_mant and its own spheres. */
void accessory_update_boss_mant(Accessory *acc) {
    u32 wind_index;
    ModelVertex *vertices;
    u32 link_index;
    u32 pass;
    AccessoryLink *link;
    AccessoryNode *a;
    u32 speed_index;
    AccessoryNode *speed_node;
    u32 pull_idx;
    AccessoryNode *pull_node;
    SkeletonJoint *joint;
    AccessoryNode *b;
    AccessoryNode *wind_node;
    Rob *owner;
    Vec3 delta;
    Vec3 random;
    Vec3 push;
    Vec3 target;
    f32 len;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (pass = 0; pass < 4; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    f32 y;
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    if ((y = a->pos.y) < 0.0f || b->pos.y < 0.0f) {
                        if (y < 0.0f)
                            a->pos.y = 1e-5f;
                        if (b->pos.y < 0.0f)
                            b->pos.y = 1e-5f;
                        len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    }
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.115f, 0.0f, 0.0f, 0.020164002f, 0.142f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KOSI, 0.0f, 0.0f, 0.0f, 0.017160999f, 0.131f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.027f, 0.0f, 0.0f, 0.021904001f, 0.148f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.141f, 0.0f, 0.0f, 0.028900001f, 0.17f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.027f, 0.0f, 0.0f, 0.021904001f, 0.148f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.141f, 0.0f, 0.0f, 0.028900001f, 0.17f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.298f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.298f, 0.0f, 0.0f, 0.010000001f, 0.1f);
        }
        if (strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "CAR_SEL") == 0 ||
            strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_WAIT_01") == 0 ||
            strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_WAIT") == 0) {
            for (wind_index = 0, wind_node = acc->nodes; wind_index < acc->node_count; wind_index++, wind_node++) {
                f32 start_weight, end_weight;
                u32 column;
                column = wind_index % 9;
                end_weight = 0.2f + (0.8f * column) / 9.0f;
                start_weight = 0.2f + (0.8f * (9 - column)) / 9.0f;
                wind_node->vel.x *= 0.8;
                wind_node->vel.y *= 0.8;
                wind_node->vel.z *= 0.8;
                wind_node->vel.x += 0.2 * (wind_node->pos.x - wind_node->prev.x);
                wind_node->vel.y += 0.2 * (wind_node->pos.y - wind_node->prev.y);
                wind_node->vel.z += 0.2 * (wind_node->pos.z - wind_node->prev.z);
                wind_node->vel.x -= start_weight * accessory_randf(0.0012f);
                wind_node->vel.y += start_weight * accessory_randf(0.0028f);
                wind_node->vel.z +=
                    start_weight *
                    (0.0006f * mathutil_sin(((-32768.0f) + (65536.0f * ((wind_index + game_frame_count) % 39)) / 39.0f)));
                wind_node->vel.z += end_weight * accessory_randf(0.0012f);
                wind_node->vel.y += end_weight * accessory_randf(0.0023f);
                wind_node->vel.x +=
                    end_weight *
                    (0.0006f * mathutil_sin(((-32768.0f) + (65536.0f * ((wind_index + game_frame_count) % 29)) / 29.0f)));
            }
        } else {
            if (game_frame_count % 90 < 20) {
                owner = acc->owner;
                joint = &owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
                for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
                    mathutil_mtxA_from_mtx(joint->mtx);
                    mathutil_mtxA_tf_point(&pull_node->rest, &target);
                    push.x = pull_node->pos.x - target.x;
                    push.y = pull_node->pos.y - target.y;
                    push.z = pull_node->pos.z - target.z;
                    mathutil_vec_normalize_len(&push);
                    pull_node->vel.x -= 0.001f * push.x;
                    pull_node->vel.y -= 0.001f * push.y;
                    pull_node->vel.z -= 0.001f * push.z;
                }
            }
            for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
                accessory_get_random_vec(&random);
                speed_node->vel.x *= 0.8;
                speed_node->vel.y *= 0.8;
                speed_node->vel.z *= 0.8;
                speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
                speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
                speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
                speed_node->vel.x += 0.5 * random.x;
                speed_node->vel.y += 0.5 * random.y;
                speed_node->vel.z += 0.5 * random.z;
            }
        }
        accessory_calc_normals(acc, 9);
        vertices = av_disp_get_effective_vertices(acc->model);
        owner = acc->owner;
        mathutil_mtxA_from_mtx(owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
        rope_skin(acc, vertices);
    }
}

/* rel/main_rel/globals.h: inlined above */

/* rel/main_rel/cloth.h: inlined above */

void accessory_init_boss_eri(Accessory *acc) {
    u32 i;
    u32 j;
    u32 n;
    u32 count;
    AccessoryNode *a;
    AccessoryNode *b;
    AccessoryNode *last_fixed;
    AccessoryNode *next;

    if (acc == NULL) {
        return;
    }
    accessory_init_nodes(acc);

    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        if (a->flags & ACCESSORY_NODE_FIXED) {
            a->weight = -1.0f;
            a->flags = 0;
        } else {
            a->weight = 0.0f;
            a->flags = ACCESSORY_NODE_FIXED;
        }
    }

    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = acc->nodes + i + 1; j < acc->node_count; j++, b++) {
            if ((a->flags & ACCESSORY_NODE_FIXED) && !(b->flags & ACCESSORY_NODE_FIXED)) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = acc->nodes + i + 1; j < acc->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.z > b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = acc->nodes + i + 1; j < acc->node_count; j++, b++) {
            if (a->flags == b->flags) {
                if (a->pos.y < b->pos.y && a->pos.z > 0.0f && b->pos.z > 0.0f) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                } else if (a->pos.y > b->pos.y && a->pos.z < 0.0f && b->pos.z < 0.0f) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }
    }

    n = acc->node_count / 2;
    acc->link_count = (((n - 1)) << 1) + n;
    acc->links = alloc_zeroed_from_heap(__OSCurrHeap, (acc->link_count * sizeof(AccessoryLink)), "accessory.c", 0x1330);

    count = 0;
    for (i = 0, a = acc->nodes; i < acc->node_count - 1; i++, a++) {
        if (a->flags == a[1].flags) {
            acc->links[count].a = a;
            acc->links[count].b = a + 1;
            acc->links[count].length = accessory_calc_node_dist_sq(a, (a + 1));
            count++;
        }
    }

    a = acc->nodes;
    for (i = 0, last_fixed = a; i < acc->node_count; i++, last_fixed++) {
        if (last_fixed->flags != last_fixed[1].flags) {
            next = last_fixed + 1;
            break;
        }
    }

    for (i = 0; i < acc->node_count; i++, a++, next++) {
        acc->links[count].a = a;
        acc->links[count].b = next;
        acc->links[count].length = accessory_calc_node_dist_sq(a, next);
        count++;
        if (a->flags != a[1].flags) {
            return;
        }
    }
}

void accessory_update_boss_eri(Accessory *acc) {
    u32 link_index;
    f32 len;
    Vec3 delta;
    u32 clamp_idx;
    AccessoryLink *link;
    AccessoryNode *clamp_node;
    AccessoryNode *a;
    SkeletonJoint *joint;
    u32 move_idx;
    AccessoryNode *move_node;
    Vec3 dif;
    Vec3 target;
    AccessoryNode *b;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.y += move_node->vel.y - 0.0013611111376020642;
                move_node->vel.y -= 0.0027222224f;
            }
        }
        accessory_place_fixed_nodes(acc);
        for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
            a = link->a;
            b = link->b;
            if (a && b) {
                len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                if (len - 0.0001f > link->length)
                    accessory_restore_link_length(a, b, link, &len, &delta);
            }
        }
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            len = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (len > 0.0004f) {
                len = mathutil_sqrt(0.0004f / len);
                clamp_node->pos.x = target.x + dif.x * len;
                clamp_node->pos.y = target.y + dif.y * len;
                clamp_node->pos.z = target.z + dif.z * len;
                clamp_node->prev = clamp_node->pos;
            }
        }
        accessory_calc_all_velocities(acc);
        accessory_skin(acc);
    }
}

void accessory_init_guster_jacket_o(Accessory *rope) {
    u32 i;
    u32 column;
    AccessoryNode *a;
    AccessoryNode *n;
    u32 row_index;
    AccessoryNode *b;
    u32 k;
    u32 rows;
    s32 cols;

    if (rope == NULL) {
        return;
    }
    cols = accessory_get_column_num(rope->owner, 9);
    accessory_init_nodes(rope);

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        if (a->flags & ACCESSORY_NODE_FIXED) {
            a->flags = 0;
            a->weight = -1.0f;
        } else {
            a->flags = ACCESSORY_NODE_FIXED;
            a->weight = 0.0f;
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (row_index = i + 1, b = &rope->nodes[i] + 1; row_index < rope->node_count; row_index++, b++) {
            if (a->pos.x < b->pos.x) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    rows = rope->node_count / cols;
    for (i = 0, a = rope->nodes; i < rows; i++, a += cols) {
        for (row_index = 0, b = a; row_index < cols; row_index++, b++) {
            for (column = row_index + 1, n = b + 1; column < cols; column++, n++) {
                if (b->pos.z > n->pos.z) {
                    accessory_swap(b, n, sizeof(AccessoryNode));
                }
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rows; i++, a += cols) {
        for (row_index = 0, b = a; row_index < cols; row_index++, b++) {
            for (column = row_index + 1, n = b + 1; column < cols; column++, n++) {
                if (b->pos.z > 0.0f && n->pos.z > 0.0f && b->pos.y < n->pos.y) {
                    accessory_swap(b, n, sizeof(AccessoryNode));
                } else if (b->pos.z <= 0.0f && n->pos.z <= 0.0f && b->pos.y > n->pos.y) {
                    accessory_swap(b, n, sizeof(AccessoryNode));
                }
            }
        }
    }

    rows = rope->node_count / cols;
    for (i = 0, a = rope->nodes; i < rows; i++, a += cols) {
        for (row_index = 0, b = a; row_index < cols; row_index++, b++) {
            if (b->flags & ACCESSORY_NODE_FIXED) {
                b->weight = 0.0f;
            } else {
                b->weight = (i + 1) / (f32)rows;
                b->weight *= -(1.0 - 0.8 * mathutil_sin(32768.0f * row_index / 12.0f));
            }
        }
    }

    rows = rope->node_count / cols;
    rope->link_count = rows * (cols - 1) + (rows - 1) * cols;
    rope->links = alloc_zeroed_from_heap(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x143E);

    for (i = 0, k = 0, a = rope->nodes; i < rope->node_count - 1; i++, a++) {
        if ((i + 1) % cols != 0) {
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = accessory_calc_node_dist_sq(a, (a + 1));
            k++;
        }
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - cols; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + (u32)cols;
        rope->links[k].length = accessory_calc_node_dist_sq(a, (a + (u32)cols));
        k++;
    }
}

/* Moves GUSTER_JACKET_O: free nodes fall, links are solved heaviest first, the spheres of the body push nodes out,
 * and random motion is added. */
void accessory_update_guster_jacket_o(Accessory *acc) {
    Vec3 delta;
    Vec3 noise;
    f32 distance;
    u32 k;
    AccessoryNode *points;
    SkeletonJoint *joint;
    AccessoryLink **sorted;
    f32 *weights;
    Accessory *obj = acc;
    AccessoryNode *integrationPoint;
    u32 i;
    AccessoryLink *link;
    u32 pass;
    AccessoryNode *finalPoint;
    AccessoryLink **cursor;
    u32 iterations;
    AccessoryNode *a;
    AccessoryNode *b;
    u32 j;
    if (obj != 0) {
        if (obj->model != 0) {
            accessory_restart(obj);
            integrationPoint = obj->nodes;
            for (i = 0; i < obj->node_count; i++, integrationPoint++) {
                AccessoryNode *free_node = integrationPoint;
                if (!(free_node->flags & ACCESSORY_NODE_FIXED)) {
                    free_node->prev = free_node->pos;
                    free_node->pos.x += free_node->vel.x;
                    free_node->pos.y += free_node->vel.y;
                    free_node->pos.z += free_node->vel.z;
                    free_node->pos.y -= 0.0013611111376020642;
                    free_node->vel.y -= 0.0027222224f;
                }
            }
            joint = &obj->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[obj->part]];
            points = obj->nodes;
            for (i = 0; i < obj->node_count; i++, points++) {
                mathutil_mtxA_from_mtx(joint->mtx);
                mathutil_mtxA_push();
                if (points->flags & ACCESSORY_NODE_FIXED) {
                    mathutil_mtxA_peek();
                    mathutil_mtxA_tf_point(&points->rest, &points->pos);
                }
                mathutil_mtx_stack_drop();
            }
            sorted = alloc_zeroed_from_heap(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink *), "accessory.c", 0x147C);
            weights = alloc_zeroed_from_heap(__OSCurrHeap, obj->link_count * sizeof(f32), "accessory.c", 0x147D);
            {
                f32 *weightcur;
                AccessoryLink **sortcur;
                u32 count;
                AccessoryLink *item;
                item = obj->links;
                sortcur = sorted;
                count = 0;
                weightcur = weights;
                for (; count < obj->link_count; count++, weightcur++, sortcur++, item++) {
                    *weightcur = item->a->weight + item->b->weight;
                    *sortcur = item;
                }
            }
            for (i = 0; i < obj->link_count; i++) {
                for (j = i; j < obj->link_count; j++) {
                    if (weights[i] < weights[j]) {
                        f32 swapped_weight = weights[i];
                        AccessoryLink *tmpLink;
                        weights[i] = weights[j];
                        weights[j] = swapped_weight;
                        tmpLink = sorted[i];
                        sorted[i] = sorted[j];
                        sorted[j] = tmpLink;
                    }
                }
            }
            if (obj->owner->lod == 2 || obj->owner->lod == 3) iterations = 2;
            else iterations = 4;
            for (pass = 0; pass < iterations; pass++) {
                cursor = sorted;
                for (i = 0; i < obj->link_count; i++, cursor++) {
                    link = *cursor;
                    a = link->a;
                    b = link->b;
                    if (a && b) {
                        f32 stretched;
                        psvec_sub(&a->pos, &b->pos, &delta);
                        distance = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
                        stretched = distance - 0.0001f;
                        if (stretched > link->length) {
                            f32 reciprocal = mathutil_rsqrt_and_sqrt(distance, &distance);
                            f32 rest_len = mathutil_sqrt(link->length);
                            f32 weight_b, weight_a;
                            f32 factor, share_a, share_b;
                            distance = reciprocal * (distance - rest_len);
                            psvec_scale(&delta, distance, &delta);
                            weight_a = a->weight;
                            weight_b = b->weight;
                            factor = 1.0f / (weight_a + weight_b);
                            share_a = -(weight_a * factor);
                            share_b = weight_b * factor;
                            psvec_scale_add(&a->pos, &delta, share_a, &a->pos);
                            psvec_scale_add(&b->pos, &delta, share_b, &b->pos);
                        }
                    }
                }
                if (obj->owner->lod == 2 || obj->owner->lod == 3) {
                    accessory_push_nodes_from_sphere(obj, BODY_JOINT_C_MUNE, 0.12f, 0.115f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x10, 0.12f, 0.0f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.07f, -0.037f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.09f, 0.077f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.112f, 0.18f, -0.013f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.07f, -0.037f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.09f, 0.077f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.112f, 0.18f, -0.013f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x13, 0.069f, 0.051f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x13, 0.065f, 0.183f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x18, 0.069f, 0.051f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x18, 0.065f, 0.183f, 0.0f, 0.0f);
                } else {
                    accessory_push_nodes_from_sphere(obj, BODY_JOINT_C_MUNE, 0.1f, 0.115f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x10, 0.1f, 0.0f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x10, 0.1f, 0.049f, -0.002f, 0.021f);
                    accessory_push_nodes_from_sphere(obj, 0x10, 0.1f, 0.049f, -0.002f, -0.021f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.06f, -0.037f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.07f, 0.027f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.075f, 0.077f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.085f, 0.119f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x12, 0.092f, 0.18f, -0.013f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.06f, -0.037f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.07f, 0.027f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.075f, 0.077f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.085f, 0.119f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x17, 0.092f, 0.18f, -0.013f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x13, 0.059f, 0.051f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x13, 0.059f, 0.115f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x13, 0.055f, 0.183f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x18, 0.059f, 0.051f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x18, 0.059f, 0.115f, 0.0f, 0.0f);
                    accessory_push_nodes_from_sphere(obj, 0x18, 0.055f, 0.183f, 0.0f, 0.0f);
                }
            }
            if (sorted) alloc_free_to_heap(__OSCurrHeap, sorted, "accessory.c", 0x14F8);
            if (weights) alloc_free_to_heap(__OSCurrHeap, weights, "accessory.c", 0x14F9);
            finalPoint = obj->nodes;
            {
                f64 damping = 0.8;
                f64 response = 0.2;
                f64 noiseScale = 0.5;
                for (k = 0; k < obj->node_count; k++, finalPoint++) {
                    AccessoryNode *free_node = finalPoint;
                    accessory_get_random_vec(&noise);
                    free_node->vel.x *= damping;
                    free_node->vel.y *= damping;
                    free_node->vel.z *= damping;
                    free_node->vel.x += response * (free_node->pos.x - free_node->prev.x);
                    free_node->vel.y += response * (free_node->pos.y - free_node->prev.y);
                    free_node->vel.z += response * (free_node->pos.z - free_node->prev.z);
                    free_node->vel.x += noiseScale * noise.x;
                    free_node->vel.y += noiseScale * noise.y;
                    free_node->vel.z += noiseScale * noise.z;
                }
            }
            accessory_write_vertices(obj);
        }
    }
}
void accessory_init_scarf_belt(Accessory *acc) {
    u32 i;
    u32 other_index;
    AccessoryNode *row;
    u32 link_index;
    u32 column;
    AccessoryNode *node;
    AccessoryNode *cell;
    AccessoryNode *other_right;
    u32 other_column;
    AccessoryNode *other_left;
    u32 j;
    AccessoryNode *other_cell;
    u32 rows;
    f32 value;

    if (acc != NULL) {
        accessory_init_nodes(acc);
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag(node);
        }

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            if (acc->owner->character == CHARA_GOROH || acc->owner->character == CHARA_DAIGOROH) {
                for (j = i + 1, other_left = &acc->nodes[i] + 1; j < acc->node_count; j++, other_left++) {
                    if (node->pos.x > other_left->pos.x) {
                        accessory_swap(node, other_left, sizeof(AccessoryNode));
                    }
                }
            } else {
                for (other_index = i + 1, other_right = &acc->nodes[i] + 1; other_index < acc->node_count; other_index++, other_right++) {
                    if (node->pos.x < other_right->pos.x) {
                        accessory_swap(node, other_right, sizeof(AccessoryNode));
                    }
                }
            }
        }

        rows = acc->node_count / 5;
        for (i = 0, row = acc->nodes; i < rows; i++, row += 5) {
            value = -(f32)i / (rows - 1);
            row[0].weight = value;
            row[1].weight = value;
            row[2].weight = value;
            row[3].weight = value;
            row[4].weight = value;
            for (column = 0, cell = row; column < 5; column++, cell++) {
                for (other_column = column + 1, other_cell = cell + 1; other_column < 5; other_column++, other_cell++) {
                    if (cell->pos.z > other_cell->pos.z) {
                        accessory_swap(cell, other_cell, sizeof(AccessoryNode));
                    }
                }
            }
        }

        acc->link_count = (acc->node_count / 5) * 4 + (acc->node_count / 5 - 1) * 5;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x1563);

        link_index = 0;
        for (i = 0, node = acc->nodes; i < acc->node_count - 1; i++, node++) {
            if ((i + 1) % 5 != 0) {
                acc->links[link_index].a = node;
                acc->links[link_index].b = node + 1;
                acc->links[link_index].length = accessory_calc_node_dist_sq(node, (node + 1));
                link_index++;
            }
        }

        for (i = 0, node = acc->nodes; i < acc->node_count - 5; i++, node++) {
            acc->links[link_index].a = node;
            acc->links[link_index].b = node + 5;
            acc->links[link_index].length = accessory_calc_node_dist_sq(node, (node + 5));
            link_index++;
        }
    }
}
/* Moves a scarf or belt: free nodes fall, links are pulled back to their length in four passes, the spheres of the
 * body push nodes out, and random wind is added. */
void accessory_update_scarf_belt(Accessory *acc) {
    SkeletonJoint *second_pull_joint;
    SkeletonJoint *first_pull_joint;
    AccessoryNode *a;
    Vec3 delta;
    Vec3 random;
    Vec3 first_target;
    Vec3 second_target;
    f32 len;
    AccessoryNode *move_node;
    u32 move_idx;
    AccessoryNode *fixed_node;
    SkeletonJoint *fixed_joint;
    u32 fixed_idx;
    AccessoryLink *link;
    s32 chara_id;
    u32 first_pull_idx;
    u32 second_pull_idx;
    AccessoryNode *second_pull_node;
    AccessoryNode *first_pull_node;
    u32 link_index;
    AccessoryNode *b;
    u32 vel_idx;
    AccessoryNode *vel_node;
    u32 pass;
    s32 chara_id2;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x;
                move_node->pos.y += move_node->vel.y;
                move_node->pos.z += move_node->vel.z;
                move_node->pos.y -= 0.5 * (9.8f / 60.0 / 60.0);
                move_node->vel.y -= 9.8f / 60.0f / 60.0f;
            }
        }
        fixed_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (fixed_idx = 0, fixed_node = acc->nodes; fixed_idx < acc->node_count; fixed_idx++, fixed_node++) {
            mathutil_mtxA_from_mtx(fixed_joint->mtx);
            mathutil_mtxA_push();
            if (fixed_node->flags & ACCESSORY_NODE_FIXED) {
                mathutil_mtxA_peek();
                mathutil_mtxA_tf_point(&fixed_node->rest, &fixed_node->pos);
            }
            mathutil_mtx_stack_drop();
        }
        for (pass = 0; pass < 4; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length) {
                        f32 inv;
                        f32 factor;
                        f32 weight_a;
                        f32 weight_b;
                        f32 share_a;
                        f32 share_b;
                        inv = mathutil_rsqrt_and_sqrt(len, &len);
                        factor = mathutil_sqrt(link->length);
                        len = inv * (len - factor);
                        delta.x *= len;
                        delta.y *= len;
                        delta.z *= len;
                        weight_a = a->weight;
                        weight_b = b->weight;
                        factor = 1.0f / (weight_a + weight_b);
                        share_a = weight_a * factor;
                        share_b = weight_b * factor;
                        a->pos.x -= delta.x * share_a;
                        a->pos.y -= delta.y * share_a;
                        a->pos.z -= delta.z * share_a;
                        b->pos.x += delta.x * share_b;
                        b->pos.y += delta.y * share_b;
                        b->pos.z += delta.z * share_b;
                    }
                }
            }
            chara_id = acc->owner->character;
            if (chara_id == CHARA_STEWART) {
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.09f, 0.115f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.074f, 0.117f, 0.0f, -0.048f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.074f, 0.117f, 0.0f, 0.048f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_UDE_R, 0.032f, 0.066f, -0.02f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_UDE_R, 0.032f, 0.099f, -0.02f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_UDE_R, 0.032f, 0.133f, -0.02f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_UDE_L, 0.032f, 0.066f, -0.05f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_UDE_L, 0.032f, 0.099f, -0.05f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_UDE_L, 0.032f, 0.133f, -0.05f, 0.0f);
            } else if (chara_id == CHARA_PRISIA) {
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.071f, 0.095f, -0.009f, 0.006f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.045f, 0.0f, 0.0f, 0.0f);
            } else if (chara_id == CHARA_DAI || chara_id == CHARA_SAN || chara_id == CHARA_GEN) {
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.1f, 0.044f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.072f, 0.097f, -0.015f, 0.114f);
            } else if (chara_id == CHARA_GOMA) {
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.311f, 0.039f, -0.221f, 0.0f);
            } else if (chara_id == CHARA_SHIO) {
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.538f, 0.081f, -0.47f, 0.0f);
            } else if (chara_id == CHARA_BLOOD) {
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.084f, 0.105f, -0.02f, 0.031f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MUNE, 0.084f, 0.106f, -0.02f, -0.031f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.1f, 0.0f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.1f, 0.0f, 0.0f, 0.0f);
            } else if (chara_id == CHARA_GOROH) {
                first_pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
                for (first_pull_idx = 0, first_pull_node = acc->nodes; first_pull_idx < 10;
                    first_pull_idx++, first_pull_node++) {
                    if (!(first_pull_node->flags & ACCESSORY_NODE_FIXED)) {
                        f32 dx, dy, dz;
                        mathutil_mtxA_from_mtx(first_pull_joint->mtx);
                        mathutil_mtxA_tf_point(&first_pull_node->rest, &first_target);
                        dx = 0.76 * (first_target.x - first_pull_node->pos.x);
                        dy = 0.76 * (first_target.y - first_pull_node->pos.y);
                        dz = 0.76 * (first_target.z - first_pull_node->pos.z);
                        first_pull_node->pos.x += dx;
                        first_pull_node->pos.y += dy;
                        first_pull_node->pos.z += dz;
                    }
                }
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_KOSI, 0.141f, 0.047f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_R, 0.108f, 0.0f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_R, 0.106f, 0.051f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_R, 0.105f, 0.086f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_L, 0.108f, 0.0f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_L, 0.106f, 0.051f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_L, 0.105f, 0.086f, 0.0f, 0.0f);
            } else if (chara_id == CHARA_DAIGOROH) {
                second_pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
                for (second_pull_idx = 0, second_pull_node = acc->nodes; second_pull_idx < 10;
                    second_pull_idx++, second_pull_node++) {
                    if (!(second_pull_node->flags & ACCESSORY_NODE_FIXED)) {
                        f32 dx, dy, dz;
                        mathutil_mtxA_from_mtx(second_pull_joint->mtx);
                        mathutil_mtxA_tf_point(&second_pull_node->rest, &second_target);
                        dx = 0.76 * (second_target.x - second_pull_node->pos.x);
                        dy = 0.76 * (second_target.y - second_pull_node->pos.y);
                        dz = 0.76 * (second_target.z - second_pull_node->pos.z);
                        second_pull_node->pos.x += dx;
                        second_pull_node->pos.y += dy;
                        second_pull_node->pos.z += dz;
                    }
                }
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_KOSI, 0.068f, 0.049f, 0.003f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_R, 0.066f, 0.0f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_R, 0.06f, 0.07f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_L, 0.066f, 0.0f, 0.0f, 0.0f);
                accessory_push_nodes_from_sphere(acc, BODY_JOINT_C_MOMO_L, 0.06f, 0.07f, 0.0f, 0.0f);
            }
        }
        for (vel_idx = 0, vel_node = acc->nodes; vel_idx < acc->node_count; vel_idx++, vel_node++) {
            accessory_get_random_vec(&random);
            vel_node->vel.x *= 0.8;
            vel_node->vel.y *= 0.8;
            vel_node->vel.z *= 0.8;
            vel_node->vel.x += 0.2 * (vel_node->pos.x - vel_node->prev.x);
            vel_node->vel.y += 0.2 * (vel_node->pos.y - vel_node->prev.y);
            vel_node->vel.z += 0.2 * (vel_node->pos.z - vel_node->prev.z);
            chara_id2 = acc->owner->character;
            if (chara_id2 == CHARA_GOROH || chara_id2 == CHARA_DAIGOROH) {
                vel_node->vel.x += PPC_FABS(random.x) * rand_unit();
                vel_node->vel.y += accessory_randf(0.0035f);
                vel_node->vel.z += PPC_FABS(random.z) * rand_unit();
            } else if (chara_id2 == CHARA_SHIO || chara_id2 == CHARA_DAI || chara_id2 == CHARA_GOMA ||
                chara_id2 == CHARA_SAN || chara_id2 == CHARA_GEN || chara_id2 == CHARA_PRISIA) {
                vel_node->vel.x += accessory_randf(0.001f);
                vel_node->vel.y += accessory_randf(0.0041f);
                vel_node->vel.z += 0.0f * rand_unit();
            } else {
                vel_node->vel.x += 0.5 * random.x;
                vel_node->vel.y += 0.5 * random.y;
                vel_node->vel.z += 0.5 * random.z;
            }
        }
        accessory_write_vertices(acc);
    }
}

void accessory_init_earring(Accessory *acc) {
    f32 inactive_value;
    f32 active_value;
    u32 i;
    AccessoryNode *node;

    if (acc != 0) {
        accessory_init_nodes(acc);
        active_value = -1.0f;
        inactive_value = 0.0f;
        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            if ((node->flags & 1) != 0) {
                node->flags = 0;
                node->weight = active_value;
            } else {
                node->flags = 1;
                node->weight = inactive_value;
                node->vel.x = inactive_value;
                node->vel.z = inactive_value;
            }
        }
    }
}

static inline void accessory_move_earring_node(AccessoryNode *node) {
    node->prev=node->pos;
    node->pos.x+=node->vel.x;
    node->pos.y+=node->vel.y;
    node->pos.z+=node->vel.z;
    node->pos.y-=0.0004083333412806193;
    node->vel.y-=0.0008166666825612386;
}

static inline void accessory_vec_div(Vec3 *v,u32 n) { v->x/=n; v->y/=n; v->z/=n; }

void accessory_update_earring(Accessory *acc) {
    ModelVertex *vertices;
    AccessoryNode *anchor;
    u32 i, j, n;
    AccessoryNode *node;
    SkeletonJoint *bone;
    Mtx matrix;
    Vec3 random;
    f64 spring, damping, noise;
    if (acc && acc->model) {
        vertices = av_disp_get_effective_vertices(acc->model);
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                accessory_move_earring_node(node);
            }
        }
        bone = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            if (node->flags & ACCESSORY_NODE_FIXED) {
                mathutil_mtxA_from_mtx(bone->mtx);
                mathutil_mtxA_tf_point(&node->rest, &node->pos);
                anchor = node;
            }
        }
        {
            Vec3 current;
            Vec3 original = {0.0f, 0.0f, 0.0f};
            Quat quat;
            Vec3 world_point;
            current = original;
            n = 0;
            mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                    current.x += node->pos.x;
                    current.y += node->pos.y;
                    current.z += node->pos.z;
                    n++;
                    mathutil_mtxA_tf_point(&node->rest, &world_point);
                    original.x += world_point.x;
                    original.y += world_point.y;
                    original.z += world_point.z;
                }
            }
            accessory_vec_div(&current, n);
            current.x -= anchor->pos.x;
            current.y -= anchor->pos.y;
            current.z -= anchor->pos.z;
            accessory_vec_div(&original, n);
            original.x -= anchor->pos.x;
            original.y -= anchor->pos.y;
            original.z -= anchor->pos.z;
            mathutil_vec_normalize_len(&current);
            mathutil_vec_normalize_len(&original);
            mathutil_quat_from_two_vecs(&quat, &original, &current);
            mathutil_mtxA_from_quat(&quat);
            mathutil_mtxA_to_mtx(matrix);
            mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++)
                if (!(node->flags & ACCESSORY_NODE_FIXED))
                    mathutil_mtxA_tf_point(&node->rest, &node->pos);
            mathutil_mtxA_from_identity();
            mathutil_mtxA_translate(&anchor->pos);
            mathutil_mtxA_mult_right(matrix);
            mathutil_mtxA_translate_xyz(-anchor->pos.x, -anchor->pos.y, -anchor->pos.z);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++)
                if (!(node->flags & ACCESSORY_NODE_FIXED))
                    mathutil_mtxA_tf_point(&node->pos, &node->pos);
            damping = 0.8;
            spring = 0.2;
            noise = 0.5;
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                accessory_get_random_vec(&random);
                node->vel.x *= damping;
                node->vel.y *= damping;
                node->vel.z *= damping;
                node->vel.x += spring * (node->pos.x - node->prev.x);
                node->vel.y += spring * (node->pos.y - node->prev.y);
                node->vel.z += spring * (node->pos.z - node->prev.z);
                node->vel.x += noise * random.x;
                node->vel.y += noise * random.y;
                node->vel.z += noise * random.z;
            }
            mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++)
                for (j = 0; j < node->vertex_count; j++)
                    mathutil_mtxA_rigid_inv_tf_point(&node->pos, &vertices[node->vertices[j]].pos);
        }
    }
}

void accessory_init_jody_hair(Accessory *acc) {
    f32 inactive_value;
    f32 active_value;
    u32 i;
    AccessoryNode *node;

    if (acc != 0) {
        accessory_init_nodes(acc);
        active_value = -1.0f;
        inactive_value = 0.0f;
        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            if ((node->flags & 1) != 0) {
                node->flags = 1;
                node->weight = active_value;
            } else {
                node->flags = 0;
                node->weight = inactive_value;
                node->vel.x = inactive_value;
                node->vel.z = inactive_value;
            }
        }
    }
}

/* FILE-SCOPE */ typedef f32 JodyHairMtx[3][4];

/* Moves a JODY_HAIR lock: it turns as a whole towards where its free nodes fell, and the spheres of the body push
 * it out. Does nothing in the winning scene. */
void accessory_update_jody_hair(Accessory *acc) {
    u32 i;
    SkeletonJoint *model;
    AccessoryNode *node;
    AccessoryNode *root;
    u32 cnt;
    f32 len;
    if (mode_current_submode != SMD_WIN_WINNING && acc && acc->model) {
        av_disp_get_effective_vertices(acc->model);
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                node->prev = node->pos;
                node->pos.x += node->vel.x;
                node->pos.y += node->vel.y;
                node->pos.z += node->vel.z;
                node->pos.y -= 0.5 * (9.8f / 60.0 / 60.0);
                node->vel.y -= 9.8f / 60.0f / 60.0f;
            }
        }
        model = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            if (node->flags & ACCESSORY_NODE_FIXED) {
                mathutil_mtxA_from_mtx(model->mtx);
                mathutil_mtxA_tf_point(&node->rest, &node->pos);
                root = node;
            }
        }
        {
            JodyHairMtx mtx;
            Vec3 sum;
            Vec3 lsum = {0.0f, 0.0f, 0.0f};
            Quat q;
            Vec3 world_point;
            Vec3 delta;
            Vec3 target;
            sum = lsum;
            cnt = 0;
            mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                    cnt++;
                    sum.x += node->pos.x;
                    sum.y += node->pos.y;
                    sum.z += node->pos.z;
                    mathutil_mtxA_tf_point(&node->rest, &world_point);
                    lsum.x += world_point.x;
                    lsum.y += world_point.y;
                    lsum.z += world_point.z;
                }
            }
            sum.x /= cnt;
            sum.y /= cnt;
            sum.z /= cnt;
            sum.x -= root->pos.x;
            sum.y -= root->pos.y;
            sum.z -= root->pos.z;
            lsum.x /= cnt;
            lsum.y /= cnt;
            lsum.z /= cnt;
            lsum.x -= root->pos.x;
            lsum.y -= root->pos.y;
            lsum.z -= root->pos.z;
            mathutil_vec_normalize_len(&sum);
            mathutil_vec_normalize_len(&lsum);
            mathutil_quat_from_two_vecs(&q, &lsum, &sum);
            mathutil_mtxA_from_quat(&q);
            mathutil_mtxA_to_mtx(mtx);
            mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                    mathutil_mtxA_tf_point(&node->rest, &node->pos);
                }
            }
            mathutil_mtxA_from_identity();
            mathutil_mtxA_translate(&root->pos);
            mathutil_mtxA_mult_right(mtx);
            mathutil_mtxA_translate_xyz(-root->pos.x, -root->pos.y, -root->pos.z);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                    mathutil_mtxA_tf_point(&node->pos, &node->pos);
                }
            }
            {
                Vec3 zero = {0.0f, 0.0f, 0.0f};
                sum = zero;
            }
            cnt = 0;
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                cnt++;
                sum.x += node->pos.x;
                sum.y += node->pos.y;
                sum.z += node->pos.z;
            }
            accessory_jody_hair_center.x = sum.x / cnt;
            accessory_jody_hair_center.y = sum.y / cnt;
            accessory_jody_hair_center.z = sum.z / cnt;
            model = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                mathutil_mtxA_from_mtx(model->mtx);
                mathutil_mtxA_tf_point(&node->rest, &target);
                len = accessory_calc_link_delta_len_sq(&node->pos, &target, &delta);
                if (len > 0.0036f) {
                    f32 s = mathutil_sqrt(0.0036f / len);
                    node->pos.x = target.x + delta.x * s;
                    node->pos.y = target.y + delta.y * s;
                    node->pos.z = target.z + delta.z * s;
                    node->prev = node->pos;
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.124f, 0.0f, 0.0f, 0.088f * 0.088f, 0.088f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.064f, 0.0f, 0.0f, 0.083f * 0.083f, 0.083f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.016f, 0.0f, 0.0f, 0.078f * 0.078f, 0.078f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.045f, 0.0f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.037f, 0.03f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.037f, 0.06f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.037f, 0.09f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.045f, 0.0f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.037f, 0.03f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.037f, 0.06f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.037f, 0.09f, 0.0f, 0.0f);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                node->vel.x *= 0.8;
                node->vel.y *= 0.8;
                node->vel.z *= 0.8;
                node->vel.x += 0.2 * (node->pos.x - node->prev.x);
                node->vel.y += 0.2 * (node->pos.y - node->prev.y);
                node->vel.z += 0.2 * (node->pos.z - node->prev.z);
            }
        }
        accessory_write_vertices(acc);
    }
}

void accessory_init_jody_hair_b(Accessory *acc) {
    f32 inactive_value;
    f32 active_value;
    u32 i;
    AccessoryNode *node;

    if (acc != 0) {
        accessory_init_nodes(acc);
        active_value = -1.0f;
        inactive_value = 0.0f;
        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            if ((node->flags & 1) != 0) {
                node->flags = 1;
                node->weight = active_value;
            } else {
                node->flags = 0;
                node->weight = inactive_value;
                node->vel.x = inactive_value;
                node->vel.z = inactive_value;
            }
        }
    }
}

/* accessory_update_jody_hair for the other kind of JODY_HAIR lock. */
void accessory_update_jody_hair_b(Accessory *acc) {
    u32 count;
    AccessoryNode *root;
    AccessoryNode *node;
    SkeletonJoint *bone;
    u32 i;
    u32 j;
    u32 nodeCount;
    f32 swing[3][4];
    f32 jointMtx[3][4];
    if (mode_current_submode != SMD_WIN_WINNING && acc && acc->model) {
        av_disp_get_effective_vertices(acc->model);
        for (i = 0, node = acc->nodes; i < (nodeCount = acc->node_count); i++, node++) {
            if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                node->prev = node->pos;
                node->pos.x += node->vel.x;
                node->pos.y += node->vel.y;
                node->pos.z += node->vel.z;
                node->pos.y -= 0.5 * (9.8f / 60.0 / 60.0);
                node->vel.y -= 9.8f / 60.0f / 60.0f;
            }
        }
        bone = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (i = 0, node = acc->nodes; i < nodeCount; i++, node++) {
            if (node->flags & ACCESSORY_NODE_FIXED) {
                mathutil_mtxA_from_mtx(bone->mtx);
                mathutil_mtxA_tf_point(&node->rest, &node->pos);
                mathutil_mtxA_from_identity();
                mathutil_mtxA_translate(&accessory_jody_hair_center);
                mathutil_mtxA_translate_xyz(-node->pos.x, -node->pos.y, -node->pos.z);
                mathutil_mtxA_mult_right(bone->mtx);
                mathutil_mtxA_to_mtx(jointMtx);
                root = node;
                node->pos = accessory_jody_hair_center;
                break;
            }
        }
        {
            Vec3 sum;
            Vec3 restSum = {0.0f, 0.0f, 0.0f};
            Quat q;
            Vec3 rest_point;
            Vec3 delta;
            Vec3 target;

            count = 0;
            sum = restSum;
            mathutil_mtxA_from_mtx(jointMtx);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                    count++;
                    sum.x += node->pos.x;
                    sum.y += node->pos.y;
                    sum.z += node->pos.z;
                    mathutil_mtxA_tf_point(&node->rest, &rest_point);
                    restSum.x += rest_point.x;
                    restSum.y += rest_point.y;
                    restSum.z += rest_point.z;
                }
            }
            sum.x /= count;
            sum.y /= count;
            sum.z /= count;
            sum.x -= root->pos.x;
            sum.y -= root->pos.y;
            sum.z -= root->pos.z;
            restSum.x /= count;
            restSum.y /= count;
            restSum.z /= count;
            restSum.x -= root->pos.x;
            restSum.y -= root->pos.y;
            restSum.z -= root->pos.z;
            mathutil_vec_normalize_len(&sum);
            mathutil_vec_normalize_len(&restSum);
            mathutil_quat_from_two_vecs(&q, &restSum, &sum);
            mathutil_mtxA_from_quat(&q);
            mathutil_mtxA_to_mtx(swing);
            mathutil_mtxA_from_mtx(jointMtx);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                    mathutil_mtxA_tf_point(&node->rest, &node->pos);
                }
            }
            mathutil_mtxA_from_identity();
            mathutil_mtxA_translate(&root->pos);
            mathutil_mtxA_mult_right(swing);
            mathutil_mtxA_translate_xyz(-root->pos.x, -root->pos.y, -root->pos.z);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                    mathutil_mtxA_tf_point(&node->pos, &node->pos);
                }
            }
            bone = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            for (j = 0, root = acc->nodes; j < acc->node_count; j++, root++) {
                f32 len;

                mathutil_mtxA_from_mtx(bone->mtx);
                mathutil_mtxA_tf_point(&root->rest, &target);
                len = accessory_calc_link_delta_len_sq(&root->pos, &target, &delta);
                if (len > (0.1f * 0.1f)) {
                    f32 scale = mathutil_sqrt((0.1f * 0.1f) / len);

                    root->pos.x = target.x + delta.x * scale;
                    root->pos.y = target.y + delta.y * scale;
                    root->pos.z = target.z + delta.z * scale;
                    root->prev = root->pos;
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.124f, 0.0f, 0.0f, 0.007744f, 0.088f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.064f, 0.0f, 0.0f, 0.0068889996f, 0.083f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.016f, 0.0f, 0.0f, 0.006084f, 0.078f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.045f, 0.0f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.037f, 0.03f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.037f, 0.06f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_L, 0.037f, 0.09f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.045f, 0.0f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.037f, 0.03f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.037f, 0.06f, 0.0f, 0.0f);
            accessory_push_whole_from_sphere(acc, BODY_JOINT_C_KATA_R, 0.037f, 0.09f, 0.0f, 0.0f);
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                node->vel.x *= 0.8;
                node->vel.y *= 0.8;
                node->vel.z *= 0.8;
                node->vel.x += 0.2 * (node->pos.x - node->prev.x);
                node->vel.y += 0.2 * (node->pos.y - node->prev.y);
                node->vel.z += 0.2 * (node->pos.z - node->prev.z);
            }
        }
        accessory_write_vertices(acc);
    }
}

void accessory_init_jack_hair(Accessory *acc) {
    AccessoryNode *depth_outer;
    u32 i;
    AccessoryNode *node;
    AccessoryNode *flag_outer;
    AccessoryNode *flag_inner;
    u32 idx;
    u32 j;
    u32 swap_idx;
    u32 n;
    AccessoryNode *depth_inner;
    u32 per;

    if (acc != NULL) {
        per = strstr(accessory_vtx_names[acc->part], "JACK__HAIR_MID_vtx") ? 4 : 3;
        accessory_init_nodes(acc);
        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag_weight_first(node);
        }
        i = 0;
        flag_outer = acc->nodes;
        for (; i < acc->node_count; i++, flag_outer++) {
            flag_inner = acc->nodes + i + 1;
            for (swap_idx = i + 1; swap_idx < acc->node_count; swap_idx++, flag_inner++) {
                if (!(flag_outer->flags & ACCESSORY_NODE_FIXED) && (flag_inner->flags & ACCESSORY_NODE_FIXED)) {
                    accessory_swap(flag_outer, flag_inner, sizeof(AccessoryNode));
                }
            }
        }
        i = 0;
        depth_outer = acc->nodes;
        for (; i < acc->node_count; i++, depth_outer++) {
            depth_inner = acc->nodes + i + 1;
            for (j = i + 1; j < acc->node_count; j++, depth_inner++) {
                if (depth_outer->flags == depth_inner->flags && depth_outer->pos.z > depth_inner->pos.z) {
                    accessory_swap(depth_outer, depth_inner, sizeof(AccessoryNode));
                }
            }
        }
        n = (acc->node_count - 1) / per;
        for (i = 0; i < n; i++) {
            for (j = 0; j < per; j++) {
                idx = i * per + j;
                if (FLT_EPSILON + acc->nodes[idx].weight < 0.0f) {
                    acc->nodes[idx].weight = -(f32)i / n;
                }
            }
        }
        acc->nodes[per * n].weight = -1.0f;
    }
}

/* the node and rope layouts of accessory_update_hige, which runs the same node loops */

/* Move each free node by its velocity, then step it and its velocity down by constants. */

static inline void accessory_move_free_nodes(Accessory *rope) {
    u32 i;
    AccessoryNode *n;

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        if (!(n->flags & ACCESSORY_NODE_FIXED)) {
            n->prev = n->pos;
            n->pos.x += n->vel.x;
            n->pos.y += n->vel.y;
            n->pos.z += n->vel.z;
            n->pos.y -= 0.0013611111376020642;
            n->vel.y -= 0.0027222224f;
        }
    }
}

/* Set each node's velocity to 0.8 times its move since the stored previous position. */

static inline void accessory_calc_node_velocities(Accessory *rope) {
    AccessoryNode *n;
    u32 i;

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        n->vel.x = 0.8f * (n->pos.x - n->prev.x);
        n->vel.y = 0.8f * (n->pos.y - n->prev.y);
        n->vel.z = 0.8f * (n->pos.z - n->prev.z);
    }
}

void accessory_update_jack_hair(Accessory *rope) {
    u32 i;
    AccessoryNode *node;
    SkeletonJoint *model;
    f32 scale;
    Vec3 delta;
    Vec3 world_point;

    if (rope != NULL && rope->model != NULL) {
        av_disp_get_effective_vertices(rope->model);
        strstr(accessory_vtx_names[rope->part], "JACK__HAIR_MID_vtx");
        if (rope->flags & ACCESSORY_RESTART) {
            rope->flags &= ~ACCESSORY_RESTART;
            accessory_reset_nodes_to_joint(rope);
        }

        accessory_move_free_nodes(rope);

        accessory_place_fixed_nodes(rope);

        node = rope->nodes;
        model = &rope->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[rope->part]];
        for (i = 0; i < rope->node_count; i++, node++) {
            if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                mathutil_mtxA_from_mtx(model->mtx);
                mathutil_mtxA_tf_point(&node->rest, &world_point);
                scale = -0.12f / node->weight;
                delta.x = scale * (world_point.x - node->pos.x);
                delta.y = 0.76 * (world_point.y - node->pos.y);
                delta.z = scale * (world_point.z - node->pos.z);
                node->pos.x += delta.x;
                node->pos.y += delta.y;
                node->pos.z += delta.z;
            }
        }

        accessory_calc_node_velocities(rope);

        accessory_skin(rope);
    }
}

/* (a - b) . (a - b): Super Monkey Ball's mathutil_vec_distance kernel without the sqrt. */

static inline f32 accessory_calc_link_len_sq(AccessoryLink *l) {
    return accessory_calc_node_dist_sq(l->a, l->b);
}

/* Builds one side of PLISIA_HAIR: orders the nodes along the fifteen "PLISIA_HAIR_L/R_n_vtx" marker models and
 * links them. */
void accessory_init_plisia_hair(Accessory *rope) {
    AccessoryNode swap_node;
    char name[32];
    u32 i;
    AccessoryNode *dst;
    int left;
    u32 j;
    u32 k;
    u32 m;
    AvModelArchive *list;
    AvModelEntry *model_entry;
    u32 *info;
    ModelVertex *vertex;
    AccessoryNode *n;
    AccessoryNode *node;

    if (rope != NULL) {
        left = ((intptr_t)strstr(accessory_vtx_names[rope->part], "PLISIA_HAIR_R_vtx")) == 0;
        accessory_init_nodes(rope);
        dst = rope->nodes;
        list = rope->owner->models[rope->owner->lod];
        if (list != NULL) {
            for (i = 1; i <= 15; i++) {
                if (left) {
                    sprintf(name, "PLISIA_HAIR_L_%d_vtx", i);
                } else {
                    sprintf(name, "PLISIA_HAIR_R_%d_vtx", i);
                }
                for (j = 0, model_entry = list->entries; j < list->count; j++, model_entry++) {
                    if (strcmp(model_entry->name, name) == 0) {
                        break;
                    }
                }
                info = av_disp_get_effective_header(model_entry->model);
                vertex = av_disp_get_effective_vertices(model_entry->model);
                for (k = 0; k < *info; k++, vertex++) {
                    if (vertex->flags & 1) {
                        for (m = 0, n = rope->nodes; m < rope->node_count; m++, n++) {
                            if (mathutil_vec_sq_distance(&n->pos, &vertex->pos) < 1e-7) {
                                for (node = rope->nodes; node != dst; node++) {
                                    if (mathutil_vec_sq_distance(&node->pos, &n->pos) < 1e-7) {
                                        break;
                                    }
                                }
                                if (node == dst) {
                                    swap_node = *dst;
                                    *dst = *n;
                                    *n = swap_node;
                                    dst++;
                                }
                            }
                        }
                    }
                }
            }
        }

        for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
            if (i < 12) {
                n->weight = -0.5f;
                n->flags = ACCESSORY_NODE_FIXED;
            } else {
                f32 t = (i / 6) / 17.0f;
                n->weight = -t * t;
                n->flags = 0;
            }
        }

        rope->spine_count = 15;
        rope->spine = alloc_zeroed_from_heap(__OSCurrHeap, rope->spine_count * sizeof(AccessoryNode), "accessory.c", 0x1A0C);
        {
            u32 seg;
            AccessoryNode *src;
            AccessoryNode *out;
            u32 idx;
            idx = 0;
            out = rope->spine;
            src = rope->nodes;
            for (seg = 0; seg < 15; seg++, out++, idx++, src += 6) {
                Vec3 sum = {0.0f, 0.0f, 0.0f};
                for (j = 0, node = src; j < 6; j++, node++) {
                    sum.x += node->pos.x;
                    sum.y += node->pos.y;
                    sum.z += node->pos.z;
                }
                sum.x /= 6.0f;
                sum.y /= 6.0f;
                sum.z /= 6.0f;
                out->pos = sum;
                out->rest = out->pos;
                if (idx == 0) {
                    out->weight = 0.0f;
                    out->flags = ACCESSORY_NODE_FIXED;
                } else {
                    out->weight = -0.7f * idx / rope->spine_count;
                    out->flags = 0;
                }
            }
            if (out - rope->spine != 15U) {
                OSPanic("accessory.c", 0x1A31, "stop..");
            }
        }

        rope->link_count = 14;
        rope->links = alloc_zeroed_from_heap(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x1A37);
        for (i = 0; i < 14; i++) {
            rope->links[i].a = &rope->spine[i];
            rope->links[i].b = &rope->spine[i + 1];
            rope->links[i].length = accessory_calc_link_len_sq(&rope->links[i]);
        }
    }
}

/* Moves PLISIA_HAIR: a spine of nodes falls and keeps its link lengths, and the hair is skinned around it. */
void accessory_update_plisia_hair(Accessory *rope) {
    Vec3 delta;
    Vec3 rest_point;
    Vec3 world_point;
    f32 len;
    SkeletonJoint *fixed_joint;
    u32 fixed_second_idx;
    u32 fixed_idx;
    u32 init_second_idx;
    u32 move_idx;
    u32 vel_idx;
    AccessoryNode *fixed_node;
    SkeletonJoint *column_joint;
    u32 pull_idx;
    SkeletonJoint *pull_joint;
    AccessoryNode *follow_node;
    AccessoryNode *fixed_second_node;
    AccessoryNode *init_second_node;
    u32 link_idx;
    AccessoryNode *first;
    u32 first_free_index;
    u32 column_idx;
    AccessoryNode *pull_node;
    u32 pass;
    AccessoryNode *vel_node;
    AccessoryNode *b;
    u32 follow_idx;
    AccessoryNode *a;
    AccessoryNode *move_node;
    AccessoryNode *init_node;
    AccessoryNode *column_node;
    SkeletonJoint *init_joint;
    AccessoryLink *link;
    u32 init_idx;
    f32 scale;

    if (rope != NULL && rope->model != NULL) {
        av_disp_get_effective_vertices(rope->model);
        strstr(accessory_vtx_names[rope->part], "JACK__HAIR_MID_vtx");
        if (rope->flags & ACCESSORY_RESTART) {
            rope->flags &= ~ACCESSORY_RESTART;
            init_joint = &rope->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[rope->part]];
            for (init_idx = 0, init_node = rope->nodes; init_idx < rope->node_count; init_idx++, init_node++) {
                mathutil_mtxA_from_mtx(init_joint->mtx);
                mathutil_mtxA_tf_point(&init_node->rest, &init_node->pos);
            }
            for (init_second_idx = 0, init_second_node = rope->spine; init_second_idx < rope->spine_count;
                init_second_idx++, init_second_node++) {
                mathutil_mtxA_from_mtx(init_joint->mtx);
                mathutil_mtxA_tf_point(&init_second_node->rest, &init_second_node->pos);
            }
        }

        for (move_idx = 0, move_node = rope->spine; move_idx < rope->spine_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x;
                move_node->pos.y += move_node->vel.y;
                move_node->pos.z += move_node->vel.z;
                move_node->pos.y -= 0.0013611111376020642;
                move_node->vel.y -= 0.0027222224f;
            }
        }

        fixed_joint = &rope->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[rope->part]];
        for (fixed_idx = 0, fixed_node = rope->nodes; fixed_idx < rope->node_count; fixed_idx++, fixed_node++) {
            if (fixed_node->flags & ACCESSORY_NODE_FIXED) {
                mathutil_mtxA_from_mtx(fixed_joint->mtx);
                mathutil_mtxA_tf_point(&fixed_node->rest, &fixed_node->pos);
            }
        }
        for (fixed_second_idx = 0, fixed_second_node = rope->spine; fixed_second_idx < rope->spine_count;
            fixed_second_idx++, fixed_second_node++) {
            if (fixed_second_node->flags & ACCESSORY_NODE_FIXED) {
                mathutil_mtxA_from_mtx(fixed_joint->mtx);
                mathutil_mtxA_tf_point(&fixed_second_node->rest, &fixed_second_node->pos);
            }
        }

        for (pass = 0; pass < 4; pass++) {
            for (link_idx = 0, link = rope->links; link_idx < rope->link_count; link_idx++, link++) {
                a = link->a;
                b = link->b;
                if (a != NULL && b != NULL) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length) {
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    }
                    if (len - 0.001f < link->length) {
                        if (a->pos.y < 0.0f) {
                            a->pos.y = 1e-5f;
                        }
                        if (b->pos.y < 0.0f) {
                            b->pos.y = 1e-5f;
                        }
                        len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    }
                }
            }
        }

        pull_joint = &rope->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[rope->part]];
        for (pull_idx = 0, pull_node = rope->spine; pull_idx < rope->spine_count; pull_idx++, pull_node++) {
            if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                mathutil_mtxA_from_mtx(pull_joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &world_point);
                scale = (f32)pull_idx / rope->spine_count;
                scale = 1.0f - scale;
                rest_point.x = (world_point.x - pull_node->pos.x) * (0.2f * scale * (1.0f + pull_node->weight));
                rest_point.y = (world_point.y - pull_node->pos.y) * (0.2f * scale * (1.0f + pull_node->weight));
                rest_point.z = (world_point.z - pull_node->pos.z) * (0.2f * scale * (1.0f + pull_node->weight));
                pull_node->pos.x += rest_point.x;
                pull_node->pos.y += rest_point.y;
                pull_node->pos.z += rest_point.z;
            }
        }

        column_joint = &rope->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[rope->part]];
        first = rope->nodes;
        for (first_free_index = 0; first_free_index < rope->node_count; first_free_index++, first++) {
            if (!(first->flags & ACCESSORY_NODE_FIXED)) {
                break;
            }
        }
        column_node = rope->spine;
        column_node++;
        for (column_idx = 0; column_idx < 14; column_idx++, first += 6, column_node++) {
            mathutil_mtxA_from_mtx(column_joint->mtx);
            mathutil_mtxA_tf_point(&column_node->rest, &rest_point);
            delta.x = column_node->pos.x - rest_point.x;
            delta.y = column_node->pos.y - rest_point.y;
            delta.z = column_node->pos.z - rest_point.z;
            for (follow_idx = 0, follow_node = first; follow_idx < 6; follow_idx++, follow_node++) {
                mathutil_mtxA_from_mtx(column_joint->mtx);
                mathutil_mtxA_tf_point(&follow_node->rest, &rest_point);
                follow_node->pos.x = rest_point.x + delta.x;
                follow_node->pos.y = rest_point.y + delta.y;
                follow_node->pos.z = rest_point.z + delta.z;
            }
        }

        for (vel_idx = 0, vel_node = rope->spine; vel_idx < rope->spine_count; vel_idx++, vel_node++) {
            vel_node->vel.x = vel_node->pos.x - vel_node->prev.x;
            vel_node->vel.y = vel_node->pos.y - vel_node->prev.y;
            vel_node->vel.z = vel_node->pos.z - vel_node->prev.z;
            vel_node->vel.x *= 0.9f;
            vel_node->vel.z *= 0.9f;
            if (vel_node->vel.y > 0.0f) {
                vel_node->vel.y *= 0.8f;
            }
        }

        accessory_skin(rope);
    }
}

void accessory_init_hige(Accessory *acc) {

    u32 i;
    AccessoryNode *a;
    u32 j;
    AccessoryNode *b;
    s32 flag;
    u32 n;
    u32 idx;

    if (acc != NULL) {
        flag = strstr(accessory_vtx_names[acc->part], "EAD_HIGE_R_vtx") != 0;
        accessory_init_nodes(acc);
        a = acc->nodes;
        for (i = 0; i < acc->node_count; i++, a++) {
            if (a->flags & ACCESSORY_NODE_FIXED) {
                a->weight = -1.0f;
                a->flags = 0;
            } else {
                a->weight = 0.0f;
                a->flags = ACCESSORY_NODE_FIXED;
            }
        }
        i = 0;
        a = acc->nodes;
        for (; i < acc->node_count; i++, a++) {
            b = acc->nodes + i + 1;
            for (j = i + 1; j < acc->node_count; j++, b++) {
                if (!(a->flags & ACCESSORY_NODE_FIXED) && (b->flags & ACCESSORY_NODE_FIXED)) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }
        i = 0;
        a = acc->nodes;
        for (; i < acc->node_count; i++, a++) {
            if (flag) {
                b = acc->nodes + i + 1;
                for (j = i + 1; j < acc->node_count; j++, b++) {
                    if (a->flags == b->flags && a->pos.y < b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    }
                }
            } else {
                b = acc->nodes + i + 1;
                for (j = i + 1; j < acc->node_count; j++, b++) {
                    if (a->flags == b->flags && a->pos.y > b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }
        n = (acc->node_count - 1) / 4;
        for (i = 0; i < n; i++) {
            for (j = 0; j < 4; j++) {
                idx = i * 4 + j;
                if (FLT_EPSILON + acc->nodes[idx].weight < 0.0f) {
                    acc->nodes[idx].weight = -accessory_pow_int(i, 2.0f);
                    acc->nodes[idx].weight /= accessory_pow_int(n, 2.0f);
                    acc->nodes[idx].weight *= 0.75f;
                    acc->nodes[idx].weight -= 0.25f;
                }
            }
        }
        acc->nodes[n * 4].weight = -1.0f;
    }
}

void accessory_update_hige(Accessory *rope) {
    u32 i;
    AccessoryNode *node;
    SkeletonJoint *model;
    u32 j;
    AccessoryNode *spring_node;
    u32 spring_index;
    AccessoryNode *velocity_node;
    u32 velocity_index;
    f32 scale;
    Vec3 delta;
    Vec3 world_point;

    if (rope != NULL && rope->model != NULL) {
        accessory_restart(rope);

        accessory_fall(rope);

        accessory_place_fixed_nodes(rope);

        spring_node = rope->nodes;
        model = &rope->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[rope->part]];
        for (spring_index = 0; spring_index < rope->node_count; spring_index++, spring_node++) {
            if (!(spring_node->flags & ACCESSORY_NODE_FIXED)) {
                mathutil_mtxA_from_mtx(model->mtx);
                mathutil_mtxA_tf_point(&spring_node->rest, &world_point);
                scale = -0.25f / spring_node->weight;
                delta.x = scale * (world_point.x - spring_node->pos.x);
                delta.y = scale * (world_point.y - spring_node->pos.y);
                delta.z = scale * (world_point.z - spring_node->pos.z);
                spring_node->pos.x += delta.x;
                spring_node->pos.y += delta.y;
                spring_node->pos.z += delta.z;
            }
        }

        node = rope->nodes;
        for (i = 0; i < (rope->node_count - 1) / 4; i++, node += 4) {
            mathutil_mtxA_from_mtx(model->mtx);
            mathutil_mtxA_tf_point(&node->rest, &delta);
            node->prev = delta;
            delta.x = node->pos.x - delta.x;
            delta.y = node->pos.y - delta.y;
            delta.z = node->pos.z - delta.z;
            node->prev = node->pos;
            for (j = 1; j < 4; j++) {
                mathutil_mtxA_from_mtx(model->mtx);
                mathutil_mtxA_tf_point(&node[j].rest, &node[j].pos);
                node[j].pos.x += delta.x;
                node[j].pos.y += delta.y;
                node[j].pos.z += delta.z;
                node[j].prev = node[j].pos;
            }
        }
        node->prev = node->pos;

        for (velocity_index = 0, velocity_node = rope->nodes; velocity_index < rope->node_count; velocity_index++, velocity_node++) {
            velocity_node->vel.x = 1.2f * (velocity_node->pos.x - velocity_node->prev.x);
            velocity_node->vel.y = 1.2f * (velocity_node->pos.y - velocity_node->prev.y);
            velocity_node->vel.z = 1.2f * (velocity_node->pos.z - velocity_node->prev.z);
        }

        accessory_skin(rope);
    }
}
void accessory_init_koshi(Accessory *rope) {
    u32 k;
    u32 i;
    u32 j;
    AccessoryNode *a;
    AccessoryNode *b;

    if (rope != NULL) {
        accessory_init_nodes(rope);

        for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
            if (a->flags & ACCESSORY_NODE_FIXED) {
                a->flags = 0;
                a->weight = -1.0f;
            } else {
                a->flags = ACCESSORY_NODE_FIXED;
                a->weight = 0.0f;
            }
        }

        for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
            for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                if (a->flags != 0 && b->flags == 0) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
            for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        if (rope->owner->character == CHARA_GOMA) {
            for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
                for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                    if (a->flags == 0 && b->flags == 0 && a->pos.y < b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x < 0.025f && b->pos.x < 0.025f &&
                        a->pos.y < b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x > 0.025f && b->pos.x > 0.025f &&
                        a->pos.y < b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        } else {
            for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
                for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                    if (a->flags == 0 && b->flags == 0 && a->pos.y < b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x < 0.08f && b->pos.x < 0.08f &&
                        a->pos.y < b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x > 0.08f && b->pos.x > 0.08f &&
                        a->pos.y < b->pos.y) {
                        accessory_swap(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }

        rope->link_count = 20;
        rope->links = alloc_zeroed_from_heap(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x1C51);

        b = rope->nodes;
        for (i = 0, k = 0; i < 4; i++) {
            a = &b[i];
            rope->links[k].a = a;
            rope->links[k].b = &b[i * 2] + 4;
            rope->links[k].length = accessory_calc_node_dist_sq(a, (&b[i * 2] + 4));
            k++;
            rope->links[k].a = a;
            rope->links[k].b = &b[i * 2] + 5;
            rope->links[k].length = accessory_calc_node_dist_sq(a, (&b[i * 2] + 5));
            k++;
            rope->links[k].a = a;
            rope->links[k].b = &b[i * 2] + 6;
            rope->links[k].length = accessory_calc_node_dist_sq(a, (&b[i * 2] + 6));
            k++;
        }
        for (i = 4; i < 12; i++) {
            a = &b[i];
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = accessory_calc_node_dist_sq(a, (a + 1));
            k++;
        }
    }
}

void accessory_update_koshi(Accessory *acc) {
    u32 link_index;
    u32 speed_index;
    u32 pass;
    AccessoryNode *speed_node;
    AccessoryLink *link;
    AccessoryNode *a;
    u32 pull_idx;
    AccessoryNode *pull_node;
    SkeletonJoint *joint;
    AccessoryNode *b;
    Vec3 delta;
    Vec3 random;
    Vec3 target;
    f32 len;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (pass = 0; pass < 4; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
        }
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                f32 pull;
                f32 x;
                f32 y;
                f32 z;
                mathutil_mtxA_from_mtx(joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &target);
                pull = -0.25f / pull_node->weight;
                x = pull * (target.x - pull_node->pos.x);
                y = pull * (target.y - pull_node->pos.y);
                z = pull * (target.z - pull_node->pos.z);
                pull_node->pos.x += x;
                pull_node->pos.y += y;
                pull_node->pos.z += z;
            }
        }
        if (acc->owner->character == CHARA_GOMA) {
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.045f, 0.0f, 0.0f, 0.004356f, 0.066f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.057f, 0.0f, 0.0f, 0.0037210002f, 0.061f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.045f, 0.0f, 0.0f, 0.004356f, 0.066f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.057f, 0.0f, 0.0f, 0.0037210002f, 0.061f);
        } else if (acc->owner->character == CHARA_SHIO) {
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.037f, 0.0f, 0.0f, 0.0050410004f, 0.071f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.07f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.1f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.037f, 0.0f, 0.0f, 0.0050410004f, 0.071f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.07f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.1f, 0.0f, 0.0f, 0.010000001f, 0.1f);
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            accessory_get_random_vec(&random);
            speed_node->vel.x *= 0.8;
            speed_node->vel.y *= 0.8;
            speed_node->vel.z *= 0.8;
            speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
            speed_node->vel.x += 0.5 * random.x;
            speed_node->vel.y += 0.5 * random.y;
            speed_node->vel.z += 0.5 * random.z;
        }
        accessory_skin(acc);
    }
}

/* Builds BABA_JACKET: sorts the nodes into rows of thirteen, pinned ones first, and links neighbours. */
void accessory_init_baba_jacket(Accessory *acc) {
    u32 div;
    u32 j;
    AccessoryNode *other;
    u32 k;
    u32 rows;
    u32 i;
    u32 count;
    u32 n;
    u32 row_total;
    AccessoryNode *base;
    AccessoryNode *node;
    AccessoryNode *next_in_row;
    f32 num;

    if (acc != NULL) {
        accessory_init_nodes(acc);

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag(node);
        }

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            for (j = i + 1, other = acc->nodes + i + 1; j < acc->node_count; j++, other++) {
                if (node->flags == 0 && other->flags != 0) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            for (j = i + 1, other = acc->nodes + i + 1; j < acc->node_count; j++, other++) {
                if (node->flags == other->flags && node->pos.x < other->pos.x) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, node = acc->nodes; i < acc->node_count / 13; i++, node += 13) {
            for (j = 0, other = node; j < 13; j++, other++) {
                for (k = j + 1, next_in_row = other + 1; k < 13; k++, next_in_row++) {
                    if (other->pos.z < next_in_row->pos.z) {
                        accessory_swap(other, next_in_row, sizeof(AccessoryNode));
                    }
                }
            }
        }

        /* first row: positive-z entries by descending y, the rest by ascending y */
        for (i = 0, node = acc->nodes; i < 13; i++, node++) {
            for (j = i + 1, other = node + 1; j < 13; j++, other++) {
                if (node->pos.z > 0.0f && other->pos.z > 0.0f && node->pos.y > other->pos.y) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                } else if (node->pos.z <= 0.0f && other->pos.z <= 0.0f && node->pos.y < other->pos.y) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }

        base = acc->nodes;
        count = acc->node_count;
        node = base;
        for (i = 0; i < count; i++) {
            if (node->flags != 0 && node[1].flags == 0) {
                break;
            }
            node++;
        }
        node++;
        rows = (count - (node - base)) / 13;
        div = rows + 1;
        for (i = 0; i < rows; i++, node += 13) {
            num = -(f32)(i + 1);
            for (j = 0; j < 13; j++) {
                node[j].weight = num / div;
            }
            for (j = 0, other = node; j < 13; j++, other++) {
                for (k = j + 1, next_in_row = other + 1; k < 13; k++, next_in_row++) {
                    if (other->pos.z > 0.0f && next_in_row->pos.z > 0.0f && other->pos.y > next_in_row->pos.y) {
                        accessory_swap(other, next_in_row, sizeof(AccessoryNode));
                    } else if (other->pos.z <= 0.0f && next_in_row->pos.z <= 0.0f && other->pos.y < next_in_row->pos.y) {
                        accessory_swap(other, next_in_row, sizeof(AccessoryNode));
                    }
                }
            }
        }

        row_total = acc->node_count / 13;
        acc->link_count = row_total * 12 + (row_total - 1) * 13;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x1D66);

        n = 0;
        node = acc->nodes;
        for (i = 0; i < acc->node_count - 1; i++, node++) {
            if ((i + 1) % 13 != 0) {
                acc->links[n].a = node;
                acc->links[n].b = node + 1;
                acc->links[n].length = accessory_calc_node_dist_sq(node, (node + 1));
                n++;
            }
        }

        node = acc->nodes;
        for (i = 0; i < acc->node_count - 13; n++, i++, node++) {
            acc->links[n].a = node;
            acc->links[n].b = node + 13;
            acc->links[n].length = accessory_calc_node_dist_sq(node, (node + 13));
        }
    }
}

void accessory_update_baba_jacket(Accessory *acc) {
    u32 link_index;
    AccessoryLink *link;
    u32 k;
    f32 len;
    u32 speed_index;
    AccessoryNode *speed_node;
    AccessoryNode *a;
    AccessoryNode *b;
    Vec3 delta;
    Vec3 random;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (k = 0; k < 8; k++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    if (0.001f + len < link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.591f, 0.0f, 0.0f, 0.254016f, 0.504f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.092f, -0.014f, -0.018f, 0.0036f, 0.06f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.092f, -0.014f, 0.0f, 0.0036f, 0.06f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.092f, -0.014f, 0.018f, 0.0036f, 0.06f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.062f, -0.014f, -0.018f, 0.003249f, 0.057f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.062f, -0.014f, 0.0f, 0.003249f, 0.057f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.062f, -0.014f, 0.018f, 0.003249f, 0.057f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KOSI, -0.024f, 0.016f, 0.0f, 0.0037210002f, 0.061f);
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            accessory_get_random_vec(&random);
            speed_node->vel.x *= 0.8;
            speed_node->vel.y *= 0.8;
            speed_node->vel.z *= 0.8;
            speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
            speed_node->vel.x += 0.5 * random.x;
            speed_node->vel.y += 0.5 * random.y;
            speed_node->vel.z += 0.5 * random.z;
        }
        accessory_skin(acc);
    }
}

/* Builds the trouser cloth NEELSEN_MOMO (thigh): sorts the nodes into rings and links neighbours. */
void accessory_init_neelsen_momo(Accessory *acc) {
    u32 node_idx;
    AccessoryNode *column_node;
    AccessoryNode *all_node;
    AccessoryNode *front;
    AccessoryNode *back;
    AccessoryNode *src;
    u32 in_ring;
    u32 sorted_index;
    AccessoryNode *node;
    AccessoryNode *dst;
    AccessoryNode *ring_node;
    AccessoryNode *ring_base;
    AccessoryNode sorted[8];
    u32 ring_index;
    u32 other_index;
    u32 other_in_ring;
    u32 index;
    u32 link_index;
    f32 t;
    AccessoryNode *ring;
    AccessoryNode *node_b;
    AccessoryNode *node_c;

    if (acc == NULL) {
        return;
    }
    accessory_init_nodes(acc);

    node_idx = 0;
    all_node = acc->nodes;
    for (; node_idx < acc->node_count; node_idx++, all_node++) {
        if (all_node->flags & ACCESSORY_NODE_FIXED) {
            all_node->weight = -1.0f;
            all_node->flags = 0;
        } else {
            all_node->weight = 0.0f;
            all_node->flags = ACCESSORY_NODE_FIXED;
        }
    }

    all_node = acc->nodes;
    for (node_idx = 0; node_idx < acc->node_count; node_idx++, all_node++) {
        node_b = &acc->nodes[node_idx] + 1;
        for (other_index = node_idx + 1; other_index < acc->node_count; other_index++, node_b++) {
            if (all_node->pos.x > node_b->pos.x) {
                accessory_swap(all_node, node_b, sizeof(AccessoryNode));
            }
        }
    }

    ring = acc->nodes;
    for (ring_index = 0; ring_index < acc->node_count / 8; ring_index++, ring += 8) {
        for (other_in_ring = 0, ring_base = ring; other_in_ring < 8; other_in_ring++, ring_base++) {
            index = other_in_ring + 1;
            node_c = ring_base + 1;
            for (; index < 8; index++, node_c++) {
                if (ring_base->pos.y < node_c->pos.y) {
                    accessory_swap(ring_base, node_c, sizeof(AccessoryNode));
                }
            }
        }
        front = sorted;
        *front = ring[0];
        front++;
        back = sorted;
        back += 7;
        node = ring + 1;
        for (in_ring = 1; in_ring < 8; in_ring++, node++) {
            if (node->pos.z > 0.0f) {
                *front = *node;
                front++;
            } else {
                *back = *node;
                back--;
            }
        }
        t = -(f32)ring_index;
        dst = ring;
        src = sorted;
        for (sorted_index = 0; sorted_index < 8; sorted_index++, src++, dst++) {
            *dst = *src;
            if (ring_index == acc->node_count / 8 - 1) {
                dst->weight = 0.0f;
            } else {
                dst->weight = t / (acc->node_count / 8 - 1);
            }
        }
    }

    acc->link_count = 0x60;
    acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x1E57);

    link_index = 0;
    ring_base = acc->nodes;
    for (ring_index = 0; ring_index < acc->node_count / 8 - 1; ring_index++, ring_base += 8) {
        ring_node = ring_base;
        for (index = 0; index < 7; index++, ring_node++) {
            acc->links[link_index].a = ring_node;
            acc->links[link_index].b = ring_node + 1;
            acc->links[link_index].length = accessory_calc_node_dist_sq(ring_node, (ring_node + 1));
            link_index++;
        }
        acc->links[link_index].a = &ring_base[7];
        acc->links[link_index].b = ring_base;
        acc->links[link_index].length = accessory_calc_node_dist_sq(&ring_base[7], ring_base);
        link_index++;
    }
    ring_base = acc->nodes;
    for (ring_index = 0; ring_index < acc->node_count / 8 - 1; ring_index++, ring_base += 8) {
        column_node = ring_base;
        for (index = 0; index < 8; index++, column_node++) {
            acc->links[link_index].a = column_node;
            acc->links[link_index].b = column_node + 8;
            acc->links[link_index].length = accessory_calc_node_dist_sq(column_node, (column_node + 8));
            link_index++;
        }
    }
}

void accessory_update_neelsen_momo(Accessory *acc) {
    u32 link_index;
    Vec3 delta;
    u32 pass;
    u32 move_idx;
    Vec3 random;
    AccessoryLink *link;
    u32 clamp_idx;
    Vec3 pull_target;
    u32 pull_idx;
    AccessoryNode *clamp_node;
    AccessoryNode *move_node;
    Vec3 dif;
    AccessoryNode *a;
    AccessoryNode *pull_node;
    f32 len;
    SkeletonJoint *clamp_joint;
    SkeletonJoint *pull_joint;
    AccessoryNode *b;
    Vec3 target;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                accessory_get_random_vec(&random);
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x + 0.5 * random.x;
                move_node->pos.y += move_node->vel.y + 0.5 * random.y;
                move_node->pos.z += move_node->vel.z + 0.5 * random.z;
                move_node->pos.y -= 0.0013611111376020642;
                move_node->vel.x += random.x;
                move_node->vel.y += random.y;
                move_node->vel.z += random.z;
                move_node->vel.y -= 0.0027222224f;
            }
        }
        accessory_place_fixed_nodes(acc);
        for (pass = 0; pass < 2; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
        }
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                f32 z, y, x;
                mathutil_mtxA_from_mtx(pull_joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &pull_target);
                x = 0.35f * (pull_target.x - pull_node->pos.x) * (1.0 - PPC_FABS(pull_node->weight));
                y = 0.35f * (pull_target.y - pull_node->pos.y) * (1.0 - PPC_FABS(pull_node->weight));
                z = 0.35f * (pull_target.z - pull_node->pos.z) * (1.0 - PPC_FABS(pull_node->weight));
                pull_node->pos.x += x;
                pull_node->pos.y += y;
                pull_node->pos.z += z;
            }
        }
        clamp_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            f32 distance;
            mathutil_mtxA_from_mtx(clamp_joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            distance = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (distance > 0.0004f) {
                distance = mathutil_sqrt(0.0004f / distance);
                clamp_node->pos.x = target.x + dif.x * distance;
                clamp_node->pos.y = target.y + dif.y * distance;
                clamp_node->pos.z = target.z + dif.z * distance;
                clamp_node->prev = clamp_node->pos;
            }
        }
        accessory_calc_all_velocities(acc);
        accessory_skin(acc);
    }
}

/* Builds trouser cloth of the thigh or shin: sorts the nodes along the leg, orders each ring of eight, and links
 * them. */
void accessory_init_momo_sune(Accessory *acc) {
    u32 g;
    AccessoryNode *front;
    AccessoryNode *back;
    AccessoryNode reordered_row[8];
    AccessoryNode *later_node;
    u32 chain_step;
    u32 sort_index;
    u32 swap_idx;
    AccessoryNode *row_node;
    AccessoryNode *sort_node;
    u32 i;
    u32 e;
    AccessoryNode *row;
    AccessoryNode *node;
    u32 part_i;
    AccessoryNode *scan;
    AccessoryNode *src;
    u32 copy_i;
    AccessoryNode *dest;
    AccessoryNode *chain_node;
    u32 other_idx;

    if (acc == NULL) {
        return;
    }
    accessory_init_nodes(acc);
    i = 0;
    node = acc->nodes;
    for (; i < acc->node_count; i++, node++) {
        accessory_swap_fixed_flag_weight_first(node);
    }

    i = 0;
    node = acc->nodes;
    for (; i < acc->node_count; i++, node++) {
        for (other_idx = i + 1, later_node = &acc->nodes[i] + 1; other_idx < acc->node_count; other_idx++, later_node++) {
            if (node->pos.x > later_node->pos.x) {
                accessory_swap(node, later_node, sizeof(AccessoryNode));
            }
        }
    }

    for (g = 0, row = acc->nodes; g < (acc->node_count >> 3); g++, row += 8) {
        for (sort_index = 0, sort_node = row; sort_index < 8; sort_index++, sort_node++) {
            for (swap_idx = sort_index + 1, row_node = sort_node + 1; swap_idx < 8; swap_idx++, row_node++) {
                if (sort_node->pos.y < row_node->pos.y) {
                    accessory_swap(sort_node, row_node, sizeof(AccessoryNode));
                }
            }
        }
        front = reordered_row;
        back = front;
        *back = row[0];
        scan = row + 1;
        front = (back += 7) - 6;
        for (part_i = 1; part_i < 8; part_i++, scan++) {
            if (scan->pos.z > 0.0f) {
                *front = *scan;
                front++;
            } else {
                *back = *scan;
                back--;
            }
        }
        for (copy_i = 0, dest = row, src = reordered_row; copy_i < 8; copy_i++, src++, dest++) {
            *dest = *src;
            if (g == (acc->node_count >> 3) - 1) {
                dest->weight = 0.0f;
            } else {
                dest->weight = -(f32)g / ((acc->node_count >> 3) - 1);
            }
        }
    }

    acc->link_count = 80;
    acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x1f83);

    e = 0;
    for (g = 0, row = acc->nodes; g < (acc->node_count >> 3) - 1; g++, row += 8) {
        for (chain_step = 0, chain_node = row; chain_step < 7; chain_step++, chain_node++) {
            acc->links[e].a = chain_node;
            acc->links[e].b = chain_node + 1;
            acc->links[e].length = accessory_calc_node_dist_sq(chain_node, (chain_node + 1));
            e++;
        }
        acc->links[e].a = &row[7];
        acc->links[e].b = &row[0];
        acc->links[e].length = accessory_calc_node_dist_sq(&row[7], &row[0]);
        e++;
    }

    row = acc->nodes;
    for (other_idx = 0; other_idx < (acc->node_count >> 3) - 1; other_idx++, row += 8) {
        for (row_node = row, swap_idx = 0; swap_idx < 8; swap_idx++, row_node++) {
            acc->links[e].a = row_node;
            acc->links[e].b = row_node + 8;
            acc->links[e].length = accessory_calc_node_dist_sq(row_node, (row_node + 8));
            e++;
        }
    }
}

void accessory_update_momo_sune(Accessory *acc) {
    u32 link_index;
    Vec3 delta;
    u32 pass;
    u32 move_idx;
    Vec3 random;
    AccessoryLink *link;
    u32 clamp_idx;
    Vec3 pull_target;
    u32 pull_idx;
    AccessoryNode *clamp_node;
    AccessoryNode *move_node;
    Vec3 dif;
    AccessoryNode *a;
    AccessoryNode *pull_node;
    f32 len;
    SkeletonJoint *clamp_joint;
    SkeletonJoint *pull_joint;
    AccessoryNode *b;
    Vec3 target;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                accessory_get_random_vec(&random);
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x + 0.5 * random.x;
                move_node->pos.y += move_node->vel.y + 0.5 * random.y;
                move_node->pos.z += move_node->vel.z + 0.5 * random.z;
                move_node->pos.y -= 0.0013611111376020642;
                move_node->vel.x += random.x;
                move_node->vel.y += random.y;
                move_node->vel.z += random.z;
                move_node->vel.y -= 0.0027222224f;
            }
        }
        accessory_place_fixed_nodes(acc);
        for (pass = 0; pass < 2; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
        }
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                f32 z, y, x;
                mathutil_mtxA_from_mtx(pull_joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &pull_target);
                x = 0.35f * (pull_target.x - pull_node->pos.x) * (1.0 - PPC_FABS(pull_node->weight));
                y = 0.35f * (pull_target.y - pull_node->pos.y) * (1.0 - PPC_FABS(pull_node->weight));
                z = 0.35f * (pull_target.z - pull_node->pos.z) * (1.0 - PPC_FABS(pull_node->weight));
                pull_node->pos.x += x;
                pull_node->pos.y += y;
                pull_node->pos.z += z;
            }
        }
        clamp_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            f32 distance;
            mathutil_mtxA_from_mtx(clamp_joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            distance = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (distance > 0.0004f) {
                distance = mathutil_sqrt(0.0004f / distance);
                clamp_node->pos.x = target.x + dif.x * distance;
                clamp_node->pos.y = target.y + dif.y * distance;
                clamp_node->pos.z = target.z + dif.z * distance;
                clamp_node->prev = clamp_node->pos;
            }
        }
        accessory_calc_all_velocities(acc);
        accessory_skin(acc);
    }
}

static inline void accessory_vec_sub(Vec3 *a, Vec3 *b, Vec3 *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline f32 accessory_vec_len(Vec3 *v) {
    f32 *p = (f32 *)v;
    f32 x = p[0];
    f32 y = p[1];
    f32 z = p[2];
    f32 sum;
    sum = mathutil_sum_of_sq_3(x, y, z);
    return mathutil_sqrt(sum);
}

void accessory_init_mrs_hair(Accessory *set) {
    u32 i;
    AccessoryNode *node;
    AccessoryNode * set_node;

    if (set == NULL) {
        return;
    }
    accessory_init_nodes(set);

    node = set->nodes;
    for (i = 0; i < set->node_count; i++, node++) {
        accessory_swap_fixed_flag_weight_first(node);
    }

    {
        Vec3 center = {0};
        Vec3 d;
        u32 fixed_num;
        f32 maxDist;

        fixed_num = 0;
        set_node = set->nodes;
        for (i = 0; i < set->node_count; i++, set_node++) {
            if (set_node->flags & 1) {
                fixed_num++;
                center.x += set_node->pos.x;
                center.y += set_node->pos.y;
                center.z += set_node->pos.z;
            }
        }
        center.x /= fixed_num;
        center.y /= fixed_num;
        center.z /= fixed_num;

        maxDist = 0.0f;
        set_node = set->nodes;
        for (i = 0; i < set->node_count; i++, set_node++) {
            if (!(set_node->flags & 1)) {
                accessory_vec_sub(&set_node->pos, &center, &d);
                if (accessory_vec_len(&d) > maxDist) {
                    maxDist = accessory_vec_len(&d);
                }
            }
        }

        set_node = set->nodes;
        for (i = 0; i < set->node_count; i++, set_node++) {
            if (!(set_node->flags & 1)) {
                accessory_vec_sub(&set_node->pos, &center, &d);
                set_node->weight = -accessory_vec_len(&d) / maxDist;
            }
        }
    }
}

void accessory_update_mrs_hair(Accessory *acc) {
    SkeletonJoint *clamp_joint;
    u32 clamp_idx;
    AccessoryNode *clamp_node;
    u32 speed_index;
    AccessoryNode *speed_node;
    u32 pull_idx;
    AccessoryNode *pull_node;
    SkeletonJoint *pull_joint;
    Vec3 dif;
    Vec3 target;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                mathutil_mtxA_from_mtx(pull_joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &target);
                dif.x = (target.x - pull_node->pos.x) * (1.05f - 0.7 * PPC_FABS(pull_node->weight));
                dif.y = 0.76 * (target.y - pull_node->pos.y);
                dif.z = (target.z - pull_node->pos.z) * (1.05f - 0.7 * PPC_FABS(pull_node->weight));
                pull_node->pos.x += dif.x;
                pull_node->pos.y += dif.y;
                pull_node->pos.z += dif.z;
            }
        }
        clamp_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            f32 distance;
            mathutil_mtxA_from_mtx(clamp_joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            distance = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (distance > 0.0004f) {
                distance = mathutil_sqrt(0.0004f / distance);
                clamp_node->pos.x = target.x + dif.x * distance;
                clamp_node->pos.y = target.y + dif.y * distance;
                clamp_node->pos.z = target.z + dif.z * distance;
                clamp_node->prev = clamp_node->pos;
            }
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            speed_node->vel.x = 0.8f * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y = 0.8f * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z = 0.8f * (speed_node->pos.z - speed_node->prev.z);
        }
        accessory_skin(acc);
    }
}

/* Builds NEELSEN_CAMERA: sorts the nodes into six kinds by pinning and position, and links a spine made from the
 * centre of each group of four. */
void accessory_init_neelsen_camera(Accessory *acc) {
    u32 i;
    u32 j;
    AccessoryNode *b;
    AccessoryNode *a;
    u32 k;
    AccessoryNode *block_node;
    u32 in_block;
    AccessoryNode *block;
    u32 block_start;
    AccessoryNode *other_block_node;
    AccessoryNode *nodes;
    u32 spine_index;
    AccessoryNode *spine_node;
    u32 quad_start;
    AccessoryNode *node;
    AccessoryNode *corner;
    AccessoryNode *quad;
    Vec3 sum;
    u32 count;

    if (acc == NULL) {
        return;
    }
    accessory_init_nodes(acc);

    node = acc->nodes;
    for (i = 0; i < acc->node_count; i++, node++) {
        if (node->flags & ACCESSORY_NODE_FIXED) {
            node->weight = -1.0f;
            node->flags = 0;
            node->kind = 1;
        } else if (node->pos.x > 0.12f) {
            node->weight = 0.0f;
            node->flags = ACCESSORY_NODE_FIXED;
            node->kind = 0;
        } else if (node->pos.x < 0.06f && node->pos.z > 0.01f) {
            node->weight = 0.0f;
            node->flags = ACCESSORY_NODE_FIXED;
            node->kind = 4;
        } else if (node->pos.x < 0.06f && node->pos.z < 0.01f) {
            node->weight = 0.0f;
            node->flags = ACCESSORY_NODE_FIXED;
            node->kind = 5;
        } else if (node->pos.z > 0.0f) {
            node->weight = 0.0f;
            node->flags = ACCESSORY_NODE_FIXED;
            node->kind = 2;
        } else {
            node->weight = 0.0f;
            node->flags = ACCESSORY_NODE_FIXED;
            node->kind = 3;
        }
    }

    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = &acc->nodes[i] + 1; j < acc->node_count; j++, b++) {
            if (a->kind > b->kind) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = a + 1; j < acc->node_count; j++, b++) {
            if (a->kind == b->kind && a->pos.x < b->pos.x) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = acc->nodes; i < acc->node_count; i++, a++) {
        for (j = i + 1, b = &acc->nodes[i] + 1; j < acc->node_count; j++, b++) {
            if (a->kind == 0 && b->kind == 0 && a->pos.z < b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (block_start = 0, block = acc->nodes; block_start < acc->node_count; block_start += 8, block += 8) {
        for (in_block = 0, block_node = block; in_block < 8; in_block++, block_node++) {
            for (k = in_block + 1, other_block_node = block_node + 1; k < 8; k++, other_block_node++) {
                if (block_node->kind == 1 && other_block_node->kind == 1 && block_node->pos.z < other_block_node->pos.z) {
                    accessory_swap(block_node, other_block_node, sizeof(AccessoryNode));
                }
            }
        }
    }

    acc->spine_count = 14;
    acc->spine = alloc_zeroed_from_heap(__OSCurrHeap, acc->spine_count * sizeof(AccessoryNode), "accessory.c", 8538);
    nodes = acc->spine;
    nodes[0].flags = 1;
    nodes[1].flags = 1;
    spine_index = 0;
    spine_node = nodes;
    for (quad_start = 0, quad = acc->nodes; quad_start < acc->node_count; quad_start += 4, quad += 4) {
        if (quad->kind == 0 || quad->kind == 1) {
            {
                Vec3 zero = {0.0f, 0.0f, 0.0f};
                sum = zero;
            }
            spine_index++;
            for (k = 0, corner = quad; k < 4; k++, corner++) {
                sum.x += corner->pos.x;
                sum.y += corner->pos.y;
                sum.z += corner->pos.z;
            }
            sum.x *= 0.25f;
            sum.y *= 0.25f;
            sum.z *= 0.25f;
            spine_node->pos = sum;
            spine_node->rest = spine_node->pos;
            spine_node++;
        }
    }

    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    count = 0;
    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        if (node->kind == 2) {
            count++;
            sum.x += node->pos.x;
            sum.y += node->pos.y;
            sum.z += node->pos.z;
        }
    }
    sum.x /= count;
    sum.y /= count;
    sum.z /= count;
    nodes[spine_index].rest = nodes[spine_index].pos = sum;
    spine_index++;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    count = 0;
    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        if (node->kind == 3) {
            count++;
            sum.x += node->pos.x;
            sum.y += node->pos.y;
            sum.z += node->pos.z;
        }
    }
    sum.x /= count;
    sum.y /= count;
    sum.z /= count;
    nodes[spine_index].rest = nodes[spine_index].pos = sum;
    spine_index++;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    count = 0;
    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        if (node->kind == 4) {
            count++;
            sum.x += node->pos.x;
            sum.y += node->pos.y;
            sum.z += node->pos.z;
        }
    }
    sum.x /= count;
    sum.y /= count;
    sum.z /= count;
    nodes[spine_index].rest = nodes[spine_index].pos = sum;
    spine_index++;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    count = 0;
    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        if (node->kind == 5) {
            count++;
            sum.x += node->pos.x;
            sum.y += node->pos.y;
            sum.z += node->pos.z;
        }
    }
    sum.x /= count;
    sum.y /= count;
    sum.z /= count;
    nodes[spine_index].rest = nodes[spine_index].pos = sum;
    spine_index++;

    nodes[0].weight = nodes[1].weight = 0.0f;
    for (k = 2; k < 14; k++) {
        nodes[k].weight = -1.0f;
    }
    if (spine_index != 14) {
        OSPanic("accessory.c", 8637, "stop..");
    }

    acc->link_count = 16;
    acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 8641);
    nodes = acc->spine;
    acc->links[0].a = &nodes[0];
    acc->links[0].b = &nodes[2];
    acc->links[0].length = accessory_calc_node_dist_sq(&nodes[0], &nodes[2]);
    acc->links[1].a = &nodes[1];
    acc->links[1].b = &nodes[3];
    acc->links[1].length = accessory_calc_node_dist_sq(&nodes[1], &nodes[3]);
    acc->links[2].a = &nodes[2];
    acc->links[2].b = &nodes[4];
    acc->links[2].length = accessory_calc_node_dist_sq(&nodes[2], &nodes[4]);
    acc->links[3].a = &nodes[3];
    acc->links[3].b = &nodes[5];
    acc->links[3].length = accessory_calc_node_dist_sq(&nodes[3], &nodes[5]);
    acc->links[4].a = &nodes[4];
    acc->links[4].b = &nodes[6];
    acc->links[4].length = accessory_calc_node_dist_sq(&nodes[4], &nodes[6]);
    acc->links[5].a = &nodes[5];
    acc->links[5].b = &nodes[7];
    acc->links[5].length = accessory_calc_node_dist_sq(&nodes[5], &nodes[7]);
    acc->links[6].a = &nodes[6];
    acc->links[6].b = &nodes[8];
    acc->links[6].length = accessory_calc_node_dist_sq(&nodes[6], &nodes[8]);
    acc->links[7].a = &nodes[7];
    acc->links[7].b = &nodes[9];
    acc->links[7].length = accessory_calc_node_dist_sq(&nodes[7], &nodes[9]);
    acc->links[8].a = &nodes[8];
    acc->links[8].b = &nodes[10];
    acc->links[8].length = accessory_calc_node_dist_sq(&nodes[8], &nodes[10]);
    acc->links[9].a = &nodes[9];
    acc->links[9].b = &nodes[11];
    acc->links[9].length = accessory_calc_node_dist_sq(&nodes[9], &nodes[11]);
    acc->links[10].a = &nodes[10];
    acc->links[10].b = &nodes[11];
    acc->links[10].length = accessory_calc_node_dist_sq(&nodes[10], &nodes[11]);
    acc->links[11].a = &nodes[10];
    acc->links[11].b = &nodes[12];
    acc->links[11].length = accessory_calc_node_dist_sq(&nodes[10], &nodes[12]);
    acc->links[12].a = &nodes[11];
    acc->links[12].b = &nodes[13];
    acc->links[12].length = accessory_calc_node_dist_sq(&nodes[11], &nodes[13]);
    acc->links[13].a = &nodes[12];
    acc->links[13].b = &nodes[13];
    acc->links[13].length = accessory_calc_node_dist_sq(&nodes[12], &nodes[13]);
    acc->links[14].a = &nodes[10];
    acc->links[14].b = &nodes[13];
    acc->links[14].length = accessory_calc_node_dist_sq(&nodes[10], &nodes[13]);
    acc->links[15].a = &nodes[11];
    acc->links[15].b = &nodes[12];
    acc->links[15].length = accessory_calc_node_dist_sq(&nodes[11], &nodes[12]);
}

#define SPHERE(CX, CY, CZ, RADIUS_SQ, RADIUS) { \
    Vec3 diffv; \
    Vec3 center; \
    SkeletonJoint *joints = acc->owner->slots[ROB_BODY].skeleton->joints; \
    center.x = CX; center.y = CY; center.z = CZ; \
    mathutil_mtxA_from_mtx(joints[BODY_JOINT_C_MUNE].mtx); \
    mathutil_mtxA_tf_point(&center, &center); \
    for (ki = 0, kn = acc->spine; ki < acc->spine_count; ki++, kn++) { \
        if (!(kn->flags & ACCESSORY_NODE_FIXED)) { \
            f32 r, s; \
            r = accessory_calc_link_delta_len_sq(&kn->pos, &center, &diffv); \
            if (r < RADIUS_SQ) { \
                s = RADIUS / mathutil_sqrt(r); \
                kn->pos.x = center.x + diffv.x * s; \
                kn->pos.y = center.y + diffv.y * s; \
                kn->pos.z = center.z + diffv.z * s; \
            } \
        } \
    } \
}

#define OFFSET(T, IDX) { \
    AccessoryNode *src = &acc->spine[IDX]; \
    delta.x = src->pos.x - src->rest.x; \
    delta.y = src->pos.y - src->rest.y; \
    delta.z = src->pos.z - src->rest.z; \
    for (oi = 0, on = acc->nodes; oi < acc->node_count; oi++, on++) { \
        if (on->kind == T) { \
            on->pos.x = on->rest.x + delta.x; \
            on->pos.y = on->rest.y + delta.y; \
            on->pos.z = on->rest.z + delta.z; \
        } \
    } \
}

/* Moves NEELSEN_CAMERA: the spine falls and keeps its link lengths, the spheres of the body push it out, and the
 * vertices follow it. */
void accessory_update_neelsen_camera(Accessory *acc) {
    ModelVertex *vertices;
    AccessoryNode *shown_node;
    AccessoryNode *b;
    AccessoryNode *group;
    u32 ki;
    AccessoryNode *kn;
    s32 vertex_slot;
    u32 speed_index;
    u32 group_index;
    u32 shown_index;
    u32 pass;
    u32 fixed_idx;
    AccessoryNode *fixed_node;
    u16 *node_words;
    u32 move_idx;
    SkeletonJoint *pull_joint;
    AccessoryNode *move_node;
    u32 oi;
    SkeletonJoint *fixed_joint;
    AccessoryNode *corner;
    u32 place2_index;
    AccessoryNode *on;
    u32 li;
    AccessoryNode *strand2_node;
    AccessoryNode *speed_node;
    u32 j;
    AccessoryNode *a;
    AccessoryNode *init_node;
    u32 init_idx;
    AccessoryNode *spine_node;
    AccessoryLink *link;
    SkeletonJoint *init_joint;
    Vec3 delta;
    Vec3 world_point;
    f32 len;

    if (acc && acc->model) {
        av_disp_get_effective_vertices(acc->model);
        if (acc->flags & ACCESSORY_RESTART) {
            acc->flags &= ~ACCESSORY_RESTART;
            init_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            for (init_idx = 0, init_node = acc->nodes; init_idx < acc->node_count; init_idx++, init_node++) {
                mathutil_mtxA_from_mtx(init_joint->mtx);
                mathutil_mtxA_tf_point(&init_node->rest, &init_node->pos);
            }
            for (place2_index = 0, strand2_node = acc->spine; place2_index < acc->spine_count; place2_index++, strand2_node++) {
                mathutil_mtxA_from_mtx(init_joint->mtx);
                mathutil_mtxA_tf_point(&strand2_node->rest, &strand2_node->pos);
            }
        }
        for (move_idx = 0, move_node = acc->spine; move_idx < acc->spine_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x;
                move_node->pos.y += move_node->vel.y;
                move_node->pos.z += move_node->vel.z;
                move_node->pos.y -= 0.0013611111376020642;
                move_node->vel.y -= 0.0027222224f;
            }
        }
        fixed_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (fixed_idx = 0, fixed_node = acc->spine; fixed_idx < acc->spine_count; fixed_idx++, fixed_node++) {
            if (fixed_node->flags & ACCESSORY_NODE_FIXED) {
                mathutil_mtxA_from_mtx(fixed_joint->mtx);
                mathutil_mtxA_tf_point(&fixed_node->rest, &fixed_node->pos);
            }
        }
        for (pass = 0; pass < 4; pass++) {
            for (li = 0, link = acc->links; li < acc->link_count; li++, link++) {
                a = link->a; b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length) accessory_restore_link_length(a, b, link, &len, &delta);
                    if (len - 0.001f < link->length && li >= 10) {
                        if (a->pos.y < 0.0f) a->pos.y = 1e-5f;
                        if (b->pos.y < 0.0f) b->pos.y = 1e-5f;
                        len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    }
                }
            }
        }
        SPHERE(0.13f, 0.004f, 0.0f, 0.006084f, 0.078f)
        SPHERE(0.13f, -0.004f, 0.021f, 0.004356f, 0.066f)
        SPHERE(0.13f, -0.004f, -0.021f, 0.004356f, 0.066f)
        SPHERE(0.061f, 0.001f, 0.0f, 0.0049f, 0.07f)
        SPHERE(0.114f, 0.0f, 0.253f, 0.047523998f, 0.218f)
        SPHERE(0.114f, 0.0f, -0.253f, 0.047523998f, 0.218f)
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (group_index = 0, group = acc->nodes, spine_node = acc->spine; group_index < 10; group_index++, group += 4, spine_node++) {
            if (group->kind == 0 || group->kind == 1) {
                mathutil_mtxA_from_mtx(pull_joint->mtx);
                mathutil_mtxA_tf_point(&spine_node->rest, &world_point);
                delta.x = spine_node->pos.x - world_point.x;
                delta.y = spine_node->pos.y - world_point.y;
                delta.z = spine_node->pos.z - world_point.z;
                for (j = 0, corner = group; j < 4; j++, corner++) {
                    mathutil_mtxA_from_mtx(pull_joint->mtx);
                    mathutil_mtxA_tf_point(&corner->rest, &world_point);
                    corner->pos.x = world_point.x + delta.x;
                    corner->pos.y = world_point.y + delta.y;
                    corner->pos.z = world_point.z + delta.z;
                }
            }
        }
        OFFSET(2, 10)
        OFFSET(3, 11)
        OFFSET(4, 12)
        OFFSET(5, 13)
        for (speed_index = 0, speed_node = acc->spine; speed_index < acc->spine_count; speed_index++, speed_node++) {
            speed_node->vel.x = speed_node->pos.x - speed_node->prev.x;
            speed_node->vel.y = speed_node->pos.y - speed_node->prev.y;
            speed_node->vel.z = speed_node->pos.z - speed_node->prev.z;
            speed_node->vel.x *= 0.9f;
            speed_node->vel.z *= 0.9f;
            if (speed_node->vel.y > 0.0f) speed_node->vel.y *= 0.8f;
        }
        vertices = av_disp_get_effective_vertices(acc->model);
        mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
        for (shown_index = 0, shown_node = acc->nodes; shown_index < acc->node_count; shown_index++, shown_node++) {
            for (vertex_slot = 0, node_words = (u16 *)shown_node; vertex_slot < shown_node->vertex_count; node_words++, vertex_slot++) {
                mathutil_mtxA_rigid_inv_tf_point(&shown_node->pos, &vertices[node_words[2]].pos);
            }
        }
    }
}
#undef SPHERE
#undef OFFSET

/* Builds the cape DON_MANT: sorts the nodes into rows, pinned row first, and links neighbours. */
void accessory_init_don_mant(Accessory *acc) {
    u32 i;
    u32 j;
    u32 other_column;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *other;
    u32 node_count;
    u32 rows;
    u32 row;
    u32 link_index;
    AccessoryNode *node;

    if (acc != NULL) {
        accessory_init_nodes(acc);

        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag(node);
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count; i++, a++) {
            b = &acc->nodes[i] + 1;
            for (j = i + 1; j < acc->node_count; j++, b++) {
                if (a->flags == 0 && b->flags != 0) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count; i++, a++) {
            b = &acc->nodes[i] + 1;
            for (j = i + 1; j < acc->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = acc->nodes; i < 11; i++, a++) {
            for (j = i + 1, b = a + 1; j < 11; j++, b++) {
                if (a->pos.z > b->pos.z) {
                    accessory_swap(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = acc->nodes;
        node_count = acc->node_count;
        for (i = 0; i < node_count; i++, a++) {
            if (a->flags != 0 && a[1].flags == 0) {
                break;
            }
        }
        a++;
        rows = (node_count - (a - acc->nodes)) / 11;

        for (row = 0; row < rows; row++, a += 11) {
            for (i = 0; i < 11; i++) {
                a[i].weight = -(f32)(row + 1) / (rows + 1);
            }
            for (i = 0, b = a; i < 11; i++, b++) {
                for (other_column = i + 1, other = b + 1; other_column < 11; other_column++, other++) {
                    if (b->pos.z > other->pos.z) {
                        accessory_swap(b, other, sizeof(AccessoryNode));
                    }
                }
            }
        }

        acc->link_count = (acc->node_count / 11) * 10 + (acc->node_count / 11 - 1) * 11 + 20;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 9033);

        link_index = 0;
        a = acc->nodes;
        for (i = 0; i < 10; i++, a++) {
            acc->links[link_index].a = a;
            acc->links[link_index].b = a + 12;
            acc->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 12));
            link_index++;
        }
        a = acc->nodes;
        for (i = 0; i < 10; i++, a++) {
            acc->links[link_index].a = a + 1;
            acc->links[link_index].b = a + 11;
            acc->links[link_index].length = accessory_calc_node_dist_sq((a + 1), (a + 11));
            link_index++;
        }
        a = acc->nodes;
        for (i = 0; i < acc->node_count - 1; i++, a++) {
            if ((i + 1) % 11 != 0) {
                acc->links[link_index].a = a;
                acc->links[link_index].b = a + 1;
                acc->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 1));
                link_index++;
            }
        }

        a = acc->nodes;
        for (i = 0; i < acc->node_count - 11; i++, a++) {
            acc->links[link_index].a = a;
            acc->links[link_index].b = a + 11;
            acc->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 11));
            link_index++;
        }
    }
}

void accessory_update_don_mant(Accessory *acc) {
    u32 link_index;
    u32 pull_idx;
    u32 k;
    u32 speed_index;
    AccessoryNode *pull_node;
    AccessoryLink *link;
    Vec3 delta;
    AccessoryNode *speed_node;
    Vec3 random;
    AccessoryNode *a;
    SkeletonJoint *joint;
    AccessoryNode *b;
    Vec3 push;
    Vec3 target;
    f32 len;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (k = 0; k < 4; k++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    f32 y;
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    if (0.001f + len < link->length && link_index < 20)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    if ((y = a->pos.y) < 0.0f || b->pos.y < 0.0f) {
                        if (y < 0.0f)
                            a->pos.y = 1e-5f;
                        if (b->pos.y < 0.0f)
                            b->pos.y = 1e-5f;
                        len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                        accessory_restore_link_length(a, b, link, &len, &delta);
                    }
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.066f, 0.0f, 0.0f, 0.122499995f, 0.35f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KATA_L, 0.0f, 0.0f, 0.0f, 0.010201001f, 0.101f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KATA_L, 0.1f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KATA_L, 0.2f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KATA_R, 0.0f, 0.0f, 0.0f, 0.010201001f, 0.101f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KATA_R, 0.1f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KATA_R, 0.2f, 0.0f, 0.0f, 0.010000001f, 0.1f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.549f, -0.642f, 0.0f, 0.50552106f, 0.711f);
        }
        if (game_frame_count % 90 < 20) {
            joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
            for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
                mathutil_mtxA_from_mtx(joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &target);
                push.x = pull_node->pos.x - target.x;
                push.y = pull_node->pos.y - target.y;
                push.z = pull_node->pos.z - target.z;
                mathutil_vec_normalize_len(&push);
                pull_node->vel.x -= 0.001f * push.x;
                pull_node->vel.y -= 0.001f * push.y;
                pull_node->vel.z -= 0.001f * push.z;
            }
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            accessory_get_random_vec(&random);
            speed_node->vel.x *= 0.8;
            speed_node->vel.y *= 0.8;
            speed_node->vel.z *= 0.8;
            speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
            speed_node->vel.x += 0.5 * random.x;
            speed_node->vel.y += 0.5 * random.y;
            speed_node->vel.z += 0.5 * random.z;
        }
        accessory_skin(acc);
    }
}

/* Builds the inner cape SHERLOK_MANT_U: sorts the nodes into rows and columns, pinned row first, and links
 * neighbours. */
void accessory_init_sherlok_mant_u(Accessory *rope) {
    u32 i;
    u32 other_column;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *row_nodes;
    AccessoryNode *node;
    s32 last;
    u32 column;
    u32 j;
    AccessoryNode *other;
    u32 link_index;
    u32 rows;
    s32 cols;

    if (rope == NULL) {
        return;
    }
    cols = accessory_get_column_num(rope->owner, 9);
    accessory_init_nodes(rope);

    for (i = 0, node = rope->nodes; i < rope->node_count; i++, node++) {
        accessory_swap_fixed_flag(node);
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == 0 && b->flags != 0) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.x < b->pos.x) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < cols; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols; j++, b++) {
            if (a->pos.z > b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = cols, a = &rope->nodes[cols]; i < cols * 2; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols * 2; j++, b++) {
            if (a->pos.z > b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    row_nodes = rope->nodes;
    for (i = 0; i < rope->node_count; i++) {
        if (row_nodes->flags != 0 && row_nodes[1].flags == 0) {
            break;
        }
        row_nodes++;
    }
    row_nodes++;

    rows = (rope->node_count - (row_nodes - rope->nodes)) / cols;
    for (j = 0; j < rows; j++) {
        for (column = 0; column < cols; column++) {
            row_nodes[column].weight = -(f32)(j + 1) / (rows + 1);
        }
        for (column = 0, node = row_nodes; column < cols; column++, node++) {
            for (other_column = column + 1, other = node + 1; other_column < cols; other_column++, other++) {
                if (node->pos.z > other->pos.z) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }
        row_nodes += cols;
    }

    rows = rope->node_count / cols;
    rope->link_count = rows * ((u32)cols - 1) + (rows - 1) * cols + (cols - 1) * 2;
    rope->links = alloc_zeroed_from_heap(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x248F);

    last = cols - 1;
    for (i = 0, link_index = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[link_index].a = a;
        rope->links[link_index].b = a + cols + 1;
        rope->links[link_index].length = accessory_calc_node_dist_sq(rope->links[link_index].a, rope->links[link_index].b);
        link_index++;
    }
    for (i = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[link_index].a = a + 1;
        rope->links[link_index].b = a + cols;
        rope->links[link_index].length = accessory_calc_node_dist_sq(rope->links[link_index].a, rope->links[link_index].b);
        link_index++;
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - 1; i++, a++) {
        if ((i + 1) % cols != 0) {
            rope->links[link_index].a = a;
            rope->links[link_index].b = a + 1;
            rope->links[link_index].length = accessory_calc_node_dist_sq(a, (a + 1));
            link_index++;
        }
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - cols; i++, a++) {
        rope->links[link_index].a = a;
        rope->links[link_index].b = a + (u32)cols;
        rope->links[link_index].length = accessory_calc_node_dist_sq(a, (a + (u32)cols));
        link_index++;
    }
}

#define LINKFIX                                                   \
    {                                                             \
        f32 inv, r, wb, wa, fa, fb;                               \
        inv = mathutil_rsqrt_and_sqrt(len, &len);                            \
        r = mathutil_sqrt(link->length);                              \
        len = inv * (len - r);                                    \
        psvec_scale(&delta, len, &delta);                         \
        wa = a->weight;                                           \
        wb = b->weight;                                           \
        r = 1.0f / (wa + wb);                                     \
        fa = wa * r;                                              \
        fb = wb * r;                                              \
        psvec_scale_add(&a->pos, &delta, -fa, &a->pos);           \
        psvec_scale_add(&b->pos, &delta, fb, &b->pos);           \
    }

static inline void accessory_calc_node_velocity_random(AccessoryNode *n, Vec3 *d, Vec3 *random) {
    psvec_scale(&n->vel, 0.8f, &n->vel);
    psvec_sub(&n->pos, &n->prev, d);
    psvec_scale_add(&n->vel, d, 0.2f, &n->vel);
    psvec_scale_add(&n->vel, random, 0.5f, &n->vel);
}

/* Moves the inner cape SHERLOK_MANT_U: gravity, link lengths, the spheres of the body, and a wind that depends on
 * the pilot's motion; then recomputes the normals. */
void accessory_update_sherlok_mant_u(Accessory *acc) {
    ModelVertex *vertices;
    s32 cols;
    u32 k;
    s32 mode;
    u32 passes;
    u32 i;
    s32 link_index;
    AccessoryLink *link;
    AccessoryNode *a;
    AccessoryNode *b;
    AccessoryNode *node;
    SkeletonJoint *joint;
    Vec3 delta;
    Vec3 random;
    f32 len;

    debug_text_set_pos_in_cells(20, 20);
    if (acc && acc->model) {
        vertices = av_disp_get_effective_vertices(acc->model);
        cols = accessory_get_column_num(acc->owner, 9);
        if (acc->flags & ACCESSORY_RESTART) {
            acc->flags &= ~ACCESSORY_RESTART;
            accessory_reset_nodes_to_joint(acc);
        }
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                node->prev = node->pos;
                psvec_add(&node->pos, &node->vel, &node->pos);
                node->pos.y -= 0.0013611111376020642;
                node->vel.y -= 0.0027222224f;
            }
        }
        accessory_place_fixed_nodes(acc);
        if (strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "CAR_SEL") == 0 ||
            strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_WAIT") == 0 ||
            strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_WAIT_02") == 0) {
            mode = 1;
        } else if (strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_WAIT_01") == 0) {
            f32 frame = acc->owner->slots[ROB_BODY].skeleton->motion.frame;
            if (frame > 350.0f) {
                mode = 1;
            } else if (frame > 30.0f) {
                mode = 2;
            } else {
                mode = 1;
            }
        } else {
            mode = 0;
        }
        passes = (strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_DEC") == 0) ? 6 : 2;
        for (k = 0; k < passes; k++) {
            for (link_index = acc->link_count - 1, link = acc->links + acc->link_count - 1; link_index >= 0; link_index--, link--) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    psvec_sub(&a->pos, &b->pos, &delta);
                    len = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
                    if (len - 0.0001f > link->length) LINKFIX
                    if (0.001f + len < link->length && link_index < (cols - 1) * 2) LINKFIX
                }
            }
            if (mode == 0) {
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.115f, 0.0f, 0.0f, 0.020164002f, 0.142f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KOSI, 0.0f, 0.0f, 0.0f, 0.017160999f, 0.131f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
                if (strcmp(rob_get_motion_name(&acc->owner->slots[ROB_BODY]), "SEL_DEC") == 0) {
                    accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
                    accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
                }
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
            }
        }
        if (mode != 0) {
            AccessoryNode *wind_node;
            s32 wind_index;
            if (mode == 2) {
                for (wind_index = 0, wind_node = acc->nodes; wind_index < acc->node_count; wind_index++, wind_node++) {
                    Vec3 moved;
                    s32 column;
                    f32 start_weight, end_weight;
                    s32 phase;
                    column = wind_index % cols;
                    end_weight = 0.2f + (0.8f * column) / 9.0f;
                    start_weight = 0.2f + (0.8f * (cols - column)) / 9.0f;
                    psvec_scale(&wind_node->vel, 0.8f, &wind_node->vel);
                    psvec_sub(&wind_node->pos, &wind_node->prev, &moved);
                    psvec_scale_add(&wind_node->vel, &moved, 0.2f, &wind_node->vel);
                    wind_node->vel.z += start_weight * (0.0012f * rand_unit());
                    if (wind_index < acc->node_count / 2) {
                        wind_node->vel.y +=
                            start_weight * ((0.0038f + (0.001f * wind_index) / (acc->node_count / 2)) * rand_unit() - 0.001f);
                    } else {
                        wind_node->vel.y += start_weight *
                            ((0.0038f + (0.001f * (acc->node_count - wind_index)) / (acc->node_count / 2)) * rand_unit() -
                                0.001f);
                    }
                    phase = wind_index / 4;
                    wind_node->vel.x += start_weight *
                        (0.0006f * mathutil_sin((-32768.0f + (65536.0f * ((phase + game_frame_count) % 39)) / 39.0f)));
                    wind_node->vel.x += end_weight * (0.0012f * rand_unit());
                    if (wind_index < acc->node_count / 2) {
                        wind_node->vel.y += end_weight * ((0.0015f + (0.0005f * wind_index) / (acc->node_count / 2)) * rand_unit());
                    } else {
                        wind_node->vel.y += end_weight *
                            ((0.0015f + (0.0005f * (acc->node_count - wind_index)) / (acc->node_count / 2)) * rand_unit());
                    }
                    wind_node->vel.z -= end_weight *
                        (0.0006f * mathutil_sin((-32768.0f + (65536.0f * ((phase + game_frame_count) % 29)) / 29.0f)));
                }
            } else {
                for (wind_index = 0, wind_node = acc->nodes; wind_index < acc->node_count; wind_index++, wind_node++) {
                    Vec3 moved;
                    s32 column;
                    f32 start_weight, end_weight;
                    s32 phase;
                    column = wind_index % cols;
                    end_weight = 0.2f + (0.8f * column) / 9.0f;
                    start_weight = 0.2f + (0.8f * (cols - column)) / 9.0f;
                    psvec_scale(&wind_node->vel, 0.8f, &wind_node->vel);
                    psvec_sub(&wind_node->pos, &wind_node->prev, &moved);
                    psvec_scale_add(&wind_node->vel, &moved, 0.2f, &wind_node->vel);
                    wind_node->vel.x -= start_weight * (0.0012f * rand_unit());
                    if (wind_index < acc->node_count / 2) {
                        wind_node->vel.y +=
                            start_weight * ((0.0038f + (0.001f * wind_index) / (acc->node_count / 2)) * rand_unit() - 0.001f);
                    } else {
                        wind_node->vel.y += start_weight *
                            ((0.0038f + (0.001f * (acc->node_count - wind_index)) / (acc->node_count / 2)) * rand_unit() -
                                0.001f);
                    }
                    phase = wind_index / 4;
                    wind_node->vel.z += start_weight *
                        (0.0006f * mathutil_sin((-32768.0f + (65536.0f * ((phase + game_frame_count) % 39)) / 39.0f)));
                    wind_node->vel.z += end_weight * (0.0012f * rand_unit());
                    if (wind_index < acc->node_count / 2) {
                        wind_node->vel.y += end_weight * ((0.0015f + (0.0005f * wind_index) / (acc->node_count / 2)) * rand_unit());
                    } else {
                        wind_node->vel.y += end_weight *
                            ((0.0015f + (0.0005f * (acc->node_count - wind_index)) / (acc->node_count / 2)) * rand_unit());
                    }
                    wind_node->vel.x += end_weight *
                        (0.0006f * mathutil_sin((-32768.0f + (65536.0f * ((phase + game_frame_count) % 29)) / 29.0f)));
                }
            }
        } else {
            Vec3 push;
            Vec3 target;
            Vec3 moved;
            if (acc->timer < 30) {
                joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
                for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                    mathutil_mtxA_from_mtx(joint->mtx);
                    mathutil_mtxA_tf_point(&node->rest, &target);
                    psvec_sub(&node->pos, &target, &push);
                    mathutil_vec_normalize_len(&push);
                    psvec_scale_add(&node->vel, &push, -0.001f, &node->vel);
                }
            }
            acc->timer--;
            if (acc->timer < 0) {
                acc->timer = rand15() % 10 + 30;
            }
            for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
                accessory_get_random_vec(&random);
                accessory_calc_node_velocity_random(node, &moved, &random);
            }
        }
        accessory_calc_normals(acc, cols);
        for (i = 0, k = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            if (!(node->flags & ACCESSORY_NODE_FIXED)) {
                accessory_saved_node_pos[k] = node->pos;
                if (accessory_saved_node_pos[k].y < 0.0f) {
                    accessory_saved_node_pos[k].y = 0.0001f;
                }
                k++;
            }
        }
        mathutil_mtxA_from_mtx(acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]].mtx);
        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            f32 y;
            u32 j;
            if (node->pos.y < 0.0f) {
                y = node->pos.y;
                node->pos.y = 0.0001f;
            } else {
                y = node->pos.y;
            }
            for (j = 0; (s32)j < node->vertex_count; j++) {
                mathutil_mtxA_rigid_inv_tf_point(&node->pos, &vertices[node->vertices[j]].pos);
            }
            node->pos.y = y;
        }
    }
}
#undef LINKFIX

void accessory_init_sherlok_mant_o(Accessory *acc) {
    AccessoryNode *h;
    u32 j;
    AccessoryNode *other_group;
    s32 n;
    u32 k;
    AccessoryNode *start;
    u32 rounds;
    u32 i;
    AccessoryNode *g;
    s32 num;

    if (acc == NULL) {
        return;
    }
    num = accessory_get_column_num(acc->owner, 9);
    accessory_init_nodes(acc);

    k = 0;
    g = acc->nodes;
    for (; k < acc->node_count; k++, g++) {
        if (g->flags & ACCESSORY_NODE_FIXED) {
            g->flags = 0;
            g->weight = -1.0f;
        } else {
            g->flags = ACCESSORY_NODE_FIXED;
            g->weight = 0.0f;
        }
    }

    g = acc->nodes;
    for (k = 0; k < acc->node_count; k++, g++) {
        j = k + 1;
        h = &acc->nodes[k] + 1;
        for (; j < acc->node_count; j++, h++) {
            if (g->flags == 0 && h->flags != 0) {
                accessory_swap(g, h, sizeof(AccessoryNode));
            }
        }
    }

    g = acc->nodes;
    for (k = 0; k < acc->node_count; k++, g++) {
        h = &acc->nodes[k] + 1;
        for (j = k + 1; j < acc->node_count; j++, h++) {
            if (g->flags == h->flags && g->pos.x < h->pos.x) {
                accessory_swap(g, h, sizeof(AccessoryNode));
            }
        }
    }

    n = num;
    g = acc->nodes;
    for (k = 0; k < num; k++, g++) {
        for (j = k + 1, h = g + 1; j < num; j++, h++) {
            if (g->pos.z > h->pos.z) {
                accessory_swap(g, h, sizeof(AccessoryNode));
            }
        }
    }
    g = acc->nodes + n;
    for (k = n; k < num * 2; k++, g++) {
        for (j = k + 1, h = g + 1; j < num * 2; j++, h++) {
            if (g->pos.z > h->pos.z) {
                accessory_swap(g, h, sizeof(AccessoryNode));
            }
        }
    }

    start = acc->nodes;
    for (i = 0; i < acc->node_count; i++) {
        if (start->flags != 0 && start[1].flags == 0) {
            break;
        }
        start++;
    }
    start++;
    rounds = (acc->node_count - (start - acc->nodes)) / n;

    for (k = 0; k < rounds; k++) {
        for (i = 0; i < n; i++) {
            start[i].weight = -(f32)(k + 1) / (rounds + 1);
        }
        h = start;
        for (j = 0; j < n; j++, h++) {
            for (i = j + 1, other_group = h + 1; i < n; i++, other_group++) {
                if (h->pos.z > other_group->pos.z) {
                    accessory_swap(h, other_group, sizeof(AccessoryNode));
                }
            }
        }
        start += n;
    }
}

void accessory_update_sherlok_mant_o(Accessory *self)
{
    s32 i;
    s32 n;
    AccessoryNode *part;
    SkeletonJoint *joint;

    if (self == 0) {
        return;
    }
    if (self->model == 0) {
        return;
    }
    accessory_restart(self);

    joint = &self->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]];
    n = 0;
    part = self->nodes;
    for (i = 0; i < self->node_count; i++, part++) {
        if (part->flags & ACCESSORY_NODE_FIXED) {
            mathutil_mtxA_from_mtx(joint->mtx);
            mathutil_mtxA_tf_point(&part->rest, &part->pos);
        }
        else {
            part->pos = accessory_saved_node_pos[n];
            n++;
        }
    }

    accessory_skin(self);
}

/* Builds the cape SPADE_MANT: sorts the nodes into rows, pinned row first, and links neighbours. */
void accessory_init_spade_mant(Accessory *rope) {
    u32 i;
    u32 other_column;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *row_nodes;
    AccessoryNode *n;
    s32 last;
    u32 j;
    AccessoryNode *other;
    u32 k;
    u32 rows;
    s32 cols;

    if (rope == NULL) {
        return;
    }
    cols = (rope->owner->lod == 2) ? 8 : 12;
    accessory_init_nodes(rope);

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        if (n->flags & ACCESSORY_NODE_FIXED) {
            n->flags = 0;
            n->weight = -1.0f;
        } else {
            n->flags = ACCESSORY_NODE_FIXED;
            n->weight = 0.0f;
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == 0 && b->flags != 0) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.x > b->pos.x) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < cols; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols; j++, b++) {
            if (a->pos.z > b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = cols, a = &rope->nodes[cols]; i < cols * 2; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols * 2; j++, b++) {
            if (a->pos.z > b->pos.z) {
                accessory_swap(a, b, sizeof(AccessoryNode));
            }
        }
    }

    row_nodes = rope->nodes;
    for (i = 0; i < rope->node_count; i++) {
        if (row_nodes->flags != 0 && row_nodes[1].flags == 0) {
            break;
        }
        row_nodes++;
    }
    row_nodes++;

    rows = (rope->node_count - (row_nodes - rope->nodes)) / cols;
    for (j = 0; j < rows; j++) {
        for (i = 0; i < cols; i++) {
            row_nodes[i].weight = -(f32)(j + 1) / (rows + 1);
        }
        for (i = 0, n = row_nodes; i < cols; i++, n++) {
            for (other_column = i + 1, other = n + 1; other_column < cols; other_column++, other++) {
                if (n->pos.z > other->pos.z) {
                    accessory_swap(n, other, sizeof(AccessoryNode));
                }
            }
        }
        row_nodes += cols;
    }

    rows = rope->node_count / cols;
    rope->link_count = rows * ((u32)cols - 1) + (rows - 1) * cols + (cols - 1) * 4;
    rope->links = alloc_zeroed_from_heap(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x279A);

    last = cols - 1;
    for (i = 0, k = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + cols + 1;
        rope->links[k].length = accessory_calc_node_dist_sq(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a + 1;
        rope->links[k].b = a + cols;
        rope->links[k].length = accessory_calc_node_dist_sq(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a + cols;
        rope->links[k].b = a + cols + 1 + cols;
        rope->links[k].length = accessory_calc_node_dist_sq(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, b = rope->nodes; i < last; i++, b++) {
        rope->links[k].a = b + cols + 1;
        rope->links[k].b = b + cols + cols;
        rope->links[k].length = accessory_calc_node_dist_sq(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - 1; i++, a++) {
        if ((i + 1) % cols != 0) {
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = accessory_calc_node_dist_sq(a, (a + 1));
            k++;
        }
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - cols; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + (u32)cols;
        rope->links[k].length = accessory_calc_node_dist_sq(a, (a + (u32)cols));
        k++;
    }
}

static inline void accessory_pull_nodes_to_rest(Accessory *r, Vec3 *anchor, Vec3 *diff) {
    SkeletonJoint *bone;
    AccessoryNode *n;
    u32 i;
    bone = &r->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[r->part]];
    n = r->nodes;
    for (i = 0; i < r->node_count; i++, n++) {
        f32 pos_y;
        mathutil_mtxA_from_mtx(bone->mtx);
        mathutil_mtxA_tf_point(&n->rest, anchor);
        diff->x = n->pos.x - anchor->x;
        pos_y = n->pos.y;
        diff->y = pos_y - anchor->y;
        diff->z = n->pos.z - anchor->z;
        mathutil_vec_normalize_len(diff);
        n->vel.x -= 0.001f * diff->x;
        n->vel.y -= 0.001f * diff->y;
        n->vel.z -= 0.001f * diff->z;
    }
}

/* Moves the cape SPADE_MANT: gravity, link lengths, the spheres of the body, a pull back to the rest shape, and
 * random wind; then skins the model. */
void accessory_update_spade_mant(Accessory *acc) {
    Vec3 delta, noise, diff, anchor;
    f32 length;
    AccessoryLink *link;
    AccessoryNode *node, *b, *n;
    u32 i;
    u32 solve_iterations;
    u32 compress_count, pass, ndiv;
    f32 hip_x, hip_y, zero, thigh_x0, thigh_x1, shin_y0, shin_x1, shin_y1, outerx, lowx, lowy;

    if (acc && acc->model) {
        accessory_restart(acc);
        ndiv = (acc->owner->lod == 2) ? 8 : 12;
        for (i = 0, n = acc->nodes; i < acc->node_count; i++, n++) {
            if (!(n->flags & ACCESSORY_NODE_FIXED)) {
                n->prev = n->pos;
                n->pos.x += n->vel.x;
                n->pos.y += n->vel.y;
                n->pos.z += n->vel.z;
                n->pos.y -= 0.0013611111376020642;
                n->vel.y -= 0.0027222224f;
            }
        }
        accessory_place_fixed_nodes(acc);
        solve_iterations = (acc->owner->lod == 2) ? 2 : 4;
        zero = 0.0f;
        hip_y = 0.082f;
        hip_x = 0.047f;
        thigh_x0 = -0.004f;
        thigh_x1 = 0.12f;
        shin_y0 = -0.019f;
        compress_count = (ndiv - 1) * 4;
        for (pass = 0; pass < solve_iterations; pass++) {
            link = acc->links;
            for (i = 0; i < acc->link_count; i++, link++) {
                node = link->a;
                b = link->b;
                if (node && b) {
                    length = accessory_calc_link_delta_len_sq(&node->pos, &b->pos, &delta);
                    if (length - 0.0001f > link->length) {
                        f32 inv = mathutil_rsqrt_and_sqrt(length, &length);
                        f32 rest = mathutil_sqrt(link->length);
                        f32 share_a, share_b, sum, weight_a, weight_b;
                        length = inv * (length - rest);
                        psvec_scale(&delta, length, &delta);
                        weight_a = node->weight;
                        weight_b = b->weight;
                        sum = 1.0f / (weight_a + weight_b);
                        share_a = weight_a * sum;
                        share_b = weight_b * sum;
                        psvec_scale_add(&node->pos, &delta, -share_a, &node->pos);
                        psvec_scale_add(&b->pos, &delta, share_b, &b->pos);
                    }
                    if (0.001f + length < link->length && i < compress_count) {
                        f32 inv = mathutil_rsqrt_and_sqrt(length, &length);
                        f32 rest = mathutil_sqrt(link->length);
                        f32 share_a, share_b, sum, weight_b, weight_a;
                        length = inv * (length - rest);
                        psvec_scale(&delta, length, &delta);
                        weight_a = node->weight;
                        weight_b = b->weight;
                        sum = 1.0f / (weight_a + weight_b);
                        share_a = weight_a * sum;
                        share_b = weight_b * sum;
                        psvec_scale_add(&node->pos, &delta, -share_a, &node->pos);
                        psvec_scale_add(&b->pos, &delta, share_b, &b->pos);
                    }
                    if ((node->pos.y < 0.0f || b->pos.y < 0.0f) &&
                        !(node->flags & ACCESSORY_NODE_FIXED) && !(b->flags & ACCESSORY_NODE_FIXED)) {
                        f32 inv;
                        f32 rest, share_a, share_b, sum, weight_b, weight_a;
                        if (node->pos.y < 0.0f) node->pos.y = 1e-5f;
                        if (b->pos.y < 0.0f) b->pos.y = 1e-5f;
                        psvec_sub(&node->pos, &b->pos, &delta);
                        length = vec3_len_sq(&delta);
                        inv = mathutil_rsqrt_and_sqrt(length, &length);
                        rest = mathutil_sqrt(link->length);
                        length = inv * (length - rest);
                        psvec_scale(&delta, length, &delta);
                        weight_a = node->weight;
                        weight_b = b->weight;
                        sum = 1.0f / (weight_a + weight_b);
                        share_a = weight_a * sum;
                        share_b = weight_b * sum;
                        psvec_scale_add(&node->pos, &delta, -share_a, &node->pos);
                        psvec_scale_add(&b->pos, &delta, share_b, &b->pos);
                    }
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_KOSI, hip_x, hip_y, zero, 0.010404f, 0.102f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, thigh_x0, zero, zero, 0.0036f, 0.06f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, thigh_x1, zero, zero, 0.005625f, 0.075f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, zero, shin_y0, zero, 0.005625f, 0.075f);
            shin_y1 = -0.028f;
            shin_x1 = 0.265f;
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, shin_x1, shin_y1, zero, 0.0121f, 0.11f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, thigh_x0, zero, zero, 0.0036f, 0.06f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, thigh_x1, zero, zero, 0.005625f, 0.075f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, zero, shin_y0, zero, 0.005625f, 0.075f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, shin_x1, shin_y1, zero, 0.0121f, 0.11f);
            outerx = 0.08f;
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_R, outerx, zero, zero, 0.0064f, 0.08f);
            lowy = -0.025f;
            lowx = 0.138f;
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_R, lowx, lowy, zero, 0.011024999f, 0.105f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MOMO_L, outerx, zero, zero, 0.0064f, 0.08f);
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_SUNE_L, lowx, lowy, zero, 0.011024999f, 0.105f);
        }
        if (acc->timer < 35) {
            accessory_pull_nodes_to_rest(acc, &anchor, &diff);
        }
        acc->timer--;
        if (acc->timer < 0) {
            s32 random;
            random = rand15();
            acc->timer = random % 20 + 40;
        }
        for (i = 0, n = acc->nodes; i < acc->node_count; i++, n++) {
            accessory_get_random_vec(&noise);
            n->vel.x *= 0.59;
            n->vel.y *= 0.59;
            n->vel.z *= 0.59;
            n->vel.x += 0.4 * (n->pos.x - n->prev.x);
            n->vel.y += 0.4 * (n->pos.y - n->prev.y);
            n->vel.z += 0.4 * (n->pos.z - n->prev.z);
            n->vel.x += 0.5 * noise.x;
            n->vel.y += 0.5 * noise.y;
            n->vel.z += 0.5 * noise.z;
        }
        accessory_calc_normals(acc, ndiv);
        accessory_skin(acc);
    }
}

/* Builds DAIGOROH_JACKET: sorts the nodes into rows, pinned ones first, and links neighbours. */
void accessory_init_daigoroh_jacket(Accessory *acc) {
    AccessoryNode *sort_row;
    u32 jRow;
    AccessoryNode *aRow;
    AccessoryNode *sort_node;
    AccessoryNode *bFirst;
    AccessoryNode *later_node;
    u32 kRow;
    AccessoryNode *sort_other;
    AccessoryNode *other;
    AccessoryNode *bRow;
    u32 j;
    u32 other_idx;
    u32 rows;
    u32 n;
    u32 i;
    AccessoryNode *node;
    f32 row_weight;

    if (acc != NULL) {
        accessory_init_nodes(acc);

        node = acc->nodes;
        for (i = 0; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag(node);
        }

        sort_row = acc->nodes;
        for (i = 0; i < acc->node_count; i++, sort_row++) {
            j = i + 1;
            other = acc->nodes + i + 1;
            for (; j < acc->node_count; j++, other++) {
                if (sort_row->flags == 0 && other->flags != 0) {
                    accessory_swap(sort_row, other, sizeof(AccessoryNode));
                }
            }
        }

        sort_row = acc->nodes;
        for (i = 0; i < acc->node_count; i++, sort_row++) {
            later_node = acc->nodes + i + 1;
            for (j = i + 1; j < acc->node_count; j++, later_node++) {
                if (sort_row->flags == later_node->flags && sort_row->pos.x < later_node->pos.x) {
                    accessory_swap(sort_row, later_node, sizeof(AccessoryNode));
                }
            }
        }

        sort_row = acc->nodes;
        for (i = 0; i < acc->node_count / 9; i++, sort_row += 9) {
            for (j = 0, sort_node = sort_row; j < 9; j++, sort_node++) {
                for (other_idx = j + 1, sort_other = sort_node + 1; other_idx < 9; other_idx++, sort_other++) {
                    if (sort_node->pos.z < sort_other->pos.z) {
                        accessory_swap(sort_node, sort_other, sizeof(AccessoryNode));
                    }
                }
            }
        }

        for (sort_row = acc->nodes, i = 0; i < 9; i++, sort_row++) {
            for (j = i + 1, bFirst = sort_row + 1; j < 9; j++, bFirst++) {
                if (sort_row->pos.z > 0.0f && bFirst->pos.z > 0.0f && sort_row->pos.y > bFirst->pos.y) {
                    accessory_swap(sort_row, bFirst, sizeof(AccessoryNode));
                } else if (sort_row->pos.z <= 0.0f && bFirst->pos.z <= 0.0f && sort_row->pos.y < bFirst->pos.y) {
                    accessory_swap(sort_row, bFirst, sizeof(AccessoryNode));
                }
            }
        }

        sort_row = acc->nodes;
        for (i = 0; i < acc->node_count; i++, sort_row++) {
            if (sort_row->flags != 0 && sort_row[1].flags == 0) {
                break;
            }
        }
        sort_row++;
        rows = (acc->node_count - (sort_row - acc->nodes)) / 9;

        for (i = 0; i < rows; i++, sort_row += 9) {
            for (j = 0; j < 9; j += 3) {
                row_weight = -(f32)(i + 1) / (rows + 1);
                sort_row[j].weight = row_weight;
                sort_row[j + 1].weight = row_weight;
                sort_row[j + 2].weight = row_weight;
            }
            for (aRow = sort_row, jRow = 0; jRow < 9; jRow++, aRow++) {
                for (kRow = jRow + 1, bRow = aRow + 1; kRow < 9; kRow++, bRow++) {
                    if (aRow->pos.z > 0.0f && bRow->pos.z > 0.0f && aRow->pos.y > bRow->pos.y) {
                        accessory_swap(aRow, bRow, sizeof(AccessoryNode));
                    } else if (aRow->pos.z <= 0.0f && bRow->pos.z <= 0.0f && aRow->pos.y < bRow->pos.y) {
                        accessory_swap(aRow, bRow, sizeof(AccessoryNode));
                    }
                }
            }
        }

        acc->link_count = (acc->node_count / 9) * 8 + (acc->node_count / 9 - 1) * 9;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x2904);

        n = 0;
        sort_row = acc->nodes;
        for (i = 0; i < acc->node_count - 1; i++, sort_row++) {
            if ((i + 1) % 9 != 0) {
                acc->links[n].a = sort_row;
                acc->links[n].b = sort_row + 1;
                acc->links[n].length = accessory_calc_node_dist_sq(sort_row, sort_row + 1);
                n++;
            }
        }

        sort_row = acc->nodes;
        for (i = 0; i < acc->node_count - 9; i++, sort_row++) {
            acc->links[n].a = sort_row;
            acc->links[n].b = sort_row + 9;
            acc->links[n].length = accessory_calc_node_dist_sq(sort_row, sort_row + 9);
            n++;
        }
    }
}

void accessory_update_daigoroh_jacket(Accessory *acc) {
    u32 link_index;
    u32 speed_index;
    f32 len;
    AccessoryLink *link;
    Vec3 delta;
    AccessoryNode *speed_node;
    u32 k;
    AccessoryNode *a;
    AccessoryNode *b;
    Vec3 random;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (k = 0; k < 4; k++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.049f, -0.016f, 0.0f, 0.006561f, 0.081f);
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            accessory_get_random_vec(&random);
            speed_node->vel.x *= 0.8;
            speed_node->vel.y *= 0.8;
            speed_node->vel.z *= 0.8;
            speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
            speed_node->vel.x += 0.5 * random.x;
            speed_node->vel.y += 0.5 * random.y;
            speed_node->vel.z += 0.5 * random.z;
        }
        accessory_skin(acc);
    }
}

/* Builds LILY_JACKET: sorts the nodes into rows of thirteen, pinned ones first, and links neighbours. */
void accessory_init_lily_jacket(Accessory *acc) {
    u32 div;
    u32 j;
    AccessoryNode *other;
    u32 k;
    u32 rows;
    u32 i;
    u32 count;
    u32 n;
    u32 row_total;
    AccessoryNode *base;
    AccessoryNode *node;
    AccessoryNode *next_in_row;
    f32 num;

    if (acc != NULL) {
        accessory_init_nodes(acc);

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            accessory_swap_fixed_flag(node);
        }

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            for (j = i + 1, other = acc->nodes + i + 1; j < acc->node_count; j++, other++) {
                if (node->flags == 0 && other->flags != 0) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
            for (j = i + 1, other = acc->nodes + i + 1; j < acc->node_count; j++, other++) {
                if (node->flags == other->flags && node->pos.x < other->pos.x) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, node = acc->nodes; i < acc->node_count / 13; i++, node += 13) {
            for (j = 0, other = node; j < 13; j++, other++) {
                for (k = j + 1, next_in_row = other + 1; k < 13; k++, next_in_row++) {
                    if (other->pos.z < next_in_row->pos.z) {
                        accessory_swap(other, next_in_row, sizeof(AccessoryNode));
                    }
                }
            }
        }

        /* first row: positive-z entries by descending y, the rest by ascending y */
        for (i = 0, node = acc->nodes; i < 13; i++, node++) {
            for (j = i + 1, other = node + 1; j < 13; j++, other++) {
                if (node->pos.z > 0.0f && other->pos.z > 0.0f && node->pos.y > other->pos.y) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                } else if (node->pos.z <= 0.0f && other->pos.z <= 0.0f && node->pos.y < other->pos.y) {
                    accessory_swap(node, other, sizeof(AccessoryNode));
                }
            }
        }

        base = acc->nodes;
        count = acc->node_count;
        node = base;
        for (i = 0; i < count; i++) {
            if (node->flags != 0 && node[1].flags == 0) {
                break;
            }
            node++;
        }
        node++;
        rows = (count - (node - base)) / 13;
        div = rows + 1;
        for (i = 0; i < rows; i++, node += 13) {
            num = -(f32)(i + 1);
            for (j = 0; j < 13; j++) {
                node[j].weight = num / div;
            }
            for (j = 0, other = node; j < 13; j++, other++) {
                for (k = j + 1, next_in_row = other + 1; k < 13; k++, next_in_row++) {
                    if (other->pos.z > 0.0f && next_in_row->pos.z > 0.0f && other->pos.y > next_in_row->pos.y) {
                        accessory_swap(other, next_in_row, sizeof(AccessoryNode));
                    } else if (other->pos.z <= 0.0f && next_in_row->pos.z <= 0.0f && other->pos.y < next_in_row->pos.y) {
                        accessory_swap(other, next_in_row, sizeof(AccessoryNode));
                    }
                }
            }
        }

        row_total = acc->node_count / 13;
        acc->link_count = row_total * 12 + (row_total - 1) * 13;
        acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x29F7);

        n = 0;
        node = acc->nodes;
        for (i = 0; i < acc->node_count - 1; i++, node++) {
            if ((i + 1) % 13 != 0) {
                acc->links[n].a = node;
                acc->links[n].b = node + 1;
                acc->links[n].length = accessory_calc_node_dist_sq(node, (node + 1));
                n++;
            }
        }

        node = acc->nodes;
        for (i = 0; i < acc->node_count - 13; n++, i++, node++) {
            acc->links[n].a = node;
            acc->links[n].b = node + 13;
            acc->links[n].length = accessory_calc_node_dist_sq(node, (node + 13));
        }
    }
}

void accessory_update_lily_jacket(Accessory *acc) {
    u32 link_index;
    u32 speed_index;
    f32 len;
    AccessoryLink *link;
    Vec3 delta;
    AccessoryNode *speed_node;
    u32 k;
    AccessoryNode *a;
    AccessoryNode *b;
    Vec3 random;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (k = 0; k < 4; k++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
            accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.038f, -0.008f, 0.0f, 0.0047609997f, 0.069f);
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            accessory_get_random_vec(&random);
            speed_node->vel.x *= 0.8;
            speed_node->vel.y *= 0.8;
            speed_node->vel.z *= 0.8;
            speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
            speed_node->vel.x += 0.5 * random.x;
            speed_node->vel.y += 0.5 * random.y;
            speed_node->vel.z += 0.5 * random.z;
        }
        accessory_skin(acc);
    }
}

void accessory_init_lily_eri(Accessory *acc) {
    u32 i;
    AccessoryNode *node;
    f32 min_value;
    f32 max_value;
    f32 range;
    f32 value_off;
    f32 value_on;

    if (acc != 0) {
        accessory_init_nodes(acc);

        i = 0;
        node = acc->nodes;
        value_on = -1.0f;
        value_off = 0.0f;
        while (i < acc->node_count) {
            if ((node->flags & 1) != 0) {
                node->weight = value_on;
                node->flags = 0;
            } else {
                node->weight = value_off;
                node->flags = 1;
            }
            i++;
            node++;
        }

        node = acc->nodes;
        min_value = 100000.0f;
        max_value = -100000.0f;
        i = 0;
        while (i < acc->node_count) {
            if (node->pos.x < min_value) {
                min_value = node->pos.x;
            }
            if (node->pos.x > max_value) {
                max_value = node->pos.x;
            }
            i++;
            node++;
        }

        range = max_value - min_value;
        value_on = -1.0f;
        node = acc->nodes;
        i = 0;
        while (i < acc->node_count) {
            node->weight = value_on +
                (node->pos.x - min_value) / range;
            i++;
            node++;
        }
    }
}

void accessory_update_lily_eri(Accessory *acc) {
    u32 pull_idx;
    u32 speed_index;
    u32 clamp_idx;
    AccessoryNode *speed_node;
    AccessoryNode *clamp_node;
    u32 move_idx;
    SkeletonJoint *clamp_joint;
    AccessoryNode *pull_node;
    AccessoryNode *move_node;
    Vec3 random;
    SkeletonJoint *pull_joint;
    Vec3 pull_target;
    Vec3 dif;
    Vec3 target;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            accessory_get_random_vec(&random);
            move_node->prev = move_node->pos;
            move_node->pos.x += move_node->vel.x + 0.5 * random.x;
            move_node->pos.y += move_node->vel.y + 0.5 * random.y;
            move_node->pos.z += move_node->vel.z + 0.5 * random.z;
            move_node->vel.x += random.x;
            move_node->vel.y += random.y;
            move_node->vel.z += random.z;
        }
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            f32 stiffness;
            stiffness = PPC_FABS(pull_node->weight);
            stiffness *= stiffness;
            if (stiffness < 0.2f)
                stiffness = 0.2f;
            if (stiffness > 0.98f)
                stiffness = 0.98f;
            mathutil_mtxA_from_mtx(pull_joint->mtx);
            mathutil_mtxA_tf_point(&pull_node->rest, &pull_target);
            {
                f32 x, y, z;
                x = stiffness * (pull_target.x - pull_node->pos.x);
                y = 0.98 * (pull_target.y - pull_node->pos.y);
                z = stiffness * (pull_target.z - pull_node->pos.z);
                pull_node->pos.x += x;
                pull_node->pos.y += y;
                pull_node->pos.z += z;
            }
        }
        clamp_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            f32 distance;
            mathutil_mtxA_from_mtx(clamp_joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            distance = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (distance > 0.0004f) {
                distance = mathutil_sqrt(0.0004f / distance);
                clamp_node->pos.x = target.x + dif.x * distance;
                clamp_node->pos.y = target.y + dif.y * distance;
                clamp_node->pos.z = target.z + dif.z * distance;
                clamp_node->prev = clamp_node->pos;
            }
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            speed_node->vel.x = 0.95f * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y = 0.98f * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z = 0.95f * (speed_node->pos.z - speed_node->prev.z);
        }
        accessory_skin(acc);
    }
}

/* Builds the trouser cloth DIGIBOY_MOMO (thigh): sorts the nodes by height into rings of eight and links
 * neighbours. */
void accessory_init_digiboy_momo(Accessory *acc) {
    u32 column;
    u32 node_idx;
    AccessoryNode *all_node;
    AccessoryNode *nodes;
    AccessoryNode *scan_node;
    AccessoryNode *node_c;
    AccessoryNode *front;
    AccessoryNode *back;
    AccessoryNode *src;
    u32 in_ring;
    u32 sorted_index;
    AccessoryNode *node;
    AccessoryNode *dst;
    AccessoryNode *ring_node;
    AccessoryNode * ring_base;
    AccessoryNode sorted[8];
    u32 index;
    u32 other_index;
    u32 other_in_ring;
    u32 ring_index;
    u32 link_index;
    f32 t;
    AccessoryNode *ring;
    AccessoryNode *node_b;

    if (acc == NULL) {
        return;
    }
    accessory_init_nodes(acc);

    node_idx = 0;
    all_node = acc->nodes;
    for (; node_idx < acc->node_count; node_idx++, all_node++) {
        if (all_node->flags & ACCESSORY_NODE_FIXED) {
            all_node->weight = -1.0f;
            all_node->flags = 0;
        } else {
            all_node->weight = 0.0f;
            all_node->flags = ACCESSORY_NODE_FIXED;
        }
    }

    /* sort by height */
    all_node = acc->nodes;
    for (node_idx = 0; node_idx < acc->node_count; node_idx++, all_node++) {
        node_b = &acc->nodes[node_idx] + 1;
        for (other_index = node_idx + 1; other_index < acc->node_count; other_index++, node_b++) {
            if (all_node->pos.x > node_b->pos.x) {
                accessory_swap(all_node, node_b, sizeof(AccessoryNode));
            }
        }
    }

    /* move the first raised pinned node to the end */
    nodes = acc->nodes;
    scan_node = nodes;
    for (index = 0; index < acc->node_count; index++, scan_node++) {
        if (scan_node->pos.x > 0.05f && (scan_node->flags & ACCESSORY_NODE_FIXED)) {
            node_b = scan_node;
            break;
        }
    }
    for (node_idx = node_b - nodes; node_idx < acc->node_count - 1; node_idx++, node_b++) {
        accessory_swap(node_b, (node_b + 1), sizeof(AccessoryNode));
    }

    /* order each ring of eight */
    ring = acc->nodes;
    for (ring_index = 0; ring_index < acc->node_count / 8; ring_index++, ring += 8) {
        for (index = 0, node_b = ring; index < 8; index++, node_b++) {
            other_in_ring = index + 1;
            node_c = node_b + 1;
            for (; other_in_ring < 8; other_in_ring++, node_c++) {
                if (node_b->pos.y < node_c->pos.y) {
                    accessory_swap(node_b, node_c, sizeof(AccessoryNode));
                }
            }
        }
        front = sorted;
        *front = ring[0];
        front++;
        back = sorted;
        back += 7;
        node = ring + 1;
        for (in_ring = 1; in_ring < 8; in_ring++, node++) {
            if (node->pos.z > 0.0f) {
                *front = *node;
                front++;
            } else {
                *back = *node;
                back--;
            }
        }
        t = -(f32)ring_index;
        dst = ring;
        src = sorted;
        for (sorted_index = 0; sorted_index < 8; sorted_index++, dst++, src++) {
            *dst = *src;
            dst->weight = t / (acc->node_count / 8 - 1);
        }
    }

    acc->link_count = 0x40;
    acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x2DF1);

    link_index = 0;
    ring_base = acc->nodes;
    for (ring_index = 0; ring_index < acc->node_count / 8 - 1; ring_index++, ring_base += 8) {
        ring_node = ring_base;
        for (other_index = 0; other_index < 7; other_index++, ring_node++) {
            acc->links[link_index].a = ring_node;
            acc->links[link_index].b = ring_node + 1;
            acc->links[link_index].length = accessory_calc_node_dist_sq(ring_node, (ring_node + 1));
            link_index++;
        }
        acc->links[link_index].a = &ring_base[7];
        acc->links[link_index].b = ring_base;
        acc->links[link_index].length = accessory_calc_node_dist_sq(&ring_base[7], ring_base);
        link_index++;
    }
    ring_base = acc->nodes;
    for (ring_index = 0; ring_index < acc->node_count / 8 - 1; ring_index++, ring_base += 8) {
        scan_node = ring_base;
        for (column = 0; column < 8; column++, scan_node++) {
            acc->links[link_index].a = scan_node;
            acc->links[link_index].b = scan_node + 8;
            acc->links[link_index].length = accessory_calc_node_dist_sq(scan_node, (scan_node + 8));
            link_index++;
        }
    }
}

void accessory_update_digiboy_momo(Accessory *acc) {
    u32 link_index;
    Vec3 delta;
    u32 pass;
    u32 move_idx;
    Vec3 random;
    AccessoryLink *link;
    u32 clamp_idx;
    Vec3 pull_target;
    u32 pull_idx;
    AccessoryNode *clamp_node;
    AccessoryNode *move_node;
    Vec3 dif;
    AccessoryNode *a;
    AccessoryNode *pull_node;
    f32 len;
    SkeletonJoint *clamp_joint;
    SkeletonJoint *pull_joint;
    AccessoryNode *b;
    Vec3 target;
    if (acc && acc->model) {
        accessory_restart(acc);
        for (move_idx = 0, move_node = acc->nodes; move_idx < acc->node_count; move_idx++, move_node++) {
            if (!(move_node->flags & ACCESSORY_NODE_FIXED)) {
                accessory_get_random_vec(&random);
                move_node->prev = move_node->pos;
                move_node->pos.x += move_node->vel.x + 0.5 * random.x;
                move_node->pos.y += move_node->vel.y + 0.5 * random.y;
                move_node->pos.z += move_node->vel.z + 0.5 * random.z;
                move_node->pos.y -= 0.0013611111376020642;
                move_node->vel.x += random.x;
                move_node->vel.y += random.y;
                move_node->vel.z += random.z;
                move_node->vel.y -= 0.0027222224f;
            }
        }
        accessory_place_fixed_nodes(acc);
        for (pass = 0; pass < 2; pass++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    len = accessory_calc_link_delta_len_sq(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
        }
        pull_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (pull_idx = 0, pull_node = acc->nodes; pull_idx < acc->node_count; pull_idx++, pull_node++) {
            if (!(pull_node->flags & ACCESSORY_NODE_FIXED)) {
                f32 z, y, x;
                mathutil_mtxA_from_mtx(pull_joint->mtx);
                mathutil_mtxA_tf_point(&pull_node->rest, &pull_target);
                x = 0.35f * (pull_target.x - pull_node->pos.x) * (1.0 - PPC_FABS(pull_node->weight));
                y = 0.35f * (pull_target.y - pull_node->pos.y) * (1.0 - PPC_FABS(pull_node->weight));
                z = 0.35f * (pull_target.z - pull_node->pos.z) * (1.0 - PPC_FABS(pull_node->weight));
                pull_node->pos.x += x;
                pull_node->pos.y += y;
                pull_node->pos.z += z;
            }
        }
        clamp_joint = &acc->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[acc->part]];
        for (clamp_idx = 0, clamp_node = acc->nodes; clamp_idx < acc->node_count; clamp_idx++, clamp_node++) {
            f32 distance;
            mathutil_mtxA_from_mtx(clamp_joint->mtx);
            mathutil_mtxA_tf_point(&clamp_node->rest, &target);
            distance = accessory_calc_link_delta_len_sq(&clamp_node->pos, &target, &dif);
            if (distance > 0.0004f) {
                distance = mathutil_sqrt(0.0004f / distance);
                clamp_node->pos.x = target.x + dif.x * distance;
                clamp_node->pos.y = target.y + dif.y * distance;
                clamp_node->pos.z = target.z + dif.z * distance;
                clamp_node->prev = clamp_node->pos;
            }
        }
        accessory_calc_all_velocities(acc);
        accessory_skin(acc);
    }
}

/* Builds the jacket of ROGER, GOROH or NEELSEN; how the nodes are sorted into rows depends on the pilot. */
void accessory_init_jacket(Accessory *acc) {
    AccessoryNode *height_other;
    u32 k;
    u32 edge;
    u32 i;
    u32 j;
    u32 width;
    AccessoryNode *node;
    u32 n;
    AccessoryNode *other;
    AccessoryNode *row;

    if (acc == NULL) {
        return;
    }
    if (acc->owner->character == CHARA_ROGER) {
        width = 13;
    } else if (acc->owner->character == CHARA_GOROH) {
        width = 15;
    } else if (acc->owner->character == CHARA_NEELSEN) {
        width = 11;
    }
    accessory_init_nodes(acc);

    for (i = 0, row = acc->nodes; i < acc->node_count; i++, row++) {
        if (row->flags & ACCESSORY_NODE_FIXED) {
            row->flags = 0;
            row->weight = -1.0f;
        } else {
            row->flags = ACCESSORY_NODE_FIXED;
            row->weight = 0.0f;
        }
    }

    for (i = 0, row = acc->nodes; i < acc->node_count; i++, row++) {
        for (j = i + 1, other = &acc->nodes[i] + 1; j < acc->node_count; j++, other++) {
            if (row->flags == 0 && other->flags != 0) {
                accessory_swap(row, other, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, row = acc->nodes; i < acc->node_count; i++, row++) {
        for (j = i + 1, other = &acc->nodes[i] + 1; j < acc->node_count; j++, other++) {
            if (row->flags == other->flags && row->pos.x < other->pos.x) {
                accessory_swap(row, other, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, row = acc->nodes; i < acc->node_count / width; i++, row += width) {
        for (j = 0, other = row; j < width; j++, other++) {
            for (k = j + 1, node = other + 1; k < width; k++, node++) {
                if (other->pos.z < node->pos.z) {
                    accessory_swap(other, node, sizeof(AccessoryNode));
                }
            }
        }
    }

    for (i = 0, row = acc->nodes; i < width; i++, row++) {
        for (j = i + 1, other = row + 1; j < width; j++, other++) {
            if (row->pos.z > 0.0f && other->pos.z > 0.0f && row->pos.y > other->pos.y) {
                accessory_swap(row, other, sizeof(AccessoryNode));
            } else if (row->pos.z <= 0.0f && other->pos.z <= 0.0f && row->pos.y < other->pos.y) {
                accessory_swap(row, other, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, node = acc->nodes; i < acc->node_count; i++, node++) {
        if (node->flags != 0 && node[1].flags == 0) {
            break;
        }
    }
    node++;
    n = (acc->node_count - (node - acc->nodes)) / width;
    for (i = 0; i < n; i++, node += width) {
        for (k = 0; k < width; k++) {
            node[k].weight = -(f32)(i + 1) / (n + 1);
        }
        for (j = 0, other = node; j < width; j++, other++) {
            for (k = j + 1, height_other = other + 1; k < width; k++, height_other++) {
                if (other->pos.z > 0.0f && height_other->pos.z > 0.0f && other->pos.y > height_other->pos.y) {
                    accessory_swap(other, height_other, sizeof(AccessoryNode));
                } else if (other->pos.z <= 0.0f && height_other->pos.z <= 0.0f && other->pos.y < height_other->pos.y) {
                    accessory_swap(other, height_other, sizeof(AccessoryNode));
                }
            }
        }
    }

    k = acc->node_count / width;
    acc->link_count = k * (width - 1) + (k - 1) * width;
    acc->links = alloc_zeroed_from_heap(__OSCurrHeap, acc->link_count * sizeof(AccessoryLink), "accessory.c", 0x2F44);

    edge = 0;
    for (i = 0, row = acc->nodes; i < acc->node_count - 1; i++, row++) {
        if ((i + 1) % width != 0) {
            acc->links[edge].a = row;
            acc->links[edge].b = row + 1;
            acc->links[edge].length = accessory_calc_node_dist_sq(row, (row + 1));
            edge++;
        }
    }
    for (i = 0, other = acc->nodes; i < acc->node_count - width; i++, other++) {
        acc->links[edge].a = other;
        acc->links[edge].b = other + width;
        acc->links[edge].length = accessory_calc_node_dist_sq(other, (other + width));
        edge++;
    }
}

void accessory_update_jacket(Accessory *acc) {
    u32 link_index;
    AccessoryLink *link;
    u32 k;
    f32 len;
    u32 speed_index;
    AccessoryNode *speed_node;
    AccessoryNode *a;
    AccessoryNode *b;
    Vec3 delta;
    Vec3 random;
    if (acc && acc->model) {
        accessory_restart(acc);
        accessory_fall(acc);
        accessory_place_fixed_nodes(acc);
        for (k = 0; k < 4; k++) {
            for (link_index = 0, link = acc->links; link_index < acc->link_count; link_index++, link++) {
                a = link->a;
                b = link->b;
                if (a && b) {
                    f32 dist2;
                    delta.x = a->pos.x - b->pos.x;
                    delta.y = a->pos.y - b->pos.y;
                    delta.z = a->pos.z - b->pos.z;
                    dist2 = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
                    len = dist2;
                    if (dist2 - 0.0001f > link->length)
                        accessory_restore_link_length(a, b, link, &len, &delta);
                }
            }
            if (acc->owner->character == CHARA_ROGER) {
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.057f, -0.021f, 0.0f, 0.010000001f, 0.1f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.127f, -0.021f, 0.0f, 0.010000001f, 0.1f);
            } else if (acc->owner->character == CHARA_GOROH) {
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.057f, -0.02f, 0.0f, 0.021904001f, 0.148f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.127f, -0.02f, 0.0f, 0.021024998f, 0.145f);
            } else if (acc->owner->character == CHARA_NEELSEN) {
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.057f, -0.008f, 0.0f, 0.0072250003f, 0.085f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 0.127f, -0.008f, 0.0f, 0.0057759997f, 0.076f);
                accessory_push_nodes_from_sphere_sq(acc, BODY_JOINT_C_MUNE, 2.225f, 0.0f, 0.0f, 4.5967364f, 2.144f);
            }
        }
        for (speed_index = 0, speed_node = acc->nodes; speed_index < acc->node_count; speed_index++, speed_node++) {
            accessory_get_random_vec(&random);
            speed_node->vel.x *= 0.8;
            speed_node->vel.y *= 0.8;
            speed_node->vel.z *= 0.8;
            speed_node->vel.x += 0.2 * (speed_node->pos.x - speed_node->prev.x);
            speed_node->vel.y += 0.2 * (speed_node->pos.y - speed_node->prev.y);
            speed_node->vel.z += 0.2 * (speed_node->pos.z - speed_node->prev.z);
            speed_node->vel.x += 0.5 * random.x;
            speed_node->vel.y += 0.5 * random.y;
            speed_node->vel.z += 0.5 * random.z;
        }
        accessory_skin(acc);
    }
}

void accessory_init_kataate(Accessory *acc) {
    f32 value;
    u32 i;
    AccessoryNode *node;

    if (acc != 0) {
        accessory_init_nodes(acc);
        node = acc->nodes;
        value = 0.0f;
        i = 0;
        while (i < acc->node_count) {
            if ((node->flags & 1) != 0) {
                node->flags = 0;
                node->weight = value;
            } else {
                node->flags = 1;
                node->weight = value;
            }
            i++;
            node++;
        }
    }
}

/* Moves a shoulder pad (kataate): it follows its joint, turned out of the way of the arm. Some victory motions
 * tilt it. */
void accessory_update_kataate(Accessory *self) {
    Mtx mtx;

    if (self != 0 && self->model != 0) {
        SkeletonJoint *joint;
        s32 chara_id;

        av_disp_get_effective_vertices(self->model);
        if (self->flags & ACCESSORY_RESTART) {
            AccessoryNode *item;
            u32 i;
            Rob *owner;

            self->flags &= ~ACCESSORY_RESTART;
            owner = self->owner;
            mathutil_mtxA_from_mtx(owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]].mtx);
            mathutil_mtxA_push();
            item = self->nodes;
            i = 0;
            while (i < self->node_count) {
                mathutil_mtxA_peek();
                mathutil_mtxA_tf_point(&item->rest, &item->pos);
                i++;
                item++;
            }
            mathutil_mtx_stack_drop();
        }

        joint = &self->owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]];
        chara_id = self->owner->character;
        if (chara_id == CHARA_BLOOD) {
            if (strcmp(rob_get_motion_name(&self->owner->slots[ROB_BODY]), "WIN_4TH") == 0) {
                mathutil_mtxA_from_identity();
                mathutil_mtxA_rotate_z(0x4000);
                mathutil_mtxA_to_mtx(mtx);
            } else {
                mathutil_mtxA_from_identity();
                mathutil_mtxA_to_mtx(mtx);
            }
        } else if (chara_id == CHARA_FALCON) {
            if (strcmp(rob_get_motion_name(&self->owner->slots[ROB_BODY]), "WIN_1ST") == 0 &&
                mode_current != MD_WINNING) {
                mathutil_mtxA_from_identity();
                mathutil_mtxA_rotate_z(0x4000);
                mathutil_mtxA_to_mtx(mtx);
            } else if (strcmp(rob_get_motion_name(&self->owner->slots[ROB_BODY]), "WIN_3RD") == 0) {
                mathutil_mtxA_from_identity();
                mathutil_mtxA_rotate_z(0x2000);
                mathutil_mtxA_to_mtx(mtx);
            } else {
                mathutil_mtxA_from_identity();
                mathutil_mtxA_to_mtx(mtx);
            }
        } else if (chara_id == CHARA_JODY) {
            mathutil_mtxA_from_identity();
            mathutil_mtxA_to_mtx(mtx);
        }

        {
            AccessoryNode *item;
            u32 i;

            item = self->nodes;
            i = 0;
            while (i < self->node_count) {
                mathutil_mtxA_from_mtx(joint->mtx);
                mathutil_mtxA_mult_right(mtx);
                mathutil_mtxA_tf_point(&item->rest, &item->pos);
                i++;
                item++;
            }
        }

        chara_id = self->owner->character;
        if (chara_id == CHARA_BLOOD) {
            accessory_rotate_from_sphere(self, BODY_JOINT_C_MUNE, BODY_JOINT_C_KATA_R, 0.082f, 0.097f, -0.023f, 0.034f);
            if (strcmp(rob_get_motion_name(&self->owner->slots[ROB_BODY]), "WIN_4TH") != 0 &&
                strcmp(rob_get_motion_name(&self->owner->slots[ROB_BODY]), "SEL_DEC") != 0) {
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.06f, 0.025f, 0.002f, -0.004f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.055f, 0.067f, 0.001f, -0.007f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.05f, 0.103f, 0.005f, -0.013f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.041f, 0.0f, 0.001f, -0.014f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.041f, 0.048f, 0.003f, -0.012f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.034f, 0.096f, 0.003f, -0.012f);
            }
        } else if (chara_id == CHARA_FALCON) {
            accessory_rotate_from_sphere(self, BODY_JOINT_C_MUNE, BODY_JOINT_C_KATA_R, 0.082f, 0.097f, -0.023f, 0.034f);
            if (strcmp(rob_get_motion_name(&self->owner->slots[ROB_BODY]), "WIN_1ST") != 0) {
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.06f, 0.025f, 0.002f, -0.004f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.055f, 0.067f, 0.001f, -0.007f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.05f, 0.103f, 0.005f, -0.013f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.041f, 0.0f, 0.001f, -0.014f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.041f, 0.048f, 0.003f, -0.012f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.034f, 0.096f, 0.003f, -0.012f);
            }
        } else if (chara_id == CHARA_JODY) {
            if (accessory_joint_ids[self->part] == 11) {
                accessory_rotate_from_sphere(self, BODY_JOINT_C_MUNE, BODY_JOINT_C_KATA_R, 0.062f, 0.097f, -0.023f, 0.034f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.04f, 0.025f, 0.002f, -0.004f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.035f, 0.067f, 0.001f, -0.007f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_R, BODY_JOINT_C_KATA_R, 0.03f, 0.103f, 0.005f, -0.013f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.021f, 0.0f, 0.001f, -0.014f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.021f, 0.048f, 0.003f, -0.012f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_R, 0.014f, 0.096f, 0.003f, -0.012f);
            } else {
                accessory_rotate_from_sphere(self, BODY_JOINT_C_MUNE, BODY_JOINT_C_KATA_L, 0.062f, 0.097f, -0.023f, 0.034f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_L, BODY_JOINT_C_KATA_L, 0.04f, 0.025f, 0.002f, -0.004f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_L, BODY_JOINT_C_KATA_L, 0.035f, 0.067f, 0.001f, -0.007f);
                accessory_rotate_from_sphere(self, BODY_JOINT_C_KATA_L, BODY_JOINT_C_KATA_L, 0.03f, 0.103f, 0.005f, -0.013f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_L, 0.021f, 0.0f, 0.001f, -0.014f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_L, 0.021f, 0.048f, 0.003f, -0.012f);
                accessory_rotate_from_sphere(self, BODY_JOINT_UDE_R, BODY_JOINT_C_KATA_L, 0.014f, 0.096f, 0.003f, -0.012f);
            }
        }

        {
            ModelVertex *base;
            u8 *p;
            AccessoryNode *entry;
            int m;
            u32 n;
            Rob *owner;

            base = av_disp_get_effective_vertices(self->model);
            owner = self->owner;
            mathutil_mtxA_from_mtx(owner->slots[ROB_BODY].skeleton->joints[accessory_joint_ids[self->part]].mtx);
            entry = self->nodes;
            n = 0;
            while (n < self->node_count) {
                p = (u8 *)entry;
                for (m = 0; m < entry->vertex_count; m++) {
                    mathutil_mtxA_rigid_inv_tf_point(&entry->pos, &base[((AccessoryNode *)p)->vertices[0]].pos);
                    p += 2;
                }
                n++;
                entry++;
            }
        }
    }
}

void accessory_get_random_vec(Vec3 *out) {
    if ((game_frame_count & 0xF) == 0) {
        u32 random_z;
        u32 random_y;
        u32 random_x;
        f32 x;
        f32 y;
        f32 z;
        f32 len;
        game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB;
        random_x = game_rand_seed;
        game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB;
        random_y = game_rand_seed;
        game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB;
        random_z = game_rand_seed;
        x = -0.0002f + 0.0004f * ((s32)((random_x >> 16) & 0x7FFF) / 32767.0f);
        accessory_random_vec.x = x;
        y = -0.0001f + 0.0002f * ((s32)((random_y >> 16) & 0x7FFF) / 32767.0f);
        accessory_random_vec.y = y;
        z = -0.0002f + 0.0004f * ((s32)((random_z >> 16) & 0x7FFF) / 32767.0f);
        accessory_random_vec.z = z;
        len = mathutil_sum_of_sq_3(x, y, z);
        if (len > 1.6000002e-5f) {
            f32 scale = 0.004f / mathutil_sqrt(len);
            accessory_random_vec.x *= scale;
            accessory_random_vec.y *= scale;
            accessory_random_vec.z *= scale;
        }
    }
    *out = accessory_random_vec;
}

void accessory_swap(AccessoryNode *a, AccessoryNode *b, int size) {
    u8 node_tmp[0x44];
    u8 link_tmp[0x0c];
    void *object;

    switch (size) {
    case 0x44: {
        mem_util_copy(node_tmp, a, size);
        mem_util_copy(a, b, size);
        mem_util_copy(b, node_tmp, size);
        break;
    }
    case 0x0c: {
        mem_util_copy(link_tmp, a, size);
        mem_util_copy(a, b, size);
        mem_util_copy(b, link_tmp, size);
        break;
    }
    default:
        object = alloc_from_heap(__OSCurrHeap, size, "accessory.c", 0x308d);
        mem_util_copy(object, a, size);
        mem_util_copy(a, b, size);
        mem_util_copy(b, object, size);
        alloc_free_to_heap(__OSCurrHeap, object, "accessory.c", 0x3091);
        break;
    }
}

f32 accessory_calc_node_dist_sq(const AccessoryNode *a, const AccessoryNode *b) {
    f32 dz = a->pos.z - b->pos.z;
    f32 dy = a->pos.y - b->pos.y;
    f32 dx = a->pos.x - b->pos.x;
    f32 result = mathutil_sum_of_sq_3(dx, dy, dz);
    return result;
}

f32 accessory_calc_dist_to_line(Vec3 *a, Vec3 *b, Vec3 *c) {
    Vec3 ac;
    Vec3 ab;
    f32 length;
    psvec_sub(c, a, &ac);
    psvec_sub(b, a, &ab);
    ab.x = mathutil_vec_cos_between_unchecked(&ac, &ab);
    length = mathutil_sqrt(mathutil_vec_dot_prod(&ac, &ac));
    return length * mathutil_sqrt(1.0f - ab.x * ab.x);
}

f32 accessory_pow_int(s32 exponent, f32 value) {
    s32 sign;
    s32 n;
    f32 result = 1.0f;

    sign = exponent >> 31;
    n = sign ^ exponent;
    n -= sign;
    while (n != 0) {
        if (n & 1) {
            result *= value;
        }
        value *= value;
        n >>= 1;
    }
    if (exponent >= 0) {
        return result;
    }
    return 1.0f / result;
}

s16 ax_get_default_part_or_car(s16 value) {
    switch (value) {
    case 0:
        return 7;
    case 1:
        return 10;
    case 2:
        return 4;
    default:
        return car_get_random_non_default();
    }
}

void ax_get_random_parts_and_car(u8 *body0, u8 *body1, u8 *body2, u8 *cockpit0, u8 *cockpit1, u8 *cockpit2, u8 *booster0,
    u8 *booster1, u8 *booster2, u8 *car) {
    *body0 = rand15() % 10;
    *body1 = (*body0 + 1) % 10;
    *body2 = (*body0 + 2) % 10;
    *cockpit0 = rand15() % 10;
    *cockpit1 = (*cockpit0 + 1) % 10;
    *cockpit2 = (*cockpit0 + 2) % 10;
    *booster0 = rand15() % 10;
    *booster1 = (*booster0 + 1) % 10;
    *booster2 = (*booster0 + 2) % 10;
    game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33cb;
    if ((game_rand_seed >> 16) & 1) {
        *body2 = 15;
    }
    game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33cb;
    if ((game_rand_seed >> 16) & 1) {
        *cockpit2 = 15;
    }
    game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33cb;
    if ((game_rand_seed >> 16) & 1) {
        *booster2 = 15;
    }
    *car = rand15() % 20;
}

/* .data 405C0: the six values ax_get_course_index looks up */
static u8 ax_course_ids[6] = {0x24, 0x1F, 0x20, 0x21, 0x22, 0x23};

// Return the 0-5 index of a course number, 6 if it is not in the table.

u8 ax_get_course_index(u8 value) {
    u8 *table;
    u8 index;
    u8 entry;

    table = ax_course_ids;
    for (index = 0; index < 6; index++) {
        entry = table[index];
        if (entry == value) {
            return index;
        }
    }

    return index;
}

u8 ax_get_car_number(u8 value) {
    u8 table[15] = {0x31, 0x06, 0x02, 0x05, 0x04, 0x28, 0x24, 0x27, 0x20, 0x23, 0x21, 0x25, 0x22, 0x26, 0x1F};
    u8 i;
    u8 entry;

    i = 1;
    while (i < 15) {
        entry = table[i];
        if (entry == (value & 0xFF)) {
            break;
        }
        i++;
    }
    if (i == 15) {
        i = 0;
    }
    return i;
}

void ax_get_dummy_course_record(u8 unused, AxCourseRecord *record) {
    record->minutes = 1;
    record->seconds = 2;
    record->milliseconds = 3;
    record->car = 0;
    record->balance = game_frame_count % 255;
    record->stock_car = 1;
    record->max_speed_car = 2;
    record->max_speed = 1234;
    record->best_lap_minutes = 5;
    record->best_lap_seconds = 6;
    record->best_lap_milliseconds = 7;
    record->best_lap_car = 4;
    record->run_count = 982;
}
