#ifndef SOFDEC_SFX_H
#define SOFDEC_SFX_H

#include "types.h"
#include "sofdec/cft_argb.h"

/* CRI SFX/GC Ver.1.24: frame conversion and composition (sfx_*.c). */

typedef struct SFXZObject {
    s32 active;
    s32 z_bit;
    s32 tag_info_set;
    u8 *tag_data;
    s32 tag_size;
    u8 reserved_14[4];
    s32 header_info_set;
    u8 *header_data;
    s32 header_size;
    u8 reserved_24[4];
    s32 frame_info_set;
    u8 *frame_data;
    s32 frame_size;
    u8 reserved_34[8];
    f32 near_clip;
    f32 far_clip;
} SFXZObject;

typedef struct SFXAObject {
    s32 active;
    s32 need_luminance_update;
    s32 reverse_luminance;
    s32 luminance_low;
    s32 luminance_high;
} SFXAObject;

typedef struct SFXHandle {
    s32 active;
    s32 composition_mode;
    s32 output_pitch;
    s32 output_width;
    u8 reserved_10[0x10];
    SFXZObject *depth;
    s32 depth_enabled;
    s32 field_28;
    SFXAObject *alpha;
    s32 color_adjustment;
    s32 table_type;
    u8 *work_buffers[4];
    s32 reserved_48[2];
    void *work;
    s32 work_size;
    const char *picture_user_data;
    s32 picture_user_data_size;
    s32 frame_number;
    u8 reserved_64[0x2C];
} SFXHandle;

typedef void (*SFXErrorCallback)(void *object, const char *message);

typedef struct SFXLibraryWork {
    s32 active_count;
    s32 handle_count;
    SFXErrorCallback error_callback;
    void *error_object;
    s32 error_count;
    s32 ccir_fx;
    SFXHandle handles[8];
    u8 reserved_498[0x10];
} SFXLibraryWork;

s32 SFXA_NeedLuminanceUpdate(SFXAObject *object);
void SFXA_ApplyDefaultTable(SFXAObject *object, s32 adjustment, CFTArgbTable *table);
void SFXA_UpdateLuminanceTable(SFXAObject *object, s32 adjustment, CFTArgbTable *table);

#endif
