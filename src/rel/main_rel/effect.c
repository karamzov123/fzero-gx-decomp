/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares and dot products of the math library's inline-asm kernels. */
#include "game/effect.h"
#include "types.h"
#include "game/scene_models.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSFastCast.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_sum_of_sq_2.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_vec_dot_prod.h"
#include "psvec.h"
#include "lc_mtx.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"

#define EFFECT_MODEL(index) ((void *)lbl_1_bss_38458->entries[index].model)

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
} Obj_1_data_1CC74_Target;

typedef s32 (*fn_1_8D210_callback)(u32);
typedef void (*AvlineCallback)(void *);
/* _prologue */

/* _prologue */

/* _prologue */
typedef struct {
    u8 unk00[8];
    EffectObject *data;
} fn_1_5FEBC_EffectObject;

/* _prologue */
typedef struct {
    u8 pad_0[0x10];
    u32 unk_10;
    u8 pad_14[0x20];
    void *unk_34;
    void *unk_38;
    u8 pad_3c[0x18];
    s16 unk_54;
    u8 pad_56[0x4];
    u16 unk_5a;
    u8 pad_5c[0x58];
    f32 unk_b4;
} fn_1_61D08_EffectObject;

/* _prologue */
typedef struct {
    u8 pad_00[0x8];
    void *unk_08;
} fn_1_652F4_Effect;

/* _prologue */
typedef struct {
    u8 pad20[0x20];
    void *unk_20;
} Fn1_61E60Node;

/* _prologue */
typedef struct {
    u8 pad38[0x38];
    Fn1_61E60Node *unk_38;
} Fn1_61E60Object;

/* fn_1_584D4 */


/* Effect */

/* Effect */
typedef void (*AvlineHandler)(EffectObject *);


/* fn_1_58854 */

/* EffectDisp */
typedef void (*AvlineHandler_58994)(EffectObject *);





/* EffectDispBefore */

/* EffectDispBefore */


/* fn_1_58E3C */

/* fn_1_58F50 */

/* fn_1_591A0 */

/* fn_1_5962C */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

/* fn_1_5962C */

/* fn_1_59770 */
typedef struct {
    f32 scale;
    u32 unk4;
    f32 mtx[3][4];
    u32 unk38;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} fn_1_59770_Sprite;

/* fn_1_59770 */

/* fn_1_59A74 */

/* fn_1_59B00 */

/* fn_1_59B90 */

/* fn_1_59B90 */
typedef struct {
    f32 m[12];
} Mtx;

/* fn_1_59B90 */
typedef struct {
    u8 pad_0[0x8];
    Vec3 v8;
    f32 f14;
} NodeObj;

/* fn_1_59B90 */

/* fn_1_59CC8 */

/* fn_1_59D54 */

/* fn_1_59EE4 */



/* fn_1_59EE4 */
typedef struct {
    u8 r, g, b, a;
} Fn59EE4Color;

/* fn_1_59EE4 */
typedef struct {
    Vec3 pos;
    Fn59EE4Color color;
} Fn59EE4Vertex;

/* fn_1_59EE4 */
typedef struct {
    Vec3 pos;
    f32 radius;
    u16 unk_10;
    u16 unk_12;
    Fn59EE4Color color;
} Fn59EE4Glow;


/* fn_1_59EE4 */





/* fn_1_59EE4 */

/* fn_1_59EE4 */
typedef struct {
    u8 pad_0[0x3ba];
    s16 mode;
} Fn59EE4Racer;

/* fn_1_59EE4 */
typedef struct {
    u8 pad_0[0x475];
    u8 camera;
} Fn59EE4Owner;

/* fn_1_5A8D0 */

/* fn_1_5A8DC */

/* fn_1_5A8DC */

/* fn_1_5A8DC */

/* fn_1_5ABCC */








/* fn_1_5AC48 */

/* fn_1_5AC48 */

/* fn_1_5AF28 */

/* fn_1_5AF28 */

/* fn_1_5B078 */

/* fn_1_5B188 */

/* fn_1_5B30C */

/* fn_1_5B3D0 */

/* fn_1_5B3D0 */

/* fn_1_5B450 */

/* fn_1_5B578 */

/* fn_1_5B578 */
typedef struct {
    u8 pad_0[0x14];
    f32 unk_14;
} Obj_1_5B578_Entity_T;

/* fn_1_5B578 */
typedef struct {
    u8 pad_8[8];
    Vec3 vec;
} Obj_1_5B578_Child_T;

/* fn_1_5B578 */

/* fn_1_5B6F4 */

/* fn_1_5B780 */

/* fn_1_5B7F8 */

/* fn_1_5B7F8 */

/* fn_1_5B7F8 */
typedef struct {
    u8 r, g, b, a;
} fn_1_5B7F8_Color;

/* fn_1_5B7F8 */
typedef struct {
    Vec3 pos;
    fn_1_5B7F8_Color color;
} fn_1_5B7F8_Point;

/* fn_1_5B7F8 */
typedef struct {
    f32 y, z;
} fn_1_5B7F8_Wave;

/* fn_1_5BF70 */


/* fn_1_5BFF0 */

/* fn_1_5C058 */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;

/* fn_1_5C058 */

/* fn_1_5C058 */
typedef struct { Vec3 pos; s32 color; } Fn5C058Vertex;

/* fn_1_5C784 */

/* fn_1_5C784 */

/* fn_1_5C83C */

/* fn_1_5CA00 */

/* fn_1_5CA00 */
struct Draw5CA { f32 width,height; u32 mtx[12]; u32 flags; u8 color[4]; };

/* fn_1_5D014 */

/* fn_1_5D020 */

/* fn_1_5D1B8 */

/* fn_1_5D1B8 */
typedef struct { f32 x; f32 y; Vec3 pos; u8 pad_14[0x28]; u8 r; u8 g; u8 b; u8 a; } Quad;

/* fn_1_5D1B8 */
typedef struct { u8 pad_00[0x14]; f32 f_14; } Obj;

/* fn_1_5D1B8 */

/* fn_1_5D378 */

/* fn_1_5D500 */

/* fn_1_5D718 */

/* fn_1_5D718 */
struct Fn15D718Tmp {
	u8 data[0x30];
};

/* fn_1_5D718 */
struct Fn15D718Sub {
	u8 data[0x34];
};

/* fn_1_5D718 */
struct Fn15D718Work {
	f32 alpha;
	f32 alpha2;
	struct Fn15D718Sub sub;
	u8 red;
	u8 green;
	u8 blue;
	u8 alphaByte;
};

/* fn_1_5D88C */

/* fn_1_5D91C */

/* fn_1_5D91C */




/* fn_1_5DFA4 */
typedef struct camera_reset_transition_Camera {
    u8 pad_00[0xA4];
    s16 unk_A4;
} camera_reset_transition_Camera;

/* fn_1_5DFA4 */
typedef struct camera_update_transition_Camera {
    u8 pad_00[0x78];
    s16 unk_78;
    u8 pad_7A[0x2A];
    s16 unk_A4;
} camera_update_transition_Camera;



/* fn_1_5DFA4 */
typedef struct { u8 pad_0[0x4]; f32 unk_4; u32 unk_8; f32 unk_C; } Bss_104C;


/* fn_1_5DFA4 */
typedef struct { u8 pad_0[0x20]; u32 unk_20; } Inner;

/* fn_1_5DFA4 */
typedef struct { u8 pad_0[0x8]; Inner *unk_8; } Outer;

/* fn_1_5DFA4 */
typedef struct {
    u8 data[0x10];
} CamEntry;

/* fn_1_5DFA4 */
typedef struct {
    u8 pad_0[0x14c];
    Vec3 pos;
    u8 pad_158[0x200 - 0x158];
    f32 unk_200;
} Fn183D28Body;

/* fn_1_5DFA4 */
typedef struct {
    u8 pad_0[0x8];
    Vec3 dir;
    f32 radius;
} Fn183D28Target;

/* fn_1_5DFA4 */
typedef struct {
    s16 limit;
    s16 pad_2;
    Fn183D28Target **target;
    u8 pad_8[4];
} Fn183D28Entry;

/* fn_1_5DFA4 */
typedef struct {
    u8 pad_0[0x8];
    Fn183D28Target **target;
} Fn183D28Slot;

/* fn_1_5DFA4 */
typedef struct {
    u8 pad_0[0x344];
    Fn183D28Slot *slots[1];
} Fn183D28Alt;

/* fn_1_5DFA4 */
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


/* fn_1_5DFA4 */
typedef struct {
    u8 pad_0[0x3ba];
    s16 state;
    u8 pad_3BC[0x84];
} CarTestCar;

/* fn_1_5DFA4 */

/* fn_1_5DFA4 */
typedef struct {
    Vec3 pos;
    u8 color[4];
} Fn5DFA4Point;

/* fn_1_5DFA4 */
typedef struct {
    f32 scale;
    f32 unk_4;
    u8 unk_8[0x34];
    u8 color[4];
} Fn5DFA4Draw;

/* fn_1_5E3C4 */


/* fn_1_5EB08 */

/* fn_1_5EB08 */
typedef struct FnLocal {
    u8 data[0x10];
} FnLocal;

/* fn_1_5EB08 */
typedef struct FnNode {
    u8 pad4[4];
    void (*callback)(void);
    EffectObject *object;
} FnNode;

/* fn_1_5EB98 */

/* fn_1_5EB98 */
struct Sig_fn_1_9EA94_fn_1_9EA94_Arg0 { u8 pad_0[0xC]; f32 unk_C; };

/* fn_1_5EB98 */
struct fn_1_5EB98_Arg0 { u8 pad_0[8]; u32 unk_8; };

/* fn_1_5EB98 */
typedef struct {
    u8 pad_00[0x10];
    u32 unk_10;
    u8 pad_14[0x4];
    s16 unk_18;
    u8 pad_1A[0x2];
    Vec3 unk_1C;
    f32 unk_28;
    u8 pad_2C[0x10];
    Vec3 unk_3C;
    u8 pad_48[0xC];
    s16 unk_54;
    s16 unk_56;
    u8 pad_58[0x18];
    Vec3 unk_70;
    u8 pad_7C[0xC];
    Vec3 unk_88;
    Vec3 unk_94;
    u8 pad_A0[0xC];
    s16 unk_AC;
    u8 pad_AE[0x4];
    u16 unk_B2;
    f32 unk_B4;
} Fn5EB98Obj;

/* fn_1_5EB98 */
typedef struct { u8 r, g, b, a; } Fn5EB98Color;

/* fn_1_5EB98 */
typedef struct { Vec3 pos; Fn5EB98Color color; } Fn5EB98Vertex;

/* fn_1_5F5C8 */


/* fn_1_5F654 */

/* fn_1_5F654 */
typedef struct {
    u8 pad_000[0x475];
    u8 camera;
} fn_1_5F654_Owner;

/* fn_1_5F9B8 */

/* fn_1_5F9B8 */

/* fn_1_5F9B8 */
typedef struct {
    Vec3 pos;
    f32 radius;
    s16 flags;
    u8 pad_12[0x2];
    u8 color[4];
} fn_1_5F9B8_Light;

/* fn_1_5F9B8 */
typedef struct {
    f32 scaleX;
    f32 scaleY;
    u8 mtx[0x30];
    u8 pad_38[4];
    u8 color[4];
} EffectBillboard;

/* fn_1_5F9B8 */
typedef struct {
    u8 pad_0[0x8];
    Vec3 pos;
    u8 pad_14[0x10];
    void *tex;
} fn_1_5F9B8_Model;

/* fn_1_5FE30 */

/* fn_1_5FE30 */
typedef struct {
    u8 unk0[4];
    void (*callback)(void);
    EffectObject *owner;
} FZeroEvent;

/* fn_1_5FFB0 */

/* fn_1_60170 */

/* fn_1_601B4 */

/* fn_1_6028C */

/* fn_1_6028C */



/* fn_1_60734 */

/* fn_1_60880 */

/* fn_1_60880 */

/* fn_1_60B80 */
typedef struct {
    u8 unk_00[8];
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    f32 unk_14;
} Sig_fn_1_5557C_Fn1_5557CObject;

/* fn_1_60B80 */
typedef Sig_fn_1_5557C_Fn1_5557CObject Sig_fn_1_555D0_Fn1_555D0Object;

/* fn_1_60B80 */

/* fn_1_60C74 */

/* fn_1_60C88 */

/* fn_1_60C88 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4_f;

/* fn_1_60C88 */

/* fn_1_60D54 */
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} fn_1_60D54_Color;

/* fn_1_60D54 */
typedef struct {
    u8 pad[0x3c];
    fn_1_60D54_Color color;
} fn_1_60D54_Light;

/* fn_1_60D54 */
typedef struct {
    u8 pad_00[0x1C];
    f32 r;          /* 0x1C */
    f32 g;          /* 0x20 */
    f32 b;          /* 0x24 */
    f32 size;       /* 0x28 */
    u8 pad_2C[0x8];
    void *obj;      /* 0x34 */
    u8 pad_38[0x4];
    f32 x;          /* 0x3C */
    f32 y;          /* 0x40 */
    f32 z;          /* 0x44 */
    u8 pad_48[0x6C];
    f32 intensity;  /* 0xB4 */
} fn_1_60D54_Obj;








/* fn_1_60F84 */

/* fn_1_61070 */

/* fn_1_61070 */


/* fn_1_61070 */
typedef struct EfxData {
    f32 field0;
    f32 field4;
    u8 mtx[0x34];
    u8 color[4];
} EfxData;

/* fn_1_61070 */
typedef struct Fade {
    f32 m[12];
} Fade;

/* fn_1_611EC */

/* fn_1_61370 */

/* fn_1_61370 */

/* fn_1_61640 */

/* fn_1_61760 */

/* fn_1_617A4 */

/* fn_1_618B8 */

/* fn_1_619E4 */

/* fn_1_619E4 */
typedef struct fn_1_619E4_DrawParam {
f32 scale;
f32 unk4;
f32 mtx[3][4];
f32 unk38;
u8 r, g, b, a;
} fn_1_619E4_DrawParam;

/* fn_1_61D08 */
typedef struct {
    u8 pad_0[0x20];
    void *unk_20;
} EffectChild;



/* fn_1_61EF4 */
typedef struct Obj_61EF4 {
    u8 b0;
    u8 pad1[0xF];
    s32 n10;
    u8 pad14[4];
    s16 id18;
    u8 pad1a[0x0E];
    f32 f28;
    f32 f2c;
    u8 pad30[0x0C];
    f32 m3c[3];
    f32 f48;
    f32 f4c;
    f32 f50;
    s16 s54;
    u8 pad56[4];
    s16 s5a;
    u8 pad5c[0x38];
    f32 p94[3];
    u8 pada0[0x14];
    f32 fb4;
} Obj_61EF4;




/* fn_1_620C8 */
typedef struct Sig_GXInitTexObj__GXTexObj {
    u32 dummy[8];
} Sig_GXInitTexObj_GXTexObj;

/* fn_1_62794 */
typedef struct { u32 dummy[8]; } TexObj62794;

/* fn_1_62AF8 */

/* fn_1_62C84 */

/* fn_1_62E9C */

/* fn_1_62E9C */

/* fn_1_62E9C */

/* fn_1_62E9C */
struct EffPacket62E9C {
    f32 unk_0;
    f32 unk_4;
    f32 mtx[12];
    u8 pad_38[0x4];
    u8 color[4];
};

/* fn_1_63130 */

/* fn_1_632D4 */

/* fn_1_632D4 */
struct fn_1_632D4_data {
    f32 unk_00;
    f32 unk_04;
    u8 unk_08[0x34];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
};

/* fn_1_633C0 */

/* fn_1_633C0 */

/* fn_1_63518 */

/* fn_1_63518 */
typedef struct Effect_63518_63518 {
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x20];
    Vec3 *unk38;
    Vec3 unk3c;
    u8 unk48[0x10];
    u16 unk58;
    u8 unk5a[0x06];
    Vec3 unk60;
    u8 unk6c[0x40];
    u16 unkac;
    u16 unkae;
    u16 unkb0;
} Effect_63518_63518;

/* fn_1_635BC */
typedef struct {
    u8 pad0[0x1c];
    void *field_1c;
} CarObject;

/* fn_1_635BC */
typedef struct {
    u8 pad0[0x12];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    void *field_28;
    u8 pad2c[0x8];
    void *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} EventNode;







/* fn_1_635BC */


/* fn_1_635BC */
typedef struct Fn195158Object_635BC Fn195158Object_635BC;

/* fn_1_635BC */
struct Fn195158Object_635BC {
    u8 unk_00[0x0C];
    f32 unk_0C;
    u8 unk_10[0x1C];
    f32 unk_2C;
    u8 unk_30[0x58];
    u8 unk_88[0x04];
};






/* fn_1_635BC */
typedef struct {
    s32 active;
    s32 entries[5];
} Fn1_8F494_Object;

/* fn_1_635BC */
typedef struct {
    u8 pad_0[0x148];
    u8 pad_148[0x20];
    u8 pad_168[0x40];
    u8 pad_1a8[0x20];
    u8 pad_1c8[0x20];
    u8 pad_1e8[0x20];
    u8 entries[0x14][0x20];
} Fn1_8F5A4_Object;

/* fn_1_635BC */
typedef struct Fn195158Data_635BC Fn195158Data_635BC;

/* fn_1_635BC */
struct Fn195158Data_635BC {
    u8 unk_00[0x08];
    Fn195158Object_635BC *unk_08;
};

/* fn_1_635BC */
typedef struct Fn195158Car_635BC Fn195158Car_635BC;

/* fn_1_635BC */
struct Fn195158Car_635BC {
    u8 unk_00[0xA0];
    s16 unk_A0;
    s16 unk_A2;
    s16 unk_A4;
    u8 unk_A6[0x02];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
    f32 unk_B4;
    f32 unk_B8;
    u8 unk_BC[0x94];
    Fn195158Data_635BC *unk_150;
};

/* fn_1_635BC */
typedef struct Fn935E4Slot {
    u8 pad0[0xa];
    u16 field_a;
} Fn935E4Slot;

/* fn_1_635BC */
typedef struct Fn935E4Node {
    u8 pad0[0xa];
    u16 field_a;
    u8 pad_c[6];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    u8 pad27[1];
    Fn935E4Slot *field_28;
    u8 pad2c[8];
    Fn935E4Slot *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} Fn935E4Node;


/* fn_1_635BC */
typedef struct Fn935E4Car {
    u8 pad0[0x1c];
    Fn935E4Node *field_1c;
} Fn935E4Car;



/* fn_1_635BC */
typedef struct Fn1967A8Resource_635BC Fn1967A8Resource_635BC;

/* fn_1_635BC */
struct Fn1967A8Resource_635BC {
    u8 unk_00;
    u8 unk_01[0x07];
    u32 unk_08;
    u8 unk_0C[0x10];
    u32 unk_1C;
};

/* fn_1_635BC */
typedef struct Fn196968Object_635BC Fn196968Object_635BC;

/* fn_1_635BC */
struct Fn196968Object_635BC {
    u8 unk_00[0x28];
    u32 unk_28;
    u8 unk_2C[0x144];
    void *unk_170;
    void *unk_174;
};

/* fn_1_635BC */
typedef struct Fn1969E8Owner_635BC Fn1969E8Owner_635BC;

/* fn_1_635BC */
struct Fn1969E8Owner_635BC {
    u8 unk_00[0x2C];
    u32 unk_2c;
    u8 unk_30[0x180];
    u32 unk_1b0;
    void *unk_1b4;
};

/* fn_1_635BC */
typedef struct Fn196BC0Object_635BC Fn196BC0Object_635BC;

/* fn_1_635BC */
struct Fn196BC0Object_635BC {
    u8 unk_00[0x30];
    void *value_30;
    u8 unk_34[0x19C];
    void *resource_1D0;
    void *resource_1D4;
};

/* fn_1_635BC */
typedef struct Fn196A68Object_635BC Fn196A68Object_635BC;

/* fn_1_635BC */
struct Fn196A68Object_635BC {
    u8 unk_00[0x34];
    u32 unk_34;
    u8 unk_38[0x1B8];
    void *unk_1F0;
    void *unk_1F4;
};

/* fn_1_635BC */
typedef struct CarR29 {
    u8 unk_00[0x14];
    f32 unk_14;
} CarR29;

/* fn_1_635BC */
typedef struct fn_1_8D210_car {
    f32 position[6];
    f32 scale_z;
    f32 scale_y;
    f32 scale_x;
    f32 field_24;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
    u16 field_30;
    u16 field_32;
    u32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3a;
    u8 pad_3b;
    u32 field_3c;
    u8 field_40;
    u8 pad_41[3];
    f32 field_44;
    f32 field_48;
    f32 field_4c;
    f32 field_50;
    s16 field_54;
    u8 pad_56[2];
    s32 field_58;
    u8 field_5c[4];
    u32 field_60;
} fn_1_8D210_car;

/* fn_1_635BC */
typedef struct {
    u8 pad[0x15];
    u8 code;
} State;

/* fn_1_635BC */
typedef struct {
    u8 pad[4];
    State *state;
} fn_1_8E3A4_Object;




/* fn_1_635BC */

/* fn_1_63858 */
struct LocalData {
    u8 data[0x10];
};

/* fn_1_63858 */
struct fn_1_63858_Event {
    u8 data[4];
    void (*callback)(void);
    void *owner;
};

/* fn_1_63858 */

/* fn_1_638E8 */
struct Sig_fn_1_867CC_fn_1_867CC_Arg1 { u32 unk_0, unk_4, unk_8; };

/* fn_1_638E8 */
struct Sig_fn_1_9EA94_fn_1_9EA94_Arg0_638E8 {
    Vec3 unk_0;
    f32 unk_C;
    u16 unk_10;
    u8 pad_12[2];
    u8 color[4];
};

/* fn_1_638E8 */
struct fn_1_638E8_row { Vec3 a[8]; };

/* fn_1_638E8 */
struct fn_1_638E8_Arg0 { u8 pad_0[8]; u32 unk_8; };

/* fn_1_638E8 */


/* fn_1_638E8 */





/* fn_1_64098 */

/* fn_1_642E8 */
typedef struct fn_1_642E8_EffectState {
    char bytes[0x14];
} fn_1_642E8_EffectState;

/* fn_1_642E8 */

/* fn_1_642E8 */
typedef struct EffectNode {
    char pad0[4];
    void (*callback)(void);
    void *owner;
} EffectNode;

/* fn_1_64388 */

/* fn_1_64388 */
typedef struct { u8 pad[0x14]; f32 f14; } NodeObj_64388;

/* fn_1_64388 */
typedef struct {
 u8 pad0[0x10]; s32 age;
 u8 pad14[8]; f32 x,y,z,size;
 u8 pad2c[8]; NodeObj_64388 *node;
 u8 pad38[4]; Vec3 pos;
 u8 pad48[0x66]; s16 angle;
} SelfObj_64388;

/* fn_1_64388 */
typedef struct { u8 pad[8]; SelfObj_64388 *obj; } ArgObj;

/* fn_1_645D4 */

/* fn_1_645D4 */

/* fn_1_648DC */

/* fn_1_648DC */
typedef struct {
    u8 pad_0[0x14];
    f32 unk_14;
} Surface648DC;

/* fn_1_648DC */

/* fn_1_64F2C */


/* fn_1_64FB8 */

/* fn_1_64FB8 */
typedef struct { f32 values[12]; } ClosureEffectMatrix;

/* fn_1_65268 */
typedef struct {
    u32 pad_00;
    void (*vtable)(void);
    void *owner;
} Event;

/* fn_1_65268 */

/* fn_1_652F4 */

/* fn_1_652F4 */
typedef struct {
    f32 value;
    f32 value2;
    u8 pad_08[0x34];
    u8 color[4];
} ParticleData;

/* fn_1_65424 */

/* fn_1_654B0 */

/* fn_1_656C8 */
typedef struct {
    u32 unk_00;
    void (*unk_04)(void);
    void *unk_08;
} EffectEvent;

/* fn_1_656C8 */

/* fn_1_65748 */

/* fn_1_65748 */

/* fn_1_65748 */
typedef struct {
    u8 pad_0[0x8];
    EffectObject *unk_8;
} fn_1_65748_Event;

/* fn_1_65748 */
typedef struct {
    Vec3 pos;
    f32 radius;
    s16 flags;
    u8 pad_12[0x2];
    u8 color[4];
} fn_1_65748_Light;

/* fn_1_65748 */
typedef struct {
    u8 pad_0[0x8];
    Vec3 pos;
    u8 pad_14[0x10];
    void *tex;
} fn_1_65748_Model;

/* fn_1_65AB0 */

/* fn_1_65B5C */

/* fn_1_65CDC */

/* fn_1_65CDC */
struct Fn1_65CDCTmp {
	u8 data[0x30];
};

/* fn_1_65CDC */
struct Fn1_65CDCSub {
	u8 data[0x34];
};

/* fn_1_65CDC */
struct Fn1_65CDCWork {
	f32 alpha;
	f32 alpha2;
	struct Fn1_65CDCSub sub;
	u8 red;
	u8 green;
	u8 blue;
	u8 alphaByte;
};

/* fn_1_65E58 */

/* fn_1_65E8C */
typedef struct Effect65E8C_Owner {
    u8 pad_0[0x214];
    u16 active;
} Effect65E8C_Owner;

/* fn_1_65E8C */

/* fn_1_660EC */

/* fn_1_66254 */

/* fn_1_662D8 */
struct Sig_fn_1_862A8_fn_1_862A8_Arg1 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

/* fn_1_662D8 */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_8658C_Vec3U32;

/* fn_1_662D8 */

/* fn_1_662D8 */
typedef struct { f32 x, y, z, pad; } Sig_fn_8006FA24_Vector;

/* fn_1_662D8 */
typedef struct { Sig_fn_8006FA24_Vector a, b, c; } Sig_fn_8006FA24_Basis;

/* fn_1_662D8 */

/* fn_1_67294 */

/* fn_1_67294 */
typedef struct {
	u8 pad_0[0x30];
} VecObj;

/* fn_1_67294 */
typedef struct {
	u8 pad_0[0x34];
} Inner_67294;

/* fn_1_67294 */
typedef struct {
	f32 unk_0;
	f32 unk_4;
	Inner_67294 unk_8;
	u8 unk_3C;
	u8 unk_3D;
	u8 unk_3E;
	u8 unk_3F;
} Buf;

/* fn_1_67294 */

/* fn_1_67414 */

/* fn_1_67430 */

/* fn_1_67430 */
typedef struct {
    f32 x, y, z;
    u8  pad[40];
} Vec3fBig;

/* fn_1_67430 */

/* fn_1_6755C */

/* fn_1_6766C */

/* fn_1_67680 */


/* fn_1_67D0C */


/* fn_1_67D0C */

/* fn_1_67F20 */

/* fn_1_68054 */

/* fn_1_68054 */
typedef struct fn_1_68054_EffectEntry {
    u8 pad0[4];
    void (*callback)(void);
    EffectObject *owner;
} fn_1_68054_EffectEntry;

