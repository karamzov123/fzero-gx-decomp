/* Previously matched Japan/PAL units of sound.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84(void *arg);
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_1_46B4(u32, void *, void *, u32);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void fn_80026FE0(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern void ARInit(u8 *arg0, int arg1);
extern void ARQInit(void);
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *, s32, s32);
extern void fn_1_A0680(void);
extern void fn_80067898(u32);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s32 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[62];
extern void fn_80067344(s32, s32, u32, s32);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s32 fn_1_86690(s32 value);
extern const u32 lbl_1_rodata_4820[41];
extern int fn_8004C658(u32 obj);
extern int fn_8004BBCC(u32 obj);
extern void ADXT_Pause(u32 obj, int arg);
extern int fn_1_3FC38(void);

extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_80008BEC(void *, s32, s32);
extern s32 fn_1_86690(s32 value);
extern void fn_80067344(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern void fn_80067898(u32 value);
extern const u32 lbl_1_rodata_4820[41];

extern void *lbl_801A6410;
extern void *fn_80008E84();
extern void fn_1_44A4(void);

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84();
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_80063094(s32 arg0, void *arg1, s32 arg2);
extern void fn_80065D70(int);

/* fzgx:begin fn_1_A2D84 */
void fn_1_A2D84(u32 arg0) {
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}
/* fzgx:end fn_1_A2D84 */

/* fzgx:begin fn_1_A2DC4 */
void fn_1_A2DC4(u32 arg0) {
    if (lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}
/* fzgx:end fn_1_A2DC4 */

/* fzgx:begin fn_1_A2E5C noprologue */
#include "types.h"

typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xE0];
    u8 unk_82C;
} SoundState;

typedef struct {
    u8 unk_0[0x3A0];
    void *unk_3A0;
} SoundObject;

typedef struct {
    u8 unk_0[0x6C0];
    s16 unk_6C0;
} SoundData;

extern SoundState lbl_1_bss_6EA98;

extern s32 fn_1_3F864(void);
extern s8 fn_1_86690(s8 arg0);
extern SoundObject *fn_1_86854(s8 arg0);
extern void fn_1_14E9E4(s16 arg0, void *arg1);
extern void fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80067898(u32 arg0);

extern u32 lbl_1_rodata_451C[5];
extern u32 lbl_1_rodata_4478[41];

void fn_1_A2E5C(s32 arg0, s32 arg1) {
    SoundState *state = &lbl_1_bss_6EA98;
    s16 local[8];
    u8 *entry;
    s8 i;

    if (fn_1_3F864() != 0) {
        entry = &state->unk_74C[0];
        i = 0;
        while (i < (s8)state->unk_82C) {
            if (arg0 == entry[1] && entry[2] != 0) {
                fn_80067344(1, 0x10, 0xB0270000, entry[2]);
                if (arg1 != 0) {
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(0xA9090B00);
                    }
                } else if (fn_1_86690(arg0) > 0x28) {
                    SoundData *data;
                    u32 snd;
                    s16 half;
                    data = (SoundData *)fn_1_86854(fn_1_86690(arg0))->unk_3A0;
                    fn_1_14E9E4(data->unk_6C0, local);
                    half = (local[4] >> 1);
                    snd = lbl_1_rodata_451C[half];
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(snd);
                    }
                } else {
                    u32 snd = lbl_1_rodata_4478[fn_1_86690(arg0)];
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(snd);
                    }
                }
            }
            entry += 0x14;
            i++;
        }
    }
}
/* fzgx:end fn_1_A2E5C */

/* fzgx:begin fn_1_A31E4 noprologue */
#include "types.h"

extern const struct fn_1_A31E4_lbl_1_rodata_4540_pool {
    f32 unk_0;
} lbl_1_rodata_4540;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3[7];
    u8 unk_A;
    u8 unk_B[9];
} SoundEntry;

typedef struct {
    u8 unk_0[0x1C];
    u32 unk_1C;
    s8 unk_20[0x720];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    SoundEntry unk_74C[4];
    u8 unk_79C[0xC];
    s8 unk_7A8;
    s8 unk_7A9;
} SoundState;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
    u8 pad[5];
} BssA88;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
} BssCC0;

extern SoundState lbl_1_bss_6EA98;
extern BssA88 lbl_1_bss_A88[4];
extern BssCC0 lbl_1_bss_CC0[152];

extern s32 fn_1_3F864(void);
extern s32 fn_1_3F854(void);
extern u32 fn_1_864E8(s32 arg0);
extern u32 fn_1_86514(s32 arg0);
extern f32 fn_1_8652C(s32 arg0);
extern s16 fn_1_3F0C8(void);
extern void fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80067898(u32 arg0);

