/* Previously matched Japan/PAL units of live_camera.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern u32 fn_80008E30(u32);
extern u8 lbl_1_bss_17B4[12];
extern void strcpy(Obj_1_bss_3B30 *, void *);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

extern void fn_1_6DD0(void *);
extern u32 *fn_1_1289C(u32 *);
extern s32 fn_1_4C10(void);
extern s32 fn_1_40BB4(void);
extern s32 fn_1_F2F34(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern f32 lbl_1_rodata_4E0[5];
extern f32 lbl_1_bss_1160[403];
extern void fn_1_5370(s32, s16);
extern f32 lbl_1_rodata_4F4[19];
extern const f64 lbl_1_rodata_548[2];
extern u32 lbl_801A63C0;
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern s32 lbl_8006D24C(f32, f32);
extern int sprintf(char *, const char *, ...);

/* fzgx:begin fn_1_1138C */
#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
typedef struct { f32 x, y, z; } V3;
extern const f64 lbl_1_rodata_540;
extern void fn_1_862D4(int, V3 *);

typedef struct {
    u8 type;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1C[0x30];
    V3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    u8 unk_7C[0x40];
} Cam;

static inline void fn_1_1138C_read_pointer(Cam *c, Obj_1_data_4754 *base, s32 index)
{
    extern const f32 lbl_1_rodata_608[13];
    u8 *row = (u8 *)base;
    Obj_1_data_4754 *entry;

    row += index << 4;
    entry = (Obj_1_data_4754 *)row;
    c->unk_5C = entry->unk_C;
    c->unk_58 = lbl_1_rodata_608[0];
}
static inline void fn_1_1138C_approach(V3 *cur, V3 *target, f32 t) {
    extern const f32 lbl_1_rodata_604;
    cur->x = cur->x + (f32)(t * (lbl_1_rodata_604 * (target->x - cur->x)));
    cur->y = cur->y + (f32)(t * (lbl_1_rodata_604 * (target->y - cur->y)));
    cur->z = cur->z + (f32)(t * (lbl_1_rodata_604 * (target->z - cur->z)));
}
void fn_1_1138C(Cam *c)
{
    V3 b;
    V3 a;
    u32 r;
    u32 state;

    if (c->type == 5 || c->type <= 1 || c->type == 2) {
        state = (lbl_801A63C0) * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = state;
        r = (state >> 16) & 0x7fff;
        c->unk_14 = r % 6;
        c->unk_4 = r % 6;
    }
    fn_1_8636C(c->unk_6, c->unk_7C);
    fn_1_862D4(c->unk_6, &a);
    lbl_8006DC6C(c->unk_7C);
    mathutil_mtxA_set_translate((Vec3 *)(void *)&a);
    lbl_8006E1B0((u8 *)&lbl_1_data_4754 + c->unk_4 * 16, c->unk_1C);
    c->unk_4C = a;
    fn_1_862A8(c->unk_6, &b);
    fn_1_1138C_approach((V3 *)&c->unk_70, &b, lbl_1_data_4484);
    {
        Obj_1_data_4754 *base = &lbl_1_data_4754;
        fn_1_1138C_read_pointer(c, base, c->unk_4);
    }
}
/* fzgx:end fn_1_1138C */

/* fzgx:begin fn_1_11C08 */
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
#include "dolphin/hw_regs.h"

typedef struct {
    f32 x, y, z;
} fn_1_11C08_Vec;

/* local view of the live camera record, fields as this function uses them */
typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    fn_1_11C08_Vec unk_1C;
    u8 pad_28[0xC];
    fn_1_11C08_Vec unk_34;
    u8 pad_40[0xC];
    fn_1_11C08_Vec unk_4C;
    u8 pad_58[0x18];
    fn_1_11C08_Vec unk_70;
} fn_1_11C08_Camera;

extern void fn_1_862D4(s16, fn_1_11C08_Vec *);
extern u32 fn_1_20A5C(fn_1_11C08_Vec *, u32 *);
extern void fn_1_15578(fn_1_11C08_Vec *, fn_1_11C08_Vec *, u32 *, fn_1_11C08_Vec *, s32, u32 *, s32, s32, s32, s32);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);

/* fp_contract off: retail keeps each product separate (fmuls; fadds). opt_propagation off, with the x/y/z
 * temporaries for the locked-cache stores, gives retail's register colouring (as in fn_1_11544) */
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 200 disassembly lines (live_camera/fn_1_11C08.c) */
#pragma fp_contract off

/* moves dst toward src by rate * f of the difference, per component */
static inline void fn_1_11C08_follow(fn_1_11C08_Vec *dst, f32 *src, f32 rate, f32 f) {
    dst->x = dst->x + f * (rate * (src[0] - dst->x));
    dst->y = dst->y + f * (rate * (src[1] - dst->y));
    dst->z = dst->z + f * (rate * (src[2] - dst->z));
}
#include "mathutil_mtxA_set_translate.h"

void fn_1_11C08(fn_1_11C08_Camera *cam) {
    f32 mtx[3][4];
    fn_1_11C08_Vec pos;
    fn_1_11C08_Vec up;
    fn_1_11C08_Vec target;
    fn_1_11C08_Vec hit;
    u32 id;
    u32 buf;

    if (cam->unk_0 == 3 && fn_1_40BB4() == 0) {
        if ((lbl_1_bss_9F8[0].pressed.analog >> 1) & 1) {
            cam->unk_14++;
        }
        if (lbl_1_bss_9F8[0].pressed.analog & 1) {
            cam->unk_14--;
        }
        if (cam->unk_14 > 8) {
            cam->unk_14 = 0;
        }
        if (cam->unk_14 < 0) {
            cam->unk_14 = 8;
        }
    }

    fn_1_8636C(cam->unk_6, mtx);
    fn_1_11C08_follow(&cam->unk_34, &lbl_1_data_4AA0[cam->unk_4].unk_C, lbl_1_data_4AA0[cam->unk_4].unk_18,
                      lbl_1_data_4484);
    fn_1_862D4(cam->unk_6, &pos);
    lbl_8006DC6C(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&pos);
    lbl_8006E1B0(&cam->unk_34, &cam->unk_1C);
    cam->unk_4C = pos;
    fn_1_862A8(cam->unk_6, &up);
    fn_1_11C08_follow(&cam->unk_70, &up.x, 0.05f, lbl_1_data_4484);
    lbl_8006DAEC();
    id = fn_1_20A5C(&cam->unk_1C, &buf);
    target = cam->unk_4C;
    fn_1_15578(&cam->unk_1C, &target, &buf, &hit, 0x40005, &id, 1, 0, 0, 0);
    lbl_8006DB30();
}
#pragma fp_contract reset
/* fzgx:end fn_1_11C08 */

