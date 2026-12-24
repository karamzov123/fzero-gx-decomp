#include "sofdec/sfx.h"

/* sfx_sud.c (CRI SFX): the picture's user data. */

s32 SUD_IsTypeC(const void *data, s32 size);
s32 SUD_IsTypeD(const void *data, s32 size);
void SUD_Finish(void);
void SUD_Init(void);

s32 SFX_GetTypeCcs(SFXHandle *handle) {
    return SUD_IsTypeC(handle->picture_user_data, handle->picture_user_data_size);
}

s32 SFX_GetTypeDivField(SFXHandle *handle) {
    return SUD_IsTypeD(handle->picture_user_data, handle->picture_user_data_size);
}

s32 SFX_SUD_IsSet(SFXHandle *handle) {
    return handle->picture_user_data != 0;
}

void SFX_SetPicUsrDat(SFXHandle *handle, const void *data, s32 size) {
    handle->picture_user_data = data;
    handle->picture_user_data_size = size;
}

void SFX_SUD_Finish(void) {
    SUD_Finish();
}

void SFX_SUD_Init(void) {
    SUD_Init();
}