void fn_1_A31E4(void) {
    SoundState *state = &lbl_1_bss_6EA98;
    SoundEntry *tbl;
    s32 n;
    s32 count = 0;
    u8 count2;
    s32 id;
    u32 flags;
    f32 f;
    s32 i;
    count2 = 0;

    if (fn_1_3F864() != 0) {
        n = fn_1_3F854();
        tbl = state->unk_74C;
        for (i = 0; i < n; i++) {
            id = tbl[i].unk_1;
            flags = fn_1_864E8(id);
            if (id != 0xFF && !(flags & 0x280)) {
                if ((fn_1_86514(id) >> 27) & 1) {
                    if (!(state->unk_1C & 0x20)) {
                        fn_80067344(1, 7, 0xB0070000, tbl[i].unk_A);
                    }
                    count++;
                }
                if (lbl_1_bss_A88[i].b4) {
                    count2++;
                }
                f = fn_1_8652C(id);
                if (lbl_1_bss_CC0[i].b4 && f > lbl_1_rodata_4540.unk_0 && fn_1_3F0C8() != 0x28) {
                    fn_80067344(1, 0x10, 0xB0270000, tbl[i].unk_2);
                    if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                        fn_80067898(0xA9091500);
                    }
                }
            }
        }
        if (state->unk_7A8 < (u8)count) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9090C00);
            }
        } else if (state->unk_7A8 > (u8)count && (u8)count == 0) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9090D00);
            }
        }
        if (state->unk_7A9 > count2 && count2 == 0) {
            if (state->unk_740 == 0 && state->unk_744 <= 0x2D) {
                fn_80067898(0xA9091600);
            }
        }
        state->unk_7A8 = count;
        state->unk_7A9 = count2;
    }
}
/* fzgx:end fn_1_A31E4 */

/* fzgx:begin fn_1_A358C noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84(void *arg);
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_1_46B4(u32, void *, void *, u32);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void fn_80026FE0(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern void ARInit(u8 *arg0, int arg1);
extern void ARQInit(void);
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *, s32, s32);
extern void fn_1_A0680(void);
extern void fn_80067898(u32);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s32 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[62];
extern void fn_80067344(s32, s32, u32, s32);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s32 fn_1_86690(s32 value);
extern const u32 lbl_1_rodata_4820[41];
extern int fn_8004C658(u32 obj);
extern int fn_8004BBCC(u32 obj);
extern void ADXT_Pause(u32 obj, int arg);
extern int fn_1_3FC38(void);

extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_80008BEC(void *, s32, s32);
extern s32 fn_1_86690(s32 value);
extern void fn_80067344(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern void fn_80067898(u32 value);
extern const u32 lbl_1_rodata_4820[41];

extern void *lbl_801A6410;
extern void *fn_80008E84();
extern void fn_1_44A4(void);

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84();
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_80063094(s32 arg0, void *arg1, s32 arg2);
extern void fn_80065D70(int);

extern u32 lbl_1_bss_6EA98;
extern s32 fn_1_3F864(void);
extern u32 fn_1_864E8(s32 arg0);
extern void fn_80067898(u32 arg0);
void fn_1_A358C(u32 arg0) {
    u8* base = (u8*)&lbl_1_bss_6EA98;
    u8* entry;
    u32* flags;
    s32 id = arg0;
    s32 i;
    if (fn_1_3F864() != 0) {
        entry = base + 0x74C;
        flags = (u32*)(base + 0x830);
        i = 0;
        while (i < (s8)base[0x82C]) {
            if (id == entry[1] && entry[2] != 0 && (fn_1_864E8(id) & 0x400) != 0 &&
                (*flags & 0x400) == 0 && base[0x740] == 0 && *(u32*)(base + 0x744) <= 0x2D) {
                fn_80067898(0xA9091000);
            }
            entry += 0x14;
            flags++;
            i++;
        }
    }
}
/* fzgx:end fn_1_A358C */

/* fzgx:begin fn_1_A3D5C noprologue */
#include "ppc_intrinsics.h"
#include "types.h"
#include "dolphin/os/OSFastCast.h"

typedef struct {
    f32 x, y, z;
} SndVec;

extern s16 camera_get_mode(void);
extern void fn_1_862D4(void *, SndVec *);
extern s32 fn_1_5910(void);
extern void fn_1_681C(u32, SndVec *);
extern f32 fn_1_8652C(void *);
extern s32 fn_1_58C4(void);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E1B0(SndVec *, SndVec *);
extern void fn_8006EF10(void *, s16 *, s16 *);
extern f32 lbl_8006D188(s32);
extern u32 OSGetSoundMode(void);

#pragma pool_data off

#define ABS(x) PPC_ABS(x)
#define SQ(x) ((x) * (x))
static inline f32 CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

