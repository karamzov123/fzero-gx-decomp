#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef signed short s16;
/* MWCC types the retail code with long: int gives different register allocation
 * (measured 2026-11-28, 117 objects change). Other compilers get int so the
 * 32-bit types stay 32-bit on LP64 targets. */
#ifdef __MWERKS__
typedef signed long s32;
typedef unsigned long u32;
#else
typedef signed int s32;
typedef unsigned int u32;
#endif
typedef signed long long s64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int BOOL;

#ifdef __MWERKS__
typedef unsigned long size_t;
typedef unsigned long uintptr_t;
typedef signed long intptr_t;
#else
/* Request only size_t where supported: MSL declares its own wchar_t. */
#define __need_size_t
#include <stddef.h>
#undef __need_size_t
#include <stdint.h>
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif
#define TRUE 1
#define FALSE 0

#endif
