/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sum of squares of the math library's inline-asm kernels. */
#include "game/driver_pose.h"
#include "types.h"
#include "game/rel_module.h"
#include "rel/main_rel/objput_api.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/archive_load.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/driver.h"
#include "rel/main_rel/prog.h"
#include "mathutil.h"
#include "psvec.h"
#include "psvec_set_xyz.h"
#include "rel/main_rel/car.h"
























typedef struct FnA861CVehicle {
    u8 pad_0[8];
    f32 unk_8;
    u8 pad_c[0xa4 - 0xc];
    f32 unk_a4;
    u8 pad_a8[0xb0 - 0xa8];
    f32 unk_b0;
    u8 pad_b4[0xb8 - 0xb4];
    f32 unk_b8;
    u8 pad_bc[0xc0 - 0xbc];
    f32 unk_c0;
} FnA861CVehicle;



typedef struct {
    u8 kind;
    u8 callback;
    u8 flags;
    u8 pad3;
    s16 x;
    s16 y;
    s16 z;
    s16 padA;
    void *data;
} Fn1A9250Entry;


typedef struct FnA8834Camera {
    u8 pad_0[0x90];
    u8 unk_90[0x48];
    f32 unk_d8;
    f32 unk_dc;
    u8 pad_e0[4];
    f32 unk_e4;
    u8 pad_e8[0x18c - 0xe8];
    u8 unk_18c[4];
} FnA8834Camera;


typedef struct FnA8834Vehicle {
    u8 pad_0[8];
    f32 unk_8;
    u8 pad_c[0xa4 - 0xc];
    f32 unk_a4;
    u8 pad_a8[0xb0 - 0xa8];
    f32 unk_b0;
    u8 pad_b4[0xc0 - 0xb4];
    f32 unk_c0;
    u8 pad_c4[0x1fc - 0xc4];
    f32 unk_1fc;
} FnA8834Vehicle;



typedef struct {
    signed char gpr;
    signed char fpr;
    unsigned short reserved;
    char *input_arg_area;
    char *reg_save_area;
} Sig_parse_format_MkVaListState;


typedef struct FnA861CCamera {
    u8 pad_0[0xdc];
    f32 yaw;      /* 0xdc */
    f32 roll;     /* 0xe0 */
    f32 pitch;    /* 0xe4 */
    u8 unk_e8;
    u8 unk_e9;
    u8 pad_ea[0x15c - 0xea];
    u8 unk_15c[4];
} FnA861CCamera;


typedef struct FnA7E60Object {
    u8 pad_fc[0xfc];
    s32 unk_fc;
    s32 unk_100;
    void *unk_104;
    void *unk_108;
} FnA7E60Object;

typedef struct Resource {
    u8 pad_0[8];
    void *unk_8;
} Resource;


struct fn_1_A8270_Entry {
	u32 unk_0;
	u32 unk_4;
	u32 unk_8;
	u8 pad_C[0x18];
};

struct fn_1_A8270_Arg0 {
	u8 pad_0[0xE8];
	u8 unk_E8;
	u8 unk_E9;
	s16 unk_EA;
	s16 unk_EC;
	s16 unk_EE;
	void *unk_F0;
	u8 pad_F4[8];
	struct fn_1_A8270_Entry *unk_FC;
	s32 unk_100;
	u32 unk_104;
	u8 pad_108[0x24];
	u32 *unk_12C[12];
};




struct fn_1_A8270_Rec {
	u8 pad_0[4];
	u32 unk_4;
	u8 pad_8[0x16];
	u8 count;
};


typedef s32 (*fn_1_8D210_callback)(u32);





typedef struct Fn195158Object Fn195158Object;

struct Fn195158Object {
    u8 unk_00[0x0C];
    f32 unk_0C;
    u8 unk_10[0x1C];
    f32 unk_2C;
    u8 unk_30[0x58];
    u8 unk_88[0x04];
};

typedef struct Fn195158Data Fn195158Data;

struct Fn195158Data {
    u8 unk_00[0x08];
    Fn195158Object *unk_08;
};

typedef struct Fn195158Car Fn195158Car;

struct Fn195158Car {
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
    Fn195158Data *unk_150;
};



typedef f32 fzgx_Mtx[3][4];

typedef struct Fn1967A8Resource Fn1967A8Resource;

struct Fn1967A8Resource {
    u8 unk_00;
    u8 unk_01[0x07];
    u32 unk_08;
    u8 unk_0C[0x10];
    u32 unk_1C;
};

typedef struct Fn196968Object Fn196968Object;

struct Fn196968Object {
    u8 unk_00[0x28];
    u32 unk_28;
    u8 unk_2C[0x144];
    void *unk_170;
    void *unk_174;
};

typedef struct Fn1969E8Owner Fn1969E8Owner;

struct Fn1969E8Owner {
    u8 unk_00[0x2C];
    u32 unk_2c;
    u8 unk_30[0x180];
    u32 unk_1b0;
    void *unk_1b4;
};

typedef struct Fn196BC0Object Fn196BC0Object;

struct Fn196BC0Object {
    u8 unk_00[0x30];
    void *value_30;
    u8 unk_34[0x19C];
    void *resource_1D0;
    void *resource_1D4;
};

typedef struct Fn196A68Object Fn196A68Object;

struct Fn196A68Object {
    u8 unk_00[0x34];
    u32 unk_34;
    u8 unk_38[0x1B8];
    void *unk_1F0;
    void *unk_1F4;
};

typedef struct CarR29 {
    u8 unk_00[0x14];
    f32 unk_14;
} CarR29;

#include "game/vec3.h"











typedef struct A7B5C_Mtx {
u8 pad[0x30];
} A7B5C_Mtx;

typedef struct fn_1_A7B5C_Vec3 {
f32 x;
f32 y;
f32 z;
} fn_1_A7B5C_Vec3;

typedef struct A7B5C_Obj {
A7B5C_Mtx mtx[4];
f32 unk_c0;
f32 unk_c4;
f32 unk_c8;
f32 unk_cc;
f32 unk_d0;
f32 unk_d4;
f32 unk_d8;
f32 unk_dc;
f32 unk_e0;
f32 unk_e4;
s8 unk_e8;
u8 unk_e9;
u8 pad_ea[0x10c - 0xea];
f32 unk_10c;
f32 unk_110;
fn_1_A7B5C_Vec3 unk_114;
f32 unk_120;
f32 unk_124;
f32 unk_128;
A7B5C_Mtx parts[10];
} A7B5C_Obj;

typedef struct A7B5C_SrcData {
    u8 pad_000[0xC74];
    f32 unk_C74;        /* 0x0C74 */
    u8 pad_C78[0x188];
    f32 unk_E00;        /* 0x0E00 */
    u8 pad_E04[0x7C];
    f32 unk_E80;        /* 0x0E80 */
    u8 pad_E84[0xC];
    f32 unk_E90;        /* 0x0E90 */
    u8 pad_E94[0xC];
    f32 unk_EA0;        /* 0x0EA0 */
    u8 pad_EA4[0x798];
    f32 unk_163C;       /* 0x163C */
    u8 pad_1640[0xC];
    f32 unk_164C;       /* 0x164C */
    u8 pad_1650[0xC];
    f32 unk_165C;       /* 0x165C */
} A7B5C_SrcData;

typedef struct A7B5C_Src {
u8 pad[8];
u8 *data;
} A7B5C_Src;

typedef Vec3 fzgx_Vec;

typedef struct fn_1_A89B0_Obj {
    fzgx_Mtx mtx;           /* 0x000 */
    fzgx_Vec pos[2][4];     /* 0x030, 0x060 */
    u8 pad_90[0xC0 - 0x90];
    fzgx_Vec ofs[2];        /* 0x0C0, 0x0CC */
    u8 pad_d8[0x10C - 0xD8];
    f32 len1;               /* 0x10C */
    f32 len2;               /* 0x110 */
    u8 pad_114[0x12C - 0x114];
    fzgx_Mtx joints[7];     /* 0x12C */
} fn_1_A89B0_Obj;

typedef struct fn_1_A89B0_Arg1 {
    u8 pad_0[0x1FC];
    f32 unk_1FC;
} fn_1_A89B0_Arg1;

typedef struct {
    u8 pad_0[4];
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[0x32];
} fn_1_A948C_Font;


typedef Sig_parse_format_MkVaListState Sig_parse_format_va_list;

typedef void (*VIRetraceCallback)(u32 retraceCount);

typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;

