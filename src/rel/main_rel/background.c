#include "rel/main_rel/course_background.h"
#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/globals.h"
#include "fpscr.h"
#include "psvec.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/screen_effect.h"
#include "mathutil_lc.h"
#include "version.h"
// lbl_1_bss_84: .bss size 0x18, 2 refs from burner.c
#ifndef FZGX_TYPEDEF_Obj_1_bss_84_At0
#define FZGX_TYPEDEF_Obj_1_bss_84_At0
typedef struct {
    u32 unk_0;  // 5 loads, 0 stores
} Obj_1_bss_84_At0;
#endif
#ifndef FZGX_TYPEDEF_Obj_1_bss_84
#define FZGX_TYPEDEF_Obj_1_bss_84
typedef struct {
    Obj_1_bss_84_At0 *unk_0;  // 6 loads, 0 stores
    u32 unk_4;  // 1 loads, 0 stores
    u32 unk_8;  // 1 loads, 0 stores
    u32 unk_C;  // 1 loads, 0 stores
    u32 unk_10;  // 2 loads, 0 stores
    u32 unk_14;  // 2 loads, 2 stores
} Obj_1_bss_84;
#endif
extern Obj_1_bss_84 lbl_1_bss_84;

typedef struct {
    s32 type; /* 0: constant, 1: linear, otherwise Hermite */
    f32 time;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} BackgroundCurveKey;
/* the background module's per-background name-match rule: type 0 prefix, 1 exact, 2 suffix; a NULL name ends a list */
typedef struct {
    s32 type;
    const char *name;
} BackgroundNameRule;

/* one background's callbacks, indexed by background number (row 0 is empty) */
typedef struct {
    void (*unk_0)(void);
    void (*unk_4)(void);
    void (*unk_8)(void);
    void (*unk_C)(void);
    void (*unk_10)(void);
    void (*unk_14)(void);
    void (*unk_18)(void);
    s32 (*unk_1C)(u32, void *); /* name filter, see fn_1_9CF78 */
    s32 (*unk_20)(s32, struct NameEntry *);
} BackgroundHandlers;

typedef struct {
    char *name;
    s32 count;
    u8 *indices;
} BackgroundAnimModel;

typedef struct {
    u32 unk_0;
    u8 *unk_4;
    u32 unk_8;
    f32 unk_C;
} BackgroundFxKey;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    BackgroundFxKey *unk_8;
    u32 unk_C;
} BackgroundFx;
extern void *lbl_801A6410;
extern void *fn_1_4630(void *heap, u32 size, const char *file, int line);
extern void *fn_1_45D0(void *heap, u32 size, const char *file, int line);
extern void fn_1_46B4(void *heap, void *ptr, const char *file, int line);
extern s32 fn_1_465D0(char *path, s32 mode);
extern void fn_1_46DC4(char *path);
extern int sprintf(char *s, const char *format, ...);
extern u32 lbl_1_bss_384B4;
extern u32 lbl_1_bss_384B8;
extern void fn_1_17920(s32 index, s32 arg1, f32 t);
extern void fn_1_4270C(void *skeleton, u32 arg1, u32 motion);
extern void fn_1_D76F0(const f32 *pos, s32 index);
extern void fn_1_D7758(void *pos, f32 scale);
extern void fn_80007AB4(GXColor *color);
extern void lbl_8006DFC4(void *mtx);
typedef struct NameEntry NameEntry;
extern void fn_1_9D0EC(NameEntry *objects, s32 count, BackgroundNameRule *rules, s32 (*filter)(s32, NameEntry *));
extern u32 fn_1_41488(void *table, char *name);
extern void fn_1_9DB04(void);
extern s32 fn_1_3FC48(void);
extern s32 fn_1_9D230();





typedef struct {
    u8 pad[8];
    u8 *entries;
} fn_1_9D360_BurnerTable;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

typedef struct {
    u8 pad[0x1e];
    u8 count;
} Burner;

typedef struct {
    u8 pad[0x60];
} fn_1_9CD6C_GlobalState;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9C724_Vec;

typedef struct {
    u8 unk_0;
    s8 unk_1;
} Obj9C;

struct fn_1_98804_Arg0 {
    u32 unk_0;
    u32 unk_4;
};

typedef struct fn_1_9AF80_Sub {
    u8 pad_0[0x8];
    u32 unk_8;
} fn_1_9AF80_Sub;

typedef struct fn_1_9AF80_Model {
    u8 pad_0[0x8];
    fn_1_9AF80_Sub *sub;
    u32 *flags;
} fn_1_9AF80_Model;

typedef struct fn_1_9AF80_Vec {
    f32 x, y, z;
} fn_1_9AF80_Vec;

typedef struct fn_1_9AF80_Track {
    s32 cursor[4];
    u32 count;
    void *keys;
} fn_1_9AF80_Track;

typedef struct fn_1_9AF80_Anim {
    f32 start;                      /* 0x00 */
    f32 end;                        /* 0x04 */
    s32 frame[4];                   /* 0x08 */
    u32 mask;                       /* 0x18 */
    fn_1_9AF80_Track scale[3];      /* 0x1C */
    fn_1_9AF80_Track rot[3];        /* 0x64 */
    fn_1_9AF80_Track pos[3];        /* 0xAC */
    fn_1_9AF80_Track visible;       /* 0xF4 */
    fn_1_9AF80_Track alpha;         /* 0x10C */
} fn_1_9AF80_Anim;

typedef struct fn_1_9AF80_Dest {
    u8 pad_0[0x10];
    fn_1_9AF80_Vec pos;
    s16 rot[3];
    fn_1_9AF80_Vec scale;
} fn_1_9AF80_Dest;

typedef struct fn_1_9AF80_Owner {
    u8 pad_0[0x4C];
    f32 frame;
} fn_1_9AF80_Owner;

typedef struct fn_1_9AF80_Entry {
    s32 lo;
    s32 hi;
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 hold;
    s32 frame[4];
} fn_1_9AF80_Entry;

typedef struct fn_1_9AF80_List {
    u32 unk_0;
    fn_1_9AF80_Owner *owner;
    s32 count;
    fn_1_9AF80_Entry *entries;
} fn_1_9AF80_List;

typedef struct fn_1_9AF80_Obj {
    u32 flags;                      /* 0x00 */
    u32 unk_4;
    fn_1_9AF80_Model *model;        /* 0x08 */
    fn_1_9AF80_Vec pos;             /* 0x0C */
    s16 rot[3];                     /* 0x18 */
    u16 mode;                       /* 0x1E */
    fn_1_9AF80_Vec scale;           /* 0x20 */
    f32 alpha;                      /* 0x2C */
    fn_1_9AF80_Anim *anim;          /* 0x30 */
    fn_1_9AF80_Dest *dest;          /* 0x34 */
    fn_1_9AF80_List *list;          /* 0x38 */
    u32 unk_3C;
} fn_1_9AF80_Obj;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    f32 x, y, z;
} fn_1_98E18_Vec;

struct FormatTable {
    const char *fmt[44][6];
};

struct FormatEntry {
    s16 f[5];
};

struct EntryTable {
    struct FormatEntry e[44];
};

typedef s32 (*FilterCallback)(u32, void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;

typedef struct { u32 a, b, c; } BurnerResourceData;

typedef struct { u32 a, b; BurnerResourceData *data; u32 d; } BurnerSavedResource;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_D7724_Vec3Bits;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 pad_0[0x214];
    u16 unk_214;
} fn_1_9C724_Car;

typedef struct {
    u8 pad_0[0xB8];
    s32 unk_B8;
    u8 pad_BC[0x84];
    s32 unk_140;
} fn_1_9C724_Progress;

typedef struct {
    u8 unk_00[8];
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    f32 unk_14;
} Sig_fn_1_555D0_Object;

