/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/scene_models.h"
#include "dol/gxutil.h"
#include "font.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "game/pad.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "psvec.h"

/* The free debug camera and its key editor: fly the camera with the sticks, store two keys and
 * play them back (NORMAL, EASE_OUT, EASE_IN_OUT), print them as table rows for the camera data.
 * Built with -inline on,noauto: retail calls free_camera_save_key, free_camera_begin_playback, free_camera_load_key,
 * free_camera_dump_keys... from free_camera_editor_input instead of inlining them. */

typedef Vec3 CamVec;

/* one camera key: position, look-at point, perspective and roll */
typedef struct {
    u32 flags;
    CamVec pos;  /* 0x04 */
    CamVec at;   /* 0x10 */
    f32 pers;    /* 0x1C */
    s16 roll;    /* 0x20 */
} CamKey;

/* key playback */
typedef struct {
    s32 counter;
    s32 ease_mode;
    s32 total;
    f32 rate;
} CamPlay;

/* ease-in-out playback */
typedef struct {
    f32 t;
    f32 end;
    f32 remaining;
    f32 total;
    f32 speed;
    f32 accel;
} CamEase;



#include "game/pad_state.h"
extern u32 av_system_flags;

extern f32 mathutil_rsqrt(f32);
extern void mathutil_vec_lerp(CamVec *a, CamVec *b, CamVec *out, f32 t);
extern void mathutil_mtxA_rigid_invert(void);
extern void mathutil_calc_look_at_pitch_yaw(CamVec *, CamVec *, s16 *, s16 *);
extern void mathutil_mtxA_to_yaw_pitch_roll(s16 *, s16 *, s16 *);
extern void mathutil_mtxA_nlerp_rotation(f32 position, void *up);
extern void mathutil_mtxA_from_look_dir(void *position, void *up, void *dir);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x(s16);
#else
extern void mathutil_mtxA_rotate_x(s32);
#endif
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern u32 get_line_get_cur_frame(CamVec *, CamVec *, CamVec *, f32 *);
extern void font_set_color(GXColor);
extern void objput_draw_model(void *value);
extern void objput_set_cull_radius_scale(f32 scale);
extern void objput_set_alpha(f32 alpha);
void free_camera_update_on_line(void);
void free_camera_start_ease(f32 start, f32 end, s32 frames);
void free_camera_save_key(u8 index);
void free_camera_load_key(u8 index);
void free_camera_dump_keys(const char *name);
void free_camera_dump_interest(void);
void free_camera_dump_move_pers(const char *name);
void free_camera_dump_fix(const char *name);
void free_camera_begin_playback(void);
void free_camera_update_playback(void);
void free_camera_editor_input(void);
void free_camera_editor_draw(void);

u16 free_camera_line_pitch = 0xF000;  /* pitch of the camera on the driving line */
u8 free_camera_editor_cell = 9;         /* the editor's screen position */
u8 free_camera_editor_item = 3;         /* the editor's selected item */

f32 free_camera_line_offset_x = 0;
u8 free_camera_editor_open = 0;              /* the key editor is open */
u8 free_camera_playing = 0;              /* key playback runs */
CamKey free_camera;
f32 free_camera_interest_dist;
f32 free_camera_marker_alpha;
f32 free_camera_marker_scale;
u8 free_camera_marker_visible;
u8 free_camera_control_enabled;
CamPlay free_camera_play;
f32 free_camera_line_mtx[3][4];
u8 free_camera_view_mtx[0x34];
CamEase free_camera_ease;
CamKey free_camera_keys[2];
CamKey free_camera_before_play;
u32 free_camera_no_value;             /* an editor item without a value points here */