extern VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
extern VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);
extern void pad_update_merged(void);
extern s16 fn_1_12C930(s16 arg0);
extern s16 fn_1_12CCB0(s16 arg0, s16 arg1);
extern void *fn_1_14DD68(void *arg0);
extern void fn_1_A7E60(s8 arg0, s8 arg1, FnA7E60Object *object, s32 arg3, void *arg4);
extern void *fn_1_D3884(void *name);
extern void fn_80006E10(const char *path);
extern u32 fn_80077D40();
extern uintptr_t fn_80071470(uintptr_t, u32);
extern void fn_80071718(void *value);
extern void fn_1_A8270(struct fn_1_A8270_Arg0 *self, s32 arg1);
extern void fn_1_A8528(void *arg0, void *arg1);
extern void fn_1_A7F84(DriverPose *pose, u32 joint);
extern void lbl_8006DD7C(void);
extern void fn_800711A8(void *value);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8F40(u8 arg0);
#include "mathutil_data.h"
extern u32 mathutil_mtxA_rotate_y(u32);
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_rotate_x(u32);
extern void fn_1_12AB38(void *arg0);
extern CarR29 *fn_80071268(void *, void *);
extern void *fn_1_12AC00(void *arg0);
extern void fn_1_12A2B8(u32 value);
extern void fn_1_12A2D0(intptr_t value);
extern void fn_1_12A2C4(u32 value);
extern void fn_1_A7B5C(A7B5C_Obj *obj, A7B5C_Src *src, s8 kind, s8 type, fn_1_A7B5C_Vec3 *pos);
extern u32 lbl_8006D91C(u32);
extern u32 lbl_8006D998(u32);
extern uintptr_t fn_80077A18(void);
extern void fn_80077A20(struct fn_1_A8270_Rec *, void *);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_A861C(FnA861CCamera *cam, FnA861CVehicle *veh);
extern void fn_1_A8834(FnA8834Camera *cam, FnA8834Vehicle *veh);
extern void debug_print_set_flag_0(u8 value);
#ifdef __MWERKS__
extern s32 vsprintf(u32 arg0, u32 arg1, u32 arg2);
#else
#include <stdarg.h>
extern int vsprintf(char *buf, const char *format, va_list args);
#endif
extern int debug_print_puts(const char *str);
extern void fn_8006F6A8(void *arg0);
extern void fn_1_A89B0(fn_1_A89B0_Obj *obj, fn_1_A89B0_Arg1 *arg1, s32 side);
extern void debug_print_set_pos_raw(u32 arg0, u32 arg1);
extern void debug_print_set_pos(u16 arg0, u16 arg1);
extern void debug_print_set_flag_1(u8 value);
extern void debug_print_init(void);
extern void fn_1_44884(Vec3 *dir);

Obj_1_data_34348 lbl_1_data_34348 = {0x00, 0x01, 0x05, 0x07, 0x08, 0x0C, 0x0D, 0x10, 0x12, 0x17};

typedef struct {
    f32 x, y, z;
} fn_1_A7294_Vec3;

typedef struct {
    u8 pad_0[0x360];
    s16 unk_360;
} A7294Sub;

typedef struct {
    u8 pad_0[0x324];
    u32 unk_324;
    s8 unk_328;
    u8 pad_329[0x67];
    u32 unk_390;
    void *unk_394[3];
    A7294Sub *unk_3a0;
    u8 pad_3a4[0x9C];
} A7294Elem;

void fn_1_A7294(A7294Elem *arg0, u32 count) {
    A7294Elem *e;
    u32 i;
    s32 t;
    s32 j;
    s8 c;
    s8 v;
    void *vec;

    for (i = 0; i < count; i++) {
        e = arg0 + i;
        for (t = 0; t < 3; t++) {
            e->unk_394[t] = 0;
        }
    }

    e = arg0;
    for (i = 0; i < count; i++, e++) {
        c = e->unk_328;
        if (c < 0) {
            continue;
        }
        if (c == 0x22 || c == 0x27) {
            continue;
        }
        if (e->unk_390 & 0x100000) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (j == 0) {
                v = fn_1_12C930(c);
            } else {
                v = fn_1_12CCB0(c, (j - 1));
            }
            if (v >= 0) {
                if (!(c >= 0x29 && e->unk_3a0 != 0)) {
                    vec = 0;
                } else {
                    s16 k = e->unk_3a0->unk_360;
                    if (k >= 0x19 && k <= 0x31) {
                        vec = &lbl_1_data_35864[(k - 0x19) * 0xC];
                    } else {
                        vec = 0;
                    }
                }
                if (vec) {
                    fn_1_A7294_Vec3 tmp;
                    psvec_add(vec, fn_1_14DD68((void *)e->unk_3a0), &tmp);
                    vec = &tmp;
                }
                e->unk_394[j] = (void *)fn_1_4630(__OSCurrHeap, 0x30c, "driver.c", 0x9e);
                if (e->unk_394[j] != 0) {
                    fn_1_A7E60(c, v, e->unk_394[j], e->unk_324, vec);
                }
            }
        }
    }
}

static char driver_texture_format[] = "%s_100.tpl";
static char driver_texture_variant_format[] = "%s_100_cv%d.tpl";


typedef struct Slot {
    u8 pad_0[0x108];
    Resource *unk_108;
} Slot;
typedef struct Entry {
    u8 pad_0[0x328];
    s8 unk_328;
    u8 pad_329[0x6B];
    Slot *unk_394[3];
    u8 pad_3A0[0x18];
    s16 unk_3B8;
    u8 pad_3BA[0x86];
} Entry;


static inline void driver_copy_textures(Entry *entry, s32 variant) {
    char buffer[128];
    s8 driver;
    s32 j;
    Slot *slot;
    s8 index;
    Resource *resource;

    driver = entry->unk_328;
    for (j = 0; j < 3; j++) {
        slot = entry->unk_394[j];
        if (slot != NULL) {
            if (j == 0) {
                index = fn_1_12C930(driver);
            } else {
                index = fn_1_12CCB0(driver, j - 1);
            }
            if (index >= 0) {
                if (variant == 0) {
                    sprintf(buffer, driver_texture_format, lbl_1_data_20D1C[index]);
                } else {
                    sprintf(buffer, driver_texture_variant_format, lbl_1_data_20D1C[index], variant);
                }
                resource = fn_1_D3884(buffer);
                fn_80008BA8((void *)fn_80071470((uintptr_t)slot->unk_108->unk_8, 0),
                            (void *)fn_80071470((uintptr_t)resource->unk_8, 0), fn_80077D40(resource));
                fn_80071718(resource);
            }
        }
    }
}

void fn_1_A744C(Entry *entries, u32 count) {
    u32 i;
    Entry *entry;
    s16 variant;

    fn_80006E10("chara/");
    for (i = 0, entry = entries; i < count; i++, entry++) {
        variant = entry->unk_3B8 % 4;
        if (variant != 0) {
            driver_copy_textures(entry, variant);
        }
    }
    fn_80006E10("..");
}




void fn_1_A75DC(Entry *obj, s32 variant) {
    fn_80006E10("chara/");
    driver_copy_textures(obj, variant);
    fn_80006E10("..");
}

typedef struct FnA7728Resource {
    u8 pad_104[0x104];
    void *field_104;
    void *field_108;
} FnA7728Resource;

typedef struct FnA7728Object {
    u8 pad_394[0x394];
    FnA7728Resource *field_394;
} FnA7728Object;

void fn_1_A7728(FnA7728Object *objects) {
    u8 *object;
    s32 index;

    object = (u8 *)objects;
    index = 0;
    for (;;) {
        if (((FnA7728Object *)object)->field_394 != 0) {
            if (((FnA7728Object *)object)->field_394->field_108 != 0) {
                fn_80071718(((FnA7728Object *)object)->field_394->field_108);
                ((FnA7728Object *)object)->field_394->field_108 = 0;
            }
            if (((FnA7728Object *)object)->field_394->field_104 != 0) {
                fn_800711A8(((FnA7728Object *)object)->field_394->field_104);
                ((FnA7728Object *)object)->field_394->field_104 = 0;
            }
            fn_1_46B4( (u32)(__OSCurrHeap), (((FnA7728Object *)object)->field_394), "driver.c", 0x115);
            ((FnA7728Object *)object)->field_394 = 0;
        }
        index++;
        object += 4;
        if (index >= 3) {
            break;
        }
    }
}

typedef struct FnA77DCObject {
    u8 pad_32c[0x32c];
    void *field_32c;
    u8 pad_330[0x64];
    void *field_394[3];
    u8 pad_3a0[0x1a];
    s16 field_3ba;
} FnA77DCObject;

void fn_1_A77DC(FnA77DCObject *object) {
    s32 index;

    if (object->field_3ba == 0 || object->field_3ba == 1) {
        for (index = 0; index < 3; index++) {
            if (object->field_394[index] != 0) {
                fn_1_A8528(object->field_394[index], object->field_32c);
            }
        }
    }
}

typedef struct FnA7854Object {
    u8 pad_394[0x394];
    void *item;
    u8 pad_398[0x22];
    s16 field_3ba;
} FnA7854Object;

void fn_1_A7854(FnA7854Object *object, s32 arg1) {
    FnA7854Object *cursor;
    s32 index;

    if (object->field_3ba == 0 || object->field_3ba == 1) {
        index = 0;
        cursor = object;
        do {
            if (cursor->item != 0) {
                fn_1_A8270(cursor->item, arg1);
            }
            index++;
            cursor = (FnA7854Object *)((u8 *)cursor + 4);
        } while (index < 3);
    }
}

void fn_1_A78CC(void) {
    u32 **table;
    s32 offset;
    s32 index;

    lbl_1_bss_6F638 = (u32)fn_1_4630(__OSCurrHeap, 0xb0, "driver.c", 0x145);
    table = (u32 **)&lbl_1_bss_6F638;
    index = 0;
    offset = 0;
    do {
        *(u32 *)((u8 *)*table + offset) =
            (u32)fn_1_4630(__OSCurrHeap, 0x30c, "driver.c", 0x147);
        index++;
        offset += 4;
    } while (index < 0x2c);
}

