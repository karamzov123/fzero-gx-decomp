#include "types.h"
#include "version.h"
#include "rel/main_rel/archive_load.h"
#include "game/main_rel/parts.h"
#include "rel/main_rel/part_display.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"

typedef float f32;

typedef unsigned char u8;

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;

typedef unsigned short u16;

/* The three part records have stride 0x360. Each model slot points to
 * a reference with the model handle at offset 8. */
typedef struct {
    void *model;
} PartModelHandle;

typedef struct {
    u8 pad[8];
    PartModelHandle *handle;
} PartModelRef;

typedef struct {
    u8 pad[0x344];
    PartModelRef *ref;
} PartModelSlot;

typedef struct CompareEntry {
    s16 index;
    f32 value;
} CompareEntry;
extern u32 lbl_801A66A4;
extern void fn_1_14A1AC(u8 arg);
extern void fn_1_A2D84(u32 arg0);
extern f64 lbl_1_rodata_99B0;
extern int fn_1_8623C(void);
extern u32 lbl_801A66B4;
extern void fn_1_14E9E4(int arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern void fn_1_14A9D0(u8 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5);
extern void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2);
extern void fn_1_14CA4C(void);
extern u8 lbl_1_rodata_9B04[300];
extern void fn_1_8019C(void *arg0);
extern u8 __lower_map[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *name);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s16 fn_1_14F344(s16);
extern u8 lbl_1_rodata_9CDC[1200];
extern u8 *fn_1_14F608(void *arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u8 lbl_1_rodata_A18C[1800];
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
extern const u8 lbl_1_rodata_AF9C[2040];
extern u8 lbl_1_rodata_B794[240];
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 lbl_1_rodata_99D8[75];
extern u8 lbl_1_rodata_CB98[324];
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14BFB8(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
extern void fn_1_14DEC8(void *arg0, void **arg1, void **arg2, s16 arg3, int mode, f32 alpha);
extern void fn_1_14E09C(void *arg0, void *arg1, s16 arg2, int mode, f32 alpha);
extern void fn_1_14E1E0(void *arg0, void *arg1, s16 arg2, int mode, f32 alpha);
extern u8 lbl_1_rodata_B884[76];
extern u8 lbl_1_rodata_B8D8[1200];
extern u8 lbl_1_rodata_BD88[2400];
extern u8 lbl_1_rodata_C6E8[1200];
extern void fn_1_3F2A0(void);
extern void fn_1_1556B4(u8 arg0, u8 arg1);
extern u32 fn_1_155F8C(void);
extern s32 fn_1_14CEB8(u8 *name);
extern void fn_1_155FB4(char *arg);
extern char *strncpy(char *dst, const char *src, size_t n);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u8 *strstr(const u8 *str, const u8 *needle);
extern u8 lbl_1_bss_8E598[148];
extern u8 lbl_1_bss_8E62C[132];
extern const u8 lbl_1_rodata_9828[172];
extern const u8 lbl_1_rodata_98D4[208];
extern const f32 lbl_1_rodata_9C30;
extern void fn_1_55FF0(f32 scale);
extern void fn_80072558(void);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_556B8(void *value);
extern void fn_1_55210(void *value);
extern void fn_1_151C78(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern char * fn_1_14EBF8(s16, char *, s16);
extern char * fn_1_14EA74(s16, char *, s16);
extern s32 fn_1_14ED00(s32 arg0, void *arg1, s32 arg2);
extern u8 lbl_1_bss_718E0[];
extern u32 fn_1_155F7C(void);
extern u8 lbl_1_rodata_A894[1800];


/* fzgx:begin fn_1_14A00C noprologue */
#include "types.h"
#include "version.h"

extern s32 lbl_1_bss_8E520;
extern u8 lbl_1_bss_8E524;

#if VERSION == VERSION_PAL
/* the TU's .data from its start (lbl_1_data_42878). Each language has its letters as Shift-JIS full-width
 * characters and as the single-byte characters they stand for, in the same order; the link binds them to the
 * retail tables */
char fzgx_obj_lbl_1_data_42878[4] = "NON";
u8 fzgx_pool_gap_4[0x5FC] = {1};
u16 english_wide_upper[30] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C,
    0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279,
    0x81E7, 0x81E8,
};
u16 english_wide_lower[30] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D,
    0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x81E7, 0x81E8,
};
u8 english_upper[29] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ  ";
u8 english_lower[29] = "abcdefghijklmnopqrstuvwxyz  ";
u16 german_wide_upper[32] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C,
    0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279,
    0x86C4, 0x86D6, 0x86DC, 0x81E7, 0x81E8,
};
u16 german_wide_lower[34] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D,
    0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x86DF, 0x86E4, 0x86F6, 0x86FC, 0x81E7, 0x81E8,
};
u8 german_upper[32] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC4\xD6\xDC  ";
u8 german_lower[33] = "abcdefghijklmnopqrstuvwxyz\xDF\xE4\xF6\xFC  ";
u16 french_wide_upper[46] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C,
    0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279,
    0x86C2, 0x86C0, 0x86C4, 0x86C7, 0x86C9, 0x86C8, 0x86CA, 0x86CB, 0x86CE, 0x86CF, 0x86D4, 0x86BD, 0x86D6,
    0x86D9, 0x86DB, 0x86DC, 0x81E7, 0x81E8,
};
u16 french_wide_lower[46] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D,
    0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x86E2, 0x86E0, 0x86E4, 0x86E7, 0x86E9, 0x86E8, 0x86EA, 0x86EB, 0x86EE, 0x86EF, 0x86F4, 0x86BE, 0x86F6,
    0x86F9, 0x86FB, 0x86FC, 0x81E7, 0x81E8,
};
u8 french_upper[45] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC2\xC0\xC4\xC7\xC9\xC8\xCA\xCB\xCE\xCF\xD4\xBD\xD6\xD9\xDB\xDC  ";
u8 french_lower[45] = "abcdefghijklmnopqrstuvwxyz\xE2\xE0\xE4\xE7\xE9\xE8\xEA\xEB\xEE\xEF\xF4\xBE\xF6\xF9\xFB\xFC  ";
u16 spanish_wide_upper[36] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C,
    0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279,
    0x86C1, 0x86C9, 0x86CD, 0x86D1, 0x86D3, 0x86DA, 0x86DC, 0x81E7, 0x81E8,
};
u16 spanish_wide_lower[36] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D,
    0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x86E1, 0x86E9, 0x86ED, 0x86F1, 0x86F3, 0x86FA, 0x86FC, 0x81E7, 0x81E8,
};
u8 spanish_upper[36] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC1\xC9\xCD\xD1\xD3\xDA\xDC  ";
u8 spanish_lower[36] = "abcdefghijklmnopqrstuvwxyz\xE1\xE9\xED\xF1\xF3\xFA\xFC  ";
u16 italian_wide_upper[36] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C,
    0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279,
    0x86C0, 0x86C8, 0x86C9, 0x86CC, 0x86D2, 0x86D9, 0x81E7, 0x81E8,
};
u16 italian_wide_lower[36] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D,
    0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x86E0, 0x86E8, 0x86E9, 0x86EC, 0x86F2, 0x86F9, 0x81E7, 0x81E8,
};
u8 italian_upper[35] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC0\xC8\xC9\xCC\xD2\xD9  ";
u8 italian_lower[35] = "abcdefghijklmnopqrstuvwxyz\xE0\xE8\xE9\xEC\xF2\xF9  ";
u16 wide_symbols[32] = {
    0x8143, 0x8144, 0x8148, 0x8149, 0x817B, 0x817C, 0x815E, 0x815F, 0x8181, 0x8183, 0x8184, 0x8146, 0x8147,
    0x814C, 0x814D, 0x814F, 0x8151, 0x8162, 0x8169, 0x816A, 0x816D, 0x816E, 0x816F, 0x8170, 0x8190, 0x8193,
    0x8194, 0x8195, 0x8196, 0x8197, 0x8140,
};
u16 wide_digits[12] = {
    0x824F, 0x8250, 0x8251, 0x8252, 0x8253, 0x8254, 0x8255, 0x8256, 0x8257, 0x8258,
};
u8 ascii_symbols[33] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
u8 ascii_digits[11] = "0123456789";

/* the TU's .bss from its start (lbl_1_bss_8E518): the letters of the current language */
u32 fzgx_obj_lbl_1_bss_8E518 = 0;
u16 *wide_upper = NULL;
u16 *wide_lower = NULL;
u8 *ascii_upper = NULL;
u8 *ascii_lower = NULL;

extern s32 lbl_801A66B4;

/* Full-width form of a single-byte character in the current language, or NULL (PAL only). */
char *fn_1_14A87C(u8 *c) {
    s32 i;
    s32 upper_count;
    s32 lower_count;

    switch (lbl_801A66B4) {
    case 0:
    default:
        wide_upper = english_wide_upper;
        wide_lower = english_wide_lower;
        ascii_upper = english_upper;
        ascii_lower = english_lower;
        upper_count = sizeof(english_upper);
        lower_count = sizeof(english_lower);
        break;
    case 1:
        wide_upper = german_wide_upper;
        wide_lower = german_wide_lower;
        ascii_upper = german_upper;
        ascii_lower = german_lower;
        upper_count = sizeof(german_upper);
        lower_count = sizeof(german_lower);
        break;
    case 2:
        wide_upper = french_wide_upper;
        wide_lower = french_wide_lower;
        ascii_upper = french_upper;
        ascii_lower = french_lower;
        upper_count = sizeof(french_upper);
        lower_count = sizeof(french_lower);
        break;
    case 3:
        wide_upper = spanish_wide_upper;
        wide_lower = spanish_wide_lower;
        ascii_upper = spanish_upper;
        ascii_lower = spanish_lower;
        upper_count = sizeof(spanish_upper);
        lower_count = sizeof(spanish_lower);
        break;
    case 4:
        wide_upper = italian_wide_upper;
        wide_lower = italian_wide_lower;
        ascii_upper = italian_upper;
        ascii_lower = italian_lower;
        upper_count = sizeof(italian_upper);
        lower_count = sizeof(italian_lower);
        break;
    }

    for (i = 0; i < upper_count; i++) {
        if (*c == ascii_upper[i]) {
            return (char *)&wide_upper[i];
        }
    }
    for (i = 0; i < lower_count; i++) {
        if (*c == ascii_lower[i]) {
            return (char *)&wide_lower[i];
        }
    }
    for (i = 0; i < (s32)sizeof(ascii_symbols); i++) {
        if (*c == ascii_symbols[i]) {
            return (char *)&wide_symbols[i];
        }
    }
    for (i = 0; i < (s32)sizeof(ascii_digits); i++) {
        if (*c == ascii_digits[i]) {
            return (char *)&wide_digits[i];
        }
    }
    return NULL;
}
#endif

void fn_1_14A00C(void) {
    lbl_1_bss_8E520 = 1;
    lbl_1_bss_8E524 = 0xff;
}
/* fzgx:end fn_1_14A00C */

/* fzgx:begin fn_1_14A028 noprologue */
#include "types.h"
#include "version.h"

extern u8 lbl_1_bss_38200;
extern u16 lbl_1_bss_50EC[10];
extern u32 lbl_801A66A4;

typedef struct {
    void (*unk_0)(void *, u32);
    void (*unk_4)(void);
    void (*unk_8)(void);
    u32 unk_C;
} Ent;

extern Ent lbl_1_data_42B94[];

typedef struct {
    u32 unk_0;
    u8 pad_4[4];
    u8 unk_8;
} Obj3C30;
extern Obj3C30 lbl_1_bss_3C30;

typedef struct {
    u32 unk_0;
#if VERSION == VERSION_PAL
    void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[6];
    u8 unk_C;
    u8 pad_D[3];
    u32 unk_10;
    u8 unk_14;
} Obj518;
extern Obj518 lbl_1_bss_8E518;

typedef struct {
    u8 pad_0[8];
    u16 unk_8;
} Obj9F8;
extern Obj9F8 lbl_1_bss_9F8;

extern void fn_1_14A1AC(u8);

void fn_1_14A028(void) {
    u32 fzgx_value;
    Obj518 *s = &lbl_1_bss_8E518;
    int flag = 1;
    u8 tmp_ra2;

    if ((lbl_1_bss_3C30.unk_0 & 0x8) == 0 && (((((0x1000 & lbl_1_bss_3C30.unk_0))) != ((0))))) {
        if ((((lbl_1_bss_38200) != ((0))))) {
            flag = 0;
        } else {
            int n = lbl_1_bss_3C30.unk_8;
            int i = 0;

            while (n > 0) {
                if (lbl_1_bss_50EC[i] != 0) {
                    flag = 0;
                    break;
                }
                i++;
                n--;
            }
        }

        tmp_ra2 = s->unk_C;

        if ((((tmp_ra2) != s->unk_5))) {
            if ((((tmp_ra2) != ((0xFF))))) {
                lbl_1_data_42B94[tmp_ra2].unk_8();
            }

            tmp_ra2 = s->unk_5;
            fzgx_value = lbl_801A66A4;
            s->unk_C = tmp_ra2;
            s->unk_10 = fzgx_value;
            lbl_1_data_42B94[tmp_ra2].unk_0(lbl_1_data_42B94, lbl_801A66A4);
        }

        fn_1_14A1AC(s->unk_5);

        if ((((flag) != ((0))))) {
            lbl_1_data_42B94[s->unk_5].unk_4();
            if (((0) != (((lbl_1_bss_9F8.unk_8 >> 4) & 1)))) {
                s->unk_14 ^= 1;
            }
        }
    }
}
/* fzgx:end fn_1_14A028 */

/* fzgx:begin fn_1_14A17C noprologue */
#include "types.h"
#include "version.h"

typedef struct {
    u8 pad_0[VERSION_SELECT(0x18, 0x28, 0x18)]; /* PAL: 16 bytes of language tables at 4 */
    f32 unk_18;
    f32 unk_1c;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
} fn_1_14A17C_Obj_1_bss_8E518;

extern const f32 lbl_1_rodata_99A4;
extern fn_1_14A17C_Obj_1_bss_8E518 lbl_1_bss_8E518;

// Reset the static display state to its initial values.
void fn_1_14A17C(void) {
    lbl_1_bss_8E518.unk_20 = 0;
    lbl_1_bss_8E518.unk_18 = lbl_1_rodata_99A4;
    lbl_1_bss_8E518.unk_1c = lbl_1_rodata_99A4;
    lbl_1_bss_8E518.unk_24 = 0;
    lbl_1_bss_8E518.unk_28 = 0;
    lbl_1_bss_8E518.unk_2c = 0;
}
/* fzgx:end fn_1_14A17C */

/* fzgx:begin fn_1_14A1AC */
typedef struct {
    u8 pad_0[0x8];
    u8 unk_8;
    u8 unk_9;
} fn_1_14A1AC_Obj_1_bss_3C30;


void fn_1_14A1AC(u8 arg) {
    if (lbl_1_bss_960 == 1) {
        lbl_1_bss_8E548 = 4;
        return;
    }

    switch (arg) {
    case 5:
    case 6:
        lbl_1_bss_8E548 = 4;
        return;
    case 3:
        lbl_1_bss_8E548 = ((fn_1_14A1AC_Obj_1_bss_3C30 *)&lbl_1_bss_3C30)->unk_9 < 6 ? ((fn_1_14A1AC_Obj_1_bss_3C30 *)&lbl_1_bss_3C30)->unk_9 : 6;
        return;
    case 4:
        lbl_1_bss_8E548 = ((fn_1_14A1AC_Obj_1_bss_3C30 *)&lbl_1_bss_3C30)->unk_8 < 6 ? ((fn_1_14A1AC_Obj_1_bss_3C30 *)&lbl_1_bss_3C30)->unk_8 : 6;
        return;
    default:
        lbl_1_bss_8E548 = ((fn_1_14A1AC_Obj_1_bss_3C30 *)&lbl_1_bss_3C30)->unk_9 < 6 ? ((fn_1_14A1AC_Obj_1_bss_3C30 *)&lbl_1_bss_3C30)->unk_9 : 6;
        return;
    }
}
/* fzgx:end fn_1_14A1AC */