void free_camera_init(CamVec *pos, CamVec *at, s16 roll, f32 pers) {
    f32 dist;

    free_camera.pos = *pos;
    free_camera.at = *at;
    dist = mathutil_vec_distance_sq(&free_camera.pos, &free_camera.at);
    free_camera.pers = pers;
    free_camera.roll = roll;
    free_camera_interest_dist = mathutil_sqrt(dist);
    free_camera_marker_alpha = 1.0f;
    free_camera_marker_scale = 0.1f;
    free_camera_marker_visible = 1;
    free_camera_control_enabled = 1;
    free_camera_editor_open = 0;
    free_camera_playing = 0;
    free_camera_play.counter = 0;
    free_camera_play.ease_mode = 0;
    free_camera_play.total = 200;
    free_camera_play.rate = 0.01f;
}

void free_camera_set_view(CamVec *pos, CamVec *at, s16 roll) {
    free_camera.pos = *pos;
    free_camera.at = *at;
    free_camera.roll = roll;
}

/* LOST CODE (docs/LOST_CODE.md): the code that first used 55.0 is gone. Only the position of the number shows that
 * it existed.
 * STRIPPED-FUNCTION STAND-IN, not original code. Retail .rodata holds 55.0f right after
 * free_camera_init's literals and ahead of free_camera_update_by_pad's zero aggregates, which MWCC creates when it parses
 * free_camera_update_by_pad: only a function compiled between the two creates it there. Retail has no such
 * function (the dead-stripping link removed it; strip_allow.txt), F-Zero AX neither. */
static void camera_c_stripped_pers(void) {
    free_camera.pers = 55.0f;
}

void free_camera_set_marker_look(f32 alpha, f32 scale) {
    free_camera_marker_alpha = alpha;
    free_camera_marker_scale = scale;
}

void free_camera_update_by_pad(void) {
    f32 speed;
    f32 clamped;
    f32 scale;
    u32 buttons;
    s16 rotX;
    s16 rotY;

    if ((pad_any_buttons.pressed.buttons >> 10) & 1) {
        free_camera_marker_visible ^= 1;
    }
    if (free_camera_editor_open != 0) {
        free_camera_editor_input();
        return;
    }
    mathutil_calc_look_at_pitch_yaw(&free_camera.pos, &free_camera.at, &rotX, &rotY);
    speed = free_camera_interest_dist;
    speed = 0.040000000000000008 * speed;
    speed *= (1.0 + 4.0 * pad_axes[0].held.triggerLeft / 140.0);
    clamped = (speed > 50.0) ? 50.0 : speed;
    {
        CamVec offsetA = {0.0f, 0.0f, 0.0f};
        CamVec offsetB = {0.0f, 0.0f, 0.0f};
        CamVec scratch_vec;
        f32 dist;

        if (free_camera_control_enabled != 0 && !PAD_BIT(pad_buttons[0].held.buttons, 6)) {
            offsetA.x = speed * pad_axes[0].held.stickX / 60.0;
            if (PAD_BIT(pad_buttons[0].held.analog, 9)) {
                offsetA.y = clamped * pad_axes[0].held.stickY / 60.0;
            } else {
                offsetA.z = -clamped * pad_axes[0].held.stickY / 60.0;
            }
            offsetB.x = speed * pad_axes[0].held.substickX / 60.0;
            if (PAD_BIT(pad_buttons[0].held.analog, 9)) {
                offsetB.y = clamped * pad_axes[0].held.substickY / 60.0;
            } else {
                offsetB.z = -clamped * pad_axes[0].held.substickY / 60.0;
            }
        }
        mathutil_mtxA_from_translate(&free_camera.pos);
        mathutil_mtxA_rotate_y(rotY);
        mathutil_mtxA_rotate_x(rotX);
        mathutil_mtxA_rotate_z(free_camera.roll);
        mathutil_mtxA_tf_point(&offsetA, &free_camera.pos);
        mathutil_mtxA_rigid_inv_tf_point(&free_camera.at, &scratch_vec);
        scratch_vec.x += offsetB.x;
        scratch_vec.y += offsetB.y;
        scratch_vec.z += offsetB.z;
        mathutil_mtxA_tf_point(&scratch_vec, &free_camera.at);
        scratch_vec.x = free_camera.at.x - free_camera.pos.x;
        scratch_vec.y = free_camera.at.y - free_camera.pos.y;
        scratch_vec.z = free_camera.at.z - free_camera.pos.z;
        dist = mathutil_sum_of_sq_3(scratch_vec.x, scratch_vec.y, scratch_vec.z);
        if (dist < 0.09) {
            scale = 0.3 * mathutil_rsqrt(dist);
            free_camera.at.x = free_camera.pos.x + scratch_vec.x * scale;
            free_camera.at.y = free_camera.pos.y + scratch_vec.y * scale;
            free_camera.at.z = free_camera.pos.z + scratch_vec.z * scale;
        }
    }
    free_camera_interest_dist = mathutil_sqrt(mathutil_vec_distance_sq(&free_camera.pos, &free_camera.at));
    if (PAD_BIT(pad_buttons[0].held.analog, 9) && free_camera_control_enabled != 0) {
        free_camera.roll += PAD_BIT(pad_buttons[0].held.buttons, 0) ? 0x800 : PAD_BIT(pad_buttons[0].held.buttons, 1) ? -0x800 : 0;
        free_camera.pers += PAD_BIT(pad_buttons[0].held.buttons, 2) ? 1 : PAD_BIT(pad_buttons[0].held.buttons, 3) ? -1 : 0;
        free_camera.pers = (free_camera.pers < 0.1) ? 0.1
                          : (free_camera.pers > 90000.0) ? 90000.0 : free_camera.pers;
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
            free_camera.roll = 0;
            free_camera.pers = 55.0f;
        }
    }
}
#define MTXA ((f32(*)[4])LC_BASE)