void fn_1_A7968(void) {
    s32 **table;
    s32 offset;
    s32 index;

    table = (s32 **)&lbl_1_bss_6F638;
    offset = 0;
    index = 0;
    do {
        fn_1_A7E60(41, index, (FnA7E60Object *)(*(s32 *)((u8 *)*table + offset)), -1, (0));
        index++;
        offset += 4;
    } while (index < 44);
}

struct fn_1_A79D8_Vec {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

struct fn_1_A79D8_Obj {
    u8 unk_0[0x114];
    struct fn_1_A79D8_Vec vec;
};


void fn_1_A79D8(u32 arg0, struct fn_1_A79D8_Vec *arg1) {
    u32 *table = *(u32 **)&lbl_1_bss_6F638;
    struct fn_1_A79D8_Obj *obj = (struct fn_1_A79D8_Obj *)table[arg0];
    struct fn_1_A79D8_Vec old = obj->vec;

    obj->vec = *arg1;
    fn_1_A8528(obj, 0);
    fn_1_A8270( (struct fn_1_A8270_Arg0 *)(obj), (0));
    obj->vec = old;
}

void fn_1_A7A70(void) {
    s32 index;
    u32 *entries;

    for (index = 0; index < 0x2c; index++) {
        entries = (u32 *)lbl_1_bss_6F638;
        if (entries[index] != 0) {
            fn_1_46B4( (u32)(__OSCurrHeap), (void *)((entries[index])), "driver.c", 0x168);
            entries = (u32 *)lbl_1_bss_6F638;
            entries[index] = 0;
        }
    }

    if (lbl_1_bss_6F638 != 0) {
        fn_1_46B4( (u32)(__OSCurrHeap), (void *)((lbl_1_bss_6F638)), "driver.c", 0x169);
        lbl_1_bss_6F638 = 0;
    }
}

typedef struct FnA7B30Vector {
    s32 x;
    s32 y;
    s32 z;
} FnA7B30Vector;

void fn_1_A7B30(s32 index, FnA7B30Vector *out) {
    FnA7B30Vector *table = (FnA7B30Vector *)lbl_1_data_35864; *out = table[index - 25];
}

typedef signed char s8;




typedef unsigned char u8;




typedef float f32;




typedef struct {
u8 unk_0;
u8 unk_1;
u8 unk_2;
u8 unk_3;
u8 unk_4;
u8 unk_5;
u8 unk_6;
u8 unk_7;
u8 unk_8;
u8 unk_9;
u8 pad_A[0x2];
} fn_1_A7B5C_Obj_1_data_34348;


typedef struct {
u32 unk_0;
u32 unk_4;
u32 unk_8;
u8 pad_C[0x204];
} fn_1_A7B5C_Obj_1_data_343C4;
/* The vec_set_xyz calls: F-Zero AX (disc GFZJ8P Rev C, main.dol, 8002e674) has them at the same places. At (-0.1, 0, 0.1) it loads z,
 * then x, and only then stores x, y and z, as an inline's arguments are; where it stores members one by one, further
 * down, each store follows its own load. With plain stores 27 rows differ: retail keeps 0.0f in one register through
 * all of these stores. */
static inline void A7B5C_init(A7B5C_Obj *obj, s8 kind, s8 type) {
    obj->unk_e0 = 0.0f;
    obj->unk_dc = 0.0f;
    obj->unk_e4 = 0.0f;
    obj->unk_d8 = 0.0f;
    vec_set_xyz(&obj->unk_120, 0.0f, 0.0f, 0.0f);
    obj->unk_e8 = type;
    obj->unk_e9 = (kind >= 0x29);
    if (obj->unk_e9 != 0) {
        if (type == 0x21) {
            vec_set_xyz(&obj->unk_120, 0.0f, 0.0f, -0.1f);
        } else if (type == 0x2a) {
            vec_set_xyz(&obj->unk_120, 0.1f, 0.0f, 0.1f);
        } else if (type == 0x2b) {
            vec_set_xyz(&obj->unk_120, -0.1f, 0.0f, 0.1f);
        } else if (type == 0x15) {
            vec_set_xyz(&obj->unk_120, 0.0f, 0.0f, 0.1f);
        } else if (type == 0x29) {
            vec_set_xyz(&obj->unk_120, 0.0f, 0.0f, -0.1f);
        }
    }
}
void fn_1_A7B5C(A7B5C_Obj *obj, A7B5C_Src *src, s8 kind, s8 type, fn_1_A7B5C_Vec3 *pos) {
A7B5C_Mtx *parts;
DriverPose *entry;
s32 off;
s32 i;
A7B5C_init(obj, kind, type);
if (pos != ((void *)0) ) {
obj->unk_114 = *pos;
} else {
obj->unk_114 = ((fn_1_A7B5C_Vec3 *)&(*((fn_1_A7B5C_Obj_1_data_343C4 *)&lbl_1_data_343C4)))[type];
}
if (src != ((void *)0) ) {
parts = obj->parts;
for (i = 0; i < 10; i++, parts++) {
lbl_8006DD14(src->data + (s8)(&((fn_1_A7B5C_Obj_1_data_34348 *)&lbl_1_data_34348)->unk_0)[i] * 0x18c + 0x88, parts);
}
obj->unk_c0 = ((A7B5C_SrcData *)src->data)->unk_E80;
obj->unk_c4 = ((A7B5C_SrcData *)src->data)->unk_E90;
obj->unk_c8 = ((A7B5C_SrcData *)src->data)->unk_EA0;
obj->unk_cc = ((A7B5C_SrcData *)src->data)->unk_163C;
obj->unk_d0 = ((A7B5C_SrcData *)src->data)->unk_164C;
obj->unk_d4 = ((A7B5C_SrcData *)src->data)->unk_165C;
obj->unk_10c = ((A7B5C_SrcData *)src->data)->unk_C74;
obj->unk_110 = ((A7B5C_SrcData *)src->data)->unk_E00;
} else {
A7B5C_Mtx *defaultParts;
s32 j;
defaultParts = obj->parts;
for (j = 0; j < 10; j++, defaultParts++) {
fn_1_A7F84((DriverPose *)((uintptr_t)lbl_1_data_345D4 + type * sizeof(DriverPose)), j);
lbl_8006DB74(defaultParts);
}
entry = (DriverPose *)((u8 *)lbl_1_data_345D4 + type * sizeof(DriverPose));
obj->unk_c0 = entry->unk_48.x;
obj->unk_c4 = entry->unk_48.y;
obj->unk_c8 = entry->unk_48.z;
obj->unk_cc = -entry->unk_48.x;
obj->unk_d0 = entry->unk_48.y;
obj->unk_d4 = entry->unk_48.z;
obj->unk_10c = entry->unk_54;
obj->unk_110 = entry->unk_58;
}
lbl_8006DBAC((u8 *)obj + 0x15c);
lbl_8006DB74(&obj->mtx[0]);
lbl_8006DD7C();
lbl_8006DAEC();
lbl_8006DFC4((u8 *)obj + 0x1bc);
lbl_8006DB74(&obj->mtx[1]);
lbl_8006DB30();
lbl_8006DAEC();
lbl_8006DFC4((u8 *)obj + 0x21c);
lbl_8006DB74(&obj->mtx[2]);
lbl_8006DB30();
lbl_8006DAEC();
lbl_8006DFC4((u8 *)obj + 0x18c);
lbl_8006DB74(&obj->mtx[3]);
lbl_8006DB30();
}










typedef struct Fn195158Object Fn195158Object;









typedef struct Fn195158Data Fn195158Data;


typedef struct Fn195158Car Fn195158Car;








typedef struct Fn1967A8Resource Fn1967A8Resource;


typedef struct Fn196968Object Fn196968Object;


typedef struct Fn1969E8Owner Fn1969E8Owner;


typedef struct Fn196BC0Object Fn196BC0Object;


typedef struct Fn196A68Object Fn196A68Object;













typedef struct Sig_fn_1_97174_Fn197174Owner Sig_fn_1_97174_Fn197174Owner;

struct Sig_fn_1_97174_Fn197174Owner {
    u8 unk_00[0x14];
    u8 *base;
};






// Initialize the selected car data and build its localized display values.
void fn_1_A7E60(s8 arg0, s8 arg1, FnA7E60Object *object, s32 arg3, void *arg4) {
    char buffer[0x80];
    s32 index;
    intptr_t format_value;

    index = arg1;
    object->unk_fc = ((s32 *)lbl_1_data_26B60)[index];
    object->unk_100 = ((s32 *)lbl_1_data_26C14)[index];

    if (arg3 != -1) {
        fn_1_12A2B8( (1));
        fn_1_12A2C4( (1));
        fn_1_12A2D0(arg3);
    } else {
        fn_1_12A2B8( (0));
    }

    fn_1_12AB38("chara");
    format_value = (intptr_t)lbl_1_data_20D1C[index];
    sprintf(buffer, driver_texture_format, format_value);
    object->unk_108 = fn_1_12AC00(buffer);
    sprintf(buffer, "%s_100.gma", format_value);
    object->unk_104 = fn_1_12ADA0(buffer, object->unk_108);
    fn_1_12AB38("..");
    fn_1_12A2B8( (0));
    fn_1_12A2C4( (0));
    fn_1_A7B5C((A7B5C_Obj *)object, 0, arg0, arg1, arg4);
}

void fn_1_A7F84(DriverPose *pose, u32 joint) {
    switch (joint) {
    case 0:
        lbl_8006D91C(0U);
        mathutil_mtxA_rotate_y(0U);
        mathutil_mtxA_rotate_x(pose->unk_0);
        return;
    case 1:
        lbl_8006D91C(0x4000U);
        mathutil_mtxA_rotate_y(pose->unk_2);
        mathutil_mtxA_rotate_x(0x4000U);
        return;
    case 2:
        lbl_8006D998(0x4000U);
        mathutil_mtxA_rotate_y(pose->unk_4);
        mathutil_mtxA_rotate_x(0U);
        lbl_801A6D00->mtxA[0][3] = 0.0f;
        lbl_801A6D00->mtxA[1][3] = pose->unk_1C;
        lbl_801A6D00->mtxA[2][3] = pose->unk_20;
        return;
    case 3:
        lbl_8006D998(pose->unk_6.z);
        mathutil_mtxA_rotate_y(pose->unk_6.y);
        mathutil_mtxA_rotate_x(pose->unk_6.x);
        lbl_801A6D00->mtxA[0][3] = pose->unk_24.x;
        lbl_801A6D00->mtxA[1][3] = pose->unk_24.y;
        lbl_801A6D00->mtxA[2][3] = pose->unk_24.z;
        return;
    case 4:
        lbl_8006D998(pose->unk_C.z);
        mathutil_mtxA_rotate_y(pose->unk_C.y);
        mathutil_mtxA_rotate_x(pose->unk_C.x);
        lbl_801A6D00->mtxA[0][3] = pose->unk_30.x;
        lbl_801A6D00->mtxA[1][3] = pose->unk_30.y;
        lbl_801A6D00->mtxA[2][3] = pose->unk_30.z;
        return;
    case 5:
        lbl_8006D998((s16) (-0x4000 - (pose->unk_6.z + 0x4000)));
        mathutil_mtxA_rotate_y(pose->unk_6.y);
        mathutil_mtxA_rotate_x((s16) (-0x4000 - (pose->unk_6.x + 0x4000)));
        lbl_801A6D00->mtxA[0][3] = (f32) -pose->unk_24.x;
        lbl_801A6D00->mtxA[1][3] = pose->unk_24.y;
        lbl_801A6D00->mtxA[2][3] = pose->unk_24.z;
        return;
    case 6:
        lbl_8006D998((s16) (0x4000 - (pose->unk_C.z - 0x4000)));
        mathutil_mtxA_rotate_y(pose->unk_C.y);
        mathutil_mtxA_rotate_x((s16) (0x4000 - (pose->unk_C.x - 0x4000)));
        lbl_801A6D00->mtxA[0][3] = (f32) -pose->unk_30.x;
        lbl_801A6D00->mtxA[1][3] = pose->unk_30.y;
        lbl_801A6D00->mtxA[2][3] = pose->unk_30.z;
        return;
    case 7:
        lbl_8006D91C(-0x4000U);
        mathutil_mtxA_rotate_y(pose->unk_12);
        mathutil_mtxA_rotate_x(-0x4000U);
        return;
    case 8:
        lbl_8006D998((s16) (0x4000 - (pose->unk_14.z - 0x4000)));
        mathutil_mtxA_rotate_y(pose->unk_14.y);
        mathutil_mtxA_rotate_x((s16) (0x4000 - (pose->unk_14.x - 0x4000)));
        lbl_801A6D00->mtxA[0][3] = (f32) -pose->unk_3C.x;
        lbl_801A6D00->mtxA[1][3] = pose->unk_3C.y;
        lbl_801A6D00->mtxA[2][3] = pose->unk_3C.z;
        return;
    case 9:
        lbl_8006D998(pose->unk_14.z);
        mathutil_mtxA_rotate_y(pose->unk_14.y);
        mathutil_mtxA_rotate_x(pose->unk_14.x);
        lbl_801A6D00->mtxA[0][3] = pose->unk_3C.x;
        lbl_801A6D00->mtxA[1][3] = pose->unk_3C.y;
        lbl_801A6D00->mtxA[2][3] = pose->unk_3C.z;
        /* fallthrough */
    default:
        return;
    }
}


static inline s8 tab_index(s32 c) {
	const s8 *p = (const s8 *)&lbl_1_data_34348;
	s32 k;
	for (k = 0; k < 10; k++) {
		if ((s8)c == *p) {
			return k;
		}
		p++;
	}
	return 0;
}



void fn_1_A8270(struct fn_1_A8270_Arg0 *self, s32 arg1) {
	s32 i;
	void **out;
	u32 unk_104;
	struct fn_1_A8270_Entry *ent;
	struct fn_1_A8270_Rec *rec;
	s32 ok;

	unk_104 = self->unk_104;
	out = (void **)fn_80077A18();
	lbl_8006DAEC();
	for (i = 0; i < self->unk_100; i++) {
		ent = &self->unk_FC[i];
		rec = (struct fn_1_A8270_Rec *)fn_80071268( (void *)(unk_104), (void *)(ent->unk_4));
		if (rec != 0) {
			lbl_8006D9D8(&self->unk_F0);
			mathutil_mtxA_rotate_z(self->unk_EE);
			mathutil_mtxA_rotate_y(self->unk_EA);
			mathutil_mtxA_rotate_x(self->unk_EC);
			if (self->unk_E9 != 0) {
				lbl_8006E0A4(&lbl_1_data_35654[self->unk_E8 * 12]);
			}
			if (self->unk_E9 != 0) {
				lbl_8006E14C(((const f32 *)lbl_1_data_355A4)[self->unk_E8]);
			}
			ok = 1;
			if ((rec->unk_4 & 0xC) != 0 && ent->unk_8 != 0) {
				s32 j;
				for (j = 0; j < rec->count; j++) {
					const s8 *str = (const s8 *)ent->unk_8;
					u8 c = str[j];
					s8 idx = tab_index(c);
					out[j] = &self->unk_12C[idx * 12];
				}
			} else if ((rec->unk_4 & 0xC) != 0) {
				fn_80077A20(rec, 0);
			} else {
				ok = 0;
			}
			if (ok != 0) {
				if (arg1 != 0) {
					lbl_8006E14C(5.0f);
					fn_1_55FC4(5.0f);
				}
				fn_80072558();
				fn_1_556B8( (struct fn_1_A8270_Rec *)(rec));
			}
		}
	}
	lbl_8006DB30();
}


typedef struct FnA8528Object {
    u8 pad_ea[0xea];
    s16 unk_ea;
    s16 unk_ec;
    s16 unk_ee;
    f32 unk_f0;
    f32 unk_f4;
    f32 unk_f8;
    u8 pad_fc[0x18];
    u8 unk_114[0xc];
    u8 unk_120[0x4];
} FnA8528Object;



// Initializes the driver's state from the active configuration and shared systems.
void fn_1_A8528(void *arg0, void *arg1) {
    s16 orientation[3];
    void *driver_data;

    if (arg1 != 0) {
        driver_data = (u8 *)arg1 + 0x14c;
    } else {
        driver_data = lbl_801A6D00->mtxA;
    }

    lbl_8006DAEC();
    lbl_8006DBAC(driver_data);
    lbl_8006E0A4(((FnA8528Object *)arg0)->unk_114);
    lbl_8006E0A4(((FnA8528Object *)arg0)->unk_120);
    fn_8006F6A8(orientation);

    ((FnA8528Object *)arg0)->unk_f0 = lbl_801A6D00->mtxA[0][3];
    ((FnA8528Object *)arg0)->unk_f4 = lbl_801A6D00->mtxA[1][3];
    ((FnA8528Object *)arg0)->unk_f8 = lbl_801A6D00->mtxA[2][3];
    ((FnA8528Object *)arg0)->unk_ec = orientation[0];
    ((FnA8528Object *)arg0)->unk_ea = orientation[1];
    ((FnA8528Object *)arg0)->unk_ee = orientation[2];

    fn_1_A861C( (FnA861CCamera *)(arg0), (FnA861CVehicle *)(arg1));
    fn_1_A8834( (FnA8834Camera *)(arg0), (FnA8834Vehicle *)(arg1));
    fn_1_A89B0( (fn_1_A89B0_Obj *)(arg0), (fn_1_A89B0_Arg1 *)(arg1), 1);
    fn_1_A89B0( (fn_1_A89B0_Obj *)(arg0), (fn_1_A89B0_Arg1 *)(arg1), 0);
    lbl_8006DB30();
}




void fn_1_A861C(FnA861CCamera *cam, FnA861CVehicle *veh)
{
    lbl_8006DBAC( (FnA861CCamera *)(cam));
    if (veh == NULL) {
        cam->pitch = 0.0f;
        cam->yaw = 0.0f;
        cam->roll = 0.0f;
    } else {
        f32 rad = -veh->unk_a4 / veh->unk_b0;
        f32 turn = 0.5f * (veh->unk_b8 / veh->unk_8);
        f32 yaw = 50.0f * turn + 10.0f * (57.2957763671875f * rad);
        f32 roll = -10.0f * (turn + 57.2957763671875f * rad);
        f32 lift;
        f32 limit;
        s32 locked;

        lift = veh->unk_c0 / veh->unk_8;

        cam->pitch += 0.2f * (-30.0f * ((lift < -1.8518518209457397f ? -(1.8518518209457397f + lift) : 0.0f) / 4.166666507720947f) - cam->pitch);

        locked = 0;
        if (cam->unk_e9 != 0) {
            u8 state = cam->unk_e8;
            if (state == 0x21 || state == 0x2a || state == 0x2b) {
                locked = 1;
            }
        }
        limit = locked ? 0.0f : 25.0f;
        if (yaw > limit) {
            yaw = limit;
        } else if (yaw < -limit) {
            yaw = -limit;
        }
        cam->yaw += 0.2f * (yaw - cam->yaw);

        if (roll > 30.0f) {
            roll = 30.0f;
        } else if (roll < -30.0f) {
            roll = -30.0f;
        }
        cam->roll += 0.2f * (roll - cam->roll);
    }
    mathutil_mtxA_rotate_z((182.04444885253906f * cam->pitch));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * cam->yaw));
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * cam->roll));
    lbl_8006DB74(cam->unk_15c);
}



