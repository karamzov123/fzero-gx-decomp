#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad_0[0x50];
    Vec front;
    Vec up;
    f32 unk_68;
    u8 pad_6C[0x18];
    f32 scale;
    u8 pad_88[0x70];
    f32 distance;
    u8 pad_FC[8];
    u16 angle;
    u8 pad_106[2];
    f32 lateralPosition;
} Progress;

typedef struct {
    u32 flags;
} Pad;

typedef struct {
    u32 flags;
    f32 steer;
    f32 unk_8;
    f32 throttle;
    f32 unk_10;
    f32 lateralInput;
    f32 target;
    f32 lateral;
    f32 prev_lateral;
    f32 unk_24;
    u8 pad_28[0xA];
    u8 mode;
} CpuBlock;

typedef struct {
    u32 flags;
    s16 id;
    s16 unk_6;
    u8 pad_8[0x74];
    Vec pos;
    u8 pad_88[0x54];
    f32 unk_DC;
    u8 pad_E0[0x9C];
    f32 unk_17C;
    u8 pad_180[4];
    f32 speed;
    u8 pad_188[0x2FC];
    CpuBlock *ai;
} Machine;
extern s8 lbl_1_bss_9C[8];
extern u32 lbl_801A63C0;
extern Progress *fn_1_8627C(s32 index);
extern void *fn_1_86254(int index);
extern void fn_1_130B8C(CpuBlock *ai, Progress *progress);
extern void fn_1_C4ABC(Machine *car);
extern void * fn_1_E54A8(s16 type, s16 index);
extern u8 *fn_1_E5750(u8 *self);
extern u8 *fn_1_E5748(u8 *self);
extern f32 *fn_1_E5768(void *);
extern f32 fn_1_E57E4(void *base);
extern s16 fn_1_E5430(s16 index);
extern u32 fn_1_864E8(int index);
extern f32 fn_1_8652C(int index);
extern f32 lbl_8006D534(Vec *, Vec *);
extern f32 lbl_8006D0B4(f32);

/* fzgx:begin fn_1_12F4A8 */
typedef struct {
    f32 lateral;
    f32 distance;
} LaneEntry;

LaneEntry lbl_1_data_40BD8[30] = {
    { 0.0f, 800.0f },
    { 0.0f, 510.0f },
    { 0.0f, 520.0f },
    { -5.0f, 525.0f },
    { 5.0f, 525.0f },
    { -10.0f, 530.0f },
    { 10.0f, 530.0f },
    { -15.0f, 535.0f },
    { 15.0f, 535.0f },
    { -8.0f, 580.0f },
    { 8.0f, 580.0f },
    { -12.0f, 580.0f },
    { 12.0f, 580.0f },
    { -5.0f, 620.0f },
    { 5.0f, 620.0f },
    { -12.0f, 630.0f },
    { 12.0f, 630.0f },
    { -5.0f, 630.0f },
    { 5.0f, 630.0f },
    { -12.0f, 635.0f },
    { 12.0f, 635.0f },
    { 0.0f, 635.0f },
    { 0.0f, 645.0f },
    { -10.0f, 690.0f },
    { 10.0f, 690.0f },
    { -5.0f, 690.0f },
    { 5.0f, 690.0f },
    { -5.0f, 730.0f },
    { 0.0f, 730.0f },
    { 5.0f, 730.0f },
};

static inline void vec_cross(Vec *a, Vec *b, Vec *out) {
    f32 ax, ay, az, bx, by, bz;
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
    x -= az * by;
    y -= ax * bz;
    z -= ay * bx;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 vec_dist2(Vec *a, Vec *b) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    f32 bx;
    f32 by;
    f32 bz;
    dx = a->x;
    dy = a->y;
    dz = a->z;
    bx = b->x;
    by = b->y;
    bz = b->z;
    dx -= bx;
    dy -= by;
    dz -= bz;
    d = dx * dx;
    d += dy * dy;
    d += dz * dz;
    return d;
}