/* fzgx:begin fn_1_14A278 */
// fn_1_14A278: empty in retail (single blr).
void fn_1_14A278(void) {
}
/* fzgx:end fn_1_14A278 */

/* fzgx:begin fn_1_14A27C */
// fn_1_14A27C: empty in retail (single blr).
void fn_1_14A27C(void) {
}
/* fzgx:end fn_1_14A27C */

/* fzgx:begin fn_1_14A280 */
// fn_1_14A280: empty in retail (single blr).
void fn_1_14A280(void) {
}
/* fzgx:end fn_1_14A280 */

/* fzgx:begin fn_1_14A284 */
extern void *fn_1_5910(void);
extern s32 fn_1_149FB4(void *obj);
extern int fn_1_3F864(void);
extern void fn_1_A52B0(u8 value);

void fn_1_14A284(void) {
    void *obj;
    s32 value;
    s32 ok;

    obj = fn_1_5910();
    fn_1_149FB4(obj);
    if (fn_1_3F864() != 0) {
        if (lbl_1_bss_3C30.unk_5 == 2) {
            value = fn_1_149FB4(obj);
            ok = (value + 1 > 30) ? 0 : (value + 1 >= 1);
            if (ok != 0) {
                fn_1_A52B0((value + 1));
            }
        } else {
            fn_1_A2D84(0xA9071F00);
        }
    }
}
/* fzgx:end fn_1_14A284 */

/* fzgx:begin fn_1_14A328 */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
u8 lbl_1_bss_8E518__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E51D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
u32 fzgx_obj_lbl_1_bss_8E520;
u8 fzgx_obj_lbl_1_bss_8E524;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E525;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
u32 fzgx_obj_lbl_1_bss_8E528;
u8 fzgx_obj_lbl_1_bss_8E52C;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
u8 lbl_1_bss_8E530;
u8 lbl_1_bss_8E530__fzgx_offset_1;
u16 lbl_1_bss_8E530__fzgx_offset_2;
u32 lbl_1_bss_8E534;
u32 lbl_1_bss_8E538;
u32 lbl_1_bss_8E53C;
u32 fzgx_obj_lbl_1_bss_8E540;
u32 fzgx_obj_lbl_1_bss_8E544;
u8 fzgx_obj_lbl_1_bss_8E548;
u8 lbl_1_bss_8E548__fzgx_offset_1;
u16 lbl_1_bss_8E548__fzgx_offset_2;
u32 lbl_1_bss_8E548__fzgx_offset_4;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_tables;
#endif
    s = lbl_1_bss_8E518__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E51D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E520;
    s = fzgx_obj_lbl_1_bss_8E524;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E528;
    s = fzgx_obj_lbl_1_bss_8E52C;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
    s = lbl_1_bss_8E530;
    s = lbl_1_bss_8E530__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_8E530__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_8E534;
    s = *(u8 *)&lbl_1_bss_8E538;
    s = *(u8 *)&lbl_1_bss_8E53C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E540;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E544;
    s = fzgx_obj_lbl_1_bss_8E548;
    s = lbl_1_bss_8E548__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_4;
}
#pragma section code_type ".text"