/* The TU's shared literal pool (lbl_1_rodata_4A28 .. +0x58) in retail order, so the
 * function's own literals dedupe onto retail's displacements. */

void fn_1_A8834(FnA8834Camera *cam, FnA8834Vehicle *veh) {
    lbl_8006DAEC();
    if (veh == NULL) {
        cam->unk_d8 = 0.0f;
    } else {
        f32 lateral;
        f32 speed;
        f32 yaw;
        f32 roll;

        lateral = -veh->unk_a4 / veh->unk_b0;
        speed = -veh->unk_c0 / veh->unk_8;
        speed = speed - 0.46296295523643494f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        speed = speed / 4.166666507720947f;
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        yaw = 15.0f * (57.2957763671875f * lateral);
        speed = speed * (-30.0f * veh->unk_1fc);
        roll = yaw + speed;
        if (roll > 45.0f) {
            roll = 45.0f;
        } else if (roll < -45.0f) {
            roll = -45.0f;
        }
        cam->unk_d8 = cam->unk_d8 + 0.1f * (roll - cam->unk_d8);
    }
    lbl_8006DFC4(cam->unk_90);
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * (0.75f * cam->unk_dc)));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * cam->unk_e4));
    mathutil_mtxA_rotate_z((182.04444885253906f * cam->unk_d8));
    lbl_8006DB74(cam->unk_18c);
    lbl_8006DB30();
}