static inline void track_follow(CamVec *t, CamVec *a) {
    f32 (*src)[4];
    f32 (*dst)[4];
    f32 x;
    f32 z;
    f32 y;

    dst = src = MTXA;
    psvec_set(t, src[2][3], src[1][3], src[0][3]);
    x = free_camera.pos.x += 0.1 * (t->x - free_camera.pos.x);
    y = free_camera.pos.y += 0.1 * (t->y - free_camera.pos.y);
    z = free_camera.pos.z += 0.1 * (t->z - free_camera.pos.z);
    free_camera.at.x += 0.1 * (a->x - free_camera.at.x);
    free_camera.at.y += 0.1 * (a->y - free_camera.at.y);
    free_camera.at.z += 0.1 * (a->z - free_camera.at.z);
    dst[0][3] = x;
    dst[1][3] = y;
    dst[2][3] = z;
}

void free_camera_update_on_line(void) {
    s16 pitch;
    s16 yaw;
    CamVec t;
    CamVec a;
    CamVec b;
    CamVec c;
    f32 value;
    u32 flags;

    free_camera_line_pitch += pad_axes[0].held.substickY * 2;
    free_camera_line_offset_x += 0.02 * pad_axes[0].held.substickX;
    flags = get_line_get_cur_frame(&a, &b, &c, &value);
    mathutil_mtxA_from_look_dir(&a, &b, &c);
    if ((flags & 0x1400000) && !(flags & 1)) {
        mathutil_mtxA_translate_xyz(free_camera_line_offset_x, value, 60.0f);
    } else {
        mathutil_mtxA_translate_xyz(free_camera_line_offset_x, 15.0f, 60.0f);
    }
    mathutil_mtxA_rotate_x(free_camera_line_pitch);
    track_follow(&t, &a);
    mathutil_mtxA_nlerp_rotation(0.9f, free_camera_line_mtx);
    mathutil_mtxA_to_mtx(free_camera_line_mtx);
    mathutil_mtxA_to_yaw_pitch_roll(&yaw, &pitch, &free_camera.roll);
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_to_mtx(free_camera_view_mtx);
}

void free_camera_draw(void) {
    if (free_camera_editor_open != 0) {
        free_camera_editor_draw();
    }
    if (free_camera_marker_visible != 0) {
        mathutil_mtxA_from_mtxB_translate(&free_camera.at);
        mathutil_mtxA_scale_uniform(free_camera_marker_scale);
        objput_set_cull_radius_scale(free_camera_marker_scale);
        gxutil_load_pos_nrm_mtxA();
        objput_set_alpha(free_camera_marker_alpha);
        if (av_system_flags & 1) {
            objput_draw_model(common_models->entries[4].model);
        }
    }
}

