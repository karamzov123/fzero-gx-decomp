#include "types.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "mathutil_mtxA_translate_col.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"

extern void fn_1_DC6FC(void *context);
extern void fn_1_DC5E8(BgForWork *, intptr_t);
extern void fn_1_9AD54(void);
extern void fn_1_9AD88(void);
extern void fn_1_9A508(void);
extern void *fn_1_9D260();
extern void fn_1_72648(void);
extern void *ord_tbl_get_entry(s32);
extern void *ord_tbl_alloc_node(s32);
extern void fn_1_DC764();
extern void ord_tbl_insert_node(void *, void *);

// fn_1_DC204: empty in retail (single blr).
void fn_1_DC204(void) {
}

#include "rel/main_rel/bg_san.h"

extern void fn_1_DC3A4();

void fn_1_DC208(void) {
    BgForWork *obj = (BgForWork *)lbl_1_data_2A7E0.unk_3C;

    obj->spots.count = 0;
    fn_1_9A508();
    fn_1_103D28(&obj->flare, 0.5f, 0x14);
    fn_1_DC3A4(obj);
}

// fn_1_DC264: empty in retail (single blr).
void fn_1_DC264(void) {
}

void fn_1_9AD54(void);

void fn_1_DCB10(void);
void fn_1_DC454();
void fn_1_DC648();
void fn_1_627C(s32);

