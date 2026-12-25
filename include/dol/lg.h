#ifndef DOL_LG_H
#define DOL_LG_H

#include "dolphin/gx/GXStruct.h"
#include "types.h"

/* Logitech steering wheel library (src/dol/lg/lg.c). The functions return 0 or a negative error. */

typedef void *LGHandle; /* an open wheel (LGDevice in lg.c) */

#define LG_INVALID_HANDLE ((LGHandle)-1)
#define LG_INVALID_EFFECT ((u32)-1)
#define LG_ERR_NO_CONTROLLER (-1)

/* LGStatus.flags */
#define LG_SEPARATE_PEDALS 0x8  /* accel and brake have an axis each; otherwise only combined is valid */

typedef struct LGStatus {
    u16 buttons;
    u8 flags;
    s8 wheel;
    u8 accel;
    u8 brake;
    s8 combined;
    u8 left_paddle;
    u8 right_paddle;
    s8 err;
} LGStatus;

typedef enum LGForceType {
    LG_FORCE_CONSTANT = 0,
    LG_FORCE_RAMP = 1,
    /* the waves use `periodic` */
    LG_FORCE_SINE = 2,
    LG_FORCE_SQUARE = 3,
    LG_FORCE_TRIANGLE = 4,
    LG_FORCE_SAW_UP = 5,
    LG_FORCE_SAW_DOWN = 6,
    /* these two use `condition` */
    LG_FORCE_SPRING = 7,
    LG_FORCE_DAMPER = 8
} LGForceType;

/* Times are in milliseconds, a duration of -1 lasts until the effect is stopped. Angles are in degrees. */
typedef struct LGForceEffect {
    u8 type; /* LGForceType */
    u32 duration;
    u32 start_delay;
    union {
        struct {
            s16 level;
            u16 angle;
            u32 attack_time;
            u32 fade_time;
            u8 attack_level;
            u8 fade_level;
        } constant;
        struct {
            s16 level;
            s16 end_level;
            u16 angle;
        } ramp;
        struct {
            u8 level;
            u16 angle;
            u16 period;
            u16 phase;
            s16 offset;
            u32 attack_time;
            u32 fade_time;
            u8 attack_level;
            u8 fade_level;
        } periodic;
        struct {
            s8 center;
            u8 width;
            u8 negative_saturation;
            u8 positive_saturation;
            s16 negative_coefficient;
            s16 positive_coefficient;
        } condition;
    } u;
} LGForceEffect;

void LGInit(void);
void LGExit(void);
s32 LGOpen(s32 index, LGHandle *out);
s32 LGClose(LGHandle handle);
s32 LGRead(LGStatus *out);
s32 LGDownloadForceEffect(LGHandle handle, u32 *effect_id, const LGForceEffect *params);
s32 LGUpdateForceEffect(u32 effectId, const LGForceEffect *params);
s32 LGStartForceEffect(u32 effect_id);
s32 LGStopForceEffect(u32 effect_id);
s32 LGDestroyForceEffect(u32 effect_id);
/* dol/lg/lg_view.c */
void screen_2d_init(void);
void screen_2d_set_size(f32 width, f32 height);
void screen_2d_get_size(f32 *width, f32 *height);
f32 screen_2d_set_height(f32 height);
void screen_2d_setup_projection(void);
void screen_2d_draw(void);
void screen_fade_set_color(GXColor color);
void screen_fade_set_alpha(f32 alpha);

#endif
