#include "types.h"


/* --- dol/SJUNI_Init.c --- */
struct fn_80058754_lbl_8018F2A8 {
    u32 unk_0;
};

extern struct fn_80058754_lbl_8018F2A8 lbl_8018F2A8[];
extern u32 lbl_8018F2AC[];
extern u32 memset(u32, u32, u32);

u32 SJUNI_Init(u32 arg0, u32 arg1);

/* --- dol/SJ_SearchTag.c --- */
typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

int strncmp(const char *lhs, const char *rhs, unsigned long count);

extern int sj_hex_value[0x70];

static inline int sj_hexstr_to_val(const unsigned char *text, const int *table) {
    int value;
    value = table[(signed char)text[0]];
    value = (value << 4) + table[(signed char)text[1]];
    value = (value << 4) + table[(signed char)text[2]];
    value = (value << 4) + table[(signed char)text[3]];
    value = (value << 4) + table[(signed char)text[4]];
    value = (value << 4) + table[(signed char)text[5]];
    value = (value << 4) + table[(signed char)text[6]];
    return value;
}

unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator,
                           SJCK *result);

/* --- dol/SJ_SplitChunk.c --- */
/* --- dol/SJ_SplitChunk.c --- */
struct fn_800589BC_Arg2 {
    u32 unk_0;
    u32 unk_4;
};
struct fn_800589BC_Arg3 {
    u32 unk_0;
    u32 unk_4;
};
struct fn_800589BC_Copy8 { u32 a[2]; };

u32 SJ_SplitChunk(u32 arg0, u32 arg1, struct fn_800589BC_Arg2 *arg2, struct fn_800589BC_Arg3 *arg3);

/* --- dol/SJERR_CallErr.c --- */
extern u32 SVM_CallErr1(void);

void SJERR_CallErr(void) {
    SVM_CallErr1();
}
