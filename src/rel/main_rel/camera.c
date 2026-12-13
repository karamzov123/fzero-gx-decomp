#include "ppc_intrinsics.h"
#include "types.h"
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
#include "msl/math.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"

#include "psvec.h"
#include "dolphin/os/OSFastCast.h"
#include "mathutil_lc.h"
#include "version.h"


struct fn_1_6400_lbl_801A6410 {
    u32 unk_0;
};

typedef struct {
    u8 pad_0[0x68];
    f32 unk_68;
    u8 pad_6C[0x10];
    u32 unk_7C;
    u8 pad_80[0x98];
    u32 unk_118;
} SoundTarget;

typedef struct {
    u8 pad_0[0x49c];
    SoundTarget *unk_49C;
} SoundCar;

typedef struct {
    u8 pad_0[0x475];
    s8 active;
} fn_1_6BC0_CameraObject;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad_0[0x6];
    u8 unk_6;
    u8 pad_7[0x14b1];
} RaceInfo;

typedef struct {
    u8 pad_0[0x475];
    s8 active;
} fn_1_6BC0_2_CameraObject;
extern void fn_1_BD54(void);
extern void fn_1_B870(void);
extern void lbl_8006DBAC();
extern void fn_8006F038(void *, void *, s16);
extern void lbl_8006DCDC(void);
extern void fn_1_A2DF4(s32, u32, s32);
extern s8 fn_1_86624();
extern s8 fn_1_86634(s32 index);
extern f32 fn_1_A6FE8(void);
extern f32 lbl_1_bss_1040;
extern f32 lbl_1_bss_1044;
extern u8 lbl_1_bss_103C[4];
extern u8 lbl_1_bss_108C[52];
extern u8 lbl_1_bss_1014;
extern f32 lbl_8006D6FC(f32 *value, void *target);
extern s32 fn_1_6514(s32 value);
extern struct fn_1_6400_lbl_801A6410 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern f32 lbl_1_bss_10C0[6];
extern fn_1_6BC0_2_CameraObject *fn_1_86254(s32 index);
extern u32 *lbl_801A6D00;
extern void *lbl_801A66CC;
extern u8 lbl_1_bss_6EAC6;
extern u8 lbl_1_bss_6F244[128];
extern s32 fn_1_3F864(void);
extern int fn_1_4C10(void);
extern s16 fn_1_3F0C8(void);
extern void fn_1_739C(Vec *pos, u8 count, u8 max);
extern void fn_1_862D4(s32, Vec *);
extern s32 camera_compare_values(const u8 *lhs_index, const u8 *rhs_index);
extern void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
extern u32 fn_1_864E8(s32 index);
extern f32 fn_1_86544(s32 index);
extern s32 fn_1_3FC48(void);
extern void fn_1_A47F4(s32 index, u8 vol, u8 player, s8 *pitch, s8 *fine);
extern void fn_1_A358C(s32 arg0);
extern u32 fn_1_86514(s32 index);
extern f32 fn_1_8652C(s32 index);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_A4BC8(u32, u8, SoundTarget *);
extern void fn_1_3EF14(void *arg1);
extern s32 fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern u32 lbl_801A66C8[2];
extern s8 lbl_1_bss_6F2C4;
extern u32 lbl_1_bss_6F2C8[4];
extern u8 lbl_1_bss_6F520[4];
extern u8 lbl_1_bss_6F59C[];
extern u32 lbl_1_bss_7ADE8[40];
extern void fn_1_DCE60(void *);
extern u32 fn_1_435C(u32 value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_DCED0(void);
extern void fn_1_550A8(void);
extern void fn_1_550E0(void);
extern void fn_1_54E00(void *value);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);


extern u32 lbl_1_bss_7ADE8[];
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void OSReport(const char *msg, ...);
extern Obj_1_bss_F68_Target *fn_1_45D0(u32, u32, u8 *, u32);
extern void fn_800793D4(Obj_1_bss_F68_Target *, u32, u32);
extern void fn_1_DF74(void);
extern void fn_1_DA6C(LiveCamera *);
extern void fn_1_DE14(LiveCamera *);
extern void fn_1_E174(void);
extern void fn_1_F3D0(LiveCamera *);
extern void fn_1_8D08(void *, f32);
extern void fn_1_8A0C(s16 index);
extern s16 fn_1_6B48(s32 value);
extern u32 fn_1_6D2C(u32);
extern s32 fn_1_8708(s32 mode, f32 *value0, f32 *value1);
extern void fn_1_727C(void);
extern void fn_1_6394(void);
extern void fn_1_63D4(void);
extern void camera_get_extended_state_storage(Obj_1_bss_F68_Target *);
extern Obj_1_bss_F68_Target *camera_get_state_object(void);
extern void camera_update_state(Obj_1_bss_F68_Target *);
extern void lbl_8006DD14(void *, void *);
extern u32 GXSetViewport(f32, f32, f32, f32, f32, f32);
extern u32 fn_80074188(u32, u32, u32, u32);
extern u16 fn_1_A5D88(void);
extern u16 fn_1_A5DB0(void);
extern u8 fn_1_A3D5C(u32, s8 *, s8 *, u8 *);
extern void fn_1_A4268(u32, u32, u8, u8);
extern void fn_1_A3654(u32, u32);

s16 camera_transition_count;

/* Native .data (0x32A8..0x3314) */
const char *lbl_1_data_32F0[8] = {
    "OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT",
    "SIDEBYSIDE", "START", "GOAL", "LAP"
};
void *lbl_1_data_3310 = lbl_1_bss_7ADE8;
u8 lbl_1_data_3314 = 3;

/* Native .bss (0xF68..0x1008) */
Obj_1_bss_F68_Target *lbl_1_bss_F68 = 0;
GameCameraEntry *game_camera_entries = 0;
LiveCamera *live_camera = 0;
u8 lbl_1_bss_F74 = 0;
u8 lbl_1_bss_F75 = 0;
u8 lbl_1_bss_F76 = 0;
s32 lbl_1_bss_F78 = 0;
s8 lbl_1_bss_F7C = 0;
u8 lbl_1_bss_F7D[136];

typedef struct {
    Obj_1_bss_F68_Target *unk_0;
    Obj_1_bss_F68_Target *unk_4;
    Obj_1_bss_F68_Target *unk_8;
    u8 pad_C[2];
    u8 unk_E;
} InitState;

void fn_1_5124(u32 arg0, u32 arg1) {
    LiveCamera *allocated;

    if (lbl_1_bss_F68 != 0) {
        OSPanic("camera.c", 0x69, "camera manager has already active. by teramoto\n");
    }
    lbl_1_bss_F68 = fn_1_45D0(lbl_801A6410.unk_0, 0x78, (u8 *)"camera.c", 0x6b);
    fn_800793D4(lbl_1_bss_F68, 0, 0x78);

    if (game_camera_entries != 0) {
        OSPanic("camera.c", 0x70, "game_camera has already active. by teramoto\n");
    }
    game_camera_entries = (GameCameraEntry *)fn_1_45D0(lbl_801A6410.unk_0, 0x7f0, (u8 *)"camera.c", 0x72);
    fn_800793D4((Obj_1_bss_F68_Target *)game_camera_entries, 0, 0x7f0);

    if (live_camera != 0) {
        OSPanic("camera.c", 0x78, "live_camera has already active. by teramoto\n");
    }
    allocated = (LiveCamera *)fn_1_45D0(lbl_801A6410.unk_0, 0x1e0, (u8 *)"camera.c", 0x7a);
    live_camera = allocated;
    fn_800793D4((Obj_1_bss_F68_Target *)allocated, 0, 0x1e0);

    lbl_1_bss_F68->unk_50 = arg0;
    lbl_1_bss_F68->unk_54 = arg1;
    lbl_1_bss_F68->unk_4B = lbl_1_bss_F76;
    lbl_1_bss_F68->unk_4C = lbl_1_data_3314;

    fn_1_435C(lbl_1_bss_F68->unk_50);
    lbl_1_bss_F68->unk_24 = fn_1_3F8C("CameraExec", fn_1_6394, 0, 0x15);
    fn_1_435C(lbl_1_bss_F68->unk_54);
    lbl_1_bss_F68->unk_46 = fn_1_3F8C("CameraDisp", fn_1_63D4, 0, 0x18);
    fn_1_DF74();
}

// Update the shared flag and the live object state when it exists.
void fn_1_52E0(u8 value) {
    lbl_1_bss_F76 = value;
    if (lbl_1_bss_F68 != 0) {
        lbl_1_bss_F68->unk_4B = value;
    }
}

// Return the current state flag, or zero when the state object is unavailable.
u8 fn_1_5300(void) {
    u32 value;

    if (lbl_1_bss_F68 != 0) {
        value = lbl_1_bss_F68->unk_4B;
    } else {
        value = 0;
    }
    return value;
}

// Copies the value to the shared state when it is available.
void fn_1_5328(u8 value) {
    lbl_1_data_3314 = value;
    if (lbl_1_bss_F68 != 0) {
        lbl_1_bss_F68->unk_4C = value;
    }
}

// Return the current state flag, or zero when the state object is unavailable.
u8 fn_1_5348(void) {
    u32 value;

    if (lbl_1_bss_F68 != 0) {
        value = lbl_1_bss_F68->unk_4C;
    } else {
        value = 0;
    }
    return value;
}

extern void fn_1_426C(s16);
extern u32 fn_1_435C(u32);
extern u32 fn_1_434C(void);
extern void fn_1_8298(s8);
extern void fn_1_847C(s8);
extern void fn_1_857C(s8);
extern void fn_1_90E0(void);
extern void fn_1_EE44(void);
extern u32 fn_1_EBE4(void *, s32, u32, f32);

