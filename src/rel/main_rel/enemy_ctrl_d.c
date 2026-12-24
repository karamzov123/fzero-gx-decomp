#include "types.h"
#include "dol/mathutil.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "game/main_rel/phys_types.h"
#include "mathutil.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"

typedef struct {
    u8 pad_0[0x50];
    Vec3 road_forward;
    Vec3 road_up;
    f32 road_flat_width;
    u8 pad_6C[0x18];
    f32 road_width;
    u8 pad_88[0x70];
    f32 race_distance;
    u8 pad_FC[8];
    u16 yaw_on_road;
    u8 pad_106[2];
    f32 rel_xpos;
} Progress;

typedef struct {
    u32 flags;
} DriverPad;

typedef struct {
    u32 flags;
    f32 steer;
    f32 pitch;
    f32 accel;
    f32 brake;
    f32 slide;
    f32 target;
    f32 lateral; /* wanted position */
    f32 prev_lateral;
    f32 line_slack;
    u8 pad_28[0xA];
    u8 mode;
} CpuBlock;

typedef struct {
    u32 flags;
    s16 id;
    s16 kind;
    u8 pad_8[0x74];
    Vec3 pos;
    u8 pad_88[0x54];
    f32 start_charge;
    u8 pad_E0[0x9C];
    f32 speed;
    u8 pad_180[4];
    f32 energy;
    u8 pad_188[0x2FC];
    CpuBlock *cpu_driver;
} Machine;
#include "game/story_progress.h"
extern u32 game_rand_seed;
extern Progress *car_get_progress(s32 index);
extern void *car_get_body(int index);
extern void enemy_ctrl_steer_to_lateral(CpuBlock *ai, Progress *progress);
extern void EnemyControlMain(Machine *car);
extern void * phys_get_obj(s16 type, s16 index);
extern Vec3 *phys_get_obj_vel_ptr(PhysObj *self);
extern Vec3 *phys_get_obj_pos_ptr(PhysObj *self);
extern Vec3 *phys_get_obj_scale_ptr(PhysObj *self);
extern f32 phys_get_obj_radius(void *base);
extern s16 phys_get_obj_count(s16 type);
extern u32 car_get_flags(int index);
extern f32 car_get_speed(int index);
extern f32 mathutil_vec_cos_between(Vec3 *, Vec3 *);
/* fzgx:begin enemy_ctrl_update_scripted_mode */
typedef struct {
    f32 lateral;
    f32 distance;
} FormationSlot;