/* fzgx:begin fn_1_11544 */
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
#include "mathutil_lc.h"
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 89 disassembly lines (live_camera/fn_1_11544.c) */
#pragma fp_contract off


extern s32 fn_1_40BB4(void);
extern void fn_1_862D4(s16, void *);
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern const f64 lbl_1_rodata_540;
extern void *fn_1_20A5C(void *, void *);
extern void fn_1_15578(void *, void *, void *, void *, s32, void *, s32, s32, s32, s32);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);

#include "game/vec3.h"

typedef struct LiveCam {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1c[0x30];
    Vec3f unk_4c;
    u8 pad_58[0x18];
    Vec3f unk_70;
} LiveCam;

#include "mathutil_mtxA_set_translate.h"
static inline void fn_1_11544_approach(Vec3f *cur, Vec3f *target, f32 t) {
    cur->x = cur->x + t * (0.05f * (target->x - cur->x));
    cur->y = cur->y + t * (0.05f * (target->y - cur->y));
    cur->z = cur->z + t * (0.05f * (target->z - cur->z));
}

void fn_1_11544(LiveCam *cam) {
    Vec3f sp_3c;
    f32 sp_48[3][4];
    Vec3f sp_30;
    Vec3f sp_24;
    Vec3f sp_18;
    void *sp_14;
    u32 sp_10;

    if (cam->unk_0 == 3 && fn_1_40BB4() == 0) {
        if ((lbl_1_bss_9F8[0].pressed.analog >> 1) & 1) {
            cam->unk_14++;
        }
        if (lbl_1_bss_9F8[0].pressed.analog & 1) {
            cam->unk_14--;
        }
        if (cam->unk_14 > 5) {
            cam->unk_14 = 0;
        }
        if (cam->unk_14 < 0) {
            cam->unk_14 = 5;
        }
    }

    fn_1_862D4(cam->unk_6, &sp_3c);
    fn_1_8636C(cam->unk_6, sp_48);
    fn_1_862A8(cam->unk_6, &sp_30);
    lbl_8006DC6C(sp_48);

    mathutil_mtxA_set_translate((Vec3 *)(void *)&sp_3c);
    lbl_8006E1B0((u8 *)&lbl_1_data_4754 + cam->unk_4 * 16, cam->unk_1c);

    cam->unk_4c = sp_3c;


    fn_1_11544_approach(&cam->unk_70, &sp_30, lbl_1_data_4484);
    lbl_8006DAEC();
    sp_14 = fn_1_20A5C(cam->unk_1c, &sp_10);
    sp_24 = cam->unk_4c;
    fn_1_15578(cam->unk_1c, &sp_24, &sp_10, &sp_18, 0x40005, &sp_14, 1, 0, 0, 0);
    lbl_8006DB30();
}
#pragma fp_contract reset


/* fzgx:end fn_1_11544 */

/* fzgx:begin fn_1_11E98 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "dolphin/hw_regs.h"

#ifndef REL_MAIN_REL_LIVE_CAMERA_H
#define REL_MAIN_REL_LIVE_CAMERA_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H

#endif  // REL_MAIN_REL_GLOBALS_H

// lbl_1_bss_17F8: .bss size 0x8, 2 refs from live_camera.c
extern u32 lbl_1_bss_17F8;

// lbl_1_data_4440: .data size 0x44, 2 refs from live_camera.c (own data block)
extern u8 lbl_1_data_4440[0x44];

#endif  // REL_MAIN_REL_LIVE_CAMERA_H

/* end rel/main_rel/live_camera.h */

typedef struct {
    f32 x, y, z;
} Cam11E98Vec;

typedef struct {
    u8 state;          /* 0x00 */
    u8 pad_1[3];
    s16 unk_4;         /* 0x04 */
    s16 unk_6;         /* 0x06 */
    u8 pad_8[0xA];
    s16 unk_12;        /* 0x12 */
    s16 unk_14;        /* 0x14 */
    u8 pad_16[2];
    u32 unk_18;        /* 0x18 */
    Cam11E98Vec pos;   /* 0x1C */
    u8 pad_28[0x24];
    Cam11E98Vec unk_4C; /* 0x4C */
    u8 pad_58[0x24];
    u8 unk_7C[4];      /* 0x7C */
} Cam11E98;

typedef void (*Cam11E98Handler)(Cam11E98 *, void *);

