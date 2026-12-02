#include "types.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"

/* The free debug camera and its key editor: fly the camera with the sticks, store two keys and
 * play them back (NORMAL, EASE_OUT, EASE_IN_OUT), print them as table rows for the camera data.
 * Built with -inline on,noauto: retail calls camera_save_slot, camera_snapshot, fn_1_C10C,
 * fn_1_C178... from fn_1_C770 instead of inlining them. */

typedef struct {
    f32 x, y, z;
} CamVec;

/* one camera key: position, look-at point, perspective and roll */
typedef struct {
    u32 unk_0;
    CamVec pos;  /* 0x04 */
    CamVec at;   /* 0x10 */
    f32 pers;    /* 0x1C */
    s16 roll;    /* 0x20 */
} CamKey;

/* key playback */
typedef struct {
    s32 counter;
    s32 state;
    s32 total;
    f32 rate;
} CamPlay;

/* ease-in-out playback */
typedef struct {
    f32 t;
    f32 end;
    f32 remaining;
    f32 total;
    f32 speed;
    f32 accel;
} CamEase;

typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x4];
    u16 unk_10;
    u16 unk_12;
} CamPad;

typedef struct {
    s8 stick[4];
    u8 unk_4;
    u8 pad_5[0xB];
} CamStick;

typedef struct { u8 r, g, b, a; } CamColor;

extern CamPad lbl_1_bss_9F8[4];
extern CamPad lbl_1_bss_D58[4];
extern CamStick lbl_1_bss_A48[4];
extern f32 lbl_1_bss_BF0[32];
extern u32 lbl_801A6CE0;
extern u32 lbl_1_bss_38454;

extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D0E8(f32);
extern void lbl_8006D5A4(CamVec *a, CamVec *b, CamVec *out, f32 t);
extern void lbl_8006D7DC(CamVec *);
extern void lbl_8006D9D8(void *);
extern void lbl_8006DB74(void *);
extern void lbl_8006DF44(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006E14C(f32);
extern void lbl_8006E1B0(CamVec *, CamVec *);
extern void fn_8006E250(CamVec *, CamVec *);
extern void fn_8006EDBC(CamVec *, CamVec *, s16 *, s16 *);
extern void fn_8006F3E4(s16 *, s16 *, s16 *);
extern void fn_8006FB20(void *, f32);
extern void fn_80072558(void);
extern u32 fn_80008C20(void *, void *, void *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_z(s16);
extern u32 fn_1_10780C(CamVec *, CamVec *, CamVec *, f32 *);
extern void fn_1_49410(void);
extern void fn_1_49514(CamColor);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495FC(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4A0D8(const char *);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_55210(void *value);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_55FF0(f32 scale);
extern void OSReport(const char *msg, ...);

void fn_1_BD54(void);
void fn_1_C038(f32 start, f32 end, s32 frames);
void camera_save_slot(u8 index);
void fn_1_C10C(u8 index);
void fn_1_C178(const char *name);
void camera_report_position(void);
void fn_1_C268(const char *name);
void fn_1_C304(const char *name);
void camera_snapshot(void);
void fn_1_C3B8(void);
void fn_1_C770(void);
void fn_1_CC5C(void);

u16 lbl_1_data_4068 = 0xF000;  /* the editor's pitch */
u8 lbl_1_data_406A = 9;         /* the editor's screen position */
u8 lbl_1_data_406B = 3;         /* the editor's selected item */

f32 lbl_1_bss_1010 = 0;
u8 lbl_1_bss_1014 = 0;              /* the key editor is open */
u8 lbl_1_bss_1015 = 0;              /* key playback runs */
CamKey camera_state;
f32 lbl_1_bss_103C;
f32 lbl_1_bss_1040;
f32 lbl_1_bss_1044;
u8 camera_flag_0;
u8 camera_flag_1;
CamPlay lbl_1_bss_104C;
f32 lbl_1_bss_105C[3][4];
u8 lbl_1_bss_108C[0x34];
CamEase lbl_1_bss_10C0;
CamKey lbl_1_bss_10D8[2];
CamKey lbl_1_bss_1120;
u32 lbl_1_bss_1144;             /* an editor item without a value points here */

void fn_1_B724(CamVec *pos, CamVec *at, s16 roll, f32 pers) {
    f32 dz, dy, dx;

    camera_state.pos = *pos;
    camera_state.at = *at;
    dx = camera_state.pos.x;
    dy = camera_state.pos.y;
    dz = camera_state.pos.z;
    dx -= camera_state.at.x;
    dy -= camera_state.at.y;
    dz -= camera_state.at.z;
    dx *= dx;
    dx += dy * dy;
    dx += dz * dz;
    camera_state.pers = pers;
    camera_state.roll = roll;
    lbl_1_bss_103C = lbl_8006D0B4(dx);
    lbl_1_bss_1040 = 1.0f;
    lbl_1_bss_1044 = 0.1f;
    camera_flag_0 = 1;
    camera_flag_1 = 1;
    lbl_1_bss_1014 = 0;
    lbl_1_bss_1015 = 0;
    lbl_1_bss_104C.counter = 0;
    lbl_1_bss_104C.state = 0;
    lbl_1_bss_104C.total = 200;
    lbl_1_bss_104C.rate = 0.01f;
}

void fn_1_B81C(CamVec *pos, CamVec *at, s16 roll) {
    camera_state.pos = *pos;
    camera_state.at = *at;
    camera_state.roll = roll;
}

/* WARNING: compiler-diff device, not original code. Retail .rodata holds 55.0f right after
 * fn_1_B724's literals and ahead of fn_1_B870's zero aggregates, which MWCC creates when it parses
 * fn_1_B870: only a function compiled between the two creates it there. Retail has no such
 * function (the dead-stripping link removed it; strip_allow.txt), F-Zero AX neither. */
static void camera_c_stripped_pers(void) {
    camera_state.pers = 55.0f;
}

void camera_save_parameters(f32 first_parameter, f32 second_parameter) {
    lbl_1_bss_1040 = first_parameter;
    lbl_1_bss_1044 = second_parameter;
}

#pragma opt_lifetimes off
/* WARNING: compiler-diff device, not original code. Through the cast MWCC reads the pad as an
 * indirect access: it re-reads the held buttons after the stores to the stick offsets and keeps
 * the pad's address in a register, as retail fn_1_B870 does. A plain `lbl_1_bss_9F8[0].unk_2`
 * (or a const pointer, a qualified array, an incomplete array) keeps one read and differs. */
#define PAD0 ((CamPad *)lbl_1_bss_9F8)
void fn_1_B870(void) {
    f32 speed;
    f32 clamped;
    f32 scale;
    s32 rot;
    s32 zoom;
    u32 buttons;
    s16 rotX;
    s16 rotY;

    if ((lbl_1_bss_D58[0].unk_8 >> 10) & 1) {
        camera_flag_0 ^= 1;
    }
    if (lbl_1_bss_1014 != 0) {
        fn_1_C770();
        return;
    }
    fn_8006EDBC(&camera_state.pos, &camera_state.at, &rotX, &rotY);
    speed = lbl_1_bss_103C;
    speed = 0.040000000000000008 * speed;
    speed = speed * (1.0 + 4.0 * lbl_1_bss_A48[0].unk_4 / 140.0);
    clamped = (speed > 50.0) ? 50.0 : speed;
    {
        CamVec offsetA = {0.0f, 0.0f, 0.0f};
        CamVec offsetB = {0.0f, 0.0f, 0.0f};
        CamVec tmp;

        if (camera_flag_1 != 0 && !((PAD0->unk_0 >> 6) & 1)) {
            offsetA.x = speed * lbl_1_bss_A48[0].stick[0] / 60.0;
            if ((PAD0->unk_2 >> 9) & 1) {
                offsetA.y = clamped * lbl_1_bss_A48[0].stick[1] / 60.0;
            } else {
                offsetA.z = -clamped * lbl_1_bss_A48[0].stick[1] / 60.0;
            }
            offsetB.x = speed * lbl_1_bss_A48[0].stick[2] / 60.0;
            if ((PAD0->unk_2 >> 9) & 1) {
                offsetB.y = clamped * lbl_1_bss_A48[0].stick[3] / 60.0;
            } else {
                offsetB.z = -clamped * lbl_1_bss_A48[0].stick[3] / 60.0;
            }
        }
        lbl_8006D7DC(&camera_state.pos);
        mathutil_mtxA_rotate_y(rotY);
        mathutil_mtxA_rotate_x(rotX);
        mathutil_mtxA_rotate_z(camera_state.roll);
        lbl_8006E1B0(&offsetA, &camera_state.pos);
        fn_8006E250(&camera_state.at, &tmp);
        tmp.x += offsetB.x;
        tmp.y += offsetB.y;
        tmp.z += offsetB.z;
        lbl_8006E1B0(&tmp, &camera_state.at);
        tmp.x = camera_state.at.x - camera_state.pos.x;
        tmp.y = camera_state.at.y - camera_state.pos.y;
        tmp.z = camera_state.at.z - camera_state.pos.z;
        if (__fmadds(tmp.z, tmp.z, __fmadds(tmp.y, tmp.y, tmp.x * tmp.x)) < 0.09) {
            scale = 0.3 * lbl_8006D0E8(__fmadds(tmp.z, tmp.z, __fmadds(tmp.y, tmp.y, tmp.x * tmp.x)));
            camera_state.at.x = camera_state.pos.x + (f32)(tmp.x * scale);
            camera_state.at.y = camera_state.pos.y + (f32)(tmp.y * scale);
            camera_state.at.z = camera_state.pos.z + (f32)(tmp.z * scale);
        }
    }
    {
        CamVec *pos = &camera_state.pos;
        CamVec *at = &camera_state.at;
        f32 dx = pos->x;
        f32 dz = pos->z;
        f32 dy = pos->y;
        dx -= at->x;
        dy -= at->y;
        dz -= at->z;
        dx = dx * dx;
        dx = dy * dy + dx;
        dx = dz * dz + dx;
        lbl_1_bss_103C = lbl_8006D0B4(dx);
    }
    if (((PAD0->unk_2 >> 9) & 1) && camera_flag_1 != 0) {
        buttons = PAD0->unk_0;
        if (buttons & 1) {
            rot = 0x800;
        } else {
            rot = ((buttons >> 1) & 1) ? -0x800 : 0;
        }
        {
            CamKey *cam = &camera_state;
            cam->roll += rot;
        }
        buttons = PAD0->unk_0;
        if ((buttons >> 2) & 1) {
            zoom = 1;
        } else {
            zoom = ((buttons >> 3) & 1) ? -1 : 0;
        }
        camera_state.pers += zoom;
        camera_state.pers = (camera_state.pers < 0.1) ? 0.1
                          : (camera_state.pers > 90000.0) ? 90000.0 : camera_state.pers;
        if ((PAD0->unk_8 >> 9) & 1) {
            camera_state.roll = 0;
            camera_state.pers = 55.0f;
        }
    }
}
#pragma opt_lifetimes reset

#define MTXA ((f32(*)[4])LC_BASE)

static inline void track_follow(CamVec *t, CamVec *a) {
    f32 (*src)[4];
    f32 (*dst)[4];
    f32 x;
    f32 z;
    f32 y;

    dst = src = MTXA;
    psvec_set(t, src[2][3], src[1][3], src[0][3]);
    x = camera_state.pos.x += 0.1 * (t->x - camera_state.pos.x);
    y = camera_state.pos.y += 0.1 * (t->y - camera_state.pos.y);
    z = camera_state.pos.z += 0.1 * (t->z - camera_state.pos.z);
    camera_state.at.x += 0.1 * (a->x - camera_state.at.x);
    camera_state.at.y += 0.1 * (a->y - camera_state.at.y);
    camera_state.at.z += 0.1 * (a->z - camera_state.at.z);
    dst[0][3] = x;
    dst[1][3] = y;
    dst[2][3] = z;
}

#pragma fp_contract off
void fn_1_BD54(void) {
    s16 rotY;
    s16 rotX;
    CamVec t;
    CamVec a;
    CamVec b;
    CamVec c;
    f32 value;
    u32 flags;

    lbl_1_data_4068 += lbl_1_bss_A48[0].stick[3] * 2;
    lbl_1_bss_1010 += 0.02 * lbl_1_bss_A48[0].stick[2];
    flags = fn_1_10780C(&a, &b, &c, &value);
    fn_80008C20(&a, &b, &c);
    if ((flags & 0x1400000) && !(flags & 1)) {
        lbl_8006E0B4(lbl_1_bss_1010, value, 60.0f);
    } else {
        lbl_8006E0B4(lbl_1_bss_1010, 15.0f, 60.0f);
    }
    mathutil_mtxA_rotate_x(lbl_1_data_4068);
    track_follow(&t, &a);
    fn_8006FB20(lbl_1_bss_105C, 0.9f);
    lbl_8006DB74(lbl_1_bss_105C);
    fn_8006F3E4(&rotX, &rotY, &camera_state.roll);
    lbl_8006DF44();
    lbl_8006DB74(lbl_1_bss_108C);
}
#pragma fp_contract reset

void fn_1_BFA0(void) {
    if (lbl_1_bss_1014 != 0) {
        fn_1_CC5C();
    }
    if (camera_flag_0 != 0) {
        lbl_8006D9D8(&camera_state.at);
        lbl_8006E14C(lbl_1_bss_1044);
        fn_1_55FC4(lbl_1_bss_1044);
        fn_80072558();
        fn_1_55FF0(lbl_1_bss_1040);
        if (lbl_801A6CE0 & 1) {
            fn_1_55210((void *)(*(u32 *)(*(u32 *)(lbl_1_bss_38454 + 8) + 0x20)));
        }
    }
}

void fn_1_C038(f32 start, f32 end, s32 frames) {
    f32 difference;
    f32 ratio;
    f32 converted;

    difference = end - start;
    ratio = difference / (((u32)(frames * frames)) >> 2);
    lbl_1_bss_10C0.t = start;
    lbl_1_bss_10C0.end = end;
    lbl_1_bss_10C0.speed = 0.0f;
    lbl_1_bss_10C0.accel = ratio;
    converted = (u32)frames;
    lbl_1_bss_10C0.total = converted;
    lbl_1_bss_10C0.remaining = converted;
}

/* WARNING: compiler-diff device, not original code. Retail .rodata holds 0.5f between fn_1_C038's
 * 0.0f and fn_1_C268's 55.0, while its first users (fn_1_C3B8, fn_1_CC5C) come later. Stripped
 * like camera_c_stripped_pers. */
static f32 camera_c_stripped_half(f32 value) {
    return value * 0.5f;
}

typedef struct {
    u32 w[9];
} CamKeyWords;

void camera_save_slot(u8 index) {
    CamKeyWords *dst = (CamKeyWords *)&lbl_1_bss_10D8[index];
    CamKeyWords *src = (CamKeyWords *)&camera_state;
    dst->w[0] = src->w[0];
    dst->w[1] = src->w[1];
    dst->w[2] = src->w[2];
    dst->w[3] = src->w[3];
    dst->w[4] = src->w[4];
    dst->w[5] = src->w[5];
    dst->w[6] = src->w[6];
    dst->w[7] = src->w[7];
    dst->w[8] = src->w[8];
}

void fn_1_C10C(u8 index) {
    lbl_1_bss_1015 = 0;
    camera_state = lbl_1_bss_10D8[index];
}

void fn_1_C178(const char *name) {
    OSReport("\t{ %3d, %1.3f, {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,},\n",
             lbl_1_bss_104C.total, lbl_1_bss_104C.rate,
             lbl_1_bss_10D8[0].pos.x, lbl_1_bss_10D8[0].pos.y, lbl_1_bss_10D8[0].pos.z,
             lbl_1_bss_10D8[0].at.x, lbl_1_bss_10D8[0].at.y, lbl_1_bss_10D8[0].at.z,
             lbl_1_bss_10D8[0].pers, lbl_1_bss_10D8[0].roll);
    OSReport("\t              {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,}, %s},\n",
             lbl_1_bss_10D8[1].pos.x, lbl_1_bss_10D8[1].pos.y, lbl_1_bss_10D8[1].pos.z,
             lbl_1_bss_10D8[1].at.x, lbl_1_bss_10D8[1].at.y, lbl_1_bss_10D8[1].at.z,
             lbl_1_bss_10D8[1].pers, lbl_1_bss_10D8[1].roll, name);
}

void camera_report_position(void) {
    OSReport("\t{  %8.3f, %8.3f, %8.3f },\n", lbl_1_bss_10D8[0].at.x, lbl_1_bss_10D8[0].at.y,
             lbl_1_bss_10D8[0].at.z);
}

void fn_1_C268(const char *name) {
    if (55.0 == lbl_1_bss_10D8[0].pers) {
        OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  PERS_DEGREE, %s},\n",
                 lbl_1_bss_10D8[0].pos.x, lbl_1_bss_10D8[0].pos.y, lbl_1_bss_10D8[0].pos.z,
                 lbl_1_bss_10D8[1].pos.x, lbl_1_bss_10D8[1].pos.y, lbl_1_bss_10D8[1].pos.z,
                 lbl_1_bss_10D8[0].roll, name, lbl_1_bss_10D8[0].pers);
    } else {
        OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  %11.3f, %s},\n",
                 lbl_1_bss_10D8[0].pos.x, lbl_1_bss_10D8[0].pos.y, lbl_1_bss_10D8[0].pos.z,
                 lbl_1_bss_10D8[1].pos.x, lbl_1_bss_10D8[1].pos.y, lbl_1_bss_10D8[1].pos.z,
                 lbl_1_bss_10D8[0].roll, name, lbl_1_bss_10D8[0].pers);
    }
}

