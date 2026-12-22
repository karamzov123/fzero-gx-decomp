/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares, dot products and cross products of the math library's inline-asm kernels. */
#include "game/machine_parameters.h"
#include "version.h"
#include "rel/main_rel/sound_se.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "psvec.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_vec_dot_prod.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_set_translate_at.h"
#include "mathutil_mtxA_translate_y.h"
#include "mathutil_vec_cross_prod.h"
#include "fpscr_floorf.h"
#include "psvec_set_xyz.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"
#include "game/main_rel/car_types.h"
/* stcoli_bind_groups */
typedef struct Fn1_1384C_Found Fn1_1384C_Found;

/* stcoli_bind_groups */
struct Fn1_1384C_Found {
    u8 pad_00[0x1A];
    u16 unk_1A;
    u16 unk_1C;
    u32 unk_20;
    u8 pad_24[0x1C];
};


/* stcoli_bind_groups */
typedef struct {
    Fn1_1384C_Found *unk_0;
    u8 *unk_4;
} Fn1_1384C_Ent;

/* stcoli_bind_groups */
typedef struct {
    s32 unk_0;
    u32 unk_4;
    Fn1_1384C_Ent *unk_8;
} Fn1_1384C_Sub;

/* stcoli_bind_groups */
typedef struct {
    Fn1_1384C_Sub *unk_0;
    u32 unk_4;
} Fn1_1384C_List;


/* stcoli_bind_groups */
typedef struct Fn1_13A28 Fn1_13A28;

/* stcoli_bind_groups */
struct Fn1_13A28 {
    u8 unk_00[4];
    Fn1_13A28 *unk_04;
    Fn1_13A28 *unk_08;
    s32 unk_0c;
    Fn1_13A28 *unk_10;
    u8 unk_14[0x10];
    Fn1_13A28 *unk_24;
    Fn1_13A28 *unk_28;
    Fn1_13A28 *unk_2c;
    Fn1_13A28 *unk_30;
    Fn1_13A28 *unk_34;
    Fn1_13A28 *unk_38;
    Fn1_13A28 *unk_3c;
    Fn1_13A28 *unk_40;
    Fn1_13A28 *unk_44;
    u8 unk_48[8];
};


/* stcoli_unload */
typedef struct Node {
    u32 unk_0;
    u8 pad_4[0x8];
    s32 count;
    struct Node *children;
    u8 pad_14[0x50 - 0x14];
} Node;

/* stcoli_unload */
typedef struct StcoliNode StcoliNode;

/* stcoli_unload */
struct StcoliNode {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode *items;
    u8 rest[0x3c];
};

/* stcoli_unload */
typedef struct StcoliVec {
    u32 x;
    u32 y;
    u32 z;
} StcoliVec;

/* stcoli_unload */
typedef struct {
    unsigned char pad0[0x0c];
    int count;
    void *entries;
} Fn118F28Object;


/* stcoli_unload */
typedef struct {
    u32 f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
    u32 f28, f2c, f30, f34, f38, f3c, f40, f44;
} Cfg;

/* stcoli_unload */
typedef struct {
    u8 pad_0[0x4];
    Cfg *cfg;
    u8 pad_8[0xc];
    f32 fx;
    f32 fy;
    f32 fz;
    f32 rxv;
    f32 ryv;
    f32 rzv;
    f32 sxv;
    f32 syv;
    f32 szv;
} Entity;


/* stcoli_unload */
typedef struct {
    f32 m[10];
    f64 d;
} Mtx;


/* stcoli_unload */
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3c;
    u32 f40;
    u32 f44;
} fn_1_18784_Cfg;

/* stcoli_unload */
typedef struct {
    u32 f00;
    fn_1_18784_Cfg *cfg;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    f32 f18;
} Src;

/* stcoli_unload */
typedef struct {
    u32 f00;
    fn_1_18784_Cfg *cfg;
    u32 f08;
    s32 f0c;
    Src *f10;
    u32 f14;
    f32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2c;
} Motion;

/* stcoli_unload */
struct fn_1_2D524_Copy200 { char *a[10][5]; };

/* stcoli_unload */
struct fn_1_2D524_Copy8 { char *a[2]; };

/* stcoli_unload */
struct fn_1_2D524_lbl_1_rodata_BD8 {
    u8 pad_0[0x24];
    f32 unk_24;
    u8 pad_28[0x30];
    struct fn_1_2D524_Copy200 unk_58;
    struct fn_1_2D524_Copy8 unk_120;
    f32 unk_128;
    f32 unk_12C;
    f32 unk_130;
};


/* stcoli_unload */
typedef struct StcoliNode_fn_1_14F18 StcoliNode_fn_1_14F18;

/* stcoli_unload */
struct StcoliNode_fn_1_14F18 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_14F18 *items;
    u8 rest[0x3c];
};


/* stcoli_unload */
typedef struct {
    f32 d;
    Vec3 n;
    Vec3 verts[1];
} fn_1_14F18_Poly;

/* fn_1_15248 */
typedef struct {
    u8 pad_0[0x14c];
    Vec3 pos;
    u8 pad_158[0x200 - 0x158];
    f32 unk_200;
} Fn183D28Body;

/* fn_1_15248 */
typedef struct {
    u8 pad_0[0x8];
    Vec3 dir;
    f32 radius;
} Fn183D28Target;

/* fn_1_15248 */
typedef struct {
    s16 limit;
    s16 pad_2;
    Fn183D28Target **target;
    u8 pad_8[4];
} Fn183D28Entry;

/* fn_1_15248 */
typedef struct {
    u8 pad_0[0x8];
    Fn183D28Target **target;
} Fn183D28Slot;

/* fn_1_15248 */
typedef struct {
    u8 pad_0[0x344];
    Fn183D28Slot *slots[1];
} Fn183D28Alt;

/* fn_1_15248 */
typedef struct {
    u8 pad_0[0x320];
    s16 index;
    u8 pad_322[0xa];
    Fn183D28Body *body;
    Fn183D28Entry entries[6];
    u8 pad_378[0x18];
    u32 flags;
    u8 pad_394[0xc];
    Fn183D28Alt *alt;
} Fn183D28Car;


/* fn_1_15248 */
typedef struct {
    u8 pad_0[0x3ba];
    s16 state;
    u8 pad_3BC[0x84];
} CarTestCar;

/* fn_1_15248 */
typedef struct {
    u8 pad_0[0x4];
    Vec3 normal;
    Vec3 verts[1];
} fn_1_15248_Poly;


/* fn_1_15578 */
typedef struct {
    u8 pad_0[0x2C];
    u8 mtx0[0x30];
    u8 mtx1[0x30];
    u8 pad_8c[0xA0 - 0x8C];
} CellMtx;


/* fn_1_17098 */
typedef struct Fn_1_2A638 {
    unsigned char pad00[0x08];
    f32 field08;
    f32 field0c;
    f32 field10;
    unsigned char pad14[0x30];
    f32 field44;
    f32 field48;
} Fn_1_2A638;

/* fn_1_17098 */
/* fn_1_17098 */
typedef struct Fn_1_2A678_Dest {
    unsigned char pad00[0xc];
    Vec3 values;
} Fn_1_2A678_Dest;

/* fn_1_17098 */
typedef struct { f32 x, y, z, w; } Quat;

/* fn_1_18B40 */
struct fn_1_18B40_Obj {
    u32 flags;
    u8 pad_4[0x8];
    s32 count;
    struct fn_1_18B40_Obj *entries;
    u8 pad_14[0x38];
    s32 unk_4C;
};

/* fn_1_18B40 */
struct fn_1_18B40_Vec {
    u32 x;
    u32 y;
    u32 z;
};


/* fn_1_192E8 */
struct fn_1_192E8_Arg4 {
    u32 unk_0;
    u8 pad_4[0x38];
    f32 unk_3C;
    f32 unk_40;
};


/* fn_1_19AE0 */
typedef struct {
    u8 pad_0[0x30];
    f32 unk_30;
} SegSub;

/* fn_1_19AE0 */
typedef struct {
    u32 unk_0;
    u8 pad_4[0x4];
    SegSub *unk_8;
    u8 pad_C[0x30];
    f32 unk_3C;
    f32 unk_40;
} Seg;

/* fn_1_1ACC0 */
typedef struct {
    u8 pad_0[0x40];
    f32 unk_40;
} fn_1_1ACC0_Seg;


/* fn_1_1B010 */
typedef struct {
u32 flags;
u8 *cfg;
} StcoliEntity;


/* fn_1_1B2A4 */
typedef struct {
    u8 pad_0[0x4];
    f32 unk_4;
    f32 unk_8;
    u8 pad_C[0x8];
} Key;

/* fn_1_1B2A4 */
typedef struct {
    u8 pad_0[0x1C];
    s32 unk_1C;
    u8 pad_20[0x20];
    Key *unk_40;
} SegChild;

/* fn_1_1B2A4 */
typedef struct {
    u32 unk_0;
    SegChild *unk_4;
    u8 pad_8[0x28];
    f32 unk_30;
    u8 pad_34[0x8];
    f32 unk_3C;
    f32 unk_40;
} Seg_1B2A4;


/* fn_1_1C0D0 */
typedef struct {
    s32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
} fn_1_1C0D0_Key;

/* fn_1_1C0D0 */
typedef struct {
    u8 pad_0[0x1C];
    s32 unk_1C;
    u8 pad_20[0x20];
    fn_1_1C0D0_Key *unk_40;
} fn_1_1C0D0_Cfg;

/* fn_1_1C0D0 */
typedef struct {
    u32 unk_0;
    fn_1_1C0D0_Cfg *unk_4;
    u8 pad_8[0x28];
    f32 unk_30;
} fn_1_1C0D0_Wall;

/* fn_1_1D0CC */
typedef struct {
    u32 unk_0;
} Segment;

/* fn_1_1DCD8 */
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x20];
    u32 unk_28;
} SegCfg;

/* fn_1_1DCD8 */
typedef struct {
    u8 pad_0[0x4];
    SegCfg *unk_4;
    u8 pad_8[0x10];
    f32 unk_18;
} SegSrc;

/* fn_1_1DCD8 */
typedef struct {
    u32 unk_0;
    u8 pad_4[0x8];
    s32 unk_C;
    SegSrc *unk_10;
} Segment_1DCD8;


/* fn_1_1FDB0 */
struct fn_1_1FDB0_Arg0 { u8 pad_0[8]; f32 unk_8; };

/* fn_1_1FDB0 */
struct fn_1_1FDB0_Arg1 { u32 unk_0; u32 unk_4; u32 unk_8; };

/* fn_1_1FDB0 */
struct fn_1_1FDB0_Arg2 { u8 pad_0[8]; f32 unk_8; };

/* fn_1_1FDB0 */
struct fn_1_1FDB0_Arg3 { u32 unk_0; u32 unk_4; u32 unk_8; };


/* fn_1_1FFA0 */
typedef struct StcoliNode_fn_1_1FFA0 StcoliNode_fn_1_1FFA0;

/* fn_1_1FFA0 */
struct StcoliNode_fn_1_1FFA0 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_1FFA0 *items;
    u8 rest[0x3c];
};


/* fn_1_1FFA0 */
typedef struct Fn_1_20258 {
    unsigned char pad00[0x30];
    f32 field30;
    f32 field34;
    unsigned char pad38[4];
    f32 field3c;
    unsigned char pad40[0x28];
    f32 field68;
    f32 field6c;
    unsigned char pad70[0xc];
    u32 flags;
} Fn_1_20258;

/* fn_1_203E4 */
typedef struct {
    u8 pad_0[0x3C];
    f32 unk_3C;
    f32 unk_40;
    u8 pad_44[0x24];
    f32 unk_68;
    f32 unk_6C;
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    u32 unk_7C;
} fn_1_203E4_Obj;


/* fn_1_207DC */
struct fn_1_207DC_obj {
    u8 pad_0[0x30];
    f32 unk_30;
    f32 unk_34;
    u8 pad_38[4];
    f32 unk_3C;
    u8 pad_40[0x28];
    f32 unk_68;
    f32 unk_6C;
    u8 pad_70[0xC];
    u32 unk_7C;
};


/* fn_1_214C4 */
typedef struct StcoliNode_fn_1_214C4 StcoliNode_fn_1_214C4;

/* fn_1_214C4 */
struct StcoliNode_fn_1_214C4 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_214C4 *items;
    u8 rest[0x3c];
};


/* fn_1_2192C */
typedef struct Fn_1_21BE4 {
    u32 flags;
    unsigned char pad04[0x38];
    f32 field3c;
    f32 field40;
} Fn_1_21BE4;

/* fn_1_21F18 */
typedef struct {
    u8 pad_0[0x4];
    u32 key;
    u8 pad_8[0x20];
    void *curve;
} StcoliCurveSrc;

/* fn_1_21F18 */
typedef struct {
    u8 pad_0[0x4];
    StcoliCurveSrc *src;
    u8 pad_8[0x10];
    f32 value;
} StcoliCurveOwner;

/* fn_1_21F18 */
typedef struct {
    u8 pad_0[0xc];
    s32 mode;
    StcoliCurveOwner *owner;
} StcoliDrawEntity;

/* fn_1_2221C */
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x10];
    u32 unk_18;
    u8 pad_1C[0xC];
    BackgroundCurveKey *unk_28;
    u8 pad_2C[0x10];
    BackgroundCurveKey *unk_3C;
} fn_1_2221C_Anim;

/* fn_1_2221C */
typedef struct {
    u8 pad_0[0x4];
    fn_1_2221C_Anim *anim;
    u8 pad_8[0x10];
    f32 unk_18;
    u8 pad_1C[0x10];
    f32 unk_2C;
} fn_1_2221C_Obj;


/* fn_1_22B10 */
typedef struct StcoliNode_fn_1_22B10 StcoliNode_fn_1_22B10;

/* fn_1_22B10 */
struct StcoliNode_fn_1_22B10 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_22B10 *items;
    u8 rest[0x3c];
};


/* fn_1_22F90 */
typedef struct { unsigned char *field00; unsigned char *field04; unsigned char data[0xb8]; } Sig_fn_1_235C8_Fn_1_235C8;

/* fn_1_22F90 */
struct fn_1_22F90_Copy16 { u32 a[4]; };


/* fn_1_236CC */
/* fn_1_239C4 */
typedef struct Sig_fn_1_2BD30_StcoliOut2BD30 {
    u8 pad0[0xc]; Vec3 dir; Vec3 axis; u8 pad24[0x30-0x24];
    f32 speed, depth;
} Sig_fn_1_2BD30_StcoliOut2BD30;

/* fn_1_24A4C */
struct fn_1_24A4C_lbl_1_rodata_840 {
    u8 pad_0[0xC];
    f32 unk_C;
    u8 pad_10[0x10];
    f64 unk_20;
    u8 pad_28[0x28];
    f64 unk_50;
    u8 pad_58[0x98];
    f32 unk_F0;
    u8 pad_F4[0x28];
    f32 unk_11C;
    u8 pad_120[0x28];
    f32 unk_148;
    f32 unk_14C;
    f64 unk_150;
    f32 unk_158;
    f32 unk_15C;
    f32 unk_160;
    f32 unk_164;
    f32 unk_168;
    f32 unk_16C;
    f32 unk_170;
    f32 unk_174;
};

/* fn_1_253A4 */
typedef struct {
    u32 flag;                   // 0x0
    u8 _4[0x5c - 0x4];
} Corner;

/* fn_1_253A4 */
typedef struct {
    u32 state;                  // 0x0
    u8 _4[0x14 - 0x4];
    f32 f14;                    // 0x14
    f32 f18;                    // 0x18
    u8 _1c[0xa4 - 0x1c];
    f32 fa4;                    // 0xa4
    u8 _a8[0x1f8 - 0xa8];
    f32 f1f8;                   // 0x1f8
    f32 f1fc;                   // 0x1fc
    u8 _200[0x20c - 0x200];
    f32 f20c;                   // 0x20c
    u8 _210[0x244 - 0x210];
    Corner corner[4];           // 0x244
} ColObj;


/* fn_1_25480 */
typedef struct StcoliNode_fn_1_25480 StcoliNode_fn_1_25480;

/* fn_1_25480 */
struct StcoliNode_fn_1_25480 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_25480 *items;
    u8 rest[0x3c];
};


/* fn_1_278B8 */
struct fn_1_AA54_lbl_1_rodata_388 {
    f64 unk_0;
};

/* fn_1_278B8 */
typedef struct camera_reset_transition_Camera {
    u8 pad_00[0xA4];
    s16 unk_A4;
} camera_reset_transition_Camera;

/* fn_1_278B8 */
typedef struct camera_update_transition_Camera {
    u8 pad_00[0x78];
    s16 unk_78;
    u8 pad_7A[0x2A];
    s16 unk_A4;
} camera_update_transition_Camera;


/* fn_1_278B8 */
typedef struct { u8 pad_0[0x4]; f32 unk_4; u32 unk_8; f32 unk_C; } Bss_104C;


/* fn_1_278B8 */
typedef struct { u8 pad_0[0x20]; u32 unk_20; } Inner;

/* fn_1_278B8 */
typedef struct { u8 pad_0[0x8]; Inner *unk_8; } Outer;

/* fn_1_278B8 */
typedef struct {
    u8 data[0x10];
} CamEntry;


/* fn_1_28F08 */
typedef struct {
    f32 pad[43];
    f32 inv_x;
    f32 inv_y;
    f32 inv_z;
} ScaleInfo;

/* fn_1_294D0 */
typedef struct StcoliNode_fn_1_294D0 StcoliNode_fn_1_294D0;

/* fn_1_294D0 */
struct StcoliNode_fn_1_294D0 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_294D0 *items;
    u8 rest[0x3c];
};


/* fn_1_294D0 */
typedef struct StcoliNode_fn_1_29800 StcoliNode_fn_1_29800;

/* fn_1_294D0 */
struct StcoliNode_fn_1_29800 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_29800 *items;
    u8 rest[0x3c];
};


/* fn_1_29A0C */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_29A0C;

/* fn_1_29A0C */
typedef struct {
    f32 unk_0[3][4];
} Mtx34;

/* fn_1_2A8D0 */
struct fn_1_2A8D0_Copy12 { u32 a[3]; };

/* fn_1_2AF0C */
typedef struct CornerQuad {
    u8 unk_0[4];
} CornerQuad;

/* fn_1_2AF0C */
typedef struct CornerQuads {
    CornerQuad unk_0[5];
} CornerQuads;


/* fn_1_2B478 */
typedef struct StcoliNode_fn_1_2B524 StcoliNode_fn_1_2B524;

/* fn_1_2B478 */
struct StcoliNode_fn_1_2B524 {
    u32 flags;
    u8 pad[8];
    s32 count;
    StcoliNode_fn_1_2B524 *items;
    u8 rest[0x3c];
};


/* fn_1_2BA48 */
/* fn_1_2BD30 */
typedef struct StcoliOut2BD30 {
    u8 pad0[0xC];
    Vec3 dir;           /* 0x0C */
    Vec3 axis;          /* 0x18 */
    u8 pad24[0x30 - 0x24];
    f32 speed;          /* 0x30 */
    f32 depth;          /* 0x34 */
} StcoliOut2BD30;


extern void fn_1_694A4(s32, Vec3 *, Vec3 *, f32);
extern s16 fn_1_7B054(void);
extern uintptr_t fn_1_8627C(s32 index);
extern void *fn_1_868C0(s8 index);
extern void fn_1_8A168(void *);
extern void fn_1_8A190(void *, void *);
extern u32 fn_1_8C66C(u32 index);
extern s32 fn_1_8C6D4(s16);
extern s32 fn_1_8C704(s16);
extern void fn_1_A33F0(s32, f32);
extern void RumbleSetIfEnabled(int arg0, void *arg1, void *arg2);
extern void fn_80008DB4(void *, f32, void *, void *);
extern void fn_8006E2B0(void *, Vec3 *);
extern void fn_8006E5FC(Quat_29A0C *);
extern void fn_8006E7E4(void *, void *, s32);
extern void fn_8006E978(void *, void *, void *);
extern void fn_8006EB4C(Quat_29A0C *, Quat_29A0C *, Quat_29A0C *, f32);
#include "game/story_progress.h"
extern const f32 lbl_1_rodata_3508[4];
extern f32 lbl_8006D188(s16);
extern void lbl_8006D1B8(s16, f32 *);
extern void *lbl_8006D5A4(void *, void *, void *, f32);
extern void lbl_8006D5F0(void *, void *, f32);
extern void lbl_8006DA50(void);
extern void * lbl_8006DC34(void *);
extern void * lbl_8006DD48(void *, void *);
extern void lbl_8006DF44(void);
extern void lbl_8006E1D8(Vec3 *, f32, f32, f32);
#include "game/game_main.h"
/* One collision contact (hit or candidate) of the collision work area, 0x48 bytes. */


/* One probe record of the collision work area, 0x80 bytes. */


/* One box volume of the collision work area, 0x40 bytes. */


/* The collision state block of the work area (0x1B0 bytes in); fn_1_14F04 returns its address. */


/* The collision work area that lbl_801A66CC points to. */