u8 fn_1_A3D5C(void *obj, s8 *pan, s8 *span, u8 *vol) {
    s32 other;
    f32 distSq;
    f32 fade;
    f32 level;
    f32 balance;
    f32 t;
    u8 ret;
    SndVec local;
    SndVec pos;
    SndVec cam;
    s16 pitch;
    s16 yaw;

    other = camera_get_mode();
    fn_1_862D4(obj, &pos);
    fn_1_681C((u8)fn_1_5910(), &cam);
    {
        f32 dz, dy, dx;
        /* load-then-subtract keeps each load in its difference's register (retail: fsubs f3, f3, f0) */
        dx = cam.x;
        dx -= pos.x;
        dy = cam.y;
        dy -= pos.y;
        dz = cam.z;
        dz -= pos.z;
        distSq = dx * dx;
        distSq += dy * dy;
        distSq += dz * dz;
    }
    if (distSq > 90000.0f) {
        *pan = 0;
        *span = 0;
        *vol = 0;
        return 0;
    }

    lbl_8006DCA4();
    lbl_8006E1B0(&pos, &local);
    fn_8006EF10(&local, &pitch, &yaw);

    balance = fn_1_8652C(obj);
    if (other != -1) {
        t = 0.001f * (balance - fn_1_8652C((void *)other));
        t = (t < -1.0f) ? -1.0f : ((t > 1.0f) ? 1.0f : t);
        if (t < 0.0f) {
            balance = 1.0f - lbl_8006D188((s16)(0.5f * (32768.0f * -t)));
        } else {
            balance = 1.0f + lbl_8006D188((s16)(0.5f * (32768.0f * t)));
        }
    } else {
        balance = 1.0f;
    }

    level = 0.5f * (32768.0f * (distSq / 90000.0f));
    level = lbl_8006D188((s16)(__OSf32tou16(level) + 0x4000));
    level = CLAMP(127.0f * (balance * (level * level)), 0.0f, 127.0f);
    fade = 127.0f * CLAMP(1.0f - distSq / 5625.0f, 0.0f, 1.0f);

    switch (fn_1_58C4()) {
    case 1:
        break;
    case 2:
        level *= 0.9f;
        fade *= 0.9f;
        break;
    case 3:
        level *= 0.85f;
        fade *= 0.85f;
        break;
    case 4:
        level *= 0.8f;
        fade *= 0.8f;
        break;
    }

    ret = __OSf32tou8(level);
    *vol = __OSf32tou8(fade);

    if (ABS(yaw) < 0x4000) {
        *pan = (s8)(0.0039f * (f32)(-yaw));
    } else if (yaw > 0) {
        *pan = (s8)(0.0039f * (f32)(-(0x8000 - yaw)));
    } else {
        *pan = (s8)(0.0039f * (f32)(-(-0x8000 - yaw)));
    }
    *span = (s8)(0.0039 * (ABS(yaw) - 0x4000));

    *pan = (*pan < -64) ? -64 : ((*pan > 63) ? 63 : *pan);
    *span = (*span < -64) ? -64 : ((*span > 63) ? 63 : *span);

    if (OSGetSoundMode() == 0) {
        *pan = 0;
    }
    return ret;
}
#pragma pool_data reset
/* fzgx:end fn_1_A3D5C */

/* fzgx:begin fn_1_A47F4 noprologue */
#include "ppc_intrinsics.h"
#include "types.h"
#include "game/vec3.h"
#include "dolphin/os/OSFastCast.h"
#include "mathutil_vec_distance_sq.h"

typedef struct {
    u8 flags;
    u8 id;
    u8 pad2[0xE];
    f32 pitch;
} SndSlot;

extern SndSlot lbl_1_bss_6F1E4[];

extern void fn_1_862D4(u8, Vec3 *);
extern void fn_1_8658C(u8, Vec3 *);
extern f32 fn_1_8652C(u8);
extern void fn_1_681C(u32, Vec3 *);
extern void fn_1_6898(u32, Vec3 *);
extern s16 camera_get_mode(void);
extern s32 camera_get_state(void);
extern f32 lbl_8006D0B4(f32);


#pragma pool_data off

static inline f32 CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}