extern u32 GXGetTexBufferSize(u16, u16, u32, u32, u8);
extern void GXInitTexObj(void *, void *, u16, u16, s32, s32, s32, u8);
extern u32 camera_forward_status(void);
extern s16 camera_get_entry_field_0xa4(u32);
extern s32 fn_1_15578(Vec3 *from, Vec3 *to, u32 *arg2, Vec3 *normal, u32 mask, s32 *arg5, s32 arg6, intptr_t arg7, s32 arg8, intptr_t arg9);
extern void timer_slot_start(u32);
extern u32 timer_slot_elapsed_us(s32 arg0);
extern s16 fn_1_3F0C8(void);
extern s32 fn_1_3F164(void);
extern s32 fn_1_3FC58(void);
extern u32 fn_1_3FC8C(void);
extern void motasglist_for_each_type(Fn1967A8Resource_635BC *arg0, s32 arg1, void (*arg2)(void), void *arg3);
extern void fn_1_4730(u32 value, uintptr_t count, u32 size, const char *file, int line);
extern void *ord_tbl_get_entry_for_pos(void *);
extern void ord_tbl_insert_node(void *, void *);
extern void *ord_tbl_alloc_node(u32 size);
extern void fn_1_55210(void *);
extern void fn_1_5557C(void *object);
extern void fn_1_555D0(void *object);
extern void fn_1_557C4(void *);
extern void fn_1_55FC4(f32);
extern void fn_1_55FF0(f32);
extern void fn_1_56000(u8, u8, u8);
extern u32 fn_1_56018(s32);
extern void fn_1_560F0(s32, void *);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void avline_set_zmode(u8);
extern void avline_set_blend(u32, u32, u32, u32);
extern void avline_draw_seg_vtx(void *, void *);
extern void avline_draw_strip_vtx(u16, void *);
extern void avline_init_pool(void);
extern void avline_free_pool(void);
extern void avline_reset_pool(void);
extern s32 avline_add_buffered(u16, u16, void *);
extern s32 fn_1_66B8(void *, f32);
extern void fn_1_680F8(void *effect);
extern void fn_1_68248(void *effect);
extern void fn_1_68284(void *effect);
extern void fn_1_68B68(void *effect);
extern void fn_1_69BBC(void *effect);
extern void fn_1_69BCC(void *effect);
extern s32 fn_1_6EC0(u8);
extern u32 fn_1_707C(u32);
extern void *fn_1_86254(int);
extern u32 fn_1_862A8(u32, struct Sig_fn_1_862A8_fn_1_862A8_Arg1 *);
extern void fn_1_862D4(int, void *);
extern void fn_1_8636C(int, void *);
extern void fn_1_8645C(int, void *);
extern u32 fn_1_864E8(int);
extern u32 fn_1_86514(int);
extern f32 fn_1_8652C(int);
extern void fn_1_8658C(int, void *);
extern s8 fn_1_86634(int);
extern u32 fn_1_867CC(u32, void *);
extern void *fn_1_868C0(s8);
extern s32 fn_1_8C66C(s16 index);
extern void *fn_1_9CE1C(const char *, s32);
extern void bg_draw_sprite(void *);
extern void ptclput_init(void);
extern void ptclput_free(void);
extern void ptclput_reset(void);
extern int ptclput_add_pair(const void *, const void *);
extern s32 ptclput_add_entry(void *);
extern f32 get_perspective_tan(void);
extern void fn_1_A8E78(const char *);
extern void GXCopyTex(void *, u8);
extern void fn_8006E294(void *);
extern void fn_8006E2B0(Vec3 *, Vec3 *);
extern void fn_8006EDBC(void *, void *, s16 *, s16 *);
extern void fn_8006EF10(void *, s16 *, s16 *);
extern void fn_8006F3E4(s16 *, s16 *, s16 *);
extern void fn_8006F9A4(f32, Vec3 *, Vec3 *, void *);
extern void fn_8006FA24(void *, void *, void *, f32);
extern void fn_800738E0(s32, s32, s32);
extern void fn_80073A58(int, void *, s8);
extern void fn_80073B50(u32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_80074300(u16, u16, u16, u16);
extern void fn_80074438(u16, u16, u32, u32);
extern f32 lbl_8006D188(s32);
extern void lbl_8006D1B8(s16,void *);
extern s16 lbl_8006D24C(f32, f32);
extern void lbl_8006D5A4(void *, void *, void *, f32);
extern void lbl_8006D5F0(void *, void *, f32);
extern void lbl_8006D7B0(void);
extern void lbl_8006D848(f32);
extern void lbl_8006D8D8(s16);
extern void lbl_8006D95C(s32);
extern u32 lbl_8006DA50(void);
extern void lbl_8006DF44(void);
extern void lbl_8006DFD8(void *);
#include "dol/boot_picture.h"
extern u32 lbl_801A63C0;
#include "game/game_main.h"
#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(s16 value);
extern void mathutil_mtxA_rotate_y(s16 value);
extern void mathutil_mtxA_rotate_z(s16 value);
extern void u_gxutil_upload_some_mtx(void *matrix, s32 id);

void fn_1_584D4(void);
void Effect(void);
void fn_1_58854(void);
void EffectDisp(void);
void EffectDispBefore(void);
void EffectDispAfter(void);
s16 fn_1_58F50(const void *source);
s16 fn_1_59078(EffectObject *arg0);
void fn_1_591A0(s32 id);
void fn_1_59290(void);
void fn_1_5942C(void *effect);
void fn_1_5944C(void *effect);
void fn_1_5946C(void *effect);
void fn_1_5948C(void *effect);
void fn_1_594AC(void *effect);
void fn_1_594CC(void *effect);
void fn_1_594EC(void);
void fn_1_594F0(void);
void fn_1_594F4(void);
void fn_1_594F8(void);
void fn_1_594FC(void);
void fn_1_59500(void);
void fn_1_59504(void);
void fn_1_59508(void);
void fn_1_5950C(void);
void fn_1_59510(void);
void fn_1_59514(void *obj);
void fn_1_5962C(EffectObject *self);
void fn_1_59770(EffectObject *effect);
void fn_1_59A70(void);
void fn_1_59A74(EffectObject *arg0);
void fn_1_59B00(EffectObject *effect);
void fn_1_59B90(EffectObject *arg0);
void fn_1_59CC4(void);
void fn_1_59CC8(EffectObject *arg0);
void fn_1_59D54(EffectObject *effect);
void fn_1_59EE4(EffectObject *effect);
void fn_1_5A8CC(void);
void fn_1_5A8D0(EffectObject *data);
void fn_1_5A8DC(EffectObject *arg0);
void fn_1_5ABC4(void);
void fn_1_5ABC8(void);
void fn_1_5ABCC(EffectObject *out);
void fn_1_5AC48(EffectObject *effect);
void fn_1_5AF28(EffectObject *arg0);
void fn_1_5B074(void);
void fn_1_5B078(EffectObject *out);
void fn_1_5B188(EffectObject *p);
void fn_1_5B30C(EffectObject *arg0);
void fn_1_5B3CC(void);
void fn_1_5B3D0(EffectObject *arg0);
void fn_1_5B450(EffectObject *arg0);
void fn_1_5B578(EffectObject *p);
void fn_1_5B6F0(void);
void fn_1_5B6F4(EffectObject *obj);
void fn_1_5B780(EffectObject *effect);
void fn_1_5B7F8(EffectObject *e);
void fn_1_5BF6C(void);
void fn_1_5BF70(EffectObject *arg0);
void fn_1_5BFF0(EffectObject *arg0);
void fn_1_5C058(EffectObject *arg0);
void fn_1_5C780(void);
void fn_1_5C784(EffectObject *self);
void fn_1_5C83C(EffectObject *self);
void fn_1_5CA00(EffectObject *arg0);
void fn_1_5D010(void);
void fn_1_5D014(EffectObject *obj);
void fn_1_5D020(EffectObject *p);
void fn_1_5D1B8(EffectObject *self);
void fn_1_5D374(void);
void fn_1_5D378(EffectObject *self);
void fn_1_5D4FC(void);
void fn_1_5D500(EffectObject *arg0);
void fn_1_5D718(EffectObject *self);
void fn_1_5D88C(EffectObject *self);
void fn_1_5D918(void);
void fn_1_5D91C(EffectObject *obj);
void fn_1_5DFA4(EffectObject *effect);
void fn_1_5E3C4(EffectObject *arg0);
void fn_1_5E4D8(EffectObject *arg0);
void fn_1_5EB08(EffectObject *object);
void fn_1_5EB98(struct fn_1_5EB98_Arg0 *arg0, u32 arg1, u32 arg2);
void fn_1_5F5C4(void);
void fn_1_5F5C8(EffectObject *arg0);
void fn_1_5F654(EffectObject *effect);
void fn_1_5F9B8(EffectObject *effect);
void fn_1_5FE24(void);
void fn_1_5FE28(void);
void fn_1_5FE2C(void);
void fn_1_5FE30(EffectObject *object);
void fn_1_5FEBC(fn_1_5FEBC_EffectObject *object);
void fn_1_5FFAC(void);
void fn_1_5FFB0(EffectObject *p);
void fn_1_60170(EffectObject *object);
void fn_1_601B4(EffectObject *effect);
void fn_1_6028C(EffectObject *effect);
void fn_1_60734(EffectObject *effect);
void fn_1_60880(EffectObject *obj);
void fn_1_60B80(EffectObject *obj, u32 lab_unused0, u32 lab_unused1, u32 lab_unused2);
void fn_1_60C70(void);
void fn_1_60C74(EffectObject *effect);
void fn_1_60C84(void);
void fn_1_60C88(EffectObject *this);
void fn_1_60D54(fn_1_60D54_Obj *arg0);
void fn_1_60F7C(void);
void fn_1_60F80(void);
void fn_1_60F84(EffectObject *obj);
void fn_1_61070(EffectObject *self);
void fn_1_611EC(EffectObject *p, u32 unused1, u32 unused2, u32 unused3);
void fn_1_61370(EffectObject *p);
void fn_1_61640(EffectObject *object);
void fn_1_61760(EffectObject *object);
void fn_1_617A4(EffectObject *object);
void fn_1_618B8(EffectObject *p);
void fn_1_619E4(EffectObject *obj);
void fn_1_61C84(void);
void fn_1_61C88(void *effect);
void fn_1_61CA8(void *effect);
void fn_1_61CC8(void *effect);
void fn_1_61CE8(void *effect);
void fn_1_620C4(void *effect);
void fn_1_620C8(void *arg0);
void fn_1_62360(void *arg0);
void fn_1_62794(void *arg0);
void fn_1_62AF8(EffectObject *obj);
void fn_1_62C84(EffectObject *p);
void fn_1_62E9C(EffectObject *e);
void fn_1_6312C(void);
void fn_1_63130(EffectObject *obj);
void fn_1_6313C(EffectObject *p);
void fn_1_632D4(EffectObject *obj);
void fn_1_633BC(void);
void fn_1_633C0(EffectObject *obj);
void fn_1_63514(void);
void fn_1_63518(Effect_63518_63518 *effect);
void fn_1_635BC(EffectObject *e);
void fn_1_63858(EffectObject *object);
void fn_1_638E8(struct fn_1_638E8_Arg0 *arg0);
void fn_1_64098(EffectObject *object);
void fn_1_640A4(u8 *arg0);
void fn_1_642E8(EffectObject *self);
void fn_1_64388(ArgObj *arg0);
void fn_1_645C8(void);
void fn_1_645CC(void);
void fn_1_645D0(void);
void fn_1_645D4(EffectObject *arg0);
void fn_1_64760(EffectObject *self);
void fn_1_648D4(void);
void fn_1_648D8(void);
void fn_1_648DC(EffectObject *effect);
void fn_1_64E1C(EffectObject *);
void fn_1_64F2C(EffectObject *obj);
void fn_1_64FB8(void *arg0);
void fn_1_65268(EffectObject *object);
void fn_1_652F4(fn_1_652F4_Effect *effect);
void fn_1_65420(void);
void fn_1_65424(EffectObject *object);
void fn_1_654B0(EffectObject *p);
void fn_1_656C8(EffectObject *object);
void fn_1_65748(fn_1_65748_Event *event);
void fn_1_65AAC(void);
void fn_1_65AB0(EffectObject *obj);
void fn_1_65B58(void);
void fn_1_65B5C(EffectObject *p);
void fn_1_65CDC(EffectObject *self);
void fn_1_65E58(EffectObject *effect);
void fn_1_65E88(void);
void fn_1_65E8C(EffectObject *eff);
void fn_1_660EC(EffectObject *this);
void fn_1_66254(EffectObject *output);
void fn_1_662D4(void);
void fn_1_662D8(EffectObject *arg0);
void fn_1_67294(EffectObject *arg0);
void fn_1_67414(EffectObject *arg0);
void fn_1_6742C(void);
void fn_1_67430(EffectObject *p);
void fn_1_6755C(EffectObject *obj);
void fn_1_6766C(EffectObject *object);
void fn_1_6767C(void);
void fn_1_67680(void *arg0);
void fn_1_67D0C(EffectObject *arg0);
void fn_1_67E94(u8 *object);
void fn_1_67F20(EffectObject *obj);
void fn_1_68054(EffectObject *effect);
void fn_1_680F4(void);

/* effect.c .data, retail order (1C698..1D628 before the first function) */
u32 lbl_1_data_1C698[372] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28,
    29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54,
    55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80,
    81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105,
    106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126,
    127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147,
    148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168,
    169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189,
    190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210,
    211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231,
    232, 233, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 0, 23, 26,
    27, 28, 29, 30, 31, 32, 33, 34, 24, 25, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
    51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76,
    77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101,
    102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122,
    123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136
};
Obj_1_data_1CC74_Target lbl_1_data_1CC68 = {0.0f, -1.0f, 0.0f};
Obj_1_data_1CC74_Target *lbl_1_data_1CC74 = &lbl_1_data_1CC68;
char *lbl_1_data_1D0C8[68] = {
    "ET_COLI_PARTICLE", "ET_CAR_EFFECT", "ET_DRIFT_PTCL", "ET_CARSTAB_SRIP01", "ET_CAR_COLIP",
    "ET_CAR_THUNDER01", "ET_ROCKET_START_E3SCN", "ET_RSTART_E3SCN_PTCL", "ET_RSTART_E3SCN_PTCLFRAG",
    "ET_RSTART_E3SCN_RING", "ET_CAR_FRONT_THUNDER", "ET_CAR_FRONT_THUNDER_OUT", "ET_CAR_BELT",
    "ET_CAR_SMOKE", "ET_CAR_REPAIR", "ET_CAR_SPARK", "ET_CAR_THUNDER02", "ET_CAR_THUNDER03",
    "ET_CAR_EMERGENCY", "ET_BG_THUNDER01", "ET_CAR_LEAF", "ET_CAR_HITMARK", "ET_CAR_HITMARK2",
    "ET_CAR_TURBO_END", "ET_CAR_JUMP_PTCL", "ET_HBOARD_PLANE", "ET_CAR_WATER", "ET_CAR_WATER_SMOKE",
    "ET_CAR_SPIN_ATK", "ET_CAR_BREAK_SMOKE", "ET_CAR_BREAK_START_PTCL", "ET_CAR_BREAK_PTCL",
    "ET_CAR_BREAK_BALL", "ET_CAR_BREAK_BALL_BOMB", "ET_CAR_BOMB_FIRE", "ET_CAR_BOMB_MISSILE",
    "ET_CAR_BOMB_MISSILE_SMOKE", "ET_CAR_UFO", "ET_CAR_BOMB_CTRL", "ET_CAR_DIRT", "ET_DMY001", "ET_DMY002",
    "ET_DMY003", "ET_DMY004", "ET_TMP001", "ET_TMP002", "ET_TMP003", "ET_TMP004", "ET_TMP005", "ET_TMP006",
    "ET_TMP007", "ET_TMP008", "ET_TMP009", "ET_TMP010", "ET_TMP011", "ET_TMP012", "ET_TMP013", "ET_TMP014",
    "ET_TMP015", "ET_TMP016", "ET_TMP017", "ET_TMP018", "ET_TMP019", "ET_TMP020", "ET_TMP021", "ET_TMP022",
    "ET_TMP023", "ET_TMP024"
};
typedef void (*EffectHandler)(void *);
EffectHandler lbl_1_data_1D1D8[69] = {
    (EffectHandler)fn_1_59504, (EffectHandler)fn_1_5942C, (EffectHandler)fn_1_59514,
    (EffectHandler)fn_1_59A74, (EffectHandler)fn_1_594AC, (EffectHandler)fn_1_59CC8,
    (EffectHandler)fn_1_5A8D0, (EffectHandler)fn_1_5ABCC, (EffectHandler)fn_1_5B078,
    (EffectHandler)fn_1_5B3D0, (EffectHandler)fn_1_5B6F4, (EffectHandler)fn_1_5BF70,
    (EffectHandler)fn_1_5C784, (EffectHandler)fn_1_5D014, (EffectHandler)fn_1_5D378,
    (EffectHandler)fn_1_5D88C, (EffectHandler)fn_1_5E3C4, (EffectHandler)fn_1_5F5C8,
    (EffectHandler)fn_1_5FE28, (EffectHandler)fn_1_5FFB0, (EffectHandler)fn_1_60734,
    (EffectHandler)fn_1_60C74, (EffectHandler)fn_1_60F7C, (EffectHandler)fn_1_611EC,
    (EffectHandler)fn_1_617A4, (EffectHandler)fn_1_61C88, (EffectHandler)fn_1_62AF8,
    (EffectHandler)fn_1_63130, (EffectHandler)fn_1_633C0, (EffectHandler)fn_1_64098,
    (EffectHandler)fn_1_645CC, (EffectHandler)fn_1_648D4, (EffectHandler)fn_1_64F2C,
    (EffectHandler)fn_1_65424, (EffectHandler)fn_1_65AB0, (EffectHandler)fn_1_6766C,
    (EffectHandler)fn_1_67E94, (EffectHandler)fn_1_65E58, (EffectHandler)fn_1_66254,
    (EffectHandler)fn_1_67414, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4,
    (EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F4, NULL
};
EffectHandler lbl_1_data_1D2EC[69] = {
    (EffectHandler)fn_1_59508, (EffectHandler)fn_1_5944C, (EffectHandler)fn_1_5962C,
    (EffectHandler)fn_1_59B00, (EffectHandler)fn_1_594CC, (EffectHandler)fn_1_59D54,
    (EffectHandler)fn_1_5A8DC, (EffectHandler)fn_1_5AC48, (EffectHandler)fn_1_5B188,
    (EffectHandler)fn_1_5B450, (EffectHandler)fn_1_5B780, (EffectHandler)fn_1_5BFF0,
    (EffectHandler)fn_1_5C83C, (EffectHandler)fn_1_5D020, (EffectHandler)fn_1_5D500,
    (EffectHandler)fn_1_5D91C, (EffectHandler)fn_1_5E4D8, (EffectHandler)fn_1_5F654,
    (EffectHandler)fn_1_5FE2C, (EffectHandler)fn_1_601B4, (EffectHandler)fn_1_60880,
    (EffectHandler)fn_1_60C88, (EffectHandler)fn_1_60F84, (EffectHandler)fn_1_61370,
    (EffectHandler)fn_1_618B8, (EffectHandler)fn_1_61CA8, (EffectHandler)fn_1_62C84,
    (EffectHandler)fn_1_6313C, (EffectHandler)fn_1_635BC, (EffectHandler)fn_1_640A4,
    (EffectHandler)fn_1_645D4, (EffectHandler)fn_1_648DC, (EffectHandler)fn_1_64FB8,
    (EffectHandler)fn_1_654B0, (EffectHandler)fn_1_65B5C, (EffectHandler)fn_1_67680,
    (EffectHandler)fn_1_67F20, (EffectHandler)fn_1_65E8C, (EffectHandler)fn_1_662D8,
    (EffectHandler)fn_1_67430, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8,
    (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594F8, NULL
};
EffectHandler lbl_1_data_1D400[69] = {
    (EffectHandler)fn_1_5950C, (EffectHandler)fn_1_5946C, (EffectHandler)fn_1_59770,
    (EffectHandler)fn_1_59B90, (EffectHandler)fn_1_594EC, (EffectHandler)fn_1_59EE4,
    (EffectHandler)fn_1_5ABC4, (EffectHandler)fn_1_5AF28, (EffectHandler)fn_1_5B30C,
    (EffectHandler)fn_1_5B578, (EffectHandler)fn_1_5B7F8, (EffectHandler)fn_1_5C058,
    (EffectHandler)fn_1_5CA00, (EffectHandler)fn_1_5D1B8, (EffectHandler)fn_1_5D718,
    (EffectHandler)fn_1_5DFA4, (EffectHandler)fn_1_5EB08, (EffectHandler)fn_1_5F9B8,
    (EffectHandler)fn_1_5FE30, (EffectHandler)fn_1_6028C, (EffectHandler)fn_1_60B80,
    (EffectHandler)fn_1_60D54, (EffectHandler)fn_1_61070, (EffectHandler)fn_1_61640,
    (EffectHandler)fn_1_619E4, (EffectHandler)fn_1_61CC8, (EffectHandler)fn_1_62E9C,
    (EffectHandler)fn_1_632D4, (EffectHandler)fn_1_63858, (EffectHandler)fn_1_642E8,
    (EffectHandler)fn_1_64760, (EffectHandler)fn_1_64E1C, (EffectHandler)fn_1_65268,
    (EffectHandler)fn_1_656C8, (EffectHandler)fn_1_65CDC, (EffectHandler)fn_1_67D0C,
    (EffectHandler)fn_1_68054, (EffectHandler)fn_1_660EC, (EffectHandler)fn_1_67294,
    (EffectHandler)fn_1_6755C, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC,
    (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_594FC, NULL
};
EffectHandler lbl_1_data_1D514[69] = {
    (EffectHandler)fn_1_59510, (EffectHandler)fn_1_5948C, (EffectHandler)fn_1_59A70,
    (EffectHandler)fn_1_59CC4, (EffectHandler)fn_1_594F0, (EffectHandler)fn_1_5A8CC,
    (EffectHandler)fn_1_5ABC8, (EffectHandler)fn_1_5B074, (EffectHandler)fn_1_5B3CC,
    (EffectHandler)fn_1_5B6F0, (EffectHandler)fn_1_5BF6C, (EffectHandler)fn_1_5C780,
    (EffectHandler)fn_1_5D010, (EffectHandler)fn_1_5D374, (EffectHandler)fn_1_5D4FC,
    (EffectHandler)fn_1_5D918, (EffectHandler)fn_1_5F5C4, (EffectHandler)fn_1_5FE24,
    (EffectHandler)fn_1_5FFAC, (EffectHandler)fn_1_60170, (EffectHandler)fn_1_60C70,
    (EffectHandler)fn_1_60C84, (EffectHandler)fn_1_60F80, (EffectHandler)fn_1_61760,
    (EffectHandler)fn_1_61C84, (EffectHandler)fn_1_61CE8, (EffectHandler)fn_1_6312C,
    (EffectHandler)fn_1_633BC, (EffectHandler)fn_1_63514, (EffectHandler)fn_1_645C8,
    (EffectHandler)fn_1_645D0, (EffectHandler)fn_1_648D8, (EffectHandler)fn_1_65420,
    (EffectHandler)fn_1_65AAC, (EffectHandler)fn_1_65B58, (EffectHandler)fn_1_6767C,
    (EffectHandler)fn_1_680F4, (EffectHandler)fn_1_65E88, (EffectHandler)fn_1_662D4,
    (EffectHandler)fn_1_6742C, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500,
    (EffectHandler)fn_1_59500, (EffectHandler)fn_1_59500, NULL
};
u32 lbl_1_data_1D628 = 1;

/* effect.c .bss, retail order */
EffectObject *lbl_1_bss_6C848;
EffectObject *lbl_1_bss_6C84C;
s16 lbl_1_bss_6C850;
s32 lbl_1_bss_6C854;
s32 lbl_1_bss_6C858;
s32 lbl_1_bss_6C85C;
s32 lbl_1_bss_6C860;
u32 lbl_1_bss_6C864;
u32 lbl_1_bss_6C868;
s32 lbl_1_bss_6C86C;
s32 lbl_1_bss_6C870;


/* One step of the shared linear congruential generator: 15 random bits (the inlined form of fn_1_584AC). */
static inline u16 effect_rand_step(void) {
    return ((lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 0x3039) >> 16) & 0x7FFF;
}

/* The squared length of v. */
static inline f32 effect_len_sq(Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

/* fzgx:begin fn_1_584AC */
u16 fn_1_584AC(void) {
    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
    return (lbl_1_data_1D628 >> 16) & 0x7FFF;
}
/* fzgx:end fn_1_584AC */

/* fzgx:begin fn_1_584D4 */
void fn_1_584D4(void) {
    s32 id;
    s32 count;
    EffectObject *entry;

    lbl_1_bss_6C848 = fn_1_4630(__OSCurrHeap, sizeof(EffectObject) * 0xbe, "effect.c", 0xc1);
    lbl_1_bss_6C84C = fn_1_4630(__OSCurrHeap, sizeof(EffectObject) * 0xc8, "effect.c", 0xc2);
    entry = lbl_1_bss_6C848;
    lbl_1_bss_6C850 = 0;
    id = 0;
    for (count = 0xbe; count > 0; count--) {
        entry->index = id++;
        entry->serial = -1;
        entry++;
    }
    entry = lbl_1_bss_6C84C;
    id = 0;
    for (count = 0xc8; count > 0; count--) {
        entry->index = id++;
        entry->serial = -1;
        entry++;
    }

    ptclput_init();
    avline_init_pool();
    lbl_1_bss_6C854 = 0;
    lbl_1_bss_6C858 = 0;
}
/* fzgx:end fn_1_584D4 */

/* fzgx:begin Effect */
void Effect(void) {
    s32 count;
    EffectObject *entry;

    if (fn_1_3F0C8() != 0x28) {
        entry = lbl_1_bss_6C848;
        lbl_1_bss_6C85C = 0;
        lbl_1_bss_6C860 = 0;
        lbl_1_bss_6C864 = 0;
        lbl_1_bss_6C868 = 0;
        timer_slot_start(9);
        for (count = 0xbe; count > 0; count--) {
            if (entry->state != 0) {
                entry->timer -= 1;
                if (entry->timer == 0 || entry->state == 3) {
                    lbl_1_data_1D514[entry->type](entry);
                    entry->state = 0;
                } else {
                    entry->prev_pos = entry->pos;
                    lbl_1_data_1D2EC[entry->type](entry);
                }
            }
            entry++;
        }
        entry = lbl_1_bss_6C84C;
        for (count = 0xc8; count > 0; count--) {
            if (entry->state != 0) {
                entry->timer -= 1;
                if (entry->timer == 0 || entry->state == 3) {
                    lbl_1_data_1D514[entry->type](entry);
                    entry->state = 0;
                } else {
                    entry->prev_pos = entry->pos;
                    lbl_1_data_1D2EC[entry->type](entry);
                }
            }
            entry++;
        }
        timer_slot_elapsed_us(9);
    }
}
/* fzgx:end Effect */

/* fzgx:begin fn_1_58854 */
void fn_1_58854(void) {
    s32 count;
    EffectObject *obj;
    s32 index;
    EffectHandler callback;

    ptclput_free();
    avline_free_pool();

    obj = lbl_1_bss_6C848;
    count = 0xbe;
    index = 0;
    while (count > 0) {
        if (obj->state != 0) {
            callback = lbl_1_data_1D514[obj->type];
            callback(obj);
            obj->state = index;
        }
        count--;
        obj = (EffectObject *)((u8 *)obj + 0xe8);
    }

    obj = lbl_1_bss_6C84C;
    count = 0xc8;
    index = 0;
    while (count > 0) {
        if (obj->state != 0) {
            callback = lbl_1_data_1D514[obj->type];
            callback(obj);
            obj->state = index;
        }
        count--;
        obj = (EffectObject *)((u8 *)obj + 0xe8);
    }

    fn_1_46B4(__OSCurrHeap, lbl_1_bss_6C848,
              "effect.c", 0x156);
    fn_1_46B4(__OSCurrHeap, lbl_1_bss_6C84C,
              "effect.c", 0x157);

    lbl_1_bss_6C848 = 0;
    lbl_1_bss_6C84C = 0;
}
/* fzgx:end fn_1_58854 */

/* fzgx:begin EffectDisp */
void EffectDisp(void) {

    u32 value;
    EffectObject *entry;
    s32 count;
    u32 mode;
    u16 mask;
    u32 best;

    timer_slot_start(9);
    if (fn_1_3F164() != 0) {
        lbl_1_data_1D628 = 1;
    }
    ptclput_reset();
    avline_reset_pool();
    mode = fn_1_58C4();
    if (mode >= 1 && mode <= 4) {
        mask = 1 << (mode - 1);
    } else {
        mask = 0xffff;
    }

    entry = lbl_1_bss_6C848;
    if ((camera_forward_status() & 0x80000000) == 0) {
        count = 0xbe;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        lbl_1_data_1D400[entry->type](entry);
                    }
                }
            }
            entry++;
            count--;
        }
        entry = lbl_1_bss_6C84C;
        count = 0xc8;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        lbl_1_data_1D400[entry->type](entry);
                    }
                }
            }
            entry++;
            count--;
        }
    } else {
        count = 0xbe;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        if ((entry->flags & 0x08000000) != 0) {
                            lbl_1_data_1D514[entry->type](entry);
                            entry->state = 0;
                        } else {
                            if ((entry->flags & 0x70000000) != 0) {
                                entry->prev_pos = entry->pos;
                            }
                            if (entry->type == 28) {
                                fn_1_63518((Effect_63518_63518 *)entry);
                            }
                            lbl_1_data_1D400[entry->type](entry);
                        }
                    }
                }
            }
            entry++;
            count--;
        }
        entry = lbl_1_bss_6C84C;
        count = 0xc8;
        while (count > 0) {
            if (entry->state != 0) {
                if ((entry->view_mask & mask) != 0) {
                    if ((entry->flags & 0x80000000) == 0) {
                        if ((entry->flags & 0x08000000) != 0) {
                            lbl_1_data_1D514[entry->type](entry);
                            entry->state = 0;
                        } else {
                            if ((entry->flags & 0x70000000) != 0) {
                                entry->prev_pos = entry->pos;
                            }
                            if (entry->type == 28) {
                                fn_1_63518((Effect_63518_63518 *)entry);
                            }
                            lbl_1_data_1D400[entry->type](entry);
                        }
                    }
                }
            }
            entry++;
            count--;
        }
    }

    value = timer_slot_elapsed_us(9);
    best = lbl_1_bss_6C854;
    if (value > best) {
        best = value;
    }
    lbl_1_bss_6C854 = best;
}
/* fzgx:end EffectDisp */

/* fzgx:begin EffectDispBefore */
void EffectDispBefore(void) {
    EffectObject *var_r31;
    s32 var_r30;
    s32 var_r30_2;
    EffectObject *var_r31_2;

    var_r30 = 0xBE;
    var_r31 = lbl_1_bss_6C848;
    do {
        if ((var_r31->type == 0x19) && ((s8) var_r31->state != 0) && ((s32) var_r31->view_mask != 0) && !(var_r31->flags & 0x80000000)) {
            fn_1_620C8(var_r31);
        }
        var_r30 -= 1;
        var_r31 = (EffectObject *)((u8 *)(var_r31) + 0xE8);
    } while (var_r30 > 0);
    var_r30_2 = 0xC8;
    var_r31_2 = lbl_1_bss_6C84C;
    do {
        if ((var_r31_2->type == 0x19) && ((s8) var_r31_2->state != 0) && ((s32) var_r31_2->view_mask != 0) && !(var_r31_2->flags & 0x80000000)) {
            fn_1_620C8(var_r31_2);
        }
        var_r30_2 -= 1;
        var_r31_2 = (EffectObject *)((u8 *)(var_r31_2) + 0xE8);
    } while (var_r30_2 > 0);
}
/* fzgx:end EffectDispBefore */

/* fzgx:begin EffectDispAfter */
void EffectDispAfter(void) {

    s32 count;
    EffectObject *entry;
    u32 max_count;

    if (lbl_1_bss_6C848 != 0) {
        timer_slot_start(9);

        entry = lbl_1_bss_6C848;
        count = 190;
        do {
            if (entry->type == 25 &&
                entry->state != 0 &&
                entry->view_mask != (s16)0 &&
                (entry->flags & ~0x7fffffff) == 0) {
                fn_1_62360(entry);
            }
            count--;
            entry++;
        } while (count > 0);

        entry = lbl_1_bss_6C84C;
        count = 200;
        do {
            if (entry->type == 25 &&
                entry->state != 0 &&
                entry->view_mask != (s16)0 &&
                (entry->flags & ~0x7fffffff) == 0) {
                fn_1_62360(entry);
            }
            count--;
            entry++;
        } while (count > 0);

        count = timer_slot_elapsed_us(9);
        max_count = lbl_1_bss_6C858;
        if (count > max_count) {
            max_count = count;
        }
        lbl_1_bss_6C858 = max_count;
    }
}
/* fzgx:end EffectDispAfter */

/* fzgx:begin fn_1_58E3C */
s16 fn_1_58E3C(const EffectObject *source) {
    s32 i;

    if ((s32)fn_1_3FC58() != 0) {
        return -1;
    }

    {
        EffectObject *scan;
        scan = lbl_1_bss_6C848;
        i = 0;
        for (; i < 0xbe; i++, scan++) {
            if (!scan->state) {
                scan->state = 1;
                /* The shared exit preserves the counted search result. */
                goto slot_found;
            }
        }
        i = -1;
    }
slot_found:
    if (i < 0) {
        return -1;
    }
    {
        EffectObject *entry;
        entry = lbl_1_bss_6C848 + i;
    memcpy(entry, source, 0xe8);
    entry->state = 1;
    entry->index = i;
    lbl_1_data_1D1D8[entry->type](entry);
    entry->serial = lbl_1_bss_6C850;
    lbl_1_bss_6C850++;
    if (lbl_1_bss_6C850 < 0) {
        lbl_1_bss_6C850 = 0;
    }
        return entry->serial;
    }
}
/* fzgx:end fn_1_58E3C */

/* fzgx:begin fn_1_58F50 */
/* Allocate an effect entry, initialize it, and return its sequence number. */

s16 fn_1_58F50(const void *source) {
    EffectObject *entry;
    s32 index;
    u8 *cursor;

    if ((int)fn_1_3FC8C() != 0) {
        return -1;
    }
    if ((int)fn_1_3FC58() != 0) {
        return -1;
    }

    cursor = (u8 *)lbl_1_bss_6C848;
    index = 0;
    for (; index < 0xbe;) {
        if (*(s8 *)cursor == 0) {
            *cursor = 1;
            goto found; /* irreducible split between allocation and failure */
        }
        index++;
        cursor += 0xe8;
    }
    index = -1;
found:
    if (index < 0) {
        return -1;
    }

    entry = lbl_1_bss_6C848 + index;
    memcpy(entry, source, 0xe8);
    entry->state = 1;
    entry->index = index;
    lbl_1_data_1D1D8[entry->type](entry);

    entry->serial = lbl_1_bss_6C850;
    lbl_1_bss_6C850++;
    if (lbl_1_bss_6C850 < 0) {
        lbl_1_bss_6C850 = 0;
    }
    return entry->serial;
}
/* fzgx:end fn_1_58F50 */

/* fzgx:begin fn_1_59078 */
s16 fn_1_59078(EffectObject *arg0) {
    EffectObject *obj;
    s32 i;

    if ((int)fn_1_3FC8C() != 0) {
        return -1;
    }
    if ((int)fn_1_3FC58() != 0) {
        return -1;
    }

    obj = lbl_1_bss_6C84C;
    for (i = 0; i < 0xbe; i++, obj++) {
        if ((s8)obj->state == 0) {
            obj->state = 1;
            // Skip the exhaustion path when a free slot is found.
            goto slot_found;
        }
    }
    i = -1;
slot_found:
    if (i < 0) {
        return -1;
    }

    obj = lbl_1_bss_6C84C + i;
    memcpy(obj, arg0, 0xe8);
    obj->state = 1;
    obj->index = i;
    lbl_1_data_1D1D8[obj->type](obj);
    obj->serial = lbl_1_bss_6C850;
    lbl_1_bss_6C850++;
    if (lbl_1_bss_6C850 < 0) {
        lbl_1_bss_6C850 = 0;
    }
    return obj->serial;
}
/* fzgx:end fn_1_59078 */

/* fzgx:begin fn_1_591A0 */
void fn_1_591A0(s32 id) {
    {
        EffectObject *obj;
        void (**table)(void *);
        s32 count;
        s32 zero;

        obj = lbl_1_bss_6C848;
        table = lbl_1_data_1D514;
        zero = 0;
        for (count = 0xbe; count > 0; count--) {
            if (obj->state && obj->type == id) {
                table[obj->type](obj);
                obj->flags |= (u32)0x8000 << 16;
                obj->state = zero;
            }
            obj++;
        }
    }
    {
        s32 count;
        EffectObject *obj;
        void (**table)(void *);
        s32 zero;

        obj = lbl_1_bss_6C84C;
        table = lbl_1_data_1D514;
        zero = 0;
        for (count = 0xc8; count > 0; count--) {
            if (obj->state && obj->type == id) {
                table[obj->type](obj);
                obj->flags |= (u32)0x8000 << 16;
                obj->state = zero;
            }
            obj++;
        }
    }
}
/* fzgx:end fn_1_591A0 */

/* fzgx:begin fn_1_59290 */
void fn_1_59290(void) {
    EffectObject buffer1;
    EffectObject buffer2;
    int count;
    EffectObject *effect;
    EffectObject *effects;

    effects = lbl_1_bss_6C848;
    effect = effects;
    count = 0xbe;
    for (; count > 0; count--, effect++) {
        if ((s8)effect->state != 0) {
            if (effect->type == 1) {
                fn_80008BEC(&buffer1, 0, sizeof(buffer1));
                buffer1.serial = effect->serial;
                buffer1.state = effect->state;
                buffer1.type = effect->type;
                buffer1.unk_38 = effect->unk_38;
                buffer1.model = effect->model;
                buffer1.view_mask = effect->view_mask;
                buffer1.id = effect->id;
                fn_80008BEC(effect, 0, 0xe8);
                fn_80008BA8(effect, &buffer1, sizeof(buffer1));
            } else if (effect->type != 4) {
                effect->state = 3;
                effect->flags |= (u32)1 << 31;
            }
        }
    }

    effects = lbl_1_bss_6C84C;
    effect = effects;
    count = 0xc8;
    for (; count > 0; count--, effect++) {
        if ((s8)effect->state != 0) {
            if (effect->type == 1) {
                fn_80008BEC(&buffer2, 0, sizeof(buffer2));
                buffer2.serial = effect->serial;
                buffer2.state = effect->state;
                buffer2.type = effect->type;
                buffer2.unk_38 = effect->unk_38;
                buffer2.model = effect->model;
                buffer2.view_mask = effect->view_mask;
                buffer2.id = effect->id;
                fn_80008BEC(effect, 0, 0xe8);
                fn_80008BA8(effect, &buffer2, sizeof(buffer2));
            } else if (effect->type != 4) {
                effect->state = 3;
                effect->flags |= (u32)1 << 31;
            }
        }
    }
}
/* fzgx:end fn_1_59290 */

/* fzgx:begin fn_1_5942C */
// fn_1_5942C: wrapper that calls fn_1_680F8

void fn_1_5942C(void *effect) {
    fn_1_680F8(effect);
}
/* fzgx:end fn_1_5942C */

/* fzgx:begin fn_1_5944C */
void fn_1_5944C(void *effect) {
    fn_1_68284(effect);
}
/* fzgx:end fn_1_5944C */

/* fzgx:begin fn_1_5946C */
void fn_1_5946C(void *effect) {
    fn_1_68B68(effect);
}
/* fzgx:end fn_1_5946C */

/* fzgx:begin fn_1_5948C */
void fn_1_5948C(void *effect) {
    fn_1_68248(effect);
}
/* fzgx:end fn_1_5948C */

/* fzgx:begin fn_1_594AC */
void fn_1_594AC(void *effect) {
    fn_1_69BBC(effect);
}
/* fzgx:end fn_1_594AC */

/* fzgx:begin fn_1_594CC */
void fn_1_594CC(void *effect) {
    fn_1_69BCC(effect);
}
/* fzgx:end fn_1_594CC */

/* fzgx:begin fn_1_594EC */
// fn_1_594EC: empty in retail (single blr).

void fn_1_594EC(void) {
}
/* fzgx:end fn_1_594EC */

/* fzgx:begin fn_1_594F0 */
// fn_1_594F0: empty in retail (single blr).

void fn_1_594F0(void) {
}
/* fzgx:end fn_1_594F0 */

/* fzgx:begin fn_1_594F4 */
// fn_1_594F4: empty in retail (single blr).

void fn_1_594F4(void) {
}
/* fzgx:end fn_1_594F4 */

/* fzgx:begin fn_1_594F8 */
// fn_1_594F8: empty in retail (single blr).

void fn_1_594F8(void) {
}
/* fzgx:end fn_1_594F8 */

/* fzgx:begin fn_1_594FC */
// fn_1_594FC: empty in retail (single blr).