typedef struct {
    u8 pad_0[4];
    s16 list0[15];
    s16 num0;
    u16 unk_24;
    s16 list1[15];
    s16 num1;
    u16 unk_46;
    s8 unk_48;
    u8 unk_49;
    u8 unk_4A;
    u8 unk_4B;
    u8 unk_4C;
    u8 unk_4D;
    u8 pad_4E[2];
    u32 unk_50;
    u32 unk_54;
    f32 unk_58;
    f32 unk_5C;
} Target;

typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x1F8];
} Item;

typedef struct {
    Target *unk_0;
    Item *unk_4;
    Target *unk_8;
} State;


s8 fn_1_5370(s8 arg0, s32 arg1) {
    State *state = (State *)&lbl_1_bss_F68;
    u32 i;
    s8 old;
    u32 num = 0;
    u32 flag = 0;
    u32 t;
    Item *item;
    u32 kind;
    f32 f;

    if (state->unk_0 == 0) {
        return -1;
    }
    t = fn_1_434C();
    fn_1_86624();
    old = state->unk_0->unk_4D;
    state->unk_0->unk_4D = arg0;
    fn_1_435C(state->unk_0->unk_50);

    for (i = 0; i < state->unk_0->num0; i++) {
        fn_1_426C(state->unk_0->list0[i]);
    }
    state->unk_0->num0 = 0;
    fn_1_435C(state->unk_0->unk_54);

    for (i = 0; i < state->unk_0->num1; i++) {
        fn_1_426C(state->unk_0->list1[i]);
    }
    state->unk_0->num1 = 0;

    switch (arg0) {
    case 0:
        fn_1_8298(arg0);
        break;
    case 1:
    case 2:
    case 4:
        fn_1_847C(arg0);
        break;
    case 3:
        fn_1_857C(arg0);
        break;
    }

    switch (state->unk_0->unk_48) {
    case 0:
        num = 1;
        break;
    case 1:
    case 2:
        num = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 7:
        num = 3;
        break;
    case 6:
        num = 3;
        flag = 1;
        break;
    case 8:
        num = 4;
        break;
    case 9:
        flag = 1;
        break;
    case 10:
        num = 1;
        flag = 1;
        break;
    case 11:
        num = 0;
        flag = 0;
        break;
    }
    state->unk_0->unk_49 = num + flag;

    for (i = 0, item = state->unk_4; i < num;
         i++, item = (Item *)((u8 *)item + 0x1FC)) {
        f = fn_1_A6FE8();
        kind = (u8)(state->unk_0->unk_48);
        if ((s8)kind == 1 || (i == 0 && (s8)kind == 3) ||
            (i == 1 && (s8)kind == 4) || (i == 2 && (s8)kind == 5)) {
            f *= 2.0;
        }
        if ((s8)kind == 2) {
            f *= 0.5;
        }
        if ((s8)kind == 0) {
            item->unk_2 = arg1;
        }
        fn_1_8D08(item, f);
        fn_1_435C(state->unk_0->unk_50);
        state->unk_0->list0[state->unk_0->num0++] =
            fn_1_3F8C("GameCameraExec", fn_1_90E0, item, 0x14);
    }

    if (flag) {
        f = fn_1_A6FE8();
        if (arg0 == 4) {
            fn_1_EBE4(state->unk_8, -1, 1, f);
        } else {
            fn_1_EBE4(state->unk_8, arg1, 0, f);
        }
        fn_1_435C(state->unk_0->unk_50);
        state->unk_0->list0[state->unk_0->num0++] =
            fn_1_3F8C("LiveCameraExec", fn_1_EE44, state->unk_8, 0x14);
    }

    fn_1_435C(t);
    return old;
}

typedef struct {
    u8 unk_0;
    u8 unk_1;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    u8 pad_A[0x8];
    s16 unk_12;
    s16 unk_14;
    u8 pad_16[0x1E0 - 0x16];
} fn_1_56B8_Camera;

/* lbl_1_bss_F68 heads a run of three camera pointers */
typedef struct {
    Obj_1_bss_F68_Target *target;
    GameCameraEntry *entries;
    fn_1_56B8_Camera *live;
} fn_1_56B8_Cluster;

extern u32 fn_1_EBE4(void *, s32, u32, f32);
extern void fn_1_EE04(fn_1_56B8_Camera *);

void fn_1_56B8(void) {
    GameCameraEntry *entry;
    u32 count = 0;
    u32 reset;
    u8 i;
    u32 mode;
    f32 scale;
    reset = 0;

    switch ((s8)lbl_1_bss_F68->unk_48) {
    case 0:
        count = 1;
        break;
    case 1:
    case 2:
        count = 2;
        break;
    case 3:
    case 4:
    case 5:
    case 7:
        count = 3;
        break;
    case 6:
        count = 3;
        reset = 1;
        break;
    case 8:
        count = 4;
        break;
    case 9:
        reset = 1;
        break;
    case 10:
        count = 1;
        reset = 1;
        break;
    case 11:
        count = 0;
        reset = 0;
        break;
    }

    entry = game_camera_entries;
    for (i = 0; i < count; i++, entry++) {
        scale = fn_1_A6FE8();
        mode = lbl_1_bss_F68->unk_48;
        if ((s8)mode == 1 || (i == 0 && (s8)mode == 3) ||
            (i == 1 && (s8)mode == 4) ||
            (i == 2 && (s8)mode == 5)) {
            scale *= 2.0;
        }
        if ((s8)mode == 2) {
            scale *= 0.5;
        }
        fn_1_8D08(entry, scale);
        fn_1_8A0C(i);
    }

    if (reset) {
        fn_1_56B8_Camera saved;
        fn_1_56B8_Camera *live;
        fn_1_56B8_Camera *s = &saved;

        scale = fn_1_A6FE8();
        live = (fn_1_56B8_Camera *)live_camera;
        saved = *live;
        fn_1_EBE4(live, 0, 0, scale);
        ((fn_1_56B8_Camera *)live_camera)->unk_0 = s->unk_0;
        ((fn_1_56B8_Camera *)live_camera)->unk_1 = s->unk_1;
        ((fn_1_56B8_Camera *)live_camera)->unk_2 = s->unk_2;
        ((fn_1_56B8_Camera *)live_camera)->unk_4 = s->unk_4;
        ((fn_1_56B8_Camera *)live_camera)->unk_6 = s->unk_6;
        ((fn_1_56B8_Camera *)live_camera)->unk_8 = s->unk_8;
        ((fn_1_56B8_Camera *)live_camera)->unk_12 = s->unk_12;
        ((fn_1_56B8_Camera *)live_camera)->unk_14 = s->unk_14;
        fn_1_EE04((fn_1_56B8_Camera *)live_camera);
    }
}


u8 fn_1_58C4(void) {
    Obj_1_bss_F68_Target *obj = lbl_1_bss_F68;

    if (obj == 0) {
        return 0;
    }
    if ((s8)obj->unk_48 == 0xB) {
        return 1;
    }
    if ((obj->unk_0 & ((u32)1 << 31)) != 0) {
        return 1;
    }
    return obj->unk_49;
}

u32 fn_1_5910(void) {
    Obj_1_bss_F68_Target *obj;

    obj = lbl_1_bss_F68;
    if (obj == 0) {
        return 0;
    }
    if ((obj->unk_0 & (1u << 31)) != 0) {
        return 0;
    }
    return obj->unk_4A;
}


struct Sig_fn_1_549F4_Sig_fn_8006F1F0_fn_8006F1F0_Arg0 { f32 unk_0; f32 unk_4; f32 unk_8; };
struct Sig_fn_1_549F4_fn_1_549F4_Arg1 { u32 unk_0; u16 unk_4; };
extern void fn_1_549F4(struct Sig_fn_1_549F4_Sig_fn_8006F1F0_fn_8006F1F0_Arg0 *, struct Sig_fn_1_549F4_fn_1_549F4_Arg1 *, f32, f32, f32, f32);
extern void fn_8006F4E0(s16 *);
extern u32 fn_1_A7024(f32, f32, f32, f32);
extern s32 fn_1_A5DC4(void);
extern void fn_1_54E00(void *);
extern void *lbl_8006D784(void *);
extern s32 fn_80007CDC(f32 *);
extern s32 fn_80007D58(f32 *);
extern void *lbl_801A66CC;

/* camera mode byte; retail reads it as a signed char */
#define CAM_MODE (*(s8 *)&lbl_1_bss_F68->unk_48)

typedef struct {
    f32 x;
    f32 y;
} CamViewportScale;

typedef struct {
    u8 pad_0[0x58];
    CamViewportScale scale[4];
} CamViewport;

/* REVIEW NOTE: the two setters are inferred. fn_1_5948 reads the camera work pointer again for each
 * component and addresses the scale off the passed pointer, which plain stores through the global
 * do not give. fn_1_8708 reads the same two values back. */
static inline void camera_set_viewport_scale_x(CamViewport *camera, u32 slot, f32 x) {
    camera->scale[slot].x = x;
}

static inline void camera_set_viewport_scale_y(CamViewport *camera, u32 slot, f32 y) {
    camera->scale[slot].y = y;
}

