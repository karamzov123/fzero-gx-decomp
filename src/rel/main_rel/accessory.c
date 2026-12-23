/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares, dot products and cross products of the math library's inline-asm kernels. */
#include "types.h"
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
#define lbl_1_data_3FFBC globals_h_3FFBC
#define lbl_1_data_40530 globals_h_40530
#include "rel/main_rel/globals.h"
#undef lbl_1_data_3FFBC
#undef lbl_1_data_40530
#include "rel/main_rel/cloth.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/archive.h"
#include "dolphin/types.h"
#include "game/vec3.h"
#include "psvec.h"
#include "psvec_set_xyz.h"
#include "mathutil.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_vec_dot_prod.h"
#include "mathutil_vec_sq_distance.h"
#include "font.h"
#include "game/rand.h"
#include "game/accessory.h"
#include "dol/av_model_archive.h"

/* a vertex of a model that is not skinned */
typedef struct {
    Vec3 pos;
    Vec3 normal;
    u8 pad_18[0x1D];
    u8 flags;
    u8 pad_36[0xA];
} AccessoryVertex;
CHECK_SIZE(AccessoryVertex, 0x40);

struct fn_1_108920_Copy12 { u32 a[3]; };

typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;

typedef struct {
    f32 pad_0[12];
} Mtx;

typedef struct { f32 x, y, z, w; } Quat_115B58;

typedef struct Row11BFCC {
    AccessoryNode n[8];
} Row11BFCC;

typedef struct {
    u8 field_0;
    u8 field_1;
    u16 field_2;
    u8 field_4;
    u8 pad_5[3];
    u8 field_8;
    u8 field_9;
    u16 field_a;
    u8 field_c[3];
    u8 field_f;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 pad_13;
    u16 field_14;
    u8 pad_16[2];
    u16 field_18;
} FnData;

extern void fn_1_A8EB0(int, int);
extern void CalcSingleLight(void *);
extern void fn_8006E978(void *, void *, void *);
extern void *fn_80077B14(AvModel *);
extern void *fn_80077B64(AvModel *);
extern f32 lbl_8006D0E8(f32);
extern f32 lbl_8006D118(f32, f32 *);
extern f32 lbl_8006D188(s32);
extern u32 lbl_801A63C0;
#include "game/game_main.h"
extern void mathutil_mtxA_from_quat(void *);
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
extern void mathutil_mtxA_rotate_z(s32);

void fn_1_107E90(Accessory *context);
void fn_1_108128(Accessory *context, u32 stride);
void fn_1_10846C(Accessory *obj);
Accessory *fn_1_108870(void);
void fn_1_108920(Accessory *acc);
void fn_1_108A90(Accessory *self, s32 idx, f32 radius, f32 cx, f32 cy, f32 cz);
void fn_1_108BD0(Accessory *object, s32 joint_index, f32 margin, f32 x, f32 y, f32 z);
void fn_1_108EEC(Accessory *arg0, s32 arg5, s32 arg6, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void fn_1_109114(Accessory *self);
void fn_1_1091D4(Accessory *arg0);
void fn_1_10976C(Accessory *arg0);
void fn_1_10A43C(Accessory *self);
void fn_1_10A6A0(Accessory *self);
void fn_1_10A8D0(Accessory *g);
void fn_1_10AD18(Accessory *arg0);
void fn_1_10B344(Accessory *obj);
void fn_1_10B5A8(Accessory *self);
void fn_1_10B7D8(Accessory *accessory);
void fn_1_10B800(Accessory *acc);
void fn_1_10BA00(Accessory *obj);
void fn_1_10BE3C(Accessory *arg0);
void fn_1_10C4E4(Accessory *g);
void fn_1_10C7B4(Accessory *self);
void fn_1_10C9B0(Accessory *list);
void fn_1_10CC38(Accessory *arg0);
void fn_1_10D2F0(Accessory *arg0);
void fn_1_10D7D4(Accessory *arg0);
void fn_1_10DDE4(Accessory *rope);
void fn_1_10E3B4(Accessory *arg0);
void fn_1_110008(Accessory *obj);
void fn_1_110478(Accessory *arg0);
void fn_1_111510(Accessory *obj);
void fn_1_111980(Accessory *arg0);
void fn_1_112F40(Accessory *obj);
void fn_1_1132E4(Accessory *arg0);
void fn_1_1137E4(Accessory *rope);
void fn_1_113C58(Accessory *arg0);
void fn_1_1145C8(Accessory *obj);
void fn_1_11492C(Accessory *arg0);
void fn_1_1154D0(Accessory *obj);
void fn_1_115560(Accessory *arg0);
void fn_1_115B58(Accessory *obj);
void fn_1_115BE8(Accessory *arg0);
void fn_1_1166EC(Accessory *obj);
void fn_1_11677C(Accessory *arg0);
void fn_1_1171B8(Accessory *obj);
void fn_1_117424(Accessory *rope);
void fn_1_1177C4(Accessory *rope);
void fn_1_117D5C(Accessory *rope);
void fn_1_1185B4(Accessory *obj);
void fn_1_1188CC(Accessory *rope);
void fn_1_118D90(Accessory *rope);
void fn_1_1192D0(Accessory *arg0);
void fn_1_11A158(Accessory *obj);
void fn_1_11A774(Accessory *arg0);
void fn_1_11B4E4(Accessory *obj);
void fn_1_11B958(Accessory *arg0);
void fn_1_11BFCC(Accessory *obj);
void fn_1_11C440(Accessory *arg0);
void fn_1_11CAB4(Accessory *set);
void fn_1_11CD3C(Accessory *arg0);
void fn_1_11D1FC(Accessory *obj);
void fn_1_11DE2C(Accessory *arg0);
void fn_1_11ED0C(Accessory *obj);
void fn_1_11F250(Accessory *arg0);
void fn_1_1201E4(Accessory *rope);
void fn_1_120804(Accessory *arg0);
void fn_1_122348(Accessory *obj);
void fn_1_12277C(Accessory *self);
void fn_1_12295C(Accessory *rope);
void fn_1_123050(Accessory *r);
void fn_1_1244F0(Accessory *obj);
void fn_1_124AD4(Accessory *arg0);
void fn_1_1250D0(Accessory *obj);
void fn_1_1256EC(Accessory *arg0);
void fn_1_125CE8(Accessory *data);
void fn_1_125DF0(Accessory *arg0);
void fn_1_1262A4(Accessory *obj);
void fn_1_126774(Accessory *arg0);
void fn_1_126DE8(Accessory *obj);
void fn_1_12744C(Accessory *arg0);
void fn_1_127FB8(Accessory *obj);
void fn_1_128038(Accessory *self);
void fn_1_1286F4(Vec3 *out);
void fn_1_128884(void *arg0, void *arg1, int type);
f32 fn_1_1289BC(const AccessoryNode *a, const AccessoryNode *b);
f32 fn_1_1289F0(Vec3 *a, Vec3 *b, Vec3 *c);
f32 fn_1_128AAC(s32 exponent, f32 value);
void fn_1_128B60(u8 *a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5, u8 *a6, u8 *a7, u8 *a8, u8 *a9);
u8 fn_1_128DD8(u8 value);
u8 fn_1_128E10(u8 value);
void fn_1_128E8C(u32 unused, FnData *data);
void accessory_b_reset(void);
void Check(void);
void CheckDisp(void);
void accessory_b_draw_overhead_tags(void);
void accessory_b_draw_marker_tag(void *arg0, struct Vec3 *arg1, u8 *arg2, void *arg4, u8 arg5, u8 arg6, u8 arg7, f32 arg3);
void accessory_b_setup_tag_ortho(void);
s8 accessory_b_filter_car_index(s8 arg);

/* TU A (retail accessory.c 107900..128DD8): .data 3F510..405C0 and .bss 86ED0..8975C. The string literals used by the
   functions (4050C "_vtx" .. 405B8 "WIN_3RD", "accessory.c" at 40530) follow these objects in first-use order. */
typedef struct {
    Vec3 pos;
    Vec3 dir;
    u8 color0[4];
    u8 color1[4];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
} AccessoryLight;

typedef void (*AccessoryFunc)(Accessory *accessory);

/* .data 3F510 / 3F544: the two light records passed to CalcSingleLight */
static AccessoryLight lbl_1_data_3F510 = {{0.0f, 0.0f, 0.0f}, {2.0f, -1.0f, -1.5f}, {0x87, 0x87, 0x87, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0.0f, 0.0f, 0.95f, 0.0f, 90.0f};
static AccessoryLight lbl_1_data_3F544 = {{0.0f, 0.0f, 0.0f}, {2.0f, -1.0f, 1.5f}, {0x87, 0x87, 0x87, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, 0.0f, 0.0f, 0.95f, 0.0f, 90.0f};

/* .data 3FCAC: model part names (the strings 3F578..3FC98 are the literals of this initializer) */
static char *lbl_1_data_3FCAC[98] = {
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

/* .data 3FE34: per part value (kind) */
static u32 lbl_1_data_3FE34[98] = {
    15, 15, 15, 15, 6, 6, 6, 6, 6, 6, 9, 9, 9, 9, 9, 19,
    29, 30, 30, 16, 16, 16, 2, 41, 41, 41, 21, 21, 21, 24, 24, 24,
    24, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 11, 11, 13, 13, 13, 13, 13, 13, 13, 8, 8, 22, 22, 22,
    22, 22, 22, 4, 4, 4, 4, 4, 3, 20, 20, 20, 31, 40, 40, 34,
    33, 42, 43, 36, 36, 36, 36, 36, 35, 35, 35, 32, 32, 37, 37, 38,
    38, 27,
};

/* .data 3FFBC: per part bone index (records of 0x18C bytes) */
static u32 lbl_1_data_3FFBC[98] = {
    18, 23, 1, 1, 1, 1, 1, 1, 16, 11, 5, 5, 5, 1, 16, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 16, 16, 1, 16, 16, 1, 1, 1,
    11, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    11, 6, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 1, 1, 18,
    23, 1, 1, 1, 1, 16, 16, 1, 1, 5, 5, 5, 1, 1, 1, 16,
    1, 1, 1, 1, 18, 23, 5, 5, 1, 16, 16, 18, 23, 1, 1, 19,
    24, 1,
};

/* .data 40144: per part draw order */
static u8 lbl_1_data_40144[98] = {
    0, 1, 2, 3, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 0,
    0, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0, 1, 2, 0, 1, 2,
    3, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 0, 1, 0, 1, 2, 3, 4, 5, 6, 0, 1, 0, 1, 2,
    3, 4, 5, 0, 1, 2, 3, 4, 0, 0, 1, 2, 0, 0, 1, 0,
    0, 0, 0, 0, 1, 2, 3, 4, 2, 3, 4, 0, 1, 0, 1, 0,
    1, 0,
};

/* .data 401A8: per part update function */
static AccessoryFunc lbl_1_data_401A8[98] = {
    fn_1_11BFCC, fn_1_11BFCC, fn_1_1091D4, fn_1_10A43C,
    fn_1_10A8D0, fn_1_10B344, fn_1_10BA00, fn_1_10C4E4,
    fn_1_10B7D8, fn_1_127FB8, fn_1_10C9B0, fn_1_10C9B0,
    fn_1_10C9B0, fn_1_10D2F0, fn_1_10B7D8, fn_1_10DDE4,
    fn_1_110008, fn_1_111510, fn_1_112F40, fn_1_1137E4,
    fn_1_10A8D0, fn_1_10B344, fn_1_1145C8, fn_1_1145C8,
    fn_1_118D90, fn_1_118D90, fn_1_1145C8, fn_1_118D90,
    fn_1_118D90, fn_1_1145C8, fn_1_10A8D0, fn_1_10B344,
    fn_1_127FB8, fn_1_115B58, fn_1_1166EC, fn_1_115B58,
    fn_1_1166EC, fn_1_115B58, fn_1_1166EC, fn_1_115B58,
    fn_1_1166EC, fn_1_115B58, fn_1_1166EC, fn_1_115B58,
    fn_1_1166EC, fn_1_115B58, fn_1_115B58, fn_1_115B58,
    fn_1_127FB8, fn_1_127FB8, fn_1_1154D0, fn_1_1154D0,
    fn_1_1171B8, fn_1_1171B8, fn_1_1171B8, fn_1_1171B8,
    fn_1_1171B8, fn_1_1171B8, fn_1_1171B8, fn_1_1185B4,
    fn_1_1185B4, fn_1_10A8D0, fn_1_10B344, fn_1_11B4E4,
    fn_1_11B4E4, fn_1_11D1FC, fn_1_126DE8, fn_1_10A8D0,
    fn_1_10B344, fn_1_1145C8, fn_1_1145C8, fn_1_126DE8,
    fn_1_11A158, fn_1_11CAB4, fn_1_11CAB4, fn_1_11CAB4,
    fn_1_11ED0C, fn_1_1201E4, fn_1_122348, fn_1_12295C,
    fn_1_1145C8, fn_1_1145C8, fn_1_1145C8, fn_1_1145C8,
    fn_1_11BFCC, fn_1_11BFCC, fn_1_1177C4, fn_1_1177C4,
    fn_1_1244F0, fn_1_1145C8, fn_1_1145C8, fn_1_1262A4,
    fn_1_1262A4, fn_1_1250D0, fn_1_125CE8, fn_1_11BFCC,
    fn_1_11BFCC, fn_1_126DE8,
};

/* .data 40330: per part draw function */
static AccessoryFunc lbl_1_data_40330[98] = {
    fn_1_11C440, fn_1_11C440, fn_1_10976C, fn_1_10A6A0,
    fn_1_10AD18, fn_1_10B5A8, fn_1_10BE3C, fn_1_10C7B4,
    fn_1_10B800, fn_1_128038, fn_1_10CC38, fn_1_10CC38,
    fn_1_10CC38, fn_1_10D7D4, fn_1_10B800, fn_1_10E3B4,
    fn_1_110478, fn_1_111980, fn_1_1132E4, fn_1_113C58,
    fn_1_10AD18, fn_1_10B5A8, fn_1_11492C, fn_1_11492C,
    fn_1_1192D0, fn_1_1192D0, fn_1_11492C, fn_1_1192D0,
    fn_1_1192D0, fn_1_11492C, fn_1_10AD18, fn_1_10B5A8,
    fn_1_128038, fn_1_115BE8, fn_1_11677C, fn_1_115BE8,
    fn_1_11677C, fn_1_115BE8, fn_1_11677C, fn_1_115BE8,
    fn_1_11677C, fn_1_115BE8, fn_1_11677C, fn_1_115BE8,
    fn_1_11677C, fn_1_115BE8, fn_1_115BE8, fn_1_115BE8,
    fn_1_128038, fn_1_128038, fn_1_115560, fn_1_115560,
    fn_1_117424, fn_1_117424, fn_1_117424, fn_1_117424,
    fn_1_117424, fn_1_117424, fn_1_117424, fn_1_1188CC,
    fn_1_1188CC, fn_1_10AD18, fn_1_10B5A8, fn_1_11B958,
    fn_1_11B958, fn_1_11DE2C, fn_1_12744C, fn_1_10AD18,
    fn_1_10B5A8, fn_1_11492C, fn_1_11492C, fn_1_12744C,
    fn_1_11A774, fn_1_11CD3C, fn_1_11CD3C, fn_1_11CD3C,
    fn_1_11F250, fn_1_120804, fn_1_12277C, fn_1_123050,
    fn_1_11492C, fn_1_11492C, fn_1_11492C, fn_1_11492C,
    fn_1_11C440, fn_1_11C440, fn_1_117D5C, fn_1_117D5C,
    fn_1_124AD4, fn_1_11492C, fn_1_11492C, fn_1_126774,
    fn_1_126774, fn_1_1256EC, fn_1_125DF0, fn_1_11C440,
    fn_1_11C440, fn_1_12744C,
};

static u32 lbl_1_data_404B8 = 98;

/* .data 404BC: part names with an extra vertex set (literals shared with lbl_1_data_3FCAC) */
static char *lbl_1_data_404BC[19] = {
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

static u32 lbl_1_data_40508 = 19;

static Accessory lbl_1_bss_86ED0[70];
static Vec3 lbl_1_bss_88B40;
static u32 lbl_1_bss_88B4C;
static Vec3 lbl_1_bss_88B50[256];
static Vec3 lbl_1_bss_89750;

void fn_1_107900(void) {
    fn_80008BEC(&lbl_1_bss_86ED0, 0, sizeof(lbl_1_bss_86ED0));
}

void fn_1_107930(Rob *arg) {
    u32 j;
    Rob *obj = arg;
    u32 i;
    u32 k;
    s32 listed;
    s32 missing;
    u32 m;
    AvModelArchive *list;
    void *vtx;
    AvModelEntry *e2;
    void *node;
    AvModelEntry *e;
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
        u32 count = lbl_1_data_404B8;
        p = lbl_1_data_3FE34;
        skip = 1;
        for (n = 0; n < count; p++, n++) {
            if (obj->character == (s32)*p) {
                skip = 0;
                break;
            }
        }
    }
    if (skip) return;
    state = &lbl_1_bss_8B3A0;
    e = list->entries;
    for (i = 0; i < list->count; i++, e++) {
        if (!e) continue;
        if (!strstr((char *)e->name, "_vtx")) continue;
        if (strcmp(e->name, "DAI_SCARF_vtx") == 0 && lbl_1_bss_960 == 1 && state->unk_4 == 4) continue;
        if (strcmp(e->name, "SAN_SCARF_vtx") == 0 && lbl_1_bss_960 == 1 && state->unk_4 == 4) continue;
        if (strcmp(e->name, "GEN_SCARF_vtx") == 0 && lbl_1_bss_960 == 1 && state->unk_4 == 4) continue;
        if (obj->lod == 2) {
            listed = 0;
            for (k = 0; k < lbl_1_data_40508; k++) {
                if (strcmp(e->name, lbl_1_data_404BC[k]) == 0) listed = 1;
            }
        } else listed = 1;
        if (!listed) continue;
        missing = 1;
        for (j = 0; j < lbl_1_data_404B8; j++) {
            if (obj->character == (s32)lbl_1_data_3FE34[j] && strcmp(e->name, lbl_1_data_3FCAC[j]) == 0) {
                missing = 0;
                break;
            }
        }
        if (missing) continue;
        vtx = e->model;
        if (!vtx) continue;
        node = 0;
        sprintf(buf, "N_%s", lbl_1_data_3FCAC[j]);
        e2 = list->entries;
        for (m = 0; m < list->count; m++, e2++) {
            if (obj->character == (s32)lbl_1_data_3FE34[j] && strcmp(e2->name, buf) == 0) {
                node = e2->model;
                break;
            }
        }
        acc = fn_1_108870();
        if (acc) {
            acc->part = j;
            acc->owner = obj;
            acc->model = vtx;
            acc->flags = 2;
            acc->normal_model = node;
            acc->lod = obj->lod;
        }
        lbl_1_data_401A8[acc->part](acc);
    }
    {
        static const Vec3 zero = {0.0f, 0.0f, 0.0f};
        lbl_1_bss_88B40 = zero;
    }
}

void fn_1_107C4C(Rob *arg) {
    if (arg != 0) {
        fn_1_1088B8(arg);
    }
}

static const Vec3 fn_1_107C74_zero = {0.0f, 0.0f, 0.0f};

void fn_1_107C74(Rob *owner) {

    u32 j;
    u32 i;
    u32 k;
    Accessory *entry;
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
            fn_1_1088B8(owner);
        }
        fn_1_107930(owner);
        return;
    }
    for (i = 0; i < 64; i++) {
        for (j = 0, entry = lbl_1_bss_86ED0; j < 70; j++, entry++) {
            if (entry->owner == NULL || entry->owner != owner ||
                i != lbl_1_data_40144[entry->part]) {
                continue;
            }
            model = &entry->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[entry->part]];
            lbl_1_bss_88B4C = 0;
            range = owner->slots[ROB_BODY].skeleton;
            if (PPC_FABS(range->motion.frame - range->motion.speed) <= 0.00000011920928955078125) {
                a = fn_1_107C74_zero;
                b = a;
                lbl_8006DBAC(model->mtx);
                lbl_8006E1B0(&b, &b);
                lbl_8006DBAC(entry->joint_mtx);
                lbl_8006E1B0(&a, &a);
                b.x = b.x - a.x;
                b.y = b.y - a.y;
                b.z = b.z - a.z;
                distance = mathutil_sum_of_sq_3(b.x, b.y, b.z);
                lbl_1_bss_88B4C = 1;
                if (distance > 0.01f) {
                    fn_1_107E90(entry);
                    for (k = 0; k < 60; k++) {
                        lbl_1_data_40330[entry->part](entry);
                    }
                }
                lbl_1_bss_88B4C = 0;
            }
            lbl_1_data_40330[entry->part](entry);
            lbl_8006DD14(model->mtx, entry->joint_mtx);
            break;
        }
    }
}

// Initialize each background entry selected by the context.

void fn_1_107E90(Accessory *context) {
    u32 i;
    AccessoryNode *entries;
    SkeletonJoint *background;
    SkeletonJoint *entry;
    u32 *background_indices;

    i = 0;
    entries = context->nodes;
    background_indices = (u32 *)&lbl_1_data_3FFBC;
    background = context->owner->slots[ROB_BODY].skeleton->joints;
    entry = &background[background_indices[context->part]];
    for (; i < context->node_count; i++, entries++) {
        lbl_8006DBAC(entry->mtx);
        lbl_8006E1B0(&entries->rest, &entries->pos);
    }
}

void fn_1_107F2C(Rob *arg0) {
    fn_1_107F74(arg0, 0);
}

void fn_1_107F50(Rob *arg0) {
    fn_1_107F74(arg0, 1);
}

// offsets and widths are facts, names are not. Regenerate rather than hand-edit padding.

// lbl_1_bss_960: .bss size 0x2, referenced by 110 functions, shape {'object': 231}

// lbl_1_bss_86ED0: .bss size 0x1C70, 3 refs from bg_common.c

// one layout for every TU header that declares this symbol (librarian, typedefs.json)

// typedefs.json decl override

// lbl_1_data_3F510: .data size 0x68, 3 refs from bg_common.c (own data block)


void fn_1_107F74(Rob *obj, int flag) {
    u32 i;
    Accessory *e;
    SkeletonJoint *ent;
    s32 r;
    u32 *ids;
    char **names;
    char **names2;
    Skeleton *model;
    if (obj == NULL) return;
    e = lbl_1_bss_86ED0;
    for (i = 0; i < 70; i++, e++) {
        if (e == NULL || e->owner != obj) continue;
        ids = lbl_1_data_3FFBC;
        model = obj->slots[ROB_BODY].skeleton;
        ent = &model->joints[ids[e->part]];
        lbl_8006DCA4();
        lbl_8006E0A4(&obj->pos);
        mathutil_mtxA_rotate_z(obj->rot_z);
        mathutil_mtxA_rotate_y(obj->rot_y);
        mathutil_mtxA_rotate_x(obj->rot_x);
        lbl_8006E14C(obj->scale);
        lbl_8006DFC4(ent->mtx);
        r = test_sphere_in_frustum(&e->model->center, e->model->radius) ? 1 : 0;
        if (flag != 0 && r == 0) continue;
        if (e->model == NULL) continue;
        if (lbl_1_bss_960 != 4) {
            names = lbl_1_data_3FCAC;
            if (strstr(names[e->part], "SPADE_MANT") != NULL) {
                CalcSingleLight(&lbl_1_data_3F544);
            } else {
                names2 = lbl_1_data_3FCAC;
                if (strstr(names2[e->part], "_MANT") != NULL) {
                    CalcSingleLight(&lbl_1_data_3F510);
                }
            }
        }
        fn_80072558();
        fn_1_556B8(e->model);
        if (lbl_1_bss_960 != 4) {
            names = lbl_1_data_3FCAC;
            if (strstr(names[e->part], "_MANT") != NULL) {
                CalcSingleLight(&lbl_1_data_1E5C0);
            }
        }
    }
}

// Compute a face normal for every (alternating) strip entry and copy it to its vertices.

void fn_1_108128(Accessory *context, u32 stride) {
    u32 i;
    AccessoryVertex *vertices;
    AccessoryNode *e;
    u32 odd;
    u32 j;
    Vec3 a;
    Vec3 b;
    Vec3 n;

// Unit normal of the triangle (center, p0, p1).
#define FACE_NORMAL(p0, p1, center)                                 \
    psvec_sub(p0, center, &a);                                      \
    psvec_sub(p1, center, &b);                                      \
    lbl_8006D668(&a);                                               \
    lbl_8006D668(&b);                                               \
    mathutil_vec_cross_prod(&a, &b, &n)

    if (context != NULL && context->model != NULL) {
        vertices = fn_80077B14(context->model);
        e = context->nodes;
        odd = (lbl_801A66A0 & 1) ^ 1;
        for (i = 0; i < context->node_count; i++, e++) {
            if (odd && (i & 1)) {
                continue;
            }
            if (!odd && !(i & 1)) {
                continue;
            }
            if (i > context->node_count - 1 - stride) {
                if (i + 1 == stride) {
                    FACE_NORMAL(&e[-1].pos, &(e - stride)->pos, &e->pos);
                } else {
                    FACE_NORMAL(&(e - stride)->pos, &e[1].pos, &e->pos);
                }
            } else {
                if (i + 1 == stride) {
                    FACE_NORMAL(&e[stride].pos, &e[-1].pos, &e->pos);
                } else {
                    FACE_NORMAL(&e[1].pos, &e[stride].pos, &e->pos);
                }
            }
            for (j = 0; j < e->vertex_count; j++) {
                vertices[e->vertices[j]].normal = n;
            }
        }
    }
#undef FACE_NORMAL
}

/* model vertex, 0x40 bytes */


static inline f32 distSq10846C(Vec3 *a, Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;
    dx -= b->x;
    dy -= b->y;
    dz -= b->z;
    dx = mathutil_sum_of_sq_3(dx, dy, dz);
    return dx;
}

void fn_1_10846C(Accessory *obj) {
    void *model = obj->model;
    u32 *count;
    AccessoryVertex *verts;
    u32 i;

    if (model == NULL) {
        return;
    }

    if (obj->model != NULL && obj->normal_model != NULL) {
        AccessoryVertex *dst = fn_80077B14(obj->model);
        u32 *dstCount = fn_80077B64(obj->model);
        AccessoryVertex *src = fn_80077B14(obj->normal_model);
        u32 *srcCount = fn_80077B64(obj->normal_model);
        u32 j;

        AccessoryVertex *d;
        AccessoryVertex *s = src;
        for (i = 0; i < *srcCount; i++, s++) {
            if (s->flags & 1) {
                d = dst;
                for (j = 0; j < *dstCount; j++, d++) {
                    if (distSq10846C(&s->pos, &d->pos) < 0.0000001) {
                        d->normal = s->normal;
                    }
                }
            }
        }
    }

    obj->node_count = 0;
    obj->link_count = 0;
    if (obj->nodes != NULL) {
        fn_1_46B4(__OSCurrHeap, obj->nodes, "accessory.c", 988);
        obj->nodes = NULL;
    }
    if (obj->links != NULL) {
        fn_1_46B4(__OSCurrHeap, obj->links, "accessory.c", 989);
        obj->links = NULL;
    }
    if (obj->rest_vertices != NULL) {
        fn_1_46B4(__OSCurrHeap, obj->rest_vertices, "accessory.c", 991);
        obj->rest_vertices = NULL;
    }

    count = fn_80077B64(model);
    verts = fn_80077B14(model);
    obj->nodes = fn_1_4630(__OSCurrHeap, (u32)(*count * sizeof(AccessoryNode)), "accessory.c", (s32)998);
    obj->rest_vertices = fn_1_4630(__OSCurrHeap, (u32)(*count * sizeof(Vec3)), "accessory.c", (s32)999);
    for (i = 0; i < *count; i++) {
        obj->rest_vertices[i] = verts->pos;
        verts++;
    }

    verts = fn_80077B14(model);
    obj->node_count = 0;
    for (i = 0; i < *count; i++, verts++) {
        AccessoryNode *groups = obj->nodes;
        u32 k;
        u32 found = -1;
        u32 n = obj->node_count;
        AccessoryNode *g = groups;

        for (k = 0; k < n; k++, g++) {
            if (distSq10846C(&g->pos, &verts->pos) < 0.0000001) {
                found = k;
                break;
            }
        }

        if (found != -1) {
            g = &groups[found];
            g->vertices[g->vertex_count] = i;
            obj->nodes[found].vertex_count++;
        } else {
            g = &groups[obj->node_count];
            g->rest = verts->pos;
            g->prev = g->rest;
            g->pos = g->prev;
            { Vec3 zero = {0, 0, 0}; g->vel = zero; }
            g->flags = verts->flags;
            fn_80008BEC(g->vertices, 0xFF, sizeof(g->vertices));
            g->vertex_count = 1;
            g->vertices[0] = i;
            g->kind = 0;
            obj->node_count++;
        }
    }
}
Accessory *fn_1_108870(void) {
    u32 i;

    for (i = 0; i < 0x46; i++) {
        if (lbl_1_bss_86ED0[i].owner == NULL) {
            return &lbl_1_bss_86ED0[i];
        }
    }
    return 0;
}

void fn_1_1088B8(Rob *arg) {
    u32 i;

    for (i = 0; i < 0x46; i++) {
        Accessory *entry = lbl_1_bss_86ED0 + i;
        if (entry->owner == arg) {
            fn_1_108920(entry);
        }
    }
}

void fn_1_108920(Accessory *acc) {
    void *resource;
    intptr_t matrix_address;
    s32 source_offset;
    s32 entry_index;
    u8 *source_address;
    void *positions;
    void *entries;
    void *indices;
    void *extra_data;
    void * entry_count;
    intptr_t matrix_base;
    if (acc != NULL) {
        resource = acc->model;
        if (resource != NULL) {
            entry_count = fn_80077B64(resource);
            matrix_base = (intptr_t)fn_80077B14(resource);
            matrix_address = matrix_base;
            entry_index = 0;
            source_offset = 0;
            while (entry_index < *(u32 *)(entry_count)) {
                entry_index++;
                source_address = (u8 *)acc->rest_vertices + source_offset;
                *(struct fn_1_108920_Copy12 *)matrix_address = *(struct fn_1_108920_Copy12 *)source_address;
                source_offset += 12;
                matrix_address += 64;
            }
        }
    }
    positions = acc->rest_vertices;
    if (positions != NULL) {
        fn_1_46B4(__OSCurrHeap, positions, "accessory.c", 1154);
        acc->rest_vertices = NULL;
    }
    entries = acc->nodes;
    if (entries != NULL) {
        fn_1_46B4(__OSCurrHeap, entries, "accessory.c", 1157);
        acc->nodes = NULL;
    }
    indices = acc->links;
    if (indices != NULL) {
        fn_1_46B4(__OSCurrHeap, indices, "accessory.c", 1158);
        acc->links = NULL;
    }
    extra_data = acc->spine;
    if (extra_data != NULL) {
        fn_1_46B4(__OSCurrHeap, extra_data, "accessory.c", 1159);
        acc->spine = NULL;
    }
    fn_80008BEC(acc, 0, 104);
}

void fn_1_108A90(Accessory *self, s32 idx, f32 radius, f32 cx, f32 cy, f32 cz) {
    Accessory *s = self;
    f32 r = radius;
    f32 sq = r * r;
    u32 i;
    AccessoryNode *e;
    Vec3 center;
    Vec3 d;

    center.x = cx;
    center.y = cy;
    center.z = cz;
    lbl_8006DBAC(s->owner->slots[ROB_BODY].skeleton->joints[idx].mtx);
    lbl_8006E1B0(&center, &center);
    i = 0;
    e = s->nodes;
    while (i < s->node_count) {
        f32 dz;
        f32 dy;
        f32 dx;
        f32 d2;

        /* retail keeps the skip flag test as a branch to the common increment tail */
        if ((*e).flags & 1) {
            goto next; /* skip to the loop increment tail */
        }
        dx = (*e).pos.x - center.x;
        dy = (*e).pos.y;
        dy = dy - center.y;
        dz = (*e).pos.z;
        dz = dz - center.z;
        d2 = mathutil_sum_of_sq_3(dx, dy, dz);
        if (d2 < sq) {
            psvec_sub_scale_add(&e->pos, &center, r * lbl_8006D0E8(d2), &d, &e->pos);
        }
    next:
        i = i + 1;
        e++;
    }
}

void fn_1_108BD0(Accessory *object, s32 joint_index, f32 margin, f32 x, f32 y, f32 z) {
    s32 joint = joint_index;
    Accessory *obj = object;
    u32 i;
    AvModelArchive *table;
    AvModelEntry *entry;
    f32 radius;
    f32 dist;
    u32 n;
    AccessoryNode *part;

    table = obj->owner->models[obj->owner->lod];
    if (table == 0) {
        return;
    }
    entry = table->entries;
    for (i = 0; i < table->count; i++, entry++) {
        if (entry != 0 && strstr(entry->name, lbl_1_data_3FCAC[obj->part]) != NULL) {
            radius = 0.5f * entry->model->radius;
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
            lbl_8006DBAC(j->mtx);
        }
        lbl_8006E1B0(&pos, &pos);
        {
        Vec3 sum = {0.0f, 0.0f, 0.0f};
        n = 0;
        part = obj->nodes;
        for (i = 0; i < obj->node_count; i++, part++) {
            if (!(part->flags & 1)) {
                n++;
                sum.x += part->pos.x;
                sum.y += part->pos.y;
                sum.z += part->pos.z;
            }
        }
        sum.x /= n;
        sum.y /= n;
        sum.z /= n;
        dist = lbl_8006D0B4(mathutil_sum_of_sq_3(sum.x - pos.x, sum.y - pos.y, sum.z - pos.z));
        if (radius + margin > dist) {
            margin = radius + margin - dist;
            sum.x -= pos.x;
            sum.y -= pos.y;
            sum.z -= pos.z;
            lbl_8006D668(&sum);
            sum.x *= margin;
            sum.y *= margin;
            sum.z *= margin;
            part = obj->nodes;
            for (i = 0; i < obj->node_count; i++, part++) {
                if (!(part->flags & 1)) {
                    part->pos.x += sum.x;
                    part->pos.y += sum.y;
                    part->pos.z += sum.z;
                }
            }
        }
        }
    }
}

void fn_1_108EEC(Accessory *arg0, s32 arg5, s32 arg6, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    SkeletonJoint *p;
    u32 i;
    AccessoryNode *n;
    Accessory *self = arg0;
    u32 j;
    AccessoryNode *m;
    SkeletonJoint *e;
    f32 rad2;
    f32 len2;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;
    Vec3 v;
    Vec3 c;
    Vec3 b;
    Quat q;
    Mtx mtx;

    rad2 = arg1 * arg1;
    e = &self->owner->slots[ROB_BODY].skeleton->joints[arg5];
    v.x = arg2;
    v.y = arg3;
    v.z = arg4;
    lbl_8006DBAC(e->mtx);
    lbl_8006E1B0(&v, &v);
    p = &self->owner->slots[ROB_BODY].skeleton->joints[arg6];
    n = self->nodes;
    i = 0;
    while (i < self->node_count) {
        if (!(n->flags & 1)) {
            b = n->pos;
            dx = n->pos.x - v.x;
            c.x = dx;
            dy = n->pos.y - v.y;
            c.y = dy;
            dz = n->pos.z - v.z;
            c.z = dz;
            len2 = mathutil_sum_of_sq_3(dx, dy, dz);
            if (len2 < rad2) {
                scale = arg1 / lbl_8006D0B4(len2);
                c.x = c.x * scale + v.x;
                c.y = c.y * scale + v.y;
                c.z = c.z * scale + v.z;
                lbl_8006DBAC(p->mtx);
                fn_8006E250(&c, &c);
                fn_8006E250(&b, &b);
                lbl_8006D668(&c);
                lbl_8006D668(&b);
                fn_8006E978(&q, &b, &c);
                mathutil_mtxA_from_quat(&q);
                lbl_8006DB74(&mtx);
                m = self->nodes;
                j = 0;
                while (j < self->node_count) {
                    c = m->pos;
                    lbl_8006DBAC(p->mtx);
                    fn_8006E250(&c, &c);
                    lbl_8006DBAC(p->mtx);
                    lbl_8006DFC4(&mtx);
                    lbl_8006E1B0(&c, &m->pos);
                    j++;
                    m++;
                }
            }
        }
        i++;
        n++;
    }
}

/* the bone that accessory `w` hangs on */
#define ROPE_BASE(w) (&(w)->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[(w)->part]])

void fn_1_109114(Accessory *self) {
    u8 *base;
    u16 *link;
    s32 i;
    s32 j;
    AccessoryNode *n;

    base = fn_80077B14(self->model);
    lbl_8006DBAC(ROPE_BASE(self)->mtx);
    n = self->nodes;
    i = 0;
    while (i < self->node_count) {
        link = (u16 *)n;
        j = 0;
        while (j < n->vertex_count) {
            fn_8006E250(&n->pos, base + link[2] * 0x40);
            link++;
            j++;
        }
        i++;
        n++;
    }
}

/* Push the free nodes out of a sphere in the space of a bone; `radius_sq` is the square of `radius`.
 * The vec_set_xyz call is inferred: AX (GFZJ8P main.dol 80137ef8) has the three stores in a row, which fits plain stores too. */
static inline void fn_1_10E3B4_sphere(Accessory *w, s32 joint, f32 x, f32 y, f32 z, f32 radius_sq, f32 radius) {
    Vec3 center;
    Vec3 diff;
    u32 i;
    AccessoryNode *n;

    vec_set_xyz(&center, x, y, z);
    lbl_8006DBAC(w->owner->slots[ROB_BODY].skeleton->joints[joint].mtx);
    lbl_8006E1B0(&center, &center);
    for (i = 0, n = w->nodes; i < w->node_count; i++, n++) {
        if (!(n->flags & 1)) {
            f32 dist_sq;
            f32 scale;

            dist_sq = mathutil_vec_distance_sq(&n->pos, &center);
            if (dist_sq < radius_sq) {
                scale = radius * lbl_8006D0E8(dist_sq);
                psvec_sub_scale_add(&n->pos, &center, scale, &diff, &n->pos);
            }
        }
    }
}

/* fn_1_10E3B4_sphere without the first quarter of the nodes. */
static inline void fn_1_10E3B4_sphere4(Accessory *w, s32 joint, f32 x, f32 y, f32 z, f32 radius_sq, f32 radius) {
    u32 count = w->node_count;
    Vec3 center;
    Vec3 diff;
    u32 i;
    AccessoryNode *n;

    vec_set_xyz(&center, x, y, z);
    lbl_8006DBAC(w->owner->slots[ROB_BODY].skeleton->joints[joint].mtx);
    lbl_8006E1B0(&center, &center);
    for (i = count / 4, n = w->nodes; i < count; i++, n++) {
        if (!(n->flags & 1)) {
            f32 dist_sq;
            f32 scale;

            dist_sq = mathutil_vec_distance_sq(&n->pos, &center);
            if (dist_sq < radius_sq) {
                scale = radius * lbl_8006D0E8(dist_sq);
                psvec_sub_scale_add(&n->pos, &center, scale, &diff, &n->pos);
            }
        }
    }
}

/* dif = a - b; returns its squared length. */
static inline f32 fn_1_110478_measure(Vec3 *a, Vec3 *b, Vec3 *dif) {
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
static inline void fn_1_110478_constrain(AccessoryNode *a, AccessoryNode *b, AccessoryLink *l, f32 *len, Vec3 *delta) {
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
    inv = lbl_8006D118(*len,len);
    r = lbl_8006D0B4(l->length);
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

/* Copy the position of every free node into lbl_1_bss_88B50. */
static inline void rope_save_pos(Accessory *w) {
    AccessoryNode *n;
    u32 i;
    Vec3 *dst;

    for (i = 0, n = w->nodes, dst = lbl_1_bss_88B50; i < w->node_count; i++, n++) {
        if (!(n->flags & 1)) {
            *dst = n->pos;
            dst++;
        }
    }
}

/* Place every node at its rest position in the space of its bone. */
static inline void rope_reset_nodes(Accessory *w) {
    u32 i;
    AccessoryNode *n;

    lbl_8006DBAC(ROPE_BASE(w)->mtx);
    lbl_8006DAEC();
    for (i = 0, n = w->nodes; i < w->node_count; i++, n++) {
        lbl_8006DBE4();
        lbl_8006E1B0(&n->rest, &n->pos);
    }
    lbl_8006DC20();
}

/* Put the fixed (flag 1) nodes back at their rest positions. */
static inline void rope_pin_fixed_nodes(Accessory *w) {
    u32 i;
    SkeletonJoint *model;
    AccessoryNode *n;

    n = w->nodes;
    model = ROPE_BASE(w);
    for (i = 0; i < w->node_count; i++, n++) {
        lbl_8006DBAC(model->mtx);
        lbl_8006DAEC();
        if (n->flags & 1) {
            lbl_8006DBE4();
            lbl_8006E1B0(&n->rest, &n->pos);
        }
        lbl_8006DC20();
    }
}

/* Write each node's position to the vertices it drives. */
static inline void rope_skin(Accessory *w, u8 *vertices) {
    u32 i;
    s32 k;
    AccessoryNode *n;

    for (i = 0, n = w->nodes; i < w->node_count; i++, n++) {
        for (k = 0; k < n->vertex_count; k++) {
            fn_8006E250(&n->pos, vertices + n->vertices[k] * 0x40);
        }
    }
}

/* Gravity step of a rope node: half a step on the position, a full step on the velocity. Plain static: the
   module's -inline auto inlines it at every call and the link drops the out-of-line copy. */
static void accessory_node_fall(Vec3 *pos, Vec3 *vel) {
    pos->y -= 0.0013611111376020642;
    vel->y -= 0.0027222224f;
}

void fn_1_1091D4(Accessory *arg0) {
    Accessory *obj = arg0;
    u32 v5;
    u32 v34;
    f32 v0;
    u32 v3;
    if (obj != 0) {
    fn_1_10846C(obj);
    {
    AccessoryNode *v6 = obj->nodes;
    for (v5 = 0; v5 < obj->node_count; v5++, v6++) {
    if (v6->flags & 1) {
    v6->weight = -1.0f;
    v6->flags = 0;
    } else {
    v6->weight = 0.0f;
    v6->flags = 1;
    }
    }
    }
    {
    AccessoryNode *v16, *v10;
    AccessoryNode *v36;
    u32 v15;
    for (v5 = 0, v10 = obj->nodes; v5 < obj->node_count; v5++, v10++) {
    v16 = &obj->nodes[v5] + 1;
    for (v15 = v5 + 1; v15 < obj->node_count; v15++, v16++) {
    if ((v10->flags & 1) && !(v16->flags & 1)) {
    fn_1_128884(v10, v16, sizeof(AccessoryNode));
    }
    }
    }
    {
    AccessoryNode *v23, *v18;
    u32 v24;
    for (v5 = 0, v18 = obj->nodes; v5 < obj->node_count; v5++, v18++) {
    v23 = &obj->nodes[v5] + 1;
    for (v24 = v5 + 1; v24 < obj->node_count; v24++, v23++) {
    if (v18->flags == v23->flags && v18->pos.z > v23->pos.z) {
    fn_1_128884(v18, v23, sizeof(AccessoryNode));
    }
    }
    }

    }
    {
    AccessoryNode *v31, *v26;
    u32 v32;
    for (v5 = 0, v26 = obj->nodes; v5 < obj->node_count; v5++, v26++) {
    v31 = &obj->nodes[v5] + 1;
    for (v32 = v5 + 1; v32 < obj->node_count; v32++, v31++) {
    if (v26->flags == v31->flags) {
    if (v26->pos.y < v31->pos.y && v26->pos.z > 0.0f && v31->pos.z > 0.0f) {
    fn_1_128884(v26, v31, sizeof(AccessoryNode));
    } else if (v26->pos.y > v31->pos.y && v26->pos.z < 0.0f && v31->pos.z < 0.0f) {
    fn_1_128884(v26, v31, sizeof(AccessoryNode));
    }
    }
    }
    }
    }
    v34 = ((obj->node_count - 2) >> 1);
    v5 = v34;
    v34 = (v34 - 1) * 2 + 4;
    obj->link_count = v5 + v34;
    obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x666);
    {
    AccessoryNode *v46;
    u32 v37;
    AccessoryNode *v54;
    for (v5 = 0, v37 = 0, v36 = obj->nodes; v5 < obj->node_count - 1; v5++, v36++) {
    if (v36->flags == v36[1].flags) {
    obj->links[v37].a = v36;
    obj->links[v37].b = v36 + 1;
    v0 = fn_1_1289BC(v36, v36 + 1);
    obj->links[v37].length = v0;
    v37++;
    }
    }
    v46 = obj->nodes;
    for (v5 = 0; v5 < obj->node_count; v5++, v46++) {
    if (v46->flags != v46[1].flags) {
    obj->links[v37].a = obj->nodes;
    obj->links[v37].b = v46 + 1;
    obj->links[v37].length = fn_1_1289BC((obj->nodes), v46 + 1);
    v37++;
    obj->links[v37].a = &obj->nodes[obj->node_count - 1];
    obj->links[v37].b = v46;
    obj->links[v37].length = fn_1_1289BC(&obj->nodes[obj->node_count - 1], v46);
    v54 = v46 + 2;
    v37++;
    break;
    }
    }
    for (v5 = 0, v36 = obj->nodes; v5 < obj->node_count; v5++, v36++, v54++) {
    obj->links[v37].a = v36;
    obj->links[v37].b = v54;
    obj->links[v37].length = fn_1_1289BC(v36, v54);
    v37++;
    if (v36->flags != v36[1].flags) break;
    }
    }
    }
    {
    f32 v66, v2, v64, v65, v67, v68, v74, v76;
    AccessoryNode *v62, *v63;
    u8 v75;
    u32 v3;
    v2 = 0.0f;
    v3 = 10000;
    do {
    v5 = 0;
    v75 = 0;
    for (; v5 < obj->link_count; v5++) {
    v62 = obj->links[v5].a;
    v63 = obj->links[v5].b;
    v64 = v62->weight;
    if (v64 >= v2 && (v65 = v63->weight) < v2) {
    if (v64 < 0.00000011920929f) {
    v66 = -2.0f;
    } else {
    v66 = 2.0f * -v64;
    }
    if (v64 > -1.0000001f || v66 > v65) {
    v63->weight = v66;
    }
    } else {
    v67 = v63->weight;
    v68 = 0.0f;
    if (v67 >= v68 && v64 < v68) {
    if (v67 < 0.00000011920929f) {
    v66 = -2.0f;
    } else {
    v66 = 2.0f * -v67;
    }
    if (v67 > -1.0000001f || v66 > v64) {
    v62->weight = v66;
    }
    }
    }
    }
    {
    AccessoryNode *v72, *v73;
    for (v34 = 0; v34 < obj->link_count; v34++) {
    v72 = obj->links[v34].a;
    v73 = obj->links[v34].b;
    v74 = v72->weight;
    if (v74 < -1.0000001f) {
    v75 = 1;
    v72->weight = -v74;
    } else {
    v76 = v73->weight;
    if (v76 < -1.0000001f) {
    v75 = 1;
    v73->weight = -v76;
    }
    }
    }
    }
    if (v75 == 0) break;
    } while ((u16)v3-- != 0);
    }
    }
}

void fn_1_10976C(Accessory *arg0) {
    u32 i4;
    u8 *fmodel;
    u32 i5;
    Vec3 v;
    SkeletonJoint *model4;
    f32 inv;
    u32 i2;
    AccessoryLink *l6;
    u32 i6;
    u32 j6;
    AccessoryLink *l5;
    AccessoryNode *n6;
    u32 li;
    AccessoryLink *l;
    AccessoryNode *a;
    u32 vi;
    AccessoryNode *q5;
    AccessoryNode *n2;
    AccessoryNode *b;
    AccessoryNode *n5;
    AccessoryNode *p5;
    AccessoryNode *p6;
    Vec3 g;
    u32 j5;
    AccessoryNode *n4;
    f32 len;
    AccessoryNode *vn;
    Vec3 dif;
    Vec3 t;
    f32 r;
    AccessoryNode *q6;
    f32 fa;
    SkeletonJoint *joints;
    f32 fb;
    if (arg0 && arg0->model) {
        fn_80077B14(arg0->model);
        if (arg0->flags & 2) {
            arg0->flags &= ~2;
            rope_reset_nodes(arg0);
        }
        g.x = 0.0f;
        g.y = -9.8f / 3600.0f;
        g.z = 0.0f;
        for (i2 = 0, n2 = arg0->nodes; i2 < arg0->node_count; i2++, n2++) {
            if (!(n2->flags & 1)) {
                n2->prev = n2->pos;
                n2->pos.x += n2->vel.x + g.x * 0.5f;
                n2->pos.y += n2->vel.y + g.y * 0.5f;
                n2->pos.z += n2->vel.z + g.z * 0.5f;
                n2->vel.x += g.x;
                n2->vel.y += g.y;
                n2->vel.z += g.z;
            }
        }rope_pin_fixed_nodes(arg0);
        for (li = 0, l = arg0->links; li < arg0->link_count; li++, l++) {
            a = l->a;
            b = l->b;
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
                if (len - 0.0001f > l->length) {
                    inv = lbl_8006D118(len, &len);
                    r = lbl_8006D0B4(l->length);
                    len = inv * (len - r);
                    v.x *= len;
                    v.y *= len;
                    v.z *= len;
                    r = 1.0f / (a->weight + b->weight);
                    fa = a->weight * r;
                    fb = b->weight * r;
                    a->pos.x -= v.x * fa;
                    a->pos.y -= v.y * fa;
                    a->pos.z -= v.z * fa;
                    b->pos.x += v.x * fb;
                    b->pos.y += v.y * fb;
                    b->pos.z += v.z * fb;
                    a->vel.x = a->pos.x - a->prev.x;
                    a->vel.y = a->pos.y - a->prev.y;
                    a->vel.z = a->pos.z - a->prev.z;
                    b->vel.x = b->pos.x - b->prev.x;
                    b->vel.y = b->pos.y - b->prev.y;
                    b->vel.z = b->pos.z - b->prev.z;
                }
            }
        }
        model4 = ROPE_BASE(arg0);
        for (i4 = 0, n4 = arg0->nodes; i4 < arg0->node_count; i4++, n4++) {
            f32 x;
            f32 d;
            f32 y;
            f32 z;
            lbl_8006DBAC(model4->mtx);
            lbl_8006E1B0(&n4->rest, &t);
            x = n4->pos.x - t.x;
            dif.x = x;
            y = n4->pos.y - t.y;
            dif.y = y;
            z = n4->pos.z - t.z;
            dif.z = z;
            d = mathutil_sum_of_sq_3(x, y, z);
            len = d;
            if (len > 0.0004f) {
                len = lbl_8006D0B4(0.0004f / len);
                n4->pos.x = t.x + dif.x * len;
                n4->pos.y = t.y + dif.y * len;
                n4->pos.z = t.z + dif.z * len;
                n4->prev = n4->pos;
            }
        }
        joints = arg0->owner->slots[ROB_BODY].skeleton->joints;
        {
            Vec3 center = {0.0f, 0.0f, 0.0f};
            v = center;
        }
        lbl_8006DBAC(joints[5].mtx);
        mathutil_mtxA_translate_z(0.025f);
        lbl_8006E1B0(&v, &v);
        for (i5 = 0, n5 = arg0->nodes; i5 < arg0->node_count; i5++, n5++) {
            if (!(n5->flags & 1)) {
                f32 x;
                f32 d;
                f32 y;
                f32 z;
                x = n5->pos.x - v.x;
                dif.x = x;
                y = n5->pos.y - v.y;
                dif.y = y;
                z = n5->pos.z - v.z;
                dif.z = z;
                d = mathutil_sum_of_sq_3(x, y, z);
                len = d;
                if (len < 0.065f * 0.065f) {
                    Vec3 c;
                    for (j5 = 0, l5 = arg0->links; j5 < arg0->link_count; j5++, l5++) {
                        p5 = l5->a;
                        q5 = l5->b;
                        if (p5 && q5) {
                            if (p5 == n5 && (q5->flags & 1)) {
                                p5 = q5;
                                break;
                            }
                            if (q5 == n5 && (p5->flags & 1)) {
                                break;
                            }
                            p5 = NULL;
                        }
                    }
                    if (p5) {
                        dif.x = p5->pos.x - n5->pos.x;
                        dif.y = p5->pos.y - n5->pos.y;
                        dif.z = p5->pos.z - n5->pos.z;
                        t.x = v.x - n5->pos.x;
                        t.y = v.y - n5->pos.y;
                        t.z = v.z - n5->pos.z;
                        lbl_8006D668(&dif);
                        lbl_8006D668(&t);
                        mathutil_vec_cross_prod(&dif, &t, &c);
                        c.x += n5->pos.x;
                        c.y += n5->pos.y;
                        c.z += n5->pos.z;
                        c.x += p5->pos.x;
                        c.y += p5->pos.y;
                        c.z += p5->pos.z;
                        c.x *= 0.5f;
                        c.y *= 0.5f;
                        c.z *= 0.5f;
                        c.x -= n5->pos.x;
                        c.y -= n5->pos.y;
                        c.z -= n5->pos.z;
                        lbl_8006D668(&c);
                        mathutil_vec_cross_prod(&dif, &c, &t);
                        lbl_8006D668(&t);
                        len = 0.065f + 0.01 - lbl_8006D0B4(len);
                        len *= 0.3;
                        n5->pos.x += t.x * len;
                        n5->pos.y += t.y * len;
                        n5->pos.z += t.z * len;
                        n5->prev = n5->pos;
                        i5--;
                        n5--;
                    }
                }
            }
        }
        joints = arg0->owner->slots[ROB_BODY].skeleton->joints;
        {
            Vec3 center = {0.0f, 0.0f, 0.0f};
            v = center;
        }
        lbl_8006DBAC(joints[5].mtx);
        mathutil_mtxA_translate_x(-0.019f);
        mathutil_mtxA_translate_z(0.057f);
        lbl_8006E1B0(&v, &v);
        for (i6 = 0, n6 = arg0->nodes; i6 < arg0->node_count; i6++, n6++) {
            if (!(n6->flags & 1)) {
                f32 x;
                f32 d;
                f32 y;
                f32 z;
                x = n6->pos.x - v.x;
                dif.x = x;
                y = n6->pos.y - v.y;
                dif.y = y;
                z = n6->pos.z - v.z;
                dif.z = z;
                d = mathutil_sum_of_sq_3(x, y, z);
                len = d;
                if (len < 0.031f * 0.031f) {
                    Vec3 c;
                    for (j6 = 0, l6 = arg0->links; j6 < arg0->link_count; j6++, l6++) {
                        p6 = l6->a;
                        q6 = l6->b;
                        if (p6 && q6) {
                            if (p6 == n6 && (q6->flags & 1)) {
                                p6 = q6;
                                break;
                            }
                            if (q6 == n6 && (p6->flags & 1)) {
                                break;
                            }
                            p6 = NULL;
                        }
                    }
                    if (p6) {
                        dif.x = p6->pos.x - n6->pos.x;
                        dif.y = p6->pos.y - n6->pos.y;
                        dif.z = p6->pos.z - n6->pos.z;
                        t.x = v.x - n6->pos.x;
                        t.y = v.y - n6->pos.y;
                        t.z = v.z - n6->pos.z;
                        lbl_8006D668(&dif);
                        lbl_8006D668(&t);
                        mathutil_vec_cross_prod(&dif, &t, &c);
                        c.x += n6->pos.x;
                        c.y += n6->pos.y;
                        c.z += n6->pos.z;
                        c.x += p6->pos.x;
                        c.y += p6->pos.y;
                        c.z += p6->pos.z;
                        c.x *= 0.5f;
                        c.y *= 0.5f;
                        c.z *= 0.5f;
                        c.x -= n6->pos.x;
                        c.y -= n6->pos.y;
                        c.z -= n6->pos.z;
                        lbl_8006D668(&c);
                        mathutil_vec_cross_prod(&dif, &c, &t);
                        lbl_8006D668(&t);
                        len = 0.031f + 0.01 - lbl_8006D0B4(len);
                        len *= 0.3;
                        n6->pos.x += t.x * len;
                        n6->pos.y += t.y * len;
                        n6->pos.z += t.z * len;
                        n6->prev = n6->pos;
                        i6--;
                        n6--;
                    }
                }
            }
        }
        for (vi = 0, vn = arg0->nodes; vi < arg0->node_count; vi++, vn++) {
            vn->vel.x = vn->pos.x - vn->prev.x;
            vn->vel.y = vn->pos.y - vn->prev.y;
            vn->vel.z = vn->pos.z - vn->prev.z;
        }
        rope_save_pos(arg0);
        fmodel = fn_80077B14(arg0->model);
        lbl_8006DBAC(ROPE_BASE(arg0)->mtx);
        rope_skin(arg0, fmodel);
    }
}

void fn_1_10A43C(Accessory *self) {
    int i;
    int j;
    AccessoryNode *entry_i;
    AccessoryNode *entry_j;

    if (self == NULL) {
        return;
    }

    fn_1_10846C(self);

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        if (entry_i->flags & 1) {
            entry_i->weight = -1.0f;
            entry_i->flags = 0;
        } else {
            entry_i->weight = 0.0f;
            entry_i->flags = 1;
        }
    }

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        for (j = i + 1, entry_j = self->nodes + i + 1; j < self->node_count; j++, entry_j++) {
            if ((entry_i->flags & 1) && !(entry_j->flags & 1)) {
                fn_1_128884(entry_i, entry_j, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        for (j = i + 1, entry_j = self->nodes + i + 1; j < self->node_count; j++, entry_j++) {
            if (entry_i->flags == entry_j->flags) {
                if (entry_i->pos.z > entry_j->pos.z) {
                    fn_1_128884(entry_i, entry_j, sizeof(AccessoryNode));
                }
            }
        }
    }

    for (i = 0, entry_i = self->nodes; i < self->node_count; i++, entry_i++) {
        for (j = i + 1, entry_j = self->nodes + i + 1; j < self->node_count; j++, entry_j++) {
            if (entry_i->flags == entry_j->flags) {
                if (entry_i->pos.y < entry_j->pos.y && entry_i->pos.z > 0.0f && entry_j->pos.z > 0.0f) {
                    fn_1_128884(entry_i, entry_j, sizeof(AccessoryNode));
                } else if (entry_i->pos.y > entry_j->pos.y && entry_i->pos.z < 0.0f && entry_j->pos.z < 0.0f) {
                    fn_1_128884(entry_i, entry_j, sizeof(AccessoryNode));
                }
            }
        }
    }
}

void fn_1_10A6A0(Accessory *self)
{
    s32 i;
    s32 n;
    AccessoryNode *part;
    SkeletonJoint *pool;
    u8 *tbl;
    s32 j;
    AccessoryNode *delta;

    if (self == 0) {
        return;
    }
    if (self->model == 0) {
        return;
    }
    fn_80077B14(self->model);

    if (self->flags & 2) {
        self->flags &= ~2;
        rope_reset_nodes(self);
    }

    pool = &self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]];
    n = 0;
    part = self->nodes;
    for (i = 0; i < self->node_count; i++, part++) {
        if (part->flags & 1) {
            lbl_8006DBAC(pool->mtx);
            lbl_8006E1B0(&part->rest, &part->pos);
        }
        else {
            part->pos = lbl_1_bss_88B50[n];
            n++;
        }
    }

    delta = self->nodes;
    for (j = 0; j < self->node_count; j++, delta++) {
        delta->vel.x = delta->pos.x - delta->prev.x;
        delta->vel.y = delta->pos.y - delta->prev.y;
        delta->vel.z = delta->pos.z - delta->prev.z;
    }

    tbl = fn_80077B14(self->model);
    lbl_8006DBAC(self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]].mtx);
    rope_skin(self, tbl);
}

