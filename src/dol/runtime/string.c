#include "types.h"
#include "msl/errno.h"

char *strtok(char *string, const char *delimiters);
int sprintf(char *s, const char *format, ...);

u8 *strstr(u8 *str, const u8 *needle);
char *strtok(char *string, const char *delimiters);
char *strrchr(const char *str, int c);
char *strchr(const char *str, int c);
s32 strncmp(const char *s1, const char *s2, size_t n);
int strcmp(const char *s1, const char *s2);
char *strncat(char *dest, const char *src, size_t n);
char *strcat(char *dest, const char *src);
char *strncpy(char *dst, const char *src, size_t n);
char *strcpy(char *dst, const char *src);
size_t strlen(const char *str);

size_t strlen(const char *str) {
    const unsigned char *p = (const unsigned char *)str - 1;
    size_t len = (size_t)-1;

    do {
        len++;
    } while (*++p != 0);

    return len;
}

char *strcpy(char *dst, const char *src) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    u32 w;
    u32 n;

    if (((u32)dst & 3) == ((u32)src & 3)) {
        n = (u32)src & 3;
        if (n != 0) {
            if ((*d = *s) == 0) {
                return dst;
            }
            for (n = 3 - n; n != 0; n--) {
                if ((*++d = *++s) == 0) {
                    return dst;
                }
            }
            d++;
            s++;
        }
        w = *(const u32 *)s;
        if (((w - 0x01010101) & ~0x7F7F7F7Fu) == 0) {
            u32 *dw = (u32 *)d - 1;
            do {
                *++dw = w;
                w = *(const u32 *)(s += 4);
            } while (((w - 0x01010101) & ~0x7F7F7F7Fu) == 0);
            d = (u8 *)(dw + 1);
        }
    }
    if ((*d = *s) == 0) {
        return dst;
    }
    while ((*++d = *++s) != 0) {
    }
    return dst;
}

char *strncpy(char *dst, const char *src, size_t n) {
    const unsigned char *s = (const unsigned char *)src - 1;
    unsigned char *d = (unsigned char *)dst - 1;
    n++;

    while (--n != 0) {
        if ((*++d = *++s) == 0) {
            while (--n != 0) {
                *++d = 0;
            }
            return dst;
        }
    }

    return dst;
}

char *strcat(char *dest, const char *src) {
    const unsigned char *s = (const unsigned char *)src - 1;
    unsigned char *d = (unsigned char *)dest - 1;

    while (*++d != 0) {
    }
    --d;
    while ((*++d = *++s) != 0) {
    }
    return dest;
}

char *strncat(char *dest, const char *src, size_t n) {
    const u8 *s = (const u8 *)src - 1;
    u8 *d = (u8 *)dest - 1;
    u8 c;

    while (*++d != 0) {
    }
    --d;
    ++n;
    while (--n != 0) {
        c = *++s;
        *++d = c;
        if (c == 0) {
            --d;
            break;
        }
    }
    *++d = 0;
    return dest;
}

int strcmp(const char *s1, const char *s2) {
    const u8 *left = (const u8 *)s1;
    const u8 *right = (const u8 *)s2;
    u32 align;
    u32 n;
    u32 lb = *left;
    u32 rb = *right;
    u32 lw;
    u32 rw;
    s32 diff = (lb - rb);

    if (diff != 0)
        return diff;

    if (((u32)right & 3) != (align = (u32)left & 3))
        goto byte_loop; /* Keep the verified branch to byte_loop. */

    if (align != 0) {
        if (lb == 0)
            return 0;
        for (n = 3 - align; n != 0; --n) {
            lb = *++left;
            rb = *++right;
            diff = (lb - rb);
            if (diff != 0)
                return diff;
            if (lb == 0)
                return 0;
        }
        ++left;
        ++right;
    }

    lw = *(const u32 *)left;
    rw = *(const u32 *)right;
    if (((lw - 0x01010101U) & 0x80808080U) != 0)
        goto byte_cmp; /* Keep the verified branch to byte_cmp. */

    /* Word loop: equality is tested at the bottom; a zero byte found in the
       advanced word jumps out to the byte comparison. */
    while (lw == rw) {
        lw = *(const u32 *)(left += 4);
        rw = *(const u32 *)(right += 4);
        if (((lw - 0x01010101U) & 0x80808080U) != 0)
            goto byte_cmp; /* Keep the verified branch to byte_cmp. */
    }
    return lw > rw ? 1 : -1;

byte_cmp:
    lb = *left;
    rb = *right;
    diff = (lb - rb);
    if (diff != 0)
        return diff;

byte_loop:
    if (lb == 0)
        return 0;
    do {
        lb = *++left;
        diff = (lb - *++right);
        if (diff != 0)
            return diff;
    } while (lb != 0);
    return 0;
}

s32 strncmp(const char *s1, const char *s2, size_t n) {
    const u8 *p1 = (const u8 *)s1 - 1;
    const u8 *p2 = (const u8 *)s2 - 1;
    u32 c1;
    u32 c2;

    n++;
    while (--n != 0) {
        if ((c1 = *++p1) != (c2 = *++p2)) {
            return c1 - c2;
        } else if (c1 == 0) {
            break;
        }
    }
    return 0;
}

char *strchr(const char *str, int c) {
    const unsigned char *p = (const unsigned char *)str - 1;
    u32 target = (u8)c;
    u32 ch;

    while ((ch = *++p) != 0) {
        if (ch == target) {
            return (char *)p;
        }
    }
    if (target == 0) {
        return (char *)p;
    }
    return 0;
}

