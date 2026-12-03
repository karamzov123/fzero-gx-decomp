#ifndef REL_MAIN_REL_TASK_H
#define REL_MAIN_REL_TASK_H

#include "types.h"

typedef void (*TaskCallback)(void *context);

s32 fn_1_3F8C(const char *name, TaskCallback callback, void *context, u32 priority);

#endif