void fn_1_10A8D0(Accessory *g) {
    u32 k;
    AccessoryNode *b;
    AccessoryNode *c;
    u32 j;
    u32 half;
    u32 i;
    AccessoryNode *a;
    AccessoryNode *p;

    if (g == NULL) {
        return;
    }
    fn_1_10846C(g);

    p = g->nodes;
    for (i = 0; i < g->node_count; i++, p++) {
        if (p->flags & 1) {
            p->weight = -1.0f;
            p->flags = 0;
        } else {
            p->weight = 0.0f;
            p->flags = 1;
        }
    }

    /* flagged nodes first */
    for (i = 0, a = g->nodes; i < g->node_count; i++, a++) {
        for (j = i + 1, p = &g->nodes[i] + 1; j < g->node_count; j++, p++) {
            if ((a->flags & 1) && !(p->flags & 1)) {
                fn_1_128884(a, p, sizeof(AccessoryNode));
            }
        }
    }

    /* within a flag group, by keyB descending */
    for (i = 0, a = g->nodes; i < g->node_count; i++, a++) {
        for (j = i + 1, b = &g->nodes[i] + 1; j < g->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.z > b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    /* then by keyA, direction depending on the sign of keyB */
    for (i = 0, a = g->nodes; i < g->node_count; i++, a++) {
        for (j = i + 1, b = &g->nodes[i] + 1; j < g->node_count; j++, b++) {
            if (a->flags == b->flags) {
                if (a->pos.y < b->pos.y && a->pos.z > 0.0f && b->pos.z > 0.0f) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                } else if (a->pos.y > b->pos.y && a->pos.z < 0.0f && b->pos.z < 0.0f) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }
    }

    /* edges inside each half plus the ones joining the halves */
    half = g->node_count / 2;
    k = (half - 1) * 2;
    g->link_count = k + half;
    g->links = fn_1_4630(__OSCurrHeap, g->link_count * sizeof(AccessoryLink), "accessory.c", 0x8e1);

    for (i = 0, k = 0, a = g->nodes; i < g->node_count - 1; i++, a++) {
        if (a->flags == a[1].flags) {
            g->links[k].a = a;
            g->links[k].b = a + 1;
            g->links[k].length = fn_1_1289BC(a, (a + 1));
            k++;
        }
    }

    a = g->nodes;
    b = a;
    for (i = 0; i < g->node_count; i++) {
        if (b->flags != b[1].flags) {
            c = b + 1;
            break;
        }
        b++;
    }

    for (i = 0; i < g->node_count; i++, a++, c++) {
        g->links[k].a = a;
        g->links[k].b = c;
        g->links[k].length = fn_1_1289BC(a, c);
        k++;
        if (a->flags != a[1].flags) {
            break;
        }
    }

    a = &g->nodes[g->node_count / 2];
    for (i = g->node_count / 2; i < g->node_count; i++, a++) {
        half = g->node_count / 2;
        a->weight = -1.0 * PPC_FABS(lbl_8006D188((s16)(((i - half) << 15) / half + 0x4000)));
        a->weight *= 0.75f;
        a->weight -= 0.25f;
    }
}


void fn_1_10AD18(Accessory *arg0) {
 u32 i2;
 u32 i5;
 u32 vi;
 AccessoryNode *vn;
 Vec3 delta;
 u32 i6;
 AccessoryNode *n5;
 SkeletonJoint *model5;
 u32 li;
 AccessoryNode *n6;
 AccessoryLink *l;
 AccessoryNode *a;
 Vec3 dif;
 SkeletonJoint *model6;
 u8 *fmodel;
 f32 len;
 AccessoryNode *n2;
 AccessoryNode *b;
 Vec3 target;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.y+=n2->vel.y-0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x, d;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 if(!(n6->flags&1)) {
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target);
 dif.x=0.5f*((-0.25f/n6->weight)*(target.x-n6->pos.x));
 dif.y=(-0.25f/n6->weight)*(target.y-n6->pos.y);
 dif.z=0.5f*((-0.25f/n6->weight)*(target.z-n6->pos.z));
 n6->pos.x+=dif.x;
 n6->pos.y+=dif.y;
 n6->pos.z+=dif.z;
 }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 len = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(len>0.0004f) {
 len=lbl_8006D0B4(0.0004f/len);
 n5->pos.x=target.x+dif.x*len;
 n5->pos.y=target.y+dif.y*len;
 n5->pos.z=target.z+dif.z*len;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=vn->pos.x-vn->prev.x;
 vn->vel.y=vn->pos.y-vn->prev.y;
 vn->vel.z=vn->pos.z-vn->prev.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 rope_save_pos(arg0);
 }
}


void fn_1_10B344(Accessory *obj) {
    u32 i;
    u32 j;
    AccessoryNode *a;
    AccessoryNode *b;
    f32 zero;
    f32 neg;
    AccessoryNode * a_2;
    AccessoryNode * b_2;

    if (obj == 0) {
        return;
    }
    fn_1_10846C(obj);
    neg = -1.0f;
    zero = 0.0f;
    a = obj->nodes;
    for (i = 0; i < obj->node_count; i++, a++) {
        if ((a->flags & 1) != 0) {
            a->weight = neg;
            a->flags = 0;
        } else {
            a->weight = zero;
            a->flags = 1;
        }
    }
    a_2 = obj->nodes;
    for (i = 0; i < obj->node_count; i++, a_2++) {
        b = obj->nodes + i + 1;
        for (j = i + 1; j < obj->node_count; j++, b++) {
            if ((a_2->flags & 1) != 0) {
                if ((b->flags & 1) == 0) {
                    fn_1_128884(a_2, b, sizeof(AccessoryNode));
                }
            }
        }
    }
    a_2 = obj->nodes;
    for (i = 0; i < obj->node_count; i++, a_2++) {
        b_2 = obj->nodes + i + 1;
        for (j = i + 1; j < obj->node_count; j++, b_2++) {
            if (a_2->flags == b_2->flags) {
                if (a_2->pos.z > b_2->pos.z) {
                    fn_1_128884(a_2, b_2, sizeof(AccessoryNode));
                }
            }
        }
    }
    a_2 = obj->nodes;
    for (i = 0; i < obj->node_count; i++, a_2++) {
        b_2 = obj->nodes + i + 1;
        for (j = i + 1; j < obj->node_count; j++, b_2++) {
            if (a_2->flags == b_2->flags) {
                if (a_2->pos.y < b_2->pos.y && a_2->pos.z > 0.0f && b_2->pos.z > 0.0f) {
                    fn_1_128884(a_2, b_2, sizeof(AccessoryNode));
                } else if (a_2->pos.y > b_2->pos.y && a_2->pos.z < 0.0f && b_2->pos.z < 0.0f) {
                    fn_1_128884(a_2, b_2, sizeof(AccessoryNode));
                }
            }
        }
    }
}

void fn_1_10B5A8(Accessory *self)
{
    s32 i;
    s32 n;
    AccessoryNode *part;
    SkeletonJoint *pool;
    u8 *tbl;
    s32 j;
    AccessoryNode *delta;

    if (self == 0) {
        return;
    }
    if (self->model == 0) {
        return;
    }
    fn_80077B14(self->model);

    if (self->flags & 2) {
        self->flags &= ~2;
        rope_reset_nodes(self);
    }

    pool = &self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]];
    n = 0;
    part = self->nodes;
    for (i = 0; i < self->node_count; i++, part++) {
        if (part->flags & 1) {
            lbl_8006DBAC(pool->mtx);
            lbl_8006E1B0(&part->rest, &part->pos);
        }
        else {
            part->pos = lbl_1_bss_88B50[n];
            n++;
        }
    }

    delta = self->nodes;
    for (j = 0; j < self->node_count; j++, delta++) {
        delta->vel.x = delta->pos.x - delta->prev.x;
        delta->vel.y = delta->pos.y - delta->prev.y;
        delta->vel.z = delta->pos.z - delta->prev.z;
    }

    tbl = fn_80077B14(self->model);
    lbl_8006DBAC(self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]].mtx);
    rope_skin(self, tbl);
}

// Initializes accessory data only when an accessory object is present.

void fn_1_10B7D8(Accessory *accessory) {
    if (accessory != 0) {
        fn_1_10846C(accessory);
    }
}

void fn_1_10B800(Accessory *acc) {
    Vec3 c1 = {-1.0f, 0.0f, 0.0f};
    Vec3 c2 = {1.0f, 0.0f, 0.0f};
    s16 angle;
    s16 d = 0x100;
    u8 *base;
    SkeletonJoint *joint;
    u32 n;
    f32 f1;
    f32 lo;
    u32 i;
    u32 j;
    AccessoryNode *rec;

    if (acc != 0 && acc->model != 0) {
        base = fn_80077B14(acc->model);
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[18];

        lbl_8006DBAC(joint->mtx);
        lbl_8006E1B0(&c1, &c1);
        lbl_8006DBAC(joint->mtx);
        lbl_8006E1B0(&c2, &c2);

        angle = -0x800;
        lo = 0.065f;
        n = 100;
        joint = &acc->owner->slots[ROB_BODY].skeleton->joints[16];
        do {
            Vec3 c3 = {0.138f, 0.004f, 0.116f};
            lbl_8006DBAC(joint->mtx);
            mathutil_mtxA_rotate_y(angle);
            lbl_8006E1B0(&c3, &c3);
            f1 = fn_1_1289F0(&c1, &c2, &c3);
            if (f1 < lo) {
                if (d > 0) {
                    d = -(d / 2);
                }
            } else if (f1 > 0.06501f) {
                if (d < 0) {
                    d = -(d / 2);
                }
            }
            angle += d;
        } while ((f1 < lo || 0.06501f < f1) && n-- != 0);

        lbl_8006D758();
        mathutil_mtxA_rotate_y(angle);

        rec = acc->nodes;
        i = 0;
        while (i < acc->node_count) {
            for (j = 0; j < rec->vertex_count; j++) {
                lbl_8006E1B0(&rec->rest, base + rec->vertices[j] * 0x40);
            }
            i++;
            rec++;
        }
    }
}

