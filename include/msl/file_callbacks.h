#ifndef MSL_FILE_CALLBACKS_H
#define MSL_FILE_CALLBACKS_H

#include "types.h"

int __position_file(u32, u32 *, int, void (*)(void));
int __read_file(u32, u8 *, size_t *, void (*)(void));
int __write_file(u32, u8 *, size_t *, void (*)(void));
int __close_file(u32);
int __read_console(u32, u8 *, size_t *, void (*)(void));
int fn_80085814(u32, u8 *, size_t *, void (*)(void));
int fn_8008580C(u32);

#endif