void free_camera_start_ease(f32 start, f32 end, s32 frames) {
    f32 difference;
    f32 ratio;
    f32 converted;

    difference = end - start;
    ratio = difference / (((u32)(frames * frames)) >> 2);
    free_camera_ease.t = start;
    free_camera_ease.end = end;
    free_camera_ease.speed = 0.0f;
    free_camera_ease.accel = ratio;
    converted = (u32)frames;
    free_camera_ease.total = converted;
    free_camera_ease.remaining = converted;
}

/* LOST CODE (docs/LOST_CODE.md): the code that first used 0.5 is gone. Only the position of the number shows that it
 * existed.
 * STRIPPED-FUNCTION STAND-IN, not original code. Retail .rodata holds 0.5f between free_camera_start_ease's
 * 0.0f and free_camera_dump_move_pers's 55.0, while its first users (free_camera_update_playback, free_camera_editor_draw) come later. Stripped
 * like camera_c_stripped_pers.
 * Measured for both: under -inline auto a plain static lens reset before free_camera_update_by_pad and a plain static easing step
 * before free_camera_save_key create these two words and free_camera_update_by_pad and free_camera_update_playback still match, but free_camera_editor_input then
 * inlines four functions that retail calls, so the file keeps -inline on,noauto and the helpers stay calls. */
static f32 camera_c_stripped_half(f32 value) {
    return value * 0.5f;
}

typedef struct {
    u32 w[9];
} CamKeyWords;

void free_camera_save_key(u8 index) {
    CamKeyWords *dst = (CamKeyWords *)&free_camera_keys[index];
    CamKeyWords *src = (CamKeyWords *)&free_camera;
    dst->w[0] = src->w[0];
    dst->w[1] = src->w[1];
    dst->w[2] = src->w[2];
    dst->w[3] = src->w[3];
    dst->w[4] = src->w[4];
    dst->w[5] = src->w[5];
    dst->w[6] = src->w[6];
    dst->w[7] = src->w[7];
    dst->w[8] = src->w[8];
}

void free_camera_load_key(u8 index) {
    free_camera_playing = 0;
    free_camera = free_camera_keys[index];
}

void free_camera_dump_keys(const char *name) {
    OSReport("\t{ %3d, %1.3f, {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,},\n",
             free_camera_play.total, free_camera_play.rate,
             free_camera_keys[0].pos.x, free_camera_keys[0].pos.y, free_camera_keys[0].pos.z,
             free_camera_keys[0].at.x, free_camera_keys[0].at.y, free_camera_keys[0].at.z,
             free_camera_keys[0].pers, free_camera_keys[0].roll);
    OSReport("\t              {  0,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f },  %5.1f, %5d, 0,}, %s},\n",
             free_camera_keys[1].pos.x, free_camera_keys[1].pos.y, free_camera_keys[1].pos.z,
             free_camera_keys[1].at.x, free_camera_keys[1].at.y, free_camera_keys[1].at.z,
             free_camera_keys[1].pers, free_camera_keys[1].roll, name);
}

void free_camera_dump_interest(void) {
    OSReport("\t{  %8.3f, %8.3f, %8.3f },\n", free_camera_keys[0].at.x, free_camera_keys[0].at.y,
             free_camera_keys[0].at.z);
}

void free_camera_dump_move_pers(const char *name) {
    if (55.0 == free_camera_keys[0].pers) {
        OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  PERS_DEGREE, %s},\n",
                 free_camera_keys[0].pos.x, free_camera_keys[0].pos.y, free_camera_keys[0].pos.z,
                 free_camera_keys[1].pos.x, free_camera_keys[1].pos.y, free_camera_keys[1].pos.z,
                 free_camera_keys[0].roll, name, free_camera_keys[0].pers);
    } else {
        OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  %11.3f, %s},\n",
                 free_camera_keys[0].pos.x, free_camera_keys[0].pos.y, free_camera_keys[0].pos.z,
                 free_camera_keys[1].pos.x, free_camera_keys[1].pos.y, free_camera_keys[1].pos.z,
                 free_camera_keys[0].roll, free_camera_keys[0].pers, name);
    }
}