void fn_1_594FC(void) {
}
/* fzgx:end fn_1_594FC */

/* fzgx:begin fn_1_59500 */
// fn_1_59500: empty in retail (single blr).

void fn_1_59500(void) {
}
/* fzgx:end fn_1_59500 */

/* fzgx:begin fn_1_59504 */
EffectHandler lbl_1_data_1D638[4] = {(EffectHandler)fn_1_594F4, (EffectHandler)fn_1_594F8, (EffectHandler)fn_1_594FC, (EffectHandler)fn_1_59500};

// fn_1_59504: empty in retail (single blr).

void fn_1_59504(void) {
}
/* fzgx:end fn_1_59504 */

/* fzgx:begin fn_1_59508 */
// fn_1_59508: empty in retail (single blr).

void fn_1_59508(void) {
}
/* fzgx:end fn_1_59508 */

/* fzgx:begin fn_1_5950C */
// fn_1_5950C: empty in retail (single blr).

void fn_1_5950C(void) {
}
/* fzgx:end fn_1_5950C */

/* fzgx:begin fn_1_59510 */
// fn_1_59510: empty in retail (single blr).

void fn_1_59510(void) {
}
/* fzgx:end fn_1_59510 */

/* fzgx:begin fn_1_59514 */
typedef struct Fn159514Obj {
    u8 pad_00[0x10];
    s32 timer_10;
    u8 pad_14[0x04];
    s16 id_18;
    u8 pad_1A[0x7A];
    f32 unk_94;
    f32 unk_98;
} Fn159514Obj;

void fn_1_59514(void *obj) {
    Fn159514Obj *self = (Fn159514Obj *)obj;
    if (self->timer_10 == 0) {
        u32 s = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
        u32 r;
        lbl_1_data_1D628 = s;
        r = (s >> 16) & 0x7fff;
        self->timer_10 = (s32)(60.0f * (0.1f + (f32)r / 32767.0f));
    }

    {
        f32 t = fn_1_8652C(self->id_18);
        u32 s = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
        u32 r;
        lbl_1_data_1D628 = s;
        r = (s >> 16) & 0x7fff;
        self->unk_94 = 0.05f * ((f32)r / 32767.0f);
        self->unk_98 = (0.07 + t / 20000.0f);
    }
}
/* fzgx:end fn_1_59514 */

/* fzgx:begin fn_1_5962C */
void fn_1_5962C(EffectObject *self) {
    f32 scale;
    s32 t;

    self->prev_pos = self->pos;
    scale = 1.0f - self->unk_94.x;
    self->vel.y += -0.03f;
    self->vel.x *= scale;
    self->vel.y *= scale;
    self->vel.z *= scale;
    self->pos.x += self->vel.x;
    self->pos.y += self->vel.y;
    self->pos.z += self->vel.z;
    self->unk_94.x += (0.05f * (self->unk_94.y - self->unk_94.x));
    self->scale += (0.1f * (self->scale_target - self->scale));
    t = self->timer;
    if (t < 15.0) {
        self->color.x = self->color.x * (1.0f - 1.0f / (t + 1));
        self->color.y = self->color.y * (1.0f - 1.0f / (t + 1));
        self->color.z = self->color.z * (1.0f - 1.0f / (t + 1));
    }
}
/* fzgx:end fn_1_5962C */

/* fzgx:begin fn_1_59770 */
void fn_1_59770(EffectObject *effect)
{
    f32 s;
    f32 ox, oy;
    f32 mtx[3][4];
    fn_1_59770_Sprite sprite;
    Vec3 head;
    Vec3 tail;
    Vec3 mid;
    Vec3 dir;
    s16 rotX;
    s16 rotY;
    f32 size;
    f32 scale;
    f32 len;
    f32 dy;
    void *target;

    target = effect->model;
    fn_1_8636C(effect->id, mtx);
    scale = effect->scale;
    lbl_8006DBAC(lbl_801A66CC->unk_0);
    lbl_8006E1B0(&effect->prev_pos, &tail);
    lbl_8006DCA4();
    lbl_8006E1B0(&effect->pos, &head);
    tail.x = (f64)(1.5 * tail.x) - (f64)(0.5 * head.x);
    tail.y = (f64)(1.5 * tail.y) - (f64)(0.5 * head.y);
    tail.z = (f64)(1.5 * tail.z) - (f64)(0.5 * head.z);
    if (head.z < 0.0f && tail.z < 0.0f) {
        size = effect->scale;
        dir.x = head.x - tail.x;
        dir.y = head.y - tail.y;
        if (0.0f == dir.x && 0.0f == dir.y) {
            lbl_8006E0A4(&effect->pos);
            lbl_8006DC6C(mtx);
            mathutil_mtxA_rotate_x(0x4000);
        } else {
            dir.z = 0.0f;
            lbl_8006D668(&dir);
            s = scale;
            s *= 0.1f;
            ox = dir.x * s;
            oy = dir.y * s;
            head.x = head.x + ox;
            head.y = head.y + oy;
            tail.x = tail.x - ox;
            tail.y = tail.y - oy;
            mid.x = 0.5f * (head.x + tail.x);
            mid.y = 0.5f * (head.y + tail.y);
            mid.z = 0.5f * (head.z + tail.z);
            len = lbl_8006D0B4(mathutil_vec_distance_sq(&head, &tail));
            fn_8006EDBC(&head, &tail, &rotX, &rotY);
            lbl_8006D7DC(&mid);
            mathutil_mtxA_rotate_y(rotY);
            mathutil_mtxA_rotate_x(rotX);
            lbl_8006E15C(1.0f, 1.0f, len / scale);
            mathutil_mtxA_rotate_x(0x4000);
            fn_8006E294(&dir);
            mathutil_mtxA_rotate_y(lbl_8006D24C(dir.x, dir.z));
        }
        memset(&sprite, 0, sizeof(sprite));
        lbl_8006DB74(sprite.mtx);
        sprite.scale = 8.0f * size;
        if ((effect->flags >> 14) & 1) {
            sprite.scale = sprite.scale / 2.0f;
        }
        sprite.r = 255.0f * effect->color.x;
        sprite.g = 255.0f * effect->color.y;
        sprite.b = 255.0f * effect->color.z;
        sprite.a = 0xff;
        ptclput_add_pair(&sprite, target);
    }
}

#undef GAME_VEC3_H
/* fzgx:end fn_1_59770 */

/* fzgx:begin fn_1_59A70 */
// fn_1_59A70: empty in retail (single blr).

void fn_1_59A70(void) {
}
/* fzgx:end fn_1_59A70 */

/* fzgx:begin fn_1_59A74 */
void fn_1_59A74(EffectObject *arg0) {
    u32 v0;
    f32 v1;
    f32 v2;
    f32 v3;
    f32 v4;

    arg0->view_mask = (0x10000 - 1);
    v0 = ((lbl_1_data_1D628 * (0x41C60000 + 20077)) + 12345);
    lbl_1_data_1D628 = v0;
    v1 = ((v0 >> 16) & 0x7FFF);
    v2 = v1 / 32767.0f;
    v3 = 0.5f * v2;
    v4 = 0.1f + v3;
    arg0->timer = (s32)(60.0f * v4);
}
/* fzgx:end fn_1_59A74 */

/* fzgx:begin fn_1_59B00 */
void fn_1_59B00(EffectObject *effect) {
    if (effect->timer < 15.0f) {
        effect->scale = effect->scale * (1.0f - 1.0f / (effect->timer + 1));
    } else {
        f32 delta = (effect->scale_target - effect->scale) * 0.2f;

        effect->scale += delta;
    }
}
/* fzgx:end fn_1_59B00 */

