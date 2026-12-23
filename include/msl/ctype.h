/* MSL ctype.h. The USA and PAL libraries inline these functions into their callers; the Japan
 * library calls the copies in ctype.c, which defines MSL_INLINE as nothing to emit them. */
#ifndef MSL_CTYPE_H
#define MSL_CTYPE_H

#include "version.h"

extern unsigned char __ctype_map[];
extern unsigned char __lower_map[];
extern unsigned char __upper_map[];

#define __motion_char 0x02
#define __space_char 0x04
#define __digit 0x10
#define __hex_digit 0x20
#define __lower_case 0x40
#define __upper_case 0x80
#define __letter (__lower_case | __upper_case)
#define __whitespace (__motion_char | __space_char)

#if VERSION != VERSION_JPN && !defined(MSL_INLINE)
#ifdef __MWERKS__
#define MSL_INLINE inline
#else
#define MSL_INLINE static inline /* C99: a plain inline after a prototype is a definition in every file */
#endif
#define MSL_CTYPE_INLINE
#endif

#if defined(__MWERKS__) || !defined(MSL_CTYPE_INLINE)
int isalpha(int c);
int isdigit(int c);
int isspace(int c);
int isupper(int c);
int isxdigit(int c);
int tolower(int c);
int toupper(int c);
#endif

#ifdef MSL_INLINE
MSL_INLINE int isalpha(int c) { return (int)(__ctype_map[(unsigned char)c] & __letter); }
MSL_INLINE int isdigit(int c) { return (int)(__ctype_map[(unsigned char)c] & __digit); }
MSL_INLINE int isspace(int c) { return (int)(__ctype_map[(unsigned char)c] & __whitespace); }
MSL_INLINE int isupper(int c) { return (int)(__ctype_map[(unsigned char)c] & __upper_case); }
MSL_INLINE int isxdigit(int c) { return (int)(__ctype_map[(unsigned char)c] & __hex_digit); }
MSL_INLINE int tolower(int c) { return c == -1 ? -1 : (int)__lower_map[(unsigned char)c]; }
MSL_INLINE int toupper(int c) { return c == -1 ? -1 : (int)__upper_map[(unsigned char)c]; }
#endif

#endif
