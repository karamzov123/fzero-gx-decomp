/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgAurVec;

/* One parameter of a background model animation (its value is in frames). */
typedef struct {
    u8 pad_0[0x4];
    f32 value;
} BgAurParam;

/* Background model object animated by the lights and elevators. */
typedef struct {
    u32 flags;
    u8 pad_4[0xC];
    f32 value;
    u8 pad_14[0x20];
    BgAurParam **params;
    u8 pad_38[0x4];
    u32 unk_3C;
} BgAurObj;

/* Spot light, updated by the shared background light code (fn_1_103090 and friends). */
typedef struct {
    BgAurObj *obj;
    u8 pad_4[0x4];
    u32 flags;
    u8 pad_C[0x20];
    f32 r;
    f32 g;
    f32 b;
    u8 pad_38[0x30];
    u32 active;
    u8 pad_6C[0x40];
} BgAurLight;

/* Elevator stop (fn_1_15176C types 4-8, "ELEV STOP OVER!"): a model object moved along its
 * animation parameters. */
typedef struct {
    f32 pos;
    f32 speed;
    f32 arrived;
    f32 base;
    f32 offset[3];
    f32 step[3];
    f32 step0[3];
    BgAurObj *obj;
    /* set by the registration type of fn_1_15176C */
    u8 type45;
    u8 type6;
    u8 type7;
    u8 type8;
} BgAurElev;

typedef struct {
    s32 setup;
    s32 timer[32];
    s32 light_count;
    BgAurLight lights[32];
    u8 pad_1608[0x21C];
    BgAurElev elevs[64];
    s32 elev_count;
    s32 started;
    s32 wait;
    f32 range45_max;
    f32 range45_min;
    f32 range6_max;
    f32 range6_min;
    f32 time;
    f32 duration;
} BgAurWork;

typedef struct {
    BgAurVec pos;
    u8 pad_C[0x18];
} BgAurPoint;

typedef struct {
    u8 pad_0[0x118];
    s32 unk_118;
} BgAurCamera;

typedef struct {
    u8 pad_0[0x8];
    u32 flags;
    u16 unk_C;
    u8 pad_E[0x2];
    s32 life;
    u8 pad_14[0x6];
    u16 unk_1A;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    u8 pad_28[0x14];
    BgAurVec pos;
    BgAurVec vel;
    u8 pad_54[0xC];
    BgAurVec prev;
    u8 pad_6C[0x1C];
    f32 unk_88;
    f32 unk_8C;
    u8 pad_90[0xE8 - 0x90];
} BgAurParticle;

extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void *memset(void *dst, int value, u32 size);
extern u32 lbl_801A63C0;
extern u32 lbl_801A66A0;
extern f64 lbl_8006D188(s32 angle);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E1B0(BgAurVec *src, BgAurVec *dst);
extern u32 lbl_8006D5F0(BgAurVec *src, BgAurVec *dst, f32 scale);
extern void fn_1_9A508(Obj_1_data_2A7E0 *state);
extern void fn_1_9AD54(void);
extern void fn_1_9AD88(void);
extern u32 fn_1_9D260(void);
extern s16 fn_1_3F0C8(Obj_1_data_2A7E0 *state);
extern s32 fn_1_54E34(BgAurVec *pos, f32 radius);
extern f32 fn_1_A71AC(void);
extern s16 fn_1_58E3C(BgAurParticle *particle);
extern u32 fn_1_58C4(void);
extern void fn_1_5948(u32 index);
extern void fn_1_627C();
extern s16 camera_get_mode(void);
extern u32 fn_1_8627C(s32 index);
extern void fn_1_103090(BgAurLight *light);
extern void fn_1_1030A4(BgAurLight *light);
extern void fn_1_1030D4(BgAurLight *light, u32 arg);
extern void fn_1_103264(BgAurLight *light, u32 arg);

void fn_1_150C8C(BgAurWork *work);
void fn_1_150CEC(BgAurWork *work);
void fn_1_150D3C(BgAurWork *work, u32 arg);
void fn_1_150ED0(BgAurWork *work, u32 arg);
void fn_1_150F30(BgAurWork *work);
void fn_1_150F74(BgAurWork *work);
void fn_1_151054(BgAurWork *work);
void fn_1_151668(BgAurWork *work);
void fn_1_150654(void);
void fn_1_1507C4(BgAurVec *pos, BgAurVec *vel);