/* fzgx:begin fn_1_59B90 */
#include "mathutil_lc.h"
void fn_1_59B90(EffectObject *arg0) {
    NodeObj *r;
    Mtx pos;
    Vec3 dir;
    f32 x, y, z;
    f32 len;
    f32 t;

    r = EFFECT_MODEL(EFFECT_MODEL_18);
    lbl_8006D9D8(&arg0->pos);
    mathutil_mtxA_rotate_y(arg0->rot.y);
    mathutil_mtxA_rotate_x(arg0->rot.x);
    lbl_8006E14C(arg0->scale / r->f14);
    if (test_sphere_in_frustum(&r->v8, arg0->scale) != 0) {
        psvec_set(&dir, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        lbl_8006DB74(&pos);
        x = dir.x;
        y = dir.y;
        z = dir.z;
        len = lbl_8006D0B4(mathutil_sum_of_sq_3(x, y, z));
        t = (len - 0.1f) / len;
        lbl_8006D848(t);
        lbl_8006DFC4(&pos);
        fn_1_56000(1, 3, 0);
        u_gxutil_upload_some_mtx(lbl_801A6D00->mtxA, 0);
        fn_1_556B8(r);
        fn_1_56000(1, 3, 1);
    }
}
/* fzgx:end fn_1_59B90 */

/* fzgx:begin fn_1_59CC4 */
// fn_1_59CC4: empty in retail (single blr).

void fn_1_59CC4(void) {
}
/* fzgx:end fn_1_59CC4 */

/* fzgx:begin fn_1_59CC8 */
/* +0x0 = 60.0f */

/* placeholder, replaced below */

void fn_1_59CC8(EffectObject *arg0) {
    if (arg0->timer == 0) {
        u32 seed = (0x41C64E6D * lbl_1_data_1D628) + 0x3039;

        f32 value;
        f32 scaled;

        lbl_1_data_1D628 = seed;
        value = ((seed >> 16) & 0x7FFF);
        scaled = 0.25f * (value / 32767.0f);
        arg0->timer = (60.0f * (0.08f + scaled));
    }
}
/* fzgx:end fn_1_59CC8 */

/* fzgx:begin fn_1_59D54 */
void fn_1_59D54(EffectObject *effect) {
    f32 coords[3];
    f32 dz, dy, dx, dist;

    effect->vel.x *= 0.98f;
    effect->vel.y *= 0.98f;
    effect->vel.z *= 0.98f;
    effect->pos.x += effect->vel.x;
    effect->pos.y += effect->vel.y;
    effect->pos.z += effect->vel.z;

    effect->unk_A0.x *= 0.99f;
    effect->unk_A0.y *= 0.99f;
    effect->unk_A0.z *= 0.99f;
    effect->unk_94.x += effect->unk_A0.x;
    effect->unk_94.y += effect->unk_A0.y;
    effect->unk_94.z += effect->unk_A0.z;

    effect->unk_B4 = 0.5f * effect->timer;

    fn_1_862D4(effect->id, coords);

    dist = lbl_8006D0B4(mathutil_vec_distance_sq((Vec3 *)coords, (Vec3 *)&effect->pos.x));

    if (dist > 40.0f) {
        effect->state = 3;
    } else if (dist > 20.0f) {
        effect->unk_B4 *= 0.05f * (dist - 20.0f);
    }
}
/* fzgx:end fn_1_59D54 */

/* fzgx:begin fn_1_59EE4 */
static BackgroundCurveKey lbl_1_data_1D648[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey lbl_1_data_1D670[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey lbl_1_data_1D698[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};

static inline f32 fn_1_59EE4_vec_len(Vec3 *v) {
    return lbl_8006D0B4(mathutil_sum_of_sq_3(v->x, v->y, v->z));
}

static inline f32 fn_1_59EE4_jitter(f32 amount) {
    return amount * ((fn_1_584AC() / 32767.0f) - 0.5f);
}

static inline void fn_1_59EE4_to_color(Fn59EE4Color *c, Vec3 *v) {
    c->r = __OSf32tou8(v->x);
    c->g = __OSf32tou8(v->y);
    c->b = __OSf32tou8(v->z);
    c->a = 255;
}

#define FN_1_59EE4_CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void fn_1_59EE4(EffectObject *effect) {
    Fn59EE4Vertex verts[12];
    Vec3 pts[2];
    Fn59EE4Glow glow;
    Vec3 target;
    Vec3 delta;
    Vec3 mid;
    Vec3 prev;
    Vec3 cur;
    Vec3 start;
    f32 radii[2];
    Fn59EE4Color color;
    f32 dist;
    f32 len;
    f32 k;
    f32 bright;
    f32 bend;
    f32 scale;
    f32 t;
    f32 step;
    f32 size;
    f32 spark;
    f32 depth;
    f32 radius;
    Vec3 *w;
    s32 i;
    Fn59EE4Vertex *out;
    s32 n;
    s16 count;

    if (((Fn59EE4Racer *)fn_1_868C0(effect->id))->mode >= 5) {
        Fn59EE4Owner *owner = fn_1_86254(effect->id);
        if ((s8)owner->camera == -1 || fn_1_6EC0(owner->camera) == 0 ||
            camera_get_entry_field_0xa4(owner->camera) != 0) {
            return;
        }
    }

    fn_1_862D4(effect->id, &target);
    pts[1] = target;
    pts[0] = effect->pos;
    psvec_sub(&pts[1], &pts[0], &delta);
    mid = delta;
    dist = fn_1_59EE4_vec_len(&delta);
    len = dist;
    if (dist > 1.5f) {
        len -= 1.5f;
        k = (dist - 1.5f) / dist;
        psvec_scale(&mid, k, &mid);
    }
    len *= 0.5f;
    psvec_scale_add(&pts[0], &mid, 0.5f, &mid);
    lbl_8006DCA4();
    if (test_sphere_in_frustum(&mid, len) == 0) {
        return;
    }

    psvec_scale(&delta, 1.5f / dist, &lbl_801A66CC->scratchVec);
    psvec_sub(&pts[1], &lbl_801A66CC->scratchVec, &pts[1]);

    bright = effect->unk_B4 * (0.45f * effect->unk_B4);
    if (bright > 1.0f) {
        bright = 255.0f;
    } else {
        bright *= 255.0f;
    }
    psvec_scale(&effect->color, bright, &lbl_801A66CC->scratchVec);
    fn_1_59EE4_to_color(&color, &lbl_801A66CC->scratchVec);

    scale = effect->unk_B4;
    psvec_sub(&effect->unk_94, &target, &lbl_801A66CC->scratchVec);
    bend = -2.0f * scale;
    lbl_8006D5F0(&lbl_801A66CC->scratchVec, &lbl_801A66CC->scratchVec, 1.0f + scale);

    lbl_1_data_1D648[0].value = pts[1].x;
    lbl_1_data_1D648[0].tanOut = lbl_1_data_1D648[0].tanIn = lbl_801A66CC->scratchVec.x;
    lbl_1_data_1D648[1].value = pts[0].x;
    lbl_1_data_1D648[1].tanOut = lbl_1_data_1D648[1].tanIn = effect->dir.x * bend;
    lbl_1_data_1D670[0].value = pts[1].y;
    lbl_1_data_1D670[0].tanOut = lbl_1_data_1D670[0].tanIn = lbl_801A66CC->scratchVec.y;
    lbl_1_data_1D670[1].value = pts[0].y;
    lbl_1_data_1D670[1].tanOut = lbl_1_data_1D670[1].tanIn = effect->dir.y * bend;
    lbl_1_data_1D698[0].value = pts[1].z;
    lbl_1_data_1D698[0].tanOut = lbl_1_data_1D698[0].tanIn = lbl_801A66CC->scratchVec.z;
    lbl_1_data_1D698[1].value = pts[0].z;
    lbl_1_data_1D698[1].tanOut = lbl_1_data_1D698[1].tanIn = effect->dir.z * bend;

    start = pts[1];
    verts[0].pos = start;
    verts[0].color = color;
    prev = start;
    out = &verts[1];
    step = 1.0f / 12.0f;
    for (i = 5; i > 0; i--) {
        t = 1.0f - ((i + 1) * step);
        cur.x = bg_curve_eval(t, 2, lbl_1_data_1D648);
        cur.y = bg_curve_eval(t, 2, lbl_1_data_1D670);
        cur.z = bg_curve_eval(t, 2, lbl_1_data_1D698);
        {
            Fn59EE4Vertex *v = &out[1];
            v->pos.x = cur.x + fn_1_59EE4_jitter(0.25f);
            v->pos.y = cur.y + fn_1_59EE4_jitter(0.25f);
            v->pos.z = cur.z + fn_1_59EE4_jitter(0.25f);
            v->color = color;
        }
        psvec_add(&cur, &prev, &lbl_801A66CC->scratchVec);
        psvec_scale(&lbl_801A66CC->scratchVec, 0.5f, &lbl_801A66CC->scratchVec);
        w = &lbl_801A66CC->scratchVec;
        out[0].pos.x = w->x + fn_1_59EE4_jitter(0.15f);
        out[0].pos.y = w->y + fn_1_59EE4_jitter(0.15f);
        out[0].pos.z = w->z + fn_1_59EE4_jitter(0.15f);
        out[0].color = color;
        prev = cur;
        out += 2;
    }
    out->pos = pts[0];
    out->color = color;

    n = effect->timer * 2 + 5;
    if (n > effect->unk_AC) {
        n = effect->unk_AC;
    }
    count = n;
    avline_add_buffered(count, 12, verts);

    size = 0.25f * effect->unk_B4;
    spark = 255.0f * ((0.125f + (0.5f * size)) * (1.0f + (fn_1_584AC() / 32767.0f)));
    glow.unk_12 = 0;
    psvec_scale(&effect->color, spark, &lbl_801A66CC->scratchVec);
    fn_1_59EE4_to_color(&glow.color, &lbl_801A66CC->scratchVec);

    depth = get_perspective_tan();
    lbl_8006E1B0(&pts[0], &lbl_801A66CC->scratchVec);
    radii[0] = size * FN_1_59EE4_CLAMP(-0.4f * lbl_801A66CC->scratchVec.z * depth, 0.2f, 1.5f);
    lbl_8006E1B0(&pts[1], &lbl_801A66CC->scratchVec);
    radii[1] = size * FN_1_59EE4_CLAMP(-0.3f * lbl_801A66CC->scratchVec.z * depth, 0.2f, 1.5f);

    for (i = 0; i <= 1; i++) {
        if (i == 1 && ((effect->flags >> 16) & 1)) {
            return;
        }
        if (test_sphere_in_frustum(&pts[i], radii[i])) {
            if ((effect->flags >> 16) & 1) {
                f32 s = fn_1_8652C(effect->id);
                f32 k = FN_1_59EE4_CLAMP(s / 250.0f + (i == 0 ? 0.2f : 0.5f), 1.0f, 2.0f);
                radius = k * radii[i] * (0.6 + (f64)(0.4 * (fn_1_584AC() / 32767.0f)));
            } else {
                radius = radii[i];
            }
            glow.pos = pts[i];
            glow.radius = radius;
            glow.unk_10 = 0;
            ptclput_add_entry(&glow);
        }
    }
}
#undef FN_1_59EE4_CLAMP
/* fzgx:end fn_1_59EE4 */

/* fzgx:begin fn_1_5A8CC */
// fn_1_5A8CC: empty in retail (single blr).

void fn_1_5A8CC(void) {
}
/* fzgx:end fn_1_5A8CC */

/* fzgx:begin fn_1_5A8D0 */
void fn_1_5A8D0(EffectObject *data) {
    data->timer = 2;
}
/* fzgx:end fn_1_5A8D0 */

/* fzgx:begin fn_1_5A8DC */
static inline s32 allocate_5A8DC(void) {
 EffectObject *p = lbl_1_bss_6C848;
 s32 i;
 for (i=0; i<190; i++,p++) {
  if(p->state == 0) { p->state=1; return i; }
 }
 return -1;
}

void fn_1_5A8DC(EffectObject *arg0) {
 Vec3 loc_20;
 Vec3 old;
 Vec3 loc_8;
 EffectObject loc_2C;
 f32 dx,dy,dz;
 s32 i;
 EffectObject *p;
 old = arg0->pos;
 fn_1_8645C(arg0->id, lbl_801A6D00->mtxA);
 lbl_8006E1B0(&arg0->unk_94, &loc_20);
 lbl_8006E1F0(&loc_8, 0.0f, 0.0f, 1.0f);
 dx = loc_20.x-old.x;
 dy = loc_20.y-old.y;
 dz = loc_20.z-old.z;
 arg0->pos = loc_20;
 memset(&loc_2C,0,sizeof(loc_2C));
 loc_2C.id = arg0->id;
 loc_2C.type = 9;
 loc_2C.view_mask = 65535;
 loc_2C.model = EFFECT_MODEL(EFFECT_MODEL_36);
 loc_2C.pos = loc_20;
 loc_2C.unk_94 = arg0->unk_94;
 loc_2C.vel.x = dx;
 loc_2C.vel.y = dy;
 loc_2C.vel.z = dz;
 loc_2C.pos.x -= dx;
 loc_2C.pos.y -= dy;
 loc_2C.pos.z -= dz;
 fn_8006EF10(&loc_8,&loc_2C.rot.x,&loc_2C.rot.y);
 loc_2C.scale = 0.3f;
 lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 12345;
 loc_2C.scale_target = 0.3f + (0.2f * (((lbl_1_data_1D628 >> 16)&0x7FFF) / 32767.0f));
 loc_2C.color = arg0->color;
 if ((s32)fn_1_3FC58() == 0) {
  i = allocate_5A8DC();
  if(i>=0) {
   arg0 = &lbl_1_bss_6C848[i];
   memcpy(arg0,&loc_2C,sizeof(loc_2C));
   ((EffectObject *)arg0)->state=1;
   ((EffectObject *)arg0)->index=i;
   lbl_1_data_1D1D8[((EffectObject *)arg0)->type]((EffectObject *)arg0);
   ((EffectObject *)arg0)->serial=lbl_1_bss_6C850;
   lbl_1_bss_6C850++;
   if(lbl_1_bss_6C850<0) lbl_1_bss_6C850=0;
  }
 }
}
/* fzgx:end fn_1_5A8DC */

/* fzgx:begin fn_1_5ABC4 */
// fn_1_5ABC4: empty in retail (single blr).

void fn_1_5ABC4(void) {
}
/* fzgx:end fn_1_5ABC4 */

/* fzgx:begin fn_1_5ABC8 */
// fn_1_5ABC8: empty in retail (single blr).

void fn_1_5ABC8(void) {
}
/* fzgx:end fn_1_5ABC8 */

/* fzgx:begin fn_1_5ABCC */
void fn_1_5ABCC(EffectObject *out) {
    f32 t;
    f32 scaled;

{
    u32 value;
    value = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
    lbl_1_data_1D628 = value;
    t = ((value >> 16) & 0x7fff);
}
    scaled = (0.25f) * (t / (32767.0f));
    out->timer = ((60.0f) * ((0.25f) + scaled));
}
/* fzgx:end fn_1_5ABCC */

/* fzgx:begin fn_1_5AC48 */
static inline s16 fn_1_5AC48_spawn(void *source) {
    s32 i;

    if ((s32)fn_1_3FC58() != 0) {
        return -1;
    }

    {
        EffectObject *scan;
        scan = lbl_1_bss_6C848;
        i = 0;
        for (; i < 0xbe; i++, scan++) {
            if (!scan->state) {
                scan->state = 1;
                /* Skip the exhaustion path when a free slot is found. */
                goto slot_found;
            }
        }
        i = -1;
    }
slot_found:
    if (i < 0) {
        return -1;
    }
    {
        EffectObject *entry;
        entry = lbl_1_bss_6C848 + i;
        memcpy(entry, source, 0xe8);
        entry->state = 1;
        entry->index = i;
        lbl_1_data_1D1D8[entry->type](entry);
        entry->serial = lbl_1_bss_6C850;
        lbl_1_bss_6C850++;
        if (lbl_1_bss_6C850 < 0) {
            lbl_1_bss_6C850 = 0;
        }
        return entry->serial;
    }
}

/* Linear congruential random value in [0, 1]. */

void fn_1_5AC48(EffectObject *effect) {
    EffectObject spawn;

    effect->vel.y += -0.004f;
    effect->vel.x *= 0.98f;
    effect->vel.y *= 0.98f;
    effect->vel.z *= 0.98f;
    effect->pos.x += effect->vel.x;
    effect->pos.y += effect->vel.y;
    effect->pos.z += effect->vel.z;

    memset(&spawn, 0, 0xe8);
    spawn.id = effect->id;
    spawn.type = 8;
    spawn.view_mask = 0xffff;
    spawn.model = EFFECT_MODEL(EFFECT_MODEL_14);
    spawn.pos = effect->pos;
    spawn.vel.x = 0.5f * effect->vel.x;
    spawn.vel.y = 0.5f * effect->vel.y;
    spawn.vel.z = 0.5f * effect->vel.z;
    spawn.scale = 0.25f * effect->scale;
    spawn.scale_target = effect->scale_target * (0.016666668f * (fn_1_584AC() / 32767.0f));
    spawn.color = effect->color;
    fn_1_5AC48_spawn(&spawn);

    if (effect->timer < 15.0f) {
        effect->scale *= 1.0f - 1.0f / (effect->timer + 1);
    }
}
/* fzgx:end fn_1_5AC48 */

/* fzgx:begin fn_1_5AF28 */
#include "mathutil_lc.h"
void fn_1_5AF28(EffectObject *arg0) {
    NodeObj *r;
    Mtx pos;
    Vec3 dir;
    f32 len;

    r = arg0->model;
    lbl_8006D9D8(&arg0->pos);
    lbl_8006D7B0();
    lbl_8006E14C(arg0->scale / r->f14);
    if (test_sphere_in_frustum(&r->v8, arg0->scale) != 0) {
        psvec_set(&dir, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        len = lbl_8006D0B4(mathutil_sum_of_sq_3(dir.x, dir.y, dir.z));
        if (len > arg0->scale + 0.1f) {
            lbl_8006DB74(&pos);
            lbl_8006D848((len - arg0->scale) / len);
            lbl_8006DFC4(&pos);
        }
        fn_1_5621C(arg0->color.x, arg0->color.y, arg0->color.z, 1.0f);
        fn_1_56000(1, 3, 0);
        fn_1_557C4(r);
        fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
        fn_1_56000(1, 3, 1);
    }
}
/* fzgx:end fn_1_5AF28 */

/* fzgx:begin fn_1_5B074 */
// fn_1_5B074: empty in retail (single blr).

void fn_1_5B074(void) {
}
/* fzgx:end fn_1_5B074 */

/* fzgx:begin fn_1_5B078 */
void fn_1_5B078(EffectObject *out)
{
    u32 rnd;
    u32 n;
    u32 n_2;

    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6Du + 0x3039u;
    rnd = lbl_1_data_1D628;
    n = (rnd >> 16) & 0x7FFFu;
    out->timer = (((n / 32767.0f * 0.1f) + 0.125f) * 60.0f);

    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6Du + 0x3039u;
    rnd = lbl_1_data_1D628;
    n = (rnd >> 16) & 0x7FFFu;
    out->rot.z = ((n / 32767.0f - 0.5f) * 65536.0f);

    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6Du + 0x3039u;
    rnd = lbl_1_data_1D628;
    n_2 = (rnd >> 16) & 0x7FFFu;
    out->rot_vel.z = ((n_2 / 32767.0f - 0.5f) * 4096.0f);

    out->unk_B4 = 0.5f;
}
/* fzgx:end fn_1_5B078 */

/* fzgx:begin fn_1_5B188 */
void fn_1_5B188(EffectObject *p)
{
    f32 d;

    d = 1.0f / (p->timer + 1);
    p->vel.x *= 0.96f;
    p->vel.y *= 0.96f;
    p->vel.z *= 0.96f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    p->rot_vel.z = 0.99f * p->rot_vel.z;
    p->rot.z += p->rot_vel.z;
    p->color.x += (0.05f * (0.4f - p->color.x));
    p->color.y += (0.0505f * (0.4f - p->color.y));
    p->color.z += (0.051f * (0.4f - p->color.z));
    if (p->timer < 15.0f) {
        p->unk_B4 *= 1.0f - d;
        p->scale_target *= 0.95f;
    } else {
        p->unk_B4 += (0.2f * (1.0f - p->unk_B4));
    }
}
/* fzgx:end fn_1_5B188 */

/* fzgx:begin fn_1_5B30C */
void fn_1_5B30C(EffectObject *arg0) {
    NodeObj *v0;
    u32 v1;
    f32 v2;
    u32 t3;
    v0 = arg0->model;
    lbl_8006D9D8(&arg0->pos);
    lbl_8006D7B0();
    lbl_8006E14C((arg0->scale / v0->f14));
    t3 = test_sphere_in_frustum(&v0->v8, arg0->scale);
    v1 = t3;
    if ((s32)t3 != 0) {
    v1 = arg0->rot.z;
    mathutil_mtxA_rotate_z(v1);
    v2 = arg0->color.x;
    fn_1_5621C(v2, arg0->color.y, arg0->color.z, arg0->unk_B4);
    v1 = 1;
    fn_1_56000(v1, 3, 0);
    fn_1_557C4(v0);
    v2 = 1.0f;
    fn_1_5621C(v2, v2, v2, v2);
    v1 = 1;
    fn_1_56000(v1, 3, 1);
    }
}
/* fzgx:end fn_1_5B30C */

/* fzgx:begin fn_1_5B3CC */
// fn_1_5B3CC: empty in retail (single blr).

void fn_1_5B3CC(void) {
}
/* fzgx:end fn_1_5B3CC */

/* fzgx:begin fn_1_5B3D0 */
void fn_1_5B3D0(EffectObject *arg0) {
    u32 next;

    u32 random;
    f32 r;

    next = ((1103515245) * lbl_1_data_1D628) + 12345;
    random = ((next >> 16) & 0x7FFF);
    r = 0.1f * (random / 32767.0f);
    lbl_1_data_1D628 = next;
    arg0->timer = (s32)(60.0f * (0.125f + r));
}
/* fzgx:end fn_1_5B3D0 */

/* fzgx:begin fn_1_5B450 */
void fn_1_5B450(EffectObject *arg0) {
    s32 frame;
    f32 t;

    fn_1_8645C(arg0->id, lbl_801A6D00->mtxA);
    lbl_8006E1B0((u8 *)arg0 + 0x94, (u8 *)arg0 + 0x3c);

    arg0->rot.z += effect_rand_step();
    arg0->scale_target *= 0.95f;
    arg0->scale += arg0->scale_target;

    frame = arg0->timer;
    if (frame < 60.0f) {
        t = 1.0f - 1.0f / (frame + 1);
        arg0->color.x *= t;
        arg0->color.y *= 0.99f * t;
        arg0->color.z *= 0.95f * t;
    }
}
/* fzgx:end fn_1_5B450 */

/* fzgx:begin fn_1_5B578 */
void fn_1_5B578(EffectObject *p)
{
    Obj_1_5B578_Child_T *child;
    f32 d;
    f32 t;
    f32 acc;
    f32 vx;
    f32 vy;
    f32 vz;
    Vec3 v; /* never written: retail reads the frame words as the calls above left them */
    Vec3 *pv = &v;
    Obj_1_5B578_Entity_T *entity;
    u32 debug[12];

    child = p->model;
    t = ((lbl_801A66A0 + p->index) & 1) ? 1.0f : 0.9f;
    lbl_8006D9D8(&p->pos);
    if (test_sphere_in_frustum(&child->vec, p->scale) == 0) {
        return;
    }
    entity = (Obj_1_5B578_Entity_T *)EFFECT_MODEL(EFFECT_MODEL_14);
    lbl_8006D7B0();
    d = p->scale / entity->unk_14;
    lbl_8006E14C(d * t);
    vx = pv->x;
    vy = pv->y;
    vz = pv->z;
    t = lbl_8006D0B4(mathutil_sum_of_sq_3(vx, vy, vz));
    if (t > 0.1f + (2.0f * p->scale)) {
        lbl_8006DB74(debug);
        lbl_8006D848((t - (2.0f * p->scale)) / t);
        lbl_8006DFC4(debug);
    }
    fn_1_56000(1, 3, 0);
    fn_1_5621C(p->color.x, p->color.y, p->color.z, 0.2f);
    fn_1_557C4(entity);
    t = 1.0f;
    fn_1_5621C(t, t, t, t);
    fn_1_56000(1, 3, 1);
}
/* fzgx:end fn_1_5B578 */

/* fzgx:begin fn_1_5B6F0 */
// fn_1_5B6F0: empty in retail (single blr).

void fn_1_5B6F0(void) {
}
/* fzgx:end fn_1_5B6F0 */

/* fzgx:begin fn_1_5B6F4 */
void fn_1_5B6F4(EffectObject *obj) {
    u32 seed = lbl_1_data_1D628 * 1103515245 + 12345;
    f32 r = ((seed >> 16) & 0x7FFF) / 32767.0f;
    f64 d = 10.0 * (r - 3.0);

    lbl_1_data_1D628 = seed;
    obj->timer = (150.0 + d);
    obj->unk_14 = obj->timer - 20;
}
/* fzgx:end fn_1_5B6F4 */

/* fzgx:begin fn_1_5B780 */
void fn_1_5B780(EffectObject *effect) {
    effect->state = 2;
    if (effect->timer <= effect->unk_14) {
        effect->unk_AC += 2;
        if (effect->unk_AC >= 14) {
            effect->unk_AC = 14;
        }
    }
    effect->unk_B4 = 0.5f * effect->timer;
}
/* fzgx:end fn_1_5B780 */

/* fzgx:begin fn_1_5B7F8 */
fn_1_5B7F8_Wave lbl_1_data_1D6C0[14] = {
    {0.0f, 0.0f}, {-0.1f, -0.1f}, {0.1f, -0.38f}, {0.6f, -0.12f}, {0.9f, 0.5f}, {0.97f, 1.0f}, {1.0f, 2.0f},
    {1.01f, 3.0f}, {1.01f, 4.0f}, {1.02f, 6.0f}, {1.02f, 8.0f}, {1.02f, 11.0f}, {1.03f, 13.0f},
    {1.03f, 14.0f}
};


/* lbl_1_data_1D6C0 is a table of (y, z) offsets, 8 bytes per point. */

#define FN_1_5B7F8_WAVE lbl_1_data_1D6C0

static inline void fn_1_5B7F8_transform(void *mtx, Vec3 *out, Vec3 *t, Vec3 *in) {
    f32 x;
    f32 y;
    f32 z;
    Vec3 *dest;
    Vec3 *source;
    lbl_8006DC6C(mtx);
    (dest = out);
    (source = in);
    x = dest->x;
    y = dest->y;
    z = dest->z;
    mtx_set_translate((void *)LC_BASE, x, y, z);
    lbl_8006E1B0(source, dest);
}


void fn_1_5B7F8(EffectObject *e) {
    fn_1_5B7F8_Wave *wave;
    fn_1_5B7F8_Point pts[14];
    int j;
    s32 i;
    fn_1_5B7F8_Point seg[2];
    Vec3 origin;
    Vec3 off;
    fn_1_5B7F8_Color color;
    f32 mtx[3][4];
    f32 t;
    f32 r;
    f32 g;
    f32 b;
    f32 s;
    f32 scale;
    f32 y;

    if (e->timer <= e->unk_14) {
    fn_1_862D4(e->id, &origin);
    fn_1_8636C(e->id, mtx);
    {
    union {
        Vec3 pos;
        f32 xyz[3];
    } position;
    position.pos = origin;
    {
    Vec3 dir = { 0.0f, 0.1f, -2.4f };
    {
        fn_1_5B7F8_transform(mtx, (Vec3 *)position.xyz, &position.pos, &dir);
    }

    t = 0.05f * e->timer;
    if (t > 1.0f) {
        r = (255.0f * e->color.x) + (5.0f * ((fn_1_584AC() / 32767.0f) - 0.5f));
        g = (255.0f * e->color.y) + (5.0f * ((fn_1_584AC() / 32767.0f) - 0.5f));
        b = (255.0f * e->color.z) + (5.0f * ((fn_1_584AC() / 32767.0f) - 0.5f));
    } else {
        r = 255.0f * (e->color.x * t);
        g = 255.0f * (e->color.y * t);
        b = 255.0f * (e->color.z * t);
    }
    color.r = __OSf32tou8(r);
    color.g = __OSf32tou8(g);
    color.b = __OSf32tou8(b);
    color.a = 255;

    i = 2;
    do {
        fn_1_5B7F8_Point *p;
        s32 n;
        wave = FN_1_5B7F8_WAVE;
        ++wave;
        /* The table base is kept separate from the current row. */
        pts[0].pos = position.pos;
        pts[0].color = color;
        dir.x = e->unk_94.x;
        p = pts;
        ++p;
        for (j = 1; j < e->unk_AC; j++, p++) {
            off.x = 0.4 * dir.x;
            s = lbl_8006D188(e->unk_94.y);
            off.z = wave->z;
            y = wave->y;
            y *= s;
            off.y = 1.2 * y;
            if (j == 13) {
                off.z += (f64)(3.0 * (fn_1_584AC() / 32767.0f));
            }
            lbl_8006DC6C(mtx);
            mathutil_mtxA_set_translate((Vec3 *)&position.pos);
            lbl_8006E1B0(&off, &p->pos);
            p->color = color;
            ++wave;
            scale = 0.1 * j;
            p->pos.x += (scale * ((fn_1_584AC() / 32767.0f) - 0.5f));
            p->pos.y += (scale * ((fn_1_584AC() / 32767.0f) - 0.5f));
            p->pos.z += (scale * ((fn_1_584AC() / 32767.0f) - 0.5f));
            dir.x += e->unk_94.x;
        }

        if (e->timer >= 25) {
            n = 10.0f + (18.0f * ((fn_1_584AC() / 32767.0f) - 0.5f));
        } else {
            n = e->timer;
        }
        avline_set_zmode(n);
        avline_set_blend(1, 1, 1, 0);
        lbl_8006DCA4();
        if (e->unk_AC > 4) {
            avline_draw_strip_vtx(e->unk_AC - 3, pts);
            seg[0] = pts[e->unk_AC - 4];
            seg[1] = pts[e->unk_AC - 3];
            n *= 0.7;
            avline_set_zmode(n);
            avline_draw_strip_vtx(2, seg);
            seg[0] = pts[e->unk_AC - 3];
            seg[1] = pts[e->unk_AC - 2];
            n *= 0.5;
            avline_set_zmode(n);
            avline_draw_strip_vtx(2, seg);
            seg[0] = pts[e->unk_AC - 2];
            seg[1] = pts[e->unk_AC - 1];
            n *= 0.5;
            avline_set_zmode(n);
            avline_draw_strip_vtx(2, seg);
        } else {
            avline_draw_strip_vtx(e->unk_AC, pts);
        }
    } while (--i > 0);
    }
    }
    }
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef FN_1_5B7F8_WAVE
/* fzgx:end fn_1_5B7F8 */

/* fzgx:begin fn_1_5BF6C */
// fn_1_5BF6C: empty in retail (single blr).

void fn_1_5BF6C(void) {
}
/* fzgx:end fn_1_5BF6C */

/* fzgx:begin fn_1_5BF70 */
void fn_1_5BF70(EffectObject *arg0) {
    u32 seed;
    f32 normalized;
    f64 value;

    seed = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
    lbl_1_data_1D628 = seed;
    normalized = ((seed >> 16) & 0x7fff) / 32767.0f;
    value = 10.0 * (normalized - 3.0);
    arg0->timer = (value + 50.0);
}
/* fzgx:end fn_1_5BF70 */

/* fzgx:begin fn_1_5BFF0 */
void fn_1_5BFF0(EffectObject *arg0) {
    arg0->state = 2;
    arg0->unk_AC += 2;
    if (arg0->unk_AC >= 15) {
    arg0->unk_AC = 15;
    }
    arg0->unk_B4 = (0.5f * (s32)arg0->timer);
}
/* fzgx:end fn_1_5BFF0 */

/* fzgx:begin fn_1_5C058 */
static const Vec3 lbl_1_rodata_2A50 = {0.0f, 0.1f, -2.4f};

f32 lbl_1_data_1D730[15][2] = {
    {0.0f, 0.0f}, {-0.8f, -0.8f}, {-0.8f, -2.0f}, {0.0f, -3.0f}, {1.0f, -3.5f}, {2.0f, -3.5f}, {4.0f, -3.0f},
    {5.8f, -1.0f}, {6.3f, 0.0f}, {6.8f, 3.0f}, {7.1f, 5.0f}, {7.3f, 8.0f}, {8.0f, 9.7f}, {8.5f, 11.0f},
    {8.8f, 12.0f}
};



static inline void fn5C058TransformVector(Vec3 *out, Vec3 *in) {
    Vec3 *translated = out;
    f32 x, y, z;
    x = translated->x;
    y = translated->y;
    z = translated->z;
    mtx_set_translate((void *)LC_BASE, x, y, z);
    lbl_8006E1B0(in, translated);
}


#define fn5C058Random() ((f32)fn_1_584AC() / 32767.0f)

void fn_1_5C058(EffectObject *arg0) {
    f32 v13, v14, v16;
    u32 color;
    f32 *v25;
    Fn5C058Vertex *tail3;
    Fn5C058Vertex *tail2;
    s32 v24;
    Fn5C058Vertex *v23;
    s32 v42;
    f32 v41;
    Fn5C058Vertex loc_98[15];
    f32 loc_68[3][4];
    Fn5C058Vertex loc_48[2];
    Triple loc_3C;
    Vec3 loc_30;
    Vec3 loc_24;
    Vec3 loc_18;
    u8 loc_14[4];
    f32 v4;
    fn_1_862D4(arg0->id, &loc_3C);
    fn_1_8636C(arg0->id, &loc_68);
    loc_24 = *(Vec3 *)&loc_3C;
    loc_18 = lbl_1_rodata_2A50;
    lbl_8006DC6C(&loc_68);
    fn5C058TransformVector(&loc_24, &loc_18);
    v4 = 0.05f * arg0->timer;
    if (v4 > 1.0f) {
        v13 = (5.0f * (fn5C058Random() - 0.5f)) + (255.0f * arg0->color.x);
        v14 = (5.0f * (fn5C058Random() - 0.5f)) + (255.0f * arg0->color.y);
        v16 = (5.0f * (fn5C058Random() - 0.5f)) + (255.0f * arg0->color.z);
    } else {
        v13 = 255.0f * (arg0->color.x * v4);
        v14 = 255.0f * (arg0->color.y * v4);
        v16 = 255.0f * (arg0->color.z * v4);
    }
    loc_14[0] = __OSf32tou8(v13);
    loc_14[1] = __OSf32tou8(v14);
    loc_14[2] = __OSf32tou8(v16);
    loc_14[3] = 255;
    loc_98[0].pos = loc_24;
    loc_98[0].color = *(u32 *)loc_14;
    loc_18.x = arg0->unk_94.x;
    for (v25 = &lbl_1_data_1D730[1][0], v23 = &loc_98[1], v24 = 1; v24 < arg0->unk_AC; v25 += 2, v24++, v23++) {
        loc_30.x = 0.4 * loc_18.x;
        loc_30.y = v25[0] * lbl_8006D188((s32)arg0->unk_94.y);
        loc_30.z = v25[1];
        if (v24 == 14) {
            loc_30.z = loc_30.z + (f64)(3.0 * fn5C058Random());
        }
        lbl_8006DC6C(&loc_68);
        mathutil_mtxA_set_translate((Vec3 *)&loc_24);
        lbl_8006E1B0(&loc_30, &v23->pos);
        v23->color = *(u32 *)loc_14;
        v41 = 0.1 * v24;
        v23->pos.x += (v41 * (fn5C058Random() - 0.5f));
        v23->pos.y += (v41 * (fn5C058Random() - 0.5f));
        v23->pos.z += (v41 * (fn5C058Random() - 0.5f));
        loc_18.x += arg0->unk_94.x;
    }
    if (arg0->timer >= 10) {
        v42 = (10.0f + (19.0f * (fn5C058Random() - 0.5f)));
    } else {
        v42 = arg0->timer;
    }
    avline_set_zmode(v42);
    avline_set_blend(1, 1, 1, 0);
    lbl_8006DCA4();
    if (arg0->unk_AC > 4) {
        avline_draw_strip_vtx(arg0->unk_AC - 3, loc_98);
        loc_48[0] = loc_98[arg0->unk_AC - 4];
        tail3 = &loc_98[-3];
        loc_48[1] = tail3[arg0->unk_AC];
        v42 *= 0.7;
        avline_set_zmode(v42);
        avline_draw_strip_vtx(2, loc_48);
        loc_48[0] = tail3[arg0->unk_AC];
        tail2 = &loc_98[-2];
        loc_48[1] = tail2[arg0->unk_AC];
        v42 *= 0.5;
        avline_set_zmode(v42);
        avline_draw_strip_vtx(2, loc_48);
        loc_48[0] = tail2[arg0->unk_AC];
        loc_48[1] = loc_98[arg0->unk_AC - 1];
        v42 *= 0.5;
        avline_set_zmode(v42);
        avline_draw_strip_vtx(2, loc_48);
    } else {
        avline_draw_strip_vtx(arg0->unk_AC, loc_98);
    }
}

#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef fn5C058Random
/* fzgx:end fn_1_5C058 */

/* fzgx:begin fn_1_5C780 */
// fn_1_5C780: empty in retail (single blr).

void fn_1_5C780(void) {
}
/* fzgx:end fn_1_5C780 */

/* fzgx:begin fn_1_5C784 */
void fn_1_5C784(EffectObject *self) {
    if (self->timer == 0) {
        u32 value = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
        lbl_1_data_1D628 = value;
        value = (value >> 16) & 0x7FFF;
        self->timer = ((60.0f) * ((0.100000001f) + value / (32767.0f)));
    }
    self->pos = self->unk_94;
    fn_1_8636C(self->id, self->mtx[0]);
}
/* fzgx:end fn_1_5C784 */

/* fzgx:begin fn_1_5C83C */
#define GAME_MAIN_REL_EFFECT_TYPES_H

#define GAME_MAIN_REL_CAR_TEST_TYPES_H

void fn_1_5C83C(EffectObject *self) {
    f32 mtx[12];
    f32 pos[3];
    f32 t;
    s32 age;

    self->state = 2;
    fn_1_862D4(self->id, pos);
    fn_1_8636C(self->id, mtx);

    t = 1.0f - self->drag;
    self->vel.x *= t;
    self->vel.y *= t;
    self->vel.z *= t;
    self->pos.x += self->vel.x;
    self->pos.y += self->vel.y;
    self->pos.z += self->vel.z;

    if (self->unk_B2 != 0) {
        self->unk_94.x += (0.2f * self->vel.x);
        self->unk_94.y += (0.2f * self->vel.y);
        self->unk_94.z += (0.2f * self->vel.z);
    }

    fn_8006FA24(self->mtx, mtx, self->mtx, 0.05f);

    self->drag += (0.05f * (self->drag_target - self->drag));
    self->scale += (0.2f * (self->scale_target - self->scale));

    age = self->timer;
    if (age < 24.0) {
        /* the common factor is CSE'd by the compiler; writing it out per
           component keeps the color load ahead of the literal */
        self->color.x = self->color.x * (1.0f - 1.0f / (age + 1));
        self->color.y = self->color.y * (1.0f - 1.0f / (age + 1));
        self->color.z = self->color.z * (1.0f - 1.0f / (age + 1));
    }
}
#undef GAME_MAIN_REL_EFFECT_TYPES_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end fn_1_5C83C */

/* fzgx:begin fn_1_5CA00 */
static inline void load_car_matrix(EffectObject *car) {
 lbl_8006E0A4(&car->pos);
}

static inline f32 draw_max(f32 a, f32 b) { a = (a > b) ? a : b; return a; }

#define CLAMP255(v) ((v) < 0.0 ? 0.0 : (v) > 255.0 ? 255.0 : (v))

#define COLORS(R) { d.color[0]=(u8)CLAMP255(1.5*(u32)(R)); d.color[1]=(u8)CLAMP255(1.5*(u32)d.color[1]); d.color[2]=(u8)CLAMP255(1.5*(u32)d.color[2]); }

void fn_1_5CA00(EffectObject *arg0) {
 void *model;
 u8 mode;
 u32 *draw_mtx;
 u8 i;
 f32 zero,scale,length,half;
 struct Draw5CA d;
 Vec3 loc_3C,loc_30,mid,diff;
 Triple loc_C;
 s16 ax,ay;
 f32 z,y,x,t;
 fn_1_862D4(arg0->id,&loc_C);
 model=arg0->model;
 lbl_8006DC6C(arg0->mtx);
 x=*(f32 *)((u8 *)&loc_C); y=*(f32 *)((u8 *)&loc_C+4); z=*(f32 *)((u8 *)&loc_C+8);
 mtx_set_translate((void *)LC_BASE, x, y, z);
 lbl_8006E1B0(&arg0->pos,&loc_3C);
 lbl_8006E1B0(&arg0->unk_94,&loc_30);
 lbl_8006DCA4();
 lbl_8006E1B0(&loc_3C,&loc_3C); lbl_8006E1B0(&loc_30,&loc_30);
 if (fn_1_6EC0(fn_1_5910()) && arg0->id==camera_get_mode()) mode=1;
 else if(fn_1_6EC0(fn_1_5910())) mode=2;
 else mode=3;
 memset(&d,0,64);
 scale=arg0->scale;
 d.width=0.7071067690849304f*scale;
 d.color[0]=255.0f*arg0->color.x;
 d.color[1]=255.0f*arg0->color.y;
 d.color[2]=255.0f*arg0->color.z;
 d.color[3]=255;
 d.flags|=2;
 if(mode==1) COLORS(d.color[0]) else COLORS(d.color[0])
 zero=0.0f; half=0.5f;
 draw_mtx=d.mtx;
 for(i=mode;i!=0;i--) {
 t=arg0->unk_B4;
 switch(i) {
 case 4: loc_3C.x-=t;loc_3C.y+=t;loc_30.x-=t;loc_30.y+=t;break;
 case 3: t=2.0f*t;loc_3C.x+=t;loc_30.x+=t;break;
 case 2: t=2.0f*t;loc_3C.y-=t;loc_30.y-=t;break;
 case 1: if(mode==1) {loc_3C.y=loc_3C.y+(2.0f*t);} else {t=2.0f*t;loc_3C.x-=t;loc_30.x-=t;}break;
 }
 diff.x=loc_3C.x-loc_30.x; diff.y=loc_3C.y-loc_30.y;
 if(zero==diff.x && zero==diff.y) {load_car_matrix(arg0);lbl_8006D7B0();}
 else {
 mid.x=0.5f*(loc_3C.x+loc_30.x);
 mid.y=0.5f*(loc_3C.y+loc_30.y);
 mid.z=0.5f*(loc_3C.z+loc_30.z);
 length=0.9*lbl_8006D0B4(mathutil_vec_distance_sq((Vec3 *)&loc_3C,(Vec3 *)&loc_30));
 fn_8006EDBC(&loc_3C,&loc_30,&ax,&ay);
 lbl_8006D7DC(&mid);mathutil_mtxA_rotate_y(ay);mathutil_mtxA_rotate_x(ax);
 lbl_8006E15C(1.0f,1.0f,length/scale);
 mathutil_mtxA_rotate_x(0x4000);
 fn_8006E294(&diff);mathutil_mtxA_rotate_y(lbl_8006D24C(diff.x,diff.z));
 }
 lbl_8006DB74(draw_mtx);
 d.height=draw_max(length*half,d.width);
 ptclput_add_pair(&d,model);
 }
}

#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
#undef CLAMP255
#undef COLORS
/* fzgx:end fn_1_5CA00 */

/* fzgx:begin fn_1_5D010 */
// fn_1_5D010: empty in retail (single blr).

void fn_1_5D010(void) {
}
/* fzgx:end fn_1_5D010 */

/* fzgx:begin fn_1_5D014 */
void fn_1_5D014(EffectObject *obj) {
    obj->unk_AE = 0;
}
/* fzgx:end fn_1_5D014 */

/* fzgx:begin fn_1_5D020 */
void fn_1_5D020(EffectObject *p) {
    f32 t;
    s32 n;
    p->state = 2;
    lbl_1_bss_6C860 = lbl_1_bss_6C860 + 1;
    if (lbl_1_bss_6C860 > 150) {
        p->state = 3;
    }
    if (fn_1_66B8(&p->pos.x, p->scale) == 0) {
        p->state = 3;
    }
    t = 1.0f - p->drag;
    p->vel.x *= t;
    p->vel.y *= t;
    p->vel.z *= t;
    p->vel.y += 0.004f;
    p->vel.x += 0.001f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    p->drag = p->drag + (0.05f * (p->drag_target - p->drag));
    p->scale = p->scale + (0.01f * (p->scale_target - p->scale));
    p->unk_AE += p->unk_AC;
    n = p->timer;
    p->color.x = p->color.x * (1.0f - 1.0f / (n + 1));
    p->color.y = p->color.y * (1.0f - 1.0f / (n + 1));
    p->color.z = p->color.z * (1.0f - 1.0f / (n + 1));
}
/* fzgx:end fn_1_5D020 */

/* fzgx:begin fn_1_5D1B8 */
void fn_1_5D1B8(EffectObject *self)
{
Vec3 v;
Quad out;
Obj *obj;
EffectObject *s;
f32 cr;
f32 cg;
f32 cb;
f32 scale;
f32 fade;
f32 d;
s = self;
obj = (s->model);
scale = s->scale;
lbl_8006DCA4();
lbl_8006E1B0(&s->pos, &v);
if (v.z > -0.00000011920929f) { return; }
d = 240.0f * ((2.0f * obj->f_14) * scale) / (-v.z * get_perspective_tan());
fade = 1.0f;
if (d < 100.0f) { return; }
if (d < 300.0f) { f32 range = 200.0f; fade = fade * ((d - 100.0f) / range); }
if (d > 10000.0f) { return; }
if (d > 5000.0f) { fade = fade * (1.0f - (d - 5000.0f) / 5000.0f); }
lbl_8006D7DC(&v);
mathutil_mtxA_rotate_z(s->unk_AE);
memset(&out, 0, 0x40);
lbl_8006DB74(&out.pos);
out.x = 0.70710677f * scale;
cr = 255.0f * (s->color.x);
out.r = cr * fade;
cg = 255.0f * s->color.y;
out.g = cg * fade;
cb = 255.0f * s->color.z;
out.b = cb * fade;
out.a = 255.0f * fade;
out.y = 0.70710677f * scale;
ptclput_add_pair(&out, obj);
}
/* fzgx:end fn_1_5D1B8 */

/* fzgx:begin fn_1_5D374 */
// fn_1_5D374: empty in retail (single blr).

void fn_1_5D374(void) {
}
/* fzgx:end fn_1_5D374 */

/* fzgx:begin fn_1_5D378 */
static inline f32 rnd_unit(void)
{
    u32 r;

    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
    r = (lbl_1_data_1D628 >> 16) & 0x7fff;
    return r / 32767.0f;
}

void fn_1_5D378(EffectObject *self)
{
    f32 a;
    f32 b;
    u32 v;

    if (self->timer == 0) {
        a = rnd_unit();
        a = 0.1f * a;
        self->timer = ((0.4f + a) * 60.0f);
    }

    v = fn_1_86634(self->id);

    if (fn_1_6EC0(v) != 0 && camera_get_entry_field_0xa4((u8)v) == 0) {
        *(&self->color.x) = 0.0f;
        self->color.y = 0.0f;
        self->color.z = 0.0f;
    } else {
        b = rnd_unit();
        a = 0.2f * b;
        b = 0.5f + a;
        self->color.x = (204.0f * (0.5f * (1.0f + b))) / 255.0f;
        self->color.y = (85.0f * b) / 255.0f;
        self->color.z = 0.0f;
    }
}
/* fzgx:end fn_1_5D378 */

/* fzgx:begin fn_1_5D4FC */
// fn_1_5D4FC: empty in retail (single blr).

void fn_1_5D4FC(void) {
}
/* fzgx:end fn_1_5D4FC */

/* fzgx:begin fn_1_5D500 */
void fn_1_5D500(EffectObject *arg0)
{
    s32 camera;
    f32 random;
    f32 scale;
    if (((fn_1_86514(arg0->id) >> 27) & 1) && ((arg0->flags >> 18) & 1)) {
        arg0->timer++;
    } else {
        arg0->flags &= ~0x40000;
    }
    fn_1_867CC(arg0->id, &arg0->pos);
    camera = fn_1_86634(arg0->id);
    if (fn_1_6EC0(camera) && camera_get_entry_field_0xa4((u8)camera) == 0) {
        arg0->color.x += (0.05f * -arg0->color.x);
        arg0->color.y += (0.05f * -(arg0->color.y));
        arg0->color.z += (0.05f * -arg0->color.z);
    } else {
        lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 12345;
        random = 0.5f + (0.1f * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f));
        arg0->color.x = (204.0f * (0.5f * (1.0f + random))) / 255.0f;
        arg0->color.y = (85.0f * random) / 255.0f;
        arg0->color.z = 0.0f;
    }
    if (lbl_1_data_2A7E0.unk_0 == 6) {
        arg0->color.x *= 0.2f;
        arg0->color.y *= 0.2f;
        arg0->color.z *= 0.2f;
    }
    if (arg0->timer < 20) {
        scale = 1.0f + (-0.05f * arg0->timer);
        arg0->color.x *= 1.0f - scale;
        arg0->color.y *= 1.0f - scale;
        arg0->color.z *= 1.0f - scale;
    }
}
/* fzgx:end fn_1_5D500 */

/* fzgx:begin fn_1_5D718 */
/* Fixed engine address; three floats at 0xc, 0x1c, 0x2c. */

void fn_1_5D718(EffectObject *self) {
struct Fn15D718Work work;
struct Fn15D718Tmp tmp;
void *object;
f32 radius;
f32 distance;
f32 alpha;
f32 v[3];
object = self->model;
radius = self->scale;
lbl_8006D9D8(&self->pos.x);
lbl_8006D7B0();
psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
distance = lbl_8006D0B4(mathutil_sum_of_sq_3(v[0], v[1], v[2]));
if (distance > 0.1f + radius) {
lbl_8006DB74(&tmp);
lbl_8006D848((distance - radius) / distance);
lbl_8006DFC4(&tmp);
}
memset(&work, 0, 0x40);
lbl_8006DB74(&work.sub);
alpha = 0.70710677f * self->scale;
work.alpha = alpha;
work.red = (255.0f * self->color.x);
work.green = (255.0f * self->color.y);
work.blue = (255.0f * self->color.z);
work.alphaByte = 0xff;
work.alpha2 = alpha;
ptclput_add_pair(&work, object);
}
/* fzgx:end fn_1_5D718 */

/* fzgx:begin fn_1_5D88C */
void fn_1_5D88C(EffectObject *self) {
    self->unk_B4 = 255.0f;
    if (self->model != 0) {
        f32 value28;
        lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
        value28 = 1.0f;
        self->rot.x = ((lbl_1_data_1D628 >> 16) & 0x7fff);
        lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
        self->rot.y = ((lbl_1_data_1D628 >> 16) & 0x7fff);
        lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
        self->rot.z = ((lbl_1_data_1D628 >> 16) & 0x7fff);
        self->scale = value28;
    }
    self->flags |= 0x40000000;
}
/* fzgx:end fn_1_5D88C */

/* fzgx:begin fn_1_5D918 */
// fn_1_5D918: empty in retail (single blr).

void fn_1_5D918(void) {
}
/* fzgx:end fn_1_5D918 */

/* fzgx:begin fn_1_5D91C */
#include "mathutil_lc.h"
static inline void set_translation(EffectObject *obj) {
    mathutil_mtxA_set_translate((Vec3 *)&obj->unk_94.x);
}

static inline f32 length(Vec3 *v) {
    return lbl_8006D0B4(effect_len_sq((Vec3 *)v));
}

void fn_1_5D91C(EffectObject *obj) {
    Vec3 pos;
    Vec3 vel;
    Vec3 up;
    f32 len;
    f32 spin;

    obj->state = 2;
    if (obj->model != 0) {
        if (++lbl_1_bss_6C85C > 200) {
            obj->state = 3;
        }
        if (fn_1_66B8(&obj->pos, 4.0f) == 0) {
            obj->state = 3;
        }
        obj->vel.y += -0.06f;
        lbl_8006D8D8(obj->rot.y);
        mathutil_mtxA_rotate_x(obj->rot.x);
        mathutil_mtxA_rotate_z(obj->rot.z);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        lbl_8006E1C0(&up, &up);
        length(&obj->vel);
        len = -0.03f * mathutil_vec_dot_prod((Vec3 *)&up, (Vec3 *)&obj->vel);
        obj->vel.x += up.x * len;
        obj->vel.y += (up.y * len);
        obj->vel.z += (up.z * len);
        obj->vel.x *= 0.96f;
        obj->vel.y *= 0.96f;
        obj->vel.z *= 0.96f;
        lbl_8006DC6C(obj->mtx);
        set_translation(obj);
        fn_8006E250(&obj->pos, &pos);
        fn_8006E2B0(&obj->vel, &vel);
        if (pos.y < -0.5f) {
            lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
            vel.y = -1.0f * vel.y + (f64)(vel.y * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f - 0.5));
            lbl_8006E1C0(&up, &up);
            vel.x = vel.x + (f64)(0.2 * up.x * vel.y);
            vel.y = vel.y + (f64)(0.2 * up.y * vel.y);
            vel.z = vel.z + (f64)(0.2 * up.z * vel.y);
        }
        lbl_8006E1B0(&pos, &obj->pos);
        lbl_8006E1C0(&vel, &obj->vel);
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        spin = 512.0f / obj->scale;
        obj->rot_vel.x += (s32)(spin * (obj->vel.x + obj->vel.y));
        obj->rot_vel.y += (s32)(spin * (obj->vel.y + obj->vel.z));
        obj->rot_vel.z += (s32)(spin * (obj->vel.z + obj->vel.x));
        obj->rot_vel.x -= obj->rot_vel.x >> 5;
        obj->rot_vel.y -= obj->rot_vel.y >> 5;
        obj->rot_vel.z -= obj->rot_vel.z >> 5;
        obj->rot.x += obj->rot_vel.x;
        obj->rot.y += obj->rot_vel.y;
        obj->rot.z += obj->rot_vel.z;
    } else {
        obj->prev_pos = obj->pos;
        len = 1.0f - obj->drag;
        obj->vel.x *= len;
        obj->vel.y *= len;
        obj->vel.z *= len;
        len = length(&obj->vel);
        lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
        obj->vel.x += (0.1f * (len * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f - 0.5f)));
        lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
        obj->vel.y += (0.1f * (len * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f - 0.5f)));
        lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
        obj->vel.z += (0.1f * (len * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f - 0.5f)));
        obj->vel.y += -0.03f;
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        if (((obj->flags >> 12) & 1) == 0) {
            lbl_8006DC6C(obj->mtx);
            set_translation(obj);
            fn_8006E250(&obj->pos, &pos);
            fn_8006E2B0(&obj->vel, &vel);
            if (pos.y < -0.5f) {
                lbl_1_data_1D628 = lbl_1_data_1D628 * 1103515245 + 12345;
                vel.y = -1.0f * vel.y + (f64)(vel.y * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f - 0.5));
                vel.z = 0.95f * vel.z;
            }
            lbl_8006E1B0(&pos, &obj->pos);
            lbl_8006E1C0(&vel, &obj->vel);
        }
        obj->drag += (0.03f * (obj->drag_target - obj->drag));
        obj->unk_B4 *= 1.0f - 1.0f / (obj->timer + 1);
    }
}
/* fzgx:end fn_1_5D91C */

/* fzgx:begin fn_1_5DFA4 */


/* game/vec3.h: inlined above */

static inline void extrapolate(Vec3 *out, Vec3 *prev, Vec3 *a) {
    f64 px, py, pz, ax, ay, az;
    px = 1.5 * prev->x;
    py = 1.5 * prev->y;
    pz = 1.5 * prev->z;
    ax = 0.5 * a->x;
    ay = 0.5 * a->y;
    az = 0.5 * a->z;
    out->x = px - ax;
    out->y = py - ay;
    out->z = pz - az;
}


/* The squared length of v, kept between 0.1 and 0.3. */
static inline f32 effect_clamped_len_sq(Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z) < 0.1f   ? 0.1f
           : mathutil_sum_of_sq_3(x, y, z) > 0.3f ? 0.3f
                                                  : mathutil_sum_of_sq_3(x, y, z);
}

void fn_1_5DFA4(EffectObject *effect) {
    Fn5DFA4Draw draw;
    Fn5DFA4Point b;
    Fn5DFA4Point a;
    Fn5DFA4Point *bp;
    Vec3 prev;
    Vec3 mid;
    f32 red;
    f32 green;
    f32 blue;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 len2;
    f32 alpha;
    f32 dist;
    f32 t;
    void *model;
    s32 timer;

    if (camera_forward_status() & 0x80000000) {
        return;
    }
    if (effect->model != NULL) {
        len2 = effect_clamped_len_sq(&effect->vel);
        lbl_8006D9D8((CamEntry *)&effect->pos);
        mathutil_mtxA_rotate_y(effect->rot.y);
        mathutil_mtxA_rotate_x(effect->rot.x);
        mathutil_mtxA_rotate_z(effect->rot.z);
        timer = effect->timer;
        model = effect->model;
        alpha = 1.0f;
        if (timer < 12) {
            alpha *= 0.083333336f * timer;
        }
        memset(&draw, 0, sizeof(draw));
        lbl_8006DB74(draw.unk_8);
        red = 255.0f * alpha;
        green = 51.0f * alpha;
        blue = 0.0f;
        draw.color[0] = __OSf32tou8(red);
        draw.color[1] = __OSf32tou8(green);
        draw.color[2] = __OSf32tou8(blue);
        draw.color[3] = 0xFF;
        draw.scale = 0.70710677f * (2.0f * len2);
        ptclput_add_pair(&draw, model);
    } else {
        lbl_8006DBAC((Vec3 *)lbl_801A66CC->unk_0);
        lbl_8006E1B0((Vec3 *)&effect->prev_pos, (Vec3 *)&prev);
        lbl_8006DCA4();
        lbl_8006E1B0((Vec3 *)&effect->pos, (Vec3 *)&a.pos);
        bp = &b;
        extrapolate(&b.pos, &prev, &a.pos);
        lbl_8006D758();
        dist = lbl_8006D0B4(mathutil_vec_distance_sq(&a.pos, &b.pos));
        mid.x = 0.5f * ((dx = a.pos.x) + (dy = b.pos.y));
        mid.y = 0.5f * (a.pos.y + dy);
        mid.z = 0.5f * (a.pos.z + b.pos.z);
        if (test_sphere_in_frustum(&mid, 0.5f * dist) != 0) {
            t = a.pos.z;
            a.color[0] = 255.0f * effect->color.x;
            a.color[1] = 255.0f * effect->color.y;
            a.color[2] = 255.0f * effect->color.z;
            a.color[3] = 255.0f * effect->unk_B4;
            b.color[0] = 88.0f * effect->color.x;
            b.color[1] = 88.0f * effect->color.y;
            b.color[2] = 88.0f * effect->color.z;
            b.color[3] = 255.0f * effect->unk_B4;
            if (t < -3.0) {
                t = 1.5f;
            } else if (t > 0.0) {
                t = 4.5f;
            } else {
                t = 1.5 + (3.0 + t);
            }
            if ((effect->flags >> 12) & 1) {
                t *= 2.0f;
            }
            avline_set_zmode(6.0f * t);
            avline_set_blend(1, 1, 1, 0);
            avline_draw_seg_vtx(&a, bp);
        }
    }
    return;
}
#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end fn_1_5DFA4 */

/* fzgx:begin fn_1_5E3C4 */
void fn_1_5E3C4(EffectObject *arg0) {
    if (arg0->unk_B2 == 1) {
        if ((s32)arg0->timer == 0) {
            lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 12345;
            arg0->timer = (s32)(60.0f * (0.4f + (0.25f * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f))));
        }
    } else {
        if ((s32)arg0->timer == 0) {
            lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 12345;
            arg0->timer = (s32)(60.0f * (0.08f + (0.25f * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f))));
        }
    }
}
/* fzgx:end fn_1_5E3C4 */

/* fzgx:begin fn_1_5E4D8 */
static inline EffectObject *find_effect(EffectObject *p, s32 count, s32 key) {
    for (; count != 0; count--, p++) {
        if (p->state && p->serial == key) break;
    }
    if (count == 0) p = 0;
    return p;
}