#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_translate_col.h"
/* primes the shared literal pool lbl_1_rodata_4A28 in retail order */

#define MTXA (mathutilData->mtxA)

void fn_1_A89B0(fn_1_A89B0_Obj *obj, fn_1_A89B0_Arg1 *arg1, s32 side) {
    fzgx_Vec tip;
    fzgx_Vec dir;
    fzgx_Vec bend;
    fzgx_Vec mid;
    f32 a;
    f32 b;
    f32 scale;
    f32 *vec;
    fzgx_Vec *ofs;
    s32 j1;
    s32 j2;
    f32 *m2;
    f32 v;
    f32 r1sq;
    f32 x;
    f32 y;
    f32 r1;
    f32 lenDiff;
    f32 dist;

    if (arg1 != NULL) {
        v = arg1->unk_1FC;
    } else {
        v = 0.0f;
    }
    if (side != 0) {
        vec = &obj->pos[0][0].x;
        scale = 0.05f;
        ofs = &obj->ofs[0];
        j1 = 3;
        j2 = 4;
        if (v > 0.0f) {
            a = v;
            b = 0.0f;
        } else {
            a = 0.0f;
            b = v;
        }
    } else {
        vec = &obj->pos[1][0].x;
        scale = -0.05f;
        ofs = &obj->ofs[1];
        j1 = 5;
        j2 = 6;
        if (v > 0.0f) {
            a = 0.0f;
            b = v;
        } else {
            a = v;
            b = 0.0f;
        }
    }

    lbl_8006DAEC();
    mathutil_mtxA_rotate_x((s32)(182.04445f * (25.0f * b)));
    lbl_8006DFC4(vec);
    mathutil_mtxA_rotate_x((s32)(182.04445f * (25.0f * a)));
    vec = &obj->joints[j1][0][0];
    lbl_8006DB74(vec);

    lbl_8006D758();
    mathutil_mtxA_set_translate(ofs);
    mathutil_mtxA_translate_x(scale);
    mathutil_mtxA_rotate_z((182.04445f * (-60.0f * v)));
    lbl_8006E0B4(-scale, 0.0f, 0.02f);
    psvec_set(&tip.x, MTXA[2][3], MTXA[1][3], MTXA[0][3]);
    m2 = &obj->joints[j2][0][0];
    lbl_8006DBAC(vec);

    dir.x = tip.x - lbl_801A6D00->mtxA[0][3];
    dir.y = tip.y - lbl_801A6D00->mtxA[1][3];
    dir.z = tip.z - lbl_801A6D00->mtxA[2][3];
    dist = lbl_8006D0B4(mathutil_sum_of_sq_3(dir.x, dir.y, dir.z));
    lbl_8006D668(&dir);
    fn_1_44884( (Vec3 *)(void *)(&dir));

    r1 = obj->len1;
    r1sq = r1 * r1;
    lenDiff = r1sq - (obj->len2 * obj->len2);
    x = (lenDiff + dist * dist) / (2.0f * dist);
    if (r1 > x) {
        y = lbl_8006D0B4(r1sq - x * x);
    } else {
        y = 0.0f;
        x = r1;
    }
    y = -y;
    lbl_8006E1F0(&bend, x, y, 0.0f);
    mid.x = vec[3] + bend.x;
    mid.y = vec[7] + bend.y;
    mid.z = vec[11] + bend.z;
    lbl_8006D668(&bend);
    fn_1_44884( (Vec3 *)(void *)(&bend));
    lbl_8006DB74(vec);

    bend.x = tip.x - mid.x;
    bend.y = tip.y - mid.y;
    bend.z = tip.z - mid.z;
    lbl_8006D668(&bend);
    fn_1_44884( (Vec3 *)(void *)(&bend));
    mathutil_mtxA_set_translate(&mid);
    lbl_8006DB74(m2);
    lbl_8006DB30();
}

u32 lbl_1_bss_6F640;

void fn_1_A8D4C(u32 retraceCount) {
    lbl_1_bss_6F640 += 1;
}

void fn_1_A8D64(u32 retraceCount) {
    pad_update_merged();
}

void fn_1_A8D84(void) {
    lbl_1_bss_6F640 = 0;
    VISetPreRetraceCallback(fn_1_A8D4C);
    VISetPostRetraceCallback(fn_1_A8D64);
}

// Returns the current driver state handle.
u32 fn_1_A8DC4(void) {
    return lbl_1_bss_6F640;
}

void fn_1_A8DD4(const char *format, ...) {
    char buffer[0x200];
#ifdef __MWERKS__
    Sig_parse_format_va_list args;

    debug_print_set_flag_0(0);
    __builtin_va_info(&args);
    vsprintf((u32)buffer, (u32)(format), (u32)(Sig_parse_format_va_list *)(&args));
#else
    va_list args;

    debug_print_set_flag_0(0);
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
#endif
    debug_print_puts(buffer);
}

// fn_1_A8E78: Take an argument, call debug_print_set_flag_0(0), then debug_print_puts with original arg.

void fn_1_A8E78(int arg) {
    debug_print_set_flag_0(0);
    debug_print_puts( (const char *)(arg));
}

void fn_1_A8EB0(int arg0, int arg1) {
    debug_print_set_flag_0(0);
    debug_print_set_pos_raw(arg0, arg1);
}

// Reset the current selection before applying the two provided values.
void fn_1_A8EF8(u16 arg0, u16 arg1) {
    debug_print_set_flag_0(0);
    debug_print_set_pos(arg0, arg1);
}

// Reset the mode before forwarding the supplied value.
void fn_1_A8F40(u8 arg0) {
    debug_print_set_flag_0(0);
    debug_print_set_flag_1(arg0);
}

void fn_1_A8F78(void) {
    debug_print_set_flag_0(0);
    debug_print_init();
}


