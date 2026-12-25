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
    s32 cleared_word;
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
    s32 div_field_disabled;
    u8 reserved_68[0x28];
} SFXHandle;

/* A decoded frame handed to the converters. */
typedef struct SFXFrameInfo {
    s32 format;                 /* 1: macroblocks, 3: planes */
    SFXPlaneBuffer y;
    SFXPlaneBuffer cb;
    SFXPlaneBuffer cr;
    SFXPlaneBuffer unused_plane;
    s32 frame_width;
    s32 frame_height;
    s32 frame_number;
    void *tag_data;
    s32 tag_size;
    s32 cleared_word_a;
    s32 cleared_word_b;
    s32 picture_structure;
    s32 chroma_format;
    s32 progressive_frame;
    s32 copied_word_a;
    s32 copied_word_b;
    s32 chroma_position_h;
    s32 chroma_position_v;
    u8 unused_tail[0xC];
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
    u8 reserved_after_handles[0x10];
} SFXLibraryWork;

/* sfx_lib.c */
s32 SFX_GetStatus(void);
s32 SFX_GetCcirFx(void);
void SFX_ReportError(SFXHandle *handle, SFXFrameInfo *frame, const char *message);
void SFX_Destroy(SFXHandle *handle);
SFXHandle *SFX_Create(void *buffer, s32 buffer_size);
void SFX_SetErrFn(SFXErrorCallback callback, void *object);
void SFX_Finish(void);
void SFX_Init(void);

/* sfx_set.c */
void SFX_SetPlaneHeights(SFXFrameInfo *frame, s32 height);                       /* keep the upper lines */
void SFX_SkipPlaneLines(SFXFrameInfo *frame, s32 height);                       /* skip the upper lines */
s32 SFX_GetDivFieldDisabled(SFXHandle *handle);
s32 SFX_GetFieldMode(SFXHandle *handle);
s32 SFX_GetColAdj(SFXHandle *handle);
void SFX_SetColAdj(SFXHandle *handle, s32 adjustment);                     /* SFX_SetColAdj */
void SFX_GetLuminance(SFXHandle *handle, s32 *low, s32 *high, s32 *reverse);
void SFX_SetLuminance(SFXHandle *handle, s32 low, s32 high, s32 reverse);
void SFX_GetZclip(SFXHandle *handle, f32 *near_clip, f32 *far_clip);
void SFX_SetZclip(SFXHandle *handle, f32 near_clip, f32 far_clip);
void SFX_GetTagInf(SFXHandle *handle, void **data, s32 *size);             /* SFX_GetTagInf */
void SFX_SetTagInf(SFXHandle *handle, void *data, s32 size);               /* SFX_SetTagInf */
void SFX_GetOutBufSize(SFXHandle *handle, s32 *pitch, s32 *height);            /* SFX_GetOutBufSize */
void SFX_SetOutBufSize(SFXHandle *handle, s32 pitch, s32 height);              /* SFX_SetOutBufSize */
s32 SFX_GetCompoMode(SFXHandle *handle);                                      /* SFX_GetCompoMode */
void SFX_SetCompoMode(SFXHandle *handle, s32 mode);                           /* SFX_SetCompoMode */

/* sfx_sud.c */
s32 SFX_GetTypeCcs(SFXHandle *handle);                                /* SFX_GetTypeCcs */
s32 SFX_GetTypeDivField(SFXHandle *handle);                                /* SFX_GetTypeDivField */
s32 SFX_SUD_IsSet(SFXHandle *handle);
void SFX_SetPicUsrDat(SFXHandle *handle, const void *data, s32 size);   /* SFX_SetPicUsrDat */
void SFX_SUD_Finish(void);
void SFX_SUD_Init(void);

/* sfx_zmv.c */
s32 SFXZ_IsZclipSet(const SFXZObject *object);
void SFXZ_ParseTagInfo(SFXZObject *object, u8 *data, s32 size);
void SFXZ_GetZclip(SFXZObject *object, f32 *near_clip, f32 *far_clip);
void SFXZ_SetZclip(SFXZObject *object, f32 near_clip, f32 far_clip);
void SFXZ_MakeZ32Table(SFXZObject *object, s32 index, u32 *table);
void SFXZ_MakeZ16Table(SFXZObject *object, s32 index, u16 *table);

/* sfx_cnv.c */
void SFX_CnvFrmZ32(SFXHandle *handle, SFXFrameInfo *frame, void *output);             /* SFX_CnvFrmZ32 */
void SFX_CnvFrmZ16(SFXHandle *handle, SFXFrameInfo *frame, void *output);             /* SFX_CnvFrmZ16 */
void SFX_CnvFrmY84C44(SFXHandle *handle, SFXFrameInfo *frame, void *luma, u32 *chroma);
void SFX_CnvFrmYUV422(SFXHandle *handle, SFXFrameInfo *frame, void *output);  /* SFX_CnvFrmYUV422 */
void SFX_CnvFrmARGB8888(SFXHandle *handle, SFXFrameInfo *frame, void *output);               /* SFX_CnvFrmARGB8888 */

/* sfx_alp.c */
void SFXA_GetLuminance(SFXAObject *object, s32 *low, s32 *high, s32 *reverse);
void SFXA_SetLuminance(SFXAObject *object, s32 low, s32 high, s32 reverse);
s32 SFXA_NeedLuminanceUpdate(SFXAObject *object);
void SFXA_MakeSplitLumaTable(SFXAObject *object, s32 frame_number, CFTArgbTable *table);
void SFXA_UpdateLuminanceTable(SFXAObject *object, s32 frame_number, CFTArgbTable *table);
/* rel/movie_module/sfx_alp.c */
void SFXA_Init(void);
void SFXA_Finish(void);
SFXAObject *SFXA_Create(void);
void SFXA_Destroy(SFXAObject *object);
/* rel/movie_module/sfx_zmv.c */
void SFXZ_Init(void);
void SFXZ_Finish(void);
SFXZObject *SFXZ_Create(void);
void SFXZ_Destroy(SFXZObject *object);

/* rel/movie_module/sfx_inf.c */
int SFX_GetCompoType(SFXFrameInfo *frame, const char *tag);

#endif