void fn_1_14A328(void) {
    Obj_1_bss_3C30 *p_lbl_1_bss_3C30;
    f32 v0;
    s32 v1;
    u8 v2;
    void * v3;
    void * v4;
    u8 v5;
    u8 v8;
    u32 v9;
    u32 v10;
    void * v12;
    void * v11;
    u8 v13;
    s32 v15;
    u8 v16;
    u8 v17;
    u8 v18;
    void * v19;
    void * v20;
    u8 v21;
    u8 v24;
    u32 v25;
    u32 v26;
    void * v28;
    void * v27;
    u8 v29;
    s32 v31;
    u8 v32;
    u8 v33;
    void * v34;
    void * v35;
    u8 v36;
    u8 v39;
    u32 v40;
    u32 v41;
    void * v43;
    void * v42;
    u8 v44;
    s32 v46;
    u8 v47;
    u8 v48;
    int t0;
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;

    if ((s32)lbl_1_bss_25BA0.unk_0 == 0 && ((lbl_1_bss_9F8[0].pressed.buttons >> 8) & 0x1) != 0) {
    p_lbl_1_bss_3C30 = &lbl_1_bss_3C30;
    if ((p_lbl_1_bss_3C30->unk_0 & 0x4000000) != 0) {
    v2 = p_lbl_1_bss_3C30->unk_9;
    if (v2 >= 2) {
    fzgx_obj_lbl_1_bss_8E51D = 7;
    lbl_1_bss_8E518__fzgx_offset_4 = 0;
    if (lbl_1_bss_960 == 1) {
    fzgx_obj_lbl_1_bss_8E548 = 4;
    } else {
    fzgx_obj_lbl_1_bss_8E548 = v2 < 6 ? v2 : 6;
    }
    if ((s32)fzgx_obj_lbl_1_bss_8E540 != 0) {
    v3 = &lbl_1_bss_8E530;
    v4 = &lbl_1_bss_8E538;
    t0 = fn_1_8623C();
    v5 = fzgx_obj_lbl_1_bss_8E548;
    v8 = *((u8 *)&lbl_1_bss_3C30 + t0 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
    v1 = v8 - ((v5 >> 1) - 1);
    lbl_1_bss_8E538 = v8;
    lbl_1_bss_8E538 = v1;
    if (v1 < 0) {
    *(u32 *)((u8 *)v4 + 0) = 0;
    } else {
    v9 = (p_lbl_1_bss_3C30->unk_9 - v5);
    if (v1 >= (s32)v9) {
    *(u32 *)((u8 *)v4 + 0) = v9;
    }
    }
    v10 = *(u32 *)(v4);
    v0 = lbl_1_rodata_99B0;
    *(f32 *)((u8 *)v3 + 0) = (f32)(s32)v10;
    } else {
    v11 = &lbl_1_bss_8E530;
    v12 = (void *)&lbl_1_bss_8E538;
    t1 = fn_1_8623C();
    v13 = fzgx_obj_lbl_1_bss_8E548;
    v1 = *((u8 *)&lbl_1_bss_3C30 + t1 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
    v15 = v1 - ((v13 >> 1) - 1);
    lbl_1_bss_8E538 = v1;
    lbl_1_bss_8E538 = v15;
    if (v15 < 0) {
    *(u32 *)((u8 *)v12 + 0) = 0;
    } else {
    v16 = fzgx_obj_lbl_1_bss_8E51D;
    if (*(s32 *)v12 >= (v16 == 4 ? lbl_1_bss_3C30.unk_8 : p_lbl_1_bss_3C30->unk_9) - v13) {
    *(s32 *)v12 = (u8)(v16 == 4 ? lbl_1_bss_3C30.unk_8 : p_lbl_1_bss_3C30->unk_9) - v13;
    }
    }
    v17 = v16;
    if (fzgx_obj_lbl_1_bss_8E51D == 4) {
    v1 = (uintptr_t)&lbl_1_bss_3C30;
    v17 = *(u8 *)(v1 + 8);
    } else {
    v17 = p_lbl_1_bss_3C30->unk_9;
    }
    v1 = 0x43300000;
    v0 = ((u32)(v17 & 0xFF));
    *(f32 *)((u8 *)v11 + 0) = (f32)(v0 - (f32)(u32)fzgx_obj_lbl_1_bss_8E548);
    }
    } else {
    fzgx_obj_lbl_1_bss_8E51D = 8;
    }
    } else {
    v18 = p_lbl_1_bss_3C30->unk_5;
    switch (v18) {
    case 1:
    fzgx_obj_lbl_1_bss_8E51D = 1;
    lbl_1_bss_8E518__fzgx_offset_4 = 0;
    if (lbl_1_bss_960 == 1) {
    fzgx_obj_lbl_1_bss_8E548 = 4;
    } else {
    v1 = p_lbl_1_bss_3C30->unk_9;
    fzgx_obj_lbl_1_bss_8E548 = (u32)v1 < 6 ? v1 : 6;
    }
    if ((s32)fzgx_obj_lbl_1_bss_8E540 != 0) {
    v19 = &lbl_1_bss_8E530;
    v20 = &lbl_1_bss_8E538;
    t2 = fn_1_8623C();
    v21 = fzgx_obj_lbl_1_bss_8E548;
    v24 = *((u8 *)&lbl_1_bss_3C30 + t2 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
    v1 = v24 - ((v21 >> 1) - 1);
    lbl_1_bss_8E538 = v24;
    lbl_1_bss_8E538 = v1;
    if (v1 < 0) {
    *(u32 *)((u8 *)v20 + 0) = 0;
    } else {
    v25 = (lbl_1_bss_3C30.unk_9 - v21);
    if (v1 >= (s32)v25) {
    *(u32 *)((u8 *)v20 + 0) = v25;
    }
    }
    v26 = *(u32 *)(v20);
    v0 = lbl_1_rodata_99B0;
    *(f32 *)((u8 *)v19 + 0) = (f32)(s32)v26;
    } else {
    v27 = &lbl_1_bss_8E530;
    v28 = &lbl_1_bss_8E538;
    t3 = fn_1_8623C();
    v29 = fzgx_obj_lbl_1_bss_8E548;
    v1 = *((u8 *)&lbl_1_bss_3C30 + t3 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
    v31 = v1 - ((v29 >> 1) - 1);
    lbl_1_bss_8E538 = v1;
    lbl_1_bss_8E538 = v31;
    if (v31 < 0) {
    *(u32 *)((u8 *)v28 + 0) = 0;
    } else {
    v32 = fzgx_obj_lbl_1_bss_8E51D;
    if (*(s32 *)v28 >= (v32 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v29) {
    *(s32 *)v28 = (u8)(v32 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v29;
    }
    }
    v33 = v32;
    if (fzgx_obj_lbl_1_bss_8E51D == 4) {
    v1 = (uintptr_t)&lbl_1_bss_3C30;
    v33 = *(u8 *)(v1 + 8);
    } else {
    v1 = (uintptr_t)&lbl_1_bss_3C30;
    v33 = *(u8 *)(v1 + 9);
    }
    v1 = 0x43300000;
    v0 = ((u32)(v33 & 0xFF));
    *(f32 *)((u8 *)v27 + 0) = (f32)(v0 - (f32)(u32)fzgx_obj_lbl_1_bss_8E548);
    break;
    case 2:
    fzgx_obj_lbl_1_bss_8E51D = 6;
    break;
    case 0:
case 6:
    fzgx_obj_lbl_1_bss_8E51D = 3;
    lbl_1_bss_8E518__fzgx_offset_4 = 0;
    if (lbl_1_bss_960 == 1) {
    fzgx_obj_lbl_1_bss_8E548 = 4;
    } else {
    v1 = (uintptr_t)&lbl_1_bss_3C30;
    v1 = *(u8 *)(v1 + 9);
    fzgx_obj_lbl_1_bss_8E548 = (u32)v1 < 6 ? v1 : 6;
    }
    if ((s32)fzgx_obj_lbl_1_bss_8E540 != 0) {
    v34 = &lbl_1_bss_8E530;
    v35 = &lbl_1_bss_8E538;
    t4 = fn_1_8623C();
    v36 = fzgx_obj_lbl_1_bss_8E548;
    v39 = *((u8 *)&lbl_1_bss_3C30 + t4 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
    v1 = v39 - ((v36 >> 1) - 1);
    lbl_1_bss_8E538 = v39;
    lbl_1_bss_8E538 = v1;
    if (v1 < 0) {
    *(u32 *)((u8 *)v35 + 0) = 0;
    } else {
    v40 = (lbl_1_bss_3C30.unk_9 - v36);
    if (v1 >= (s32)v40) {
    *(u32 *)((u8 *)v35 + 0) = v40;
    }
    }
    v41 = *(u32 *)(v35);
    v0 = lbl_1_rodata_99B0;
    *(f32 *)((u8 *)v34 + 0) = (f32)(s32)v41;
    } else {
    v42 = &lbl_1_bss_8E530;
    v43 = &lbl_1_bss_8E538;
    t5 = fn_1_8623C();
    v44 = fzgx_obj_lbl_1_bss_8E548;
    v1 = *((u8 *)&lbl_1_bss_3C30 + t5 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
    v46 = v1 - ((v44 >> 1) - 1);
    lbl_1_bss_8E538 = v1;
    lbl_1_bss_8E538 = v46;
    if (v46 < 0) {
    *(u32 *)((u8 *)v43 + 0) = 0;
    } else {
    v47 = fzgx_obj_lbl_1_bss_8E51D;
    if (*(s32 *)v43 >= (v47 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v44) {
    *(s32 *)v43 = (u8)(v47 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v44;
    }
    }
    v48 = v47;
    if (fzgx_obj_lbl_1_bss_8E51D == 4) {
    v1 = (uintptr_t)&lbl_1_bss_3C30;
    v48 = *(u8 *)(v1 + 8);
    } else {
    v1 = (uintptr_t)&lbl_1_bss_3C30;
    v48 = *(u8 *)(v1 + 9);
    }
    v1 = 0x43300000;
    *(f32 *)((u8 *)v42 + 0) = (f32)(((f32)((f32)(u32)(v48 & 0xFF))) - (f32)(u32)fzgx_obj_lbl_1_bss_8E548);
    break;
    default:
    fzgx_obj_lbl_1_bss_8E51D = 8;
    }
    }
    }
    }
    }
    return;
}
/* fzgx:end fn_1_14A328 */

/* fzgx:begin fn_1_14A9CC */
// fn_1_14A9CC: empty in retail (single blr).
void fn_1_14A9CC(void) {
}
/* fzgx:end fn_1_14A9CC */

/* fzgx:begin fn_1_14A9D0 */
typedef double f64;

#pragma section code_type ".fzgxpool"
static const u32 fn_1_14A9D0_fzgx_pool_table1[VERSION_SELECT(95, 95, 91)] = {0x82A082A2, 0x82A482A6, 0x82A882A9, 0x82AB82AD, 0x82AF82B1, 0x82B382B5, 0x82B782B9, 0x82BB82BD, 0x82BF82C2, 0x82C482C6, 0x82C882C9, 0x82CA82CB, 0x82CC82CD, 0x82D082D3, 0x82D682D9, 0x82DC82DD, 0x82DE82DF, 0x82E082E2, 0x82E482E6, 0x82E782E8, 0x82E982EA, 0x82EB82ED, 0x82EE82EF, 0x82F082F1, 0x82A482AA, 0x82AC82AE, 0x82B082B2, 0x82B482B6, 0x82B882BA, 0x82BC82BE, 0x82C082C3, 0x82C582C7, 0x82CE82D1, 0x82D482D7, 0x82DA82CF, 0x82D282D5, 0x82D882DB, 0x829F82A1, 0x82A382A5, 0x82A782C1, 0x82E182E3, 0x82E582EC, 0x00000000, 0x83418343, 0x83458347, 0x8349834A, 0x834C834E, 0x83508352, 0x83548356, 0x8358835A, 0x835C835E, 0x83608363, 0x83658367, 0x8369836A, 0x836B836C, 0x836D836E, 0x83718374, 0x8377837A, 0x837D837E, 0x83808381, 0x83828384, 0x83868388, 0x8389838A, 0x838B838C, 0x838D838F, 0x83908391, 0x83928393, 0x8394834B, 0x834D834F, 0x83518353, 0x83558357, 0x8359835B, 0x835D835F, 0x83618364, 0x83668368, 0x836F8372, 0x83758378, 0x837B8370, 0x83738376, 0x8379837C, 0x83408342, 0x83448346, 0x83488362, 0x83838385, 0x8387838E, 0x00000000, 0x81968196, 0x81960000, 0x83478374, 0x835B838D, 0x00000000,
#if VERSION != VERSION_JPN
    0x8265817C, 0x82798264, 0x8271826E, 0x00000000
#endif
}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_14A9D0_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_1_14A9D0_fzgx_pool_table1; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_14A9D0_fzgx_pool_prime2(void) {
volatile f32 s; volatile f64 d; /* fzgx-allow: S2 pool primer sinks */
s = 0.0f;
d = 4503599627370496.0;
d = 4503601774854144.0;
s = 0.20000000298023224f;
s = 0.10000000149011612f;
s = 0.05999999865889549f;
s = 0.014999999664723873f;
s = -0.10000000149011612f;
s = 0.05000000074505806f;
s = -0.05000000074505806f;
}
static const u32 fn_1_14A9D0_fzgx_pool_table3[1] = {0x00000000}; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_14A9D0_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_1_14A9D0_fzgx_pool_table3; } /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
struct fn_1_14A9D0_lbl_1_bss_8E518 {
u8 pad_0[VERSION_SELECT(0x4, 0x14, 0x4)]; /* PAL: 16 bytes of language tables at 4 */
u8 unk_4;
u8 pad_5[0xB];
u32 unk_10;
u8 pad_14[0x4];
f32 unk_18;
f32 unk_1C;
s32 unk_20;
s32 unk_24;
u8 pad_28[0x8];
u8 unk_30;
u8 pad_31[0x3];
f32 unk_34;
u8 unk_38;
u8 pad_39[0x3];
u32 unk_3C;
};

static const u8 fzgx_pool_fzgx_unused_rodata_9828[172] = {0x82,0xA0,0x82,0xA2,0x82,0xA4,0x82,0xA6,0x82,0xA8,0x82,0xA9,0x82,0xAB,0x82,0xAD,0x82,0xAF,0x82,0xB1,0x82,0xB3,0x82,0xB5,0x82,0xB7,0x82,0xB9,0x82,0xBB,0x82,0xBD,0x82,0xBF,0x82,0xC2,0x82,0xC4,0x82,0xC6,0x82,0xC8,0x82,0xC9,0x82,0xCA,0x82,0xCB,0x82,0xCC,0x82,0xCD,0x82,0xD0,0x82,0xD3,0x82,0xD6,0x82,0xD9,0x82,0xDC,0x82,0xDD,0x82,0xDE,0x82,0xDF,0x82,0xE0,0x82,0xE2,0x82,0xE4,0x82,0xE6,0x82,0xE7,0x82,0xE8,0x82,0xE9,0x82,0xEA,0x82,0xEB,0x82,0xED,0x82,0xEE,0x82,0xEF,0x82,0xF0,0x82,0xF1,0x82,0xA4,0x82,0xAA,0x82,0xAC,0x82,0xAE,0x82,0xB0,0x82,0xB2,0x82,0xB4,0x82,0xB6,0x82,0xB8,0x82,0xBA,0x82,0xBC,0x82,0xBE,0x82,0xC0,0x82,0xC3,0x82,0xC5,0x82,0xC7,0x82,0xCE,0x82,0xD1,0x82,0xD4,0x82,0xD7,0x82,0xDA,0x82,0xCF,0x82,0xD2,0x82,0xD5,0x82,0xD8,0x82,0xDB,0x82,0x9F,0x82,0xA1,0x82,0xA3,0x82,0xA5,0x82,0xA7,0x82,0xC1,0x82,0xE1,0x82,0xE3,0x82,0xE5,0x82,0xEC,0x00,0x00,0x00,0x00};
const u8 fzgx_pool_lbl_1_rodata_98D4[208] = {0x83,0x41,0x83,0x43,0x83,0x45,0x83,0x47,0x83,0x49,0x83,0x4A,0x83,0x4C,0x83,0x4E,0x83,0x50,0x83,0x52,0x83,0x54,0x83,0x56,0x83,0x58,0x83,0x5A,0x83,0x5C,0x83,0x5E,0x83,0x60,0x83,0x63,0x83,0x65,0x83,0x67,0x83,0x69,0x83,0x6A,0x83,0x6B,0x83,0x6C,0x83,0x6D,0x83,0x6E,0x83,0x71,0x83,0x74,0x83,0x77,0x83,0x7A,0x83,0x7D,0x83,0x7E,0x83,0x80,0x83,0x81,0x83,0x82,0x83,0x84,0x83,0x86,0x83,0x88,0x83,0x89,0x83,0x8A,0x83,0x8B,0x83,0x8C,0x83,0x8D,0x83,0x8F,0x83,0x90,0x83,0x91,0x83,0x92,0x83,0x93,0x83,0x94,0x83,0x4B,0x83,0x4D,0x83,0x4F,0x83,0x51,0x83,0x53,0x83,0x55,0x83,0x57,0x83,0x59,0x83,0x5B,0x83,0x5D,0x83,0x5F,0x83,0x61,0x83,0x64,0x83,0x66,0x83,0x68,0x83,0x6F,0x83,0x72,0x83,0x75,0x83,0x78,0x83,0x7B,0x83,0x70,0x83,0x73,0x83,0x76,0x83,0x79,0x83,0x7C,0x83,0x40,0x83,0x42,0x83,0x44,0x83,0x46,0x83,0x48,0x83,0x62,0x83,0x83,0x83,0x85,0x83,0x87,0x83,0x8E,0x00,0x00,0x00,0x00,0x81,0x96,0x81,0x96,0x81,0x96,0x00,0x00,0x83,0x47,0x83,0x74,0x83,0x5B,0x83,0x8D,0x00,0x00,0x00,0x00,0x82,0x65,0x81,0x7C,0x82,0x79,0x82,0x64,0x82,0x71,0x82,0x6E,0x00,0x00,0x00,0x00};
const f32 fzgx_pool_lbl_1_rodata_99A4 = 0.0f;
const u8 fzgx_pool_lbl_1_rodata_99A8[8] = {0x43,0x30,0x00,0x00,0x00,0x00,0x00,0x00};
const f64 fzgx_pool_lbl_1_rodata_99B0 = 4503601774854144.0;
const f32 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_8 = 0.200000003f;
const f32 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_C = 0.100000001f;
const f32 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_10 = 0.0599999987f;
const f32 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_14 = 0.0149999997f;
const f32 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_18 = -0.100000001f;
const f32 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_1C = 0.0500000007f;
const f32 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_20 = -0.0500000007f;
const u8 fzgx_pool_lbl_1_rodata_99B0__fzgx_offset_24[4] = {0x00,0x00,0x00,0x00};
/* 1 when x is within eps of n */
/* cursor count that fits on the page */
typedef struct lbl_1_bss_9F8_t {
    u8 pad_0[0x10];
    u16 unk_10;
    u16 unk_12;
    u8 pad_14[0x3c];
} lbl_1_bss_9F8_t;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
lbl_1_bss_9F8_t fzgx_obj_lbl_1_bss_9F8;
u32 fzgx_obj_lbl_1_bss_A48[16];
u32 fzgx_obj_lbl_1_bss_A88[6];
u32 fzgx_obj_lbl_1_bss_AA0[84];
u32 lbl_1_bss_BF0[32];
u32 fzgx_obj_lbl_1_bss_C70[20];

#pragma opt_dead_assignments off
void fn_1_14A9D0(u8 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5)
{
struct fn_1_14A9D0_lbl_1_bss_8E518 *p;
f32 *pos;
s32 *target;
s32 n;
u32 elapsed;
f32 x;
struct { f32 value; } cur;
struct { f32 value; } lo;
f32 k;
f32 step;
f32 delta;
s32 near;
p = &(*((struct fn_1_14A9D0_lbl_1_bss_8E518 *)&lbl_1_bss_8E518));
p->unk_38 = arg0;
p->unk_3C = arg3;
if (arg5 != 0) {
pos = &p->unk_1C;
target = &p->unk_24;
} else {
pos = &p->unk_18;
target = &p->unk_20;
}
if ((lbl_801A66A4 - p->unk_10) > arg3) {
if (((fzgx_obj_lbl_1_bss_9F8.unk_10 >> 3) & 1) || ((fzgx_obj_lbl_1_bss_9F8.unk_12 >> 3) & 1)) {
n = *target;
if (n > 0) {
*target = n - 1;
fn_1_A2D84(0xA9010400U);
}
} else if (((fzgx_obj_lbl_1_bss_9F8.unk_10 >> 2) & 1) || ((fzgx_obj_lbl_1_bss_9F8.unk_12 >> 2) & 1)) {
n = *target;
if (n < (p->unk_38 - p->unk_30)) {
*target = n + 1;
fn_1_A2D84(0xA9010400U);
}
}
}
elapsed = lbl_801A66A4 - p->unk_10;
if (elapsed > arg2) {
if (elapsed >= p->unk_3C) {
cur.value = *pos;
lo.value = 0.0f;
delta = 0.2f * ((f32)*target - cur.value);
*pos = cur.value + delta;
*pos = (((*pos) < (lo.value)) ? (lo.value) : (((*pos) > (((f32)((p)->unk_38 - (p)->unk_30)))) ? (((f32)((p)->unk_38 - (p)->unk_30))) : (*pos))) ;
n = *target;
x = *pos;
near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1)) ;
if (near != 0) {
*pos = (f32)n;
}
goto done; /* Retail's settled interpolation path skips the scrolling update below. */
} else if (arg1 != 0) {
if (p->unk_4 != 0) {
k = 0.06f;
} else {
k = 0.015f;
}
step = k * ((f32)*target - *pos);
if (step < 0.0f) {
if (step > -0.1f) {
step = -0.1f;
}
} else if (step < 0.1f) {
step = 0.1f;
}
*pos += step;
} else {
n = *target;
x = *pos;
if (n > x) {
x += 0.05f;
*pos = (((x) < ((f32)n)) ? (x) : ((f32)n)) ;
} else if (n < x) {
x += -0.05f;
*pos = (((x) > ((f32)n)) ? (x) : ((f32)n)) ;
}
}
x = *pos;
*pos = (((x) < (0.0f)) ? (0.0f) : (((x) > (((f32)((p)->unk_38 - (p)->unk_30)))) ? (((f32)((p)->unk_38 - (p)->unk_30))) : (x))) ;
if ((s32)p->unk_34 != (s32)*pos) {
fn_1_A2D84(0xA9010500U);
}
p->unk_34 = *pos;
n = *target;
x = *pos;
near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1)) ;
if (near != 0) {
*pos = (f32)n;
elapsed = (u32)p->unk_3C;
p->unk_10 = (*(u32 *)&lbl_801A66A4) - elapsed;
}
}
done:
if (arg4 != 0) {
return;
}
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_14A9D0 */

/* fzgx:begin fn_1_14AE94 */
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u32 __cvt_fp2unsigned(f32);
extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);

void fn_1_14AE94(void) {
    if ((s32)lbl_1_bss_8E540 != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if ((s32)lbl_1_bss_8E540 == 0) {
        lbl_1_bss_8E540 = 1;
    }
}
/* fzgx:end fn_1_14AE94 */

/* fzgx:begin fn_1_14AED4 */
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern u32 __cvt_fp2unsigned(f32);
extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);

/* file-scope objects of the retail TU (from a matched sibling), in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
u8 lbl_1_bss_8E518__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E51D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
u32 fzgx_obj_lbl_1_bss_8E520;
u8 fzgx_obj_lbl_1_bss_8E524;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E525;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
u32 fzgx_obj_lbl_1_bss_8E528;
u8 fzgx_obj_lbl_1_bss_8E52C;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
f32 lbl_1_bss_8E530;
f32 lbl_1_bss_8E534;
s32 lbl_1_bss_8E538;
s32 lbl_1_bss_8E53C;
s32 fzgx_obj_lbl_1_bss_8E540;
s32 fzgx_obj_lbl_1_bss_8E544;
u8 fzgx_obj_lbl_1_bss_8E548;
u8 lbl_1_bss_8E548__fzgx_offset_1;
u16 lbl_1_bss_8E548__fzgx_offset_2;
u32 lbl_1_bss_8E548__fzgx_offset_4;
u8 lbl_1_bss_8E550;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E551;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
u32 lbl_1_bss_8E554;
u8 lbl_1_bss_8E554__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E559;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
u32 lbl_1_bss_8E55C;
u32 lbl_1_bss_8E560[4];
u32 lbl_1_bss_8E570[7];
s32 lbl_1_bss_8E570__fzgx_offset_1C;
u32 lbl_1_bss_8E570__fzgx_offset_20;

#pragma section code_type ".fzgxpool"
static void fn_1_14AED4_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_tables;
#endif
    s = lbl_1_bss_8E518__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E51D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E520;
    s = fzgx_obj_lbl_1_bss_8E524;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E528;
    s = fzgx_obj_lbl_1_bss_8E52C;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
    s = *(u8 *)&lbl_1_bss_8E530;
    s = *(u8 *)&lbl_1_bss_8E534;
    s = *(u8 *)&lbl_1_bss_8E538;
    s = *(u8 *)&lbl_1_bss_8E53C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E540;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E544;
    s = fzgx_obj_lbl_1_bss_8E548;
    s = lbl_1_bss_8E548__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_4;
    s = lbl_1_bss_8E550;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E551;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
    s = *(u8 *)&lbl_1_bss_8E554;
    s = lbl_1_bss_8E554__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E559;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
    s = *(u8 *)&lbl_1_bss_8E55C;
    s = *(u8 *)&lbl_1_bss_8E560;
    s = *(u8 *)&lbl_1_bss_8E570;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_20;
}
#pragma section code_type ".text"

/* number of selectable entries in the current mode */
static inline u8 fn_1_14AED4_sel_max(void) {
    return fzgx_obj_lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9;
}

static inline void fn_1_14AED4_set_from_list(f32 *pos, s32 *value) {
    u8 v;
    fn_1_3F2A0();
    v = *((u8 *)&lbl_1_bss_3C30 + fn_1_8623C() * 0xA0 + 0xDC);
    lbl_1_bss_8E53C = v;
    lbl_1_bss_8E53C = lbl_1_bss_8E53C - (fzgx_obj_lbl_1_bss_8E548 / 2 - 1);
    if (*value < 0) {
        *value = 0;
    } else if (*value >= lbl_1_bss_3C30.unk_9 - fzgx_obj_lbl_1_bss_8E548) {
        *value = lbl_1_bss_3C30.unk_9 - fzgx_obj_lbl_1_bss_8E548;
    }
    *pos = *value;
}

static inline void fn_1_14AED4_set_from_max(s32 *value, f32 *pos) {
    u8 v;
    fn_1_3F2A0();
    v = *((u8 *)&lbl_1_bss_3C30 + fn_1_8623C() * 0xA0 + 0xDC);
    lbl_1_bss_8E53C = v;
    lbl_1_bss_8E53C = v - (fzgx_obj_lbl_1_bss_8E548 / 2 - 1);
    if (*value < 0) {
        *value = 0;
    } else {
        s32 limit = fn_1_14AED4_sel_max() - fzgx_obj_lbl_1_bss_8E548;
        if (*value >= limit) {
            *value = fn_1_14AED4_sel_max() - fzgx_obj_lbl_1_bss_8E548;
        }
    }
    *pos = (f32)fn_1_14AED4_sel_max() - (f32)fzgx_obj_lbl_1_bss_8E548;
}

void fn_1_14AED4(void) {
    GamePad *flags;

    fn_1_14A9D0(fn_1_14AED4_sel_max(), 1, 30, 180, 1, 0);
    flags = &lbl_1_bss_9F8[0];
    if (((flags->pressed.buttons >> 8) & 1) && !((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
        if ((lbl_801A66A4) - fzgx_obj_lbl_1_bss_8E528 >= 195) {
            fzgx_obj_lbl_1_bss_8E51D = 2;
            lbl_1_bss_8E518__fzgx_offset_4 = 0;
            if (lbl_1_bss_960 == 1) {
                fzgx_obj_lbl_1_bss_8E548 = 4;
            } else {
                fzgx_obj_lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
            }
            if (fzgx_obj_lbl_1_bss_8E544 != 0) {
                f32 *pos = &lbl_1_bss_8E534;
                s32 *value = (s32 *)&lbl_1_bss_8E53C;
                fn_1_14AED4_set_from_list(pos, value);
            } else {
                s32 *value;
                f32 *pos;
                pos = &lbl_1_bss_8E534;
                value = &lbl_1_bss_8E53C;
                fn_1_14AED4_set_from_max(value, pos);
            }
            fn_1_A2D84(0xA9010400);
        } else {
            fn_1_14CA4C();
        }
    } else if ((flags->pressed.buttons >> 9) & 1) {
        fzgx_obj_lbl_1_bss_8E51D = 0;
        fn_1_A2D84(0xA9010400);
    }
}
/* fzgx:end fn_1_14AED4 */

/* fzgx:begin fn_1_14B1B8 */
// fn_1_14B1B8: empty in retail (single blr).
void fn_1_14B1B8(void) {
}
/* fzgx:end fn_1_14B1B8 */

/* fzgx:begin fn_1_14B1BC */
void fn_1_14B1BC(void) {
    int flag = lbl_1_bss_8E544;

    if (flag != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E544 = 1;
    }
}
/* fzgx:end fn_1_14B1BC */

/* fzgx:begin fn_1_14B1FC */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
u8 lbl_1_bss_8E518__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E51D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
u32 fzgx_obj_lbl_1_bss_8E520;
u8 fzgx_obj_lbl_1_bss_8E524;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E525;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
u32 fzgx_obj_lbl_1_bss_8E528;
u8 fzgx_obj_lbl_1_bss_8E52C;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
f32 lbl_1_bss_8E530;
u32 lbl_1_bss_8E534;
s32 lbl_1_bss_8E538;
u32 lbl_1_bss_8E53C;
s32 fzgx_obj_lbl_1_bss_8E540;
u32 fzgx_obj_lbl_1_bss_8E544;
u8 fzgx_obj_lbl_1_bss_8E548;
u8 lbl_1_bss_8E548__fzgx_offset_1;
u16 lbl_1_bss_8E548__fzgx_offset_2;
u32 lbl_1_bss_8E548__fzgx_offset_4;
u8 lbl_1_bss_8E550;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E551;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
u32 lbl_1_bss_8E554;
u8 lbl_1_bss_8E554__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E559;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
u32 lbl_1_bss_8E55C;
u32 lbl_1_bss_8E560[4];
u32 lbl_1_bss_8E570[7];
s32 lbl_1_bss_8E570__fzgx_offset_1C;
u32 lbl_1_bss_8E570__fzgx_offset_20;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_tables;
#endif
    s = lbl_1_bss_8E518__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E51D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E520;
    s = fzgx_obj_lbl_1_bss_8E524;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E528;
    s = fzgx_obj_lbl_1_bss_8E52C;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
    s = *(u8 *)&lbl_1_bss_8E530;
    s = *(u8 *)&lbl_1_bss_8E534;
    s = *(u8 *)&lbl_1_bss_8E538;
    s = *(u8 *)&lbl_1_bss_8E53C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E540;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E544;
    s = fzgx_obj_lbl_1_bss_8E548;
    s = lbl_1_bss_8E548__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_4;
    s = lbl_1_bss_8E550;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E551;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
    s = *(u8 *)&lbl_1_bss_8E554;
    s = lbl_1_bss_8E554__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E559;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
    s = *(u8 *)&lbl_1_bss_8E55C;
    s = *(u8 *)&lbl_1_bss_8E560;
    s = *(u8 *)&lbl_1_bss_8E570;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_20;
}
#pragma section code_type ".text"

/* row count of the list currently shown */
#define SEL_ROWS() (fzgx_obj_lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9)

void fn_1_14B1FC(void) {
    GamePad *flags;
    u8 mode;

    fn_1_3F2A0();
    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }

    if (fzgx_obj_lbl_1_bss_8E51D == 4) {
        mode = lbl_1_bss_3C30.unk_8;
    } else {
        mode = lbl_1_bss_3C30.unk_9;
    }
    fn_1_14A9D0(mode, 1, 30, 180, 0, 1);

    flags = &lbl_1_bss_9F8[0];
    if (((flags->pressed.buttons >> 8) & 1) != 0) {
        if (((lbl_1_bss_D58.unk_8 >> 12) & 1) == 0) {
            if (lbl_801A66A4 - fzgx_obj_lbl_1_bss_8E528 >= 0xC3) {
                fzgx_obj_lbl_1_bss_8E51D = 8;
                fn_1_A2D84(0xA9010400);
            } else {
                fn_1_14CA4C();
            }
            return;
        }
    }
    if (((flags->pressed.buttons >> 9) & 1) != 0) {
        fzgx_obj_lbl_1_bss_8E51D = 1;
        lbl_1_bss_8E518__fzgx_offset_4 = 0;
        if (lbl_1_bss_960 == 1) {
            fzgx_obj_lbl_1_bss_8E548 = 4;
        } else {
            fzgx_obj_lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
        }
        if (fzgx_obj_lbl_1_bss_8E540 != 0) {
            s32 *idx;
            f32 *pos;
            s32 v;
            u8 n;
            s32 w;
            s32 max;
            pos = &lbl_1_bss_8E530;
            idx = &lbl_1_bss_8E538;
            v = fn_1_8623C();
            n = fzgx_obj_lbl_1_bss_8E548;
            w = *((u8 *)&lbl_1_bss_3C30 + v * 0xA0 + lbl_1_bss_3C30.unk_A7 + 0xE2);
            lbl_1_bss_8E538 = w;
            lbl_1_bss_8E538 = w - ((n / 2) - 1);
            w = lbl_1_bss_8E538;
            if (w < 0) {
                *idx = 0;
            } else {
                max = lbl_1_bss_3C30.unk_9 - n;
                if (w >= max) {
                    *idx = max;
                }
            }
            *pos = (f32)*idx;
        } else {
            s32 *idx;
            f32 *pos;
            s32 v;
            u8 n;
            s32 w;
            pos = &lbl_1_bss_8E530;
            idx = &lbl_1_bss_8E538;
            v = fn_1_8623C();
            n = fzgx_obj_lbl_1_bss_8E548;
            w = *((u8 *)&lbl_1_bss_3C30 + v * 0xA0 + lbl_1_bss_3C30.unk_A7 + 0xE2);
            lbl_1_bss_8E538 = w;
            lbl_1_bss_8E538 = w - ((n / 2) - 1);
            if (lbl_1_bss_8E538 < 0) {
                *idx = 0;
            } else if (*idx >= SEL_ROWS() - n) {
                *idx = (u8)SEL_ROWS() - n;
            }
            *pos = (f32)(u8)SEL_ROWS() - (f32)fzgx_obj_lbl_1_bss_8E548;
        }
        fn_1_A2D84(0xA9010400);
    }
}
/* fzgx:end fn_1_14B1FC */

/* fzgx:begin fn_1_14B4FC */
extern s32 fn_1_3F864(void);

// fn_1_14B4FC: empty in retail (single blr).
void fn_1_14B4FC(void) {
}
/* fzgx:end fn_1_14B4FC */

/* fzgx:begin fn_1_14B500 */
/* local view of one seat's 0xA0-byte result record at lbl_1_bss_3C30+0xD4 (written by fn_1_2E928) */
typedef struct {
    u8 pad_0[0x18];
    u16 unk_18[6];
    u32 unk_24[5];
    u32 unk_38[18];
    u8 unk_80;
    u8 unk_81;
    u8 pad_82[0x1E];
} fn_1_14B500_Record;

/* local view of lbl_1_bss_3C30: the seat list at +0xE, the index byte at +0xA7, the records at +0xD4 */
typedef struct {
    u8 pad_0[0xE];
    u8 unk_E[30];
    u8 pad_2C[0x7B];
    u8 unk_A7;
    u8 pad_A8[0x2C];
    fn_1_14B500_Record unk_D4[30];
} fn_1_14B500_Setup;


void fn_1_14B500(void) {
    s32 i;
    RankEntry *e;
    fn_1_14B500_Record *rec;
    s32 flag;

    /* copy the first 10 seats of the list at +0xE and fields of their records */
    for (i = 0; i < 10; i++) {
        e = &lbl_1_bss_8EF68.entries[i];
        e->unk_1A = ((fn_1_14B500_Setup *)&lbl_1_bss_3C30)->unk_E[i];
        rec = &((fn_1_14B500_Setup *)&lbl_1_bss_3C30)->unk_D4[e->unk_1A];
        e->unk_0 = rec->unk_24[((fn_1_14B500_Setup *)&lbl_1_bss_3C30)->unk_A7];
        e->unk_4 = rec->unk_38[((fn_1_14B500_Setup *)&lbl_1_bss_3C30)->unk_A7];
        e->unk_18 = rec->unk_18[((fn_1_14B500_Setup *)&lbl_1_bss_3C30)->unk_A7];
        e->unk_1B = rec->unk_80;
        e->unk_1C = rec->unk_81;
    }
    if (fn_1_3F864() != 0) {
        fn_1_A2D84(0xA9070000);
    }
    flag = lbl_1_bss_8E540;
    if (flag != 0) {
        lbl_1_bss_8E528 = (lbl_801A66A4) - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E540 = 1;
    }
}
/* fzgx:end fn_1_14B500 */

/* fzgx:begin fn_1_14B62C */
typedef struct {
    u8 pad_0[0x4];
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[0xA];
    u32 unk_10;
    u8 pad_14[0x8];
    f32 unk_1C;
    u8 pad_20[0x4];
    s32 unk_24;
    u8 pad_28[0x4];
    s32 unk_2C;
    u8 unk_30;
} SelState_8E518;


/* file-scope objects of the retail TU (from a matched sibling), in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
u8 lbl_1_bss_8E518__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E51D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
u32 fzgx_obj_lbl_1_bss_8E520;
u8 fzgx_obj_lbl_1_bss_8E524;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E525;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
u32 fzgx_obj_lbl_1_bss_8E528;
u8 fzgx_obj_lbl_1_bss_8E52C;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
f32 lbl_1_bss_8E530;
u32 lbl_1_bss_8E534;
s32 lbl_1_bss_8E538;
u32 lbl_1_bss_8E53C;
s32 fzgx_obj_lbl_1_bss_8E540;
u32 fzgx_obj_lbl_1_bss_8E544;
u8 fzgx_obj_lbl_1_bss_8E548;
u8 lbl_1_bss_8E548__fzgx_offset_1;
u16 lbl_1_bss_8E548__fzgx_offset_2;
u32 lbl_1_bss_8E548__fzgx_offset_4;
u8 lbl_1_bss_8E550;
u8 fzgx_pool_lbl_1_bss_8E518_gap_8E551;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
u32 lbl_1_bss_8E554;
u8 lbl_1_bss_8E554__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E559;
u16 fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
u32 lbl_1_bss_8E55C;
u32 lbl_1_bss_8E560[4];
u32 lbl_1_bss_8E570[7];
s32 lbl_1_bss_8E570__fzgx_offset_1C;
u32 lbl_1_bss_8E570__fzgx_offset_20;

#pragma section code_type ".fzgxpool"
static void fn_1_14B62C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_tables;
#endif
    s = lbl_1_bss_8E518__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E51D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E51E;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E520;
    s = fzgx_obj_lbl_1_bss_8E524;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E525_fill_8E526;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E528;
    s = fzgx_obj_lbl_1_bss_8E52C;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E52D_fill_8E52E;
    s = *(u8 *)&lbl_1_bss_8E530;
    s = *(u8 *)&lbl_1_bss_8E534;
    s = *(u8 *)&lbl_1_bss_8E538;
    s = *(u8 *)&lbl_1_bss_8E53C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E540;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E544;
    s = fzgx_obj_lbl_1_bss_8E548;
    s = lbl_1_bss_8E548__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_8E548__fzgx_offset_4;
    s = lbl_1_bss_8E550;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E551;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E551_fill_8E552;
    s = *(u8 *)&lbl_1_bss_8E554;
    s = lbl_1_bss_8E554__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E559;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8E518_gap_8E55A;
    s = *(u8 *)&lbl_1_bss_8E55C;
    s = *(u8 *)&lbl_1_bss_8E560;
    s = *(u8 *)&lbl_1_bss_8E570;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_20;
}
#pragma section code_type ".text"


static inline u8 sel_count(SelState_8E518 *p) {
    return fzgx_obj_lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9;
}

/* centre the visible window (n rows) on the current entry; the raw index and the
   centred index are distinct values so the raw store can sink below the subtract */
static inline void sel_scroll_a(SelState_8E518 *p, f32 *pos, s32 *top) {
    u8 n;
    s32 raw;
    s32 t;
    fn_1_3F2A0();
    raw = ((u8 *)&lbl_1_bss_3C30)[fn_1_8623C() * 0xA0 + 0xDC];
    n = fzgx_obj_lbl_1_bss_8E548;
    lbl_1_bss_8E53C = raw;
    t = raw - ((n >> 1) - 1);
    lbl_1_bss_8E53C = t;
    if (t < 0) {
        *top = 0;
    } else if (t >= lbl_1_bss_3C30.unk_9 - n) {
        *top = lbl_1_bss_3C30.unk_9 - n;
    }
    *pos = *top;
}

static inline void sel_scroll_b(SelState_8E518 *p, f32 *pos, s32 *top) {
    u8 n;
    s32 raw;
    s32 t;
    fn_1_3F2A0();
    raw = ((u8 *)&lbl_1_bss_3C30)[fn_1_8623C() * 0xA0 + 0xDC];
    n = fzgx_obj_lbl_1_bss_8E548;
    (*(s32 *)&lbl_1_bss_8E53C) = raw;
    t = raw - ((n >> 1) - 1);
    lbl_1_bss_8E53C = t;
    if (t < 0) {
        *top = 0;
    } else if (*top >= sel_count(p) - n) {
        *top = sel_count(p) - n;
    }
    *pos = (f32)sel_count(p) - (f32)fzgx_obj_lbl_1_bss_8E548;
}

void fn_1_14B62C(void) {
    SelState_8E518 *p = (SelState_8E518 *)(&fzgx_obj_lbl_1_bss_8E518);

    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    fn_1_14A9D0(sel_count(p), 1, 30, 180, 1, 0);
    if ((lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1) {
        if (!((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
            if ((lbl_801A66A4) - fzgx_obj_lbl_1_bss_8E528 >= 195) {
                fzgx_obj_lbl_1_bss_8E51D = 4;
                lbl_1_bss_8E518__fzgx_offset_4 = 0;
                if (lbl_1_bss_960 == 1) {
                    fzgx_obj_lbl_1_bss_8E548 = 4;
                } else {
                    fzgx_obj_lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_8 < 6 ? lbl_1_bss_3C30.unk_8 : 6;
                }
                if ((*(s32 *)&fzgx_obj_lbl_1_bss_8E544) != 0) {
                    f32 *pos = (f32 *)&lbl_1_bss_8E534;
                    s32 *top = (s32 *)&lbl_1_bss_8E53C;
                    sel_scroll_a(p, pos, top);
                } else {
                    s32 *top;
                    f32 *pos;
                    pos = (f32 *)&lbl_1_bss_8E534;
                    top = (s32 *)&lbl_1_bss_8E53C;
                    sel_scroll_b(p, pos, top);
                }
                fn_1_A2D84(0xA9010400);
            } else {
                fn_1_14CA4C();
            }
        }
    }
}
/* fzgx:end fn_1_14B62C */

/* fzgx:begin fn_1_14B8F8 */
// fn_1_14B8F8: empty in retail (single blr).
void fn_1_14B8F8(void) {
}
/* fzgx:end fn_1_14B8F8 */

/* fzgx:begin fn_1_14B8FC */
void fn_1_14B8FC(void) {
    s32 flag = lbl_1_bss_8E544;
    if (flag != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E544 = 1;
    }
}
/* fzgx:end fn_1_14B8FC */

/* fzgx:begin fn_1_14B93C */
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u8 fzgx_obj_lbl_1_bss_8E518[4];
#if VERSION == VERSION_PAL
void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
u8 lbl_1_bss_8E518__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E51D;
u32 fzgx_obj_lbl_1_bss_8E520;
u8 fzgx_obj_lbl_1_bss_8E524;
u32 fzgx_obj_lbl_1_bss_8E528;
u8 fzgx_obj_lbl_1_bss_8E52C;
u32 fzgx_obj_lbl_1_bss_8E530;
u32 fzgx_obj_lbl_1_bss_8E534;
u32 fzgx_obj_lbl_1_bss_8E538;
u32 fzgx_obj_lbl_1_bss_8E53C;
u32 fzgx_obj_lbl_1_bss_8E540;
u32 fzgx_obj_lbl_1_bss_8E544;
u8 fzgx_obj_lbl_1_bss_8E548[0x8];
#pragma section code_type ".fzgxpool"
static void fn_1_14B93C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_tables;
#endif
    s = lbl_1_bss_8E518__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E51D;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E520;
    s = fzgx_obj_lbl_1_bss_8E524;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E528;
    s = fzgx_obj_lbl_1_bss_8E52C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E530;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E534;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E538;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E53C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E540;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E544;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E548;
}
#pragma section code_type ".text"

void fn_1_14B93C(void) {
    u8 v0;
    s32 *v4;
    f32 *v3;
    u8 v5;
    s32 v6;
    s32 v7;
    s32 *v12;
    s32 v9;
    f32 *v11;
    u8 v8;
    u8 v13;
    s32 v14;
    s32 v15;
    u16 v16;
    u8 v17;
    fn_1_3F2A0();
    if ((s32)lbl_1_bss_25BA0.unk_0 == 0) {
        if (fzgx_obj_lbl_1_bss_8E51D == 4) v0 = lbl_1_bss_3C30.unk_8;
        else v0 = lbl_1_bss_3C30.unk_9;
        fn_1_14A9D0(v0,1,30,180,0,1);
        if (((*(u16 *)&lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1) && !((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
            if (lbl_801A66A4 - fzgx_obj_lbl_1_bss_8E528 >= 195) {
                fzgx_obj_lbl_1_bss_8E51D = 8;
                fn_1_A2D84(0xA9010400);
            } else fn_1_14CA4C();
        } else if ((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1) {
            fzgx_obj_lbl_1_bss_8E51D = 3;
            lbl_1_bss_8E518__fzgx_offset_4 = 0;
            if (lbl_1_bss_960 == 1) fzgx_obj_lbl_1_bss_8E548[0] = 4;
            else {
                v0 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
                fzgx_obj_lbl_1_bss_8E548[0] = v0;
            }
            if ((s32)fzgx_obj_lbl_1_bss_8E540 != 0) {
                v3 = (f32 *)&fzgx_obj_lbl_1_bss_8E530;
                v4 = (s32 *)&fzgx_obj_lbl_1_bss_8E538;
                v6 = fn_1_8623C() * 160;
                v5 = fzgx_obj_lbl_1_bss_8E548[0];
                v7 = (v5 >> 1) - 1;
                v8 = *((u8 *)&lbl_1_bss_3C30 + v6 + lbl_1_bss_3C30.unk_A7 + 226);
                v9 = v8 - v7;
                *(s32 *)&fzgx_obj_lbl_1_bss_8E538 = v8;
                *(s32 *)&fzgx_obj_lbl_1_bss_8E538 = v9;
                if (v9 < 0) *v4 = 0;
                else {
                    s32 limit = lbl_1_bss_3C30.unk_9 - v5;
                    if (v9 >= limit) *v4 = limit;
                }
                *v3 = (f32)*v4;
            } else {
                v11 = (f32 *)&fzgx_obj_lbl_1_bss_8E530;
                v12 = (s32 *)&fzgx_obj_lbl_1_bss_8E538;
                v14 = fn_1_8623C() * 160;
                v13 = fzgx_obj_lbl_1_bss_8E548[0];
                v15 = (v13 >> 1) - 1;
                v0 = *((u8 *)&lbl_1_bss_3C30 + v14 + lbl_1_bss_3C30.unk_A7 + 226);
                *(s32 *)&fzgx_obj_lbl_1_bss_8E538 = v0;
                *(s32 *)&fzgx_obj_lbl_1_bss_8E538 = v0 - v15;
                if ((s32)(v0 - v15) < 0) *v12 = 0;
                else {
                    v16 = fzgx_obj_lbl_1_bss_8E51D;
                    if (*v12 >= ((v16 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v13))
                        *v12 = (u8)(v16 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v13;
                }
                if (fzgx_obj_lbl_1_bss_8E51D == 4) v17 = lbl_1_bss_3C30.unk_8;
                else v17 = lbl_1_bss_3C30.unk_9;
                *v11 = (f32)(u32)v17 - (f32)(u32)fzgx_obj_lbl_1_bss_8E548[0];
            }
            fn_1_A2D84(0xA9010400);
        }
    }
}
/* fzgx:end fn_1_14B93C */

/* fzgx:begin fn_1_14BC3C */
// fn_1_14BC3C: empty in retail (single blr).
void fn_1_14BC3C(void) {
}
/* fzgx:end fn_1_14BC3C */

/* fzgx:begin fn_1_14BC40 noprologue */
#include "types.h"
#include "version.h"

typedef struct {
    u8 pad_0[VERSION_SELECT(0x10, 0x20, 0x10)]; /* PAL: 16 bytes of language tables at 4 */
    u32 unk_10;
    u8 pad_14[4];
    f32 unk_18;
    f32 unk_1c;
    s32 unk_20;
    u8 pad_24[0xc];
    u8 unk_30;
} fn_1_14BC40_Obj;
extern fn_1_14BC40_Obj lbl_1_bss_8E518;
extern u32 lbl_801A66A4;
extern const f32 lbl_1_rodata_99A4;
extern u32 fn_1_14BE30(void);

static inline s32 clamp_value(s32 value, s32 minimum, s32 maximum) {
    if (value < minimum) return minimum;
    if (value > maximum) value = maximum;
    return value;
}

void fn_1_14BC40(void) {
    fn_1_14BC40_Obj *p = &lbl_1_bss_8E518;
    s32 value;
    s32 maximum;
    s32 result = 0;
    u32 lab_v;
    p->unk_20 = 0;
    lab_v = p->unk_30;
    p->unk_20 = -(((lab_v >> 1) & 0x7f) - 1);
    p->unk_20 = clamp_value(p->unk_20, 0, 10 - lab_v);
    p->unk_18 = lbl_1_rodata_99A4;
    p->unk_10 = lbl_801A66A4;
    fn_1_14BE30();
}
/* fzgx:end fn_1_14BC40 */

/* fzgx:begin fn_1_14BCBC */
void fn_1_14BCBC(u8 *sel, s16 port) {
    fn_1_14BFD8(port, sel, 1);
    if ((lbl_1_bss_9F8[port].pressed.buttons >> 4) & 1) {
        lbl_1_bss_8E52C ^= 1;
    }
    fn_1_14A9D0(10, 1, 30, 180, 0, 0);
}
/* fzgx:end fn_1_14BCBC */

/* fzgx:begin fn_1_14BD44 */
void fn_1_14BD44(u8 *sel, s16 port) {
    fn_1_14BFD8(port, sel, 0);
}
/* fzgx:end fn_1_14BD44 */

/* fzgx:begin fn_1_14BD74 */
void fn_1_14BD74(void) {
    fn_1_14BFB8();
}
/* fzgx:end fn_1_14BD74 */

/* fzgx:begin fn_1_14BD94 noprologue */
#include "types.h"
#include "version.h"

typedef struct {
    u32 unk_0;
#if VERSION == VERSION_PAL
    void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
    u8 pad_4[0xC];
    u32 unk_10;
    u8 pad_14[4];
    f32 unk_18;
    u8 pad_1C[4];
    s32 unk_20;
    u8 pad_24[0xC];
    u8 unk_30;
    u8 pad_31[0xF];
    u8 unk_40;
    u8 unk_41;
} fn_1_14BD94_Obj;

extern fn_1_14BD94_Obj lbl_1_bss_8E518;
extern const f32 lbl_1_rodata_99A4;
extern u32 lbl_801A66A4;
extern s32 fn_1_1555B0(s32);
extern void fn_1_1556B4(u8, u8);

static inline s32 clamp(s32 value, u8 unk_30) {
    if (value < 0) {
        return 0;
    }
    if (value > 10 - unk_30) {
        value = 10 - unk_30;
    }
    return value;
}

void fn_1_14BD94(const u8 *arg0) {
    fn_1_14BD94_Obj *p = &lbl_1_bss_8E518;
    u8 unk_30;

    p->unk_20 = 0;
    unk_30 = p->unk_30;
    p->unk_20 = -(((unk_30 >> 1) & 0x7F) - 1);
    p->unk_20 = clamp(p->unk_20, unk_30);
    p->unk_18 = lbl_1_rodata_99A4;
    fn_1_1555B0(*arg0);
    fn_1_1556B4(p->unk_40, p->unk_41);
    p->unk_0 = 0;
    p->unk_10 = lbl_801A66A4;
}
/* fzgx:end fn_1_14BD94 */

/* fzgx:begin fn_1_14BE30 noprologue */
#include "types.h"
#include "version.h"

extern s16 lbl_1_bss_960;
extern struct fn_1_14BE30_lbl_1_bss_8E518 lbl_1_bss_8E518;
extern u32 fn_1_1556B4(u32, u32);
extern u32 fn_1_A2D84(u32);
extern u32 lbl_801A66A4;

struct fn_1_14BE30_lbl_1_bss_8E518 {
    u8 pad_0[VERSION_SELECT(0x10, 0x20, 0x10)]; /* PAL: 16 bytes of language tables at 4 */
    u32 unk_10;
    u8 pad_14[0x14];
    u32 unk_28;
    u8 pad_2C[0x14];
    u8 unk_40;
    u8 unk_41;
};

u32 fn_1_14BE30(void) {
    struct fn_1_14BE30_lbl_1_bss_8E518 *p_lbl_1_bss_8E518;
    u32 v0;
    u32 v1;
    u32 t1;
    p_lbl_1_bss_8E518 = (struct fn_1_14BE30_lbl_1_bss_8E518 *)&lbl_1_bss_8E518;
    p_lbl_1_bss_8E518->unk_40 = 42;
    p_lbl_1_bss_8E518->unk_41 = 0;
    fn_1_1556B4(42, 0);
    p_lbl_1_bss_8E518->unk_10 = lbl_801A66A4;
    v0 = lbl_801A66A4;
    if (lbl_1_bss_960 == 2) {
    v0 = 0xA9070000;
    v0 += 8192;
    t1 = fn_1_A2D84(v0);
    v0 = t1;
    }
    v1 = p_lbl_1_bss_8E518->unk_28;
    if ((s32)v1 != 0) {
    v0 = lbl_801A66A4;
    p_lbl_1_bss_8E518->unk_10 = (v0 - 190);
    }
    if ((s32)v1 == 0) {
    p_lbl_1_bss_8E518->unk_28 = 1;
    }
    return v0;
}
/* fzgx:end fn_1_14BE30 */

/* fzgx:begin fn_1_14BED0 */
void fn_1_14BED0(void) {
    GamePad *obj_9f8;

    fn_1_14BFD8( (s16)(void *)(0), (u8 *)(void *)(0), 1);
    fn_1_14A9D0(10, 1, 30, 180, 1, 0);

    if ((s32)lbl_1_bss_25BA0.unk_0 == 0) {
        obj_9f8 = &lbl_1_bss_9F8[0];
        if (((obj_9f8->pressed.buttons >> 8) & 1) != 0
            && ((lbl_1_bss_D58.unk_8 >> 12) & 1) == 0) {
            if (lbl_801A66A4 - lbl_1_bss_8E528 >= 0xc3) {
                lbl_1_bss_8E51D = 8;
                fn_1_A2D84(0xa9010400);
            } else {
                fn_1_14CA4C();
            }
        } else if (((obj_9f8->pressed.buttons >> 9) & 1) != 0) {
            lbl_1_bss_8E51D = 0;
            fn_1_A2D84(0xa9010400);
        }
    }
}
/* fzgx:end fn_1_14BED0 */

/* fzgx:begin fn_1_14BFB8 */
void fn_1_14BFB8(void) {
    if (lbl_1_bss_8E51D != 0) {
        lbl_1_bss_8E520 = 1;
    }
}
/* fzgx:end fn_1_14BFB8 */

/* fzgx:begin fn_1_14BFD8 noprologue */
#include "game/pad.h"
#include "types.h"
#include "version.h"

typedef struct InputButtons {
    u16 button;
    u16 unk_2;
} InputButtons;

typedef struct InputPortButtons {
    InputButtons unk_0;
    InputButtons unk_4;
    InputButtons unk_8;
    InputButtons unk_C;
    InputButtons unk_10;
} InputPortButtons;

typedef struct {
    u32 unk_0;
#if VERSION == VERSION_PAL
    void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
    u8 pad_4[0xC];
    u32 unk_10;
    u8 pad_14[4];
    f32 unk_18;
    u8 pad_1C[4];
    s32 unk_20;
    u8 pad_24[0xC];
    u8 unk_30;
    u8 pad_31[0xF];
    u8 unk_40;
    u8 unk_41;
    u8 pad_42[2];
    u32 unk_44;
    u32 unk_48;
} fn_1_14BFD8_Obj;

extern InputPortButtons lbl_1_bss_9F8[];
extern fn_1_14BFD8_Obj lbl_1_bss_8E518;
extern const f32 lbl_1_rodata_99A4;
extern u32 lbl_801A66A0;
extern u32 lbl_801A66A4;
extern void fn_1_12EF80(s16, s16 *, s16 *);
extern s16 fn_1_12EF24(s16, s16);
extern s32 fn_1_F89E4(u8);
extern s32 fn_1_1555B0(s32);
extern void fn_1_1556B4(u8, u8);
extern void fn_1_A2D84(u32);

static inline s32 clamp(s32 value, u8 unk_30) {
    if (value < 0) {
        return 0;
    }
    if (value > 10 - unk_30) {
        value = 10 - unk_30;
    }
    return value;
}

static inline void padPressed(s32 port, InputButtons **out) {
    *out = (InputButtons *)((u8 *)&lbl_1_bss_9F8[0].unk_8 + port * 20);
}

#pragma opt_propagation off
void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2) {
    s32 right;
    s32 left;
    fn_1_14BFD8_Obj *p = &lbl_1_bss_8E518;
    s32 confirm;
    s32 blocked;
    s32 dir;
    s16 result;
    s16 row;
    s16 col;
    s32 changed;
    s32 toggled;
    u32 sound;
    InputButtons *trig;
    u8 unk_30;

    blocked = PAD_BIT(lbl_1_bss_9F8[port].unk_0.button, 3) || PAD_BIT(lbl_1_bss_9F8[port].unk_0.unk_2, 3) || PAD_BIT(lbl_1_bss_9F8[port].unk_0.button, 2) || PAD_BIT(lbl_1_bss_9F8[port].unk_0.unk_2, 2);
    padPressed(port, &trig);
    left = (PAD_BIT(lbl_1_bss_9F8[port].unk_10.button, 0) || PAD_BIT(lbl_1_bss_9F8[port].unk_10.unk_2, 0)) && !blocked;
    right = (PAD_BIT(lbl_1_bss_9F8[port].unk_10.button, 1) || PAD_BIT(lbl_1_bss_9F8[port].unk_10.unk_2, 1)) && !blocked;
    confirm = (trig->button >> 10) & 1;

    if (sel != NULL) {
        row = 0;
        col = 0;
        dir = 0;
        result = -1;
        fn_1_12EF80(*sel, &row, &col);
        if (left) {
            dir = -1;
            p->unk_44 = lbl_801A66A0;
        } else if (right) {
            dir = 1;
            p->unk_48 = lbl_801A66A0;
        }
        if (dir != 0) {
            for (col += dir; col >= 0 && col <= 5; col += dir) {
                result = fn_1_12EF24(row, col);
                if (row == 5 && ((col == 5 && !fn_1_F89E4(0)) || (col != 5 && !fn_1_F89E4(col + 1)))) {
                    result = -1;
                }
                if (result != -1) {
                    break;
                }
            }
            if (result != -1 && *sel != result) {
                *sel = result;
                p->unk_20 = 0;
                unk_30 = p->unk_30;
                p->unk_20 = -(((unk_30 >> 1) & 0x7F) - 1);
                p->unk_20 = clamp(p->unk_20, unk_30);
                p->unk_18 = lbl_1_rodata_99A4;
                fn_1_1555B0(*sel);
                fn_1_1556B4(p->unk_40, p->unk_41);
                p->unk_0 = 0;
                p->unk_10 = lbl_801A66A4;
                fn_1_A2D84(0xA9010000);
            }
        }
    }

    if (arg2 != 0) {
        changed = 0;
        toggled = 0;
        if (confirm) {
            switch (p->unk_41) {
            case 0:
                p->unk_41 = 2;
                sound = 0xA9121900;
                break;
            case 2:
                p->unk_41 = 1;
                sound = 0xA9121A00;
                break;
            case 1:
                p->unk_41 = 0;
                sound = 0xA9121800;
                break;
            }
            toggled = 1;
            fn_1_A2D84(sound);
        }
        if (changed || toggled) {
            fn_1_1556B4(p->unk_40, p->unk_41);
            p->unk_20 = 0;
            unk_30 = p->unk_30;
            p->unk_20 = -(((unk_30 >> 1) & 0x7F) - 1);
            p->unk_20 = clamp(p->unk_20, unk_30);
            p->unk_18 = lbl_1_rodata_99A4;
            p->unk_10 = lbl_801A66A4;
        }
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_14BFD8 */

/* fzgx:begin fn_1_14C35C */
typedef struct {
    char *unk_0;
    s32 unk_4;
} fn_1_14C35C_Entry;

typedef struct {
    fn_1_14C35C_Entry unk_0[4];
    s32 unk_20;
} fn_1_14C35C_Table;


/* the retail TU's .bss objects this function uses, at their retail offsets */
u32 fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
u32 fzgx_pool_gap_8E51C;
s32 fzgx_obj_lbl_1_bss_8E520;
u8 fzgx_pool_gap_8E524[0xC];
f32 fzgx_obj_lbl_1_bss_8E530;
u32 fzgx_pool_gap_8E534;
s32 fzgx_obj_lbl_1_bss_8E538;
u8 fzgx_pool_gap_8E53C[0xC];
u8 fzgx_obj_lbl_1_bss_8E548;
u8 fzgx_pool_gap_8E549;
u16 fzgx_pool_gap_8E54A;
u8 fzgx_pool_gap_8E54C[8];
u32 fzgx_obj_lbl_1_bss_8E554;
u8 lbl_1_bss_8E554__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_8E559;
u16 fzgx_pool_gap_8E55A;
u32 fzgx_pool_gap_8E55C;
u32 fzgx_obj_lbl_1_bss_8E560;
s32 lbl_1_bss_8E560__fzgx_offset_4;
char *lbl_1_bss_8E560__fzgx_offset_8;
s32 lbl_1_bss_8E560__fzgx_offset_C;
s32 fzgx_obj_lbl_1_bss_8E570;
s32 lbl_1_bss_8E570__fzgx_offset_4;
char lbl_1_bss_8E570__fzgx_offset_8[0x14];
s32 lbl_1_bss_8E570__fzgx_offset_1C;
s32 lbl_1_bss_8E570__fzgx_offset_20;

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between */
char fzgx_obj_lbl_1_data_42878[4] = "NON";
#if VERSION == VERSION_USA
u8 fzgx_pool_gap_4[0x5FC] = {1};
/* Shift-JIS full-width letters, punctuation and digits, two bytes per character */
u16 fzgx_obj_lbl_1_data_42E78[30] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B, 0x826C,
    0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279,
    0x81E7, 0x81E8,
};
u16 fzgx_obj_lbl_1_data_42EB4[30] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C, 0x828D,
    0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,
    0x81E7, 0x81E8,
};
u16 fzgx_obj_lbl_1_data_42EF0[34] = {
    0x8143, 0x8144, 0x8148, 0x8149, 0x817B, 0x817C, 0x815E, 0x815F, 0x8181, 0x8183, 0x8184, 0x8146,
    0x8147, 0x814C, 0x814D, 0x814F, 0x8151, 0x8162, 0x8169, 0x816A, 0x816D, 0x816E, 0x816F, 0x8170,
    0x8190, 0x8193, 0x8194, 0x8195, 0x8196, 0x8197, 0x81E7, 0x81E8,
};
u16 fzgx_obj_lbl_1_data_42F34[14] = {
    0x824F, 0x8250, 0x8251, 0x8252, 0x8253, 0x8254, 0x8255, 0x8256, 0x8257, 0x8258, 0x81E7, 0x81E8,
};
/* the ASCII characters each full-width table stands for, in the same order */
u8 lbl_1_data_42F34__fzgx_offset_1C[29] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ  ";
u8 lbl_1_data_42F34__fzgx_offset_3C[29] = "abcdefghijklmnopqrstuvwxyz  ";
u8 lbl_1_data_42F34__fzgx_offset_5C[33] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
u8 lbl_1_data_42F34__fzgx_offset_80[13] = "0123456789  ";
/* {string, length} tables; retail's 0x90 pointers go to strings inside the gap (lbl_1_data_42C44, 42CC8, 42D18,
 * 42DC4) and stay 0 here: the unit's copy is dropped and bound to the retail table at link */
fn_1_14C35C_Table lbl_1_data_42F34__fzgx_offset_90 = {
    {{NULL, 0x40}, {NULL, 0x26}, {NULL, 0x55}, {NULL, 0x58}}, 4,
};
fn_1_14C35C_Table lbl_1_data_42F34__fzgx_offset_B4 = {
    {{(char *)fzgx_obj_lbl_1_data_42E78, 0x1C},
     {(char *)fzgx_obj_lbl_1_data_42EB4, 0x1C},
     {(char *)fzgx_obj_lbl_1_data_42EF0, 0x20},
     {(char *)fzgx_obj_lbl_1_data_42F34, 0xC}},
    4,
};
#elif VERSION == VERSION_PAL
u8 fzgx_pool_gap_4[0xACC] = {1};
/* {string, length} tables per language; the strings stay NULL here as above */
fn_1_14C35C_Table name_pages_japanese = {{{NULL, 0x40}, {NULL, 0x26}, {NULL, 0x55}, {NULL, 0x58}}, 4};
fn_1_14C35C_Table name_pages_english = {{{NULL, 0x1C}, {NULL, 0x1C}, {NULL, 0x1F}, {NULL, 0xA}}, 4};
fn_1_14C35C_Table name_pages_german = {{{NULL, 0x1F}, {NULL, 0x20}, {NULL, 0x1F}, {NULL, 0xA}}, 4};
fn_1_14C35C_Table name_pages_french = {{{NULL, 0x2C}, {NULL, 0x2C}, {NULL, 0x1F}, {NULL, 0xA}}, 4};
fn_1_14C35C_Table name_pages_spanish = {{{NULL, 0x23}, {NULL, 0x23}, {NULL, 0x1F}, {NULL, 0xA}}, 4};
fn_1_14C35C_Table name_pages_italian = {{{NULL, 0x22}, {NULL, 0x22}, {NULL, 0x1F}, {NULL, 0xA}}, 4};
#else
u8 fzgx_pool_gap_4[0x5FC] = {1};
/* the {string, length} table; the strings stay NULL here as above */
fn_1_14C35C_Table name_pages_japanese = {{{NULL, 0x40}, {NULL, 0x26}, {NULL, 0x55}, {NULL, 0x58}}, 4};
#endif

#pragma section code_type ".fzgxpool"
static void fzgx_data_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink */
#if VERSION != VERSION_USA
    /* Japan and PAL use the TU's .bss before its .data, the USA the other way round */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_tables;
#endif
    s = *(u8 *)&fzgx_pool_gap_8E51C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E520;
#endif
    s = *(u8 *)&fzgx_obj_lbl_1_data_42878;
    s = *(u8 *)&fzgx_pool_gap_4;
#if VERSION == VERSION_USA
    s = *(u8 *)&fzgx_obj_lbl_1_data_42E78;
    s = *(u8 *)&fzgx_obj_lbl_1_data_42EB4;
    s = *(u8 *)&fzgx_obj_lbl_1_data_42EF0;
    s = *(u8 *)&fzgx_obj_lbl_1_data_42F34;
    s = *(u8 *)&lbl_1_data_42F34__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_data_42F34__fzgx_offset_3C;
    s = *(u8 *)&lbl_1_data_42F34__fzgx_offset_5C;
    s = *(u8 *)&lbl_1_data_42F34__fzgx_offset_80;
    s = *(u8 *)&lbl_1_data_42F34__fzgx_offset_90;
    s = *(u8 *)&lbl_1_data_42F34__fzgx_offset_B4;
#else
    s = *(u8 *)&name_pages_japanese;
#endif
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_pages_english;
    s = *(u8 *)&name_pages_german;
    s = *(u8 *)&name_pages_french;
    s = *(u8 *)&name_pages_spanish;
    s = *(u8 *)&name_pages_italian;
#endif
}
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
static void fn_1_14C35C_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
#if VERSION == VERSION_PAL
    s = *(u8 *)&name_tables;
#endif
    s = *(u8 *)&fzgx_pool_gap_8E51C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E520;
    s = *(u8 *)&fzgx_pool_gap_8E524;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E530;
    s = *(u8 *)&fzgx_pool_gap_8E534;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E538;
    s = *(u8 *)&fzgx_pool_gap_8E53C;
    s = fzgx_obj_lbl_1_bss_8E548;
    s = *(u8 *)&fzgx_pool_gap_8E549;
    s = *(u8 *)&fzgx_pool_gap_8E54A;
    s = *(u8 *)&fzgx_pool_gap_8E54C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E554;
    s = lbl_1_bss_8E554__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_8E559;
    s = *(u8 *)&fzgx_pool_gap_8E55A;
    s = *(u8 *)&fzgx_pool_gap_8E55C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E560;
    s = *(u8 *)&lbl_1_bss_8E560__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_8E560__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_8E560__fzgx_offset_C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E570;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_20;
}
#pragma section code_type ".text"

#if VERSION == VERSION_USA
static inline char *fn_1_14C35C_wide(u8 c) {
    u32 i;

    for (i = 0; i < sizeof(lbl_1_data_42F34__fzgx_offset_1C); i++) {
        if (c == lbl_1_data_42F34__fzgx_offset_1C[i]) {
            return (char *)&fzgx_obj_lbl_1_data_42E78[i];
        }
    }
    for (i = 0; i < sizeof(lbl_1_data_42F34__fzgx_offset_3C); i++) {
        if (c == lbl_1_data_42F34__fzgx_offset_3C[i]) {
            return (char *)&fzgx_obj_lbl_1_data_42EB4[i];
        }
    }
    for (i = 0; i < sizeof(lbl_1_data_42F34__fzgx_offset_5C); i++) {
        if (c == lbl_1_data_42F34__fzgx_offset_5C[i]) {
            return (char *)&fzgx_obj_lbl_1_data_42EF0[i];
        }
    }
    for (i = 0; i < sizeof(lbl_1_data_42F34__fzgx_offset_80); i++) {
        if (c == lbl_1_data_42F34__fzgx_offset_80[i]) {
            return (char *)&fzgx_obj_lbl_1_data_42F34[i];
        }
    }
    return NULL;
}

#define FN_1_14C35C_IS_ONE_BYTE(c) ((c) < 0x80)
#define FN_1_14C35C_WIDE(src) fn_1_14C35C_wide(*(src))
#elif VERSION == VERSION_PAL
extern char *fn_1_14A87C(u8 *c);

/* A one-byte character, not the first byte of a two-byte one. The PAL font has accented letters above 0xA0. */
#define FN_1_14C35C_IS_ONE_BYTE(c) ((c) < 0x80 || (u8)(c) >= 0xA0)
#define FN_1_14C35C_WIDE(src) fn_1_14A87C(src)
#endif

void fn_1_14C35C(void) {
    char *name;
#if VERSION != VERSION_JPN
    u8 *src;
    char *dst;
    char *wide;
#endif
    u32 i;
    s32 value;
#if VERSION != VERSION_JPN
    u8 buf[0x20];
#endif

    lbl_1_bss_8E554__fzgx_offset_4 = 42;
    fzgx_obj_lbl_1_bss_8E559 = 0;
    fn_1_1556B4(42, 0);
    lbl_1_bss_8E560__fzgx_offset_4 = 0;
#if VERSION == VERSION_USA
    if ((*((s32 *)&lbl_801A66B4)) == 5) {
        lbl_1_bss_8E560__fzgx_offset_8 = lbl_1_data_42F34__fzgx_offset_90.unk_0[0].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = lbl_1_data_42F34__fzgx_offset_90.unk_0[0].unk_4;
    } else {
        lbl_1_bss_8E560__fzgx_offset_8 = lbl_1_data_42F34__fzgx_offset_B4.unk_0[0].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = lbl_1_data_42F34__fzgx_offset_B4.unk_0[0].unk_4;
    }
#elif VERSION == VERSION_PAL
    switch (*((s32 *)&lbl_801A66B4)) {
    case 0:
    default:
        lbl_1_bss_8E560__fzgx_offset_8 = name_pages_english.unk_0[0].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = name_pages_english.unk_0[0].unk_4;
        break;
    case 1:
        lbl_1_bss_8E560__fzgx_offset_8 = name_pages_german.unk_0[0].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = name_pages_german.unk_0[0].unk_4;
        break;
    case 2:
        lbl_1_bss_8E560__fzgx_offset_8 = name_pages_french.unk_0[0].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = name_pages_french.unk_0[0].unk_4;
        break;
    case 3:
        lbl_1_bss_8E560__fzgx_offset_8 = name_pages_spanish.unk_0[0].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = name_pages_spanish.unk_0[0].unk_4;
        break;
    case 4:
        lbl_1_bss_8E560__fzgx_offset_8 = name_pages_italian.unk_0[0].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = name_pages_italian.unk_0[0].unk_4;
        break;
    }
#else
    lbl_1_bss_8E560__fzgx_offset_8 = name_pages_japanese.unk_0[0].unk_0;
    lbl_1_bss_8E560__fzgx_offset_C = name_pages_japanese.unk_0[0].unk_4;
#endif
    fzgx_obj_lbl_1_bss_8E570 = 0;
    lbl_1_bss_8E570__fzgx_offset_4 = lbl_1_bss_8E560__fzgx_offset_C - 1;
    /* retail clears 0x13 bytes (stb) at 0x8E578, though symbols.txt types lbl_1_bss_8E570 as 4-byte data */
    for (i = 0; i < 0x13; i++) {
        lbl_1_bss_8E570__fzgx_offset_8[i] = 0;
    }

    name = (char *)&lbl_1_bss_718E0[0x5522];
    strncpy(lbl_1_bss_8E570__fzgx_offset_8, name, ((unsigned long)strlen(name)));
    lbl_1_bss_8E560__fzgx_offset_4 = ((unsigned long)strlen(name)) / 2;
#if VERSION != VERSION_JPN
    if ((*((s32 *)&lbl_801A66B4)) != 5) {
        lbl_1_bss_8E560__fzgx_offset_4 = ((unsigned long)strlen(name));
        strcpy((char *)buf, lbl_1_bss_8E570__fzgx_offset_8);
        src = buf;
        dst = lbl_1_bss_8E570__fzgx_offset_8;
        while (*src != 0) {
            u32 c = *src;

            if (FN_1_14C35C_IS_ONE_BYTE(c)) {
                wide = FN_1_14C35C_WIDE(src);
                if (wide != NULL) {
                    strncpy(dst, wide, 2);
                    dst += 2;
                }
                src++;
            } else {
                strncpy(dst, (char *)src, 2);
                dst += 2;
                src += 2;
            }
        }
        *dst = 0;
    }
#endif
    if (lbl_1_bss_8E560__fzgx_offset_4 == 0) {
        lbl_1_bss_8E570__fzgx_offset_4 = 0;
    }
    if (fzgx_obj_lbl_1_bss_8E520 != 0) {
        if (((s32)fn_1_155F7C()) != 0) {
            fzgx_obj_lbl_1_bss_8E520 = 0;
            lbl_1_bss_8E570__fzgx_offset_1C = 1;
            lbl_1_bss_8E570__fzgx_offset_20 = ((s32)fn_1_155F8C());
            fn_1_155FB4("");
            lbl_1_bss_3C04 = 0x744;
            value = lbl_1_bss_8E570__fzgx_offset_20 - 2 < 0 ? 0
                : lbl_1_bss_8E570__fzgx_offset_20 - 2 > 10 - fzgx_obj_lbl_1_bss_8E548 ? 10 - fzgx_obj_lbl_1_bss_8E548
                : lbl_1_bss_8E570__fzgx_offset_20 - 2;
            fzgx_obj_lbl_1_bss_8E538 = value;
            fzgx_obj_lbl_1_bss_8E530 = value;
        } else {
            fzgx_obj_lbl_1_bss_8E520 = 0;
            lbl_1_bss_8E570__fzgx_offset_1C = 0;
            lbl_1_bss_3C04 = 0x294;
        }
    }
}
/* fzgx:end fn_1_14C35C */

/* fzgx:begin fn_1_14C6F8 noprologue */
#include "rel/main_rel/game.h"
#include "version.h"

extern s32 fn_1_155F8C(void);
extern void fn_1_14CAC8(void);
extern u32 lbl_1_bss_3C04;

/* Offsets recovered from the retail accesses in fn_1_14C6F8. */
typedef struct {
	u32 unk_0;
#if VERSION == VERSION_PAL
	void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
	u8 unk_4;
	u8 unk_5;
	u8 pad_6[0x12];
	f32 unk_18;
	u32 unk_1C;
	s32 unk_20;
	u32 unk_24;
	s32 unk_28;
	u32 unk_2C;
	u8 unk_30;
	u8 pad_31[0x43];
	s32 unk_74;
} Obj_1_bss_8E518;

extern Obj_1_bss_8E518 lbl_1_bss_8E518;

void fn_1_14C6F8(void)
{
	Obj_1_bss_8E518 *state = (Obj_1_bss_8E518 *)&lbl_1_bss_8E518;
	s32 value;
	f32 scale;

	if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
		return;
	}
	if (state->unk_74 != 0) {
		fn_1_14CAC8();
		return;
	}
	state->unk_5 = 5;
	value = fn_1_155F8C() - 2;
	if (value < 0) {
		value = 0;
	} else {
		if ((s32)fn_1_155F8C() - 2 > 10 - state->unk_30) {
			value = 10 - state->unk_30;
		} else {
			value = fn_1_155F8C() - 2;
		}
	}
	state->unk_20 = value;
	if (state->unk_28 != 0) {
		scale = value;
	} else {
		scale = 10 - state->unk_30;
	}
	state->unk_18 = scale;
	lbl_1_bss_3C04 = 0x294;
}
/* fzgx:end fn_1_14C6F8 */

/* fzgx:begin fn_1_14C7F4 */
extern s32 fn_1_3F864(void);
extern int fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_320A4(void);

// fn_1_14C7F4: empty in retail (single blr).
void fn_1_14C7F4(void) {
}
/* fzgx:end fn_1_14C7F4 */

/* fzgx:begin fn_1_14C7F8 */
void fn_1_14C7F8(void) {
    s32 state;

    if (fn_1_3F864() != 0) {
        fn_1_A2D84(0xa9070000);
    }

    state = lbl_1_bss_8E540;
    if (state != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (state == 0) {
        lbl_1_bss_8E540 = 1;
    }
}
/* fzgx:end fn_1_14C7F8 */

/* fzgx:begin fn_1_14C864 */
void fn_1_14C864(void) {
    GamePad *flags;
    u8 mode;

    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }

    if (lbl_1_bss_8E51D == 4) {
        mode = lbl_1_bss_3C30.unk_8;
    } else {
        mode = lbl_1_bss_3C30.unk_9;
    }

    fn_1_14A9D0(mode, 1, 30, 180, 1, 0);

    flags = &lbl_1_bss_9F8[0];
    if (((flags->pressed.buttons >> 8) & 1) != 0) {
        if (((lbl_1_bss_D58.unk_8 >> 12) & 1) == 0) {
            if (lbl_801A66A4 - lbl_1_bss_8E528 >= 0xC3) {
                lbl_1_bss_8E51D = 8;
                fn_1_A2D84(0xA9010400);
            } else {
                fn_1_14CA4C();
            }
            return;
        }
    }

    if (((flags->pressed.buttons >> 9) & 1) == 0) {
        return;
    }

    lbl_1_bss_8E51D = 0;
    fn_1_A2D84(0xA9010400);
}
/* fzgx:end fn_1_14C864 */

/* fzgx:begin fn_1_14C964 */
// fn_1_14C964: empty in retail (single blr).
void fn_1_14C964(void) {
}
/* fzgx:end fn_1_14C964 */

/* fzgx:begin fn_1_14C968 */
void fn_1_14C968(void) {
    if (lbl_1_bss_3C30.unk_5 == 2) {
        fn_1_3FF90();
    }
    fn_1_C2454();
}
/* fzgx:end fn_1_14C968 */

/* fzgx:begin fn_1_14C9A0 */
void fn_1_14C9A0(void) {
    int state = lbl_1_bss_5138.unk_E2;

    if (state != 0) {
        s32 bit = (lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1;
        if (lbl_1_bss_5138.unk_E2 != 0 && bit != 0) {
            if (lbl_1_bss_5138.unk_E0 >= 0xf &&
                lbl_1_bss_5138.unk_E0 <= 0x78) {
                lbl_1_bss_5138.unk_E0 = 0x78;
            }
        }
    }

    if (state == 0 &&
        fn_1_C24A4() == 0 &&
        fn_1_B7C00() == 0) {
        fn_1_320A4();
        lbl_1_bss_8E51D = 0xa;
    }
}
/* fzgx:end fn_1_14C9A0 */

/* fzgx:begin fn_1_14CA3C */
// fn_1_14CA3C: empty in retail (single blr).
void fn_1_14CA3C(void) {
}
/* fzgx:end fn_1_14CA3C */

/* fzgx:begin fn_1_14CA40 */
// fn_1_14CA40: empty in retail (single blr).
void fn_1_14CA40(void) {
}
/* fzgx:end fn_1_14CA40 */

/* fzgx:begin fn_1_14CA44 */
// fn_1_14CA44: empty in retail (single blr).
void fn_1_14CA44(void) {
}
/* fzgx:end fn_1_14CA44 */

/* fzgx:begin fn_1_14CA48 */
// fn_1_14CA48: empty in retail (single blr).
void fn_1_14CA48(void) {
}
/* fzgx:end fn_1_14CA48 */

/* fzgx:begin fn_1_14CA4C */
/* the start of the TU's .bss */
typedef struct {
    u32 unk_0;
#if VERSION == VERSION_PAL
    void *name_tables[4]; /* full-width and ASCII letters of the language, upper and lower case */
#endif
    u8 unk_4;
} fn_1_14CA4C_State;
extern fn_1_14CA4C_State lbl_1_bss_8E518__fzgx_offset_0;

// Arms the display update and refreshes it when the selected value exceeds the current one.
void fn_1_14CA4C(void) {
    u8 *display_state = (u8 *)&lbl_1_bss_8E518__fzgx_offset_0;
    u8 selected_limit;

    if (lbl_1_bss_8E518__fzgx_offset_0.unk_4 != 0) {
        return;
    }

    lbl_1_bss_8E518__fzgx_offset_0.unk_4 = 1;
    selected_limit = display_state[VERSION_SELECT(5, 0x15, 5)] == 4
        ? lbl_1_bss_3C30.unk_8
        : lbl_1_bss_3C30.unk_9;

    if (selected_limit > display_state[VERSION_SELECT(0x30, 0x40, 0x30)]) {
        fn_1_A2D84(0xA9010400);
    }
}
/* fzgx:end fn_1_14CA4C */

/* fzgx:begin fn_1_14CAC8 */
/* one page of the name entry's character grid: two-byte characters and their count */
typedef struct {
    char *unk_0;
    s32 unk_4;
} fn_1_14CAC8_Page;

extern void fn_1_A2DC4(u32 arg0);
extern int strncmp(const char *a, const char *b, size_t n);
extern void OSReport(const char *format, ...);
extern u8 *lbl_1_bss_25CD0[];

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between */
char fzgx_obj_lbl_1_data_42878[4] = "NON";
#if VERSION == VERSION_USA
u8 fzgx_pool_gap_4287C[0x6B8] = {1};
u8 fzgx_obj_lbl_1_data_42F34[0x90] = {1};
fn_1_14CAC8_Page lbl_1_data_42F34__fzgx_offset_90[4] = {{0, 1}};
s32 lbl_1_data_42F34__fzgx_offset_B0 = 4;
fn_1_14CAC8_Page lbl_1_data_42F34__fzgx_offset_B4[4] = {{0, 1}};
u32 fzgx_pool_gap_43008[2] = {4};
#elif VERSION == VERSION_PAL
typedef struct {
    fn_1_14CAC8_Page pages[4];
    s32 count;
} fn_1_14CAC8_Pages;
u8 fzgx_pool_gap_4287C[0xACC] = {1};
fn_1_14CAC8_Page name_pages_japanese[4] = {{0, 1}};
s32 name_page_count = 4;
fn_1_14CAC8_Pages name_pages_english = {{{0, 1}}};
fn_1_14CAC8_Pages name_pages_german = {{{0, 1}}};
fn_1_14CAC8_Pages name_pages_french = {{{0, 1}}};
fn_1_14CAC8_Pages name_pages_spanish = {{{0, 1}}};
fn_1_14CAC8_Pages name_pages_italian = {{{0, 1}}};
char fzgx_pool_gap_empty[4] = "";
#else
u8 fzgx_pool_gap_4287C[0x5FC] = {1};
fn_1_14CAC8_Page lbl_1_data_42F34__fzgx_offset_90[4] = {{0, 1}};
u32 lbl_1_data_42F34__fzgx_offset_B0[2] = {4};
#endif

/* the retail TU's .bss objects this function uses (lbl_1_bss_8E518 is the section base) */
u32 fzgx_obj_lbl_1_bss_8E518;
u8 fzgx_pool_gap_8E51C[VERSION_SELECT(0x44, 0x54, 0x44)]; /* PAL: 16 more bytes of language tables */
u32 fzgx_obj_lbl_1_bss_8E560;
s32 lbl_1_bss_8E560__fzgx_offset_4;
char *lbl_1_bss_8E560__fzgx_offset_8;
s32 lbl_1_bss_8E560__fzgx_offset_C;
s32 fzgx_obj_lbl_1_bss_8E570;
s32 lbl_1_bss_8E570__fzgx_offset_4;
char lbl_1_bss_8E570__fzgx_offset_8[0x14];
s32 lbl_1_bss_8E570__fzgx_offset_1C;
s32 lbl_1_bss_8E570__fzgx_offset_20;
u8 fzgx_obj_lbl_1_bss_8E594;

#pragma section code_type ".fzgxpool"
/* retail .rodata from lbl_1_rodata_9828: the kana grids, the default names (0x160, 0x16C) and the constants
 * before this function's own initialiser */
static const u32 fzgx_pool_rodata_0[88] = {0x82A082A2, 0x82A482A6, 0x82A882A9, 0x82AB82AD, 0x82AF82B1, 0x82B382B5, 0x82B782B9, 0x82BB82BD, 0x82BF82C2, 0x82C482C6, 0x82C882C9, 0x82CA82CB, 0x82CC82CD, 0x82D082D3, 0x82D682D9, 0x82DC82DD, 0x82DE82DF, 0x82E082E2, 0x82E482E6, 0x82E782E8, 0x82E982EA, 0x82EB82ED, 0x82EE82EF, 0x82F082F1, 0x82A482AA, 0x82AC82AE, 0x82B082B2, 0x82B482B6, 0x82B882BA, 0x82BC82BE, 0x82C082C3, 0x82C582C7, 0x82CE82D1, 0x82D482D7, 0x82DA82CF, 0x82D282D5, 0x82D882DB, 0x829F82A1, 0x82A382A5, 0x82A782C1, 0x82E182E3, 0x82E582EC, 0x00000000, 0x83418343, 0x83458347, 0x8349834A, 0x834C834E, 0x83508352, 0x83548356, 0x8358835A, 0x835C835E, 0x83608363, 0x83658367, 0x8369836A, 0x836B836C, 0x836D836E, 0x83718374, 0x8377837A, 0x837D837E, 0x83808381, 0x83828384, 0x83868388, 0x8389838A, 0x838B838C, 0x838D838F, 0x83908391, 0x83928393, 0x8394834B, 0x834D834F, 0x83518353, 0x83558357, 0x8359835B, 0x835D835F, 0x83618364, 0x83668368, 0x836F8372, 0x83758378, 0x837B8370, 0x83738376, 0x8379837C, 0x83408342, 0x83448346, 0x83488362, 0x83838385, 0x8387838E, 0x00000000, 0x81968196, 0x81960000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep_0(void) { const u32 *volatile cp; cp = fzgx_pool_rodata_0; }  /* fzgx-allow: S2 pool primer sink */
static const char fzgx_pool_rodata_160[12] = {0x83, 0x47, 0x83, 0x74, 0x83, 0x5B, 0x83, 0x8D, 0x00};  /* fzgx-allow: A1 retail Shift-JIS bytes */
#if VERSION != VERSION_JPN
static const char fzgx_pool_rodata_16C[16] = {0x82, 0x65, 0x81, 0x7C, 0x82, 0x79, 0x82, 0x64, 0x82, 0x71, 0x82, 0x6E, 0x00};  /* fzgx-allow: A1 retail Shift-JIS bytes */
#endif
static const u32 fzgx_pool_rodata_17C[12] = {0x00000000, 0x43300000, 0x00000000, 0x43300000, 0x80000000, 0x3E4CCCCD, 0x3DCCCCCD, 0x3D75C28F, 0x3C75C28F, 0xBDCCCCCD, 0x3D4CCCCD, 0xBD4CCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep_17C(void) { const u32 *volatile cp; cp = fzgx_pool_rodata_17C; }  /* fzgx-allow: S2 pool primer sink */

__declspec(section ".fzgxpool") static void fzgx_pool_data_prime(void) {
    void *volatile p;  /* fzgx-allow: S2 pool primer sink */
#if VERSION != VERSION_USA
    /* Japan and PAL use the TU's .bss before its .data, the USA the other way round */
    p = &fzgx_obj_lbl_1_bss_8E518;
    p = fzgx_pool_gap_8E51C;
    p = &fzgx_obj_lbl_1_bss_8E560;
#endif
    p = fzgx_obj_lbl_1_data_42878;
    p = fzgx_pool_gap_4287C;
#if VERSION == VERSION_USA
    p = fzgx_obj_lbl_1_data_42F34;
    p = lbl_1_data_42F34__fzgx_offset_90;
    p = &lbl_1_data_42F34__fzgx_offset_B0;
    p = lbl_1_data_42F34__fzgx_offset_B4;
    p = fzgx_pool_gap_43008;
#elif VERSION == VERSION_PAL
    p = name_pages_japanese;
    p = &name_page_count;
    p = &name_pages_english;
    p = &name_pages_german;
    p = &name_pages_french;
    p = &name_pages_spanish;
    p = &name_pages_italian;
    p = fzgx_pool_gap_empty;
#else
    p = lbl_1_data_42F34__fzgx_offset_90;
    p = lbl_1_data_42F34__fzgx_offset_B0;
#endif
}
__declspec(section ".fzgxpool") static void fn_1_14CAC8_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E518;
    s = *(u8 *)fzgx_pool_gap_8E51C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E560;
    s = *(u8 *)&lbl_1_bss_8E560__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_8E560__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_8E560__fzgx_offset_C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8E570;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_4;
    s = *lbl_1_bss_8E570__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_bss_8E570__fzgx_offset_20;
    s = fzgx_obj_lbl_1_bss_8E594;
}
#pragma section code_type ".text"


void fn_1_14CAC8(void) {
    char blank[2] = {0};
    s32 i;
    u16 bits12;  /* lbl_1_bss_9F8[0].repeat.analog, declared first: retail colours it r3 */
    u16 bits10;  /* lbl_1_bss_9F8[0].repeat.buttons */
    u32 buttons;

    if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 12)) {  /* fzgx-allow: S2 retail reloads the buttons after this test */
        lbl_1_bss_8E570__fzgx_offset_4 = lbl_1_bss_8E560__fzgx_offset_C - 1;
    }
    buttons = lbl_1_bss_9F8[0].pressed.buttons;
    if ((buttons >> 8) & 1) {
        fn_1_A2DC4(0xA9011100);
        if (lbl_1_bss_8E570__fzgx_offset_4 == lbl_1_bss_8E560__fzgx_offset_C - 1) {
            lbl_1_bss_8E570__fzgx_offset_1C = 0;
            strncpy(&lbl_1_bss_8E570__fzgx_offset_8[lbl_1_bss_8E560__fzgx_offset_4 * 2], blank, 2);
            lbl_1_bss_8E570__fzgx_offset_8[lbl_1_bss_8E560__fzgx_offset_4 * 2] = 0;
            if ((u8)lbl_1_bss_8E570__fzgx_offset_8[0] == 0) {
#if VERSION == VERSION_JPN
                sprintf(lbl_1_bss_8E570__fzgx_offset_8, "%s", fzgx_pool_rodata_160);
#else
                if ((s32)lbl_801A66B4 == 5) {
                    sprintf(lbl_1_bss_8E570__fzgx_offset_8, "%s", fzgx_pool_rodata_160);
                } else {
                    sprintf(lbl_1_bss_8E570__fzgx_offset_8, "%s", fzgx_pool_rodata_16C);
                }
#endif
            }
            fn_1_14CEB8((u8 *)lbl_1_bss_8E570__fzgx_offset_8);
            OSReport("name_entry_name DEC: %s\n", lbl_1_bss_8E570__fzgx_offset_8);
            strncpy((char *)(lbl_1_bss_25CD0[0] + lbl_1_bss_8E570__fzgx_offset_20 * 32 + 8), lbl_1_bss_8E570__fzgx_offset_8, 16);
            fn_1_155FB4(lbl_1_bss_8E570__fzgx_offset_8);
            return;
        }
        lbl_1_bss_8E560__fzgx_offset_4++;
        if (lbl_1_bss_8E560__fzgx_offset_4 > 8) {
            lbl_1_bss_8E560__fzgx_offset_4 = 8;
        }
        strncpy(&lbl_1_bss_8E570__fzgx_offset_8[lbl_1_bss_8E560__fzgx_offset_4 * 2], lbl_1_bss_8E560__fzgx_offset_8, 2);
    } else if ((buttons >> 9) & 1) {
        fn_1_A2DC4(0xA9011000);
        if (lbl_1_bss_8E560__fzgx_offset_4 > 0) {
            strncpy(&lbl_1_bss_8E570__fzgx_offset_8[lbl_1_bss_8E560__fzgx_offset_4 * 2], blank, 2);
            lbl_1_bss_8E570__fzgx_offset_4 = 0;
            lbl_1_bss_8E560__fzgx_offset_4--;
            for (i = 0; i < lbl_1_bss_8E560__fzgx_offset_C; i++) {
                if (strncmp(&lbl_1_bss_8E570__fzgx_offset_8[lbl_1_bss_8E560__fzgx_offset_4 * 2], &lbl_1_bss_8E560__fzgx_offset_8[i * 2], 2) == 0) {
                    lbl_1_bss_8E570__fzgx_offset_4 = i;
                }
            }
        }
    } else if (((bits10 = lbl_1_bss_9F8[0].repeat.buttons) & 1) || ((bits12 = lbl_1_bss_9F8[0].repeat.analog) & 1) || ((bits10 >> 1) & 1) ||
               ((bits12 >> 1) & 1)) {
        fn_1_A2DC4(0xA9011300);
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 0)) {
            lbl_1_bss_8E570__fzgx_offset_4--;
        } else if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 1)) {
            lbl_1_bss_8E570__fzgx_offset_4++;
        }
        lbl_1_bss_8E570__fzgx_offset_4 = (lbl_1_bss_8E570__fzgx_offset_4 + lbl_1_bss_8E560__fzgx_offset_C) % lbl_1_bss_8E560__fzgx_offset_C;
    } else if ((buttons >> 10) & 1) {
        fn_1_A2DC4(0xA9011300);
        lbl_1_bss_8E570__fzgx_offset_4 = 0;
        fzgx_obj_lbl_1_bss_8E570++;
#if VERSION == VERSION_USA
        fzgx_obj_lbl_1_bss_8E570 = (fzgx_obj_lbl_1_bss_8E570 + lbl_1_data_42F34__fzgx_offset_B0) % lbl_1_data_42F34__fzgx_offset_B0;
        if ((s32)lbl_801A66B4 == 5) {
            lbl_1_bss_8E560__fzgx_offset_8 = lbl_1_data_42F34__fzgx_offset_90[fzgx_obj_lbl_1_bss_8E570].unk_0;
            lbl_1_bss_8E560__fzgx_offset_C = lbl_1_data_42F34__fzgx_offset_90[fzgx_obj_lbl_1_bss_8E570].unk_4;
        } else {
            lbl_1_bss_8E560__fzgx_offset_8 = lbl_1_data_42F34__fzgx_offset_B4[fzgx_obj_lbl_1_bss_8E570].unk_0;
            lbl_1_bss_8E560__fzgx_offset_C = lbl_1_data_42F34__fzgx_offset_B4[fzgx_obj_lbl_1_bss_8E570].unk_4;
        }
#elif VERSION == VERSION_PAL
        fzgx_obj_lbl_1_bss_8E570 = (fzgx_obj_lbl_1_bss_8E570 + name_page_count) % name_page_count;
        switch ((s32)lbl_801A66B4) {
        case 0:
        default:
            lbl_1_bss_8E560__fzgx_offset_8 = name_pages_english.pages[fzgx_obj_lbl_1_bss_8E570].unk_0;
            lbl_1_bss_8E560__fzgx_offset_C = name_pages_english.pages[fzgx_obj_lbl_1_bss_8E570].unk_4;
            break;
        case 1:
            lbl_1_bss_8E560__fzgx_offset_8 = name_pages_german.pages[fzgx_obj_lbl_1_bss_8E570].unk_0;
            lbl_1_bss_8E560__fzgx_offset_C = name_pages_german.pages[fzgx_obj_lbl_1_bss_8E570].unk_4;
            break;
        case 2:
            lbl_1_bss_8E560__fzgx_offset_8 = name_pages_french.pages[fzgx_obj_lbl_1_bss_8E570].unk_0;
            lbl_1_bss_8E560__fzgx_offset_C = name_pages_french.pages[fzgx_obj_lbl_1_bss_8E570].unk_4;
            break;
        case 3:
            lbl_1_bss_8E560__fzgx_offset_8 = name_pages_spanish.pages[fzgx_obj_lbl_1_bss_8E570].unk_0;
            lbl_1_bss_8E560__fzgx_offset_C = name_pages_spanish.pages[fzgx_obj_lbl_1_bss_8E570].unk_4;
            break;
        case 4:
            lbl_1_bss_8E560__fzgx_offset_8 = name_pages_italian.pages[fzgx_obj_lbl_1_bss_8E570].unk_0;
            lbl_1_bss_8E560__fzgx_offset_C = name_pages_italian.pages[fzgx_obj_lbl_1_bss_8E570].unk_4;
            break;
        }
#else
        fzgx_obj_lbl_1_bss_8E570 = (fzgx_obj_lbl_1_bss_8E570 + (s32)lbl_1_data_42F34__fzgx_offset_B0[0]) % (s32)lbl_1_data_42F34__fzgx_offset_B0[0];
        lbl_1_bss_8E560__fzgx_offset_8 = lbl_1_data_42F34__fzgx_offset_90[fzgx_obj_lbl_1_bss_8E570].unk_0;
        lbl_1_bss_8E560__fzgx_offset_C = lbl_1_data_42F34__fzgx_offset_90[fzgx_obj_lbl_1_bss_8E570].unk_4;
#endif
    }
    if (lbl_1_bss_8E560__fzgx_offset_4 == 8) {
        fzgx_obj_lbl_1_bss_8E594 = 1;
        lbl_1_bss_8E570__fzgx_offset_4 = lbl_1_bss_8E560__fzgx_offset_C - 1;
    } else {
        fzgx_obj_lbl_1_bss_8E594 = 0;
    }
    strncpy(&lbl_1_bss_8E570__fzgx_offset_8[lbl_1_bss_8E560__fzgx_offset_4 * 2], &lbl_1_bss_8E560__fzgx_offset_8[lbl_1_bss_8E570__fzgx_offset_4 * 2], 2);
    strncpy((char *)(lbl_1_bss_25CD0[0] + lbl_1_bss_8E570__fzgx_offset_20 * 32 + 8), lbl_1_bss_8E570__fzgx_offset_8, 16);
    fn_1_155FB4(lbl_1_bss_8E570__fzgx_offset_8);
}
/* fzgx:end fn_1_14CAC8 */

/* fzgx:begin fn_1_14CEB8 */

/* the retail TU's .data from lbl_1_data_42878, the section base this function addresses: the symbol page of
 * the name entry grid (42CC8), the ASCII NG words (43410) and the Shift-JIS NG words (43C30); the
 * fzgx_pool_gap_ objects span the retail objects in between */
char fzgx_obj_lbl_1_data_42878[4] = "NON";
u8 fzgx_pool_gap_4287C[0x44C] = {1};
u8 fzgx_obj_lbl_1_data_42CC8[0x50] = {1};
u8 fzgx_pool_gap_42D18[VERSION_SELECT(0x6F8, 0xB0C, 0x588)] = {1}; /* the letter pages: five languages in PAL, kana only in Japan */
u8 *lbl_1_data_4340C__fzgx_offset_4[130] = {0};
u8 fzgx_pool_gap_43618[0x618] = {1};
u8 *lbl_1_data_43C28__fzgx_offset_8[145] = {0};


/* clears *flag unless the Shift-JIS character at s is the full-width form of the ASCII character c */
static inline void filter_ascii(u8 *flag, const char *s, u8 c) {
    u8 upper;
    u8 lower;

    if (c < 0x40) {
        upper = lower = c + 0x1F;  /* digits */
    } else {
        upper = c - 1;  /* lower-case letter: full-width upper case */
        lower = c + 0x20;
    }
    if (!((u8)s[0] == 0x82 && upper == (u8)s[1]) && !((u8)s[0] == 0x82 && lower == (u8)s[1])) {
        *flag = 0;
    }
}

/* Name entry NG-word filter: name holds up to eight Shift-JIS characters. Returns 1 (and replaces every
 * character with a full-width asterisk) when the name spells an NG word, else 0. */
s32 fn_1_14CEB8(u8 *name) {
    u8 buf[3];
    s32 found = 0;
    s32 symbols_only = 1;
    u32 i;
    u32 j;
    u32 k;
    u8 *p;
    u8 *kana;
    s32 known;

    /* skip leading full-width spaces; an all-space name is cleared */
    for (i = 0; i < 8; i++) {
        if (name[i * 2] != 0x81 || name[i * 2 + 1] != 0x40) {
            break;
        }
    }
    if (i == 8) {
        name[0] = 0;
        return 0;
    }
    /* a lone full-width X */
    if (name[i * 2] == 0x82 && (name[i * 2 + 1] == 0x77 || name[i * 2 + 1] == 0x98)) {
        found = 1;
        i++;
        while (name[i * 2] != 0) {
            if (name[i * 2] == 0x81 && name[i * 2 + 1] == 0x40) {
                i++;
            } else {
                found = 0;
                break;
            }
        }
        if (found) {
            goto mark; /* NG word found: overwrite the whole name */
        }
    }

    fn_80008BEC(lbl_1_bss_8E598, 1, 0x91);
    fn_80008BEC(lbl_1_bss_8E62C, 1, 0x82);
    buf[2] = 0;
    j = 0;
    for (i = 0; i < 8; i++) {
        p = &name[i * 2];
        if (p[0] == 0) {
            break;
        }
        if (p[0] == 0x81 && p[1] == 0x40) {
            continue;
        }
        known = 0;
        for (k = 0; k < 36; k++) {
            if (p[0] == fzgx_obj_lbl_1_data_42CC8[k * 2] && p[1] == fzgx_obj_lbl_1_data_42CC8[k * 2 + 1]) {
                known = 1;
                break;
            }
        }
        if (known) {
            continue;
        }
        symbols_only = 0;
        /* j-th character of every Shift-JIS NG word still in the running; hiragana also match katakana */
        for (k = 0; k < 145; k++) {
            if (lbl_1_bss_8E598[k] == 0) {
                continue;
            }
            buf[0] = lbl_1_data_43C28__fzgx_offset_8[k][j * 2];
            buf[1] = lbl_1_data_43C28__fzgx_offset_8[k][j * 2 + 1];
            kana = strstr(lbl_1_rodata_9828, buf);
            if (kana == NULL) {
                if (!(p[0] == lbl_1_data_43C28__fzgx_offset_8[k][j * 2] && p[1] == lbl_1_data_43C28__fzgx_offset_8[k][j * 2 + 1])) {
                    lbl_1_bss_8E598[k] = 0;
                }
            } else {
                kana = kana + (lbl_1_rodata_98D4 - lbl_1_rodata_9828);
                if (!(p[0] == lbl_1_data_43C28__fzgx_offset_8[k][j * 2] && p[1] == lbl_1_data_43C28__fzgx_offset_8[k][j * 2 + 1]) &&
                    !(kana[0] == p[0] && kana[1] == p[1])) {
                    lbl_1_bss_8E598[k] = 0;
                }
            }
            if (lbl_1_data_43C28__fzgx_offset_8[k][j * 2 + 2] == 0 && lbl_1_bss_8E598[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
        /* j-th character of every ASCII NG word still in the running */
        for (k = 0; k < 130; k++) {
            if (lbl_1_bss_8E62C[k] == 0) {
                continue;
            }
            filter_ascii(&lbl_1_bss_8E62C[k], (char *)p, lbl_1_data_4340C__fzgx_offset_4[k][j]);
            if (lbl_1_data_4340C__fzgx_offset_4[k][j + 1] == 0 && lbl_1_bss_8E62C[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
        j++;
    }
    if (symbols_only) {
        return 0;
    }
    /* a full-length name that is a prefix of an NG word */
    if (j == 8) {
        for (k = 0; k < 145; k++) {
            if (lbl_1_bss_8E598[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
        for (k = 0; k < 130; k++) {
            if (lbl_1_bss_8E62C[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
    }

mark:
    if (found) {
        for (i = 0; i < 8; i++) {
            if (name[i * 2] == 0) {
                break;
            }
            name[i * 2] = 0x81;
            name[i * 2 + 1] = 0x96;
        }
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_14CEB8 */