void fn_1_5948(u32 arg0) {
    f32 v6;
    f32 v7;
    f32 v9, v10;
    f32 v14, v11, v12, v13, v15, v16;
    f32 v40, v38;
    f32 *v39, *v41, *v42;
    void *v43;
    f32 v47;
    Obj_1_bss_F68_Target *v4;
    u8 *v1;
    f32 loc_C, loc_8;
    struct Sig_fn_1_549F4_fn_1_549F4_Arg1 loc_10;

    if (CAM_MODE == 11) return;
    lbl_1_bss_F68->unk_4A = arg0;
    if ((lbl_1_bss_F68->unk_0 & 0x80000000) != 0) {
        lbl_8006DD14((u8 *)lbl_801A6D00 + 0x30, lbl_801A66CC);
        v4 = camera_get_state_object();
        camera_update_state(v4);
        fn_8006F4E0((s16 *)&loc_10);
        {
            fn_1_549F4((void *)&((f32 *)v4)[1], &loc_10, *(f32 *)((u8 *)v4 + 0x1C), (v6 = fn_1_A6FE8()), 0.0f, 0.0f);
        }
        fn_1_A7024(*(f32 *)((u8 *)v4 + 0x1C), (v7 = fn_1_A6FE8()), 0.1f, 90000.0f);
        return;
    }
    v9 = fn_1_A5D88();
    v10 = fn_1_A5DB0();
    switch (arg0) {
    case 0:
        switch (CAM_MODE) {
        case 0: case 9: break;
        case 1: case 3:
            v11 = 0.0f;
            v12 = 1.0f;
            v13 = 0.5f;
            v14 = v11;
            lbl_1_bss_F68->unk_58 = v12;
            v15 = v11;
            lbl_1_bss_F68->unk_5C = v13;
            break;
        case 2:
            v11 = 0.0f;
            v12 = 0.5f;
            v13 = 1.0f;
            v14 = v11;
            v15 = v11;
            break;
        case 4:
            v14 = 0.0f;
            v11 = 0.5f;
            v13 = v11;
            v15 = v14;
            v12 = v11;
            break;
        case 5: case 6: case 7: case 8:
            v11 = 0.0f;
            v13 = 0.5f;
            v14 = v11;
            v12 = v13;
            v15 = v11;
            break;
        case 10:
            v11 = 0.0f;
            v13 = 1.0f;
            v12 = v13;
            v15 = 0.2f;
            v14 = v11;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", arg0, CAM_MODE);
            OSPanic("camera.c", 0x252, "camera mode is wrong. by teramoto");
            break;
        }
        v16 = 1.0f;
        break;
    case 1:
        switch (CAM_MODE) {
        case 1:
            v14 = 0.0f;
            v11 = 0.5f;
            v12 = 1.0f;
            v13 = v11;
            v16 = v12;
            break;
        case 2:
            v14 = 0.5f;
            v11 = 0.0f;
            v13 = 1.0f;
            v16 = v13;
            v12 = v14;
            break;
        case 3:
            v14 = 0.0f;
            v11 = 0.5f;
            v16 = 1.0f;
            v13 = v11;
            v12 = v11;
            break;
        case 4:
            v11 = 0.0f;
            v12 = 1.0f;
            v16 = v12;
            v13 = 0.5f;
            v14 = v11;
            break;
        case 5: case 6: case 7: case 8:
            v14 = 0.5f;
            v11 = 0.0f;
            v16 = 1.0f;
            v13 = v14;
            v12 = v14;
            break;
        case 10:
            v11 = 0.75f;
            v13 = 0.22f;
            v12 = v13;
            v16 = 0.2f;
            v14 = v11;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", arg0, CAM_MODE);
            OSPanic("camera.c", 0x28E, "camera mode is wrong. by teramoto");
            break;
        }
        v15 = 0.0f;
        break;
    case 2:
        switch (CAM_MODE) {
        case 3: case 4:
            v11 = 0.5f;
            v14 = v11;
            v13 = v11;
            v12 = v11;
            break;
        case 5:
            v14 = 0.0f;
            v11 = 0.5f;
            v12 = 1.0f;
            v13 = v11;
            break;
        case 6: case 7: case 8:
            v14 = 0.0f;
            v11 = 0.5f;
            v13 = v11;
            v12 = v11;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", arg0, CAM_MODE);
            OSPanic("camera.c", 0x2B1, "camera mode is wrong. by teramoto ");
            break;
        }
        v15 = 0.0f;
        v16 = 1.0f;
        break;
    case 3:
        switch (CAM_MODE) {
        case 6: case 8:
            v11 = 0.5f;
            v14 = v11;
            v13 = v11;
            v12 = v11;
            break;
        default:
            OSReport("loop: %d, mode: %d\n", arg0, CAM_MODE);
            OSPanic("camera.c", 0x2C6, "caemra mode is wrong. by teramoto");
            break;
        }
        v15 = 0.0f;
        v16 = 1.0f;
        break;
    }
    if (CAM_MODE == 0 || CAM_MODE == 9) {
        camera_set_viewport_scale_x((CamViewport *)lbl_1_bss_F68, arg0, 1.0f);
        camera_set_viewport_scale_y((CamViewport *)lbl_1_bss_F68, arg0, 1.0f);
        GXSetViewport(0.0f, 0.0f, v9, v10, 0.0f, 1.0f);
        fn_80074188(0, 0, v9, v10);
    } else {
        v14 *= v9;
        v11 *= v10;
        camera_set_viewport_scale_x((CamViewport *)lbl_1_bss_F68, arg0, v12);
        v12 *= v9;
        camera_set_viewport_scale_y((CamViewport *)lbl_1_bss_F68, arg0, v13);
        v13 *= v10;
        GXSetViewport(v14, v11, v12, v13, v15, v16);
        fn_80074188(v14, v11, v12, v13);
    }
    if ((arg0 == 0 && (CAM_MODE == 9 || (u8)(CAM_MODE - 9) <= 1)) ||
        (arg0 == 3 && CAM_MODE == 6)) {
        v1 = (u8 *)live_camera;
        v38 = *(f32 *)(v1 + 0x58);
        v39 = (f32 *)(v1 + 0xFC);
        v40 = *(f32 *)(v1 + 0x60);
        v41 = (f32 *)(v1 + 0x12C);
        v42 = (f32 *)(v1 + 0x1C);
        v43 = v1 + 0x15C;
    } else if (arg0 == 1 && CAM_MODE == 10) {
        v1 = (u8 *)game_camera_entries;
        v38 = *(f32 *)(v1 + 8);
        v39 = (f32 *)(v1 + 0xAC);
        v40 = *(f32 *)(v1 + 0xC);
        v41 = (f32 *)(v1 + 0xDC);
        v42 = (f32 *)(v1 + 0x10);
        v43 = v1 + 0x15C;
    } else {
        v1 = (u8 *)game_camera_entries + arg0 * 0x1FC;
        v38 = *(f32 *)(v1 + 8);
        v39 = (f32 *)(v1 + 0xAC);
        v40 = *(f32 *)(v1 + 0xC);
        v41 = (f32 *)(v1 + 0xDC);
        v42 = (f32 *)(v1 + 0x10);
        v43 = v1 + 0x15C;
    }
    if (fn_80007CDC(v42) != 0 || fn_80007D58(v41) != 0 ||
        (loc_C = v38, (*(u32 *)&loc_C & 0x7F800000) == 0x7F800000) ||
        (loc_8 = v40, (*(u32 *)&loc_8 & 0x7F800000) == 0x7F800000)) {
        OSReport("camera.c: NaN check error!\n");
        OSReport("  mode: %2d\n", CAM_MODE);
        OSReport("  loop: %2d\n", arg0);
        OSReport("pos->x: %8.3f\n", v42[0]);
        OSReport("pos->y: %8.3f\n", v42[1]);
        OSReport("pos->z: %8.3f\n", v42[2]);
        OSReport("  pers: %8.3f\n", v38);
        OSReport("   asp: %8.3f\n", v40);
        v42[0] = 0.0f;
        v42[1] = 0.0f;
        v42[2] = 0.0f;
        lbl_8006D784(v41);
        v38 = 55.0f;
        v40 = fn_1_A6FE8();
    }
    lbl_8006DD14(v39, lbl_801A66CC);
    lbl_8006DD14(v41, (u8 *)lbl_801A6D00 + 0x30);
    fn_1_54E00(v43);
    v47 = 0.1f;
    if (v38 < 5.0f) v47 *= 100.0;
    else if (v38 < 15.0f) v47 *= 50.0;
    else if (v38 < 30.0f) v47 *= 10.0;
    if ((s8)fn_1_A5DC4() != 0) {
        switch (lbl_1_bss_F75) {
        case 0: break;
        case 1: v38 *= 0.866025388f; break;
        case 2: v38 *= 0.75f; break;
        }
    }
    fn_1_A7024(v38, v40, v47, 90000.0f);
    fn_1_727C();
}

extern u32 fn_1_435C(u32 value);
extern void fn_1_426C(s16 value);
extern Obj_1_bss_F68_Target *fn_1_45D0(u32, u32, u8 *, u32);
extern void fn_800793D4(Obj_1_bss_F68_Target *, u32, u32);
extern void fn_1_DF74(void);
extern void fn_1_DA6C(LiveCamera *);
extern void fn_1_DE14(LiveCamera *);
extern void fn_1_E174(void);
extern void fn_1_F3D0(LiveCamera *);
s32 fn_1_3FC28(void);
extern void fn_8006CE1C(f32);
extern void fn_1_4BB0(void);
extern void fn_1_4CD8(void);
extern void fn_8006CDFC(u32 *);
extern void fn_1_4060(void);

// Camera mode byte, read as the signed mode number.
static inline s8 camera_mode(Obj_1_bss_F68_Target *camera) {
    return camera->unk_48;
}

