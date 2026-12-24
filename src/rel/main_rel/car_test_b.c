#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/fog_channel.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"

/* car_test_b.c: course fog state update (main.rel, one translation unit) */

typedef struct FogState {
    s8 type;
    u8 pad_1[3];
    f32 start;
    f32 end;
    u8 r;
    u8 g;
    u8 b;
    s8 enabled;
    u8 pad_10[0x1C];
} FogState;


struct CourseFile;
extern struct CourseFile *stcoli_data;

extern void objput_set_fog_enable(u32);
extern void objput_set_fog(s32, f32, f32);
extern void objput_set_fog_color(u8, u8, u8);
extern void gxutil_set_fog(f32 start, f32 end, s32 type);
extern void gxutil_set_fog_color(GXColor color);
void FogApply(void);

u8 fog_update_disabled;
FogState fog_state;

void FogInit(void) {
    fog_update_disabled = 0;
    if (stcoli_data != 0) {
        fog_state.enabled = (stage_view_fogs[0].key.enabled != 0 || stage_view_fogs[0].key.fade_frame < 0x20) != 0;
        fog_state.type = stage_view_fogs[0].key.type;
        fog_state.start = stage_view_fogs[0].key.start;
        fog_state.end = stage_view_fogs[0].key.end;
        fog_state.r = stage_view_fogs[0].key.r;
        fog_state.g = stage_view_fogs[0].key.g;
        fog_state.b = stage_view_fogs[0].key.b;
    } else {
        fog_state.enabled = 0;
        fog_state.type = 5;
        fog_state.start = 0.0f;
        fog_state.end = 100.0f;
        fog_state.r = 0;
        fog_state.g = 0;
        fog_state.b = 0;
    }
}

void FogMain(void) {
    if (stcoli_data != 0 && (s8)fog_update_disabled == 0) {
        u32 idx = camera_get_current_view();

        fog_state.enabled = (stage_view_fogs[idx].key.enabled != 0 || stage_view_fogs[idx].key.fade_frame < 0x20) != 0;
        fog_state.type = stage_view_fogs[idx].key.type;
        fog_state.start = stage_view_fogs[idx].key.start;
        fog_state.end = stage_view_fogs[idx].key.end;
        fog_state.r = stage_view_fogs[idx].key.r;
        fog_state.g = stage_view_fogs[idx].key.g;
        fog_state.b = stage_view_fogs[idx].key.b;
    }

    objput_set_fog_enable(fog_state.enabled);
    if (fog_state.enabled != 0) {
        objput_set_fog(fog_state.type, fog_state.start, fog_state.end);
        objput_set_fog_color(fog_state.r, fog_state.g, fog_state.b);
    }
    FogApply();
}

void FogOff(void) {
    objput_set_fog_enable(0);
}

void FogApply(void) {
    GXColor color;
    GXColor copy;

    color.r = fog_state.r;
    color.g = fog_state.g;
    color.b = fog_state.b;
    if (fog_state.enabled != 0) {
        gxutil_set_fog(fog_state.start, fog_state.end, fog_state.type);
        copy = color;
        gxutil_set_fog_color(copy);
        gxutil_set_fog_enable(1);
    } else {
        gxutil_set_fog_enable(0);
    }
}