void fn_1_C304(const char *name) {
    OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  %11.3f, %s},\n",
             lbl_1_bss_10D8[0].pos.x, lbl_1_bss_10D8[0].pos.y, lbl_1_bss_10D8[0].pos.z,
             lbl_1_bss_10D8[0].at.x, lbl_1_bss_10D8[0].at.y, lbl_1_bss_10D8[0].at.z,
             lbl_1_bss_10D8[0].roll, name, lbl_1_bss_10D8[0].pers);
}

void camera_snapshot(void) {
    camera_state = lbl_1_bss_10D8[0];
    lbl_1_bss_104C.counter = 0;
}

void fn_1_C3B8(void) {
    CamKey from = lbl_1_bss_10D8[0];
    CamKey to = lbl_1_bss_10D8[1];
    f32 t;

    switch (lbl_1_bss_104C.state) {
    case 0:
        t = (f32)lbl_1_bss_104C.counter / lbl_1_bss_104C.total;
        lbl_8006D5A4(&from.pos, &to.pos, &camera_state.pos, t);
        lbl_8006D5A4(&from.at, &to.at, &camera_state.at, t);
        camera_state.pers = from.pers + (f32)(t * (to.pers - from.pers));
        camera_state.roll = from.roll + (s16)(t * (to.roll - from.roll));
        if (lbl_1_bss_104C.counter >= lbl_1_bss_104C.total) {
            lbl_1_bss_1015 = 0;
        }
        break;
    case 3:
        lbl_1_bss_10C0.remaining -= 1.0f;
        if (lbl_1_bss_10C0.remaining < lbl_1_bss_10C0.total / 2.0f) {
            lbl_1_bss_10C0.speed -= lbl_1_bss_10C0.accel;
        } else {
            lbl_1_bss_10C0.speed += lbl_1_bss_10C0.accel;
        }
        t = lbl_1_bss_10C0.t + lbl_1_bss_10C0.speed;
        lbl_1_bss_10C0.t = t;
        lbl_8006D5A4(&from.pos, &to.pos, &camera_state.pos, t);
        lbl_8006D5A4(&from.at, &to.at, &camera_state.at, t);
        camera_state.pers = from.pers + (f32)(t * (to.pers - from.pers));
        camera_state.roll = from.roll + (s16)(t * (to.roll - from.roll));
        if (lbl_1_bss_104C.counter >= lbl_1_bss_104C.total) {
            lbl_1_bss_1015 = 0;
        }
        break;
    case 2:
        lbl_8006D5A4(&camera_state.pos, &to.pos, &camera_state.pos, lbl_1_bss_104C.rate);
        lbl_8006D5A4(&camera_state.at, &to.at, &camera_state.at, lbl_1_bss_104C.rate);
        camera_state.pers += (f32)(lbl_1_bss_104C.rate * (to.pers - camera_state.pers));
        camera_state.roll += (s32)(lbl_1_bss_104C.rate * (to.roll - camera_state.roll));
        break;
    }
    lbl_1_bss_104C.counter++;
}