#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_from_quat(void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
void stcoli_bind_groups(Fn1_1384C_List **arg0);
void adjust_model_tree_ptrs(Fn1_13A28 *arg0, intptr_t arg1);
void stcoli_load(s32 course, s32 initModels);
void stcoli_unload(void);
void stcoli_preload(char *arg0, int arg1);
void *stcoli_get_unk14(void);
void stcoli_patch_course_models(s32 index);
ColiState *fn_1_14F04(void);
s32 fn_1_14F18(Vec3 *pos, void *arg1, Vec3 *dir, f32 *outT, fn_1_14F18_Poly *poly, s32 count, u32 flags, f32 radius);
s32 fn_1_15248(Vec3 *pos, Vec3 *arg1, fn_1_15248_Poly *poly, s32 n, f32 radius);
s32 fn_1_15578(Vec3 *arg0, Vec3 *arg1, f32 *outT, Vec3 *outNrm, u32 flags, s32 *arg5, s32 arg6, TrackQuery *arg7, CurveCache *arg8, CarBody *racer);
s32 fn_1_163BC(Vec3 *arg0, Vec3 *arg1, s32 mask, s32 arg3);
s32 fn_1_16BA0(Vec3 *pos, f32 *ratio, s32 idx, s32 *sub, s32 strict);
f32 fn_1_16E68(Vec3 *pos, s32 idx, s32 sub);
u32 fn_1_17098(Vec3 *arg0, Vec3 *arg1, u32 v1, s32 *arg3, u32 arg4, TrackQuery *ctx, CurveCache *arg6);
void fn_1_17920(s32 index, void *arg1, f32 t);
s32 fn_1_17A9C(Vec3 *pos);
int fn_1_17B5C(int a, int b, int count, f32 threshold);
int fn_1_17C6C(int current, int next, int limit);
void fn_1_17D5C(Node *node, u32 *acc);
int fn_1_17FCC(int a, int b, int c);
int fn_1_180F4(int first, int second, int count, int ascending);
int fn_1_181CC(int a, int b, int c);
int fn_1_181F0(int a, int b, int c);
void fn_1_18214(Entity *arg0, f32 *arg1, CurveCache *arg2, f32 t);
void fn_1_18784(u32 arg0, Motion *a, Vec3 *b, void *c, f32 d);
void fn_1_18B40(void * arg0, void * arg1, u32 arg2, struct fn_1_18B40_Obj *arg3, struct fn_1_18B40_Vec *arg4, int arg5, void * arg6, void * arg7, f32 arg8, s32 arg9);
void fn_1_18F28(Fn118F28Object *obj, int *args, int arg2, float value);
void fn_1_18FFC(int a, int b, int c, int d, int e, int f, int g);
void fn_1_1902C(StcoliNode *root, StcoliVec *vec, void *arg3, f32 value);
int fn_1_192E8(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2, Vec3 *arg3, struct fn_1_192E8_Arg4 *arg4, f32 *arg5, TrackQuery *arg6, int arg7, u32 *arg9_input, int arg10_input, f32 arg8);
void fn_1_19AE0(Vec3 *arg0, Vec3 *arg1, u32 arg2, Seg *seg, Vec3 *scale, TrackQuery *ctx, void *arg6, s32 id, f32 arg8);
void fn_1_1ACC0(Vec3 *arg0, Vec3 *arg1, fn_1_1ACC0_Seg *arg2, f32 *arg3, f32 arg4);
void fn_1_1B010(u32 arg0, void *pos, u32 mode, StcoliEntity *entity, f32 *out, u32 arg5, void *work, f32 value);
void fn_1_1B2A4(Vec3 *arg0, Vec3 *arg1, u32 arg2, Seg_1B2A4 *seg, Vec3 *scale, TrackQuery *ctx, void *arg6, s32 id, f32 arg8);
void fn_1_1C0D0(Vec3 *a, Vec3 *b, u32 flags, fn_1_1C0D0_Wall *wall, f32 *scale, TrackQuery *ctx, void *arg6, int id, f32 arg8);
void fn_1_1D0CC(Vec3 *arg0, Vec3 *arg1, u32 arg2, Segment *arg3, Vec3 *arg4, TrackQuery *arg5, void *arg6, s32 arg7, f32 arg8);
void fn_1_1DCD8(Vec3 *arg0, Vec3 *arg1, u32 arg2, Segment_1DCD8 *arg3, Vec3 *arg4, TrackQuery *arg5, void *arg6, s32 arg7, f32 arg8);
void fn_1_1EBD4(Vec3 *arg0, Vec3 *arg1, u32 arg2, Segment *seg, Vec3 *scale, TrackQuery *ctx, void *arg6, int id, f32 arg8);
u32 fn_1_1FB80(void *pos, u32 mask);
u32 fn_1_1FC98(void *pos, u32 mask);
f32 fn_1_1FDB0(struct fn_1_1FDB0_Arg0 *arg0, struct fn_1_1FDB0_Arg1 *arg1, struct fn_1_1FDB0_Arg2 *arg2, struct fn_1_1FDB0_Arg3 *arg3);
f32 fn_1_1FFA0(Vec3 *p1, Vec3 *p2, Vec3 *p3, Vec3 *p4, Vec3 *outA, Vec3 *outB);
f32 fn_1_20258(Fn_1_20258 *self, f32 *out_ratio);
void fn_1_203E4(fn_1_203E4_Obj *obj, s32 noOut, Vec3 *out, f32 pos, f32 scale, f32 dir);
void fn_1_207DC(struct fn_1_207DC_obj *obj, f32 x, void *out);
int fn_1_20994(void *arg, f32 *out);
s32 fn_1_20A5C(Vec3 *pos, f32 *out_t);
s32 fn_1_210A8(Vec3 *pos, f32 *out_t, s32 index, s32 mode, Vec3 *out_pos);
s32 fn_1_214C4(f32 *out, s32 start, f32 x);
s32 fn_1_21644(void *arg0, f32 *arg1, s32 index);
s32 fn_1_216C0(Vec3 *pos, f32 *ratio, intptr_t index);
s32 fn_1_216F0(Vec3 *pos, s32 idx, s32 sub);
void fn_1_2192C(void *self, void *arg);
void fn_1_21950(uintptr_t arg0, f32 arg1, f32 arg2);
void fn_1_21BE4(Fn_1_21BE4 *self, void *arg);
void fn_1_21C5C(void *self, void *arg);
void fn_1_21CA0(Fn_1_21BE4 *self, void *arg);
void fn_1_21CFC(void *entity, Vec3 *scale, f32 t);
void fn_1_21F18(StcoliDrawEntity *entity, f32 *scale, f32 time);
void fn_1_2221C(fn_1_2221C_Obj *obj, Vec3 *scale, f32 t);
s32 fn_1_224F8(Vec3 *start, Vec3 *end, u32 *mask);
void fn_1_2277C(CarBody *obj, MachineParameterRecord *desc);
void fn_1_229EC(MachineParameterRecord *ctrl, f32 *out_pos, f32 *out_mag);
void fn_1_22B10(MachineParameterRecord *p, f32 speed);
void fn_1_22E8C(CarBody *self, MachineParameterRecord *source);
void fn_1_22F90(CarBody *arg0, int arg1);
void fn_1_23500(CarBody *self, f32 value);
void fn_1_235C8(Sig_fn_1_235C8_Fn_1_235C8 *self);
void fn_1_23610(void *self);
void fn_1_23640(CarProgress *self, int value);
void fn_1_236CC(CarBody *b);
s32 fn_1_239C4(CarBody *arg0, CarBody *arg1);
int fn_1_248C0(CarBody *self, int arg);
void fn_1_24A4C(CarBody *car);
int fn_1_24F10(CarBody *self, f32 value);
void fn_1_25004(CarBody *self);
void fn_1_250F8(CarBody *self);
s32 fn_1_251F8(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *out, s32 *flag, f32 p, f32 q);
f32 fn_1_253A4(ColObj *p);
void fn_1_25480(CarBody *p, void *vel, f32 speed);
void fn_1_25870(CarBody *self);
s32 fn_1_25A14(CarBody *m);
void fn_1_266A8(CarBody *obj);
f32 fn_1_26F34(uintptr_t arg0, f32 arg1, f32 arg2, f32 arg3);
f32 fn_1_278B8(CarBody *arg0, CarCorner *arg1, f32 arg2);
void fn_1_27DE4(CarBody *obj);
s32 fn_1_27E34(CarBody *arg0);
void fn_1_28184(CarBody *r);
void fn_1_28660(CarBody *self);
void fn_1_287E8(CarBody *self);
void fn_1_289B4(CarBody *p, u32 *out, void *arg2);
void fn_1_28F08(ScaleInfo *scale, Vec3 *src, f32 bias);
void fn_1_29044(CarBody *self, Vec3 *vec, void *arg2);
void fn_1_290E8(CarBody *p);
void fn_1_294D0(CarBody *p);
void fn_1_29800(CarBody *p);
void fn_1_29968(CarBody *self);
void fn_1_29A0C(CarBody *m);
void fn_1_2A214(CarBody *obj);
void fn_1_2A2A4(CarBody *self);
void fn_1_2A318(CarBody *self);
void fn_1_2A3E4(CarBody *self);
f32 fn_1_2A41C(CarBody *self, int arg);
s32 fn_1_2A500(void *self, Vec3 *out, Vec3 *pos, void *a, u32 b, f32 *outF);
void fn_1_2A638(void *arg0, Fn_1_2A638 *self);
void fn_1_2A678(CarBody *self, Fn_1_2A678_Dest *dest);
int fn_1_2A694(CarBody *self, void *arg1, TrackQuery *swap, u32 mask, Vec3 *out0, Vec3 *out1);
int fn_1_2A8D0(CarBody *arg0, u8 *arg1, TrackQuery *arg2, u32 arg3, Vec3 *arg4, u32 **arg5, u32 *arg6, u32 arg7);
void fn_1_2ABD4(CarBody *body, CarCorner *wheel);
s32 fn_1_2AF0C(CarBody *racer, Vec3 *normal);
f32 fn_1_2B478(void *arg0);
void fn_1_2B524(CarBody *self);
void fn_1_2B684(CarBody *obj);
void fn_1_2BA48(CarBody *p);
void fn_1_2BBD0(CarBody *self, CarBody *other, f32 threshold);
f32 fn_1_2BD30(CarBody *obj, StcoliOut2BD30 *out, Vec3 *src);
s32 fn_1_2BF8C(CarBody *arg0);
void fn_1_2C688(CarBody *car);

static inline f32 coli_vec_sq_len(const Vec3 *v)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

static inline f32 coli_vec_len(const Vec3 *v)
{
    return lbl_8006D0B4(coli_vec_sq_len(v));
}

static inline f32 coli_vec_distance(Vec3 *a, Vec3 *b)
{
    return lbl_8006D0B4(mathutil_vec_distance_sq(a, b));
}

/* fzgx:begin fn_1_2277C */
/* 0x5c */

/* 0x30 */

void fn_1_2277C(CarBody *obj, MachineParameterRecord *desc)
{
    s32 i;
    f32 len;
    f32 ax;
    CarSub3B4 *pt;

    obj->unk_0 = 0;
    obj->index = 0;
    obj->unk_6 = 0;
    strncpy(obj->name, desc->name, 31);
    obj->name[31] = 0;
    fn_1_22E8C((void *)obj, desc);

    obj->unk_AC = 52.0f * obj->mass / 16.0f;
    obj->unk_B0 = 45.0f * obj->mass / 16.0f;
    obj->unk_B4 = 52.0f * obj->mass / 16.0f;

    obj->unk_228 = 0.0f;
    for (i = 0; i < 4; i++) {
        obj->unk_244[i].unk_44 = 0.0f;
        obj->unk_244[i].unk_8 = desc->wheel_pos[i];
        obj->unk_244[i].unk_14.x = 0.0f;
        obj->unk_244[i].unk_14.y = 0.0f;
        obj->unk_244[i].unk_14.z = 0.0f;
        obj->unk_244[i].unk_0 = 0;
        obj->unk_244[i].unk_4 = 0.0f;
        obj->unk_244[i].unk_48 = 1.7f;
    }

    obj->unk_584 = 0.0f;
    obj->unk_588 = 1.0f;
    for (i = 0; i < 4; i++) {
        pt = &obj->unk_3B4[i];
        pt->unk_0 = desc->point_pos[i];
        pt->unk_24.x = 0.0f;
        pt->unk_24.y = 0.0f;
        pt->unk_24.z = 0.0f;
        len = coli_vec_len(&pt->unk_0);
        if (obj->unk_584 < len) {
            obj->unk_584 = len;
        }
        ax = PPC_FABS(pt->unk_0.x);
        if (obj->unk_588 < ax) {
            obj->unk_588 = ax;
        }
    }

    obj->unk_584 += 0.1f;
    obj->unk_474 = -1;
    obj->unk_475 = -1;
    obj->unk_590 = 0;
    obj->unk_5DA = 100;
    lbl_8006DAEC();
    lbl_8006D758();
    fn_1_22F90((void *)obj, 1);
    lbl_8006DB30();
}
/* fzgx:end fn_1_2277C */

/* fzgx:begin fn_1_229EC */
static void stcoli_restart(CarBody *obj)
{
    u16 timer;
    f32 boost;
    u8 count;
    u32 bit;
    f32 half;

    timer = obj->unk_214;
    boost = obj->unk_184;
    bit = obj->unk_0& 1;
    count = obj->unk_4C2;
    lbl_8006DAEC();
    lbl_8006DBAC((void *)((uintptr_t)obj + 0x594));
    fn_1_22F90((CarBody *)obj, 0);
    obj->unk_214 = timer;
    obj->unk_0|= 0x400;
    obj->unk_481 = 60;
    obj->unk_4C2 = count + 1;
    obj->unk_0|= bit;
    half = obj->unk_5DA / 2.0f;
    if (boost <= half) {
        obj->unk_184 = half;
    } else {
        obj->unk_184 = boost;
    }
    fn_1_8A190((void *)obj, (void *)1);
    lbl_8006DB30();
}


void fn_1_229EC(MachineParameterRecord *ctrl, f32 *out_pos, f32 *out_mag)
{
    f32 y;
    f32 x;
    f32 delta;
    f32 mag;
    f32 falloff;
    x = ctrl->unk_8;
    y = ctrl->unk_C;
    mag = *out_mag;
{
    f32 total;
    total = 40.0f * x / 348.0f + *out_pos;
    falloff = total / (36.0f + (40.0f * y));
    delta = total - mag;

    if (falloff < 0.0f) {
        falloff = 0.0f;
    }
    falloff = falloff * (x * (0.6f + x) * 4.0f);
    if (mag < 0.0f) {
        falloff *= 5.0f;
    }

    *out_pos = total - ((((f32)((delta)) * ((falloff)))));
}
    {
        f32 lim;
        if (*out_pos > (lim = ctrl->unk_40)) {
            *out_pos = *out_pos - lim;
        } else {
            *out_pos = 0.0f;
        }
    }

    if (mag < 0.0f) {
        delta *= 0.05f;
    }

    *out_mag = *out_mag + ((((f32)(1000.0f) * ((delta))))) / ctrl->weight;
    *out_mag = *out_mag - ((*out_mag * *out_mag) * 8.0f) / ctrl->weight;
    if (216.0 * *out_mag < 2.0) {
        *out_mag = 0.0f;
    }
}
/* fzgx:end fn_1_229EC */

/* fzgx:begin fn_1_22B10 */
/* Unknown retail function: the retail link removed it and no surviving code holds a copy of it.
   Its literals are .rodata 8A0..8BC (0.25f, 0.07f, 0.2f, 0.84, 2.0f; 0.07f and 0.84 have no retail reader).
   The retail body is not known: this placeholder only recreates the literals 8A0..8BC in retail order.
   LOST CODE (docs/LOST_CODE.md): the function that used these five numbers is gone. Nothing shows what it did.
   STRIPPED-FUNCTION STAND-IN, not original code (the body is a placeholder that only rebuilds the literals) */
static f32 stcoli_param_unknown(f32 x)
{
    f32 y;

    y = 0.25f * x;
    y += 0.07f;
    y *= 0.2f;
    y = y * 0.84;
    return y * 2.0f;
}

void fn_1_22B10(MachineParameterRecord *p, f32 speed) {
    f32 a;
    f32 b;
    f32 d;
    f32 t;
    f32 k;
    f32 r;
    f32 m;
    f32 y;
    f32 x;
    s32 flag;
    f32 scale;

    flag = 1;
    d = speed - 0.5f;
    if (d > 0.0f) {
        b = 0.0f;
        a = 1.0f;
        x = p->unk_1C;
        if (x > 1.0f) {
            p->unk_1C = x - 1.8f * (x * d);
        }
    } else {
        x = p->unk_1C;
        a = 0.0f;
        b = 1.4f;
        if (x < 1.0f) {
            p->unk_1C = x - 2.0f * ((2.0f - x) * d);
        } else if (x < 1.5f) {
            p->unk_1C = x - 1.2f * (x * d);
        } else {
            p->unk_1C = x - (1.2f - (x - 1.5f)) * (x * d);
        }
        if (p->unk_1C > 2.3f) {
            p->unk_1C = 2.3f;
        }
    }

    if (d < 0.0f && p->unk_8 >= 0.5f && p->unk_C <= 0.2f) {
        flag = 0;
    }

    t = d * PPC_FABS(a - p->unk_C);
    if (d > 0.0f) {
        k = 1.0f;
        if (p->unk_8 < 0.4f) {
            k = 3.2f;
        } else if (p->unk_8 >= 0.5f) {
            if (p->unk_C < 0.15f) {
                k = 0.0f;
            } else {
                k = -0.25f;
            }
        }
        t *= 0.16f * k;
    } else {
        r = (p->unk_C - 0.12f) / 0.08f;
        if (r > 1.0f) {
            r = 1.0f;
        }
        t *= 0.45f * (0.4f + 0.2f * r);
    }

    x = p->unk_8;
    if (x > 0.6f && d < 0.0f) {
        p->unk_8 = x + (2.0f * d) * PPC_FABS(0.7f - x);
    } else {
        p->unk_8 += 0.6f * (-d * PPC_FABS(b - x));
    }

    if (p->unk_8 < 0.4f) {
        m = 1.0f;
        if (p->unk_8 < 0.31f) {
            t *= 1.5f;
            m = 1.5f;
        }
        if (p->unk_3C > 0.03f) {
            m *= 1.5f;
        }
        if (d < 0.0f) {
            m *= 2.0f;
        }
        p->unk_3C -= PPC_FABS(0.7f * (m * (p->unk_3C * d)));
        if (p->unk_3C < 0.01f) {
            p->unk_3C = 0.01f;
        }
    }

    if (p->weight < 700.0f && p->unk_8 > 0.7f) {
        p->unk_8 = 0.7f;
    }

    p->unk_C += t;
    if (d > 0.0f) {
        p->unk_20 *= 1.0f - 0.6f * d;
    } else {
        p->unk_20 *= 1.0f - 0.2f * d;
    }

    scale = 1.0f;
    p->unk_10 = p->unk_10 * (scale + 0.25f * d);
    p->unk_14 = p->unk_14 * (scale + 0.25f * d);

    if (flag) {
        p->unk_34 *= scale + 0.1f * d;
    }
}

/* fzgx:end fn_1_22B10 */

/* fzgx:begin fn_1_22E8C */
void fn_1_22E8C(CarBody *self, MachineParameterRecord *source) {
    float first = source->weight;

    self->mass = first;
    self->unk_C = source->unk_10;
    self->unk_28 = source->unk_14;
    self->unk_14 = source->unk_20;
    self->unk_1C = source->unk_28;
    self->unk_20 = source->unk_2C;
    self->unk_24 = source->unk_30;
    self->unk_30 = source->unk_44;
    self->unk_10 = source->unk_18;
    self->unk_2C = source->unk_1C;
    self->unk_477 = source->unk_48;
    self->unk_34 = source->unk_4C;
    self->unk_38 = source->unk_50;
    self->unk_18 = source->unk_24;
    self->unk_220 = source->unk_8;
    self->unk_22C = source->unk_C;
    self->unk_230 = 0.57 * source->unk_34;
    self->unk_234 = source->unk_38;
    self->unk_238 = source->unk_3C;
    self->unk_23C = source->unk_40;
    if (source->unk_49 & 1) {
        self->unk_0 |= 0x100;
    } else {
        self->unk_0 &= ~0x100;
    }
    if (source->unk_49 & 2) {
        self->unk_0 |= (1u << 31);
    } else {
        self->unk_0 &= 0x7fffffff;
    }
}
/* fzgx:end fn_1_22E8C */

/* fzgx:begin fn_1_22F90 */
#include "mathutil_lc.h"
/* Unknown retail object: .rodata 918, 0.57f (the float twin of the 0.57 that fn_1_22E8C reads), no retail reader */
const f32 stcoli_unknown_918 = 0.57f;