void free_camera_dump_fix(const char *name) {
    OSReport("\t{ 00,{  %8.3f, %8.3f, %8.3f }, {  %8.3f, %8.3f, %8.3f }, %5d,  %11.3f, %s},\n",
             free_camera_keys[0].pos.x, free_camera_keys[0].pos.y, free_camera_keys[0].pos.z,
             free_camera_keys[0].at.x, free_camera_keys[0].at.y, free_camera_keys[0].at.z,
             free_camera_keys[0].roll, free_camera_keys[0].pers, name);
}

void free_camera_begin_playback(void) {
    free_camera = free_camera_keys[0];
    free_camera_play.counter = 0;
}

void free_camera_update_playback(void) {
    CamKey from = free_camera_keys[0];
    CamKey to = free_camera_keys[1];
    f32 t;

    switch (free_camera_play.ease_mode) {
    case 0:
        t = (f32)free_camera_play.counter / free_camera_play.total;
        mathutil_vec_lerp(&from.pos, &to.pos, &free_camera.pos, t);
        mathutil_vec_lerp(&from.at, &to.at, &free_camera.at, t);
        free_camera.pers = from.pers + t * (to.pers - from.pers);
        free_camera.roll = from.roll + (s16)(t * (to.roll - from.roll));
        if (free_camera_play.counter >= free_camera_play.total) {
            free_camera_playing = 0;
        }
        break;
    case 3:
        free_camera_ease.remaining -= 1.0f;
        if (free_camera_ease.remaining < free_camera_ease.total / 2.0f) {
            free_camera_ease.speed -= free_camera_ease.accel;
        } else {
            free_camera_ease.speed += free_camera_ease.accel;
        }
        t = free_camera_ease.t + free_camera_ease.speed;
        free_camera_ease.t = t;
        mathutil_vec_lerp(&from.pos, &to.pos, &free_camera.pos, t);
        mathutil_vec_lerp(&from.at, &to.at, &free_camera.at, t);
        free_camera.pers = from.pers + t * (to.pers - from.pers);
        free_camera.roll = from.roll + (s16)(t * (to.roll - from.roll));
        if (free_camera_play.counter >= free_camera_play.total) {
            free_camera_playing = 0;
        }
        break;
    case 2:
        mathutil_vec_lerp(&free_camera.pos, &to.pos, &free_camera.pos, free_camera_play.rate);
        mathutil_vec_lerp(&free_camera.at, &to.at, &free_camera.at, free_camera_play.rate);
        free_camera.pers += free_camera_play.rate * (to.pers - free_camera.pers);
        free_camera.roll += (s32)(free_camera_play.rate * (to.roll - free_camera.roll));
        break;
    }
    free_camera_play.counter++;
}

/* a value stepped past one end of [lo, hi] restarts from the other */
#define WRAP(v, lo, hi) ((v) > (hi) ? (lo) : ((v) < (lo) ? (hi) : (v)))

static inline s32 menu_prev(s32 item) {
    if (item - 1 > 38) return 0;
    return --item < 0 ? 38 : item;
}

static inline s32 menu_next(s32 item) {
    if (item + 1 > 38) return 0;
    return ++item < 0 ? 38 : item;
}

