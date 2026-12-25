#include "must_match.h"
#include "game/main_rel/car_flags.h"
#include "game/inline_math.h"
#include "game/rand.h"
#include "dol/av.h"
#include "game/main_rel/car_progress.h"
#include "game/main_rel/cpu_driver.h"
#include "game/main_rel/car_types.h"
#include "types.h"
#include "dol/mathutil.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "game/vec3.h"
#include "game/main_rel/car_progress.h"
#include "game/main_rel/phys_types.h"
#include "mathutil.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/phys_api.h"

#include "game/story_progress.h"
#include "minmax.h"
#include "rel/main_rel/enemy_ctrl_api.h"
extern CarProgress *car_get_progress(s32 index);
extern void enemy_ctrl_steer_to_lateral(CpuDriver *ai, CarProgress *progress);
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

static inline f64 mind(f64 a, f64 b) {
    if (a < b) {
        return a;
    }
    return b;
}

static inline void cpu_pedals(CpuDriver *ai, f32 brake, f32 accel) {
    ai->brake = brake;
    ai->accel = accel;
}

void enemy_ctrl_update_scripted_mode(CarBody *body) {
    CpuDriver *ai;
    CarProgress *self;
    s8 level;
    CarBody *player_body;
    CarProgress *player;
    CarProgress *car1;
    u8 found;
    s32 i;
    PhysObj *obj;
    f32 selfRatio;
    f32 player_ratio;
#ifdef MUST_MATCH
    f32 player_dist_sq;
#endif
    f32 reach;
    f32 cos_side;
    f32 lensq;
    f32 len2;
    f32 pos;
    f32 saved;
    f32 lim;
    s32 is_ahead;
    s32 is_within_50;
    s32 is_within_25;
    s16 saved_kind;
    s32 j;
    s32 near;
    s32 far;
    s32 is_within_10;
    s32 is_within_5;
    s32 is_ahead_or_close;
    s16 saved_kind30;
    f64 race_gap;
    Vec3 base;
    Vec3 scaled;
    Vec3 ofs;
    Vec3 obj_pos;
    Vec3 diff;
    Vec3 cross;

    level = story_progress.difficulty;
    self = car_get_progress(body->index);
    ai = body->cpu_driver;
    player_body = car_get_body(0);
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
        if (near && !(body->flags & (BODY_HIT_WALL | BODY_HIT_CAR))) {
            ai->accel = 0.3f;
            ai->lateral = -0.42f + 0.84f * ((body->index >> 1) & 1);
        } else {
            ai->accel = 0.3f;
            ai->lateral = -0.225f + 0.15f * (body->index % 4);
        }
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 4:
        ai->flags &= ~CPU_SCRIPTED;
        ai->flags |= CPU_NO_BOOST;
        EnemyControlMain(body);
        ai->flags &= ~CPU_NO_BOOST;
        ai->accel *= 0.35f;
        body->flags &= ~(BODY_BOOSTING | BODY_BOOST_PRESSED);
        ai->flags |= CPU_SCRIPTED;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        found = 0;
        psvec_scale(&self->road.forward, 0.023148148f * body->speed, &scaled);
        psvec_add(&body->pos, &scaled, &base);
        selfRatio = self->rel_xpos / self->road.road_flat_width;
        player_ratio = player->rel_xpos / player->road.road_flat_width;
#ifdef MUST_MATCH
        /* WARNING: compiler-diff device, not original code: this value is never read and the statement is inferred.
         * Retail's registers and schedule show that the original computed something here with one of mathutil's
         * assembly kernels and dropped it: MWCC removes such a value only after it has scheduled the code. A squared
         * distance fits at every position before the pedals and with several pairs of points; which one the original
         * used is unknown. Without it 29 words differ. Only the matching build has it (must_match.h). */
        player_dist_sq = mathutil_vec_distance_sq(&body->pos, &player_body->pos);
#endif
        cpu_pedals(ai, 0.0f, 1.0f);
        ai->line_slack = 0.0f;
        ai->lateral = -0.1f;
        for (i = 0; i < phys_get_obj_count(PHYS_TYPE_ROCK); i++) {
            obj = phys_get_obj(PHYS_TYPE_ROCK, i);
            psvec_scale(phys_get_obj_vel_ptr(obj), 2.0f, &ofs);
            psvec_add(phys_get_obj_pos_ptr(obj), &ofs, &obj_pos);
            obj_pos.y = 1e-5f + base.y;
            lensq = mathutil_vec_distance_sq(&obj_pos, &base);
            reach = 10.0f + phys_get_obj_radius(obj) * phys_get_obj_scale_ptr(obj)->x;
            if (lensq < reach * reach) {
                psvec_sub(&obj_pos, &base, &diff);
                mathutil_vec_cross_prod(&self->road.up, &self->road.forward, &cross);
                cos_side = mathutil_vec_cos_between(&cross, &diff);
                len2 = vec3_len_sq(&diff);
                reach -= mathutil_sqrt(len2 * (1.0f - cos_side * cos_side / len2));
                pos = self->rel_xpos / self->road.road_flat_width;
                if (cos_side < 0.0f) {
                    ai->lateral = pos - reach / self->road.road_flat_width;
                } else {
                    ai->lateral = pos + reach / self->road.road_flat_width;
                }
                pos = self->rel_xpos / self->road.road_flat_width;
                if (cos_side < 0.0f) {
                    ai->lateral = pos - reach / self->road.road_flat_width;
                } else {
                    ai->lateral = pos + reach / self->road.road_flat_width;
                }
                found = 1;
                ai->accel = 1.0f + 0.05f * (ai->mode - 5);
            }
        }
        switch (ai->mode) {
        case 5:
            if (((body->speed < 1000.0f && !found) || player->race_distance > self->race_distance - 50.0f) &&
                self->race_distance < 3000.0f) {
                body->flags |= BODY_BOOST_PRESSED;
            }
            if (self->race_distance < 1000.0f) {
                ai->lateral = self->rel_xpos / self->road.road_flat_width;
            }
        case 6:
            if (PPC_FABS(selfRatio - player_ratio) < 0.15f &&
                self->race_distance - player->race_distance < 20.0f * (s32)(((player_body->flags / BODY_BOOSTING) & 1) + 1) && !found &&
                self->race_distance > 5.0f + player->race_distance && !(body->flags & BODY_BOOSTING) && !level &&
                (player_body->flags & (BODY_SPIN_ATTACK | BODY_SIDE_ATTACK))) {
                body->flags |= BODY_SPIN_ATTACK;
            }
            if (ai->mode == 5) {
                ai->accel = 0.8f + 0.05f * level;
            } else if ((!found && PPC_FABS(self->rel_xpos / self->road.road_flat_width) < 0.4f) || (player_body->flags & (BODY_SPIN_ATTACK | BODY_BOOSTING | BODY_SIDE_ATTACK))) {
                if (body->speed > 600.0f && player->race_distance < self->race_distance) {
                    ai->accel = 0.5f;
                } else if (!found) {
                    ai->accel = 1.0f;
                    body->flags |= BODY_BOOST_PRESSED;
                } else {
                    ai->accel = 0.5f;
                    if (body->speed > 600.0f) {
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
        ai->lateral = CLAMP_LOW_FIRST(ai->lateral, -0.48f, 0.48f);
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
        ai->flags &= ~CPU_SCRIPTED;
        switch (ai->mode) {
        case 14:
            ai->flags |= CPU_NO_BOOST;
        case 13:
            ai->flags |= CPU_SCRIPT_13;
        case 12:
            ai->flags |= CPU_NO_ATTACKS;
        }
        ai->line_slack = 0.0f;
        EnemyControlMain(body);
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
        ai->flags |= CPU_SCRIPTED;
        ai->flags &= ~CPU_NO_ATTACKS;
        ai->flags &= ~CPU_SCRIPT_13;
        ai->flags &= ~CPU_NO_BOOST;
        break;
    }
    case 15:
    case 16:
    case 17: {
        f32 frac;
        frac = 1.0f;
        for (j = 0; j < 30; j++) {
            if (car_get_flags(j) & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE)) {
                frac -= 0.016666668f;
            }
        }
        car1 = car_get_progress(1);
        lim = enemy_ctrl_formation[body->index].lateral / self->road.road_flat_width;
        ai->lateral = player->rel_xpos / player->road.road_flat_width;
        ai->lateral = CLAMP_LOW_FIRST(ai->lateral, -0.125f, 0.125f);
        ai->lateral += lim;
        if (self->yaw_on_road > 0x400 && self->yaw_on_road < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->yaw_on_road > 0x8000 && self->yaw_on_road < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        if (ai->mode == 17) {
            ai->lateral *= 2.5f;
        }
        ai->lateral = CLAMP_LOW_FIRST(ai->lateral, -0.45f + 0.1f * lim, 0.45f + 0.1f * lim);
        ai->brake = 0.0f;
        if (body->index == 1 || ai->mode != 15) {
            if (player_body->flags & BODY_BOOSTING) {
                ai->accel = 1.3f;
            } else if (self->race_distance - player->race_distance >
                frac * (2.0f * (enemy_ctrl_formation[0].distance - enemy_ctrl_formation[1].distance))) {
                ai->accel = 0.6f;
            } else {
                ai->accel = 0.8f;
            }
        } else if (car_get_flags(1) & (BODY_ENERGY_OUT | BODY_OUT_OF_COURSE)) {
            ai->accel = 1.3f;
            if (PPC_ABS((player->race_distance - self->race_distance)) < 5.0f) {
                ai->lateral = player->rel_xpos / player->road.road_flat_width;
            }
        } else {
            ai->accel = ((car1->race_distance - self->race_distance) -
                            (enemy_ctrl_formation[body->index].distance - enemy_ctrl_formation[1].distance)) /
                5.0f;
        }
        if (ai->accel > 1.3) {
            ai->accel = 1.3f;
        } else if (ai->accel < 0.0f) {
            ai->accel = 0.0f;
            ai->brake = 100.0f * -ai->accel;
        }
        if (car1->race_distance - player->race_distance < frac * (enemy_ctrl_formation[0].distance - enemy_ctrl_formation[1].distance)) {
            body->flags |= BODY_BOOST_PRESSED;
        }
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    }
    case 18:
    case 19: {
        f32 laneOfs;
        car1 = car_get_progress(1);
        laneOfs = enemy_ctrl_formation[body->index].lateral / self->road.road_flat_width;
        ai->lateral = player->rel_xpos / player->road.road_flat_width;
        ai->brake = 0.0f;
        ai->accel = 10.0f + player->race_distance - self->race_distance;
        if (ai->accel > 1.3) {
            ai->accel = 1.3f;
        } else if (ai->accel < 0.0f) {
            if (ai->mode == 19) {
                if (ai->accel > -0.05f) {
                    body->flags |= BODY_SPIN_ATTACK;
                }
                ai->accel = 0.8f;
                if (body->speed > 800.0f) {
                    ai->brake = 1.0f;
                }
            } else {
                reach = 0.95f * car_get_speed(0);
                if (car_get_speed(body->index) > reach && car_get_speed(body->index) > 600.0f) {
                    ai->accel = 0.0f;
                    ai->brake = 100.0f * -ai->accel;
                } else if (ai->accel > -0.1f &&
                    (s32)(((game_rand_seed = game_rand_seed * 0x676A4B6B + 0x33CB) >> 16) & 7) < level * 2 + 1) {
                    body->flags |= BODY_SPIN_ATTACK;
                } else {
                    ai->accel = 0.8f;
                }
            }
            if (car_get_speed(body->index) < 500.0f) {
                ai->accel = 0.8f;
            }
        }
        if (ai->mode == 18 && self->race_distance > car1->race_distance) {
            ai->accel = 0.5f;
            if (body->speed > 500.0f) {
                ai->brake = 1.0f;
            }
        }
        if (PPC_FABS(self->race_distance - player->race_distance) > 10.0) {
            ai->lateral += laneOfs;
        }
        ai->lateral = CLAMP_LOW_FIRST(ai->lateral, -0.4f, 0.4f);
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    }
    case 20:
        near = PPC_FABS(player->race_distance - self->race_distance) < 120.0f - 40.0f * level;
        far = PPC_FABS(player->race_distance - self->race_distance) > 1000.0;
        ai->brake = 0.0f;
        if (near && !(body->flags & (BODY_HIT_WALL | BODY_HIT_CAR))) {
            if (body->speed > 500.0f) {
                ai->brake = 0.5f;
            }
            ai->accel = 0.6f;
            ai->lateral = -0.38f + 0.76f * ((body->index >> 1) & 1);
        } else {
            ai->lateral = -0.225f + 0.15f * (body->index % 4);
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
        saved_kind = body->kind;
        ai->flags &= ~CPU_SCRIPTED;
        ai->flags |= CPU_NO_BOOST;
        body->kind = body->index;
        EnemyControlMain(body);
        body->kind = saved_kind;
        ai->flags &= ~CPU_NO_BOOST;
        body->flags &= ~(BODY_BOOSTING | BODY_BOOST_PRESSED);
        ai->flags |= CPU_SCRIPTED;
        break;
    case 24:
        if (PPC_FABS(self->rel_xpos / self->road.road_flat_width) < 0.35f) {
            ai->accel = 0.25f;
        } else {
            cpu_pedals(ai, 1.0f, 0.0f);
        }
        ai->lateral = -0.38f + 0.76f * ((body->index >> 1) & 1);
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 25: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~CPU_SCRIPTED;
        ai->flags &= ~CPU_WAITS_FOR_START;
        ai->line_slack = 0.0f;
        EnemyControlMain(body);
        ai->accel *= 1.0 + 0.02 * level;
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= CPU_SCRIPTED;
        break;
    }
    case 26: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~CPU_SCRIPTED;
        ai->flags &= ~CPU_WAITS_FOR_START;
        ai->line_slack = 0.0f;
        EnemyControlMain(body);
        ai->accel *= 1.01f + 0.02 * level;
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= CPU_SCRIPTED;
        break;
    }
    case 27: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~CPU_SCRIPTED;
        ai->flags &= ~CPU_WAITS_FOR_START;
        ai->line_slack = 0.0f;
        EnemyControlMain(body);
        ai->accel *= 1.02f + 0.02 * level;
        if (player->race_distance > self->race_distance - 100.0f) {
            ai->accel *= 1.05f;
        }
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= CPU_SCRIPTED;
        break;
    }
    case 28: {
        f32 prev;
        prev = ai->line_slack;
        ai->flags &= ~CPU_SCRIPTED;
        ai->flags &= ~CPU_WAITS_FOR_START;
        ai->line_slack = 0.0f;
        EnemyControlMain(body);
        ai->accel *= 1.03f + 0.02 * level;
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= CPU_SCRIPTED;
        break;
    }
    case 29:
        is_ahead = player->race_distance > self->race_distance;
        race_gap = PPC_FABS(player->race_distance - self->race_distance);
        is_within_50 = race_gap < 50.0;
        is_within_25 = race_gap < 25.0;
        ai->brake = 0.0f;
        if ((is_ahead && !is_within_25) || (!is_ahead && !is_within_50)) {
            saved = ai->line_slack;
            ai->flags &= ~CPU_SCRIPTED;
            ai->line_slack = 0.0f;
            EnemyControlMain(body);
            ai->accel *= 1.1f + 0.05 * level;
            ai->accel = mind(ai->accel, 1.3);
            ai->line_slack = saved;
            ai->flags |= CPU_SCRIPTED;
            break;
        }
        if (body->flags & BODY_SPIN_ATTACK) {
            ai->accel = 1.3f;
            ai->lateral = player->rel_xpos / player->road.road_flat_width;
        } else if (is_ahead) {
            body->flags |= BODY_SPIN_ATTACK;
            ai->accel = 1.3f;
            ai->lateral = player->rel_xpos / player->road.road_flat_width;
        } else if (is_within_50 && !is_within_25) {
            body->flags |= BODY_SPIN_ATTACK;
            ai->accel = 0.8f;
            ai->lateral = player->rel_xpos / player->road.road_flat_width;
        } else {
            ai->accel = 1.3f;
            ai->lateral = -2.0f * player->rel_xpos / player->road.road_flat_width;
        }
        if (self->yaw_on_road > 0x400 && self->yaw_on_road < 0x8000) {
            ai->lateral += 0.1f;
        } else if (self->yaw_on_road > 0x8000 && self->yaw_on_road < 0xFC00) {
            ai->lateral -= 0.1f;
        }
        ai->lateral = CLAMP_LOW_FIRST(ai->lateral, -0.45f, 0.45f);
        enemy_ctrl_steer_to_lateral(ai, self);
        break;
    case 30:
    case 31:
    case 32:
    case 33: {
        f32 prev;
        prev = ai->line_slack;
        saved_kind30 = body->kind;
        is_ahead_or_close = player->race_distance > self->race_distance - 5.0f;
        race_gap = PPC_FABS(player->race_distance - self->race_distance);
        is_within_10 = race_gap < 10.0;
        is_within_5 = race_gap < 5.0;
        cpu_pedals(ai, 0.0f, ai->accel);
        ai->flags &= ~CPU_SCRIPTED;
        ai->flags |= CPU_NO_ATTACKS | CPU_SCRIPT_13;
        body->kind = 6;
        ai->line_slack = 0.0f;
        EnemyControlMain(body);
        body->kind = saved_kind30;
        switch (ai->mode) {
        case 33:
            ai->flags |= CPU_NO_BOOST;
        case 30:
            ai->accel *= 2.0f;
            break;
        case 31:
            ai->accel *= 1.5f;
            break;
        case 32:
            ai->accel *= 0.8f;
            if (body->speed > 800.0f) {
                ai->brake = 1.0f;
            }
            break;
        }
        ai->accel = mind(ai->accel, 1.3);
        ai->line_slack = prev;
        ai->flags |= CPU_SCRIPTED;
        if (is_within_5) {
            body->flags |= BODY_BOOSTING;
        } else if (is_within_10 && ai->mode != 33) {
            ai->lateral = player->rel_xpos / player->road.road_flat_width;
            if (is_ahead_or_close) {
                body->flags |= BODY_BOOSTING | BODY_SIDE_ATTACK;
            } else {
                body->flags |= BODY_SPIN_ATTACK;
            }
            ai->lateral = CLAMP_LOW_FIRST(ai->lateral, -0.45f, 0.45f);
            enemy_ctrl_steer_to_lateral(ai, self);
        }
        if (body->energy < 50.0f) {
            body->flags &= ~BODY_BOOSTING;
        }
        break;
    }
    }
}
/* fzgx:end enemy_ctrl_update_scripted_mode */

/* fzgx:begin enemy_ctrl_steer_to_lateral */
void enemy_ctrl_steer_to_lateral(CpuDriver *ai, CarProgress *progress) {
    f32 v;
    u16 t;

    ai->slide = 10.0f * (ai->lateral - progress->rel_xpos / progress->road.road_flat_width);
    ai->slide = CLAMP_LOW_FIRST(ai->slide, -1.0f, 1.0f);
    t = progress->yaw_on_road;
    if (t <= 0x8000) {
        v = t / 2048.0f;
    } else if (t > 0x8000) {
        v = -(f32)(0x10000 - t) / 2048.0f;
    } else {
        v = 0.0f;
    }
    if ((ai->flags / CPU_IN_FORMATION) & 1) {
        ai->steer = ai->steer + 0.2f * (v - ai->steer);
    } else {
        ai->steer = v;
    }
}
/* fzgx:end enemy_ctrl_steer_to_lateral */

/* fzgx:begin enemy_ctrl_update_formation */
void enemy_ctrl_update_formation(CarBody *machine) {
    CarProgress *racer;
    CarProgress *player;
    CpuDriver *ai;
    f32 offset;
    f32 spacing;

    racer = car_get_progress(machine->index);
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
