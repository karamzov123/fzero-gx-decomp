#ifndef DOL___VA_ARG_H
#define DOL___VA_ARG_H

#include "types.h"
#include "runtime/va_list.h"

/* dol/__va_arg.c */
void *__va_arg(__va_list list, int type);

#endif