extern u8 fn_1_86624(void);
extern void fn_1_FCB0(Cam11E98 *);
extern void fn_1_862D4(int, void *);
extern void fn_1_8636C(int, void *);
extern void lbl_8006DD14(void *, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(Cam11E98Vec *, Cam11E98Vec *);
extern u32 lbl_801A63C0;
extern Cam11E98Vec live_camera_up;

static inline f32 fn_1_11E98_dist2(Cam11E98Vec *a, Cam11E98Vec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    x *= x;
    x += y * y;
    x += z * z;
    return x;
}

// Write a translation into the current (locked-cache) matrix.

// Pick the camera point nearest to the current target point and aim the camera from it.
#include "mathutil_mtxA_set_translate.h"
void fn_1_11E98(Cam11E98 *cam) {
    u8 mtx[0x30];
    Cam11E98Vec target;
    Cam11E98Vec point;
    Cam11E98Vec up;
    f32 best;
    f32 dist;
    f32 dx, dy, dz;
    u32 i;

    if ((s8)fn_1_86624() == 1) {
        fn_1_FCB0(cam);
    }
    if (cam->state == 5 || cam->state <= 1 || cam->state == 2) {
        lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
        cam->unk_4 = cam->unk_14 = (s32)((lbl_801A63C0 >> 16) & 0x7FFF) % 2;
    }
    fn_1_862D4(cam->unk_6, &target);
    if (cam->unk_6 == (s32)lbl_1_bss_17F8) {
        lbl_1_bss_17F8 = (s32)(lbl_1_bss_17F8 + 1) % (s8)fn_1_86624();
    }
    fn_1_862D4(lbl_1_bss_17F8, &point);
    best = fn_1_11E98_dist2(&point, &target);
    for (i = 0; i < (s8)fn_1_86624(); i++) {
        if (i != cam->unk_6) {
            fn_1_862D4(i, &point);
            dist = fn_1_11E98_dist2(&point, &target);
            if (!(best < dist)) {
                best = dist;
                lbl_1_bss_17F8 = i;
            }
        }
    }
    if (best > 5000.0f) {
        cam->unk_12 = 0;
        cam->unk_18 = 1;
        ((Cam11E98Handler *)lbl_1_data_4440)[cam->unk_12](cam, lbl_1_data_4440);
        return;
    }
    fn_1_8636C(lbl_1_bss_17F8, mtx);
    lbl_8006DD14(mtx, cam->unk_7C);
    fn_1_862D4(lbl_1_bss_17F8, &point);
    lbl_8006DC6C(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&point);
    up = live_camera_up;
    lbl_8006E1B0(&up, &cam->pos);
    cam->unk_4C = target;
}
/* fzgx:end fn_1_11E98 */

/* fzgx:begin fn_1_E174 noprologue */
#include "types.h"

typedef struct Sig_ADXT_Stop_AdxSjdHandle Sig_ADXT_Stop_AdxSjdHandle;
typedef struct Sig_ADXT_Stop_ADXStream Sig_ADXT_Stop_ADXStream;
typedef struct Sig_ADXT_Stop_AXRNAHandle Sig_ADXT_Stop_AXRNAHandle;
typedef struct Sig_ADXT_Stop_SJInterface Sig_ADXT_Stop_SJInterface;
typedef struct Sig_ADXT_Stop_SJ Sig_ADXT_Stop_SJ;
typedef struct Sig_ADXT_Stop_ADX_AMP Sig_ADXT_Stop_ADX_AMP;
typedef struct Sig_ADXT_Stop_LSCObject Sig_ADXT_Stop_LSCObject;
typedef struct Sig_ADXT_Stop_SJCK {
    unsigned char *data;
    int len;
} Sig_ADXT_Stop_SJCK;
typedef void (*Sig_ADXT_Stop_SJErrorCallback)(void *object, int error);
struct Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(Sig_ADXT_Stop_SJ *sj);
    void (*reset)(Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int max_size, Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};
struct Sig_ADXT_Stop_SJ {
    const Sig_ADXT_Stop_SJInterface *interface;
};
typedef struct Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    Sig_ADXT_Stop_SJ *stream_sj;
    Sig_ADXT_Stop_SJ *input_sj;
    Sig_ADXT_Stop_SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    Sig_ADXT_Stop_SJ *amplifier_input[2];
    Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} Sig_ADXT_Stop_ADXTHandle;

struct fn_1_E174_lbl_1_bss_1148 {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xF];
    f32 unk_24;
    u8 pad_28[0x4];
    s16 unk_2C;
    s16 unk_2E;
    u8 pad_30[0x5D8];
    s16 unk_608;
    u8 pad_60A[0x5A];
    u8 unk_664;
};
struct fn_1_E174_lbl_1_data_43B8 {
    u8 pad_0[0x148];
    s16 unk_148;
    s16 unk_14A;
    s16 unk_14C;
};
struct fn_1_E174_lbl_1_rodata_4E0 {
    f32 unk_0;
    u8 pad_4[0x10];
    f32 unk_14;
    u8 pad_18[0x4];
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
};
struct fn_1_E174_lbl_1_bss_9F8 {
    u8 pad_0[0x12];
    u16 unk_12;
};

extern s16 lbl_1_bss_960;
extern struct fn_1_E174_lbl_1_bss_1148 lbl_1_bss_1148;
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern struct fn_1_E174_lbl_1_data_43B8 lbl_1_data_43B8;
extern struct fn_1_E174_lbl_1_rodata_4E0 lbl_1_rodata_4E0;
extern u32 fn_1_A1588(void *h, u32 track);
extern u32 fn_1_A1964(u32 arg);
extern u32 fn_1_A1CE8(u32 arg0);
extern s32 fn_1_F2F34(void);
extern u32 lbl_1_bss_6EAD0;
extern s32 fn_1_40BB4(void);
extern u8 lbl_1_bss_6F243;
extern void fn_1_A2D84(u32);

