#include "fpscr.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/cloth.h"

extern const f32 lbl_1_rodata_78D0;
extern const f32 lbl_1_rodata_78D4;
extern f32 fn_1_9E14C(u32, u32, f32);
extern void fn_1_105744(void);
extern s32 fn_1_106DB4(u32 arg0, u32 arg1);
extern void fn_1_9D0EC(u32, u32, void *, void *);
extern void fn_1_103AA8(void);
extern u32 lbl_1_bss_85288[2];
extern void fn_1_103AD4(void);
extern void fn_1_105768(void);
extern void fn_1_9E5B8(void *);

// Initialize the cloth subsystem and reset its shared state.
void fn_1_102FD0(void) {
    fn_1_105744();
    fn_1_9D0EC(lbl_1_bss_3BE0->unk_54, lbl_1_bss_3BE0->unk_48,
               lbl_1_data_3F244, fn_1_106DB4);
    fn_1_103AA8();
    lbl_1_bss_85288[0] = -1;
    lbl_1_bss_85288[1] = -1;
}

// fn_1_10302C: empty in retail (single blr).
void fn_1_10302C(void) {
}

void fn_1_103030(void) {
    fn_1_103AD4();
    fn_1_105768();
}

// fn_1_103054: empty in retail (single blr).
void fn_1_103054(void) {
}

// Runs the cloth update unless the global state is one of the inactive modes.
void fn_1_103058(void) {
    s16 state = lbl_1_bss_960;

    if (state != 10 && state != 14) {
        fn_1_10576C();
    }
}

typedef struct ClothState {
    u8 _pad68[0x68];
    void *field_68;
    u8 _pad6c[8];
    void *field_74;
    void *field_78;
    u8 field_7c;
} ClothState;

void fn_1_103090(ClothState *self) {
    self->field_74 = self->field_68;
    self->field_78 = &self->field_7c;
}

typedef struct Cloth {
    u8 pad_00[0x68];
    s32 field_68;
    u8 field_6c[4];
    u8 field_70[1];
} Cloth;

void fn_1_1030A4(Cloth *self) {
    if (self->field_68 != 0) {
        fn_1_9E5B8(&self->field_70);
    }
}

typedef struct fn_1_1030D4_Anim {
    f32 start;
    f32 end;
    u8 pad_8[0x6C];
    u32 keys_x;
    u32 count_x;
    u8 pad_7C[0x10];
    u32 keys_y;
    u32 count_y;
    u8 pad_94[0x10];
    u32 keys_z;
    u32 count_z;
} fn_1_1030D4_Anim;

typedef struct fn_1_1030D4_Obj {
    u8 pad_0[0x18];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u16 flags;
    u8 pad_20[0x10];
    fn_1_1030D4_Anim *anim;
} fn_1_1030D4_Obj;

typedef struct fn_1_1030D4_Arg {
    fn_1_1030D4_Obj *obj;
    u32 pad_4;
    u32 flags;
} fn_1_1030D4_Arg;


void fn_1_1030D4(fn_1_1030D4_Arg *arg) {
    fn_1_1030D4_Obj *obj;
    fn_1_1030D4_Anim *anim;
    f32 t;
    f32 len;

    if (!((arg->flags >> 30) & 1)) {
        return;
    }
    obj = arg->obj;
    anim = obj->anim;
    if (obj == 0) {
        return;
    }
    if (anim == 0) {
        return;
    }
    t = lbl_1_data_2A7E0.unk_1C - anim->start;
    len = anim->end - anim->start;
    if (obj->flags & 1) {
        if (t > len) {
            t = len;
        }
    } else {
        t -= (f32)(len * fpscr_floor(t / len));
    }
    t += anim->start;
    t /= lbl_1_rodata_78D0;
    if (anim->count_x != 0) {
        obj->rot_x = lbl_1_rodata_78D4 * fn_1_9E14C(anim->keys_x, anim->count_x, t);
    }
    if (anim->count_y != 0) {
        obj->rot_y = lbl_1_rodata_78D4 * fn_1_9E14C(anim->keys_y, anim->count_y, t);
    }
    if (anim->count_z != 0) {
        obj->rot_z = lbl_1_rodata_78D4 * fn_1_9E14C(anim->keys_z, anim->count_z, t);
    }
}