void fn_1_627C(void) {
    f32 width;
    f32 height;
    s8 signedMode;
    Obj_1_bss_F68_Target *obj = lbl_1_bss_F68;
    u8 mode = obj->unk_48;
    signedMode = camera_mode(obj);
    if (signedMode == 11 || (obj->unk_0 & 0x80000000) || (s8)mode == 0 || signedMode == 9) {
        return;
    }
    width = fn_1_A5D88();
    height = fn_1_A5DB0();
    GXSetViewport(0.0f, 0.0f, width, height, 0.0f, 1.0f);
    fn_80074188(0, 0, width, height);
}

void fn_1_6394(void) {
    fn_1_DA6C(live_camera);
    fn_1_DE14(live_camera);
    fn_1_E174();
}

 // Update the camera using the active camera object.
void fn_1_63D4(void) {
    fn_1_F3D0(live_camera);
}


typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
} fn_1_6400_F68State;

// Report and clear the three pending camera state values.
void fn_1_6400(void) {
    fn_1_6400_F68State *state;

    state = (fn_1_6400_F68State *)&lbl_1_bss_F68;
    fn_1_46B4(lbl_801A6410.unk_0, state->unk_8, "camera.c", 0x396);
    fn_1_46B4(lbl_801A6410.unk_0, state->unk_4, "camera.c", 0x397);
    fn_1_46B4(lbl_801A6410.unk_0, state->unk_0, "camera.c", 0x398);
    state->unk_8 = 0;
    state->unk_4 = 0;
    state->unk_0 = 0;
}

// Return the camera state byte, or -1 when no camera state is active.
s32 camera_get_state(void) {
    Obj_1_bss_F68_Target *camera = lbl_1_bss_F68;

    if (camera == 0) {
        return -1;
    }

    return camera->unk_48;
}

// Return the camera status when a camera exists and is not marked inactive.
u32 camera_get_status(void) {
    Obj_1_bss_F68_Target *camera = lbl_1_bss_F68;
    u32 status;

    if (camera == 0) {
        status = 0;
    } else if ((camera->unk_0 & ((u32)1 << 31)) != 0) {
        status = 0;
    } else {
        status = camera->unk_4A;
    }

    return ((u32)fn_1_6514(status));
}

s32 fn_1_6514(s32 value) {
    Obj_1_bss_F68_Target *camera = lbl_1_bss_F68;
    s8 mode;

    if (camera == 0) {
        return -1;
    }
    if ((camera->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }

    mode = camera->unk_48;
    switch (mode) {
    case 9:
        return 2;
    case 10:
        return (value == 0) + 1;
    case 6:
        return (value == 3) + 1;
    }

    switch (game_camera_entries[value].unk_A8) {
    case 0:
        return 1;
    case 1:
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    case 5:
        return 6;
    default:
        return -1;
    }
}


extern u8 lbl_1_bss_1014;


extern f32 lbl_8006D6FC(f32 *value, void *target);
extern f32 lbl_1_bss_10C0[6];

u32 camera_get_flags(void) {
    // Reports the active camera object's top-bit flag, or zero when no object is active.
    if (lbl_1_bss_F68 != 0) {
        return lbl_1_bss_F68->unk_0 & (1u << 31);
    }

    return 0;
}


// Dispatches to the camera update routine selected by the returned camera state.
void camera_update(void) {
    __typeof__(lbl_1_bss_F68) state = camera_get_state_object();

    if (((state->unk_0 >> 30) & 1) != 0) {
        fn_1_BD54();
    } else {
        fn_1_B870();
    }
}

// Updates the camera state through the active or standard camera path.
void camera_update_state(__typeof__(lbl_1_bss_F68) state) {
    if ((state->unk_0 >> 30) & 1) {
        camera_get_extended_state_storage(state);
        lbl_8006DBAC();
    } else {
        fn_8006F038(&state->unk_4, &state->unk_4 + 6,
                     *((s16 *)&state->unk_4 + 14));
    }

    lbl_8006DCDC();
}

typedef Obj_1_bss_F68_Target fn_1_66B8_Obj;

struct fn_1_66B8_Global {
	u8 *unk_0;
	u8 *unk_4;
	u8 *unk_8;
};

struct fn_1_66B8_Vec {
	f32 x;
	f32 y;
	f32 z;
};

s32 fn_1_66B8(void *arg0, f32 arg1) {
	struct fn_1_66B8_Vec v;
	u8 *a;
	struct fn_1_66B8_Global *g = (struct fn_1_66B8_Global *)&lbl_1_bss_F68;
	u32 off;
	u32 i;
	u8 *sel;
	s32 ret = 0;

	if (g->unk_0 == 0) {
		return 0;
	}
	if (arg0 == 0) {
		arg0 = &v;
		psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
				 mathutilData->mtxA[0][3]);
	}
	fn_1_550A8();
	lbl_8006DAEC();
	for (i = 0, off = 0; i < ((fn_1_66B8_Obj *)g->unk_0)->unk_49; i++) {
		if ((i == 0 && ((s8)((fn_1_66B8_Obj *)g->unk_0)->unk_48 == 9
					  || (s8)((fn_1_66B8_Obj *)g->unk_0)->unk_48 == 10))
			|| (i == 3 && (s32)((fn_1_66B8_Obj *)g->unk_0)->unk_48 == 6)) {
			sel = g->unk_8 + 0x12C;
			a = g->unk_8 + 0x15C;
		} else if (i == 1 && (s32)((fn_1_66B8_Obj *)g->unk_0)->unk_48 == 10) {
			sel = g->unk_4 + 0xDC;
			a = g->unk_4 + 0x15C;
		} else {
			sel = g->unk_4 + off + 0xDC;
			a = g->unk_4 + off + 0x15C;
		}
		fn_1_54E00(a);
		lbl_8006DBAC(sel);
		if (fn_1_54E34(arg0, arg1) != 0) {
			ret = 1;
			break;
		}
		off += 0x1FC;
	}
	lbl_8006DB30();
	fn_1_550E0();
	return ret;
}


extern u8 lbl_1_bss_1014;


extern f32 lbl_8006D6FC(f32 *value, void *target);
extern f32 lbl_1_bss_10C0[6];


struct fn_1_681C_Copy12 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

struct fn_1_681C_Entry {
    u8 pad_0[0x10];
    struct fn_1_681C_Copy12 unk_10;
    u8 pad_1C[0x1FC - 0x1C];
};

struct fn_1_681C_Other {
    u8 pad_0[0x1C];
    struct fn_1_681C_Copy12 unk_1C;
};




void fn_1_681C(u8 index, u32 *output) {
    struct fn_1_681C_Entry *entries;
    s8 mode;

    if (lbl_1_bss_F68 == 0) {
        return;
    }

    mode = lbl_1_bss_F68->unk_48;

    switch (mode) {
    case 9:
    case 10:
        *(struct fn_1_681C_Copy12 *)output = ((struct fn_1_681C_Other *)live_camera)->unk_1C;
        return;
    default:
        entries = (struct fn_1_681C_Entry *)game_camera_entries;
        *(struct fn_1_681C_Copy12 *)output = entries[index].unk_10;
        return;
    }
}


struct fn_1_6898_Copy12 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

struct fn_1_6898_Entry {
    u8 pad_0[0x1C];
    struct fn_1_6898_Copy12 unk_1C;
    u8 pad_28[0x1FC - 0x28];
};

struct fn_1_6898_Other {
    u8 pad_0[0x28];
    struct fn_1_6898_Copy12 unk_28;
};




void fn_1_6898(u8 index, u32 *output) {
    struct fn_1_6898_Entry *entries;
    s8 mode;

    if (lbl_1_bss_F68 == 0) {
        return;
    }

    mode = lbl_1_bss_F68->unk_48;

    switch (mode) {
    case 9:
    case 10:
        *(struct fn_1_6898_Copy12 *)output = ((struct fn_1_6898_Other *)live_camera)->unk_28;
        return;
    default:
        entries = (struct fn_1_6898_Entry *)game_camera_entries;
        *(struct fn_1_6898_Copy12 *)output = entries[index].unk_1C;
        return;
    }
}


struct fn_1_6914_Copy12 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

struct fn_1_6914_Entry {
    u8 pad_0[0x28];
    struct fn_1_6914_Copy12 unk_28;
    u8 pad_34[0x1FC - 0x34];
};

struct fn_1_6914_Other {
    u8 pad_0[0x4C];
    struct fn_1_6914_Copy12 unk_4C;
};




void fn_1_6914(u8 index, u32 *output) {
    struct fn_1_6914_Entry *entries;
    s8 mode;

    if (lbl_1_bss_F68 == 0) {
        return;
    }

    mode = lbl_1_bss_F68->unk_48;

    switch (mode) {
    case 9:
    case 10:
        *(struct fn_1_6914_Copy12 *)output = ((struct fn_1_6914_Other *)live_camera)->unk_4C;
        return;
    default:
        entries = (struct fn_1_6914_Entry *)game_camera_entries;
        *(struct fn_1_6914_Copy12 *)output = entries[index].unk_28;
        return;
    }
}


struct fn_1_6990_Copy12 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

struct fn_1_6990_Entry {
    u8 pad_0[0x64];
    struct fn_1_6990_Copy12 unk_64;
    u8 pad_70[0x1FC - 0x70];
};

struct fn_1_6990_Other {
    u8 pad_0[0x70];
    struct fn_1_6990_Copy12 unk_70;
};