/* WARNING: compiler-diff device, not original code: opt_lifetimes off; removal changes 158 disassembly lines (live_camera/fn_1_E174.c) */
#pragma opt_lifetimes off
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 50 disassembly lines (live_camera/fn_1_E174.c) */
#pragma opt_propagation off
void fn_1_E174(f32 arg0) {
    /* WARNING: compiler-diff device, not original code: f32 load carrier; reading the member directly changes 12 disassembly lines */
    f32 fzgx_live;
    struct fn_1_E174_lbl_1_bss_1148 *p_lbl_1_bss_1148;
    struct fn_1_E174_lbl_1_data_43B8 *p_lbl_1_data_43B8;
    struct fn_1_E174_lbl_1_rodata_4E0 *p_lbl_1_rodata_4E0;
    struct fn_1_E174_lbl_1_bss_9F8 *p_lbl_1_bss_9F8;
    s16 v0;
    u32 v1;
    s32 v2;
    f32 v3;
    u32 v5;
    s16 v4;
    u32 v6;
    f32 v7;
    u32 v8;
    f32 v9;
    s32 v10;
    s16 v11;
    u32 v12;
    u32 v13;
    f32 v14;
    f32 v15;
    f32 v16;
    s32 v17;
    u32 t7;
    u32 t8;
    u32 t9;
    u32 t10;
    u32 t11;
    u32 t12;
    u32 t13;
    u32 t14;
    u32 t15;
    u32 t16;
    u32 t19;
    u32 t20;
    u32 t21;
    u32 t22;
    u32 t23;
    u32 t24;
    u32 t25;
    u32 t26;
    p_lbl_1_data_43B8 = (struct fn_1_E174_lbl_1_data_43B8 *)&lbl_1_data_43B8;
    p_lbl_1_bss_1148 = (struct fn_1_E174_lbl_1_bss_1148 *)&lbl_1_bss_1148;
    p_lbl_1_rodata_4E0 = (struct fn_1_E174_lbl_1_rodata_4E0 *)&lbl_1_rodata_4E0;
    if (((10) == lbl_1_bss_960)) {
    fn_1_A1CE8((p_lbl_1_data_43B8->unk_148 & 0xFF));
    } else {
    if (((12) == lbl_1_bss_960) || (s32)fn_1_F2F34() != 0) {
    v0 = p_lbl_1_data_43B8->unk_148;
    v1 = (v0 - 41);
    switch (v1) {
    case 1:
    fn_1_A1CE8(((((1) + v0)) & 0xFF));
    break;
    case 2:
    fn_1_A1CE8(((((1) + v0)) & 0xFF));
    break;
    default:
    fn_1_A1CE8((v0 & 0xFF));
    }
    }
    }
    v3 = arg0;
    if (p_lbl_1_bss_1148->unk_14 != 0 && fn_1_40BB4() == 0 && (s32)fn_1_F2F34() != 0) {
    if (p_lbl_1_bss_1148->unk_664 != 0) {
    p_lbl_1_data_43B8->unk_14A = 41;
    p_lbl_1_bss_1148->unk_664 = 0;
    if (p_lbl_1_data_43B8->unk_148 != 41) {
    p_lbl_1_data_43B8->unk_148 = 41;
    lbl_1_bss_6F243 = 0;
    }
    v2 = p_lbl_1_data_43B8->unk_148;
    if (v2 < 41) {
    v2 = (v2 & 0xFF);
    t7 = fn_1_A1964(v2);
    v2 = t7;
    v2 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t8 = fn_1_A1CE8(v2);
    v2 = t8;
    } else {
    v5 = (v2 - 41);
    switch (v5) {
    case 0:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t9 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t9;
    v2 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t10 = fn_1_A1CE8(v2);
    v2 = t10;
    break;
    case 1:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t11 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 44);
    v2 = t11;
    v2 = p_lbl_1_data_43B8->unk_148;
    v2 = ((v2 + 1) & 0xFF);
    t12 = fn_1_A1CE8(v2);
    v2 = t12;
    break;
    case 2:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t13 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 43);
    v2 = t13;
    v2 = p_lbl_1_data_43B8->unk_148;
    v2 = ((v2 + 1) & 0xFF);
    t14 = fn_1_A1CE8(v2);
    v2 = t14;
    break;
    default:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t15 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t15;
    v2 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t16 = fn_1_A1CE8(v2);
    v2 = t16;
    }
    }
    }
    if (((12) == lbl_1_bss_960)) {
    p_lbl_1_bss_9F8 = (struct fn_1_E174_lbl_1_bss_9F8 *)&lbl_1_bss_9F8;
    if (((p_lbl_1_bss_9F8->unk_12 >> 9) & 0x1) != 0) {
    v3 = p_lbl_1_rodata_4E0->unk_1C;
    v2 = 0xA9010000;
    v6 = (p_lbl_1_bss_1148->unk_2E + 1);
    v7 = p_lbl_1_bss_1148->unk_24;
    p_lbl_1_bss_1148->unk_2E = v6;
    v2 += 1536;
    p_lbl_1_data_43B8->unk_14C = 60;
    p_lbl_1_bss_1148->unk_8 = v3;
    p_lbl_1_bss_1148->unk_C = v7;
    fn_1_A2D84(v2);
    }
    if (((p_lbl_1_bss_9F8->unk_12 >> 8) & 0x1) != 0) {
    v2 = 0xA9010000;
    v3 = p_lbl_1_rodata_4E0->unk_1C;
    v8 = (p_lbl_1_bss_1148->unk_2E - 1);
    v9 = (-p_lbl_1_bss_1148->unk_24);
    (p_lbl_1_data_43B8->unk_14C = (60));
    v2 += 1536;
    p_lbl_1_bss_1148->unk_2E = v8;
    p_lbl_1_bss_1148->unk_8 = v3;
    p_lbl_1_bss_1148->unk_C = v9;
    fn_1_A2D84(v2);
    }
    }
    v2 = p_lbl_1_data_43B8->unk_14C;
    if (v2 != 0) {
    p_lbl_1_data_43B8->unk_14C = (v2 - 1);
    } else {
    v3 = p_lbl_1_bss_1148->unk_8;
    if (v3 != p_lbl_1_rodata_4E0->unk_14) {
    p_lbl_1_bss_1148->unk_8 = (v3 - p_lbl_1_rodata_4E0->unk_20);
    }
    }
    if (p_lbl_1_bss_1148->unk_2E < 0) {
    v2 = p_lbl_1_bss_1148->unk_608;
    p_lbl_1_bss_1148->unk_2E = (v2 - 1);
    }
    v2 = p_lbl_1_bss_1148->unk_608;
    if (p_lbl_1_bss_1148->unk_2E > (v2 - 1)) {
    p_lbl_1_bss_1148->unk_2E = 0;
    }
    v2 = (u32)((u8 *)p_lbl_1_bss_1148 + 1548);
    v10 = (*(s16 *)(v2 + (p_lbl_1_bss_1148->unk_2E << 1)));
    p_lbl_1_data_43B8->unk_14A = v10;
    if (v10 < 0) {
    p_lbl_1_data_43B8->unk_14A = 43;
    }
    if (p_lbl_1_data_43B8->unk_14A >= 44) {
    p_lbl_1_data_43B8->unk_14A = 0;
    }
    if (p_lbl_1_data_43B8->unk_148 != (v11 = p_lbl_1_data_43B8->unk_14A) && ((0) == p_lbl_1_data_43B8->unk_14C)) {
    p_lbl_1_data_43B8->unk_148 = v11;
    lbl_1_bss_6F243 = 0;
    if (v11 < 41) {
    v2 = (v11 & 0xFF);
    t19 = fn_1_A1964(v2);
    v2 = t19;
    } else {
    v12 = (v11 - 41);
    switch (v12) {
    case 0:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t20 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t20;
    break;
    case 1:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t21 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 44);
    v2 = t21;
    break;
    case 2:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t22 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 43);
    v2 = t22;
    break;
    default:
    v2 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t23 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v2, 38);
    v2 = t23;
    }
    }
    }
    v2 = p_lbl_1_data_43B8->unk_148;
    v13 = (v2 - 41);
    switch (v13) {
    case 1:
    v2 = ((v2 + 1) & 0xFF);
    t24 = fn_1_A1CE8(v2);
    v2 = t24;
    break;
    case 2:
    v2 = ((v2 + 1) & 0xFF);
    t25 = fn_1_A1CE8(v2);
    v2 = t25;
    break;
    default:
    v2 = (v2 & 0xFF);
    t26 = fn_1_A1CE8(v2);
    v2 = t26;
    }
    if (((*(u16 *)((u8 *)&lbl_1_bss_9F8 + 16) >> 4) & 0x1) != 0) {
    v2 = p_lbl_1_bss_1148->unk_2C;
    p_lbl_1_bss_1148->unk_2C = (v2 + 1);
    }
    if (p_lbl_1_bss_1148->unk_2C >= 4) {
    p_lbl_1_bss_1148->unk_2C = 0;
    }
    v4 = p_lbl_1_bss_1148->unk_2C;
    v2 = (u32)((u8 *)p_lbl_1_bss_1148 + 24);
    v14 = p_lbl_1_rodata_4E0->unk_14;
    fzgx_live = p_lbl_1_rodata_4E0->unk_0;
    v15 = fzgx_live;
    v16 = p_lbl_1_rodata_4E0->unk_24;
    v17 = 0;
    while ((s16)v17 < 3) {
    if (((s16)v17) == v4) {
    v3 = *(f32 *)(v2);
    v3 = (v3 + v16);
    *(f32 *)((u8 *)v2 + 0) = v3;
    } else {
    v3 = *(f32 *)(v2);
    v3 = (v3 - v16);
    *(f32 *)((u8 *)v2 + 0) = v3;
    }
    v3 = *(f32 *)(v2);
    if (v3 < v14) {
    *(f32 *)((u8 *)v2 + 0) = v14;
    }
    v3 = *(f32 *)(v2);
    if (v3 > v15) {
    *(f32 *)((u8 *)v2 + 0) = v15;
    }
    v2 = (v2 + 4);
    v17++;
    }
    }
}