void fn_1_22F90(CarBody *arg0, int arg1) {
    f32 v0;
    f32 v1;
    f32 v2;
    f32 v5;
    f32 v6;
    f32 v7;
    f32 v10;
    f32 v11;
    f32 v12;
    f32 v13;
    v0 = (0.0f); v1 = (1.0f);
    arg0->vel.x=0.0f; arg0->vel.y=0.0f; arg0->vel.z=0.0f;
    arg0->unk_CC=0.0f; arg0->unk_D0=0.0f; arg0->unk_D4=0.0f;
    arg0->unk_B8=0.0f; arg0->unk_BC=0.0f; arg0->unk_C0=0.0f;
    arg0->unk_A0.x=0.0f; arg0->unk_A0.y=0.0f; arg0->unk_A0.z=0.0f;
    arg0->unk_1B0.x=0.0f; arg0->unk_1B0.y=0.0f; arg0->unk_1B0.z=0.0f;
    arg0->unk_1A4.x=0.0f; arg0->unk_1A4.y=0.0f; arg0->unk_1A4.z=0.0f;
    arg0->unk_198.x=0.0f; arg0->unk_198.y=0.0f; arg0->unk_198.z=0.0f;
    arg0->unk_E0=0.0f; arg0->unk_E4=0.0f; arg0->unk_E8=0.0f;
    arg0->unk_4E4.x=0.0f; arg0->unk_4E4.y=0.0f; arg0->unk_4E4.z=0.0f;
    arg0->unk_4F0.x=0.0f; arg0->unk_4F0.y=0.0f; arg0->unk_4F0.z=0.0f;
    lbl_8006E1F0(&arg0->unk_1BC,0.0f,1.0f,0.0f);
    psvec_set((u8 *)arg0+124,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
    psvec_set((u8 *)arg0+136,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
    psvec_set((u8 *)arg0+1224,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
    lbl_8006DAEC();
    v2=(0.0f); lbl_8006E0B4(v2,(-0.100000001f),v2);
    psvec_set((u8 *)arg0+468,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
    lbl_8006DB30();
{
    f32 v3;
    psvec_set((u8 *)arg0+480,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);

    v3=(0.0f);
    v5=(200.0f);
    v6=(1.0f); v7=(2.0f);
    arg0->unk_1FC=0.0f; arg0->unk_20C=0.0f; arg0->unk_478=0.0f;
    arg0->unk_200=0.0f; arg0->unk_204=0.0f; arg0->unk_1F8=0.0f; arg0->unk_1F4=0.0f;
    arg0->unk_1C8=0.0f; arg0->unk_1CC=0; arg0->unk_1D0=0.0f;
    arg0->unk_C4=0.0f; arg0->unk_188=0; arg0->unk_C8=0.0f;
arg0->unk_184 = (f32)arg0->unk_5DA;
    arg0->unk_18B=0; arg0->unk_180=0.0f; arg0->unk_18A=0;
    arg0->unk_1EC=0.0f; arg0->unk_1F0=0.0f; arg0->unk_481=0;
    arg0->unk_17C=0.0f; arg0->unk_DC=0.0f; arg0->unk_590=0;
    arg0->unk_18C=0.0f; arg0->unk_476=0; arg0->unk_483=0;
    arg0->unk_190=0; arg0->unk_194=0; arg0->unk_196=0;
    arg0->unk_208=v5; arg0->unk_4AC=0.0f; arg0->unk_47C=0;
    arg0->unk_480=0; arg0->unk_197=0; arg0->unk_212=0;
    arg0->unk_210=0; arg0->unk_214=0; arg0->unk_216=0;
    arg0->unk_218=0; arg0->unk_21C=0; arg0->unk_61C=0;
    arg0->unk_4B2=0; arg0->unk_4C0=0; arg0->unk_4C1=255;
    arg0->unk_4C4=0; arg0->unk_4E0=0; arg0->unk_580=0.0f;
    arg0->unk_4B3=0; arg0->unk_4C6=0; arg0->unk_4C5=0;
    arg0->unk_5D9=0; arg0->unk_4C3=0; arg0->unk_4FC=0;
    arg0->unk_50C=4; arg0->unk_51C=0.0f; arg0->unk_518=0.0f;
    arg0->unk_4D4=0.0f; arg0->unk_4D8=0.0f; arg0->unk_5D4=0.0f;
}
    arg0->unk_50D=0; arg0->unk_4DC=v6; arg0->unk_591=0;
    arg0->unk_592=0; arg0->unk_593=0; arg0->unk_50F=0;
    arg0->unk_510=v7;
    { struct fn_1_22F90_Copy16 init_c = {{0, 0, 0, 0x3F800000}}; *(struct fn_1_22F90_Copy16 *)((u8 *)arg0+1476) = init_c; }
    arg0->unk_514=-1; arg0->unk_5D8=0;
    lbl_8006DAEC(); v10=(0.0f);
    mathutilData->mtxA[0][3]=v10; mathutilData->mtxA[1][3]=v10; mathutilData->mtxA[2][3]=v10;
    lbl_8006DB74((void *)(((u8 *)arg0+236))); lbl_8006DB74((void *)(((u8 *)arg0+284))); fn_1_29968((CarBody *)arg0);
    lbl_8006DC34(arg0->unk_520);
    arg0->unk_520[0][3]=arg0->pos.x;
    arg0->unk_520[1][3]=arg0->pos.y;
    arg0->unk_520[2][3]=arg0->pos.z;
    lbl_8006DD14((void *)arg0->unk_520,((u8 *)arg0+1428)); lbl_8006DB30(); lbl_8006DAEC();
    if (arg0->unk_6>40) { v11=(0.0f); lbl_8006E0B4(v11,(0.5f),v11); }
    lbl_8006DB74((void *)((u8 *)arg0 + 332)); lbl_8006DB74((void *)((u8 *)arg0 + 1360)); lbl_8006DB30();
    v12=(0.0f); arg0->unk_224=0.0f; arg0->unk_228=0.0f;
    arg0->unk_240=0; arg0->unk_241=0;
    *(f32 *)&arg0->unk_4A0=0.0f; *(f32 *)&arg0->unk_4A4=0.0f; *(f32 *)&arg0->unk_4A8=0.0f;
    if (arg1) { arg0->unk_0&= 0x24000300; *((u8 *)arg0+1218)=0; arg0->unk_D8=0.0f;
      arg0->unk_482=0; arg0->unk_213=0; arg0->unk_217=0;
    } else { arg0->unk_0&= 0x24010300; arg0->unk_58C &= 1; }
    v13=(0.0f); arg0->unk_58C &= -945;
    {
      u8 *a = (u8 *)arg0;
      u8 *b = (u8 *)arg0;
      u8 *p2;
      s32 i2;
      s32 i1;
      u8 *c;
      for (i1 = 0; i1 < 4; i1++, a += 0x5c, b += 0x30, v13 = v13) {
        c = b + 0x3b4;
        *(u32 *)(a+0x244)=0; *(f32 *)(a+0x288)=v13; *(f32 *)(a+0x29c)=v13;
        lbl_8006E1B0(a+0x24c,a+0x258); lbl_8006E1B0(a+0x24c,a+0x264);

        *(f32 *)(a+0x290)=v13;
        *(f32 *)(a+0x294)=v13; *(f32 *)(a+0x298)=v13;
        lbl_8006E1F0(a+0x27c,v13,1.0f,v13);
        lbl_8006E1F0(a+0x270,0.0f,1.0f,0.0f);
        lbl_8006E1D8((void *)(c + 0xc), 0.0f, 0.100000001f, 0.0f);
        lbl_8006E1B0(c,c+0x18);
        *(f32 *)(c+0x24)=v13; *(f32 *)(c+0x28)=v13; *(f32 *)(c+0x2c)=v13;
      }
      for (i2 = 0, p2 = (u8 *)arg0; i2 < 4; i2++, p2 += 4) {
        fn_1_235C8((void *)(*(Sig_fn_1_235C8_Fn_1_235C8 **)(p2 + 0x488)));
      }
    }
    fn_1_23610(arg0->unk_498);
    fn_1_23640((CarProgress *)arg0->unk_49C, arg1);
}
/* fzgx:end fn_1_22F90 */

/* fzgx:begin fn_1_23500 */
void fn_1_23500(CarBody *self, f32 value) {
    f64 factor;
    f32 amount;
    f32 one;

    factor = value / (216.0);
    amount = factor * self->mass;
    fn_1_22F90((void *)self, 1);
    if ((0.0f) != value) {
        lbl_8006E1F0(&self->vel.x, (0.0f), (0.0f), -amount);
        one = (1.0f);
        self->unk_224 = value / (200.0f);
        self->unk_0 |= 0x400;
        self->unk_200 = one;
        self->unk_481 = 0x5a;
    }
    fn_1_8A190((void *)self, (void *)(1));
}
/* fzgx:end fn_1_23500 */

/* fzgx:begin fn_1_235C8 */
void fn_1_235C8(Sig_fn_1_235C8_Fn_1_235C8 *self) {
    if (self != 0) {
        memset(self, 0, 0xc0);
        self->field00 = &self->data[0];
        self->field04 = &self->data[0x5c];
    }
}
/* fzgx:end fn_1_235C8 */

/* fzgx:begin fn_1_23610 */
void fn_1_23610(void *self) {
    if (self != 0) {
        memset(self, 0, 0x194);
    }
}
/* fzgx:end fn_1_23610 */

/* fzgx:begin fn_1_23640 */
void fn_1_23640(CarProgress *self, int value) {
    if (self != 0) {
        if (value != 0) {
            memset(self, 0, 0x1fc);
            self->unk_11C = -1;
            self->unk_15C = -1;
        } else {
            memset(self, 0, 0x117);
        }
        self->unk_80 = value;
        self->unk_90 = &self->unk_B8[0];
        self->unk_94 = &self->unk_C8[0];
        self->unk_9C[0] = -1;
        self->unk_B8[0] = -1;
        self->unk_D8[0] = -1;
    }
}
/* fzgx:end fn_1_23640 */

/* fzgx:begin fn_1_236CC */
#include "mathutil_lc.h"

/* game/vec3.h: inlined above */

/* translation column of the current matrix in the locked cache */

static inline void fn_1_236CC_set_translate(f32 x, f32 y, f32 z) {
    mathutilData->mtxA[0][3] = x;
    mathutilData->mtxA[1][3] = y;
    mathutilData->mtxA[2][3] = z;
}

#define BODY_VA0(b) (&(b)->unk_A0)

void fn_1_236CC(CarBody *b) {
    f32 rate;
    f32 speed;
    f32 inv;
    s32 i;
    Vec3 vel;
    Vec3 hit;
    s32 found;
    u8 n;
    f32 z, y, x;
    f32 zero;

    if (fn_1_2BF8C(b) != 0) {
        b->unk_58C &= ~0x8;
        return;
    }
    b->unk_58C |= 0x8;
    fn_1_289B4((void *)b, (void *)&found, (void *)&hit);
    if (fn_1_27E34((void *)b) != 0 && found != 0) {
        b->unk_1BC = hit;
    }
    vel = b->vel;
    speed = fn_1_253A4((void *)b);
    fn_1_25870((void *)b);
    rate = BODY_VA0(b)->y;
    if (b->unk_481 != 0) {
        for (i = 0; i < 4; i++) {
            fn_1_278B8(b, &b->unk_244[i], rate);
        }
    }
    if (b->unk_0 & 0x4) {
        b->unk_580 *= 0.02f;
    }
    if (PPC_FABS(b->unk_1F8) > 0.009999999776482582) {
        b->unk_580 *= 0.04f;
    }
    fn_1_25480((void *)b, &vel, speed);
    fn_1_2A214((void *)b);
    lbl_8006DBAC(b->unk_EC);
    fn_1_29800((void *)b);
    fn_1_290E8((void *)b);
    fn_1_294D0((void *)b);
    inv = 1.0f / b->mass;
    psvec_scale_add(&b->pos, &b->vel, inv, &b->pos);
    fn_1_28184((void *)b);
    mathutil_mtxA_set_translate(&b->pos);
    fn_1_28F08((void *)b, (void *)(BODY_VA0(b)), 0.0f);
    zero = 0.0f;
    fn_1_236CC_set_translate(zero, zero, zero);
    lbl_8006DB74(b->unk_EC);
    if (b->unk_0 & 0x2000) {
        b->unk_0 |= 0x80000;
    }
    if (b->unk_0 & 0x8000) {
        b->unk_0 &= ~0x180000;
    }
    if (b->unk_0 & 0x400) {
        n = b->unk_481;
        if (n < 30) {
            if (n % 6 == 0) {
                fn_1_2B524((void *)b);
            }
        } else if (n < 90) {
            zero = 0.0f;
            BODY_VA0(b)->x = zero;
            BODY_VA0(b)->y = zero;
            BODY_VA0(b)->z = zero;
        }
    }
    if (*((u8 *)b + 0x216) != 0) {
        (*((u8 *)b + 0x216))--;
    }
    b->unk_0 &= ~0x03803000;
    ((CarBody *)b)->unk_208 = 200.0f;
    fn_1_27DE4((void *)b);
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
#undef BODY_VA0
/* fzgx:end fn_1_236CC */

/* fzgx:begin fn_1_239C4 */
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))

#define U(p,o) (*(u32 *)((u8 *)(p)+(o)))

#define H(p,o) (*(s16 *)((u8 *)(p)+(o)))

#define B(p,o) (*(u8 *)((u8 *)(p)+(o)))

#define CarBody(p,o) (*(s8 *)((u8 *)(p)+(o)))

#define V(p,o) ((Vec3 *)((u8 *)(p)+(o)))

#define CLEAR_PAIR() do { U(arg0,0x514) &= ~(0x80000000U >> H(arg1,4)); U(arg1,0x514) &= ~(0x80000000U >> H(arg0,4)); } while (0)

s32 fn_1_239C4(CarBody *arg0, CarBody *arg1) {
    f32 v84, v85, v88, v89, v64, v65, v2, v6, v58, v59, v7, v3, v1;
    f32 v10, v11;
    f32 v5, v9, v41, v54;
    int v34, v96, v94, v95, v98, v99;
    Sig_fn_1_2BD30_StcoliOut2BD30 loc_F0;
    Sig_fn_1_2BD30_StcoliOut2BD30 loc_B8;
    Vec3 loc_AC, loc_A0, loc_94, loc_88, loc_7C, loc_70, loc_64;
    Vec3 loc_58, loc_4C, loc_40, loc_34, loc_28, loc_1C, loc_10;
    f32 loc_C;
    s32 loc_8;

    if ((arg0->unk_58C | arg1->unk_58C) & 0x10) return 0;
    if (U(arg0,0) & 0x20000000) {
        if (H(arg0,6) >= 2) v5 = 1.0f;
        else v5 = lbl_1_rodata_3508[H(arg0,6)*2+1];
        v10 = F(arg0,0x510)*v5;
        v10 = 0.800000012f * v10;
        v2 = F(arg0,8);
    } else { v10 = F(arg0,0x510); v2 = F(arg0,8); }
    if (U(arg1,0) & 0x20000000) {
        if (H(arg1,6) >= 2) v9 = 1.0f;
        else v9 = lbl_1_rodata_3508[H(arg1,6)*2+1];
        v11 = F(arg1,0x510)*v9;
        v11 = 0.800000012f * v11;
        v6 = F(arg1,8);
    } else { v11 = F(arg1,0x510); v6 = F(arg1,8); }
    v1 = coli_vec_distance(&arg0->pos, &arg1->pos);
    if (v1 > v11 + (v10 + (F(arg0,0x17c)/((f64)(216.0)) + F(arg1,0x17c)/((f64)(216.0))))) {
        CLEAR_PAIR();
        return 0;
    }
    fn_1_2BBD0((void *)(arg0),(void *)(arg1),v1);
    fn_1_2BBD0((void *)(arg1),(void *)(arg0),v1);
    v1 = coli_vec_distance(&arg0->unk_4C8,&arg0->pos);
    if (v1 > ((f64)(13.888888888888889))) {
        psvec_sub(&arg0->pos, &arg0->unk_4C8, &loc_94);
        lbl_8006D5F0(&loc_94,&loc_94,13.8888893f);
        psvec_add(&arg0->pos, &loc_94, &loc_94);
        lbl_8006D5F0(&arg0->vel, &loc_7C, (((f64)(13.888888888888889))*v2));
    } else { loc_94 = arg0->unk_4C8; loc_7C = arg0->vel; }
    v1 = coli_vec_distance(&arg1->unk_4C8,&arg1->pos);
    if (v1 > ((f64)(13.888888888888889))) {
        psvec_sub(&arg1->pos, &arg1->unk_4C8, &loc_88);
        lbl_8006D5F0(&loc_88,&loc_88,13.8888893f);
        psvec_add(&arg1->pos, &loc_88, &loc_88);
        lbl_8006D5F0(&arg1->vel, &loc_70, (((f64)(13.888888888888889))*v6));
    } else { loc_88 = arg1->unk_4C8; loc_70 = arg1->vel; }
    if (!fn_1_251F8((void *)&loc_94,(void *)&arg0->pos,(void *)&loc_88,(void *)&arg1->pos,(void *)&loc_C,(void *)&loc_8,v10,v11)) {
        if (!loc_8) { CLEAR_PAIR(); }
        return 0;
    }
    v3 = v10+v11;
    loc_C = 1.0f-loc_C;
    lbl_8006D5A4(&loc_94, &arg0->pos, &loc_AC, loc_C);
    lbl_8006D5A4(&loc_88, &arg1->pos, &loc_A0, loc_C);
    v7 = coli_vec_distance(&loc_AC,&loc_A0);
    v34 = 0;
    if (v7 < v3 && v7 > 1.1920929e-07f) v34 = 1;
    if (v34) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(U(arg0,0x514), (H(arg1,4)+1)&31, 31, 31) || PPC_RLWNM(U(arg1,0x514), (H(arg0,4)+1)&31, 31, 31)) v34 = 0;
    } else { CLEAR_PAIR(); }
    if (v34) {
        psvec_sub(&loc_A0,&loc_AC,&loc_64);
        lbl_8006D668((void *)&loc_64);
        {
            f32 offsetB = 0.5f*((0.00999999978f+v3)-v7);
            v41 = -offsetB;
            psvec_scale_add(&loc_AC,&loc_64,v41,&arg0->pos);
            psvec_scale_add(&loc_A0,&loc_64,offsetB,&arg1->pos);
        }
        psvec_add(&arg0->pos,&arg1->pos,&loc_40);
        psvec_scale(&loc_40,0.5f,&loc_40);
        v3 = fn_1_2BD30((void *)(arg0),(void *)&loc_F0,(void *)&loc_40);
        v1 = fn_1_2BD30((void *)(arg1),(void *)&loc_B8,(void *)&loc_40);
        if (v3 > v1) loc_34 = loc_F0.axis;
        else { loc_34.x = -loc_B8.axis.x; loc_34.y = -loc_B8.axis.y; loc_34.z = -loc_B8.axis.z; }
        v3 = coli_vec_len(&loc_7C);
        if (v3 > 1.1920929e-07f) v7 = v3*(lbl_8006D6FC(&loc_34,&loc_7C)/v2);
        else v7 = 0.0f;
        v3 = coli_vec_len(&loc_70);
        if (v3 > 1.1920929e-07f) v1 = v3*(lbl_8006D6FC(&loc_34,&loc_70)/v6);
        else v1 = 0.0f;
        v54 = (2.0f*(v7-v1))/(v2+v6);
        F(arg0,0x224) += 800.0f*(loc_F0.depth*v54);
        F(arg1,0x224) += 800.0f*(loc_B8.depth*v54);
        v1 = F(arg0,0x224);
        if (v1 < 0.0f) F(arg0,0x224) = 0.0f;
        v1 = F(arg1,0x224);
        if (v1 < 0.0f) F(arg1,0x224) = 0.0f;
        {
        v7 = v2*v54;
        v3 = -v6*v54;
        v58 = fn_1_2A41C((void *)(arg0),U(arg1,0)&0x200);
        v59 = fn_1_2A41C((void *)(arg1),U(arg0,0)&0x200);
        if (U(arg0,0)&0x80) { v58 *= 1.5f; v59 *= 1.20000005f; }
        if (U(arg1,0)&0x80) { v59 *= 1.5f; v58 *= 1.20000005f; }
        v64 = v59*(v3*v2);
        v65 = v58*(v7*v6);
        }
        psvec_scale(&loc_64,v64,&loc_58);
        psvec_scale(&loc_64,v65,&loc_4C);
        loc_28.x = 0.949999988f*(loc_58.x*F(arg0,0x1bc));
        loc_28.y = 0.949999988f*(loc_58.y*F(arg0,0x1c0));
        loc_28.z = 0.949999988f*(loc_58.z*F(arg0,0x1c4));
        psvec_sub(&loc_58,&loc_28,&loc_58);
        loc_28.x = 0.949999988f*(loc_4C.x*F(arg1,0x1bc));
        loc_28.y = 0.949999988f*(loc_4C.y*F(arg1,0x1c0));
        loc_28.z = 0.949999988f*(loc_4C.z*F(arg1,0x1c4));
        psvec_sub(&loc_4C,&loc_28,&loc_4C);
        *(&arg0->unk_500) = loc_58; *(&arg1->unk_500) = loc_4C;
        if ((U(arg0,0)|U(arg1,0))&0x20008) v84 = v85 = 1.5f;
        else v84 = v85 = 2.20000005f;
        if (U(arg0,0)&0x20000000) v84 = 1.0f;
        if (U(arg1,0)&0x20000000) v85 = 1.0f;
        psvec_scale(&loc_58,v84,&loc_28);
        if (coli_vec_len(&arg0->vel) > 0.100000001f &&
            coli_vec_len(&loc_58) > 0.100000001f) {
            v88 = lbl_8006D6FC(&arg0->vel,&loc_58);
            if (v88 > 0.0f) v88 = 0.0f;
            v1 = 0.699999988f*v88;
            v88 = 1.0f + v1;
            psvec_scale(&loc_28,v88,&loc_28);
        }
        psvec_add(&loc_28,&loc_7C,&arg0->vel);
        psvec_scale(&loc_4C,v85,&loc_28);
        if (coli_vec_len(&arg1->vel) > 0.100000001f &&
            coli_vec_len(&loc_4C) > 0.100000001f) {
            v89 = lbl_8006D6FC(&arg1->vel,&loc_4C);
            if (v89 > 0.0f) v89 = 0.0f;
            v1 = 0.699999988f*v89;
            v89 = 1.0f + v1;
            psvec_scale(&loc_28,v89,&loc_28);
        }
        psvec_add(&loc_28,&loc_70,&arg1->vel);
        lbl_8006DAEC();
        v94 = 0;
        v95 = 0;
        if ((U(arg0,0)&0x200) && (U(arg1,0)&0x200)) v96 = 1; else v96 = 0;
        v98 = v99 = 1;
        if (!(U(arg0,0)&0x200)) {
            if ((U(arg1,0)&0x200) && (U(arg0,0)&0x20008) && !(U(arg1,0)&0x20008)) v98 = 0;
        } else {
            if (!(U(arg1,0)&0x200) && (U(arg1,0)&0x20008) && !(U(arg0,0)&0x20008)) v99 = 0;
        }
        lbl_8006DBAC(arg0->unk_EC);
        psvec_scale(&loc_64,-0.5f,&loc_1C);
        fn_8006E2B0(&loc_1C,&loc_1C);
        fn_8006E2B0(&loc_58,&loc_10);
        F(arg0,0xc4) += loc_10.x;
        F(arg0,0xc8) += loc_10.z;
{
        f32 damage0;
        damage0 = (v59*(0.00200000009f*coli_vec_len(&loc_58)))/v58;
        if (v96) damage0 *= 0.00100000005f;
        if (U(arg1,0)&0x80) damage0 *= 0.300000012f;
        if (v98 && !B(arg0,0x4c5) && fn_1_24F10((void *)(arg0),damage0)) v94 = 1;
        RumbleSetIfEnabled(CarBody(arg0,0x474),(void *)4,(void *)12);
        lbl_8006DBAC(arg1->unk_EC);
        psvec_scale(&loc_64,0.5f,&loc_1C);
        fn_8006E2B0(&loc_1C,&loc_1C);
        fn_8006E2B0(&loc_4C,&loc_10);
        F(arg1,0xc4) += loc_10.x;
        F(arg1,0xc8) += loc_10.z;
        v1 = (v58*(0.00200000009f*coli_vec_len(&loc_4C)))/v59;
        if (v96) v1 *= 0.00100000005f;
        if (U(arg0,0)&0x80) v1 *= 0.300000012f;
        if (v99 && !B(arg1,0x4c5) && fn_1_24F10((void *)(arg1),v1)) v95 = 1;
        if (v94) {
            fn_1_2A318((void *)(arg1));
            if (CarBody(arg1,0x475) != -1 && !(U(arg1,0)&0x4000200)) sound_se_play(0xa9092100);
        }
        if (v95) {
            fn_1_2A318((void *)(arg0));
            if (CarBody(arg0,0x475) != -1 && !(U(arg0,0)&0x4000200)) sound_se_play(0xa9092100);
        }
        RumbleSetIfEnabled(CarBody(arg1,0x474),(void *)4,(void *)12);
        v1 = damage0+v1;
        }
        if (v1 > ((f64)(0.40000000000000002))) {
            RumbleSetIfEnabled(CarBody(arg0,0x474),(void *)2,(void *)9);
            RumbleSetIfEnabled(CarBody(arg1,0x474),(void *)2,(void *)9);
        } else if (v1 > ((f64)(0.10000000000000001))) {
            RumbleSetIfEnabled(CarBody(arg0,0x474),(void *)3,(void *)9);
            RumbleSetIfEnabled(CarBody(arg1,0x474),(void *)3,(void *)9);
        }
        if (U(arg0,0)&0x80) F(arg0,0x184) = 0.0f;
        if (U(arg1,0)&0x80) F(arg1,0x184) = 0.0f;
        lbl_8006DB30();
        U(arg0,0) |= 0x2000400; U(arg1,0) |= 0x2000400;
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_239C4 */

/* fzgx:begin fn_1_248C0 */
// Updates the collision state and reports whether the current flags trigger a response.

int fn_1_248C0(CarBody *self, int arg) {
    int result;
    int test;

    result = 0;
    if (self->unk_0 & 0x800) {
        if (self->unk_0 & 1) {
            result = 1;
        } else if (self->unk_0 & 0x10000) {
            result = 1;
        }
        if (!(self->unk_0 & 0x10000) && self->unk_4B3 == 0) {
#if VERSION != VERSION_JPN
            if (lbl_1_bss_960 == 9 && (char)lbl_1_bss_9C.chapter == 5) {
            } else if ((char)lbl_1_bss_9C.chapter == 6) {
            } else
#else
            if (lbl_1_bss_960 == 9 && (char)lbl_1_bss_9C.chapter == 6) {
            } else
#endif
            if (self->unk_475 != -1 && !(self->unk_0 & 0x04000200)) {
                sound_se_play(0xA9072100);
            }
            self->unk_4B3 = 1;
        }
    } else {
        test = self->unk_0 & 0x80;
        if (test && self->unk_4B3 == 0 && !(self->unk_0 & 0x10000)) {
            if (self->unk_475 != -1 && !(self->unk_0 & 0x04000200)) {
                sound_se_play(0xA9072200);
            }
            self->unk_4B3 = 1;
        }
        if ((self->unk_0 & 1) && test) {
            if ((self->unk_0 & 0x02810000) || arg) {
                result = 1;
            }
        }
    }
    if ((self->unk_0 & 0x40000000) && (self->unk_0 & 1)) {
        result = 1;
    }
    if (self->unk_0 & 0x10000000) {
        result = 0;
    }
    return result;
}
#undef GAME_VEC3_H
#undef F
#undef U
#undef H
#undef B
#undef CarBody
#undef V
#undef CLEAR_PAIR
#undef LENGTH
#undef DIST
/* fzgx:end fn_1_248C0 */

/* fzgx:begin fn_1_24A4C */
static void stcoli_update_speed(CarBody *car)
{
    f32 vx, vy, vz;
    f32 sq;
    s32 below;

    if (car->unk_0 & 0x8000) {
        car->unk_17C = 0.0f;
    } else {
        sq = coli_vec_len(&car->vel);
        car->unk_17C = 216.0 * (sq / car->mass);
        if (car->unk_17C > car->unk_D8) {
            below = car->unk_17C < 80.0f + car->unk_D8;
            below |= car->unk_17C < 1700.0f;
            below &= !(car->unk_0 & 0x3800000);
            if (below) {
                car->unk_D8 = car->unk_17C;
            }
        }
    }
}

static void stcoli_damage_timer(CarBody *car, s32 contact)
{
    if (car->unk_214 == 0) {
        car->unk_214 = 180;
        if ((car->unk_0 & 0x80) && ((car->unk_0 & 0x2800000) || contact != 0)) {
            car->unk_214 += 90.0;
        }
        if (car->unk_0 & 0x40000000) {
            car->unk_214 = 180;
        }
    }
}

static inline f32 fn_1_24A4C_speed(f64 scale, f32 magnitude, f32 mass) { return scale * (magnitude / mass); }

static inline f64 fn_1_24A4C_read_pointer(struct fn_1_24A4C_lbl_1_rodata_840 * owner) { return owner->unk_20; }


void fn_1_24A4C(CarBody *car) {
    s32 i;
    s32 contact;
    s32 below;
    f32 speed;
    f32 y;
    f32 zero;
    f32 vx, vy, vz;
    f32 sq;
    u32 flags;
    Car *other;
    union {
        f64 d;
        u32 w[2];
    } cvt;

    if (!(car->unk_58C & 8)) {
        return;
    }
    lbl_8006DBAC(car->unk_EC);
    mathutil_mtxA_set_translate(&car->pos);
    if (car->unk_4E0 != 0) {
        fn_1_2BA48((void *)car);
    }
    if ((car->unk_218 >> 25) & 1) {
        fn_1_24F10((void *)car, 0.33333334f);
        contact = 1;
        if ((car->unk_58C & 0x200) && (car->unk_0 & 0x80)) {
            fn_1_25004((void *)car);
        }
    }
    lbl_8006DBAC(car->unk_EC);
    mathutil_mtxA_set_translate(&car->pos);
    for (i = 0; i < 4; i++) {
        CarCorner *w = &car->unk_244[i];
        CarSub3B4 *s = &car->unk_3B4[i];
        w->unk_14 = w->unk_20;
        lbl_8006E1D8((void *)&w->unk_20, w->unk_8.x, w->unk_8.y + w->unk_44 - w->unk_48, w->unk_8.z);
        s->unk_C = s->unk_18;
        lbl_8006E1B0(s, &s->unk_18);
    }
    if (!(car->unk_58C & 0x10)) {
        y = car->pos.y;
        if (y < -5000.0f || ((f32 *)lbl_1_bss_3BE0->unk_24)[0] - 900.0f > y) {
            fn_1_25004((void *)car);
        }
    }
    if (car->pos.y < -10000.0f) {
        car->pos.y = -10000.0f;
        zero = 0.0f;
        car->vel.x = zero;
        car->vel.y = zero;
        car->vel.z = zero;
    }
    fn_1_29A0C((void *)car);
    stcoli_update_speed(car);
    if (fn_1_248C0((void *)car, 1) != 0) {
        stcoli_damage_timer(car, contact);
    } else {
        flags = car->unk_0;
        if (!(flags & 0x08000201)) {
            if ((flags & 0x80) && car->unk_4E0 == 0) {
                fn_1_2B684((void *)car);
            }
        } else if ((flags & 0x280) == 0x280) {
            speed = car->unk_17C;
            if (speed < 10.0f) {
                zero = 0.0f;
                car->vel.x = zero;
                car->vel.y = zero;
                car->vel.z = zero;
                car->pos = car->unk_88;
                car->unk_0 = car->unk_0 | 0x08000000;
                other = ((Car *)fn_1_868C0(car->index));
                if (!(car->unk_58C & 0x80)) {
                    car->unk_58C = car->unk_58C | 0x100;
                    other->unk_390 = other->unk_390 | 0x200000;
                }
                car->unk_58C = car->unk_58C | 0x80;
                if (lbl_801A66C8 + car->index == 0) {
                    sound_se_play(0xA9092E00);
                    if (car->unk_475 != -1 && !(car->unk_0 & 0x04000200)) {
                        sound_se_play(0xA9091200);
                    }
                }
            } else if (speed < 100.0f) {
                psvec_scale(&car->vel, 0.95f, &car->vel);
            } else if (speed < 400.0f) {
                psvec_scale(&car->vel, 0.99f, &car->vel);
            }
        }
    }
    if (car->unk_4C0 == 0 && !(car->unk_0 & 0x880)) {
        if (coli_vec_len(&car->unk_4B4) < 200.0f) {
            car->unk_4C0 = 60;
        }
    }
}
/* fzgx:end fn_1_24A4C */

/* fzgx:begin fn_1_24F10 */
int fn_1_24F10(CarBody *self, f32 value) {
    f32 amount;
    f32 dist;
    int result;

    if (self->unk_214 != 0 || self->unk_593 != 0) {
        return 0;
    }

    amount = value * self->unk_30;
    if ((self->unk_0 & 0x200) == 0 && amount > 20.0f) {
        amount = 20.0f;
    }

    if (amount > 1.01f * self->unk_5DA) {
        amount = 1.01f * self->unk_5DA;
    }

    self->unk_4AC = amount;
    dist = self->unk_184 - self->unk_4AC;
    self->unk_184 = dist;
    if (dist < 0.0f) {
        if ((self->unk_0 & 0x10080) != 0) {
            result = 0;
        } else {
            result = 1;
            self->unk_593 = 0x3c;
        }
        self->unk_0 |= 0x80;
        self->unk_184 = 0.0f;
        self->unk_224 = 0.0f;
        return result;
    }

    return 0;
}
/* fzgx:end fn_1_24F10 */

/* fzgx:begin fn_1_25004 */
void fn_1_25004(CarBody *self) {
    Car *result;
    f32 zero;

    result = (Car *)fn_1_868C0(self->index);
    if ((self->unk_58C & 0x10) == 0) {
        if ((s8)(u8)self->unk_474 != -1) {
            RumbleSetIfEnabled((s8)(u8)self->unk_474, (void *)(2), (void *)(0x1e));
        }
        zero = (0.0f);
        self->unk_0 |= 0x800;
        self->unk_0 |= 0x80;
        self->unk_0 |= 0x800000;
        self->unk_0 |= 0x40000000;
        self->unk_58C |= 0x10;
        self->unk_184 = zero;
        self->unk_224 = zero;
        self->vel.x = zero;
        self->vel.y = zero;
        self->vel.z = zero;
        self->unk_A0.x = zero;
        self->unk_A0.y = zero;
        self->unk_A0.z = zero;
        self->unk_17C = zero;
        self->unk_58C &= ~0x80;
        result->unk_390 &= ~0x200000;
        result->unk_390 |= 0x1000000;
    }
}
/* fzgx:end fn_1_25004 */

/* fzgx:begin fn_1_250F8 */
void fn_1_250F8(CarBody *self) {
    u16 value;
    f32 add;
    f32 elapsed;
    u32 delta;

    if ((self->unk_0 & 0x10000) == 0) {
        value = self->unk_210;
        add = 0.5f * self->unk_184;
        elapsed = value + add;
        delta = ((u32)self->unk_213 * 60) / 60;
        self->unk_210 = elapsed;
        if (self->unk_217 == 0) {
            self->unk_210 += 25;
        }
        if (self->unk_4B2 == 0) {
            self->unk_210 += 25;
        }
        if ((self->unk_58C & 1) == 0) {
            self->unk_210 += 40;
        }
        if (self->unk_0 & 0x80) {
            self->unk_210 += 25;
        }
        if (self->unk_210 > delta) {
            self->unk_210 -= delta;
        } else {
            self->unk_210 = 0;
        }
    }
    self->unk_0 |= 0x10000;
}
/* fzgx:end fn_1_250F8 */

/* fzgx:begin fn_1_251F8 */
s32 fn_1_251F8(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *d, f32 *out, s32 *flag, f32 p, f32 q) {
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len2;
    f32 cterm;
    f32 dt;
    f32 disc;

    *out = 100.0f;
    *flag = 0;

    ux = a->x - c->x;
    uy = a->y - c->y;
    uz = a->z - c->z;
    dx = b->x - d->x - ux;
    dy = b->y - d->y - uy;
    dz = b->z - d->z - uz;
    len2 = dx * dx + dy * dy + dz * dz;

    if (1.1920929e-07f > len2) {
        *flag = 1;
        return 0;
    }

    dt = ux * dx + uy * dy + uz * dz;
    cterm = ux * ux + uy * uy + uz * uz - (p + q) * (p + q);
    disc = dt * dt - len2 * cterm;

    if (0.0f > disc) {
        return 0;
    }
    if (0.0f >= cterm) {
        *out = 0.0f;
        return 1;
    }
    if (0.0f >= (cterm + (dt + (len2 + dt)))) {
        goto compute; /* Keep the verified branch to compute. */
    }
    if (0.0f <= dt) {
        return 0;
    }
    if (-dt >= len2) {
        return 0;
    }
compute:
    *out = -(dt + lbl_8006D0B4(disc)) / len2;
    return 1;
}
/* fzgx:end fn_1_251F8 */

/* fzgx:begin fn_1_253A4 */
// Scales collision response based on the flagged corner count.

// 0x5c

f32 fn_1_253A4(ColObj *p) {
    f32 f1, v, s;
    u32 flags = p->state;
    int i;

    if (!(flags & 0x400)) {
        return 0.0f;
    }

    v = 1.0f;
    s = 0.25f;
    for (i = 0; i < 4; i++) {
        if (p->corner[i].flag & 4) {
            v -= s;
        }
    }

    f1 = p->f18 * (p->f1f8 * p->f1fc);
    v = v * f1;
    f1 = p->f14 + v;
    f1 = f1 * -p->f1fc;
    if (flags & 0x20000) {
        f1 *= 0.3f;
    }

    {
        f32 t = 1.5f * f1;
        p->fa4 = p->fa4 + t;
    }
    if (PPC_FABS(p->fa4) < 1.0) {
        p->fa4 = 0.0f;
    }
    p->f20c = p->f1fc;
    return f1;
}
/* fzgx:end fn_1_253A4 */

/* fzgx:begin fn_1_25480 */
void fn_1_25480(CarBody *p, void *vel, f32 rate)
{
    Vec3 push;
    Vec3 kick;
    f32 drive;
    f32 grip;
    f32 yaw;
    f32 speed;
    f32 slip;
    f32 tilt;
    f32 bank;
    f32 *mtx;

    drive = -p->unk_C0;
    yaw = PPC_FABS(p->unk_B8);
    speed = coli_vec_len((Vec3 *)&p->unk_CC);
    if (!(p->unk_0 & 0x03800000) && speed > (10.0f * p->mass) / 216.0) {
        slip = p->unk_D4 / speed;
        slip = slip * slip;
        slip = (1.0f - slip) * p->unk_2C;
        if (slip > 1.0f) {
            slip = 1.0f;
        }
    } else {
        slip = 0.0f;
    }
    drive = fn_1_26F34((uintptr_t)p, drive, yaw, slip);
    grip = fn_1_2B478((void *)p);
    grip = 0.6f + (f64)(0.55f * PPC_FABS(grip));
    if (grip > 1.0f) {
        grip = 1.0f;
    }
    drive *= grip;
    psvec_scale(&p->vel, grip, &p->vel);

    if (p->unk_0 & 0x20) {
        p->unk_C8 += 0.05f * drive;
    } else {
        p->unk_C8 += 0.25f * drive;
    }

    if (p->unk_0 & 0x2) {
        mtx = lbl_801A6D00->mtxA[0];
        grip = 3.4f * (0.3f + ((mtx[10] * p->unk_1BC.z) + ((mtx[2] * p->unk_1BC.x) + (mtx[6] * p->unk_1BC.y))));
        if (grip > 1.0f) {
            grip = 1.0f;
        } else {
            if (grip < 0.0f) {
                grip = 0.0f;
            }
            grip = grip * grip;
        }
    } else {
        grip = 1.0f;
    }

    lbl_8006DAEC();
    tilt = p->unk_1FC * p->unk_20;
    bank = -(tilt + (p->unk_1F8 * p->unk_1C));
    if (p->unk_0 & 0x20000) {
        bank = 0.0f;
    }
    p->unk_4D4 = 0.75f * -tilt;
    mathutil_mtxA_rotate_y((s32)(182.04445f * (bank < -45.0f ? -45.0f : (bank > 45.0f ? 45.0f : bank))));
    lbl_8006E1F0(&push, 0.0f, 0.0f, -drive * grip);
    psvec_add(&push, &p->vel, &p->vel);
    lbl_8006DB30();

    speed = coli_vec_len(&p->vel);
    if (speed / p->mass > 0.9259259259259259) {
        if (p->unk_480 == 6) {
            f32 limit = speed;
            if (speed > 5.555555555555555 * p->mass) {
                limit = 5.555555555555555 * p->mass;
            }
            lbl_8006E1F0(&kick, p->unk_610 * limit, 0.0f, 0.0f);
            psvec_add(&kick, &p->vel, &p->vel);
        }
        if ((p->unk_218 >> 26) & 1) {
            lbl_8006E1F0(&kick, 0.0f, 1.13f * speed, 0.0f);
            psvec_add(&kick, &p->vel, &p->vel);
            p->unk_58C |= 2;
            p->unk_A0.x = 0.0f;
            p->unk_A0.z = 0.0f;
        }
    }

    p->unk_1F0 = p->unk_1EC / 20.0f;
    p->unk_1EC = p->unk_1EC + ((8.0f * p->unk_1F8) - (5.0f * p->unk_1F0));
}
/* fzgx:end fn_1_25480 */

/* fzgx:begin fn_1_25870 */
void fn_1_25870(CarBody *self) {
    u32 flags;
    int trigger;

    if (self->unk_476 != 0) {
        self->unk_476--;
    }
    flags = self->unk_0;
    if ((flags & 0x2) == 0) {
        if (self->unk_224 > 0.1f) {
            if ((flags & 0x2000) != 0) {
                self->unk_244[0].unk_0 &= ~4;
                self->unk_244[1].unk_0 &= ~4;
                self->unk_244[2].unk_0 &= ~4;
                self->unk_244[3].unk_0 &= ~4;
                self->unk_476 = self->unk_477;
            } else {
                trigger = 0;
                if ((flags & 0x1000) != 0 &&
                    PPC_FABS(self->unk_1FC) > 0.10000000149011612) {
                    trigger = 1;
                }
                if ((self->unk_0 & 0x8) != 0) {
                    trigger = 1;
                }
                if (trigger != 0) {
                    self->unk_244[0].unk_0 |= 4;
                    self->unk_244[1].unk_0 |= 4;
                    self->unk_244[2].unk_0 |= 4;
                    self->unk_244[3].unk_0 |= 4;
                }
            }
        }
    } else {
        self->unk_244[0].unk_0 &= ~4;
        self->unk_244[1].unk_0 &= ~4;
        self->unk_244[2].unk_0 &= ~4;
        self->unk_244[3].unk_0 &= ~4;
    }
    flags = self->unk_0;
    if ((flags & 0x4000) != 0 &&
        PPC_FABS(self->unk_1FC) < 0.10000000149011612) {
        self->unk_0 = flags & ~0x4000;
    }
    if (PPC_FABS(self->unk_1F8) > 0.30000001192092896) {
        self->unk_0 |= 0x4000;
    }
    if ((self->unk_0 & 0x4000) == 0) {
        return;
    }
    self->unk_244[0].unk_0 |= 0x10;
    self->unk_244[1].unk_0 |= 0x10;
    self->unk_244[2].unk_0 |= 0x10;
    self->unk_244[3].unk_0 |= 0x10;
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_25870 */

/* fzgx:begin fn_1_25A14 */
/* the track query result a corner's M+0x488[k] pair points at */

/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
#define BIT(word, k) PPC_RLWNM((word), ((k) + 1) & 31, 31, 31)

#define CUR (&lbl_801A66CC->scratchVec)

#define MINMAX(lo, hi, c)         \
    if (CUR->c > (hi).c) {        \
        (hi).c = CUR->c;          \
    } else if (CUR->c < (lo).c) { \
        (lo).c = CUR->c;          \
    }

static inline void fn_1_25A14_add_bounds(Vec3 *v, Vec3 *lo, Vec3 *hi)
{
    lbl_8006E1C0(v, &lbl_801A66CC->scratchVec);
    MINMAX(*lo, *hi, x)
    MINMAX(*lo, *hi, y)
    MINMAX(*lo, *hi, z)
}

s32 fn_1_25A14(CarBody *m)
{
    Vec3 vecs[4][4];
    Vec3 lo[3];
    Vec3 hi[3];
    u32 masks[4];
    Vec3 out0;
    Vec3 out1;
    Vec3 sum0;
    Vec3 sum1;
    u32 mask;
    u32 *mp;
    u32 v;
    s32 hit;
    s32 k;
    s32 a;
    s32 b;
    s32 i;
    s32 j;
    s32 found;
    f32 len1;
    f32 len0;
    s32 id;
    CarSub3B4 *c;
    TrackResult *r;
    u32 flags;
    CarCorner *h;
    TrackQuery *pair;
    CarSub3B4 *corner;
    s32 ok;
    SceneWork *p;
    CarSub3B4 *cc;
    f32 dist;
    u32 *refs[4][4];
    f32 best;
    s32 nearest;

    mask = 0x22800;
    if (m->unk_0 & 2) {
        mask |= 0x1700;
    }
    hit = fn_1_2A694((void *)m, (void *)&m->unk_3B4[0].unk_C, (void *)NULL, mask, (void *)&out0, (void *)&out1);
    a = fn_1_8C704(m->index);
    b = fn_1_8C6D4(m->index);
    flags = 0x01020005;
    if (a < 0 || a == b) {
        flags |= 0x02000000;
    }
    switch (fn_1_7B054()) {
    case 24:
        if (m->unk_50C < 4) {
            flags |= 0x80000000 >> m->unk_50C;
        }
        break;
    case 16:
        id = *m->unk_49C->unk_90;
        if (id >= 0x62 && id <= 0x77) {
            flags |= 0x80000000 >> m->unk_50C;
        }
        break;
    case 8:
        id = *m->unk_49C->unk_90;
        if ((id >= 0x22 && id <= 0x24) || (id >= 0x2D && id <= 0x2F)) {
            flags |= 0x80000000 >> m->unk_50C;
        }
        break;
    case 28:
        id = *m->unk_49C->unk_90;
        if ((id >= 0x77 && id <= 0x8E) || (id >= 0xAA && id <= 0xC4)) {
            flags |= 0x80000000 >> m->unk_50C;
        }
        break;
    }
    mp = masks;
    masks[0] = 0;
    masks[1] = 0;
    masks[2] = 0;
    masks[3] = 0;
    corner = m->unk_3B4;
    for (i = 0; i < 4; i++, corner++) {
        pair = m->unk_488[i];
        fn_1_2A8D0((void *)m, (u8 *)corner, (void *)pair, flags, vecs[i], refs[i], masks, 1 << (31 - i));
    }
    for (i = 0; i < 4; i++) {
        r = m->unk_488[i]->prev;
        if (hit) {
            r->unk_C = out0;
        } else {
            r->unk_C.x = 0.0f;
            r->unk_C.y = 0.0f;
            r->unk_C.z = 0.0f;
        }
    }
    if (m->unk_1C8 <= 1.1920928955078125e-07f) {
        m->unk_50F = 0;
    } else if (!(m->unk_61C & 0x01800000) && (m->unk_0 & 2)) {
        m->unk_50F = 0;
    }
    found = 0;
    if ((fn_1_7B054() != 29 && fn_1_7B054() != 39) || hit == 0) {
        for (i = 0; i < 4; i++) {
            pair = m->unk_488[i];
            if (m->unk_50F != 0 || (pair->prev->flags & 0xF0000000) != 0xF0000000) {
                if (!(m->unk_0 & 2) && m->unk_1C8 > 1.1920928955078125e-07f) {
                    m->unk_50F = 1;
                }
                found = 1;
                break;
            }
        }
    }
    h = m->unk_244;
    for (i = 0; i < 4; i++, h++) {
        if (found) {
            h->unk_0 |= 0x20;
            masks[0] = 0;
            vecs[i][0].x = 0.0f;
            vecs[i][0].y = 0.0f;
            vecs[i][0].z = 0.0f;
            vecs[i][1] = vecs[i][3];
            masks[1] = masks[3];
            if (refs[i][0] != NULL) {
                *refs[i][0] &= 0x0FFFFFFF;
            }
            if (refs[i][1] != NULL) {
                *refs[i][1] &= 0x0FFFFFFF;
            }
        } else {
            h->unk_0 &= ~0x20;
            masks[3] = 0;
            if (refs[i][3] != NULL) {
                *refs[i][3] &= ~4;
            }
        }
    }
    if (hit && masks[0]) {
        for (i = 0; i < 4; i++) {
            if (BIT(masks[0], i) && mathutil_vec_dot_prod(&out0, &vecs[i][0]) < 0.0f) {
                vecs[i][0].x = 0.0f;
                vecs[i][0].y = 0.0f;
                vecs[i][0].z = 0.0f;
                masks[0] &= ~(0x80000000 >> i);
                if (refs[i][0] != NULL) {
                    *refs[i][0] &= 0x0FFFFFFB;
                }
            }
        }
    }
    v = 0;
    for (i = 0; i < 4; i++) {
        if (BIT(masks[0], i)) {
            v |= *refs[i][0];
        }
    }
    v &= 0xC000;
    if (v == 0xC000) {
        v = 0;
    }
    for (i = 0; i < 4; i++) {
        m->unk_488[i]->prev->unk_18 = v;
    }
    for (i = 0; i < 4; i++) {
        psvec_add(&vecs[i][0], &vecs[i][2], &m->unk_3B4[i].unk_24);
    }
    vec_set_xyz(&m->unk_198, 0.0f, 0.0f, 0.0f);
    vec_set_xyz(&m->unk_1A4, 0.0f, 0.0f, 0.0f);
    if (hit || masks[0] || masks[1] || masks[2]) {
        lbl_8006DAEC();
        lbl_8006DF44();
        /* retail steps the vecs column (i) after mp, apart from the lo/hi row (j) */
        for (j = 0, i = 0; j < 3; j++, mp++, i++) {
            lo[j].x = 0.0f;
            hi[j].x = 0.0f;
            lo[j].y = 0.0f;
            hi[j].y = 0.0f;
            lo[j].z = 0.0f;
            hi[j].z = 0.0f;
            if (j == 0 && hit) {
                fn_1_25A14_add_bounds(&out0, &lo[j], &hi[j]);
            }
            for (k = 0; k < 4; k++) {
                if (BIT(*mp, k)) {
                    fn_1_25A14_add_bounds(&vecs[k][i], &lo[j], &hi[j]);
                }
            }
        }
        lbl_8006DB30();
        psvec_add(&hi[0], &hi[1], &m->unk_198);
        psvec_add(&hi[2], &m->unk_198, &m->unk_198);
        psvec_add(&lo[0], &lo[1], &m->unk_1A4);
        psvec_add(&lo[2], &m->unk_1A4, &m->unk_1A4);
        lbl_8006E1C0(&m->unk_1A4, &m->unk_1A4);
        lbl_8006E1C0(&m->unk_198, &m->unk_198);
    }
    psvec_add(&m->unk_198, &m->unk_1A4, &m->unk_1B0);
    if (hit) {
        psvec_sub(&out1, &m->unk_1B0, &lbl_801A66CC->scratchVec);
        p = lbl_801A66CC;
        cc = m->unk_3B4;
        for (i = 0; i < 4; i++, cc++) {
            dist = mathutil_vec_distance_sq(&p->scratchVec, &cc->unk_18);
            if (i == 0 || best > dist) {
                nearest = i;
                best = dist;
            }
        }
        c = &m->unk_3B4[nearest];
        if (c->unk_24.x == 0.0f && c->unk_24.y == 0.0f && c->unk_24.z == 0.0f) {
            c->unk_24 = out0;
        }
    }
    if (masks[3]) {
        m->unk_218 |= 0x02000000;
        m->unk_58C |= 0x200;
    }
    ok = hit || (masks[0] && (hi[0].x != 0.0f || hi[0].y != 0.0f || hi[0].z != 0.0f || lo[0].x != 0.0f ||
                              lo[0].y != 0.0f || lo[0].z != 0.0f));
    if (!ok) {
        return 0;
    }
    ok = masks[1] && (hi[1].x != 0.0f || hi[1].y != 0.0f || hi[1].z != 0.0f || lo[1].x != 0.0f ||
                      lo[1].y != 0.0f || lo[1].z != 0.0f);
    if (!ok) {
        return 1;
    }
    psvec_add(&hi[0], &lo[0], &sum0);
    psvec_add(&hi[1], &lo[1], &sum1);
    len1 = coli_vec_sq_len(&sum1);
    len0 = coli_vec_sq_len(&sum0);
    if (len1 < len0 || (hit && len1 < coli_vec_sq_len(&out0))) {
        return 1;
    }
    return 0;
}
#undef BIT
#undef CUR
#undef MINMAX
/* fzgx:end fn_1_25A14 */

/* fzgx:begin fn_1_266A8 */
#define GAME_VEC3_H

static inline f32 collision_factor(f32 speed, CarBody *obj,
                                  Vec3 *projected, Vec3 *remainder,
                                  f32 projection)
{
    f32 factor = 2.0 * PPC_FABS(0.5f + speed);
    psvec_scale(&obj->unk_1BC, projection, projected);
    psvec_sub(&obj->vel, projected, remainder);
    return factor;
}

static void stcoli_slide(CarBody *obj)
{
    Vec3 up;
    Vec3 projected;
    Vec3 remainder;
    f32 speed;
    f32 dot;
    f32 k;

    if (!(coli_vec_len(&obj->vel) / obj->mass < 0.046296296296296294)) {
        f32 len;
        lbl_8006E1F0((void *)&up, 0.0f, 1.0f, 0.0f);
        k = lbl_8006D6FC(&up, &obj->unk_1BC);
        speed = lbl_8006D6FC(&obj->vel, &obj->unk_1BC);
        len = coli_vec_len(&obj->vel);
        if (k < 0.0f) {
            k = 0.0f;
        }
        obj->unk_224 *= k;
        dot = len * speed;
        len = collision_factor(speed, obj, &projected, &remainder, dot);
        if (len < 0.9f) {
            lbl_8006D5F0(&remainder, &remainder, 0.9f * ((1.0f - (1.11f * len)) * k));
        }
        psvec_scale(&projected, k, &projected);
        psvec_sub(&obj->vel, &projected, &obj->vel);
        psvec_add(&obj->vel, &remainder, &obj->vel);
    }
}

void fn_1_266A8(CarBody *obj)
{
    Vec3 impulse;
    Vec3 converted;
    Vec3 part;
    f32 dot;
    f32 k;
    f32 speed;
    f32 collisionLength;
    f32 damage;
    s32 hit;
    s32 active;
    s32 i;

    hit = fn_1_25A14((void *)obj);
    collisionLength = coli_vec_len(&obj->unk_1B0);
    speed = coli_vec_len(&obj->vel) / obj->mass;
    if (collisionLength > 0.0023148148148148147) {
        if (hit != 0) {
            obj->unk_0 |= 0x800000;
            if (obj->unk_213 < 180) {
                obj->unk_213++;
            }
        } else {
            obj->unk_0 |= 0x1000000;
        }
        if ((obj->unk_0 & 0x10) && obj->unk_17C > 0.1) {
            if (collisionLength > 2.0) {
                RumbleSetIfEnabled(obj->unk_474, (void *)2, (void *)9);
            } else if (collisionLength > 0.5) {
                RumbleSetIfEnabled(obj->unk_474, (void *)3, (void *)9);
            } else {
                RumbleSetIfEnabled(obj->unk_474, (void *)4, (void *)9);
            }
        }
    }
    active = 0;
    if (collisionLength > 0.004629629629629629 && speed > 0.004629629629629629) {
        active = 1;
    }
    if (obj->unk_481 > 60) {
        active = active && (obj->unk_0 & 0x800000);
    }
    if (active) {
        obj->unk_500 = obj->unk_1B0;
        dot = lbl_8006D6FC(&obj->unk_1B0, &obj->vel);
        if (dot > 0.0f) {
            dot = 0.0f;
        }
        if (speed > 0.023148148148148147) {
            f32 normalDot = lbl_8006D6FC(&obj->unk_1B0, &obj->unk_1BC);
            damage = 0.0f;
            if ((f32)PPC_FABS(normalDot) < 0.7f) {
                normalDot = dot;
                normalDot *= dot;
                normalDot = (0.15f + normalDot) / 1.5f;
                normalDot *= coli_vec_len(&obj->vel);
                damage = normalDot;
                if (obj->unk_0 & 0x200) {
                    damage /= 2000.0f;
                } else {
                    damage /= 500.0f;
                    if (obj->unk_216) {
                        damage *= 0.15f;
                    }
                }
            }
            if (dot < -0.5f) {
                obj->unk_0 &= 0xFF9FFF9F;
                obj->unk_18A = 0;
                obj->unk_18B = 0;
            }
            if (obj->unk_17C > 0.1f) {
                if (damage > 0.4) {
                    RumbleSetIfEnabled(obj->unk_474, (void *)2, (void *)9);
                } else if (damage > 0.2) {
                    RumbleSetIfEnabled(obj->unk_474, (void *)3, (void *)9);
                } else {
                    RumbleSetIfEnabled(obj->unk_474, (void *)4, (void *)9);
                }
            }
            if ((obj->unk_0 & 0x800000) && obj->unk_214 == 0 && obj->unk_593 == 0) {
                f32 amount;
                f32 limit;
                amount = damage * obj->unk_30;
                if (!(obj->unk_0 & 0x200) && amount > 20.0f) {
                    amount = 20.0f;
                }
                limit = 1.01f * obj->unk_5DA;
                if (amount > limit) {
                    amount = limit;
                }
                obj->unk_4AC = amount;
                if ((obj->unk_184 -= obj->unk_4AC) < 0.0f) {
                    if (!(obj->unk_0 & 0x10080)) {
                        obj->unk_593 = 60;
                    }
                    obj->unk_0 |= 0x80;
                    obj->unk_184 = 0.0f;
                    obj->unk_224 = 0.0f;
                }
            }
        }
        lbl_8006D5F0(&obj->unk_1B0, &impulse, dot * coli_vec_len(&obj->vel));
        if (dot < 0.0f) {
            if (obj->unk_216 == 0) {
                f32 t = dot / 0.7f;
                f32 m = 0.2f + (0.6f * lbl_8006D0B4(1.0f - (t * t)));
                obj->unk_224 *= m;
                obj->unk_228 *= 0.3f + (0.4f * m);
            } else {
                f32 t = dot / 0.7f;
                f32 m = 0.64f + (0.35f * lbl_8006D0B4(1.0f - (t * t)));
                obj->unk_224 *= m;
                obj->unk_228 *= 0.3f + (0.6f * m);
            }
        }
        if (speed > 1.8518518518518519) {
            f32 factor;
            if (obj->unk_0 & 0x80) {
                factor = 3.4000000953674316 - (f64)(1.7000000476837158 * PPC_FABS(dot));
            } else if (obj->unk_216) {
                factor = 2.0 - PPC_FABS(dot);
            } else {
                factor = 3.0 - (f64)(1.5 * PPC_FABS(dot));
            }
            if (dot < -0.4f && speed > 3.240740740740741) {
                k = -factor;
                psvec_scale(&impulse, k, &impulse);
                psvec_add(&impulse, &obj->vel, &obj->vel);
            } else {
                k = -factor;
                psvec_scale(&impulse, k, &impulse);
                psvec_add(&impulse, &obj->vel, &obj->vel);
            }
            if (obj->unk_216 == 0) {
                obj->unk_244[0].unk_0 |= 4;
                obj->unk_244[1].unk_0 |= 4;
                obj->unk_244[2].unk_0 |= 4;
                obj->unk_244[3].unk_0 |= 4;
            }
            obj->unk_216 = 20;
        } else {
            k = -1.0f;
            psvec_scale(&impulse, k, &impulse);
            psvec_add(&impulse, &obj->vel, &obj->vel);
        }
        fn_8006E2B0(&impulse, &converted);
        obj->unk_C4 += converted.x;
        obj->unk_C8 += converted.z;
        if (obj->unk_0 & 0x400) {
            for (i = 0; i < 4; i++) {
                part = obj->unk_3B4[i].unk_0;
                part.z += 0.2f;
                fn_1_29044((void *)obj, (void *)&part, (void *)&obj->unk_3B4[i].unk_24);
            }
        }
        if (obj->unk_481 > 60) {
            fn_1_2A2A4((void *)obj);
        }
    } else if (obj->unk_0 & 0x10) {
        stcoli_slide(obj);
    }
    psvec_add(&obj->pos, &obj->unk_1B0, &obj->pos);
}
#undef GAME_VEC3_H
/* fzgx:end fn_1_266A8 */

/* fzgx:begin fn_1_26F34 */
#define GAME_VEC3_H

#define F(o) (*(f32 *)((u8 *)arg0+(o)))

#define U(o) (*(u32 *)((u8 *)arg0+(o)))

#define H(o) (*(u16 *)((u8 *)arg0+(o)))

#define B(o) (*(u8 *)((u8 *)arg0+(o)))

#define K(n) K_##n

#define K_C 0.0f

#define K_14 1.0f

#define K_1C 0.5f

#define K_28 40.0f

#define K_2C 348.0f

#define K_30 36.0f

#define K_34 4.0f

#define K_38 0.6f

#define K_3C 5.0f

#define K_40 0.05f

#define K_44 1000.0f

#define K_68 0.2f

#define K_78 2.0f

#define K_98 0.15f

#define K_A4 0.12f

#define K_C8 0.01f

#define K_104 0.8f

#define K_114 1.1920928955078125e-7f

#define K_11C 0.95f

#define K_130 0.3f

#define K_168 10.0f

#define K_16C 100.0f

#define K_24C 0.0001f

#define K_250 0.014f

#define K_254 9.0f

#define K_258 60.0f

#define K_25C 3.0f

#define K_260 0.16666667f

#define K_264 1200.0f

#define K_268 1600.0f

/* squared ratio: the argument is evaluated once and its square taken in place */

static inline f32 sq_f32(f32 x) { return x * x; }

f32 fn_1_26F34(uintptr_t arg0, f32 arg1, f32 arg2, f32 arg3) {
 u32 v0=U(0), v1; s32 v9;
 f32 v5, v16, v36, v41, v2, v45, v49, v52, v54, v60, v66;
 f32 v6, v7, v28, v30, v31, v32;
 s32 v14;
 if ((v0&0x80) && H(0x4e0)<120) {
  v1=B(0x197);
  if(v1>60) { F(0x200)=K(C); F(0x204)=K(24C); }
  else B(0x197)=v1+1;
  return K(C);
 }
 v5=F(0x200);
 if(U(0x58c)&4) {
  if(v5<K(C) || B(0x197)>=30) v5=K(C);
 } else {
  if(v5<K(C) || F(0x204)>K(C)) v5=K(C);
 }
 if(!(v0&0x400) && v5<K(130)) v5=K(C);
 if(v5>K(114)) {
  if(!(v0&0x400)) { U(0)|=0x400; B(0x481)=1; }
  if(U(0)&0x8000) F(0xdc)=(F(0xdc)+v5);
  else if(F(0xdc)>K(C)) { F(0x224)=K(14); U(0)|=0x180000; F(0xdc)=K(C); }
 } else {
  v6=F(0xdc);
  if(v6>K(C)) {
   v7=(v6-K(78));
   F(0xdc)=v7;
   if(v7<K(C)) F(0xdc)=K(C);
   if(!(U(0)&0x8000)) F(0x224)=K(C);
  } else if(v0&0x8000) F(0x224)=K(C);
 }
 v1=U(0);
 if(v1&0x8000) {
  F(0x224)=(K(250)*F(0xdc)); B(0x241)=0; B(0x240)=0; return -arg1;
 }
 arg1=(arg1/F(8));
 if((s8)B(0x474)!=-1) {
  v9=(v1>>6)&1;
  if(H(0x4c6)) { U(0)=v1&~0x40; H(0x4c6)--; }
  if(v9 != 0) { if(H(0x4c6)) H(0x4c6)++; else H(0x4c6)=6; }
 }
 v1=U(0);
 if(v1&0x400000) {
  v16=(K(14)-(F(0x228)/(K(254)*F(0x230))));
  v14=(K(1C)*(K(258)*F(0x234)));
  fn_1_2A3E4((void *)((CarBody *)arg0));
  if((u8)v14>B(0x18a)) B(0x18a)=v14;
  U(0)&=~0x40; U(0)|=0x20;
  if(v16<K(68)) v16=K(68);
  F(0x228)=(F(0x228)+((K(78)*F(0x230))*v16));
  RumbleSetIfEnabled(((CarBody *)arg0)->unk_474,(void *)3,(void *)15);
  if(B(0x4b2)<100) B(0x4b2)++;
 } else if(B(0x18a)) {
  U(0)=v1&~0x40; U(0)|=0x20;
 } else if((v1&0x40) && F(0x184)>K(14) && v5>K(C)) {
  v16=(K(14)-(F(0x228)/(K(254)*F(0x230))));
  fn_1_2A3E4((void *)((CarBody *)arg0));
  v14=(K(258)*F(0x234));
  B(0x18a)=v14; B(0x18b)=v14;
  U(0)|=0x20; U(0)&=~0x200000;
  if(v16<K(68)) v16=K(68);
  if(B(0x217)<100) B(0x217)++;
  F(0x228)=(F(0x228)+(F(0x230)*v16));
  RumbleSetIfEnabled(((CarBody *)arg0)->unk_474,(void *)1,(void *)15);
 } else {
  U(0)&=0xffdfff9f;
  F(0x228)=(F(0x228)-((K(34)+(K(1C)*F(0x228)))/K(258)));
 }
 if(U(0)&8) {
  v28=F(0x228);
  F(0x228)=(v28-((K(25C)+(K(1C)*v28))/K(258)));
  v5 *= K(104);
 } else {
  v30=F(0x228);
  F(0x228)=(v30-((K(78)+(K(1C)*v30))/K(258)));
 }
 if(F(0x228)<K(C)) F(0x228)=K(C);
 v5 *= (K(28)*F(0x220));
 if(U(0)&0x20) {
  if(B(0x18b)) { F(0x184)=(F(0x184)-(K(260)*F(0x4dc))); B(0x18b)--; }
  if(--B(0x18a)==0 && F(0x17c)>K(264)) {
   v36=((F(0x17c)-K(264))/K(258));
   if(v36>K(168)) v36=K(168);
   if(v36>H(0x4c6)) H(0x4c6)=v36;
  }
  if(F(0x184)<K(C8)) {
   F(0x184)=K(C8); B(0x18b)=0;
   if(U(0)&0x200000) {
    v14=(K(1C)*(K(258)*F(0x234)));
    if(B(0x18a)>(u8)v14) B(0x18a)=v14;
   } else B(0x18a)=0;
  }
 }
 {
 f32 v40, v42, v43, v44;
 v41=(v5/K(2C));
 v2=F(0x22c);
 v40=(K(28)*v2);
 v41+=F(0x224);
 v45=K(78);
 v44=((K(30)+v40)+(F(0x228)*v45));
 v42=F(8); v43=K(C);
 arg2=((arg2*F(0x220))/v42);
 v2=(v41-arg1);
 v49=(v41/v44);
 if(v49<v43) v49=v43;
 v49 *= (K(34)*(F(0x220)*(K(38)+F(0x220))));
 v1=U(0);
 if(v1&0x400040) v49=K(C);
 else if(v1&0x20) { if(v42>K(44)) v49 *= K(1C); else v49 *= K(130); }
 }
 if(v2>K(C) && (arg1<K(C) || ((U(0x218)>>29)&1))) v49 *= K(3C);
 v52=((K(14)-arg3)*((v2*v49)+(arg2*F(0x238))));
 if(F(0x200)<K(14)) v52=(v52*(K(40)+(K(11C)*F(0x200))));
 F(0x224)=(v41-v52);
 if(F(0x204)>K(40)) { if(B(0x197)<30) B(0x197)++; } else B(0x197)=0;
 if(U(0x58c)&4) {
  if(B(0x197)>=15) v54=(F(0x204)*(K(1C)*v49)); else v54=K(C);
 } else v54=(F(0x204)*(K(1C)*v49));
 if(v54>K(A4)) v54=K(A4);
 if(v54>F(0x224)) F(0x224)=K(C); else F(0x224)=(F(0x224)-v54);
 if(F(0x224)>F(0x23c)) F(0x224)-=F(0x23c); else F(0x224)=K(C);
 if(!(v54>K(C))) {
  v60=K(14); if(!(U(0)&0x2000)) v60=K(130);
  if(arg1<K(C)) v2=(v2*(K(1C)*v60));
  else if(v2<K(C)) v2=(v2*(K(1C)*v60));
 }
 if(B(0x241)) {
  F(0x224)=(F(0x224)*(K(14)-(K(38)*sq_f32((B(0x240)/(K(25C)*B(0x241)))))));
  if(B(0x240)>B(0x241) || F(0x224)<=K(C)) { B(0x240)=0; B(0x241)=0; }
  else B(0x240)++;
 }
 v1=U(0);
 if(v1&0x80) {
  v66=(F(0x17c)/K(16C)); if(v66>K(14)) v66=K(14);
  v2=(v2*(K(68)-(K(98)*v66)));
 }
 if(v1&0x200020) { if(F(8)>K(44)) v2=K(268)*v2; else v2=K(264)*v2; }
 else v2=K(44)*v2;
 return v2;
}
#undef GAME_VEC3_H
#undef F
#undef U
#undef H
#undef B
#undef K
#undef K_C
#undef K_14
#undef K_1C
#undef K_28
#undef K_2C
#undef K_30
#undef K_34
#undef K_38
#undef K_3C
#undef K_40
#undef K_44
#undef K_68
#undef K_78
#undef K_98
#undef K_A4
#undef K_C8
#undef K_104
#undef K_114
#undef K_11C
#undef K_130
#undef K_168
#undef K_16C
#undef K_24C
#undef K_250
#undef K_254
#undef K_258
#undef K_25C
#undef K_260
#undef K_264
#undef K_268
/* fzgx:end fn_1_26F34 */

/* fzgx:begin fn_1_278B8 */
f32 fn_1_278B8(CarBody *arg0, CarCorner *arg1, f32 arg2) {
    f64 tmp_call4;
    s32 v0;
    f32 v1, v2, v3;
    s16 v4;
    void *v5;
    f32 v6, v7;
    s32 v8;
    f32 v9, v10, v11, v12;
    u32 v13;
    s32 unk_1;
    f32 v15, v16, v17, v18, v19, v20;
    u32 v21;
    f32 v22, v23, v27, v25, v26, v24;
    f64 v28;
    u32 v29;
    f32 v31, v34;
    void *v35;
    f32 v36, v37;
    Vec3 loc_2C;
    Vec3 loc_20;
    Vec3 loc_14;
    Vec3 loc_8;
    f64 t3;
    v0 = (arg1->unk_0 & 4);
    psvec_sub(&arg1->unk_14, &arg1->unk_20, &loc_2C);
    lbl_8006DAEC();
    v1 = (arg0->unk_1FC * arg0->unk_20);
    v2 = 182.04444885253906f;
    v3 = -(v1 + (arg0->unk_1F8 * arg0->unk_1C));
    v6 = v3 < -45.0f ? -45.0f : (v3 > 45.0f ? 45.0f : v3);
    v4 = (v2 * v6);
    mathutil_mtxA_rotate_y((s16)(v4 / 2));
    v5 = &loc_2C;
    fn_8006E2B0(v5, (Vec3 *)v5);
    tmp_call4 = coli_vec_len(&loc_2C);
    t3 = 216.0 * tmp_call4;
    v6 = 0.0f;
    loc_14.y = v6;
    loc_14.x = 1.0f;
    loc_14.z = v6;
    v7 = (t3 / 1000.0);
    v11 = loc_2C.x;
    v8 = 0;
    if (v0 == 0 && (arg1->unk_0 & 0x10) != 0) v8 = 1;
    v9 = v6;
    if (v8 != 0 || arg0->unk_476 != 0) {
        v9 = 20.0f;
    } else {
        v10 = arg0->unk_C;
        v9 = v10;
        if ((arg0->unk_58C & 4) != 0) {
            if (v0 != 0 && arg0->unk_197 < 30) {
                v9 = arg0->unk_28;
                if (v9 > v10) v9 = v10;
            }
        } else {
            if (v0 != 0 && arg0->unk_197 == 0)
                v9 = arg0->unk_28;
        }
    }
    if (PPC_FABS(v11) < arg0->unk_28) arg1->unk_0 &= ~0x10;
    unk_1 = 1;
    if (v0 == 0 && !(PPC_FABS(arg0->unk_1FC) > (f64)0.7f)) unk_1 = 0;
    if (PPC_FABS(v11) > v9 && unk_1 != 0) {
        arg1->unk_0 |= 4;
        if (v11 < 0.0f) v9 = -v9;
        v11 = v9;
    } else {
        if (PPC_FABS(v11) < 1.1920928955078125e-7) v11 = 0.0f;
        arg1->unk_0 &= ~4;
    }
    v13 = arg0->unk_0;
    if ((v13 & 0x03820000) != 0) v11 = 0.0f;
    if ((v13 & 0x08000000) != 0) {
        v11 *= 0.2f;
    } else if ((v13 & 0x80) != 0) {
        v17 = 0.01f * ((f32)arg0->unk_4E0 - 4.0f);
        v18 = v17 < 0.0f ? 0.0f : (v17 > 0.05f ? 0.05f : v17);
        v11 *= v18;
    }
    if (0.0f != v11) {
        v19 = arg0->unk_10;
        v31 = v11 * arg0->mass;
        if (v19 < 0.1f && arg0->unk_476 == 0) {
            v21 = arg1->unk_0;
            if ((v21 & 2) == 0 && (v13 & 0x40) == 0) {
                v22 = 0.2f;
                v23 = 1.0f;
                v24 = v23 - (f32)arg0->unk_216 / 20.0f;
                v25 = v7;
                if (v7 < v22) v25 = v22;
                else {
                    v26 = 0.8f;
                    if (v7 > v26) v25 = v26;
                }
                v27 = ((v25 - 0.2f) / 0.6f) * (v19 - 0.1f);
                if ((v21 & 4) != 0) v27 = 0.0f;
                else {
                    v28 = (f64)0.3f;
                    v27 *= v28 + (f64)0.7f * PPC_FABS(arg0->unk_1FC);
                }
                v31 *= 0.1f + (v27 * v24);
            } else v31 *= 0.1f;
        } else v31 *= v19;
        v29 = arg0->unk_218;
        if (v29 >> 31) v31 *= 0.003f;
        else if ((v29 >> 29) & 1) v31 *= 2.0f;
        psvec_scale(&loc_14, v31, &loc_14);
        lbl_8006E1C0(&loc_14, &loc_20);
        psvec_add(&loc_20, &arg1->unk_4C, &arg1->unk_4C);
        if ((arg1->unk_0 & 4) != 0) v31 *= 0.6f;
        arg0->unk_580 += v31;
    }
    lbl_8006DB30();
    loc_8 = arg1->unk_4C;
    psvec_add(&loc_8, &arg0->vel, &arg0->vel);
    if (arg0->unk_216 < 6)
        fn_1_29044((void *)arg0, (void *)&arg1->unk_8, (void *)&arg1->unk_4C);
    v35 = &loc_8;
    fn_8006E2B0(v35, (Vec3 *)v35);
    if (v0 != 0 && (arg0->unk_0& 0x02000000) == 0) arg2 *= arg0->unk_24;
    v37 = arg0->unk_A0.y;
    arg0->unk_A0.y = v37 - (0.125f * arg2);
    return v37;
}
/* fzgx:end fn_1_278B8 */

/* fzgx:begin fn_1_27DE4 */
void fn_1_27DE4(CarBody *obj)
{
    Vec3 delta;
    if (!(obj->unk_0 & 0x8000)) {
        psvec_sub(&obj->pos, &obj->unk_88, &delta);
        psvec_add(&obj->unk_1D4, &delta, &obj->unk_1D4);
    }
}
#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_27DE4 */

/* fzgx:begin fn_1_27E34 */
s32 fn_1_27E34(CarBody *arg0)
{
    TrackQuery ctx;
    Vec3 tmp;
    Vec3 out;
    Vec3 cur;
    f32 dist;
    ColiState *mgr;
    u32 mode;
    CarBody *obj = arg0;
    s32 ret;
    s32 a;
    s32 b;

    mode = 0x04060005;
    a = fn_1_8C704(obj->index);
    b = fn_1_8C6D4(obj->index);
    if (a < 0 || a == b) {
        mode |= 0x200000;
    }
    obj->unk_4FC = 0;
    mgr = fn_1_14F04();
    lbl_8006E1D8(&tmp, 0.0f, -2000.0f, 0.0f);
    psvec_set(&cur, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    obj->unk_1D4 = tmp;

    if (fn_1_7B054() == 0x24 || fn_1_7B054() == 0x25) {
        TrackQuery *g = obj->unk_488[0];
        TrackQuery *h;
        TrackQuery *j;
        TrackQuery *k;
        ctx.cur = &ctx.results[0];
        ctx.prev = &ctx.results[1];
        ctx.prev->count = 1;
        ctx.prev->segments[0] = g->prev->segments[0];
        ctx.prev->masks[0] = g->prev->masks[0];
        ctx.prev->ids[0] = g->prev->ids[0];
        ctx.cur->count = 0;
        ctx.cur->masks[0] = g->cur->masks[0];
        h = obj->unk_488[1];
        ctx.prev->masks[0] &= h->prev->masks[0];
        ctx.cur->masks[0] &= h->cur->masks[0];
        j = obj->unk_488[2];
        ctx.prev->masks[0] &= j->prev->masks[0];
        ctx.cur->masks[0] &= j->cur->masks[0];
        k = obj->unk_488[3];
        ctx.prev->masks[0] &= k->prev->masks[0];
        ctx.cur->masks[0] &= k->cur->masks[0];
        fn_1_14F04()->ctx = &ctx;
    }

    if (fn_1_2A500((void *)obj, (void *)&obj->unk_1D4, (void *)&cur, (void *)&out, mode, (void *)&dist)) {
        dist = 20.0f + (dist - 2000.0f);
        if (dist <= 0.0f && !(obj->unk_0 & 0x800)
            && (mgr->hits[3].flags & 0x1C00000) != 0 && (mode & 0x200000) != 0) {
            if (!(mgr->hits[3].flags & 0x800000) || fn_1_7B054() != 15) {
                dist = 1.1920928955078125e-07f;
            }
        }
        obj->unk_4FC = mgr->flags;
    } else {
        dist = 0.0f;
    }

    if (dist <= 0.0f) {
        ret = 0;
        vec_set_xyz(&obj->unk_1BC, 0.0f, 1.0f, 0.0f);
        obj->unk_1D4 = cur;
        obj->unk_1C8 = 0.0f;
        obj->unk_21C = 0;
        obj->unk_61C = 0;
    } else {
        ret = 1;
        obj->unk_1BC = out;
        obj->unk_1C8 = dist;
        obj->unk_1CC = mgr->hits[3].unk_4;
        obj->unk_1D0 = mgr->hits[3].unk_8;
        obj->unk_21C = mgr->probes[mgr->hits[3].unk_0].mask;
        obj->unk_61C = mgr->hits[3].flags;
    }
    return ret;
}
/* fzgx:end fn_1_27E34 */

/* fzgx:begin fn_1_28184 */
/* The TU's shared literal pool, addressed through one base register. */

void fn_1_28184(CarBody *r) {
    Vec3 pos;
    Vec3 proj;
    Vec3 delta;
    Vec3 b;
    Vec3 a;
    Vec3 d;
    f32 len;
    f32 t;
    f32 sign;
    f32 dist;
    f32 s;
    f32 speed;
    f32 ratio;
    f32 scale;

    pos = r->pos;
    lbl_8006DAEC();
    if (((int)fn_1_163BC((void *)&pos, (void *)&r->unk_88, 0x4000, fn_1_8C66C(r->index))) != 0) {
        psvec_sub(&r->pos, &r->unk_88, &a);
        psvec_sub(&pos, &r->unk_88, &d);
        len = coli_vec_len(&a);
        t = mathutil_vec_dot_prod(&a, &d) / (len * len);
        psvec_scale(&a, t, &proj);
        psvec_add(&proj, &r->unk_88, &proj);
        if (r->unk_17C > (600.0f)) {
            sign = (1.0f);
        } else {
            sign = (-1.0f);
        }
        psvec_sub(&proj, &pos, &d);
        dist = coli_vec_len(&d);
        psvec_scale(&r->unk_1BC, (dist * lbl_8006D6FC(&r->unk_1BC, &d)), &b);
        psvec_add(&b, &pos, &b);
        psvec_sub(&proj, &b, &d);
        scale = coli_vec_len(&d);
        dist = scale / (4.0f);
        s = sign * lbl_8006D0B4(1.0f - dist * dist);
        dist = s * s;
        scale = lbl_8006D0B4((1.0f) - dist);
        if (scale > (1.1920929e-07f)) {
            lbl_8006D5F0(&d, &d, scale);
        } else {
            d.x = (0.0f);
            d.y = (0.0f);
            d.z = (0.0f);
        }
        if (s > (1.1920929e-07f)) {
            lbl_8006D5F0(&a, &a, s);
        } else {
            a.x = (0.0f);
            a.y = (0.0f);
            a.z = (0.0f);
        }
        psvec_add(&d, &a, &a);
        lbl_8006D5F0(&a, &a, (4.0f));
        psvec_add(&a, &b, &r->pos);
        psvec_sub(&r->pos, &pos, &delta);
        lbl_8006DBAC((void *)r->unk_EC);
        fn_8006E2B0((void *)&delta, &delta);
        ratio = coli_vec_len(&delta) / 20.0f;
        fn_1_A33F0(r->index, ratio < (0.00999999978f) ? (0.00999999978f)
                          : (ratio > (0.600000024f) ? (0.600000024f) : ratio));
        lbl_8006D5F0(&delta, &delta, (5.5555555555555554) * r->mass);
        r->unk_C4 = r->unk_C4 + 6.0f * delta.x;
        r->unk_C8 = r->unk_C8 + 2.0f * delta.z;
        lbl_8006E1C0((void *)&delta, (void *)&delta);
        psvec_add(&delta, &r->vel, &r->vel);
        speed = (20.0f);
        r->unk_218 |= 0x40000000;
        if (r->unk_214 == 0 && r->unk_593 == 0) {
            speed *= r->unk_30;
            if (!(r->unk_0 & 0x200) && speed > (20.0f)) {
                speed = (20.0f);
            }
            scale = (1.00999999f) * r->unk_5DA;
            if (speed > scale) {
                speed = scale;
            }
            r->unk_4AC = speed;
            scale = r->unk_184 - r->unk_4AC;
            r->unk_184 = scale;
            if (scale < (0.0f)) {
                if (!(r->unk_0 & 0x10080)) {
                    r->unk_593 = 60;
                }
                r->unk_0 |= 0x80;
                r->unk_184 = (0.0f);
                r->unk_224 = (0.0f);
            }
        }
        fn_1_694A4(r->index, &proj, &delta, ratio / (10.0f));
    }
    lbl_8006DB30();
}
#undef GAME_VEC3_H
/* fzgx:end fn_1_28184 */

/* fzgx:begin fn_1_28660 */
void fn_1_28660(CarBody *self) {
    int result;
    int mask;

    lbl_8006DAEC();

    mask = 0x88;
    if ((self->unk_58C & 0x2) == 0) {
        mask |= 0x10;
    }
    if ((self->unk_4FC & 0x00100000) == 0) {
        mask |= 0x2;
    }
    if ((self->unk_4FC & 0x00080000) == 0) {
        mask |= 0x20;
    }
    if ((self->unk_4FC & 0x00040000) == 0) {
        mask |= 0x40;
    }
    if ((self->unk_4FC & 0x00020000) == 0) {
        mask |= 0x80;
    }

    if ((self->unk_0 & 0x2) != 0) {
        result = 0;
    } else {
        result = ((int)fn_1_163BC((void *)((char *)self + 0x7c), (void *)((char *)self + 0x88),
            mask, fn_1_8C66C(self->index)));
    }

    if ((result & 0x8) != 0) {
        self->unk_0 |= 0x00600000;
        self->unk_218 |= 0x10000000;
    }
    if ((self->unk_4FC & 0x00100000) != 0 ||
        (result & 0x2) != 0) {
        if ((self->unk_0 & 0x80) == 0) {
            self->unk_58C |= 1;
            self->unk_218 |= 0x08000000;
        }
    }
    if ((self->unk_0 & 0x20) == 0) {
        if ((self->unk_4FC & 0x00040000) != 0 ||
            (result & 0x40) != 0) {
            self->unk_218 |= 0x20000000;
        }
    }
    if ((self->unk_4FC & 0x00080000) != 0 ||
        (result & 0x20) != 0) {
        self->unk_218 |= 0x80000000u;
    }
    if ((result & 0x10) != 0) {
        self->unk_218 |= 0x04000000;
    }
    if ((self->unk_4FC & 0x00020000) != 0 ||
        (result & 0x80) != 0) {
        self->unk_218 |= 0x02000000;
    }

    lbl_8006DB30();
}
/* fzgx:end fn_1_28660 */

/* fzgx:begin fn_1_287E8 */
void fn_1_287E8(CarBody *self) {

    if (self->unk_17C < (300.0f)) {
        if (!self->unk_190) {
            self->unk_0 &= ~8;
        }
        self->unk_0 &= ~0x20000;
    }

    if (self->unk_480 != 0) {
        self->unk_0 &= ~8;
    }

    if ((self->unk_0 & 8) != 0) {
        if (self->unk_190 == 0) {
            self->unk_190 = 0x40000;
            self->unk_194 = 0x1000;
            if (self->unk_1FC > (0.0f)) {
                self->unk_196 = 0;
            } else {
                self->unk_196 = 1;
            }
        } else {
            if (self->unk_190 > self->unk_194) {
                self->unk_190 -= self->unk_194;
                if (self->unk_190 < 0x20000) {
                    self->unk_194 = self->unk_194 - 0x41;
                    if (self->unk_194 < 0x50) {
                        self->unk_194 = 0x50;
                    }
                }
            } else {
                self->unk_190 = 0;
                self->unk_194 = 0;
                self->unk_0 &= ~8;
            }
        }
        self->unk_0 &= ~0x20000;
    } else {
        self->unk_190 = 0;
    }

    if (self->unk_0 & 0x20000) {
        u8 counter;

        counter = self->unk_480;
        if (counter == 0) {
            self->unk_480 = 6;
        } else if (counter == 1) {
            self->unk_0 &= ~0x20000;
        } else {
            self->unk_480 = counter - 1;
        }

        if ((self->unk_0 & 0x02800000) != 0 ||
            self->unk_200 < (0.5f)) {
            self->unk_0 &= ~0x20000;
            self->unk_480 = 1;
        }
    } else {
        self->unk_480 = 0;
    }

    if (self->unk_4C4 != 0) {
        self->unk_4C4 -= 1;
    }

    if ((self->unk_0 & 0x20008) != 0) {
        return;
    }
    self->unk_212 = 0;
}

/* fzgx:end fn_1_287E8 */

/* fzgx:begin fn_1_289B4 */
void fn_1_289B4(CarBody *p, u32 *out, void *arg2) {
    s32 i;
    s32 pending;
    u8 *base;
    CarCorner *part;
    u8 *base2;
    u8 *q;
    s32 allGrounded;
    s32 j;
    f32 len;
    f32 ang;
    f32 a;
    f32 b;
    u16 limit;
    u32 flags;
    u8 v;

    if (p->unk_0 & 0x8000) {
        p->unk_1FC = 0.0f;
        p->unk_1F4 = 0.0f;
        p->unk_204 = 0.0f;
        p->unk_1F8 = 0.0f;
        p->unk_0 &= ~0x00020048;
    }
    pending = (p->unk_218 >> 28) & 1;
    p->unk_0 &= ~0x405C0016;
    p->unk_58C &= ~0x300;
    p->unk_218 = 0;
    if (!(p->unk_0 & 0x10000000)) {
        fn_1_28660( (CarBody *)p);
    }
    if (pending) {
        p->unk_0 &= ~0x400000;
    }

    lbl_8006DBAC(p->unk_11C);
    mathutil_mtxA_set_translate(&p->unk_88);
    lbl_8006DD14(p->unk_EC, p->unk_11C);
    p->unk_4C8 = p->pos;
    p->unk_88 = p->unk_4C8;

    base = (u8 *)p;
    for (i = 0; i < 4; i++) {
        part = (CarCorner *)(base + 0x244);
        fn_1_2A638( p, (Fn_1_2A638 *)part);
        if (part->unk_0 & 4) {
            p->unk_244[0].unk_0 |= 4;
            p->unk_244[1].unk_0 |= 4;
            p->unk_244[2].unk_0 |= 4;
            p->unk_244[3].unk_0 |= 4;
        }
        base += 0x5c;
    }

    lbl_8006DBAC(p->unk_EC);
    mathutil_mtxA_set_translate(&p->pos);

    if (p->unk_0 & 0x400) {
        *out = ((u32)fn_1_2AF0C((void *)p, (void *)arg2));
    } else {
        *out = 0;
    }

    base2 = (u8 *)p;
    q = (u8 *)p;
    allGrounded = 1;
    for (j = 0; j < 4; j++) {
        if (!(((CarCorner *)(base2 + 0x244))->unk_0 & 2)) {
            allGrounded = 0;
        }
        fn_1_2A678( (CarBody *)p, (Fn_1_2A678_Dest *)(q + 0x3B4));
        base2 += 0x5c;
        q += 0x30;
    }

    if (allGrounded) {
        p->unk_0 |= 2;
        p->unk_483 += (p->unk_483 < 180);
        if (p->unk_483 > 10) {
            p->unk_0 |= 4;
        }
    } else {
        if (p->unk_483 != 0) {
            p->unk_0 |= 0x10;
        }
        p->unk_483 = 0;
        p->unk_0 &= ~4;
        p->unk_58C &= ~2;
    }

    p->unk_580 = 0.0f;
    p->unk_C4 *= 0.8f;
    p->unk_C8 *= 0.9f;

    if (p->unk_0 & 0x400) {
        p->unk_481 += (p->unk_481 != 255);
    }

    if ((p->unk_0 & 0x10000) || ((p->unk_218 >> 27) & 1)) {
        p->unk_184 += 1.1111111640930176f;
        limit = p->unk_5DA;
        if (p->unk_184 > limit) {
            p->unk_184 = limit;
        }
    }

    len = coli_vec_len(&p->vel);
    p->unk_17C = 216.0 * (len / p->mass);

    flags = p->unk_0;
    if ((flags & 0x8000000) && !(flags & 2)) {
        if (p->unk_17C < 10.0f) {
            p->vel.x = 0.0f;
            p->vel.y = 0.0f;
            p->vel.z = 0.0f;
        } else {
            psvec_scale(&p->vel.x, 0.8999999761581421f, &p->vel.x);
        }
    }

    fn_1_287E8( (void *)((CarBody *)p));

    if (p->unk_4C5 != 0) {
        p->unk_4C5--;
    } else if (p->unk_0 & 0x2000000) {
        p->unk_4C5 = 6;
    }
    if (p->unk_593 != 0) {
        p->unk_593--;
    }

    fn_8006E2B0(&p->vel, (void *)&p->unk_B8);
    lbl_8006DAEC();
    a = p->unk_1FC * p->unk_20;
    b = p->unk_1F8 * p->unk_1C;
    ang = -(a + b);
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (ang < -45.0f ? -45.0f : ang > 45.0f ? 45.0f : ang)));
    fn_8006E2B0(&p->vel, (void *)&p->unk_CC);
    p->unk_D0 = 0.0f;
    lbl_8006DB30();

    p->unk_1E0 = p->pos;
    p->unk_47C++;

    v = p->unk_4C3;
    if (v != 0) {
        if ((v & 0xF) - 1 != 0) {
            p->unk_4C3 = (v & 0xF0) | ((v & 0xF) - 1);
        } else {
            p->unk_4C3 = 0;
        }
    }

    vec_set_xyz(&p->unk_4B4, 10000.0f, 0.0f, 0.0f);
    if (p->unk_4C0 != 0) {
        p->unk_4C0--;
    }
    v = p->unk_592;
    if (v != 0) {
        if (v < 120) {
            p->unk_592 = v + 1;
        } else {
            p->unk_592 = 0;
        }
    }
}

#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_289B4 */

/* fzgx:begin fn_1_28F08 */
void fn_1_28F08(ScaleInfo *scale, Vec3 *src, f32 bias)
{
    Vec3 v;
    Mtx mtx;
    f32 len;

    v.x = src->x;
    v.y = src->y + bias;
    v.z = src->z;

    if (v.x > 3.0f) {
        v.x -= 3.0f;
    } else if (v.x < -3.0f) {
        v.x += 3.0f;
    } else {
        v.x = 0.0f;
    }

    if (v.z > 3.0f) {
        v.z -= 3.0f;
    } else if (v.z < -3.0f) {
        v.z += 3.0f;
    } else {
        v.z = 0.0f;
    }

    v.x /= scale->inv_x;
    v.y /= scale->inv_y;
    v.z /= scale->inv_z;
    len = coli_vec_len(&v);

    fn_8006E7E4(&v, &v, (10430.378f * len));
    lbl_8006DAEC();
    mathutil_mtxA_from_quat(&v);
    lbl_8006DB74((void *)&mtx);
    lbl_8006DB30();
    lbl_8006DFC4((void *)&mtx);
}
/* fzgx:end fn_1_28F08 */

/* fzgx:begin fn_1_29044 */


void fn_1_29044(CarBody *self, Vec3 *vec, void *arg2)
{
    Vec3 result;
    Vec3 cross;
    Vec3 input;

    input.x = vec->x;
    input.y = vec->y;
    input.z = vec->z;
    fn_8006E2B0(arg2, &result);
    mathutil_vec_cross_prod(&input, &result, &cross);
    psvec_add(&self->unk_A0, &cross, &self->unk_A0);
}
#undef GAME_VEC3_H
/* fzgx:end fn_1_29044 */

/* fzgx:begin fn_1_290E8 */
/* the machine-state fields this function touches */

/* Both branches of fn_1_290E8 are inline helpers: their locals get the retail stack homes (ground helper's
 * after the no-ground helper's, the nested fallback's last). In the no-ground branch the axis pointer, set
 * inside the cross call, gives retail's order: &axis2 (addi r4) before &q2, and the cross product's inputs
 * loaded around the 182.04 multiply */

static void stcoli_fallback_axis(CarBody *p, Vec3 *axis)
{
    Vec3 col;
    Vec3 up;

    lbl_8006E1F0((void *)&up, 0.0f, 1.0f, 0.0f);
    if (!(lbl_8006D6FC((void *)&up, (void *)&p->unk_1BC) > 0.0f)) {
        f32 (*cam)[4] = (f32 (*)[4])lbl_801A6D00->mtxA[0];
        col.x = cam[0][0];
        col.y = cam[1][0];
        col.z = cam[2][0];
        axis->x = cam[0][2];
        axis->y = cam[1][2];
        axis->z = cam[2][2];
        if (lbl_8006D6FC((void *)&p->unk_1BC, (void *)&col) > 0.0) {
            axis->x = -axis->x;
            axis->y = -axis->y;
            axis->z = -axis->z;
        }
    }
}

static void stcoli_align_to_ground(CarBody *p)
{
    f32 tilt;
    f32 rate;
    f32 len;
    f32 sc[2];
    Vec3 axis;
    Vec3 dir;
    f32 q[4];
    f32 m[12];

    lbl_8006D1B8(182.04444885253906f * p->unk_180, sc);
    lbl_8006E1F0((void *)&dir, 0.0f, sc[1], sc[0]);
    tilt = lbl_8006D6FC((void *)&dir, (void *)&p->unk_1BC);
    if (tilt < 0.9919999837875366f) {
        tilt += 0.00800000037997961f;
        if (p->unk_21C & 0x1800000) {
            rate = 50.0f;
        } else {
            rate = 15.0f;
        }
        mathutil_vec_cross_prod(&dir, &p->unk_1BC, &axis);
        len = coli_vec_len(&axis);
        if (len < 0.1f || tilt < 0.00800000037997961f) {
            stcoli_fallback_axis(p, &axis);
        }
        if (tilt < 0.0) {
            tilt = 0.0f;
        } else {
            tilt *= tilt;
        }
        fn_8006E7E4(q, (void *)&axis, 182.04444885253906f * (rate * (1.0f - tilt)));
        lbl_8006DB74(m);
        mathutil_mtxA_from_quat(q);
        lbl_8006DFC4(m);
    }
}

static inline void stcoli_align_to_up(CarBody *p)
{
    Vec3 up2;
    Vec3 axis2;
    f32 q2[4];
    f32 m2[12];
    f32 dot;
    Vec3 *axis_p;

    lbl_8006E1F0((void *)&up2, 0.0f, 1.0f, 0.0f);
    dot = lbl_8006D6FC((void *)&up2, (void *)&p->unk_1BC);
    if (dot < 0.7f) {
        if (dot < 0.0) {
            dot = 0.0f;
        } else {
            dot = dot / 0.7f;
        }
        dot = 1.0f - dot;
        mathutil_vec_cross_prod(&up2, &p->unk_1BC, axis_p = &axis2);
        fn_8006E7E4(q2, (void *)axis_p, 182.04444885253906f * (40.0f * dot));
        lbl_8006DB74(m2);
        mathutil_mtxA_from_quat(q2);
        lbl_8006DFC4(m2);
    }
}

void fn_1_290E8(CarBody *p)
{
    f32 mass;
    f32 k;
    Vec3 push;

    mass = p->mass;
    k = 1.5f + mass / 4000.0f;
    if (k < 1.8f) {
        k = 3.6 - k;
    } else if (k > 2.0f) {
        k = 2.0f;
    }
    if (p->unk_0 & 2) {
        if (p->unk_1C8 > 0.0f) {
            if (p->unk_0 & 0x200) {
                k *= 1.8f;
            } else {
                k *= 1.3f;
            }
        } else {
            k *= 0.6f;
        }
    } else {
        k *= 1.3f;
    }
    psvec_scale(&p->unk_1BC, 10.0f * -(0.009000000543892384f * mass) * k, &push);
    psvec_add(&p->vel, &push, &p->vel);

    if (p->unk_0 & 2) {
        stcoli_align_to_ground(p);
        lbl_8006DB74(p->unk_EC);
    } else {
        stcoli_align_to_up(p);
        lbl_8006DB74(p->unk_EC);
    }
}
/* fzgx:end fn_1_290E8 */

/* fzgx:begin fn_1_294D0 */

/* Shared literal pool primer: retail's TU pool (lbl_1_rodata_840) in address order. */

/* Fields of the machine body this drag step touches. */

void fn_1_294D0(CarBody *p) {
    f32 scale1;
    f32 scale2;
    f32 clamp;
    f32 speed;
    f32 down;
    f32 along;
    f32 t;
    Vec3 push;
    Vec3 drag;
    Vec3 dir;

    speed = coli_vec_len(&p->vel) / p->mass;
    if (216.0 * speed < 2.0) {
        p->vel.x = 0.0f;
        p->vel.y = 0.0f;
        p->vel.z = 0.0f;
        p->unk_478 = 0.0f;
        return;
    }
    if (216.0 * speed > 9990.0) {
        lbl_8006D5F0((void *)&p->vel, (void *)&p->vel, 46.25f);
        return;
    }

    along = lbl_8006D6FC(&p->unk_1BC, &p->vel);
    lbl_8006E1F0(&dir, 0.0f, 0.0f, -1.0f);
    down = lbl_8006D6FC(&p->unk_1BC, &dir);
    scale1 = p->mass * (along * speed);
    speed = speed * (8.0f * speed);
    psvec_scale(&p->unk_1BC, scale1, &drag);
    psvec_sub(&p->vel, &drag, &push);

    if (p->unk_0 & 2) {
        if (down < 0.0f) {
            down = 1.0f + down;
            if (down < 0.0f) {
                down = 0.0f;
            }
            speed *= down;
        } else {
            down += 1.0f;
        }
    }
    lbl_8006D5F0((void *)&push, (void *)&push, speed);
    p->unk_478 = speed;

    if (p->mass < 1100.0f) {
        t = p->mass / 1100.0f;
        along *= t * t;
    }

    if (!(p->unk_0 & 0x20) && (p->unk_0 & 2)) {
        if (along < 0.0f && down > 0.8f) {
            along *= 0.6f + (4.0f * (down - 0.8f));
        } else {
            along *= 0.6f;
        }
    } else if (p->unk_0 & 0x20) {
        along *= 0.5f;
    } else {
        along *= 0.6f;
    }

    scale2 = speed * along;
    psvec_scale(&p->unk_1BC, scale2, &drag);
    psvec_add(&drag, &push, &push);

    if (p->unk_4E0 != 0) {
        t = 0.01f * (p->unk_4E0 - 4.0f);
        if (t < 0.0f) {
            clamp = 0.0f;
        } else if (t > 1.0f) {
            clamp = 1.0f;
        } else {
            clamp = t;
        }
        psvec_scale(&push, clamp, &push);
    }
    psvec_sub(&p->vel, &push, &p->vel);
}
/* fzgx:end fn_1_294D0 */

/* fzgx:begin fn_1_29800 */
void fn_1_29800(CarBody *p) {
    s32 v0 = 0;
    f32 f4;
    f32 t;
    if (p->unk_481 > 60 && (p->unk_0 & 2) != 0) {
        v0 = 1;
    }
    if (v0 != 0) {
        f4 = 2.0 * PPC_FABS(p->unk_1FC);
        if ((p->unk_58C & 2) != 0) {
            f4 = 0.0f;
        }
        if (f4 < 0.1f) {
            f32 q = 4.0f * p->unk_1F4;
            f4 = f4 + q;
        } else {
            f32 two = 2.0f;
            f32 m = two * p->unk_1F4;
            f64 pr = m * PPC_FABS(two - f4);
            f4 = f4 + pr;
            if ((p->unk_0 & 0x20) != 0 && (p->unk_0 & 0x200000) == 0) {
                f4 = f4 * two;
            }
        }
        if (p->unk_483 > 60) {
            t = (p->unk_483 - 60) / 120.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            f4 = f4 * (1.0f + (t = 0.3f * t));
            f4 = f4 + t;
        }
        if ((p->unk_21C & 0x1800000) != 0) {
            f32 k = 0.3f;
            f4 = f4 * k;
        }
        p->unk_180 = p->unk_180 + f4;
        {
            f32 v = p->unk_180;
            if (v < -50.0f) {
                p->unk_180 = -50.0f;
            } else if (v > 60.0f) {
                p->unk_180 = 60.0f;
            }
        }
    } else {
        p->unk_180 = 0.0f;
    }
}
#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_29800 */

/* fzgx:begin fn_1_29968 */
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
void fn_1_29968(CarBody *self)
{
    f32 v;

    lbl_8006DAEC();
    v = self->unk_244[2].unk_8.z / -self->unk_244[0].unk_8.z;
    v = CLAMP(v - 1.0f, -0.2f, 0.2f);
    mathutil_mtxA_rotate_x((182.04444885253906f * (30.0f * v)));
    lbl_8006DB74((void *)&self->unk_5E0);
    lbl_8006DB30();
}
#undef CLAMP
/* fzgx:end fn_1_29968 */

/* fzgx:begin fn_1_29A0C */
#define GAME_VEC3_H

#define LC ((f32 *)LC_BASE)

void fn_1_29A0C(CarBody *m)
{
    Mtx34 mtx;
    Vec3 pos;
    Quat_29A0C q;
    Vec3 jitter;
    f32 a;
    f32 t;
    f32 sway;
    f32 bounce;
    f32 speed;
    f32 scale;
    f32 pitch;
    f32 grip;
    f32 amp;
    s32 angle;
    u32 hash;
    s16 index;

    if (m->unk_224 > 2.0f) {
        sway = 0.0f;
    } else {
        sway = (2.0f - m->unk_224) / 2.0f;
    }
    if (m->unk_481 < 90) {
        sway *= m->unk_481 / 90.0f;
    }
    m->unk_5D4 = m->unk_5D4 + (0.05f * (sway - m->unk_5D4));
    a = m->unk_5D4;
    t = (s16)(182.04444885253906f * (0.5f * (a * lbl_8006D188((lbl_801A66A0 * 0x109)))));
    bounce = 0.006f * (a * lbl_8006D188((lbl_801A66A0 * 0x1A3)));
    if (m->unk_481 < 90 && m->unk_6 > 40) {
        bounce = bounce + (0.5f * (1.0f - m->unk_481 / 90.0f));
    }
    lbl_8006E1F0((void *)&pos, 0.0f, bounce - (0.2f * a), 0.0f);
    psvec_add(&pos, &m->pos, &pos);
    lbl_8006DA50();
    LC[3] = 0.0f;
    LC[7] = 0.0f;
    LC[11] = 0.0f;
    lbl_8006DB74(&m->unk_EC);
    fn_1_29968(m);
    mathutil_mtxA_rotate_z((10430.3779296875f * (m->unk_4E4.z / m->unk_B4)));
    mathutil_mtxA_rotate_y((10430.3779296875f * (m->unk_4E4.y / m->unk_B0)));
    mathutil_mtxA_rotate_x((10430.3779296875f * (m->unk_4E4.x / m->unk_AC)));
    lbl_8006DAEC();
    if (m->unk_58C & 0x20) {
        lbl_8006DBAC(&m->mtx);
    } else {
        lbl_8006DAEC();
        lbl_8006D758();
        if (m->unk_0 & 0x400) {
            m->unk_4D8 = m->unk_4D8 + (0.05f * (m->unk_4D4 - m->unk_4D8));
            mathutil_mtxA_rotate_y((182.04444885253906f * m->unk_4D8));
        }
        speed = coli_vec_len(&m->vel) / m->mass / 4.62962962962963;
        scale = m->unk_1C / 15.0f;
        m->unk_4B0 = 182.04444885253906f * (scale * (-5.0f * m->unk_1F0 * speed));
        angle = (s16)(10430.3779296875f * (speed * (4.5f * (m->unk_A0.y / m->unk_B0))));
        angle += m->unk_4B0;
        grip = 1.0f - PPC_ABS(angle) / 3640.0f;
        if (grip < 0.0f) {
            grip = 0.0f;
        }
        pitch = grip * (0.7f * (m->unk_C8 / m->unk_AC));
        a = 2.5f * (m->unk_C4 / m->unk_B4);
        if (pitch > 0.3f) {
            pitch = 0.3f;
        } else if (pitch < -0.3f) {
            pitch = -0.3f;
        }
        if (a > 0.5f) {
            a = 0.5f;
        } else if (a < -0.5f) {
            a = -0.5f;
        }
        mathutil_mtxA_rotate_x((10430.3779296875f * pitch));
        angle += (s16)(10430.3779296875f * -a);
        if (angle > 0x238E) {
            angle = 0x238E;
        } else if (angle < -0x238E) {
            angle = -0x238E;
        }
        mathutil_mtxA_rotate_z((angle + t));
        fn_8006E5FC(&q);
        fn_8006EB4C((Quat_29A0C *)m->unk_5C4, (Quat_29A0C *)m->unk_5C4, &q, 0.2f);
        mathutil_mtxA_from_quat(m->unk_5C4);
        lbl_8006DB74(&mtx);
        lbl_8006DB30();
        lbl_8006DFC4(&mtx);
        if (m->unk_190 != 0) {
            if (m->unk_196 != 0) {
                mathutil_mtxA_rotate_y((s16)-m->unk_190);
            } else {
                mathutil_mtxA_rotate_y((s16)m->unk_190);
            }
        }
    }
    /* the locked-cache matrix (LC_BASE) gets the position as its translation */
    mathutil_mtxA_set_translate(&pos);
    amp = 5.999999848427251e-05f * m->unk_478;
    hash = FLOAT_BITS(m->vel.z) ^ (FLOAT_BITS(m->vel.x) ^ FLOAT_BITS(m->vel.y));
    t = amp * ((u16)(hash ^ FLOAT_BITS(m->unk_A0.x)) / 65536.0f);
    mathutil_mtxA_rotate_z((10430.3779296875f * (amp * ((u16)(hash ^ FLOAT_BITS(m->unk_A0.y)) / 65536.0f))));
    mathutil_mtxA_rotate_x((10430.3779296875f * t));
    if (m->unk_0 & 0x20) {
        f32 w = m->unk_C8;
        if (w < 0.0f) {
            w = 0.0f;
        }
        m->unk_18C = m->unk_18C + (0.2f * ((4.5f * (w / m->unk_AC)) - m->unk_18C));
        if (m->unk_18C > 0.3f) {
            m->unk_18C = 0.3f;
        }
    } else {
        m->unk_18C = m->unk_18C - (0.05f * m->unk_18C);
    }
    /* and is raised along its y column by M+0x18C */
    mathutil_mtxA_translate_y(m->unk_18C);
    if ((m->unk_218 >> 29) & 1) {
        t = 0.1f + m->unk_17C / 900.0f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        jitter.x = (u16)(hash ^ FLOAT_BITS(m->unk_A0.y)) / 65536.0f - 0.5f;
        jitter.y = 0.0f;
        jitter.z = (u16)(hash ^ FLOAT_BITS(m->unk_A0.z)) / 65536.0f - 0.5f;
        lbl_8006E1C0((void *)&jitter, (void *)&jitter);
        psvec_scale(&jitter, 0.15f * t, &jitter);
        lbl_8006E0A4(&jitter);
    }
    if (((Car *)fn_1_868C0(m->index))->unk_390 & 0x100000) {
        index = m->unk_6;
        lbl_8006E14C(index >= 2 ? 1.0f : lbl_1_rodata_3508[index * 2]);
    }
    lbl_8006DB74(&m->mtx);
    lbl_8006DB30();
}

#undef GAME_VEC3_H
#undef LC
/* fzgx:end fn_1_29A0C */

/* fzgx:begin fn_1_2A214 */
void fn_1_2A214(CarBody *obj)
{
    float limit;

    if (obj->unk_0 & 2) {
        float k0 = (0.899999976f);
        float k1 = (0.99000001f);
        obj->unk_A0.x = obj->unk_A0.x * k0;
        obj->unk_A0.z = obj->unk_A0.z * k1;
        limit = obj->unk_B0;
    } else if (obj->unk_0 & 0x10) {
        limit = (0.200000003f) * obj->unk_B0;
    } else {
        limit = (0.0500000007f) * obj->unk_B0;
    }
    if (PPC_FABS(obj->unk_A0.y) > limit) {
        if (obj->unk_A0.y < (0.0f)) {
            obj->unk_A0.y = -limit;
        } else {
            obj->unk_A0.y = limit;
        }
    }
}
/* fzgx:end fn_1_2A214 */

/* fzgx:begin fn_1_2A2A4 */
void fn_1_2A2A4(CarBody *self) {
    u8 local_14[12];
    u8 local_8[12];
    f32 value_1;
    f32 value_2;

    value_1 = 0.0f;
    value_2 = 1.0f;
    lbl_8006E1F0(local_8, value_1, value_2, value_1);
    lbl_8006DAEC();
    fn_8006E978( (void *)((f32 *)(local_14)), (void *)((Vec3 *)(local_8)), &self->unk_1BC);
    mathutil_mtxA_from_quat(local_14);
    lbl_8006DFC4(self->unk_EC);
    lbl_8006DB74(self->unk_EC);
    lbl_8006DB30();
}
/* fzgx:end fn_1_2A2A4 */

/* fzgx:begin fn_1_2A318 */
void fn_1_2A318(CarBody *self) {
    u16 value;
    f32 progress;

    self->unk_482++;
    self->unk_212++;
    self->unk_210 += self->unk_212 * (self->unk_18A ? 15 : 10);
    if (self->unk_592 == 0) {
        self->unk_592 = 1;
    }
    value = self->unk_5DA;
    progress = self->unk_184;
    if (progress < value) {
        progress += 6.6666665f;
        self->unk_184 = progress;
        if (progress > value) {
            self->unk_184 = self->unk_5DA;
        }
    }
}
/* fzgx:end fn_1_2A318 */

/* fzgx:begin fn_1_2A3E4 */
void fn_1_2A3E4(CarBody *self) {
    if (self->unk_18A != 0) {
        if (self->unk_0 & 0x00200000) {
            self->unk_210 += 0x14;
        } else {
            self->unk_210 += 0xA;
        }
    }
}
/* fzgx:end fn_1_2A3E4 */

/* fzgx:begin fn_1_2A41C */
f32 fn_1_2A41C(CarBody *self, int arg) {
    f32 result;
    u32 flags;
    f32 delta;
    f32 half;
    f32 scaled;
    f32 t;

    flags = self->unk_0;
    result = 1.0f;
    if ((flags & 0x20008) != 0) {
        if ((flags & 0x200) != 0) {
            if ((flags & 8) != 0) {
                result *= 3.5f;
            } else {
                result *= 4.0f;
            }
        } else {
            delta = self->unk_194;
            delta *= 0.000244140625f;
            half = 0.5f;
            scaled = half * delta;
            t = half + scaled;
            if (arg != 0) {
                if ((flags & 8) != 0) {
                    result *= 5.0f * t;
                } else {
                    result *= 6.0f;
                }
            } else {
                if ((flags & 8) != 0) {
                    result *= 3.0f * t;
                } else {
                    result *= 2.0f;
                }
            }
        }
    } else {
        if ((flags & 0x200) != 0) {
            result *= 0.8f;
        }
    }
    return result;
}
/* fzgx:end fn_1_2A41C */

/* fzgx:begin fn_1_2A500 */
/* result block passed to the helper; the helper fills scale and vec */

s32 fn_1_2A500(void *self, Vec3 *out, Vec3 *pos, void *a, u32 b, f32 *outF)
{
    CarBody *s = (CarBody *)self;
    CarProgress *mgr = (CarProgress *)fn_1_8627C(s->index);
    Vec3 v;
    f32 scale;
    s32 found_2;
    s32 found;
    f32 f;

    lbl_8006DAEC();

    v = *out;
    found = fn_1_15578(&v, pos, &scale, a, b, mgr->unk_9C, mgr->unk_98, 0,
                       s->unk_498, self);

    if (found != 0) {
        f = (1.0f - scale) * coli_vec_distance(out, pos);

        *out = v;
        found_2 = 1;
    } else {
        f = 0.0f;
        found_2 = 0;
    }

    lbl_8006DB30();
    *outF = f;
    return found_2;
}
/* fzgx:end fn_1_2A500 */

/* fzgx:begin fn_1_2A638 */
void fn_1_2A638(void *arg0, Fn_1_2A638 *self) {
    lbl_8006E1D8((void *)((char *)self + 0x14), self->field08,
        self->field0c + self->field44 - self->field48, self->field10);
}
/* fzgx:end fn_1_2A638 */

/* fzgx:begin fn_1_2A678 */
void fn_1_2A678(CarBody *self, Fn_1_2A678_Dest *dest) {
    dest->values = self->pos;
}
/* fzgx:end fn_1_2A678 */

/* fzgx:begin fn_1_2A694 */
int fn_1_2A694(CarBody *self, void *arg1, TrackQuery *swap, u32 mask, Vec3 *out0, Vec3 *out1) {
 Vec3 local; f32 work[4]; ColiState *result; int status; Car *actor;
 if ((self->unk_0&2)==0) mask&=0xfffff8ff;
 { psvec_set(&local.x, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]); } lbl_8006DAEC();
 status=((int)fn_1_15578((void *)&local,(void *)arg1,(void *)&work[0],(void *)&work[1],mask,self->unk_49C->unk_9C,self->unk_49C->unk_98,swap,self->unk_498,(void *)self)); lbl_8006DB30();
 if(swap!=NULL){TrackResult *t=swap->cur;swap->cur=swap->prev;swap->prev=t;}
 if(status!=0){result=fn_1_14F04(); if(result->hits[4].flags==0x100){self->unk_0|=0x800;status=0;}else{
  *out0=result->hits[4].correction; *out1=local;
  if((result->hits[4].flags&0x600)!=0){actor=(Car *)fn_1_868C0(self->index);if((self->unk_58C&0x10)==0){if((s8)(u8)self->unk_474!=-1)RumbleSetIfEnabled((s8)(u8)self->unk_474,(void *)2,(void *)30);
   self->unk_0|=0x800;self->unk_0|=0x80;self->unk_0|=0x00800000;self->unk_0|=0x40000000;self->unk_58C|=0x10;
   self->unk_184=0.0f;self->unk_224=0.0f;
   self->vel.x=0.0f;self->vel.y=0.0f;self->vel.z=0.0f;self->unk_A0.x=0.0f;self->unk_A0.y=0.0f;self->unk_A0.z=0.0f;self->unk_17C=0.0f;
   self->unk_58C&=~0x80;actor->unk_390&=~0x200000;actor->unk_390|=0x01000000;}} if((result->hits[4].flags&0x100)!=0)self->unk_0|=0x800;}}
 if(status==0){f32 z=0.0f;out0->x=z;out0->y=z;out0->z=z;out1->x=z;out1->y=z;out1->z=z;} return status;
}
/* fzgx:end fn_1_2A694 */

/* fzgx:begin fn_1_2A8D0 */
int fn_1_2A8D0(CarBody *arg0, u8 *arg1, TrackQuery *arg2, u32 arg3, Vec3 *arg4, u32 **arg5, u32 *arg6, u32 arg7) {
    u32 loc_20[3];
    struct fn_1_2A8D0_Copy12 loc_14;
    u32 loc_10;
    TrackResult *v1;
    u32 v3;
    int v2;
    ColiState *t4;
    Car *t5;
    CarProgress *v0;

    lbl_8006E1B0(arg1, arg1 + 24);
    lbl_8006DAEC();
    loc_14 = *(struct fn_1_2A8D0_Copy12 *)(arg1 + 24);
    v0 = arg0->unk_49C;
    v2 = ((int)fn_1_15578((void *)&loc_14, (void *)(arg1 + 12), (void *)&loc_10, (void *)loc_20, (u32)arg3, v0->unk_9C, v0->unk_98, arg2, arg0->unk_498, (void *)arg0));
    lbl_8006DB30();
    if (arg2 != 0) {
        v1 = arg2->cur;
        arg2->cur = arg2->prev;
        arg2->prev = v1;
    }
    arg4[0].x = 0.0f;
    arg4[0].y = 0.0f;
    arg4[0].z = 0.0f;
    arg4[1].x = 0.0f;
    arg4[1].y = 0.0f;
    arg4[1].z = 0.0f;
    arg4[2].x = 0.0f;
    arg4[2].y = 0.0f;
    arg4[2].z = 0.0f;
    arg4[3].x = 0.0f;
    arg4[3].y = 0.0f;
    arg4[3].z = 0.0f;
    arg5[3] = 0;
    arg5[2] = 0;
    arg5[1] = 0;
    arg5[0] = 0;
    if (v2 != 0) {
        t4 = fn_1_14F04();
        if (t4->hits[2].flags != 0) {
            arg4[0] = t4->hits[2].correction;
            arg5[0] = t4->hits[2].link;
            arg6[0] |= arg7;
        }
        if (t4->hits[1].flags != 0) {
            arg4[1] = t4->hits[1].correction;
            arg5[1] = t4->hits[1].link;
            arg6[1] |= arg7;
        }
        v3 = t4->hits[4].flags;
        if (v3 != 0) {
            if (v3 & 0x100) {
                arg0->unk_0 |= 0x800;
                v2 = 0;
            } else if (v3 & 0x600) {
                arg4[2] = t4->hits[4].correction;
                t5 = (Car *)fn_1_868C0(arg0->index);
                if (!(arg0->unk_58C & 0x10)) {
                    if (arg0->unk_474 != -1) {
                        RumbleSetIfEnabled(arg0->unk_474, (void *)(2), (void *)(30));
                    }
                    arg0->unk_0 |= 0x800;
                    arg0->unk_0 |= 0x80;
                    arg0->unk_0 |= 0x800000;
                    arg0->unk_0 |= 0x40000000;
                    arg0->unk_58C |= 0x10;
                    arg0->unk_184 = 0.0f;
                    arg0->unk_224 = 0.0f;
                    arg0->vel.x = 0.0f;
                    arg0->vel.y = 0.0f;
                    arg0->vel.z = 0.0f;
                    arg0->unk_A0.x = 0.0f;
                    arg0->unk_A0.y = 0.0f;
                    arg0->unk_A0.z = 0.0f;
                    arg0->unk_17C = 0.0f;
                    arg0->unk_58C &= ~0x80;
                    t5->unk_390 &= ~0x200000;
                    t5->unk_390 |= 0x1000000;
                }
            } else {
                arg4[2] = t4->hits[4].correction;
            }
            arg6[2] |= arg7;
        }
        if (t4->hits[0].flags != 0) {
            arg4[3] = t4->hits[0].correction;
            arg5[3] = t4->hits[0].link;
            arg6[3] |= arg7;
        }
    }
    return v2;
}
/* fzgx:end fn_1_2A8D0 */

/* fzgx:begin fn_1_2ABD4 */
/* CarBody body fields read by the wheel suspension step. */

void fn_1_2ABD4(CarBody *body, CarCorner *wheel) {
    f32 k;
    f32 limit;
    f32 dist;
    f32 prev;
    f32 len;
    f32 rate;
    f32 dx;
    CarProgress *node;
    int hit;
    u32 flags;
    f32 frac;
    Vec3 end;
    Vec3 start;

    limit = (0.100000001f) + body->unk_481 / (90.0f);
    if (limit > (0.5f)) {
        limit = (0.5f);
    }
    limit *= (2.0f) * wheel->unk_48;

    lbl_8006E1B0(&wheel->unk_8, &end);
    lbl_8006E1D8((void *)&wheel->unk_20, wheel->unk_8.x, wheel->unk_8.y - (2000.0f), wheel->unk_8.z);

    flags = wheel->unk_0;
    if ((flags & 0x20) || (body->unk_1C8 <= (0.0f) && (flags & 2))) {
        wheel->unk_0 |= 8;
        len = (0.0f);
    } else {
        node = ((void *)fn_1_8627C(body->index));
        lbl_8006DAEC();
        start = wheel->unk_20;
        if (((int)fn_1_15578((void *)&start, (void *)&end, (void *)&frac, (void *)&wheel->unk_38, 0x60005, node->unk_9C,
                       node->unk_98, (s32)0, body->unk_498, (void *)body)) != 0) {
            dist = coli_vec_distance(&wheel->unk_20, &end);
            dist = ((1.0f) - frac) * dist;
            hit = 1;
            wheel->unk_20 = start;
        } else {
            dist = (0.0f);
            hit = 0;
        }
        lbl_8006DB30();
        if (hit) {
            wheel->unk_0 &= ~8;
            len = (dist - (2000.0f)) + limit;
        } else {
            wheel->unk_0 |= 8;
            len = (0.0f);
        }
    }

    if (len <= (0.0f)) {
        wheel->unk_0 |= 2;
        wheel->unk_44 = (0.0f);
        k = 0.0f;
        vec_set_xyz(&wheel->unk_2C, 0.0f, 1.0f, 0.0f);
        if (wheel->unk_0 & 8) {
            vec_set_xyz(&wheel->unk_38, 0.0f, 1.0f, 0.0f);
        }
    } else {
        wheel->unk_0 &= ~2;
        if (len > limit) {
            prev = (0.5f) * (len - wheel->unk_44);
            k = prev * body->mass;
            len = limit;
        } else {
            k = (0.0f);
        }
        rate = body->mass / (1200.0f);
        k += 0.00900000054f * (9000.0f * len) * rate;
        k -= rate * (10000.0f * (0.00900000054f * (wheel->unk_44 - len)));
        wheel->unk_44 = len;
        wheel->unk_2C = wheel->unk_38;
    }
    wheel->unk_58 = k;
    psvec_scale(&wheel->unk_2C, k, &wheel->unk_4C);
}

/* fzgx:end fn_1_2ABD4 */

/* fzgx:begin fn_1_2AF0C */
/* One hover corner: 4 x 0x5C at machine +0x244 (front right, front left, back right, back left). */

/* Corner indices a, b, c, d: the normal is (a - b) x (c - d). */

/* One quad per set of corners probed: all four, then three with corner 0, 1, 2 or 3 missing. */

static inline s32 coli_modulated_course(void) {
    s32 modulated = 1;
    if (fn_1_7B054() != 36 && fn_1_7B054() != 37) {
        modulated = 0;
    }
    return modulated;
}

s32 fn_1_2AF0C(CarBody *racer, Vec3 *normal) {
    CornerQuads quads = {{{2, 1, 0, 3}, {2, 3, 1, 3}, {0, 2, 3, 2}, {3, 1, 0, 1}, {1, 0, 2, 0}}};
    u8 entry[4];
    Vec3 up;
    Vec3 edge;
    f32 len;
    f32 zero;
    f32 one;
    s32 modulated;
    s32 result;
    s32 i;
    s32 strip_hits;
    CarCorner *c;
    u32 airborne;
    u32 probed;
    CornerQuad *quad;
    u8 no_static;
    ColiState *area;
    u32 flags;
    u32 bit;

    result = 0;
    no_static = 0;
    /* courses 36 and 37: the modulated roads */
    modulated = coli_modulated_course();
    probed = 0;
    airborne = 0;
    quad = NULL;
    strip_hits = 0;
    for (i = 0, c = racer->unk_244; i < 4; i++, c++) {
        entry[i] = 4;
        /* the pointer the modulated-road shape function reads */
        fn_1_14F04()->ctx = racer->unk_488[i];
        fn_1_2ABD4((void *)racer, (void *)c);
        if (!(c->unk_0 & 2) || (modulated && !(c->unk_0 & 8) && racer->unk_1C8 > 0.0f)) {
            area = fn_1_14F04();
            /* slot 4 of the query area holds no hit: the probe met no static collision */
            if (lbl_801A66CC->coli.hits[4].flags == 0) {
                no_static++;
            }
            flags = area->hits[3].flags;
            if (flags & 0xC00) {
                strip_hits++;
            } else if (flags & 0x3E00000) {
                entry[i] = area->hits[3].unk_0;
            }
            bit = 1 << i;
            probed |= bit;
            if (!(c->unk_0 & 2)) {
                airborne |= bit;
            }
        }
    }
    /* course 15 (Cylinder Knot): contact is forced when every probe without ground hit static collision */
    if (airborne != 0 && no_static == 0 && fn_1_7B054() == 15) {
        airborne = 0;
        zero = 0.0f;
        one = 1.0f;
        for (i = 0; i < 4; i++) {
            c = &racer->unk_244[i];
            c->unk_0 |= 0xA;
            c->unk_58 = zero;
            c->unk_44 = zero;
            vec_set_xyz(&c->unk_2C, zero, one, zero);
            vec_set_xyz(&c->unk_38, zero, one, zero);
            vec_set_xyz(&c->unk_4C, zero, zero, zero);
        }
    }
    if (entry[0] == entry[1] && entry[1] == entry[2] && entry[2] == entry[3]) {
        racer->unk_50C = entry[0];
    }
    if (airborne == 15) {
        quad = &quads.unk_0[0];
    } else if (airborne == 14) {
        quad = &quads.unk_0[1];
    } else if (airborne == 13) {
        quad = &quads.unk_0[2];
    } else if (airborne == 11) {
        quad = &quads.unk_0[3];
    } else if (airborne == 7) {
        quad = &quads.unk_0[4];
    } else if (modulated) {
        if (probed == 15) {
            quad = &quads.unk_0[0];
        } else if (probed == 14) {
            quad = &quads.unk_0[1];
        } else if (probed == 13) {
            quad = &quads.unk_0[2];
        } else if (probed == 11) {
            quad = &quads.unk_0[3];
        } else if (probed == 7) {
            quad = &quads.unk_0[4];
        }
    }
    if (quad != NULL) {
        psvec_sub(&racer->unk_244[quad->unk_0[0]].unk_20, &racer->unk_244[quad->unk_0[1]].unk_20, &up);
        psvec_sub(&racer->unk_244[quad->unk_0[2]].unk_20, &racer->unk_244[quad->unk_0[3]].unk_20, &edge);
        mathutil_vec_cross_prod(&up, &edge, &up);
        {
            union { f32 f; u32 u; } len_bits;
            len_bits.f = lbl_8006D668(&up);
            if ((len_bits.u & 0x7F800000) != 0x7F800000) {
                for (i = 0, c = racer->unk_244; i < 4; i++, c++) {
                    result = 1;
                    c->unk_38 = up;
                    *normal = c->unk_38;
                    if (!(c->unk_0 & 8)) {
                        c->unk_2C = up;
                        psvec_scale(&c->unk_2C, c->unk_58, &c->unk_4C);
                    }
                }
            }
        }
        if (strip_hits >= 3) {
            racer->unk_218 |= 0x2000000;
            racer->unk_58C |= 0x200;
        }
    }
    return result;
}

/* fzgx:end fn_1_2AF0C */

f32 fn_1_2B478(void *arg0) {
    CarBody *obj = (CarBody *)arg0;
    CarProgress *temp_r5;

    temp_r5 = obj->unk_49C;
    if (!(temp_r5->unk_7C & 0x01800000) || (obj->unk_1C8 <= 0.0f)) {
        return (1.0f);
    }
    lbl_801A66CC->scratchVec.x = -lbl_801A6D00->mtxA[0][2];
    lbl_801A66CC->scratchVec.y = -lbl_801A6D00->mtxA[1][2];
    lbl_801A66CC->scratchVec.z = -lbl_801A6D00->mtxA[2][2];
    return lbl_8006D6FC(&lbl_801A66CC->scratchVec, &temp_r5->unk_50);
}
/* fzgx:end fn_1_2B478 */

/* fzgx:begin fn_1_2B524 */
static inline f32 fn_1_2B524_add(f32 a, f32 b) {
    return a + b;
}


void fn_1_2B524(CarBody *self) {
    u32 h;
    u32 a, b;
    f32 fb, fa;
    f32 mtx[3];
    Vec3 v;
    Vec3 r;
    Vec3 w;

    a = FLOAT_BITS(self->pos.x) ^ FLOAT_BITS(self->pos.y);
    h = FLOAT_BITS(self->pos.z) ^ a;
    h = h ^ FLOAT_BITS(self->unk_224);
    a = (h ^ FLOAT_BITS(self->unk_A0.x)) & 0xFFFF;
    b = (h ^ FLOAT_BITS(self->unk_A0.y)) & 0xFFFF;
    fa = (2.0f * (a / 65536.0f)) - 1.0f;
    fb = 0.5f + (1.5f * (b / 65536.0f));
    if (fa > 0.0f) {
        v.x = fn_1_2B524_add(fa, 0.5f);
    } else {
        v.x = fa - 0.5f;
    }
    mtx[0] = 0.0f;
    mtx[1] = 0.016203703703703703 * self->mass;
    mtx[2] = 0.0f;
    v.y = 0.0f;
    v.z = fb;
    fn_8006E2B0(mtx, (void *)&w);
    mathutil_vec_cross_prod(&v, &w, &r);
    psvec_add(&self->unk_A0.x, &r.x, &self->unk_A0.x);
}
/* fzgx:end fn_1_2B524 */

/* fzgx:begin fn_1_2B684 */
#define GAME_MAIN_REL_STCOLI_TYPES_H

#define GAME_VEC3_H

static inline f32 fn_1_2B684_clamp(f32 t) {
    if (t < 0.0f) return 0.0f;
    if (t > 1.0f) return 1.0f;
    return t;
}

static inline f32 fn_1_2B684_square(f32 t) {
    if (t < 0.0) {
        t = 0.0f;
    } else {
        t = t * t;
    }
    return t;
}


void fn_1_2B684(CarBody *obj) {
    f32 dirv[3];
#define dir (*(Vec3 *)dirv)
    Vec3 push;
    Vec3 spin;
    Vec3 torque;
    Vec3 up;
    Vec3 axis;
    Quat q;
    u32 hash;
    f32 t;
    f32 k;
    f32 scale;
    f32 dot;
    f32 top;

    hash = FLOAT_BITS(obj->pos.x) ^ FLOAT_BITS(obj->pos.y) ^ FLOAT_BITS(obj->pos.z);
    dir.x = (2.0f * (((hash ^ FLOAT_BITS(obj->unk_A0.x)) & 0xFFFF) / 65536.0f)) - 1.0f;
    dir.y = 0.0f;
    dir.z = (2.0f * (((hash ^ FLOAT_BITS(obj->unk_A0.y)) & 0xFFFF) / 65536.0f)) - 1.0f;
    t = dir.x;
    if (t > 0.0f) {
        t += 0.5f;
    } else {
        t -= 0.5f;
    }
    dir.x = t;
    if (dir.z > 0.0f) {
        dir.z += 0.5f;
    } else {
        dir.z -= 0.5f;
    }

    t = (0.0015f * obj->unk_17C) - 1.0f;
    k = fn_1_2B684_clamp(t);
    top = 450.0f;
    scale = k * (top / 216.0);

    lbl_8006E1F0((void *)&push, -dir.x, 0.5f, -dir.z);
    psvec_scale(&push, scale * obj->mass, &push);
    obj->unk_58C |= 2;
    fn_8006E2B0(&push, (void *)&spin);
    psvec_scale(&spin, 0.5f, &spin);
    mathutil_vec_cross_prod(&dir, &spin, &torque);
    psvec_add(&obj->unk_A0, &torque, &obj->unk_4F0);
    lbl_8006D5F0(&obj->unk_1BC, &push, 0.2f * (scale * obj->mass));
    psvec_add(&obj->vel, &push, &obj->vel);

    if (obj->unk_4E0 > 30) {
        obj->unk_58C |= 0x20;
        lbl_8006DAEC();
        lbl_8006DBAC(obj->mtx);
        lbl_8006E1F0((void *)&up, 0.0f, 1.0f, 0.0f);
        dot = lbl_8006D6FC(&up, &obj->unk_1BC);
        if (dot < 0.99f) {
            mathutil_vec_cross_prod(&up, &obj->unk_1BC, &axis);
            if (coli_vec_len(&axis) > 0.1f) {
                t = 1.0f - fn_1_2B684_square(dot);
                t = 1365.0f * t;
                fn_8006E7E4((void *)&q, (void *)&axis, t);
                mathutil_mtxA_from_quat(&q);
                lbl_8006DFC4(obj->mtx);
                lbl_8006DB74(obj->mtx);
            }
        }
        lbl_8006DB30();
    }

    if (obj->unk_4E0 < 2) {
        obj->unk_4E0 = 2;
    } else if (++obj->unk_4E0 >= 240) {
        obj->unk_4E0 = 240;
    }
}

#undef GAME_MAIN_REL_STCOLI_TYPES_H
#undef GAME_VEC3_H
#undef dir
/* fzgx:end fn_1_2B684 */

/* fzgx:begin fn_1_2BA48 */
void fn_1_2BA48(CarBody *p) {
	s32 v = VERSION_SELECT(0x3c, 0x3c, 0xf0);
	Car *g;
	f32 z;
	u32 n;
	Vec3 c;

#if VERSION != VERSION_JPN
	if (lbl_1_bss_960 != 9) {
		v = 0xf0;
	}
#endif
	if (!(p->unk_0 & 0x2)) {
		fn_1_2B684((void *)p);
	}
	if (p->unk_4E0 < 0x3c) {
		psvec_add(&p->unk_4F0, &p->unk_4E4, &p->unk_4E4);
	}
	n = p->unk_50D + 1;
	p->unk_50D = n;
	if ((u8)n >= VERSION_SELECT((u16)v, (u16)v, 0xf0)) {
		if (!(p->unk_0 & 0x2)) {
			z = 0.0f;
			p->vel.x = z;
			p->vel.y = z;
			p->vel.z = z;
			c = p->unk_88;
			p->pos = c;
			g = (Car *)fn_1_868C0(p->index);
			if (!(p->unk_58C & 0x90)) {
				p->unk_58C = p->unk_58C | 0x80;
				p->unk_58C = p->unk_58C | 0x100;
				g->unk_390 = g->unk_390 | 0x200000;
				if ((s8)(u8)p->unk_474 != -1) {
					RumbleSetIfEnabled((s8)(u8)p->unk_474, (void *)(2), (void *)(0x1e));
				}
			}
			if (lbl_801A66C8 + p->index == 0) {
				sound_se_play(0xa9092e00);
				if ((s8)(u8)p->unk_475 != -1 && !(p->unk_0 & 0x4000200)) {
					sound_se_play(0xa9091200);
				}
			}
		}
		p->unk_50D = v;
	}
}
/* fzgx:end fn_1_2BA48 */

/* fzgx:begin fn_1_2BBD0 */
void fn_1_2BBD0(CarBody *self, CarBody *other, f32 threshold) {
    if (self->unk_4C0 == 0) {
        Vec3 vec;

        if (threshold < coli_vec_len(&self->unk_4B4)) {
            lbl_8006DAEC();
            lbl_8006DBAC((void *)(((0xec) + ((char *)self))));
            mathutil_mtxA_set_translate(&self->pos);
            fn_8006E250((void *)&other->pos, (void *)&vec);
            lbl_8006D668((void *)&vec);
            if (vec.z < -0.1f) {
                self->unk_4B4 = vec;
                self->unk_4C1 = other->index;
                lbl_8006D668((void *)&self->unk_4B4);
            }
            lbl_8006DB30();
        }
    } else if (self->unk_4C1 == other->index) {
        lbl_8006DAEC();
        lbl_8006DBAC((void *)((char *)self + 0xec));
        mathutil_mtxA_set_translate(&self->pos);
        fn_8006E250((void *)&other->pos, (void *)&self->unk_4B4);
        lbl_8006D668((void *)&self->unk_4B4);
        if (self->unk_4B4.z > -0.1f) {
            self->unk_4B4.z = -0.1f;
        }
        lbl_8006DB30();
    }
}
/* fzgx:end fn_1_2BBD0 */

/* fzgx:begin fn_1_2BD30 */
/* Unknown retail object: .rodata BAC, 9990.0f and -10.0f, no retail reader */
const f32 stcoli_unknown_BAC[2] = {9990.0f, -10.0f};


static inline int fn_1_2BD30_nonfinite(f32 x) {
    return (*(u32 *)&x & 0x7F800000) == 0x7F800000;
}


f32 fn_1_2BD30(CarBody *obj, StcoliOut2BD30 *out, Vec3 *src) {
    Vec3 local;
    f32 m;
    f32 ax, ay, az;
    f32 z, y, x;

    lbl_8006DAEC();
    lbl_8006DBAC(obj->unk_EC);
    mathutil_mtxA_set_translate(&obj->pos);
    fn_8006E250((void *)src, (void *)&out->dir);
    fn_8006E2B0(&obj->unk_1BC, &local);
    psvec_sub(&out->dir, &local, &out->dir);
    if (coli_vec_len(&out->dir) > 0.00000011920929f) {
        lbl_8006D668(&out->dir);
    } else {
        vec_set_xyz(&out->dir, 0.0f, 0.0f, -1.0f);
    }

    ax = PPC_FABS(out->dir.x);
    ay = 0.05000000074505806 * PPC_FABS(out->dir.y);
    az = PPC_FABS(out->dir.z);
    out->depth = 0.0f;
    if (ax > ay) {
        if (ax > az) {
            m = ax;
            vec_set_xyz(&out->axis, out->dir.x, 0.0f, 0.0f);
        } else {
            m = az;
            vec_set_xyz(&out->axis, 0.0f, 0.0f, out->dir.z);
            out->depth = out->dir.z;
        }
    } else {
        if (ay > az) {
            m = ay;
            vec_set_xyz(&out->axis, 0.0f, out->dir.y, 0.0f);
        } else {
            m = az;
            vec_set_xyz(&out->axis, 0.0f, 0.0f, out->dir.z);
            out->depth = out->dir.z;
        }
    }
    lbl_8006D668(&out->axis);

    x = obj->vel.x;
    if (fn_1_2BD30_nonfinite(x) || fn_1_2BD30_nonfinite(y = obj->vel.y) || fn_1_2BD30_nonfinite(z = obj->vel.z)) {
        out->speed = 0.0f;
    } else {
        out->speed = lbl_8006D0B4(mathutil_sum_of_sq_3(x, y, z)) / obj->mass;
    }
    lbl_8006E1C0(&out->axis, &out->axis);
    lbl_8006DB30();
    return PPC_FABS(m);
}


#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_2BD30 */

/* fzgx:begin fn_1_2BF8C */
#include "mathutil_lc.h"

#define fn_1_2BF8C_clamp(value, bound) ((value) < (bound) ? (bound) : ((value) > 1.0f ? 1.0f : (value)))

s32 fn_1_2BF8C(CarBody *m) {
    u32 timer;
    Vec3 loc_8;
    s32 i;

    if (m->unk_5D8 != 0) {
        m->unk_514 = -1;
        m->unk_5D8--;
    }
    if (m->unk_214 != 0) {
        m->unk_514 = -1;
        m->unk_5D8 = 60;
        m->unk_214--;
        if (m->unk_214 == 179 && m->unk_475 != -1) {
            if ((m->unk_0 & 0x4000200) == 0) {
                sound_se_play(0xA9092200);
            }
        }
        if (m->unk_214 == 170 && m->unk_475 != -1) {
            if ((m->unk_0 & 0x4000200) == 0) {
                sound_se_play(0xA9092300);
            }
        }
        if (m->unk_214 == 20 && m->unk_475 != -1) {
            if ((m->unk_0 & 0x4000200) == 0) {
                sound_se_play(0xA9092500);
            }
        }
        if (m->unk_214 == 0) {
            if (m->unk_475 != -1) {
                if ((m->unk_0 & 0x4000200) == 0) {
                    sound_se_play(0xA9092600);
                }
            }
            if (m->unk_475 != -1) {
                if ((m->unk_0 & 0x4000200) == 0) {
                    sound_se_play(0xA9092400);
                }
            }
            if (m->unk_475 != -1) {
                if ((m->unk_0 & 0x4000200) == 0) {
                    sound_se_play(0xA9061C00);
                }
            }
        }
        if ((m->unk_0 & 0x10000000) != 0) {
            m->unk_214 = 0;
            lbl_8006DAEC();
            lbl_8006DBAC(&m->mtx);
            psvec_set(&m->pos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
            psvec_set(&m->unk_88, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
            mathutil_mtxA_set_translate_at(&mathutilData->mtxA[0][0], 0.0f, 0.0f, 0.0f);
            lbl_8006DB74(&m->unk_EC);
            lbl_8006DB74(&m->unk_11C);
            lbl_8006DB30();
            if (m->unk_475 != -1) {
                if ((m->unk_0 & 0x4000200) == 0) {
                    sound_se_play(0xA9092400);
                }
            }
        }
        timer = m->unk_214;
        if (m->unk_214 == 0) {
            m->unk_0 &= 0xFFFF7FFF;
            return 0;
        } else {
            if (timer < 20) {
                m->unk_0 |= 0x8000;
                return 0;
            } else {
                if (timer < 150.0) {
                    if (timer == 149.0 && m->unk_475 != -1) {
                        if ((m->unk_0 & 0x4000200) == 0) {
                            sound_se_play(0xA9091200);
                        }
                    }
                    timer = m->unk_214;
                    if (timer - 60 < 45.0f) {
                        m->unk_51C -= 0.00049382716f;
                    } else {
                        m->unk_51C += 0.00049382716f;
                    }
                    m->unk_518 += m->unk_51C;
                    m->unk_518 = fn_1_2BF8C_clamp(m->unk_518, 0.0f);
                    lbl_801A66CC->scratchVec.x = m->unk_520[0][3];
                    lbl_801A66CC->scratchVec.y = m->unk_520[1][3];
                    lbl_801A66CC->scratchVec.z = m->unk_520[2][3];
                    loc_8.x = m->unk_594[0][3];
                    loc_8.y = m->unk_594[1][3];
                    loc_8.z = m->unk_594[2][3];
                    lbl_8006D5A4(&lbl_801A66CC->scratchVec, &loc_8, &m->pos, m->unk_518);
                    fn_80008DB4(&m->unk_520, m->unk_518, &m->unk_594, &m->unk_EC);
                    m->unk_EC[0][3] = m->unk_EC[1][3] = m->unk_EC[2][3] = 0.0f;
                    fn_80008DB4(&m->unk_550, m->unk_518, &m->unk_594, &m->mtx);
                    m->mtx[0][3] = m->pos.x;
                    m->mtx[1][3] = m->pos.y;
                    m->mtx[2][3] = m->pos.z;
                    if (m->unk_214 == 20) {
                        m->pos.x = m->unk_594[0][3];
                        m->pos.y = m->unk_594[1][3];
                        m->pos.z = m->unk_594[2][3];
                        lbl_8006DD48(&m->unk_520, &m->unk_EC);
                        m->unk_EC[0][3] = m->unk_EC[1][3] = m->unk_EC[2][3] = 0.0f;
                        lbl_8006DD14(&m->unk_550, &m->mtx);
                        m->mtx[0][3] = m->pos.x;
                        m->mtx[1][3] = m->pos.y;
                        m->mtx[2][3] = m->pos.z;
                        stcoli_restart(m);
                        m->unk_0 |= 0x8000;
                        lbl_8006DAEC();
                        lbl_8006E0B4(0.0f, 1.0f, 0.0f);
                        for (i = 0; i < 4; i++) {
                            psvec_set(&m->unk_3B4[i].unk_C, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                        }
                        fn_1_25A14(m);
                        lbl_8006DB30();
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    if (timer < 180) {
                        if (timer == 150.0) {
                            m->unk_51C = m->unk_518 = 0.0f;
                            lbl_8006DD48(&m->unk_EC, &m->unk_520);
                            m->unk_520[0][3] = m->pos.x;
                            m->unk_520[1][3] = m->pos.y;
                            m->unk_520[2][3] = m->pos.z;
                            lbl_8006DD14(&m->mtx, &m->unk_550);
                            lbl_8006DAEC();
                            fn_1_8A168(m);
                            lbl_8006DB74(&m->unk_594);
                            lbl_8006DB30();
#if VERSION != VERSION_JPN
                            return 1;
#endif
                        }
#if VERSION == VERSION_JPN
                        return 0;
#endif
                    } else {
                        m->mtx[0][3] = m->pos.x;
                        m->mtx[1][3] = m->pos.y;
                        m->mtx[2][3] = m->pos.z;
                    }
                }
            }
        }
    }
    return 0;
}

#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
#undef fn_1_2BF8C_clamp
/* fzgx:end fn_1_2BF8C */

/* fzgx:begin fn_1_2C688 */
/* Clears a machine's track queries, curve cache and progress. */
void fn_1_2C688(CarBody *car) {
    s32 i;
    TrackQuery *query;
    CarProgress *progress;

    for (i = 0; i < 4; i++) {
        query = car->unk_488[i];
        if (query != NULL) {
            memset(query, 0, sizeof(TrackQuery));
            query->cur = &query->results[0];
            query->prev = &query->results[1];
        }
    }
    if (car->unk_498 != NULL) {
        memset(car->unk_498, 0, sizeof(CurveCache));
    }
    progress = car->unk_49C;
    if (progress != NULL) {
        memset(progress, 0, (uintptr_t)&((CarProgress *)0)->unk_117);
        progress->unk_80 = 0;
        progress->unk_90 = progress->unk_B8;
        progress->unk_94 = progress->unk_C8;
        progress->unk_9C[0] = -1;
        progress->unk_B8[0] = -1;
        progress->unk_D8[0] = -1;
    }
}
/* fzgx:end fn_1_2C688 */
