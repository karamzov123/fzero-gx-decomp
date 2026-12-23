#include "game/machine_parameters.h"
#include "types.h"
#include "game/hud_source.h"
#include "game/pad_state.h"
#include "game/race_select.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/heap.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "font.h"


typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* the course of the current scenario (lbl_7_bss_1964) */
typedef struct StoryCourse {
    u32 flags;
    u8 pad_4[0x8];
    u8 unk_C;
    u8 unk_D;
} StoryCourse;

/* one scenario trigger: type 0..3 are conditions, 4 is an action, 5 ends the list */
typedef struct StoryTrigger {
    u16 type;
    u16 opcode;
    intptr_t unk_4;
    intptr_t unk_8;
    s32 unk_C;
    intptr_t unk_10;
    f32 unk_14;
} StoryTrigger;

/* scenario state passed in by story_mode.c: 0x200 bytes of trigger flags, then counters */
typedef struct StoryContext {
    u32 done[0x80];
    s32 timers[8];
    s32 counters[8];
    u32 flags240;
    u32 flags244;
    s16 unk_248;
} StoryContext;


typedef struct StoryVehicle {
    u32 flags;
    u8 pad_4[0x78];
    Vec pos;
    u8 pad_88[0xF4];
    f32 unk_17C;
    u8 pad_180[4];
    f32 unk_184;
    u8 pad_188[0x2FA];
    u8 unk_482;
} StoryVehicle;

typedef struct StoryEventObject {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x44];
    Vec pos;
    u8 pad_60[0xD8];
    u32 flags138;
    u32 flags13C;
} StoryEventObject;

typedef struct StoryTime {
    u8 pad_0[0x1EC];
    u8 minutes;
    u8 seconds;
    u16 milliseconds;
} StoryTime;

typedef struct StoryPlayer {
    u8 pad_0[0x115];
    u8 unk_115;
    u8 pad_116[2];
    s32 unk_118;
} StoryPlayer;


typedef struct StoryPlayerList {
    u8 pad_0[0x2C];
    StoryPlayer *unk_2C[4];
} StoryPlayerList;



extern s16 fn_1_3F0C8(void);
extern u8 fn_1_86810(int);
extern StoryVehicle *fn_1_86254(int);
extern StoryTime *fn_1_8627C(s32);
extern s16 fn_1_E5568(s16);
extern StoryEventObject *fn_1_E54A8(s16, s16);
extern u32 fn_1_E57C4(void *);
extern s16 fn_1_E5430(s16);
extern s32 fn_1_8C66C(u32);
extern f32 fn_1_8C6A0(u32);
extern u32 fn_1_F1B94(void);

s32 Scenario_EvalTrigger(StoryContext *context, StoryTrigger *trigger);
void Scenario_RunAction(StoryContext *context, StoryTrigger *trigger);
s32 Scenario_CompareS32(s32 op, s32 a, s32 b);
s32 Scenario_CompareF32(u32 op, f32 a, f32 b);


typedef struct { f32 x,y,z; } ActionVec;
typedef struct { u32 flags; u8 pad4[0x2e]; u8 mode; } CarControl;
typedef struct {
    u32 flags; s16 field4; s16 field6; f32 field8,fieldc,field10,field14;
    u8 pad18[0x7c]; ActionVec field94,fielda0; u8 padac[0xd0];
    f32 field17c; f32 field180; f32 field184; u8 pad188[0x98];
    f32 field220,field224,field228,field22c; u8 pad230[0xc]; f32 field23c;
    u8 pad240[0x244]; CarControl *field484; u8 pad488[0x14]; void *field49c;
    u8 pad4a0[0x13a]; u16 field5da;
} ActionCar;
typedef struct { u8 pad[0x390]; u32 flags390; } Racer;

extern int fn_1_4CAC(void);
#ifdef __MWERKS__
extern int fn_1_40F44(void);
#else
extern u8 fn_1_40F44(void);
#endif
extern void fn_1_3ED8C(void *setup, u8 unk_4, u8 unk_1404, u8 course, u8 unk_7, u8 racers, u32 flags);
extern void fn_1_3F4B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5);
extern void fn_1_3EB78(u8 count, u8 *names, u8 *codes, u32 *values);
extern void fn_1_3EA90(u8 count, u8 *name_src, u8 *code_src, u32 *value_src);
extern void fn_1_86194(f32);
extern int fn_1_24F10(void *,f32);
extern void *fn_1_868C0(s8);
extern void fn_1_8E448(void *,u32);
extern u32 fn_1_864E8(int);
extern void fn_1_85F90(void *, f32, f32, f32, f32, int);
extern void fn_1_8B880(void);
extern s32 fn_1_214C4(f32 *, s32, f32);
extern void fn_1_17920(s32, f32, void *);
extern u8 *fn_1_14F04(void);
extern void fn_1_207DC(void *,f32,void *);
extern void fn_1_25004(void *);
extern void fn_1_8D988(void);
extern void fn_1_8DAB4(void);
extern void camera_set_entry_field_0xa8(u8,s16);
extern s32 fn_1_3F1AC(void);
#ifdef __MWERKS__
extern void sound_bgm_play(void *, u32);
#else
extern void sound_bgm_play(void *, u8);
#endif
extern u32 lbl_1_bss_6F23C;
#include "game/story_progress.h"
// lbl_1_bss_6EAD0: .bss size 0x708, 6 refs from game.c (its first word is used here)
#include "game/sound_streams.h"