#pragma opt_propagation reset

#pragma opt_lifetimes reset
/* fzgx:end fn_1_E174 */

/* fzgx:begin fn_1_EBE4 noprologue */
#include "types.h"

typedef struct Sig_ADXT_Stop_AdxSjdHandle Sig_ADXT_Stop_AdxSjdHandle;
typedef struct Sig_ADXT_Stop_ADXStream Sig_ADXT_Stop_ADXStream;
typedef struct Sig_ADXT_Stop_AXRNAHandle Sig_ADXT_Stop_AXRNAHandle;
typedef struct Sig_ADXT_Stop_SJInterface Sig_ADXT_Stop_SJInterface;
typedef struct Sig_ADXT_Stop_SJ Sig_ADXT_Stop_SJ;
typedef struct Sig_ADXT_Stop_ADX_AMP Sig_ADXT_Stop_ADX_AMP;
typedef struct Sig_ADXT_Stop_LSCObject Sig_ADXT_Stop_LSCObject;
typedef struct {
    unsigned char *data;
    int len;
} Sig_ADXT_Stop_SJCK;
typedef void (*Sig_ADXT_Stop_SJErrorCallback)(void *object, int error);
struct Sig_ADXT_Stop_SJInterface {
    void *reserved[3];
    void (*destroy)(Sig_ADXT_Stop_SJ *sj);
    const void *(*get_uuid)(Sig_ADXT_Stop_SJ *sj);
    void (*reset)(Sig_ADXT_Stop_SJ *sj);
    void (*get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int max_size, Sig_ADXT_Stop_SJCK *chunk);
    void (*unget_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    void (*put_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, Sig_ADXT_Stop_SJCK *chunk);
    int (*get_num_data)(Sig_ADXT_Stop_SJ *sj, int channel);
    int (*is_get_chunk)(Sig_ADXT_Stop_SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(Sig_ADXT_Stop_SJ *sj, Sig_ADXT_Stop_SJErrorCallback callback, void *object);
};
struct Sig_ADXT_Stop_SJ {
    const Sig_ADXT_Stop_SJInterface *interface;
};
typedef struct Sig_ADXT_Stop_ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    Sig_ADXT_Stop_AdxSjdHandle *decoder;
    Sig_ADXT_Stop_ADXStream *stream;
    Sig_ADXT_Stop_AXRNAHandle *rna;
    Sig_ADXT_Stop_SJ *stream_sj;
    Sig_ADXT_Stop_SJ *input_sj;
    Sig_ADXT_Stop_SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    Sig_ADXT_Stop_ADX_AMP *amplifier;
    Sig_ADXT_Stop_SJ *amplifier_input[2];
    Sig_ADXT_Stop_SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    Sig_ADXT_Stop_LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} Sig_ADXT_Stop_ADXTHandle;

struct fn_1_EBE4_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};
struct fn_1_EBE4_lbl_1_bss_1148 {
    u8 unk_0;
    u8 pad_1[0xB];
    f32 unk_C;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0x64F];
    u8 unk_664;
    u8 pad_665[0x1];
    u16 unk_666;
    u32 unk_668;
    u8 unk_66C;
    u8 pad_66D[0x3];
    u32 unk_670;
    u32 unk_674;
    u8 unk_678;
};
struct fn_1_EBE4_lbl_1_data_43B8 {
    u8 pad_0[0x148];
    s16 unk_148;
    u16 unk_14A;
    u16 unk_14C;
};