typedef s32 (*FilterCallback)(u32, void *);
extern void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset);
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(s32);
extern s32 lbl_8006D24C(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern size_t strlen(const char *str);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260();
extern s16 fn_1_3F0C8(void);
extern u8 lbl_1_bss_8E51D;
extern u8 fn_1_7B074(void);
extern s32 fn_8006FDEC(void);
extern void fn_80071718(u32);
extern void fn_800711A8(u32);
extern void fn_1_9D360(Burner *burner, fn_1_9D360_BurnerTable *table, u8 *indices);
extern Obj_1_data_2A7E0_At3C * lbl_801A66CC;
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern u32 lbl_801A63C0;
extern u32 lbl_801A66A0;
extern Obj9C lbl_1_bss_9C;
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_9D9E4(void);
extern void fn_1_102FD0(void);
extern void fn_1_9AD20(void);
extern s16 fn_1_7B054(void);
extern u32 fn_1_58C4(void);
extern void fn_1_103030(void);
extern void fn_1_9AD54(void);
extern void fn_1_103058(void);
extern void fn_1_9AD88(void);
extern void fn_1_103054(void);
extern void fn_1_9D2EC(void);
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void *archive);
extern u32 fn_80077BD4();
extern void fn_1_9CF78(void *arg0, FilterCallback arg1);
extern void fn_1_9D994(int);
extern s8 fn_1_86624(void);
extern void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *, s32);
extern void fn_1_42E74(void *object);
extern f32 fn_1_9E170(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t);
extern void lbl_8006DFE8(Fn183D28Vec3 *);
extern s32 fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
extern u32 lbl_1_bss_38460[21];
extern f32 lbl_8006DAEC(void);
extern s32 fn_1_6F84(void);
extern u32 fn_1_20A5C(void *, void *);
extern u32 fn_1_79E54(void *, void *, void *, u32, f32);
extern u32 fn_1_7A240(void *, void *, void *, void *, f32);
extern void fn_800720B0(s32 arg0);
extern void lbl_8006D1BC(s16, f32 *, f32 *);
extern u32 lbl_8006D9E8(f32, f32, f32);
extern u32 mathutil_mtxA_rotate_z(u32);
extern void GXInvalidateTexAll(void);
extern void fn_1_566EC(int enable, u8 alpha);
extern void fn_1_9CCE8(s32 arg0);
extern void fn_1_9CD6C(void *arg0, f32 arg1);
extern void fn_1_D7724(Sig_fn_1_D7724_Vec3Bits *, s32);
extern void fn_8006E250(Vec3f *, Vec3f *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(u32);
extern void lbl_8006E13C(void *);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern void lbl_8006DB30(void);
extern void fn_80072558(void);
extern void fn_1_5638C(u32 value);
extern void fn_1_5631C(const u32 *);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern u32 fn_1_56018(s32 enable);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_556B8(void *value);
extern void fn_1_553C4(void *value, void *arg);
extern void fn_1_55210(void *value);
extern void fn_1_9D3E8(void *arg0, void *arg1, void *arg2);
extern void fn_1_55678(void *value);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_80077E7C(void *);
extern u32 fn_1_5910(void);
extern s16 camera_get_mode(void);
extern u32 fn_1_8C5DC(u32 index);
extern s32 fn_1_7000(void);
extern void *fn_1_86254(int index);
extern u32 fn_1_8627C(s32 index);
extern u32 fn_1_864E8(int index);
extern u32 camera_forward_status(void);
extern u8 fn_1_12850(void);
extern u32 fn_1_1FC98(void *pos, u32 mask);
extern u32 camera_is_mode_0x0b(void);
extern void fn_8006E294(fn_1_9CCE8_Vec3 *);
extern u32 lbl_801A6D00;
extern u8 * fn_1_14F04(void);
extern void fn_1_85C58(s32 index, f32 arg1);
extern void fn_80006E10(const char *path);
extern s32 fn_1_45730(void *, void *);
extern s32 fn_1_45B2C(void *);
extern void fn_1_458A0(void *, void *, u32, u32);
extern void fn_1_45850(void *);
extern void fn_1_4247C(void *, void *, void *);
extern void fn_1_426E4(void *, void *);
extern s32 fn_1_9D93C(s32 arg0, u32 *arg1);
extern f32 fn_1_9E14C(s32 count, BackgroundCurveKey *keys, f32 t);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_555D0(Sig_fn_1_555D0_Object *);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_80077F8C(Burner *);
extern u32 fn_80077A18();

extern void fn_1_D3C00(void);
extern void fn_1_D3C04(void);
extern void fn_1_D3C58(void);
extern void fn_1_D3CF4(void);
extern void fn_1_D3DDC(void);
extern void fn_1_D3E08(void);
extern void fn_1_D3E8C(void);
extern s32 fn_1_D5C68(u32, void *);
extern s32 fn_1_D5C70(s32, NameEntry *);
extern void fn_1_D720C(void);
extern void fn_1_D7274(void);
extern void fn_1_D744C(void);
extern void fn_1_D74C4(void);
extern void fn_1_D75CC(void);
extern void fn_1_D7688(void);
extern void fn_1_D76EC(void);
extern s32 fn_1_D8F4C(u32, void *);
extern s32 fn_1_D8FC4(s32, NameEntry *);
extern void fn_1_DA7B8(void);
extern void fn_1_DA7E4(void);
extern void fn_1_DA9F0(void);
extern void fn_1_DAA34(void);
extern void fn_1_DAA58(void);
extern void fn_1_DAAC4(void);
extern void fn_1_DAAF8(void);
extern s32 fn_1_DAB5C(u32, void *);
extern s32 fn_1_DABB4(s32, NameEntry *);
extern void fn_1_DAD68(void);
extern void fn_1_DAD6C(void);
extern void fn_1_DADA8(void);
extern void fn_1_DAE24(void);
extern void fn_1_DAEF8(void);
extern void fn_1_DAEFC(void);
extern void fn_1_DAF90(void);
extern s32 fn_1_DC1B8(u32, void *);
extern s32 fn_1_DC1C0(s32, NameEntry *);
extern void fn_1_DC204(void);
extern void fn_1_DC208(void);
extern void fn_1_DC264(void);
extern void fn_1_DC268(void);
extern void fn_1_DC2F8(void);
extern void fn_1_DC33C(void);
extern void fn_1_DC3A0(void);
extern s32 fn_1_DCB9C(u32, void *);
extern s32 fn_1_DCBF4(s32, NameEntry *);
extern void fn_1_F5AAC(void);
extern void fn_1_F5AB0(void);
extern void fn_1_F5AEC(void);
extern void fn_1_F5AF0(void);
extern void fn_1_F5B38(void);
extern void fn_1_F5B3C(void);
extern void fn_1_F5B84(void);
extern s32 fn_1_F70C0(u32, void *);
extern s32 fn_1_F70C8(s32, NameEntry *);
extern void fn_1_FA6C0(void);
extern void fn_1_FA75C(void);
extern void fn_1_FA82C(void);
extern void fn_1_FA830(void);
extern void fn_1_FA854(void);
extern void fn_1_FA878(void);
extern void fn_1_FA898(void);
extern s32 fn_1_FB770(u32, void *);
extern s32 fn_1_FB798(s32, NameEntry *);
extern void fn_1_FE5E0(void);
extern void fn_1_FE5E4(void);
extern void fn_1_FE640(void);
extern void fn_1_FE644(void);
extern void fn_1_FE780(void);
extern void fn_1_FE784(void);
extern void fn_1_FE7D4(void);
extern s32 fn_1_101348(u32, void *);
extern s32 fn_1_1013A0(s32, NameEntry *);
extern void fn_1_1013C0(void);
extern void fn_1_1013C4(void);
extern void fn_1_101400(void);
extern void fn_1_101404(void);
extern void fn_1_101424(void);
extern void fn_1_101428(void);
extern void fn_1_101448(void);
extern s32 fn_1_10144C(u32, void *);
extern s32 fn_1_101454(s32, NameEntry *);
extern void fn_1_150500(void);
extern void fn_1_150518(void);
extern void fn_1_150570(void);
extern void fn_1_150574(void);
extern void fn_1_1505B4(void);
extern void fn_1_150608(void);
extern void fn_1_150650(void);
extern s32 fn_1_151764(u32, void *);
extern s32 fn_1_15176C(s32, NameEntry *);
extern void fn_1_153988(void);
extern void fn_1_15398C(void);
extern void fn_1_1539D0(void);
extern void fn_1_153A28(void);
extern void fn_1_153AAC(void);
extern void fn_1_153AB0(void);
extern void fn_1_153AF4(void);
extern s32 fn_1_1543E8(u32, void *);
extern s32 fn_1_154410(s32, NameEntry *);
extern void fn_1_1586A8(void);
extern void fn_1_1586AC(void);
extern void fn_1_158980(void);
extern void fn_1_158984(void);
extern void fn_1_15903C(void);
extern void fn_1_159040(void);
extern void fn_1_159060(void);
extern s32 fn_1_159064(u32, void *);
extern s32 fn_1_15906C(s32, NameEntry *);
extern void fn_1_15B428(void);
extern void fn_1_15B42C(void);
extern void fn_1_15B4F8(void);
extern void fn_1_15B4FC(void);
extern void fn_1_15B51C(void);
extern void fn_1_15B520(void);
extern void fn_1_15B540(void);
extern s32 fn_1_15B698(u32, void *);
extern s32 fn_1_15B70C(s32, NameEntry *);
extern char lbl_1_data_1E968[];
extern char lbl_1_data_1E974[];
extern char lbl_1_data_1E980[];
extern char lbl_1_data_1E98C[];
extern char lbl_1_data_1E998[];
extern char lbl_1_data_1E9A4[];
extern char lbl_1_data_1E9B0[];
extern char lbl_1_data_1E9BC[];
extern char lbl_1_data_1E9C8[];
extern char lbl_1_data_1E9D4[];
extern char lbl_1_data_1E9E0[];
extern char lbl_1_data_1E9EC[];
extern char lbl_1_data_1E9F8[];
extern char lbl_1_data_1EA04[];
extern char lbl_1_data_1EA10[];
extern char lbl_1_data_1EA1C[];
extern char lbl_1_data_1EA34[];
extern char lbl_1_data_1EA40[];
extern char lbl_1_data_1EA4C[];
extern char lbl_1_data_1EA58[];
extern char lbl_1_data_1EA64[];
extern char lbl_1_data_1ED48[];
extern char lbl_1_data_1ED54[];
extern char lbl_1_data_1ED60[];
extern char lbl_1_data_1ED6C[];
extern char lbl_1_data_1ED78[];
extern char lbl_1_data_1ED84[];
extern char lbl_1_data_1ED90[];
extern char lbl_1_data_1ED9C[];
extern char lbl_1_data_1EDA8[];
extern char lbl_1_data_1EDB4[];
extern char lbl_1_data_1EDC0[];
extern char lbl_1_data_1EDCC[];
extern char lbl_1_data_1EDD8[];
extern char lbl_1_data_1EDE4[];
extern char lbl_1_data_1EDF0[];
extern char lbl_1_data_1EDFC[];
extern char lbl_1_data_1EE08[];
extern char lbl_1_data_1EE14[];
extern char lbl_1_data_1EE20[];
extern char lbl_1_data_1EE2C[];
extern char lbl_1_data_1EE38[];

static BackgroundNameRule lbl_1_data_2A10C[] = {
    {1, "OCE_LIGHTMAP_A"},
    {1, "OCE_WAVE_PAT_B"},
    {0, "OCE_NAMI_"},
    {0, "OCN_POOL"},
    {0, "BIGBLUE_RENZ_FREA01"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A1AC[] = {
    {2, "_ltmp"},
    {2, "_ltmp2"},
    {0, "OCE_CASCADE_"},
    {0, "OCE_C27_CASCADE"},
    {0, "OCN_POOL"},
    {0, "CUBE_GATE_A_LOD"},
    {0, "CUBE_B_A_LOD"},
    {0, "CUBE_D_A_LOD"},
    {0, "BIGBLUE_SUN01"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A200[] = {
    {1, "___"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A2AC[] = {
    {0, "PATLAMP_A"},
    {0, "PATLAMP_B"},
    {0, "PATLAMP_C"},
    {0, "PATLAMP_D"},
    {0, "BNS_SKY_KUMO_"},
    {0, "LIG_GROUND_A"},
    {0, "C08_RAINROAD"},
    {0, "C09_RAINROAD"},
    {0, "C23_RAINROAD"},
    {0, "C34_RAINROAD"},
    {0, "REPAIRPOINT"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A30C[] = {
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A31C[] = {
    {0, "FLAG"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A35C[] = {
    {1, "FOR_EFF_HA01"},
    {0, "FOR_RENZ_FREA"},
    {0, "FOR_EFF_GRNLIG"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A384[] = {
    {0, "FOR_SUN"},
    {0, "PATLAMP_A"},
    {0, "PATLAMP_B"},
    {0, "PATLAMP_C"},
    {0, "PATLAMP_D"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A3B4[] = {
    {1, "___"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A3CC[] = {
    {0, "S_SHIP"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A41C[] = {
    {1, "SAN_WAVE_PAT_M"},
    {1, "SAN_WAVE_PAT_S"},
    {1, "GOROFRAG_vtx"},
    {1, "GOROFRAG2_vtx"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A444[] = {
    {0, "PATLAMP_A"},
    {0, "PATLAMP_B"},
    {0, "PATLAMP_C"},
    {0, "PATLAMP_D"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A46C[] = {
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A474[] = {
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A484[] = {
    {0, "DICE"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A49C[] = {
    {0, "COIN"},
    {0, "DICE"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A4E8[] = {
    {1, "MET_COMET02"},
    {1, "EFF_ROCKFIRE_A_R2S1"},
    {1, "EFF_ROCKFIRE_B_R2S1"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A518[] = {
    {0, "MET_BIGSTAR01"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A528[] = {
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A580[] = {
    {0, "PATLAMP_A"},
    {0, "PATLAMP_B"},
    {0, "PATLAMP_C"},
    {0, "PATLAMP_D"},
    {0, "ELV_TOP"},
    {0, "ELV_COLONY"},
    {0, "ELV_TOWERBASE01_A_LOD"},
    {0, "ELV_CARGO01_A_LOD"},
    {0, "ELV_BOX01_A_LOD"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A5DC[] = {
    {0, "WINDOW01"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A62C[] = {
    {0, "WINDOW01"},
    {0, "SEARCH01"},
    {0, "SEARCH_ARM01"},
    {0, "SEARCH_ARM02"},
    {0, "SCAMPOINT01"},
    {0, "FLASH01"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A664[] = {
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A674[] = {
    {0, "CUBE"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A6C0[] = {
    {0, "FTV_LOGO"},
    {1, "FTV_RING"},
    {1, "FTV_RING_F"},
    {0, "FTV_EARTH"},
    {1, "FTV_RING_T"},
    {3, NULL},
};
static BackgroundNameRule lbl_1_data_2A774[] = {
    {0, "CARDISP"},
    {0, "GALDISP"},
    {0, "WINNER01"},
    {0, "WINNER02"},
    {0, "WINNER03"},
    {0, "WINNER04"},
    {0, "HYOUSYOUSPOT"},
    {0, "HYOUSYOU"},
    {0, "MUT_GROUND"},
    {0, "MUT_STARS"},
    {0, "MUT_CITY_LIGHTS"},
    {3, NULL},
};
Obj_1_data_2A7E0 lbl_1_data_2A7E0 __attribute__((aligned(32))) = {0, {0x80, 0x80, 0x80, 0x00}};
BackgroundColor lbl_1_data_2A884[21] = {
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
char *lbl_1_data_2A8D8[21] = {
    lbl_1_data_1E968,
    lbl_1_data_1E974,
    lbl_1_data_1E980,
    lbl_1_data_1E98C,
    lbl_1_data_1E998,
    lbl_1_data_1E9A4,
    lbl_1_data_1E9B0,
    lbl_1_data_1E9BC,
    lbl_1_data_1E9C8,
    lbl_1_data_1E9D4,
    lbl_1_data_1E9E0,
    lbl_1_data_1E9EC,
    lbl_1_data_1E9F8,
    lbl_1_data_1EA04,
    lbl_1_data_1EA10,
    lbl_1_data_1EA1C,
    lbl_1_data_1EA34,
    lbl_1_data_1EA40,
    lbl_1_data_1EA4C,
    lbl_1_data_1EA58,
    lbl_1_data_1EA64,
};
char *lbl_1_data_2A92C[21] = {
    lbl_1_data_1ED48,
    lbl_1_data_1ED54,
    lbl_1_data_1ED60,
    lbl_1_data_1ED6C,
    lbl_1_data_1ED78,
    lbl_1_data_1ED84,
    lbl_1_data_1ED90,
    lbl_1_data_1ED9C,
    lbl_1_data_1EDA8,
    lbl_1_data_1EDB4,
    lbl_1_data_1EDC0,
    lbl_1_data_1EDCC,
    lbl_1_data_1EDD8,
    lbl_1_data_1EDE4,
    lbl_1_data_1EDF0,
    lbl_1_data_1EDFC,
    lbl_1_data_1EE08,
    lbl_1_data_1EE14,
    lbl_1_data_1EE20,
    lbl_1_data_1EE2C,
    lbl_1_data_1EE38,
};
char *lbl_1_data_2AA24[22] = {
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
char *lbl_1_data_2AB54[22] = {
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
BackgroundHandlers lbl_1_data_2ABAC[22] = {
    {0},
    {fn_1_1013C0, fn_1_1013C4, fn_1_101400, fn_1_101404, fn_1_101424, fn_1_101428, fn_1_101448, fn_1_10144C, fn_1_101454},
    {fn_1_DAD68, fn_1_DAD6C, fn_1_DADA8, fn_1_DAE24, fn_1_DAEF8, fn_1_DAEFC, fn_1_DAF90, fn_1_DC1B8, fn_1_DC1C0},
    {fn_1_DAD68, fn_1_DAD6C, fn_1_DADA8, fn_1_DAE24, fn_1_DAEF8, fn_1_DAEFC, fn_1_DAF90, fn_1_DC1B8, fn_1_DC1C0},
    {fn_1_DA7B8, fn_1_DA7E4, fn_1_DA9F0, fn_1_DAA34, fn_1_DAA58, fn_1_DAAC4, fn_1_DAAF8, fn_1_DAB5C, fn_1_DABB4},
    {fn_1_DA7B8, fn_1_DA7E4, fn_1_DA9F0, fn_1_DAA34, fn_1_DAA58, fn_1_DAAC4, fn_1_DAAF8, fn_1_DAB5C, fn_1_DABB4},
    {fn_1_D3C00, fn_1_D3C04, fn_1_D3C58, fn_1_D3CF4, fn_1_D3DDC, fn_1_D3E08, fn_1_D3E8C, fn_1_D5C68, fn_1_D5C70},
    {fn_1_D3C00, fn_1_D3C04, fn_1_D3C58, fn_1_D3CF4, fn_1_D3DDC, fn_1_D3E08, fn_1_D3E8C, fn_1_D5C68, fn_1_D5C70},
    {fn_1_D720C, fn_1_D7274, fn_1_D744C, fn_1_D74C4, fn_1_D75CC, fn_1_D7688, fn_1_D76EC, fn_1_D8F4C, fn_1_D8FC4},
    {fn_1_D720C, fn_1_D7274, fn_1_D744C, fn_1_D74C4, fn_1_D75CC, fn_1_D7688, fn_1_D76EC, fn_1_D8F4C, fn_1_D8FC4},
    {fn_1_DC204, fn_1_DC208, fn_1_DC264, fn_1_DC268, fn_1_DC2F8, fn_1_DC33C, fn_1_DC3A0, fn_1_DCB9C, fn_1_DCBF4},
    {fn_1_F5AAC, fn_1_F5AB0, fn_1_F5AEC, fn_1_F5AF0, fn_1_F5B38, fn_1_F5B3C, fn_1_F5B84, fn_1_F70C0, fn_1_F70C8},
    {fn_1_F5AAC, fn_1_F5AB0, fn_1_F5AEC, fn_1_F5AF0, fn_1_F5B38, fn_1_F5B3C, fn_1_F5B84, fn_1_F70C0, fn_1_F70C8},
    {fn_1_FA6C0, fn_1_FA75C, fn_1_FA82C, fn_1_FA830, fn_1_FA854, fn_1_FA878, fn_1_FA898, fn_1_FB770, fn_1_FB798},
    {fn_1_FE5E0, fn_1_FE5E4, fn_1_FE640, fn_1_FE644, fn_1_FE780, fn_1_FE784, fn_1_FE7D4, fn_1_101348, fn_1_1013A0},
    {fn_1_153988, fn_1_15398C, fn_1_1539D0, fn_1_153A28, fn_1_153AAC, fn_1_153AB0, fn_1_153AF4, fn_1_1543E8, fn_1_154410},
    {fn_1_150500, fn_1_150518, fn_1_150570, fn_1_1505B4, fn_1_150574, fn_1_150608, fn_1_150650, fn_1_151764, fn_1_15176C},
    {fn_1_1013C0, fn_1_1013C4, fn_1_101400, fn_1_101404, fn_1_101424, fn_1_101428, fn_1_101448, fn_1_10144C, fn_1_101454},
    {fn_1_1013C0, fn_1_1013C4, fn_1_101400, fn_1_101404, fn_1_101424, fn_1_101428, fn_1_101448, fn_1_10144C, fn_1_101454},
    {fn_1_1586A8, fn_1_1586AC, fn_1_158980, fn_1_158984, fn_1_15903C, fn_1_159040, fn_1_159060, fn_1_159064, fn_1_15906C},
    {fn_1_15B428, fn_1_15B42C, fn_1_15B4F8, fn_1_15B4FC, fn_1_15B51C, fn_1_15B520, fn_1_15B540, fn_1_15B698, fn_1_15B70C},
    {0},
};
char *lbl_1_data_2AF74[22] = {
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
u32 lbl_1_data_2AFCC[22] = {
    0x0, 0x4, 0x202C0, 0x202C0, 0x18B0, 0x18B0, 0xFD80, 0xFD80, 0x1C60, 0x1C60, 0x226C, 0x764, 0x764, 0x174, 0x1B1E8, 0x1704, 0x2748, 0x4, 0x4, 0x157CC, 0x128, 0x0,
};
BackgroundNameRule *lbl_1_data_2B024[22] = {
    NULL,
    lbl_1_data_2A30C,
    lbl_1_data_2A3B4,
    lbl_1_data_2A3B4,
    lbl_1_data_2A10C,
    lbl_1_data_2A10C,
    lbl_1_data_2A200,
    lbl_1_data_2A200,
    lbl_1_data_2A41C,
    lbl_1_data_2A41C,
    lbl_1_data_2A35C,
    lbl_1_data_2A46C,
    lbl_1_data_2A46C,
    lbl_1_data_2A484,
    lbl_1_data_2A4E8,
    lbl_1_data_2A5DC,
    lbl_1_data_2A528,
    lbl_1_data_2A30C,
    lbl_1_data_2A30C,
    lbl_1_data_2A664,
    lbl_1_data_2A6C0,
    NULL,
};
BackgroundNameRule *lbl_1_data_2B07C[22] = {
    NULL,
    lbl_1_data_2A31C,
    lbl_1_data_2A3CC,
    lbl_1_data_2A3CC,
    lbl_1_data_2A1AC,
    lbl_1_data_2A1AC,
    lbl_1_data_2A2AC,
    lbl_1_data_2A2AC,
    lbl_1_data_2A444,
    lbl_1_data_2A444,
    lbl_1_data_2A384,
    lbl_1_data_2A474,
    lbl_1_data_2A474,
    lbl_1_data_2A49C,
    lbl_1_data_2A518,
    lbl_1_data_2A62C,
    lbl_1_data_2A580,
    lbl_1_data_2A31C,
    lbl_1_data_2A31C,
    lbl_1_data_2A674,
    lbl_1_data_2A774,
    NULL,
};
u8 lbl_1_data_2B0D4[0x70] = {
    0x08, 0x01, 0x01, 0x01, 0x01, 0x0F, 0x02, 0x02, 0x06, 0x06, 0x0A, 0x0A, 0x06, 0x02, 0x04, 0x0B,
    0x0D, 0x0B, 0x0B, 0x0E, 0x0E, 0x0F, 0x10, 0x06, 0x10, 0x08, 0x08, 0x04, 0x13, 0x0D, 0x08, 0x0F,
    0x0E, 0x02, 0x06, 0x0A, 0x11, 0x12, 0x09, 0x0D, 0x05, 0x07, 0x03, 0x01, 0x0C, 0x13, 0x00, 0x00,
    0x00, 0x14, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
u8 lbl_1_data_2B144[0x18] = {
    0x00, 0x01, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0C, 0x0D, 0x01, 0x00, 0x00, 0x00,
};
char *lbl_1_data_2B2B8[111] = {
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
char *lbl_1_data_2BD54[111][6] = {
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Twist Road", BG_LANG("GER", "Twist Road"), BG_LANG("FRE", "Twist Road"), BG_LANG("SPA", "Twist Road"), BG_LANG("ITA", "Twist Road"), "\203c\203C\203X\203g\203\215\201[\203h"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Serial Gaps", BG_LANG("GER", "Serial Gaps"), BG_LANG("FRE", "Serial Gaps"), BG_LANG("SPA", "Serial Gaps"), BG_LANG("ITA", "Serial Gaps"), "\203V\203\212\203A\203\213\203M\203\203\203b\203v"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Multiplex", BG_LANG("GER", "Multiplex"), BG_LANG("FRE", "Multiplex"), BG_LANG("SPA", "Multiplex"), BG_LANG("ITA", "Multiplex"), "\203}\203\213\203`\203v\203\214\203b\203N\203X"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Aero Dive", BG_LANG("GER", "Aero Dive"), BG_LANG("FRE", "Aero Dive"), BG_LANG("SPA", "Aero Dive"), BG_LANG("ITA", "Aero Dive"), "\203G\203A\203\215\203_\203C\203u"},
    {"Loop Cross", BG_LANG("GER", "Loop Cross"), BG_LANG("FRE", "Loop Cross"), BG_LANG("SPA", "Loop Cross"), BG_LANG("ITA", "Loop Cross"), "\203\213\201[\203v\203N\203\215\203X"},
    {"Half Pipe", BG_LANG("GER", "Half Pipe"), BG_LANG("FRE", "Half Pipe"), BG_LANG("SPA", "Half Pipe"), BG_LANG("ITA", "Half Pipe"), "\203n\201[\203t\203p\203C\203v"},
    {"Intersection", BG_LANG("GER", "Intersection"), BG_LANG("FRE", "Intersection"), BG_LANG("SPA", "Intersection"), BG_LANG("ITA", "Intersection"), "\203C\203\223\203^\201[\203Z\203N\203V\203\207\203\223"},
    {"Mobius Ring", BG_LANG("GER", "Mobius Ring"), BG_LANG("FRE", "Mobius Ring"), BG_LANG("SPA", "Mobius Ring"), BG_LANG("ITA", "Mobius Ring"), "\203\201\203r\203E\203X\203\212\203\223\203O"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Long Pipe", BG_LANG("GER", "Long Pipe"), BG_LANG("FRE", "Long Pipe"), BG_LANG("SPA", "Long Pipe"), BG_LANG("ITA", "Long Pipe"), "\203\215\203\223\203O\203p\203C\203v"},
    {"Drift Highway", BG_LANG("GER", "Drift Highway"), BG_LANG("FRE", "Drift Highway"), BG_LANG("SPA", "Drift Highway"), BG_LANG("ITA", "Drift Highway"), "\203h\203\212\203t\203g\203n\203C\203E\203F\203C"},
    {"Cylinder Knot", BG_LANG("GER", "Cylinder Knot"), BG_LANG("FRE", "Cylinder Knot"), BG_LANG("SPA", "Cylinder Knot"), BG_LANG("ITA", "Cylinder Knot"), "\203V\203\212\203\223\203_\201[\203m\203b\203g"},
    {"Split Oval", BG_LANG("GER", "Split Oval"), BG_LANG("FRE", "Split Oval"), BG_LANG("SPA", "Split Oval"), BG_LANG("ITA", "Split oval"), "\203X\203v\203\212\203b\203g\203I\201[\203o\203\213"},
    {"Undulation", BG_LANG("GER", "Undulation"), BG_LANG("FRE", "Undulation"), BG_LANG("SPA", "Undulation"), BG_LANG("ITA", "Undulation"), "\203A\203\223\203f\203\205\203\214\201[\203V\203\207\203\223"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Dragon Slope", BG_LANG("GER", "Dragon Slope"), BG_LANG("FRE", "Dragon Slope"), BG_LANG("SPA", "Dragon Slope"), BG_LANG("ITA", "Dragon Slope"), "\203h\203\211\203S\203\223\203X\203\215\201[\203v"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Trident", BG_LANG("GER", "Trident"), BG_LANG("FRE", "Trident"), BG_LANG("SPA", "Trident"), BG_LANG("ITA", "Trident"), "\203g\203\211\203C\203f\203\223\203g"},
    {"Lateral Shift", BG_LANG("GER", "Lateral Shift"), BG_LANG("FRE", "Lateral Shift"), BG_LANG("SPA", "Lateral Shift"), BG_LANG("ITA", "Lateral Shift"), "\203\211\203e\203\211\203\213\203V\203t\203g"},
    {"Surface Slide", BG_LANG("GER", "Surface Slide"), BG_LANG("FRE", "Surface Slide"), BG_LANG("SPA", "Surface Slide"), BG_LANG("ITA", "Surface Slide"), "\203T\201[\203t\203F\203X\203X\203\211\203C\203h"},
    {"Ordeal", BG_LANG("GER", "Ordeal"), BG_LANG("FRE", "Ordeal"), BG_LANG("SPA", "Ordeal"), BG_LANG("ITA", "Ordeal"), "\203I\201[\203f\203B\201[\203\213"},
    {"Slim-line Slits", BG_LANG("GER", "Slim-line Slits"), BG_LANG("FRE", "Slim-line Slits"), BG_LANG("SPA", "Slim-line Slits"), BG_LANG("ITA", "Slim-line Slits"), "\203X\203\212\203\200\203\211\203C\203\223\203X\203\212\203b\203g"},
    {"Double Branches", BG_LANG("GER", "Double Branches"), BG_LANG("FRE", "Double Branches"), BG_LANG("SPA", "Double Branches"), BG_LANG("ITA", "Double Branches"), "\203_\203u\203\213\203u\203\211\203\223\203`"},
    {"---", "---", "---", "---", "---", "\226\242\222\350"},
    {"Screw Drive", BG_LANG("GER", "Screw Drive"), BG_LANG("FRE", "Screw Drive"), BG_LANG("SPA", "Screw Drive"), BG_LANG("ITA", "Screw Drive"), "\203X\203N\203\212\203\205\201[\203h\203\211\203C\203u"},
    {"Meteor Stream", BG_LANG("GER", "Meteor Stream"), BG_LANG("FRE", "Meteor Stream"), BG_LANG("SPA", "Meteor Stream"), BG_LANG("ITA", "Meteor Stream"), "\203\201\203e\203I\203X\203g\203\212\201[\203\200"},
    {"Cylinder Wave", BG_LANG("GER", "Cylinder Wave"), BG_LANG("FRE", "Cylinder Wave"), BG_LANG("SPA", "Cylinder Wave"), BG_LANG("ITA", "Cylinder Wave"), "\203V\203\212\203\223\203_\201[\203E\203F\201[\203u"},
    {"Thunder Road", BG_LANG("GER", "Thunder Road"), BG_LANG("FRE", "Thunder Road"), BG_LANG("SPA", "Thunder Road"), BG_LANG("ITA", "Thunder Road"), "\203T\203\223\203_\201[\203\215\201[\203h"},
    {"Spiral", BG_LANG("GER", "Spiral"), BG_LANG("FRE", "Spiral"), BG_LANG("SPA", "Spiral"), BG_LANG("ITA", "Spiral"), "\203X\203p\203C\203\211\203\213"},
    {"Sonic Oval", BG_LANG("GER", "Sonic Oval"), BG_LANG("FRE", "Sonic Oval"), BG_LANG("SPA", "Sonic Oval"), BG_LANG("ITA", "Sonic Oval"), "\203\\\203j\203b\203N\203I\201[\203o\203\213"},
    {"Sonic Oval", BG_LANG("GER", "Sonic Oval"), BG_LANG("FRE", "Sonic Oval"), BG_LANG("SPA", "Sonic Oval"), BG_LANG("ITA", "Sonic Oval"), "\203\\\203j\203b\203N\203I\201[\203o\203\213"},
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
static u8 lbl_1_data_2C7BC[4] = {0x01, 0x02, 0x03, 0x04};
static u8 lbl_1_data_2C7C0[36] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23};
static u8 lbl_1_data_2C7E4[4] = {0x00, 0x01, 0x02, 0x00};
static u8 lbl_1_data_2C7E8[8] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x00};
static u8 lbl_1_data_2C7F0[8] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
static BackgroundAnimModel lbl_1_data_2C830[5] = {
    {"BIGFISH01", 3, lbl_1_data_2C7BC},
    {"WORM", 9, lbl_1_data_2C7C0},
    {"KING_COBRA", 0, lbl_1_data_2C7E4},
    {"SAND_FISH", 1, lbl_1_data_2C7E8},
    {"SAND_BIRD", 1, lbl_1_data_2C7F0},
};
static u8 lbl_1_data_2C86C[4] = {0, 0, 0, 0};
static BackgroundFxKey lbl_1_data_2C870[1] = {
    {0, lbl_1_data_2C86C, 1, 900.0f},
};
static BackgroundFx lbl_1_data_2C880 = {0x102, 1, lbl_1_data_2C870, 0};
static BackgroundFxKey lbl_1_data_2C890[1] = {
    {0, lbl_1_data_2C86C, 1, 400.0f},
};
static BackgroundFx lbl_1_data_2C8A0 = {0x102, 1, lbl_1_data_2C890, 0};
static BackgroundFxKey lbl_1_data_2C8B0[1] = {
    {0, lbl_1_data_2C86C, 1, 200.0f},
};
static BackgroundFx lbl_1_data_2C8C0 = {0x102, 1, lbl_1_data_2C8B0, 0};
static BackgroundFxKey lbl_1_data_2C8D0[2] = {
    {0, lbl_1_data_2C86C, 1, 1000.0f},
    {0, lbl_1_data_2C86C, 0, 500.0f},
};
static BackgroundFx lbl_1_data_2C8F0 = {0x3, 2, lbl_1_data_2C8D0, 0};
BackgroundFog lbl_1_data_2C900 = {0, 0, 0.0f, 0.0f};
BackgroundFog lbl_1_data_2C910[37] = {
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

Vec lbl_1_bss_6EA10[4];
u32 lbl_1_bss_6EA40[4];
u32 lbl_1_bss_6EA50;
u32 lbl_1_bss_6EA54;
BackgroundFx lbl_1_bss_6EA58;
BackgroundFx lbl_1_bss_6EA68;
u32 lbl_1_bss_6EA78;
u32 lbl_1_bss_6EA7C;

extern void fn_1_55A84(void (*callback)(void), void *arg0, void *arg1, void *arg2);

static inline s32 rand(void)
{
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

static inline void srand(u32 seed)
{
    lbl_801A63C0 = seed ^ 0xCAE87FB5;
}

static inline Vec vec_zero(void)
{
    Vec v = {0.0f, 0.0f, 0.0f};
    return v;
}

void fn_1_9A1E8(void)
{
    s16 index = lbl_1_data_2A7E0.unk_0;
    Obj_1_data_2A7E0_At3C *s3c = lbl_1_data_2A7E0.unk_3C;
    u32 seed = lbl_1_data_2A7E0.unk_40;
    u32 s78 = lbl_1_data_2A7E0.unk_78;
    u32 s7c = lbl_1_data_2A7E0.unk_7C;
    u32 s80 = lbl_1_data_2A7E0.unk_80;
    u8 s70 = lbl_1_data_2A7E0.unk_70;
    u32 next;
    s16 course;
    BackgroundFog *color;
    s32 i;
    u32 viewports;
    s32 mode;

    fn_80008BEC(&lbl_1_data_2A7E0, 0, sizeof(Obj_1_data_2A7E0));
    lbl_1_data_2A7E0.unk_0 = index;
    lbl_1_data_2A7E0.unk_3C = s3c;
    lbl_1_data_2A7E0.unk_40 = seed;
    lbl_1_data_2A7E0.unk_78 = s78;
    lbl_1_data_2A7E0.unk_7C = s7c;
    lbl_1_data_2A7E0.unk_80 = s80;
    lbl_1_data_2A7E0.unk_70 = s70;
    for (i = 0; i < 4; i++) {
        lbl_1_data_2A7E0.unk_6[i] = 0;
        lbl_1_data_2A7E0.unk_C[i] = 0;
        lbl_1_data_2A7E0.unk_1C[i] = 0.0f;
    }
    lbl_1_data_2A7E0.unk_2 = lbl_1_data_2A884[lbl_1_data_2A7E0.unk_0 > 0 ? lbl_1_data_2A7E0.unk_0 : 0];
    for (i = 0; i < 4; i++) {
        lbl_1_bss_6EA10[i] = vec_zero();
        lbl_1_bss_6EA40[i] = 0;
    }
    next = rand();
    srand(seed);
    lbl_1_data_2A7E0.unk_44 = rand();
    fn_1_9D9E4();
    fn_1_102FD0();
    if (lbl_1_data_2A7E0.unk_0 > 0) {
        lbl_1_data_2ABAC[lbl_1_data_2A7E0.unk_0].unk_4();
    } else {
        fn_1_9AD20();
    }
    lbl_1_data_2A7E0.unk_40 = lbl_801A66A0 + rand();
    srand(next);
    course = fn_1_7B054();
    if (lbl_1_data_2A7E0.unk_84 != 0) {
        viewports = 4;
    } else {
        viewports = fn_1_58C4();
    }
    lbl_1_data_2A7E0.unk_88 = viewports;
    color = &lbl_1_data_2C900;
    if ((u32)course < 37) {
        color = &lbl_1_data_2C910[course];
    }
    lbl_1_data_2A7E0.unk_8C = *color;
    lbl_1_data_2A7E0.unk_9C = 0.0f;
    mode = lbl_1_bss_960;
    if (mode == 9 && lbl_1_bss_84.unk_14 != 0) {
        lbl_1_data_2A7E0.unk_9C = *(f32 *)lbl_1_bss_84.unk_14;
        lbl_1_bss_84.unk_14 = 0;
    }
    lbl_1_data_2A7E0.unk_A0 = 0xF00;
    if (mode == 9) {
        switch (lbl_1_bss_9C.unk_1) {
        case 0:
            lbl_1_data_2A7E0.unk_A0 = 0x100;
            break;
        case 1:
            lbl_1_data_2A7E0.unk_A0 = 0x200;
            break;
        case 2:
            lbl_1_data_2A7E0.unk_A0 = 0x400;
            break;
        }
    }
}

void fn_1_9A508(void) {
    s32 index = lbl_1_data_2A7E0.unk_0;

    fn_1_9AD20();
    fn_1_9D0EC((NameEntry *)lbl_1_bss_3BE0->unk_54, lbl_1_bss_3BE0->unk_48, lbl_1_data_2B07C[index], lbl_1_data_2ABAC[index].unk_20);
}

void fn_1_9A578(void) {
    if (lbl_1_data_2A7E0.unk_0 > 0) {
        fn_1_10302C();
        lbl_1_data_2ABAC[lbl_1_data_2A7E0.unk_0].unk_8();
    }
}

/* The BackGroundCalc task (priority 23). Stores the viewport count, advances four frame counters (each by its
 * step byte; counter 1 holds while fn_1_3F0C8 returns 0x27) that wrap at 6885000 and are mirrored as floats,
 * then runs the background's update handler while its index is positive and fn_1_9D230 is 0 (fewer than three
 * viewports), and fn_1_9AD54 otherwise. */
void fn_1_9A5CC(void) {
    u32 viewports;
    s32 i;

    if (lbl_1_data_2A7E0.unk_84 != 0) {
        viewports = 4;
    } else {
        viewports = fn_1_58C4();
    }
    lbl_1_data_2A7E0.unk_88 = viewports;
    lbl_1_data_2C8D0[0].unk_C = lbl_1_data_2A7E0.unk_8C.unk_C;
    lbl_1_data_2C8D0[1].unk_C = lbl_1_data_2A7E0.unk_8C.unk_8;
    for (i = 0; i < 4; i++) {
        lbl_1_data_2A7E0.unk_6[i] = 0;
        switch (i) {
        case 1:
            if ((s16)fn_1_3F0C8() != 0x27) {
                lbl_1_data_2A7E0.unk_6[i] = 1;
            }
            break;
        default:
            lbl_1_data_2A7E0.unk_6[i] = 1;
            break;
        }
        lbl_1_data_2A7E0.unk_C[i] += lbl_1_data_2A7E0.unk_6[i];
        if (lbl_1_data_2A7E0.unk_C[i] >= 6885000) {
            lbl_1_data_2A7E0.unk_C[i] = 0;
        }
        lbl_1_data_2A7E0.unk_1C[i] = lbl_1_data_2A7E0.unk_C[i];
    }
    lbl_1_data_2A7E0.unk_44++;
    if (lbl_1_bss_960 == 10) {
        lbl_1_data_2A7E0.unk_6[1] = 0;
        lbl_1_data_2A7E0.unk_C[1] = 6885000;
        lbl_1_data_2A7E0.unk_1C[1] = 6885000.0f;
    }
    fn_1_103030();
    if (lbl_1_data_2A7E0.unk_0 > 0) {
        fn_1_9D260();
        if ((s32)fn_1_9D230() == 0) {
            lbl_1_data_2ABAC[lbl_1_data_2A7E0.unk_0].unk_C();
            return;
        }
    }
    fn_1_9AD54();
}

void fn_1_9A770(void) {
    void (*callback)(void) = (void (*)(void))lbl_1_data_2A7E0.unk_38;

    if (callback != NULL) {
        callback();
    }
}

void fn_1_9A7A8(BackgroundColor *color) {
    lbl_1_data_2A7E0.unk_2 = *color;
}

void fn_1_9A7BC(void) {
    u32 viewports;
    f32 near;
    f32 far;

    if (lbl_1_data_2A7E0.unk_84 != 0) {
        viewports = 4;
    } else {
        viewports = fn_1_58C4();
    }
    far = lbl_1_data_2A7E0.unk_8C.unk_C;
    near = lbl_1_data_2A7E0.unk_8C.unk_8;
    lbl_1_data_2A7E0.unk_88 = viewports;
    lbl_1_data_2C8D0[0].unk_C = far;
    lbl_1_data_2C8D0[1].unk_C = near;
    fn_1_103058();
    if (lbl_1_data_2A7E0.unk_0 > 0 && (fn_1_9D260(), (s32)fn_1_9D230() == 0)) {
        lbl_1_data_2ABAC[lbl_1_data_2A7E0.unk_0].unk_14();
    } else {
        fn_1_9AD88();
    }
}

void fn_1_9A864(void) {
    if (lbl_1_data_2A7E0.unk_78 != 0) {
        fn_1_46B4(lbl_801A6410, (void *)lbl_1_data_2A7E0.unk_78, "background.c", 0x281);
        lbl_1_data_2A7E0.unk_78 = 0;
    }
    fn_1_103054();
    if (lbl_1_data_2A7E0.unk_0 > 0) {
        lbl_1_data_2ABAC[lbl_1_data_2A7E0.unk_0].unk_10();
    }
    if (lbl_1_data_2A7E0.unk_3C != NULL) {
        fn_1_46B4(lbl_801A6410, lbl_1_data_2A7E0.unk_3C, "background.c", 0x28F);
        lbl_1_data_2A7E0.unk_3C = NULL;
    }
    if (lbl_1_bss_384B8 != 0 || lbl_1_bss_384B4 != 0) {
        fn_1_9D2EC();
    }
    lbl_1_data_2A7E0.unk_38 = 0;
    lbl_1_data_2A7E0.unk_0 = -1;
}

void fn_1_9A958(int index, int flag) {
    char buffer_a[0x20];
    char buffer_b[0x20];
    int bg = lbl_1_data_2B0D4[index];
    char *name;

    if (lbl_1_data_2A7E0.unk_0 != bg) {
        name = lbl_1_data_2AF74[bg];
        if (name != NULL) {
            sprintf(buffer_a, "%s%s.tpl.lz", "bg/", name);
            sprintf(buffer_b, "%s%s.gma.lz", "bg/", name);
            if (flag != 0) {
                fn_1_465D0(buffer_a, 2);
                fn_1_465D0(buffer_b, 2);
            } else {
                fn_1_465D0(buffer_a, 1);
                fn_1_465D0(buffer_b, 1);
            }
        }
    }
}

void fn_1_9AA2C(int index) {
    char *name = lbl_1_data_2AF74[lbl_1_data_2B0D4[index]];
    char buffer_b[0x20];
    char buffer_a[0x20];

    if (name != NULL) {
        sprintf(buffer_b, "%s%s.tpl.lz", "bg/", name);
        sprintf(buffer_a, "%s%s.gma.lz", "bg/", name);
        fn_1_46DC4(buffer_b);
        fn_1_46DC4(buffer_a);
    }
}

void fn_1_9AABC(int mode) {
    s32 index = lbl_1_data_2B0D4[mode];
    char *name;
    char buffer_b[0x20];
    char buffer_a[0x20];

    if (lbl_1_data_2A7E0.unk_0 == index) {
        return;
    }
    fn_1_9A864();
    if (index > 0 && (name = lbl_1_data_2AF74[index]) != NULL && !fn_1_7B074()) {
        sprintf(buffer_b, "%s%s.tpl.lz", "bg/", name);
        sprintf(buffer_a, "%s%s.gma.lz", "bg/", name);
        lbl_1_bss_6EA50 = fn_80077D40((void *)(lbl_1_bss_384B8 = (u32)fn_1_D3A4C(buffer_b)));
        lbl_1_bss_6EA54 = fn_80077BD4(lbl_1_bss_384B4 = (u32)fn_1_D3768(buffer_a, (void *)lbl_1_bss_384B8));
        if (lbl_1_bss_384B8 == 0 || lbl_1_bss_384B4 == 0) {
            fn_1_9D2EC();
            index = 0;
        }
    }
    if (index > 0) {
        if (lbl_1_data_2AFCC[index] != 0) {
            lbl_1_data_2A7E0.unk_3C = fn_1_4630(lbl_801A6410, lbl_1_data_2AFCC[index], "background.c", 0x26E);
            fn_1_9CF78(lbl_1_data_2B024[index], lbl_1_data_2ABAC[index].unk_1C);
        }
        lbl_1_data_2ABAC[index].unk_0();
    }
    lbl_1_data_2A7E0.unk_78 = (u32)fn_1_45D0(lbl_801A6410, 0x5A0, "background.c", 0x278);
    fn_1_9D994(mode);
    lbl_1_data_2A7E0.unk_0 = index;
}

void fn_1_9AD20(void) {
    fn_1_9AF80( (fn_1_9AF80_Obj *)(u32)(lbl_1_bss_3BE0->unk_54), lbl_1_bss_3BE0->unk_48, 1);
}

void fn_1_9AD54(void) {
    fn_1_9AF80( (fn_1_9AF80_Obj *)(u32)(lbl_1_bss_3BE0->unk_54), lbl_1_bss_3BE0->unk_48, 0);
}

// Seed the temporary value, then notify the active burner using its shared state.
void fn_1_9AD88(void) {
    GXColor color = {0, 0, 0, 255};

    fn_80007AB4(&color);
    fn_1_9CC6C((void *)lbl_1_bss_3BE0->unk_54, lbl_1_bss_3BE0->unk_48);
}

typedef struct {
    u8 pad_0[0x8];
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 unk_B;
    s32 slots[4];
} BurnerEntry;

typedef struct {
    u8 pad_0[0x24];
    u32 unk_24;
} BurnerParent;

void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *arg0, s32 arg1) {
    s32 i;
    BurnerEntry *entry;
    s32 *slotp;
    s32 value;
    u32 temp_word;
    u8 temp[3];
    u32 ret;

    entry = (BurnerEntry *)arg0->unk_C;
    i = 0;
    while (i < (s32)arg0->unk_8) {
        if ((entry->unk_9 & lbl_1_data_2A7E0.unk_48) != 0 &&
            (arg1 == 0 || entry->unk_B >= 0)) {
            slotp = &entry->slots[lbl_1_data_2A7E0.unk_60];
            if (*slotp == -1) {
                if (arg1 == 0) {
                    if (entry->unk_B < 0) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                } else {
                    fn_1_862D4(lbl_1_data_2A7E0.unk_5C, &temp_word);
                    if ((1 << (entry->unk_B + 0x10)) & fn_1_1FB80(&temp_word, -65536)) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                }
                if (value) {
                    s32 j;
                    BurnerEntry *scan;
                    s32 slot;
                    u8 c;

                    scan = (BurnerEntry *)arg0->unk_C;
                    j = 0;
                    while (j < (s32)arg0->unk_8) {
                        slot = lbl_1_data_2A7E0.unk_60;
                        if (scan->slots[slot] >= 0) {
                            if ((scan->unk_9 & 1) != 0) {
                                scan->slots[slot] = -2;
                            } else {
                                scan->slots[slot] = -1;
                            }
                        }
                        j++;
                        scan = (BurnerEntry *)((u8 *)scan + 0x1c);
                    }
                    *slotp = 0;
                    arg0 = (Obj_1_data_2A7E0_At3C *)arg0->unk_4;
                    c = entry->unk_8;
                    temp[0] = 0x4d;
                    temp[1] = (c + 0x30);
                    temp[2] = 0;
                    ret = fn_1_41488((void *)((BurnerParent *)arg0)->unk_24, (char *)temp);
                    if (ret == 0xffffffff) {
                        ret = 0;
                    }
                    fn_1_4270C(arg0, 0, ret & 0xffff);
                    return;
                }
            }
        }
        i++;
        entry = (BurnerEntry *)((u8 *)entry + 0x1c);
    }
}

/* one keyframe track: a cursor per player slot, then the key list */

static inline void fn_1_9AF80_tick(s32 *frame, s32 start, s32 end, s32 hold, s32 wrap) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (frame[i] != -1 && frame[i] != -2) {
            frame[i]++;
            if (frame[i] >= end) {
                if (wrap) {
                    frame[i] = -2;
                } else if (hold) {
                    frame[i] = -1;
                } else {
                    frame[i] = start;
                }
            }
        }
    }
}

static s32 fn_1_9AF80_restart(fn_1_9AF80_List *list) {
    s32 found = 0;
    s32 j = 0;
    fn_1_9AF80_Entry *entry = list->entries;
    fn_1_9AF80_Owner *owner = list->owner;
    s32 *frame;

    for (; j < list->count; j++, entry++) {
        frame = &entry->frame[lbl_1_data_2A7E0.unk_60];
        if (*frame >= 0) {
            owner->frame = (f32)entry->lo + (*frame % (entry->hi - entry->lo));
            fn_1_42E74(owner);
            found = 1;
            break;
        }
    }
    return found;
}

static inline void fn_1_9AF80_copy(fn_1_9AF80_Obj *obj) {
    fn_1_9AF80_Dest *dest = obj->dest;

    dest->pos = obj->pos;
    dest->rot[0] = obj->rot[0];
    dest->rot[1] = obj->rot[1];
    dest->rot[2] = obj->rot[2];
    dest->scale = obj->scale;
}

void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset) {
    s32 j;
    fn_1_9AF80_Obj *first;
    fn_1_9AF80_Anim *anim;
    fn_1_9AF80_List *list;
    fn_1_9AF80_Entry *entry;
    u32 *flags;
    u32 mask;
    u32 bit;
    u32 slot;
    s32 player;
    s32 player2;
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
    mask = fn_1_9D260();
    if (reset) {
        s32 n;

        for (n = 0; n < count; n++) {
            obj->flags &= ~0x60000000;
            anim = obj->anim;
            if (anim && (obj->flags & 0x40000)) {
                anim->frame[0] = anim->frame[1] = anim->frame[2] = anim->frame[3] = -1;
            }
            list = obj->list;
            if (list) {
                entry = list->entries;
                for (j = 0; j < list->count; j++, entry++) {
                    if (entry->hold >= 0) {
                        entry->frame[0] = entry->frame[1] = entry->frame[2] = entry->frame[3] = -1;
                    }
                }
            }
            obj++;
        }
        obj = first;
    }

    for (i = 0; i < count; i++, obj++) {
        if (count != 1 && (obj->flags & 0x20000)) {
            flags = obj->model->flags;
            fn_1_9AF80_copy(obj);
            if (obj->flags & 0x20000000) {
                obj->flags &= ~0x20000000;
                obj->flags |= 0x40000000;
            }
            if (flags && (*flags & 0x4000) && !(obj->mode & lbl_1_data_2A7E0.unk_A0)) {
                continue;
            }
        }
        obj->flags &= ~0x800000;
        if (!(obj->flags & mask)) {
            continue;
        }
        bit = (obj->model->sub->unk_8 != 0) ? 0x800000 : 0;
        if (bit == 0 && !obj->model->flags) {
            continue;
        }
        anim = obj->anim;
        list = obj->list;
        if (count != 1) {
            done = 0;
            if (obj->flags & 0x40000) {
                if (lbl_1_data_2A7E0.unk_6[(obj->mode >> 14) & 3] != 0) {
                    fn_1_9AF80_tick(anim->frame, anim->start, anim->end, 1, obj->mode & 1);
                }
                done = 1;
            }
            if (list) {
                entry = list->entries;
                for (j = 0; j < list->count; j++, entry++) {
                    if (lbl_1_data_2A7E0.unk_6[(obj->mode >> 14) & 3] != 0) {
                        if (list->entries->lo == 0 && list->entries->hi == 0) {
                            if (list->owner) {
                                frame = (s32)list->owner->frame + 1;
                                entry->frame[0] = entry->frame[1] = entry->frame[2] = entry->frame[3] = frame;
                            }
                        } else if (anim) {
                            fn_1_9AF80_tick(entry->frame, anim->start, anim->end, entry->hold, obj->mode & 1);
                        } else {
                            fn_1_9AF80_tick(entry->frame, entry->lo, entry->hi, entry->hold, obj->mode & 1);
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
        slot = lbl_1_data_2A7E0.unk_60;
        if (list && list->owner) {
            player = lbl_1_data_2A7E0.unk_5C;
            if (player >= 0 && player < fn_1_86624() && slot < 4) {
                obj->flags &= ~0x800000;
                fn_1_9ADCC((Obj_1_data_2A7E0_At3C *)list, 1);
                if (fn_1_9AF80_restart(list)) {
                    obj->flags |= 0x800000;
                } else {
                    fn_1_9ADCC((Obj_1_data_2A7E0_At3C *)list, 0);
                    if (fn_1_9AF80_restart(list)) {
                        obj->flags |= 0x800000;
                    }
                }
            }
        }
        if (!anim) {
            continue;
        }
        if (obj->flags & 0x40000) {
            player2 = lbl_1_data_2A7E0.unk_5C;
            if ((obj->flags & 0xE0) && !(obj->flags & lbl_1_data_2A7E0.unk_48)) {
                obj->flags &= ~0x800000;
            } else if (player2 >= 0 && player2 < fn_1_86624() && slot < 4) {
                cur = &anim->frame[slot];
                if (*cur == -1) {
                    fn_1_862D4(player2, loc);
                    if (anim->mask & fn_1_1FB80(loc, 0xFFFF0000)) {
                        *cur = 0;
                    }
                }
                if (*cur < 0) {
                    obj->flags &= ~0x800000;
                } else {
                    now = *cur;
                }
            } else {
                obj->flags &= ~0x800000;
            }
            if (!(obj->flags & 0x800000)) {
                continue;
            }
        } else {
            now = lbl_1_data_2A7E0.unk_1C[(obj->mode >> 14) & 3];
        }
        t = now - anim->start;
        len = anim->end - anim->start;
        if (obj->mode & 1) {
            if (t > len) {
                t = len;
            }
        } else {
            t -= (f32)(len * fpscr_floor(t / len));
        }
        t += anim->start;
        t /= 60.0f;
        if (obj->mode & 0x80) {
            if (lbl_1_bss_960 == 9 && lbl_1_bss_84.unk_14 != 0) {
                lbl_1_data_2A7E0.unk_9C -= *(f32 *)lbl_1_bss_84.unk_14;
                lbl_1_bss_84.unk_14 = 0;
            }
            t -= lbl_1_data_2A7E0.unk_9C;
        }
        if (anim->visible.keys &&
            fn_1_9E170(anim->visible.count, (const BackgroundCurveKey *)(void *)(anim->visible.keys), &anim->visible.cursor[slot], t) < 0.5) {
            obj->flags &= ~0x800000;
            continue;
        }
        if (anim->alpha.keys) {
            obj->alpha = fn_1_9E170(anim->alpha.count, (const BackgroundCurveKey *)(void *)(anim->alpha.keys), &anim->alpha.cursor[slot], t);
            if (obj->alpha >= 1.0) {
                obj->flags &= ~0x800000;
                continue;
            }
        }
        if (anim->scale[0].keys) {
            obj->scale.x = fn_1_9E170(anim->scale[0].count, (const BackgroundCurveKey *)(void *)(anim->scale[0].keys), &anim->scale[0].cursor[slot], t);
        }
        if (anim->scale[1].keys) {
            obj->scale.y = fn_1_9E170(anim->scale[1].count, (const BackgroundCurveKey *)(void *)(anim->scale[1].keys), &anim->scale[1].cursor[slot], t);
        }
        if (anim->scale[2].keys) {
            obj->scale.z = fn_1_9E170(anim->scale[2].count, (const BackgroundCurveKey *)(void *)(anim->scale[2].keys), &anim->scale[2].cursor[slot], t);
        }
        if (anim->rot[0].keys) {
            obj->rot[0] = 182.04445f * fn_1_9E170(anim->rot[0].count, (const BackgroundCurveKey *)(void *)(anim->rot[0].keys), &anim->rot[0].cursor[slot], t);
        }
        if (anim->rot[1].keys) {
            obj->rot[1] = 182.04445f * fn_1_9E170(anim->rot[1].count, (const BackgroundCurveKey *)(void *)(anim->rot[1].keys), &anim->rot[1].cursor[slot], t);
        }
        if (anim->rot[2].keys) {
            obj->rot[2] = 182.04445f * fn_1_9E170(anim->rot[2].count, (const BackgroundCurveKey *)(void *)(anim->rot[2].keys), &anim->rot[2].cursor[slot], t);
        }
        if (anim->pos[0].keys) {
            obj->pos.x = fn_1_9E170(anim->pos[0].count, (const BackgroundCurveKey *)(void *)(anim->pos[0].keys), &anim->pos[0].cursor[slot], t);
        }
        if (anim->pos[1].keys) {
            obj->pos.y = fn_1_9E170(anim->pos[1].count, (const BackgroundCurveKey *)(void *)(anim->pos[1].keys), &anim->pos[1].cursor[slot], t);
        }
        if (anim->pos[2].keys) {
            obj->pos.z = fn_1_9E170(anim->pos[2].count, (const BackgroundCurveKey *)(void *)(anim->pos[2].keys), &anim->pos[2].cursor[slot], t);
        }
    }

    if (reset) {
        obj = first;
        for (i = 0; i < count; i++) {
            if (obj->flags & 0x20000) {
                fn_1_9AF80_copy(obj);
            }
            obj++;
        }
    }
}

typedef struct fn_1_11544_LiveCamVec fn_1_11544_LiveCamVec;

/* burner.c's .data block, defined in retail order so that every object is
   addressed off the section base the way the retail TU addresses it. */
typedef struct { u8 pad_0[0x88]; u8 unk_88[0x18C - 0x88]; } BurnerModelEntry;

typedef struct { u8 pad0[0x190]; BackgroundFx a; u8 pad1[0x100]; BackgroundFx b; } BurnerResourceObject;

extern s32 fn_1_15578(void *, fn_1_11544_LiveCamVec *, void *, void *, u32, void *, u32, u32, u32, u32);

#define STATE (*state)
#define BURNER_MAX(a, b) ((a) > (b) ? (a) : (b))

void fn_1_9BBE4(void *arg0, u32 arg1, u32 arg2, Fn183D28Vec3 *arg3) {
    static BackgroundFxKey keys_a[4] = {
        {0, lbl_1_data_2C86C, 0, 240.0f},
        {0, lbl_1_data_2C86C, 0, 300.0f},
        {0, lbl_1_data_2C86C, 0, 750.0f},
        {0, lbl_1_data_2C86C, 0, 1000.0f},
    };
    static BackgroundFx fx_a = {0x41, 4, keys_a, 0};
    static BackgroundFxKey keys_b[4] = {
        {0, lbl_1_data_2C86C, 0, 150.0f},
        {0, lbl_1_data_2C86C, 0, 250.0f},
        {0, lbl_1_data_2C86C, 0, 500.0f},
        {0, lbl_1_data_2C86C, 0, 700.0f},
    };
    static BackgroundFx fx_b = {0x41, 4, keys_b, 0};
    s32 v0;
    u32 v16;
    Obj_1_data_2A7E0 *state;
    u32 v15;
    s32 texture_active;
    s32 v14;
    s32 light_active;
    u32 previous;
    s32 v33;
    u32 v31;
    u32 v32;
    s32 v18;
#define v19 arg1
    void *v10;
    u32 v12;
#define v13 arg0
    u32 v17;
    f32 v20;
    u32 v21;
    u32 v26, v27, v29;
    void *v30;
#define v28 v31
#define v34 arg1
    u32 v35, v36;
    void *v37;
    u32 *light_table;
    u8 *color;
    Vec3f loc_48;
    Sig_fn_1_D7724_Vec3Bits loc_3C;
    u32 loc_30[3];
    f32 loc_2C;
    u32 loc_28;
    f32 loc_24;
    f32 loc_20;
    u32 loc_1C;
    u32 loc_18;
    GXColor loc_14;
    GXColor loc_10;
    s32 loc_54;
    u32 *light;

    previous = 0;
    texture_active = 0;
    v14 = 0;
    v0 = 0;
    if (lbl_1_data_2A7E0.unk_8C.unk_4 != 0 && fn_1_9D230(*(u32 *)arg0) != 0) {
        v0 = 1;
    }
    loc_54 = 0;
    fn_1_566EC(1, 255);
    fn_800720B0(0);
    if (arg3 == 0) {
        GXInvalidateTexAll();
        if (fn_1_7B054() == 17 && fn_1_6F84() != 0) {
            /* the pointer is re-read after the first struct store (it may alias) */
#define RES_OBJ ((BurnerResourceObject *)lbl_1_bss_3BE0->unk_68)
            loc_54 = 1;
            keys_a[0].unk_8 = RES_OBJ->a.unk_8->unk_8;
            keys_b[0].unk_8 = RES_OBJ->b.unk_8->unk_8;
            lbl_1_bss_6EA58 = RES_OBJ->a;
            lbl_1_bss_6EA68 = RES_OBJ->b;
            RES_OBJ->a = fx_a;
            RES_OBJ->b = fx_b;
        }
    }
    v10 = (u8 *)arg0 + (arg1 << 6);
    state = &lbl_1_data_2A7E0;
    light_table = &state->unk_2C;
    color = (u8 *)&state->unk_2;
    v12 = arg1 << 12;
    v13 = v10;
    v15 = arg1;
    v16 = v12;
    while ((s32)v15 <= (s32)arg2) {
        if ((*(u32 *)v13 & 0x40000) != 0 || *(u32 *)((u8 *)v13 + 0x38) != 0)
            fn_1_9AF80((fn_1_9AF80_Obj *)v13, 1, 0);
        v17 = *(u32 *)v13;
        if ((v17 & 0x800000) == 0) goto next; /* Keep the verified branch to next. */
        if ((*(u32 *)((u8 *)v13 + 4) & STATE.unk_50) == 0) goto next; /* Keep the verified branch to next. */
        if ((v17 & 0xE0) != 0 && (v17 & STATE.unk_48) == 0) goto next; /* Keep the verified branch to next. */
        if ((v17 & 0x80000000) != 0) goto next; /* Keep the verified branch to next. */
        if (arg3 != 0) {
            lbl_8006DFE8(arg3);
            v20 = 1.0f;
        } else {
            if ((v17 & 0x100000) != 0) {
                lbl_8006D1BC((v16 + (STATE.unk_44 << 8)), &loc_24, &loc_20);
                lbl_8006D9E8(loc_24, 0.0f, loc_20);
            } else {
                lbl_8006DCA4();
            }
            v21 = *(u32 *)((u8 *)v13 + 0x3C);
            if (v21 != 0) {
                lbl_8006DFC4((void *)v21);
            } else {
                lbl_8006E0A4((u32)((u8 *)v13 + 0xC));
                mathutil_mtxA_rotate_z(*(s16 *)((u8 *)v13 + 0x1C));
                mathutil_mtxA_rotate_y(*(s16 *)((u8 *)v13 + 0x1A));
                mathutil_mtxA_rotate_x(*(s16 *)((u8 *)v13 + 0x18));
                lbl_8006E13C((u8 *)v13 + 0x20);
            }
            /* the field reads stay expression temporaries (CSE'd by the
               compiler) so the conditional result is copied into v20 */
#define SCALE_X (*(f32 *)((u8 *)v13 + 0x20))
#define SCALE_Y (*(f32 *)((u8 *)v13 + 0x24))
#define SCALE_Z (*(f32 *)((u8 *)v13 + 0x28))
            v20 = BURNER_MAX(BURNER_MAX(SCALE_X, SCALE_Y), SCALE_Z);
            v26 = *(u32 *)v13;
            if ((v26 & 0x300) != 0) fn_1_9CCE8((v26 >> 8) & 3);
        }
        v27 = *(u32 *)((u8 *)v13 + 8);
        if ((*(u32 *)v27 & 0x100) != 0) {
            v29 = STATE.unk_88;
            if (v29 == 1) v30 = &lbl_1_data_2C880;
            else {
                v30 = &lbl_1_data_2C8C0;
                if (v29 == 2) v30 = &lbl_1_data_2C8A0;
            }
            v28 = fn_1_7A240((void *)v27, &loc_28, &loc_2C, v30, v20);
        } else if (STATE.unk_88 >= 3) {
            if (v0 != 0 && (*(u32 *)v13 & 0x200000) == 0 && (*(u32 *)v27 & 0x40) == 0) {
                v28 = fn_1_7A240((void *)v27, &loc_28, &loc_2C, &lbl_1_data_2C8F0, v20);
            } else if ((*(u32 *)v27 & 0x41) != 0) {
                v28 = fn_1_79E54((void *)v27, &loc_28, &loc_2C, STATE.unk_54, v20);
            } else {
                v28 = fn_1_79C88((EffectManager *)v27, &loc_28, STATE.unk_54, v20);
                loc_2C = 1.0f;
            }
        } else if ((*(u32 *)v27 & 0x41) != 0) {
            v28 = fn_1_79E54((void *)v27, &loc_28, &loc_2C, STATE.unk_54, v20);
        } else {
            v28 = fn_1_79C88((EffectManager *)v27, &loc_28, STATE.unk_54, v20);
            loc_2C = 1.0f;
        }
        v31 = v28;
        if ((*(u32 *)v13 & 0x40000000) != 0)
            v31 = *(u32 *)(*(u32 *)(lbl_1_bss_38460[2] + 8) + 0x100);
        if (v31 == 0) goto next; /* Keep the verified branch to next. */
        loc_2C = (f32)(loc_2C * (1.0 - *(f32 *)((u8 *)v13 + 0x2C)));
        if ((*(u32 *)v13 & 0x400) != 0)
            fn_1_9CD6C((void *)(v31 + 8), *(f32 *)(v31 + 0x14) * v20);
        v32 = *(u32 *)((u8 *)v13 + 0x34);
        v33 = *(u32 *)(v31 + 4) & 0xC;
        if (v33 != 0) {
            v35 = *(u32 *)((u8 *)v13 + 0x38);
            if (*(u32 *)(v35 + 4) == 0) goto next; /* Keep the verified branch to next. */
            lbl_8006DAEC();
            v36 = *(u32 *)((u8 *)v13 + 0x38);
            if (*(s32 *)v36 == 1) {
                if ((s16)v14 < 4) {
                    lbl_8006DAEC();
                    lbl_8006DFC4((void *)(*(u32 *)(*(u32 *)(*(u32 *)((u8 *)v13 + 0x38) + 4) + 8) + 0x2D64));
                    psvec_set(&loc_48, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    lbl_8006DCA4();
                    v37 = &loc_48;
                    fn_8006E250((Vec3f *)v37, (Vec3f *)v37);
                    fn_1_D7724(&loc_3C, v14);
                    loc_18 = fn_1_20A5C(&loc_48, &loc_1C);
                    if (fn_1_15578(&loc_48, (fn_1_11544_LiveCamVec *)&loc_3C, &loc_1C, loc_30, 0x440200, &loc_18, 1, 0, 0, 0) != 0)
                        fn_1_D7758(&loc_48, 1.0f);
                    fn_1_D76F0((f32 *)&loc_48, v14);
                    v14++;
                    lbl_8006DB30();
                }
            } else if (*(s32 *)v36 == 3) {
                if ((s16)v14 < 4) {
                    lbl_8006DAEC();
                    lbl_8006DFC4((void *)(*(u32 *)(*(u32 *)(*(u32 *)((u8 *)v13 + 0x38) + 4) + 8) + 0x844));
                    psvec_set(&loc_48, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                    lbl_8006DCA4();
                    fn_8006E250(&loc_48, &loc_48);
                    fn_1_D7724(&loc_3C, v14);
                    loc_18 = fn_1_20A5C(&loc_48, &loc_1C);
                    if (fn_1_15578(&loc_48, (fn_1_11544_LiveCamVec *)&loc_3C, &loc_1C, loc_30, 0x440200, &loc_18, 1, 0, 0, 0) != 0)
                        fn_1_D7758(&loc_48, 0.4f);
                    fn_1_D76F0((f32 *)&loc_48, v14);
                    v14++;
                    lbl_8006DB30();
                }
            }
            v35 = *(u32 *)((u8 *)v13 + 0x38);
            /* the scratch pointer walks from the model table to the entry; the
               in-place advance keeps the member offset out of the index product */
            v37 = (void *)*(u32 *)(*(u32 *)(v35 + 4) + 8);
            v37 = (u8 *)v37 + lbl_1_data_2C830[*(u32 *)v35].count * sizeof(BurnerModelEntry);
            lbl_8006DFC4(((BurnerModelEntry *)v37)->unk_88);
            v34 = fn_1_54F5C((void *)(v31 + 8), *(f32 *)(v31 + 0x14), v20);
            lbl_8006DB30();
        } else {
            v34 = fn_1_54F5C((void *)(v31 + 8), *(f32 *)(v31 + 0x14), v20);
        }
        if ((s32)v34 == 0) goto next; /* Keep the verified branch to next. */
        fn_80072558();
        light_active = 0;
        if ((*(u32 *)v13 & 0xE000000) != 0) {
            for (v18 = 0, light = light_table; v18 < 3; v18++, light++) {
                if (*light != 0 && ((PPC_RLWNM(*(u32 *)v13, (32 - (v18 + 25)) & 31, 31, 31))) != 0) {
                    fn_1_5638C(*light);
                    light_active = 1;
                }
            }
        }
        { const u32 *c;
        if ((*(u32 *)v13 & 0x1000000) != 0) {
            c = (const u32 *)color;
        } else {
            {
                GXColor black = {0, 0, 0, 0};
                loc_14 = black;
            }
            c = (const u32 *)&loc_14;
        }
        fn_1_5631C(c);
        }
        if (v32 != 0 && (*(u32 *)v13 & 0x1E000) != 0) {
            f32 factor = 0.016666668f;
            for (v19 = v32, v18 = 0; v18 < 4; v18++, v19 += 4) {
                u32 p = *(u32 *)v19;
                if (p != 0) {
                    f32 t = factor * STATE.unk_1C[0];
                    fn_1_5616C(v18, *(f32 *)p * t, *(f32 *)(p + 4) * t);
                }
            }
            texture_active = 1;
        } else if (texture_active != 0) {
            texture_active = 0;
            fn_1_56018(0);
        }
        if ((*(u32 *)v13 & 0x800) != 0) fn_1_56000(1, 3, 0);
        fn_1_55FC4(v20);
        fn_1_55FF0(loc_2C);
        v17 = *(u32 *)v13;
        if ((v17 & 0x400000) != 0) {
            fn_1_56000(1, 3, 0);
            if (v33 == 0) fn_1_556B8((void *)v31);
            fn_1_56000(1, 3, 1);
            fn_1_55FC4(v20);
            fn_1_55FF0(loc_2C);
            if (STATE.unk_64 != 0)
                fn_1_553C4((void *)v31, (void *)STATE.unk_58);
            else {
                *(f32 *)((u8 *)lbl_801A66CC + 0x38) = 0.0f;
                fn_1_55210((void *)v31);
            }
            previous = 0;
        } else if ((v17 & 0x80010) != 0) {
            fn_1_566EC(1, 128);
            if (STATE.unk_64 != 0)
                *(f32 *)((u8 *)lbl_801A66CC + 0x38) = -90000.0f;
            if (v33 != 0) {
                v35 = *(u32 *)((u8 *)v13 + 0x38);
                fn_1_9D3E8((void *)v31, *(void **)(v35 + 4), (void *)lbl_1_data_2C830[*(u32 *)v35].indices);
            } else fn_1_55210((void *)v31);
            fn_1_566EC(1, 255);
            previous = 0;
        } else {
            if (STATE.unk_64 != 0)
                *(f32 *)((u8 *)lbl_801A66CC + 0x38) = 0.0f;
            if (*(u16 *)(v31 + 0x1C) == 0 && (loc_28 & 0x18) != 0 && 1.0f == loc_2C) {
                if (previous != v31) fn_80077E0C((void *)v31);
                if ((loc_28 & 0x10) != 0) fn_80076134();
                fn_1_55678((void *)v31);
                previous = v31;
            } else if (v33 != 0) {
                v35 = *(u32 *)((u8 *)v13 + 0x38);
                fn_1_9D3E8((void *)v31, *(void **)(v35 + 4), (void *)lbl_1_data_2C830[*(u32 *)v35].indices);
                previous = 0;
            } else if ((*(u32 *)v13 & 0x200000) != 0) {
                fn_1_556B8((void *)v31);
                previous = 0;
            } else if ((**(u32 **)((u8 *)v13 + 8) & 0x20) != 0) {
                fn_80077E7C((void *)v31);
                previous = 0;
            } else {
                fn_1_55210((void *)v31);
                previous = 0;
            }
        }
        if ((*(u32 *)v13 & 0x1000000) != 0) {
            {
                GXColor black = {0, 0, 0, 0};
                loc_10 = black;
            }
            fn_1_5631C((const u32 *)&loc_10);
        }
        if ((*(u32 *)v13 & 0x800) != 0) fn_1_56000(1, 3, 1);
        if (light_active != 0) fn_1_5638C(0);
next:
        v16 += 0x1000;
        v15++;
        v13 = (u8 *)v13 + 0x40;
    }
    if (texture_active != 0) fn_1_56018(0);
    if (STATE.unk_64 != 0)
        *(f32 *)((u8 *)lbl_801A66CC + 0x38) = 0.0f;
    fn_1_566EC(0, 0);
    if (loc_54 != 0) {
        ((BurnerResourceObject *)lbl_1_bss_3BE0->unk_68)->a = lbl_1_bss_6EA58;
        ((BurnerResourceObject *)lbl_1_bss_3BE0->unk_68)->b = lbl_1_bss_6EA68;
    }
}
#undef STATE
#undef BURNER_MAX
#undef v19
#undef v13
#undef v28
#undef v34
#undef RES_OBJ
#undef SCALE_X
#undef SCALE_Y
#undef SCALE_Z

typedef struct {
    u8 pad_0[0x38];
    u32 unk_38;
} fn_1_9C724_Part;

typedef struct {
    u8 pad_0[0x8];
    fn_1_9C724_Part *unk_8;
} fn_1_9C724_Entry;

/* WARNING: compiler-diff device, not original code: 130 diff lines without it */
#pragma opt_propagation off

/* Builds the draw-group mask placed objects are tested against (Big Blue swaps its above- and under-water
 * groups by camera height) and records the followed machine and viewport slot for this frame. */

void fn_1_9C724(void) {
    static s32 lbl_1_data_2CC2C = -1;
    fn_1_9C724_Vec eye;
    fn_1_9C724_Vec pos;
    fn_1_9C724_Progress *progress;
    fn_1_9C724_Car *car;
    Obj_1_data_2A7E0 *data;
    u32 viewports;
    s32 slot;
    s32 bits;
    u32 group;
    u32 stored;
    s32 underwater;
    s32 target;
    u32 draw_mask;
    u32 flags;
    u16 car_flag;
    s32 use_alt;
    s32 index;
    fn_1_9C724_Entry *table;
    fn_1_9C724_Part *part;
    s32 t;
    u32 off;
    u32 root_group;
    f32 z;

    viewports = fn_1_58C4();
    slot = ((s32)fn_1_5910());
    target = camera_get_mode();
    lbl_1_data_2CC2C = target;
    if (target == 0xFF) {
        target = -1;
    }
    underwater = 0;
    if (lbl_1_data_2A7E0.unk_0 == 4) {
        lbl_8006DAEC();
        lbl_8006DCA4();
        fn_8006E294( (fn_1_9CCE8_Vec3 *)(fn_1_9C724_Vec *)(&eye));
        lbl_8006DB30();
        if ((fn_1_7B054() == 14 && eye.y < 100.0f) || (fn_1_7B054() == 27 && eye.y < -401.0f)) {
            underwater = 1;
        }
    }
    bits = 0x80;
    if (target >= 0 && target < fn_1_86624()) {
        t = ((s32)fn_1_8C5DC(target)) + 1;
        if (t <= 1) {
            bits = 0x20;
        } else if (t == 2) {
            bits = 0x40;
        }
    }
    stored = 0;
    group = 0;
    draw_mask = 0;
    if ((lbl_1_data_2A7E0.unk_8C.unk_0 == 0 && lbl_1_data_2A7E0.unk_88 >= 3) || fn_1_7000() != 0 || target == -1) {
        draw_mask = 0x80000000;
    } else if (lbl_1_bss_3BE0 != NULL && target >= 0) {
        car = ((fn_1_9C724_Car *)fn_1_86254(target));
        progress = ((fn_1_9C724_Progress *)fn_1_8627C(target));
        fn_1_862D4(target, (void *)(fn_1_9C724_Vec *)(&pos));
        flags = fn_1_864E8(target);
        car_flag = car != NULL ? car->unk_214 : 0;
        if (progress != NULL && progress->unk_B8 >= 0) {
            table = (fn_1_9C724_Entry *)lbl_1_bss_3BE0->unk_C;
            use_alt = 0;
            if (car_flag != 0 && progress->unk_140 >= 0) {
                use_alt = 1;
            }
            index = use_alt ? progress->unk_140 : progress->unk_B8;
            part = ((fn_1_9C724_Part **)table)[index * 3 + 2];
            if (part != NULL) {
                group = part->unk_38;
            }
        }
        if (fn_1_6F84() != 0) {
            if (camera_forward_status() & 0x80000000) {
                (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot] = pos;
                lbl_1_bss_6EA40[slot] = group;
            } else if (fn_1_12850() == 3) {
                pos = (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot];
                group = lbl_1_bss_6EA40[slot];
            } else {
                lbl_1_bss_6EA40[slot] |= fn_1_1FC98( (void *)(fn_1_9C724_Vec *)(&pos), 0x7FFFFFFF);
                lbl_1_bss_6EA40[slot] |= group;
                stored = lbl_1_bss_6EA40[slot];
            }
        } else if (((s32)camera_is_mode_0x0b()) != 0) {
            z = -0.1f;
            pos.y = 1.0f;
            pos.x = 0.0f;
            pos.z = z;
            part = ((fn_1_9C724_Entry *)lbl_1_bss_3BE0->unk_C)->unk_8;
            root_group = part != NULL ? part->unk_38 : 0;
            group = root_group;
        } else if (car_flag == 0 && (flags & 0x800)) {
            pos = (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot];
            group = lbl_1_bss_6EA40[slot];
        } else {
            (((fn_1_9C724_Vec *)&lbl_1_bss_6EA10))[slot] = pos;
            lbl_1_bss_6EA40[slot] = group;
        }
        draw_mask = fn_1_1FC98( (void *)(fn_1_9C724_Vec *)(&pos), 0x7FFFFFFF);
        if (lbl_1_data_2A7E0.unk_0 == 4) {
            if (fn_1_7B054() == 27) {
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
        draw_mask = 0x80000000;
    }
    lbl_1_data_2A7E0.unk_48 = bits;
    lbl_1_data_2A7E0.unk_4C = (u32)fn_1_9D260(&lbl_1_data_2A7E0);
    data = &lbl_1_data_2A7E0;
    data->unk_50 = draw_mask;
    data->unk_54 = data->unk_88 > 1;
    data->unk_58 = underwater;
    data->unk_5C = target;
    data->unk_60 = slot;
    off = fn_1_6F84() == 0;
    lbl_1_data_2A7E0.unk_64 = off;
    lbl_1_data_2A7E0.unk_68 = ((Obj_1_data_2A7E0_At3C *)lbl_801A66CC)->unk_30;
    lbl_1_data_2A7E0.unk_6C = ((Obj_1_data_2A7E0_At3C *)lbl_801A66CC)->unk_34;
    if (off) {
        ((Obj_1_data_2A7E0_At3C *)lbl_801A66CC)->unk_34 = (s32)((Obj_1_data_2A7E0_At3C *)lbl_801A66CC)->unk_34 >> 1;
        ((Obj_1_data_2A7E0_At3C *)lbl_801A66CC)->unk_30 += ((Obj_1_data_2A7E0_At3C *)lbl_801A66CC)->unk_34 * 8;
    }
    if (viewports == 1 && fn_1_3F0C8() == 42) {
        data->unk_54 = 1;
    }
}

#pragma opt_propagation reset

typedef struct {
    u8 pad[0x30];
    u32 unk_30;
    u32 unk_34;
} fn_1_9CC40_GlobalState;

void fn_1_9CC40(void) {
    (*(fn_1_9CC40_GlobalState * *)&lbl_801A66CC)->unk_30 = lbl_1_data_2A7E0.unk_68;
    (*(fn_1_9CC40_GlobalState * *)&lbl_801A66CC)->unk_34 = lbl_1_data_2A7E0.unk_6C;
}

// Initializes the burner state and copies the current burner position into the global state.
void fn_1_9CC6C(void *arg0, s32 arg1) {
    if (arg0 != 0) {
        fn_1_9DB04();
        fn_1_9C724();
        fn_1_9BBE4(arg0, 0, arg1 - 1, 0);
        lbl_801A66CC->unk_30 = lbl_1_data_2A7E0.unk_68;
        lbl_801A66CC->unk_34 = lbl_1_data_2A7E0.unk_6C;
    }
}

void fn_1_9CCE8(s32 arg0) {
    fn_1_9CCE8_Vec3 value;
    s32 result;

    switch (arg0) {
    case 1:
        lbl_8006D7B0(arg0);
        break;
    case 2:
        fn_8006E294(&value);
        result = lbl_8006D24C(value.z, value.y);
        mathutil_mtxA_rotate_x((result - 0x4000));
        break;
    case 3:
        fn_8006E294(&value);
        result = lbl_8006D24C(value.x, value.z);
        mathutil_mtxA_rotate_y(result);
        break;
    default:
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CD6C_Vec3;

void fn_1_9CD6C(void *arg0, f32 arg1) {
    fn_1_9CD6C_Vec3 value;
    f32 x;
    f32 y;
    f32 z;
    f32 squared;
    f32 length;

    lbl_8006E1B0(arg0, &value);
    x = value.x;
    y = value.y;
    z = value.z;
    squared = x * x;
    squared += y * y;
    squared += z * z;
    length = lbl_8006D0B4(squared);

    if (length > 0.01f + arg1) {
        lbl_8006DB74((u8 *)lbl_801A6D00 + 0x60);
        lbl_8006D848((length - arg1) / length);
        lbl_8006DFC4((u8 *)lbl_801A6D00 + 0x60);
    }
}

typedef struct {
    u32 unk_00;
    const char *name;
} fn_1_9CE1C_BurnerEntry;

typedef struct {
    s32 count;
    u32 unk_04;
    fn_1_9CE1C_BurnerEntry *entries;
} fn_1_9CE1C_BurnerTable;

s32 fn_1_9CE1C(const char *arg0, s32 arg1) {
    fn_1_9CE1C_BurnerTable *table;
    fn_1_9CE1C_BurnerEntry *entries;
    s32 found;
    s32 count;
    const char *entry;
    s32 input_length;
    s32 entry_length;

    table = *(fn_1_9CE1C_BurnerTable **)&lbl_1_bss_384B4;
    if (table == 0) {
        return 0;
    }

    entries = table->entries;
    found = 0;

    switch (arg1) {
    case 0:
        count = table->count;
        while (count > 0) {
            entry = entries->name;
            if (fn_8006FC5C(entry, arg0, strlen(arg0)) != 0) {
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
            if (fn_8006FC1C(entries->name, arg0) != 0) {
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
            input_length = strlen(arg0);
            if (input_length <= entry_length &&
                fn_8006FC5C(entry + (entry_length - input_length), arg0, input_length) != 0) {
                found = 1;
                break;
            }
            count--;
            entries++;
        }
        break;
    }

    if (found != 0) {
        return (s32)entries;
    }
    return 0;
}

extern u32 lbl_1_bss_6EA78;
extern u32 lbl_1_bss_6EA7C;

typedef struct {
    s32 type;
    const char *str;
} TblEntry;

typedef struct {
    s32 count;
    u32 unk4;
    TblEntry *entries;
} TblGroup;

void fn_1_9CF78(void *arg0, FilterCallback arg1) {
    static u32 *tables[] = {&lbl_1_bss_384B4, NULL};
    s32 n;
    u32 idx;
    TblEntry *e;
    TblGroup ***p;
    s32 slen;
    TblEntry *q;
    const char *s;
    s32 ok;
    TblGroup *g;
    s32 res;

    p = (TblGroup ***)tables;
    ok = 1;
    while (*p != 0) {
        g = **p;
        if (g == 0) {
            p++;
            continue;
        }
        e = g->entries;
        n = g->count;
        for (; n > 0; n--, e++) {
            s = e->str;
            slen = strlen(s);
            q = (TblEntry *)arg0;
            for (idx = 0; q->str != 0; idx++, q++) {
                switch (q->type) {
                case 0:
                    res = fn_8006FC5C(s, q->str, strlen(q->str));
                    break;
                case 1:
                    res = fn_8006FC1C(s, q->str);
                    break;
                case 2: {
                    s32 len = strlen(q->str);
                    if (len > slen) {
                        res = 0;
                    } else {
                        res = fn_8006FC5C(s + (slen - len), q->str, len);
                    }
                    break;
                }
                default:
                    res = 0;
                    break;
                }
                if (res != 0) {
                    ok = arg1(idx, e);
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

typedef struct NameHolder {
    u8 pad[4];
    char *name;
} NameHolder;

typedef struct NameLink {
    u8 pad[8];
    NameHolder *holder;
} NameLink;

struct NameEntry {
    u8 pad[8];
    NameLink *link;
    u8 pad2[0x34];
};

typedef struct NameRule {
    s32 type;
    char *str;
} NameRule;

void fn_1_9D0EC(NameEntry *arg0, s32 arg1, BackgroundNameRule *arg2, s32 (*arg3)(s32, NameEntry *)) {
    s32 len;
    s32 (*cb)(s32, NameEntry *) = arg3;
    BackgroundNameRule *rules = arg2;
    s32 count = arg1;
    s32 i;
    s32 result;
    BackgroundNameRule *r;
    char *name;

    result = 1;
    while (count > 0) {
        name = (arg0->link)->holder->name;
        len = strlen(name);
        r = rules;
        i = 0;
        while (r->name != NULL) {
            s32 ok;
            switch (r->type) {
            case 0:
                ok = fn_8006FC5C(name, r->name, strlen(r->name));
                break;
            case 1:
                ok = fn_8006FC1C(name, r->name);
                break;
            case 2: {
                s32 l = strlen(r->name);
                if (l > len) {
                    ok = 0;
                } else {
                    ok = fn_8006FC5C(name + (len - l), r->name, l);
                }
                break;
            }
            default:
                ok = 0;
                break;
            }
            if (ok) {
                result = cb(i, arg0);
                if (!result) {
                    break;
                }
            }
            if (!result) {
                break;
            }
            i++;
            r++;
        }
        if (!result) {
            break;
        }
        count--;
        arg0++;
    }
}

s32 fn_1_9D230(void) {
    return (fn_1_9D260() & 0xC) != 0;
}

u32 fn_1_9D260(void) {
    u32 mode;
    u32 result;

    mode = lbl_1_data_2A7E0.unk_88;
    if (mode >= 1 && mode <= 4) {
        result = 1 << (mode - 1);
    } else {
        result = 1;
    }

    if (mode == 1 && (s16)fn_1_3F0C8() == 0x2a &&
        lbl_1_bss_8E51D != 0xa && lbl_1_bss_8E51D != 0x8) {
        result = 2;
    }

    return result;
}

void fn_1_9D2EC(void) {
    if (!fn_1_7B074()) {
        fn_8006FDEC();
        if (lbl_1_bss_384B8 != 0) {
            fn_80071718(lbl_1_bss_384B8);
            lbl_1_bss_384B8 = 0;
        }
        if (lbl_1_bss_384B4 != 0) {
            fn_800711A8(lbl_1_bss_384B4);
            lbl_1_bss_384B4 = 0;
        }
    }
}

// Builds the burner's entry pointers from its index list, then finalizes it.
void fn_1_9D360(Burner *burner, fn_1_9D360_BurnerTable *table, u8 *indices) {
    void **out;
    s32 i;

    out = (void **)fn_80077A18(burner);
    i = 0;
    while (i < burner->count) {
        *out = table->entries + 0x88 + indices[i] * 0x18c;
        out++;
        i++;
    }
    fn_80077F8C(burner);
}

void fn_1_9D3E8(void *arg0, void *arg1, void *arg2) {
    fn_1_55A84((void (*)(void))fn_1_9D360, arg0, arg1, arg2);
}

/* a placed object's skeletal animator (+0x38) */
typedef struct {
    u32 unk_0;
    void *unk_4;
    u8 pad_8[0x4];
    u8 *unk_C;
} fn_1_9D420_Animator;

typedef struct {
    u8 pad_0[0x4];
    char *unk_4;
} fn_1_9D420_Lod;

typedef struct {
    u8 pad_0[0x8];
    fn_1_9D420_Lod *unk_8;
} fn_1_9D420_SceneObject;

/* a placed object (0x40 bytes) */
typedef struct {
    u32 unk_0;
    u8 pad_4[0x4];
    fn_1_9D420_SceneObject *unk_8;
    u8 pad_C[0x2C];
    fn_1_9D420_Animator *unk_38;
    u8 pad_3C[0x4];
} fn_1_9D420_Object;

typedef struct {
    char *unk_0;
    u32 unk_4;
    void *unk_8;
} fn_1_9D420_Entry;

typedef struct {
    u8 pad_0[0x24];
    void *unk_24;
} fn_1_9D420_Skeleton;

/* looks up the entry named "M<n>" (n from byte 8 of the animator's +0xC record) in its skeleton's +0x24 table
 * and passes its index to fn_1_4270C, index 0 when there is no such entry */
static inline void fn_1_9D420_motion(fn_1_9D420_Animator *anim) {
    fn_1_9D420_Skeleton *skel;
    char key[3];
    u32 index;
    u8 c;

    c = anim->unk_C[8];
    skel = anim->unk_4;
    key[0] = 'M';
    key[1] = c + '0';
    key[2] = 0;
    index = fn_1_41488(skel->unk_24, key);
    if (index == 0xFFFFFFFF) {
        index = 0;
    }
    fn_1_4270C(skel, 0, index & 0xFFFF);
}

void fn_1_9D420(fn_1_9D420_Object *obj, s32 count) {
    s32 skl_size;
    s32 mta_size;
    u8 info[0x60];
    char path[0x80];
    s32 i;
    s32 j;
    char *name;
    u32 diff;
    u32 nlen;
    u32 mlen;
    char *model;
    void **skl;
    void **mta;

    fn_80006E10("motion");
    lbl_1_bss_6EA78 = (u32)fn_1_4630(lbl_801A6410, 0x14, "background.c", 0x8D3);
    lbl_1_bss_6EA7C = (u32)fn_1_4630(lbl_801A6410, 0x14, "background.c", 0x8D4);
    for (i = 0; i < count; i++, obj++) {
        if ((obj->unk_0 & 0x1000) && obj->unk_38 != NULL) {
            for (j = 0; j < 5; j++) {
                name = lbl_1_data_2C830[j].name;
                model = obj->unk_8->unk_8->unk_4;
                nlen = strlen(name);
                mlen = strlen(model);
                diff = mlen - nlen;
                if (((diff == 5 && fn_8006FC5C(&model[mlen - 5], "_SKL0", strlen("_SKL0")) != 0) ||
                     (diff == 4 && fn_8006FC5C(&model[mlen - 4], "_SKL", strlen("_SKL")) != 0)) &&
                    fn_8006FC5C(name, model, nlen) != 0) {
                    skl = (void **)lbl_1_bss_6EA7C;
                    if (skl[j] == NULL) {
                        sprintf(path, "%s.skl", name);
                        if (fn_1_45730(path, info) != 0) {
                            skl_size = fn_1_45B2C(info);
                            skl_size = (skl_size + 0x1F) & ~0x1F;
                            skl[j] = fn_1_45D0(lbl_801A6410, skl_size, "background.c", 0x8F5);
                            fn_1_458A0(info, skl[j], skl_size, 0);
                            fn_1_45850(info);
                        }
                    }
                    if (skl[j] != NULL) {
                        obj->unk_38->unk_0 = j;
                        obj->unk_38->unk_4 =
                            fn_1_45D0(lbl_801A6410, *(u16 *)skl[j] * 0x18C + 0x70, "background.c", 0x8FC);
                        fn_1_4247C(obj->unk_38->unk_4, (u8 *)obj->unk_38->unk_4 + 0x70, skl[j]);
                    }
                    mta = (void **)lbl_1_bss_6EA78;
                    if (mta[j] == NULL) {
                        sprintf(path, "%s_test.mta", name);
                        if (fn_1_45730(path, info) != 0) {
                            mta_size = fn_1_45B2C(info);
                            mta_size = (mta_size + 0x1F) & ~0x1F;
                            mta[j] = fn_1_45D0(lbl_801A6410, mta_size, "background.c", 0x907);
                            fn_1_458A0(info, mta[j], mta_size, 0);
                            fn_1_45850(info);
                        }
                    }
                    if (mta[j] != NULL) {
                        fn_1_426E4(obj->unk_38->unk_4, mta[j]);
                        fn_1_9D420_motion(obj->unk_38);
                    }
                    break;
                }
            }
        }
    }
    fn_80006E10("..");
}

typedef struct {
    u32 flags;
    u8 _pad[0x34];
    void *link;
    u8 _tail[4];
} Fn1_9D77C_Item;

typedef struct {
    u8 _pad[4];
    u32 value;
} Fn1_9D77C_Link;

void fn_1_9D77C(Fn1_9D77C_Item *items, s32 count) {
    s32 i;
    u32 *first;
    u32 *second;

    first = (u32 *)lbl_1_bss_6EA78;
    second = (u32 *)lbl_1_bss_6EA7C;

    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_6EA78 != 0 && first != 0 && *first != 0) {
            fn_1_46B4(lbl_801A6410, (void *)*first, "background.c", 0x922);
            *first = 0;
        }
        if (lbl_1_bss_6EA7C != 0 && second != 0 && *second != 0) {
            fn_1_46B4(lbl_801A6410, (void *)*second, "background.c", 0x923);
            *second = 0;
        }
        first++;
        second++;
    }

    i = 0;
    while (i < count) {
        if ((items->flags & 0x1000) != 0 &&
            items->link != 0 &&
            ((Fn1_9D77C_Link *)items->link)->value != 0) {
            fn_1_46B4(lbl_801A6410, (void *)((Fn1_9D77C_Link *)items->link)->value, "background.c", 0x92b);
            ((Fn1_9D77C_Link *)items->link)->value = 0;
        }
        i++;
        items++;
    }

    if (lbl_1_bss_6EA78 != 0) {
        fn_1_46B4(lbl_801A6410, (void *)lbl_1_bss_6EA78, "background.c", 0x92e);
        lbl_1_bss_6EA78 = 0;
    }
    if (lbl_1_bss_6EA7C != 0) {
        fn_1_46B4(lbl_801A6410, (void *)lbl_1_bss_6EA7C, "background.c", 0x92f);
        lbl_1_bss_6EA7C = 0;
    }
}

s32 fn_1_9D93C(s32 arg0, u32 *arg1) {
    if (arg0 == 0) {
        lbl_1_data_2A7E0.unk_80 = *arg1;
    } else {
        lbl_1_data_2A7E0.unk_7C = *arg1;
    }
    {
        s32 result;
        result = 0;
        if (lbl_1_data_2A7E0.unk_80 == 0 ||
            lbl_1_data_2A7E0.unk_7C == 0) {
            result = 1;
        }
        return result;
    }
}

/* Retail TU .data objects in retail order: MWCC addresses them off one section base
   lbl_1_data_2A0C0, so the unit defines them; its copy is dropped at integration. */

void fn_1_9D994(int arg0) {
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
    void *table;

    lbl_1_data_2A7E0.unk_80 = 0;
    lbl_1_data_2A7E0.unk_7C = 0;
    table = board_rules;
    if (arg0 == 0x2b) {
        table = board2_rules;
    }
    fn_1_9CF78(table, (FilterCallback)fn_1_9D93C);
}

typedef struct {
    u8 pad[0x468];
    f32 value;
} Fn14F04Result;

void fn_1_9D9E4(void) {
    f32 value;
    s32 offset;
    s32 i;
    s32 count;
    Fn14F04Result *result;

    value = 0.0f;
    lbl_1_data_2A7E0.unk_74 = 1;
    if (lbl_1_bss_960 == 9) {
        lbl_1_data_2A7E0.unk_70 = fn_1_86624();
    } else {
        lbl_1_data_2A7E0.unk_70 = 0x1e;
    }

    if (lbl_1_bss_3BE0 != 0) {
        result = (Fn14F04Result *)fn_1_14F04();
        count = lbl_1_bss_3BE0->unk_8;
        if (count > 0) {
            count--;
        } else {
            count = 0;
        }
        fn_1_17920(count, 0, 1.0f);
        value = result->value;
    }

    i = 0;
    offset = 0;
    while (i < (s8)lbl_1_data_2A7E0.unk_70) {
        fn_1_85C58(i, value);
        lbl_8006DB74((u8 *)lbl_1_data_2A7E0.unk_78 + offset);
        offset += 0x30;
        i++;
    }
}
/* WARNING: compiler-diff device, not original code. Layout stub for .rodata 0x4264..0x4280: aggregate
 * templates of a function the link stripped (no retail code reads them); it sits ahead of fn_1_9DB04's own literals. */
static void background_layout_rodata_4264(volatile u32 *o) { /* volatile keeps the copy and its template */
    u32 t[7] = {0x00FF00FF, 0, 0, 0, 0, 0, 0};
    o[0] = t[0];
    o[1] = t[6];
}

void fn_1_9DB04(void) {
    static BackgroundCurveKey keys[5] = {
        {1, 0.0f, 0.0f, 0.0f, 0.0f},
        {1, 3.0f, 0.0f, 0.0f, 0.0f},
        {1, 5.0f, -60.0f, -20.0f, -20.0f},
        {1, 6.0f, -60.0f, 54.54546f, 54.54546f},
        {1, 6.1f, 0.0f, 0.0f, 0.0f},
    };
    f32 v[3];
    f32 arr[30];
    s16 angle;
    s32 i;
    struct { s32 value; } j;
    f32 zero;
    f32 x;

    if ((s32)lbl_1_data_2A7E0.unk_74 != 0) {
        x = (f32)(lbl_1_data_2A7E0.unk_1C[0] / 60.0);
        if (x > keys[4].time) {
            lbl_1_data_2A7E0.unk_74 = 0;
        }
        angle = (s16)(fn_1_9E14C(5, keys, x) * 182.04445f);
#if VERSION == VERSION_JPN
        /* GFZJ01 has no fn_1_3FC48 gate on this trigger. */
        if (3.0 == x && (s16)fn_1_3F0C8() == 0x28) {
            fn_1_A2D84(0xa9091700);
        }
#else
        if (3.0 == x && (s16)fn_1_3F0C8() == 0x28 && fn_1_3FC48() == 0) {
            fn_1_A2D84(0xa9091700);
        }
#endif
    } else {
        angle = 0;
    }

    for (i = 0; i < (s8)lbl_1_data_2A7E0.unk_70; i++) {
        f32 cmp;
        lbl_8006DFE8((Fn183D28Vec3 *)(lbl_1_data_2A7E0.unk_78 + i * 0x30));
        if (lbl_1_data_2A7E0.unk_7C != 0) {
            lbl_8006E1B0((void *)(lbl_1_data_2A7E0.unk_7C + 8), v);
            cmp = *(f32 *)(lbl_1_data_2A7E0.unk_7C + 0x14);
        } else {
            cmp = 0.0f;
            psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
                mathutilData->mtxA[0][3]);
        }
        if (v[2] > cmp) {
            arr[i] = 0.0f;
        } else {
            arr[i] = (400.0f + v[2]) / 100.0f;
            if (arr[i] <= 0.0f) {
                continue;
            }
            if (arr[i] > 1.0f) {
                arr[i] = 1.0f;
            }
            if (lbl_1_data_2A7E0.unk_7C != 0) {
                fn_1_55FF0(arr[i]);
                fn_1_566EC(1, 0x80);
                fn_1_555D0((Sig_fn_1_555D0_Object *)lbl_1_data_2A7E0.unk_7C);
                fn_1_566EC(0, 0);
            }
        }
    }

    zero = 0.0f;
    if (lbl_1_data_2A7E0.unk_80 != 0 && (s32)lbl_1_data_2A7E0.unk_74 != 0) {
        for (j.value = 0; j.value < (s8)lbl_1_data_2A7E0.unk_70; j.value++) {
            if (arr[j.value] <= zero) {
                continue;
            }
            lbl_8006DFE8((Fn183D28Vec3 *)(lbl_1_data_2A7E0.unk_78 + ((0x30) * j.value)));
            lbl_8006E0B4(0.0f, 0.05f, 2.75f);
            mathutil_mtxA_rotate_x(angle);
            fn_1_55FF0(arr[j.value]);
            fn_1_555D0((Sig_fn_1_555D0_Object *)lbl_1_data_2A7E0.unk_80);
        }
    }
}
