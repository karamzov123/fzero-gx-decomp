#ifndef SOFDEC_SUD_LIB_H
#define SOFDEC_SUD_LIB_H

#include "types.h"

/* rel/movie_module/sud_lib.c */
void SUD_Init(void);
void SUD_Finish(void);
s32 SUD_IsTypeD(const void *data, s32 size);
s32 SUD_IsTypeC(const void *data, s32 size);
void SUD_SearchSudDat(const u8 *data, s32 size, const u8 **sud_data, s32 *sud_size);

#endif