void fn_1_6990(u8 index, u32 *output) {
    struct fn_1_6990_Entry *entries;
    s8 mode;

    if (lbl_1_bss_F68 == 0) {
        return;
    }

    mode = lbl_1_bss_F68->unk_48;

    switch (mode) {
    case 9:
    case 10:
        *(struct fn_1_6990_Copy12 *)output = ((struct fn_1_6990_Other *)live_camera)->unk_70;
        return;
    default:
        entries = (struct fn_1_6990_Entry *)game_camera_entries;
        *(struct fn_1_6990_Copy12 *)output = entries[index].unk_64;
        return;
    }
}

typedef struct {
    Obj_1_bss_F68_Target *state;
    u8 *table;
    u8 *result;
} Globals;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void fn_1_6A0C(u32 value, void *output) {
    
    u8 *ptr;

    if (lbl_1_bss_F68 != 0) {
        switch ((s8)lbl_1_bss_F68->unk_48) {
        case 9:
        case 10:
            ptr = (u8 *)live_camera + 0x7c;
            lbl_8006DD14(ptr, output);
            break;
        default:
            ptr = (u8 *)game_camera_entries + (value & 0xff) * 0x1fc + 0x34;
            lbl_8006DD14(ptr, output);
            break;
        }
    }
}

// Return the normalized camera status, treating inactive states as zero.
s16 camera_get_mode(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;
    s32 value;
    s16 result;

    if (state == 0) {
        value = 0;
    } else if ((state->unk_0 & ((s32)1 << 31)) != 0) {
        value = 0;
    } else {
        value = state->unk_4A;
    }

    result = fn_1_6B48(value);
    if (result == 0xff) {
        result = -1;
    }

    return result;
}

s16 camera_get_output(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;
    u32 result;

    // Return the camera output only when the state is active and ready.
    if ((s8)state->unk_48 == 6) {
        if (state == 0) {
            result = 0;
        } else if ((state->unk_0 & ((s32)1 << 31)) != 0) {
            result = 0;
        } else {
            result = state->unk_4A;
        }

        if (result == 3) {
            return live_camera->unk_6;
        }
    }

    return -1;
}

typedef struct {
    u32 unk_0;
    u8 pad_4[0x44];
    u8 unk_48;
} fn_1_6B48_CameraState;

typedef struct {
    u8 pad_0[0x6];
    s16 value;
} fn_1_6B48_CameraValue;

typedef struct {
    u8 pad_0[0x2];
    s16 value;
    u8 pad_4[0x1f8];
} fn_1_6B48_CameraEntry;

typedef struct {
    fn_1_6B48_CameraState *state;
    fn_1_6B48_CameraEntry *entries;
    fn_1_6B48_CameraValue *value;
} CameraGlobals;


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


s16 fn_1_6B48(s32 index) {
    fn_1_6B48_CameraState * state;
{
    
    state = (fn_1_6B48_CameraState *)lbl_1_bss_F68;

    if (state == 0) {
        return -1;
    }

    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return -1;
    }

    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        return ((fn_1_6B48_CameraValue *)live_camera)->value;
    case 11:
        return -1;
    default:
        return game_camera_entries[index].unk_2;
}
    }
}






static inline void change_camera(u32 buttons, GameCameraEntry *entries) {
    s16 old_index;
    u32 new_index;
    u16 flags = buttons;

    old_index = entries->unk_2;
    new_index = old_index;
    if (((flags >> 1) & 1) != 0) {
        new_index = old_index + 1;
        if ((s16)new_index == fn_1_86624()) {
            new_index = 0;
        }
    } else if ((flags & 1) != 0) {
        new_index = old_index - 1;
        if ((s16)new_index < 0) {
            new_index = (s16)(fn_1_86624() - 1);
        }
    }
    if ((s16)new_index == old_index) {
        return;
    }
    game_camera_entries->unk_2 = (s16)new_index;
    fn_1_86254(old_index)->active = -1;
    fn_1_86254((s16)new_index)->active = 0;
}
void fn_1_6BC0(u32 lab_unused0, u32 lab_unused1, u32 lab_unused2) {
    Obj_1_bss_F68_Target *state;
    state = lbl_1_bss_F68;
    if (state == 0) {
        return;
    }
    if ((s8)state->unk_48 != 0) {
        return;
    }
    change_camera(lbl_1_bss_9F8[0].pressed.buttons, game_camera_entries);
}

void camera_set_result(s16 value) {
    // Update the camera result only while the camera state is active.
    if (lbl_1_bss_F68 != 0) {
        game_camera_entries->unk_2 = value;
    }
}

// Forward the camera state's status to the next update stage.
void camera_forward_status(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;
    u32 value;

    if (state == 0) {
        value = 0;
    } else if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        value = 0;
    } else {
        value = state->unk_4A;
    }

    fn_1_6D2C(value);
}


typedef struct {
    Obj_1_bss_F68_Target *unk_0;
    u32 unk_4;
    u32 unk_8;
} F68State;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


u32 fn_1_6D2C(u32 index) {
    
    Obj_1_bss_F68_Target *obj;
    u8 *row;
    s8 mode;

    obj = lbl_1_bss_F68;

    if (obj == 0) {
        OSPanic("camera.c", 0x546, "CMN is NULL in camera.c");
        return 0;
    }

    if (obj->unk_0 & 0x80000000) {
        return *(u32 *)camera_get_state_object();
    }

    mode = obj->unk_48;

    switch (mode) {
case 9: case 10: {

        return *(u32 *)((u8 *)live_camera + 0xC);
    
} break;
default: {

        row = (u8 *)game_camera_entries;
        return row[index * 0x1FC + 4];
    
} break;
}
}









typedef struct {
    u32 unk_0;
    u8 pad[8];
    u32 unk_C;
} F6DD0Other;

void fn_1_6DD0(u8 index) {
    
    s8 mode;

    lbl_8006DD14((u8 *)lbl_801A6D00 + 0x30, lbl_801A66CC);
    if (lbl_1_bss_F68 == 0) {
        OSPanic("camera.c", 0x564, "CMN is NULL in camera.c");
    }
    if ((lbl_1_bss_F68->unk_0 & ((u32)1 << 31)) != 0) {
        *(u32 *)camera_get_state_object() |= ((u32)1 << 31);
    }
    mode = lbl_1_bss_F68->unk_48;
    switch (mode) {
    case 9:
    case 10:
        ((F6DD0Other *)live_camera)->unk_C |= ((u32)1 << 31);
        break;
    default: {
        /* The entry's flag byte takes the low byte of the bit-31 flag (0): retail keeps the
         * byte read/modify/write with a zero `ori`. */
        u8 *row = (u8 *)game_camera_entries;
        row[index * 0x1FC + 4] |= (u32)1 << 31;
        break;
    }
    }
}

u32 fn_1_6EC0(u8 index) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;

    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        return 0;
    }

    return game_camera_entries[index].unk_A8 == 0;
}

// Return whether the camera state is active and has the expected mode.
u32 camera_is_mode_0x0b(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;

    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }
    return (s8)state->unk_48 == 0x0B;
}

s32 fn_1_6F84(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;
    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        if (live_camera->unk_2 == 4) {
            return 1;
        }
        return 0;
    }

    return 0;
}

s32 fn_1_7000(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;

    if (state == 0) {
        return 0;
    }
    if ((state->unk_0 & ((u32)1 << 31)) != 0) {
        return 0;
    }

    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        if (live_camera->unk_2 == 5) {
            return 1;
        }
        return 0;
    }

    return 0;
}

typedef struct {
    u8 pad_0[2];
    s16 unk_2;
    u8 pad_4[0x1F8];
} fn_1_707C_Entry;

typedef struct {
    u8 pad_0[0x6];
    s16 unk_6;
} fn_1_707C_Flag;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


static inline fn_1_707C_Flag * fn_1_707C_read_pointer(void) { return (fn_1_707C_Flag *)live_camera; }
s32 fn_1_707C(u8 arg0) {
    u32 i;
    s32 value;
    fn_1_707C_Entry *cur;
    u32 count;
    u32 id;
    fn_1_707C_Entry *entries;
    fn_1_707C_Flag *flags;
    Obj_1_bss_F68_Target *obj;
    fn_1_707C_Entry * fzgx_live;

    if ((obj = (Obj_1_bss_F68_Target *)lbl_1_bss_F68) == 0) {
        return 0;
    }

    fzgx_live = (fn_1_707C_Entry *)game_camera_entries;
    entries = fzgx_live;
    i = 0;
    id = arg0;
    count = obj->unk_49;
    flags = fn_1_707C_read_pointer();
    cur = entries;

    {
    u32 fzgx_loop_i_1063;
for (fzgx_loop_i_1063 = 0; fzgx_loop_i_1063 < count; fzgx_loop_i_1063++) {
        if ((fzgx_loop_i_1063 == 0 && ((s8)obj->unk_48 == 9 || (s8)obj->unk_48 == 10)) ||
            (fzgx_loop_i_1063 == 3 && (s8)obj->unk_48 == 6)) {
            value = flags->unk_6;
        } else if (fzgx_loop_i_1063 == 1 && (s8)obj->unk_48 == 10) {
            value = entries->unk_2;
        } else {
            value = cur->unk_2;
        }
        if (value == id) {
            return 1;
        }
        cur = (fn_1_707C_Entry *)((u8 *)cur + 0x1FC);
    }
    i = fzgx_loop_i_1063;
}
    return 0;
}

void camera_set_entry_field_0xa8(u8 index, s16 value) {
    // Store the selected camera entry's parameter.
    game_camera_entries[index].unk_A8 = value;
}