typedef struct {
    u32 w0;
    u32 w1;
} EBE4Pair;

extern f32 lbl_1_rodata_4F4[19];
extern s16 fn_1_7B054(void);
extern s16 lbl_1_bss_960;
extern struct fn_1_EBE4_lbl_1_bss_1148 lbl_1_bss_1148;
extern struct fn_1_EBE4_lbl_1_data_43B8 lbl_1_data_43B8;
extern u32 fn_1_A1588(void *h, u32 track);
extern u32 fn_1_A1CE8(u32 arg0);
extern s32 fn_1_F2F34(void);
extern u32 lbl_1_bss_6EAD0;
extern u8 lbl_1_bss_6F243;
extern void fn_1_10138();
extern void fn_1_8840(void);

u32 fn_1_EBE4(struct fn_1_EBE4_Arg0 *arg0, s32 arg1, u32 arg2, f32 arg3) {
    void * v2;
    struct fn_1_EBE4_lbl_1_bss_1148 *p_lbl_1_bss_1148;
    void * v0;
    struct fn_1_EBE4_lbl_1_data_43B8 *p_lbl_1_data_43B8;
    u32 v3;
    u32 v1;
    u32 v6;
    s16 t0;
    u32 t3;
    u32 t4;
    u32 t5;
    p_lbl_1_data_43B8 = (struct fn_1_EBE4_lbl_1_data_43B8 *)&lbl_1_data_43B8;
    p_lbl_1_bss_1148 = (struct fn_1_EBE4_lbl_1_bss_1148 *)&lbl_1_bss_1148;
    p_lbl_1_bss_1148->unk_666 = 0;
    p_lbl_1_bss_1148->unk_668 = -1;
    v0 = (((u8 *)p_lbl_1_data_43B8 + 208));
    p_lbl_1_data_43B8->unk_14C = 60;
    p_lbl_1_bss_1148->unk_C = lbl_1_rodata_4F4[0];
    p_lbl_1_bss_1148->unk_14 = 0;
    p_lbl_1_bss_1148->unk_0 = 0;
    p_lbl_1_bss_1148->unk_66C = 0;
    arg0->unk_C = (arg0->unk_C & 0xFFF7FFFF);
    v1 = 0;
    v2 = v0;
    v3 = (u32)arg0;
    do {
    t0 = fn_1_7B054();
    v3 = t0;
    v3 = (s16)v3;
    if (*(s32 *)(v2) == (s32)v3) {
    *(u32 *)((u8 *)(u32)arg0 + 12) = (*(u32 *)((u8 *)(u32)arg0 + 12) | 0x80000);
    }
    v1++;
    v2 = (((u8 *)v2 + 4));
    } while (v1 < 26);
    if ((s32)arg2 != 0) {
    *(u8 *)((u8 *)arg0 + 0) = 6;
    *(u16 *)((u8 *)arg0 + 18) = 5;
    *(u16 *)((u8 *)arg0 + 20) = 0;
    *(u32 *)((u8 *)arg0 + 24) = 0;
    *(u16 *)((u8 *)arg0 + 16) = 0;
    fn_1_10138(arg0);
    } else {
    *(u8 *)((u8 *)arg0 + 0) = 5;
    *(u16 *)((u8 *)arg0 + 18) = 2;
    *(u16 *)((u8 *)arg0 + 20) = 9;
    *(u32 *)((u8 *)arg0 + 24) = 0;
    *(u16 *)((u8 *)arg0 + 16) = 0;
    }
    *(u8 *)((u8 *)arg0 + 1) = 0;
    *(u16 *)((u8 *)arg0 + 100) = 210;
    *(u16 *)((u8 *)arg0 + 106) = 0;
    *(u32 *)((u8 *)arg0 + 12) = (*(u32 *)((u8 *)arg0 + 12) & 0xFFDFFFFF);
    *(f32 *)((u8 *)arg0 + 96) = arg3;
    *(u16 *)((u8 *)arg0 + 92) = 0;
    *(EBE4Pair *)((u8 *)arg0 + 0x28) = *(EBE4Pair *)((u8 *)arg0 + 0x1C);
    *(u32 *)((u8 *)arg0 + 48) = *(u32 *)((u8 *)arg0 + 36);
    *(u16 *)((u8 *)arg0 + 8) = arg1;
    *(u16 *)((u8 *)arg0 + 6) = arg1;
    p_lbl_1_bss_1148->unk_670 = 0;
    p_lbl_1_bss_1148->unk_674 = 0;
    fn_1_8840();
    if (lbl_1_bss_960 == 10 && (s32)arg2 == 0) {
    p_lbl_1_bss_1148->unk_664 = 0;
    p_lbl_1_bss_1148->unk_678 = 2;
    *(u8 *)((u8 *)arg0 + 0) = 0;
    p_lbl_1_data_43B8->unk_14A = 42;
    lbl_1_bss_6F243 = 0;
    if ((p_lbl_1_data_43B8->unk_148) != 42) {
    p_lbl_1_data_43B8->unk_148 = 42;
    }
    v6 = *(u32 *)(*(u32 *)&lbl_1_bss_6EAD0);
    t3 = fn_1_A1588((Sig_ADXT_Stop_ADXTHandle *)v6, 1);
    v6 = t3;
    v6 = (p_lbl_1_data_43B8->unk_148 & 0xFF);
    t4 = fn_1_A1CE8(v6);
    v6 = t4;
    } else {
    t5 = fn_1_F2F34();
    v6 = t5;
    if ((s32)v6 != 0 && (s32)arg2 == 0) {
    *(u8 *)((u8 *)arg0 + 0) = 0;
    }
    }
    if (p_lbl_1_bss_1148->unk_664 != 0) {
    p_lbl_1_bss_1148->unk_678 = 2;
    }
    return v6;
}
/* fzgx:end fn_1_EBE4 */

