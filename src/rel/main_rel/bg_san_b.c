#include "types.h"
#include "game/spot_light.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"

extern void fn_1_9AD54(void);
extern void bg_cas_update_entries(void);
extern void fn_1_9AD88(void);
extern void fn_1_9A508(void);
extern void bg_cas_init_entries(u32 *, u32);
extern u32 bg_cas_draw_entries();
extern void bg_cas_activate_slot(int);

#include "rel/main_rel/bg_san.h"

extern void bg_san_stage_init();

// Forwards the active background state to the next processing stage.
void bg_san_dispatch_init(void) {
    bg_san_stage_init(lbl_1_data_2A7E0.unk_3C);
}



typedef struct {
    void *unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0xC];
    u32 unk_1C;
    u8 pad_20[0x2C];
    f32 unk_4C;
} Fn1DABB4_Entry;

/* the work memory of the bg_big course */
typedef struct BgBigWork {
    u8 pad_000[0x10];
    s32 count;
    Fn1DABB4_Entry entries[30];
    u8 pad_974[0x2C];
    u32 unk_9A0[84];
    f32 unk_AF0;
    u8 pad_AF4[0xE0];
    u32 unk_BD4;
    CourseFlare flare;
} BgBigWork;

void bg_san_setup_lights(void) {
    BgBigWork *obj;
    u32 tmp[4];
    s32 n;
    s32 i;

    obj = (BgBigWork *)lbl_1_data_2A7E0.unk_3C;
    n = fn_1_58C4();
    for (i = 0; i < n; i++) {
        tmp[i] = obj->unk_9A0[i];
    }
    fn_1_9A508();
    n = fn_1_58C4();
    for (i = 0; i < n; i++) {
        obj->unk_9A0[i] = tmp[i];
    }
    if (obj->unk_BD4 != 0) {
        bg_cas_init_entries(&obj->unk_BD4, 1);
        bg_cas_activate_slot(0);
        bg_cas_activate_slot(1);
        bg_cas_activate_slot(2);
        bg_cas_activate_slot(4);
    }
    lbl_1_data_2A7E0.unk_2C[0] = (void *)bg_cas_draw_entries;
    fn_1_103D28(&obj->flare, 0.6f, 10);
}

#include "rel/main_rel/bg_san.h"

extern void bg_san_stage_update();

// Applies the background transition after the scene reports readiness.
void bg_san_apply_transition(void) {
    Obj_1_data_2A7E0_At3C *background_state = lbl_1_data_2A7E0.unk_3C;

    if (fn_1_58C4() == 1) {
        bg_san_stage_update(background_state);
    }
}

void bg_san_update_scene(void) {
    fn_1_9AD54();
    bg_cas_update_entries();
}

#include "rel/main_rel/bg_san.h"

extern void bg_cas_deactivate_slot(u32 value);
extern void bg_san_stage_step();

// Loads pending background resources before advancing the scene state.
void bg_san_reset_cas_slots(void) {
    BgBigWork *state = (BgBigWork *)lbl_1_data_2A7E0.unk_3C;

    if (state->unk_BD4 != 0) {
        bg_cas_deactivate_slot(0);
        bg_cas_deactivate_slot(1);
        bg_cas_deactivate_slot(2);
        bg_cas_deactivate_slot(4);
    }

    fn_1_103F10(&state->flare);
    bg_san_stage_step(state);
}

#include "rel/main_rel/bg_san.h"

void bg_san_draw_scene(void) {
    fn_1_103F58(&((BgBigWork *)lbl_1_data_2A7E0.unk_3C)->flare);
    fn_1_9AD88();
}

// bg_san_noop: empty in retail (single blr).
void bg_san_noop(void) {
}

// Initialize the background-san subsystem through its shared setup routine.
void bg_san_stage_init(void) {
    fn_1_58C4();
}

// Runs the background sanitation update.
void bg_san_stage_update(void) {
    fn_1_58C4();
}

// Perform the background sanitation step.
void bg_san_stage_step(void) {
    fn_1_58C4();
}

typedef struct {
    u8 pad_0[0x14];
    f32 unk_14;
    u8 pad_18[0xC];
    u32 unk_24;
} Fn1DAB5C_Obj;

s32 bg_san_handle_event_a(s32 mode, Fn1DAB5C_Obj **arg) {
    BgBigWork *dest;
    Fn1DAB5C_Obj *obj;
    u32 val;

    obj = *arg;
    dest = (BgBigWork *)lbl_1_data_2A7E0.unk_3C;
    val = obj->unk_24;
    switch (mode) {
    case 1:
        dest->unk_BD4 = val;
        break;
    case 3:
        dest->unk_AF0 = obj->unk_14;
        break;
    case 4:
        dest->flare.model = (CourseModel *)obj;
        break;
    }
    return 1;
}

typedef struct {
    f32 x, y, z;
} Fn1DABB4_Vec;


extern void lbl_8006D91C(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_z(s16);


typedef struct {
    u32 unk_0;
    u8 pad_4[0x8];
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    s16 unk_18;
    s16 unk_1A;
    s16 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
} Fn1DABB4_Obj;

#define MAX(a, b) (((a) > (b)) ? (a) : (b))

u32 bg_san_handle_event_b(s32 mode, Fn1DABB4_Obj *arg1) {
    BgBigWork *manager;

    manager = (BgBigWork *)lbl_1_data_2A7E0.unk_3C;
    switch (mode) {
    case 0:
        arg1->unk_0 |= 0x02000000;
        break;
    case 1:
        arg1->unk_0 |= 0x02000000;
        break;
    case 2:
    case 3:
        arg1->unk_0 |= 0x02000000;
        break;
    case 4:
        arg1->unk_0 |= 0x04000000;
        if (manager->count < 0x1e) {
            Fn1DABB4_Entry *entry = &manager->entries[manager->count];
            Fn1DABB4_Vec values = {0.0f, 1.0f, 0.0f};
            entry->unk_0 = arg1;
            entry->unk_4 = arg1->unk_C;
            entry->unk_8 = arg1->unk_10;
            entry->unk_C = arg1->unk_14;
            lbl_8006D91C(arg1->unk_1C);
            mathutil_mtxA_rotate_y(arg1->unk_1A);
            mathutil_mtxA_rotate_x(arg1->unk_18);
            lbl_8006E1C0(&values, (u8 *)entry + 0x10);
            lbl_8006D7DC(&arg1->unk_C);
            mathutil_mtxA_rotate_z(arg1->unk_1C);
            mathutil_mtxA_rotate_y(arg1->unk_1A);
            mathutil_mtxA_rotate_x(arg1->unk_18);
            lbl_8006E13C(&arg1->unk_20);
            lbl_8006DB74((u8 *)entry + 0x1C);
            manager->count++;
            entry->unk_4C = MAX(arg1->unk_20, MAX(arg1->unk_24, arg1->unk_28));
        }
        break;
    case 8:
        manager->flare.object = (CourseObject *)arg1;
        break;
    }
    return 1;
}