void fn_1_715C(u8 index, s16 value) {
    // Toggle the camera effect associated with this entry before storing its state.
    if (game_camera_entries[index].unk_A8 == 0 && index < 4) {
        if (value == 0) {
            if (lbl_1_bss_F78 == 0) {
                fn_1_A2DF4(index, 0xa5000000U, 8);
                lbl_1_bss_F78 = 1;
            }
        } else if (game_camera_entries[index].unk_A4 == 0 &&
                   lbl_1_bss_F78 != 0) {
            fn_1_A2DF4(index, 0xa5000000U,
                       (&lbl_1_bss_6F1E4.unk_8)[index * 10]);
            lbl_1_bss_F78 = 0;
        }
    }

    game_camera_entries[index].unk_A4 = value;
}

s16 camera_get_entry_field_0xa8(u32 index) {
    // Return the selected camera entry's stored value.
    return game_camera_entries[(u8)index].unk_A8;
}

s16 camera_get_entry_field_0xa4(u32 index) {
    // Return the selected camera entry's stored value.
    return game_camera_entries[(u8)index].unk_A4;
}




void fn_1_727C(void) {
    u32 camera_index;
    
    s8 status;
    u8 index;

    
    index = fn_1_86624();
    camera_index = lbl_1_bss_F68->unk_4A;
    if (!(lbl_1_bss_F68 != 0 && index != 0 && (lbl_1_bss_6EAB4 & 0x20) == 0
        && fn_1_3F864() != 0 && fn_1_4C10() == 0 && lbl_1_bss_6F244[0] != 0
        && lbl_1_bss_6EAC6 != 0)) {
        return;
    } else {
        switch (fn_1_3F0C8()) {
            case 0x25:
                return;
            default:
                goto ok; /* Keep the verified branch to ok. */
        }
        return;
    ok:
        status = lbl_1_bss_F68->unk_48;
        switch (status) {
        case 0: case 1: case 2: case 3: case 4:
        case 5: case 6: case 7: case 8: case 10:
            fn_1_739C( (Vec *)(void *)((u8 *)game_camera_entries + camera_index * 0x1fc + 0x10), index, 4);
            break;
        case 9:
            fn_1_739C( (Vec *)(void *)((u8 *)live_camera + 0x1c), index, 4);
            break;
        }
    }
}

f32 lbl_1_data_35C8[8] = { 1.0f, 1.0f, 0.8f, 0.7f, 0.4f, 0.3f, 0.2f, 0.1f };


typedef struct {
    u8 pad_0[0x6];
    s16 unk_6;
} CameraValue;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad_7;
    u16 unk_8;
    u8 unk_A;
    u8 pad_B;
    f32 unk_C;
    f32 unk_10;
} SoundSlot;

extern void fn_1_862D4(s32, Vec *);
extern void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
extern f32 fn_1_86544(s32);
extern void fn_1_A358C(s32);

extern u32 lbl_801A66C8[2];
extern s8 lbl_1_bss_6F2C4;
extern u32 lbl_1_bss_6F2C8[4];
extern u8 lbl_1_bss_6F520[4];


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



static inline s16 camera_get_id(s32 index) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;

    if (state == 0) {
        return -1;
    }
    if ((state->unk_0 & 0x80000000) != 0) {
        return -1;
    }
    switch ((s8)state->unk_48) {
    case 9:
    case 10:
        return live_camera->unk_6;
    case 11:
        return -1;
    default:
        return game_camera_entries[index].unk_2;
    }
}

static inline u32 camera_get_index(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;
    u32 status;

    if (state == 0) {
        status = 0;
    } else if ((state->unk_0 & 0x80000000) != 0) {
        status = 0;
    } else {
        status = state->unk_4A;
    }
    return status;
}

static inline s16 fn_1_739C_camera_get_mode(void) {
    s16 value = camera_get_id(camera_get_index());

    if (value == 0xff) {
        value = -1;
    }
    return value;
}

static inline u32 camera_get_count(void) {
    Obj_1_bss_F68_Target *state = lbl_1_bss_F68;
    s32 kind;

    if (state == 0) {
        return 0;
    }
    kind = state->unk_48;
    if (kind == 11) {
        return 1;
    }
    if ((state->unk_0 & 0x80000000) != 0) {
        return 1;
    }
    return state->unk_49;
}

static inline f32 dist_sq(Vec *a, Vec *b) {
    f32 dx;
    f32 dy;
    f32 dz;

    dx = a->x;
    dx -= b->x;
    dy = a->y;
    dy -= b->y;
    dz = a->z;
    dz -= b->z;
    dx *= dx;
    dx += dy * dy;
    dx += dz * dz;
    return dx;
}

static inline f32 CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