char *strrchr(const char *str, int c) {
    const unsigned char *p = (const unsigned char *)str - 1;
    u32 target = (u8)c;
    char *last = 0;
    u32 ch;

    while ((ch = *++p) != 0) {
        if (ch == target) {
            last = (char *)p;
        }
    }

    if (last != 0) {
        return last;
    }
    if (target != 0) {
        return 0;
    }
    return (char *)p;
}

char *strtok(char *string, const char *delimiters) {
    static char *empty = "";
    static char *next = "";
    unsigned char delimiter_map[32] = {0};
    unsigned char *scan;
    unsigned char *token;
    unsigned long value;

    if (string != 0)
        next = string;

    scan = (unsigned char *)delimiters - 1;
    while ((s32)(value = *++scan) != 0) {
        delimiter_map[(value >> 3) & 0x1FU] |= 1U << (value & 7);
    }

    scan = (unsigned char *)next - 1;
    while ((s32)(value = *++scan) != 0) {
        if ((delimiter_map[(value >> 3) & 0x1FU] & (1U << (value & 7))) == 0)
            break;
    }

    if ((s32)value == 0) {
        next = empty;
        return 0;
    }

    token = scan;
    while ((s32)(value = *++scan) != 0) {
        if ((delimiter_map[(value >> 3) & 0x1FU] & (1U << (value & 7))) != 0)
            break;
    }

    if ((s32)value == 0) {
        next = empty;
        return (char *)token;
    }
    next = (char *)scan + 1;
    *scan = 0;
    return (char *)token;
}

u8 *strstr(u8 *str, const u8 *needle) {
    u8 *p = str - 1;
    u8 ch;
    u32 c;

    if (needle == 0) {
        return str;
    }
    c = *needle;
    if (c == 0) {
        return str;
    }

    while ((ch = *++p) != 0) {
        if (ch == c) {
            u32 c1;
            u32 c2;
            u8 *s = p - 1;
            const u8 *n = needle - 1;

            do {
                c1 = *++s;
                c2 = *++n;
                if (c1 != c2) {
                    break;
                }
            } while (c1 != 0);

            if (c2 == 0) {
                return p;
            }
        }
    }

    return 0;
}

/* The link drops strerror and __strerror (nothing calls them); their messages stay in .rodata. */
char *__strerror(int errnum, char *str) {
    switch (errnum) {
    case E2BIG: strcpy(str, "Argument list too long"); break;
    case EACCES: strcpy(str, "Permission denied"); break;
    case EAGAIN: strcpy(str, "Resource temporarily unavailable"); break;
    case EBADF: strcpy(str, "Bad file descriptor"); break;
    case EBUSY: strcpy(str, "Device busy"); break;
    case ECHILD: strcpy(str, "No child processes"); break;
    case EDEADLOCK: strcpy(str, "Resource deadlock avoided"); break;
    case EDOM: strcpy(str, "Numerical argument out of domain"); break;
    case EEXIST: strcpy(str, "File exists"); break;
    case EFAULT: strcpy(str, "Bad address"); break;
    case EFBIG: strcpy(str, "File too large"); break;
    case EFPOS: strcpy(str, "File Position Error"); break;
    case EILSEQ: strcpy(str, "Wide character encoding error"); break;
    case EINTR: strcpy(str, "Interrupted system call"); break;
    case EINVAL: strcpy(str, "Invalid argument"); break;
    case EIO: strcpy(str, "Input/output error"); break;
    case EISDIR: strcpy(str, "Is a directory"); break;
    case EMFILE: strcpy(str, "Too many open files"); break;
    case EMLINK: strcpy(str, "Too many links"); break;
    case ENAMETOOLONG: strcpy(str, "File name too long"); break;
    case ENFILE: strcpy(str, "Too many open files in system"); break;
    case ENODEV: strcpy(str, "Operation not supported by device"); break;
    case ENOENT: strcpy(str, "No such file or directory"); break;
    case ENOERR: strcpy(str, "No error detected"); break;
    case ENOEXEC: strcpy(str, "Exec format error"); break;
    case ENOLCK: strcpy(str, "No locks available"); break;
    case ENOMEM: strcpy(str, "Cannot allocate memory"); break;
    case ENOSPC: strcpy(str, "No space left on device"); break;
    case ENOSYS: strcpy(str, "Function not implemented"); break;
    case ENOTDIR: strcpy(str, "Not a directory"); break;
    case ENOTEMPTY: strcpy(str, "Directory not empty"); break;
    case ENOTTY: strcpy(str, "Inappropriate ioctl for device"); break;
    case ENXIO: strcpy(str, "Device not configured"); break;
    case EPERM: strcpy(str, "Operation not permitted"); break;
    case EPIPE: strcpy(str, "Broken pipe"); break;
    case ERANGE: strcpy(str, "Result too large"); break;
    case EROFS: strcpy(str, "Read-only file system"); break;
    case ESIGPARM: strcpy(str, "Signal error"); break;
    case ESPIPE: strcpy(str, "Illegal seek"); break;
    case ESRCH: strcpy(str, "No such process"); break;
    case EUNKNOWN: strcpy(str, "Unknown error"); break;
    case EXDEV: strcpy(str, "Cross-device link"); break;
    default: sprintf(str, "Unknown Error (%d)", errnum); break;
    }
    return str;
}

char *strerror(int errnum) {
    static char errstr[100];

    return __strerror(errnum, errstr);
}
