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
/* Offset of a member. The cast through uintptr_t keeps it an integer constant for MWCC. */
#ifndef offsetof
#define offsetof(type, member) ((uintptr_t)&((type *)0)->member)
#endif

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
#elif defined(__SIZE_TYPE__) && defined(__UINTPTR_TYPE__) && defined(__INTPTR_TYPE__)
/* Bionic's <stdint.h> also brings in wchar_t, which conflicts with MSL. */
typedef __SIZE_TYPE__ size_t;
typedef __UINTPTR_TYPE__ uintptr_t;
typedef __INTPTR_TYPE__ intptr_t;
#else
#include <stddef.h>
#include <stdint.h>
/* Offset of a member. The cast through uintptr_t keeps it an integer constant for MWCC. */
#ifndef offsetof
#define offsetof(type, member) ((uintptr_t)&((type *)0)->member)
#endif

#endif

#ifndef NULL
#define NULL ((void *)0)
/* Offset of a member. The cast through uintptr_t keeps it an integer constant for MWCC. */
#ifndef offsetof
#define offsetof(type, member) ((uintptr_t)&((type *)0)->member)
#endif

#endif
#define TRUE 1
#define FALSE 0

/* AT_EXTERN T x AT_ADDRESS(a);  a variable at a fixed GameCube address. On a port it is an ordinary extern that the
   platform layer defines once. */
#ifdef __MWERKS__
#define AT_EXTERN
#define AT_ADDRESS(addr) : (addr)
#define FZGX_SECTION(s) __declspec(section s)
#define FZGX_WEAK __declspec(weak)
#else
#define AT_EXTERN extern
#define AT_ADDRESS(addr)
#define FZGX_SECTION(s)
#define FZGX_WEAK
/* Offset of a member. The cast through uintptr_t keeps it an integer constant for MWCC. */
#ifndef offsetof
#define offsetof(type, member) ((uintptr_t)&((type *)0)->member)
#endif

#endif

/* Offset of a member. The cast through uintptr_t keeps it an integer constant for MWCC. */
#ifndef offsetof
#define offsetof(type, member) ((uintptr_t)&((type *)0)->member)
#endif

#endif
