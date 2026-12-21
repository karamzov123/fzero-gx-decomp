#ifndef RUNTIME_VA_LIST_H
#define RUNTIME_VA_LIST_H

#ifdef __MWERKS__
/* CodeWarrior's PowerPC EABI argument cursor. */
typedef struct __va_list_struct {
    signed char gpr;
    signed char fpr;
    unsigned short reserved;
    char* input_arg_area;
    char* reg_save_area;
} __va_list[1];

#define PPC_VA_START(ap, last) __builtin_va_info(&(ap))
#define PPC_VA_ARG(ap, type) (*((type *)__va_arg((ap), _var_arg_typeof(type))))
#define PPC_VA_END(ap) ((void)0)
#else
#include <stdarg.h>

typedef va_list __va_list;

#define PPC_VA_START(ap, last) va_start((ap), (last))
#define PPC_VA_ARG(ap, type) va_arg((ap), type)
#define PPC_VA_END(ap) va_end((ap))
#endif

#endif
