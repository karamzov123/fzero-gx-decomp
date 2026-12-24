/* MSL string.c, written in library order (from zeldaret/tp, CC0, state/sdkimports/licenses/tp.txt). */
#include "types.h"
#include "msl/errno.h"

char *strtok(char *string, const char *delimiters);
int sprintf(char *s, const char *format, ...);

char *strstr(const char *str, const char *pat);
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

/* Word-at-a-time test for a zero byte. */
#define K1 0x80808080 // fzgx-allow: A1 bit mask, not an address
#define K2 0xFEFEFEFF

size_t strlen(const char *str) {
    const unsigned char *p = (const unsigned char *)str - 1;
    size_t len = (size_t)-1;

    do {
        len++;
    } while (*++p != 0);

    return len;
}

char *strcpy(char *dst, const char *src) {
    unsigned char *destb;
    unsigned char *fromb;
    unsigned long w;
    unsigned long t;
    unsigned long align;
    unsigned long high_bits_mask;
    unsigned long carry_addend;

    fromb = (unsigned char *)src;
    destb = (unsigned char *)dst;

    if ((align = ((int)fromb & 3)) != ((int)destb & 3)) {
        goto bytecopy; /* MSL: unaligned operands take the byte loop */
    }

    if (align) {
        if ((*destb = *fromb) == 0) {
            return dst;
        }

        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0) {
                return dst;
            }
        }
        ++destb;
        ++fromb;
    }

    w = *((int *)(fromb));

    carry_addend = K2;
    high_bits_mask = K1;

    t = w + carry_addend;
    t &= high_bits_mask;
    if (t) {
        goto bytecopy; /* MSL: unaligned operands take the byte loop */
    }
#ifdef __MWERKS__
    --((int *)(destb));

    do {
        *(++((int *)(destb))) = w;
        w = *(++((int *)(fromb)));

        t = w + carry_addend;
        t &= high_bits_mask;
        if (t) {
            goto adjust; /* MSL: the word holds the end of the string */
        }
    } while (1);

adjust:
    ++((int *)(destb));

bytecopy:
#else
    {
        unsigned int *wd = (unsigned int *)destb;
        const unsigned int *ws = (const unsigned int *)fromb;
        while (!(t = w + carry_addend, t & high_bits_mask)) {
            *wd++ = w;
            w = *++ws;
        }
        destb = (unsigned char *)wd;
        fromb = (const unsigned char *)ws;
    }

bytecopy:
#endif
    if ((*destb = *fromb) == 0) {
        return dst;
    }

    do {
        if ((*(++destb) = *(++fromb)) == 0) {
            return dst;
        }
    } while (1);
}