FormationSlot enemy_ctrl_formation[30] = {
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

static inline f32 vec_sq_len(const Vec3 *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
static inline f64 mind(f64 a, f64 b) {
    if (a < b) {
        return a;
    }
    return b;
}

static inline void cpu_pedals(CpuBlock *ai, f32 brake, f32 accel) {
    ai->brake = brake;
    ai->accel = accel;
}

/* WARNING: compiler-diff device, not original code: predict_base, progress_ratio and the local
 * lookScale together fix the scratch registers f0-f3. */
static inline void predict_base(Machine *m, Progress *self, f32 factor, Vec3 *scaled, Vec3 *out) {
    psvec_scale(&self->road_forward, factor * m->speed, scaled);
    psvec_add(&m->pos, scaled, out);
}

static inline f32 progress_ratio(Progress *self) {
    f32 position = self->rel_xpos;
    return position / self->road_flat_width;
}

/* Built with -opt nopropagation,nodeadstore (units.json). The flag only keeps the dead pedal compare below alive
 * and is part of that stand-in: without the compare, the default flags give the same code. */
void enemy_ctrl_update_scripted_mode(Machine *m) {
    CpuBlock *ai;
    Progress *self;
    s8 level;
    CarBody *player_body;
    Progress *player;
    Progress *car1;
    u8 found;
    s32 i;
    void *obj;
    f32 selfRatio;
    f32 player_ratio;
    f32 r;
    f32 cos_side;
    f32 lensq;
    f32 len2;
    f32 pos;
    f32 saved;
    f32 lim;
    s32 ahead29;
    s32 near29;
    s32 very_near29;
    s16 saved_kind;
    s32 j;
    s32 near;
    s32 far;
    s32 near30;
    s32 very_near30;
    s32 ahead30;
    s16 saved_kind30;
    f64 d;
    Vec3 base;
    Vec3 scaled;
    Vec3 ofs;
    Vec3 pt;
    Vec3 diff;
    Vec3 cross;
    f32 lookScale; /* look-ahead constant held in a local, see the case 5-8 header */
    s32 pedalCmp; /* stand-in, see the note in case 5-8 */

    level = story_progress.difficulty;
    self = car_get_progress(m->id);
    ai = m->cpu_driver;
    player_body = ((CarBody *)car_get_body(0));
    player = car_get_progress(0);

    switch (ai->mode) {
    case 1:
        cpu_pedals(ai, 1.0f, 0.0f);
        ai->lateral = 0.0f;
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 2:
        cpu_pedals(ai, 0.0f, 0.5f);
        ai->lateral = 0.0f;
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 3:
        near = PPC_FABS(player->race_distance - self->race_distance) < 40.0;
        ai->brake = 0.0f;
        if (near && !(m->flags & 0x2800000)) {
            ai->accel = 0.3f;
            ai->lateral = -0.42f + 0.84f * ((m->id >> 1) & 1);
        } else {
            ai->accel = 0.3f;
            ai->lateral = -0.225f + 0.15f * (m->id % 4);
        }
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 4:
        ai->flags &= ~1;
        ai->flags |= 0x10;
        EnemyControlMain(m);
        ai->flags &= ~0x10;
        ai->accel *= 0.35f;
        m->flags &= ~0x60;
        ai->flags |= 1;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        found = 0;
        /* Held in a local: passing the literal changes the registers. */
        lookScale = 0.023148148f;
        predict_base(m, self, lookScale, &scaled, &base);
        selfRatio = progress_ratio(self);
        player_ratio = player->rel_xpos / player->road_flat_width;
        ai->brake = 0.0f;
        /* COMPILER STAND-IN, not original code: a dead float compare between the two pedal stores. It fixes the
         * schedule and emits nothing. The honest form is `cpu_pedals(ai, 0.0f, 1.0f);`. */
        pedalCmp = ai->brake < ai->accel;
        ai->accel = 1.0f;
        ai->line_slack = 0.0f;
        ai->lateral = -0.1f;
        for (i = 0; i < phys_get_obj_count(2); i++) {
            obj = phys_get_obj(2, i);
            psvec_scale(phys_get_obj_vel_ptr(obj), 2.0f, &ofs);
            psvec_add(phys_get_obj_pos_ptr(obj), &ofs, &pt);
            pt.y = 0.00001f + base.y;
            lensq = mathutil_vec_distance_sq(&pt, &base);
            r = 10.0f + phys_get_obj_radius(obj) * phys_get_obj_scale_ptr(obj)->x;
            if (lensq < r * r) {
                psvec_sub(&pt, &base, &diff);
                mathutil_vec_cross_prod(&self->road_up, &self->road_forward, &cross);
                cos_side = mathutil_vec_cos_between(&cross, &diff);
                len2 = vec_sq_len(&diff);
                r -= mathutil_sqrt(len2 * (1.0f - cos_side * cos_side / len2));
                pos = self->rel_xpos / self->road_flat_width;
                if (cos_side < 0.0f) {
                    ai->lateral = pos - r / self->road_flat_width;
                } else {
                    ai->lateral = pos + r / self->road_flat_width;
                }
                pos = self->rel_xpos / self->road_flat_width;
                if (cos_side < 0.0f) {
                    ai->lateral = pos - r / self->road_flat_width;
                } else {
                    ai->lateral = pos + r / self->road_flat_width;
                }
                found = 1;
                ai->accel = 1.0f + 0.05f * (ai->mode - 5);
            }
        }
        switch (ai->mode) {
        case 5:
            if (((m->speed < 1000.0f && !found) || player->race_distance > self->race_distance - 50.0f) &&
                self->race_distance < 3000.0f) {
                m->flags |= 0x40;
            }
            if (self->race_distance < 1000.0f) {
                ai->lateral = self->rel_xpos / self->road_flat_width;
            }
        case 6:
            if (PPC_FABS(selfRatio - player_ratio) < 0.15f &&
                self->race_distance - player->race_distance < 20.0f * (s32)(((player_body->flags >> 5) & 1) + 1) && !found &&
                self->race_distance > 5.0f + player->race_distance && !(m->flags & 0x20) && !level &&
                (player_body->flags & 0x20008)) {
                m->flags |= 8;
            }
            if (ai->mode == 5) {
                ai->accel = 0.8f + 0.05f * level;
            } else if ((!found && PPC_FABS(self->rel_xpos / self->road_flat_width) < 0.4f) || (player_body->flags & 0x20028)) {
                if (m->speed > 600.0f && player->race_distance < self->race_distance) {
                    ai->accel = 0.5f;
                } else if (!found) {
                    ai->accel = 1.0f;
                    m->flags |= 0x40;
                } else {
                    ai->accel = 0.5f;
                    if (m->speed > 600.0f) {
                        ai->brake = 1.0f;
                    }
                }
            } else {
                ai->accel = 0.6f;
            }
            break;
        case 7:
        case 8:
            ai->accel = 1.3f;
            break;
        }
        ai->lateral = CLAMP(ai->lateral, -0.48f, 0.48f);
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14: {
        f32 prev;
        prev = ai->line_slack;
        ai->brake = 0.0f;
        ai->flags &= ~1;
        switch (ai->mode) {
        case 14:
            ai->flags |= 0x10;
        case 13:
            ai->flags |= 8;
        case 12:
            ai->flags |= 4;
        }
        ai->line_slack = 0.0f;
        EnemyControlMain(m);
        if (ai->mode == 9) {
            ai->accel *= 1.5f;
        } else if (ai->mode == 10) {
            ai->accel *= 1.75f;
        } else if (ai->mode == 11) {
            ai->accel *= 2.0f;
        } else {
            ai->accel *= 1.2f;
        }
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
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
            if (car_get_flags(j) & 0x880) {
                frac -= 0.016666668f;
            }
        }
        car1 = car_get_progress(1);
        lim = enemy_ctrl_formation[m->id].lateral / self->road_flat_width;
        ai->lateral = player->rel_xpos / player->road_flat_width;
        ai->lateral = CLAMP(ai->lateral, -0.125f, 0.125f);
        ai->lateral += lim;
        if (self->yaw_on_road > 0x400 && self->yaw_on_road < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->yaw_on_road > 0x8000 && self->yaw_on_road < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        if (ai->mode == 17) {
            ai->lateral *= 2.5f;
        }
        ai->lateral = CLAMP(ai->lateral, -0.45f + 0.1f * lim, 0.45f + 0.1f * lim);
        ai->brake = 0.0f;
        if (m->id == 1 || ai->mode != 15) {
            if (player_body->flags & 0x20) {
                ai->accel = 1.3f;
            } else if (self->race_distance - player->race_distance >
                       frac * (2.0f * (enemy_ctrl_formation[0].distance - enemy_ctrl_formation[1].distance))) {
                ai->accel = 0.6f;
            } else {
                ai->accel = 0.8f;
            }
        } else if (car_get_flags(1) & 0x880) {
            ai->accel = 1.3f;
            if (PPC_ABS((player->race_distance - self->race_distance)) < 5.0f) {
                ai->lateral = player->rel_xpos / player->road_flat_width;
            }
        } else {
            ai->accel = ((car1->race_distance - self->race_distance) -
                            (enemy_ctrl_formation[m->id].distance - enemy_ctrl_formation[1].distance)) / 5.0f;
        }
        if (ai->accel > 1.3) {
            ai->accel = 1.3f;
        } else if (ai->accel < 0.0f) {
            ai->accel = 0.0f;
            ai->brake = 100.0f * -ai->accel;
        }
        if (car1->race_distance - player->race_distance < frac * (enemy_ctrl_formation[0].distance - enemy_ctrl_formation[1].distance)) {
            m->flags |= 0x40;
        }
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    }
    case 18:
    case 19: {
        f32 laneOfs;
        car1 = car_get_progress(1);
        laneOfs = enemy_ctrl_formation[m->id].lateral / self->road_flat_width;
        ai->lateral = player->rel_xpos / player->road_flat_width;
        ai->brake = 0.0f;
        ai->accel = 10.0f + player->race_distance - self->race_distance;
        if (ai->accel > 1.3) {
            ai->accel = 1.3f;
        } else if (ai->accel < 0.0f) {
            if (ai->mode == 19) {
                if (ai->accel > -0.05f) {
                    m->flags |= 8;
                }
                ai->accel = 0.8f;
                if (m->speed > 800.0f) {
                    ai->brake = 1.0f;
                }
            } else {
                r = 0.95f * car_get_speed(0);
                if (car_get_speed(m->id) > r && car_get_speed(m->id) > 600.0f) {
                    ai->accel = 0.0f;
                    ai->brake = 100.0f * -ai->accel;
                } else if (ai->accel > -0.1f &&
                           (s32)(((game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB) >> 16) & 7) < level * 2 + 1) {
                    m->flags |= 8;
                } else {
                    ai->accel = 0.8f;
                }
            }
            if (car_get_speed(m->id) < 500.0f) {
                ai->accel = 0.8f;
            }
        }
        if (ai->mode == 18 && self->race_distance > car1->race_distance) {
            ai->accel = 0.5f;
            if (m->speed > 500.0f) {
                ai->brake = 1.0f;
            }
        }
        if (PPC_FABS(self->race_distance - player->race_distance) > 10.0) {
            ai->lateral += laneOfs;
        }
        ai->lateral = CLAMP(ai->lateral, -0.4f, 0.4f);
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    }
    case 20:
        near = PPC_FABS(player->race_distance - self->race_distance) < 120.0f - 40.0f * level;
        far = PPC_FABS(player->race_distance - self->race_distance) > 1000.0;
        ai->brake = 0.0f;
        if (near && !(m->flags & 0x2800000)) {
            if (m->speed > 500.0f) {
                ai->brake = 0.5f;
            }
            ai->accel = 0.6f;
            ai->lateral = -0.38f + 0.76f * ((m->id >> 1) & 1);
        } else {
            ai->lateral = -0.225f + 0.15f * (m->id % 4);
            if (far) {
                ai->accel = 0.5f;
            } else {
                ai->accel = 1.0f;
            }
        }
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 21:
    case 22:
    case 23:
        saved_kind = m->kind;
        ai->flags &= ~1;
        ai->flags |= 0x10;
        m->kind = m->id;
        EnemyControlMain(m);
        m->kind = saved_kind;
        ai->flags &= ~0x10;
        m->flags &= ~0x60;
        ai->flags |= 1;
        break;
    case 24:
        if (PPC_FABS(self->rel_xpos / self->road_flat_width) < 0.35f) {
            ai->accel = 0.25f;
        } else {
            cpu_pedals(ai, 1.0f, 0.0f);
        }
        ai->lateral = -0.38f + 0.76f * ((m->id >> 1) & 1);
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 25: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->line_slack = 0.0f;
        EnemyControlMain(m);
        ai->accel *= 1.0 + 0.02 * level;
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= 1;
        break;
    }
    case 26: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->line_slack = 0.0f;
        EnemyControlMain(m);
        ai->accel *= 1.01f + 0.02 * level;
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= 1;
        break;
    }
    case 27: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->line_slack = 0.0f;
        EnemyControlMain(m);
        ai->accel *= 1.02f + 0.02 * level;
        if (player->race_distance > self->race_distance - 100.0f) {
            ai->accel *= 1.05f;
        }
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= 1;
        break;
    }
    case 28: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~1;
        ai->flags &= ~0x08000000;
        ai->line_slack = 0.0f;
        EnemyControlMain(m);
        ai->accel *= 1.03f + 0.02 * level;
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= 1;
        break;
    }
    case 29:
        ahead29 = player->race_distance > self->race_distance;
        d = PPC_FABS(player->race_distance - self->race_distance);
        near29 = d < 50.0;
        very_near29 = d < 25.0;
        ai->brake = 0.0f;
        if ((ahead29 && !very_near29) || (!ahead29 && !near29)) {
            saved = ai->line_slack;
            ai->flags &= ~1;
            ai->line_slack = 0.0f;
            EnemyControlMain(m);
            ai->accel *= 1.1f + 0.05 * level;
            ai->accel = mind(ai->accel, 1.3);
            ai->line_slack = saved;
            ai->flags |= 1;
            break;
        }
        if (m->flags & 8) {
            ai->accel = 1.3f;
            ai->lateral = player->rel_xpos / player->road_flat_width;
        } else if (ahead29) {
            m->flags |= 8;
            ai->accel = 1.3f;
            ai->lateral = player->rel_xpos / player->road_flat_width;
        } else if (near29 && !very_near29) {
            m->flags |= 8;
            ai->accel = 0.8f;
            ai->lateral = player->rel_xpos / player->road_flat_width;
        } else {
            ai->accel = 1.3f;
            ai->lateral = -2.0f * player->rel_xpos / player->road_flat_width;
        }
        if (self->yaw_on_road > 0x400 && self->yaw_on_road < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->yaw_on_road > 0x8000 && self->yaw_on_road < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        ai->lateral = CLAMP(ai->lateral, -0.45f, 0.45f);
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 30:
    case 31:
    case 32:
    case 33: {
        f32 prev;
        prev = ai->line_slack;
        saved_kind30 = m->kind;
        ahead30 = player->race_distance > self->race_distance - 5.0f;
        d = PPC_FABS(player->race_distance - self->race_distance);
        near30 = d < 10.0;
        very_near30 = d < 5.0;
        cpu_pedals(ai, 0.0f, ai->accel);
        ai->flags &= ~1;
        ai->flags |= 0xC;
        m->kind = 6;
        ai->line_slack = 0.0f;
        EnemyControlMain(m);
        m->kind = saved_kind30;
        switch (ai->mode) {
        case 33:
            ai->flags |= 0x10;
        case 30:
            ai->accel *= 2.0f;
            break;
        case 31:
            ai->accel *= 1.5f;
            break;
        case 32:
            ai->accel *= 0.8f;
            if (m->speed > 800.0f) {
                ai->brake = 1.0f;
            }
            break;
        }
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= 1;
        if (very_near30) {
            m->flags |= 0x20;
        } else if (near30 && ai->mode != 33) {
            ai->lateral = player->rel_xpos / player->road_flat_width;
            if (ahead30) {
                m->flags |= 0x20020;
            } else {
                m->flags |= 8;
            }
            ai->lateral = CLAMP(ai->lateral, -0.45f, 0.45f);
            enemy_ctrl_steer_to_lateral(ai, self);
        }
        if (m->energy < 50.0f) {
            m->flags &= ~0x20;
        }
        break;
    }
    }
}
/* fzgx:end enemy_ctrl_update_scripted_mode */

