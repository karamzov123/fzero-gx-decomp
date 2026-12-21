#ifndef REL_MAIN_REL_SOM_API_H
#define REL_MAIN_REL_SOM_API_H

#include "types.h"

u32 som_decode_mem(void *src, void *dst);
u32 som_decode_file_sync(char *path, u8 *out, u8 *ctx);
u32 som_decode_file_async(const char *path, void *dst);
u32 som_decode_image_async(const void *image, void *dst);

#endif