void fn_1_150500(void) {
    ((BgAurWork *)lbl_1_data_2A7E0.unk_3C)->setup = 0;
}

void fn_1_150518(void) {
    BgAurWork *work = (BgAurWork *)lbl_1_data_2A7E0.unk_3C;

    work->light_count = 0;
    work->elev_count = 0;
    fn_1_9A508(&lbl_1_data_2A7E0);
    fn_1_150C8C(work);
    fn_1_150F30(work);
    work->setup = 1;
}

void fn_1_150570(void) {
}

void fn_1_150574(void) {
    BgAurWork *work = (BgAurWork *)lbl_1_data_2A7E0.unk_3C;

    fn_1_150CEC(work);
    fn_1_151668(work);
}

void fn_1_1505B4(void) {
    BgAurWork *work;
    u32 result;

    work = (BgAurWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD54();
    result = fn_1_9D260();
    fn_1_150D3C(work, result);
    fn_1_150654();
    fn_1_151054(work);
}

void fn_1_150608(void) {
    BgAurWork *work;
    u32 result;

    work = (BgAurWork *)lbl_1_data_2A7E0.unk_3C;
    fn_1_9AD88();
    result = fn_1_9D260();
    fn_1_150ED0(work, result);
}

void fn_1_150650(void) {
}

void fn_1_150654(void) {
    s32 i;
    BgAurPoint *point;
    BgAurWork *work;
    s32 x;

    work = (BgAurWork *)lbl_1_data_2A7E0.unk_3C;
    if (fn_1_3F0C8(&lbl_1_data_2A7E0) == 40) {
        return;
    }

    point = (BgAurPoint *)lbl_1_bss_3BE0->unk_A8;
    i = 0;
    while (i < (s32)lbl_1_bss_3BE0->unk_A4) {
        u32 n = lbl_801A63C0 * 0x676A4B6B + 0x33CB;

        lbl_801A63C0 = n;
        x = (n >> 16) & 0x7FFF;
        if (x % 70 == 0) {
            u32 m = n * 0x676A4B6B + 0x33CB;

            lbl_801A63C0 = m;
            x = (m >> 16) & 0x7FFF;
            work->timer[i] = (s16)(20.0f + (10.0f * (x / 32767.0f)));
        }
        if (work->timer[i] != 0) {
            work->timer[i] = work->timer[i] - 1;
            {
                BgAurVec down = {0.0f, -1.0f, 0.0f};

                fn_1_1507C4(&point->pos, &down);
            }
        }
        i = i + 1;
        point++;
    }
}

static inline s32 bg_aur_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

static inline f32 bg_aur_randf(void) {
    return bg_aur_rand() / 32767.0f;
}

static inline f32 bg_aur_random_range(f32 base, f32 range) {
    return base + range * bg_aur_randf();
}

static inline void bg_aur_copy_vec(const BgAurVec *src, BgAurVec *dst) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_1_1507C4(BgAurVec *pos, BgAurVec *vel) {
    BgAurVec view;
    BgAurParticle p;
    f32 size;
    f32 t;
    f32 spread;
    u8 i;

    spread = 7.0f;

    lbl_8006DCA4();
    if (fn_1_54E34(pos, 10.0f) == 0) {
        return;
    }
    lbl_8006E1B0(pos, &view);
    if (view.z > -1.1920929e-07f) {
        return;
    }
    size = 2400.0f / (-view.z * fn_1_A71AC());
    if (size < 10.0f) {
        if (lbl_801A66A0 % 3 != 0) {
            return;
        }
    } else if (size < 50.0f) {
        if (lbl_801A66A0 & 1) {
            return;
        }
    }

    memset(&p, 0, sizeof(p));
    p.unk_C = 15;
    p.unk_1A = 0xFFFF;
    p.flags |= 0x1000;
    for (i = 2; i != 0; i--) {
        bg_aur_copy_vec(pos, &p.pos);
        p.life = 0.5f * (60.0f * bg_aur_random_range(0.2f, 0.8f));
        p.prev = p.pos;
        t = 10.0f * bg_aur_random_range(0.7f, 0.3f);
        lbl_8006D5F0(vel, vel, t);
        p.vel.x = vel->x;
        p.vel.y = vel->y;
        p.vel.z = vel->z;
        p.vel.x += spread * (bg_aur_randf() - 0.5);
        p.vel.y += spread * (bg_aur_randf() - 0.5);
        p.vel.z += spread * (bg_aur_randf() - 0.5);
        p.pos.x -= p.vel.x;
        p.pos.y -= p.vel.y;
        p.pos.z -= p.vel.z;
        t = 0.8f + 0.2f * bg_aur_randf();
        p.unk_1C = (255.0f * (0.5f * (1.0f + t))) / 255.0f;
        p.unk_20 = (102.0f * t) / 255.0f;
        p.unk_24 = 0.0f;
        p.unk_88 = 0.0005f * bg_aur_randf();
        p.unk_8C = 0.003f;
        fn_1_58E3C(&p);
    }
}

void fn_1_150C8C(BgAurWork *work) {
    s32 count;
    BgAurLight *light;

    count = work->light_count;
    light = work->lights;
    while (count > 0) {
        light->active = 1;
        fn_1_103090(light);
        count -= 1;
        light += 1;
    }
}

void fn_1_150CEC(BgAurWork *work) {
    s32 count;
    BgAurLight *light;

    count = work->light_count;
    light = work->lights;
    while (count > 0) {
        fn_1_1030A4(light);
        count -= 1;
        light += 1;
    }
}

void fn_1_150D3C(BgAurWork *work, u32 arg) {
    s32 count;
    BgAurLight *light;

    count = work->light_count;
    light = work->lights;
    while (count > 0) {
        if (((light->flags >> 28) & 1) != 0) {
            light->r = 0.65f;
            light->g = 0.75f;
            light->b = 1.0f;
        } else if (((light->flags >> 29) & 1) != 0) {
            light->r = 1.0f;
            light->g = 0.0f;
            light->b = 0.0f;
        } else {
            light->r = PPC_FABS(lbl_8006D188(182.044449f * lbl_801A66A0));
            light->g = PPC_FABS(lbl_8006D188(182.044449f * lbl_801A66A0 * 0.5));
            light->b = PPC_FABS(lbl_8006D188(182.044449f * lbl_801A66A0 * 2.0));
        }
        fn_1_1030D4(light, arg);
        count -= 1;
        light += 1;
    }
}

/* WARNING: compiler-diff device, not original code. Retail .rodata 0xCFC8..0xD028 holds 22
 * literals that no function in the USA or PAL builds reads, between fn_1_150D3C's literals and
 * fn_1_150F74's: code compiled here that the dead-stripping link removed (strip_allow.txt). Its
 * body is unknown; this stub creates the literals in retail order. 15.0f, the third, is the one
 * fn_1_151054 reuses. */
static void bg_aur_stripped(f32 *f, f64 *d) {
    f[0] = 6.0f;
    f[1] = 0.05f;
    f[2] = 15.0f;
    f[3] = 0.1f;
    f[4] = 1.5f;
    f[5] = 2.0f;
    f[6] = 0.4f;
    f[7] = -0.1f;
    f[8] = 30.0f;
    f[9] = 180.0f;
    f[10] = 2.5f;
    f[11] = 0.08f;
    f[12] = -0.2f;
    f[13] = 0.049999997f;
    f[14] = -10.0f;
    f[15] = 0.16666667f;
    d[0] = 307.199951171875;
    d[1] = -0.1;
    f[16] = 9.0f;
    f[17] = 51.0f;
    f[18] = 127.5f;
    f[19] = 191.25f;
}

void fn_1_150ED0(BgAurWork *work, u32 arg) {
    s32 count;
    BgAurLight *light;

    count = work->light_count;
    light = work->lights;
    while (count > 0) {
        fn_1_103264(light, arg);
        count -= 1;
        light += 1;
    }
}

void fn_1_150F30(BgAurWork *work) {
    work->started = 0;
    work->wait = -1;
    fn_1_150F74(work);
    fn_1_151668(work);
}

void fn_1_150F74(BgAurWork *work) {
    BgAurElev *elev;
    u32 *flags;
    s32 i;

    work->range45_max = 12250.0f;
    work->range45_min = 0.0f;
    work->range6_max = 0.0f;
    work->range6_min = -12250.0f;
    work->duration = 300.0f;

    for (i = 0; i < 64; i++) {
        elev = &work->elevs[i];
        flags = &elev->obj->flags;
        if (elev->type45 != 0) {
            elev->pos = work->range45_max;
            elev->speed = 0.0f;
            elev->arrived = 0.0f;
            *flags |= ((u32)1 << 31);
        }
        if (elev->type6 != 0) {
            elev->pos = 0.0f;
            elev->speed = 0.0f;
            elev->arrived = 0.0f;
            elev->base = 0.0f;
        }
        if (elev->type6 != 0 || elev->type7 != 0) {
            elev->offset[0] = 0.0f;
            elev->step[0] = 0.0f;
            elev->offset[1] = 0.0f;
            elev->step[1] = 0.0f;
            elev->offset[2] = 0.0f;
            elev->step[2] = 0.0f;
        }
        if (elev->type8 != 0) {
            *flags &= 0x7FFFFFFF;
        }
    }
}

#define BG_AUR_CLAMP(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))

void fn_1_151054(BgAurWork *work) {
    s32 i;
    s32 count;
    BgAurCamera *camera;

    if (work->started == 0 && work->wait == -1) {
        count = fn_1_58C4();
        if (count == 1) {
            for (i = 0; i < count; i++) {
                fn_1_5948(i);
                {
                    s32 mode = camera_get_mode();
                    if (mode >= 0) {
                        camera = (BgAurCamera *)fn_1_8627C(mode);
                        if (camera != 0 && camera->unk_118 + 1 == 3) {
                            work->wait = 0;
                            break;
                        }
                    }
                }
                fn_1_627C(i);
            }
        }
    }
    if (work->started == 0 && work->wait != -1) {
        work->wait++;
        if (work->wait > 1000) {
            work->started = 1;
            work->wait = -1;
        }
    }
    if (work->started != 0) {
        work->time = BG_AUR_CLAMP(1.0f + work->time, 0.0f, 1000.0f);
    }
    if (work->started != 0) {
        for (i = 0; i < work->elev_count; i++) {
            BgAurElev *elev = &work->elevs[i];
            BgAurObj *obj = elev->obj;
            if (elev->type45 || elev->type6) {
                f32 duration;
                f32 elapsed;
                elapsed = work->time;
                duration = work->duration;
                if (elapsed < duration) {
                    elev->speed = -30.0f * elapsed / duration;
                } else {
                    f32 speed = (-30.0f * elapsed / duration) +
                        (15.0f * (elapsed - duration) / duration);
                    f32 limit = 0.0f;
                    if (elev->type45) {
                        limit = 0.01f * (work->range45_min - elev->pos);
                    } else if (elev->type6) {
                        limit = 0.01f * (work->range6_min - elev->pos);
                    }
                    elev->speed = speed > limit ? speed : limit;
                }
                if (elev->speed > 0.0f || elev->arrived) {
                    elev->speed = 0.0f;
                }
                if (elev->type45) {
                    elev->pos = BG_AUR_CLAMP(elev->speed + elev->pos, work->range45_min, work->range45_max);
                    if (elev->pos == work->range45_min) {
                        elev->arrived = 1.0f;
                    }
                } else if (elev->type6) {
                    elev->pos = BG_AUR_CLAMP(elev->speed + elev->pos, work->range6_min, work->range6_max);
                    if (elev->pos == work->range6_min) {
                        elev->arrived = 1.0f;
                    }
                }
            }
            if (elev->type6 || elev->type7) {
                if (elev->type6) {
                    s32 axis;
                    f32 zero;
                    zero = 0.0f;
                    for (axis = 0; axis < 3; axis++) {
                        f32 elapsed = work->time;
                        f32 duration = work->duration;
                        if (elapsed < duration) {
                            f32 initial = elev->step0[axis];
                            elapsed = initial * elapsed;
                            elapsed /= duration;
                            elapsed = initial - elapsed;
                            elev->step[axis] = elapsed;
                        } else {
                            elev->step[axis] = zero;
                        }
                    }
                }
                if (elev->type7) {
                    s32 axis;
                    f32 zero;
                    f32 factor = 0.9f;
                    zero = 0.0f;
                    for (axis = 0; axis < 3; axis++) {
                        f32 duration = work->duration;
                        if (factor * work->time < duration) {
                            elev->step[axis] = elev->step0[axis];
                        } else {
                            f32 initial = elev->step0[axis];
                            f32 value = initial - initial * (factor * work->time - duration) / duration;
                            elev->step[axis] = (zero > value) ? zero : value;
                        }
                    }
                }
                {
                    s32 axis;
                    f32 scale = 60.0f;
                    elev->offset[0] += elev->step[0];
                    elev->offset[1] += elev->step[1];
                    elev->offset[2] += elev->step[2];
                    for (axis = 0; axis < 3; axis++) {
                        if (obj->params != NULL && obj->params[axis] != NULL) {
                            obj->params[axis]->value = scale * elev->offset[axis] / lbl_1_data_2A7E0.unk_1C[0];
                        }
                    }
                }
            }
            if (elev->type45) {
                obj->flags &= 0x7FFFFFFF;
            }
            if (elev->type8) {
                obj->flags |= 0x80000000;
            }
        }
    }
    for (i = 0; i < work->elev_count; i++) {}
    for (i = 0; i < work->elev_count; i++) {
        BgAurElev *elev = &work->elevs[i];
        BgAurObj *obj = elev->obj;
        if (elev->type45 || elev->type6) {
            obj->value = elev->base + elev->pos;
        }
    }
}

void fn_1_151668(BgAurWork *work) {
    s32 i;
    s32 j;

    work->started = 0;
    work->wait = -1;
    for (i = 0; i < work->elev_count; i++) {
        BgAurElev *elev = &work->elevs[i];
        BgAurObj *obj = elev->obj;

        if (elev->type45 != 0) {
            obj->value = elev->base;
            obj->flags |= (u32)1 << 31;
        }
        if (elev->type6 != 0 || elev->type7 != 0) {
            f32 scale = 60.0f;
            for (j = 0; j < 3; j++) {
                if (obj->params != NULL && obj->params[j] != NULL) {
                    obj->params[j]->value = scale * elev->step0[j];
                }
            }
        }
        if (elev->type8 != 0) {
            obj->flags &= ~((u32)1 << 31);
        }
    }
}

int fn_1_151764(void) {
    return 1;
}

s32 fn_1_15176C(s32 type, BgAurObj *obj) {
    BgAurWork *work;
    BgAurElev *elev;

    if (obj == NULL) {
        return 1;
    }
    work = (BgAurWork *)lbl_1_data_2A7E0.unk_3C;
    switch (type) {
    case 0:
        work->lights[work->light_count].flags |= 0x40000000;
        work->lights[work->light_count].flags |= 0x10000000;
        work->lights[work->light_count].obj = obj;
        work->light_count++;
        if (work->light_count >= 32) {
            OSPanic("bg_aur.c", 0x542, "SPOT LIGHT OVER!");
        }
        break;
    case 1:
        work->lights[work->light_count].flags |= 0x40000000;
        work->lights[work->light_count].flags |= 0x20000000;
        work->lights[work->light_count].obj = obj;
        work->light_count++;
        if (work->light_count >= 32) {
            OSPanic("bg_aur.c", 0x549, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        work->lights[work->light_count].flags |= 0x40000000;
        work->lights[work->light_count].flags |= 0x10000000;
        work->lights[work->light_count].flags |= 0x08000000;
        work->lights[work->light_count].obj = obj;
        work->light_count++;
        if (work->light_count >= 32) {
            OSPanic("bg_aur.c", 0x551, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        work->lights[work->light_count].flags |= 0x40000000;
        work->lights[work->light_count].flags |= 0x20000000;
        work->lights[work->light_count].flags |= 0x08000000;
        work->lights[work->light_count].obj = obj;
        work->light_count++;
        if (work->light_count >= 32) {
            OSPanic("bg_aur.c", 0x559, "SPOT LIGHT OVER!");
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        elev = &work->elevs[work->elev_count];
        obj->unk_3C = 0;
        elev->obj = obj;
        if (type == 4 || type == 5) {
            elev->type45 = 1;
        } else if (type == 6) {
            elev->type6 = 1;
        } else if (type == 7) {
            elev->type7 = 1;
        } else if (type == 8) {
            elev->type8 = 1;
        }
        if (work->setup == 0) {
            s32 i;
            elev->base = obj->value;
            /* frame counts -> seconds */
            for (i = 0; i < 3; i++) {
                if (obj->params != NULL && obj->params[i] != NULL) {
                    elev->step0[i] = obj->params[i]->value / 60.0f;
                }
            }
        }
        work->elev_count++;
        if (work->elev_count >= 64) {
            OSPanic("bg_aur.c", 0x57F, "ELEV STOP OVER! in bg_aur.c");
        }
        break;
    }
    return 1;
}