/* fzgx:begin fn_1_EE04 */
typedef struct {
    u8 pad_0[0x13C];
    u32 unk_13C;
    u32 unk_140;
    u32 unk_144;
    s16 unk_148;
    s16 unk_14A;
    s16 unk_14C;
} Obj_1_data_43B8;

typedef struct {
    u8 pad_0[0x6];
    u16 unk_6;
    u8 pad_8[0x8];
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} Fn_1_101D0_State;

extern void fn_1_101D0(Fn_1_101D0_State *self);

typedef struct LiveCameraVec {
    f32 values[3];
} LiveCameraVec;

typedef struct fn_1_FB50_LiveCamera {
    u8 pad_00[0x1c];
    LiveCameraVec position;
    u8 pad_28[0x84];
    s32 mode;
    s32 timer;
    LiveCameraVec saved;
    LiveCameraVec offset;
    LiveCameraVec velocity;
} fn_1_FB50_LiveCamera;

extern void fn_1_FB50(fn_1_FB50_LiveCamera *camera);
extern u8 lbl_1_bss_17C0;
extern s32 camera_get_state(void);
extern void fn_1_549F4(void *, void *, f32, f32, f32, f32);
extern void fn_1_54DCC(u8 *data);
extern s16 fn_1_7B054(void);
extern u32 fn_1_8627C(s32 index);
extern u8 fn_1_A5848(void);
extern void fn_1_A5858(u8 value);
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void fn_8006F4E0(s16 *arg0);
extern void lbl_8006DB74(void *);
extern void lbl_8006DD14(void *, void *);

typedef struct {
    u8 pad[2];
    s16 state;
} Fn1EE04Context;

typedef void (*Fn1EE04Handler)(Fn1EE04Context *, void *);

// Dispatch the active live-camera handler, then advance camera processing.
void fn_1_EE04(Fn1EE04Context *context) {
    ((Fn1EE04Handler *)&lbl_1_data_4440)[context->state](
        context, &lbl_1_data_4440);
    fn_1_6DD0(0);
}
/* fzgx:end fn_1_EE04 */

/* fzgx:begin fn_1_EE44 */
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
/* begin game/main_rel/live_camera_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_LIVE_CAMERA_TYPES_H
#define GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

// Types (and the externs that name them) of live_camera.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).



/* begin game/main_rel/adxt_stop_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_ADXT_STOP_TYPES_H
#define GAME_MAIN_REL_ADXT_STOP_TYPES_H

// The ADXT handle layout recovered from ADXT_Stop's accesses (signature types), shared by game.c and
// live_camera.c, which carried identical copies. Hand-owned (librarian).





#endif  // GAME_MAIN_REL_ADXT_STOP_TYPES_H

/* end game/main_rel/adxt_stop_types.h */


/* Obj_1_data_43B8: from deltawave784/fzgx (CC0) */



typedef struct {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u16 unk_8;
    u8 pad_A[0x2];
    u32 unk_C;
    u16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x48];
    u16 unk_64;
} fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State;




#endif  // GAME_MAIN_REL_LIVE_CAMERA_TYPES_H

/* end game/main_rel/live_camera_types.h */

struct fn_1_EE44_Arg0 {
    u8 unk_0;
    u8 pad_1;
    s16 unk_2, unk_4, unk_6, unk_8;
    u8 pad_A[2];
    u32 unk_C;
    u8 pad_10[2];
    s16 unk_12, unk_14;
    u8 pad_16[6];
    Vec3 unk_1C;
    Vec3 unk_28;
    u8 pad_34[0x18];
    f32 unk_4C[3];
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[2];
    f32 unk_60;
    u16 unk_64;
    u8 pad_66[4];
    u16 unk_6A;
    u8 pad_6C[4];
    f32 unk_70[3];
    u8 pad_7C[0x80];
    u8 unk_FC[0x30];
    u8 unk_12C[0x30];
    u8 unk_15C[4];
};
struct fn_1_EE44_Object {
    u8 pad_0[0x7C];
    u32 unk_7C;
    u8 pad_80[0x80];
    f32 unk_100;
};
typedef void (*Fn1EE44Handler)(struct fn_1_EE44_Arg0 *, void *);