void fn_1_739C(Vec *pos, u8 count, u8 max) {
    s8 first;
    s32 id;
    u32 me;
    u8 level;
    u32 flags;
    u8 prev[4];
    u32 numCams;
    u8 vol;
    s16 mode;
    s8 i;
    s8 j;
    s8 others;
    u8 k;
    u8 slotA;
    u8 slotB;
    f32 speed;
#if VERSION != VERSION_JPN
    s8 m;
#endif
    s8 done;
    u8 gain;
    u32 n;
    s32 found;
    s32 kk;

    SoundTarget *target;
    s8 pan;
    s8 span;
    s8 echoA;
    s8 echoB;
    u8 fade;

    Vec p;
    RaceInfo info;

    mode = fn_1_3F0C8();
    if (mode == 0x27) {
        return;
    }

    id = fn_1_739C_camera_get_mode();
    for (kk = 0; kk < 4; kk++) {
        prev[kk] = ((SoundSlot *)&lbl_1_bss_6F1E4)[kk].unk_1;
    }
    numCams = camera_get_count();
    me = lbl_1_bss_F68->unk_4A;
    if (max > count) {
        max = count;
    }

    for (i = 0; i < count; i++) {
        lbl_1_bss_6F59C[i] = i;
        fn_1_862D4(i, &p);
        ((f32 *)&lbl_1_bss_6F524)[i] = dist_sq(&p, pos);
    }
    qsort(lbl_1_bss_6F59C, count, 1, (int (*)(const void *, const void *))camera_compare_values);

    if (max > 4) {
        lbl_1_bss_6F2C4 = 4;
    } else {
        lbl_1_bss_6F2C4 = max;
    }

    switch (numCams) {
    case 1:
        if (lbl_1_bss_6F2C4 == 1) {
            others = 0;
            first = 0;
        } else if (lbl_1_bss_6F2C4 < 4) {
            others = lbl_1_bss_6F2C4 - 1;
            first = 1;
        } else {
            others = 3;
            first = 1;
        }
        break;
    case 2:
        if (lbl_1_bss_6F2C4 == 2) {
            others = 0;
            first = 0;
        } else if (lbl_1_bss_6F2C4 < 4) {
            if (me == 1) {
                others = 1;
                first = 3;
            } else {
                others = 0;
                first = 0;
            }
        } else {
            others = 1;
            first = me + 2;
        }
        break;
    case 3:
        others = 0;
        first = 0;
        break;
    case 4:
    default:
        others = 0;
        first = 0;
        break;
    }

    for (j = 0; j < count; j++) {
        if (id == lbl_1_bss_6F59C[j]) {
            flags = fn_1_864E8(id);
            level = fn_1_A3D5C(id, &pan, &span, &fade);
            speed = fn_1_86544(id);
            if (mode == 0x28 && fn_1_3FC48() == 0) {
                if (numCams == 1) {
                    speed *= 5.0f;
                } else if (numCams == 2) {
                    speed *= 2.5f;
                } else if (numCams == 3) {
                    speed *= 1.25f;
                }
            }
            speed *= 16.9333324f;
            vol = __OSf32tou8(CLAMP(speed, 1.0f, 127.0f));

            if (lbl_1_bss_6F59C[j] != ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_1) {
                ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_1 = lbl_1_bss_6F59C[j];
                ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_0 |= 3;
            } else {
                ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_0 &= ~1;
            }
            ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_C = ((f32 *)&lbl_1_bss_6F524)[lbl_1_bss_6F59C[j]];
            ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_2 = fade;
            ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_4 = pan;
            ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_5 = span;
            ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_A = level;
            if (((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_0 & 2) {
                u8 now = ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_6;
                u8 d = now - vol;
                if (PPC_ABS(d) > 4) {
                    if (d > 0) {
                        ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_6 = now + 4;
                    } else {
                        ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_6 = now - 4;
                    }
                }
            } else {
                ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_0 &= ~2;
                ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_6 = vol;
            }

            fn_1_A47F4(me, vol, me, &echoA, &echoB);
            if (fade != 0) {
                fn_80067344(1, 0x10, 0xb0270000, fade);
                fn_80067344(1, 0x10, 0xb02a0000, pan);
            }
            fn_1_A4268(id, flags, me, level);
            fn_1_A3654(id, me);
            fn_1_A358C(id);

            if (level != 0) {
                slotA = 0;
                slotB = 0;
                if (flags & 0x880) {
                    fn_1_A2DF4(me, 0xa5100000, 0);
                    fn_1_A2DF4(me, 0xa6000000, 0);
                } else {
                    fn_1_A2DF4(me, 0xa5100000, level);
                    fn_1_A2DF4(me, 0xa5200000, pan);
                    fn_1_A2DF4(me, 0xa6000000, vol);
                }
                for (k = 0; k < numCams; k++) {
                    if (((SoundSlot *)&lbl_1_bss_6F1E4)[k].unk_1 != 0xff && !(fn_1_864E8(((SoundSlot *)&lbl_1_bss_6F1E4)[k].unk_1) & 0x80) &&
                        ((fn_1_86514(((SoundSlot *)&lbl_1_bss_6F1E4)[k].unk_1) >> 29) & 1)) {
                        slotA = k;
                        break;
                    }
                }
                for (k = 0; k < numCams; k++) {
                    if (((SoundSlot *)&lbl_1_bss_6F1E4)[k].unk_1 != 0xff && !(fn_1_864E8(((SoundSlot *)&lbl_1_bss_6F1E4)[k].unk_1) & 0x80) &&
                        ((fn_1_86514(((SoundSlot *)&lbl_1_bss_6F1E4)[k].unk_1) >> 25) & 1)) {
                        slotB = k;
                        break;
                    }
                }
                if (slotA == me) {
                    if (((fn_1_86514(id) >> 29) & 1) && !(flags & 0x80)) {
                        fn_1_A2DF4(4, 0xa5100000, level);
                        fn_1_A2DF4(4, 0xa6000000, vol);
#if VERSION == VERSION_JPN
                    } else if ((lbl_801A66C8[0] & 1) == 0) {
#else
                    } else if (((lbl_801A66C8[0] + 1) & 7) == 0) {
#endif
                        fn_1_A2DF4(4, 0xa6000000, 0);
                    }
                }
                if (slotB == me) {
                    if (((fn_1_86514(id) >> 25) & 1) && !(flags & 0x80)) {
                        fn_1_A2DF4(5, 0xa5100000, level);
                        fn_1_A2DF4(5, 0xa6000000, vol);
#if VERSION == VERSION_JPN
                    } else if (lbl_801A66C8[0] & 1) {
#else
                    } else if (((lbl_801A66C8[0] + 2) & 7) == 0) {
#endif
                        fn_1_A2DF4(5, 0xa6000000, 0);
                    }
                }
                if (((fn_1_86514(id) >> 26) & 1) && fn_1_8652C(id) > 850.0f &&
                    !(((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_0 & 4)) {
                    fn_1_A2D84(0xa90a0700);
                    ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_0 |= 4;
                } else {
                    ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_0 &= ~4;
                }
                switch (lbl_1_bss_F68->unk_48) {
                case 9:
                    fn_1_A2DF4(me, 0xa7000000, echoA);
                    fn_1_A2DF4(me, 0xa7100000, echoB);
                    break;
                default:
#if VERSION == VERSION_JPN
                    if ((lbl_801A66C8[0] & 7) == 0) {
                        fn_1_A2DF4(me, 0xa7000000, 0);
                        fn_1_A2DF4(me, 0xa7100000, 0);
                    }
#else
                    if (((lbl_801A66C8[0] + 3) & 7) == 0) {
                        fn_1_A2DF4(me, 0xa7000000, 0);
                    }
                    if (((lbl_801A66C8[0] + 4) & 7) == 0) {
                        fn_1_A2DF4(me, 0xa7100000, 0);
                    }
#endif
                    break;
                }
            }

            target = ((SoundCar *)fn_1_86254(id))->unk_49C;
            if (target != 0) {
                fn_1_A4BC8(id, me, target);
                if (numCams < 2 && target != 0 && target != (SoundTarget *)-1) {
                    if ((target->unk_7C & 0x1400000) && !(target->unk_7C & 1)) {
                        f32 rate = target->unk_68;
                        u8 tone;
                        u8 pitch;

                        fn_1_3EF14(&info);
                        rate *= 0.0333333351f;
                        tone = __OSf32tou8(rate);

                        pitch = tone + 0x39;
                        if (info.unk_6 == 13) {
                            pitch = tone + 0x32;
                        }
                        fn_80067344(1, 0x10, 0xb02d0000, 0x3d);
                        fn_1_A2DF4(0, 0xa5400000, pitch);
                    } else {
#if VERSION == VERSION_JPN
                        if ((lbl_801A66C8[0] & 1) == 0) {
                            fn_80067344(1, 0x10, 0xb02d0000, 0);
                            fn_1_A2DF4(0, 0xa5400000, 0);
                        }
#else
                        if (((lbl_801A66C8[0] + 5) & 7) == 0) {
                            fn_80067344(1, 0x10, 0xb02d0000, 0);
                        }
                        if (((lbl_801A66C8[0] + 6) & 7) == 0) {
                            fn_1_A2DF4(0, 0xa5400000, 0);
                        }
#endif
                    }
                }
                lbl_1_bss_6F520[me] = target->unk_118;
            }
            lbl_1_bss_6F2C8[me] = flags;
        }
    }

#if VERSION == VERSION_JPN
    for (done = 0, n = 0; done < others; n++)
#else
    for (done = 0, m = 0, n = 0; done < others; n++, m++)
#endif
    {
        if (id == lbl_1_bss_6F59C[n]) {
            continue;
        }
        gain = lbl_1_data_35C8[first] * fn_1_A3D5C(lbl_1_bss_6F59C[n], &pan, &span, &fade);
        speed = fn_1_86544(lbl_1_bss_6F59C[n]);
        if (mode == 0x28 && fn_1_3FC48() == 0) {
            if (numCams == 1) {
                speed *= 5.0f;
            } else if (numCams == 2) {
                speed *= 2.5f;
            } else if (numCams == 3) {
                speed *= 1.25f;
            }
        }
        speed *= 16.9333324f;
        vol = __OSf32tou8(CLAMP(speed, 1.0f, 127.0f));

        if (lbl_1_bss_6F59C[n] != ((SoundSlot *)&lbl_1_bss_6F1E4)[me].unk_1) {
            found = 0;
            for (kk = 0; kk < 4; kk++) {
                if (prev[kk] == lbl_1_bss_6F59C[n]) {
                    found = 1;
                }
            }
            ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_1 = lbl_1_bss_6F59C[n];
            if (!found) {
                ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_0 |= 3;
                ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_8 = lbl_801A66C8[0] % 3 + 1;
                fn_1_A2DF4(first, 0xa5000000, ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_8);
            } else {
                ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_0 &= ~1;
            }
        }
        ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_C = ((f32 *)&lbl_1_bss_6F524)[lbl_1_bss_6F59C[n]];
        ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_2 = fade;
        ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_4 = pan;
        ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_5 = span;
        ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_A = gain;
        if (((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_0 & 2) {
            u8 now = ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_6;
            u8 d = now - vol;
            if (PPC_ABS(d) > 4) {
                if (d > 0) {
                    ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_6 = now + 4;
                } else {
                    ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_6 = now - 4;
                }
            } else {
                ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_0 &= ~2;
            }
        } else {
            ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_6 = vol;
        }

        fn_1_A47F4(first, vol, me, &echoA, &echoB);
        if (fade != 0) {
            fn_80067344(1, 0x10, 0xb0270000, fade);
            fn_80067344(1, 0x10, 0xb02a0000, pan);
        }
        fn_1_A3654(lbl_1_bss_6F59C[n], first);
        fn_1_A358C(lbl_1_bss_6F59C[n]);
        flags = fn_1_864E8(lbl_1_bss_6F59C[n]);
        if (gain != 0 && !(flags & 0x880)) {
#if VERSION != VERSION_JPN
            if (((lbl_801A66C8[0] + m) & 3) == 0)
#endif
            {
                fn_1_A2DF4(first, 0xa5100000, gain);
                fn_1_A2DF4(first, 0xa5200000, pan);
                fn_1_A2DF4(first, 0xa7000000, echoA);
                fn_1_A2DF4(first, 0xa7100000, echoB);
                fn_1_A2DF4(first, 0xa6000000, vol);
            }
            if (((fn_1_86514(lbl_1_bss_6F59C[n]) >> 26) & 1) && fn_1_8652C(lbl_1_bss_6F59C[n]) > 850.0f &&
                !(((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_0 & 4)) {
                fn_1_A2D84(0xa90a0700);
                ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_0 |= 4;
            } else {
                ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_0 &= ~4;
            }
        } else if (((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_1 != 0xff) {
            fn_1_A2DF4(first, 0xa6000000, 0);
            fn_1_A2DF4(first, 0xa5100000, 0);
            ((SoundSlot *)&lbl_1_bss_6F1E4)[first].unk_1 = 0xff;
        }
        lbl_1_bss_6F2C8[first] = flags;
        done++;
        first++;
    }
}




s32 camera_compare_values(const u8 *lhs_index, const u8 *rhs_index) {
    f32 *camera_values = &lbl_1_bss_6F524.unk_0;
    f32 lhs_value = camera_values[*lhs_index];
    f32 rhs_value = camera_values[*rhs_index];

    // Orders two camera indices by their associated values.
    if (lhs_value < rhs_value) {
        return -1;
    }
    if (lhs_value == rhs_value) {
        return 0;
    }
    return 1;
}


// Initializes camera entry selections and updates the camera mode from the available entries.
void fn_1_8298(s8 arg0) {
    s8 found;
    s8 count;
    s32 i;

    found = 0;
    count = fn_1_86624();

    for (i = 0; i < 4; i++) {
        game_camera_entries[i].unk_2 = -1;
    }

#if VERSION == VERSION_JPN
    if (lbl_1_bss_F74 != 0) {
        for (i = 0; i < lbl_1_bss_F74; i++) {
            game_camera_entries[i].unk_2 = i;
        }
        found = lbl_1_bss_F74;
        lbl_1_bss_F74 = 0;
    } else
#endif
    for (i = 0; i < count; i++) {
        s8 index = ((s8)fn_1_86634(i));

        if (index != -1) {
            found++;
            game_camera_entries[index].unk_2 = i;
        }
    }

    switch (found) {
    case 0:
        OSPanic("camera.c", VERSION_SELECT(0x7d2, 0x7d2, 0x7cc), "no car camera set.");
        break;
    case 1:
        lbl_1_bss_F68->unk_48 = 0;
        break;
    case 2:
        switch (lbl_1_bss_F68->unk_4B) {
        case 0:
            lbl_1_bss_F68->unk_48 = 1;
            break;
        case 1:
            lbl_1_bss_F68->unk_48 = 2;
            break;
        }
        break;
    case 3:
        switch (lbl_1_bss_F68->unk_4C) {
        case 0:
            lbl_1_bss_F68->unk_48 = 3;
            break;
        case 1:
            lbl_1_bss_F68->unk_48 = 4;
            break;
        case 2:
            lbl_1_bss_F68->unk_48 = 5;
            break;
        case 3:
            lbl_1_bss_F68->unk_48 = 6;
            break;
        case 4:
            lbl_1_bss_F68->unk_48 = 6;
            break;
        }
        break;
    case 4:
        lbl_1_bss_F68->unk_48 = 8;
        break;
    }
}


typedef struct {
    u8 pad_0[0x48];
    u8 unk_48;
} CameraObject;

typedef struct {
    u8 pad_0[0x6];
    s16 unk_6;
    u8 pad_8[0x4];
    u32 unk_C;
    u8 pad_10[0x8];
    s32 unk_18;
} CameraTable;

typedef struct {
    u8 pad_0[0x2];
    s16 unk_2;
} Fn847C_CameraEntry;

typedef struct {
    CameraObject *unk_0;
    Fn847C_CameraEntry *unk_4;
    CameraTable *unk_8;
    u8 pad_C[0x8];
    s8 unk_14;
} Fn847C_CameraState;


void fn_1_847C(s8 mode) {
    s32 i;

    lbl_1_bss_F7C = fn_1_86624();
    live_camera->unk_6 = -1;
    for (i = 0; i < lbl_1_bss_F7C; i++) {
        if (fn_1_86634(i) == 0) {
            live_camera->unk_6 = i;
            break;
        }
    }
    if (*(s32 *)((u8 *)live_camera + 0x18) != 0) {
        *(u32 *)((u8 *)live_camera + 0xC) |= 0x100000;
    }
    if (mode == 1) {
        lbl_1_bss_F68->unk_48 = 9;
    } else if (mode == 2) {
        lbl_1_bss_F68->unk_48 = 10;
        game_camera_entries->unk_2 = live_camera->unk_6;
    } else if (mode == 4) {
        lbl_1_bss_F68->unk_48 = 9;
    }
}


extern u8 lbl_1_bss_1014;


extern f32 lbl_8006D6FC(f32 *value, void *target);
extern f32 lbl_1_bss_10C0[6];


typedef struct {
    u32 unk_0;
    u16 entries[15];
    s16 unk_22;
    u16 unk_24;
    u8 pad_26[0x1E];
    s16 unk_44;
    u16 unk_46;
    u8 unk_48;
    u8 unk_49;
    u8 unk_4A;
    u8 unk_4B;
    u8 unk_4C;
    u8 unk_4D;
    u8 pad_4E[2];
    u32 unk_50;
} fn_1_857C_Fn847C_CameraState;

extern u32 lbl_1_bss_7ADE8[40];





extern void fn_1_DCE60(void *);
extern void fn_1_DCED0(void);

void fn_1_857C(s8 arg0) {
    s16 index;
    s16 result;

    (*(fn_1_857C_Fn847C_CameraState * *)&lbl_1_bss_F68)->unk_48 = 0xb;
    lbl_1_data_3310 = lbl_1_bss_7ADE8;
    fn_1_A6FE8();
    fn_1_DCE60(lbl_1_data_3310);
    fn_1_435C((*(fn_1_857C_Fn847C_CameraState * *)&lbl_1_bss_F68)->unk_50);
    result = fn_1_3F8C("FixCameraExec", fn_1_DCED0, lbl_1_data_3310, 0x14);
    {
        fn_1_857C_Fn847C_CameraState *camera = (*(fn_1_857C_Fn847C_CameraState * *)&lbl_1_bss_F68);
        index = camera->unk_22;
        camera->unk_22 = index + 1;
        camera->entries[index] = result;
    }
}

// Returns the selected camera entry value for an 8-bit camera index.
s16 camera_get_entry_field_0x2(u32 index) {
    return game_camera_entries[(u8)index].unk_2;
}

// Cache the selected camera value for subsequent camera processing.
void camera_set_selected_value(u8 value) {
    lbl_1_bss_F74 = value;
}

// Store the camera state flag used by subsequent camera updates.
void camera_set_state_flag(u8 value) {
    lbl_1_bss_F75 = value;
}

// Reads the camera values, falling back when the camera state cannot provide them.
s32 camera_get_values(f32 *value0, f32 *value1) {
    f32 result0;
    f32 result1;
    s32 mode;
    Obj_1_bss_F68_Target *obj;
    f32 fallback;

    obj = lbl_1_bss_F68;
    if (obj == 0) {
        mode = 0;
    } else if ((obj->unk_0 & ((u32)1 << 31)) != 0) {
        mode = 0;
    } else {
        mode = obj->unk_4A;
    }

    if (fn_1_8708(mode, &result0, &result1) != 0) {
        *value0 = result0;
        *value1 = result1;
        return 1;
    }

    fallback = 0.0f;
    *value0 = fallback;
    *value1 = fallback;
    return -1;
}

s32 fn_1_8708(s32 mode, f32 *value0, f32 *value1) {
    Obj_1_bss_F68_Target **pp;
    Obj_1_bss_F68_Target *obj;

    pp = &lbl_1_bss_F68;
    if (*pp == 0) {
        return -1;
    }
    obj = *pp;
    if ((obj->unk_0 & 0x80000000) != 0) {
        *value0 = 1.0f;
        *value1 = 1.0f;
        return 1;
    }
    *value0 = ((f32 (*)[2])((u8 *)obj + 0x58))[mode][0];
    *value1 = ((f32 (*)[2])((u8 *)*pp + 0x58))[mode][1];
    return 1;
}




// Marks the camera state active, accumulates a position delta, and tracks the highest value.
void live_camera_set_shake(s32 value, f32 *delta) {
    LiveCamera *state;

    if (live_camera == 0) {
        OSPanic("camera.c", VERSION_SELECT(0x89a, 0x89a, 0x894), "live_camera is NULL at set shake.\n");
    }

    state = live_camera;
    state->unk_AC = 1;
    state->unk_CC += delta[0];
    state->unk_D0 += delta[1];
    state->unk_D4 += delta[2];

    if (value < 0 || (s32)state->unk_B0 < 0) {
        state->unk_B0 = -1;
    } else if ((s32)state->unk_B0 < value) {
        state->unk_B0 = value;
    }
}


void fn_1_8840(void) {
    LiveCamera *state;
    f32 value;

    if (live_camera == 0) {
        OSPanic("camera.c", VERSION_SELECT(0x8b6, 0x8b6, 0x8b0), "live_camera is NULL at stop shake.\n");
    }

    state = live_camera;
    value = 0.0f;
    state->unk_AC = 0;
    state->unk_B0 = 0;
    state->unk_C0 = value;
    state->unk_C4 = value;
    state->unk_C8 = value;
    state->unk_CC = value;
    state->unk_D0 = value;
    state->unk_D4 = value;
    state->unk_E4 = value;
    state->unk_E8 = value;
    state->unk_EC = value;
    state->unk_E4 = value;
    state->unk_E8 = value;
    state->unk_EC = value;
}





// Updates the selected camera state with a movement delta and tracks its highest value.
void game_camera_set_shake(s16 index, s16 mode, s32 value, f32 *delta) {
    GameCameraEntry *camera;

    if (index < 0) {
        return;
    }

    if (game_camera_entries + index == 0) {
        OSPanic("camera.c", VERSION_SELECT(0x8d1, 0x8d1, 0x8cb), "game_camera is NULL at set shake.\n");
    }

    camera = game_camera_entries + index;
    if (mode != camera->unk_2) {
        fn_1_8A0C(index);
        return;
    }

    camera->unk_10C = 1;
    camera->unk_12C += delta[0];
    camera->unk_130 += delta[1];
    camera->unk_134 += delta[2];
    camera->unk_150 += delta[2];
    camera->unk_154 += delta[1];
    camera->unk_158 += delta[0];

    if (value < 0 || (s32)camera->unk_110 < 0) {
        camera->unk_110 = -1;
    } else if ((s32)camera->unk_110 < value) {
        camera->unk_110 = value;
    }
}


void fn_1_8A0C(s16 index) {
    GameCameraEntry *entry;
    f32 value;

    if (index >= 0) {
        if (game_camera_entries + index == 0) {
            OSPanic("camera.c", VERSION_SELECT(0x8f8, 0x8f8, 0x8f2), "game_camera is NULL at set shake.\n");
        }
        entry = game_camera_entries + index;
        value = 0.0f;
        entry->unk_10C = 0;
        entry->unk_110 = 0;
        entry->unk_120 = value;
        entry->unk_124 = value;
        entry->unk_128 = value;
        entry->unk_12C = value;
        entry->unk_130 = value;
        entry->unk_134 = value;
        entry->unk_144 = value;
        entry->unk_148 = value;
        entry->unk_14C = value;
        entry->unk_144 = value;
        entry->unk_148 = value;
        entry->unk_14C = value;
    }
}

// Initialize camera state before passing the shared camera object onward.
void camera_init(void) {
    fn_1_8D08(game_camera_entries, fn_1_A6FE8());
}

// Return the shared camera object used by the camera system.
LiveCamera *live_camera_get(void) {
    return live_camera;
}

// Return the current camera target object.
GameCameraEntry *game_camera_get(void) {
    return game_camera_entries;
}

