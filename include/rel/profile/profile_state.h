#ifndef REL_PROFILE_PROFILE_STATE_H
#define REL_PROFILE_PROFILE_STATE_H

#include "types.h"
#include "version.h"

#include "game/rob.h"
#include "game/main_rel/car_types.h"

/* ProfileState.flags */
#define PROFILE_TAKES_INPUT 0x10000000  /* nothing sets it */
#define PROFILE_KEEP_STATE 0x20000000  /* the scene comes back from the ending movie */
#define PROFILE_TO_MOVIE 0x40000000
#define PROFILE_EXIT 0x80000000

/* ProfileState.anim_flags */
/* profile_state.rob_load_state */
enum {
    PROFILE_ROB_NONE = 0,
    PROFILE_ROB_LOADING = 1,
    PROFILE_ROB_READ = 2, /* the files are in memory */
    PROFILE_ROB_READY = 4,
};

#define PROFILE_ANIM_TAKES_INPUT 0x1
#define PROFILE_ANIM_BIO_SCROLL 0x2000000
#define PROFILE_ANIM_PILOT_FADE 0x4000000
#define PROFILE_ANIM_CLOSE 0x8000000
#define PROFILE_ANIM_OPEN 0x10000000
#define PROFILE_ANIM_LEFT 0x20000000
#define PROFILE_ANIM_RIGHT 0x40000000
#define PROFILE_ANIM_ACTIVE 0x80000000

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

/* The profile screen state (profile_state, owned by main.rel). Each module function sees it
 * through one type; fields whose signedness differs between functions share an offset in a union. */
struct ProfileState {
    union {
        u32 motion_word;
        struct {
            s16 motion;
            u16 unused_halfword;
        };
    };
    u32 flags;
    s16 port;
    s16 language;
    s16 car;
    s16 bio_scroll_line;
    Vec3 eye, target;
    s16 rot_x;
    s16 rot_y;
    s32 panels_hidden;
    s16 color;
    u8 pad_32[2];
    Vec3 pilot_eye, pilot_target;
    u32 anim_flags;
    s16 anim_step;
    s16 anim_timer;
    s16 anim_duration;
    u8 pad_56[2];
    s16 rob_load_state;
    s16 load_call_index;
    u32 rob_lod_mask;
    u32 rob_color_mask;
    void *(*rob_preload_callback)(void);
    void *rob_preload_callback_arg;
    struct ProfileSub pilot;       /* the selected pilot */
    struct ProfileSub partners[3]; /* the other members of a group pilot */
};

extern struct ProfileState profile_state;
void profile_mode_main(void);

#endif