/* a value stepped past one end of [lo, hi] restarts from the other */
#define WRAP(v, lo, hi) ((v) > (hi) ? (lo) : ((v) < (lo) ? (hi) : (v)))

static inline s32 menu_prev(s32 item) {
    if (item - 1 > 38) return 0;
    return --item < 0 ? 38 : item;
}

static inline s32 menu_next(s32 item) {
    if (item + 1 > 38) return 0;
    return ++item < 0 ? 38 : item;
}

/* The camera editor's input: up/down picks an item, left/right edits or runs it. */
void fn_1_C770(void) {
    CamPad *pad = &lbl_1_bss_D58[0];
    s32 item;
    s32 dir;
    s32 step;
    s32 n;
    s32 v;
    f64 d;

    dir = 0;
    step = 1;
    if ((pad->unk_10 >> 8) & 1) {
        dir = 1;
    } else if ((pad->unk_10 >> 9) & 1) {
        dir = -1;
    }
    if (lbl_1_bss_BF0[5]) {
        step = 10.0f * lbl_1_bss_BF0[5];
    }
    item = lbl_1_data_406B;
    if (item == 1) {
        n = lbl_1_data_406A;
        n += dir * step;
        if (n > 15) {
            v = 0;
        } else {
            v = n < 0 ? 15 : n;
        }
        lbl_1_data_406A = v;
    }
    if (item == 2 && dir != 0) {
        lbl_1_bss_1014 = 0;
    }
    if (item == 3 && dir != 0) {
        camera_save_slot(0);
    }
    if ((s32)lbl_1_data_406B == 4 && dir != 0) {
        camera_save_slot(1);
    }
    if ((s32)lbl_1_data_406B == 5) {
        d = 0.0001 * dir * step;
        lbl_1_bss_104C.rate = WRAP(lbl_1_bss_104C.rate + d, 0.0, 0.5);
    }
    if ((s32)lbl_1_data_406B == 6) {
        v = lbl_1_bss_104C.total + dir * step;
        lbl_1_bss_104C.total = WRAP(v, 0, 1000);
    }
    if ((s32)lbl_1_data_406B == 7 && dir != 0) {
        lbl_1_bss_1015 = 1;
        lbl_1_bss_1120 = camera_state;
        lbl_1_bss_104C.state = 0;  /* NORMAL */
        camera_snapshot();
    }
    if ((s32)lbl_1_data_406B == 8 && dir != 0) {
        lbl_1_bss_1015 = 1;
        lbl_1_bss_1120 = camera_state;
        lbl_1_bss_104C.state = 3;  /* EASE_IN_OUT */
        fn_1_C038(0.0f, 1.0f, lbl_1_bss_104C.total);
        camera_snapshot();
    }
    if ((s32)lbl_1_data_406B == 9 && dir != 0) {
        lbl_1_bss_1015 = 1;
        lbl_1_bss_1120 = camera_state;
        lbl_1_bss_104C.state = 2;  /* EASE_OUT */
        camera_snapshot();
    }
    if ((s32)lbl_1_data_406B == 10 && dir != 0) {
        fn_1_C10C(0);
    }
    if ((s32)lbl_1_data_406B == 11 && dir != 0) {
        fn_1_C10C(1);
    }
    if ((s32)lbl_1_data_406B == 12 && dir != 0) {
        lbl_1_bss_1014 = 0;
    }
    if ((s32)lbl_1_data_406B == 13 && dir != 0) {
        fn_1_C178("NORMAL");
    }
    if ((s32)lbl_1_data_406B == 14 && dir != 0) {
        fn_1_C178("EASE_OUT");
    }
    if ((s32)lbl_1_data_406B == 15 && dir != 0) {
        fn_1_C178("EASE_IN_OUT");
    }
    if ((s32)lbl_1_data_406B == 16 && dir != 0) {
        camera_report_position();
    }
    if ((s32)lbl_1_data_406B == 17 && dir != 0) {
        fn_1_C268("STATIC_MOVE_PERS");
    }
    if ((s32)lbl_1_data_406B == 18 && dir != 0) {
        fn_1_C304("STATIC_FIX");
    }
    if ((pad->unk_10 >> 3) & 1) {
        lbl_1_data_406B = menu_prev(lbl_1_data_406B);
    } else if ((pad->unk_10 >> 2) & 1) {
        lbl_1_data_406B = menu_next(lbl_1_data_406B);
    }
    if (lbl_1_bss_1015 != 0) {
        fn_1_C3B8();
    }
    if (((lbl_1_bss_D58[0].unk_0 >> 10) & 1) && ((lbl_1_bss_D58[0].unk_8 >> 11) & 1)) {
        lbl_1_bss_1015 = 0;
        lbl_1_bss_1014 = 0;
    }
}