void fn_1_A47F4(s32 index, u8 vol, u32 player, s8 *pitch, s8 *fine) {
    s32 closer;
    s32 faster;
    u8 id;
    s32 mode;
    s32 state;
    f32 speed;
    f32 bend;
    f32 scale;
    f32 d0;
    f32 d1;
    f32 base;
    f32 dist;
    f32 rel;
    Vec3 pos;
    Vec3 next;
    Vec3 cam;
    Vec3 eye;

    id = lbl_1_bss_6F1E4[index].id;
    fn_1_862D4(id, &pos);
    fn_1_8658C(id, &next);
    speed = fn_1_8652C(id);
    fn_1_681C(player, &cam);
    fn_1_6898(player, &eye);

    dist = 216.0 * lbl_8006D0B4(mathutil_vec_distance_sq(&cam, &eye));
    d1 = mathutil_vec_distance_sq(&next, &eye);
    d0 = mathutil_vec_distance_sq(&pos, &cam);
    if (d0 <= d1) {
        closer = 1;
    } else {
        closer = 0;
    }
    if (dist > speed) {
        faster = 1;
    } else {
        faster = 0;
    }
    base = 1.7322835f * __OSu8tof32(&vol);
    base = 220.0f + base;
    rel = dist - speed;
    if (speed >= 1025.0f) {
        speed = 1025.0f;
    }
    if (dist >= 925.0f) {
        dist = 925.0f;
    }
    speed = 1225.0f - speed;
    dist = 1225.0f - dist;

    mode = camera_get_mode();
    state = camera_get_state();
    if (mode == id && (s8)state != 9) {
        scale = 1.0f;
    } else if (faster) {
        scale = 1.0f;
    } else {
        rel = PPC_FABS(rel);
        if (rel > 50.0f) {
            scale = 50.0f / rel;
        } else {
            scale = 1.0f;
        }
    }
    bend = base * (dist / (speed * scale));
    bend = (bend - base) / 1.0594631;
    bend = 0.01f * bend;
    bend = CLAMP(bend, -3.0f, 32.0f);
    if (closer | (lbl_1_bss_6F1E4[index].flags & 1)) {
        lbl_1_bss_6F1E4[index].pitch = bend;
    } else {
        bend = lbl_1_bss_6F1E4[index].pitch;
        bend -= 1.0f;
        bend = CLAMP(bend, -3.0f, 32.0f);
        lbl_1_bss_6F1E4[index].pitch = bend;
    }
    *pitch = __OSf32tos8(bend);
    bend = (bend - __OSs8tof32(pitch)) / 0.015625f;
    *fine = __OSf32tos8(bend);
    *pitch = (*pitch < -3) ? -3 : ((*pitch > 32) ? 32 : *pitch);
    *fine = (*fine < -64) ? -64 : ((*fine > 63) ? 63 : *fine);
}
#pragma pool_data reset
/* fzgx:end fn_1_A47F4 */

/* fzgx:begin fn_1_A59AC noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84(void *arg);
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_1_46B4(u32, void *, void *, u32);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void fn_80026FE0(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern void ARInit(u8 *arg0, int arg1);
extern void ARQInit(void);
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *, s32, s32);
extern void fn_1_A0680(void);
extern void fn_80067898(u32);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s32 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[62];
extern void fn_80067344(s32, s32, u32, s32);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s32 fn_1_86690(s32 value);
extern const u32 lbl_1_rodata_4820[41];
extern int fn_8004C658(u32 obj);
extern int fn_8004BBCC(u32 obj);
extern void ADXT_Pause(u32 obj, int arg);
extern int fn_1_3FC38(void);

extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_80008BEC(void *, s32, s32);
extern s32 fn_1_86690(s32 value);
extern void fn_80067344(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern void fn_80067898(u32 value);
extern const u32 lbl_1_rodata_4820[41];

extern void *lbl_801A6410;
extern void *fn_80008E84();
extern void fn_1_44A4(void);

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84();
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_80063094(s32 arg0, void *arg1, s32 arg2);
extern void fn_80065D70(int);

// Updates active sound handles and emits the sound-system notification when enabled.
void fn_1_A59AC(void) {
    u8 *sound = (u8 *)&lbl_1_bss_6EA98;

    if (*(u32 *)(sound + 0x38) != 0) {
        if (*(u32 *)(*(u32 *)(sound + 0x38)) != 0 &&
            fn_8004C658(*(u32 *)(*(u32 *)(sound + 0x38))) == 3 &&
            fn_8004BBCC(*(u32 *)(*(u32 *)(sound + 0x38))) != 0) {
            ADXT_Pause(*(u32 *)(*(u32 *)(sound + 0x38)), 0);
        }

        if (fn_1_3FC38() == 0 || *(sound + 0x749) == 0) {
            if (*(u32 *)(*(u32 *)(sound + 0x38) + 4) != 0 &&
                fn_8004C658(*(u32 *)(*(u32 *)(sound + 0x38) + 4)) == 3 &&
                fn_8004BBCC(*(u32 *)(*(u32 *)(sound + 0x38) + 4)) != 0) {
                ADXT_Pause(*(u32 *)(*(u32 *)(sound + 0x38) + 4), 0);
            }
        }

        if (fn_1_3FC38() != 0 && *(sound + 0x2e) != 0) {
            fn_800674FC(0, 0xA0030000, 0);
        }
    }
}
/* fzgx:end fn_1_A59AC */

/* fzgx:begin fn_1_A5AA0 noprologue */
#include "types.h"
#include "rel/main_rel/sound.h"

extern u32 lbl_1_bss_6F5C0;
extern u8 lbl_1_bss_6F5C4[44];
extern u8 *lbl_801A6410;