#if VERSION != VERSION_JPN
const GXColor black = {0, 0, 0, 0};

u8 lbl_7_bss_1960 = 0;
#endif
StoryCourse *lbl_7_bss_1964 = NULL;
u8 lbl_7_bss_1968 = 0;
u32 lbl_7_bss_196C = 0;
/* screen fade: color, state (0 is off), alpha and alpha step; Japan has a single black one */
#if VERSION == VERSION_JPN
u8 lbl_7_bss_1978;
f32 lbl_7_bss_197C;
f32 lbl_7_bss_1984;
#else
GXColor lbl_7_bss_1970[2];
u8 lbl_7_bss_1978[2];
f32 lbl_7_bss_197C[2];
f32 lbl_7_bss_1984[2];
u8 lbl_7_bss_198C;
#endif
StoryTrigger *lbl_7_bss_1990;
u8 lbl_7_bss_1994;
u8 lbl_7_bss_1995;
u8 lbl_7_bss_1996;
u8 lbl_7_bss_1997;
u8 lbl_7_bss_1998;
u8 lbl_7_bss_1999;
u8 lbl_7_bss_199A;
u32 lbl_7_bss_199C;
/* slot tables: 4 player slots, 30 object slots */
u8 lbl_7_bss_19A0[4];
u8 lbl_7_bss_19A4[4];
u32 lbl_7_bss_19A8[4];
u8 lbl_7_bss_19B8[30];
u8 lbl_7_bss_19D8[30];
u32 lbl_7_bss_19F8[30];
/* Unknown retail object: .bss 0x1A70, 1 bytes. No code or data in any REL refers to it. */
u8 lbl_7_bss_1A70;

void Scenario_Init(StoryContext *context, StoryTrigger *triggers, StoryCourse *course) {
#if VERSION != VERSION_JPN
    GXColor colors[2];
#endif
    u32 *p;
    u8 i;

    p = context->done;
    for (i = 0; i < 128; i++, p++) {
        *p = 0;
    }
    {
        s32 *q = context->counters;
        for (i = 0; i < 8; i++, q++) {
            *q = 0;
        }
    }
    {
        s32 *q = context->timers;
        for (i = 0; i < 8; i++, q++) {
            *q = -1;
        }
    }
    lbl_7_bss_1964 = course;
    lbl_7_bss_1968 = 0;
    lbl_7_bss_196C = 0;
#if VERSION == VERSION_JPN
    lbl_7_bss_1978 = 0;
    lbl_7_bss_197C = lbl_7_bss_1984 = 0.0f;
#else
    lbl_7_bss_1960 = 0;
    colors[1] = colors[0] = black;
    for (i = 0; i < 2; i++) {
        lbl_7_bss_1970[i] = colors[i];
        lbl_7_bss_1978[i] = 0;
        lbl_7_bss_197C[i] = lbl_7_bss_1984[i] = 0.0f;
    }
    lbl_7_bss_198C = 0;
#endif
    lbl_7_bss_1990 = triggers;
}