#define LINK(e, p, q)                                                              \
    obj->links[e].a = p;                                                         \
    obj->links[e].b = q;                                                         \
    obj->links[e].length = fn_1_1289BC(p, q)

void fn_1_10BA00(Accessory *obj) {
    u32 i;
    u32 j;
    u32 k;
    s32 e;
    u32 n;
    AccessoryNode *g;
    AccessoryNode *h;

    if (obj != NULL) {
        fn_1_10846C(obj);

        for (i = 0, g = obj->nodes; i < obj->node_count; i++, g++) {
            if (g->flags & 1) {
                g->weight = -1.0f;
                g->flags = 0;
            } else {
                g->weight = 0.0f;
                g->flags = 1;
            }
        }

        /* sort all groups by y */
        g = obj->nodes;
        for (i = 0; i < obj->node_count; i++, g++) {
            h = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, h++) {
                if (g->pos.y > h->pos.y) {
                    fn_1_128884(g, h, sizeof(AccessoryNode));
                }
            }
        }

        /* sort each block of four by z */
        g = obj->nodes;
        for (i = 0; i < obj->node_count; i += 4, g += 4) {
            for (j = 0, h = g; j < 4; j++, h++) {
                for (k = j + 1; k < 4; k++) {
                    if (g->pos.z > h->pos.z) {
                        fn_1_128884(g, h, sizeof(AccessoryNode));
                    }
                }
            }
        }

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (1.1920929e-07f + obj->nodes[i * 4 + j].weight < 0.0f) {
                    obj->nodes[i * 4 + j].weight = -fn_1_128AAC((8.0 - (i + j)), 2.0f);
                    obj->nodes[i * 4 + j].weight *= 0.00390625f;
                }
            }
        }

        n = obj->node_count >> 2;
        obj->link_count = (n - 1) * 4 + n * 3;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0xB4F);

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


void fn_1_10BE3C(Accessory *arg0) {
 Vec3 delta;
 u32 i2;
 u32 li;
 AccessoryLink *l;
 AccessoryNode *a;
 u32 i5;
 AccessoryNode *n5;
 AccessoryNode *b;
 u32 vi;
 u8 *fmodel;
 u32 i6;
 AccessoryNode *n6;
 f32 len;
 Vec3 *dst;
 Vec3 dif;
 SkeletonJoint *model5;
 Vec3 target;
 u32 ci;
 AccessoryNode *vn;
 AccessoryNode *n2;
 SkeletonJoint *model6;
 AccessoryNode *cn;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y*-n2->weight;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642*(0.05/-n2->weight);
 n2->vel.y-=0.0027222223579883575*(0.05/-n2->weight);
 }
 }rope_pin_fixed_nodes(arg0);
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target);
 dif.x=0.25f*(target.x-n6->pos.x);
 dif.y=0.5f*(target.y-n6->pos.y);
 if(dif.y<0.0f) {
 dif.y*=0.02;
 }
 dif.z=0.25f*(target.z-n6->pos.z);
 n6->pos.x+=dif.x;
 n6->pos.y+=dif.y;
 n6->pos.z+=dif.z;
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 len = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(len>0.0004f) {
 len=lbl_8006D0B4(0.0004f/len);
 n5->pos.x=target.x+dif.x*len;
 n5->pos.y=target.y+dif.y*len;
 n5->pos.z=target.z+dif.z*len;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=vn->pos.x-vn->prev.x;
 vn->vel.y=vn->pos.y-vn->prev.y;
 vn->vel.z=vn->pos.z-vn->prev.z;
 }
 for(ci=0,cn=arg0->nodes;ci<arg0->node_count;ci++,cn++) {
 dst=&lbl_1_bss_88B50[ci];
 *dst=cn->pos;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}

void fn_1_10C4E4(Accessory *g) {
    u32 a;
    AccessoryNode *base;
    u32 k;
    AccessoryNode *pa;
    u32 b;
    u32 i;
    AccessoryNode *p;
    AccessoryNode *q;
    u32 j;
    AccessoryNode *na;
    AccessoryNode *nb;
    u8 changed;
    f32 t;
    u16 limit;

    if (g == NULL) {
        return;
    }

    fn_1_10846C(g);

    for (i = 0, p = g->nodes; i < g->node_count; i++, p++) {
        if (p->flags & 1) {
            p->weight = -1.0f;
            p->flags = 0;
        } else {
            p->weight = 0.0f;
            p->flags = 1;
        }
    }

    limit = 10000;
    do {
        i = 0;
        changed = 0;
        for (; i < g->link_count; i++) {
            na = g->links[i].a;
            nb = g->links[i].b;
            if (na->weight >= 0.0f && nb->weight < 0.0f) {
                if (na->weight < 1.1920928955078125e-07f) {
                    t = -2.0f;
                } else {
                    t = 2.0f * -na->weight;
                }
                if (na->weight > -1.0000001192092896f || t > nb->weight) {
                    nb->weight = t;
                }
            } else if (nb->weight >= 0.0f && na->weight < 0.0f) {
                if (nb->weight < 1.1920928955078125e-07f) {
                    t = -2.0f;
                } else {
                    t = 2.0f * -nb->weight;
                }
                if (nb->weight > -1.0000001192092896f || t > na->weight) {
                    na->weight = t;
                }
            }
        }
        for (i = 0; i < g->link_count; i++) {
            na = g->links[i].a;
            nb = g->links[i].b;
            if (na->weight < -1.0000001192092896f) {
                na->weight = -na->weight;
                changed = 1;
            } else if (nb->weight < -1.0000001192092896f) {
                nb->weight = -nb->weight;
                changed = 1;
            }
        }
    } while (changed && limit-- != 0);

    for (i = 0, p = g->nodes; i < g->node_count; i++, p++) {
        q = &g->nodes[i] + 1;
        for (j = i + 1; j < g->node_count; j++, q++) {
            if (p->pos.y > q->pos.y) {
                fn_1_128884(p, q, sizeof(AccessoryNode));
            }
        }
    }

    base = g->nodes;
    for (k = 0; k < g->node_count; k += 4, base += 4) {
        a = 0;
        pa = base;
        for (; a < 4; a++, pa++) {
            for (b = a + 1; b < 4; b++) {
                if (base->pos.z > pa->pos.z) {
                    fn_1_128884(base, pa, sizeof(AccessoryNode));
                }
            }
        }
    }
}
void fn_1_10C7B4(Accessory *self) {
    if (self != 0) {
        if (self->model != 0) {
            fn_80077B14(self->model);
            if (self->flags & 2) {
                AccessoryNode *item;
                u32 i;

                self->flags &= ~2;
                lbl_8006DBAC(self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]].mtx);
                lbl_8006DAEC();
                item = self->nodes;
                i = 0;
                while (i < self->node_count) {
                    lbl_8006DBE4();
                    lbl_8006E1B0(&item->rest, &item->pos);
                    i++;
                    item++;
                }
                lbl_8006DC20();
            }

            {
                Vec3 *src;
                u32 j;
                AccessoryNode *dst = self->nodes;
                j = 0;
                src = lbl_1_bss_88B50;
                while (j < self->node_count) {
                    dst->pos = src[j];
                    dst->pos.y = dst->pos.y - 0.0001;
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
                u8 *base = fn_80077B14(self->model);
                AccessoryNode *entry;
                int m;
                u32 n;
                u8 *p;

                lbl_8006DBAC(self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]].mtx);
                entry = self->nodes;
                n = 0;
                while (n < self->node_count) {
                    p = (u8 *)entry;
                    for (m = 0; m < entry->vertex_count; m++) {
                        fn_8006E250(&entry->pos, base + ((AccessoryNode *)p)->vertices[0] * 0x40);
                        p += 2;
                    }
                    n++;
                    entry++;
                }
            }
        }
    }
}

void fn_1_10C9B0(Accessory *list) {
    u32 i;
    AccessoryNode *a;
    AccessoryNode *p;
    u32 groups;
    u32 n;
    f32 neg;

    if (list == NULL) {
        return;
    }
    fn_1_10846C(list);

    a = list->nodes;
    for (i = 0; i < list->node_count; i++, a++) {
        if (a->flags & 1) {
            a->weight = -1.0f;
            a->flags = 0;
        } else {
            a->weight = 0.0f;
            a->flags = 1;
        }
    }

    /* move entries with bit 0 set to the front */
    p = list->nodes;
    for (i = 0; i < list->node_count; i++, p++) {
        AccessoryNode *b = list->nodes + i + 1;
        u32 j;
        for (j = i + 1; j < list->node_count; j++, b++) {
            if (!(p->flags & 1) && (b->flags & 1)) {
                fn_1_128884(p, b, sizeof(AccessoryNode));
            }
        }
    }

    /* within equal flags, sort by unk_18 descending */
    p = list->nodes;
    for (i = 0; i < list->node_count; i++, p++) {
        AccessoryNode *c = list->nodes + i + 1;
        u32 m;
        for (m = i + 1; m < list->node_count; m++, c++) {
            if (p->flags == c->flags && p->pos.z < c->pos.z) {
                fn_1_128884(p, c, sizeof(AccessoryNode));
            }
        }
    }

    /* spread the unset values of each group of three over (-1, 0] */
    groups = (list->node_count - 1) / 3;
    for (i = 0; i < groups; i++) {
        neg = -(f32)i;
        for (n = 0; n < 3; n++) {
            if (1.1920929e-07f + list->nodes[i * 3 + n].weight < 0.0f) {
                list->nodes[i * 3 + n].weight = neg / groups;
            }
        }
    }
    list->nodes[groups * 3].weight = -1.0f;
}

#define BASE(r) (&(r)->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[(r)->part]])

#define SETMAT(b) lbl_8006DBAC((b)->mtx)

#define TRANS(a,b) lbl_8006E1B0((a),(b))

void fn_1_10CC38(Accessory *arg0) {
    AccessoryNode * p_r2;
    u32 i_r2;
    AccessoryNode * p_r3;
    f32 len_r2;
    f32 scale_r2;
    u32 i_r3;
    AccessoryNode * p_r4;
    u32 i_r4;
 AccessoryNode *group;
 AccessoryNode *p;
 u32 i;
 SkeletonJoint *base;
 u16 *link;
 u8 *vertices;
 Vec3 loc_20, loc_14, loc_8;
 f32 accel;
 f32 len, scale;
 f32 dx,dy,dz;
 f32 limit;
 if (arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if (arg0->flags & 2) {
 arg0->flags &= ~2;
 SETMAT(BASE(arg0));
 lbl_8006DAEC();
 p=arg0->nodes;
 for(i=0;i<arg0->node_count;i++,p++) {
 lbl_8006DBE4(); TRANS(&p->rest,&p->pos);
 }
 lbl_8006DC20();
 }
 p_r2=arg0->nodes;
 for(i_r2=0;i_r2<arg0->node_count;i_r2++,p_r2++) {
 if (!(p_r2->flags & 1)) {
 p_r2->prev=p_r2->pos;
 p_r2->pos.x+=p_r2->vel.x; p_r2->pos.y+=p_r2->vel.y; p_r2->pos.z+=p_r2->vel.z;
 p_r2->pos.y=(p_r2->pos.y-0.0013611111376020642);
 p_r2->vel.y-=0.0027222224f;
 }
 }
 { u32 k;
 base=BASE(arg0); p_r3=arg0->nodes;
 for(k=0;k<arg0->node_count;k++,p_r3++) {
 SETMAT(base); lbl_8006DAEC();
 if(p_r3->flags&1) { lbl_8006DBE4(); TRANS(&p_r3->rest,&p_r3->pos); }
 lbl_8006DC20();
 } }
{ u32 k; AccessoryNode *q; SkeletonJoint *b3;
 b3=BASE(arg0); q=arg0->nodes; limit=0.0001f;
 for(k=0;k<arg0->node_count;k++,q++) {
 SETMAT(b3); TRANS(&q->rest,&loc_8);
 dx=q->pos.x-loc_8.x; loc_14.x=dx;
 dy=q->pos.y-loc_8.y; loc_14.y=dy;
 dz=q->pos.z-loc_8.z; loc_14.z=dz;
 len = mathutil_sum_of_sq_3(dx, dy, dz);
 if(len>limit) {
 scale=lbl_8006D0B4(limit/len);
 q->pos.x=loc_8.x+loc_14.x*scale;
 q->pos.y=loc_8.y+loc_14.y*scale;
 q->pos.z=loc_8.z+loc_14.z*scale;
 q->prev=q->pos;
 }
 }
 }
 {
 static const Vec3 zero = {0.0f, 0.0f, 0.0f};
 SkeletonJoint *joints=arg0->owner->slots[ROB_BODY].skeleton->joints;
 loc_20=zero;
 lbl_8006DBAC(joints[5].mtx);
 mathutil_mtxA_translate_z(0.049f);
 TRANS(&loc_20,&loc_20);
 }
 { u32 k; AccessoryNode *q;
 base=BASE(arg0); q=arg0->nodes;
 for(k=0;k<arg0->node_count;k++,q++) {
 if(!(q->flags&1)) {
 loc_14.x=q->pos.x-loc_20.x;
 loc_14.y=q->pos.y-loc_20.y;
 loc_14.z=q->pos.z-loc_20.z;
 len_r2=mathutil_sum_of_sq_3(loc_14.x, loc_14.y, loc_14.z);
 if(len_r2<0.0025000002f) {
 scale_r2=0.05f/lbl_8006D0B4(len_r2);
 q->pos.x=loc_20.x+loc_14.x*scale_r2;
 q->pos.y=loc_20.y+loc_14.y*scale_r2;
 q->pos.z=loc_20.z+loc_14.z*scale_r2;
 }
 }
 }
 }
 group=arg0->nodes;
 for(i_r3=0;i_r3<(arg0->node_count-1)/3;i_r3++,group+=3) {
 SETMAT(base); TRANS(&group->rest,&loc_14);
 group->prev=loc_14;
 loc_14.x=group->pos.x-loc_14.x; loc_14.y=group->pos.y-loc_14.y; loc_14.z=group->pos.z-loc_14.z;
 SETMAT(base); TRANS(&group[1].rest,&group[1].pos);
 group[1].pos.x+=loc_14.x; group[1].pos.y+=loc_14.y; group[1].pos.z+=loc_14.z;
 SETMAT(base); TRANS(&group[2].rest,&group[2].pos);
 group[2].pos.x+=loc_14.x; group[2].pos.y+=loc_14.y; group[2].pos.z+=loc_14.z;
 group->prev=group->pos; group[1].prev=group[1].pos; group[2].prev=group[2].pos;
 }
 group->prev=group->pos;
 accel=-0.125f;
 p_r4=arg0->nodes;
 for(i_r4=0;i_r4<arg0->node_count;i_r4++,p_r4++) {
 p_r4->vel.x=(accel/p_r4->weight)*(p_r4->pos.x-p_r4->prev.x);
 p_r4->vel.y=(accel/p_r4->weight)*(p_r4->pos.y-p_r4->prev.y);
 p_r4->vel.z=(accel/p_r4->weight)*(p_r4->pos.z-p_r4->prev.z);
 }
 vertices=fn_80077B14(arg0->model);
 SETMAT(BASE(arg0));
 { AccessoryNode *q; s32 l; u32 k; u16 *link;
 q=arg0->nodes;
 for(k=0;k<arg0->node_count;k++,q++) {
 link=(u16 *)q;
 for(l=0;l<q->vertex_count;link++,l++) {
 fn_8006E250(&q->pos,((Vec3 *)(vertices+(link[2]<<6))));
 }
 }
 }
 }
}

#undef BASE
#undef SETMAT
#undef TRANS

