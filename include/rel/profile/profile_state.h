#ifndef REL_PROFILE_PROFILE_STATE_H
#define REL_PROFILE_PROFILE_STATE_H

#include "types.h"
#include "version.h"

#include "game/rob.h"

/* one 0x4E8-byte record per player panel: a handle and task load_index, then the character (0x74 into the state) */
struct ProfileSub {
    u8 *arc_path;
    s16 load_index;
    u8 pad6[2];
    Rob rob;
};

/* a machine's engine and maker names, per language (English, German, French, Spanish, Italian, Japanese) */
typedef struct {
    char engine[6][0x40];
    char maker[6][VERSION_SELECT(0x40, 0x80, 0x40)];
} ProfileMachineText;

/* one machine of the machine page */
typedef struct {
    u8 pad_0[0x324];
    s32 handle;
    u8 pad_328[0x10];
    void *objects[5][3];
    u8 pad_374[8];
    void *items[49];
} ProfileMachine;

/* The profile screen state (profile_state, owned by main.rel). Each module function sees it
 * through one type; fields whose signedness differs between functions share an offset in a union. */
struct ProfileState {
    union {
        u32 motion_word;
        struct {
            union { s16 motion; u16 motion_unsigned; };
            u16 unused_halfword;
        };
    };
    u32 flags;
    s16 port;
    union { s16 language; u16 language_unsigned; };
    s16 car;
    union { s16 bio_scroll_line; u16 bio_scroll_line_unsigned; };
    f32 eye_x, eye_y, eye_z, target_x, target_y, target_z;
    s16 rot_x;
    s16 rot_y;
    s32 panels_hidden;
    union { s16 color; u16 color_unsigned; };
    u8 pad_32[2];
    f32 pilot_eye_x, pilot_eye_y, pilot_eye_z, pilot_target_x, pilot_target_y, pilot_target_z;
    u32 anim_flags;
    union { s16 anim_step; u16 anim_step_unsigned; };
    union { s16 anim_timer; u16 anim_timer_unsigned; };
    union { s16 anim_duration; u16 anim_duration_unsigned; };
    u8 pad_56[2];
    union { s16 rob_load_state; u16 rob_load_state_unsigned; };
    s16 load_call_index;
    union { u32 rob_lod_mask; s32 rob_lod_mask_signed; };
    u32 rob_color_mask;
    union { void *(*rob_preload_callback)(void); uintptr_t rob_preload_callback_address; };
    u32 rob_preload_callback_arg;
    struct ProfileSub pilot;       /* the selected pilot */
    struct ProfileSub partners[3]; /* the other members of a group pilot */
};

extern struct ProfileState profile_state;
void profile_mode_main(void);

#endif