extern s32 fn_1_45D0(void *, u32, const char *, u32);
extern s32 fn_80006B70(const char *, void *);
extern void *fn_80006DE8(void *);
extern u32 fn_80006D1C(void *, u32, s32, u32);
extern void fn_80006CE4(void *);
extern s32 fn_80009CD4(void *, u32, const char *, u32);
extern void OSReport(const char *, ...);
extern void OSPanic(const char *, int, const char *, ...);
extern void OSLink(void *, void *);
extern void OSLinkFixed(void *, void *);

typedef struct Fn1A5AA0Section {
    u8 pad_0[0x20];
    u32 unk20;
    u8 pad_24[0x10];
    void (*unk34)(void);
    u8 pad_38[0x10];
    u32 unk48;
} Fn1A5AA0Section;

typedef struct Fn1A5AA0Object {
    void *unk0;
    void *unk4;
} Fn1A5AA0Object;

void fn_1_A5AA0(const char *arg0, Fn1A5AA0Object *arg1) {
    u8 *p = (u8 *)&lbl_1_data_33FF0;
    u32 buf[18];
    u32 count;
    s32 flag;
    u32 avail;
    u32 link;
    Fn1A5AA0Section *s;
    u32 sz;
    void *b;

    if ((s32)lbl_1_bss_6F5C0 >= 10) {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)(p + 0x150), 0x3b, (const char *)(p + 0x160));
    }

    count = lbl_1_bss_6F5C0;
    lbl_1_bss_6F5C0 = count + 1;
    *(u32 *)((u8 *)&lbl_1_bss_6F5C4 + (count << 2)) = (u32)arg1;
    arg1->unk0 = 0;
    arg1->unk4 = 0;

    if (fn_80006B70(arg0, buf) != 0) {
        avail = ((u32)fn_80006DE8(buf) + 0x1f) & ~0x1f;
        flag = avail;
        arg1->unk0 = (void *)fn_1_45D0(lbl_801A6410, avail, (const char *)(p + 0x150), 0x48);
        flag = fn_80006D1C(buf, (u32)arg1->unk0, flag, 0);
        fn_80006CE4(buf);

        if (flag != 0) {
            s = (Fn1A5AA0Section *)arg1->unk0;
            link = ((((0x1f) + ((u32)s)) + s->unk48)) & ~0x1f;
            sz = (link + s->unk20) - (u32)s;

            if (sz > avail) {
                flag = fn_80009CD4(s, sz, (const char *)(p + 0x150), 0x55);
                if (flag == 0) {
                    b = (void *)fn_1_45D0(lbl_801A6410, ((Fn1A5AA0Section *)arg1->unk0)->unk20, (const char *)(p + 0x150), 0x58);
                    arg1->unk4 = b;
                    link = (u32)b;
                }
            }

            if (flag != 0) {
                OSLinkFixed(arg1->unk0, (void *)link);
            } else {
                OSLink(arg1->unk0, (void *)link);
            }

            ((Fn1A5AA0Section *)arg1->unk0)->unk34();
        } else {
            OSReport((const char *)(p + 0x148), arg0);
            OSPanic((const char *)(p + 0x150), 0x64, (const char *)(p + 0x17c));
        }
    } else {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)(p + 0x150), 0x69, (const char *)(p + 0x190));
    }
}
/* fzgx:end fn_1_A5AA0 */

/* fzgx:begin fn_1_A33F0 noprologue */
#include "types.h"

typedef struct {
    u8 unk_0;
    u8 unk_1;
} CounterEntry;

typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xA4];
    CounterEntry unk_7F0[0x800];
} SoundState;

extern SoundState lbl_1_bss_6EA98;
extern s32 fn_1_3F864(void);
extern void fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80067898(u32 arg0);
extern const f32 lbl_1_rodata_4544;
extern const f32 lbl_1_rodata_4548;

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 4 disassembly lines (sound/fn_1_A33F0.c) */
#pragma opt_propagation off
void fn_1_A33F0(s32 arg0, f32 arg1) {
    SoundState *st = (SoundState *)&lbl_1_bss_6EA98;
    u8 *row;
    u8 *entry;
    u8 *counter_entry;
    s32 off;
    s8 i;
    s8 count;

    count = 0;
    if (fn_1_3F864() == 0) {
        return;
    }

    off = arg0 * 2;
    counter_entry = (u8 *)&st->unk_7F0[0];
    counter_entry += off;
    row = &st->unk_74C[0];
    entry = counter_entry + 1;
    i = 0;
    while (i < *(s8 *)((u8 *)st + 0x82C)) {
        if (arg0 == ((1)[row])) {
            if (count > 2) {
                return;
            }
            if (((2)[row]) != 0) {
                if ((s8)((0)[counter_entry]) == 0) {
                    fn_80067344(1, 0x10, 0xB0270000, ((2)[row]));
                    if (arg1 <= lbl_1_rodata_4544) {
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090200);
                        }
                    } else if (arg1 <= lbl_1_rodata_4548) {
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090200);
                        }
                    } else {
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090600);
                        }
                    }
                    count++;
                }
            }
            counter_entry[0]++;
            entry[0] = 0;
            if ((s8)((0)[counter_entry]) > 6) {
                counter_entry[0] = 0;
            }
        }
        row += 0x14;
        i++;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_A33F0 */