void fn_1_10D2F0(Accessory *arg0) {
    u32 i, j, k, pairs, q;
    AccessoryNode *p, *e, *a, *b, *c, *last;

    if (arg0 != 0) {
    fn_1_10846C(arg0);

    {
    AccessoryNode *initial_p;
    for (i = 0, initial_p = arg0->nodes; i < arg0->node_count; i++, initial_p++) {
        if (initial_p->flags & 1) {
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
            initial_p->flags = 1;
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
    for (i = 0, p = arg0->nodes; i < arg0->node_count; i++, p++) {
        for (j = i + 1, first_e = &arg0->nodes[i] + 1; j < arg0->node_count; j++, first_e++) {
            if (p->kind > first_e->kind) {
                fn_1_128884(p, first_e, sizeof(AccessoryNode));
            }
        }
    }

    }

    for (i = 0, p = arg0->nodes; i < arg0->node_count; i++, p++) {
        for (j = i + 1, e = &arg0->nodes[i] + 1; j < arg0->node_count; j++, e++) {
            if (p->kind == e->kind && p->pos.z < e->pos.z) {
                fn_1_128884(p, e, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, p = arg0->nodes; i < arg0->node_count; i++, p++) {
        for (j = i + 1, e = &arg0->nodes[i] + 1; j < arg0->node_count; j++, e++) {
            if (p->kind == e->kind) {
                if (p->pos.z > 0.0f && e->pos.z > 0.0f) {
                        if (p->pos.y > e->pos.y) {
                            fn_1_128884(p, e, sizeof(AccessoryNode));
                        }
                } else {
                    /* Reload once for both negative-side tests, as retail does. */
                    f32 negative_zero = 0.0f;
                    if (p->pos.z < negative_zero && e->pos.z < negative_zero) {
                        if (p->pos.y < e->pos.y) {
                            fn_1_128884(p, e, sizeof(AccessoryNode));
                        }
                    }
                }
            }
        }
    }

    b = arg0->nodes;
    a = b;
    for (k = 0; k < arg0->node_count; k++) {
        if (a->kind == 1) {
            break;
        }
        a++;
    }
    for (k = 0; k < arg0->node_count; k++) {
        if (b->kind == 3) {
            break;
        }
        b++;
    }
    a->weight = b->weight;
    a->flags = b->flags;
    a->rest = b->rest;
    a->pos = b->pos;
    a->prev = b->prev;

    c = arg0->nodes;
    for (k = 0; k < arg0->node_count; k++) {
        if (c->kind == 2) {
            break;
        }
        c = c + 1;
    }
    last = &arg0->nodes[arg0->node_count - 1];
    c--;
    c->weight = last->weight;
    c->flags = last->flags;
    c->rest = last->rest;
    c->pos = last->pos;
    c->prev = last->prev;

    q = arg0->node_count >> 2;
    arg0->link_count = q * 3 + (q - 1) * 4;
    arg0->links = fn_1_4630(__OSCurrHeap, arg0->link_count * sizeof(AccessoryLink), "accessory.c", 0xDF0);

    pairs = 0;
    for (i = 0, p = arg0->nodes; i < arg0->node_count - 1; i++, p++) {
        if (p->kind == (*((p) + (1))).kind) {
            (*((arg0->links) + pairs)).a = p;
            (*((arg0->links) + pairs)).b = (p + 1);
            (*((arg0->links) + pairs)).length = fn_1_1289BC(p, (p + 1));
            pairs++;
        }
    }
    for (i = 0, p = arg0->nodes; i < arg0->node_count - q; i++, p++) {
        (*((arg0->links) + pairs)).a = p;
        (*((arg0->links) + pairs)).b = (p + q);
        (*((arg0->links) + pairs)).length = fn_1_1289BC(p, (p + q));
        pairs++;
    }
    }
}


void fn_1_10D7D4(Accessory *arg0) {
 u32 i5;
 u32 li;
 Vec3 delta;
 u32 i2;
 Vec3 dif;
 u32 vi;
 AccessoryNode *vn;
 AccessoryLink *l;
 u8 *fmodel;
 Vec3 target;
 AccessoryNode *n5;
 Vec3 random;
 SkeletonJoint *model5;
 AccessoryNode *a;
 AccessoryNode *n2;
 AccessoryNode *b;
 f32 len;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y*-n2->weight;
 n2->pos.z+=n2->vel.z;
 accessory_node_fall(&n2->pos, &n2->vel);
 }
 }rope_pin_fixed_nodes(arg0);
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x, d;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 len = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(len>0.000225f) {
 len=lbl_8006D0B4(0.000225f/len);
 n5->pos.x=target.x+dif.x*len;
 n5->pos.y=target.y+dif.y*len;
 n5->pos.z=target.z+dif.z*len;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=0.2; vn->vel.y*=0.2; vn->vel.z*=0.2;
 vn->vel.x+=0.8*(vn->pos.x-vn->prev.x);
 vn->vel.y+=0.8*(vn->pos.y-vn->prev.y);
 vn->vel.z+=0.8*(vn->pos.z-vn->prev.z);
 vn->vel.x+=0.5*random.x; vn->vel.y+=0.5*random.y; vn->vel.z+=0.5*random.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


/* How many columns of nodes a rope or cloth has: 13, or fewer for an owner of kind 2.
 * REVIEW NOTE: inferred, no retail name shows it, but six functions make this choice (fn_1_10DDE4, fn_1_10E3B4,
 * fn_1_1137E4, fn_1_1201E4, fn_1_120804 and fn_1_122348), and all six match through this one helper. In fn_1_1137E4
 * and fn_1_10DDE4 the count takes the register of a returned value, which the choice written in place does not. */
static inline u32 rope_columns(Rob *owner, s32 few) {
    return owner->lod == 2 ? few : 13;
}

void fn_1_10DDE4(Accessory *rope) {
    u32 i;
    u32 m;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *p;
    AccessoryNode *n;
    s32 last;
    u32 c;
    u32 j;
    AccessoryNode *q;
    u32 k;
    u32 rows;
    u32 cols;

    if (rope == NULL) {
        return;
    }
    cols = rope_columns(rope->owner, 7);
    fn_1_10846C(rope);

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        if (n->flags & 1) {
            n->flags = 0;
            n->weight = -1.0f;
        } else {
            n->flags = 1;
            n->weight = 0.0f;
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == 0 && b->flags != 0) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.x < b->pos.x) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = &rope->nodes[3]; i < cols; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols; j++, b++) {
            if (a->pos.z > b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    p = rope->nodes;
    for (i = 0; i < rope->node_count; i++) {
        if (p->flags != 0 && p[1].flags == 0) {
            break;
        }
        p++;
    }
    p++;

    rows = (rope->node_count - (p - rope->nodes)) / cols;
    for (j = 0; j < rows; j++) {
        for (c = 0; c < (s32)cols; c++) {
            p[c].weight = -(f32)(j + 1) / (rows + 1);
        }
        for (c = 0, n = p; c < cols; c++, n++) {
            for (m = c + 1, q = n + 1; m < cols; m++, q++) {
                if (n->pos.z > q->pos.z) {
                    fn_1_128884(n, q, sizeof(AccessoryNode));
                }
            }
        }
        p += (s32)cols;
    }

    rows = (rope->node_count - 3) / cols;
    rope->link_count = rows * (cols - 1) + (rows - 1) * cols + (cols - 1) * 2;
    rope->links = fn_1_4630(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0xF31);

    last = cols - 1;
    for (i = 0, k = 0, a = &rope->nodes[3]; i < last; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + (s32)cols + 1;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = &rope->nodes[3]; i < last; i++, a++) {
        rope->links[k].a = a + 1;
        rope->links[k].b = a + (s32)cols;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 3, a = &rope->nodes[3]; i < rope->node_count - 1; i++, a++) {
        if ((i - 2) % cols != 0) {
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = fn_1_1289BC(a, (a + 1));
            k++;
        }
    }
    for (i = 3, a = &rope->nodes[3]; i < rope->node_count - cols; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + cols;
        rope->links[k].length = fn_1_1289BC(a, (a + cols));
        k++;
    }
}


#define LINKFIX { \
 f32 inv; \
 f32 r; \
 f32 wa; \
 inv = lbl_8006D118(len, &len); \
 r = lbl_8006D0B4(l->length); \
 len = inv * (len - r); \
 psvec_scale(&delta, len, &delta); \
 wa = a->weight; \
 r = 1.0f / (wa + b->weight); \
 psvec_scale_add(&a->pos, &delta, -wa * r, &a->pos); \
 psvec_scale_add(&b->pos, &delta, b->weight * r, &b->pos); \
}

static inline f32 fn_1_10E3B4_randf(f32 scale) {
 return scale * (rand15() / 32767.0f);
}

static inline f32 fn_1_10E3B4_rand(void) {
 return rand15() / 32767.0f;
}


void fn_1_10E3B4(Accessory *arg0) {
 u32 li;
 f32 w1;
 u32 i6;
 Vec3 delta;
 u32 vi;
 f32 len;
 AccessoryLink *l;
 AccessoryNode *vn;
 s32 kmax;
 u8 *fmodel;
 AccessoryNode *a;
 Vec3 random;
 AccessoryNode *b;
 u32 i2;
 s32 wi;
 Vec3 d;
 AccessoryNode *n2;
 f32 g;
 Vec3 push;
 Rob *owner;
 f32 w2;
 AccessoryNode *wn;
 Vec3 target;
 s32 n;
 s32 k;
 AccessoryNode *n6;
 if (arg0 && arg0->model) {
  fn_80077B14(arg0->model);
  n = rope_columns(arg0->owner, 7);
  if (arg0->flags & 2) {
   arg0->flags &= ~2;
   owner = arg0->owner;
   rope_reset_nodes(arg0);
  }
  for (i2 = 0, n2 = arg0->nodes; i2 < arg0->node_count; i2++, n2++) {
   if (!(n2->flags & 1)) {
    n2->prev = n2->pos;
    n2->pos.y -= 0.5 * (g = 0.0027222224f);
    n2->vel.y -= 0.0027222224f;
    if (n2->pos.y < 0.01f) {
     n2->flags |= 4;
     psvec_scale_add(&n2->pos, &n2->vel, 0.03f, &n2->pos);
    } else {
     n2->flags &= ~4;
     psvec_add(&n2->pos, &n2->vel, &n2->pos);
    }
   }
  }
  owner = arg0->owner;
  rope_pin_fixed_nodes(arg0);
  kmax = (arg0->owner->lod == 2) ? 2 : 4;
  for (k = 0; k < kmax; k++) {
   for (li = 0, l = arg0->links; li < arg0->link_count; li++, l++) {
    a = l->a; b = l->b;
    if (a && b) {
     f32 y;
     psvec_sub(&a->pos, &b->pos, &delta);
     len = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
     if (len - 0.0001f > l->length) LINKFIX
     if (len + 0.001f < l->length && (s32)li < (n - 1) * 2) LINKFIX
     if ((y = a->pos.y) < 0.01f || b->pos.y < 0.01f) {
      if (y < 0.01f) a->pos.y = 0.01f;
      if (b->pos.y < 0.01f) b->pos.y = 0.01f;
      psvec_sub(&a->pos, &b->pos, &delta);
      len = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
      LINKFIX
     }
    }
   }
   fn_1_10E3B4_sphere(arg0, 1, 0.115f, 0.0f, 0.0f, 0.020164002f, 0.142f);
   fn_1_10E3B4_sphere(arg0, 16, 0.0f, 0.0f, 0.0f, 0.017160999f, 0.131f);
   if (arg0->owner->lod == 2) {
    fn_1_10E3B4_sphere4(arg0, 18, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
    fn_1_10E3B4_sphere4(arg0, 23, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
    fn_1_10E3B4_sphere4(arg0, 19, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
    fn_1_10E3B4_sphere4(arg0, 19, 0.2f, 0.0f, 0.0f, 0.040000003f, 0.2f);
    fn_1_10E3B4_sphere4(arg0, 24, 0.08f, 0.0f, 0.0f, 0.0225f, 0.15f);
    fn_1_10E3B4_sphere4(arg0, 24, 0.2f, 0.0f, 0.0f, 0.040000003f, 0.2f);
   } else {
    fn_1_10E3B4_sphere(arg0, 18, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
    fn_1_10E3B4_sphere(arg0, 18, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
    fn_1_10E3B4_sphere(arg0, 23, 0.027f, 0.0f, 0.0f, 0.016384002f, 0.128f);
    fn_1_10E3B4_sphere(arg0, 23, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
    fn_1_10E3B4_sphere(arg0, 19, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
    fn_1_10E3B4_sphere(arg0, 19, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
    fn_1_10E3B4_sphere(arg0, 19, 0.298f, 0.0f, 0.0f, 0.0225f, 0.15f);
    fn_1_10E3B4_sphere(arg0, 24, 0.051f, 0.0f, 0.0f, 0.014161001f, 0.119f);
    fn_1_10E3B4_sphere(arg0, 24, 0.183f, 0.0f, 0.0f, 0.013225f, 0.115f);
    fn_1_10E3B4_sphere(arg0, 24, 0.298f, 0.0f, 0.0f, 0.0225f, 0.15f);
   }
  }
  if (strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "CAR_SEL") == 0 ||
      strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "SEL_WAIT") == 0) {
   for (wi = 0, wn = arg0->nodes; wi < arg0->node_count; wi++, wn++) {
    if (wi >= 3) {
     s32 m = (wi - 3) % n;
     w2 = 0.2f + (0.8f * m) / 9.0f;
     w1 = 0.2f + (0.8f * (n - m)) / 9.0f;
    } else {
     w1 = 0.0f;
    }
    wn->vel.x *= 0.8; wn->vel.y *= 0.8; wn->vel.z *= 0.8;
    wn->vel.x += 0.2 * (wn->pos.x - wn->prev.x);
    wn->vel.y += 0.2 * (wn->pos.y - wn->prev.y);
    wn->vel.z += 0.2 * (wn->pos.z - wn->prev.z);
    wn->vel.x -= w1 * fn_1_10E3B4_randf(0.0012f);
    wn->vel.y += w1 * (fn_1_10E3B4_randf(0.0048f) - 0.001f);
    wn->vel.z += w1 * (0.0006f * lbl_8006D188((-32768.0f + (65536.0f * ((wi + lbl_801A66A0) % 39)) / 39.0f)));
    wn->vel.z += w2 * (0.0012f * fn_1_10E3B4_rand());
    wn->vel.y += w2 * (0.002f * fn_1_10E3B4_rand());
    wn->vel.x += w2 * (0.0006f * lbl_8006D188((-32768.0f + (65536.0f * ((wi + lbl_801A66A0) % 29)) / 29.0f)));
   }
  } else {
   if (lbl_801A66A0 % 60 < 20) {
    owner = arg0->owner;
    lbl_8006DBAC(owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
    lbl_8006DAEC();
    for (i6 = 0, n6 = arg0->nodes; i6 < arg0->node_count; i6++, n6++) {
     if (!(n6->flags & 4)) {
      lbl_8006DBE4();
      lbl_8006E1B0(&n6->rest, &target);
      psvec_sub(&n6->pos, &target, &push);
      lbl_8006D668(&push);
      psvec_scale_add(&n6->vel, &push, -0.001f, &n6->vel);
     }
    }
    lbl_8006DC20();
   }
   for (vi = 0, vn = arg0->nodes; vi < arg0->node_count; vi++, vn++) {
    fn_1_1286F4(&random);
    psvec_scale(&vn->vel, 0.55f, &vn->vel);
    psvec_sub(&vn->pos, &vn->prev, &d);
    psvec_scale_add(&vn->vel, &d, 0.4f, &vn->vel);
    if (vn->flags & 4) {
     psvec_scale_add(&vn->vel, &random, 0.1f, &vn->vel);
    } else {
     psvec_scale_add(&vn->vel, &random, 0.5f, &vn->vel);
    }
   }
  }
  fn_1_108128(arg0, n);
  fmodel = fn_80077B14(arg0->model);
  owner = arg0->owner;
  lbl_8006DBAC(owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
  rope_skin(arg0, fmodel);
 }
}


#undef LINKFIX


void fn_1_110008(Accessory *obj) {
    u32 i;
    u32 j;
    u32 m;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *e;
    u32 n;
    u32 rows;
    u32 k;
    u32 c;
    AccessoryNode *p;

    if (obj != NULL) {
        fn_1_10846C(obj);

        p = obj->nodes;
        for (i = 0; i < obj->node_count; i++, p++) {
            if (p->flags & 1) {
                p->flags = 0;
                p->weight = -1.0f;
            } else {
                p->flags = 1;
                p->weight = 0.0f;
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            b = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, b++) {
                if (a->flags == 0 && b->flags != 0) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            b = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = obj->nodes; i < 9; i++, a++) {
            for (j = i + 1, b = a + 1; j < 9; j++, b++) {
                if (a->pos.z > b->pos.z) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = obj->nodes;
        n = obj->node_count;
        for (i = 0; i < n; i++, a++) {
            if (a->flags != 0 && a[1].flags == 0) {
                break;
            }
        }
        a++;
        rows = (n - (a - obj->nodes)) / 9;

        for (k = 0; k < rows; k++, a += 9) {
            for (i = 0; i < 9; i++) {
                a[i].weight = -(f32)(k + 1) / (rows + 1);
            }
            b = a;
            for (i = 0; i < 9; i++, b++) {
                for (m = i + 1, e = b + 1; m < 9; m++, e++) {
                    if (b->pos.z > e->pos.z) {
                        fn_1_128884(b, e, sizeof(AccessoryNode));
                    }
                }
            }
        }

        obj->link_count = (obj->node_count / 9) * 8 + (obj->node_count / 9 - 1) * 9;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 4277);

        c = 0;
        a = obj->nodes;
        for (i = 0; i < obj->node_count - 1; i++, a++) {
            if ((i + 1) % 9 != 0) {
                obj->links[c].a = a;
                obj->links[c].b = a + 1;
                obj->links[c].length = fn_1_1289BC(a, (a + 1));
                c++;
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count - 9; i++, a++) {
            obj->links[c].a = a;
            obj->links[c].b = a + 9;
            obj->links[c].length = fn_1_1289BC(a, (a + 9));
            c++;
        }
    }
}


void fn_1_110478(Accessory *arg0) {
 u32 wi;
 u8 *fmodel;
 u32 li;
 u32 k;
 AccessoryLink *l;
 AccessoryNode *a;
 u32 vi;
 AccessoryNode *n2;
 u32 i2;
 AccessoryNode *vn;
 u32 i6;
 AccessoryNode *n6;
 SkeletonJoint *model6;
 AccessoryNode *b;
 AccessoryNode *wn;
 Rob *owner;
 Vec3 delta;
 Vec3 random;
 Vec3 push;
 Vec3 target;
 f32 len;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 owner=arg0->owner;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=(0.0013611111376020642);
 n2->vel.y-=(0.0027222224f);
 }
 }
 owner=arg0->owner;
 rope_pin_fixed_nodes(arg0);
 for(k=0;k<4;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 y;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-(0.0001f)>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 if((y=a->pos.y)<(0.0f) || b->pos.y<(0.0f)) {
 if(y<(0.0f)) a->pos.y=(1e-05f);
 if(b->pos.y<(0.0f)) b->pos.y=(1e-05f);
 len=fn_1_110478_measure(&a->pos, &b->pos, &delta);
 fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 }
 fn_1_10E3B4_sphere(arg0, 1,0.115f,0.0f,0.0f,(0.020164002f),(0.142f));
 fn_1_10E3B4_sphere(arg0, 16,0.0f,0.0f,0.0f,(0.017160999f),(0.131f));
 fn_1_10E3B4_sphere(arg0, 18,0.027f,0.0f,0.0f,(0.016384002f),(0.128f));
 fn_1_10E3B4_sphere(arg0, 18,0.141f,0.0f,0.0f,(0.0169f),(0.13f));
 fn_1_10E3B4_sphere(arg0, 23,0.027f,0.0f,0.0f,(0.016384002f),(0.128f));
 fn_1_10E3B4_sphere(arg0, 23,0.141f,0.0f,0.0f,(0.0169f),(0.13f));
 }
 if(strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]),"SEL_DEC")!=0 && strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]),"WIN_1ST")!=0) {
 for(wi=0,wn=arg0->nodes;wi<arg0->node_count;wi++,wn++) {
 f32 w1,w2;
 u32 m;
 m=wi%9;
 w2=(0.2f)+((0.8f)*m)/(9.0f);
 w1=(0.2f)+((0.8f)*(9-m))/(9.0f);
 wn->vel.x*=(0.8); wn->vel.y*=(0.8); wn->vel.z*=(0.8);
 wn->vel.x+=(0.2)*(wn->pos.x-wn->prev.x);
 wn->vel.y+=(0.2)*(wn->pos.y-wn->prev.y);
 wn->vel.z+=(0.2)*(wn->pos.z-wn->prev.z);
 wn->vel.x-=w1*fn_1_10E3B4_randf(0.0012f);
 wn->vel.y+=w1*fn_1_10E3B4_randf(0.0028f);
 wn->vel.z+=w1*((0.0006f)*lbl_8006D188(((-32768.0f)+((65536.0f)*((wi+lbl_801A66A0)%39))/(39.0f))));
 wn->vel.z+=w2*fn_1_10E3B4_randf(0.0012f);
 wn->vel.y+=w2*fn_1_10E3B4_randf(0.0023f);
 wn->vel.x+=w2*((0.0006f)*lbl_8006D188(((-32768.0f)+((65536.0f)*((wi+lbl_801A66A0)%29))/(29.0f))));
 }
 } else {
 if(lbl_801A66A0%60<20) {
 owner=arg0->owner;
 model6=&owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target);
 push.x=n6->pos.x-target.x;
 push.y=n6->pos.y-target.y;
 push.z=n6->pos.z-target.z;
 lbl_8006D668(&push);
 n6->vel.x-=(0.001f)*push.x;
 n6->vel.y-=(0.001f)*push.y;
 n6->vel.z-=(0.001f)*push.z;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=(0.8); vn->vel.y*=(0.8); vn->vel.z*=(0.8);
 vn->vel.x+=(0.2)*(vn->pos.x-vn->prev.x);
 vn->vel.y+=(0.2)*(vn->pos.y-vn->prev.y);
 vn->vel.z+=(0.2)*(vn->pos.z-vn->prev.z);
 vn->vel.x+=(0.5)*random.x; vn->vel.y+=(0.5)*random.y; vn->vel.z+=(0.5)*random.z;
 }
 }
 fn_1_108128(arg0,9);
 fmodel=fn_80077B14(arg0->model);
 owner=arg0->owner;
 lbl_8006DBAC(owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


void fn_1_111510(Accessory *obj) {
    u32 i;
    u32 j;
    u32 m;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *e;
    u32 n;
    u32 rows;
    u32 k;
    u32 c;
    AccessoryNode *p;

    if (obj != NULL) {
        fn_1_10846C(obj);

        p = obj->nodes;
        for (i = 0; i < obj->node_count; i++, p++) {
            if (p->flags & 1) {
                p->flags = 0;
                p->weight = -1.0f;
            } else {
                p->flags = 1;
                p->weight = 0.0f;
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            b = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, b++) {
                if (a->flags == 0 && b->flags != 0) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            b = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = obj->nodes; i < 9; i++, a++) {
            for (j = i + 1, b = a + 1; j < 9; j++, b++) {
                if (a->pos.z > b->pos.z) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = obj->nodes;
        n = obj->node_count;
        for (i = 0; i < n; i++, a++) {
            if (a->flags != 0 && a[1].flags == 0) {
                break;
            }
        }
        a++;
        rows = (n - (a - obj->nodes)) / 9;

        for (k = 0; k < rows; k++, a += 9) {
            for (i = 0; i < 9; i++) {
                a[i].weight = -(f32)(k + 1) / (rows + 1);
            }
            b = a;
            for (i = 0; i < 9; i++, b++) {
                for (m = i + 1, e = b + 1; m < 9; m++, e++) {
                    if (b->pos.z > e->pos.z) {
                        fn_1_128884(b, e, sizeof(AccessoryNode));
                    }
                }
            }
        }

        obj->link_count = (obj->node_count / 9) * 8 + (obj->node_count / 9 - 1) * 9;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 4596);

        c = 0;
        a = obj->nodes;
        for (i = 0; i < obj->node_count - 1; i++, a++) {
            if ((i + 1) % 9 != 0) {
                obj->links[c].a = a;
                obj->links[c].b = a + 1;
                obj->links[c].length = fn_1_1289BC(a, (a + 1));
                c++;
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count - 9; i++, a++) {
            obj->links[c].a = a;
            obj->links[c].b = a + 9;
            obj->links[c].length = fn_1_1289BC(a, (a + 9));
            c++;
        }
    }
}


void fn_1_111980(Accessory *arg0) {
 u32 wi;
 u8 *fmodel;
 u32 li;
 u32 k;
 AccessoryLink *l;
 AccessoryNode *a;
 u32 vi;
 AccessoryNode *n2;
 u32 i2;
 AccessoryNode *vn;
 u32 i6;
 AccessoryNode *n6;
 SkeletonJoint *model6;
 AccessoryNode *b;
 AccessoryNode *wn;
 Rob *owner;
 Vec3 delta;
 Vec3 random;
 Vec3 push;
 Vec3 target;
 f32 len;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 owner=arg0->owner;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=(0.0013611111376020642);
 n2->vel.y-=(0.0027222224f);
 }
 }
 owner=arg0->owner;
 rope_pin_fixed_nodes(arg0);
 for(k=0;k<4;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 y;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-(0.0001f)>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 if((y=a->pos.y)<(0.0f) || b->pos.y<(0.0f)) {
 if(y<(0.0f)) a->pos.y=(1e-05f);
 if(b->pos.y<(0.0f)) b->pos.y=(1e-05f);
 len=fn_1_110478_measure(&a->pos, &b->pos, &delta);
 fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 }
 fn_1_10E3B4_sphere(arg0, 1,0.115f,0.0f,0.0f,(0.020164002f),(0.142f));
 fn_1_10E3B4_sphere(arg0, 16,0.0f,0.0f,0.0f,(0.017160999f),(0.131f));
 fn_1_10E3B4_sphere(arg0, 18,0.027f,0.0f,0.0f,(0.021904001f),(0.148f));
 fn_1_10E3B4_sphere(arg0, 18,0.141f,0.0f,0.0f,(0.028900001f),(0.17f));
 fn_1_10E3B4_sphere(arg0, 23,0.027f,0.0f,0.0f,(0.021904001f),(0.148f));
 fn_1_10E3B4_sphere(arg0, 23,0.141f,0.0f,0.0f,(0.028900001f),(0.17f));
 fn_1_10E3B4_sphere(arg0, 19,0.051f,0.0f,0.0f,(0.014161001f),(0.119f));
 fn_1_10E3B4_sphere(arg0, 19,0.183f,0.0f,0.0f,(0.013225f),(0.115f));
 fn_1_10E3B4_sphere(arg0, 19,0.298f,0.0f,0.0f,(0.010000001f),(0.1f));
 fn_1_10E3B4_sphere(arg0, 24,0.051f,0.0f,0.0f,(0.014161001f),(0.119f));
 fn_1_10E3B4_sphere(arg0, 24,0.183f,0.0f,0.0f,(0.013225f),(0.115f));
 fn_1_10E3B4_sphere(arg0, 24,0.298f,0.0f,0.0f,(0.010000001f),(0.1f));
 }
 if(strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]),"CAR_SEL")==0 || strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]),"SEL_WAIT_01")==0 || strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]),"SEL_WAIT")==0) {
 for(wi=0,wn=arg0->nodes;wi<arg0->node_count;wi++,wn++) {
 f32 w1,w2;
 u32 m;
 m=wi%9;
 w2=(0.2f)+((0.8f)*m)/(9.0f);
 w1=(0.2f)+((0.8f)*(9-m))/(9.0f);
 wn->vel.x*=(0.8); wn->vel.y*=(0.8); wn->vel.z*=(0.8);
 wn->vel.x+=(0.2)*(wn->pos.x-wn->prev.x);
 wn->vel.y+=(0.2)*(wn->pos.y-wn->prev.y);
 wn->vel.z+=(0.2)*(wn->pos.z-wn->prev.z);
 wn->vel.x-=w1*fn_1_10E3B4_randf(0.0012f);
 wn->vel.y+=w1*fn_1_10E3B4_randf(0.0028f);
 wn->vel.z+=w1*((0.0006f)*lbl_8006D188(((-32768.0f)+((65536.0f)*((wi+lbl_801A66A0)%39))/(39.0f))));
 wn->vel.z+=w2*fn_1_10E3B4_randf(0.0012f);
 wn->vel.y+=w2*fn_1_10E3B4_randf(0.0023f);
 wn->vel.x+=w2*((0.0006f)*lbl_8006D188(((-32768.0f)+((65536.0f)*((wi+lbl_801A66A0)%29))/(29.0f))));
 }
 } else {
 if(lbl_801A66A0%90<20) {
 owner=arg0->owner;
 model6=&owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target);
 push.x=n6->pos.x-target.x;
 push.y=n6->pos.y-target.y;
 push.z=n6->pos.z-target.z;
 lbl_8006D668(&push);
 n6->vel.x-=(0.001f)*push.x;
 n6->vel.y-=(0.001f)*push.y;
 n6->vel.z-=(0.001f)*push.z;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=(0.8); vn->vel.y*=(0.8); vn->vel.z*=(0.8);
 vn->vel.x+=(0.2)*(vn->pos.x-vn->prev.x);
 vn->vel.y+=(0.2)*(vn->pos.y-vn->prev.y);
 vn->vel.z+=(0.2)*(vn->pos.z-vn->prev.z);
 vn->vel.x+=(0.5)*random.x; vn->vel.y+=(0.5)*random.y; vn->vel.z+=(0.5)*random.z;
 }
 }
 fn_1_108128(arg0,9);
 fmodel=fn_80077B14(arg0->model);
 owner=arg0->owner;
 lbl_8006DBAC(owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


#define lbl_1_bss_3C00 ((u8 *)&lbl_1_bss_3C00)


/* rel/main_rel/globals.h: inlined above */

/* rel/main_rel/accessory.h: inlined above */

/* rel/main_rel/cloth.h: inlined above */

void fn_1_112F40(Accessory *obj) {
    u32 i;
    u32 j;
    u32 n;
    u32 count;
    AccessoryNode *a;
    AccessoryNode *b;
    AccessoryNode *p;
    AccessoryNode *next;

    if (obj == NULL) {
        return;
    }
    fn_1_10846C(obj);

    for (i = 0, a = obj->nodes; i < obj->node_count; i++, a++) {
        if (a->flags & 1) {
            a->weight = -1.0f;
            a->flags = 0;
        } else {
            a->weight = 0.0f;
            a->flags = 1;
        }
    }

    for (i = 0, a = obj->nodes; i < obj->node_count; i++, a++) {
        for (j = i + 1, b = obj->nodes + i + 1; j < obj->node_count; j++, b++) {
            if ((a->flags & 1) && !(b->flags & 1)) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = obj->nodes; i < obj->node_count; i++, a++) {
        for (j = i + 1, b = obj->nodes + i + 1; j < obj->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.z > b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = obj->nodes; i < obj->node_count; i++, a++) {
        for (j = i + 1, b = obj->nodes + i + 1; j < obj->node_count; j++, b++) {
            if (a->flags == b->flags) {
                if (a->pos.y < b->pos.y && a->pos.z > 0.0f && b->pos.z > 0.0f) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                } else if (a->pos.y > b->pos.y && a->pos.z < 0.0f && b->pos.z < 0.0f) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }
    }

    n = obj->node_count / 2;
    obj->link_count = (((n - 1)) << 1) + n;
    obj->links = fn_1_4630(__OSCurrHeap, (u32)(obj->link_count * sizeof(AccessoryLink)), "accessory.c", (s32)0x1330);

    count = 0;
    for (i = 0, a = obj->nodes; i < obj->node_count - 1; i++, a++) {
        if (a->flags == a[1].flags) {
            obj->links[count].a = a;
            obj->links[count].b = a + 1;
            obj->links[count].length = fn_1_1289BC(a, (a + 1));
            count++;
        }
    }

    a = obj->nodes;
    for (i = 0, p = a; i < obj->node_count; i++, p++) {
        if (p->flags != p[1].flags) {
            next = p + 1;
            break;
        }
    }

    for (i = 0; i < obj->node_count; i++, a++, next++) {
        obj->links[count].a = a;
        obj->links[count].b = next;
        obj->links[count].length = fn_1_1289BC(a, next);
        count++;
        if (a->flags != a[1].flags) {
            return;
        }
    }
}
#undef lbl_1_bss_3C00

void fn_1_1132E4(Accessory *arg0) {
 u32 li;
 f32 len;
 Vec3 delta;
 u32 i5;
 AccessoryLink *l;
 AccessoryNode *n5;
 u32 vi;
 AccessoryNode *a;
 SkeletonJoint *model5;
 u32 i2;
 AccessoryNode *n2;
 AccessoryNode *vn;
 Vec3 dif;
 Vec3 target;
 u8 *fmodel;
 AccessoryNode *b;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.y+=n2->vel.y-0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x, d;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 len = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(len>0.0004f) {
 len=lbl_8006D0B4(0.0004f/len);
 n5->pos.x=target.x+dif.x*len;
 n5->pos.y=target.y+dif.y*len;
 n5->pos.z=target.z+dif.z*len;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=vn->pos.x-vn->prev.x;
 vn->vel.y=vn->pos.y-vn->prev.y;
 vn->vel.z=vn->pos.z-vn->prev.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


void fn_1_1137E4(Accessory *rope) {
    u32 i;
    u32 c;
    AccessoryNode *a;
    AccessoryNode *n;
    u32 m;
    u32 j;
    AccessoryNode *b;
    u32 k;
    u32 rows;
    s32 cols;

    if (rope == NULL) {
        return;
    }
    cols = rope_columns(rope->owner, 9);
    fn_1_10846C(rope);

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        if (a->flags & 1) {
            a->flags = 0;
            a->weight = -1.0f;
        } else {
            a->flags = 1;
            a->weight = 0.0f;
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (m = i + 1, b = &rope->nodes[i] + 1; m < rope->node_count; m++, b++) {
            if (a->pos.x < b->pos.x) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    rows = rope->node_count / cols;
    for (i = 0, a = rope->nodes; i < rows; i++, a += cols) {
        for (m = 0, b = a; m < cols; m++, b++) {
            for (c = m + 1, n = b + 1; c < cols; c++, n++) {
                if (b->pos.z > n->pos.z) {
                    fn_1_128884(b, n, sizeof(AccessoryNode));
                }
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rows; i++, a += cols) {
        for (m = 0, b = a; m < cols; m++, b++) {
            for (c = m + 1, n = b + 1; c < cols; c++, n++) {
                if (b->pos.z > 0.0f && n->pos.z > 0.0f && b->pos.y < n->pos.y) {
                    fn_1_128884(b, n, sizeof(AccessoryNode));
                } else if (b->pos.z <= 0.0f && n->pos.z <= 0.0f && b->pos.y > n->pos.y) {
                    fn_1_128884(b, n, sizeof(AccessoryNode));
                }
            }
        }
    }

    rows = rope->node_count / cols;
    for (i = 0, a = rope->nodes; i < rows; i++, a += cols) {
        for (m = 0, b = a; m < cols; m++, b++) {
            if (b->flags & 1) {
                b->weight = 0.0f;
            } else {
                b->weight = (i + 1) / (f32)rows;
                b->weight *= -(1.0 - 0.8 * lbl_8006D188(32768.0f * m / 12.0f));
            }
        }
    }

    rows = rope->node_count / cols;
    rope->link_count = rows * (cols - 1) + (rows - 1) * cols;
    rope->links = fn_1_4630(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x143E);

    for (i = 0, k = 0, a = rope->nodes; i < rope->node_count - 1; i++, a++) {
        if ((i + 1) % cols != 0) {
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = fn_1_1289BC(a, (a + 1));
            k++;
        }
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - cols; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + (u32)cols;
        rope->links[k].length = fn_1_1289BC(a, (a + (u32)cols));
        k++;
    }
}

void fn_1_113C58(Accessory *arg0) {
    Vec3 delta;
    Vec3 noise;
    f32 distance;
    u32 k;
    AccessoryNode *points;
    SkeletonJoint *matrix;
    AccessoryLink **sorted;
    f32 *weights;
    Accessory *obj = arg0;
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
    fn_80077B14(obj->model);
    if (obj->flags & 2) {
        obj->flags &= ~2;
        rope_reset_nodes(obj);
    }
    integrationPoint = obj->nodes;
    for (i = 0; i < obj->node_count; i++, integrationPoint++) {
        AccessoryNode *p = integrationPoint;
        if (!(p->flags & 1)) {
             p->prev = p->pos;
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->pos.y -= 0.0013611111376020642;
            p->vel.y -= 0.0027222223579883575f;
        }
    }
    matrix = &obj->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[obj->part]];
    points = obj->nodes;
    for (i = 0; i < obj->node_count; i++, points++) {
        lbl_8006DBAC(matrix->mtx);
        lbl_8006DAEC();
        if (points->flags & 1) {
            lbl_8006DBE4();
            lbl_8006E1B0(&points->rest, &points->pos);
        }
        lbl_8006DC20();
    }
    sorted = fn_1_4630(__OSCurrHeap, obj->link_count * 4, "accessory.c", 0x147C);
    weights = fn_1_4630(__OSCurrHeap, obj->link_count * 4, "accessory.c", 0x147D);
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
                f32 tmp = weights[i];
                AccessoryLink *tmpLink;
                weights[i] = weights[j];
                weights[j] = tmp;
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
                    f32 reciprocal = lbl_8006D118(distance, &distance);
                    f32 f1 = lbl_8006D0B4(link->length);
                    f32 massB, massA;
                    f32 factor, wa, wb;
                    distance = reciprocal * (distance - f1);
                    psvec_scale(&delta, distance, &delta);
                    massA = a->weight;
                    massB = b->weight;
                    factor = 1.0f / (massA + massB);
                    wa = -(massA * factor);
                    wb = massB * factor;
                    psvec_scale_add(&a->pos, &delta, wa, &a->pos);
                    psvec_scale_add(&b->pos, &delta, wb, &b->pos);
                }
            }
        }
        if (obj->owner->lod == 2 || obj->owner->lod == 3) {
            fn_1_108A90(obj, 1, 0.12f, 0.115f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x10, 0.12f, 0.0f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x12, 0.07f, -0.037f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x12, 0.09f, 0.077f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x12, 0.112f, 0.18f, -0.013f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.07f, -0.037f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.09f, 0.077f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.112f, 0.18f, -0.013f, 0.0f);
            fn_1_108A90(obj, 0x13, 0.069f, 0.051f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x13, 0.065f, 0.183f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x18, 0.069f, 0.051f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x18, 0.065f, 0.183f, 0.0f, 0.0f);
        } else {
            fn_1_108A90(obj, 1, 0.1f, 0.115f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x10, 0.1f, 0.0f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x10, 0.1f, 0.049f, -0.002f, 0.021f);
            fn_1_108A90(obj, 0x10, 0.1f, 0.049f, -0.002f, -0.021f);
            fn_1_108A90(obj, 0x12, 0.06f, -0.037f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x12, 0.07f, 0.027f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x12, 0.075f, 0.077f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x12, 0.085f, 0.119f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x12, 0.092f, 0.18f, -0.013f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.06f, -0.037f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.07f, 0.027f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.075f, 0.077f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.085f, 0.119f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x17, 0.092f, 0.18f, -0.013f, 0.0f);
            fn_1_108A90(obj, 0x13, 0.059f, 0.051f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x13, 0.059f, 0.115f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x13, 0.055f, 0.183f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x18, 0.059f, 0.051f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x18, 0.059f, 0.115f, 0.0f, 0.0f);
            fn_1_108A90(obj, 0x18, 0.055f, 0.183f, 0.0f, 0.0f);
        }
    }
    if (sorted) fn_1_46B4(__OSCurrHeap, sorted, "accessory.c", 0x14F8);
    if (weights) fn_1_46B4(__OSCurrHeap, weights, "accessory.c", 0x14F9);
    finalPoint = obj->nodes;
    {
    f64 damping = 0.8;
    f64 response = 0.2;
    f64 noiseScale = 0.5;
    for (k = 0; k < obj->node_count; k++, finalPoint++) {
        AccessoryNode *p = finalPoint;
        f64 tmp;
        fn_1_1286F4(&noise);
        p->vel.x *= damping;
        p->vel.y *= damping;
        p->vel.z *= damping;
        p->vel.x += response * (p->pos.x - p->prev.x);
        p->vel.y += response * (p->pos.y - p->prev.y);
        p->vel.z += response * (p->pos.z - p->prev.z);
        p->vel.x += noiseScale * noise.x;
        p->vel.y += noiseScale * noise.y;
        p->vel.z += noiseScale * noise.z;
    }
    }
    fn_1_109114(obj);
    }
    }
}
void fn_1_1145C8(Accessory *obj) {
    u32 i;
    u32 l;
    AccessoryNode *row;
    u32 k;
    u32 a;
    AccessoryNode *e;
    AccessoryNode *p;
    AccessoryNode *g;
    u32 b;
    AccessoryNode *f;
    u32 j;
    AccessoryNode *q;
    u32 rows;
    f32 value;

    if (obj != NULL) {
        fn_1_10846C(obj);
        for (i = 0, e = obj->nodes; i < obj->node_count; i++, e++) {
            if (e->flags & 1) {
                e->flags = 0;
                e->weight = -1.0f;
            } else {
                e->flags = 1;
                e->weight = 0.0f;
            }
        }

        for (i = 0, e = obj->nodes; i < obj->node_count; i++, e++) {
            if (obj->owner->character == 4 || obj->owner->character == 35) {
                for (j = i + 1, f = &obj->nodes[i] + 1; j < obj->node_count; j++, f++) {
                    if (e->pos.x > f->pos.x) {
                        fn_1_128884(e, f, sizeof(AccessoryNode));
                    }
                }
            } else {
                for (l = i + 1, g = &obj->nodes[i] + 1; l < obj->node_count; l++, g++) {
                    if (e->pos.x < g->pos.x) {
                        fn_1_128884(e, g, sizeof(AccessoryNode));
                    }
                }
            }
        }

        rows = obj->node_count / 5;
        for (i = 0, row = obj->nodes; i < rows; i++, row += 5) {
            value = -(f32)i / (rows - 1);
            row[0].weight = value;
            row[1].weight = value;
            row[2].weight = value;
            row[3].weight = value;
            row[4].weight = value;
            for (a = 0, p = row; a < 5; a++, p++) {
                for (b = a + 1, q = p + 1; b < 5; b++, q++) {
                    if (p->pos.z > q->pos.z) {
                        fn_1_128884(p, q, sizeof(AccessoryNode));
                    }
                }
            }
        }

        obj->link_count = (obj->node_count / 5) * 4 + (obj->node_count / 5 - 1) * 5;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x1563);

        k = 0;
        for (i = 0, e = obj->nodes; i < obj->node_count - 1; i++, e++) {
            if ((i + 1) % 5 != 0) {
                obj->links[k].a = e;
                obj->links[k].b = e + 1;
                obj->links[k].length = fn_1_1289BC(e, (e + 1));
                k++;
            }
        }

        for (i = 0, e = obj->nodes; i < obj->node_count - 5; i++, e++) {
            obj->links[k].a = e;
            obj->links[k].b = e + 5;
            obj->links[k].length = fn_1_1289BC(e, (e + 5));
            k++;
        }
    }
}
void fn_1_11492C(Accessory *arg0) {
 SkeletonJoint *model5;
 SkeletonJoint *model4;
 AccessoryNode *a;
 Vec3 delta;
 Vec3 random;
 Vec3 target1;
 Vec3 target2;
 f32 len;
 f32 dy, dx, dz;
 AccessoryNode *n2;
 u32 i2;
 AccessoryNode *n3;
 SkeletonJoint *model3;
 u32 i3;
 AccessoryLink *l;
 s32 kind;
 u32 i4;
 u32 i5;
 AccessoryNode *n5;
 AccessoryNode *n4;
 u32 li;
 AccessoryNode *b;
 u32 i6;
 AccessoryNode *n6;
 u32 k;
 s32 kind6;
 if (arg0 && arg0->model) {
  fn_80077B14(arg0->model);
  if (arg0->flags & 2) {
   arg0->flags &= ~2;
   rope_reset_nodes(arg0);
  }
  for (i2 = 0, n2 = arg0->nodes; i2 < arg0->node_count; i2++, n2++) {
   if (!(n2->flags & 1)) {
    n2->prev = n2->pos;
    n2->pos.x += n2->vel.x;
    n2->pos.y += n2->vel.y;
    n2->pos.z += n2->vel.z;
    n2->pos.y -= 0.5 * (9.8f / 60.0 / 60.0);
    n2->vel.y -= 9.8f / 60.0f / 60.0f;
   }
  }
  model3 = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
  for (i3 = 0, n3 = arg0->nodes; i3 < arg0->node_count; i3++, n3++) {
   lbl_8006DBAC(model3->mtx);
   lbl_8006DAEC();
   if (n3->flags & 1) {
    lbl_8006DBE4();
    lbl_8006E1B0(&n3->rest, &n3->pos);
   }
   lbl_8006DC20();
  }
  for (k = 0; k < 4; k++) {
   for (li = 0, l = arg0->links; li < arg0->link_count; li++, l++) {
    a = l->a;
    b = l->b;
    if (a && b) {
     len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
     if (len - 0.0001f > l->length) {
      f32 inv;
      f32 r;
      f32 wa;
      f32 wb;
      f32 ra;
      f32 rb;
      inv = lbl_8006D118(len, &len);
      r = lbl_8006D0B4(l->length);
      len = inv * (len - r);
      delta.x *= len;
      delta.y *= len;
      delta.z *= len;
      wa = a->weight;
      wb = b->weight;
      r = 1.0f / (wa + wb);
      ra = wa * r;
      rb = wb * r;
      a->pos.x -= delta.x * ra;
      a->pos.y -= delta.y * ra;
      a->pos.z -= delta.z * ra;
      b->pos.x += delta.x * rb;
      b->pos.y += delta.y * rb;
      b->pos.z += delta.z * rb;
     }
    }
   }
   kind = arg0->owner->character;
   if (kind == 2) {
    fn_1_108A90(arg0, 1, 0.09f, 0.115f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 1, 0.074f, 0.117f, 0.0f, -0.048f);
    fn_1_108A90(arg0, 1, 0.074f, 0.117f, 0.0f, 0.048f);
    fn_1_108A90(arg0, 13, 0.032f, 0.066f, -0.02f, 0.0f);
    fn_1_108A90(arg0, 13, 0.032f, 0.099f, -0.02f, 0.0f);
    fn_1_108A90(arg0, 13, 0.032f, 0.133f, -0.02f, 0.0f);
    fn_1_108A90(arg0, 8, 0.032f, 0.066f, -0.05f, 0.0f);
    fn_1_108A90(arg0, 8, 0.032f, 0.099f, -0.05f, 0.0f);
    fn_1_108A90(arg0, 8, 0.032f, 0.133f, -0.05f, 0.0f);
   } else if (kind == 36) {
    fn_1_108A90(arg0, 1, 0.071f, 0.095f, -0.009f, 0.006f);
    fn_1_108A90(arg0, 12, 0.045f, 0.0f, 0.0f, 0.0f);
   } else if (kind == 33 || kind == 42 || kind == 43) {
    fn_1_108A90(arg0, 1, 0.1f, 0.044f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 1, 0.072f, 0.097f, -0.015f, 0.114f);
   } else if (kind == 41) {
    fn_1_108A90(arg0, 1, 0.311f, 0.039f, -0.221f, 0.0f);
   } else if (kind == 21) {
    fn_1_108A90(arg0, 1, 0.538f, 0.081f, -0.47f, 0.0f);
   } else if (kind == 24) {
    fn_1_108A90(arg0, 1, 0.084f, 0.105f, -0.02f, 0.031f);
    fn_1_108A90(arg0, 1, 0.084f, 0.106f, -0.02f, -0.031f);
    fn_1_108A90(arg0, 12, 0.1f, 0.0f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 7, 0.1f, 0.0f, 0.0f, 0.0f);
   } else if (kind == 4) {
    model4 = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
    for (i4 = 0, n4 = arg0->nodes; i4 < 10; i4++, n4++) {
     if (!(n4->flags & 1)) {
      f32 dx, dy, dz;
      lbl_8006DBAC(model4->mtx);
      lbl_8006E1B0(&n4->rest, &target1);
      dx = 0.76 * (target1.x - n4->pos.x);
      dy = 0.76 * (target1.y - n4->pos.y);
      dz = 0.76 * (target1.z - n4->pos.z);
      n4->pos.x += dx;
      n4->pos.y += dy;
      n4->pos.z += dz;
     }
    }
    fn_1_108A90(arg0, 16, 0.141f, 0.047f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 18, 0.108f, 0.0f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 18, 0.106f, 0.051f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 18, 0.105f, 0.086f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 23, 0.108f, 0.0f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 23, 0.106f, 0.051f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 23, 0.105f, 0.086f, 0.0f, 0.0f);
   } else if (kind == 35) {
    model5 = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
    for (i5 = 0, n5 = arg0->nodes; i5 < 10; i5++, n5++) {
     if (!(n5->flags & 1)) {
      f32 dx, dy, dz;
      lbl_8006DBAC(model5->mtx);
      lbl_8006E1B0(&n5->rest, &target2);
      dx = 0.76 * (target2.x - n5->pos.x);
      dy = 0.76 * (target2.y - n5->pos.y);
      dz = 0.76 * (target2.z - n5->pos.z);
      n5->pos.x += dx;
      n5->pos.y += dy;
      n5->pos.z += dz;
     }
    }
    fn_1_108A90(arg0, 16, 0.068f, 0.049f, 0.003f, 0.0f);
    fn_1_108A90(arg0, 18, 0.066f, 0.0f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 18, 0.06f, 0.07f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 23, 0.066f, 0.0f, 0.0f, 0.0f);
    fn_1_108A90(arg0, 23, 0.06f, 0.07f, 0.0f, 0.0f);
   }
  }
  for (i6 = 0, n6 = arg0->nodes; i6 < arg0->node_count; i6++, n6++) {
   fn_1_1286F4(&random);
   n6->vel.x *= 0.8;
   n6->vel.y *= 0.8;
   n6->vel.z *= 0.8;
   n6->vel.x += 0.2 * (n6->pos.x - n6->prev.x);
   n6->vel.y += 0.2 * (n6->pos.y - n6->prev.y);
   n6->vel.z += 0.2 * (n6->pos.z - n6->prev.z);
   kind6 = arg0->owner->character;
   if (kind6 == 4 || kind6 == 35) {
    n6->vel.x += PPC_FABS(random.x) * fn_1_10E3B4_rand();
    n6->vel.y += fn_1_10E3B4_randf(0.0035f);
    n6->vel.z += PPC_FABS(random.z) * fn_1_10E3B4_rand();
   } else if (kind6 == 21 || kind6 == 33 || kind6 == 41 || kind6 == 42 || kind6 == 43 || kind6 == 36) {
    n6->vel.x += fn_1_10E3B4_randf(0.001f);
    n6->vel.y += fn_1_10E3B4_randf(0.0041f);
    n6->vel.z += 0.0f * fn_1_10E3B4_rand();
   } else {
    n6->vel.x += 0.5 * random.x;
    n6->vel.y += 0.5 * random.y;
    n6->vel.z += 0.5 * random.z;
   }
  }
  fn_1_109114(arg0);
 }
}

void fn_1_1154D0(Accessory *obj) {
    f32 inactive_value;
    f32 active_value;
    u32 i;
    AccessoryNode *entry;

    if (obj != 0) {
        fn_1_10846C(obj);
        active_value = -1.0f;
        inactive_value = 0.0f;
        entry = obj->nodes;
        for (i = 0; i < obj->node_count; i++, entry++) {
            if ((entry->flags & 1) != 0) {
                entry->flags = 0;
                entry->weight = active_value;
            } else {
                entry->flags = 1;
                entry->weight = inactive_value;
                entry->vel.x = inactive_value;
                entry->vel.z = inactive_value;
            }
        }
    }
}

static inline void integrate(AccessoryNode *p) {
p->prev=p->pos;
p->pos.x+=p->vel.x;
p->pos.y+=p->vel.y;
p->pos.z+=p->vel.z;
p->pos.y-=0.0004083333412806193;
p->vel.y-=0.0008166666825612386;
}

static inline void divide(Vec3 *v,u32 n) { v->x/=n; v->y/=n; v->z/=n; }

void fn_1_115560(Accessory *arg0) {
u8 *vertices;
AccessoryNode *anchor;
u32 i,j,n;
AccessoryNode *p;
SkeletonJoint *bone;
f32 matrix[12];
Vec3 random;
f64 accel, gravity, spring, damping, noise;
f32 cx,cy,cz,ox,oy,oz,ax,ay,az;
if (arg0 && arg0->model) {
vertices=fn_80077B14(arg0->model);
for(i=0,p=arg0->nodes;i<arg0->node_count;i++,p++) {
if (!(p->flags&1)) {
integrate(p);
}}
bone=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
for(i=0,p=arg0->nodes;i<arg0->node_count;i++,p++) {
if(p->flags&1) {
lbl_8006DBAC(bone->mtx);
lbl_8006E1B0(&p->rest,&p->pos);
anchor=p;
}}
{
Vec3 current;
Vec3 original={0.0f,0.0f,0.0f};
f32 quat[4];
Vec3 tmp;
current=original;
n=0;
lbl_8006DBAC(((arg0)->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[(arg0)->part]].mtx) );
for(i=0,p=arg0->nodes;i<arg0->node_count;i++,p++) {
if(!(p->flags&1)) {
current.x+=p->pos.x; current.y+=p->pos.y; current.z+=p->pos.z;
n++;
lbl_8006E1B0(&p->rest,&tmp);
original.x+=tmp.x; original.y+=tmp.y; original.z+=tmp.z;
}}
divide(&current,n);
current.x-=anchor->pos.x; current.y-=anchor->pos.y; current.z-=anchor->pos.z;
divide(&original,n);
original.x-=anchor->pos.x; original.y-=anchor->pos.y; original.z-=anchor->pos.z;
lbl_8006D668(&current);
lbl_8006D668(&original);
fn_8006E978(quat,&original,&current);
mathutil_mtxA_from_quat(quat);
lbl_8006DB74(matrix);
lbl_8006DBAC(((arg0)->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[(arg0)->part]].mtx) );
for(i=0,p=arg0->nodes;i<arg0->node_count;i++,p++)
if(!(p->flags&1)) lbl_8006E1B0(&p->rest,&p->pos);
lbl_8006D758();
lbl_8006E0A4(&anchor->pos);
lbl_8006DFC4(matrix);
lbl_8006E0B4(-anchor->pos.x,-anchor->pos.y,-anchor->pos.z);
for(i=0,p=arg0->nodes;i<arg0->node_count;i++,p++)
if(!(p->flags&1)) lbl_8006E1B0(&p->pos,&p->pos);
damping=0.8; spring=0.2; noise=0.5;
for(i=0,p=arg0->nodes;i<arg0->node_count;i++,p++) {
fn_1_1286F4(&random);
p->vel.x*=damping; p->vel.y*=damping; p->vel.z*=damping;
p->vel.x+=spring*(p->pos.x-p->prev.x);
p->vel.y+=spring*(p->pos.y-p->prev.y);
p->vel.z+=spring*(p->pos.z-p->prev.z);
p->vel.x+=noise*random.x;
p->vel.y+=noise*random.y;
p->vel.z+=noise*random.z;
}
lbl_8006DBAC(((arg0)->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[(arg0)->part]].mtx) );
for(i=0,p=arg0->nodes;i<arg0->node_count;i++,p++)
for(j=0;j<p->vertex_count;j++) fn_8006E250(&p->pos,vertices+(p->vertices[j]<<6));
}
}
}