/* retail data of this TU that follows the fn_1_A7F84 switch table */
Obj_1_data_343C4 lbl_1_data_343C4 = {
    0x00000000U,
    0x3F1EB852U,
    0x3F8AE148U,
    {0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xB8U, 0x51U, 0xEBU, 0xBEU, 0xF1U, 0x68U, 0x73U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x0CU, 0xCCU, 0xCDU, 0x3DU, 0xEBU, 0x85U, 0x1FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x01U, 0x47U, 0xAFU, 0x3EU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x06U, 0x66U, 0x67U, 0xBFU, 0x81U, 0x47U, 0xAFU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x21U, 0x47U, 0xAFU, 0xBFU, 0xA5U, 0x1EU, 0xB8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xDCU, 0x28U, 0xF7U, 0xBFU, 0x2AU, 0x3DU, 0x71U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xDEU, 0xB8U, 0x52U, 0xBFU, 0x1CU, 0x28U, 0xF6U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x53U, 0x33U, 0x33U, 0xBEU, 0x9EU, 0xB8U, 0x52U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x23U, 0xD7U, 0x0BU, 0x3EU, 0x4CU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x1EU, 0xB8U, 0x52U, 0xBFU, 0x82U, 0x8FU, 0x5CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xC7U, 0xAEU, 0x15U, 0xBFU, 0x75U, 0xC2U, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x3AU, 0xE1U, 0x48U, 0x3EU, 0xECU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xF8U, 0x51U, 0xEBU, 0xBEU, 0x99U, 0x99U, 0x9AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x21U, 0x47U, 0xAFU, 0x3DU, 0xB8U, 0x51U, 0xEBU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xE6U, 0x66U, 0x67U, 0x3EU, 0xFEU, 0xB8U, 0x52U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x15U, 0xC2U, 0x8FU, 0xBEU, 0x54U, 0x7AU, 0xE2U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x1DU, 0x70U, 0xA4U, 0xBEU, 0x33U, 0x33U, 0x33U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0xBFU, 0x28U, 0xF5U, 0xC3U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x6EU, 0x14U, 0x7BU, 0x3FU, 0x85U, 0x1EU, 0xB8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x6BU, 0x85U, 0x1FU, 0x3FU, 0x87U, 0xAEU, 0x15U, 0x3FU, 0x37U, 0x0AU, 0x3EU, 0x3EU, 0xD4U, 0x7AU, 0xE2U, 0x3FU, 0x6CU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x05U, 0x1EU, 0xB8U, 0x3EU, 0x94U, 0x7AU, 0xE2U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xE1U, 0x47U, 0xAFU, 0xBFU, 0x8EU, 0xB8U, 0x52U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xC0U, 0x00U, 0x00U, 0xBEU, 0x8AU, 0x3DU, 0x71U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x42U, 0x8FU, 0x5CU, 0xBCU, 0xF5U, 0xC2U, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xC7U, 0xAEU, 0x15U, 0xBCU, 0xA3U, 0xD7U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x3AU, 0xE1U, 0x48U, 0x3DU, 0x0FU, 0x5CU, 0x29U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x59U, 0x99U, 0x9AU, 0xBDU, 0x8FU, 0x5CU, 0x29U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0xBAU, 0x3DU, 0x71U, 0x3FU, 0x4FU, 0x5CU, 0x2AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x4CU, 0xCCU, 0xCDU, 0xBDU, 0x85U, 0x1EU, 0xB8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x26U, 0x66U, 0x67U, 0xBEU, 0x42U, 0x8FU, 0x5CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0xBCU, 0xCCU, 0xCDU, 0x3FU, 0x18U, 0x51U, 0xEBU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x59U, 0x99U, 0x9AU, 0xBFU, 0xDCU, 0x28U, 0xF7U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x10U, 0xA3U, 0xD7U, 0xBDU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x26U, 0x66U, 0x67U, 0xBFU, 0x39U, 0x99U, 0x9AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x33U, 0x33U, 0x33U, 0xBFU, 0x6BU, 0x85U, 0x1FU, 0xBEU, 0x94U, 0x7AU, 0xE2U, 0x3FU, 0x33U, 0x33U, 0x33U, 0xBEU, 0x94U, 0x7AU, 0xE2U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x2FU, 0x5CU, 0x29U, 0xBEU, 0xDCU, 0x28U, 0xF7U, 0xBFU, 0x37U, 0x0AU, 0x3EU, 0x3EU, 0xB0U, 0xA3U, 0xD7U, 0x3FU, 0x4EU, 0x14U, 0x7BU, 0x3EU, 0xD7U, 0x0AU, 0x3DU, 0x3FU, 0x59U, 0x99U, 0x9AU, 0xBFU, 0x95U, 0xC2U, 0x8FU, 0xBEU, 0xD7U, 0x0AU, 0x3DU, 0x3FU, 0x59U, 0x99U, 0x9AU, 0xBFU, 0x95U, 0xC2U, 0x8FU}
};
DriverPose lbl_1_data_345D4[44] = {
    {5461, -1075, 15645, {-13470, 11405, -16668}, {12909, 12235, 10276}, 5461, {30492, 15819, 31839}, 0.16962f, 0.016737f,
     {-0.167718f, 0.089449f, -0.002795f}, {-0.169178f, 0.035926f, -0.106301f}, {-0.065767f, -0.111901f, -0.061715f}, {-0.13f, 0.095f, -0.275f}, 0.116534f, 0.182986f},
    {8192, -3896, 16027, {-14526, 13427, -18654}, {14973, 12457, 11016}, 8192, {16456, 12371, 15714}, 0.194106f, 0.067651f,
     {-0.085861f, 0.141558f, 0.067288f}, {-0.09428f, 0.10348f, -0.066566f}, {-0.0405f, -0.065951f, -0.062421f}, {-0.0725f, 0.142f, -0.1785f}, 0.139419f, 0.120364f},
    {3671, -2221, 15241, {-15262, 10773, -16052}, {12996, 14576, 12411}, 3671, {19167, 15001, 19058}, 0.219085f, 0.040336f,
     {-0.102679f, 0.165886f, 0.027731f}, {-0.100232f, 0.08907f, -0.101084f}, {-0.045f, -0.092384f, -0.031269f}, {-0.091225f, 0.111561f, -0.239479f}, 0.15f, 0.1405f},
    {6371, -2750, 15827, {-13500, 14032, -18273}, {13188, 14258, 8547}, 6371, {20656, 13990, 22958}, 0.206467f, 0.050336f,
     {-0.116365f, 0.15843f, 0.043653f}, {-0.120909f, 0.133618f, -0.066289f}, {-0.043292f, -0.064662f, -0.04222f}, {-0.1f, 0.156f, -0.2145f}, 0.112799f, 0.151342f},
    {1820, 7354, 14002, {-13730, 1486, -18495}, {8161, 12639, 6008}, 1820, {23371, 13641, 27127}, 0.253386f, -0.177284f,
     {-0.155598f, 0.192365f, -0.176055f}, {-0.190124f, 0.02413f, -0.200694f}, {-0.07f, -0.098482f, -0.017361f}, {-0.142242f, 0.055228f, -0.352834f}, 0.1735f, 0.1625f},
    {2494, 5510, 12940, {-14323, 9414, -16232}, {8438, 14537, 7047}, 2498, {22657, 15458, 22477}, 0.180939f, -0.122168f,
     {-0.1375f, 0.137654f, -0.071642f}, {-0.136012f, 0.035428f, -0.20115f}, {-0.065f, -0.103246f, -0.030357f}, {-0.114703f, 0.052506f, -0.353726f}, 0.165f, 0.155f},
    {6371, -2207, 15973, {-12684, 10671, -18626}, {4896, 14253, -451}, 6371, {27066, 15782, 26882}, 0.220495f, 0.043515f,
     {-0.116148f, 0.155943f, 0.023976f}, {-0.129475f, 0.094888f, -0.078465f}, {-0.055f, -0.060825f, -0.039534f}, {-0.101101f, 0.093661f, -0.215557f}, 0.119998f, 0.140002f},
    {8344, -6111, 12799, {-22346, 15049, -27731}, {18257, 12244, 12690}, 8344, {21154, 12948, 25540}, 0.190501f, 0.115964f,
     {-0.136106f, 0.115055f, 0.085344f}, {-0.158304f, 0.103417f, -0.1094f}, {-0.059f, -0.075243f, -0.076779f}, {-0.125f, 0.1935f, -0.3385f}, 0.19635f, 0.248417f},
    {1820, 681, 16249, {-10185, 12250, -19847}, {12604, 9545, 4061}, 1820, {-25893, 12156, -23798}, 0.314158f, -0.004689f,
     {-0.213205f, 0.217005f, 0.000663f}, {-0.238583f, 0.1434f, -0.185394f}, {-0.119409f, -0.092647f, -0.013794f}, {-0.125f, 0.19f, -0.345f}, 0.20169f, 0.201362f},
    {7281, -3264, 15976, {-14563, 12912, -19587}, {9492, 15418, 4588}, 7281, {-19335, 15659, -19401}, 0.191384f, 0.05362f,
     {-0.096415f, 0.129309f, 0.053397f}, {-0.110437f, 0.085087f, -0.080799f}, {-0.04013f, -0.057149f, -0.044683f}, {-0.1f, 0.09f, -0.205f}, 0.141988f, 0.124736f},
    {6917, -2798, 16239, {-14075, 7124, -19455}, {8163, 13854, 3775}, 6917, {30330, 14708, 32200}, 0.217846f, 0.052659f,
     {-0.116f, 0.148953f, 0.052349f}, {-0.147872f, 0.043848f, -0.037022f}, {-0.055f, -0.058673f, -0.042662f}, {-0.1f, 0.061971f, -0.243894f}, 0.141598f, 0.213111f},
    {6371, -2366, 14843, {-14868, 9130, -17551}, {12678, 13568, 10468}, 6371, {21380, 15063, 21161}, 0.219607f, 0.041293f,
     {-0.08f, 0.150994f, 0.046134f}, {-0.089101f, 0.070013f, -0.051516f}, {-0.038536f, -0.053727f, -0.034564f}, {-0.07f, 0.1f, -0.18f}, 0.127186f, 0.133313f},
    {3276, -801, 12432, {-14697, 9026, -17911}, {5907, 15090, 3127}, 3276, {26380, 15636, 27307}, 0.2509f, 0.008824f,
     {-0.109517f, 0.188742f, 0.011132f}, {-0.121103f, 0.110188f, -0.082106f}, {-0.0472f, -0.094973f, -0.023221f}, {-0.098707f, 0.11711f, -0.270126f}, 0.122467f, 0.189476f},
    {8192, -3213, 16071, {-17695, 11475, -23584}, {17652, 11301, 11475}, 8192, {24369, 14500, 24668}, 0.19461f, 0.054723f,
     {-0.097502f, 0.117237f, 0.057946f}, {-0.133943f, 0.073107f, -0.054551f}, {-0.039f, -0.053034f, -0.049498f}, {-0.105f, 0.13f, -0.175f}, 0.126218f, 0.136317f},
    {2730, -3550, 16257, {-13395, 9802, -20820}, {11368, 12538, 4787}, 2730, {-32298, 14652, -30740}, 0.253115f, 0.08049f,
     {-0.123749f, 0.190137f, 0.026329f}, {-0.171565f, 0.084581f, -0.132261f}, {-0.079435f, -0.095757f, -0.023063f}, {-0.11f, 0.115f, -0.31f}, 0.196415f, 0.190544f},
    {3640, -2549, 16202, {-15180, 8834, -18691}, {13059, 13821, 9942}, 3640, {-22253, 15522, -22441}, 0.234108f, 0.069672f,
     {-0.102902f, 0.151598f, 0.049134f}, {-0.120505f, 0.073331f, -0.041619f}, {-0.049927f, -0.068985f, -0.022442f}, {-0.1f, 0.102199f, -0.182804f}, 0.121126f, 0.145558f},
    {0, 8905, 13973, {-11209, -370, -23397}, {4822, 10538, -1266}, 0, {-23633, 15354, -23909}, 0.193877f, -0.200199f,
     {-0.116f, 0.141805f, -0.14592f}, {-0.221021f, 0.009879f, -0.139942f}, {-0.048827f, -0.083966f, 0.0025f}, {-0.14f, 0.0f, -0.27f}, 0.16873f, 0.153549f},
    {2711, -1681, 16288, {-14356, 9656, -15749}, {-4958, 15018, -5987}, 2711, {-27486, 14419, -26200}, 0.212538f, 0.030258f,
     {-0.114896f, 0.150798f, 0.00487f}, {-0.110308f, 0.075547f, -0.095334f}, {-0.04989f, -0.070708f, -0.016214f}, {-0.096025f, 0.066311f, -0.224428f}, 0.125398f, 0.130209f},
    {5825, -2072, 14107, {-12677, 8584, -19506}, {8849, 12566, 3308}, 5825, {24896, 14523, 26545}, 0.220474f, 0.044883f,
     {-0.115278f, 0.154242f, 0.032053f}, {-0.142195f, 0.067011f, -0.06637f}, {-0.052626f, -0.06281f, -0.036297f}, {-0.09f, 0.084141f, -0.209691f}, 0.134242f, 0.153488f},
    {7281, -2018, 14368, {-13875, 14014, -14679}, {10351, 15358, 9632}, 7281, {19351, 13557, 21966}, 0.246317f, 0.048261f,
     {-0.115845f, 0.181674f, 0.050925f}, {-0.109529f, 0.143394f, -0.116858f}, {-0.048364f, -0.086643f, -0.069427f}, {-0.1f, 0.156f, -0.277f}, 0.17221f, 0.16092f},
    {8192, -2258, 16189, {-14852, 14569, -16690}, {15510, 13176, 13735}, 8192, {16355, 13624, 15568}, 0.216167f, 0.042505f,
     {-0.082128f, 0.148185f, 0.043848f}, {-0.082883f, 0.122496f, -0.102371f}, {-0.043237f, -0.063811f, -0.060276f}, {-0.0725f, 0.1625f, -0.2325f}, 0.14846f, 0.136535f},
    {1820, -1297, 14630, {-16446, 8173, -20218}, {16545, 13481, 12749}, 1820, {16819, 15372, 16792}, 0.262078f, 0.026176f,
     {-0.074203f, 0.183272f, 0.023886f}, {-0.107671f, 0.096363f, -0.068901f}, {-0.048311f, -0.111563f, -0.017133f}, {-0.09f, 0.145f, -0.25f}, 0.131463f, 0.188347f},
    {3640, -2660, 16167, {-12690, 9726, -16573}, {7575, 13463, 4581}, 3643, {-28723, 15635, -29007}, 0.232076f, 0.054499f,
     {-0.108472f, 0.165082f, 0.034812f}, {-0.109796f, 0.092136f, -0.063526f}, {-0.04732f, -0.068979f, -0.022461f}, {-0.078488f, 0.106845f, -0.183811f}, 0.122448f, 0.12516f},
    {3640, -2509, 16023, {-12669, 8533, -19676}, {5147, 13525, -744}, 3640, {18589, 13411, 18280}, 0.289835f, 0.064099f,
     {-0.131642f, 0.203911f, 0.07015f}, {-0.166019f, 0.098648f, -0.048069f}, {-0.052111f, -0.096332f, -0.032392f}, {-0.115f, 0.095f, -0.23f}, 0.161982f, 0.188984f},
    {8192, -4192, 16329, {-15021, 10883, -21131}, {13719, 13646, 7880}, 8192, {32031, 15622, 32623}, 0.209066f, 0.078361f,
     {-0.114896f, 0.154345f, 0.043898f}, {-0.141443f, 0.100094f, -0.059793f}, {-0.055f, -0.053034f, -0.049498f}, {-0.115f, 0.125f, -0.195f}, 0.119998f, 0.140002f},
    {7281, -3176, 15633, {-12813, 14955, -11790}, {14761, 13251, 15887}, 7281, {19029, 13688, 20924}, 0.217642f, 0.062366f,
     {-0.100912f, 0.140896f, 0.065175f}, {-0.092068f, 0.122129f, -0.085324f}, {-0.041542f, -0.06699f, -0.055864f}, {-0.09f, 0.1655f, -0.2255f}, 0.151922f, 0.146746f},
    {2730, -2331, 15946, {-10929, 8141, -19607}, {8012, 11002, 1496}, 2730, {25223, 15015, 24971}, 0.357803f, 0.076695f,
     {-0.206695f, 0.27374f, 0.073494f}, {-0.251083f, 0.134677f, -0.071067f}, {-0.114738f, -0.070678f, -0.016345f}, {-0.145f, 0.15f, -0.26f}, 0.205443f, 0.217219f},
    {5461, -2281, 15308, {-14169, 9376, -21319}, {12332, 12696, 5882}, 5461, {21995, 14773, 24270}, 0.251823f, 0.047861f,
     {-0.116f, 0.176342f, 0.050455f}, {-0.159128f, 0.092094f, -0.068543f}, {-0.055f, -0.064038f, -0.034083f}, {-0.115f, 0.12f, -0.21f}, 0.152047f, 0.150785f},
    {3640, -1579, 16365, {-11354, 7507, -21288}, {8074, 11071, 411}, 3640, {23600, 11676, 24484}, 0.322305f, 0.059795f,
     {-0.154389f, 0.249356f, 0.027568f}, {-0.211498f, 0.136985f, -0.082931f}, {-0.063f, -0.089271f, -0.03249f}, {-0.135f, 0.14f, -0.22f}, 0.167627f, 0.156999f},
    {8192, -4004, 14088, {-15870, 8559, -23414}, {15832, 9211, 8551}, 8192, {17851, 8573, 20859}, 0.287379f, 0.121101f,
     {-0.138654f, 0.204653f, 0.068987f}, {-0.210861f, 0.114264f, -0.055142f}, {-0.0565f, -0.070707f, -0.070714f}, {-0.12617f, 0.205f, -0.20624f}, 0.169683f, 0.19554f},
    {5461, -1179, 15858, {-13574, 11257, -16021}, {4600, 14930, 2512}, 5461, {-23319, 13977, -22477}, 0.239264f, 0.033043f,
     {-0.138514f, 0.151957f, 0.027827f}, {-0.135722f, 0.071773f, -0.122049f}, {-0.0565f, -0.086601f, -0.050002f}, {-0.11434f, 0.077025f, -0.279013f}, 0.17f, 0.1585f},
    {8192, -1951, 15812, {-9920, 10118, -19397}, {6795, 11945, -1292}, 8192, {24792, 13494, 25580}, 0.442488f, 0.064299f,
     {-0.215761f, 0.343732f, 0.081858f}, {-0.253844f, 0.215581f, -0.113245f}, {-0.11339f, -0.089792f, -0.086256f}, {-0.160845f, 0.204004f, -0.319993f}, 0.236512f, 0.226997f},
    {4551, -521, 16341, {-12784, 10878, -19319}, {311, 14596, -5761}, 4551, {22794, 13952, 23532}, 0.204527f, 0.020856f,
     {-0.084475f, 0.155235f, 0.002633f}, {-0.104237f, 0.086857f, -0.119432f}, {-0.05016f, -0.066765f, -0.028374f}, {-0.085f, 0.075f, -0.25f}, 0.141301f, 0.132509f},
    {5461, -3356, 15768, {-18001, 8012, -27239}, {19536, 12396, 9594}, 5461, {16223, 14480, 16238}, 0.152614f, 0.04579f,
     {-0.067721f, 0.098967f, 0.029578f}, {-0.10036f, 0.079838f, -0.006972f}, {-0.04531f, -0.020299f, -0.011719f}, {-0.085f, 0.1f, -0.07f}, 0.052604f, 0.067933f},
    {7281, -2020, 14368, {-17614, 12660, -17552}, {18965, 14623, 18915}, 7281, {-17886, 16378, -17887}, 0.201469f, 0.0501f,
     {-0.091381f, 0.118053f, 0.035368f}, {-0.096492f, 0.072621f, -0.087203f}, {-0.03894f, -0.082534f, -0.069249f}, {-0.105f, 0.107f, -0.295f}, 0.13082f, 0.210793f},
    {7281, -2344, 16024, {-14214, 11377, -20086}, {10361, 14552, 4802}, 7281, {21815, 12562, 24157}, 0.197176f, 0.042262f,
     {-0.079601f, 0.138425f, 0.024706f}, {-0.094116f, 0.099259f, -0.055512f}, {-0.034105f, -0.048561f, -0.040745f}, {-0.0775f, 0.1075f, -0.16f}, 0.090441f, 0.106121f},
    {8192, -2246, 16170, {-16943, 14614, -18720}, {16774, 13831, 14978}, 8192, {16402, 13636, 15645}, 0.174624f, 0.031569f,
     {-0.06859f, 0.111639f, 0.035681f}, {-0.073872f, 0.088452f, -0.103137f}, {-0.0405f, -0.065954f, -0.062418f}, {-0.07f, 0.117f, -0.2185f}, 0.14084f, 0.118906f},
    {1820, -2441, 16368, {-14794, 9124, -18269}, {9484, 14725, 6439}, 1820, {-27335, 15919, -27501}, 0.167319f, 0.029259f,
     {-0.076665f, 0.122719f, 0.038407f}, {-0.09039f, 0.047625f, -0.05296f}, {-0.036315f, -0.061084f, -0.00823f}, {-0.073955f, 0.059291f, -0.178575f}, 0.119061f, 0.127221f},
    {910, -6428, 15099, {-22007, 12958, -27669}, {21023, 12262, 14795}, 910, {30063, 14499, 30174}, 0.162572f, 0.075609f,
     {-0.064056f, 0.059576f, 0.049549f}, {-0.099063f, 0.040957f, -0.066792f}, {-0.028085f, -0.059153f, -0.005174f}, {-0.09f, 0.1f, -0.21f}, 0.122911f, 0.155167f},
    {910, 0, 15987, {-20222, 11248, -31024}, {24791, 13902, 13418}, 910, {-18385, 14812, -18647}, 0.308951f, -0.003616f,
     {-0.071675f, 0.182083f, 8.8e-05f}, {-0.121221f, 0.173718f, -0.093569f}, {-0.111384f, -0.024827f, -0.002229f}, {-0.115f, 0.195f, -0.185f}, 0.106285f, 0.094081f},
    {2912, -2254, 16372, {-14387, 11186, -16873}, {10250, 14666, 8067}, 2912, {16384, 15150, 16384}, 0.226503f, 0.036251f,
     {-0.116148f, 0.163525f, 0.026369f}, {-0.119312f, 0.096146f, -0.097585f}, {-0.055f, -0.073867f, -0.018575f}, {-0.1f, 0.115f, -0.26f}, 0.141118f, 0.164643f},
    {2730, -631, 12767, {26894, 13525, 22320}, {19803, 8138, 14440}, 2730, {-25985, 12741, -27213}, 0.192352f, 0.023132f,
     {-0.08503f, 0.116707f, 0.009747f}, {-0.097138f, 0.135636f, -0.070178f}, {-0.060429f, -0.046915f, -0.009986f}, {-0.085f, 0.2f, -0.135f}, 0.083024f, 0.092151f},
    {5461, -3356, 15768, {-18001, 8012, -27239}, {19536, 12396, 9594}, 5461, {16223, 14480, 16238}, 0.152614f, 0.04579f,
     {-0.067721f, 0.098967f, 0.029578f}, {-0.10036f, 0.079838f, -0.006972f}, {-0.04531f, -0.020299f, -0.011719f}, {-0.085f, 0.1f, -0.07f}, 0.052604f, 0.067933f},
    {5461, -3356, 15768, {-18001, 8012, -27239}, {19536, 12396, 9594}, 5461, {16223, 14480, 16238}, 0.152614f, 0.04579f,
     {-0.067721f, 0.098967f, 0.029578f}, {-0.10036f, 0.079838f, -0.006972f}, {-0.04531f, -0.020299f, -0.011719f}, {-0.085f, 0.1f, -0.07f}, 0.052604f, 0.067933f},
};
u8 lbl_1_data_355A4[0xB0] = {
    0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x66U, 0x66U, 0x66U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x66U, 0x66U, 0x66U, 0x3FU, 0x4CU, 0xCCU, 0xCDU, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x40U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x59U, 0x99U, 0x9AU, 0x3FU, 0x26U, 0x66U, 0x66U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x40U, 0x00U, 0x00U, 0x3FU, 0x40U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U, 0x3FU, 0x80U, 0x00U, 0x00U
};
u8 lbl_1_data_35654[0x210] = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x23U, 0xD7U, 0x0AU, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBDU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x3DU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x3DU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0xF5U, 0xC2U, 0x8FU, 0xBCU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x23U, 0xD7U, 0x0AU, 0xBCU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0x23U, 0xD7U, 0x0AU, 0xBCU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0x23U, 0xD7U, 0x0AU, 0x3DU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0xA3U, 0xD7U, 0x0AU, 0xBCU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0xBCU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x75U, 0xC2U, 0x8FU, 0x3DU, 0xB8U, 0x51U, 0xECU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBDU, 0x4CU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBDU, 0x75U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0xF5U, 0xC2U, 0x8FU, 0xBCU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBDU, 0x4CU, 0xCCU, 0xCDU, 0xBCU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBDU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x4CU, 0xCCU, 0xCDU, 0x3DU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0xBDU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x3DU, 0x75U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0xBCU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0xBDU, 0x23U, 0xD7U, 0x0AU, 0xBCU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBDU, 0x75U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0xBDU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0xBDU, 0xCCU, 0xCCU, 0xCDU
};
u8 lbl_1_data_35864[0x12C] = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x0FU, 0x5CU, 0x29U, 0x3DU, 0xB8U, 0x51U, 0xECU, 0x00U, 0x00U, 0x00U, 0x00U, 0xBCU, 0xA3U, 0xD7U, 0x0AU, 0x3EU, 0x42U, 0x8FU, 0x5CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xB8U, 0x51U, 0xECU, 0xBFU, 0xA1U, 0x47U, 0xAEU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x99U, 0x99U, 0x9AU, 0x3DU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xFAU, 0xE1U, 0x48U, 0x3DU, 0xE1U, 0x47U, 0xAEU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x4CU, 0xCCU, 0xCDU, 0x3CU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x85U, 0x1EU, 0xB8U, 0x3DU, 0x75U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xB8U, 0x51U, 0xECU, 0x3EU, 0x4CU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x61U, 0x47U, 0xAEU, 0x3DU, 0x8FU, 0x5CU, 0x29U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x8FU, 0x5CU, 0x29U, 0x3DU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x23U, 0xD7U, 0x0AU, 0x3DU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x23U, 0xD7U, 0x0AU, 0x3EU, 0x0FU, 0x5CU, 0x29U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x4CU, 0xCCU, 0xCDU, 0x3DU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x0FU, 0x5CU, 0x29U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x85U, 0x1EU, 0xB8U, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x0FU, 0x5CU, 0x29U, 0x3DU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x75U, 0xC2U, 0x8FU, 0x3EU, 0x0FU, 0x5CU, 0x29U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x99U, 0x99U, 0x9AU, 0x3EU, 0x61U, 0x47U, 0xAEU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x99U, 0x99U, 0x9AU, 0xBEU, 0xB3U, 0x33U, 0x33U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0xCCU, 0xCCU, 0xCDU, 0x3DU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x75U, 0xC2U, 0x8FU, 0x3DU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x75U, 0xC2U, 0x8FU, 0x3DU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x75U, 0xC2U, 0x8FU, 0x3DU, 0xA3U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0xF5U, 0xC2U, 0x8FU, 0x3DU, 0xE1U, 0x47U, 0xAEU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x23U, 0xD7U, 0x0AU, 0xBCU, 0x23U, 0xD7U, 0x0AU
};