/* The camera editor's input: up/down picks an item, left/right edits or runs it. */
void free_camera_editor_input(void) {
    GamePad *pad = &pad_any_buttons;
    s32 item;
    s32 dir;
    s32 step;
    s32 n;
    s32 v;
    f64 d;

    dir = 0;
    step = 1;
    if ((pad->repeat.buttons >> 8) & 1) {
        dir = 1;
    } else if ((pad->repeat.buttons >> 9) & 1) {
        dir = -1;
    }
    if (pad_axis_values[0].triggerRight) {
        step = 10.0f * pad_axis_values[0].triggerRight;
    }
    item = free_camera_editor_item;
    if (item == 1) {
        n = free_camera_editor_cell;
        n += dir * step;
        if (n > 15) {
            v = 0;
        } else {
            v = n < 0 ? 15 : n;
        }
        free_camera_editor_cell = v;
    }
    if (item == 2 && dir != 0) {
        free_camera_editor_open = 0;
    }
    if (item == 3 && dir != 0) {
        free_camera_save_key(0);
    }
    if ((s32)free_camera_editor_item == 4 && dir != 0) {
        free_camera_save_key(1);
    }
    if ((s32)free_camera_editor_item == 5) {
        d = 0.0001 * dir * step;
        free_camera_play.rate = WRAP(free_camera_play.rate + d, 0.0, 0.5);
    }
    if ((s32)free_camera_editor_item == 6) {
        v = free_camera_play.total + dir * step;
        free_camera_play.total = WRAP(v, 0, 1000);
    }
    if ((s32)free_camera_editor_item == 7 && dir != 0) {
        free_camera_playing = 1;
        free_camera_before_play = free_camera;
        free_camera_play.ease_mode = 0;  /* NORMAL */
        free_camera_begin_playback();
    }
    if ((s32)free_camera_editor_item == 8 && dir != 0) {
        free_camera_playing = 1;
        free_camera_before_play = free_camera;
        free_camera_play.ease_mode = 3;  /* EASE_IN_OUT */
        free_camera_start_ease(0.0f, 1.0f, free_camera_play.total);
        free_camera_begin_playback();
    }
    if ((s32)free_camera_editor_item == 9 && dir != 0) {
        free_camera_playing = 1;
        free_camera_before_play = free_camera;
        free_camera_play.ease_mode = 2;  /* EASE_OUT */
        free_camera_begin_playback();
    }
    if ((s32)free_camera_editor_item == 10 && dir != 0) {
        free_camera_load_key(0);
    }
    if ((s32)free_camera_editor_item == 11 && dir != 0) {
        free_camera_load_key(1);
    }
    if ((s32)free_camera_editor_item == 12 && dir != 0) {
        free_camera_editor_open = 0;
    }
    if ((s32)free_camera_editor_item == 13 && dir != 0) {
        free_camera_dump_keys("NORMAL");
    }
    if ((s32)free_camera_editor_item == 14 && dir != 0) {
        free_camera_dump_keys("EASE_OUT");
    }
    if ((s32)free_camera_editor_item == 15 && dir != 0) {
        free_camera_dump_keys("EASE_IN_OUT");
    }
    if ((s32)free_camera_editor_item == 16 && dir != 0) {
        free_camera_dump_interest();
    }
    if ((s32)free_camera_editor_item == 17 && dir != 0) {
        free_camera_dump_move_pers("STATIC_MOVE_PERS");
    }
    if ((s32)free_camera_editor_item == 18 && dir != 0) {
        free_camera_dump_fix("STATIC_FIX");
    }
    if ((pad->repeat.buttons >> 3) & 1) {
        free_camera_editor_item = menu_prev(free_camera_editor_item);
    } else if ((pad->repeat.buttons >> 2) & 1) {
        free_camera_editor_item = menu_next(free_camera_editor_item);
    }
    if (free_camera_playing != 0) {
        free_camera_update_playback();
    }
    if (((pad_any_buttons.held.buttons >> 10) & 1) && ((pad_any_buttons.pressed.buttons >> 11) & 1)) {
        free_camera_playing = 0;
        free_camera_editor_open = 0;
    }
}


/* one past the camera keys: an item without a value */
#define END_ADDR ((void *)&free_camera_no_value)

/* the field address is advanced through a byte pointer so the offset stays on the
 * address variable (retail: addi r3, r3, 0xc; lfs f1, 0x0(r3)) */
#define ADVANCE(off) p = (void *)((u8 *)p + (off))
#define FIELD(type) (*(type *)p)

#define SELECT_COLOR(n) \
    if ((s32)free_camera_editor_item == (n)) font_set_color(colors[0]); else font_set_color(colors[2])