/* one past the camera keys: an item without a value */
#define END_ADDR ((void *)&lbl_1_bss_1144)

/* the field address is advanced through a byte pointer so the offset stays on the
 * address variable (retail: addi r3, r3, 0xc; lfs f1, 0x0(r3)) */
#define ADVANCE(off) p = (void *)((u8 *)p + (off))
#define FIELD(type) (*(type *)p)

#define SELECT_COLOR(n) \
    if ((s32)lbl_1_data_406B == (n)) fn_1_49514(colors[0]); else fn_1_49514(colors[2])

#define PRINT_VALUE(fmt, val) \
    if (p != END_ADDR) fn_1_4AE0C(fmt, val); else fn_1_4A0D8(fmt)

#define PRINT_VALUE2(fmt, val) \
    if (p != END_ADDR) { \
        if (p == END_ADDR) fn_1_4AE0C(fmt, val); else fn_1_4AE0C(fmt, val); \
    } else fn_1_4A0D8(fmt)

void fn_1_CC5C(void) {
    CamColor colors[3] = { { 0x00, 0xFF, 0x00, 0xFF }, { 0x80, 0x80, 0x80, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF } };
    u8 idx;
    u16 x;
    u16 y;
    void *p;

    idx = lbl_1_data_406A;
    x = (idx % 4) * 150;
    y = ((idx >> 2) & 0x3F) * 60;
    if (((lbl_1_bss_D58[0].unk_2 >> 8) & 1) == 0) {
        fn_1_49410();
        fn_1_4954C(2.0f);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_495FC();
        fn_1_496FC(x, y);

        SELECT_COLOR(0);
        fn_1_4A0D8("CAM\x83G\x83" "f\x83" "B\x83^\n");  /* Shift-JIS: "CAM editor" */
        SELECT_COLOR(1);
        p = &lbl_1_data_406A;
        PRINT_VALUE("\x82\xA2\x82\xC7\x82\xA4 ", lbl_1_data_406A);  /* Shift-JIS: "move" */
        SELECT_COLOR(2);
        fn_1_4A0D8("\x82\xC6\x82\xB6\x82\xE9\n");  /* Shift-JIS: "close" */
        SELECT_COLOR(3);
        fn_1_4A0D8("\x83Z\x83" "b\x83g \x83J\x83\x81\x83\x89" "A\n");  /* Shift-JIS: "set camera A" */
        SELECT_COLOR(4);
        fn_1_4A0D8("\x83Z\x83" "b\x83g \x83J\x83\x81\x83\x89" "B\n");  /* Shift-JIS: "set camera B" */
        SELECT_COLOR(5);
        p = &lbl_1_bss_104C;
        ADVANCE(12);
        PRINT_VALUE2("\x91\xAC\x93x %1.3f\n", FIELD(f32));  /* Shift-JIS: "speed %1.3f" */
        SELECT_COLOR(6);
        p = &lbl_1_bss_104C;
        ADVANCE(8);
        PRINT_VALUE2("\x83R\x83} %3d\n", FIELD(u32));  /* Shift-JIS: "frames %3d" */
        SELECT_COLOR(7);
        fn_1_4A0D8("NORMAL      : PLAY\n");
        SELECT_COLOR(8);
        fn_1_4A0D8("EASE_IN_OUT : PLAY\n");
        SELECT_COLOR(9);
        fn_1_4A0D8("EASE_OUT    : PLAY\n");
        SELECT_COLOR(10);
        fn_1_4A0D8("\x83J\x83\x81\x83\x89" "A\x82\xC9\x88\xDA\x93\xAE\n");  /* Shift-JIS: "go to camera A" */
        SELECT_COLOR(11);
        fn_1_4A0D8("\x83J\x83\x81\x83\x89" "B\x82\xC9\x88\xDA\x93\xAE\n");  /* Shift-JIS: "go to camera B" */
        SELECT_COLOR(12);
        fn_1_4A0D8("\x82\xC6\x82\xB6\x82\xE9\n\n");  /* Shift-JIS: "close" */
        SELECT_COLOR(13);
        fn_1_4A0D8(" NORMAL");
        SELECT_COLOR(14);
        fn_1_4A0D8(" OUT");
        SELECT_COLOR(15);
        fn_1_4A0D8(" IN_OUT\n");
        SELECT_COLOR(16);
        fn_1_4A0D8(" CAM_B");
        SELECT_COLOR(17);
        fn_1_4A0D8(" STATIC");
        SELECT_COLOR(18);
        fn_1_4A0D8(" STATIC_FIX\n");
        SELECT_COLOR(19);
        fn_1_4A0D8("\n");
        SELECT_COLOR(20);
        p = &lbl_1_bss_104C;
        PRINT_VALUE("TIMER:%d\n", lbl_1_bss_104C.counter);
        SELECT_COLOR(21);
        p = &camera_state;
        ADVANCE(28);
        PRINT_VALUE(" pers:%5.3f", FIELD(f32));
        SELECT_COLOR(22);
        p = &camera_state;
        ADVANCE(32);
        PRINT_VALUE(" zang:%04hx\n", FIELD(s16));
        SELECT_COLOR(23);
        p = lbl_1_bss_10D8;
        ADVANCE(4);
        PRINT_VALUE("\x83J\x83\x81\x83\x89" "A x:%5.3f", FIELD(f32));  /* Shift-JIS: "camera A x:%5.3f" */
        SELECT_COLOR(24);
        p = lbl_1_bss_10D8;
        ADVANCE(8);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(25);
        p = lbl_1_bss_10D8;
        ADVANCE(12);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(26);
        p = lbl_1_bss_10D8;
        ADVANCE(16);
        PRINT_VALUE("\x81@\x81@\x81@  x:%5.3f", FIELD(f32));  /* Shift-JIS: three ideographic spaces, "x:%5.3f" */
        SELECT_COLOR(27);
        p = lbl_1_bss_10D8;
        ADVANCE(20);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(28);
        p = lbl_1_bss_10D8;
        ADVANCE(24);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(29);
        p = lbl_1_bss_10D8;
        ADVANCE(28);
        PRINT_VALUE("  pers:%5.3f\n", FIELD(f32));
        SELECT_COLOR(30);
        p = lbl_1_bss_10D8;
        ADVANCE(32);
        PRINT_VALUE("  zang:%04hx\n", FIELD(s16));
        SELECT_COLOR(31);
        p = lbl_1_bss_10D8;
        ADVANCE(40);
        PRINT_VALUE("\x83J\x83\x81\x83\x89" "B x:%5.3f", FIELD(f32));  /* Shift-JIS: "camera B x:%5.3f" */
        SELECT_COLOR(32);
        p = lbl_1_bss_10D8;
        ADVANCE(44);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(33);
        p = lbl_1_bss_10D8;
        ADVANCE(48);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(34);
        p = lbl_1_bss_10D8;
        ADVANCE(52);
        PRINT_VALUE("\x81@\x81@\x81@  x:%5.3f", FIELD(f32));  /* Shift-JIS: three ideographic spaces, "x:%5.3f" */
        SELECT_COLOR(35);
        p = lbl_1_bss_10D8;
        ADVANCE(56);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(36);
        p = lbl_1_bss_10D8;
        ADVANCE(60);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(37);
        p = lbl_1_bss_10D8;
        ADVANCE(64);
        PRINT_VALUE("  pers:%5.3f\n", FIELD(f32));
        SELECT_COLOR(38);
        p = lbl_1_bss_10D8;
        ADVANCE(68);
        PRINT_VALUE("  zang:%04hx\n", FIELD(s16));
    }
}

CamKey *camera_get_state_object(void) {
    return &camera_state;
}

f32 *camera_get_state_field_0x4(void) {
    return &camera_state.pos.x;
}

f32 *camera_get_state_field_0x8(void) {
    return &camera_state.pos.y;
}

f32 *camera_get_state_field_0xc(void) {
    return &camera_state.pos.z;
}

f32 *camera_get_state_field_0x10(void) {
    return &camera_state.at.x;
}

f32 *camera_get_state_field_0x14(void) {
    return &camera_state.at.y;
}

f32 *camera_get_state_field_0x18(void) {
    return &camera_state.at.z;
}

f32 *camera_get_state_storage(void) {
    return &lbl_1_bss_103C;
}

u8 *camera_get_extended_state_storage(void) {
    return lbl_1_bss_108C;
}

u8 camera_get_state_flag(void) {
    return lbl_1_bss_1014;
}

void camera_enable_flags(void) {
    camera_flag_1 = 1;
    camera_flag_0 = 1;
}

void camera_disable_flags(void) {
    camera_flag_1 = 0;
    camera_flag_0 = 0;
}

BOOL camera_are_flags_enabled(void) {
    return camera_flag_1;
}