/* fzgx:begin fn_1_A3A1C noprologue */
#include "types.h"

typedef struct {
    u8 unk_0;
    u8 unk_1;
} CounterEntry;

typedef struct {
    u8 unk_0[0x740];
    u8 unk_740;
    u8 unk_741[3];
    u32 unk_744;
    u8 unk_748[4];
    u8 unk_74C[0xE0];
    s8 unk_82C;
    u8 pad_82D[0xA3];
    CounterEntry unk_8D0[0x100]; /* per-sound {busy count, idle count} */
} SoundState;

extern SoundState lbl_1_bss_6EA98;
extern u32 fn_1_864E8(s32 arg0);
extern f32 fn_1_8652C(s32 arg0);
extern const f32 lbl_1_rodata_454C;
extern void fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80067898(u32 arg0);
/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 38 disassembly lines (sound/fn_1_A3A1C.c) */
#pragma opt_propagation off /* as the other sound.c blocks */
void fn_1_A3A1C(void) {
    SoundState *st = (SoundState *)&lbl_1_bss_6EA98;
    u8 *row;
    s8 i;
    s32 id;
    u8 *pair;
    u8 *slot;
    u32 flags;
    s32 off;
    u8 volume;
    s32 level;

    row = &st->unk_74C[0];
    i = 0;
    while (i < *(s8 *)((u8 *)st + 0x82C)) {
        id = row[1];
        flags = fn_1_864E8(id);
        if ((flags & 0x10) && fn_1_8652C(id) > lbl_1_rodata_454C) {
            volume = row[2];
            if (volume != 0) {
                off = id * 2;
                slot = (u8 *)&st->unk_8D0[0];
                if ((s8)slot[off] == 0) {
                    if (flags & 0x200) {
                        fn_80067344(1, 0x10, 0xB0270000, volume);
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090700);
                        }
                    } else {
                        level = volume + 50;
                        level = level < 1 ? 1 : level > 127 ? 127 : level;
                        fn_80067344(1, 0x10, 0xB0270000, (u8)level);
                        if (st->unk_740 == 0 && st->unk_744 <= 0x2D) {
                            fn_80067898(0xA9090800);
                        }
                    }
                }
            }
            off = id * 2;
            slot = (u8 *)&st->unk_8D0[0];
            slot += off;
            slot[0]++;
            slot[1] = 0;
            if ((s8)slot[0] > 6) {
                slot[0] = 0;
            }
        } else {
            off = id * 2;
            pair = (u8 *)&st->unk_8D0[0];
            pair += off;
            slot = pair + 1;
            slot[0]++;
            if ((s8)slot[0] > 60) {
                pair[0] = 0;
                slot[0] = 60;
            }
        }
        row += 0x14;
        i++;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_A3A1C */

/* fzgx:begin fn_1_A4BC8 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84(void *arg);
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_1_46B4(u32, void *, void *, u32);
extern s8 lbl_1_bss_6EAA6;
extern u8 lbl_1_bss_6EAA4;
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void fn_80026FE0(void);
extern u8 lbl_1_bss_6EAA8[8];
extern u8 lbl_1_bss_6EAB0;
extern void ARInit(u8 *arg0, int arg1);
extern void ARQInit(void);
extern u8 lbl_1_bss_6F1E1;
extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *, s32, s32);
extern void fn_1_A0680(void);
extern void fn_80067898(u32);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s32 camera_get_mode(void);
extern u8 lbl_1_bss_6F2D8[62];
extern void fn_80067344(s32, s32, u32, s32);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern u32 lbl_1_rodata_45D0[];
extern u32 lbl_1_rodata_4718[];
extern u32 lbl_1_rodata_4730[];
extern u32 lbl_1_rodata_47A8[];
extern u8 lbl_1_bss_6F41C[260];
extern s32 fn_1_86690(s32 value);
extern const u32 lbl_1_rodata_4820[41];
extern int fn_8004C658(u32 obj);
extern int fn_8004BBCC(u32 obj);
extern void ADXT_Pause(u32 obj, int arg);
extern int fn_1_3FC38(void);

extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_80008BEC(void *, s32, s32);
extern s32 fn_1_86690(s32 value);
extern void fn_80067344(s32 arg0, s32 arg1, u32 arg2, s32 arg3);
extern void fn_80067898(u32 value);
extern const u32 lbl_1_rodata_4820[41];

extern void *lbl_801A6410;
extern void *fn_80008E84();
extern void fn_1_44A4(void);

extern void *lbl_801A6410;
extern void fn_1_44A4(void);
extern void *fn_80008E84();
extern u32 fn_1_45D0(void *arg0, void *arg1, u32 *arg2, int arg3);
extern void fn_80063094(s32 arg0, void *arg1, s32 arg2);
extern void fn_80065D70(int);

extern u32 fn_1_864E8(s32 arg0);
extern void *fn_1_86254(s32 index);

typedef struct {
    u8 pad[0x10C];
    s32 field_10C;
    s32 field_110;
} FnA4BC8State;

void fn_1_A4BC8(u32 arg0, void *arg1, FnA4BC8State *state) {
    u32 flags;

    flags = fn_1_864E8(arg0);
    fn_1_86254(arg0);

    if (!(flags & 0x00010880)) {
        if (state->field_10C && state->field_110 &&
            !(lbl_1_bss_6F1D8) && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9061800);
        }

        if ((flags & 0x00040000) &&
            !(lbl_1_bss_6F1D8) && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9092000);
        }
    }
}
/* fzgx:end fn_1_A4BC8 */

