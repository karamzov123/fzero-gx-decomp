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
    s32 output_height;
    s32 tag_info_set;
    void *tag_data;
    s32 tag_size;
    s32 reserved_1C;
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
    const void *picture_user_data;
    s32 picture_user_data_size;
    s32 split_fields; /* convert each field alone: -1 decides by the picture's user data */
    s32 field_64;
    u8 reserved_68[0x28];
} SFXHandle;

/* A decoded frame handed to the converters. */
typedef struct SFXFrameInfo {
    s32 format;                 /* 1: macroblocks, 3: planes */
    SFXPlaneBuffer y;
    SFXPlaneBuffer cb;
    SFXPlaneBuffer cr;
    SFXPlaneBuffer plane_34;
    s32 frame_width;
    s32 frame_height;
    s32 table_source;
    void *tag_data;
    s32 tag_size;
    s32 field_58;
    s32 field_5C;
    s32 picture_structure;
    s32 chroma_format;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 chroma_position_h;
    s32 chroma_position_v;
    u8 unknown_7C[0xC];
} SFXFrameInfo;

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

/* sfx_lib.c */
s32 SFX_GetStatus(void);
s32 SFX_GetCcirFx(void);
void SFX_ReportError(void *handle, void *frame, const char *message);
void SFX_DestroyHandle(SFXHandle *handle);
SFXHandle *SFX_CreateHandle(void *buffer, s32 buffer_size);
void SFX_SetErrorCallback(SFXErrorCallback callback, void *object);
void SFX_Finish(void);
void SFX_Init(void);

/* sfx_set.c */
void fn_12_68C(SFXFrameInfo *frame, s32 height);                       /* keep the upper lines */
void fn_12_6B8(SFXFrameInfo *frame, s32 height);                       /* skip the upper lines */
s32 fn_12_738(SFXHandle *handle);
s32 fn_12_740(SFXHandle *handle);
s32 fn_12_748(SFXHandle *handle);
void fn_12_750(SFXHandle *handle, s32 adjustment);                     /* SFX_SetColAdj */
void fn_12_758(SFXHandle *handle, s32 *low, s32 *high, s32 *reverse);
void fn_12_77C(SFXHandle *handle, s32 low, s32 high, s32 reverse);
void fn_12_7A0(SFXHandle *handle, f32 *near_clip, f32 *far_clip);
void fn_12_7C4(SFXHandle *handle, f32 near_clip, f32 far_clip);
void fn_12_7E8(SFXHandle *handle, void **data, s32 *size);             /* SFX_GetTagInf */
void fn_12_818(SFXHandle *handle, void *data, s32 size);               /* SFX_SetTagInf */
void fn_12_8B4(SFXHandle *handle, s32 *pitch, s32 *height);            /* SFX_GetOutBufSize */
void fn_12_8C8(SFXHandle *handle, s32 pitch, s32 height);              /* SFX_SetOutBufSize */
s32 fn_12_8D4(SFXHandle *handle);                                      /* SFX_GetCompoMode */
void fn_12_8DC(SFXHandle *handle, s32 mode);                           /* SFX_SetCompoMode */

/* sfx_sud.c */
s32 SFX_SUD_IsTypeC(SFXHandle *handle);                                /* SFX_GetTypeCcs */
s32 SFX_SUD_IsTypeD(SFXHandle *handle);                                /* SFX_GetTypeDivField */
s32 SFX_SUD_IsSet(SFXHandle *handle);
void SFX_SUD_SetData(SFXHandle *handle, const void *data, s32 size);   /* SFX_SetPicUsrDat */
void SFX_SUD_Finish(void);
void SFX_SUD_Init(void);

/* sfx_zmv.c */
s32 SFXZ_IsClipRangeValid(const SFXZObject *object);
void SFXZ_ParseTagInfo(SFXZObject *object, u8 *data, s32 size);
void SFXZ_GetClipRange(SFXZObject *object, f32 *near_clip, f32 *far_clip);
void SFXZ_SetClipRange(SFXZObject *object, f32 near_clip, f32 far_clip);
void SFXZ_MakeZ32Table(SFXZObject *object, s32 index, u32 *table);
void SFXZ_MakeZ16Table(SFXZObject *object, s32 index, u16 *table);

/* sfx_cnv.c */
void sfxcnv_CnvFrmZ32(SFXHandle *handle, SFXFrameInfo *frame, void *output);             /* SFX_CnvFrmZ32 */
void sfxcnv_CnvFrmZ16(SFXHandle *handle, SFXFrameInfo *frame, void *output);             /* SFX_CnvFrmZ16 */
void sfxcnv_CnvFrmY84C44(SFXHandle *handle, SFXFrameInfo *frame, void *luma, void *chroma);
void sfxcnv_CnvFrmYUV422Dispatch(SFXHandle *handle, SFXFrameInfo *frame, void *output);  /* SFX_CnvFrmYUV422 */
void sfxcnv_Cleanup(SFXHandle *handle, SFXFrameInfo *frame, void *output);               /* SFX_CnvFrmARGB8888 */

/* sfx_alp.c */
void SFXA_GetLuminance(SFXAObject *object, s32 *low, s32 *high, s32 *reverse);
void SFXA_SetLuminance(SFXAObject *object, s32 low, s32 high, s32 reverse);
s32 SFXA_NeedLuminanceUpdate(SFXAObject *object);
void SFXA_ApplyDefaultTable(SFXAObject *object, s32 adjustment, CFTArgbTable *table);
void SFXA_UpdateLuminanceTable(SFXAObject *object, s32 adjustment, CFTArgbTable *table);

#endif