static inline f32 clamp01(f32 x) {
    if (x < 0.0f) {
        return 0.0f;
    }
    if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

void Scenario_Main(StoryContext *context) {
    StoryTrigger *t;
    s32 *timer;
    u32 i;
    u32 n;
    s32 ok;
#if VERSION != VERSION_JPN
    u8 k;
#endif

    t = lbl_7_bss_1990;
    timer = context->timers;
    for (i = 0; i < 8; i++, timer++) {
        if (!PPC_RLWNM(lbl_7_bss_196C, (i + 1) & 31, 31, 31) && *timer >= 0) {
            (*timer)--;
        }
    }
    n = 0;
    while (t->type != 5) {
        ok = 1;
        while (t->type <= 3) {
            if (n >= 0x1000) {
                OSReport("Too Many Scenario Trigger\n\n");
                return;
            }
            if (PPC_RLWNM(context->done[n >> 5], ((n & 31) + 1) & 31, 31, 31)) {
                ok = 0;
                break;
            }
            if (t->type == 2 || t->type == 3) {
                if (Scenario_EvalTrigger(context, t)) {
                    ok = 0;
                    break;
                }
            } else if (!Scenario_EvalTrigger(context, t)) {
                ok = 0;
                break;
            }
            t++;
            n++;
        }
        if (ok) {
            StoryTrigger *p = t - 1;
            u32 j = n - 1;

            while (p->type <= 3 && j != -1) {
                if (p->type == 0 || p->type == 2) {
                    context->done[j >> 5] |= 0x80000000 >> (j & 31);
                }
                p--;
                j--;
            }
            while (t->type == 4) {
                Scenario_RunAction(context, t);
                t++;
            }
        } else {
            while (t->type <= 3) {
                t++;
                n++;
            }
            while (t->type == 4) {
                t++;
            }
        }
    }
#if VERSION == VERSION_JPN
    if (lbl_7_bss_1978) {
        lbl_7_bss_197C += lbl_7_bss_1984;
        lbl_7_bss_197C = clamp01(lbl_7_bss_197C);
    }
#else
    for (k = 0; k < 2; k++) {
        if (lbl_7_bss_1978[k]) {
            lbl_7_bss_197C[k] += lbl_7_bss_1984[k];
            lbl_7_bss_197C[k] = clamp01(lbl_7_bss_197C[k]);
        }
    }
#endif
}

#if VERSION == VERSION_JPN
void Scenario_Disp(void) {
    FontDrawPacket packet;

    if (lbl_7_bss_1978 != 0) {
        static const GXColor black = {0, 0, 0, 0};

        packet = lbl_1_rodata_26F8;
        packet.image = 18;
        packet.x = 0.0f;
        packet.y = 0.0f;
        packet.z = 300.0f;
        packet.flags = 5;
        packet.scale_x *= 640.0f / fn_1_48690(18);
        packet.scale_y *= 480.0f / fn_1_48690(18);
        packet.color = black;
        packet.alpha = lbl_7_bss_197C;
        fn_1_4F734(&packet);
    }
}
#else
void Scenario_Disp(void) {
    FontDrawPacket packet;
    u8 i;

    for (i = 0; i < 2; i++) {
        if (lbl_7_bss_1978[i] != 0) {
            packet = lbl_1_rodata_26F8;
            packet.image = 18;
            packet.x = 0.0f;
            packet.y = 0.0f;
            packet.z = 300.0f - i;
            packet.flags = 5;
            packet.scale_x *= 640.0f / fn_1_48690(18);
            packet.scale_y *= 480.0f / fn_1_48690(18);
            packet.color = lbl_7_bss_1970[i];
            packet.alpha = lbl_7_bss_197C[i];
            fn_1_4F734(&packet);
        }
    }
}
#endif

static inline f32 storyDistanceSquared(const Vec *a, const Vec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    f32 result;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    result = x*x;
    result += y*y;
    result += z*z;
    return result;
}

s32 Scenario_EvalTrigger(StoryContext *context, StoryTrigger *arg1) {
    u16 v0;
    s32 v1;
    StoryTrigger *trigger;
    trigger = arg1;
    v0 = arg1->opcode;
    v1 = 0;
    switch (v0) {
    case 0: {
        u32 *flags = (u32 *)trigger->unk_4;
        s32 truth;
        switch ((intptr_t)flags) {
        case 0: flags = &context->flags244; break;
        case 1: flags = &context->flags240; break;
        }
        if (flags == (void *)-1) {
            v1 = 1;
            break;
        }
        truth = (s32)trigger->unk_8;
        if (*flags & trigger->unk_C) v1 = truth;
        else v1 = !truth;
        break;
    }
    case 1:
        v1 = Scenario_CompareS32((s32)trigger->unk_8, context->counters[trigger->unk_4], trigger->unk_C);
        break;
    case 6:
        if (lbl_7_bss_1964->unk_D == 0) v1 = 1;
        break;
    case 2:
        if (fn_1_3F0C8() == 0x29) v1 = 1;
        break;
    case 3:
        if (lbl_7_bss_1964->unk_C != 0) v1 = 1;
        break;
    case 4: {
        StoryPlayerList *slot = (StoryPlayerList *)((u8 *)lbl_7_bss_1964 + fn_1_86810(lbl_7_bss_1994) * 4);
        if (slot->unk_2C[0]->unk_115 == 0) v1 = 1;
        break;
    }
    case 5: {
        s32 value = (s32)trigger->unk_8;
        switch (trigger->unk_4) {
        case 0:
            if (fn_1_86254(value)->flags & 0x80) v1 = 1;
            break;
        case 1:
            if (fn_1_86254(lbl_7_bss_1994)->unk_482 >= value) v1 = 1;
            break;
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case 7: {
        s32 kind = (s32)trigger->unk_4;
        s32 op = (s32)trigger->unk_8;
        s32 value = trigger->unk_C;
        s32 current;
        if (kind == 8) {
            StoryTime *time = fn_1_8627C(lbl_7_bss_1994);
            current = time->seconds * 1000 + time->minutes * 60000 + time->milliseconds;
            value = value * 1000 / 60;
        } else {
            current = context->timers[kind];
        }
        v1 = Scenario_CompareS32(op, current, value);
        break;
    }
    case 8: {
        s32 b;
        s32 a;
        s32 c;
        s32 i;
        f32 radius;
        a = (s32)trigger->unk_8;
        b = trigger->unk_C;
        c = (s32)trigger->unk_10;
        radius = trigger->unk_14;
        switch (trigger->unk_4) {
        case 0:
            v1 = Scenario_CompareS32(b, fn_1_E5568(a), c);
            break;
        case 1:
            if (b == -1) {
                b = (32 - c) & 31;
                for (i = 0; i < fn_1_E5430(a); i++) {
                    if (PPC_RLWNM(fn_1_E57C4(fn_1_E54A8(a, i)), b, 31, 31)) {
                        v1 = 1;
                        break;
                    }
                }
            } else {
                v1 = PPC_RLWNM(fn_1_E57C4(fn_1_E54A8(a, b)), (32 - c) & 31, 31, 31) ? 1 : 0;
            }
            break;
        case 2:
            if (b == -1) {
                for (i = 0; i < fn_1_E5430(a); i++) {
                    u32 flags = fn_1_E57C4(fn_1_E54A8(a, i));
                    if (flags & c) {
                        v1 = 1;
                        break;
                    }
                }
            } else {
                u32 flags = fn_1_E57C4(fn_1_E54A8(a, b));
                v1 = (flags & c) != 0;
            }
            break;
        case 3: {
            u64 flags = *(u64 *)&fn_1_E54A8(a, b)->flags138;
            if (flags & (s64)c) v1 = 1;
            break;
        }
        case 4: {
            u64 flags = *(u64 *)&fn_1_E54A8(a, b)->flags138;
            if (flags & ((s64)c << 32)) v1 = 1;
            break;
        }
        case 5: {
            StoryEventObject *object = fn_1_E54A8(a, b);
            StoryVehicle *vehicle = fn_1_86254(c);
            v1 = Scenario_CompareF32(4, storyDistanceSquared(&object->pos, &vehicle->pos), radius*radius);
            break;
        }
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case 9: {
        s32 op = (s32)trigger->unk_8;
        f32 value = trigger->unk_14;
        StoryVehicle *vehicle = fn_1_86254((s32)trigger->unk_4);
        v1 = Scenario_CompareF32(op, vehicle->unk_17C, value);
        break;
    }
    case 10: {
        s32 id = (s32)trigger->unk_4;
        Vec *pos = (Vec *)trigger->unk_8;
        s32 op = trigger->unk_C;
        f32 radius = trigger->unk_14;
        StoryVehicle *vehicle;
        if ((intptr_t)pos == 0) pos = &fn_1_86254(lbl_7_bss_1994)->pos;
        vehicle = fn_1_86254(id);
        v1 = Scenario_CompareF32(op, storyDistanceSquared(pos, &vehicle->pos), radius*radius);
        break;
    }
    case 11: {
        u32 id;
        s32 op;
        s32 other;
        f32 value;
        id = (u32)trigger->unk_4;
        op = trigger->unk_C;
        value = trigger->unk_14;
        switch (trigger->unk_8) {
        case 0:
            v1 = Scenario_CompareS32(op, fn_1_8C66C(id), (s32)trigger->unk_10);
            break;
        case 1:
            v1 = Scenario_CompareS32(op, fn_1_8C66C(id), *(s32 *)trigger->unk_10);
            break;
        case 2:
            other = (s32)trigger->unk_10;
            if (other == fn_1_8C66C(id)) {
                v1 = Scenario_CompareF32(op, fn_1_8C6A0(id), value);
            }
            break;
        default:
            OSReport("Trigger Error\n");
            break;
        }
        break;
    }
    case 12: {
        s32 kind;
        s32 op;
        s32 id;
        f32 value;
        f32 current;
        StoryVehicle *vehicle;
        id = (s32)trigger->unk_4;
        kind = (s32)trigger->unk_8;
        op = trigger->unk_C;
        value = trigger->unk_14;
        vehicle = fn_1_86254(id);
        switch (kind) {
        case 0: current = vehicle->unk_184; break;
        case 1: current = fn_1_86810(id); break;
        default: OSReport("Trigger Error\n"); break;
        }
        v1 = Scenario_CompareF32(op, current, value);
        break;
    }
    case 13: {
        s32 truth = (s32)trigger->unk_8;
        s32 mask = trigger->unk_C;
        u32 flags = fn_1_86254((s32)trigger->unk_4)->flags;
        if (flags & mask) v1 = truth;
        else v1 = !truth;
        break;
    }
    case 14:
        switch (trigger->unk_4) {
        case 0: {
            v1 = (PAD_BIT(lbl_1_bss_9F8[lbl_7_bss_1995].pressed.buttons, 8) | PAD_BIT(lbl_1_bss_9F8[lbl_7_bss_1995].pressed.buttons, 9)) ? 1 : 0;
            break;
        }
        case 1: {
            u32 pressed = PAD_BIT(lbl_1_bss_9F8[lbl_7_bss_1995].pressed.buttons, 8);
            v1 = pressed;
            break;
        }
        case 2: {
            u32 pressed = PAD_BIT(lbl_1_bss_9F8[lbl_7_bss_1995].pressed.buttons, 9);
            v1 = pressed;
            break;
        }
        }
        break;
    case 15: {
        s32 op = (s32)trigger->unk_8;
        s32 value = trigger->unk_C;
        StoryPlayerList *slot = (StoryPlayerList *)((u8 *)lbl_7_bss_1964 + fn_1_86810((s32)trigger->unk_4) * 4);
        StoryPlayer *player = slot->unk_2C[0];
        v1 = Scenario_CompareS32(op, player->unk_118, value);
        break;
    }
    case 16:
        v1 = Scenario_CompareS32((s32)trigger->unk_4, context->unk_248, (s32)trigger->unk_8);
        break;
    case 17: {
        s32 id = (s32)trigger->unk_4;
        v1 = (fn_1_F1B94() == id) ? 1 : 0;
        break;
    }
    }
    return v1;
}


s32 Scenario_CompareS32(s32 op, s32 a, s32 b) {
    s32 result = 0;

    switch (op) {
    case 0:
        if (a == b) {
            result = 1;
        }
        break;
    case 1:
        if (a != b) {
            result = 1;
        }
        break;
    case 2:
        if (a >= b) {
            result = 1;
        }
        break;
    case 3:
        if (a > b) {
            result = 1;
        }
        break;
    case 4:
        if (a <= b) {
            result = 1;
        }
        break;
    case 5:
        if (a < b) {
            result = 1;
        }
        break;
    default:
        OSReport("Trigger Error\n");
        break;
    }
    return result;
}

s32 Scenario_CompareF32(u32 op, f32 a, f32 b) {
    s32 result = 0;

    switch (op) {
    case 0:
        if (a == b) {
            result = 1;
        }
        break;
    case 1:
        if (a != b) {
            result = 1;
        }
        break;
    case 2:
        if (a >= b) {
            result = 1;
        }
        break;
    case 3:
        if (a > b) {
            result = 1;
        }
        break;
    case 4:
        if (a <= b) {
            result = 1;
        }
        break;
    case 5:
        if (a < b) {
            result = 1;
        }
        break;
    default:
        OSReport("Trigger Error\n");
        break;
    }
    return result;
}

static inline void set_slot(u8 *a,u8 *b,u32 *c,s32 slot,u32 x,u32 y,u32 flags) {
    a[slot]=x;
    b[slot]=y;
    c[slot]=flags;
}
static inline void clear_object_flags(StoryEventObject *obj,u32 high,u32 low) {
    *(u64 *)&obj->flags138 &= ~(((u64)high << 32) | low);
}
void Scenario_RunAction(StoryContext *arg0,StoryTrigger *arg1) {
    s32 i;
    s32 j;
    s32 end;
    s32 first;
    s32 op;
    s32 index;
    s32 value;
    s32 extra;
#if VERSION != VERSION_JPN
    if ((fn_1_4C10()!=0 && fn_1_4CAC()==0) || fn_1_40F44()!=0)
        lbl_7_bss_198C=1;
#endif
    switch (arg1->opcode) {
    case 0:
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8; value=arg1->unk_C;
        switch(op) {
        case 0:
            if(index<8) arg0->timers[index]=value;
            else if(index==9) for(i=0;i<8;i++) arg0->timers[i]=value;
            break;
        case 1:
            if(index<8) arg0->timers[index]+=value;
            else if(index==9) for(i=0;i<8;i++) arg0->timers[i]+=value;
            break;
        case 2:
            if(index<8) {
                if(value) lbl_7_bss_196C |= 0x80000000U >> index;
                else lbl_7_bss_196C &= ~(0x80000000U >> index);
            } else if(index==9) {
                for(i=0;i<8;i++) {
                    if(value) lbl_7_bss_196C |= 0x80000000U >> index;
                    else lbl_7_bss_196C &= ~(0x80000000U >> index);
                }
            }
            break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 20:
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8; value=arg1->unk_C;
        switch(op) {
        case 0:
            if(index<8) arg0->counters[index]=value;
            else if(index==8) for(i=0;i<8;i++) arg0->counters[i]=value;
            break;
        case 1:
            if(index<8) arg0->counters[index]+=value;
            else if(index==8) for(i=0;i<8;i++) arg0->counters[i]+=value;
            break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 1:
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8;
        switch(op) {
        case 1: lbl_7_bss_1996=index; break;
        case 2: lbl_7_bss_1997=index; break;
        case 3: lbl_7_bss_1998=index; break;
        case 0: lbl_7_bss_1999=index; break;
        case 4: lbl_7_bss_1968=index; break;
        case 5: lbl_7_bss_199A=index; break;
        case 6: lbl_7_bss_199C=index; break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    case 2:
        fn_1_3ED8C(0,lbl_7_bss_1997,1,lbl_7_bss_1996,
            lbl_7_bss_1999,lbl_7_bss_1998,lbl_7_bss_199C);
        if(lbl_7_bss_1968)
            fn_1_3F4B8(lbl_7_bss_1968,lbl_7_bss_199A,0,0,0,0);
        break;
    case 3:
        for(i=0;i<4;i++) {
            lbl_7_bss_19A0[i]=255;
            lbl_7_bss_19A4[i]=255;
            lbl_7_bss_19A8[i]=0;
        }
        for(j=0;j<30;j++) {
            lbl_7_bss_19B8[j]=255;
            lbl_7_bss_19D8[j]=255;
            lbl_7_bss_19F8[j]=0;
        }
        break;
    case 4:
        lbl_7_bss_1995=*(u8 *)arg1->unk_4;
        break;
    case 5: {
        s32 op,index,value;
        u8 *scan;
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8; value=arg1->unk_C;
        switch(op) {
        case 0:
            lbl_7_bss_1994=0;
            set_slot(lbl_7_bss_19A0,lbl_7_bss_19A4,lbl_7_bss_19A8,lbl_7_bss_1995,index,value,0);
            break;
        case 1:
            for(i=0,scan=lbl_7_bss_19B8;i<30 && *scan!=255;scan++,i++) {}
            if(i==30) OSReport("enemy car set error\n");
            set_slot(lbl_7_bss_19B8,lbl_7_bss_19D8,lbl_7_bss_19F8,i,index,value,0);
            break;
        case 2:
            lbl_7_bss_1994=0;
            set_slot(lbl_7_bss_19A0,lbl_7_bss_19A4,lbl_7_bss_19A8,lbl_7_bss_1995,index,value,0x100000);
            break;
        case 3:
            for(i=0,scan=lbl_7_bss_19B8;i<30 && *scan!=255;scan++,i++) {}
            if(i==30) OSReport("enemy car set error\n");
            set_slot(lbl_7_bss_19B8,lbl_7_bss_19D8,lbl_7_bss_19F8,i,index,value,0x100000);
            break;
        default: OSReport("Action Error\n"); break;
        }
        break;
    }
    case 6:
        fn_1_3EB78(1,lbl_7_bss_19A0,lbl_7_bss_19A4,lbl_7_bss_19A8);
        fn_1_3EA90((u8)(lbl_7_bss_1998-1),lbl_7_bss_19B8,lbl_7_bss_19D8,lbl_7_bss_19F8);
        break;
    case 7: {
        s32 op,index;
        u32 value,extra;
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8; value=arg1->unk_C; extra=(s32)arg1->unk_10;
        switch(op) {
        case 0:
            if(value!=-1) {
                s32 group=(s16)index;
                StoryEventObject *obj=(StoryEventObject *)fn_1_E54A8(group,value);
                obj->flags13C |= extra;
            } else {
    s16 k;
for(k=0;k<fn_1_E5430(index);k++) {
                StoryEventObject *obj=(StoryEventObject *)fn_1_E54A8(index,k); obj->flags13C |= extra;
            }
}
            break;
        case 1:
            if(value!=-1) {
                s32 group=(s16)index;
                StoryEventObject *obj=(StoryEventObject *)fn_1_E54A8(group,value);
                obj->flags138 |= extra;
            } else {
    s16 k;
for(k=0;k<fn_1_E5430(index);k++) {
                StoryEventObject *obj=(StoryEventObject *)fn_1_E54A8(index,k); obj->flags138 |= extra;
            }
}
            break;
        case 2:
            if(value!=-1) {
                s32 group=(s16)index;
                clear_object_flags((StoryEventObject *)fn_1_E54A8(group,value),0,extra);
            }
            else {
                s16 k;
                for(k=0;k<fn_1_E5430(index);k++)
                    clear_object_flags((StoryEventObject *)fn_1_E54A8(index,k),0,extra);
            }
            break;
        case 3:
            if(value!=-1) {
                s32 group=(s16)index;
                clear_object_flags((StoryEventObject *)fn_1_E54A8(group,value),extra,0);
            }
            else {
                s16 k;
                for(k=0;k<fn_1_E5430(index);k++)
                    clear_object_flags((StoryEventObject *)fn_1_E54A8(index,k),extra,0);
            }
            break;
        case 4: {
            u32 id=(value<<4)|extra;
            s32 j;
for(j=0;j<fn_1_E5430(index);j++) {
                StoryEventObject *obj=(StoryEventObject *)fn_1_E54A8(index,j);
                if(obj->unk_E==id) clear_object_flags(obj,0,0x2000);
            }
            break;
        }
        default: OSReport("Action Error\n"); break;
        }
        break;
    }
    case 8: {
        s32 first, op, index;
        f32 *fp=0;
        u16 *sp=0;
        s32 end;
        f32 amount;
        f32 base;
        first=(s32)arg1->unk_4; index=(s32)arg1->unk_8; op=arg1->unk_C; amount=arg1->unk_14;
        if(first==99) {end=lbl_7_bss_1998-1;first=0;}
        else if(first==98) {end=lbl_7_bss_1998-1;first=1;}
        else end=first;
        {
for(i=first;i<=end;i++) {
            ActionCar *car=(ActionCar *)fn_1_86254(i);
            MachineParameterRecord *spec=&lbl_1_data_28060.entries[car->field6];
            switch(index) {
            case 9:
                if(op==1) {base=100.0f;sp=&car->field5da;fp=&car->field184;}
                else {
                    base=car->field5da; fp=&car->field184; sp=0;
                    if(op==2 && car->field184+amount>car->field5da)
                        amount=car->field5da-car->field184;
                }
                break;
            case 0: base=spec->weight; fp=&car->field8; break;
            case 1: base=spec->unk_8; fp=&car->field220; break;
            case 2: base=spec->unk_C; fp=&car->field22c; break;
            case 3: op=0; fn_1_86194(amount); break;
            case 4: base=spec->unk_10; fp=&car->fieldc; break;
            case 5: base=spec->unk_14; fp=&car->field10; break;
            case 6: op=0; fn_1_24F10(car,amount); break;
            case 7: base=spec->unk_20; fp=&car->field14; break;
            case 8: base=spec->unk_40; fp=&car->field23c; break;
            default: op=0; break;
            }
            if(amount==-10000000.0f) amount=base;
            if(sp) switch(op) {
            case 0: break;
            case 1: *sp=amount; break;
            case 2: *sp+=(s32)amount; break;
            case 3: *sp-=(s32)amount; break;
            default: OSReport("Action Error\n"); break;
            }
            if(fp) switch(op) {
            case 0: break;
            case 1: *fp=amount; break;
            case 2: *fp+=amount; break;
            case 3: *fp-=amount; break;
            default: OSReport("Action Error\n"); break;
            }
        }
}
        break;
    }
    case 9: {
        s32 selector, first, op, value, end;
        selector=(s32)arg1->unk_4; op=(s32)arg1->unk_8; value=arg1->unk_C;
        if(selector==99) {end=lbl_7_bss_1998-1;first=0;}
        else if(selector==98) {end=lbl_7_bss_1998-1;first=1;}
        else {end=selector;first=selector;}
        for(j=first;j<=end;j++) {
            ActionCar *car=(ActionCar *)fn_1_86254(j);
            switch(op) {
            case 0: car->flags=value; break;
            case 1: car->flags|=0x80000000U>>value; break;
            case 2: car->flags&=~(0x80000000U>>value); break;
            case 3: car->flags|=value; break;
            case 4: car->flags&=~value; break;
            default: OSReport("Action Error\n"); break;
            }
        }
        break;
    }
    case 10: {
        s32 selector, first, op, value, end;
        selector=(s32)arg1->unk_4; op=(s32)arg1->unk_8; value=arg1->unk_C;
        if(selector==99) {end=lbl_7_bss_1998-1;first=0;}
        else if(selector==98) {end=lbl_7_bss_1998-1;first=1;}
        else {end=selector;first=selector;}
        for(j=first;j<=end;j++) {
            Racer *racer=(Racer *)fn_1_868C0(j);
            switch(op) {
            case 0: racer->flags390=value; break;
            case 1: racer->flags390|=0x80000000U>>value; break;
            case 2: racer->flags390&=~(0x80000000U>>value); break;
            case 3: racer->flags390|=value; break;
            case 4: racer->flags390&=~value; break;
            default: OSReport("Action Error\n"); break;
            }
        }
        break;
    }
    case 11: {
        u32 value;
        s32 first, end;
        first=(s32)arg1->unk_4; value=(u32)arg1->unk_8;
        if(first==99) {end=lbl_7_bss_1998-1;first=0;}
        else if(first==98) {end=lbl_7_bss_1998-1;first=1;}
        else end=first;
        for(i=first;i<=end;i++) {
            void *racer=fn_1_868C0(i);
            fn_1_8E448(racer,value);
        }
        break;
    }
    case 12: {
        f32 x=arg1->unk_8;
        f32 z=arg1->unk_14;
        f32 y=arg1->unk_C;
        ActionCar *car;
        u32 flags;
        index=(s32)arg1->unk_4;
        car=(ActionCar *)fn_1_86254(index);
        fn_1_8627C(index);
        flags=fn_1_864E8(index);
        fn_1_85F90(car,y,z,1.0f,x,-1);
        fn_1_8B880();
        car->flags=flags|(car->flags&0x400);
        break;
    }
    case 13: {
        f32 x=arg1->unk_8;
        f32 z=arg1->unk_14;
        f32 y=arg1->unk_C;
        ActionCar *car;
        u32 flags;
        f32 result;
        ActionVec pos;
        s32 entry;
        index=(s32)arg1->unk_4;
        car=(ActionCar *)fn_1_86254(index);
        fn_1_8627C(index);
        flags=fn_1_864E8(index);
        entry=fn_1_214C4(&result,0,x);
        fn_1_17920(entry,result,0);
        fn_1_207DC((fn_1_14F04()+0x400),z,&pos);
        fn_1_85F90(car,y,pos.x,pos.y,pos.z,entry);
        fn_1_8B880();
        car->flags=flags|(car->flags&0x400);
        break;
    }
    case 14: {
        s32 first, i, op, value, end;
        first=(s32)arg1->unk_4; op=(s32)arg1->unk_8; value=arg1->unk_C;
        if(first==99) {end=lbl_7_bss_1998-1;first=0;}
        else if(first==98) {end=lbl_7_bss_1998-1;first=1;}
        else end=first;
        {
for(i=first;i<=end;i++) {
            CarControl *control=((ActionCar *)fn_1_86254(i))->field484;
            switch(op) {
            case -99: control->flags|=value; break;
            case -98: control->flags&=~value; break;
            case 0: control->flags&=~1;control->mode=0;break;
            default: control->flags|=1;control->mode=op;break;
            }
        }
}
        break;
    }
    case 15:
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8;
        switch(op) {
        case 0: lbl_1_bss_9C.unk_6=index;break;
        case 1: lbl_1_bss_9C.unk_7=index;break;
        default: OSReport("Action Error\n");break;
        }
        break;
    case 16: {
        ActionCar *car=(ActionCar *)fn_1_86254((s32)arg1->unk_4);
        ActionVec a=car->field94;
        ActionVec b=car->fielda0;
        f32 x=car->field224;
        f32 y=car->field17c;
        fn_1_25004(car);
        car->field224=x;car->field17c=y;
        car->field94=a;car->fielda0=b;
        break;
    }
    case 17:
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8;
        switch(op) {
        case 0:
            if(index<8) lbl_1_bss_84.unk_0=(s32 *)&arg0->timers[index];
            else OSReport("Action Error\n");
            break;
        case 1: lbl_1_bss_84.unk_4=&((ActionCar *)fn_1_86254(index))->field17c;break;
        case 2: lbl_1_bss_84.unk_8=((ActionCar *)fn_1_86254(index))->field49c;break;
        case 3: lbl_1_bss_84.unk_C=(u8 *)lbl_7_bss_1964;break;
        case 4: lbl_1_bss_84.unk_10=index;break;
        case 5: lbl_1_bss_84.unk_14=(f32 *)arg1->unk_8;break;
        default: OSReport("Action Error\n");break;
        }
        break;
    case 18:
        if(arg1->unk_4) fn_1_8D988();
        else fn_1_8DAB4();
        break;
    case 19:
        op=(s32)arg1->unk_4; index=(s32)arg1->unk_8;
        switch(op) {
        case 0: camera_set_entry_field_0xa8(0,index);break;
        default: OSReport("Action Error\n");break;
        }
        break;
    case 21: {
        u32 *flags;
        s32 op,value;
        flags=(u32 *)arg1->unk_8; op=(s32)arg1->unk_4; value=arg1->unk_C;
        switch((intptr_t)flags) {
        case 0: flags=&arg0->flags244;break;
        case 1: flags=&arg0->flags240;break;
        case 2: flags=(u32 *)lbl_7_bss_1964;break;
        }
        switch(op) {
        case 0: *flags=value;break;
        case 1: *flags|=0x80000000U>>value;break;
        case 2: *flags&=~(0x80000000U>>value);break;
        case 3: *flags|=value;break;
        case 4: *flags&=~value;break;
        default: OSReport("Action Error\n");break;
        }
        break;
    }
    case 22: {
        void *handle;
        s32 op, extra, value;
        extra=arg1->unk_C;op=(s32)arg1->unk_4;value=(s32)arg1->unk_8;
        if(extra==0) handle=lbl_1_bss_6EAD0->bgm;
        else handle=lbl_1_bss_6EAD0->voice;
        switch(op) {
        case 0:
#if VERSION != VERSION_JPN
            if(!lbl_7_bss_198C && !fn_1_3F1AC())
#endif
                sound_se_play(value);
            break;
        case 1:
#if VERSION != VERSION_JPN
            if(!lbl_7_bss_198C && !fn_1_3F1AC())
#endif
                sound_bgm_play(handle,(u8)value);
            break;
        case 2: lbl_1_bss_6EAB4|=value;break;
        }
        break;
    }
    case 23: {
        s32 op;
        f32 amount;
        op=(s32)arg1->unk_4;amount=arg1->unk_14;
#if VERSION == VERSION_JPN
        switch(op) {
        case 0:
            lbl_7_bss_1978=0;
            lbl_7_bss_197C=lbl_7_bss_1984=0.0f;
            break;
        case 1:
            lbl_7_bss_1978=2;
            lbl_7_bss_197C=0.0f;
            lbl_7_bss_1984=amount;
            break;
        case 2:
            lbl_7_bss_1978=1;
            lbl_7_bss_197C=1.0f;
            lbl_7_bss_1984=-amount;
            break;
        }
#else
        switch(op) {
        case 0: {
            static const GXColor color={0, 0, 0, 0};
            u32 slot=(u8)(lbl_7_bss_1960);
            lbl_7_bss_1970[slot]=color;
            lbl_7_bss_1978[slot]=0;
            lbl_7_bss_1984[slot]=0.0f;
            lbl_7_bss_197C[slot]=0.0f;
            break;
        }
        case 1: {
            static const GXColor color={0, 0, 0, 0};
            u32 slot=(u8)(lbl_7_bss_1960);
            lbl_7_bss_1970[slot]=color;
            lbl_7_bss_1978[slot]=2;
            lbl_7_bss_197C[slot]=0.0f;
            lbl_7_bss_1984[slot]=amount;
            break;
        }
        case 2: {
            static const GXColor color={0, 0, 0, 0};
            u32 slot=(u8)(lbl_7_bss_1960);
            lbl_7_bss_1970[slot]=color;
            lbl_7_bss_1978[slot]=1;
            lbl_7_bss_197C[slot]=1.0f;
            lbl_7_bss_1984[slot]=-amount;
            break;
        }
        case 4: {
            static const GXColor color={0x40, 0, 0, 0};
            u32 slot=(u8)(lbl_7_bss_1960);
            lbl_7_bss_1970[slot]=color;
            lbl_7_bss_1978[slot]=1;
            lbl_7_bss_197C[slot]=1.0f;
            lbl_7_bss_1984[slot]=-amount;
            break;
        }
        case 3: {
            static const GXColor color={0x40, 0, 0, 0};
            u32 slot=(u8)(lbl_7_bss_1960);
            lbl_7_bss_1970[slot]=color;
            lbl_7_bss_1978[slot]=2;
            lbl_7_bss_197C[slot]=0.0f;
            lbl_7_bss_1984[slot]=amount;
            break;
        }
        }
        lbl_7_bss_1960++;
        if(lbl_7_bss_1960>=2) lbl_7_bss_1960--;
#endif
        break;
    }
    case 24: lbl_1_bss_8B3A0.unk_8=arg1->unk_4;break;
    }
#if VERSION != VERSION_JPN
    if(lbl_7_bss_198C) lbl_1_bss_6F23C&=~1;
#endif
}