/* fzgx:begin fn_1_A4C9C noprologue */
void fn_1_A4C9C(s32 index, u8 value) {
    s16 mode;

    mode = camera_get_mode();
    if (value == lbl_1_bss_6F2D8[index * 2]) {
        return;
    }

    fn_80067344(1, 2, 0xB0270000, 0x7F);

    switch (value) {
    case 2:
        fn_1_A5470(mode);
        lbl_1_bss_6F2D8[index * 2] = value;
        break;
    case 1:
        lbl_1_bss_6F2D8[index * 2] = value;
        break;
    case 3:
        if ((fn_1_3F13C() & 0xFF) == 2 && fn_1_EB0B0() != 0) {
            if (fn_1_F1B94() == 1) {
                if (lbl_1_bss_6F1DC <= 0x2D) {
                    fn_80067898(0xA9064E00);
                }
                lbl_1_bss_6F2D8[index * 2] = value;
            } else if (fn_1_F1B94() == 3) {
                if (lbl_1_bss_6F1DC <= 0x2D) {
                    fn_80067898(0xA9064F00);
                }
                lbl_1_bss_6F2D8[index * 2] = value;
            }
        } else {
            if (lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9062200);
            }
            lbl_1_bss_6F2D8[index * 2] = value;
        }
        break;
    }
}
/* fzgx:end fn_1_A4C9C */

/* fzgx:begin fn_1_A4DF4 noprologue */
void fn_1_A4DF4(void) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v0 = 0xA9090000;
    v0 += 4608;
    fn_80067898(v0);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v1 = 0xA9090000;
    v1 += 5632;
    fn_80067898(v1);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v2 = 0xA9090000;
    v2 += 7168;
    fn_80067898(v2);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v3 = 0xA9090000;
    v3 += 9216;
    fn_80067898(v3);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v4 = 0xA9090000;
    v4 += 11776;
    fn_80067898(v4);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v5 = 0xA9090000;
    v5 += 3328;
    fn_80067898(v5);
    }
}
/* fzgx:end fn_1_A4DF4 */

/* fzgx:begin fn_1_A4F18 noprologue */
void fn_1_A4F18(s32 value) {
    u8 *state = (u8 *)&lbl_1_bss_6EA98;

    if (state[0x7A0] != (u8)value) {
        fn_80067344(1, 0x10, 0xB0270000, 0x7F);

        switch ((u8)value) {
        case 3:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060000);
            }
            break;
        case 2:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060100);
            }
            break;
        case 1:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060200);
            }
            break;
        case 0:
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!state[0x740] && *(u32 *)(state + 0x744) <= 0x2D) {
                fn_80067898(0xA9060300);
            }
            break;
        }
    }

    state[0x7A0] = value;
}
/* fzgx:end fn_1_A4F18 */

/* fzgx:begin fn_1_A50C8 noprologue */
void fn_1_A50C8(s32 index) {
    u32 value;

    if (index > 0x28) {
        value = 0xA9100700;
    } else {
        value = lbl_1_rodata_45D0[index * 2];
    }

    fn_80067344(2, 0xF, 0xB0270000, 0x7F);

    if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(value);
    }
}
/* fzgx:end fn_1_A50C8 */

/* fzgx:begin fn_1_A514C noprologue */
extern u32 lbl_1_rodata_45D0[82];
extern u8 lbl_1_bss_6F1D8;
extern u32 lbl_1_bss_6F1DC;

extern void fn_80067344(s32, s32, u32, s32);
extern void fn_80067898(u32);

void fn_1_A514C(s32 index) {
    u32 value;

    if (index <= 0x28) {
        value = lbl_1_rodata_45D0[index * 2 + 1];
        fn_80067344(2, 0xf, 0xb0270000, 0x7f);
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2d) {
            fn_80067898(value);
        }
    }
}
/* fzgx:end fn_1_A514C */