char *strncpy(char *dst, const char *src, size_t n) {
    const unsigned char *p = (const unsigned char *)src - 1;
    unsigned char *q = (unsigned char *)dst - 1;
    unsigned char zero = 0; /* never read; the Japanese library, built at -O0, still stores it */

    n++;
    while (--n) {
        if (!(*++q = *++p)) {
            while (--n) {
                *++q = 0;
            }
            break;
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

char *strncat(char *dst, const char *src, size_t n) {
    const unsigned char *p = (const unsigned char *)src - 1;
    unsigned char *q = (unsigned char *)dst - 1;

    while (*++q) {
    }

    q--;
    n++;

    while (--n) {
        if (!(*++q = *++p)) {
            q--;
            break;
        }
    }

    *++q = 0;

    return dst;
}

int strcmp(const char *lhs_str, const char *rhs_str) {
    unsigned char *left = (unsigned char *)lhs_str;
    unsigned char *right = (unsigned char *)rhs_str;
    unsigned long align, left_value, right_value, x;
    unsigned long high_bits_mask, carry_addend;

    left_value = *left;
    right_value = *right;
    if (left_value - right_value) {
        return left_value - right_value;
    }

    if ((align = ((int)left & 3)) != ((int)right & 3)) {
        goto bytecopy; /* MSL: unaligned operands take the byte loop */
    }

    if (align) {
        if (left_value == 0) {
            return 0;
        }
        for (align = 3 - align; align; align--) {
            left_value = *(++left);
            right_value = *(++right);
            if (left_value - right_value) {
                return left_value - right_value;
            }
            if (left_value == 0) {
                return 0;
            }
        }
        left++;
        right++;
    }

    left_value = *(int *)left;
    right_value = *(int *)right;
    carry_addend = K2;
    high_bits_mask = K1;
    x = left_value + carry_addend;
    if (x & high_bits_mask) {
        goto adjust; /* MSL: the word holds the end of the string */
    }

#ifdef __MWERKS__
    while (left_value == right_value) {
        left_value = *(++((int *)(left)));
        right_value = *(++((int *)(right)));
        x = left_value + carry_addend;
        if (x & high_bits_mask) {
            goto adjust; /* MSL: the word holds the end of the string */
        }
    }
#else
    {
        const unsigned int *wl = (const unsigned int *)left;
        const unsigned int *wr = (const unsigned int *)right;
        while (left_value == right_value) {
            left_value = *++wl;
            right_value = *++wr;
            x = left_value + carry_addend;
            if (x & high_bits_mask) {
                left = (const unsigned char *)wl;
                right = (const unsigned char *)wr;
                goto adjust; /* MSL: the word holds the end of the string */
            }
        }
        left = (const unsigned char *)wl;
        right = (const unsigned char *)wr;
        while (*left == *right) { /* a word compare orders strings on big-endian machines only */
            left++;
            right++;
        }
        return *left - *right;
    }
#endif

    if (left_value > right_value) {
        return 1;
    }
    return -1;

adjust:
    left_value = *left;
    right_value = *right;
    if (left_value - right_value) {
        return left_value - right_value;
    }

bytecopy:
    if (left_value == 0) {
        return 0;
    }

    do {
        left_value = *(++left);
        right_value = *(++right);
        if (left_value - right_value) {
            return left_value - right_value;
        }
        if (left_value == 0) {
            return 0;
        }
    } while (1);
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
    const unsigned char *p = (unsigned char *)str - 1;
    unsigned long chr = (c & 0xFF);
    unsigned long ch;

    while ((ch = *++p) != 0) {
        if (ch == chr) {
            return (char *)p;
        }
    }

    return chr ? 0 : (char *)p;
}

char *strrchr(const char *str, int c) {
    const unsigned char *p = (unsigned char *)str - 1;
    const unsigned char *q = 0;
    unsigned long chr = (c & 0xFF);
    unsigned long ch;

    while ((ch = *++p) != 0) {
        if (ch == chr) {
            q = p;
        }
    }

    if (q != 0) {
        return (char *)q;
    }

    return chr ? 0 : (char *)p;
}

/* One bit per character. */
#define set_char_map(map, c) ((map)[(unsigned char)(c) >> 3] |= 1 << ((c) & 7))
#define tst_char_map(map, c) ((map)[(unsigned char)(c) >> 3] & (1 << ((c) & 7)))

char *strtok(char *string, const char *delimiters) {
    static char *empty = "";
    static char *next = "";
    unsigned char *p;
    unsigned char map[32] = {0};
    unsigned char *token;
    int c;

    if (string != 0) {
        next = string;
    }

    p = (unsigned char *)delimiters - 1;
    while ((c = *++p) != 0) {
        set_char_map(map, c);
    }

    p = (unsigned char *)next - 1;
    while ((c = *++p) != 0) {
        if (!tst_char_map(map, c)) {
            break;
        }
    }

    if (c == 0) {
        next = empty;
        return 0;
    }

    token = p;
    while ((c = *++p) != 0) {
        if (tst_char_map(map, c)) {
            break;
        }
    }

    if (c == 0) {
        next = empty;
    } else {
        next = (char *)p + 1;
        *p = 0;
    }

    return (char *)token;
}

char *strstr(const char *str, const char *pat) {
    const unsigned char *str_ptr = (const unsigned char *)str - 1;
    const unsigned char *pat_start = (const unsigned char *)pat - 1;
    unsigned long firstc, str_char, pat_char;

    if (pat == 0 || !(firstc = *++pat_start)) {
        return (char *)str;
    }

    while ((str_char = *++str_ptr) != 0) {
        if (str_char == firstc) {
            const unsigned char *match_ptr = str_ptr - 1;
            const unsigned char *pat_ptr = pat_start - 1;

            while ((str_char = *++match_ptr) == (pat_char = *++pat_ptr) && str_char) {
            }

            if (!pat_char) {
                return (char *)str_ptr;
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
