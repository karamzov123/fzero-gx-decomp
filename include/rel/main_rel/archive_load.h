#ifndef REL_MAIN_REL_ARCHIVE_LOAD_H
#define REL_MAIN_REL_ARCHIVE_LOAD_H

#include "types.h"

/* The archive path copies size bytes. Direct disc reads use the aligned file size. */
s32 fn_1_12A7C4(const char *path, void *dst, u32 size);
void *fn_1_12ADA0(const char *path, void *texture);
void *fn_1_12ADC8(const char *path, void *texture, void **copy, u32 *size);

void *fn_1_D358C(const char *path, void *texture);
void *fn_1_D35B0(void *data, void *base, void *texture);

#endif