static inline f32 vec_len2(Vec *v) {
    f32 d;
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    d = x * x;
    d += y * y;
    d += z * z;
    return d;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
static inline f64 mind(f64 a, f64 b) {
    if (a < b) {
        return a;
    }
    return b;
}

static inline void cpu_pedals(CpuBlock *ai, f32 brake, f32 accel) {
    ai->unk_10 = brake;
    ai->throttle = accel;
}

static inline void predict_base(Machine *m, Progress *self, f32 factor, Vec *scaled, Vec *out) {
    psvec_scale(&self->front, factor * m->unk_17C, scaled);
    psvec_add(&m->pos, scaled, out);
}

static inline f32 progress_ratio(Progress *self) {
    f32 position = self->lateralPosition;
    return position / self->unk_68;
}

#pragma opt_propagation off
/* WARNING: compiler-diff device, not original code: keeps the dead pedal compare in the case 5-8 header
 * (see there) until register allocation. Removing this pragma, removing the dead compare, or removing
 * both leaves 27 aligned word errors with the current source and recorded compiler settings. */
#pragma opt_dead_assignments off
void fn_1_12F4A8(Machine *m) {
    CpuBlock *ai;
    Progress *self;
    s8 level;
    Pad *pad;
    Progress *leader;
    Progress *second;
    u8 found;
    s32 i;
    void *obj;
    f32 selfRatio;
    f32 leaderRatio;
    f32 r;
    f32 dot;
    f32 lensq;
    f32 len2;
    f32 pos;
    f32 saved;
    f32 lim;
    s32 ahead29;
    s32 near29;
    s32 near2_29;
    s16 savedId;
    s32 j;
    s32 near;
    s32 far;
    s32 near30;
    s32 near2_30;
    s32 ahead30;
    s16 savedId30;
    f64 d;
    Vec base;
    Vec scaled;
    Vec ofs;
    Vec pt;
    Vec diff;
    Vec cross;
    f32 lookScale; /* compiler-diff device locals, see the case 5-8 header */
    s32 pedalCmp;

    level = lbl_1_bss_9C[1];
    self = fn_1_8627C(m->id);
    ai = m->ai;
    pad = ((Pad *)fn_1_86254(0));
    leader = fn_1_8627C(0);

    switch (ai->mode) {
    case 1:
        cpu_pedals(ai, 1.0f, 0.0f);
        ai->lateral = 0.0f;
        fn_1_130B8C(ai, self);
        break;
    case 2:
        cpu_pedals(ai, 0.0f, 0.5f);
        ai->lateral = 0.0f;
        fn_1_130B8C(ai, self);
        break;
    case 3:
        near = PPC_FABS(leader->distance - self->distance) < 40.0;
        ai->unk_10 = 0.0f;
        if (near && !(m->flags & 0x2800000)) {
            ai->throttle = 0.3f;
            ai->lateral = -0.42f + (f32)(0.84f * ((m->id >> 1) & 1));
        } else {
            ai->throttle = 0.3f;
            ai->lateral = -0.225f + (f32)(0.15f * (m->id % 4));
        }
        fn_1_130B8C(ai, self);
        break;
    case 4:
        ai->flags &= ~1;
        ai->flags |= 0x10;
        fn_1_C4ABC(m);
        ai->flags &= ~0x10;
        ai->throttle *= 0.35f;
        m->flags &= ~0x60;
        ai->flags |= 1;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        found = 0;
        /* WARNING: compiler-diff device, not original code: the look-ahead constant remains in a local
         * to preserve the early-load register order. The identity helper and speed copy are gone;
         * prediction and the progress ratio now use real arithmetic helpers. Passing the literal
         * directly or moving it into predict_base still changes the retail register allocation. */
        lookScale = 0.023148148f;
        predict_base(m, self, lookScale, &scaled, &base);
        selfRatio = progress_ratio(self);
        leaderRatio = leader->lateralPosition / leader->unk_68;
        ai->unk_10 = 0.0f;
        /* WARNING: compiler-diff device, not original code: a dead float compare between the two pedal stores.
         * Kept alive by `#pragma opt_dead_assignments off`, its mfcr is a scheduling barrier during the first
         * schedule (retail loads the 1.0 for throttle only after the look-ahead point is stored); the compare
         * is deleted after register allocation, which also forces the second schedule retail shows. Nothing of
         * it reaches the object code. The honest form is `cpu_pedals(ai, 0.0f, 1.0f);`. */
        pedalCmp = ai->unk_10 < ai->throttle;
        ai->throttle = 1.0f;
        ai->unk_24 = 0.0f;
        ai->lateral = -0.1f;
        for (i = 0; i < fn_1_E5430(2); i++) {
            obj = fn_1_E54A8(2, i);
            psvec_scale(((Vec *)fn_1_E5750( (u8 *)(void *)(obj))), 2.0f, &ofs);
            psvec_add(((Vec *)fn_1_E5748( (u8 *)(void *)(obj))), &ofs, &pt);
            pt.y = 0.00001f + base.y;
            lensq = vec_dist2(&pt, &base);
            r = 10.0f + (f32)(fn_1_E57E4(obj) * *fn_1_E5768(obj));
            if (lensq < r * r) {
                psvec_sub(&pt, &base, &diff);
                vec_cross(&self->up, &self->front, &cross);
                dot = lbl_8006D534(&cross, &diff);
                len2 = vec_len2(&diff);
                r -= lbl_8006D0B4(len2 * (1.0f - dot * dot / len2));
                pos = self->lateralPosition / self->unk_68;
                if (dot < 0.0f) {
                    ai->lateral = pos - r / self->unk_68;
                } else {
                    ai->lateral = pos + r / self->unk_68;
                }
                pos = self->lateralPosition / self->unk_68;
                if (dot < 0.0f) {
                    ai->lateral = pos - r / self->unk_68;
                } else {
                    ai->lateral = pos + r / self->unk_68;
                }
                found = 1;
                ai->throttle = 1.0f + (f32)(0.05f * (ai->mode - 5));
            }
        }
        switch (ai->mode) {
        case 5:
            if (((m->unk_17C < 1000.0f && !found) || leader->distance > self->distance - 50.0f) &&
                self->distance < 3000.0f) {
                m->flags |= 0x40;
            }
            if (self->distance < 1000.0f) {
                ai->lateral = self->lateralPosition / self->unk_68;
            }
        case 6:
            if (PPC_FABS(selfRatio - leaderRatio) < 0.15f &&
                self->distance - leader->distance < 20.0f * (s32)(((pad->flags >> 5) & 1) + 1) && !found &&
                self->distance > 5.0f + leader->distance && !(m->flags & 0x20) && !level &&
                (pad->flags & 0x20008)) {
                m->flags |= 8;
            }
            if (ai->mode == 5) {
                ai->throttle = 0.8f + (f32)(0.05f * level);
            } else if ((!found && PPC_FABS(self->lateralPosition / self->unk_68) < 0.4f) || (pad->flags & 0x20028)) {
                if (m->unk_17C > 600.0f && leader->distance < self->distance) {
                    ai->throttle = 0.5f;
                } else if (!found) {
                    ai->throttle = 1.0f;
                    m->flags |= 0x40;
                } else {
                    ai->throttle = 0.5f;
                    if (m->unk_17C > 600.0f) {
                        ai->unk_10 = 1.0f;
                    }
                }
            } else {
                ai->throttle = 0.6f;
            }
            break;
        case 7:
        case 8:
            ai->throttle = 1.3f;
            break;
        }
        ai->lateral = CLAMP(ai->lateral, -0.48f, 0.48f);
        fn_1_130B8C(ai, self);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14: {
        f32 prev;
        prev = ai->unk_24;
        ai->unk_10 = 0.0f;
        ai->flags &= ~1;
        switch (ai->mode) {
        case 14:
            ai->flags |= 0x10;
        case 13:
            ai->flags |= 8;
        case 12:
            ai->flags |= 4;
        }
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        if (ai->mode == 9) {
            ai->throttle *= 1.5f;
        } else if (ai->mode == 10) {
            ai->throttle *= 1.75f;
        } else if (ai->mode == 11) {
            ai->throttle *= 2.0f;
        } else {
            ai->throttle *= 1.2f;
        }
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        ai->flags &= ~4;
        ai->flags &= ~8;
        ai->flags &= ~0x10;
        break;
    }
    case 15:
    case 16:
    case 17: {
        f32 frac;
        frac = 1.0f;
        for (j = 0; j < 30; j++) {
            if (fn_1_864E8(j) & 0x880) {
                frac -= 0.016666668f;
            }
        }
        second = fn_1_8627C(1);
        lim = lbl_1_data_40BD8[m->id].lateral / self->unk_68;
        ai->lateral = leader->lateralPosition / leader->unk_68;
        ai->lateral = CLAMP(ai->lateral, -0.125f, 0.125f);
        ai->lateral += lim;
        if (self->angle > 0x400 && self->angle < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->angle > 0x8000 && self->angle < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        if (ai->mode == 17) {
            ai->lateral *= 2.5f;
        }
        ai->lateral = CLAMP(ai->lateral, -0.45f + 0.1f * lim, 0.45f + 0.1f * lim);
        ai->unk_10 = 0.0f;
        if (m->id == 1 || ai->mode != 15) {
            if (pad->flags & 0x20) {
                ai->throttle = 1.3f;
            } else if (self->distance - leader->distance >
                       frac * (2.0f * (lbl_1_data_40BD8[0].distance - lbl_1_data_40BD8[1].distance))) {
                ai->throttle = 0.6f;
            } else {
                ai->throttle = 0.8f;
            }
        } else if (fn_1_864E8(1) & 0x880) {
            ai->throttle = 1.3f;
            if (PPC_ABS((leader->distance - self->distance)) < 5.0f) {
                ai->lateral = leader->lateralPosition / leader->unk_68;
            }
        } else {
            ai->throttle = ((second->distance - self->distance) -
                            (lbl_1_data_40BD8[m->id].distance - lbl_1_data_40BD8[1].distance)) / 5.0f;
        }
        if (ai->throttle > 1.3) {
            ai->throttle = 1.3f;
        } else if (ai->throttle < 0.0f) {
            ai->throttle = 0.0f;
            ai->unk_10 = 100.0f * -ai->throttle;
        }
        if (second->distance - leader->distance < frac * (lbl_1_data_40BD8[0].distance - lbl_1_data_40BD8[1].distance)) {
            m->flags |= 0x40;
        }
        fn_1_130B8C(ai, self);
        break;
    }
    case 18:
    case 19: {
        f32 laneOfs;
        second = fn_1_8627C(1);
        laneOfs = lbl_1_data_40BD8[m->id].lateral / self->unk_68;
        ai->lateral = leader->lateralPosition / leader->unk_68;
        ai->unk_10 = 0.0f;
        ai->throttle = 10.0f + leader->distance - self->distance;
        if (ai->throttle > 1.3) {
            ai->throttle = 1.3f;
        } else if (ai->throttle < 0.0f) {
            if (ai->mode == 19) {
                if (ai->throttle > -0.05f) {
                    m->flags |= 8;
                }
                ai->throttle = 0.8f;
                if (m->unk_17C > 800.0f) {
                    ai->unk_10 = 1.0f;
                }
            } else {
                r = 0.95f * fn_1_8652C(0);
                if (fn_1_8652C(m->id) > r && fn_1_8652C(m->id) > 600.0f) {
                    ai->throttle = 0.0f;
                    ai->unk_10 = 100.0f * -ai->throttle;
                } else if (ai->throttle > -0.1f &&
                           (s32)(((lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB) >> 16) & 7) < level * 2 + 1) {
                    m->flags |= 8;
                } else {
                    ai->throttle = 0.8f;
                }
            }
            if (fn_1_8652C(m->id) < 500.0f) {
                ai->throttle = 0.8f;
            }
        }
        if (ai->mode == 18 && self->distance > second->distance) {
            ai->throttle = 0.5f;
            if (m->unk_17C > 500.0f) {
                ai->unk_10 = 1.0f;
            }
        }
        if (PPC_FABS(self->distance - leader->distance) > 10.0) {
            ai->lateral += laneOfs;
        }
        ai->lateral = CLAMP(ai->lateral, -0.4f, 0.4f);
        fn_1_130B8C(ai, self);
        break;
    }
    case 20:
        near = PPC_FABS(leader->distance - self->distance) < 120.0f - (f32)(40.0f * level);
        far = PPC_FABS(leader->distance - self->distance) > 1000.0;
        ai->unk_10 = 0.0f;
        if (near && !(m->flags & 0x2800000)) {
            if (m->unk_17C > 500.0f) {
                ai->unk_10 = 0.5f;
            }
            ai->throttle = 0.6f;
            ai->lateral = -0.38f + (f32)(0.76f * ((m->id >> 1) & 1));
        } else {
            ai->lateral = -0.225f + (f32)(0.15f * (m->id % 4));
            if (far) {
                ai->throttle = 0.5f;
            } else {
                ai->throttle = 1.0f;
            }
        }
        fn_1_130B8C(ai, self);
        break;
    case 21:
    case 22:
    case 23:
        savedId = m->unk_6;
        ai->flags &= ~1;
        ai->flags |= 0x10;
        m->unk_6 = m->id;
        fn_1_C4ABC(m);
        m->unk_6 = savedId;
        ai->flags &= ~0x10;
        m->flags &= ~0x60;
        ai->flags |= 1;
        break;
    case 24:
        if (PPC_FABS(self->lateralPosition / self->unk_68) < 0.35f) {
            ai->throttle = 0.25f;
        } else {
            cpu_pedals(ai, 1.0f, 0.0f);
        }
        ai->lateral = -0.38f + (f32)(0.76f * ((m->id >> 1) & 1));
        fn_1_130B8C(ai, self);
        break;
    case 25: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.0 + (f64)(0.02 * level);
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 26: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.01f + (f64)(0.02 * level);
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 27: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.02f + (f64)(0.02 * level);
        if (leader->distance > self->distance - 100.0f) {
            ai->throttle *= 1.05f;
        }
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 28: {
        f32 prev;
        prev = ai->unk_24;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        ai->throttle *= 1.03f + (f64)(0.02 * level);
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        break;
    }
    case 29:
        ahead29 = leader->distance > self->distance;
        d = PPC_FABS(leader->distance - self->distance);
        near29 = d < 50.0;
        near2_29 = d < 25.0;
        ai->unk_10 = 0.0f;
        if ((ahead29 && !near2_29) || (!ahead29 && !near29)) {
            saved = ai->unk_24;
            ai->flags &= ~1;
            ai->unk_24 = 0.0f;
            fn_1_C4ABC(m);
            ai->throttle *= 1.1f + (f64)(0.05 * level);
            ai->throttle = mind(ai->throttle, 1.3);
            ai->unk_24 = saved;
            ai->flags |= 1;
            break;
        }
        if (m->flags & 8) {
            ai->throttle = 1.3f;
            ai->lateral = leader->lateralPosition / leader->unk_68;
        } else if (ahead29) {
            m->flags |= 8;
            ai->throttle = 1.3f;
            ai->lateral = leader->lateralPosition / leader->unk_68;
        } else if (near29 && !near2_29) {
            m->flags |= 8;
            ai->throttle = 0.8f;
            ai->lateral = leader->lateralPosition / leader->unk_68;
        } else {
            ai->throttle = 1.3f;
            ai->lateral = -2.0f * leader->lateralPosition / leader->unk_68;
        }
        if (self->angle > 0x400 && self->angle < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->angle > 0x8000 && self->angle < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        ai->lateral = CLAMP(ai->lateral, -0.45f, 0.45f);
        fn_1_130B8C(ai, self);
        break;
    case 30:
    case 31:
    case 32:
    case 33: {
        f32 prev;
        prev = ai->unk_24;
        savedId30 = m->unk_6;
        ahead30 = leader->distance > self->distance - 5.0f;
        d = PPC_FABS(leader->distance - self->distance);
        near30 = d < 10.0;
        near2_30 = d < 5.0;
        cpu_pedals(ai, 0.0f, ai->throttle);
        ai->flags &= ~1;
        ai->flags |= 0xC;
        m->unk_6 = 6;
        ai->unk_24 = 0.0f;
        fn_1_C4ABC(m);
        m->unk_6 = savedId30;
        switch (ai->mode) {
        case 33:
            ai->flags |= 0x10;
        case 30:
            ai->throttle *= 2.0f;
            break;
        case 31:
            ai->throttle *= 1.5f;
            break;
        case 32:
            ai->throttle *= 0.8f;
            if (m->unk_17C > 800.0f) {
                ai->unk_10 = 1.0f;
            }
            break;
        }
        ai->throttle = mind(ai->throttle, 1.3);
        ai->unk_24 = prev;
        ai->flags |= 1;
        if (near2_30) {
            m->flags |= 0x20;
        } else if (near30 && ai->mode != 33) {
            ai->lateral = leader->lateralPosition / leader->unk_68;
            if (ahead30) {
                m->flags |= 0x20020;
            } else {
                m->flags |= 8;
            }
            ai->lateral = CLAMP(ai->lateral, -0.45f, 0.45f);
            fn_1_130B8C(ai, self);
        }
        if (m->speed < 50.0f) {
            m->flags &= ~0x20;
        }
        break;
    }
    }
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
/* fzgx:end fn_1_12F4A8 */

/* fzgx:begin fn_1_130B8C */
void fn_1_130B8C(CpuBlock *ai, Progress *progress) {
    f32 v;
    struct { f32 value; } clamped;
    u16 t;

    ai->lateralInput = 10.0f * (ai->lateral - progress->lateralPosition / progress->unk_68);
    v = ai->lateralInput;
    if (v < -1.0f) {
        clamped.value = -1.0f;
    } else if (v > 1.0f) {
        clamped.value = 1.0f;
    } else {
        clamped.value = v;
    }
    ai->lateralInput = clamped.value;
    t = progress->angle;
    if (t <= 0x8000) {
        v = t / 2048.0f;
    } else if (t > 0x8000) {
        v = -(f32)(0x10000 - t) / 2048.0f;
    } else {
        v = 0.0f;
    }
    if ((ai->flags >> 1) & 1) {
        ai->steer = ai->steer + (f32)(0.2f * (v - ai->steer));
    } else {
        ai->steer = v;
    }
}
/* fzgx:end fn_1_130B8C */

/* fzgx:begin fn_1_130C84 */
void fn_1_130C84(Machine *machine) {
    Progress *racer;
    Progress *player;
    CpuBlock *ai;
    f32 offset;
    f32 spacing = 4.0f;
    f32 gap;

    racer = fn_1_8627C(machine->id);
    player = fn_1_8627C(0);
    ai = machine->ai;
    ai->lateral = 0.0f;
    switch (ai->mode) {
    case 0x22: offset = 0.0f; break;
    case 0x23: offset = spacing / racer->scale; break;
    case 0x24: offset = -spacing / racer->scale; break;
    }
    ai->lateral += offset;
    cpu_pedals(ai, 0.0f, 0.5f);
    machine->unk_DC = 0.0f;
    switch (ai->mode) {
    case 0x23:
    case 0x24:
        gap = player->distance - 3.0f - racer->distance;
        {
            f32 gain = 0.25f;
            ai->throttle = gap * gain;
        }
        if (ai->throttle > 0.52f) ai->throttle = 0.52f;
        if (ai->throttle < 0.45f) ai->throttle = 0.45f;
        break;
    }
    if (ai->throttle > 1.3) {
        ai->throttle = 1.3f;
    } else if (ai->throttle < 0.0f) {
        ai->throttle = 0.0f;
        ai->unk_10 = 100.0f * -ai->throttle;
    }
    fn_1_130B8C(ai, racer);
}
/* fzgx:end fn_1_130C84 */