#define PRINT_VALUE(fmt, val) \
    if (p != END_ADDR) font_printf(fmt, val); else font_print(fmt)

#define PRINT_VALUE2(fmt, val) \
    if (p != END_ADDR) { \
        if (p == END_ADDR) font_printf(fmt, val); else font_printf(fmt, val); \
    } else font_print(fmt)

void free_camera_editor_draw(void) {
    GXColor colors[3] = { { 0x00, 0xFF, 0x00, 0xFF }, { 0x80, 0x80, 0x80, 0xFF }, { 0xFF, 0xFF, 0xFF, 0xFF } };
    u8 idx;
    u16 x;
    u16 y;
    void *p;

    idx = free_camera_editor_cell;
    x = (idx % 4) * 150;
    y = ((idx >> 2) & 0x3F) * 60;
    if (((pad_any_buttons.held.analog >> 8) & 1) == 0) {
        font_reset();
        font_set_z(2.0f);
        font_set_scale(0.5f, 0.5f);
        font_enable_shadow();
        font_set_pos(x, y);

        SELECT_COLOR(0);
        font_print("CAM\x83G\x83" "f\x83" "B\x83^\n");  /* Shift-JIS: "CAM editor" */
        SELECT_COLOR(1);
        p = &free_camera_editor_cell;
        PRINT_VALUE("\x82\xA2\x82\xC7\x82\xA4 ", free_camera_editor_cell);  /* Shift-JIS: "move" */
        SELECT_COLOR(2);
        font_print("\x82\xC6\x82\xB6\x82\xE9\n");  /* Shift-JIS: "close" */
        SELECT_COLOR(3);
        font_print("\x83Z\x83" "b\x83g \x83J\x83\x81\x83\x89" "A\n");  /* Shift-JIS: "set camera A" */
        SELECT_COLOR(4);
        font_print("\x83Z\x83" "b\x83g \x83J\x83\x81\x83\x89" "B\n");  /* Shift-JIS: "set camera B" */
        SELECT_COLOR(5);
        p = &free_camera_play;
        ADVANCE(12);
        PRINT_VALUE2("\x91\xAC\x93x %1.3f\n", FIELD(f32));  /* Shift-JIS: "speed %1.3f" */
        SELECT_COLOR(6);
        p = &free_camera_play;
        ADVANCE(8);
        PRINT_VALUE2("\x83R\x83} %3d\n", FIELD(u32));  /* Shift-JIS: "frames %3d" */
        SELECT_COLOR(7);
        font_print("NORMAL      : PLAY\n");
        SELECT_COLOR(8);
        font_print("EASE_IN_OUT : PLAY\n");
        SELECT_COLOR(9);
        font_print("EASE_OUT    : PLAY\n");
        SELECT_COLOR(10);
        font_print("\x83J\x83\x81\x83\x89" "A\x82\xC9\x88\xDA\x93\xAE\n");  /* Shift-JIS: "go to camera A" */
        SELECT_COLOR(11);
        font_print("\x83J\x83\x81\x83\x89" "B\x82\xC9\x88\xDA\x93\xAE\n");  /* Shift-JIS: "go to camera B" */
        SELECT_COLOR(12);
        font_print("\x82\xC6\x82\xB6\x82\xE9\n\n");  /* Shift-JIS: "close" */
        SELECT_COLOR(13);
        font_print(" NORMAL");
        SELECT_COLOR(14);
        font_print(" OUT");
        SELECT_COLOR(15);
        font_print(" IN_OUT\n");
        SELECT_COLOR(16);
        font_print(" CAM_B");
        SELECT_COLOR(17);
        font_print(" STATIC");
        SELECT_COLOR(18);
        font_print(" STATIC_FIX\n");
        SELECT_COLOR(19);
        font_print("\n");
        SELECT_COLOR(20);
        p = &free_camera_play;
        PRINT_VALUE("TIMER:%d\n", free_camera_play.counter);
        SELECT_COLOR(21);
        p = &free_camera;
        ADVANCE(28);
        PRINT_VALUE(" pers:%5.3f", FIELD(f32));
        SELECT_COLOR(22);
        p = &free_camera;
        ADVANCE(32);
        PRINT_VALUE(" zang:%04hx\n", FIELD(s16));
        SELECT_COLOR(23);
        p = free_camera_keys;
        ADVANCE(4);
        PRINT_VALUE("\x83J\x83\x81\x83\x89" "A x:%5.3f", FIELD(f32));  /* Shift-JIS: "camera A x:%5.3f" */
        SELECT_COLOR(24);
        p = free_camera_keys;
        ADVANCE(8);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(25);
        p = free_camera_keys;
        ADVANCE(12);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(26);
        p = free_camera_keys;
        ADVANCE(16);
        PRINT_VALUE("\x81@\x81@\x81@  x:%5.3f", FIELD(f32));  /* Shift-JIS: three ideographic spaces, "x:%5.3f" */
        SELECT_COLOR(27);
        p = free_camera_keys;
        ADVANCE(20);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(28);
        p = free_camera_keys;
        ADVANCE(24);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(29);
        p = free_camera_keys;
        ADVANCE(28);
        PRINT_VALUE("  pers:%5.3f\n", FIELD(f32));
        SELECT_COLOR(30);
        p = free_camera_keys;
        ADVANCE(32);
        PRINT_VALUE("  zang:%04hx\n", FIELD(s16));
        SELECT_COLOR(31);
        p = free_camera_keys;
        ADVANCE(40);
        PRINT_VALUE("\x83J\x83\x81\x83\x89" "B x:%5.3f", FIELD(f32));  /* Shift-JIS: "camera B x:%5.3f" */
        SELECT_COLOR(32);
        p = free_camera_keys;
        ADVANCE(44);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(33);
        p = free_camera_keys;
        ADVANCE(48);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(34);
        p = free_camera_keys;
        ADVANCE(52);
        PRINT_VALUE("\x81@\x81@\x81@  x:%5.3f", FIELD(f32));  /* Shift-JIS: three ideographic spaces, "x:%5.3f" */
        SELECT_COLOR(35);
        p = free_camera_keys;
        ADVANCE(56);
        PRINT_VALUE(" y:%5.3f", FIELD(f32));
        SELECT_COLOR(36);
        p = free_camera_keys;
        ADVANCE(60);
        PRINT_VALUE(" z:%5.3f\n", FIELD(f32));
        SELECT_COLOR(37);
        p = free_camera_keys;
        ADVANCE(64);
        PRINT_VALUE("  pers:%5.3f\n", FIELD(f32));
        SELECT_COLOR(38);
        p = free_camera_keys;
        ADVANCE(68);
        PRINT_VALUE("  zang:%04hx\n", FIELD(s16));
    }
}

CamKey *free_camera_get(void) {
    return &free_camera;
}

f32 *free_camera_get_pos_x_ptr(void) {
    return &free_camera.pos.x;
}

f32 *free_camera_get_pos_y_ptr(void) {
    return &free_camera.pos.y;
}

f32 *free_camera_get_pos_z_ptr(void) {
    return &free_camera.pos.z;
}

f32 *free_camera_get_interest_x_ptr(void) {
    return &free_camera.at.x;
}

f32 *free_camera_get_interest_y_ptr(void) {
    return &free_camera.at.y;
}

f32 *free_camera_get_interest_z_ptr(void) {
    return &free_camera.at.z;
}

f32 *free_camera_get_interest_dist_ptr(void) {
    return &free_camera_interest_dist;
}

u8 *free_camera_get_view_mtx(void) {
    return free_camera_view_mtx;
}

int free_camera_is_editor_open(void) {
    return free_camera_editor_open;
}

void free_camera_enable_control(void) {
    free_camera_control_enabled = 1;
    free_camera_marker_visible = 1;
}

void free_camera_disable_control(void) {
    free_camera_control_enabled = 0;
    free_camera_marker_visible = 0;
}

BOOL free_camera_is_control_enabled(void) {
    return free_camera_control_enabled;
}