// Initializes scene data and updates each active scene entry.
void fn_1_DC268(void) {
    BgForWork *scene_data;
    s32 entry_index;
    intptr_t entry_count;

    scene_data = (BgForWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    entry_count = (intptr_t)fn_1_9D260();
    fn_1_DCB10();
    fn_1_DC454(scene_data, entry_count);

    entry_count = fn_1_58C4();
    for (entry_index = 0; entry_index < entry_count; entry_index++) {
        fn_1_5948(entry_index);
        fn_1_DC648(scene_data);
        fn_1_627C(entry_index);
    }
}

#include "rel/main_rel/bg_san.h"

extern void fn_1_DC404();

void fn_1_DC2F8(void) {
    BgForWork *obj;

    obj = (BgForWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_72648();
    fn_1_DC404(obj);
    fn_1_103F10(&obj->flare);
}

// Builds the active background scene and publishes it to the renderer.
void fn_1_DC33C(void) {
    BgForWork *background;
    intptr_t scene_data;

    background = (BgForWork *)lbl_1_data_2A7E0.unk_3C;
    scene_data = (intptr_t)fn_1_9D260(&lbl_1_data_2A7E0);
    fn_1_103F58(&background->flare);
    fn_1_DC6FC(background);
    fn_1_DC5E8(background, scene_data);
    fn_1_9AD88();
}

// fn_1_DC3A0: empty in retail (single blr).
void fn_1_DC3A0(void) {
}



// Marks each entry as initialized and processes all entries in the container.
void fn_1_DC3A4(BgForWork *container) {
    s32 count;
    SpotLight *entry;

    count = container->spots.count;
    entry = container->spots.lights;
    while (count > 0) {
        entry->point_count = 1;
        fn_1_103090(entry);
        count--;
        entry++;
    }
}

// Calls the cleanup routine for each entry in the container.


void fn_1_DC404(BgForWork *container) {
    s32 count;
    SpotLight *entry;

    count = container->spots.count;
    entry = container->spots.lights;
    while (count > 0) {
        fn_1_1030A4(entry);
        count--;
        entry++;
    }
}

#include "game/game_main.h"
extern f32 lbl_8006D188(s32);



void fn_1_DC454(BgForWork *container, void *arg) {
    void *saved_arg;
    s32 count;
    SpotLight *entry;

    saved_arg = arg;
    entry = container->spots.lights;
    count = container->spots.count;
    while (count > 0) {
        if (((1) & ((entry->flags >> 28)))) {
            entry->color.x = 0.6499999761581421f;
            entry->color.y = 0.75f;
            entry->color.z = 1.0f;
        } else if ((entry->flags >> 29) & 1) {
            entry->color.x = 1.0f;
            entry->color.y = 0.0f;
            entry->color.z = 0.0f;
        } else {
            entry->color.x = PPC_FABS(lbl_8006D188(
                (182.04444885253906f * lbl_801A66A0)));
            entry->color.y = PPC_FABS(lbl_8006D188(
                ((((lbl_801A66A0) * (182.04444885253906f)) * (0.5)))));
            entry->color.z = PPC_FABS(lbl_8006D188(
                (2.0 * (182.04444885253906f * lbl_801A66A0))));
        }
        fn_1_1030D4(entry, saved_arg);
        count--;
        entry++;
    }
}



// Apply the supplied argument to each active entry in the container.
void fn_1_DC5E8(BgForWork *container, intptr_t arg) {
    s32 count;
    SpotLight *entry;

    entry = container->spots.lights;
    count = container->spots.count;
    while (count > 0) {
        fn_1_103264(entry, (void *)arg);
        count--;
        entry++;
    }
}

extern s32 fn_1_1FB80(u8 *, s32);

void fn_1_DC648(void *object) {
    u32 index;
    u32 direction;
    u32 offset;
    u8 local;
    s32 value;

    index = fn_1_5910();
    fn_1_681C(index, &local);
    direction = fn_1_1FB80(&local, 1);
    offset = (index << 1) + 0x2264;
    if ((direction & 1) != 0) {
        value = *(s16 *)((u8 *)object + offset);
        value += 1;
        *(s16 *)((u8 *)object + offset) = (value < 0) ? 0 : ((value > 30) ? 30 : value);
    } else {
        value = *(s16 *)((u8 *)object + offset);
        value -= 1;
        *(s16 *)((u8 *)object + offset) = (value < 0) ? 0 : ((value > 30) ? 30 : value);
    }
}

typedef struct Handler {
    u8 unk_00[4];
    void (*unk_04)(void);
    void *unk_08;
} Handler;

// Registers the callback and its context with a newly allocated handler.
void fn_1_DC6FC(void *context) {
    void *value;
    Handler *handler;

    value = ord_tbl_get_entry(0);
    handler = ord_tbl_alloc_node(12);
    if (handler != 0) {
        handler->unk_04 = fn_1_DC764;
        handler->unk_08 = context;
        ord_tbl_insert_node(value, handler);
    }
}


/* .rodata 0x66D0: the literals fn_1_DC208 and fn_1_DC454 pool before this function's own */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SanVec;


typedef struct {
    u8 pad_0[0x108];
    f32 unk_108;
} SanProgress;


extern void fn_1_869B0(s32, SanVec *);
extern void fn_1_862A8(s32, SanVec *);
extern SanProgress *fn_1_8627C(s32);
extern void fn_1_6914(u8, SanVec *);
extern f32 lbl_8006D188(s32);

extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void fn_80074A60(s32, s32);
extern void lbl_8006D860(f32, f32, f32);
extern void fn_80072B7C(s32);
extern void fn_1_56000(u8, u8, u8);
extern void fn_1_560F0(s32, f32 (*)[4]);
extern void fn_80074A6C(void);
extern void fn_80072270(f32 *);

static inline void san_cross(const SanVec *a, const SanVec *b, SanVec *out) {
    f32 ax, ay, az, bx, bz, by;
    f32 x, y, z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;
    x = ay * bz;
    y = az * bx;
    z = ax * by;
    x = x - az * by;
    y = y - ax * bz;
    z = z - ay * bx;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* the viewport's own pad port (fn_1_5910) and its camera mode */
/* WARNING: compiler-diff device, not original code: a wrapper with one caller that only changes
 * registers. */
static inline s32 view_mode(s32 *port) {
    *port = fn_1_5910();
    return camera_get_mode();
}

/* retail translates mtxA in place (each fmadds result in its column-0 load register), as in fn_1_44A74 */
void fn_1_DC764(Handler *handler) {
    BgForWork *obj = handler->unk_08;
    void *model = obj->unk_2260;
    s32 port;
    s32 mode;
    SanVec from;
    SanVec to;
    SanVec dir;
    SanVec fwd;
    SanVec up;
    SanVec side;
    f32 proj[7];
    f32 ortho[4][4];
    f32 mtx[3][4];
    f32 lateral;
    f32 d;
    f32 d2;
    f32 size;
    f32 scale;
    f32 base;
    f32 wave;
    f32 x;
    f32 t;
    s8 sign;

    mode = view_mode(&port);
    if (mode == -1) {
        return;
    }
    if (obj->unk_2264[port] <= 0) {
        return;
    }
    fn_1_869B0(mode, &fwd);
    fn_1_862A8(mode, &up);
    san_cross(&fwd, &up, &side);
    lateral = fn_1_8627C(mode)->unk_108;
    fn_1_681C(port, &from);
    fn_1_6914(port, &to);
    dir.x = to.x - from.x;
    dir.y = to.y - from.y;
    dir.z = to.z - from.z;
    d = lbl_8006D6FC(&fwd, &dir);
    sign = (d > 0.0f) ? 1 : -1;
    d2 = lbl_8006D6FC(&side, &dir);
    wave = 0.85f + (f32)(0.15f * lbl_8006D188(65536.0f * (lbl_801A66A0 % 60) / 60.0f));
    base = 0.0f;
    size = base + (f64)(wave / 2.0f * PPC_FABS(d));
    scale = size * obj->unk_2264[port] / 30.0f;
    GXGetProjectionv(proj);
    C_MTXOrtho(ortho, 5.0f, -5.0f, -5.0f, 5.0f, 0.1f, 90000.0f);
    fn_800737E4(ortho, 1);
    lbl_8006D7F4(0.0f, 0.0f, -0.1f);
    fn_80072558();
    fn_1_5621C(scale, scale, scale, 1.0f);
    fn_80074A60(1, 1);
    x = -(sign * (d2 + lateral / 60.0f));
    lbl_8006D860(1.0 / (1.0 + (f64)(3.0 * PPC_FABS(x))), 1.0f, 1.0f);
    t = (x > 0.0f) ? 0.0f : -(3.0f * x);
    mathutil_mtxA_translate_x(t);
    fn_80072B7C(0);
    fn_1_56000(1, 3, 0);
    lbl_8006DB74(mtx);
    fn_1_560F0(0, mtx);
    fn_1_556B8(model);
    fn_80072B7C(1);
    fn_1_56000(1, 3, 1);
    fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
    fn_80074A6C();
    fn_80072270(proj);
}

#include "rel/main_rel/bg_lig.h"
#include "rel/main_rel/bg_san.h"

typedef struct fn_1_DCB10_Entry {
    Vec3 position;
    u8 pad_0c[0x14];
    u32 flags;
} fn_1_DCB10_Entry;

typedef struct fn_1_DCB10_Container {
    u8 pad_00[0xa4];
    s32 count;
    fn_1_DCB10_Entry *entries;
} fn_1_DCB10_Container;

void fn_1_DCB10(void) {
    fn_1_DCB10_Container **global;
    s32 i;
    fn_1_DCB10_Entry *entry;

    global = (fn_1_DCB10_Container **)&lbl_1_bss_3BE0;
    i = 0;
    entry = (*global)->entries;
    while (i < (*global)->count) {
        if (entry->flags & 2) {
            bg_lig_spawn_spark_particle(&entry->position, 6.0f);
        }
        i++;
        entry++;
    }
}

#include "rel/main_rel/bg_san.h"

s32 fn_1_DCB9C(s32 value, void **data) {
    BgForWork *obj;

    obj = (BgForWork *)lbl_1_data_2A7E0.unk_3C;
    switch (value) {
    case 0:
        obj->unk_1584 = *data;
        break;
    case 1:
        obj->flare.model = *data;
        break;
    case 2:
        obj->unk_2260 = *data;
        break;
    }
    return 1;
}