static inline void update_mode(struct fn_1_EE44_Arg0 *arg0, u8 *pool) {
    struct fn_1_EE44_Object *obj;
    if (arg0->unk_6 != 255 && arg0->unk_6 >= 0 &&
        arg0->unk_2 != 5 && arg0->unk_2 != -1) {
        obj = ((void *)fn_1_8627C(arg0->unk_6));
        if (obj != 0) {
            if (obj->unk_7C & 0x01000000) {
                if ((obj->unk_7C & 1) && fn_1_7B054() != 35)
                    return;
                if ((u16)fn_1_584AC() % 2)
                    arg0->unk_12 = 1;
                else
                    arg0->unk_12 = 3;
                arg0->unk_C &= 0xFFDFFFFF;
            }
            if (fn_1_7B054() != 11)
                return;
            if (*(f32 *)(pool + 0x70) < obj->unk_100)
                return;
            if (obj->unk_100 < *(f32 *)(pool + 0x74))
                return;
            {
                if ((u16)fn_1_584AC() % 2)
                    arg0->unk_12 = 1;
                else
                    arg0->unk_12 = 3;
                arg0->unk_C &= 0xFFDFFFFF;
            }
        }
    }
}

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 6 disassembly lines (live_camera/fn_1_EE04.c) */
#pragma opt_propagation off
void fn_1_EE44(struct fn_1_EE44_Arg0 *arg0, f32 arg1) {
    Obj_1_data_43B8 *p_lbl_1_data_43B8;
    u8 *p_lbl_1_rodata_4E0;
    u16 v1;
    u8 v2;
    u16 v3;
    f64 value;
    s16 rotation;
    /* WARNING: compiler-diff device, not original code: hand-built int-to-double conversion against the rodata pool base; not rewritten (pool-mapped constants) */
    union { f64 d; struct { u32 hi, lo; } w; } conversion;
    p_lbl_1_data_43B8 = (Obj_1_data_43B8 *)&lbl_1_data_43B8;
    p_lbl_1_rodata_4E0 = (u8 *)((f32 *)&lbl_1_rodata_4E0);
    arg0->unk_C &= 0x7FFFFFFF;
    arg0->unk_28 = arg0->unk_1C;
    v1 = arg0->unk_64;
    if (v1 != 0)
        arg0->unk_64 = v1 - *(s16 *)((u8 *)p_lbl_1_data_43B8 + 0xCC);
    v2 = arg0->unk_0;
    switch (v2) {
    case 3:
        if (fn_1_40BB4() == 0) {
            if ((lbl_1_bss_9F8[0].pressed.analog >> 2) & 1) {
                arg0->unk_12++;
                arg0->unk_14 = 0;
            }
            if ((lbl_1_bss_9F8[0].pressed.analog >> 3) & 1) {
                arg0->unk_12--;
                arg0->unk_14 = 0;
            }
            if (arg0->unk_12 >= 4)
                arg0->unk_12 = 0;
            if (arg0->unk_12 < 0)
                arg0->unk_12 = 3;
        }
        break;
    case 6:
        fn_1_101D0( (Fn_1_101D0_State *)((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0));
        break;
    case 0:
    case 1:
    case 2:
    case 5:
        if (v2 == 0) {
            v3 = arg0->unk_6A;
            arg0->unk_6A = v3 + 1;
            arg0->unk_C &= 0xFFDFFFFF;
            if (fn_1_A5848()) {
                if (lbl_1_bss_17C0)
                    lbl_1_bss_17C0--;
                else {
                    fn_1_FCB0((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0);
                    fn_1_A5858(0);
                    arg0->unk_6A = 0;
                }
            }
            if (arg0->unk_6A > 240) {
                arg0->unk_6A = 0;
                fn_1_FCB0((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0);
                fn_1_A5858(0);
            }
        } else {
            if (arg0->unk_64 != 0) {
                f64 bias = *(f64 *)(p_lbl_1_rodata_4E0 + 0x68);
                conversion.w.lo = arg0->unk_64;
                conversion.w.hi = 0x43300000;
                {
                    value = conversion.d;
                    if (!(value - bias >
                        *(f64 *)(p_lbl_1_rodata_4E0 + 0x78)))
                        goto mode_done; /* Join the common per-frame update. */
                }
            }
            if (!(arg0->unk_C & 0x00200000))
                fn_1_FCB0((fn_1_EE44_Sig_fn_1_101D0_Fn_1_101D0_State *)arg0);
        }
        break;
    }
mode_done:
    if ((s8)camera_get_state() == 6 && arg0->unk_12 == 2)
        arg0->unk_12 = (arg0->unk_12 + 1) % 3;
    if (arg0->unk_2 != arg0->unk_12) {
        update_mode(arg0, p_lbl_1_rodata_4E0);
        arg0->unk_2 = arg0->unk_12;
        ((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0x88))[arg0->unk_2](arg0, (u8 *)p_lbl_1_data_43B8 + 0x88);
        fn_1_6DD0(0);
    }
    if (arg0->unk_4 != arg0->unk_14) {
        update_mode(arg0, p_lbl_1_rodata_4E0);
        arg0->unk_4 = arg0->unk_14;
        ((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0x88))[arg0->unk_2](arg0, (u8 *)p_lbl_1_data_43B8 + 0x88);
        fn_1_6DD0(0);
    }
    if (arg0->unk_2 == 5 || arg0->unk_2 == -1)
        arg0->unk_6 = -1;
    else
        arg0->unk_6 = arg0->unk_8;
    ((Fn1EE44Handler *)((u8 *)p_lbl_1_data_43B8 + 0xA4))[arg0->unk_2](arg0, (u8 *)p_lbl_1_data_43B8 + 0xA4);
    fn_1_FB50( (fn_1_FB50_LiveCamera *)(void *)(arg0));
    lbl_8006DD14(arg0->unk_12C, arg0->unk_FC);
    if (arg0->unk_2 == 1 || arg0->unk_2 == 2)
        fn_8006F1F0( (Vec3 *)(void *)(&arg0->unk_1C), (Vec3 *)(void *)(arg0->unk_70), (Vec3 *)(void *)(arg0->unk_4C));
    else
        fn_8006F038( (Vec3 *)(void *)(&arg0->unk_1C), (Vec3 *)(void *)(arg0->unk_4C), arg0->unk_5C);
    lbl_8006DB74(arg0->unk_12C);
    fn_8006F4E0(&rotation);
    fn_1_549F4(&arg0->unk_1C, &rotation, arg0->unk_58, arg0->unk_60,
        *(f32 *)(p_lbl_1_rodata_4E0 + 0x14), *(f32 *)(p_lbl_1_rodata_4E0 + 0x14));
    fn_1_54DCC(arg0->unk_15C);
}
#pragma opt_propagation reset
/* fzgx:end fn_1_EE44 */
