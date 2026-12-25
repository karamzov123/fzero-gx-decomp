#ifndef DOL_PRINTF_H
#define DOL_PRINTF_H

#include "runtime/va_list.h"
#include "types.h"

/* dol/printf.c */
int printf(const char *format, ...);

/* dol/printf.c */
int vsprintf(char *s, const char *format, __va_list arg);

#endif