void fn_1_5E4D8(EffectObject *arg0) {
EffectObject *obj;
s32 active=0;
s32 key;
u8 *p;
s32 count;
s32 j;
struct {u32 a[12];} matrix;
Vec3 offset;
Triple pos;
Vec3 rel;
f32 z,y,x,t,f;
f32 dx,dz,dy;
Effect65E8C_Owner *car=arg0->unk_38;
if(arg0->unk_B2==1 && car->active!=0) {active=1; arg0->timer++;}
fn_1_8636C(arg0->id,&matrix);
fn_1_862D4(arg0->id,&pos);
lbl_8006DC6C(&matrix);
if(arg0->unk_B2==1 && active) {
key=arg0->rot.z;
find_effect(lbl_1_bss_6C848,190,key);
obj=find_effect(lbl_1_bss_6C84C,200,key);
if(obj) {
lbl_8006DC6C(&matrix);
x=obj->pos.x; y=obj->pos.y; z=obj->pos.z;
mtx_set_translate((void *)LC_BASE, x, y, z);
f=1.2f;
switch(arg0->unk_14) {
case 0: {Vec3 v={1.1f,0.0f,0.9f}; ((f32 *)&v)[1]=-f; rel=v; break;}
case 1: {Vec3 v={-1.1f,0.0f,0.9f}; ((f32 *)&v)[1]=-f; rel=v; break;}
case 2: {Vec3 v={0.0f,0.0f,-0.7f}; ((f32 *)&v)[1]=-f; rel=v; break;}
}
mathutil_mtxA_rotate_y(obj->rot.y); mathutil_mtxA_rotate_x(obj->rot.x); mathutil_mtxA_rotate_z(obj->rot.z);
lbl_8006E1B0(&rel,&arg0->end);
}}
/* angular velocity decay (0x5a, 0x5c): a two-element loop keeps 0.98f and the
   int-to-float bias in registers across both stores */
if(!active) {for(count=0;count<2;count++) (&arg0->rot_vel.x)[count]*=0.98f;}
lbl_8006DC6C(&matrix);
{ f32 pz,py,px;
px=((f32 *)&pos)[0]; py=((f32 *)&pos)[1];pz=((f32 *)&pos)[2];
mtx_set_translate((void *)LC_BASE, px, py, pz);
}
f=0.01f;
arg0->rot.x+=arg0->rot_vel.x;arg0->rot.y+=arg0->rot_vel.y;
arg0->scale=arg0->scale+(f*(arg0->scale_target-arg0->scale));
mathutil_mtxA_rotate_y(arg0->rot.y); mathutil_mtxA_rotate_x(arg0->rot.x);
{Vec3 v={0.0f,0.0f,0.0f};((f32 *)&v)[2]=-arg0->scale;offset=v;}
lbl_8006E1B0(&offset,&arg0->pos);
if(!active) {arg0->unk_94.x+=arg0->unk_A0.x;arg0->unk_94.y+=arg0->unk_A0.y;arg0->unk_94.z+=arg0->unk_A0.z;}
arg0->unk_B4=0.5f*(arg0->timer<0.0f ? 0.0f : arg0->timer>15.0f ? 15.0f : arg0->timer);
if(arg0->timer<20 && !active) {
x=*(f32 *)((u8 *)arg0+0x1c);
f=1.0f-(1.0f+(-0.05f*arg0->timer));
*(f32 *)((u8 *)arg0+0x1c)=x*f;arg0->color.y*=f;arg0->color.z*=f;
}
if(!active) {
t=lbl_8006D0B4(mathutil_vec_distance_sq((Vec3 *)&pos, &arg0->end));
if(t>50.0f) arg0->state=3;
else if(t>10.0f) {x=*(f32 *)((u8 *)arg0+0x1c);f=1.0f-(0.025f*(t-10.0f));*(f32 *)((u8 *)arg0+0x1c)=x*f;arg0->color.y*=f;arg0->color.z*=f;}
}
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_5E4D8 */

/* fzgx:begin fn_1_5EB08 */
void fn_1_5EB08(EffectObject *object) {
    FnLocal local;
    FnNode *node;
    FnNode *allocated;

    fn_1_862D4(object->id, &local);
    lbl_8006DCA4();
    if (test_sphere_in_frustum(&object->pos.x, 4.0f)) {
        node = ord_tbl_get_entry_for_pos(&local);
        allocated = ord_tbl_alloc_node(0xc);
        if (allocated != 0) {
            allocated->callback = (void *)fn_1_5EB98;
            allocated->object = object;
            ord_tbl_insert_node( (void **)(node), (void **)(allocated));
        }
    }
}
/* fzgx:end fn_1_5EB08 */

/* fzgx:begin fn_1_5EB98 */
#include "mathutil_lc.h"
static BackgroundCurveKey lbl_1_data_1D7A8[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey lbl_1_data_1D7D0[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
static BackgroundCurveKey lbl_1_data_1D7F8[2] = {{2, 0.0f, 0.0f, 0.0f, 0.0f}, {2, 1.0f, 0.0f, 0.0f, 0.0f}};
#define GAME_MAIN_REL_CAMERA_TYPES_H



static inline f32 Fn5EB98Length(const f32 *v) { return lbl_8006D0B4(effect_len_sq((Vec3 *)v)); }

void fn_1_5EB98(struct fn_1_5EB98_Arg0 *arg0, u32 arg1, u32 arg2) {
Fn5EB98Obj *v0;
s32 v44;
Fn5EB98Vertex *vout;
u32 v6;
f32 colorR,colorG,colorB;
f32 v14,v19,v27,v28;
f64 v26,v25,v24;
f64 v31;
f32 v33,v40,v41,v42,v50,v49,v48,v43,v55,v60,v61,v20,v62,v63;
f32 t2,t4,t5,t6,t33,t41,lz;
u32 v52;
fn_1_5F9B8_Model *v54; void *v76;
Fn5EB98Vertex verts[16];
struct { u32 a[12]; } loc_DC;
struct { u32 a[12]; } loc_AC;
struct { u8 a[64]; } loc_6C;
struct { u8 a[24]; } loc_54;
Vec3 loc_48;
Vec3 loc_3C, loc_30;
f32 loc_24[3];
Fn5EB98Color loc_20;
Vec3 origin;
uintptr_t v30,v29,v23;
v0 = (Fn5EB98Obj *)arg0->unk_8;

fn_1_8636C(v0->unk_18, &loc_DC);
fn_1_867CC(v0->unk_18, &loc_48);
if (v0->unk_B2 == 1) loc_3C = v0->unk_88;
else loc_3C = loc_48;
loc_30 = v0->unk_3C;
loc_24[0] = loc_30.x - loc_3C.x;
loc_24[1] = loc_30.y - loc_3C.y;
loc_24[2] = loc_30.z - loc_3C.z;
t2 = Fn5EB98Length(loc_24);
v14=(v0->unk_B4 *(0.45f*v0->unk_B4))*
(0.2f+(0.8f*(effect_rand_step() / 32767.0f)));
if(v14>1.0f) {
colorR=255.0f*v0->unk_1C.x;
colorG=255.0f*v0->unk_1C.y;
colorB=255.0f*v0->unk_1C.z;
} else {
colorR=255.0f*(v0->unk_1C.x *v14);
colorG=255.0f*(v0->unk_1C.y *v14);
colorB=255.0f*(v0->unk_1C.z *v14);
}
loc_20.r=__OSf32tou8(colorR); loc_20.g=__OSf32tou8(colorG); loc_20.b=__OSf32tou8(colorB); loc_20.a=255;
v19=-2.0f*v0->unk_B4;
v20=1.0f+v0->unk_B4;
loc_24[0]=v0->unk_94.x -loc_3C.x;
loc_24[1]=v0->unk_94.y -loc_3C.y;
loc_24[2]=v0->unk_94.z -loc_3C.z;
lbl_8006D668(loc_24);
v24=loc_24[0]*v20; v25=loc_24[1]*v20; v26=loc_24[2]*v20;
loc_24[0]=v24; loc_24[1]=v25; loc_24[2]=v26;
v23=(u32)(((u8 *)lbl_1_data_1D7A8));
v29=(u32)(((u8 *)lbl_1_data_1D7D0));
v30=(uintptr_t)(((u8 *)lbl_1_data_1D7F8));
(*(f32 *)((v23)+(8))) =loc_3C.x; (*(f32 *)((v23)+(12))) =v24; (*(f32 *)((v23)+(16))) =loc_24[0]; (*(f32 *)((v23)+(28))) =loc_30.x;
v33=v0->unk_70.x *v19;
(*(f32 *)((v29)+(8))) =loc_3C.y; (*(f32 *)((v29)+(12))) =v25;
(*(f32 *)((v23)+(32))) =v33; (*(f32 *)((v23)+(36))) =v33;
(*(f32 *)((v29)+(16))) =loc_24[1]; (*(f32 *)((v29)+(28))) =loc_30.y;
v40=v0->unk_70.y *v19;
(*(f32 *)((v30)+(8))) =loc_3C.z; (*(f32 *)((v30)+(12))) =v26;
(*(f32 *)((v29)+(32))) =v40; (*(f32 *)((v29)+(36))) =v40;
(*(f32 *)((v30)+(16))) =loc_24[2]; (*(f32 *)((v30)+(28))) =loc_30.z;
v41=v0->unk_70.z *v19;
(*(f32 *)((v30)+(32))) =v41; (*(f32 *)((v30)+(36))) =v41;
v31=0.1*t2;
verts[0].pos=loc_3C;
verts[0].color=loc_20;
vout=&verts[1];
for(v44=14; v44>0; v44--) {
v42=1.0f - ((v44+1) / 16.0f);
t4=bg_curve_eval(v42, 2, lbl_1_data_1D7A8);
t5=bg_curve_eval(v42, 2, lbl_1_data_1D7D0);
t6=bg_curve_eval(v42, 2, lbl_1_data_1D7F8);
if(v0->unk_B2 == 1) v43=v31;
else v43=0.25f;
v48 = effect_rand_step() / 32767.0f - 0.5f;
v49 = effect_rand_step() / 32767.0f - 0.5f;
v50 = effect_rand_step() / 32767.0f - 0.5f;
vout->pos.x=t4+(v43*v48);
vout->pos.y=t5+(v43*v49);
vout->pos.z=t6+(v43*v50);
vout->color=loc_20; vout++;
}
vout->pos=loc_30; vout->color=loc_20;
if((s32)((v0->unk_10 <<1)+3)>v0->unk_AC) avline_set_zmode(v0->unk_AC);
else avline_set_zmode(((v0->unk_10 <<1)+3));
avline_set_blend(1,1,1,0);
lbl_8006DCA4();
avline_draw_strip_vtx(16,verts);
v52=lbl_1_data_1D628;
v52*=0x41C64E6D;
v52+=12345;
v60=((v52>>16)&0x7FFF)/32767.0f;
v54=(fn_1_5F9B8_Model *)EFFECT_MODEL(EFFECT_MODEL_20);
v55=0.25f*v0->unk_B4;
lbl_1_data_1D628 =v52;
v61=1.0f+v55;
v62=0.125f+(0.5f*v55);
v63=255.0f*(v62*(1.0f+v60));
fn_80074788(0); fn_80072864(0);
fn_800745A4(0,1,4,60,0,125);
fn_800734A8(0,0,0,255); fn_80072AB0(0,0,0);
fn_800735C8(0,12); fn_80073620(0,28); fn_80073C6C(0);
fn_80072C24(0,15,15,15,14); fn_80072D64(0,0,0,0,1,0);
fn_80072CC4(0,7,6,4,7); fn_80072E20(0,0,0,0,1,0);
fn_80073678(1); fn_80074660(1); fn_80074918(1,3,0);
fn_800720B0(0); fn_800728A8(1,4,1,0); fn_80073778(v54->tex,0);
memset(&loc_54,0,24);
colorR=v63*v0->unk_1C.x; colorG=v63*v0->unk_1C.y; colorB=v63*v0->unk_1C.z;
loc_54.a[20]=__OSf32tou8(colorR); loc_54.a[21]=__OSf32tou8(colorG); loc_54.a[22]=__OSf32tou8(colorB); loc_54.a[23]=255;
lbl_8006D9D8((CamEntry *)&loc_30); lbl_8006D7B0();
if(test_sphere_in_frustum(&v54->pos,v61)!=0) {
psvec_set(loc_24,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
t33=Fn5EB98Length(loc_24);
if(t33>0.1f+v61) {
lbl_8006DB74(&loc_AC); lbl_8006D848((t33-v61)/t33); lbl_8006DFC4(&loc_AC);
}
*(Vec3 *)&loc_54=v54->pos;
(*(f32 *)((u8 *)(&loc_54)+(12))) =0.7071067690849304f*v61; (*(u16 *)((u8 *)(&loc_54)+(16))) =0;
bg_draw_sprite((struct Sig_fn_1_9EA94_fn_1_9EA94_Arg0 *)&loc_54);
}
lbl_8006D9D8((CamEntry *)&loc_3C); lbl_8006D7B0();
if(test_sphere_in_frustum(&v54->pos,v61)!=0) {
psvec_set(loc_24,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
t41=Fn5EB98Length(loc_24);
if(t41>0.1f+v61) {
lbl_8006DB74(&loc_AC); lbl_8006D848((t41-v61)/t41); lbl_8006DFC4(&loc_AC);
}
*(Vec3 *)&loc_54=v54->pos;
(*(f32 *)((u8 *)(&loc_54)+(12))) =0.7071067690849304f*v61; (*(u16 *)((u8 *)(&loc_54)+(16))) =0;
bg_draw_sprite((struct Sig_fn_1_9EA94_fn_1_9EA94_Arg0 *)&loc_54);
}
if(v0->unk_B2 == 1) {
v76=EFFECT_MODEL(EFFECT_MODEL_36) ;
lbl_8006D9D8((CamEntry *)&loc_48);
lbl_8006D95C(v0->unk_56); mathutil_mtxA_rotate_x(v0->unk_54);
memset(&loc_6C,0,64); lbl_8006DB74(&loc_6C.a[8]);
v27=2.5f*v0->unk_28;
v28=0.7071067690849304f*v27;
(*(f32 *)((&loc_6C)+(0))) =v28;
lbl_1_data_1D628 =lbl_1_data_1D628 *0x41C64E6D+12345;
loc_6C.a[60]=(255.0f*v0->unk_1C.x);
loc_6C.a[61]=(255.0f*v0->unk_1C.y);
loc_6C.a[62]=(255.0f*v0->unk_1C.z);
loc_6C.a[63]=255; (*(f32 *)((u8 *)(&loc_6C)+(4))) =v28;
ptclput_add_pair(&loc_6C,v76);
}
}
#undef GAME_MAIN_REL_CAMERA_TYPES_H
/* fzgx:end fn_1_5EB98 */

/* fzgx:begin fn_1_5F5C4 */
// fn_1_5F5C4: empty in retail (single blr).

void fn_1_5F5C4(void) {
}
/* fzgx:end fn_1_5F5C4 */

/* fzgx:begin fn_1_5F5C8 */
void fn_1_5F5C8(EffectObject *arg0) {
    if ((s32)arg0->timer == 0) {
        lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 12345;
        arg0->timer = (s32)(60.0f * (0.3f + (0.25f * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f))));
    }
}
/* fzgx:end fn_1_5F5C8 */

/* fzgx:begin fn_1_5F654 */

/* Sets the translation column of the locked-cache matrix EffectObject. */

void fn_1_5F654(EffectObject *effect) {
    f32 mtx[12];
    Vec3 pos;
    Vec3 tail;
    Vec3 eye;
    fn_1_5F654_Owner *owner;
    f32 t;

    if (((fn_1_86514(effect->id) >> 27) & 1) && ((effect->flags >> 18) & 1)) {
        effect->timer++;
    } else {
        effect->rot_vel.x *= 0.98f;
        effect->rot_vel.y *= 0.98f;
        effect->flags &= ~0x40000;
    }

    owner = fn_1_86254(effect->id);
    fn_1_862D4(effect->id, &pos);
    fn_1_8636C(effect->id, mtx);
    lbl_8006DC6C(mtx);
    {
        {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    }

    if ((s8)owner->camera != -1 && (s32)fn_1_6EC0(owner->camera) != 0 &&
        camera_get_entry_field_0xa4(owner->camera) == 0) {
        Vec3 offset = {0.0f, 0.0f, 0.0f};

        offset.z = -3.0f;
        eye = offset;
        lbl_8006E1B0(&eye, &eye);
        {
            {
        f32 z, y, x;
        x = eye.x;
        y = eye.y;
        z = eye.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
        }
    }

    effect->rot.x += effect->rot_vel.x;
    effect->rot.y += effect->rot_vel.y;
    mathutil_mtxA_rotate_y(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    {
        Vec3 offset = {0.0f, 0.0f, 0.0f};

        offset.z = 0.5 * -effect->scale;
        tail = offset;
        lbl_8006E1B0(&tail, &effect->pos);
    }

    effect->unk_B4 = 0.5f * effect->timer;
    {
        u32 seed = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;

        lbl_1_data_1D628 = seed;
        t = 0.8f + (0.2f * (((seed >> 16) & 0x7FFF) / 32767.0f));
    }
    effect->color.x = (255.0f * (0.5f * (1.0f + t))) / 255.0f;
    effect->color.y = (85.0f * t) / 255.0f;
    effect->color.z = 0.0f;
    if (lbl_1_data_2A7E0.unk_0 == 6) {
        effect->color.x *= 0.2f;
        effect->color.y *= 0.2f;
        effect->color.z *= 0.2f;
    }
    if (effect->timer < 20) {
        f32 fade;
        effect->color.x *= (fade = 1.0f - (1.0f + (-0.05f * effect->timer)));
        effect->color.y *= fade;
        effect->color.z *= fade;
    }
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end fn_1_5F654 */

/* fzgx:begin fn_1_5F9B8 */
void fn_1_5F9B8(EffectObject *effect) {
    u8 camera[12];
    Vec3 pos;
    EffectBillboard data;
    u8 mtx[0x30];
    fn_1_5F9B8_Light light;
    Vec3 axis;
    fn_1_5F9B8_Model *glow;
    void *model;
    s32 players;
    Fn59EE4Owner *player;
    f32 red;
    f32 green;
    f32 blue;
    f32 radius;
    f32 brightness;
    f32 size;
    f32 color_scale;
    f32 base;
    f32 half;
    f32 dist;

    fn_1_867CC(effect->id, camera);
    players = ((Fn59EE4Racer *)fn_1_868C0(effect->id))->mode;
    player = fn_1_86254(effect->id);
    if (players >= 3 && (s8)player->camera == -1) {
        return;
    }

    pos = effect->pos;
    model = EFFECT_MODEL(EFFECT_MODEL_36);
    lbl_8006D9D8(camera);
    lbl_8006D95C(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    memset(&data, 0, sizeof(data));
    lbl_8006DB74(data.mtx);
    size = 0.70710677f * effect->scale;
    data.scaleX = size;
    color_scale = 255.0f;
    data.color[0] = (color_scale * effect->color.x);
    data.color[1] = (color_scale * effect->color.y);
    data.color[2] = (color_scale * effect->color.z);
    data.color[3] = 0xff;
    data.scaleY = size;
    ptclput_add_pair(&data, model);

    glow = EFFECT_MODEL(EFFECT_MODEL_20);
    base = 0.1f * effect->unk_B4;
    radius = 1.0f + base;
    half = 0.5f * base;
    brightness = 255.0f * ((0.125f + half) * (1.0f + (((lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41c64e6d + 0x3039) >> 16) & 0x7fff) / 32767.0f));

    fn_80074788(0);
    fn_80072864(0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_800735C8(0, 12);
    fn_80073620(0, 28);
    fn_80073C6C(0);
    fn_80072C24(0, 15, 15, 15, 14);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 6, 4, 7);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80073678(1);
    fn_80074660(1);
    fn_80074918(1, 3, 0);
    fn_800720B0(0);
    fn_800728A8(1, 4, 1, 0);
    fn_80073778(glow->tex, 0);

    memset(&light, 0, sizeof(light));
    red = brightness * effect->color.x;
    green = brightness * effect->color.y;
    blue = brightness * effect->color.z;
    light.color[0] = __OSf32tou8(red);
    light.color[1] = __OSf32tou8(green);
    light.color[2] = __OSf32tou8(blue);
    light.color[3] = 0xff;
    lbl_8006D9D8(&pos);
    lbl_8006D7B0();
    if (test_sphere_in_frustum(&glow->pos, radius) != 0) {
        /* translation column of the locked-cache matrix */
        psvec_set(&axis, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        dist = lbl_8006D0B4(mathutil_sum_of_sq_3(axis.x, axis.y, axis.z));
        if (dist > 0.1f + radius) {
            lbl_8006DB74(mtx);
            lbl_8006D848((dist - radius) / dist);
            lbl_8006DFC4(mtx);
        }
        light.pos = glow->pos;
        light.radius = 0.70710677f * radius;
        light.flags = 0;
        bg_draw_sprite(&light);
    }
}
/* fzgx:end fn_1_5F9B8 */

/* fzgx:begin fn_1_5FE24 */
// fn_1_5FE24: empty in retail (single blr).

void fn_1_5FE24(void) {
}
/* fzgx:end fn_1_5FE24 */

/* fzgx:begin fn_1_5FE28 */
// fn_1_5FE28: empty in retail (single blr).

void fn_1_5FE28(void) {
}
/* fzgx:end fn_1_5FE28 */

/* fzgx:begin fn_1_5FE2C */
// fn_1_5FE2C: empty in retail (single blr).

void fn_1_5FE2C(void) {
}
/* fzgx:end fn_1_5FE2C */

/* fzgx:begin fn_1_5FE30 */
void fn_1_5FE30(EffectObject *object) {
    u8 result[8];
    void *callback;
    FZeroEvent *event;

    fn_1_862D4(object->id, result);
    lbl_8006DCA4();
    if (test_sphere_in_frustum(&object->pos, object->scale) != 0) {
        callback = ord_tbl_get_entry_for_pos(result);
        event = (FZeroEvent *)ord_tbl_alloc_node(12);
        if (event != 0) {
            event->callback = (void *)fn_1_5FEBC;
            event->owner = object;
            ord_tbl_insert_node(callback, event);
        }
    }
}
/* fzgx:end fn_1_5FE30 */

/* fzgx:begin fn_1_5FEBC */
void fn_1_5FEBC(fn_1_5FEBC_EffectObject *object) {
    u8 result[12];
    EffectBillboard data;
    EffectObject *effect;
    void *owner;
    f32 color_scale;
    f32 size;

    effect = object->data;
    fn_1_867CC(effect->id, result);
    owner = effect->model;
    lbl_8006D9D8(result);
    lbl_8006D7B0();
    mathutil_mtxA_rotate_y(effect->rot.y);
    mathutil_mtxA_rotate_x(effect->rot.x);
    memset(&data, 0, sizeof(data));
    lbl_8006DB74(data.mtx);
    size = 0.70710677f;
    size = size * effect->scale;
    data.scaleX = size;
    color_scale = 255.0f;
    data.color[0] = (color_scale * effect->color.x);
    data.color[1] = (color_scale * effect->color.y);
    data.color[2] = (color_scale * effect->color.z);
    data.color[3] = 0xff;
    data.scaleY = size;
    ptclput_add_pair(&data, owner);
}
/* fzgx:end fn_1_5FEBC */

/* fzgx:begin fn_1_5FFAC */
// fn_1_5FFAC: empty in retail (single blr).

void fn_1_5FFAC(void) {
}
/* fzgx:end fn_1_5FFAC */

/* fzgx:begin fn_1_5FFB0 */
void fn_1_5FFB0(EffectObject *p) {
    s32 n;

    lbl_1_bss_6C86C = 30;
    n = lbl_1_bss_6C870 = 8;
    p->unk_14 = (n * (0.8f + (0.5f * (effect_rand_step() / 32767.0f))));
    p->timer = p->unk_14 + (lbl_1_bss_6C86C * (0.8f + (0.2f * (effect_rand_step() / 32767.0f))));
    p->unk_38 = fn_1_45D0(__OSCurrHeap, 0xA0, "effect.c", 0x1254);
    p->rot.x = effect_rand_step() % 4;
}

/* fzgx:end fn_1_5FFB0 */

/* fzgx:begin fn_1_60170 */
// Submit the effect data when this object has an associated field.

void fn_1_60170(EffectObject *object) {
    if (object->unk_38 != 0) {
        fn_1_46B4(__OSCurrHeap, (object->unk_38), "effect.c", 0x1261);
    }
}
/* fzgx:end fn_1_60170 */

/* fzgx:begin fn_1_601B4 */
void fn_1_601B4(EffectObject *effect) {
    f32 factor;

    effect->unk_14--;
    if (effect->unk_14 > 0) {
        factor = 0.98f;
        effect->vel.x *= factor;
        effect->vel.y *= factor;
        effect->vel.z *= factor;
        effect->pos.x += effect->vel.x;
        effect->pos.y += effect->vel.y;
        effect->pos.z += effect->vel.z;
        effect->unk_B4 = 2.0f;
    } else {
        s32 numerator = effect->timer;
        s32 denominator = lbl_1_bss_6C86C;

        effect->unk_B4 = (f32)numerator / denominator;
    }
}
/* fzgx:end fn_1_601B4 */

/* fzgx:begin fn_1_6028C */
#define GAME_MAIN_REL_CAMERA_TYPES_H

#define GAME_VEC3_H


/* view of lbl_1_data_1C698 (the TU's .data block) */

static inline void beam_vec_sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline f32 beam_vec_length(Vec3 *v)
{
    return lbl_8006D0B4(effect_len_sq((Vec3 *)v));
}

/* orient the current matrix along the segment from start to end; returns its length */

static inline f32 beam_orient(EffectObject *effect, Vec3 *startArg, Vec3 *endArg)
{
    Vec3 mid;
    Vec3 start;
    Vec3 end;
    s16 rotZ;
    s16 rotX;
    s16 rotY;
    f32 len;

    end = *endArg;
    start = *startArg;
    lbl_8006DCA4();
    fn_8006F3E4(&rotX, &rotY, &rotZ);
    mid.x = 0.5f * (end.x + start.x);
    mid.y = 0.5f * (end.y + start.y);
    mid.z = 0.5f * (end.z + start.z);
    len = lbl_8006D0B4(mathutil_vec_distance_sq((Vec3 *)&end, (Vec3 *)&start));
    lbl_8006D9D8(&mid);
    mathutil_mtxA_rotate_y((s16)-rotX);
    mathutil_mtxA_rotate_z((s16)((s32)(4096.0f * effect->unk_30) - 0x1000));
    return len;
}

typedef struct {
    u8 pad_0[0x8];
    Vec3 unk_8;
    u8 pad_14[0x10];
    void *unk_24;
} EffectModel;

static inline EffectModel *beam_model(const char *name)
{
    void **res = fn_1_9CE1C(name, 1);
    if (res == NULL) {
        fn_1_A8E78("nodeNULL");
    }
    return (EffectModel *)*res;
}



void fn_1_6028C(EffectObject *effect)
{
    Vec3 end;
    Vec3 start;
    Vec3 delta;
    const char *name;
    EffectModel *model;
    f32 scale;
    f32 alpha;

    end = effect->end;
    start = effect->pos;
    end.x = start.x;
    end.z = start.z;
    beam_vec_sub(&delta, &start, &end);
    beam_vec_length(&delta);

    if (effect->unk_14 > 0) {
        if (!(effect->unk_14 & 1)) {
            u32 seed = lbl_1_data_1D628 * 1103515245 + 12345;
            lbl_1_data_1D628 = seed;
            effect->rot.x = (s32)((seed >> 16) & 0x7FFF) % 4;
        }
        switch (effect->rot.x) {
        case 0:
            name = "LIG_EFF_THUNDER_E1";
            break;
        case 1:
            name = "LIG_EFF_THUNDER_E2";
            break;
        case 2:
            name = "LIG_EFF_THUNDER_E3";
            break;
        default:
            name = "LIG_EFF_THUNDER_E4";
            break;
        }
    } else {
        switch (effect->rot.x) {
        case 0:
            name = "LIG_EFF_THUNDER_E1";
            break;
        case 1:
            name = "LIG_EFF_THUNDER_E2";
            break;
        case 2:
            name = "LIG_EFF_THUNDER_E3";
            break;
        default:
            name = "LIG_EFF_THUNDER_E4";
            break;
        }
    }
    model = beam_model(name);
    fn_80073778(model->unk_24, 0);
    scale = beam_orient(effect, &start, &end);
    fn_1_56000(1, 3, 0);
    scale = 0.01 * (1.86f * (effect->scale * scale));
    lbl_8006E14C(scale);
    fn_1_55FC4(scale);
    fn_80072558();
    alpha = 0.5f * effect->unk_B4;
    if (alpha > 1.0f) {
        fn_1_55FF0(1.0f);
    } else {
        fn_1_55FF0(alpha);
    }
    fn_1_55210(model);
    fn_1_56000(1, 3, 1);

    if (effect->unk_B2 != 0) {
        name = "LIG_EFF_THUNDER_C3";
    } else {
        name = "LIG_EFF_THUNDER_C2";
    }
    model = beam_model(name);
    fn_80073778(model->unk_24, 0);
    beam_orient(effect, &start, &end);
    fn_1_56000(1, 3, 0);
    lbl_8006E14C(effect->scale);
    fn_1_55FC4(effect->scale);
    fn_80072558();
    alpha = 0.5f * effect->unk_B4;
    if (alpha > 1.0f) {
        fn_1_55FF0(1.0f);
    } else {
        fn_1_55FF0(alpha);
    }
    fn_1_55210(model);
    fn_1_56000(1, 3, 1);
}

#undef GAME_MAIN_REL_CAMERA_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_6028C */

/* fzgx:begin fn_1_60734 */
void fn_1_60734(EffectObject *effect) {
    u32 value;

    if (effect->timer == 0) {
        value = lbl_1_data_1D628 * 1103515245 + 12345;
        lbl_1_data_1D628 = value;
        effect->timer = (210.0 + 60.0f * (((value >> 16) & 0x7fff) / 32767.0f));
    }

    effect->unk_E = 0;
    if (0.0f == effect->scale) {
        f64 prod;
        value = lbl_1_data_1D628 * 1103515245 + 12345;
        lbl_1_data_1D628 = value;
        prod = 0.02 * (((value >> 16) & 0x7fff) / 32767.0f);
        effect->scale = (prod + 0.02);
    }

    value = lbl_1_data_1D628 * 1103515245 + 12345;
    lbl_1_data_1D628 = value;
    effect->rot.x = (value >> 16) & 0x7fff;

    value = lbl_1_data_1D628 * 1103515245 + 12345;
    lbl_1_data_1D628 = value;
    effect->rot.y = (value >> 16) & 0x7fff;

    value = lbl_1_data_1D628 * 1103515245 + 12345;
    lbl_1_data_1D628 = value;
    effect->rot.z = (value >> 16) & 0x7fff;
}
/* fzgx:end fn_1_60734 */

/* fzgx:begin fn_1_60880 */
static inline f64 clampd(f64 x, f64 lo, f64 hi) { return (x < lo) ? lo : ((x > hi) ? hi : x); }

void fn_1_60880(EffectObject *obj) {
    Obj_1_data_1CC74_Target *grav = lbl_1_data_1CC74;
    Vec3 up;
    f64 drag;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 scale;
    f32 lenSq;
    f32 len;
    f32 k;

    if (++lbl_1_bss_6C85C > 200) {
        obj->state = 3;
    }
    if (fn_1_66B8(&obj->pos, 4.0f) == 0) {
        obj->state = 3;
    }

    obj->vel.x = obj->vel.x + (f64)(0.003 * grav->unk_0);
    obj->vel.y = obj->vel.y + (f64)(0.003 * grav->unk_4);
    obj->vel.z = obj->vel.z + (f64)(0.003 * grav->unk_8);

    lbl_8006D8D8(obj->rot.y);
    mathutil_mtxA_rotate_x(obj->rot.x);
    mathutil_mtxA_rotate_z(obj->rot.z);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    lbl_8006E1C0(&up, &up);

    len = lbl_8006D0B4(effect_len_sq((Vec3 *)&obj->vel));
    drag = clampd((f64)(0.141 * len) - 0.7f, -0.7f, -0.03f);

    scale = (f32)drag * mathutil_vec_dot_prod((Vec3 *)&up, (Vec3 *)&obj->vel);
    obj->vel.x += up.x * scale;
    obj->vel.y += (up.y * scale);
    obj->vel.z += (up.z * scale);

    obj->vel.x *= 0.96f;
    obj->vel.y *= 0.96f;
    obj->vel.z *= 0.96f;

    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;

    k = 512.0f / (10.0f * obj->scale);
    obj->rot_vel.x += (s32)(k * (obj->vel.x + obj->vel.y));
    obj->rot_vel.y += (s32)(k * (obj->vel.y + obj->vel.z));
    obj->rot_vel.z += (s32)(k * (obj->vel.z + obj->vel.x));

    obj->rot_vel.x -= obj->rot_vel.x >> 5;
    obj->rot_vel.y -= obj->rot_vel.y >> 5;
    obj->rot_vel.z -= obj->rot_vel.z >> 5;

    obj->rot.x = obj->rot.x + obj->rot_vel.x;
    obj->rot.y = obj->rot.y + obj->rot_vel.y;
    obj->rot.z = obj->rot.z + obj->rot_vel.z;
}
/* fzgx:end fn_1_60880 */

/* fzgx:begin fn_1_60B80 */
void fn_1_60B80(EffectObject *obj, u32 lab_unused0, u32 lab_unused1, u32 lab_unused2)
{
    f32 v = 1.0f;

    lbl_8006D9D8(&obj->pos);
    mathutil_mtxA_rotate_y(obj->rot.y);
    mathutil_mtxA_rotate_x(obj->rot.x);
    mathutil_mtxA_rotate_z(obj->rot.z);
    if (v < 0.0) {
        return;
    }
    if (v > 1.0) {
        v = 1.0f;
    }
    lbl_8006E14C((obj->scale));
    fn_1_55FC4((obj->scale));
    if (obj->timer < 12) {
        v *= 0.0833333358168602f * obj->timer;
    }
    if (v < 1.0) {
        fn_1_55FF0(v);
        fn_1_5557C(obj->model);
    }
    else {
        fn_1_555D0(obj->model);
    }
}
/* fzgx:end fn_1_60B80 */

/* fzgx:begin fn_1_60C70 */
// fn_1_60C70: empty in retail (single blr).

void fn_1_60C70(void) {
}
/* fzgx:end fn_1_60C70 */

/* fzgx:begin fn_1_60C74 */
void fn_1_60C74(EffectObject *effect) {
    effect->scale = 5.0f;
}
/* fzgx:end fn_1_60C74 */

/* fzgx:begin fn_1_60C84 */
// fn_1_60C84: empty in retail (single blr).

void fn_1_60C84(void) {
}
/* fzgx:end fn_1_60C84 */

/* fzgx:begin fn_1_60C88 */
void fn_1_60C88(EffectObject *this)
{
    Vec3 v;
    f32 tz, ty, tx;

    fn_1_862D4(this->id, &v);
    fn_1_8636C(this->id, lbl_801A6D00->mtxA);

    tx = v.x;
    ty = v.y;
    tz = v.z;
    mtx_set_translate((void *)LC_BASE, tx, ty, tz);

    lbl_8006E1B0(&this->unk_94, &this->pos);

    this->unk_B4 = this->timer * 0.5f;
    if (this->scale > 0.0f) {
        this->scale = ((this->scale) - 0.3);
    }
}
/* fzgx:end fn_1_60C88 */

/* fzgx:begin fn_1_60D54 */
void fn_1_60D54(fn_1_60D54_Obj *arg0) {
    void *obj;
    f32 r;
    f32 g;
    f32 size;
    f32 scale;
    f32 b;
    f32 intensity;
    fn_1_60D54_Color color;
    fn_1_60D54_Light light;

    obj = arg0->obj;
    intensity = 0.25f * arg0->intensity;
    scale = (0.125f + (0.25f * intensity)) *
            (1.0f + fn_1_584AC() / 32767.0f);
    size = 0.2 * (arg0->size * (0.800000011920929 + (f64)(0.2 * (fn_1_584AC() / 32767.0f))));
    memset(&light, 0, 0x40);
    r = scale * arg0->r;
    g = scale * arg0->g;
    b = scale * arg0->b;
    light.color.r = __OSf32tou8(r);
    light.color.g = __OSf32tou8(g);
    light.color.b = __OSf32tou8(b);
    light.color.a = 0xff;
    lbl_8006DC6C(lbl_801A6D00->mtxB);
    {
        f32 z;
        f32 y;
        f32 x;
        x = arg0->x;
        y = arg0->y;
        z = arg0->z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    lbl_8006E14C(size);
    fn_1_55FC4(size);
    fn_1_56000(1, 3, 0);
    fn_1_5621C(r, g, b, 1.0f);
    fn_80072558();
    fn_1_556B8(obj);
    fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
    fn_1_56000(1, 3, 1);
}
/* fzgx:end fn_1_60D54 */

/* fzgx:begin fn_1_60F7C */
// fn_1_60F7C: empty in retail (single blr).

void fn_1_60F7C(void) {
}
/* fzgx:end fn_1_60F7C */

/* fzgx:begin fn_1_60F80 */
// fn_1_60F80: empty in retail (single blr).

void fn_1_60F80(void) {
}
/* fzgx:end fn_1_60F80 */

/* fzgx:begin fn_1_60F84 */
void fn_1_60F84(EffectObject *obj)
{
    f32 t;
    f64 d;
    f32 k = 0.96f;

    obj->vel.x = obj->vel.x * k;
    obj->vel.y = obj->vel.y * k;
    obj->vel.z = obj->vel.z * k;
    obj->pos.x = obj->pos.x + obj->vel.x;
    obj->pos.y = obj->pos.y + obj->vel.y;
    obj->pos.z = obj->pos.z + obj->vel.z;
    /* held in a double so the product and sum stay separate (fmul; fadd; frsp) */
    d = 0.1 * (obj->scale_target - obj->scale);
    obj->scale = obj->scale + d;

    if (obj->timer < 20) {
        t = 1.0f + (-0.05f * obj->timer);
        /* the common factor is CSE'd by the compiler; a named local would
           coalesce it with the chain and move the color load's */
        obj->color.x = obj->color.x * (1.0f - t);
        obj->color.y = obj->color.y * (1.0f - t);
        obj->color.z = obj->color.z * (1.0f - t);
    }
}
/* fzgx:end fn_1_60F84 */

/* fzgx:begin fn_1_61070 */
void fn_1_61070(EffectObject *self) {
    EfxData data;
    Fade fade;
    Vec3 vector;
    void *id = self->model;
    f32 radius = self->scale;
    f32 distance;
    f32 scale;

    lbl_8006D9D8(&self->pos);
    lbl_8006D7B0();
    mathutil_mtxA_rotate_z(self->rot.z);

    psvec_set(&vector, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    distance = lbl_8006D0B4(mathutil_sum_of_sq_3(vector.x, vector.y, vector.z));
    if (distance > 0.1f + radius) {
        lbl_8006DB74(&fade);
        lbl_8006D848((distance - radius) / distance);
        lbl_8006DFC4(&fade);
    }

    memset((u8 *)&data, 0, 0x40);
    lbl_8006DB74(data.mtx);
    scale = 0.70710677f * self->scale;
    data.field0 = scale;
    data.color[0] = (255.0f * self->color.x);
    data.color[1] = (255.0f * self->color.y);
    data.color[2] = (255.0f * self->color.z);
    data.color[3] = 0xff;
    data.field4 = scale;
    ptclput_add_pair(&data, id);
}
/* fzgx:end fn_1_61070 */

/* fzgx:begin fn_1_611EC */
void fn_1_611EC(EffectObject *p, u32 unused1, u32 unused2, u32 unused3)
{
	if (p->timer == 0) {
		f32 t = fn_1_584AC() / 32767.0f;
		f64 d = 12.0 * t;
		p->timer = (12.0 + d);
	}

	p->unk_E = 0;

	if (0.0f == p->scale) {
		f32 t = fn_1_584AC() / 32767.0f;
		p->scale = (1.0 + t);
	}

	p->rot.x = fn_1_584AC();
	p->rot.y = fn_1_584AC();
	p->rot.z = fn_1_584AC();

	p->unk_38 = fn_1_45D0(__OSCurrHeap, 0xF0, "effect.c", 0x1573);
}
/* fzgx:end fn_1_611EC */

/* fzgx:begin fn_1_61370 */
void fn_1_61370(EffectObject *p) {

    Obj_1_data_1CC74_Target *target = lbl_1_data_1CC74;
    Vec3 up;
    Vec3 *trail;
    f32 s;
    f32 k;
    f32 dot;

    p->vel.x += (f64)(0.003 * target->unk_0);
    p->vel.y += (f64)(0.003 * target->unk_4);
    p->vel.z += (f64)(0.003 * target->unk_8);

    lbl_8006D8D8(p->rot.y);
    mathutil_mtxA_rotate_x(p->rot.x);
    mathutil_mtxA_rotate_z(p->rot.z);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    lbl_8006E1C0(&up, &up);

    /* reflect the velocity off the rotated up axis */
    s = -0.9f * mathutil_vec_dot_prod((Vec3 *)&up, (Vec3 *)&p->vel);
    p->vel.x += up.x * s;
    p->vel.y += (up.y * s);
    p->vel.z += (up.z * s);
    p->vel.x *= 0.95f;
    p->vel.y *= 0.95f;
    p->vel.z *= 0.95f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;

    k = 512.0f / p->scale;
    (&p->rot_vel.x)[0] += (s32)(k * (p->vel.x + p->vel.y));
    (&p->rot_vel.x)[1] += (s32)(k * (p->vel.y + p->vel.z));
    (&p->rot_vel.x)[2] += (s32)(k * (p->vel.z + p->vel.x));
    (&p->rot_vel.x)[0] -= (&p->rot_vel.x)[0] >> 5;
    (&p->rot_vel.x)[1] -= (&p->rot_vel.x)[1] >> 5;
    (&p->rot_vel.x)[2] -= (&p->rot_vel.x)[2] >> 5;
    p->rot.x += (&p->rot_vel.x)[0];
    p->rot.y += (&p->rot_vel.x)[1];
    p->rot.z += (&p->rot_vel.x)[2];

    if (p->unk_14 > 20) {
        p->unk_14 = 0;
    }
    trail = p->unk_38;
    trail[p->unk_14].x = p->pos.x;
    trail[p->unk_14].y = p->pos.y;
    trail[p->unk_14].z = p->pos.z;
    p->unk_14++;

    if (p->unk_AC < 20) {
        p->unk_AC++;
    }
}
/* fzgx:end fn_1_61370 */

/* fzgx:begin fn_1_61640 */
void fn_1_61640(EffectObject *object) {
    f32 value = (1.0f);
    f32 output[3];
    f32 temp[3];
    f32 pz, py, px;

    fn_1_862D4(object->id, output);
    fn_1_8636C(object->id, lbl_801A6D00->mtxA);

    px = output[0];
    py = output[1];
    pz = output[2];

    mtx_set_translate((void *)LC_BASE, px, py, pz);

    lbl_8006E1B0(&object->pos.x, temp);
    lbl_8006D9D8(temp);
    mathutil_mtxA_rotate_y(object->rot.y);
    mathutil_mtxA_rotate_x(object->rot.x);
    mathutil_mtxA_rotate_z(object->rot.z);
    lbl_8006E14C(object->scale);
    fn_1_55FC4(object->scale);

    if (object->timer < 12) {
        value *= (0.0833333358f) * object->timer;
    }
    if (value < (1.0)) {
        fn_1_55FF0(value);
        fn_1_5557C(object->model);
    } else {
        fn_1_555D0(object->model);
    }
}
/* fzgx:end fn_1_61640 */

/* fzgx:begin fn_1_61760 */
// Dispatches the object's effect resource when one is available.

void fn_1_61760(EffectObject *object) {
    if (object->unk_38 != 0) {
        fn_1_46B4(__OSCurrHeap, (object->unk_38), "effect.c", 0x16c1);
    }
}
/* fzgx:end fn_1_61760 */

/* fzgx:begin fn_1_617A4 */
void fn_1_617A4(EffectObject *object) {
    f32 t;

    if (object->timer == 0) {
        lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
        object->timer = ((60.0f) *
            ((0.100000001f) + ((lbl_1_data_1D628 >> 16) & 0x7fff) / (32767.0f)));
    }

    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
    t = (0.0299999993f) * (((lbl_1_data_1D628 >> 16) & 0x7fff) / (32767.0f));
    object->unk_94.x = (0.0700000003f) + t;

    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
    t = (0.100000001f) * (((lbl_1_data_1D628 >> 16) & 0x7fff) / (32767.0f));
    object->unk_94.y = (0.0700000003f) + t;
}
/* fzgx:end fn_1_617A4 */

/* fzgx:begin fn_1_618B8 */
void fn_1_618B8(EffectObject *p)
{
	f32 s;
	s32 t;

	s = 1.0f - p->unk_94.x;
	p->vel.y += -0.004f;
	p->vel.x = p->vel.x * s;
	p->vel.y = p->vel.y * s;
	p->vel.z = p->vel.z * s;
	p->pos.x = p->pos.x + p->vel.x;
	p->pos.y = p->pos.y + p->vel.y;
	p->pos.z = p->pos.z + p->vel.z;
	p->unk_94.x = (0.05f * (p->unk_94.y - p->unk_94.x)) + p->unk_94.x;
	p->scale = (0.2f * (p->scale_target - p->scale)) + p->scale;
	t = p->timer;
	if (t < 15.0) {
		p->color.x = p->color.x * (1.0f - 1.0f / (t + 1));
		p->color.y = p->color.y * (1.0f - 1.0f / (t + 1));
		p->color.z = p->color.z * (1.0f - 1.0f / (t + 1));
	}
}
/* fzgx:end fn_1_618B8 */

/* fzgx:begin fn_1_619E4 */
void fn_1_619E4(EffectObject *obj) {
void *model;
f32 size;
f32 radius;
f32 len;
f32 s;
f32 dx, dz, dy;
f32 ox, oy;
fn_1_619E4_DrawParam param;
Vec3 end;
Vec3 start;
Vec3 mid;
Vec3 dir;
s16 rotX;
s16 rotY;
model = obj->model;
memset(&param, 0, sizeof(param));
radius = obj->scale;
lbl_8006DBAC(lbl_801A66CC->unk_0);
lbl_8006E1B0(&obj->prev_pos, &start);
lbl_8006DCA4();
if (test_sphere_in_frustum(&obj->pos, obj->scale)) {
lbl_8006E1B0(&obj->pos, &end);
if (end.z < 0.0f && start.z < 0.0f) {
dx = end.x - start.x;
dy = end.y - start.y;
size = obj->scale;
dir.x = dx;
dir.y = dy;
if (0.0f == dx && 0.0f == dy) {
lbl_8006E0A4(&obj->pos);
lbl_8006D7B0();
} else {
dir.z = 0.0f;
lbl_8006D668(&dir);
s = radius;
s *= 0.6f;
ox = dir.x * s;
oy = dir.y * s;
end.x = end.x + ox;
end.y = end.y + oy;
start.x = start.x - ox;
start.y = start.y - oy;
mid.x = 0.5f * (end.x + start.x);
mid.y = 0.5f * (end.y + start.y);
mid.z = 0.5f * (end.z + start.z);
len = lbl_8006D0B4(mathutil_vec_distance_sq(&end, &start));
fn_8006EDBC(&end, &start, &rotX, &rotY);
lbl_8006D7DC(&mid);
mathutil_mtxA_rotate_y(rotY);
mathutil_mtxA_rotate_x(rotX);
lbl_8006E15C(1.0f, 1.0f, len / radius);
mathutil_mtxA_rotate_x(0x4000);
fn_8006E294(&dir);
mathutil_mtxA_rotate_y(lbl_8006D24C(dir.x, dir.z));
}
lbl_8006DB74(param.mtx);
param.scale = 2.0f * size;
param.r = 255.0f * obj->color.x;
param.g = 255.0f * obj->color.y;
param.b = 255.0f * obj->color.z;
param.a = 0xFF;
ptclput_add_pair(&param, model);
}
}
}

/* fzgx:end fn_1_619E4 */

/* fzgx:begin fn_1_61C84 */
// fn_1_61C84: empty in retail (single blr).

void fn_1_61C84(void) {
}
/* fzgx:end fn_1_61C84 */

/* fzgx:begin fn_1_61C88 */
int fn_1_61D08();
int fn_1_61E60();
int fn_1_61EF4();
void fn_1_61C88(void *effect) {
    fn_1_61D08(effect);
}
/* fzgx:end fn_1_61C88 */

/* fzgx:begin fn_1_61CA8 */
void fn_1_61CA8(void *effect) {
    fn_1_61EF4(effect);
}
/* fzgx:end fn_1_61CA8 */

/* fzgx:begin fn_1_61CC8 */
void fn_1_61CC8(void *effect) {
    fn_1_620C4(effect);
}
/* fzgx:end fn_1_61CC8 */

/* fzgx:begin fn_1_61CE8 */
void fn_1_61CE8(void *effect) {
    fn_1_61E60(effect);
}
/* fzgx:end fn_1_61CE8 */

/* fzgx:begin fn_1_61D08 */
f32 lbl_1_data_1D8A4 = 3e+01f;

int fn_1_61D08(fn_1_61D08_EffectObject *obj) {
    EffectChild *child;
    u32 size;
    u32 random;
    f32 initial;
    f32 value;

    obj->unk_38 = fn_1_45D0(__OSCurrHeap, 0x24, "effect.c", 0x17a6);
    child = (EffectChild *)obj->unk_38;
    size = GXGetTexBufferSize(0x14, 0xe, 0, 0, 0);
    child->unk_20 = fn_1_45D0(__OSCurrHeap, size, "effect.c", 0x17ab);

    initial = 30.0f;
    lbl_1_data_1D8A4 = initial;
    obj->unk_10 = (s32)initial;
    obj->unk_b4 = 0.3f;

    random = ((0x41c64e6d) * (lbl_1_data_1D628)) + 0x3039;
    lbl_1_data_1D628 = random;
    obj->unk_54 = ((random >> 16) & 0x7fff);

    random = ((0x41c64e6d) * (lbl_1_data_1D628)) + 0x3039;
    lbl_1_data_1D628 = random;
    value = ((random >> 16) & 0x7fff);
    obj->unk_5a = (4096.0f * (value / 32767.0f - 0.5f));

    obj->unk_34 = EFFECT_MODEL(EFFECT_MODEL_38);
    return 1;
}
/* fzgx:end fn_1_61D08 */

/* fzgx:begin fn_1_61E60 */
// Releases the effect resources and clears the active effect references.

int fn_1_61E60(Fn1_61E60Object *object) {
    Fn1_61E60Node *node = object->unk_38;

    if (node != 0) {
        fn_1_4730( (u32)(__OSCurrHeap), (uintptr_t)(node->unk_20), 1, "effect.c", 0x17D5);
        node->unk_20 = 0;
        fn_1_46B4(__OSCurrHeap, (object->unk_38), "effect.c", 0x17D8);
        object->unk_38 = 0;
    }

    return 1;
}
/* fzgx:end fn_1_61E60 */

/* fzgx:begin fn_1_61EF4 */

int fn_1_61EF4(Obj_61EF4 *self) {
    f32 b[13];
    f32 a[3];
    s32 c;

    c = ++lbl_1_bss_6C864;
    if (c > 1) {
        self->b0 = 3;
    }
    fn_1_862D4(self->id18, a);
    fn_1_8636C(self->id18, b);
    lbl_8006DC6C(b);
    {
        f32 z, y, x;
        x = a[0];
        y = a[1];
        z = a[2];
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    self->f48 *= 0.98f;
    self->f4c *= 0.98f;
    self->p94[0] += self->f48;
    self->p94[1] += self->f4c;
    self->p94[2] += self->f50;
    lbl_8006E1B0( (Vec3 *)(self->p94), (Vec3 *)(self->m3c));
    lbl_8006DBAC((u8 *)self + 0xb8);
    lbl_8006DA50();
    lbl_8006DF44();
    lbl_8006E1B0( (Vec3 *)(self->m3c), (Vec3 *)(self->m3c));
    self->s5a = 0.98f * self->s5a;
    self->s54 += self->s5a;
    self->f2c *= 1.06f;
    self->f28 += self->f2c;
    if (self->n10 > 15) {
        self->fb4 = self->fb4 + (0.1f * (1.0f - self->fb4));
    } else {
        self->fb4 = self->fb4 * (1.0f - 1.0f / (self->n10 + 1));
    }
    return 1;
}

#undef GAME_MAIN_REL_EFFECT_TYPES_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end fn_1_61EF4 */

/* fzgx:begin fn_1_620C4 */
// fn_1_620C4: empty in retail (single blr).

void fn_1_620C4(void *effect) {
}
/* fzgx:end fn_1_620C4 */

/* fzgx:begin fn_1_620C8 */
typedef struct Fn1620C8Tex {
    u8 pad_00[0x20];
    void *data_20;
} Fn1620C8Tex;

typedef struct Fn1620C8Model {
    u8 pad_00[0x08];
    u8 sub_08[0x0C];
    f32 scale_14;
} Fn1620C8Model;

typedef struct Fn1620C8Obj {
    u8 pad_00[0x28];
    f32 scale_28;
    u8 pad_2C[0x08];
    Fn1620C8Model *model_34;
    Fn1620C8Tex *tex_38;
    u8 pos_3C[0x0C];
    u8 pad_48[0x6C];
    f32 col_B4;
    u8 rot_B8[0x0C];
} Fn1620C8Obj;

void fn_1_620C8(void *arg0)
{
    Fn1620C8Obj *self = (Fn1620C8Obj *)arg0;
    s32 w;
    s32 h;
    s32 hw;
    s32 hh;
    Fn1620C8Tex *tex = self->tex_38;
    Fn1620C8Model *obj;
    f32 col;
    f32 vp[6];

    GXGetViewportv(vp);
    w = ((vp[2] < 40.0f) ? vp[2] : 40.0f);
    h = ((vp[3] < 28.0f) ? vp[3] : 28.0f);
    hw = w >> 1;
    hh = h >> 1;
    GXSetViewport(vp[0], vp[1], w, h, 0.0f, 1.0f);
    fn_80074188((s32)vp[0], (s32)vp[1], w, h);
    col = self->col_B4;
    obj = self->model_34;
    lbl_8006DFE8(self->rot_B8);
    lbl_8006DA50();
    lbl_8006E0A4(self->pos_3C);
    lbl_8006E14C(self->scale_28 / obj->scale_14);
    mathutil_mtxA_rotate_x(-0x8000);
    if (test_sphere_in_frustum(obj->sub_08, self->scale_28) != 0) {
        fn_1_56000(1, 3, 0);
        fn_1_5621C(col, col, col, 1.0f);
        fn_80072558();
        fn_1_556B8(obj);
        fn_1_56000(1, 3, 1);
        fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
    }
    fn_80074918(1, 3, 1);
    fn_80074300((s32)vp[0], (s32)vp[1], w, h);
    fn_80074438(hw, hh, 0, 1);
    GXCopyTex(tex->data_20, 1);
    GXInitTexObj((Sig_GXInitTexObj_GXTexObj *)tex, tex->data_20, hw, hh, 0, 0, 0, 0);
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    fn_80074188((s32)vp[0], (s32)vp[1], (s32)vp[2], (s32)vp[3]);
}
/* fzgx:end fn_1_620C8 */

/* fzgx:begin fn_1_62360 */
#include "dolphin/GXVert.h"

typedef struct Fn162360Obj {
    u8 pad_00[0x10];
    s32 timer_10;
    u8 pad_14[0x24];
    void *obj_38;
    u8 pos_3C[0x0C];
    u8 pad_48[0x70];
    u8 rot_B8[0x0C];
} Fn162360Obj;

void fn_1_62360(void *arg0) {
    Fn162360Obj *self = (Fn162360Obj *)arg0;
    s32 inneralpha;
    void * obj;
 f32 radius, middle, outer;
 s32 alpha;
 s32 endalpha;
 s32 i;
 struct { f32 s,c; } sc;
 f32 center,y1,y2;
 obj = self->obj_38;
 lbl_8006DFE8(self->rot_B8);
 lbl_8006E0A4(self->pos_3C);
 fn_1_62794(obj);
 radius=5.0*(lbl_1_data_1D8A4-(f32)self->timer_10)/lbl_1_data_1D8A4;
 middle=1.5f*radius;
 outer=3.5f*radius;
lbl_8006D188((65536.0f*(self->timer_10%(2*(s32)lbl_1_data_1D8A4))/(2*(s32)lbl_1_data_1D8A4)));
alpha=(180.0f*lbl_8006D188((65536.0f*(self->timer_10%(2*(s32)lbl_1_data_1D8A4))/(2*(s32)lbl_1_data_1D8A4))));
endalpha=(0.0f*lbl_8006D188((65536.0f*(self->timer_10%(2*(s32)lbl_1_data_1D8A4))/(2*(s32)lbl_1_data_1D8A4))));
fn_800724C8();
fn_8007245C(0xa00);
fn_80074918(1,7,0);
GXLoadPosMtxImm(lbl_801A6D00->mtxA,0);
GXBegin(0x98,0,42);
center=0.0f;
for(i=0;i<=20;i++){
 inneralpha=((u8)center);
 lbl_8006D1B8((i*65536/20),&sc);
GXWGFifo.f32=center+(radius*sc.c);
y1=center+(radius*sc.s);
y2=center+(middle*sc.s);
GXWGFifo.f32=y1;
GXWGFifo.f32=0.0f;
GXColor4u8(0, 0, 0, inneralpha);
GXPosition3f32(center+(middle*sc.c), y2, 0.0f);
GXColor4u8(0, 0, 0, (alpha & 0xFF));
}
GXBegin(0x98,0,42);
center=0.0f;

for(i=0;i<=20;i++){
lbl_8006D1B8((i*65536/20),&sc);
GXWGFifo.f32=center+(middle*sc.c);
y1=center+(middle*sc.s);
y2=center+(outer*sc.s);
GXWGFifo.f32=y1;
GXWGFifo.f32=0.0f;
GXColor4u8(0, 0, 0, (alpha & 0xFF));
GXPosition3f32(center+(outer*sc.c), y2, 0.0f);
GXColor4u8(0, 0, 0, (endalpha & 0xFF));
}
fn_80074788(0);
#if VERSION != VERSION_JPN
fn_80073898(0);fn_80073C6C(0);
#endif
}
/* fzgx:end fn_1_62360 */

/* fzgx:begin fn_1_62794 */
void fn_1_62794(void *arg0) {
    s32 w;
    s32 h;
    void *buf;
    f32 half;
    f32 zero;
    u32 loc_7C[12];
    TexObj62794 loc_5C;
    f32 loc_44[6];
    f32 loc_28[7];
    f32 loc_10[6];

    buf = lbl_801A63D0;
    GXGetViewportv(loc_44);
    w = (s32)((2)[loc_44]) >> 1;
    h = (s32)((3)[loc_44]) >> 1;
    fn_80074300((s32)((0)[loc_44]), (s32)((1)[loc_44]), (s32)((2)[loc_44]), (s32)((3)[loc_44]));
    fn_80074438(w, h, 4, 1);
    GXCopyTex(buf, 0);
    GXInitTexObj(&loc_5C, buf, w, h, 4, 0, 0, 0);
#if VERSION == VERSION_JPN
    fn_80074788(0);
#endif
    fn_80072864(0);
    GXGetProjectionv(loc_28);
    lbl_8006DAEC();
    lbl_8006DAEC();
    lbl_8006D758();
    {
        f32 hh = -0.5f;
        f32 t = hh * ((1)[loc_28]);
        hh = 0.5f;
        lbl_801A6D00->mtxA[0][0] = t;
        lbl_801A6D00->mtxA[0][2] = hh + (hh * ((2)[loc_28]));
        lbl_801A6D00->mtxA[1][1] = hh * ((3)[loc_28]);
        lbl_801A6D00->mtxA[1][2] = hh + (hh * ((4)[loc_28]));
    }
    lbl_8006DB74(loc_7C);
    lbl_8006DB30();
    lbl_8006DFD8(loc_7C);
    GXLoadTexMtxImm(lbl_801A6D00->mtxA, 30, 0);
    lbl_8006DB30();
    zero = 0.0f;
    half = 0.5f;
    loc_10[0] = zero;
    loc_10[1] = half;
    loc_10[2] = zero;
    loc_10[3] = half;
    loc_10[4] = zero;
    loc_10[5] = zero;
    fn_80073A58(1, loc_10, 0);
    fn_80074788(1);
#if VERSION == VERSION_JPN
    fn_800747D0(2, 0, 1, 1, 0, 0, 2);
#else
    fn_800747D0(0, 0, 0, 0, 0, 0, 2);
    fn_800747D0(2, 0, 0, 1, 0, 0, 2);
#endif
    fn_80073778(&loc_5C, 0);
    fn_80073778(arg0, 1);
    fn_800745A4(0, 0, 0, 30, 0, 125);
    fn_800734A8(0, 0, 0, 4);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 15, 15, 15, 8);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 7, 7, 5);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80074918(1, 7, 0);
    fn_800720B0(0);
    fn_800728A8(1, 4, 1, 0);
    fn_800745A4(1, 0, 0, 30, 0, 125);
    fn_800738E0(0, 1, 1);
    fn_80073B50(0, 0, 0, 0, 1, 0, 0, 0, 0, 0);
    fn_80073678(1);
    fn_80074660(2);
    fn_80073898(1);
}
/* fzgx:end fn_1_62794 */

/* fzgx:begin fn_1_62AF8 */
/* Unknown retail object: .rodata 2C28, no retail code reads it. */
#if VERSION != VERSION_JPN
const u32 lbl_1_rodata_2C28[2] = {0xFFFFFFFF, 0xFFFFFFFF};
#endif

void fn_1_62AF8(EffectObject *obj) {
    u32 random;

    if (obj->timer == 0) {
        u32 r15;
        f32 ratio;

        random = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
        lbl_1_data_1D628 = random;
        r15 = (random >> 16) & 0x7FFF;
        ratio = r15 / 32767.0f;
        obj->timer = (30.0 + 60.0f * ratio);
    }

    obj->unk_E = 0;
    if (0.0f == obj->scale) {
        u16 r15a;
        u16 r15b;
        f32 qa;
        f32 qb;
        f64 da;
        f64 db;

        r15a = (lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 0x3039) >> 16 & 0x7FFF;
        qa = r15a / 32767.0f;

        r15b = (lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 0x3039) >> 16 & 0x7FFF;
        qb = r15b / 32767.0f;

        da = 0.02 * qa;
        db = 0.5 * qb;
        obj->scale = ((5.0f * (f32)(0.02 + da)) * (0.5 + db));
    }

    random = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
    lbl_1_data_1D628 = random;
    obj->rot.x = (random >> 16) & 0x7FFF;
    random = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
    lbl_1_data_1D628 = random;
    obj->rot.y = (random >> 16) & 0x7FFF;
    random = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
    lbl_1_data_1D628 = random;
    obj->rot.z = (random >> 16) & 0x7FFF;
}
/* fzgx:end fn_1_62AF8 */

/* fzgx:begin fn_1_62C84 */
void fn_1_62C84(EffectObject *p) {
 Obj_1_data_1CC74_Target *accel = lbl_1_data_1CC74;
 f32 factor;
 if ((s32)++lbl_1_bss_6C868 > 50) p->state = 3;
 if (fn_1_66B8(&p->pos.x, (1.0f)) == 0) p->state = 3;
 {
 p->vel.x += (f64)(0.03 * accel->unk_0);
 p->vel.y += (f64)(0.03 * accel->unk_4);
 p->vel.z += (f64)(0.03 * accel->unk_8);
 p->vel.x *= 0.94f;
 p->vel.y *= 0.94f;
 p->vel.z *= 0.94f;
 p->pos.x += p->vel.x;
 p->pos.y += p->vel.y;
 p->pos.z += p->vel.z;
 factor = 512.0f / (10.0f * p->scale);
 p->rot_vel.x += (s32)(factor * (p->vel.x + p->vel.y));
 p->rot_vel.y += (s32)(factor * (p->vel.y + p->vel.z));
 p->rot_vel.z += (s32)(factor * (p->vel.z + p->vel.x));
 p->rot_vel.x -= p->rot_vel.x >> 5;
 p->rot_vel.y -= p->rot_vel.y >> 5;
 p->rot_vel.z -= p->rot_vel.z >> 5;
 p->rot.x += p->rot_vel.x;
 p->rot.y += p->rot_vel.y;
 p->rot.z += p->rot_vel.z;
 }
}
/* fzgx:end fn_1_62C84 */

/* fzgx:begin fn_1_62E9C */
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

static inline f32 eff_dist_to(EffectObject *e, Vec3 *p) {
    return lbl_8006D0B4(mathutil_vec_distance_sq((Vec3 *)&e->pos, (Vec3 *)p));
}

void fn_1_62E9C(EffectObject *e) {
    struct EffPacket62E9C pkt;
    Vec3 tpos;
    Vec3 cam;
    f32 alpha;
    f32 dist;
    u32 count;
    u32 i;

    alpha = 1.0f;
    lbl_8006DCA4();
    lbl_8006E1B0(&e->pos, &tpos);
    lbl_8006D7DC(&tpos);
    mathutil_mtxA_rotate_y(e->rot.y);
    mathutil_mtxA_rotate_x(e->rot.x);
    mathutil_mtxA_rotate_z(e->rot.z);

    count = fn_1_58C4();
    fn_1_681C(0, &cam);
    dist = eff_dist_to(e, &cam);
    for (i = 1; i < count; i++) {
        fn_1_681C(i, &cam);
        /* the macro evaluates the distance twice, as retail does */
        if (dist < eff_dist_to(e, &cam)) {
            dist = dist;
        } else {
            dist = eff_dist_to(e, &cam);
        }
    }

    if (dist <= 5.0) {
        return;
    }
    if (dist < 20.0f) {
        dist = dist / 20.0f;
    } else {
        dist = 1.0f;
    }
    memset(&pkt, 0, sizeof(pkt));
    lbl_8006DB74(pkt.mtx);
    pkt.unk_0 = 0.70710677f * e->scale;
    if (e->timer < 12) {
        alpha *= 0.083333336f * e->timer;
    }
    pkt.color[0] = (dist * (255.0f * e->color.x * alpha));
    pkt.color[1] = (dist * (255.0f * e->color.y * alpha));
    pkt.color[2] = (dist * (255.0f * e->color.z * alpha));
    pkt.color[3] = 255.0f * dist;
    pkt.unk_4 = pkt.unk_0;
    ptclput_add_pair(&pkt, e->model);
}
#undef MIN
/* fzgx:end fn_1_62E9C */

/* fzgx:begin fn_1_6312C */
// fn_1_6312C: empty in retail (single blr).

void fn_1_6312C(void) {
}
/* fzgx:end fn_1_6312C */

/* fzgx:begin fn_1_63130 */
void fn_1_63130(EffectObject *obj) {
    obj->unk_AE = 0;
}
/* fzgx:end fn_1_63130 */

/* fzgx:begin fn_1_6313C */
void fn_1_6313C(EffectObject *p) {
    f32 t;
    s32 n;
    p->state = 2;
    lbl_1_bss_6C860 = lbl_1_bss_6C860 + 1;
    if (lbl_1_bss_6C860 > 150) {
        p->state = 3;
    }
    if (fn_1_66B8(&p->pos.x, p->scale) == 0) {
        p->state = 3;
    }
    t = 1.0f - p->drag;
    p->vel.x *= t;
    p->vel.y *= t;
    p->vel.z *= t;
    p->vel.y += -0.08f;
    p->vel.x += 0.001f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    p->drag = p->drag + (0.05f * (p->drag_target - p->drag));
    p->scale = p->scale + (0.01f * (p->scale_target - p->scale));
    p->unk_AE += p->unk_AC;
    n = p->timer;
    p->color.x = p->color.x * (1.0f - 1.0f / (n + 1));
    p->color.y = p->color.y * (1.0f - 1.0f / (n + 1));
    p->color.z = p->color.z * (1.0f - 1.0f / (n + 1));
}
/* fzgx:end fn_1_6313C */

/* fzgx:begin fn_1_632D4 */
void fn_1_632D4(EffectObject *obj) {
    struct fn_1_632D4_value { s32 a, b, c; } value;
    struct fn_1_632D4_data data;
    void *id;
    s32 red;
    s32 green;
    s32 blue;
    f32 color_scale;
    f32 size;

    id = obj->model;
    lbl_8006DCA4();
    lbl_8006E1B0(&obj->pos.x, &value);
    lbl_8006D7DC(&value);
    mathutil_mtxA_rotate_z(obj->unk_AE);
    memset(&data, 0, 0x40);
    lbl_8006DB74(&data.unk_08);

    size = 0.70710677f;
    size = size * obj->scale;
    data.unk_00 = size;
    color_scale = 255.0f;
    red = color_scale * obj->color.x;
    data.red = red;
    green = color_scale * obj->color.y;
    data.green = green;
    blue = color_scale * obj->color.z;
    data.alpha = 0xff;
    data.unk_04 = size;
    data.blue = blue;

    ptclput_add_pair(&data, id);
}
/* fzgx:end fn_1_632D4 */

/* fzgx:begin fn_1_633BC */
// fn_1_633BC: empty in retail (single blr).

void fn_1_633BC(void) {
}
/* fzgx:end fn_1_633BC */

/* fzgx:begin fn_1_633C0 */
void fn_1_633C0(EffectObject *obj) {
    Vec3 b[4];
    Vec3 a;
    Vec3 d;

    if (obj->timer == 0) {
        u32 r;
        r = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
        lbl_1_data_1D628 = r;
        obj->timer = (60.0f * (0.2f + ((0.2f * (((r >> 16) & 0x7FFF) / 32767.0f)))));
    }
    fn_1_862D4(obj->id, &a);
    fn_1_8645C(obj->id, &b);
    lbl_8006DC6C(&b);
    {
        f32 z, y, x;
        x = a.x;
        y = a.y;
        z = a.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    {
    Vec3 c = {0.0f, 0.0f, 0.0f};
    c.x = obj->unk_94.x;
    c.y = obj->unk_94.y;
    c.z = obj->unk_94.z;
    d = c;
    }
    lbl_8006E1B0(&d, &obj->pos);
    obj->prev_pos = obj->pos;
}
/* fzgx:end fn_1_633C0 */

/* fzgx:begin fn_1_63514 */
// fn_1_63514: empty in retail (single blr).

void fn_1_63514(void) {
}
/* fzgx:end fn_1_63514 */

/* fzgx:begin fn_1_63518 */
void fn_1_63518(Effect_63518_63518 *effect) {
    Vec3 *dst;
    u32 i;

    effect->unk14 = 0;
    effect->unkac = 0;
    effect->unkae = 0;
    effect->unkb0 = 0;
    effect->unk58 = 0;

    effect->unk60 = effect->unk3c;
    dst = effect->unk38;

    for (i = 0; i < fn_1_58C4() * 8; i++) {
        *dst++ = effect->unk3c;
    }
}
/* fzgx:end fn_1_63518 */

/* fzgx:begin fn_1_635BC */

/* Translation column of the current matrix in the locked cache. */

void fn_1_635BC(EffectObject *e) {
    Vec3 pos;
    Vec3 offset;
    Vec3 tmp;
    u32 flags;
    f32 rnd;
    f32 scale;

    flags = fn_1_864E8(e->id);
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (((flags & 0x8) || (flags & 0x20000)) && PPC_RLWNM(e->flags, 19, 31, 31)) {
        e->timer++;
    } else {
        e->rot_vel.x *= 0.98f;
        e->rot_vel.y *= 0.98f;
        e->flags &= ~0x2000;
    }

    fn_1_862D4(e->id, &pos);
{
    f32 mtx[3][4];
    fn_1_8645C(e->id, mtx);
    lbl_8006DC6C(mtx);
}
    {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    e->rot.y += e->rot_vel.y;
    e->rot.x += e->rot_vel.x;
    mathutil_mtxA_rotate_y(e->rot.y);
    mathutil_mtxA_rotate_x(e->rot.x);
    {
        Vec3 init = { 0.0f, 0.0f, 0.0f };
        tmp = init;
    }
    tmp.x = e->unk_94.x;
    tmp.y = e->unk_94.y;
    tmp.z = e->unk_94.z;
    offset = tmp;
    lbl_8006E1B0(&offset, &e->pos);

    e->unk_B4 = 0.5f * e->timer;
    lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41C64E6D + 12345;
    rnd = 0.8f + (0.2f * (((lbl_1_data_1D628 >> 16) & 0x7FFF) / 32767.0f));
    e->color.x = 255.0f * (0.5f * (1.0f + rnd)) / 255.0f;
    scale = 136.0f * rnd / 255.0f;
    e->color.y = scale;
    e->color.z = scale;
    if (e->timer < 30) {
        e->color.x *= scale = 1.0f - (1.0f + (-0.03f * e->timer));
        e->color.y *= scale;
        e->color.z *= scale;
    }
}
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end fn_1_635BC */

/* fzgx:begin fn_1_63858 */
void fn_1_63858(EffectObject *object) {
    struct LocalData local;
    struct fn_1_63858_Event *event;
    void *target;

    fn_1_862D4(object->id, &local);
    lbl_8006DCA4();
    if (test_sphere_in_frustum(&local, 6.0f) != 0) {
        target = ord_tbl_get_entry_for_pos(&local);
        event = (struct fn_1_63858_Event *)ord_tbl_alloc_node(0xc);
        if (event != 0) {
            event->callback = (void *)fn_1_638E8;
            event->owner = object;
            ord_tbl_insert_node( (void **)(target), (void **)(event));
        }
    }
}
/* fzgx:end fn_1_63858 */

/* fzgx:begin fn_1_638E8 */
void fn_1_638E8(struct fn_1_638E8_Arg0 *arg0) {
    u32 v33;
    s16 v2;
    Vec3 *v52;
    Vec3 *v17;
    struct fn_1_638E8_row *v38;
    s16 v14;
    EffectObject *v0;
    u32 v35;
    u32 v1;
    EffectModel *v42;
    f64 v18;
    f32 (*v19)[4];
    f32 v20, v21, v24;
    u32 v25;
    f32 v47, v46, v45, v44, v43;
    f32 v31;
    f32 v30;
    u32 v37;
    u32 v41;
    u32 v49;
    f32 v48, v50, v51, v53;
    f32 v57, v58, v59;
    f32 v54, v55;
    f32 v61;
    struct { f32 a[12]; } loc_80;
    struct { u32 a[12]; } loc_50;
    struct Sig_fn_1_9EA94_fn_1_9EA94_Arg0_638E8 loc_38;
    struct Sig_fn_1_867CC_fn_1_867CC_Arg1 loc_2C;
    Vec3 loc_20;
    Vec3 loc_14;
    u8 loc_10, loc_C, loc_8;
    s32 t0;
    s32 t4;
    s32 t5;
    s32 t6;
    s32 t13;

    v0 = (EffectObject *)arg0->unk_8;
    t0 = fn_1_5910();
    if (camera_get_entry_field_0xa4((t0 & 0xFF)) == 0 &&
        (s32)fn_1_707C((v0->id & 0xFF)) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    fn_1_867CC(v0->id, &loc_2C);
    t4 = fn_1_3F164();
    if (t4 != 0) {
        t5 = fn_1_5910();
        switch (t5) {
        case 0: v2 = ((v0->unk_AC - 1) % 8); break;
        case 1: v2 = ((v0->unk_AE - 1) % 8); break;
        case 2: v2 = ((v0->unk_B0 - 1) % 8); break;
        case 3: v2 = ((v0->rot.z - 1) % 8); break;
        default: v2 = ((v0->unk_AC - 1) % 8); break;
        }
    } else {
        struct fn_1_638E8_row *v15;
        t6 = fn_1_5910();
        switch (t6) {
        case 0: v14 = v0->unk_AC; break;
        case 1: v14 = v0->unk_AE; break;
        case 2: v14 = v0->unk_B0; break;
        case 3: v14 = v0->rot.z; break;
        default: v14 = v0->unk_AC; break;
        }
        v15 = v0->unk_38;
        v17 = &v15->a[v14] + fn_1_5910() * 8;
        lbl_8006DCA4();
        lbl_8006E1B0((Vec3 *)&v0->pos, v17 + 1);
        v18 = 0.5;
        v19 = lbl_801A66CC->unk_0;
        loc_20.x = v18 * (v0->pos.x + v0->prev_pos.x);
        loc_20.y = v18 * (v0->pos.y + v0->prev_pos.y);
        loc_20.z = v18 * (v0->pos.z + v0->prev_pos.z);
        v20 = v18 * (lbl_801A6D00->mtxB[0][3] + v19[0][3]);
        v21 = v18 * (lbl_801A6D00->mtxB[1][3] + v19[1][3]);
        v24 = v18 * (lbl_801A6D00->mtxB[2][3] + v19[2][3]);
        fn_8006F9A4(0.5f, (Vec3 *)v19, (Vec3 *)lbl_801A6D00->mtxB, &loc_80);
        loc_80.a[3] = v20;
        loc_80.a[7] = v21;
        loc_80.a[11] = v24;
        lbl_8006DBAC((Vec3 *)&loc_80);
        lbl_8006E1B0(&loc_20, (Vec3 *)v17);
        v25 = v0->unk_14;
        if ((s32)v25 < 8) {
            v0->unk_14 = v25 + 2;
            v2 = ((v14 + 2) % 8);
        } else {
            v0->unk_14 = 8;
            v2 = ((v14 + 2) % 8);
        }
        t13 = fn_1_5910();
        switch (t13) {
        case 0: v0->unk_AC = v2; break;
        case 1: v0->unk_AE = v2; break;
        case 2: v0->unk_B0 = v2; break;
        case 3: v0->rot.z = v2; break;
        default: v0->unk_AC = v2; break;
        }
    }

    v30 = 0.1f;
    v31 = 1.0f;
    v33 = 0x41C64E6D;

    v43 = 0.8f;
    v44 = 255.0f;
    v45 = 0.125f;
    v46 = 0.5f;
    v47 = 32767.0f;
    v35 = 0;
    while (v35 < v0->unk_14) {
        v38 = v0->unk_38;
        v52 = &v38->a[v2] + fn_1_5910() * 8;
        v48 = v30 * v0->unk_B4;
        v41 = v35 / v0->unk_14;
        v50 = v48 * (v31 - v41);
        v42 = (EffectModel *)EFFECT_MODEL(EFFECT_MODEL_14);
        v37 = lbl_1_data_1D628 * v33 + 12345;
        v49 = (v37 >> 16) & 0x7FFF;
        lbl_1_data_1D628 = v37;
        v51 = v43 * v50;
        v53 = v45 + (v46 * v50);
        v54 = v30 + v51;
        v55 = v44 * (v53 * (v31 + (v49 / v47)));
        v55 = v55 * (v31 - (v35 / v0->unk_14));
        if ((u8)v1 != 0) {
            v54 *= 0.4f;
            v55 *= 1.5f;
        }
        fn_80074788(0);
        fn_80072864(0);
        fn_800745A4(0, 1, 4, 60, 0, 125);
        fn_800734A8(0, 0, 0, 255);
        fn_80072AB0(0, 0, 0);
        fn_800735C8(0, 12);
        fn_80073620(0, 28);
        fn_80073C6C(0);
        fn_80072C24(0, 15, 15, 15, 14);
        fn_80072D64(0, 0, 0, 0, 1, 0);
        fn_80072CC4(0, 7, 6, 4, 7);
        fn_80072E20(0, 0, 0, 0, 1, 0);
        fn_80073678(1);
        fn_80074660(1);
        fn_80074918(1, 3, 0);
        fn_800720B0(0);
        fn_800728A8(1, 4, 1, 0);
        fn_80073778(v42->unk_24, 0);
        memset(&loc_38, 0, 24);
        v57 = v55 * v0->color.x;
        v58 = v55 * v0->color.y;
        v59 = v55 * v0->color.z;
        loc_10 = __OSf32tou8(v57);
        loc_38.color[0] = loc_10;
        loc_C = __OSf32tou8(v58);
        loc_38.color[1] = loc_C;
        loc_8 = __OSf32tou8(v59);
        loc_38.color[3] = 255;
        loc_38.color[2] = loc_8;
        loc_14 = *(Vec3 *)v52;
        lbl_8006D7B0();
        mathutil_mtxA_set_translate((Vec3 *)&loc_14);
        if (test_sphere_in_frustum((void *)&v42->unk_8, v54) != 0) {
            f32 x = loc_14.x;
            f32 y = loc_14.y;
            f32 z = loc_14.z;
            v61 = lbl_8006D0B4(mathutil_sum_of_sq_3(x, y, z));
            if (v61 > 0.1f + v54) {
                lbl_8006DB74(&loc_50);
                lbl_8006D848((v61 - v54) / v61);
                lbl_8006DFC4(&loc_50);
            }
            loc_38.unk_0 = v42->unk_8;
            loc_38.unk_C = 0.7071067690849304f * v54;
            loc_38.unk_10 = 0;
            bg_draw_sprite(&loc_38);
        }
        v35++;
        v2 = ((v2 + 1) % 8);
    }
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
/* fzgx:end fn_1_638E8 */

/* fzgx:begin fn_1_64098 */
void fn_1_64098(EffectObject *object) {
    object->unk_AE = 0;
}
/* fzgx:end fn_1_64098 */

/* fzgx:begin fn_1_640A4 */
void fn_1_640A4(u8 *arg0) {
    EffectObject *o = (EffectObject *)arg0;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    s32 temp_r0;

    o->state = 2;
    temp_r0 = lbl_1_bss_6C860 + 1;
    lbl_1_bss_6C860 = temp_r0;
    if (temp_r0 > 0x96) {
        o->state = 3;
    }
    if (fn_1_66B8(&o->pos, o->scale) == 0) {
        o->state = 3;
    }
    temp_f2 = (1.0f) - o->drag;
    o->vel.x = o->vel.x * temp_f2;
    o->vel.y = o->vel.y * temp_f2;
    o->vel.z = o->vel.z * temp_f2;
    o->unk_AC = (s16) ((f32) (o->unk_AC) * temp_f2);
    if (!(((o->flags) >> 0x11U) & 1)) {
        o->vel.y += (0.00800000038f);
    } else {
        o->vel.y += (0.00400000019f);
    }
    temp_f1 = (0.00100000005f);
    temp_f2 = (0.0500000007f);
    temp_f3 = (0.00999999978f);
    o->vel.x = o->vel.x + temp_f1;
    o->pos.x = o->pos.x + o->vel.x;
    o->pos.y = o->pos.y + o->vel.y;
    o->pos.z = o->pos.z + o->vel.z;
    o->unk_AE = (s16) ((o->unk_AE) + (o->unk_AC));
    temp_f4 = o->drag;
    temp_f0 = temp_f2 * (o->drag_target - temp_f4);
    o->drag = temp_f4 + temp_f0;
    temp_f4 = o->scale;
    temp_f0 = temp_f3 * (o->scale_target - temp_f4);
    o->scale = temp_f4 + temp_f0;
    if (o->scale_target > (50.0f)) {
        temp_r0 = o->timer;
        if (temp_r0 < 0xDC) {
            var_f1 = temp_r0;
            var_f1 = (0.0045454544f) * var_f1;
        } else {
            var_f1 = (1.0f);
        }
    } else {
        temp_r0 = o->timer;
        if (temp_r0 < 0x46) {
            var_f1 = temp_r0;
            var_f1 = (0.0142857144f) * var_f1;
        } else {
            var_f1 = (1.0f);
        }
    }
    o->color.x = o->color.x * var_f1;
    o->color.y = o->color.y * var_f1;
    o->color.z = o->color.z * var_f1;
}
/* fzgx:end fn_1_640A4 */

/* fzgx:begin fn_1_642E8 */
void fn_1_642E8(EffectObject *self) {
    f32 value;
    void *state;
    EffectNode *node;

    value = self->scale / 1e+01f;
    lbl_8006DCA4();
    if (test_sphere_in_frustum(&self->pos, value)) {
        state = ord_tbl_get_entry_for_pos(&self->pos);
        node = ord_tbl_alloc_node(0xc);
        if (node != 0) {
            node->callback = (void *)fn_1_64388;
            node->owner = self;
            ord_tbl_insert_node( (void **)(state), (void **)(node));
        }
    }
}
/* fzgx:end fn_1_642E8 */

/* fzgx:begin fn_1_64388 */
#include "mathutil_lc.h"
#include "game/rand.h"
void fn_1_64388(ArgObj *arg0) {
 SelfObj_64388 *obj;
 NodeObj_64388 *node;
 Vec3 pos;
 Vec3 dir;
 Mtx mtx;
 f32 scale;
 f32 alpha;
 f32 ratio;
 f32 len;
 obj=arg0->obj;
 lbl_8006DCA4();
 lbl_8006E1B0(&obj->pos,&pos);
 scale=obj->size/10.0f;
 node=obj->node;
 if(pos.z > -1.1920928955078125e-7f) return;
 ratio=get_perspective_tan();
 ratio=(240.0f*((2.0f*node->f14)*scale))/(-pos.z*ratio);
 alpha=1.0f;
 if(ratio<10.0f) return;
 if(ratio<20.0f) alpha*= (ratio-10.0f)/10.0f;
 if(ratio>2000.0f) return;
 if(ratio>1000.0f) alpha*=1.0f-(ratio-1000.0f)/1000.0f;
 lbl_8006D7DC(&pos);
 psvec_set(&dir,mathutilData->mtxA[2][3],mathutilData->mtxA[1][3],mathutilData->mtxA[0][3]);
 len=lbl_8006D0B4(mathutil_sum_of_sq_3(dir.x,dir.y,dir.z));
 if(len>2.1f) {
 lbl_8006DB74(&mtx);
 lbl_8006D848((len-2.0f)/len);
 lbl_8006DFC4(&mtx);
 }
 mathutil_mtxA_rotate_z(obj->angle);
 lbl_8006E14C(scale);
 fn_1_55FC4(scale);
 fn_1_56000(1,3,0);
 fn_80072558();
 fn_1_5621C(obj->x,obj->y,obj->z,obj->age<60 ? (0.01666666753590107f*obj->age)*alpha : alpha);
 fn_1_556B8(node);
 fn_1_56000(1,3,1);
 fn_1_5621C(1.0f,1.0f,1.0f,1.0f);
}
/* fzgx:end fn_1_64388 */

/* fzgx:begin fn_1_645C8 */
// fn_1_645C8: empty in retail (single blr).

void fn_1_645C8(void) {
}
/* fzgx:end fn_1_645C8 */

/* fzgx:begin fn_1_645CC */
// fn_1_645CC: empty in retail (single blr).

void fn_1_645CC(void) {
}
/* fzgx:end fn_1_645CC */

/* fzgx:begin fn_1_645D0 */
// fn_1_645D0: empty in retail (single blr).

void fn_1_645D0(void) {
}
/* fzgx:end fn_1_645D0 */

/* fzgx:begin fn_1_645D4 */
void fn_1_645D4(EffectObject *arg0) {
    Vec3 pos;
    Vec3 rnd2;
    u8 mtx[0x30];
    fn_1_862D4(arg0->id, &pos);
    fn_1_8636C(arg0->id, mtx);
{
    Vec3 rnd = {0.0f, 0.0f, 0.0f};
    rnd.x = 0.2 * (rand15() / 32767.0f);
    rnd.y = 0.2 * (rand15() / 32767.0f);
    rnd.z = 0.2 * (rand15() / 32767.0f);
    rnd2 = rnd;
}
    lbl_8006D5A4(&arg0->unk_94, &rnd2, &arg0->unk_94, 0.05f);
    lbl_8006DC6C(mtx);
    {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    lbl_8006E1B0(&arg0->unk_94, &arg0->pos);
}
/* fzgx:end fn_1_645D4 */

/* fzgx:begin fn_1_64760 */
/* Fixed engine address; three floats at 0xc, 0x1c, 0x2c. */

void fn_1_64760(EffectObject *self) {
struct Fn15D718Work work;
struct Fn15D718Tmp tmp;
void *object;
f32 radius;
f32 distance;
f32 alpha;
f32 v[3];
object = self->model;
radius = self->scale;
lbl_8006D9D8(&self->pos.x);
lbl_8006D7B0();
psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
distance = lbl_8006D0B4(mathutil_sum_of_sq_3(v[0], v[1], v[2]));
if (distance > 0.1f + radius) {
lbl_8006DB74(&tmp);
lbl_8006D848((distance - radius) / distance);
lbl_8006DFC4(&tmp);
}
memset(&work, 0, 0x40);
lbl_8006DB74(&work.sub);
alpha = 0.70710677f * self->scale;
work.alpha = alpha;
work.red = (255.0f * self->color.x);
work.green = (255.0f * self->color.y);
work.blue = (255.0f * self->color.z);
work.alphaByte = 0xff;
work.alpha2 = alpha;
ptclput_add_pair(&work, object);
}
/* fzgx:end fn_1_64760 */

/* fzgx:begin fn_1_648D4 */
// fn_1_648D4: empty in retail (single blr).

void fn_1_648D4(void) {
}
/* fzgx:end fn_1_648D4 */

/* fzgx:begin fn_1_648D8 */
// fn_1_648D8: empty in retail (single blr).

void fn_1_648D8(void) {
}
/* fzgx:end fn_1_648D8 */

/* fzgx:begin fn_1_648DC */
void fn_1_648DC(EffectObject *effect) {
    Vec3 normal;
    Vec3 d;
    Vec3 side;
    Vec3 up;
    u32 out;
    s32 checkpoint;
    Surface648DC *surface;
    f32 retain;
    f32 push;
    f32 depth;
    f32 len;
    f32 y;
    f32 z;
    f32 up_weight;
    f32 side_weight;
    s16 rot_x;
    s16 rot_z;
    f32 dot;
    f32 x;
    f32 vdot;

    retain = 1.0f - effect->drag;
    effect->vel.x *= retain;
    effect->vel.y *= retain;
    effect->vel.z *= retain;
    effect->vel.y += -0.03f;
    effect->pos.x += effect->vel.x;
    effect->pos.y += effect->vel.y;
    effect->pos.z += effect->vel.z;
    effect->rot_vel.x -= effect->rot_vel.x >> 5;
    effect->rot_vel.y -= effect->rot_vel.y >> 5;
    effect->rot_vel.z -= effect->rot_vel.z >> 5;
    effect->rot.x += effect->rot_vel.x;
    effect->rot.y += effect->rot_vel.y;
    effect->rot.z += effect->rot_vel.z;
    effect->drag += (0.03f * (effect->drag_target - effect->drag));

    checkpoint = fn_1_8C66C(effect->id);
    if (fn_1_15578(&effect->pos, &effect->prev_pos, &out, &normal, 0x40005, &checkpoint, 1, 0, 0, 0) == 0) {
        return;
    }
    d.x = effect->pos.x - effect->prev_pos.x;
    d.y = effect->pos.y - effect->prev_pos.y;
    d.z = effect->pos.z - effect->prev_pos.z;
    surface = effect->model;
    if (effect->scale < 0.04) {
        effect->vel.x *= 0.98;
        effect->vel.y *= 0.98;
        effect->vel.z *= 0.98;
    } else {
        effect->vel.x *= 0.96;
        effect->vel.y *= 0.96;
        effect->vel.z *= 0.96;
    }
    dot = mathutil_vec_dot_prod((Vec3 *)&normal, (Vec3 *)&d);
    if (dot < 0.025) {
        depth = (surface->unk_14 * effect->scale) - dot;
        effect->unk_A0 = normal;
        effect->scale_target = depth;
        vdot = mathutil_vec_dot_prod((Vec3 *)&effect->vel, (Vec3 *)&normal);
        if (vdot < 0.0) {
            push = vdot;
            push *= -1.0;
            effect->vel.x = effect->vel.x + (push * normal.x);
            effect->vel.y = effect->vel.y + (push * normal.y);
            effect->vel.z = effect->vel.z + (push * normal.z);
            effect->vel.x *= 0.8;
            effect->vel.y *= 0.8;
            effect->vel.z *= 0.8;
            if (effect->scale < 0.04) {
                push *= 0.5f;
            } else {
                push *= 0.3f;
            }
            effect->vel.x = effect->vel.x + (push * normal.x);
            effect->vel.y = effect->vel.y + (push * normal.y);
            effect->vel.z = effect->vel.z + (push * normal.z);
        }

        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        side = normal;
        lbl_8006D8D8(effect->rot.y);
        mathutil_mtxA_rotate_x(effect->rot.x);
        mathutil_mtxA_rotate_z(effect->rot.z);
        lbl_8006E1C0(&up, &up);
        if ((up.x * normal.x) + (up.y * normal.y) + (up.z * normal.z) < 0.0) {
            side.x = -side.x;
            side.y = -side.y;
            side.z = -side.z;
        }
        up_weight = 0.95f;
        x = side.x;
        side_weight = 0.05f;
        up.x = (x * side_weight) + (up.x * up_weight);
        up.y = (side.y * side_weight) + (up.y * up_weight);
        up.z = (side.z * side_weight) + (up.z * up_weight);
        lbl_8006D668(&up);
        rot_x = effect->rot.x;
        rot_z = effect->rot.z;
        lbl_8006D8D8(-effect->rot.y);
        mathutil_mtxA_rotate_x(0);
        lbl_8006E1C0(&up, &up);
        effect->rot.x = lbl_8006D24C(up.z, up.y);
        z = up.z;
        y = up.y;
        len = mathutil_sum_of_sq_2(z, y);
        effect->rot.z = -lbl_8006D24C(up.x, lbl_8006D0B4(len));
        effect->rot_vel.x >>= 2;
        effect->rot_vel.x += (effect->rot.x - rot_x) >> 2;
        effect->rot_vel.y -= effect->rot_vel.y >> 4;
        effect->rot_vel.z >>= 2;
        effect->rot_vel.z += (effect->rot.z - rot_z) >> 2;
    }
}

/* fzgx:end fn_1_648DC */

/* fzgx:begin fn_1_64E1C */
void fn_1_64E1C(EffectObject *arg0) {
    f32 v0;
    uintptr_t v1;
    f32 v2;
    f32 v3;
    u32 v4;
    f32 v5;
    struct { f32 a[3]; } loc_8;
    v0 = arg0->scale_target;
    v1 = (uintptr_t)arg0->model;
    loc_8.a[0] = (arg0->pos.x + (v0 * arg0->unk_A0.x));
    loc_8.a[1] = (arg0->pos.y + (v0 * arg0->unk_A0.y));
    v2 = arg0->pos.z;
    loc_8.a[2] = (v2 + (v0 * arg0->unk_A0.z));
    v3 = arg0->scale;
    lbl_8006D9D8(&loc_8);
    mathutil_mtxA_rotate_y(arg0->rot.y);
    mathutil_mtxA_rotate_x(arg0->rot.x);
    mathutil_mtxA_rotate_z(arg0->rot.z);
    lbl_8006E14C(v3);
    fn_1_55FC4(v3);
    fn_80072558();
    v4 = arg0->timer;
    if ((s32)v4 < 20) {
        v5 = (0.05f * (s32)v4);
    } else {
        v5 = 1.0f;
    }
    fn_1_55FF0(v5);
    fn_1_55210((void *)v1);
}
/* fzgx:end fn_1_64E1C */

/* fzgx:begin fn_1_64F2C */

void fn_1_64F2C(EffectObject *obj) {
    f32 random;
    f32 scaled;
    f32 offset;

    if (obj->timer == 0) {
{
    u32 value;
        value = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
        lbl_1_data_1D628 = value;
        random = ((value >> 16) & 0x7fff) / 32767.0f;
}
        scaled = 0.25f * random;
        offset = 0.3f + scaled;
        obj->timer = (60.0f * offset);
    }
}
/* fzgx:end fn_1_64F2C */

/* fzgx:begin fn_1_64FB8 */
void fn_1_64FB8(void *arg0) {
    ClosureEffectMatrix matrix;
    Vec3 position;
    Vec3 offset;
    Vec3 displacement;
    EffectObject *p=arg0;
    u8 *entry;
    f32 f9,gain,v0,v1,v2;
    u32 random;
    p->rot_vel.x *= (0.980000019f);
    p->rot_vel.y *= (0.980000019f);
    entry=fn_1_86254(p->id);
    fn_1_862D4(p->id,&position);
    fn_1_8636C(p->id,&matrix);
    lbl_8006DC6C(&matrix);
    {
        f32 z,y,x;
        x=position.x; y=position.y; z=position.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    if((s8)entry[0x475] != -1 && fn_1_6EC0(entry[0x475]) && camera_get_entry_field_0xa4(entry[0x475])==0) {
        Vec3 default_displacement = {0.0f, 0.0f, 0.0f};
        default_displacement.z=-3.0f;
        displacement=default_displacement;
        lbl_8006E1B0(&displacement,&displacement);
        {
            f32 z,y,x;
            x=displacement.x; y=displacement.y; z=displacement.z;
            mtx_set_translate((void *)LC_BASE, x, y, z);
        }
    }
    p->rot.x+=p->rot_vel.x;
    p->rot.y+=p->rot_vel.y;
    mathutil_mtxA_rotate_y(p->rot.y);
    mathutil_mtxA_rotate_x(p->rot.x);
    {
        Vec3 default_offset = {0.0f, 0.0f, 0.0f};
        default_offset.z=0.5 * -p->scale;
        offset=default_offset;
    }
    lbl_8006E1B0(&offset,&p->pos);
    p->scale=p->scale+(0.01f*(p->scale_target-p->scale));
    p->unk_B4=0.5f*(f32)p->timer;
    random=(lbl_1_data_1D628)*1103515245u+12345u;
    lbl_1_data_1D628=random;
    gain=0.8f+(0.2f*(((random>>16)&0x7fffu)/32767.0f));
    p->color.x=(255.0f*(0.5f*(1.0f+gain)))/255.0f;
    {
        f32 spread=(136.0f*gain)/255.0f;
        p->color.y=spread;
        p->color.z=spread;
    }
}
/* fzgx:end fn_1_64FB8 */

/* fzgx:begin fn_1_65268 */
void fn_1_65268(EffectObject *object) {
    u8 local[4];
    void *result;
    Event *event;

    fn_1_862D4(object->id, local);
    lbl_8006DCA4();
    if (test_sphere_in_frustum(&object->pos.x, object->scale) != 0) {
        result = ord_tbl_get_entry_for_pos(local);
        event = (Event *)ord_tbl_alloc_node(0xc);
        if (event != 0) {
            event->vtable = (void *)fn_1_652F4;
            event->owner = object;
            ord_tbl_insert_node(result, event);
        }
    }
}
/* fzgx:end fn_1_65268 */

/* fzgx:begin fn_1_652F4 */
void fn_1_652F4(fn_1_652F4_Effect *effect) {
    u8 temp[0xc];
    ParticleData data;
    EffectObject *object;
    Fn59EE4Owner *owner;
    void *manager;
    s16 level;

    object = effect->unk_08;
    fn_1_867CC(object->id, temp);
    level = ((Fn59EE4Racer *)fn_1_868C0(object->id))->mode;
    owner = fn_1_86254(object->id);
    if (level >= 3 && (s8)owner->camera == -1) {
        return;
    }
    manager = EFFECT_MODEL(EFFECT_MODEL_36);
    lbl_8006D9D8(temp);
    lbl_8006D95C(object->rot.y);
    mathutil_mtxA_rotate_x(object->rot.x);
    memset(&data, 0, 0x40);
    lbl_8006DB74((u8 *)&data + 8);

    data.value = 0.70710677f * object->scale;
    data.color[0] = 255.0f * object->color.x;
    data.color[1] = 255.0f * object->color.y;
    data.color[2] = 255.0f * object->color.z;
    data.color[3] = 0xff;
    data.value2 = data.value;
    ptclput_add_pair(&data, manager);
}
/* fzgx:end fn_1_652F4 */

/* fzgx:begin fn_1_65420 */
// fn_1_65420: empty in retail (single blr).

void fn_1_65420(void) {
}
/* fzgx:end fn_1_65420 */

/* fzgx:begin fn_1_65424 */
void fn_1_65424(EffectObject *object) {
    u32 next;

    if (object->timer == 0) {
        next = lbl_1_data_1D628 * 0x41C64E6D + 0x3039;
        lbl_1_data_1D628 = next;
        object->timer = (60.0f * (0.3f + (0.25f * (((next >> 16) & 0x7FFF) / 32767.0f))));
    }
}
/* fzgx:end fn_1_65424 */

/* fzgx:begin fn_1_654B0 */
static inline void vec_scale654B0(Vec3 *v, f32 k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void vec_add654B0(Vec3 *a, Vec3 *b, Vec3 *out)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void advance_particle654B0(EffectObject *p)
{
    f32 keep;

    keep = 1.0f - p->drag;
    vec_scale654B0((Vec3 *)&p->vel.x, keep);
    p->rot_vel.x *= 0.98f;
    p->rot_vel.y *= 0.98f;
    vec_add654B0((Vec3 *)&p->pos.x, (Vec3 *)&p->vel.x, (Vec3 *)&p->pos.x);
    p->rot.x += p->rot_vel.x;
    p->rot.y += p->rot_vel.y;
    p->scale += p->scale_target;
    p->unk_B4 = 0.5f * p->timer;
    p->drag = p->drag + (0.03f * (p->drag_target - p->drag));

}

static inline f32 random_float654B0(f32 bits)
{
    return bits / 32767.0f;
}

void fn_1_654B0(EffectObject *p)
{
    f32 v;
    f32 fade;

    advance_particle654B0(p);
    v = 0.8f + (0.2f * random_float654B0(effect_rand_step()));
    p->color.x = 255.0f * (0.5f * (1.0f + v)) / 255.0f;
    p->color.y = 136.0f * v / 255.0f;
    p->color.z = 0.0f;

    if (p->timer < 25) {
        p->color.x *= fade = 1.0f - (1.0f + (-0.04f * p->timer));
        p->color.y *= fade;
        p->color.z *= fade;
    }
}

/* fzgx:end fn_1_654B0 */

/* fzgx:begin fn_1_656C8 */
// Initializes the effect and queues an event when its embedded state is ready.

void fn_1_656C8(EffectObject *object) {
    void *result;
    EffectEvent *event;

    lbl_8006DCA4();
    if (test_sphere_in_frustum(&object->pos, object->scale) != 0) {
        result = ord_tbl_get_entry_for_pos(&object->pos);
        event = (EffectEvent *)ord_tbl_alloc_node(0xc);
        if (event != 0) {
            event->unk_04 = (void *)fn_1_65748;
            event->unk_08 = object;
            ord_tbl_insert_node( (void **)(result), (void **)(event));
        }
    }
}
/* fzgx:end fn_1_656C8 */

/* fzgx:begin fn_1_65748 */
/* The translation column of the locked-cache matrix. The chained copy (the stcoli.c fn_1_1EBD4 idiom) keeps the
 * matrix base a named value, numbered ahead of the .rodata pool base, so MWCC gives effect r31 and the pool base
 * r30 as retail does. */


void fn_1_65748(fn_1_65748_Event *event) {
    Vec3 axis;
    fn_1_65748_Light light;
    u8 mtx[0x30];
    EffectObject *effect;
    fn_1_65748_Model *model;
    f32 red;
    f32 green;
    f32 blue;
    f32 radius;
    f32 brightness;
    f32 base;
    f32 dist;
    u8 b;

    effect = event->unk_8;
    model = EFFECT_MODEL(EFFECT_MODEL_21);
    base = 0.1f * effect->unk_B4;
    brightness = 255.0f * ((0.125f + (0.5f * base)) * (1.0f + (((lbl_1_data_1D628 = lbl_1_data_1D628 * 0x41c64e6d + 0x3039) >> 16) & 0x7fff) / 32767.0f));

    fn_80074788(0);
    fn_80072864(0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_800735C8(0, 12);
    fn_80073620(0, 28);
    fn_80073C6C(0);
    fn_80072C24(0, 15, 15, 15, 14);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 6, 4, 7);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80073678(1);
    fn_80074660(1);
    fn_80074918(1, 3, 0);
    fn_800720B0(0);
    fn_800728A8(1, 4, 1, 0);
    fn_80073778(model->tex, 0);

    memset(&light, 0, sizeof(light));
    red = brightness * effect->color.x;
    green = brightness * effect->color.y;
    blue = brightness * effect->color.z;
    light.color[0] = __OSf32tou8(red);
    light.color[1] = __OSf32tou8(green);
    b = __OSf32tou8(blue); /* retail stores the alpha byte before blue's */
    light.color[3] = 0xff;
    light.color[2] = b;
    lbl_8006D9D8(&effect->pos);
    lbl_8006D7B0();
    radius = 2.0 * effect->scale;
    if (test_sphere_in_frustum(&model->pos, radius) != 0) {
        psvec_set(&axis, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
        dist = lbl_8006D0B4(mathutil_sum_of_sq_3(axis.x, axis.y, axis.z));
        if (dist > 0.1f + radius) {
            lbl_8006DB74(mtx);
            lbl_8006D848((dist - radius) / dist);
            lbl_8006DFC4(mtx);
        }
        light.pos = model->pos;
        light.radius = 0.70710677f * radius;
        light.flags = 0;
        bg_draw_sprite(&light);
    }
}
/* fzgx:end fn_1_65748 */

/* fzgx:begin fn_1_65AAC */
// fn_1_65AAC: empty in retail (single blr).

void fn_1_65AAC(void) {
}
/* fzgx:end fn_1_65AAC */

/* fzgx:begin fn_1_65AB0 */
static inline f32 clampf_65AB0(f32 x, f32 lo, f32 hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

void fn_1_65AB0(EffectObject *obj) {
    f32 zero = 0.0f;

    if (obj->unk_B4 == zero) {
        obj->unk_B4 = 1.0f;
    }
    if (obj->unk_B4 > 1.0f) {
        obj->scale_target = obj->scale_target * obj->unk_B4;
        obj->timer = obj->timer * clampf_65AB0(obj->unk_B4 / 7.0f, 1.0f, 1.2f);
    }
}
/* fzgx:end fn_1_65AB0 */

/* fzgx:begin fn_1_65B58 */
// fn_1_65B58: empty in retail (single blr).

void fn_1_65B58(void) {
}
/* fzgx:end fn_1_65B58 */

/* fzgx:begin fn_1_65B5C */
void fn_1_65B5C(EffectObject *p) {
    p->vel.x *= 0.98f;
    p->vel.y *= 0.98f;
    p->vel.z *= 0.98f;
    p->pos.x += p->vel.x;
    p->pos.y += p->vel.y;
    p->pos.z += p->vel.z;
    if (p->scale > 50.0f * (p->unk_B4 / 2.0f)) {
        p->scale_target *= 0.9200000137090683; /* the retail double (0.4f * 2.3 gives the same bits) */
    }
    p->scale += p->scale_target;
    if (p->unk_B4 > 1.0f) {
        s32 n = p->timer;
        if (n < 50) {
            p->color.x = p->color.x * (1.0f - (1.0f + (f32)(-0.02 * n)));
            p->color.y = p->color.y * (1.0f - (1.0f + (f32)(-0.02 * n)));
            p->color.z = p->color.z * (1.0f - (1.0f + (f32)(-0.02 * n)));
        }
    } else {
        s32 n = p->timer;
        if (n < 40) {
            p->color.x = p->color.x * (1.0f - (1.0f + (-0.025f * n)));
            p->color.y = p->color.y * (1.0f - (1.0f + (-0.025f * n)));
            p->color.z = p->color.z * (1.0f - (1.0f + (-0.025f * n)));
        }
    }
}
/* fzgx:end fn_1_65B5C */

/* fzgx:begin fn_1_65CDC */
void fn_1_65CDC(EffectObject *self) {
	struct Fn1_65CDCWork work;
	struct Fn1_65CDCTmp tmp;
	void *object;
	f32 radius;
	f32 distance;
	f32 alpha;
	f32 v[3];
	object = self->model;
	radius = self->scale;
	lbl_8006D9D8(&self->pos.x);
	lbl_8006D7B0();
	mathutil_mtxA_rotate_z(self->rot.z);
	psvec_set(v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
distance = lbl_8006D0B4(mathutil_sum_of_sq_3(v[0], v[1], v[2]));
if (distance > 0.1f + radius) {
		lbl_8006DB74(&tmp);
		lbl_8006D848((distance - radius) / distance);
		lbl_8006DFC4(&tmp);
	}
	memset(&work, 0, 0x40);
	lbl_8006DB74(&work.sub);
	alpha = 0.70710677f * self->scale;
	work.alpha = alpha;
	work.red = (255.0f * self->color.x);
	work.green = (255.0f * self->color.y);
	work.blue = (255.0f * self->color.z);
	work.alphaByte = 0xff;
	work.alpha2 = alpha;
	ptclput_add_pair(&work, object);
}
/* fzgx:end fn_1_65CDC */

/* fzgx:begin fn_1_65E58 */
void fn_1_65E58(EffectObject *effect) {
    effect->timer = 10;
    fn_1_8636C(effect->id, (u8 *)effect + 0xb8);
}
/* fzgx:end fn_1_65E58 */

/* fzgx:begin fn_1_65E88 */
// fn_1_65E88: empty in retail (single blr).

void fn_1_65E88(void) {
}
/* fzgx:end fn_1_65E88 */

/* fzgx:begin fn_1_65E8C */
void fn_1_65E8C(EffectObject *eff) {
    s32 moving;
    s32 t;
    f32 bob;
    u8 mtx[0x30];
    Vec3 pos;
    Vec3 arg;
    Vec3 v;

    moving = 0;
    if (((Effect65E8C_Owner *)eff->unk_38)->active != 0) {
        t = eff->timer;
        moving = 1;
        if (t < 20) {
            eff->timer = t + 2;
        } else {
            eff->timer = t + 1;
        }
    }
    fn_1_862D4(eff->id, (Triple *)&pos);
    fn_1_8636C(eff->id, mtx);
    if (moving != 0) {
        bob = 0.3 * lbl_8006D188((182.04444885253906f * lbl_801A66A0));
        lbl_8006DC6C(mtx);
        /* set the current matrix's translation */
        {
        f32 z, y, x;
        x = pos.x;
        y = pos.y;
        z = pos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
        {
            Vec3 init = {0.0f, 0.0f, 0.0f};
            v = init;
        }
        v.y = 5.0 + bob;
        arg = v;
        lbl_8006E1B0(&arg, &eff->pos);
    } else {
        eff->rot_vel.x *= 0.98;
        eff->rot_vel.y *= 0.98;
        eff->rot_vel.z *= 0.98;
    }
    eff->rot.x = 768.0f * lbl_8006D188((182.04444885253906f * lbl_801A66A0));
    eff->rot.y += eff->rot_vel.y;
    eff->rot.z += eff->rot_vel.z;
    lbl_8006DB74(eff->mtx);
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef GAME_VEC3_H
/* fzgx:end fn_1_65E8C */

/* fzgx:begin fn_1_660EC */

void fn_1_660EC(EffectObject *this)
{
    u8 *sub = this->unk_38;
    f32 scale;
    void *g;
    u32 buf[12];

    scale = (this->timer < 0x14) ? 0.05f * this->timer : 1.0f;
    lbl_8006D7F4(((lbl_801A66A0 % 30)) / 29.0f, 0.0f, 0.0f);
    lbl_8006DB74(buf);
    g = EFFECT_MODEL(EFFECT_MODEL_62);
    lbl_8006D9D8(&this->pos.x);
    lbl_8006DFC4(sub + 0xEC);
    mathutil_mtxA_rotate_y(this->rot.y);
    mathutil_mtxA_rotate_x(this->rot.x);
    mathutil_mtxA_rotate_z(this->rot.z);
    lbl_8006E14C(0.5f);
    fn_1_55FC4(0.5f);
    fn_80072558();
    fn_1_55FF0(scale);
    fn_1_56018(1);
    fn_1_560F0(0, buf);
    fn_1_55210(g);
    fn_1_56018(0);
}
/* fzgx:end fn_1_660EC */

/* fzgx:begin fn_1_66254 */
void fn_1_66254(EffectObject *output) {
    u32 *state;
    u32 seed;
    u32 value;
    f32 coordinate;
    f32 field_2c;
    f32 field_28;

    state = &lbl_1_data_1D628;
    seed = *state;
    value = seed * 0x41c64e6d;
    value += 0x3039;
    coordinate = 0.8f + (0.2f * (((value >> 16) & 0x7fff) / 32767.0f));
    *state = value;
    field_2c = 3.5f * coordinate;
    field_28 = 0.5f * coordinate;
    output->scale_target = field_2c;
    output->scale = field_28;
}
/* fzgx:end fn_1_66254 */

/* fzgx:begin fn_1_662D4 */
// fn_1_662D4: empty in retail (single blr).

void fn_1_662D4(void) {
}
/* fzgx:end fn_1_662D4 */

/* fzgx:begin fn_1_662D8 */

#define effect_random() ((f32)fn_1_584AC() / 32767.0f)

#define effect_random2() ((f32)rand15() / 32767.0f)


static inline void effect_aux_jitter(f32 *v) {
    f32 x, y;
    x = effect_random();
    y = effect_random();
    *v++ += (0.25f * (x - 0.5f));
    *v += (0.25f * (y - 0.5f));
}

static inline f32 effect_scale(f32 v, f32 k) {
    return v * k;
}

static inline f32 effect_size_random(u32 sample) {
    f32 z = sample / 32767.0f;
    return z;
}

static inline s32 effect_slot(void) {
    s32 i;
    EffectObject *p = lbl_1_bss_6C848;
    for (i = 0; i < 190; i++, p++) {
        if (p->state == 0) {
            p->state = 1;
            return i;
        }
    }
    return -1;
}

static inline void effect_emit(EffectObject *src) {
    s32 i;
    EffectObject *dst;
    if (fn_1_3FC58() == 0) {
        i = effect_slot();
        if (i >= 0) {
            dst = lbl_1_bss_6C848 + i;
            memcpy(dst, src, 0xE8);
            dst->state = 1;
            dst->index = i;
            lbl_1_data_1D1D8[dst->type](dst);
            dst->serial = lbl_1_bss_6C850;
            if (++lbl_1_bss_6C850 < 0) lbl_1_bss_6C850 = 0;
        }
    }
}


static inline f32 effect_sqnorm(const Vec3 *v) {
    return effect_len_sq((Vec3 *)v);
}

void fn_1_662D8(EffectObject *arg0) {
    s16 angle_y;
    s16 v0;
    f32 v1, v2, v8, v9;
    u8 v13;
    f32 speed_factor;
    f32 velocity_factor;
    f32 size_factor;
    f32 random_z, random_y, random_x;
    EffectObject effect;
    struct { u32 a[12]; } loc_5C;
    Vec3 loc_50;
    struct Sig_fn_1_862A8_fn_1_862A8_Arg1 loc_44;
    Triple loc_38;
    Sig_fn_1_8658C_Vec3U32 loc_2C;
    Vec3 loc_20;
    Vec3 loc_14;
    f32 t4;
    f32 t5;
    f32 tz, ty, tx;
    f64 clamped;
    v0 = arg0->id;
    fn_1_8636C(v0, &loc_5C);
    fn_1_862D4(v0, &loc_38);
    fn_1_862A8(v0, &loc_44);
    fn_1_8658C(v0, &loc_2C);
    t4 = fn_1_8652C(arg0->id);
    if (t4 < 100.0f) {
        if (fn_1_584AC() % 3 != 0) return;
    } else {
        if (fn_1_584AC() % 3 == 0) return;
    }
    v8 = arg0->scale;
    arg0->scale = v8 + (0.01f * (arg0->scale_target - v8));
    t5 = lbl_8006D0B4(effect_sqnorm(&arg0->unk_94));
    v2 = t5;
    if (v2 < 0.0f) v2 = 0.0f;
    else if (v2 > 0.7f) v2 = 0.7f;
    lbl_8006D5F0(&arg0->unk_94, &loc_50, v2);
    lbl_8006DC6C(&loc_5C);
    tx = *(f32 *)(&loc_38);
    ty = *(f32 *)((u8 *)&loc_38 + 4);
    tz = *(f32 *)((u8 *)&loc_38 + 8);
    mtx_set_translate((void *)LC_BASE, tx, ty, tz);
    lbl_8006E1B0(&loc_50, &loc_50);
    arg0->pos = loc_50;
    psvec_sub(&loc_38, &loc_2C, &arg0->vel);
    if (t4 < 500.0f) v13 = 1;
    if (500.0f <= t4 && t4 < 800.0f) v13 = 2;
    if (800.0f <= t4 && t4 < 1000.0f) v13 = 2;
    if (1000.0f <= t4) v13 = 2;
    while (v13) {
        memset(&effect, 0, 0xE8);
        {
        f32 pz, py, px;
        f32 randvz;
        f32 spread = 0.4f;
        f32 rvz, rvy, rvx;
        effect.id = arg0->id;
        effect.type = 29;
        effect.view_mask = 0xFFFF;
        effect.model = EFFECT_MODEL(EFFECT_MODEL_41);
        effect.color.x = 255.0f;
        effect.color.y = 102.0f;
        effect.color.z = 0.0f;
        effect.pos = loc_50;
        px = effect.pos.x;
        py = effect.pos.y;
        pz = effect.pos.z;
        effect.vel = arg0->vel;
        random_x = 60.0f * (0.9f + (0.6f * effect_random()));
        effect.timer = random_x;
        effect.vel.x += (f64)(spread * (effect_random() - 0.5));
        randvz = effect_random();
        effect.vel.z += (f64)(spread * (randvz - 0.5));
        velocity_factor = t4 / 2500.0f;
        effect.vel.x += (((Vec3 *)&loc_44)->x * velocity_factor);
        effect.vel.y += (((Vec3 *)&loc_44)->y * velocity_factor);
        effect.vel.z += (((Vec3 *)&loc_44)->z * velocity_factor);
        effect.pos.x = px - effect.vel.x;
        effect.pos.y = py - effect.vel.y;
        effect.pos.z = pz - effect.vel.z;
        }
        speed_factor = t4 / 500.0f;
        clamped = speed_factor < 0.0 ? 0.0 : speed_factor > 2.5f ? 2.5f : speed_factor;
        effect.scale = 0.1 + clamped;
        effect.scale_target = 30.0 + (f64)(5.0 * effect_random());
        size_factor = 0.8f + (0.2f * effect_random());
        effect.color.x = (255.0f * (0.5f * (1.0f + size_factor))) / 255.0f;
        effect.color.y = (224.0f * size_factor) / 255.0f;
        effect.color.z = (176.0f * size_factor) / 255.0f;
        effect.drag = 0.0003 * effect_random();
        effect.drag_target = (0.02 + t4 / 1000.0f);
        effect.unk_AC = 364;
        effect_emit(&effect);
        memset(&effect, 0, 0xE8);
        effect.type = 22;
        effect.view_mask = 0xFFFF;
        effect.model = EFFECT_MODEL(EFFECT_MODEL_45);
        effect.pos.x = loc_50.x + (f64)(0.20000000298023224 * (effect_random() - 0.5));
        effect.pos.y = loc_50.y + (f64)(0.20000000298023224 * (effect_random() - 0.5));
        effect.pos.z = loc_50.z + (f64)(0.20000000298023224 * (effect_random() - 0.5));
        effect.vel = arg0->vel;
        effect.pos.x -= effect.vel.x;
        effect.pos.y -= effect.vel.y;
        effect.pos.z -= effect.vel.z;
        size_factor = 0.8f + (0.2f * effect_random());
        effect.scale_target = 3.5f * size_factor;
        clamped = speed_factor < 0.0 ? 0.0 : speed_factor > 2.5f ? 2.5f : speed_factor;
        effect.color.z = 0.0f;
        effect.scale = size_factor * (0.5 + clamped);
        size_factor = 0.8f + (0.2f * effect_random());
        effect.timer = 22;
        effect.rot.z = fn_1_584AC();
        effect.color.x = (255.0f * (0.5f * (1.0f + size_factor))) / 255.0f;
        effect.color.y = (136.0f * size_factor) / 255.0f;
        effect_emit(&effect);
        v13--;
    }
    memset(&effect, 0, 0xE8);
    effect.id = arg0->id;
    effect.type = 16;
    effect.view_mask = 1;
    effect.rot.x = fn_1_584AC();
    {
        angle_y = fn_1_584AC();
        effect.rot.y = angle_y;
        effect.rot_vel.x = (16.0f + (4096.0f * effect_random()));
        effect.rot_vel.y = (16.0f + (4096.0f * effect_random()));
    }
    effect.scale = 3.0f * (0.4f + (0.6f * effect_random2()));
    effect.scale_target = 6.0f * (0.8f + (0.2f * effect_random2()));
    lbl_8006DC6C(&loc_5C);
    {
        f32 z, y, x;
        x = *(f32 *)(&loc_38);
        y = *(f32 *)((u8 *)&loc_38 + 4);
        z = *(f32 *)((u8 *)&loc_38 + 8);
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    mathutil_mtxA_rotate_y(effect.rot.y);
    mathutil_mtxA_rotate_x(effect.rot.x);
    {
        Vec3 loc_8 = {0.0f, 0.0f, 0.0f};
        loc_8.z = -effect.scale;
        loc_20 = loc_8;
        lbl_8006E1B0(&loc_20, &effect.pos);
    }
    effect.unk_94.x = (0.5f * (effect.pos.x + ((Vec3 *)&loc_38)->x));
    effect.unk_94.y = (0.5f * (effect.pos.y + ((Vec3 *)&loc_38)->y));
    effect.unk_94.z = (0.5f * (effect.pos.z + ((Vec3 *)&loc_38)->z));
    effect.unk_A0.x = arg0->vel.x;
    effect.unk_A0.y = arg0->vel.y;
    effect.unk_A0.z = arg0->vel.z;
    {
        effect_aux_jitter(&effect.unk_A0.x);
        effect.unk_A0.z += (0.25f * (effect_random() - 0.5f));
        v9 = effect_size_random(fn_1_584AC());
        size_factor = 0.8f + (0.2f * v9);
        effect.color.x = effect_scale((255.0f * (0.5f * (1.0f + size_factor))) / 255.0f, 1.0f);
        size_factor = (85.0f * size_factor) / 255.0f;
        effect.color.y = size_factor;
        effect.color.z = effect_scale(size_factor, 0.0f);
    }

    {
        mathutil_vec_cross_prod((Vec3 *)&arg0->vel, (Vec3 *)&effect.unk_A0, (Vec3 *)&loc_14);
        effect.dir.x = loc_14.x + (0.4f * (effect_random() - 0.5f));
        effect.dir.y = loc_14.y + (0.4f * (effect_random() - 0.5f));
        effect.dir.z = loc_14.z + (0.4f * (effect_random() - 0.5f));
    }
    lbl_8006D668((Sig_fn_8006FA24_Basis *)&effect.dir);
    effect.unk_AC = 24;
    effect_emit(&effect);
}
#undef GAME_MAIN_REL_CAR_TEST_TYPES_H
#undef GAME_MAIN_REL_CAR_TYPES_H
#undef effect_random
#undef effect_random2
/* fzgx:end fn_1_662D8 */

/* fzgx:begin fn_1_67294 */
#include "mathutil_lc.h"
void fn_1_67294(EffectObject *arg0)
{
	Vec3 v;
	Buf buf;
	VecObj o;
	f32 a;
	f32 d;
	f32 s;
	void *g;
	EffectObject *t = arg0;

	g = EFFECT_MODEL(EFFECT_MODEL_45);
	a = t->scale;
	lbl_8006D9D8(&t->pos);
	lbl_8006D7B0();
	psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
	d = lbl_8006D0B4(mathutil_sum_of_sq_3(v.x, v.y, v.z));
	if (d > 0.1f + a) {
		lbl_8006DB74(&o);
		lbl_8006D848((d - a) / d);
		lbl_8006DFC4(&o);
	}
	memset(&buf, 0, 0x40);
	lbl_8006DB74(&buf.unk_8);
	s = 0.70710677f * t->scale;
	buf.unk_0 = s;
	buf.unk_3C = (255.0f * t->color.x);
	buf.unk_3D = (255.0f * t->color.y);
	buf.unk_3E = (255.0f * t->color.z);
	buf.unk_3F = 0xFF;
	buf.unk_4 = s;
	ptclput_add_pair(&buf, g);
}
/* fzgx:end fn_1_67294 */

/* fzgx:begin fn_1_67414 */
void fn_1_67414(EffectObject *arg0) {
    arg0->timer = 30;
    arg0->unk_B4 = 0.1f;
}
/* fzgx:end fn_1_67414 */

/* fzgx:begin fn_1_6742C */
// fn_1_6742C: empty in retail (single blr).

void fn_1_6742C(void) {
}
/* fzgx:end fn_1_6742C */

/* fzgx:begin fn_1_67430 */
void fn_1_67430(EffectObject *p)
{
    Vec3fBig   v1;
    Vec3      v0;
    f32        c, b, a;
    f32        old;
    f64        t;

    if (((fn_1_86514(p->id) >> 29) & 1) == 0) {
        p->timer = 1;
    }
    fn_1_862D4(p->id, &v0);
    fn_1_8636C(p->id, &v1);
    p->vel.x *= 0.98;
    p->vel.y *= 0.98;
    p->vel.z *= 0.98;
    psvec_add(&p->unk_94, &p->vel, &p->unk_94);
    lbl_8006DC6C(&v1);
    a = v0.x;
    b = v0.y;
    c = v0.z;
    mtx_set_translate((void *)LC_BASE, a, b, c);
    lbl_8006E1B0(&p->unk_94, &p->pos);
    old = p->scale;
    t = 0.02 * (p->scale_target - old);
    p->scale = old + t;
    t = 0.05 * (1.0 - p->unk_B4);
    p->unk_B4 = p->unk_B4 + t;
}
/* fzgx:end fn_1_67430 */

/* fzgx:begin fn_1_6755C */
void fn_1_6755C(EffectObject *obj) {
    u8 temp[0x30];
    Buf buf;
    f32 s;
    void *manager;

    manager = EFFECT_MODEL(EFFECT_MODEL_36);
    fn_1_8636C(obj->id, temp);
    lbl_8006D9D8((u8 *)obj + 0x3c);
    lbl_8006DFC4(temp);
    lbl_8006D95C(0);
    mathutil_mtxA_rotate_x(0x4000);
    memset(&buf, 0, 0x40);
    lbl_8006DB74(&buf.unk_8);
    s = 0.70710677f * obj->scale;
    buf.unk_0 = s;
    buf.unk_3C = 255.0f * obj->color.x * obj->unk_B4;
    buf.unk_3D = 255.0f * obj->color.y * obj->unk_B4;
    buf.unk_3E = 255.0f * obj->color.z * obj->unk_B4;
    buf.unk_3F = 0xFF;
    buf.unk_4 = s;
    ptclput_add_pair(&buf, manager);
}
/* fzgx:end fn_1_6755C */

/* fzgx:begin fn_1_6766C */
void fn_1_6766C(EffectObject *object) {
    object->unk_B4 = 1.0f;
}
/* fzgx:end fn_1_6766C */

/* fzgx:begin fn_1_6767C */
// fn_1_6767C: empty in retail (single blr).

void fn_1_6767C(void) {
}
/* fzgx:end fn_1_6767C */

/* fzgx:begin fn_1_67680 */
#define F(p,n) (*(f32 *)((u8 *)(p)+(n)))

#define S(p,n) (*(s16 *)((u8 *)(p)+(n)))

#define U(p,n) (*(u16 *)((u8 *)(p)+(n)))

#define I(p,n) (*(s32 *)((u8 *)(p)+(n)))

#define B(p,n) (*(s8 *)((u8 *)(p)+(n)))

#define V(p,n) (*(Vec3 *)((u8 *)(p)+(n)))

/* LCG random, 15 bits */

#define frand() ((f32)fn_1_584AC() / 32767.0f)

/* claims the first free slot of a 190-entry pool, -1 when full */

static inline s32 alloc_slot(u8 *p) {
    s32 i;
    for (i = 0; i < 190; i++, p += 232) {
        if (B(p,0) == 0) {
            B(p,0) = 1;
            return i;
        }
    }
    return -1;
}

static inline void spawn(EffectObject **pool, void *src) {
    s32 i;
    u8 *p;
    if ((s32)fn_1_3FC8C() != 0) return;
    if ((s32)fn_1_3FC58() != 0) return;
    i = alloc_slot((u8 *)*pool);
    if (i >= 0) {
        p = (u8 *)*pool + i * 232;
        memcpy(p, src, 232);
        B(p,0) = 1;
        S(p,2) = i;
        ((void (**)(void *))lbl_1_data_1D1D8)[S(p,12)](p);
        S(p,4) = lbl_1_bss_6C850;
        if ((s16)++lbl_1_bss_6C850 < 0) lbl_1_bss_6C850 = 0;
    }
}

void fn_1_67680(void *arg0) {

    u8 loc_8[232];
    void *t0;
    s16 v16;
    u32 v17,v18,v36,v37,v41;
    s32 n;
    f32 v0,v3,v31,v33,v34,v35,v42,v45;
    f64 v43,v44,v47,v48;
    v0=1.0f-F(arg0,136);
    F(arg0,72)=F(arg0,72)*v0;
    F(arg0,76)=F(arg0,76)*v0;
    F(arg0,80)=F(arg0,80)*v0;
    F(arg0,76)+= -0.015;
    psvec_add((u8 *)arg0+60,(u8 *)arg0+72,(u8 *)arg0+60);
    v3=F(arg0,136);
    F(arg0,136)=v3+(0.03f*(F(arg0,140)-v3));
    if(I(arg0,16)<40) F(arg0,180)=(F(arg0,180)*(I(arg0,16)/40.0f));
    n=I(arg0,16);
    if(n<40) {
        /* the fade factor is re-spelled per component: MWCC CSEs the register-only expression */
        F(arg0,28)*=1.0f-(1.0f+(-0.025f*n));
        F(arg0,32)*=1.0f-(1.0f+(-0.025f*n));
        F(arg0,36)*=1.0f-(1.0f+(-0.025f*n));
    }
    t0=fn_1_86254(S(arg0,24));
    memset(loc_8,0,232);
    S(loc_8,24)=S(arg0,24);
    S(loc_8,12)=36;
    U(loc_8,26)=0xFFFF;
    I(loc_8,52)=(s32)EFFECT_MODEL(EFFECT_MODEL_41);
    for(v16=1;v16>0;v16--) {
        V(loc_8,60)=V(arg0,60);
        V(loc_8,72)=V(arg0,72);
        I(loc_8,16)=(F(arg0,180)*(60.0f*(0.5f+(0.2f*frand()))));
        F(loc_8,72)*=0.9f;
        F(loc_8,76)*=0.9f;
        F(loc_8,80)*=0.9f;
        F(loc_8,60)-=F(loc_8,72);
        F(loc_8,64)-=F(loc_8,76);
        F(loc_8,68)-=F(loc_8,80);
        F(loc_8,40)=F(arg0,40)*(F(arg0,180)*(0.3f+(0.2f*frand())));
        F(loc_8,44)=F(arg0,40)*(F(arg0,180)*(10.0+(5.0f*frand())));
        v42=0.8f+(0.2f*frand());
        F(loc_8,28)=(255.0f*(0.5f*(1.0f+v42)))/255.0f;
        F(loc_8,32)=(224.0f*v42)/255.0f;
        F(loc_8,36)=(176.0f*v42)/255.0f;
        F(loc_8,136)=0.003*frand();
        F(loc_8,140)=0.02f;
        S(loc_8,172)=364;
        if(B(t0,1141)!=-1) spawn(&lbl_1_bss_6C84C,loc_8);
        else spawn(&lbl_1_bss_6C848,loc_8);
    }
}
#undef F
#undef S
#undef U
#undef I
#undef B
#undef V
#undef frand
/* fzgx:end fn_1_67680 */

/* fzgx:begin fn_1_67D0C */
#include "mathutil_lc.h"
void fn_1_67D0C(EffectObject *arg0)
{
	Vec3 v;
	Buf buf;
	VecObj o;
	f32 a;
	f32 d;
	f32 s;
	void *g;
	EffectObject *t = arg0;

	g = EFFECT_MODEL(EFFECT_MODEL_10);
	a = 0.3f * t->unk_B4;
	lbl_8006D9D8(&t->pos);
	lbl_8006D7B0();
	psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
	d = lbl_8006D0B4(mathutil_sum_of_sq_3(v.x, v.y, v.z));
	if (d > 0.1f + a) {
		lbl_8006DB74(&o);
		lbl_8006D848((d - a) / d);
		lbl_8006DFC4(&o);
	}
	memset(&buf, 0, 0x40);
	lbl_8006DB74(&buf.unk_8);
	s = 0.70710677f * a;
	buf.unk_0 = s;
	buf.unk_3C = (255.0f * t->color.x);
	buf.unk_3D = (255.0f * t->color.y);
	buf.unk_3E = (255.0f * t->color.z);
	buf.unk_3F = 0xFF;
	buf.unk_4 = s;
	ptclput_add_pair(&buf, g);
}
/* fzgx:end fn_1_67D0C */

/* fzgx:begin fn_1_67E94 */
static inline f32 pool_pad(u32 sel) {
    switch (sel) {
    case 0: return 1.0f;
    case 1: return 2.0f;
    case 2: return 3.0f;
    case 3: return 4.0f;
    }
    return 0.0f;
}

typedef struct Fn167E94Obj {
    u8 pad_00[0x10];
    s32 timer;
    u8 pad_14[0xAE - 0x14];
    u16 unk_AE;
} Fn167E94Obj;

void fn_1_67E94(u8 *object) {
    Fn167E94Obj *obj = (Fn167E94Obj *)object;
    u32 value;

    if (obj->timer == 0) {
        value = lbl_1_data_1D628 * 0x41c64e6d + 0x3039;
        lbl_1_data_1D628 = value;
        obj->timer = (s32)(60.0f *
            (0.2f + ((value & 0x7fff8000) >> 16) / 32767.0f));
    } else {
        pool_pad(value);
    }
    obj->unk_AE = 0;
}
/* fzgx:end fn_1_67E94 */

/* fzgx:begin fn_1_67F20 */
void fn_1_67F20(EffectObject *obj) {
    obj->vel.x *= 0.9f;
    obj->vel.y *= 0.9f;
    obj->vel.z *= 0.9f;
    obj->unk_AC *= 0.9f;
    obj->vel.x += 0.001f;
    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;
    obj->unk_AE += obj->unk_AC;
    obj->drag += (0.05f * (obj->drag_target - obj->drag));
    obj->scale += (0.01f * (obj->scale_target - obj->scale));
    if (obj->timer < 0x1e) {
        f32 rate = 0.01f;
        obj->color.x = -obj->color.x * rate;
        obj->color.y = -obj->color.y * rate;
        obj->color.z = -obj->color.z * rate;
    }
}
/* fzgx:end fn_1_67F20 */

/* fzgx:begin fn_1_68054 */
// Advances the effect and queues its completion callback when it finishes.

void fn_1_68054(EffectObject *effect) {
    f32 progress;
    void *source;
    fn_1_68054_EffectEntry *completion;

    progress = effect->scale / 1e+01f;
    lbl_8006DCA4();

    if (test_sphere_in_frustum(&effect->pos, progress) == 0) {
        return;
    }

    source = ord_tbl_get_entry_for_pos(&effect->pos);
    completion = (fn_1_68054_EffectEntry *)ord_tbl_alloc_node(0xc);
    if (completion == 0) {
        return;
    }

    completion->callback = (void *)fn_1_64388;
    completion->owner = effect;
    ord_tbl_insert_node( (void **)(source), (void **)(completion));
}
/* fzgx:end fn_1_68054 */

/* fzgx:begin fn_1_680F4 */
// fn_1_680F4: empty in retail (single blr).

void fn_1_680F4(void) {
}
/* fzgx:end fn_1_680F4 */