void fn_1_115B58(Accessory *obj) {
    f32 inactive_value;
    f32 active_value;
    u32 i;
    AccessoryNode *entry;

    if (obj != 0) {
        fn_1_10846C(obj);
        active_value = -1.0f;
        inactive_value = 0.0f;
        entry = obj->nodes;
        for (i = 0; i < obj->node_count; i++, entry++) {
            if ((entry->flags & 1) != 0) {
                entry->flags = 1;
                entry->weight = active_value;
            } else {
                entry->flags = 0;
                entry->weight = inactive_value;
                entry->vel.x = inactive_value;
                entry->vel.z = inactive_value;
            }
        }
    }
}

/* FILE-SCOPE */ typedef f32 Mtx_115B58[3][4];

#if VERSION == VERSION_PAL
#define ACCESSORY_IDLE_MODE 185
#else
#define ACCESSORY_IDLE_MODE 184
#endif

void fn_1_115BE8(Accessory *arg0) {
 u32 i;
 SkeletonJoint *model;
 AccessoryNode *n;
 AccessoryNode *root;
 u32 cnt;
 f32 len;
 if ((lbl_1_bss_962) != ACCESSORY_IDLE_MODE && arg0 && arg0->model) {
  fn_80077B14(arg0->model);
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   if (!(n->flags & 1)) {
    n->prev = n->pos;
    n->pos.x += n->vel.x;
    n->pos.y += n->vel.y;
    n->pos.z += n->vel.z;
    n->pos.y -= 0.5 * (9.8f / 60.0 / 60.0);
    n->vel.y -= 9.8f / 60.0f / 60.0f;
   }
  }
  model = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   if (n->flags & 1) {
    lbl_8006DBAC(model->mtx);
    lbl_8006E1B0(&n->rest, &n->pos);
    root = n;
   }
  }
  {
  Mtx_115B58 mtx;
  Vec3 sum;
  Vec3 lsum = {0.0f, 0.0f, 0.0f};
  Quat_115B58 q;
  Vec3 tmp;
  Vec3 delta;
  Vec3 target;
  sum = lsum;
  cnt = 0;
  lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   if (!(n->flags & 1)) {
    cnt++;
    sum.x += n->pos.x;
    sum.y += n->pos.y;
    sum.z += n->pos.z;
    lbl_8006E1B0(&n->rest, &tmp);
    lsum.x += tmp.x;
    lsum.y += tmp.y;
    lsum.z += tmp.z;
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
  lbl_8006D668(&sum);
  lbl_8006D668(&lsum);
  fn_8006E978(&q, &lsum, &sum);
  mathutil_mtxA_from_quat(&q);
  lbl_8006DB74(mtx);
  lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   if (!(n->flags & 1)) {
    lbl_8006E1B0(&n->rest, &n->pos);
   }
  }
  lbl_8006D758();
  lbl_8006E0A4(&root->pos);
  lbl_8006DFC4(mtx);
  lbl_8006E0B4(-root->pos.x, -root->pos.y, -root->pos.z);
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   if (!(n->flags & 1)) {
    lbl_8006E1B0(&n->pos, &n->pos);
   }
  }
  {
   Vec3 zero = {0.0f, 0.0f, 0.0f};
   sum = zero;
  }
  cnt = 0;
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   cnt++;
   sum.x += n->pos.x;
   sum.y += n->pos.y;
   sum.z += n->pos.z;
  }
  lbl_1_bss_89750.x = sum.x / cnt;
  lbl_1_bss_89750.y = sum.y / cnt;
  lbl_1_bss_89750.z = sum.z / cnt;
  model = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   lbl_8006DBAC(model->mtx);
   lbl_8006E1B0(&n->rest, &target);
   len = fn_1_110478_measure(&n->pos, &target, &delta);
   if (len > 0.0036f) {
    f32 s = lbl_8006D0B4(0.0036f / len);
    n->pos.x = target.x + delta.x * s;
    n->pos.y = target.y + delta.y * s;
    n->pos.z = target.z + delta.z * s;
    n->prev = n->pos;
   }
  }
  fn_1_10E3B4_sphere(arg0, 1, 0.124f, 0.0f, 0.0f, 0.088f * 0.088f, 0.088f);
  fn_1_10E3B4_sphere(arg0, 1, 0.064f, 0.0f, 0.0f, 0.083f * 0.083f, 0.083f);
  fn_1_10E3B4_sphere(arg0, 1, 0.016f, 0.0f, 0.0f, 0.078f * 0.078f, 0.078f);
  fn_1_108BD0(arg0, 7, 0.045f, 0.0f, 0.0f, 0.0f);
  fn_1_108BD0(arg0, 7, 0.037f, 0.03f, 0.0f, 0.0f);
  fn_1_108BD0(arg0, 7, 0.037f, 0.06f, 0.0f, 0.0f);
  fn_1_108BD0(arg0, 7, 0.037f, 0.09f, 0.0f, 0.0f);
  fn_1_108BD0(arg0, 12, 0.045f, 0.0f, 0.0f, 0.0f);
  fn_1_108BD0(arg0, 12, 0.037f, 0.03f, 0.0f, 0.0f);
  fn_1_108BD0(arg0, 12, 0.037f, 0.06f, 0.0f, 0.0f);
  fn_1_108BD0(arg0, 12, 0.037f, 0.09f, 0.0f, 0.0f);
  for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
   n->vel.x *= 0.8;
   n->vel.y *= 0.8;
   n->vel.z *= 0.8;
   n->vel.x += 0.2 * (n->pos.x - n->prev.x);
   n->vel.y += 0.2 * (n->pos.y - n->prev.y);
   n->vel.z += 0.2 * (n->pos.z - n->prev.z);
  }
  }
  fn_1_109114(arg0);
 }
}

void fn_1_1166EC(Accessory *obj) {
    f32 inactive_value;
    f32 active_value;
    u32 i;
    AccessoryNode *entry;

    if (obj != 0) {
        fn_1_10846C(obj);
        active_value = -1.0f;
        inactive_value = 0.0f;
        entry = obj->nodes;
        for (i = 0; i < obj->node_count; i++, entry++) {
            if ((entry->flags & 1) != 0) {
                entry->flags = 1;
                entry->weight = active_value;
            } else {
                entry->flags = 0;
                entry->weight = inactive_value;
                entry->vel.x = inactive_value;
                entry->vel.z = inactive_value;
            }
        }
    }
}

void fn_1_11677C(Accessory *arg0) {
    u32 count;
    AccessoryNode *root;
    AccessoryNode *n;
    SkeletonJoint *bone;
    u32 i;
    u32 j;
    u32 nodeCount;
    f32 swing[3][4];
    f32 jointMtx[3][4];
    if (lbl_1_bss_962 != ACCESSORY_IDLE_MODE && arg0 && arg0->model) {
        fn_80077B14(arg0->model);
        for (i = 0, n = arg0->nodes; i < (nodeCount = arg0->node_count); i++, n++) {
            if (!(n->flags & 1)) {
                n->prev = n->pos;
                n->pos.x += n->vel.x;
                n->pos.y += n->vel.y;
                n->pos.z += n->vel.z;
                n->pos.y -= 0.5 * (9.8f / 60.0 / 60.0);
                n->vel.y -= 9.8f / 60.0f / 60.0f;
            }
        }
        bone = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
        for (i = 0, n = arg0->nodes; i < nodeCount; i++, n++) {
            if (n->flags & 1) {
                lbl_8006DBAC(bone->mtx);
                lbl_8006E1B0(&n->rest, &n->pos);
                lbl_8006D758();
                lbl_8006E0A4(&lbl_1_bss_89750);
                lbl_8006E0B4(-n->pos.x, -n->pos.y, -n->pos.z);
                lbl_8006DFC4(bone->mtx);
                lbl_8006DB74(&jointMtx);
                root = n;
                n->pos = lbl_1_bss_89750;
                break;
            }
        }
        {
            Vec3 sum;
            Vec3 restSum = {0.0f, 0.0f, 0.0f};
            Quat_115B58 q;
            Vec3 tmp;
            Vec3 delta;
            Vec3 target;

            count = 0;
            sum = restSum;
            lbl_8006DBAC(&jointMtx);
            for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
                if (!(n->flags & 1)) {
                    count++;
                    sum.x += n->pos.x;
                    sum.y += n->pos.y;
                    sum.z += n->pos.z;
                    lbl_8006E1B0(&n->rest, &tmp);
                    restSum.x += tmp.x;
                    restSum.y += tmp.y;
                    restSum.z += tmp.z;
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
            lbl_8006D668(&sum);
            lbl_8006D668(&restSum);
            fn_8006E978(&q, &restSum, &sum);
            mathutil_mtxA_from_quat(&q);
            lbl_8006DB74(&swing);
            lbl_8006DBAC(&jointMtx);
            for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
                if (!(n->flags & 1)) {
                    lbl_8006E1B0(&n->rest, &n->pos);
                }
            }
            lbl_8006D758();
            lbl_8006E0A4(&root->pos);
            lbl_8006DFC4(&swing);
            lbl_8006E0B4(-root->pos.x, -root->pos.y, -root->pos.z);
            for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
                if (!(n->flags & 1)) {
                    lbl_8006E1B0(&n->pos, &n->pos);
                }
            }
            bone = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
            for (j = 0, root = arg0->nodes; j < arg0->node_count; j++, root++) {
                f32 len;

                lbl_8006DBAC(bone->mtx);
                lbl_8006E1B0(&root->rest, &target);
                len = fn_1_110478_measure(&root->pos, &target, &delta);
                if (len > (0.1f * 0.1f)) {
                    f32 scale = lbl_8006D0B4((0.1f * 0.1f) / len);

                    root->pos.x = target.x + delta.x * scale;
                    root->pos.y = target.y + delta.y * scale;
                    root->pos.z = target.z + delta.z * scale;
                    root->prev = root->pos;
                }
            }
            fn_1_10E3B4_sphere(arg0, 1, 0.124f, 0.0f, 0.0f, 0.007744f, 0.088f);
            fn_1_10E3B4_sphere(arg0, 1, 0.064f, 0.0f, 0.0f, 0.0068889996f, 0.083f);
            fn_1_10E3B4_sphere(arg0, 1, 0.016f, 0.0f, 0.0f, 0.006084f, 0.078f);
            fn_1_108BD0(arg0, 7, 0.045f, 0.0f, 0.0f, 0.0f);
            fn_1_108BD0(arg0, 7, 0.037f, 0.03f, 0.0f, 0.0f);
            fn_1_108BD0(arg0, 7, 0.037f, 0.06f, 0.0f, 0.0f);
            fn_1_108BD0(arg0, 7, 0.037f, 0.09f, 0.0f, 0.0f);
            fn_1_108BD0(arg0, 12, 0.045f, 0.0f, 0.0f, 0.0f);
            fn_1_108BD0(arg0, 12, 0.037f, 0.03f, 0.0f, 0.0f);
            fn_1_108BD0(arg0, 12, 0.037f, 0.06f, 0.0f, 0.0f);
            fn_1_108BD0(arg0, 12, 0.037f, 0.09f, 0.0f, 0.0f);
            for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
                n->vel.x *= 0.8;
                n->vel.y *= 0.8;
                n->vel.z *= 0.8;
                n->vel.x += 0.2 * (n->pos.x - n->prev.x);
                n->vel.y += 0.2 * (n->pos.y - n->prev.y);
                n->vel.z += 0.2 * (n->pos.z - n->prev.z);
            }
        }
        fn_1_109114(arg0);
    }
}

void fn_1_1171B8(Accessory *obj) {
    AccessoryNode *a3;
    u32 i;
    AccessoryNode *a;
    AccessoryNode *a2;
    AccessoryNode *b2;
    u32 idx;
    u32 j;
    u32 j2;
    u32 n;
    AccessoryNode *b3;
    u32 per;

    if (obj != NULL) {
        per = strstr(lbl_1_data_3FCAC[obj->part], "JACK__HAIR_MID_vtx") ? 4 : 3;
        fn_1_10846C(obj);
        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            if (a->flags & 1) {
                a->weight = -1.0f;
                a->flags = 0;
            } else {
                a->weight = 0.0f;
                a->flags = 1;
            }
        }
        i = 0;
        a2 = obj->nodes;
        for (; i < obj->node_count; i++, a2++) {
            b2 = obj->nodes + i + 1;
            for (j2 = i + 1; j2 < obj->node_count; j2++, b2++) {
                if (!(a2->flags & 1) && (b2->flags & 1)) {
                    fn_1_128884(a2, b2, sizeof(AccessoryNode));
                }
            }
        }
        i = 0;
        a3 = obj->nodes;
        for (; i < obj->node_count; i++, a3++) {
            b3 = obj->nodes + i + 1;
            for (j = i + 1; j < obj->node_count; j++, b3++) {
                if (a3->flags == b3->flags && a3->pos.z > b3->pos.z) {
                    fn_1_128884(a3, b3, sizeof(AccessoryNode));
                }
            }
        }
        n = (obj->node_count - 1) / per;
        for (i = 0; i < n; i++) {
            for (j = 0; j < per; j++) {
                idx = i * per + j;
                if (1.1920928955078125e-07f + obj->nodes[idx].weight < 0.0f) {
                    obj->nodes[idx].weight = -(f32)i / n;
                }
            }
        }
        obj->nodes[per * n].weight = -1.0f;
    }
}

/* the node and rope layouts of fn_1_1188CC, which runs the same node loops */

/* Move each free node by its velocity, then step it and its velocity down by constants. */

static inline void rope_step_free_nodes(Accessory *rope) {
    u32 i;
    AccessoryNode *n;

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        if (!(n->flags & 1)) {
            n->prev = n->pos;
            n->pos.x += n->vel.x;
            n->pos.y += n->vel.y;
            n->pos.z += n->vel.z;
            n->pos.y = n->pos.y - 0.0013611111376020642;
            n->vel.y -= 0.0027222223579883575f;
        }
    }
}

/* Set each node's velocity to 0.8 times its move since the stored previous position. */

static inline void rope_set_velocity(Accessory *rope) {
    AccessoryNode *n;
    u32 i;

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        n->vel.x = 0.8f * (n->pos.x - n->prev.x);
        n->vel.y = 0.8f * (n->pos.y - n->prev.y);
        n->vel.z = 0.8f * (n->pos.z - n->prev.z);
    }
}

void fn_1_117424(Accessory *rope) {
    u32 i;
    AccessoryNode *n;
    SkeletonJoint *model;
    u8 *skin;
    f32 scale;
    Vec3 delta;
    Vec3 tmp;

    if (rope != NULL && rope->model != NULL) {
        fn_80077B14(rope->model);
        strstr(lbl_1_data_3FCAC[rope->part], "JACK__HAIR_MID_vtx");
        if (rope->flags & 2) {
            rope->flags &= ~2;
            rope_reset_nodes(rope);
        }

        rope_step_free_nodes(rope);

        rope_pin_fixed_nodes(rope);

        n = rope->nodes;
        model = ROPE_BASE(rope);
        for (i = 0; i < rope->node_count; i++, n++) {
            if (!(n->flags & 1)) {
                lbl_8006DBAC(model->mtx);
                lbl_8006E1B0(&n->rest, &tmp);
                scale = -0.12f / n->weight;
                delta.x = scale * (tmp.x - n->pos.x);
                delta.y = 0.76 * (tmp.y - n->pos.y);
                delta.z = scale * (tmp.z - n->pos.z);
                n->pos.x += delta.x;
                n->pos.y += delta.y;
                n->pos.z += delta.z;
            }
        }

        rope_set_velocity(rope);

        skin = fn_80077B14(rope->model);
        lbl_8006DBAC(ROPE_BASE(rope)->mtx);
        rope_skin(rope, skin);
    }
}


/* (a - b) . (a - b): Super Monkey Ball's mathutil_vec_distance kernel without the sqrt. */

static inline f32 link_length(AccessoryLink *l) {
    return fn_1_1289BC(l->a, l->b);
}

