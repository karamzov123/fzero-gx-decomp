#ifndef MSL_STRING_H
#define MSL_STRING_H

/* Standard MSL string/memory declarations used across DOL and REL units. */
#include "types.h"

void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int val, size_t n);
int memcmp(const void *lhs, const void *rhs, size_t count);
size_t strlen(const char *str);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, size_t n);
char *strcat(char *dst, const char *src);
int strcmp(const char *lhs_str, const char *rhs_str);
int strncmp(const char *s1, const char *s2, size_t n);
char *strstr(const char *str, const char *pat);
void *memchr(const void *ptr, int ch, size_t count);
char *strncat(char *dst, const char *src, size_t n);
char *strchr(const char *str, int c);
char *strrchr(const char *str, int c);
char *strtok(char *string, const char *delimiters);

#endif