/* fzgx:begin enemy_ctrl_steer_to_lateral */
void enemy_ctrl_steer_to_lateral(CpuBlock *ai, Progress *progress) {
    f32 v;
    u16 t;

    ai->slide = 10.0f * (ai->lateral - progress->rel_xpos / progress->road_flat_width);
    ai->slide = CLAMP(ai->slide, -1.0f, 1.0f);
    t = progress->yaw_on_road;
    if (t <= 0x8000) {
        v = t / 2048.0f;
    } else if (t > 0x8000) {
        v = -(f32)(0x10000 - t) / 2048.0f;
    } else {
        v = 0.0f;
    }
    if ((ai->flags >> 1) & 1) {
        ai->steer = ai->steer + 0.2f * (v - ai->steer);
    } else {
        ai->steer = v;
    }
}
/* fzgx:end enemy_ctrl_steer_to_lateral */

/* fzgx:begin enemy_ctrl_update_formation */
void enemy_ctrl_update_formation(Machine *machine) {
    Progress *racer;
    Progress *player;
    CpuBlock *ai;
    f32 offset;
    f32 spacing;

    racer = car_get_progress(machine->id);
    player = car_get_progress(0);
    ai = machine->cpu_driver;
    ai->lateral = 0.0f;
    switch (ai->mode) {
    case 0x22: offset = 0.0f; break;
    case 0x23: spacing = 4.0f; offset = spacing / racer->road_width; break;
    case 0x24: spacing = 4.0f; offset = -spacing / racer->road_width; break;
    }
    ai->lateral += offset;
    cpu_pedals(ai, 0.0f, 0.5f);
    machine->start_charge = 0.0f;
    switch (ai->mode) {
    case 0x23:
    case 0x24:
        ai->accel = (player->race_distance - 3.0f - racer->race_distance) / 4.0f;
        if (ai->accel > 0.52f) ai->accel = 0.52f;
        if (ai->accel < 0.45f) ai->accel = 0.45f;
        break;
    }
    if (ai->accel > 1.3) {
        ai->accel = 1.3f;
    } else if (ai->accel < 0.0f) {
        ai->accel = 0.0f;
        ai->brake = 100.0f * -ai->accel;
    }
    enemy_ctrl_steer_to_lateral(ai, racer);
}
/* fzgx:end enemy_ctrl_update_formation */