void fn_1_1177C4(Accessory *rope) {
    AccessoryNode tmp;
    char name[32];
    u32 i;
    AccessoryNode *dst;
    int left;
    u32 j;
    u32 k;
    u32 m;
    AvModelArchive *list;
    AvModelEntry *e;
    u32 *info;
    AccessoryVertex *v;
    AccessoryNode *n;
    AccessoryNode *p;

    if (rope != NULL) {
        left = ((intptr_t)strstr(lbl_1_data_3FCAC[rope->part], "PLISIA_HAIR_R_vtx")) == 0;
        fn_1_10846C(rope);
        dst = rope->nodes;
        list = rope->owner->models[rope->owner->lod];
        if (list != NULL) {
            for (i = 1; i <= 15; i++) {
                if (left) {
                    sprintf(name, "PLISIA_HAIR_L_%d_vtx", i);
                } else {
                    sprintf(name, "PLISIA_HAIR_R_%d_vtx", i);
                }
                for (j = 0, e = list->entries; j < list->count; j++, e++) {
                    if (strcmp(e->name, name) == 0) {
                        break;
                    }
                }
                info = fn_80077B64(e->model);
                v = fn_80077B14(e->model);
                for (k = 0; k < *info; k++, v++) {
                    if (v->flags & 1) {
                        for (m = 0, n = rope->nodes; m < rope->node_count; m++, n++) {
                            if (mathutil_vec_sq_distance(&n->pos, &v->pos) < 1e-07) {
                                for (p = rope->nodes; p != dst; p++) {
                                    if (mathutil_vec_sq_distance(&p->pos, &n->pos) < 1e-07) {
                                        break;
                                    }
                                }
                                if (p == dst) {
                                    tmp = *dst;
                                    *dst = *n;
                                    *n = tmp;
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
                n->flags = 1;
            } else {
                f32 t = (i / 6) / 17.0f;
                n->weight = -t * t;
                n->flags = 0;
            }
        }

        rope->spine_count = 15;
        rope->spine = fn_1_4630(__OSCurrHeap, rope->spine_count * sizeof(AccessoryNode), "accessory.c", 0x1A0C);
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
                for (j = 0, p = src; j < 6; j++, p++) {
                    sum.x += p->pos.x;
                    sum.y += p->pos.y;
                    sum.z += p->pos.z;
                }
                sum.x /= 6.0f;
                sum.y /= 6.0f;
                sum.z /= 6.0f;
                out->pos = sum;
                out->rest = out->pos;
                if (idx == 0) {
                    out->weight = 0.0f;
                    out->flags = 1;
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
        rope->links = fn_1_4630(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x1A37);
        for (i = 0; i < 14; i++) {
            rope->links[i].a = &rope->spine[i];
            rope->links[i].b = &rope->spine[i + 1];
            rope->links[i].length = link_length(&rope->links[i]);
        }
    }
}

void fn_1_117D5C(Accessory *rope) {
    Vec3 d;
    Vec3 b2;
    Vec3 tmp;
    f32 len;
    SkeletonJoint *model4;
    u32 i5;
    u32 i4;
    u32 i2;
    u32 i3;
    u32 i9;
    AccessoryNode *n4;
    SkeletonJoint *model8;
    u8 *skin;
    u32 i7;
    SkeletonJoint *model7;
    AccessoryNode *p;
    AccessoryNode *n5;
    AccessoryNode *n2;
    u32 j6;
    AccessoryNode *first;
    u32 i8;
    u32 k8;
    AccessoryNode *n7;
    u32 k6;
    AccessoryNode *n9;
    AccessoryNode *b;
    u32 j8;
    AccessoryNode *a;
    AccessoryNode *n3;
    AccessoryNode *n1;
    AccessoryNode *n8;
    SkeletonJoint *model1;
    AccessoryLink *l;
    u32 i1;
    f32 scale;

    if (rope != NULL && rope->model != NULL) {
        fn_80077B14(rope->model);
        strstr(lbl_1_data_3FCAC[rope->part], "JACK__HAIR_MID_vtx");
        if (rope->flags & 2) {
            rope->flags &= ~2;
            model1 = ROPE_BASE(rope);
            for (i1 = 0, n1 = rope->nodes; i1 < rope->node_count; i1++, n1++) {
                lbl_8006DBAC(model1->mtx);
                lbl_8006E1B0(&n1->rest, &n1->pos);
            }
            for (i2 = 0, n2 = rope->spine; i2 < rope->spine_count; i2++, n2++) {
                lbl_8006DBAC(model1->mtx);
                lbl_8006E1B0(&n2->rest, &n2->pos);
            }
        }

        for (i3 = 0, n3 = rope->spine; i3 < rope->spine_count; i3++, n3++) {
            if (!(n3->flags & 1)) {
                n3->prev = n3->pos;
                n3->pos.x += n3->vel.x;
                n3->pos.y += n3->vel.y;
                n3->pos.z += n3->vel.z;
                n3->pos.y = n3->pos.y - 0.0013611111376020642;
                n3->vel.y -= 0.0027222223579883575f;
            }
        }

        model4 = ROPE_BASE(rope);
        for (i4 = 0, n4 = rope->nodes; i4 < rope->node_count; i4++, n4++) {
            if (n4->flags & 1) {
                lbl_8006DBAC(model4->mtx);
                lbl_8006E1B0(&n4->rest, &n4->pos);
            }
        }
        for (i5 = 0, n5 = rope->spine; i5 < rope->spine_count; i5++, n5++) {
            if (n5->flags & 1) {
                lbl_8006DBAC(model4->mtx);
                lbl_8006E1B0(&n5->rest, &n5->pos);
            }
        }

        for (k6 = 0; k6 < 4; k6++) {
            for (j6 = 0, l = rope->links; j6 < rope->link_count; j6++, l++) {
                a = l->a;
                b = l->b;
                if (a != NULL && b != NULL) {
                    len = fn_1_110478_measure(&a->pos, &b->pos, &d);
                    if (len - 0.0001f > l->length) {
                        fn_1_110478_constrain(a, b, l, &len, &d);
                    }
                    if (len - 0.001f < l->length) {
                        if (a->pos.y < 0.0f) {
                            a->pos.y = 1e-05f;
                        }
                        if (b->pos.y < 0.0f) {
                            b->pos.y = 1e-05f;
                        }
                        len = fn_1_110478_measure(&a->pos, &b->pos, &d);
                        fn_1_110478_constrain(a, b, l, &len, &d);
                    }
                }
            }
        }

        model7 = ROPE_BASE(rope);
        for (i7 = 0, n7 = rope->spine; i7 < rope->spine_count; i7++, n7++) {
            if (!(n7->flags & 1)) {
                lbl_8006DBAC(model7->mtx);
                lbl_8006E1B0(&n7->rest, &tmp);
                scale = (f32)i7 / rope->spine_count;
                scale = 1.0f - scale;
                b2.x = (tmp.x - n7->pos.x) * (0.2f * scale * (1.0f + n7->weight));
                b2.y = (tmp.y - n7->pos.y) * (0.2f * scale * (1.0f + n7->weight));
                b2.z = (tmp.z - n7->pos.z) * (0.2f * scale * (1.0f + n7->weight));
                n7->pos.x += b2.x;
                n7->pos.y += b2.y;
                n7->pos.z += b2.z;
            }
        }

        model8 = ROPE_BASE(rope);
        first = rope->nodes;
        for (i8 = 0; i8 < rope->node_count; i8++, first++) {
            if (!(first->flags & 1)) {
                break;
            }
        }
        n8 = rope->spine;
        n8++;
        for (k8 = 0; k8 < 14; k8++, first += 6, n8++) {
            lbl_8006DBAC(model8->mtx);
            lbl_8006E1B0(&n8->rest, &b2);
            d.x = n8->pos.x - b2.x;
            d.y = n8->pos.y - b2.y;
            d.z = n8->pos.z - b2.z;
            for (j8 = 0, p = first; j8 < 6; j8++, p++) {
                lbl_8006DBAC(model8->mtx);
                lbl_8006E1B0(&p->rest, &b2);
                p->pos.x = b2.x + d.x;
                p->pos.y = b2.y + d.y;
                p->pos.z = b2.z + d.z;
            }
        }

        for (i9 = 0, n9 = rope->spine; i9 < rope->spine_count; i9++, n9++) {
            n9->vel.x = n9->pos.x - n9->prev.x;
            n9->vel.y = n9->pos.y - n9->prev.y;
            n9->vel.z = n9->pos.z - n9->prev.z;
            n9->vel.x *= 0.9f;
            n9->vel.z *= 0.9f;
            if (n9->vel.y > 0.0f) {
                n9->vel.y *= 0.8f;
            }
        }

        skin = fn_80077B14(rope->model);
        lbl_8006DBAC(ROPE_BASE(rope)->mtx);
        rope_skin(rope, skin);
    }
}

void fn_1_1185B4(Accessory *obj) {

    u32 i;
    AccessoryNode *a;
    u32 j;
    AccessoryNode *b;
    s32 flag;
    u32 n;
    u32 idx;

    if (obj != NULL) {
        flag = strstr(lbl_1_data_3FCAC[obj->part], "EAD_HIGE_R_vtx") != 0;
        fn_1_10846C(obj);
        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            if (a->flags & 1) {
                a->weight = -1.0f;
                a->flags = 0;
            } else {
                a->weight = 0.0f;
                a->flags = 1;
            }
        }
        i = 0;
        a = obj->nodes;
        for (; i < obj->node_count; i++, a++) {
            b = obj->nodes + i + 1;
            for (j = i + 1; j < obj->node_count; j++, b++) {
                if (!(a->flags & 1) && (b->flags & 1)) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }
        i = 0;
        a = obj->nodes;
        for (; i < obj->node_count; i++, a++) {
            if (flag) {
                b = obj->nodes + i + 1;
                for (j = i + 1; j < obj->node_count; j++, b++) {
                    if (a->flags == b->flags && a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            } else {
                b = obj->nodes + i + 1;
                for (j = i + 1; j < obj->node_count; j++, b++) {
                    if (a->flags == b->flags && a->pos.y > b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }
        n = (obj->node_count - 1) / 4;
        for (i = 0; i < n; i++) {
            for (j = 0; j < 4; j++) {
                idx = i * 4 + j;
                if (0.00000011920929f + obj->nodes[idx].weight < 0.0f) {
                    obj->nodes[idx].weight = -fn_1_128AAC(i, 2.0f);
                    obj->nodes[idx].weight /= fn_1_128AAC(n, 2.0f);
                    obj->nodes[idx].weight *= 0.75f;
                    obj->nodes[idx].weight -= 0.25f;
                }
            }
        }
        obj->nodes[n * 4].weight = -1.0f;
    }
}


void fn_1_1188CC(Accessory *rope) {

    u8 *skin;
    u32 i;
    AccessoryNode *node;
    SkeletonJoint *model;
    u32 j;
    AccessoryNode *n4;
    u32 i4;
    AccessoryNode *n2;
    u32 i2;
    AccessoryNode *n6;
    u32 i6;
    f32 scale;
    Vec3 delta;
    Vec3 tmp;

    if (rope != NULL && rope->model != NULL) {
    fn_80077B14(rope->model);
    if (rope->flags & 2) {
        rope->flags &= ~2;
        rope_reset_nodes(rope);
    }

    for (i2 = 0, n2 = rope->nodes; i2 < rope->node_count; i2++, n2++) {
        if (!(n2->flags & 1)) {
            n2->prev = n2->pos;
            n2->pos.x += n2->vel.x;
            n2->pos.y += n2->vel.y;
            n2->pos.z += n2->vel.z;
            n2->pos.y = n2->pos.y - 0.0013611111376020642;
            n2->vel.y -= 0.0027222224f;
        }
    }

    rope_pin_fixed_nodes(rope);

    n4 = rope->nodes;
    model = ROPE_BASE(rope);
    for (i4 = 0; i4 < rope->node_count; i4++, n4++) {
        if (!(n4->flags & 1)) {
            lbl_8006DBAC(model->mtx);
            lbl_8006E1B0(&n4->rest, &tmp);
            scale = -0.25f / n4->weight;
            delta.x = scale * (tmp.x - n4->pos.x);
            delta.y = scale * (tmp.y - n4->pos.y);
            delta.z = scale * (tmp.z - n4->pos.z);
            n4->pos.x = n4->pos.x + delta.x;
            n4->pos.y = n4->pos.y + delta.y;
            n4->pos.z = n4->pos.z + delta.z;
        }
    }

    node = rope->nodes;
    for (i = 0; i < (rope->node_count - 1) / 4; i++, node += 4) {
        lbl_8006DBAC(model->mtx);
        lbl_8006E1B0(&node->rest, &delta);
        node->prev = delta;
        delta.x = node->pos.x - delta.x;
        delta.y = node->pos.y - delta.y;
        delta.z = node->pos.z - delta.z;
        node->prev = node->pos;
        for (j = 1; j < 4; j++) {
            lbl_8006DBAC(model->mtx);
            lbl_8006E1B0(&node[j].rest, &node[j].pos);
            node[j].pos.x += delta.x;
            node[j].pos.y += delta.y;
            node[j].pos.z += delta.z;
            node[j].prev = node[j].pos;
        }
    }
    node->prev = node->pos;

    for (i6 = 0, n6 = rope->nodes; i6 < rope->node_count; i6++, n6++) {
        n6->vel.x = 1.2f * (n6->pos.x - n6->prev.x);
        n6->vel.y = 1.2f * (n6->pos.y - n6->prev.y);
        n6->vel.z = 1.2f * (n6->pos.z - n6->prev.z);
    }

    skin = fn_80077B14(rope->model);
    lbl_8006DBAC(ROPE_BASE(rope)->mtx);
    rope_skin(rope, skin);
    }
}
void fn_1_118D90(Accessory *rope) {
    u32 k;
    u32 i;
    u32 j;
    AccessoryNode *a;
    AccessoryNode *b;

    if (rope != NULL) {
        fn_1_10846C(rope);

        for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
            if (a->flags & 1) {
                a->flags = 0;
                a->weight = -1.0f;
            } else {
                a->flags = 1;
                a->weight = 0.0f;
            }
        }

        for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
            for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                if (a->flags != 0 && b->flags == 0) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
            for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        if (rope->owner->character == 41) {
            for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
                for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                    if (a->flags == 0 && b->flags == 0 && a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x < 0.025f && b->pos.x < 0.025f &&
                               a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x > 0.025f && b->pos.x > 0.025f &&
                               a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        } else {
            for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
                for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
                    if (a->flags == 0 && b->flags == 0 && a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x < 0.08f && b->pos.x < 0.08f &&
                               a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    } else if (a->flags != 0 && b->flags != 0 && a->pos.x > 0.08f && b->pos.x > 0.08f &&
                               a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }

        rope->link_count = 20;
        rope->links = fn_1_4630(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x1C51);

        b = rope->nodes;
        for (i = 0, k = 0; i < 4; i++) {
            a = &b[i];
            rope->links[k].a = a;
            rope->links[k].b = &b[i * 2] + 4;
            rope->links[k].length = fn_1_1289BC(a, (&b[i * 2] + 4));
            k++;
            rope->links[k].a = a;
            rope->links[k].b = &b[i * 2] + 5;
            rope->links[k].length = fn_1_1289BC(a, (&b[i * 2] + 5));
            k++;
            rope->links[k].a = a;
            rope->links[k].b = &b[i * 2] + 6;
            rope->links[k].length = fn_1_1289BC(a, (&b[i * 2] + 6));
            k++;
        }
        for (i = 4; i < 12; i++) {
            a = &b[i];
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = fn_1_1289BC(a, (a + 1));
            k++;
        }
    }
}


void fn_1_1192D0(Accessory *arg0) {
 u8 *fmodel;
 u32 li;
 u32 vi;
 u32 k;
 AccessoryNode *vn;
 AccessoryLink *l;
 AccessoryNode *a;
 AccessoryNode *n2;
 u32 i2;
 u32 i6;
 AccessoryNode *n6;
 SkeletonJoint *model6;
 AccessoryNode *b;
 Vec3 delta;
 Vec3 random;
 Vec3 target;
 f32 len;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }
 rope_pin_fixed_nodes(arg0);
 for(k=0;k<4;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a,b,l,&len,&delta);
 }
 }
 }
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 if(!(n6->flags&1)) {
 f32 kk;
 f32 x;
 f32 y;
 f32 z;
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target);
 kk=-0.25f/n6->weight;
 x=kk*(target.x-n6->pos.x);
 y=kk*(target.y-n6->pos.y);
 z=kk*(target.z-n6->pos.z);
 n6->pos.x+=x;
 n6->pos.y+=y;
 n6->pos.z+=z;
 }
 }
 if(arg0->owner->character==0x29) {
 fn_1_10E3B4_sphere(arg0, 18,0.045f,0.0f,0.0f,0.004356f,0.066f);
 fn_1_10E3B4_sphere(arg0, 18,0.057f,0.0f,0.0f,0.0037210002f,0.061f);
 fn_1_10E3B4_sphere(arg0, 23,0.045f,0.0f,0.0f,0.004356f,0.066f);
 fn_1_10E3B4_sphere(arg0, 23,0.057f,0.0f,0.0f,0.0037210002f,0.061f);
 } else if(arg0->owner->character==0x15) {
 fn_1_10E3B4_sphere(arg0, 18,0.037f,0.0f,0.0f,0.0050410004f,0.071f);
 fn_1_10E3B4_sphere(arg0, 18,0.07f,0.0f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 18,0.1f,0.0f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 23,0.037f,0.0f,0.0f,0.0050410004f,0.071f);
 fn_1_10E3B4_sphere(arg0, 23,0.07f,0.0f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 23,0.1f,0.0f,0.0f,0.010000001f,0.1f);
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=0.8; vn->vel.y*=0.8; vn->vel.z*=0.8;
 vn->vel.x+=0.2*(vn->pos.x-vn->prev.x);
 vn->vel.y+=0.2*(vn->pos.y-vn->prev.y);
 vn->vel.z+=0.2*(vn->pos.z-vn->prev.z);
 vn->vel.x+=0.5*random.x; vn->vel.y+=0.5*random.y; vn->vel.z+=0.5*random.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


/* rel/main_rel/accessory.h: inlined above */

void fn_1_11A158(Accessory *obj) {
    u32 div;
    u32 j;
    AccessoryNode *a;
    u32 k;
    u32 rows;
    u32 i;
    u32 count;
    u32 n;
    u32 q;
    AccessoryNode *base;
    AccessoryNode *p;
    AccessoryNode *b;
    f32 num;

    if (obj != NULL) {
        fn_1_10846C(obj);

        for (i = 0, p = obj->nodes; i < obj->node_count; i++, p++) {
            if (p->flags & 1) {
                p->flags = 0;
                p->weight = -1.0f;
            } else {
                p->flags = 1;
                p->weight = 0.0f;
            }
        }

        for (i = 0, p = obj->nodes; i < obj->node_count; i++, p++) {
            for (j = i + 1, a = obj->nodes + i + 1; j < obj->node_count; j++, a++) {
                if (p->flags == 0 && a->flags != 0) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, p = obj->nodes; i < obj->node_count; i++, p++) {
            for (j = i + 1, a = obj->nodes + i + 1; j < obj->node_count; j++, a++) {
                if (p->flags == a->flags && p->pos.x < a->pos.x) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, p = obj->nodes; i < obj->node_count / 13; i++, p += 13) {
            for (j = 0, a = p; j < 13; j++, a++) {
                for (k = j + 1, b = a + 1; k < 13; k++, b++) {
                    if (a->pos.z < b->pos.z) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }

        /* first row: positive-z entries by descending y, the rest by ascending y */
        for (i = 0, p = obj->nodes; i < 13; i++, p++) {
            for (j = i + 1, a = p + 1; j < 13; j++, a++) {
                if (p->pos.z > 0.0f && a->pos.z > 0.0f && p->pos.y > a->pos.y) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                } else if (p->pos.z <= 0.0f && a->pos.z <= 0.0f && p->pos.y < a->pos.y) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                }
            }
        }

        base = obj->nodes;
        count = obj->node_count;
        p = base;
        for (i = 0; i < count; i++) {
            if (p->flags != 0 && p[1].flags == 0) {
                break;
            }
            p++;
        }
        p++;
        rows = (count - (p - base)) / 13;
        div = rows + 1;
        for (i = 0; i < rows; i++, p += 13) {
            num = -(f32)(i + 1);
            for (j = 0; j < 13; j++) {
                p[j].weight = num / div;
            }
            for (j = 0, a = p; j < 13; j++, a++) {
                for (k = j + 1, b = a + 1; k < 13; k++, b++) {
                    if (a->pos.z > 0.0f && b->pos.z > 0.0f && a->pos.y > b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    } else if (a->pos.z <= 0.0f && b->pos.z <= 0.0f && a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }

        q = obj->node_count / 13;
        obj->link_count = q * 12 + (q - 1) * 13;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x1D66);

        n = 0;
        p = obj->nodes;
        for (i = 0; i < obj->node_count - 1; i++, p++) {
            if ((i + 1) % 13 != 0) {
                obj->links[n].a = p;
                obj->links[n].b = p + 1;
                obj->links[n].length = fn_1_1289BC(p, (p + 1));
                n++;
            }
        }

        p = obj->nodes;
        for (i = 0; i < obj->node_count - 13; n++, i++, p++) {
            obj->links[n].a = p;
            obj->links[n].b = p + 13;
            obj->links[n].length = fn_1_1289BC(p, (p + 13));
        }
    }
}


void fn_1_11A774(Accessory *arg0) {
 u32 li;
 AccessoryLink *l;
 u32 k;
 f32 len;
 u32 vi;
 AccessoryNode *n2;
 AccessoryNode *vn;
 AccessoryNode *a;
 u32 i2;
 u8 *fmodel;
 AccessoryNode *b;
 Vec3 delta;
 Vec3 random;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k=0;k<8;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 if(0.001f+len<l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 fn_1_10E3B4_sphere(arg0, 1,0.591f,0.0f,0.0f,0.254016f,0.504f);
 fn_1_10E3B4_sphere(arg0, 1,0.092f,-0.014f,-0.018f,0.0036f,0.06f);
 fn_1_10E3B4_sphere(arg0, 1,0.092f,-0.014f,0.0f,0.0036f,0.06f);
 fn_1_10E3B4_sphere(arg0, 1,0.092f,-0.014f,0.018f,0.0036f,0.06f);
 fn_1_10E3B4_sphere(arg0, 1,0.062f,-0.014f,-0.018f,0.003249f,0.057f);
 fn_1_10E3B4_sphere(arg0, 1,0.062f,-0.014f,0.0f,0.003249f,0.057f);
 fn_1_10E3B4_sphere(arg0, 1,0.062f,-0.014f,0.018f,0.003249f,0.057f);
 fn_1_10E3B4_sphere(arg0, 16,-0.024f,0.016f,0.0f,0.0037210002f,0.061f);
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=0.8; vn->vel.y*=0.8; vn->vel.z*=0.8;
 vn->vel.x+=0.2*(vn->pos.x-vn->prev.x);
 vn->vel.y+=0.2*(vn->pos.y-vn->prev.y);
 vn->vel.z+=0.2*(vn->pos.z-vn->prev.z);
 vn->vel.x+=0.5*random.x; vn->vel.y+=0.5*random.y; vn->vel.z+=0.5*random.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


void fn_1_11B4E4(Accessory *obj) {
    u32 c0;
    AccessoryNode *e4;
    AccessoryNode *e0;
    AccessoryNode *front;
    AccessoryNode *back;
    AccessoryNode *src;
    u32 k;
    u32 m;
    AccessoryNode *e;
    AccessoryNode *dst;
    AccessoryNode *e3;
    AccessoryNode *ring_2;
    AccessoryNode sorted[8];
    u32 g;
    u32 ja;
    u32 jb;
    u32 i;
    u32 idx;
    f32 t;
    AccessoryNode *ring;
    AccessoryNode *pb;
    AccessoryNode *pc;

    if (obj == NULL) {
        return;
    }
    fn_1_10846C(obj);

    c0 = 0;
    e0 = obj->nodes;
    for (; c0 < obj->node_count; c0++, e0++) {
        if (e0->flags & 1) {
            e0->weight = -1.0f;
            e0->flags = 0;
        } else {
            e0->weight = 0.0f;
            e0->flags = 1;
        }
    }

    e0 = obj->nodes;
    for (c0 = 0; c0 < obj->node_count; c0++, e0++) {
        pb = &obj->nodes[c0] + 1;
        for (ja = c0 + 1; ja < obj->node_count; ja++, pb++) {
            if (e0->pos.x > pb->pos.x) {
                fn_1_128884(e0, pb, sizeof(AccessoryNode));
            }
        }
    }

    ring = obj->nodes;
    for (g = 0; g < obj->node_count / 8; g++, ring += 8) {
        for (jb = 0, ring_2 = ring; jb < 8; jb++, ring_2++) {
            i = jb + 1;
            pc = ring_2 + 1;
            for (; i < 8; i++, pc++) {
                if (ring_2->pos.y < pc->pos.y) {
                    fn_1_128884(ring_2, pc, sizeof(AccessoryNode));
                }
            }
        }
        front = sorted;
        *front = ring[0];
        front++;
        back = sorted;
        back += 7;
        e = ring + 1;
        for (k = 1; k < 8; k++, e++) {
            if (e->pos.z > 0.0f) {
                *front = *e;
                front++;
            } else {
                *back = *e;
                back--;
            }
        }
        t = -(f32)g;
        dst = ring;
        src = sorted;
        for (m = 0; m < 8; m++, src++, dst++) {
            *dst = *src;
            if (g == obj->node_count / 8 - 1) {
                dst->weight = 0.0f;
            } else {
                dst->weight = t / (obj->node_count / 8 - 1);
            }
        }
    }

    obj->link_count = 0x60;
    obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x1E57);

    idx = 0;
    ring_2 = obj->nodes;
    for (g = 0; g < obj->node_count / 8 - 1; g++, ring_2 += 8) {
        e3 = ring_2;
        for (i = 0; i < 7; i++, e3++) {
            obj->links[idx].a = e3;
            obj->links[idx].b = e3 + 1;
            obj->links[idx].length = fn_1_1289BC(e3, (e3 + 1));
            idx++;
        }
        obj->links[idx].a = &ring_2[7];
        obj->links[idx].b = ring_2;
        obj->links[idx].length = fn_1_1289BC(&ring_2[7], ring_2);
        idx++;
    }
    ring_2 = obj->nodes;
    for (g = 0; g < obj->node_count / 8 - 1; g++, ring_2 += 8) {
        e4 = ring_2;
        for (i = 0; i < 8; i++, e4++) {
            obj->links[idx].a = e4;
            obj->links[idx].b = e4 + 8;
            obj->links[idx].length = fn_1_1289BC(e4, (e4 + 8));
            idx++;
        }
    }
}


void fn_1_11B958(Accessory *arg0) {
 u32 li;
 Vec3 delta;
 u32 k2;
 u32 vi;
 u32 i2;
 Vec3 random;
 AccessoryLink *l;
 u32 i5;
 Vec3 target2;
 u32 i6;
 AccessoryNode *n5;
 AccessoryNode *n2;
 u8 *fmodel;
 Vec3 dif;
 AccessoryNode *a;
 AccessoryNode *n6;
 f32 len;
 SkeletonJoint *model5;
 SkeletonJoint *model6;
 AccessoryNode *b;
 Vec3 target;
 AccessoryNode *vn;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 fn_1_1286F4(&random);
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x+0.5*random.x;
 n2->pos.y+=n2->vel.y+0.5*random.y;
 n2->pos.z+=n2->vel.z+0.5*random.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.x+=random.x;
 n2->vel.y+=random.y;
 n2->vel.z+=random.z;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k2=0;k2<2;k2++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x, d;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 }
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 if(!(n6->flags&1)) {
 f32 z,y,x;
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target2);
#define SS (1.0-PPC_FABS(n6->weight))
 x=0.35f*(target2.x-n6->pos.x)*SS;
 y=0.35f*(target2.y-n6->pos.y)*SS;
 z=0.35f*(target2.z-n6->pos.z)*SS;
 n6->pos.x+=x;
 n6->pos.y+=y;
 n6->pos.z+=z;
 }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 d = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(d>0.0004f) {
 d=lbl_8006D0B4(0.0004f/d);
 n5->pos.x=target.x+dif.x*d;
 n5->pos.y=target.y+dif.y*d;
 n5->pos.z=target.z+dif.z*d;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=vn->pos.x-vn->prev.x;
 vn->vel.y=vn->pos.y-vn->prev.y;
 vn->vel.z=vn->pos.z-vn->prev.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}

#undef SS

/* rel/main_rel/accessory.h: inlined above */

void fn_1_11BFCC(Accessory *obj) {
    u32 g;
    AccessoryNode *front;
    AccessoryNode *back;
    Row11BFCC tmp;
    AccessoryNode *b1;
    u32 i4;
    u32 i2;
    u32 j2;
    AccessoryNode *b2;
    AccessoryNode *a2;
    u32 i;
    u32 e;
    AccessoryNode *row;
    AccessoryNode *a;
    u32 part_i;
    AccessoryNode *scan;
    AccessoryNode *src;
    u32 copy_i;
    AccessoryNode *dest;
    AccessoryNode *a4;
    u32 j1;

    if (obj == NULL) {
        return;
    }
    fn_1_10846C(obj);
    i = 0;
    a = obj->nodes;
    for (; i < obj->node_count; i++, a++) {
        if (a->flags & 1) {
            a->weight = -1.0f;
            a->flags = 0;
        } else {
            a->weight = 0.0f;
            a->flags = 1;
        }
    }

    i = 0;
    a = obj->nodes;
    for (; i < obj->node_count; i++, a++) {
        for (j1 = i + 1, b1 = &obj->nodes[i] + 1; j1 < obj->node_count; j1++, b1++) {
            if (a->pos.x > b1->pos.x) {
                fn_1_128884(a, b1, sizeof(AccessoryNode));
            }
        }
    }

    for (g = 0, row = obj->nodes; g < (obj->node_count >> 3); g++, row += 8) {
        for (i2 = 0, a2 = row; i2 < 8; i2++, a2++) {
            for (j2 = i2 + 1, b2 = a2 + 1; j2 < 8; j2++, b2++) {
                if (a2->pos.y < b2->pos.y) {
                    fn_1_128884(a2, b2, sizeof(AccessoryNode));
                }
            }
        }
        front = tmp.n;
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
        for (copy_i = 0, dest = row, src = tmp.n; copy_i < 8; copy_i++, src++, dest++) {
            *dest = *src;
            if (g == (obj->node_count >> 3) - 1) {
                dest->weight = 0.0f;
            } else {
                dest->weight = -(f32)g / ((obj->node_count >> 3) - 1);
            }
        }
    }

    obj->link_count = 80;
    obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x1f83);

    e = 0;
    for (g = 0, row = obj->nodes; g < (obj->node_count >> 3) - 1; g++, row += 8) {
        for (i4 = 0, a4 = row; i4 < 7; i4++, a4++) {
            obj->links[e].a = a4;
            obj->links[e].b = a4 + 1;
            obj->links[e].length = fn_1_1289BC(a4, (a4 + 1));
            e++;
        }
        obj->links[e].a = &row[7];
        obj->links[e].b = &row[0];
        obj->links[e].length = fn_1_1289BC(&row[7], &row[0]);
        e++;
    }

    row = obj->nodes;
    for (j1 = 0; j1 < (obj->node_count >> 3) - 1; j1++, row += 8) {
        for (b2 = row, j2 = 0; j2 < 8; j2++, b2++) {
            obj->links[e].a = b2;
            obj->links[e].b = b2 + 8;
            obj->links[e].length = fn_1_1289BC(b2, (b2 + 8));
            e++;
        }
    }
}

void fn_1_11C440(Accessory *arg0) {
 u32 li;
 Vec3 delta;
 u32 k2;
 u32 vi;
 u32 i2;
 Vec3 random;
 AccessoryLink *l;
 u32 i5;
 Vec3 target2;
 u32 i6;
 AccessoryNode *n5;
 AccessoryNode *n2;
 u8 *fmodel;
 Vec3 dif;
 AccessoryNode *a;
 AccessoryNode *n6;
 f32 len;
 SkeletonJoint *model5;
 SkeletonJoint *model6;
 AccessoryNode *b;
 Vec3 target;
 AccessoryNode *vn;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 fn_1_1286F4(&random);
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x+0.5*random.x;
 n2->pos.y+=n2->vel.y+0.5*random.y;
 n2->pos.z+=n2->vel.z+0.5*random.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.x+=random.x;
 n2->vel.y+=random.y;
 n2->vel.z+=random.z;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k2=0;k2<2;k2++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x, d;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 }
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 if(!(n6->flags&1)) {
 f32 z,y,x;
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target2);
#define SS (1.0-PPC_FABS(n6->weight))
 x=0.35f*(target2.x-n6->pos.x)*SS;
 y=0.35f*(target2.y-n6->pos.y)*SS;
 z=0.35f*(target2.z-n6->pos.z)*SS;
 n6->pos.x+=x;
 n6->pos.y+=y;
 n6->pos.z+=z;
 }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 d = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(d>0.0004f) {
 d=lbl_8006D0B4(0.0004f/d);
 n5->pos.x=target.x+dif.x*d;
 n5->pos.y=target.y+dif.y*d;
 n5->pos.z=target.z+dif.z*d;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=vn->pos.x-vn->prev.x;
 vn->vel.y=vn->pos.y-vn->prev.y;
 vn->vel.z=vn->pos.z-vn->prev.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}

#undef SS

static inline void nodeset_vec_sub(Vec3 *a, Vec3 *b, Vec3 *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline f32 nodeset_vec_mag(Vec3 *v) {
    f32 *p = (f32 *)v;
    f32 x = p[0];
    f32 y = p[1];
    f32 z = p[2];
    f32 sum;
    sum = mathutil_sum_of_sq_3(x, y, z);
    return lbl_8006D0B4(sum);
}

void fn_1_11CAB4(Accessory *set) {
    u32 i;
    AccessoryNode *n;
    AccessoryNode * n_2;

    if (set == NULL) {
        return;
    }
    fn_1_10846C(set);

    n = set->nodes;
    for (i = 0; i < set->node_count; i++, n++) {
        if (n->flags & 1) {
            n->weight = -1.0f;
            n->flags = 0;
        } else {
            n->weight = 0.0f;
            n->flags = 1;
        }
    }

    {
        Vec3 center = {0};
        Vec3 d;
        u32 active;
        f32 maxDist;

        active = 0;
        n_2 = set->nodes;
        for (i = 0; i < set->node_count; i++, n_2++) {
            if (n_2->flags & 1) {
                active++;
                center.x += n_2->pos.x;
                center.y += n_2->pos.y;
                center.z += n_2->pos.z;
            }
        }
        center.x /= active;
        center.y /= active;
        center.z /= active;

        maxDist = 0.0f;
        n_2 = set->nodes;
        for (i = 0; i < set->node_count; i++, n_2++) {
            if (!(n_2->flags & 1)) {
                nodeset_vec_sub(&n_2->pos, &center, &d);
                if (nodeset_vec_mag(&d) > maxDist) {
                    maxDist = nodeset_vec_mag(&d);
                }
            }
        }

        n_2 = set->nodes;
        for (i = 0; i < set->node_count; i++, n_2++) {
            if (!(n_2->flags & 1)) {
                nodeset_vec_sub(&n_2->pos, &center, &d);
                n_2->weight = -nodeset_vec_mag(&d) / maxDist;
            }
        }
    }
}


void fn_1_11CD3C(Accessory *arg0) {
 u8 *fmodel;
 SkeletonJoint *model5;
 u32 i5;
 AccessoryNode *n5;
 u32 vi;
 AccessoryNode *vn;
 AccessoryNode *n2;
 u32 i2;
 u32 i6;
 AccessoryNode *n6;
 SkeletonJoint *model6;
 Vec3 dif;
 Vec3 target;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 if(!(n6->flags&1)) {
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target);
#define KK (1.0499999523162842-0.7*PPC_FABS(n6->weight))
 dif.x=(target.x-n6->pos.x)*KK;
 dif.y=0.76*(target.y-n6->pos.y);
 dif.z=(target.z-n6->pos.z)*KK;
 n6->pos.x+=dif.x;
 n6->pos.y+=dif.y;
 n6->pos.z+=dif.z;
 }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 d = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(d>0.0004f) {
 d=lbl_8006D0B4(0.0004f/d);
 n5->pos.x=target.x+dif.x*d;
 n5->pos.y=target.y+dif.y*d;
 n5->pos.z=target.z+dif.z*d;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=0.8f*(vn->pos.x-vn->prev.x);
 vn->vel.y=0.8f*(vn->pos.y-vn->prev.y);
 vn->vel.z=0.8f*(vn->pos.z-vn->prev.z);
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}
#undef KK

void fn_1_11D1FC(Accessory *obj) {
    u32 i;
    u32 j;
    AccessoryNode *b;
    AccessoryNode *a;
    u32 k;
    AccessoryNode *ba;
    u32 bj;
    AccessoryNode *blk;
    u32 bi;
    AccessoryNode *bb;
    AccessoryNode *nodes;
    u32 n;
    AccessoryNode *dst;
    u32 qi;
    AccessoryNode *g;
    AccessoryNode *p;
    AccessoryNode *quad;
    Vec3 sum;
    u32 cnt;

    if (obj == NULL) {
        return;
    }
    fn_1_10846C(obj);

    g = obj->nodes;
    for (i = 0; i < obj->node_count; i++, g++) {
        if (g->flags & 1) {
            g->weight = -1.0f;
            g->flags = 0;
            g->kind = 1;
        } else if (g->pos.x > 0.12f) {
            g->weight = 0.0f;
            g->flags = 1;
            g->kind = 0;
        } else if (g->pos.x < 0.06f && g->pos.z > 0.01f) {
            g->weight = 0.0f;
            g->flags = 1;
            g->kind = 4;
        } else if (g->pos.x < 0.06f && g->pos.z < 0.01f) {
            g->weight = 0.0f;
            g->flags = 1;
            g->kind = 5;
        } else if (g->pos.z > 0.0f) {
            g->weight = 0.0f;
            g->flags = 1;
            g->kind = 2;
        } else {
            g->weight = 0.0f;
            g->flags = 1;
            g->kind = 3;
        }
    }

    for (i = 0, a = obj->nodes; i < obj->node_count; i++, a++) {
        for (j = i + 1, b = &obj->nodes[i] + 1; j < obj->node_count; j++, b++) {
            if (a->kind > b->kind) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = obj->nodes; i < obj->node_count; i++, a++) {
        for (j = i + 1, b = a + 1; j < obj->node_count; j++, b++) {
            if (a->kind == b->kind && a->pos.x < b->pos.x) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = obj->nodes; i < obj->node_count; i++, a++) {
        for (j = i + 1, b = &obj->nodes[i] + 1; j < obj->node_count; j++, b++) {
            if (a->kind == 0 && b->kind == 0 && a->pos.z < b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (bi = 0, blk = obj->nodes; bi < obj->node_count; bi += 8, blk += 8) {
        for (bj = 0, ba = blk; bj < 8; bj++, ba++) {
            for (k = bj + 1, bb = ba + 1; k < 8; k++, bb++) {
                if (ba->kind == 1 && bb->kind == 1 && ba->pos.z < bb->pos.z) {
                    fn_1_128884(ba, bb, sizeof(AccessoryNode));
                }
            }
        }
    }

    obj->spine_count = 14;
    obj->spine = fn_1_4630(__OSCurrHeap, obj->spine_count * sizeof(AccessoryNode), "accessory.c", 8538);
    nodes = obj->spine;
    nodes[0].flags = 1;
    nodes[1].flags = 1;
    n = 0;
    dst = nodes;
    for (qi = 0, quad = obj->nodes; qi < obj->node_count; qi += 4, quad += 4) {
        if (quad->kind == 0 || quad->kind == 1) {
            {
                Vec3 zero = {0.0f, 0.0f, 0.0f};
                sum = zero;
            }
            n++;
            for (k = 0, p = quad; k < 4; k++, p++) {
                sum.x += p->pos.x;
                sum.y += p->pos.y;
                sum.z += p->pos.z;
            }
            sum.x *= 0.25f;
            sum.y *= 0.25f;
            sum.z *= 0.25f;
            dst->pos = sum;
            dst->rest = dst->pos;
            dst++;
        }
    }

    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    cnt = 0;
    for (i = 0, g = obj->nodes; i < obj->node_count; i++, g++) {
        if (g->kind == 2) {
            cnt++;
            sum.x += g->pos.x;
            sum.y += g->pos.y;
            sum.z += g->pos.z;
        }
    }
    sum.x /= cnt;
    sum.y /= cnt;
    sum.z /= cnt;
    nodes[n].rest = nodes[n].pos = sum;
    n++;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    cnt = 0;
    for (i = 0, g = obj->nodes; i < obj->node_count; i++, g++) {
        if (g->kind == 3) {
            cnt++;
            sum.x += g->pos.x;
            sum.y += g->pos.y;
            sum.z += g->pos.z;
        }
    }
    sum.x /= cnt;
    sum.y /= cnt;
    sum.z /= cnt;
    nodes[n].rest = nodes[n].pos = sum;
    n++;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    cnt = 0;
    for (i = 0, g = obj->nodes; i < obj->node_count; i++, g++) {
        if (g->kind == 4) {
            cnt++;
            sum.x += g->pos.x;
            sum.y += g->pos.y;
            sum.z += g->pos.z;
        }
    }
    sum.x /= cnt;
    sum.y /= cnt;
    sum.z /= cnt;
    nodes[n].rest = nodes[n].pos = sum;
    n++;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        sum = zero;
    }
    cnt = 0;
    for (i = 0, g = obj->nodes; i < obj->node_count; i++, g++) {
        if (g->kind == 5) {
            cnt++;
            sum.x += g->pos.x;
            sum.y += g->pos.y;
            sum.z += g->pos.z;
        }
    }
    sum.x /= cnt;
    sum.y /= cnt;
    sum.z /= cnt;
    nodes[n].rest = nodes[n].pos = sum;
    n++;

    nodes[0].weight = nodes[1].weight = 0.0f;
    for (k = 2; k < 14; k++) {
        nodes[k].weight = -1.0f;
    }
    if (n != 14) {
        OSPanic("accessory.c", 8637, "stop..");
    }

    obj->link_count = 16;
    obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 8641);
    nodes = obj->spine;
    obj->links[0].a = &nodes[0];
    obj->links[0].b = &nodes[2];
    obj->links[0].length = fn_1_1289BC(&nodes[0], &nodes[2]);
    obj->links[1].a = &nodes[1];
    obj->links[1].b = &nodes[3];
    obj->links[1].length = fn_1_1289BC(&nodes[1], &nodes[3]);
    obj->links[2].a = &nodes[2];
    obj->links[2].b = &nodes[4];
    obj->links[2].length = fn_1_1289BC(&nodes[2], &nodes[4]);
    obj->links[3].a = &nodes[3];
    obj->links[3].b = &nodes[5];
    obj->links[3].length = fn_1_1289BC(&nodes[3], &nodes[5]);
    obj->links[4].a = &nodes[4];
    obj->links[4].b = &nodes[6];
    obj->links[4].length = fn_1_1289BC(&nodes[4], &nodes[6]);
    obj->links[5].a = &nodes[5];
    obj->links[5].b = &nodes[7];
    obj->links[5].length = fn_1_1289BC(&nodes[5], &nodes[7]);
    obj->links[6].a = &nodes[6];
    obj->links[6].b = &nodes[8];
    obj->links[6].length = fn_1_1289BC(&nodes[6], &nodes[8]);
    obj->links[7].a = &nodes[7];
    obj->links[7].b = &nodes[9];
    obj->links[7].length = fn_1_1289BC(&nodes[7], &nodes[9]);
    obj->links[8].a = &nodes[8];
    obj->links[8].b = &nodes[10];
    obj->links[8].length = fn_1_1289BC(&nodes[8], &nodes[10]);
    obj->links[9].a = &nodes[9];
    obj->links[9].b = &nodes[11];
    obj->links[9].length = fn_1_1289BC(&nodes[9], &nodes[11]);
    obj->links[10].a = &nodes[10];
    obj->links[10].b = &nodes[11];
    obj->links[10].length = fn_1_1289BC(&nodes[10], &nodes[11]);
    obj->links[11].a = &nodes[10];
    obj->links[11].b = &nodes[12];
    obj->links[11].length = fn_1_1289BC(&nodes[10], &nodes[12]);
    obj->links[12].a = &nodes[11];
    obj->links[12].b = &nodes[13];
    obj->links[12].length = fn_1_1289BC(&nodes[11], &nodes[13]);
    obj->links[13].a = &nodes[12];
    obj->links[13].b = &nodes[13];
    obj->links[13].length = fn_1_1289BC(&nodes[12], &nodes[13]);
    obj->links[14].a = &nodes[10];
    obj->links[14].b = &nodes[13];
    obj->links[14].length = fn_1_1289BC(&nodes[10], &nodes[13]);
    obj->links[15].a = &nodes[11];
    obj->links[15].b = &nodes[12];
    obj->links[15].length = fn_1_1289BC(&nodes[11], &nodes[12]);
}


#define SPHERE(CX, CY, CZ, RADIUS, STRENGTH) { \
    Vec3 diffv; \
    Vec3 center; \
    SkeletonJoint *joints = arg0->owner->slots[ROB_BODY].skeleton->joints; \
    center.x = CX; center.y = CY; center.z = CZ; \
    lbl_8006DBAC(joints[1].mtx); \
    lbl_8006E1B0(&center, &center); \
    for (ki = 0, kn = arg0->spine; ki < arg0->spine_count; ki++, kn++) { \
        if (!(kn->flags & 1)) { \
            f32 r, s; \
            r = fn_1_110478_measure(&kn->pos, &center, &diffv); \
            if (r < RADIUS) { \
                s = STRENGTH / lbl_8006D0B4(r); \
                kn->pos.x = center.x + diffv.x * s; \
                kn->pos.y = center.y + diffv.y * s; \
                kn->pos.z = center.z + diffv.z * s; \
            } \
        } \
    } \
}

#define OFFSET(T, IDX) { \
    AccessoryNode *src = &arg0->spine[IDX]; \
    delta.x = src->pos.x - src->rest.x; \
    delta.y = src->pos.y - src->rest.y; \
    delta.z = src->pos.z - src->rest.z; \
    for (oi = 0, on = arg0->nodes; oi < arg0->node_count; oi++, on++) { \
        if (on->kind == T) { \
            on->pos.x = on->rest.x + delta.x; \
            on->pos.y = on->rest.y + delta.y; \
            on->pos.z = on->rest.z + delta.z; \
        } \
    } \
}

void fn_1_11DE2C(Accessory *arg0) {
    u8 *fmodel;
    AccessoryNode *fn;
    AccessoryNode *b;
    AccessoryNode *na;
    u32 ki;
    AccessoryNode *kn;
    s32 fj;
    u32 vi;
    u32 i4;
    u32 fi;
    u32 k;
    u32 i3;
    AccessoryNode *n3;
    u16 *lp;
    u32 i2;
    SkeletonJoint *model4;
    AccessoryNode *n2;
    u32 oi;
    SkeletonJoint *model3;
    AccessoryNode *jn;
    u32 i1b;
    AccessoryNode *on;
    u32 li;
    AccessoryNode *n1b;
    AccessoryNode *vn;
    u32 j;
    AccessoryNode *a;
    AccessoryNode *n1;
    u32 i1;
    AccessoryNode *nb;
    AccessoryLink *l;
    SkeletonJoint *model1;
    Vec3 delta;
    Vec3 tmp;
    f32 len;

    if (arg0 && arg0->model) {
        fn_80077B14(arg0->model);
        if (arg0->flags & 2) {
            arg0->flags &= ~2;
            model1 = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
            for (i1 = 0, n1 = arg0->nodes; i1 < arg0->node_count; i1++, n1++) {
                lbl_8006DBAC(model1->mtx);
                lbl_8006E1B0(&n1->rest, &n1->pos);
            }
            for (i1b = 0, n1b = arg0->spine; i1b < arg0->spine_count; i1b++, n1b++) {
                lbl_8006DBAC(model1->mtx);
                lbl_8006E1B0(&n1b->rest, &n1b->pos);
            }
        }
        for (i2 = 0, n2 = arg0->spine; i2 < arg0->spine_count; i2++, n2++) {
            if (!(n2->flags & 1)) {
                n2->prev = n2->pos;
                n2->pos.x += n2->vel.x;
                n2->pos.y += n2->vel.y;
                n2->pos.z += n2->vel.z;
                n2->pos.y -= 0.0013611111376020642;
                n2->vel.y -= 0.0027222224f;
            }
        }
        model3 = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
        for (i3 = 0, n3 = arg0->spine; i3 < arg0->spine_count; i3++, n3++) {
            if (n3->flags & 1) {
                lbl_8006DBAC(model3->mtx);
                lbl_8006E1B0(&n3->rest, &n3->pos);
            }
        }
        for (k = 0; k < 4; k++) {
            for (li = 0, l = arg0->links; li < arg0->link_count; li++, l++) {
                a = l->a; b = l->b;
                if (a && b) {
                    len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
                    if (len - 0.0001f > l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
                    if (len - 0.001f < l->length && li >= 10) {
                        if (a->pos.y < 0.0f) a->pos.y = 0.00001f;
                        if (b->pos.y < 0.0f) b->pos.y = 0.00001f;
                        len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
                        fn_1_110478_constrain(a, b, l, &len, &delta);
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
        model4 = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
        for (i4 = 0, na = arg0->nodes, nb = arg0->spine; i4 < 10; i4++, na += 4, nb++) {
            if (na->kind == 0 || na->kind == 1) {
                lbl_8006DBAC(model4->mtx);
                lbl_8006E1B0(&nb->rest, &tmp);
                delta.x = nb->pos.x - tmp.x;
                delta.y = nb->pos.y - tmp.y;
                delta.z = nb->pos.z - tmp.z;
                for (j = 0, jn = na; j < 4; j++, jn++) {
                    lbl_8006DBAC(model4->mtx);
                    lbl_8006E1B0(&jn->rest, &tmp);
                    jn->pos.x = tmp.x + delta.x;
                    jn->pos.y = tmp.y + delta.y;
                    jn->pos.z = tmp.z + delta.z;
                }
            }
        }
        OFFSET(2, 10)
        OFFSET(3, 11)
        OFFSET(4, 12)
        OFFSET(5, 13)
        for (vi = 0, vn = arg0->spine; vi < arg0->spine_count; vi++, vn++) {
            vn->vel.x = vn->pos.x - vn->prev.x;
            vn->vel.y = vn->pos.y - vn->prev.y;
            vn->vel.z = vn->pos.z - vn->prev.z;
            vn->vel.x *= 0.9f;
            vn->vel.z *= 0.9f;
            if (vn->vel.y > 0.0f) vn->vel.y *= 0.8f;
        }
        fmodel = fn_80077B14(arg0->model);
        lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
        for (fi = 0, fn = arg0->nodes; fi < arg0->node_count; fi++, fn++) {
            for (fj = 0, lp = (u16 *)fn; fj < fn->vertex_count; lp++, fj++) {
                fn_8006E250(&fn->pos, ((Vec3 *)(fmodel + (lp[2] << 6))));
            }
        }
    }
}
#undef SPHERE
#undef OFFSET


void fn_1_11ED0C(Accessory *obj) {
    u32 i;
    u32 j;
    u32 m;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *e;
    u32 n;
    u32 rows;
    u32 k;
    u32 c;
    AccessoryNode *p;

    if (obj != NULL) {
        fn_1_10846C(obj);

        p = obj->nodes;
        for (i = 0; i < obj->node_count; i++, p++) {
            if (p->flags & 1) {
                p->flags = 0;
                p->weight = -1.0f;
            } else {
                p->flags = 1;
                p->weight = 0.0f;
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            b = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, b++) {
                if (a->flags == 0 && b->flags != 0) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count; i++, a++) {
            b = &obj->nodes[i] + 1;
            for (j = i + 1; j < obj->node_count; j++, b++) {
                if (a->flags == b->flags && a->pos.x < b->pos.x) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, a = obj->nodes; i < 11; i++, a++) {
            for (j = i + 1, b = a + 1; j < 11; j++, b++) {
                if (a->pos.z > b->pos.z) {
                    fn_1_128884(a, b, sizeof(AccessoryNode));
                }
            }
        }

        a = obj->nodes;
        n = obj->node_count;
        for (i = 0; i < n; i++, a++) {
            if (a->flags != 0 && a[1].flags == 0) {
                break;
            }
        }
        a++;
        rows = (n - (a - obj->nodes)) / 11;

        for (k = 0; k < rows; k++, a += 11) {
            for (i = 0; i < 11; i++) {
                a[i].weight = -(f32)(k + 1) / (rows + 1);
            }
            for (i = 0, b = a; i < 11; i++, b++) {
                for (m = i + 1, e = b + 1; m < 11; m++, e++) {
                    if (b->pos.z > e->pos.z) {
                        fn_1_128884(b, e, sizeof(AccessoryNode));
                    }
                }
            }
        }

        obj->link_count = (obj->node_count / 11) * 10 + (obj->node_count / 11 - 1) * 11 + 20;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 9033);

        c = 0;
        a = obj->nodes;
        for (i = 0; i < 10; i++, a++) {
            obj->links[c].a = a;
            obj->links[c].b = a + 12;
            obj->links[c].length = fn_1_1289BC(a, (a + 12));
            c++;
        }
        a = obj->nodes;
        for (i = 0; i < 10; i++, a++) {
            obj->links[c].a = a + 1;
            obj->links[c].b = a + 11;
            obj->links[c].length = fn_1_1289BC((a + 1), (a + 11));
            c++;
        }
        a = obj->nodes;
        for (i = 0; i < obj->node_count - 1; i++, a++) {
            if ((i + 1) % 11 != 0) {
                obj->links[c].a = a;
                obj->links[c].b = a + 1;
                obj->links[c].length = fn_1_1289BC(a, (a + 1));
                c++;
            }
        }

        a = obj->nodes;
        for (i = 0; i < obj->node_count - 11; i++, a++) {
            obj->links[c].a = a;
            obj->links[c].b = a + 11;
            obj->links[c].length = fn_1_1289BC(a, (a + 11));
            c++;
        }
    }
}


void fn_1_11F250(Accessory *arg0) {
 u32 li;
 AccessoryNode *n2;
 u32 i6;
 u32 k;
 u32 vi;
 u32 i2;
 AccessoryNode *n6;
 AccessoryLink *l;
 Vec3 delta;
 AccessoryNode *vn;
 Vec3 random;
 AccessoryNode *a;
 u8 *fmodel;
 SkeletonJoint *model6;
 AccessoryNode *b;
 Vec3 push;
 Vec3 target;
 f32 len;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k=0;k<4;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 y;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 if(0.001f+len<(l->length) && li<20) fn_1_110478_constrain(a, b, l, &len, &delta);
 if((y=a->pos.y)<0.0f || b->pos.y<0.0f) {
 if(y<0.0f) a->pos.y=0.00001f;
 if(b->pos.y<0.0f) b->pos.y=0.00001f;
 len=fn_1_110478_measure(&a->pos, &b->pos, &delta);
 fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 }
 fn_1_10E3B4_sphere(arg0, 1,0.066f,0.0f,0.0f,0.122499995f,0.35f);
 fn_1_10E3B4_sphere(arg0, 7,0.0f,0.0f,0.0f,0.010201001f,0.101f);
 fn_1_10E3B4_sphere(arg0, 7,0.1f,0.0f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 7,0.2f,0.0f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 12,0.0f,0.0f,0.0f,0.010201001f,0.101f);
 fn_1_10E3B4_sphere(arg0, 12,0.1f,0.0f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 12,0.2f,0.0f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 1,0.549f,-0.642f,0.0f,0.50552106f,0.711f);
 }
 if(lbl_801A66A0%90<20) {
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target);
 push.x=n6->pos.x-target.x;
 push.y=n6->pos.y-target.y;
 push.z=n6->pos.z-target.z;
 lbl_8006D668(&push);
 n6->vel.x-=0.001f*push.x;
 n6->vel.y-=0.001f*push.y;
 n6->vel.z-=0.001f*push.z;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=0.8; vn->vel.y*=0.8; vn->vel.z*=0.8;
 vn->vel.x+=0.2*(vn->pos.x-vn->prev.x);
 vn->vel.y+=0.2*(vn->pos.y-vn->prev.y);
 vn->vel.z+=0.2*(vn->pos.z-vn->prev.z);
 vn->vel.x+=0.5*random.x; vn->vel.y+=0.5*random.y; vn->vel.z+=0.5*random.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


void fn_1_1201E4(Accessory *rope) {
    u32 i;
    u32 m;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *p;
    AccessoryNode *n;
    s32 last;
    u32 c;
    u32 j;
    AccessoryNode *q;
    u32 k;
    u32 rows;
    s32 cols;

    if (rope == NULL) {
        return;
    }
    cols = rope_columns(rope->owner, 9);
    fn_1_10846C(rope);

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        if (n->flags & 1) {
            n->flags = 0;
            n->weight = -1.0f;
        } else {
            n->flags = 1;
            n->weight = 0.0f;
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == 0 && b->flags != 0) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.x < b->pos.x) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < cols; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols; j++, b++) {
            if (a->pos.z > b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = cols, a = &rope->nodes[cols]; i < cols * 2; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols * 2; j++, b++) {
            if (a->pos.z > b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    p = rope->nodes;
    for (i = 0; i < rope->node_count; i++) {
        if (p->flags != 0 && p[1].flags == 0) {
            break;
        }
        p++;
    }
    p++;

    rows = (rope->node_count - (p - rope->nodes)) / cols;
    for (j = 0; j < rows; j++) {
        for (c = 0; c < cols; c++) {
            p[c].weight = -(f32)(j + 1) / (rows + 1);
        }
        for (c = 0, n = p; c < cols; c++, n++) {
            for (m = c + 1, q = n + 1; m < cols; m++, q++) {
                if (n->pos.z > q->pos.z) {
                    fn_1_128884(n, q, sizeof(AccessoryNode));
                }
            }
        }
        p += cols;
    }

    rows = rope->node_count / cols;
    rope->link_count = rows * ((u32)cols - 1) + (rows - 1) * cols + (cols - 1) * 2;
    rope->links = fn_1_4630(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x248F);

    last = cols - 1;
    for (i = 0, k = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + cols + 1;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a + 1;
        rope->links[k].b = a + cols;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - 1; i++, a++) {
        if ((i + 1) % cols != 0) {
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = fn_1_1289BC(a, (a + 1));
            k++;
        }
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - cols; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + (u32)cols;
        rope->links[k].length = fn_1_1289BC(a, (a + (u32)cols));
        k++;
    }
}


#define LINKFIX                                                   \
    {                                                             \
        f32 inv, r, wb, wa, fa, fb;                               \
        inv = lbl_8006D118(len, &len);                            \
        r = lbl_8006D0B4(l->length);                              \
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

static inline void fn_1_120804_drift(AccessoryNode *n, Vec3 *d, Vec3 *random) {
    psvec_scale(&n->vel, 0.8f, &n->vel);
    psvec_sub(&n->pos, &n->prev, d);
    psvec_scale_add(&n->vel, d, 0.2f, &n->vel);
    psvec_scale_add(&n->vel, random, 0.5f, &n->vel);
}


void fn_1_120804(Accessory *arg0) {

    u8 *fmodel;
    s32 cols;
    u32 k;
    s32 mode;
    u32 passes;
    u32 i;
    s32 li;
    AccessoryLink *l;
    AccessoryNode *a;
    AccessoryNode *b;
    AccessoryNode *n;
    SkeletonJoint *model;
    Vec3 delta;
    Vec3 random;
    f32 len;

    fn_1_A8EB0(20, 20);
    if (arg0 && arg0->model) {
    fmodel = fn_80077B14(arg0->model);
    cols = rope_columns(arg0->owner, 9);
    if (arg0->flags & 2) {
        arg0->flags &= ~2;
        rope_reset_nodes(arg0);
    }
    for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
        if (!(n->flags & 1)) {
            n->prev = n->pos;
            psvec_add(&n->pos, &n->vel, &n->pos);
            n->pos.y -= 0.0013611111376020642;
            n->vel.y -= 0.0027222224f;
        }
    }
    rope_pin_fixed_nodes(arg0);
    if (strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "CAR_SEL") == 0 ||
        strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "SEL_WAIT") == 0 ||
        strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "SEL_WAIT_02") == 0) {
        mode = 1;
    } else if (strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "SEL_WAIT_01") == 0) {
        f32 f = arg0->owner->slots[ROB_BODY].skeleton->motion.frame;
        if (f > 350.0f) {
            mode = 1;
        } else if (f > 30.0f) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else {
        mode = 0;
    }
    passes = (strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "SEL_DEC") == 0) ? 6 : 2;
    for (k = 0; k < passes; k++) {
        for (li = arg0->link_count - 1, l = arg0->links + arg0->link_count - 1; li >= 0; li--, l--) {
            a = l->a;
            b = l->b;
            if (a && b) {
                psvec_sub(&a->pos, &b->pos, &delta);
                len = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
                if (len - 0.0001f > l->length) LINKFIX
                if (0.001f + len < l->length && li < (cols - 1) * 2) LINKFIX
            }
        }
        if (mode == 0) {
            fn_1_10E3B4_sphere(arg0, 1, 0.115f, 0.0f, 0.0f, 0.02016400173306465f, 0.142f);
            fn_1_10E3B4_sphere(arg0, 16, 0.0f, 0.0f, 0.0f, 0.017160998657345772f, 0.131f);
            fn_1_10E3B4_sphere(arg0, 18, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
            fn_1_10E3B4_sphere(arg0, 23, 0.141f, 0.0f, 0.0f, 0.0169f, 0.13f);
            if (strcmp(fn_1_950E8(&arg0->owner->slots[ROB_BODY]), "SEL_DEC") == 0) {
                fn_1_10E3B4_sphere(arg0, 18, 0.027f, 0.0f, 0.0f, 0.016384001821279526f, 0.128f);
                fn_1_10E3B4_sphere(arg0, 23, 0.027f, 0.0f, 0.0f, 0.016384001821279526f, 0.128f);
            }
            fn_1_10E3B4_sphere(arg0, 19, 0.051f, 0.0f, 0.0f, 0.014161000959575176f, 0.119f);
            fn_1_10E3B4_sphere(arg0, 24, 0.051f, 0.0f, 0.0f, 0.014161000959575176f, 0.119f);
            fn_1_10E3B4_sphere(arg0, 19, 0.183f, 0.0f, 0.0f, 0.013225000351667404f, 0.115f);
            fn_1_10E3B4_sphere(arg0, 24, 0.183f, 0.0f, 0.0f, 0.013225000351667404f, 0.115f);
        }
    }
    if (mode != 0) {
        AccessoryNode *wn;
        s32 wi;
        if (mode == 2) {
            for (wi = 0, wn = arg0->nodes; wi < arg0->node_count; wi++, wn++) {
                Vec3 d;
                s32 m;
                f32 w1, w2;
                s32 q;
                m = wi % cols;
                w2 = 0.2f + (0.8f * m) / 9.0f;
                w1 = 0.2f + (0.8f * (cols - m)) / 9.0f;
                psvec_scale(&wn->vel, 0.8f, &wn->vel);
                psvec_sub(&wn->pos, &wn->prev, &d);
                psvec_scale_add(&wn->vel, &d, 0.2f, &wn->vel);
                wn->vel.z += w1 * (0.0012f * fn_1_10E3B4_rand());
                if (wi < arg0->node_count / 2) {
                    wn->vel.y += w1 * ((0.0038f + (0.001f * wi) / (arg0->node_count / 2)) * fn_1_10E3B4_rand() - 0.001f);
                } else {
                    wn->vel.y += w1 * ((0.0038f + (0.001f * (arg0->node_count - wi)) / (arg0->node_count / 2)) * fn_1_10E3B4_rand() - 0.001f);
                }
                q = wi / 4;
                wn->vel.x += w1 * (0.0006f * lbl_8006D188((-32768.0f + (65536.0f * ((q + lbl_801A66A0) % 39)) / 39.0f)));
                wn->vel.x += w2 * (0.0012f * fn_1_10E3B4_rand());
                if (wi < arg0->node_count / 2) {
                    wn->vel.y += w2 * ((0.0015f + (0.0005f * wi) / (arg0->node_count / 2)) * fn_1_10E3B4_rand());
                } else {
                    wn->vel.y += w2 * ((0.0015f + (0.0005f * (arg0->node_count - wi)) / (arg0->node_count / 2)) * fn_1_10E3B4_rand());
                }
                wn->vel.z -= w2 * (0.0006f * lbl_8006D188((-32768.0f + (65536.0f * ((q + lbl_801A66A0) % 29)) / 29.0f)));
            }
        } else {
            for (wi = 0, wn = arg0->nodes; wi < arg0->node_count; wi++, wn++) {
                Vec3 d;
                s32 m;
                f32 w1, w2;
                s32 q;
                m = wi % cols;
                w2 = 0.2f + (0.8f * m) / 9.0f;
                w1 = 0.2f + (0.8f * (cols - m)) / 9.0f;
                psvec_scale(&wn->vel, 0.8f, &wn->vel);
                psvec_sub(&wn->pos, &wn->prev, &d);
                psvec_scale_add(&wn->vel, &d, 0.2f, &wn->vel);
                wn->vel.x -= w1 * (0.0012f * fn_1_10E3B4_rand());
                if (wi < arg0->node_count / 2) {
                    wn->vel.y += w1 * ((0.0038f + (0.001f * wi) / (arg0->node_count / 2)) * fn_1_10E3B4_rand() - 0.001f);
                } else {
                    wn->vel.y += w1 * ((0.0038f + (0.001f * (arg0->node_count - wi)) / (arg0->node_count / 2)) * fn_1_10E3B4_rand() - 0.001f);
                }
                q = wi / 4;
                wn->vel.z += w1 * (0.0006f * lbl_8006D188((-32768.0f + (65536.0f * ((q + lbl_801A66A0) % 39)) / 39.0f)));
                wn->vel.z += w2 * (0.0012f * fn_1_10E3B4_rand());
                if (wi < arg0->node_count / 2) {
                    wn->vel.y += w2 * ((0.0015f + (0.0005f * wi) / (arg0->node_count / 2)) * fn_1_10E3B4_rand());
                } else {
                    wn->vel.y += w2 * ((0.0015f + (0.0005f * (arg0->node_count - wi)) / (arg0->node_count / 2)) * fn_1_10E3B4_rand());
                }
                wn->vel.x += w2 * (0.0006f * lbl_8006D188((-32768.0f + (65536.0f * ((q + lbl_801A66A0) % 29)) / 29.0f)));
            }
        }
    } else {
        Vec3 push;
        Vec3 target;
        Vec3 d;
        if (arg0->timer < 30) {
            model = &arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
            for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
                lbl_8006DBAC(model->mtx);
                lbl_8006E1B0(&n->rest, &target);
                psvec_sub(&n->pos, &target, &push);
                lbl_8006D668(&push);
                psvec_scale_add(&n->vel, &push, -0.001f, &n->vel);
            }
        }
        arg0->timer--;
        if (arg0->timer < 0) {
            arg0->timer = rand15() % 10 + 30;
        }
        for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
            fn_1_1286F4(&random);
            fn_1_120804_drift(n, &d, &random);
        }
    }
    fn_1_108128(arg0, cols);
    for (i = 0, k = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
        if (!(n->flags & 1)) {
            lbl_1_bss_88B50[k] = n->pos;
            if (lbl_1_bss_88B50[k].y < 0.0f) {
                lbl_1_bss_88B50[k].y = 0.0001f;
            }
            k++;
        }
    }
    lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
    for (i = 0, n = arg0->nodes; i < arg0->node_count; i++, n++) {
        f32 y;
        u32 j;
        if (n->pos.y < 0.0f) {
            y = n->pos.y;
            n->pos.y = 0.0001f;
        } else {
            y = n->pos.y;
        }
        for (j = 0; (s32)j < n->vertex_count; j++) {
            fn_8006E250(&n->pos, fmodel + (n->vertices[j] << 6));
        }
        n->pos.y = y;
    }
    }
}
#undef LINKFIX

void fn_1_122348(Accessory *obj) {
    AccessoryNode *h;
    u32 j;
    AccessoryNode *g_2;
    s32 n;
    u32 k;
    AccessoryNode *start;
    u32 rounds;
    u32 i;
    AccessoryNode *g;
    s32 num;

    if (obj == NULL) {
        return;
    }
    num = rope_columns(obj->owner, 9);
    fn_1_10846C(obj);

    k = 0;
    g = obj->nodes;
    for (; k < obj->node_count; k++, g++) {
        if (g->flags & 1) {
            g->flags = 0;
            g->weight = -1.0f;
        } else {
            g->flags = 1;
            g->weight = 0.0f;
        }
    }

    g = obj->nodes;
    for (k = 0; k < obj->node_count; k++, g++) {
        j = k + 1;
        h = &obj->nodes[k] + 1;
        for (; j < obj->node_count; j++, h++) {
            if (g->flags == 0 && h->flags != 0) {
                fn_1_128884(g, h, sizeof(AccessoryNode));
            }
        }
    }

    g = obj->nodes;
    for (k = 0; k < obj->node_count; k++, g++) {
        h = &obj->nodes[k] + 1;
        for (j = k + 1; j < obj->node_count; j++, h++) {
            if (g->flags == h->flags && g->pos.x < h->pos.x) {
                fn_1_128884(g, h, sizeof(AccessoryNode));
            }
        }
    }

    n = num;
    g = obj->nodes;
    for (k = 0; k < num; k++, g++) {
        for (j = k + 1, h = g + 1; j < num; j++, h++) {
            if (g->pos.z > h->pos.z) {
                fn_1_128884(g, h, sizeof(AccessoryNode));
            }
        }
    }
    g = obj->nodes + n;
    for (k = n; k < num * 2; k++, g++) {
        for (j = k + 1, h = g + 1; j < num * 2; j++, h++) {
            if (g->pos.z > h->pos.z) {
                fn_1_128884(g, h, sizeof(AccessoryNode));
            }
        }
    }

    start = obj->nodes;
    for (i = 0; i < obj->node_count; i++) {
        if (start->flags != 0 && start[1].flags == 0) {
            break;
        }
        start++;
    }
    start++;
    rounds = (obj->node_count - (start - obj->nodes)) / n;

    for (k = 0; k < rounds; k++) {
        for (i = 0; i < n; i++) {
            start[i].weight = -(f32)(k + 1) / (rounds + 1);
        }
        h = start;
        for (j = 0; j < n; j++, h++) {
            for (i = j + 1, g_2 = h + 1; i < n; i++, g_2++) {
                if (h->pos.z > g_2->pos.z) {
                    fn_1_128884(h, g_2, sizeof(AccessoryNode));
                }
            }
        }
        start += n;
    }
}

void fn_1_12277C(Accessory *self)
{
    s32 i;
    s32 n;
    AccessoryNode *part;
    SkeletonJoint *pool;
    u8 *tbl;

    if (self == 0) {
        return;
    }
    if (self->model == 0) {
        return;
    }
    fn_80077B14(self->model);

    if (self->flags & 2) {
        self->flags &= ~2;
        rope_reset_nodes(self);
    }

    pool = &self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]];
    n = 0;
    part = self->nodes;
    for (i = 0; i < self->node_count; i++, part++) {
        if (part->flags & 1) {
            lbl_8006DBAC(pool->mtx);
            lbl_8006E1B0(&part->rest, &part->pos);
        }
        else {
            part->pos = lbl_1_bss_88B50[n];
            n++;
        }
    }

    tbl = fn_80077B14(self->model);
    lbl_8006DBAC(self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]].mtx);
    rope_skin(self, tbl);
}

void fn_1_12295C(Accessory *rope) {
    u32 i;
    u32 m;
    AccessoryNode *b;
    AccessoryNode *a;
    AccessoryNode *p;
    AccessoryNode *n;
    s32 last;
    u32 j;
    AccessoryNode *q;
    u32 k;
    u32 rows;
    s32 cols;

    if (rope == NULL) {
        return;
    }
    cols = (rope->owner->lod == 2) ? 8 : 12;
    fn_1_10846C(rope);

    for (i = 0, n = rope->nodes; i < rope->node_count; i++, n++) {
        if (n->flags & 1) {
            n->flags = 0;
            n->weight = -1.0f;
        } else {
            n->flags = 1;
            n->weight = 0.0f;
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == 0 && b->flags != 0) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < rope->node_count; i++, a++) {
        for (j = i + 1, b = &rope->nodes[i] + 1; j < rope->node_count; j++, b++) {
            if (a->flags == b->flags && a->pos.x > b->pos.x) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, a = rope->nodes; i < cols; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols; j++, b++) {
            if (a->pos.z > b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    for (i = cols, a = &rope->nodes[cols]; i < cols * 2; i++, a++) {
        for (j = i + 1, b = a + 1; j < cols * 2; j++, b++) {
            if (a->pos.z > b->pos.z) {
                fn_1_128884(a, b, sizeof(AccessoryNode));
            }
        }
    }

    p = rope->nodes;
    for (i = 0; i < rope->node_count; i++) {
        if (p->flags != 0 && p[1].flags == 0) {
            break;
        }
        p++;
    }
    p++;

    rows = (rope->node_count - (p - rope->nodes)) / cols;
    for (j = 0; j < rows; j++) {
        for (i = 0; i < cols; i++) {
            p[i].weight = -(f32)(j + 1) / (rows + 1);
        }
        for (i = 0, n = p; i < cols; i++, n++) {
            for (m = i + 1, q = n + 1; m < cols; m++, q++) {
                if (n->pos.z > q->pos.z) {
                    fn_1_128884(n, q, sizeof(AccessoryNode));
                }
            }
        }
        p += cols;
    }

    rows = rope->node_count / cols;
    rope->link_count = rows * ((u32)cols - 1) + (rows - 1) * cols + (cols - 1) * 4;
    rope->links = fn_1_4630(__OSCurrHeap, rope->link_count * sizeof(AccessoryLink), "accessory.c", 0x279A);

    last = cols - 1;
    for (i = 0, k = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + cols + 1;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a + 1;
        rope->links[k].b = a + cols;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < last; i++, a++) {
        rope->links[k].a = a + cols;
        rope->links[k].b = a + cols + 1 + cols;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, b = rope->nodes; i < last; i++, b++) {
        rope->links[k].a = b + cols + 1;
        rope->links[k].b = b + cols + cols;
        rope->links[k].length = fn_1_1289BC(rope->links[k].a, rope->links[k].b);
        k++;
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - 1; i++, a++) {
        if ((i + 1) % cols != 0) {
            rope->links[k].a = a;
            rope->links[k].b = a + 1;
            rope->links[k].length = fn_1_1289BC(a, (a + 1));
            k++;
        }
    }
    for (i = 0, a = rope->nodes; i < rope->node_count - cols; i++, a++) {
        rope->links[k].a = a;
        rope->links[k].b = a + (u32)cols;
        rope->links[k].length = fn_1_1289BC(a, (a + (u32)cols));
        k++;
    }
}

#define lbl_8006D118(p) (lbl_8006D118)(*(p), (p))

#define BONE(r, n) ((r)->owner->slots[ROB_BODY].skeleton->joints[(n)].mtx)

#define MODELROOT(r) ((r)->owner->slots[ROB_BODY].skeleton->joints)

#define BONEID(r) (lbl_1_data_3FFBC[(r)->part])

static inline f32 sim_dot(const Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 result = mathutil_sum_of_sq_3(x, y, z);
    return result;
}

static inline void sim_pull(Accessory *r, Vec3 *anchor, Vec3 *diff) {
    SkeletonJoint *bone;
    AccessoryNode *n;
    u32 i;
    bone = &MODELROOT(r)[BONEID(r)];
    n = r->nodes;
    for (i = 0; i < r->node_count; i++, n++) {
        f32 pos_y;
        lbl_8006DBAC(bone->mtx);
        lbl_8006E1B0(&n->rest, anchor);
        diff->x = n->pos.x - anchor->x;
        pos_y = n->pos.y;
        diff->y = pos_y - anchor->y;
        diff->z = n->pos.z - anchor->z;
        lbl_8006D668(diff);
        n->vel.x -= 0.001f * diff->x;
        n->vel.y -= 0.001f * diff->y;
        n->vel.z -= 0.001f * diff->z;
    }
}

void fn_1_123050(Accessory *r) {
    Vec3 delta, noise, diff, anchor;
    f32 length;
    AccessoryLink *link;
    AccessoryNode *a, *b, *n;
    u32 i;
    u8 *bone, *vertices;
    u32 solve_iterations;
    u32 compress_count, pass, ndiv;
    f32 headx, heady, zero, leftx, rightx, chesty, arm_x, arm_y, outerx, lowx, lowy;
    f64 noise_scale, inherit, damping;

    solve_iterations = 4;
    if (r && r->model) {
    fn_80077B14(r->model);
    if (r->flags & 2) {
        r->flags &= ~2;
        rope_reset_nodes(r);
    }
    ndiv = (r->owner->lod == 2) ? 8 : 12;
    for (i = 0, n = r->nodes; i < r->node_count; i++, n++) {
        if (!(n->flags & 1)) {
            n->prev = n->pos;
            n->pos.x += n->vel.x;
            n->pos.y += n->vel.y;
            n->pos.z += n->vel.z;
            n->pos.y -= 0.0013611111376020642;
            n->vel.y -= 0.0027222224f;
        }
    }
    rope_pin_fixed_nodes(r);
    solve_iterations = (r->owner->lod == 2) ? 2 : 4;
    zero = 0.0f;
    heady = 0.082f;
    headx = 0.047f;
    leftx = -0.004f;
    rightx = 0.12f;
    chesty = -0.019f;
    compress_count = (ndiv - 1) * 4;
    for (pass = 0; pass < solve_iterations; pass++) {
        link = r->links;
        for (i = 0; i < r->link_count; i++, link++) {
            a = link->a; b = link->b;
            if (a && b) {
                length = fn_1_110478_measure(&a->pos, &b->pos, &delta);
                if (length - 0.0001f > link->length) {
                    f32 inv = lbl_8006D118(&length);
                    f32 rest = lbl_8006D0B4(link->length);
                    f64 one;
                    f32 ma, mb, sum, mass_a, mass_b;
                    one = 1.0f;
                    length = inv * (length - rest);
                    psvec_scale(&delta, length, &delta);
                    mass_a = a->weight;
                    mass_b = b->weight;
                    sum = 1.0f / (mass_a + mass_b);
                    ma = mass_a * sum;
                    mb = mass_b * sum;
                    psvec_scale_add(&a->pos, &delta, -ma, &a->pos);
                    psvec_scale_add(&b->pos, &delta, mb, &b->pos);
                }
                if (0.001f + length < link->length && i < compress_count) {
                    f32 inv = lbl_8006D118(&length);
                    f32 rest = lbl_8006D0B4(link->length);
                    f32 ma, mb, sum, one, mass_b, mass_a;
                    sum = 1.0f;
                    length = inv * (length - rest);
                    psvec_scale(&delta, length, &delta);
                    mass_a = a->weight;
                    mass_b = b->weight;
                    sum = 1.0f / (mass_a + mass_b);
                    ma = mass_a * sum;
                    mb = mass_b * sum;
                    psvec_scale_add(&a->pos, &delta, -ma, &a->pos);
                    psvec_scale_add(&b->pos, &delta, mb, &b->pos);
                }
                if ((a->pos.y < 0.0f || b->pos.y < 0.0f) &&
                    !(a->flags & 1) && !(b->flags & 1)) {
                    f32 inv;
                    f32 rest, ma, mb, sum, one, mass_b, mass_a;
                    if (a->pos.y < 0.0f) a->pos.y = 0.00001f;
                    if (b->pos.y < 0.0f) b->pos.y = 0.00001f;
                    psvec_sub(&a->pos, &b->pos, &delta);
                    length = sim_dot(&delta);
                    inv = lbl_8006D118(&length);
                    rest = lbl_8006D0B4(link->length);
                    sum = 1.0f;
                    length = inv * (length - rest);
                    psvec_scale(&delta, length, &delta);
                    mass_a = a->weight;
                    mass_b = b->weight;
                    sum = 1.0f / (mass_a + mass_b);
                    ma = mass_a * sum;
                    mb = mass_b * sum;
                    psvec_scale_add(&a->pos, &delta, -ma, &a->pos);
                    psvec_scale_add(&b->pos, &delta, mb, &b->pos);
                }
            }
        }
        fn_1_10E3B4_sphere(r, 16, headx, heady, zero, 0.010404f, 0.102f);
        fn_1_10E3B4_sphere(r, 18, leftx, zero, zero, 0.0036f, 0.06f);
        fn_1_10E3B4_sphere(r, 18, rightx, zero, zero, 0.005625f, 0.075f);
        fn_1_10E3B4_sphere(r, 19, zero, chesty, zero, 0.005625f, 0.075f);
        arm_y = -0.028f;
        arm_x = 0.265f;
        fn_1_10E3B4_sphere(r, 19, arm_x, arm_y, zero, 0.0121f, 0.11f);
        fn_1_10E3B4_sphere(r, 23, leftx, zero, zero, 0.0036f, 0.06f);
        fn_1_10E3B4_sphere(r, 23, rightx, zero, zero, 0.005625f, 0.075f);
        fn_1_10E3B4_sphere(r, 24, zero, chesty, zero, 0.005625f, 0.075f);
        fn_1_10E3B4_sphere(r, 24, arm_x, arm_y, zero, 0.0121f, 0.11f);
        outerx = 0.08f;
        fn_1_10E3B4_sphere(r, 18, outerx, zero, zero, 0.0064f, 0.08f);
        lowy = -0.025f;
        lowx = 0.138f;
        fn_1_10E3B4_sphere(r, 19, lowx, lowy, zero, 0.011024999f, 0.105f);
        fn_1_10E3B4_sphere(r, 23, outerx, zero, zero, 0.0064f, 0.08f);
        fn_1_10E3B4_sphere(r, 24, lowx, lowy, zero, 0.011024999f, 0.105f);
    }
    if (r->timer < 35) {
        sim_pull(r, &anchor, &diff);
    }
    r->timer--;
    if (r->timer < 0) {
        s32 random;
        random = rand15();
        r->timer = random % 20 + 40;
    }
    for (i = 0, n = r->nodes; i < r->node_count; i++, n++) {
        fn_1_1286F4(&noise);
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
    fn_1_108128(r, ndiv);
    vertices = fn_80077B14(r->model);
    lbl_8006DBAC(BONE(r, BONEID(r)));
    rope_skin(r, vertices);
    }
}


#undef lbl_8006D118
#undef BONE
#undef MODELROOT
#undef BONEID

/* rel/main_rel/accessory.h: inlined above */


void fn_1_1244F0(Accessory *obj) {
    AccessoryNode *p;
    u32 jRow;
    AccessoryNode *aRow;
    AccessoryNode *a4;
    AccessoryNode *bFirst;
    AccessoryNode *b2;
    u32 kRow;
    AccessoryNode *a;
    AccessoryNode *b;
    AccessoryNode *bRow;
    u32 j;
    u32 k4;
    u32 rows;
    u32 n;
    u32 i;
    AccessoryNode *g;
    f32 v;

    if (obj != NULL) {
        fn_1_10846C(obj);

        g = obj->nodes;
        for (i = 0; i < obj->node_count; i++, g++) {
            if (g->flags & 1) {
                g->flags = 0;
                g->weight = -1.0f;
            } else {
                g->flags = 1;
                g->weight = 0.0f;
            }
        }

        p = obj->nodes;
        for (i = 0; i < obj->node_count; i++, p++) {
            j = i + 1;
            b = obj->nodes + i + 1;
            for (; j < obj->node_count; j++, b++) {
                if (p->flags == 0 && b->flags != 0) {
                    fn_1_128884(p, b, sizeof(AccessoryNode));
                }
            }
        }

        p = obj->nodes;
        for (i = 0; i < obj->node_count; i++, p++) {
            b2 = obj->nodes + i + 1;
            for (j = i + 1; j < obj->node_count; j++, b2++) {
                if (p->flags == b2->flags && p->pos.x < b2->pos.x) {
                    fn_1_128884(p, b2, sizeof(AccessoryNode));
                }
            }
        }

        p = obj->nodes;
        for (i = 0; i < obj->node_count / 9; i++, p += 9) {
            for (j = 0, a4 = p; j < 9; j++, a4++) {
                for (k4 = j + 1, a = a4 + 1; k4 < 9; k4++, a++) {
                    if (a4->pos.z < a->pos.z) {
                        fn_1_128884(a4, a, sizeof(AccessoryNode));
                    }
                }
            }
        }

        for (p = obj->nodes, i = 0; i < 9; i++, p++) {
            for (j = i + 1, bFirst = p + 1; j < 9; j++, bFirst++) {
                if (p->pos.z > 0.0f && bFirst->pos.z > 0.0f && p->pos.y > bFirst->pos.y) {
                    fn_1_128884(p, bFirst, sizeof(AccessoryNode));
                } else if (p->pos.z <= 0.0f && bFirst->pos.z <= 0.0f && p->pos.y < bFirst->pos.y) {
                    fn_1_128884(p, bFirst, sizeof(AccessoryNode));
                }
            }
        }

        p = obj->nodes;
        for (i = 0; i < obj->node_count; i++, p++) {
            if (p->flags != 0 && p[1].flags == 0) {
                break;
            }
        }
        p++;
        rows = (obj->node_count - (p - obj->nodes)) / 9;

        for (i = 0; i < rows; i++, p += 9) {
            for (j = 0; j < 9; j += 3) {
                v = -(f32)(i + 1) / (rows + 1);
                p[j].weight = v;
                p[j + 1].weight = v;
                p[j + 2].weight = v;
            }
            for (aRow = p, jRow = 0; jRow < 9; jRow++, aRow++) {
                for (kRow = jRow + 1, bRow = aRow + 1; kRow < 9; kRow++, bRow++) {
                    if (aRow->pos.z > 0.0f && bRow->pos.z > 0.0f && aRow->pos.y > bRow->pos.y) {
                        fn_1_128884(aRow, bRow, sizeof(AccessoryNode));
                    } else if (aRow->pos.z <= 0.0f && bRow->pos.z <= 0.0f && aRow->pos.y < bRow->pos.y) {
                        fn_1_128884(aRow, bRow, sizeof(AccessoryNode));
                    }
                }
            }
        }

        obj->link_count = (obj->node_count / 9) * 8 + (obj->node_count / 9 - 1) * 9;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x2904);

        n = 0;
        p = obj->nodes;
        for (i = 0; i < obj->node_count - 1; i++, p++) {
            if ((i + 1) % 9 != 0) {
                obj->links[n].a = p;
                obj->links[n].b = p + 1;
                obj->links[n].length = fn_1_1289BC(p, p + 1);
                n++;
            }
        }

        p = obj->nodes;
        for (i = 0; i < obj->node_count - 9; i++, p++) {
            obj->links[n].a = p;
            obj->links[n].b = p + 9;
            obj->links[n].length = fn_1_1289BC(p, p + 9);
            n++;
        }
    }
}


void fn_1_124AD4(Accessory *arg0) {
 u32 li;
 u32 vi;
 f32 len;
 AccessoryLink *l;
 Vec3 delta;
 AccessoryNode *vn;
 u32 k;
 AccessoryNode *a;
 AccessoryNode *n2;
 u32 i2;
 u8 *fmodel;
 AccessoryNode *b;
 Vec3 random;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k=0;k<4;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 fn_1_10E3B4_sphere(arg0, 1, 0.049f, -0.016f, 0.0f, 0.006561f, 0.081f);
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=0.8; vn->vel.y*=0.8; vn->vel.z*=0.8;
 vn->vel.x+=0.2*(vn->pos.x-vn->prev.x);
 vn->vel.y+=0.2*(vn->pos.y-vn->prev.y);
 vn->vel.z+=0.2*(vn->pos.z-vn->prev.z);
 vn->vel.x+=0.5*random.x; vn->vel.y+=0.5*random.y; vn->vel.z+=0.5*random.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


/* rel/main_rel/accessory.h: inlined above */

void fn_1_1250D0(Accessory *obj) {
    u32 div;
    u32 j;
    AccessoryNode *a;
    u32 k;
    u32 rows;
    u32 i;
    u32 count;
    u32 n;
    u32 q;
    AccessoryNode *base;
    AccessoryNode *p;
    AccessoryNode *b;
    f32 num;

    if (obj != NULL) {
        fn_1_10846C(obj);

        for (i = 0, p = obj->nodes; i < obj->node_count; i++, p++) {
            if (p->flags & 1) {
                p->flags = 0;
                p->weight = -1.0f;
            } else {
                p->flags = 1;
                p->weight = 0.0f;
            }
        }

        for (i = 0, p = obj->nodes; i < obj->node_count; i++, p++) {
            for (j = i + 1, a = obj->nodes + i + 1; j < obj->node_count; j++, a++) {
                if (p->flags == 0 && a->flags != 0) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, p = obj->nodes; i < obj->node_count; i++, p++) {
            for (j = i + 1, a = obj->nodes + i + 1; j < obj->node_count; j++, a++) {
                if (p->flags == a->flags && p->pos.x < a->pos.x) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                }
            }
        }

        for (i = 0, p = obj->nodes; i < obj->node_count / 13; i++, p += 13) {
            for (j = 0, a = p; j < 13; j++, a++) {
                for (k = j + 1, b = a + 1; k < 13; k++, b++) {
                    if (a->pos.z < b->pos.z) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }

        /* first row: positive-z entries by descending y, the rest by ascending y */
        for (i = 0, p = obj->nodes; i < 13; i++, p++) {
            for (j = i + 1, a = p + 1; j < 13; j++, a++) {
                if (p->pos.z > 0.0f && a->pos.z > 0.0f && p->pos.y > a->pos.y) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                } else if (p->pos.z <= 0.0f && a->pos.z <= 0.0f && p->pos.y < a->pos.y) {
                    fn_1_128884(p, a, sizeof(AccessoryNode));
                }
            }
        }

        base = obj->nodes;
        count = obj->node_count;
        p = base;
        for (i = 0; i < count; i++) {
            if (p->flags != 0 && p[1].flags == 0) {
                break;
            }
            p++;
        }
        p++;
        rows = (count - (p - base)) / 13;
        div = rows + 1;
        for (i = 0; i < rows; i++, p += 13) {
            num = -(f32)(i + 1);
            for (j = 0; j < 13; j++) {
                p[j].weight = num / div;
            }
            for (j = 0, a = p; j < 13; j++, a++) {
                for (k = j + 1, b = a + 1; k < 13; k++, b++) {
                    if (a->pos.z > 0.0f && b->pos.z > 0.0f && a->pos.y > b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    } else if (a->pos.z <= 0.0f && b->pos.z <= 0.0f && a->pos.y < b->pos.y) {
                        fn_1_128884(a, b, sizeof(AccessoryNode));
                    }
                }
            }
        }

        q = obj->node_count / 13;
        obj->link_count = q * 12 + (q - 1) * 13;
        obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x29F7);

        n = 0;
        p = obj->nodes;
        for (i = 0; i < obj->node_count - 1; i++, p++) {
            if ((i + 1) % 13 != 0) {
                obj->links[n].a = p;
                obj->links[n].b = p + 1;
                obj->links[n].length = fn_1_1289BC(p, (p + 1));
                n++;
            }
        }

        p = obj->nodes;
        for (i = 0; i < obj->node_count - 13; n++, i++, p++) {
            obj->links[n].a = p;
            obj->links[n].b = p + 13;
            obj->links[n].length = fn_1_1289BC(p, (p + 13));
        }
    }
}


void fn_1_1256EC(Accessory *arg0) {
 u32 li;
 u32 vi;
 f32 len;
 AccessoryLink *l;
 Vec3 delta;
 AccessoryNode *vn;
 u32 k;
 AccessoryNode *a;
 AccessoryNode *n2;
 u32 i2;
 u8 *fmodel;
 AccessoryNode *b;
 Vec3 random;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k=0;k<4;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 fn_1_10E3B4_sphere(arg0, 1, 0.038f, -0.008f, 0.0f, 0.0047609997f, 0.069f);
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=0.8; vn->vel.y*=0.8; vn->vel.z*=0.8;
 vn->vel.x+=0.2*(vn->pos.x-vn->prev.x);
 vn->vel.y+=0.2*(vn->pos.y-vn->prev.y);
 vn->vel.z+=0.2*(vn->pos.z-vn->prev.z);
 vn->vel.x+=0.5*random.x; vn->vel.y+=0.5*random.y; vn->vel.z+=0.5*random.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


void fn_1_125CE8(Accessory *data) {
    u32 i;
    AccessoryNode *entry;
    f32 min_value;
    f32 max_value;
    f32 range;
    f32 value_off;
    f32 value_on;

    if (data != 0) {
        fn_1_10846C(data);

        i = 0;
        entry = data->nodes;
        value_on = -1.0f;
        value_off = 0.0f;
        while (i < data->node_count) {
            if ((entry->flags & 1) != 0) {
                entry->weight = value_on;
                entry->flags = 0;
            } else {
                entry->weight = value_off;
                entry->flags = 1;
            }
            i++;
            entry++;
        }

        entry = data->nodes;
        min_value = 100000.0f;
        max_value = -100000.0f;
        i = 0;
        while (i < data->node_count) {
            if (entry->pos.x < min_value) {
                min_value = entry->pos.x;
            }
            if (entry->pos.x > max_value) {
                max_value = entry->pos.x;
            }
            i++;
            entry++;
        }

        range = max_value - min_value;
        value_on = -1.0f;
        entry = data->nodes;
        i = 0;
        while (i < data->node_count) {
            entry->weight = value_on +
                (entry->pos.x - min_value) / range;
            i++;
            entry++;
        }
    }
}


void fn_1_125DF0(Accessory *arg0) {
 u32 i6;
 u32 vi;
 u32 i5;
 AccessoryNode *vn;
 AccessoryNode *n5;
 u32 i2;
 SkeletonJoint *model5;
 AccessoryNode *n6;
 AccessoryNode *n2;
 Vec3 random;
 SkeletonJoint *model6;
 Vec3 target2;
 Vec3 dif;
 u8 *fmodel;
 Vec3 target;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 fn_1_1286F4(&random);
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x+0.5*random.x;
 n2->pos.y+=n2->vel.y+0.5*random.y;
 n2->pos.z+=n2->vel.z+0.5*random.z;
 n2->vel.x+=random.x;
 n2->vel.y+=random.y;
 n2->vel.z+=random.z;
 }
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 f32 s;
 s=PPC_FABS(n6->weight);
 s*=s;
 if(s<0.2f) s=0.2f;
 if(s>0.98f) s=0.98f;
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target2);
 { f32 x,y,z;
 x=s*(target2.x-n6->pos.x);
 y=0.98*(target2.y-n6->pos.y);
 z=s*(target2.z-n6->pos.z);
 n6->pos.x+=x;
 n6->pos.y+=y;
 n6->pos.z+=z; }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 d = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(d>0.0004f) {
 d=lbl_8006D0B4(0.0004f/d);
 n5->pos.x=target.x+dif.x*d;
 n5->pos.y=target.y+dif.y*d;
 n5->pos.z=target.z+dif.z*d;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=0.95f*(vn->pos.x-vn->prev.x);
 vn->vel.y=0.98f*(vn->pos.y-vn->prev.y);
 vn->vel.z=0.95f*(vn->pos.z-vn->prev.z);
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


void fn_1_1262A4(Accessory *obj) {
    u32 i2;
    u32 c0;
    AccessoryNode *e0;
    AccessoryNode *nodes;
    AccessoryNode *e2;
    AccessoryNode *pc;
    AccessoryNode *front;
    AccessoryNode *back;
    AccessoryNode *src;
    u32 k;
    u32 m;
    AccessoryNode *e;
    AccessoryNode *dst;
    AccessoryNode *e3;
    AccessoryNode * ring_2;
    AccessoryNode sorted[8];
    u32 i;
    u32 ja;
    u32 jb;
    u32 g;
    u32 idx;
    f32 t;
    AccessoryNode *ring;
    AccessoryNode *pb;

    if (obj == NULL) {
        return;
    }
    fn_1_10846C(obj);

    c0 = 0;
    e0 = obj->nodes;
    for (; c0 < obj->node_count; c0++, e0++) {
        if (e0->flags & 1) {
            e0->weight = -1.0f;
            e0->flags = 0;
        } else {
            e0->weight = 0.0f;
            e0->flags = 1;
        }
    }

    /* sort by height */
    e0 = obj->nodes;
    for (c0 = 0; c0 < obj->node_count; c0++, e0++) {
        pb = &obj->nodes[c0] + 1;
        for (ja = c0 + 1; ja < obj->node_count; ja++, pb++) {
            if (e0->pos.x > pb->pos.x) {
                fn_1_128884(e0, pb, sizeof(AccessoryNode));
            }
        }
    }

    /* move the first raised pinned node to the end */
    nodes = obj->nodes;
    e2 = nodes;
    for (i = 0; i < obj->node_count; i++, e2++) {
        if (e2->pos.x > 0.05f && (e2->flags & 1)) {
            pb = e2;
            break;
        }
    }
    for (c0 = pb - nodes; c0 < obj->node_count - 1; c0++, pb++) {
        fn_1_128884(pb, (pb + 1), sizeof(AccessoryNode));
    }

    /* order each ring of eight */
    ring = obj->nodes;
    for (g = 0; g < obj->node_count / 8; g++, ring += 8) {
        for (i = 0, pb = ring; i < 8; i++, pb++) {
            jb = i + 1;
            pc = pb + 1;
            for (; jb < 8; jb++, pc++) {
                if (pb->pos.y < pc->pos.y) {
                    fn_1_128884(pb, pc, sizeof(AccessoryNode));
                }
            }
        }
        front = sorted;
        *front = ring[0];
        front++;
        back = sorted;
        back += 7;
        e = ring + 1;
        for (k = 1; k < 8; k++, e++) {
            if (e->pos.z > 0.0f) {
                *front = *e;
                front++;
            } else {
                *back = *e;
                back--;
            }
        }
        t = -(f32)g;
        dst = ring;
        src = sorted;
        for (m = 0; m < 8; m++, dst++, src++) {
            *dst = *src;
            dst->weight = t / (obj->node_count / 8 - 1);
        }
    }

    obj->link_count = 0x40;
    obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x2DF1);

    idx = 0;
    ring_2 = obj->nodes;
    for (g = 0; g < obj->node_count / 8 - 1; g++, ring_2 += 8) {
        e3 = ring_2;
        for (ja = 0; ja < 7; ja++, e3++) {
            obj->links[idx].a = e3;
            obj->links[idx].b = e3 + 1;
            obj->links[idx].length = fn_1_1289BC(e3, (e3 + 1));
            idx++;
        }
        obj->links[idx].a = &ring_2[7];
        obj->links[idx].b = ring_2;
        obj->links[idx].length = fn_1_1289BC(&ring_2[7], ring_2);
        idx++;
    }
    ring_2 = obj->nodes;
    for (g = 0; g < obj->node_count / 8 - 1; g++, ring_2 += 8) {
        e2 = ring_2;
        for (i2 = 0; i2 < 8; i2++, e2++) {
            obj->links[idx].a = e2;
            obj->links[idx].b = e2 + 8;
            obj->links[idx].length = fn_1_1289BC(e2, (e2 + 8));
            idx++;
        }
    }
}

void fn_1_126774(Accessory *arg0) {
 u32 li;
 Vec3 delta;
 u32 k2;
 u32 vi;
 u32 i2;
 Vec3 random;
 AccessoryLink *l;
 u32 i5;
 Vec3 target2;
 u32 i6;
 AccessoryNode *n5;
 AccessoryNode *n2;
 u8 *fmodel;
 Vec3 dif;
 AccessoryNode *a;
 AccessoryNode *n6;
 f32 len;
 SkeletonJoint *model5;
 SkeletonJoint *model6;
 AccessoryNode *b;
 Vec3 target;
 AccessoryNode *vn;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 fn_1_1286F4(&random);
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x+0.5*random.x;
 n2->pos.y+=n2->vel.y+0.5*random.y;
 n2->pos.z+=n2->vel.z+0.5*random.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.x+=random.x;
 n2->vel.y+=random.y;
 n2->vel.z+=random.z;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k2=0;k2<2;k2++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x, d;
 len = fn_1_110478_measure(&a->pos, &b->pos, &delta);
 if(len-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 }
 model6=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i6=0,n6=arg0->nodes;i6<arg0->node_count;i6++,n6++) {
 if(!(n6->flags&1)) {
 f32 z,y,x;
 lbl_8006DBAC(model6->mtx);
 lbl_8006E1B0(&n6->rest,&target2);
#define SS (1.0-PPC_FABS(n6->weight))
 x=0.35f*(target2.x-n6->pos.x)*SS;
 y=0.35f*(target2.y-n6->pos.y)*SS;
 z=0.35f*(target2.z-n6->pos.z)*SS;
 n6->pos.x+=x;
 n6->pos.y+=y;
 n6->pos.z+=z;
 }
 }
 model5=&arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]];
 for(i5=0,n5=arg0->nodes;i5<arg0->node_count;i5++,n5++) {
 f32 d;
 lbl_8006DBAC(model5->mtx);
 lbl_8006E1B0(&n5->rest,&target);
 d = fn_1_110478_measure(&n5->pos, &target, &dif);
 if(d>0.0004f) {
 d=lbl_8006D0B4(0.0004f/d);
 n5->pos.x=target.x+dif.x*d;
 n5->pos.y=target.y+dif.y*d;
 n5->pos.z=target.z+dif.z*d;
 n5->prev=n5->pos;
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 vn->vel.x=vn->pos.x-vn->prev.x;
 vn->vel.y=vn->pos.y-vn->prev.y;
 vn->vel.z=vn->pos.z-vn->prev.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}

#undef SS

/* rel/main_rel/accessory.h: inlined above */

void fn_1_126DE8(Accessory *obj) {
    AccessoryNode *r;
    u32 k;
    u32 edge;
    u32 i;
    u32 j;
    u32 width;
    AccessoryNode *p;
    u32 n;
    AccessoryNode *q;
    AccessoryNode *row;

    if (obj == NULL) {
        return;
    }
    if (obj->owner->character == 27) {
        width = 13;
    } else if (obj->owner->character == 4) {
        width = 15;
    } else if (obj->owner->character == 22) {
        width = 11;
    }
    fn_1_10846C(obj);

    for (i = 0, row = obj->nodes; i < obj->node_count; i++, row++) {
        if (row->flags & 1) {
            row->flags = 0;
            row->weight = -1.0f;
        } else {
            row->flags = 1;
            row->weight = 0.0f;
        }
    }

    for (i = 0, row = obj->nodes; i < obj->node_count; i++, row++) {
        for (j = i + 1, q = &obj->nodes[i] + 1; j < obj->node_count; j++, q++) {
            if (row->flags == 0 && q->flags != 0) {
                fn_1_128884(row, q, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, row = obj->nodes; i < obj->node_count; i++, row++) {
        for (j = i + 1, q = &obj->nodes[i] + 1; j < obj->node_count; j++, q++) {
            if (row->flags == q->flags && row->pos.x < q->pos.x) {
                fn_1_128884(row, q, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, row = obj->nodes; i < obj->node_count / width; i++, row += width) {
        for (j = 0, q = row; j < width; j++, q++) {
            for (k = j + 1, p = q + 1; k < width; k++, p++) {
                if (q->pos.z < p->pos.z) {
                    fn_1_128884(q, p, sizeof(AccessoryNode));
                }
            }
        }
    }

    for (i = 0, row = obj->nodes; i < width; i++, row++) {
        for (j = i + 1, q = row + 1; j < width; j++, q++) {
            if (row->pos.z > 0.0f && q->pos.z > 0.0f && row->pos.y > q->pos.y) {
                fn_1_128884(row, q, sizeof(AccessoryNode));
            } else if (row->pos.z <= 0.0f && q->pos.z <= 0.0f && row->pos.y < q->pos.y) {
                fn_1_128884(row, q, sizeof(AccessoryNode));
            }
        }
    }

    for (i = 0, p = obj->nodes; i < obj->node_count; i++, p++) {
        if (p->flags != 0 && p[1].flags == 0) {
            break;
        }
    }
    p++;
    n = (obj->node_count - (p - obj->nodes)) / width;
    for (i = 0; i < n; i++, p += width) {
        for (k = 0; k < width; k++) {
            p[k].weight = -(f32)(i + 1) / (n + 1);
        }
        for (j = 0, q = p; j < width; j++, q++) {
            for (k = j + 1, r = q + 1; k < width; k++, r++) {
                if (q->pos.z > 0.0f && r->pos.z > 0.0f && q->pos.y > r->pos.y) {
                    fn_1_128884(q, r, sizeof(AccessoryNode));
                } else if (q->pos.z <= 0.0f && r->pos.z <= 0.0f && q->pos.y < r->pos.y) {
                    fn_1_128884(q, r, sizeof(AccessoryNode));
                }
            }
        }
    }

    k = obj->node_count / width;
    obj->link_count = k * (width - 1) + (k - 1) * width;
    obj->links = fn_1_4630(__OSCurrHeap, obj->link_count * sizeof(AccessoryLink), "accessory.c", 0x2F44);

    edge = 0;
    for (i = 0, row = obj->nodes; i < obj->node_count - 1; i++, row++) {
        if ((i + 1) % width != 0) {
            obj->links[edge].a = row;
            obj->links[edge].b = row + 1;
            obj->links[edge].length = fn_1_1289BC(row, (row + 1));
            edge++;
        }
    }
    for (i = 0, q = obj->nodes; i < obj->node_count - width; i++, q++) {
        obj->links[edge].a = q;
        obj->links[edge].b = q + width;
        obj->links[edge].length = fn_1_1289BC(q, (q + width));
        edge++;
    }
}

void fn_1_12744C(Accessory *arg0) {
 u32 li;
 AccessoryLink *l;
 u32 k;
 f32 len;
 u32 vi;
 AccessoryNode *n2;
 AccessoryNode *vn;
 AccessoryNode *a;
 u32 i2;
 u8 *fmodel;
 AccessoryNode *b;
 Vec3 delta;
 Vec3 random;
 if(arg0 && arg0->model) {
 fn_80077B14(arg0->model);
 if(arg0->flags & 2) {
 arg0->flags &= ~2;
 rope_reset_nodes(arg0);
 }
 for(i2=0,n2=arg0->nodes;i2<arg0->node_count;i2++,n2++) {
 if(!(n2->flags&1)) {
 n2->prev=n2->pos;
 n2->pos.x+=n2->vel.x;
 n2->pos.y+=n2->vel.y;
 n2->pos.z+=n2->vel.z;
 n2->pos.y-=0.0013611111376020642;
 n2->vel.y-=0.0027222224f;
 }
 }rope_pin_fixed_nodes(arg0);
 for(k=0;k<4;k++) {
 for(li=0,l=arg0->links;li<arg0->link_count;li++,l++) {
 a=l->a; b=l->b;
 if(a && b) {
 f32 x, dist2;
 delta.x = a->pos.x-b->pos.x;
 delta.y = a->pos.y-b->pos.y;
 delta.z = a->pos.z-b->pos.z;
 dist2 = mathutil_sum_of_sq_3(delta.x, delta.y, delta.z);
 len=dist2;
 if(dist2-0.0001f>l->length) fn_1_110478_constrain(a, b, l, &len, &delta);
 }
 }
 if(arg0->owner->character==0x1b) {
 fn_1_10E3B4_sphere(arg0, 1, 0.057f,-0.021f,0.0f,0.010000001f,0.1f);
 fn_1_10E3B4_sphere(arg0, 1, 0.127f,-0.021f,0.0f,0.010000001f,0.1f);
 } else if(arg0->owner->character==4) {
 fn_1_10E3B4_sphere(arg0, 1, 0.057f,-0.02f,0.0f,0.021904001f,0.148f);
 fn_1_10E3B4_sphere(arg0, 1, 0.127f,-0.02f,0.0f,0.021024998f,0.145f);
 } else if(arg0->owner->character==0x16) {
 fn_1_10E3B4_sphere(arg0, 1, 0.057f,-0.008f,0.0f,0.0072250003f,0.085f);
 fn_1_10E3B4_sphere(arg0, 1, 0.127f,-0.008f,0.0f,0.0057759997f,0.076f);
 fn_1_10E3B4_sphere(arg0, 1, 2.225f,0.0f,0.0f,4.5967364f,2.144f);
 }
 }
 for(vi=0,vn=arg0->nodes;vi<arg0->node_count;vi++,vn++) {
 fn_1_1286F4(&random);
 vn->vel.x*=0.8; vn->vel.y*=0.8; vn->vel.z*=0.8;
 vn->vel.x+=0.2*(vn->pos.x-vn->prev.x);
 vn->vel.y+=0.2*(vn->pos.y-vn->prev.y);
 vn->vel.z+=0.2*(vn->pos.z-vn->prev.z);
 vn->vel.x+=0.5*random.x; vn->vel.y+=0.5*random.y; vn->vel.z+=0.5*random.z;
 }
 fmodel=fn_80077B14(arg0->model);
 lbl_8006DBAC(arg0->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[arg0->part]].mtx);
 rope_skin(arg0, fmodel);
 }
}


void fn_1_127FB8(Accessory *obj) {
    f32 value;
    u32 i;
    AccessoryNode *entry;

    if (obj != 0) {
        fn_1_10846C(obj);
        entry = obj->nodes;
        value = 0.0f;
        i = 0;
        while (i < obj->node_count) {
            if ((entry->flags & 1) != 0) {
                entry->flags = 0;
                entry->weight = value;
            } else {
                entry->flags = 1;
                entry->weight = value;
            }
            i++;
            entry++;
        }
    }
}

void fn_1_128038(Accessory *self) {
    u8 mtx[0x30];

    if (self != 0 && self->model != 0) {
        SkeletonJoint *model;
        s32 type;

        fn_80077B14(self->model);
        if (self->flags & 2) {
            AccessoryNode *item;
            u32 i;
            Rob *owner;

            self->flags &= ~2;
            owner = self->owner;
            lbl_8006DBAC(owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]].mtx);
            lbl_8006DAEC();
            item = self->nodes;
            i = 0;
            while (i < self->node_count) {
                lbl_8006DBE4();
                lbl_8006E1B0(&item->rest, &item->pos);
                i++;
                item++;
            }
            lbl_8006DC20();
        }

        model = &self->owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]];
        type = self->owner->character;
        if (type == 0x18) {
            if (strcmp(fn_1_950E8(&self->owner->slots[ROB_BODY]), "WIN_4TH") == 0) {
                lbl_8006D758();
                mathutil_mtxA_rotate_z(0x4000);
                lbl_8006DB74(mtx);
            } else {
                lbl_8006D758();
                lbl_8006DB74(mtx);
            }
        } else if (type == 6) {
            if (strcmp(fn_1_950E8(&self->owner->slots[ROB_BODY]), "WIN_1ST") == 0 &&
                lbl_1_bss_960 != 14) {
                lbl_8006D758();
                mathutil_mtxA_rotate_z(0x4000);
                lbl_8006DB74(mtx);
            } else if (strcmp(fn_1_950E8(&self->owner->slots[ROB_BODY]), "WIN_3RD") == 0) {
                lbl_8006D758();
                mathutil_mtxA_rotate_z(0x2000);
                lbl_8006DB74(mtx);
            } else {
                lbl_8006D758();
                lbl_8006DB74(mtx);
            }
        } else if (type == 1) {
            lbl_8006D758();
            lbl_8006DB74(mtx);
        }

        {
            AccessoryNode *item;
            u32 i;

            item = self->nodes;
            i = 0;
            while (i < self->node_count) {
                lbl_8006DBAC(model->mtx);
                lbl_8006DFC4(mtx);
                lbl_8006E1B0(&item->rest, &item->pos);
                i++;
                item++;
            }
        }

        type = self->owner->character;
        if (type == 0x18) {
            fn_1_108EEC(self, 1, 12, 0.082f, 0.097f, -0.023f, 0.034f);
            if (strcmp(fn_1_950E8(&self->owner->slots[ROB_BODY]), "WIN_4TH") != 0 &&
                strcmp(fn_1_950E8(&self->owner->slots[ROB_BODY]), "SEL_DEC") != 0) {
                fn_1_108EEC(self, 12, 12, 0.06f, 0.025f, 0.002f, -0.004f);
                fn_1_108EEC(self, 12, 12, 0.055f, 0.067f, 0.001f, -0.007f);
                fn_1_108EEC(self, 12, 12, 0.05f, 0.103f, 0.005f, -0.013f);
                fn_1_108EEC(self, 13, 12, 0.041f, 0.0f, 0.001f, -0.014f);
                fn_1_108EEC(self, 13, 12, 0.041f, 0.048f, 0.003f, -0.012f);
                fn_1_108EEC(self, 13, 12, 0.034f, 0.096f, 0.003f, -0.012f);
            }
        } else if (type == 6) {
            fn_1_108EEC(self, 1, 12, 0.082f, 0.097f, -0.023f, 0.034f);
            if (strcmp(fn_1_950E8(&self->owner->slots[ROB_BODY]), "WIN_1ST") != 0) {
                fn_1_108EEC(self, 12, 12, 0.06f, 0.025f, 0.002f, -0.004f);
                fn_1_108EEC(self, 12, 12, 0.055f, 0.067f, 0.001f, -0.007f);
                fn_1_108EEC(self, 12, 12, 0.05f, 0.103f, 0.005f, -0.013f);
                fn_1_108EEC(self, 13, 12, 0.041f, 0.0f, 0.001f, -0.014f);
                fn_1_108EEC(self, 13, 12, 0.041f, 0.048f, 0.003f, -0.012f);
                fn_1_108EEC(self, 13, 12, 0.034f, 0.096f, 0.003f, -0.012f);
            }
        } else if (type == 1) {
            if (lbl_1_data_3FFBC[self->part] == 11) {
                fn_1_108EEC(self, 1, 12, 0.062f, 0.097f, -0.023f, 0.034f);
                fn_1_108EEC(self, 12, 12, 0.04f, 0.025f, 0.002f, -0.004f);
                fn_1_108EEC(self, 12, 12, 0.035f, 0.067f, 0.001f, -0.007f);
                fn_1_108EEC(self, 12, 12, 0.03f, 0.103f, 0.005f, -0.013f);
                fn_1_108EEC(self, 13, 12, 0.021f, 0.0f, 0.001f, -0.014f);
                fn_1_108EEC(self, 13, 12, 0.021f, 0.048f, 0.003f, -0.012f);
                fn_1_108EEC(self, 13, 12, 0.014f, 0.096f, 0.003f, -0.012f);
            } else {
                fn_1_108EEC(self, 1, 7, 0.062f, 0.097f, -0.023f, 0.034f);
                fn_1_108EEC(self, 7, 7, 0.04f, 0.025f, 0.002f, -0.004f);
                fn_1_108EEC(self, 7, 7, 0.035f, 0.067f, 0.001f, -0.007f);
                fn_1_108EEC(self, 7, 7, 0.03f, 0.103f, 0.005f, -0.013f);
                fn_1_108EEC(self, 13, 7, 0.021f, 0.0f, 0.001f, -0.014f);
                fn_1_108EEC(self, 13, 7, 0.021f, 0.048f, 0.003f, -0.012f);
                fn_1_108EEC(self, 13, 7, 0.014f, 0.096f, 0.003f, -0.012f);
            }
        }

        {
            u8 *base;
            u8 *p;
            AccessoryNode *entry;
            int m;
            u32 n;
            Rob *owner;

            base = fn_80077B14(self->model);
            owner = self->owner;
            lbl_8006DBAC(owner->slots[ROB_BODY].skeleton->joints[lbl_1_data_3FFBC[self->part]].mtx);
            entry = self->nodes;
            n = 0;
            while (n < self->node_count) {
                p = (u8 *)entry;
                for (m = 0; m < entry->vertex_count; m++) {
                    fn_8006E250(&entry->pos, base + ((AccessoryNode *)p)->vertices[0] * 0x40);
                    p += 2;
                }
                n++;
                entry++;
            }
        }
    }
}

void fn_1_1286F4(Vec3 *out) {
    if ((lbl_801A66A0 & 0xF) == 0) {
        u32 c;
        u32 b;
        u32 a;
        f32 fx;
        f32 fy;
        f32 fz;
        f32 len;
        lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
        a = lbl_801A63C0;
        lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
        b = lbl_801A63C0;
        lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
        c = lbl_801A63C0;
        fx = -0.00019999999494757503f + 0.00039999998989515007f * ((s32)((a >> 16) & 0x7FFF) / 32767.0f);
        lbl_1_bss_88B40.x = fx;
        fy = -9.999999747378752e-05f + 0.00019999999494757503f * ((s32)((b >> 16) & 0x7FFF) / 32767.0f);
        lbl_1_bss_88B40.y = fy;
        fz = -0.00019999999494757503f + 0.00039999998989515007f * ((s32)((c >> 16) & 0x7FFF) / 32767.0f);
        lbl_1_bss_88B40.z = fz;
        len = mathutil_sum_of_sq_3(fx, fy, fz);
        if (len > 1.6000001778593287e-05f) {
            f32 s = 0.004000000189989805f / lbl_8006D0B4(len);
            lbl_1_bss_88B40.x *= s;
            lbl_1_bss_88B40.y *= s;
            lbl_1_bss_88B40.z *= s;
        }
    }
    *out = lbl_1_bss_88B40;
}

void fn_1_128884(void *arg0, void *arg1, int type) {
    u8 tmp1[0x44];
    u8 tmp2[0x0c];
    void *object;

    switch (type) {
    case 0x44: {
        fn_80008BA8(tmp1, arg0, type);
        fn_80008BA8(arg0, arg1, type);
        fn_80008BA8(arg1, tmp1, type);
        break;
    }
    case 0x0c: {
        fn_80008BA8(tmp2, arg0, type);
        fn_80008BA8(arg0, arg1, type);
        fn_80008BA8(arg1, tmp2, type);
        break;
    }
    default:
        object = fn_1_45D0(__OSCurrHeap, type, "accessory.c", 0x308d);
        fn_80008BA8(object, arg0, type);
        fn_80008BA8(arg0, arg1, type);
        fn_80008BA8(arg1, object, type);
        fn_1_46B4(__OSCurrHeap, object, "accessory.c", 0x3091);
        break;
    }
}

f32 fn_1_1289BC(const AccessoryNode *a, const AccessoryNode *b) {
    f32 dz = a->pos.z - b->pos.z;
    f32 dy = a->pos.y - b->pos.y;
    f32 dx = a->pos.x - b->pos.x;
    f32 result = mathutil_sum_of_sq_3(dx, dy, dz);
    return result;
}

f32 fn_1_1289F0(Vec3 *a, Vec3 *b, Vec3 *c) {
    Vec3 ac;
    Vec3 ab;
    f32 length;
    psvec_sub(c, a, &ac);
    psvec_sub(b, a, &ab);
    ab.x = lbl_8006D6FC(&ac, &ab);
    length = lbl_8006D0B4(mathutil_vec_dot_prod(&ac, &ac));
    return length * lbl_8006D0B4(1.0f - ab.x * ab.x);
}

f32 fn_1_128AAC(s32 exponent, f32 value) {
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

s16 fn_1_128B00(s16 value) {
    switch (value) {
    case 0:
        return 7;
    case 1:
        return 10;
    case 2:
        return 4;
    default:
        return fn_1_14D670();
    }
}

void fn_1_128B60(u8 *a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5, u8 *a6, u8 *a7, u8 *a8, u8 *a9) {
    *a0 = rand15() % 10;
    *a1 = (*a0 + 1) % 10;
    *a2 = (*a0 + 2) % 10;
    *a3 = rand15() % 10;
    *a4 = (*a3 + 1) % 10;
    *a5 = (*a3 + 2) % 10;
    *a6 = rand15() % 10;
    *a7 = (*a6 + 1) % 10;
    *a8 = (*a6 + 2) % 10;
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33cb;
    if ((lbl_801A63C0 >> 16) & 1) {
        *a2 = 15;
    }
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33cb;
    if ((lbl_801A63C0 >> 16) & 1) {
        *a5 = 15;
    }
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33cb;
    if ((lbl_801A63C0 >> 16) & 1) {
        *a8 = 15;
    }
    *a9 = rand15() % 20;
}

/* .data 405C0: the six values fn_1_128DD8 looks up */
static u8 lbl_1_data_405C0[6] = {0x24, 0x1F, 0x20, 0x21, 0x22, 0x23};

// Return the table index for a matching accessory value, or the first unused index.

u8 fn_1_128DD8(u8 value) {
    u8 *table;
    u8 index;
    u8 entry;

    table = lbl_1_data_405C0;
    for (index = 0; index < 6; index++) {
        entry = table[index];
        if (entry == value) {
            return index;
        }
    }

    return index;
}

u8 fn_1_128E10(u8 value) {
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

void fn_1_128E8C(u32 unused, FnData *data) {
    data->field_0 = 1;
    data->field_1 = 2;
    data->field_2 = 3;
    data->field_4 = 0;
    data->field_8 = lbl_801A66A0 % 255;
    data->field_9 = 1;
    data->field_f = 2;
    data->field_a = 1234;
    data->field_11 = 5;
    data->field_12 = 6;
    data->field_14 = 7;
    data->field_10 = 4;
    data->field_18 = 982;
}