/* fzgx:begin fn_1_A51C8 noprologue */
void fn_1_A51C8(s16 index) {
    u32 value;

    if (index <= 6) {
        value = lbl_1_rodata_4718[index];
        fn_80067344(2, 0xF, 0xB0270000, 0x7F);

        if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}
/* fzgx:end fn_1_A51C8 */

/* fzgx:begin fn_1_A5244 noprologue */
void fn_1_A5244(u8 index) {
    u32 value;

    if (index <= 0x1D) {
        value = lbl_1_rodata_4730[index];
        fn_80067344(1, 2, 0xB0270000, 0x7F);

        if (lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}
/* fzgx:end fn_1_A5244 */

/* fzgx:begin fn_1_A52B0 noprologue */
void fn_1_A52B0(s32 index) {
    u32 value;

    if ((u8)index > 0x1E) {
        return;
    }

    value = lbl_1_rodata_47A8[(u8)index - 1];

    fn_80067344(1, 0xF, 0xB0270000, 0x7F);

    if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(value);
    }
}
/* fzgx:end fn_1_A52B0 */

/* fzgx:begin fn_1_A5330 noprologue */
void fn_1_A5330(u8 value, s16 index) {
    lbl_1_bss_6F41C[index] = value;
}
/* fzgx:end fn_1_A5330 */

/* fzgx:begin fn_1_A5344 noprologue */
#include "types.h"


extern void fn_80067898(u32 value);

/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 62 disassembly lines (sound/fn_1_A4BC8.c) */
#pragma opt_dead_assignments off
void fn_1_A5344(u8 value, s16 index) {
    u8 *table;
    s32 i;

    /* WARNING: compiler-diff device, not original code: retail addresses lbl_1_bss_6F41C/6F1D8/6F1DC off the lbl_1_bss_6EA98 section base; naming the objects changes 205 lines (needs the TU-level section layout) */
    table = (*(u8 (*)[])&lbl_1_bss_6EA98) + 0x984;
    if (table[index] > value) {
        for (i = 0; i < (table[index] - value); i++) {
            if ((value - i) % 10 == 0 &&
                (*(u8 (*)[])&lbl_1_bss_6EA98)[0x740] == 0 &&
                *(u32 *)((*(u8 (*)[])&lbl_1_bss_6EA98) + 0x744) <= 0x2d) {
                fn_80067898(0xa9010300);
            }
        }
    } else if (table[index] < value) {
        for (i = 0; i < (value - table[index]); i++) {
            if ((value - i) % 10 == 0 &&
                (*(u8 (*)[])&lbl_1_bss_6EA98)[0x740] == 0 &&
                *(u32 *)((*(u8 (*)[])&lbl_1_bss_6EA98) + 0x744) <= 0x2d) {
                fn_80067898(0xa9010300);
            }
        }
    }

    table[index] = value;
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_A5344 */

/* fzgx:begin fn_1_A5470 noprologue */
// Starts the requested sound and suppresses playback when the channel limit is reached.
void fn_1_A5470(s32 value) {
    s32 sound_id;
    u32 sound_resource;

    if (value == -1) {
        return;
    }

    sound_id = (s8)value;
    sound_id = fn_1_86690(sound_id);
    sound_resource = lbl_1_rodata_4820[(s8)sound_id];

    fn_80067344(1, 0x10, 0xB0270000, 0x7F);
    if (sound_resource != 0 && lbl_1_bss_6F1D8 == 0 &&
        lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(sound_resource);
    }
}
/* fzgx:end fn_1_A5470 */

/* fzgx:begin fn_1_A54FC noprologue */
#include "types.h"

typedef struct SoundData {
    u8 pad_000[0x740];
    u8 unk_740;
    u8 pad_741[3];
    u32 unk_744;
    u8 pad_748[0x5c];
    u32 unk_7a4;
    u8 pad_7a8[0xd8];
    s16 unk_880;
} SoundData;

extern SoundData lbl_1_bss_6EA98;
extern void fn_80067898(u32 value);

void fn_1_A54FC(void) {
    u32 flags;

    if ((lbl_1_bss_6EA98.unk_7a4 & 1) == 0 ||
        lbl_1_bss_6EA98.unk_740 != 0) {
        return;
    }

    lbl_1_bss_6EA98.unk_880++;
    if (lbl_1_bss_6EA98.unk_880 == 0x78) {
        if (lbl_1_bss_6EA98.unk_740 == 0 &&
            lbl_1_bss_6EA98.unk_744 <= 0x2d) {
            fn_80067898(0xA9065100);
        }
        flags = lbl_1_bss_6EA98.unk_7a4;
        lbl_1_bss_6EA98.unk_880 = 0;
        lbl_1_bss_6EA98.unk_7a4 = flags & ~1;
    }
}
/* fzgx:end fn_1_A54FC */
