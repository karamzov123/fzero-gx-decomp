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

extern u32 lbl_801A66A4;
extern void fn_1_14A1AC(u8 arg);
extern void fn_1_A2D84(u32 arg0);
extern int fn_1_8623C(void);
extern u32 lbl_801A66B4;
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern void fn_1_14A9D0(u8 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5);
extern void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2);
extern void fn_1_14CA4C(void);
extern size_t strlen(const char *str);
extern void fn_1_14BFB8(void);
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
extern u8 lbl_1_bss_718E0[];
extern u32 fn_1_155F7C(void);

#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_9828[172] __attribute__((aligned(8))) = {
    0x82U, 0xA0U, 0x82U, 0xA2U, 0x82U, 0xA4U, 0x82U, 0xA6U, 0x82U, 0xA8U, 0x82U, 0xA9U, 0x82U, 0xABU, 0x82U, 0xADU,
    0x82U, 0xAFU, 0x82U, 0xB1U, 0x82U, 0xB3U, 0x82U, 0xB5U, 0x82U, 0xB7U, 0x82U, 0xB9U, 0x82U, 0xBBU, 0x82U, 0xBDU,
    0x82U, 0xBFU, 0x82U, 0xC2U, 0x82U, 0xC4U, 0x82U, 0xC6U, 0x82U, 0xC8U, 0x82U, 0xC9U, 0x82U, 0xCAU, 0x82U, 0xCBU,
    0x82U, 0xCCU, 0x82U, 0xCDU, 0x82U, 0xD0U, 0x82U, 0xD3U, 0x82U, 0xD6U, 0x82U, 0xD9U, 0x82U, 0xDCU, 0x82U, 0xDDU,
    0x82U, 0xDEU, 0x82U, 0xDFU, 0x82U, 0xE0U, 0x82U, 0xE2U, 0x82U, 0xE4U, 0x82U, 0xE6U, 0x82U, 0xE7U, 0x82U, 0xE8U,
    0x82U, 0xE9U, 0x82U, 0xEAU, 0x82U, 0xEBU, 0x82U, 0xEDU, 0x82U, 0xEEU, 0x82U, 0xEFU, 0x82U, 0xF0U, 0x82U, 0xF1U,
    0x82U, 0xA4U, 0x82U, 0xAAU, 0x82U, 0xACU, 0x82U, 0xAEU, 0x82U, 0xB0U, 0x82U, 0xB2U, 0x82U, 0xB4U, 0x82U, 0xB6U,
    0x82U, 0xB8U, 0x82U, 0xBAU, 0x82U, 0xBCU, 0x82U, 0xBEU, 0x82U, 0xC0U, 0x82U, 0xC3U, 0x82U, 0xC5U, 0x82U, 0xC7U,
    0x82U, 0xCEU, 0x82U, 0xD1U, 0x82U, 0xD4U, 0x82U, 0xD7U, 0x82U, 0xDAU, 0x82U, 0xCFU, 0x82U, 0xD2U, 0x82U, 0xD5U,
    0x82U, 0xD8U, 0x82U, 0xDBU, 0x82U, 0x9FU, 0x82U, 0xA1U, 0x82U, 0xA3U, 0x82U, 0xA5U, 0x82U, 0xA7U, 0x82U, 0xC1U,
    0x82U, 0xE1U, 0x82U, 0xE3U, 0x82U, 0xE5U, 0x82U, 0xECU, 0x00U, 0x00U, 0x00U, 0x00U};
__declspec(section ".rodata") const u8 lbl_1_rodata_98D4[180] __attribute__((aligned(4))) = {
    0x83U, 0x41U, 0x83U, 0x43U, 0x83U, 0x45U, 0x83U, 0x47U, 0x83U, 0x49U, 0x83U, 0x4AU, 0x83U, 0x4CU, 0x83U,
    0x4EU, 0x83U, 0x50U, 0x83U, 0x52U, 0x83U, 0x54U, 0x83U, 0x56U, 0x83U, 0x58U, 0x83U, 0x5AU, 0x83U, 0x5CU,
    0x83U, 0x5EU, 0x83U, 0x60U, 0x83U, 0x63U, 0x83U, 0x65U, 0x83U, 0x67U, 0x83U, 0x69U, 0x83U, 0x6AU, 0x83U,
    0x6BU, 0x83U, 0x6CU, 0x83U, 0x6DU, 0x83U, 0x6EU, 0x83U, 0x71U, 0x83U, 0x74U, 0x83U, 0x77U, 0x83U, 0x7AU,
    0x83U, 0x7DU, 0x83U, 0x7EU, 0x83U, 0x80U, 0x83U, 0x81U, 0x83U, 0x82U, 0x83U, 0x84U, 0x83U, 0x86U, 0x83U,
    0x88U, 0x83U, 0x89U, 0x83U, 0x8AU, 0x83U, 0x8BU, 0x83U, 0x8CU, 0x83U, 0x8DU, 0x83U, 0x8FU, 0x83U, 0x90U,
    0x83U, 0x91U, 0x83U, 0x92U, 0x83U, 0x93U, 0x83U, 0x94U, 0x83U, 0x4BU, 0x83U, 0x4DU, 0x83U, 0x4FU, 0x83U,
    0x51U, 0x83U, 0x53U, 0x83U, 0x55U, 0x83U, 0x57U, 0x83U, 0x59U, 0x83U, 0x5BU, 0x83U, 0x5DU, 0x83U, 0x5FU,
    0x83U, 0x61U, 0x83U, 0x64U, 0x83U, 0x66U, 0x83U, 0x68U, 0x83U, 0x6FU, 0x83U, 0x72U, 0x83U, 0x75U, 0x83U,
    0x78U, 0x83U, 0x7BU, 0x83U, 0x70U, 0x83U, 0x73U, 0x83U, 0x76U, 0x83U, 0x79U, 0x83U, 0x7CU, 0x83U, 0x40U,
    0x83U, 0x42U, 0x83U, 0x44U, 0x83U, 0x46U, 0x83U, 0x48U, 0x83U, 0x62U, 0x83U, 0x83U, 0x83U, 0x85U, 0x83U,
    0x87U, 0x83U, 0x8EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x81U, 0x96U, 0x81U, 0x96U, 0x81U, 0x96U, 0x00U, 0x00U};
__declspec(section ".rodata") const char lbl_1_rodata_9988[12]
    __attribute__((aligned(4))) = {0x83, 0x47, 0x83, 0x74, 0x83, 0x5B, 0x83, 0x8D, 0x00};
#if VERSION != VERSION_JPN
__declspec(section ".rodata") const char lbl_1_rodata_9994[16]
    __attribute__((aligned(4))) = {0x82, 0x65, 0x81, 0x7C, 0x82, 0x79, 0x82, 0x64, 0x82, 0x71, 0x82, 0x6E, 0x00};
#endif
#pragma explicit_zero_data reset

extern void fn_1_14A284(void);
extern void fn_1_14A328(void);
extern void fn_1_14A9CC(void);
extern void fn_1_14AE94(void);
extern void fn_1_14AED4(void);
extern void fn_1_14B1B8(void);
extern void fn_1_14B1BC(void);
extern void fn_1_14B1FC(void);
extern void fn_1_14B4FC(void);
extern void fn_1_14B500(void);
extern void fn_1_14B62C(void);
extern void fn_1_14B8F8(void);
extern void fn_1_14B8FC(void);
extern void fn_1_14B93C(void);
extern void fn_1_14BC3C(void);
extern void fn_1_14BE30(void);
extern void fn_1_14BED0(void);
extern void fn_1_14C35C(void);
extern void fn_1_14C6F8(void);
extern void fn_1_14C7F4(void);
extern void fn_1_14C7F8(void);
extern void fn_1_14C864(void);
extern void fn_1_14C964(void);
extern void fn_1_14C968(void);
extern void fn_1_14C9A0(void);
extern void fn_1_14CA3C(void);
extern void fn_1_14CA40(void);
extern void fn_1_14CA44(void);
extern void fn_1_14CA48(void);
extern void fn_1_14A278(void);
extern void fn_1_14A27C(void);
extern void fn_1_14A280(void);

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_42878[4] __attribute__((aligned(8))) = "NON";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 *lbl_1_data_42A78[45]
    __attribute__((aligned(8))) = {(u8 *)lbl_1_data_42878, (u8 *)"MASTER RECV",
                                   (u8 *)"MASTER SEND",    (u8 *)"SLAVE SEND",
                                   (u8 *)"SLAVE RECV",     (u8 *)"INIT",
                                   (u8 *)"TEST",           (u8 *)"TESTEND",
                                   (u8 *)"SETUP",          (u8 *)"SETUP_DONE",
                                   (u8 *)"SETUP_COUNTER",  (u8 *)"SETUP_CNT_DONE",
                                   (u8 *)"UNLINK",         (u8 *)"COIN",
                                   (u8 *)"ENTRY_WAIT",     (u8 *)"CHALLENGER",
                                   (u8 *)"CHALLENGER_OK",  (u8 *)"ENTRY",
                                   (u8 *)"ENTRY_OK",       (u8 *)"SINGLECHECK",
                                   (u8 *)"SINGLECHECK_OK", (u8 *)"COURSE",
                                   (u8 *)"COURSE_OK",      (u8 *)"COURSE_DATA",
                                   (u8 *)"COURSE_DATA_OK", (u8 *)"MACHINE",
                                   (u8 *)"MACHINE_OK",     (u8 *)"CONFIG",
                                   (u8 *)"CONFIG_OK",      (u8 *)"COUNTERADJUST",
                                   (u8 *)"LINKWAIT",       (u8 *)"LINKWAITOK",
                                   (u8 *)"LINKSEL",        (u8 *)"LINKDELIVERYSTART",
                                   (u8 *)"LINKDELIVERY",   (u8 *)"LINKDELIVERYOK",
                                   (u8 *)"LINKSELOK",      (u8 *)"COURSEVIEW",
                                   (u8 *)"COURSEVIEW_OK",  (u8 *)"LINKREQ",
                                   (u8 *)"LINKSTANDBY",    (u8 *)"LINKOK",
                                   (u8 *)"LINK",           (u8 *)"PAUSE",
                                   (u8 *)"ERROR"};
#pragma explicit_zero_data reset

typedef struct {
    void (*enter)(void);
    void (*update)(void);
    void (*leave)(void);
    u8 *name;
} DisplayHandler;
#pragma explicit_zero_data on
__declspec(section ".data") DisplayHandler lbl_1_data_42B94[11] __attribute__((aligned(4))) = {
    {fn_1_14A284, fn_1_14A328, fn_1_14A9CC, (u8 *)"time"},
    {fn_1_14AE94, fn_1_14AED4, fn_1_14B1B8, (u8 *)"gp_rank"},
    {fn_1_14B1BC, fn_1_14B1FC, fn_1_14B4FC, (u8 *)"gp_total"},
    {fn_1_14B500, fn_1_14B62C, fn_1_14B8F8, (u8 *)"vs_rank"},
    {fn_1_14B8FC, fn_1_14B93C, fn_1_14BC3C, (u8 *)"vs_total"},
    {fn_1_14BE30, fn_1_14BED0, fn_1_14BFB8, (u8 *)"tm_rank"},
    {fn_1_14C35C, fn_1_14C6F8, fn_1_14C7F4, (u8 *)"tm_input"},
    {fn_1_14C7F8, fn_1_14C864, fn_1_14C964, (u8 *)"practice"},
    {fn_1_14C968, fn_1_14C9A0, fn_1_14CA3C, (u8 *)"to_menu"},
    {fn_1_14CA40, fn_1_14CA44, fn_1_14CA48, (u8 *)"mission"},
    {fn_1_14A278, fn_1_14A27C, fn_1_14A280, (u8 *)"none"},
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_42C44[132] __attribute__((aligned(4))) =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r"
    "\202s\202t\202u\202v\202w\202x\202y\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202"
    "\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202"
    "\224\202\225\202\226\202\227\202\230\202\231\202\232\202O\202P\202Q\202R\202S\202T\202U\202V\202"
    "W\202X\201\347\201\350\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_42CC8[80] __attribute__((aligned(8))) =
    "\201A\201B\201L\201M\201E\201C\201D\201F\201G\201H\201I\201{\201|\201^\201\201\201\203\201\204"
    "\201O\201Q\201`\201b\201u\201v\201i\201j\201o\201p\201m\201n\201\217\201\220\201\223\201\224\201"
    "\225\201\226\201\227\201\347\201\350\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_42D18[172] __attribute__((aligned(8))) =
    "\202\240\202\242\202\244\202\246\202\250\202\251\202\253\202\255\202\257\202\261\202\263\202\265"
    "\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\310\202\311\202\312\202\313"
    "\202\314\202\315\202\320\202\323\202\326\202\331\202\334\202\335\202\336\202\337\202\340\202\342"
    "\202\344\202\346\202\347\202\350\202\351\202\352\202\353\202\355\202\356\202\357\202\360\202\361"
    "\202\252\202\254\202\256\202\260\202\262\202\264\202\266\202\270\202\272\202\274\202\276\202\300"
    "\202\303\202\305\202\307\202\316\202\321\202\324\202\327\202\332\202\317\202\322\202\325\202\330"
    "\202\333\202\237\202\241\202\243\202\245\202\247\202\301\202\341\202\343\202\345\202\354\201\347"
    "\201\350\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_42DC4[180] __attribute__((aligned(4))) =
    "\203A\203C\203E\203G\203I\203J\203L\203N\203P\203R\203T\203V\203X\203Z\203\\\203^\203`\203c\203e"
    "\203g\203i\203j\203k\203l\203m\203n\203q\203t\202\326\203z\203}\203~\203\200\203\201\203\202\203"
    "\204\203\206\203\210\203\211\203\212\203\213\203\214\203\215\203\217\203\220\203\221\203\222\203"
    "\223\203\224\203K\203M\203O\203Q\203S\203U\203W\203Y\203[\203]\203_\203a\203d\203f\203h\203o\203"
    "r\203u\202\327\203{\203p\203s\203v\202\330\203|\203@\203B\203D\203F\203H\203\225\203\226\203b"
    "\203\203\203\205\203\207\203\216\201\347\201\350\000\000\000";
#pragma explicit_zero_data reset

#if VERSION != VERSION_JPN
#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_42E78[60] __attribute__((aligned(8))) =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r"
    "\202s\202t\202u\202v\202w\202x\202y\201\347\201\350\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_42EB4[60] __attribute__((aligned(4))) =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\201\347\201\350\000\000\000";
#pragma explicit_zero_data reset
#endif

#if VERSION == VERSION_USA
#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_42EF0[68] __attribute__((aligned(8))) =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F\201G\201L\201M\201O\201Q"
    "\201b\201i\201j\201m\201n\201o\201p\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201"
    "\350\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
u16 lbl_1_data_42F34[14] = {0x824F, 0x8250, 0x8251, 0x8252, 0x8253, 0x8254,
                            0x8255, 0x8256, 0x8257, 0x8258, 0x81E7, 0x81E8};
u8 ascii_upper[29] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ  ";
u8 ascii_lower[29] = "abcdefghijklmnopqrstuvwxyz  ";
u8 ascii_symbols[33] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
u8 ascii_digits[13] = "0123456789  ";
#pragma explicit_zero_data reset
#else
#if VERSION == VERSION_PAL
/* each language's letters as Shift-JIS full-width characters and as the single-byte characters they
 * stand for, in the same order (English full-width: lbl_1_data_42E78 and 42EB4) */
u8 english_upper[29] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ  ";
u8 english_lower[29] = "abcdefghijklmnopqrstuvwxyz  ";
u16 german_wide_upper[32] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A,
    0x826B, 0x826C, 0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275,
    0x8276, 0x8277, 0x8278, 0x8279, 0x86C4, 0x86D6, 0x86DC, 0x81E7, 0x81E8,
};
u16 german_wide_lower[34] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B,
    0x828C, 0x828D, 0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296,
    0x8297, 0x8298, 0x8299, 0x829A, 0x86DF, 0x86E4, 0x86F6, 0x86FC, 0x81E7, 0x81E8,
};
u8 german_upper[32] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC4\xD6\xDC  ";
u8 german_lower[33] = "abcdefghijklmnopqrstuvwxyz\xDF\xE4\xF6\xFC  ";
u16 french_wide_upper[46] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A,
    0x826B, 0x826C, 0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275,
    0x8276, 0x8277, 0x8278, 0x8279, 0x86C2, 0x86C0, 0x86C4, 0x86C7, 0x86C9, 0x86C8, 0x86CA,
    0x86CB, 0x86CE, 0x86CF, 0x86D4, 0x86BD, 0x86D6, 0x86D9, 0x86DB, 0x86DC, 0x81E7, 0x81E8,
};
u16 french_wide_lower[46] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B,
    0x828C, 0x828D, 0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296,
    0x8297, 0x8298, 0x8299, 0x829A, 0x86E2, 0x86E0, 0x86E4, 0x86E7, 0x86E9, 0x86E8, 0x86EA,
    0x86EB, 0x86EE, 0x86EF, 0x86F4, 0x86BE, 0x86F6, 0x86F9, 0x86FB, 0x86FC, 0x81E7, 0x81E8,
};
u8 french_upper[45] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC2\xC0\xC4\xC7\xC9\xC8\xCA\xCB\xCE\xCF\xD4\xBD\xD6\xD9\xDB\xDC  ";
u8 french_lower[45] = "abcdefghijklmnopqrstuvwxyz\xE2\xE0\xE4\xE7\xE9\xE8\xEA\xEB\xEE\xEF\xF4\xBE\xF6\xF9\xFB\xFC  ";
u16 spanish_wide_upper[36] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B,
    0x826C, 0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277,
    0x8278, 0x8279, 0x86C1, 0x86C9, 0x86CD, 0x86D1, 0x86D3, 0x86DA, 0x86DC, 0x81E7, 0x81E8,
};
u16 spanish_wide_lower[36] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C,
    0x828D, 0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298,
    0x8299, 0x829A, 0x86E1, 0x86E9, 0x86ED, 0x86F1, 0x86F3, 0x86FA, 0x86FC, 0x81E7, 0x81E8,
};
u8 spanish_upper[36] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC1\xC9\xCD\xD1\xD3\xDA\xDC  ";
u8 spanish_lower[36] = "abcdefghijklmnopqrstuvwxyz\xE1\xE9\xED\xF1\xF3\xFA\xFC  ";
u16 italian_wide_upper[36] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269, 0x826A, 0x826B,
    0x826C, 0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277,
    0x8278, 0x8279, 0x86C0, 0x86C8, 0x86C9, 0x86CC, 0x86D2, 0x86D9, 0x81E7, 0x81E8,
};
u16 italian_wide_lower[36] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A, 0x828B, 0x828C,
    0x828D, 0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294, 0x8295, 0x8296, 0x8297, 0x8298,
    0x8299, 0x829A, 0x86E0, 0x86E8, 0x86E9, 0x86EC, 0x86F2, 0x86F9, 0x81E7, 0x81E8,
};
u8 italian_upper[35] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC0\xC8\xC9\xCC\xD2\xD9  ";
u8 italian_lower[35] = "abcdefghijklmnopqrstuvwxyz\xE0\xE8\xE9\xEC\xF2\xF9  ";
u16 wide_symbols[32] = {
    0x8143, 0x8144, 0x8148, 0x8149, 0x817B, 0x817C, 0x815E, 0x815F, 0x8181, 0x8183, 0x8184,
    0x8146, 0x8147, 0x814C, 0x814D, 0x814F, 0x8151, 0x8162, 0x8169, 0x816A, 0x816D, 0x816E,
    0x816F, 0x8170, 0x8190, 0x8193, 0x8194, 0x8195, 0x8196, 0x8197, 0x8140,
};
u16 wide_digits[12] = {
    0x824F, 0x8250, 0x8251, 0x8252, 0x8253, 0x8254, 0x8255, 0x8256, 0x8257, 0x8258,
};
u8 ascii_symbols[33] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
u8 ascii_digits[11] = "0123456789";
#endif
#endif
/* Four pages of full-width characters for each language. */
typedef struct {
    char *text;
    s32 count;
} NamePage;

typedef struct {
    NamePage page[4];
    s32 page_count;
} NamePages;

NamePage name_pages_japanese[4] = {
    {lbl_1_data_42C44, 64}, {(char *)lbl_1_data_42CC8, 38}, {lbl_1_data_42D18, 85}, {lbl_1_data_42DC4, 88}};
s32 name_page_count = 4;
#if VERSION == VERSION_PAL
NamePages name_pages_english = {
    {{lbl_1_data_42E78, 28}, {lbl_1_data_42EB4, 28}, {(char *)wide_symbols, 31}, {(char *)wide_digits, 10}},
    4,
};
NamePages name_pages_german = {
    {{(char *)german_wide_upper, 31},
     {(char *)german_wide_lower, 32},
     {(char *)wide_symbols, 31},
     {(char *)wide_digits, 10}},
    4,
};
NamePages name_pages_french = {
    {{(char *)french_wide_upper, 44},
     {(char *)french_wide_lower, 44},
     {(char *)wide_symbols, 31},
     {(char *)wide_digits, 10}},
    4,
};
NamePages name_pages_spanish = {
    {{(char *)spanish_wide_upper, 35},
     {(char *)spanish_wide_lower, 35},
     {(char *)wide_symbols, 31},
     {(char *)wide_digits, 10}},
    4,
};
NamePages name_pages_italian = {
    {{(char *)italian_wide_upper, 34},
     {(char *)italian_wide_lower, 34},
     {(char *)wide_symbols, 31},
     {(char *)wide_digits, 10}},
    4,
};
#endif
#if VERSION == VERSION_USA
NamePages name_pages_english = {
    {{lbl_1_data_42E78, 28}, {lbl_1_data_42EB4, 28}, {lbl_1_data_42EF0, 32}, {(char *)lbl_1_data_42F34, 12}},
    4,
};
#endif
char name_entry_empty[] = "";
char name_entry_format[] = "%s";
char name_entry_dec_format[] = "name_entry_name DEC: %s\n";

#pragma explicit_zero_data on
__declspec(section ".data") u8 *lbl_1_data_43410[130] __attribute__((aligned(VERSION_SELECT(8, 4, 8)))) = {
    (u8 *)"4skin",   (u8 *)"69",      (u8 *)"anal",    (u8 *)"anus",    (u8 *)"arse",    (u8 *)"arshole",
    (u8 *)"ass",     (u8 *)"baps",    (u8 *)"bastard", (u8 *)"beaver",  (u8 *)"bellend", (u8 *)"bitch",
    (u8 *)"blojob",  (u8 *)"blowjob", (u8 *)"blowme",  (u8 *)"bollock", (u8 *)"bollox",  (u8 *)"boner",
    (u8 *)"boobs",   (u8 *)"bottom",  (u8 *)"bum",     (u8 *)"butt",    (u8 *)"cack",    (u8 *)"chinco",
    (u8 *)"chinko",  (u8 *)"chinpo",  (u8 *)"clit",    (u8 *)"cock",    (u8 *)"coon",    (u8 *)"crack",
    (u8 *)"crammit", (u8 *)"crap",    (u8 *)"cum",     (u8 *)"cunny",   (u8 *)"cunt",    (u8 *)"cuntish",
    (u8 *)"dick",    (u8 *)"dildo",   (u8 *)"dirtbox", (u8 *)"dumbwop", (u8 *)"dyke",    (u8 *)"fag",
    (u8 *)"fanny",   (u8 *)"felatio", (u8 *)"felchin", (u8 *)"flanges", (u8 *)"forskin", (u8 *)"frig",
    (u8 *)"fuck",    (u8 *)"gash",    (u8 *)"gay",     (u8 *)"gonads",  (u8 *)"hardon",  (u8 *)"homo",
    (u8 *)"hooker",  (u8 *)"incest",  (u8 *)"jerkoff", (u8 *)"jew",     (u8 *)"jism",    (u8 *)"jiz",
    (u8 *)"kike",    (u8 *)"kkk",     (u8 *)"knob",    (u8 *)"lesbian", (u8 *)"lesbo",   (u8 *)"luvplum",
    (u8 *)"luvpump", (u8 *)"manko",   (u8 *)"massdb8", (u8 *)"melons",  (u8 *)"minge",   (u8 *)"mother",
    (u8 *)"mufdive", (u8 *)"muff",    (u8 *)"nigger",  (u8 *)"nignog",  (u8 *)"nonce",   (u8 *)"omanko",
    (u8 *)"omeko",   (u8 *)"oral",    (u8 *)"pakki",   (u8 *)"penis",   (u8 *)"pisflap", (u8 *)"pislips",
    (u8 *)"piss",    (u8 *)"ponce",   (u8 *)"poof",    (u8 *)"prick",   (u8 *)"pubes",   (u8 *)"pussy",
    (u8 *)"queer",   (u8 *)"quim",    (u8 *)"rape",    (u8 *)"rectum",  (u8 *)"retard",  (u8 *)"rsole",
    (u8 *)"rswipe",  (u8 *)"scrote",  (u8 *)"scrotum", (u8 *)"scumbag", (u8 *)"sex",     (u8 *)"shag",
    (u8 *)"shit",    (u8 *)"shoveit", (u8 *)"slag",    (u8 *)"slappa",  (u8 *)"slapper", (u8 *)"slut",
    (u8 *)"sperm",   (u8 *)"spic",    (u8 *)"spunk",   (u8 *)"stiffy",  (u8 *)"suck",    (u8 *)"tadger",
    (u8 *)"tits",    (u8 *)"tinco",   (u8 *)"tinko",   (u8 *)"tinpo",   (u8 *)"titwank", (u8 *)"titz",
    (u8 *)"toejob",  (u8 *)"toss",    (u8 *)"turd",    (u8 *)"twat",    (u8 *)"vagina",  (u8 *)"wank",
    (u8 *)"whore",   (u8 *)"willy",   (u8 *)"wog",     (u8 *)"xx"};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
u8 *kana_words[145] = {(u8 *)"\202\240\202\250\202\251\202\361\000\000\000",
                       (u8 *)"\202\240\202\255\202\337\000",
                       (u8 *)"\202\240\202\267\202\331\201[\202\351\000",
                       (u8 *)"\202\240\202\267\202\331\202\250\202\351\000",
                       (u8 *)"\202\240\202\273\202\261\000",
                       (u8 *)"\202\240\202\310\202\351\000",
                       (u8 *)"\202\240\202\312\202\267\000",
                       (u8 *)"\202\242\202\251\202\255\202\263\202\242\000",
                       (u8 *)"\202\242\202\255\201[\000",
                       (u8 *)"\202\242\202\255\202\244\000",
                       (u8 *)"\202\242\202\264\202\350\000",
                       (u8 *)"\202\242\202\301\202\255\201[\000\000\000",
                       (u8 *)"\202\242\202\301\202\255\202\244\000\000\000",
                       (u8 *)"\202\242\202\312\202\262\202\353\202\265\000",
                       (u8 *)"\202\242\202\334\202\347\202\277\202\250\000",
                       (u8 *)"\202\242\202\361\202\257\201[\000\000\000",
                       (u8 *)"\202\242\202\361\202\257\202\242\000\000\000",
                       (u8 *)"\202\242\202\361\202\261\201[\000\000\000",
                       (u8 *)"\202\242\202\361\202\261\202\244\000\000\000",
                       (u8 *)"\202\242\202\361\202\333\000",
                       (u8 *)"\202\242\202\361\202\340\202\244\000\000\000",
                       (u8 *)"\203\224\202\237\202\254\202\310\000\000\000",
                       (u8 *)"\203\224\202\240\202\254\202\310\000\000\000",
                       (u8 *)"\202\244\202\267\202\314\202\353\000\000\000",
                       (u8 *)"\202\244\202\361\202\261\000",
                       (u8 *)"\202\250\202\251\202\267\000",
                       (u8 *)"\202\250\202\277\202\361\202\277\202\361\000",
                       (u8 *)"\202\250\202\310\202\311\000",
                       (u8 *)"\202\250\202\310\202\351\000",
                       (u8 *)"\202\250\202\310\202\330\202\301\202\306\000",
                       (u8 *)"\202\250\202\310\202\330\202\302\202\306\000",
                       (u8 *)"\202\250\202\334\202\355\202\350\000\000\000",
                       (u8 *)"\202\250\202\334\202\361\202\261\000\000\000",
                       (u8 *)"\202\250\202\337\202\261\000",
                       (u8 *)"\202\250\202\361\202\332\202\244\000\000\000",
                       (u8 *)"\202\251\202\275\202\337\000",
                       (u8 *)"\202\251\202\275\202\355\000",
                       (u8 *)"\202\252\202\277\202\341\202\337\000\000\000",
                       (u8 *)"\202\252\202\334\202\361\202\266\202\351\000",
                       (u8 *)"\202\252\202\361\202\265\202\341\000\000\000",
                       (u8 *)"\202\253\202\361\202\275\202\334\000\000\000",
                       (u8 *)"\202\253\202\277\202\252\202\242\000\000\000",
                       (u8 *)"\202\255\202\277\202\305\202\265\202\346\000",
                       (u8 *)"\202\255\202\277\202\305\202\265\202\353\000",
                       (u8 *)"\202\255\202\277\202\305\202\267\202\351\000",
                       (u8 *)"\202\255\202\350\202\306\202\350\202\267\000",
                       (u8 *)"\202\255\202\353\202\361\202\332\000\000\000",
                       (u8 *)"\202\255\202\361\202\311\000",
                       (u8 *)"\202\257\202\302\202\314\202\240\202\310\000",
                       (u8 *)"\202\257\202\306\202\244\000",
                       (u8 *)"\202\261\201[\202\334\202\361\000\000\000",
                       (u8 *)"\202\261\202\244\202\340\202\361\000\000\000",
                       (u8 *)"\202\261\202\250\202\334\202\361\000\000\000",
                       (u8 *)"\202\261\202\251\202\242\202\361\000\000\000",
                       (u8 *)"\202\261\202\266\202\253\000",
                       (u8 *)"\202\261\202\353\202\267\000",
                       (u8 *)"\202\261\202\361\202\307\201[\202\336\000",
                       (u8 *)"\202\261\202\361\202\307\202\244\202\336\000",
                       (u8 *)"\202\261\202\361\202\307\202\250\202\336\000",
                       (u8 *)"\202\262\202\244\202\251\202\361\000\000\000",
                       (u8 *)"\202\264\201[\202\337\202\361\000\000\000",
                       (u8 *)"\202\264\202\240\202\337\202\361\000\000\000",
                       (u8 *)"\202\263\202\361\202\267\202\257\000\000\000",
                       (u8 *)"\202\265\202\261\202\265\202\261\000\000\000",
                       (u8 *)"\202\265\202\261\202\351\000",
                       (u8 *)"\202\265\202\341\202\255\202\315\202\277\000",
                       (u8 *)"\202\266\202\341\202\301\202\325\000\000\000",
                       (u8 *)"\202\265\202\310\202\277\202\255\000\000\000",
                       (u8 *)"\202\265\202\341\202\271\202\242\000\000\000",
                       (u8 *)"\202\267\202\251\202\306\202\353\000\000\000",
                       (u8 *)"\202\267\202\330\202\351\202\334\000\000\000",
                       (u8 *)"\202\270\202\350\202\271\202\361\000\000\000",
                       (u8 *)"\202\271\202\301\202\255\202\267\000\000\000",
                       (u8 *)"\202\271\202\302\202\255\202\267\000\000\000",
                       (u8 *)"\202\271\202\336\202\265\000",
                       (u8 *)"\202\271\202\361\202\270\202\350\000\000\000",
                       (u8 *)"\202\271\202\361\202\267\202\242\202\323\000",
                       (u8 *)"\202\275\202\277\202\361\202\332\202\244\000",
                       (u8 *)"\202\275\202\334\202\253\202\361\000\000\000",
                       (u8 *)"\202\277\202\255\202\321\000",
                       (u8 *)"\202\277\202\345\202\361\000",
                       (u8 *)"\202\277\202\361\202\251\202\267\000\000\000",
                       (u8 *)"\202\277\202\361\202\260\000",
                       (u8 *)"\202\277\202\361\202\261\000",
                       (u8 *)"\202\277\202\361\202\277\202\361\000\000\000",
                       (u8 *)"\202\277\202\361\202\316\000",
                       (u8 *)"\202\277\202\361\202\333\000",
                       (u8 *)"\202\302\202\361\202\332\000",
                       (u8 *)"\202\304\202\261\202\253\000",
                       (u8 *)"\202\305\202\251\202\334\202\347\000\000\000",
                       (u8 *)"\202\304\202\361\202\251\202\361\000\000\000",
                       (u8 *)"\202\304\202\361\202\332\202\244\000\000\000",
                       (u8 *)"\202\307\202\266\202\361\000",
                       (u8 *)"\202\307\202\340\202\350\000",
                       (u8 *)"\202\306\202\351\202\261\202\323\202\353\000",
                       (u8 *)"\202\306\202\351\202\261\202\324\202\353\000",
                       (u8 *)"\202\311\202\252\201[\000",
                       (u8 *)"\202\311\202\256\202\353\000",
                       (u8 *)"\202\316\202\242\202\275\000",
                       (u8 *)"\202\316\202\242\202\324\000",
                       (u8 *)"\202\317\202\242\202\317\202\361\000\000\000",
                       (u8 *)"\202\316\202\251\202\277\202\345\202\361\000",
                       (u8 *)"\202\315\202\255\202\277\000",
                       (u8 *)"\202\316\202\275\201[\202\257\202\361\000",
                       (u8 *)"\202\316\202\275\202\240\202\257\202\361\000",
                       (u8 *)"\202\315\202\350\202\302\202\257\000\000\000",
                       (u8 *)"\202\321\201[\202\277\202\255\000\000\000",
                       (u8 *)"\202\321\202\242\202\277\202\255\000\000\000",
                       (u8 *)"\202\321\202\301\202\261\000",
                       (u8 *)"\202\320\202\311\202\361\000",
                       (u8 *)"\202\320\202\341\202\255\202\265\202\345\202\244\000\000\000",
                       (u8 *)"\202\323\202\237\202\301\202\255\000\000\000",
                       (u8 *)"\202\323\202\237\202\302\202\255\000\000\000",
                       (u8 *)"\202\323\202\240\202\301\202\255\000\000\000",
                       (u8 *)"\202\323\202\240\202\302\202\255\000\000\000",
                       (u8 *)"\202\323\202\246\202\347\000",
                       (u8 *)"\202\323\202\245\202\347\000",
                       (u8 *)"\202\323\202\351\202\277\202\361\000\000\000",
                       (u8 *)"\202\324\202\301\202\261\202\353\202\267\000",
                       (u8 *)"\202\324\202\302\202\261\202\353\202\267\000",
                       (u8 *)"\202\325\202\301\202\265\201[\000\000\000",
                       (u8 *)"\202\325\202\301\202\265\202\242\000\000\000",
                       (u8 *)"\202\325\202\302\202\265\201[\000\000\000",
                       (u8 *)"\202\325\202\302\202\265\202\242\000\000\000",
                       (u8 *)"\202\324\202\347\202\255\000",
                       (u8 *)"\202\331\201[\202\257\201[\000\000\000",
                       (u8 *)"\202\331\201[\202\257\202\242\000\000\000",
                       (u8 *)"\202\331\202\244\202\257\201[\000\000\000",
                       (u8 *)"\202\331\202\244\202\257\202\242\000\000\000",
                       (u8 *)"\202\333\202\261\202\277\202\361\000\000\000",
                       (u8 *)"\202\333\202\350\202\261\202\244\000\000\000",
                       (u8 *)"\202\334\202\275\202\361\202\253\000\000\000",
                       (u8 *)"\202\334\202\342\202\255\000",
                       (u8 *)"\202\334\202\361\202\261\000",
                       (u8 *)"\202\334\202\361\202\266\202\351\000\000\000",
                       (u8 *)"\202\335\202\302\202\255\202\277\000\000\000",
                       (u8 *)"\202\337\202\301\202\251\202\277\000\000\000",
                       (u8 *)"\202\337\202\255\202\347\000",
                       (u8 *)"\202\340\202\350\202\334\202\361\000\000\000",
                       (u8 *)"\202\347\202\324\202\266\202\343\201[\202\267\000\000\000",
                       (u8 *)"\202\351\202\361\202\330\202\361\000\000\000",
                       (u8 *)"\202\352\202\242\202\325\000",
                       (u8 *)"\202\353\202\361\202\317\202\350\000\000\000",
                       (u8 *)"\202\355\202\254\202\310\000",
                       (u8 *)"\202\355\202\352\202\337\000"};
#pragma explicit_zero_data reset

u32 lbl_1_bss_8E518 __attribute__((aligned(8))) = 0;
#if VERSION == VERSION_PAL
u16 *wide_upper = 0;
u16 *wide_lower = 0;
u8 *ascii_upper = 0;
u8 *ascii_lower = 0;
#endif
u8 lbl_1_bss_8E51C = 0;
u8 lbl_1_bss_8E51D = 0;
u32 lbl_1_bss_8E520 = 0;
u8 lbl_1_bss_8E524 = 0;
u32 lbl_1_bss_8E528 = 0;
u8 lbl_1_bss_8E52C = 0;
f32 lbl_1_bss_8E530 = 0;
f32 lbl_1_bss_8E534 = 0;
s32 lbl_1_bss_8E538 = 0;
s32 lbl_1_bss_8E53C = 0;
u32 lbl_1_bss_8E540 = 0;
u32 lbl_1_bss_8E544 = 0;
u8 lbl_1_bss_8E548 = 0;
f32 lbl_1_bss_8E54C = 0;
SelectionList lbl_1_bss_8E550;
u32 lbl_1_bss_8E554;
u8 lbl_1_bss_8E558;
u8 lbl_1_bss_8E559;
u32 lbl_1_bss_8E55C;
u32 lbl_1_bss_8E560;
s32 lbl_1_bss_8E564;
char *lbl_1_bss_8E568;
s32 lbl_1_bss_8E56C;
s32 lbl_1_bss_8E570;
s32 lbl_1_bss_8E574;
char lbl_1_bss_8E578[0x14];
s32 lbl_1_bss_8E58C;
s32 lbl_1_bss_8E590;
u8 lbl_1_bss_8E594;

#if VERSION == VERSION_PAL
/* Full-width form of a single-byte character in the current language, or NULL (PAL only). */
char *fn_1_14A87C(u8 *c) {
    s32 i;
    s32 upper_count;
    s32 lower_count;

    switch (lbl_801A66B4) {
    case 0:
    default:
        wide_upper = (u16 *)lbl_1_data_42E78;
        wide_lower = (u16 *)lbl_1_data_42EB4;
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

#if VERSION == VERSION_USA
static char *fn_1_14C35C_wide(u8 c) {
    u32 i;

    for (i = 0; i < sizeof(ascii_upper); i++) {
        if (c == ascii_upper[i]) {
            return (char *)&((u16 *)lbl_1_data_42E78)[i];
        }
    }
    for (i = 0; i < sizeof(ascii_lower); i++) {
        if (c == ascii_lower[i]) {
            return (char *)&((u16 *)lbl_1_data_42EB4)[i];
        }
    }
    for (i = 0; i < sizeof(ascii_symbols); i++) {
        if (c == ascii_symbols[i]) {
            return (char *)&((u16 *)lbl_1_data_42EF0)[i];
        }
    }
    for (i = 0; i < sizeof(ascii_digits); i++) {
        if (c == ascii_digits[i]) {
            return (char *)&((u16 *)&lbl_1_data_42F34)[i];
        }
    }
    return NULL;
}

#endif
void fn_1_14A00C(void) {
    lbl_1_bss_8E520 = 1;
    lbl_1_bss_8E524 = 0xff;
}

extern u8 lbl_1_bss_38200;
extern u16 lbl_1_bss_50EC[10];

void fn_1_14A028(void) {
    u32 frame;

    int flag = 1;
    u8 display;

    if ((lbl_1_bss_3C30.unk_0 & 0x8) == 0 && (lbl_1_bss_3C30.unk_0 & 0x1000) != 0) {
        if (lbl_1_bss_38200 != 0) {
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

        display = lbl_1_bss_8E524;

        if (display != lbl_1_bss_8E51D) {
            if (display != 0xFF) {
                lbl_1_data_42B94[display].leave();
            }

            display = lbl_1_bss_8E51D;
            frame = lbl_801A66A4;
            lbl_1_bss_8E524 = display;
            lbl_1_bss_8E528 = frame;
            lbl_1_data_42B94[display].enter();
        }

        fn_1_14A1AC(lbl_1_bss_8E51D);

        if (flag) {
            lbl_1_data_42B94[lbl_1_bss_8E51D].update();
            if ((lbl_1_bss_9F8[0].pressed.buttons >> 4) & 1) {
                lbl_1_bss_8E52C ^= 1;
            }
        }
    }
}

void fn_1_14A17C(void) {
    lbl_1_bss_8E538 = 0;
    lbl_1_bss_8E530 = 0.0f;
    lbl_1_bss_8E534 = 0.0f;
    lbl_1_bss_8E53C = 0;
    lbl_1_bss_8E540 = 0;
    lbl_1_bss_8E544 = 0;
}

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
        lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
        return;
    case 4:
        lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_8 < 6 ? lbl_1_bss_3C30.unk_8 : 6;
        return;
    default:
        lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
        return;
    }
}

// fn_1_14A278: empty in retail (single blr).
void fn_1_14A278(void) {}

// fn_1_14A27C: empty in retail (single blr).
void fn_1_14A27C(void) {}

// fn_1_14A280: empty in retail (single blr).
void fn_1_14A280(void) {}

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

static f32 selection_scroll_limit(u8 count) {
    return (f32)(u32)count - (f32)(u32)lbl_1_bss_8E548;
}

void fn_1_14A328(void) {
    Obj_1_bss_3C30 *results;
    s32 v1;
    u8 v2;
    f32 *v3;
    s32 *v4;
    u8 v5;
    u8 v8;
    u32 v9;
    u32 v10;
    s32 *v12;
    f32 *v11;
    u8 v13;
    s32 v15;
    u8 v16;
    u8 v17;
    u8 v18;
    f32 *v19;
    s32 *v20;
    u8 v21;
    u8 v24;
    u32 v25;
    u32 v26;
    s32 *v28;
    f32 *v27;
    u8 v29;
    s32 v31;
    u8 v32;
    u8 v33;
    f32 *v34;
    s32 *v35;
    u8 v36;
    u8 v39;
    u32 v40;
    u32 v41;
    s32 *v43;
    f32 *v42;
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
        results = &lbl_1_bss_3C30;
        if ((results->unk_0 & 0x4000000) != 0) {
            v2 = results->unk_9;
            if (v2 >= 2) {
                lbl_1_bss_8E51D = 7;
                lbl_1_bss_8E51C = 0;
                if (lbl_1_bss_960 == 1) {
                    lbl_1_bss_8E548 = 4;
                } else {
                    lbl_1_bss_8E548 = v2 < 6 ? v2 : 6;
                }
                if ((s32)lbl_1_bss_8E540 != 0) {
                    v3 = &lbl_1_bss_8E530;
                    v4 = &lbl_1_bss_8E538;
                    t0 = fn_1_8623C();
                    v5 = lbl_1_bss_8E548;
                    v8 = *((u8 *)&lbl_1_bss_3C30 + t0 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
                    v1 = v8 - ((v5 >> 1) - 1);
                    lbl_1_bss_8E538 = v8;
                    lbl_1_bss_8E538 = v1;
                    if (v1 < 0) {
                        *v4 = 0;
                    } else {
                        v9 = (results->unk_9 - v5);
                        if (v1 >= (s32)v9) {
                            *v4 = v9;
                        }
                    }
                    v10 = *v4;
                    *v3 = (f32)(s32)v10;
                } else {
                    v11 = &lbl_1_bss_8E530;
                    v12 = &lbl_1_bss_8E538;
                    t1 = fn_1_8623C();
                    v13 = lbl_1_bss_8E548;
                    v1 = *((u8 *)&lbl_1_bss_3C30 + t1 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
                    v15 = v1 - ((v13 >> 1) - 1);
                    lbl_1_bss_8E538 = v1;
                    lbl_1_bss_8E538 = v15;
                    if (v15 < 0) {
                        *v12 = 0;
                    } else {
                        v16 = lbl_1_bss_8E51D;
                        if (*v12 >= (v16 == 4 ? lbl_1_bss_3C30.unk_8 : results->unk_9) - v13) {
                            *v12 = (u8)(v16 == 4 ? lbl_1_bss_3C30.unk_8 : results->unk_9) - v13;
                        }
                    }
                    if (lbl_1_bss_8E51D == 4) {
                        v17 = lbl_1_bss_3C30.unk_8;
                    } else {
                        v17 = results->unk_9;
                    }
                    *v11 = selection_scroll_limit(v17);
                }
            } else {
                lbl_1_bss_8E51D = 8;
            }
        } else {
            v18 = results->unk_5;
            switch (v18) {
            case 1:
                lbl_1_bss_8E51D = 1;
                lbl_1_bss_8E51C = 0;
                if (lbl_1_bss_960 == 1) {
                    lbl_1_bss_8E548 = 4;
                } else {
                    v1 = results->unk_9;
                    lbl_1_bss_8E548 = (u32)v1 < 6 ? v1 : 6;
                }
                if ((s32)lbl_1_bss_8E540 != 0) {
                    v19 = &lbl_1_bss_8E530;
                    v20 = &lbl_1_bss_8E538;
                    t2 = fn_1_8623C();
                    v21 = lbl_1_bss_8E548;
                    v24 = *((u8 *)&lbl_1_bss_3C30 + t2 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
                    v1 = v24 - ((v21 >> 1) - 1);
                    lbl_1_bss_8E538 = v24;
                    lbl_1_bss_8E538 = v1;
                    if (v1 < 0) {
                        *v20 = 0;
                    } else {
                        v25 = (lbl_1_bss_3C30.unk_9 - v21);
                        if (v1 >= (s32)v25) {
                            *v20 = v25;
                        }
                    }
                    v26 = *v20;
                    *v19 = (f32)(s32)v26;
                } else {
                    v27 = &lbl_1_bss_8E530;
                    v28 = &lbl_1_bss_8E538;
                    t3 = fn_1_8623C();
                    v29 = lbl_1_bss_8E548;
                    v1 = *((u8 *)&lbl_1_bss_3C30 + t3 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
                    v31 = v1 - ((v29 >> 1) - 1);
                    lbl_1_bss_8E538 = v1;
                    lbl_1_bss_8E538 = v31;
                    if (v31 < 0) {
                        *v28 = 0;
                    } else {
                        v32 = lbl_1_bss_8E51D;
                        if (*v28 >= (v32 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v29) {
                            *v28 = (u8)(v32 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v29;
                        }
                    }
                    if (lbl_1_bss_8E51D == 4) {
                        v33 = lbl_1_bss_3C30.unk_8;
                    } else {
                        v33 = lbl_1_bss_3C30.unk_9;
                    }
                    *v27 = selection_scroll_limit(v33);
                }
                break;
            case 2:
                lbl_1_bss_8E51D = 6;
                break;
            case 0:
            case 6:
                lbl_1_bss_8E51D = 3;
                lbl_1_bss_8E51C = 0;
                if (lbl_1_bss_960 == 1) {
                    lbl_1_bss_8E548 = 4;
                } else {
                    v1 = lbl_1_bss_3C30.unk_9;
                    lbl_1_bss_8E548 = (u32)v1 < 6 ? v1 : 6;
                }
                if ((s32)lbl_1_bss_8E540 != 0) {
                    v34 = &lbl_1_bss_8E530;
                    v35 = &lbl_1_bss_8E538;
                    t4 = fn_1_8623C();
                    v36 = lbl_1_bss_8E548;
                    v39 = *((u8 *)&lbl_1_bss_3C30 + t4 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
                    v1 = v39 - ((v36 >> 1) - 1);
                    lbl_1_bss_8E538 = v39;
                    lbl_1_bss_8E538 = v1;
                    if (v1 < 0) {
                        *v35 = 0;
                    } else {
                        v40 = (lbl_1_bss_3C30.unk_9 - v36);
                        if (v1 >= (s32)v40) {
                            *v35 = v40;
                        }
                    }
                    v41 = *v35;
                    *v34 = (f32)(s32)v41;
                } else {
                    v42 = &lbl_1_bss_8E530;
                    v43 = &lbl_1_bss_8E538;
                    t5 = fn_1_8623C();
                    v44 = lbl_1_bss_8E548;
                    v1 = *((u8 *)&lbl_1_bss_3C30 + t5 * 160 + lbl_1_bss_3C30.unk_A7 + 226);
                    v46 = v1 - ((v44 >> 1) - 1);
                    lbl_1_bss_8E538 = v1;
                    lbl_1_bss_8E538 = v46;
                    if (v46 < 0) {
                        *v43 = 0;
                    } else {
                        v47 = lbl_1_bss_8E51D;
                        if (*v43 >= (v47 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v44) {
                            *v43 = (u8)(v47 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v44;
                        }
                    }
                    if (lbl_1_bss_8E51D == 4) {
                        v48 = lbl_1_bss_3C30.unk_8;
                    } else {
                        v48 = lbl_1_bss_3C30.unk_9;
                    }
                    *v42 = selection_scroll_limit(v48);
                }
                break;
            default:
                lbl_1_bss_8E51D = 8;
            }
        }
    }
}

// fn_1_14A9CC: empty in retail (single blr).
void fn_1_14A9CC(void) {}

#pragma opt_dead_assignments off
void fn_1_14A9D0(u8 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5) {

    f32 *pos;
    s32 *target;
    s32 n;
    u32 elapsed;
    f32 x;
    struct {
        f32 value;
    } cur;
    struct {
        f32 value;
    } lo;
    f32 k;
    f32 step;
    f32 delta;
    s32 near;

    lbl_1_bss_8E550.count = arg0;
    lbl_1_bss_8E554 = arg3;
    if (arg5 != 0) {
        pos = &lbl_1_bss_8E534;
        target = &lbl_1_bss_8E53C;
    } else {
        pos = &lbl_1_bss_8E530;
        target = &lbl_1_bss_8E538;
    }
    if ((lbl_801A66A4 - lbl_1_bss_8E528) > arg3) {
        if (((lbl_1_bss_9F8[0].repeat.buttons >> 3) & 1) || ((lbl_1_bss_9F8[0].repeat.analog >> 3) & 1)) {
            n = *target;
            if (n > 0) {
                *target = n - 1;
                fn_1_A2D84(0xA9010400U);
            }
        } else if (((lbl_1_bss_9F8[0].repeat.buttons >> 2) & 1) || ((lbl_1_bss_9F8[0].repeat.analog >> 2) & 1)) {
            n = *target;
            if (n < (lbl_1_bss_8E550.count - lbl_1_bss_8E548)) {
                *target = n + 1;
                fn_1_A2D84(0xA9010400U);
            }
        }
    }
    elapsed = lbl_801A66A4 - lbl_1_bss_8E528;
    if (elapsed > arg2) {
        if (elapsed >= lbl_1_bss_8E554) {
            cur.value = *pos;
            lo.value = 0.0f;
            delta = 0.2f * ((f32)*target - cur.value);
            *pos = cur.value + delta;
            *pos = (((*pos) < (lo.value)) ? (lo.value)
                                          : (((*pos) > (((f32)(lbl_1_bss_8E550.count - lbl_1_bss_8E548))))
                                                 ? (((f32)(lbl_1_bss_8E550.count - lbl_1_bss_8E548)))
                                                 : (*pos)));
            n = *target;
            x = *pos;
            near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1));
            if (near != 0) {
                *pos = (f32)n;
            }
            goto done; /* Retail's settled interpolation path skips the scrolling update below. */
        } else if (arg1 != 0) {
            if (lbl_1_bss_8E51C != 0) {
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
                *pos = (((x) < ((f32)n)) ? (x) : ((f32)n));
            } else if (n < x) {
                x += -0.05f;
                *pos = (((x) > ((f32)n)) ? (x) : ((f32)n));
            }
        }
        x = *pos;
        *pos = (((x) < (0.0f)) ? (0.0f)
                               : (((x) > (((f32)(lbl_1_bss_8E550.count - lbl_1_bss_8E548))))
                                      ? (((f32)(lbl_1_bss_8E550.count - lbl_1_bss_8E548)))
                                      : (x)));
        if ((s32)lbl_1_bss_8E54C != (s32)*pos) {
            fn_1_A2D84(0xA9010500U);
        }
        lbl_1_bss_8E54C = *pos;
        n = *target;
        x = *pos;
        near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1));
        if (near != 0) {
            *pos = (f32)n;
            elapsed = (u32)lbl_1_bss_8E554;
            lbl_1_bss_8E528 = (*(u32 *)&lbl_801A66A4) - elapsed;
        }
    }
done:
    if (arg4 != 0) {
        return;
    }
}
#pragma opt_dead_assignments reset

void fn_1_14AE94(void) {
    if ((s32)lbl_1_bss_8E540 != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if ((s32)lbl_1_bss_8E540 == 0) {
        lbl_1_bss_8E540 = 1;
    }
}

/* number of selectable entries in the current mode */
static inline u8 fn_1_14AED4_sel_max(void) {
    return lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9;
}

static inline void fn_1_14AED4_set_from_list(f32 *pos, s32 *value) {
    u8 v;
    fn_1_3F2A0();
    v = *((u8 *)&lbl_1_bss_3C30 + fn_1_8623C() * 0xA0 + 0xDC);
    lbl_1_bss_8E53C = v;
    lbl_1_bss_8E53C = lbl_1_bss_8E53C - (lbl_1_bss_8E548 / 2 - 1);
    if (*value < 0) {
        *value = 0;
    } else if (*value >= lbl_1_bss_3C30.unk_9 - lbl_1_bss_8E548) {
        *value = lbl_1_bss_3C30.unk_9 - lbl_1_bss_8E548;
    }
    *pos = *value;
}

static inline void fn_1_14AED4_set_from_max(s32 *value, f32 *pos) {
    u8 v;
    fn_1_3F2A0();
    v = *((u8 *)&lbl_1_bss_3C30 + fn_1_8623C() * 0xA0 + 0xDC);
    lbl_1_bss_8E53C = v;
    lbl_1_bss_8E53C = v - (lbl_1_bss_8E548 / 2 - 1);
    if (*value < 0) {
        *value = 0;
    } else {
        s32 limit = fn_1_14AED4_sel_max() - lbl_1_bss_8E548;
        if (*value >= limit) {
            *value = fn_1_14AED4_sel_max() - lbl_1_bss_8E548;
        }
    }
    *pos = (f32)fn_1_14AED4_sel_max() - (f32)lbl_1_bss_8E548;
}

void fn_1_14AED4(void) {
    GamePad *flags;

    fn_1_14A9D0(fn_1_14AED4_sel_max(), 1, 30, 180, 1, 0);
    flags = &lbl_1_bss_9F8[0];
    if (((flags->pressed.buttons >> 8) & 1) && !((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
        if ((lbl_801A66A4)-lbl_1_bss_8E528 >= 195) {
            lbl_1_bss_8E51D = 2;
            lbl_1_bss_8E51C = 0;
            if (lbl_1_bss_960 == 1) {
                lbl_1_bss_8E548 = 4;
            } else {
                lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
            }
            if ((s32)lbl_1_bss_8E544 != 0) {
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
        lbl_1_bss_8E51D = 0;
        fn_1_A2D84(0xA9010400);
    }
}

// fn_1_14B1B8: empty in retail (single blr).
void fn_1_14B1B8(void) {}

void fn_1_14B1BC(void) {
    int flag = lbl_1_bss_8E544;

    if (flag != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E544 = 1;
    }
}

/* row count of the list currently shown */
#define SEL_ROWS() (lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9)

void fn_1_14B1FC(void) {
    GamePad *flags;
    u8 mode;

    fn_1_3F2A0();
    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }

    if (lbl_1_bss_8E51D == 4) {
        mode = lbl_1_bss_3C30.unk_8;
    } else {
        mode = lbl_1_bss_3C30.unk_9;
    }
    fn_1_14A9D0(mode, 1, 30, 180, 0, 1);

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
    if (((flags->pressed.buttons >> 9) & 1) != 0) {
        lbl_1_bss_8E51D = 1;
        lbl_1_bss_8E51C = 0;
        if (lbl_1_bss_960 == 1) {
            lbl_1_bss_8E548 = 4;
        } else {
            lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
        }
        if ((s32)lbl_1_bss_8E540 != 0) {
            s32 *idx;
            f32 *pos;
            s32 v;
            u8 n;
            s32 w;
            s32 max;
            pos = &lbl_1_bss_8E530;
            idx = &lbl_1_bss_8E538;
            v = fn_1_8623C();
            n = lbl_1_bss_8E548;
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
            n = lbl_1_bss_8E548;
            w = *((u8 *)&lbl_1_bss_3C30 + v * 0xA0 + lbl_1_bss_3C30.unk_A7 + 0xE2);
            lbl_1_bss_8E538 = w;
            lbl_1_bss_8E538 = w - ((n / 2) - 1);
            if (lbl_1_bss_8E538 < 0) {
                *idx = 0;
            } else if (*idx >= SEL_ROWS() - n) {
                *idx = (u8)SEL_ROWS() - n;
            }
            *pos = (f32)(u8)SEL_ROWS() - (f32)lbl_1_bss_8E548;
        }
        fn_1_A2D84(0xA9010400);
    }
}

// fn_1_14B4FC: empty in retail (single blr).
void fn_1_14B4FC(void) {}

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
        lbl_1_bss_8E528 = (lbl_801A66A4)-0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E540 = 1;
    }
}

static inline u8 sel_count(void) {
    return lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9;
}

/* Centre the visible rows on the current entry. */
static inline void sel_scroll_a(f32 *pos, s32 *top) {
    u8 n;
    s32 raw;
    s32 t;
    fn_1_3F2A0();
    raw = ((u8 *)&lbl_1_bss_3C30)[fn_1_8623C() * 0xA0 + 0xDC];
    n = lbl_1_bss_8E548;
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

static inline void sel_scroll_b(f32 *pos, s32 *top) {
    u8 n;
    s32 raw;
    s32 t;
    fn_1_3F2A0();
    raw = ((u8 *)&lbl_1_bss_3C30)[fn_1_8623C() * 0xA0 + 0xDC];
    n = lbl_1_bss_8E548;
    (*(s32 *)&lbl_1_bss_8E53C) = raw;
    t = raw - ((n >> 1) - 1);
    lbl_1_bss_8E53C = t;
    if (t < 0) {
        *top = 0;
    } else if (*top >= sel_count() - n) {
        *top = sel_count() - n;
    }
    *pos = (f32)sel_count() - (f32)lbl_1_bss_8E548;
}

void fn_1_14B62C(void) {

    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    fn_1_14A9D0(sel_count(), 1, 30, 180, 1, 0);
    if ((lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1) {
        if (!((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
            if ((lbl_801A66A4)-lbl_1_bss_8E528 >= 195) {
                lbl_1_bss_8E51D = 4;
                lbl_1_bss_8E51C = 0;
                if (lbl_1_bss_960 == 1) {
                    lbl_1_bss_8E548 = 4;
                } else {
                    lbl_1_bss_8E548 = lbl_1_bss_3C30.unk_8 < 6 ? lbl_1_bss_3C30.unk_8 : 6;
                }
                if ((*(s32 *)&lbl_1_bss_8E544) != 0) {
                    f32 *pos = (f32 *)&lbl_1_bss_8E534;
                    s32 *top = (s32 *)&lbl_1_bss_8E53C;
                    sel_scroll_a(pos, top);
                } else {
                    s32 *top;
                    f32 *pos;
                    pos = (f32 *)&lbl_1_bss_8E534;
                    top = (s32 *)&lbl_1_bss_8E53C;
                    sel_scroll_b(pos, top);
                }
                fn_1_A2D84(0xA9010400);
            } else {
                fn_1_14CA4C();
            }
        }
    }
}

// fn_1_14B8F8: empty in retail (single blr).
void fn_1_14B8F8(void) {}

void fn_1_14B8FC(void) {
    s32 flag = lbl_1_bss_8E544;
    if (flag != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (flag == 0) {
        lbl_1_bss_8E544 = 1;
    }
}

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
        if (lbl_1_bss_8E51D == 4)
            v0 = lbl_1_bss_3C30.unk_8;
        else
            v0 = lbl_1_bss_3C30.unk_9;
        fn_1_14A9D0(v0, 1, 30, 180, 0, 1);
        if (((*(u16 *)&lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1) && !((lbl_1_bss_D58.unk_8 >> 12) & 1)) {
            if (lbl_801A66A4 - lbl_1_bss_8E528 >= 195) {
                lbl_1_bss_8E51D = 8;
                fn_1_A2D84(0xA9010400);
            } else
                fn_1_14CA4C();
        } else if ((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1) {
            lbl_1_bss_8E51D = 3;
            lbl_1_bss_8E51C = 0;
            if (lbl_1_bss_960 == 1)
                lbl_1_bss_8E548 = 4;
            else {
                v0 = lbl_1_bss_3C30.unk_9 < 6 ? lbl_1_bss_3C30.unk_9 : 6;
                lbl_1_bss_8E548 = v0;
            }
            if ((s32)lbl_1_bss_8E540 != 0) {
                v3 = (f32 *)&lbl_1_bss_8E530;
                v4 = (s32 *)&lbl_1_bss_8E538;
                v6 = fn_1_8623C() * 160;
                v5 = lbl_1_bss_8E548;
                v7 = (v5 >> 1) - 1;
                v8 = *((u8 *)&lbl_1_bss_3C30 + v6 + lbl_1_bss_3C30.unk_A7 + 226);
                v9 = v8 - v7;
                *(s32 *)&lbl_1_bss_8E538 = v8;
                *(s32 *)&lbl_1_bss_8E538 = v9;
                if (v9 < 0)
                    *v4 = 0;
                else {
                    s32 limit = lbl_1_bss_3C30.unk_9 - v5;
                    if (v9 >= limit)
                        *v4 = limit;
                }
                *v3 = (f32)*v4;
            } else {
                v11 = (f32 *)&lbl_1_bss_8E530;
                v12 = (s32 *)&lbl_1_bss_8E538;
                v14 = fn_1_8623C() * 160;
                v13 = lbl_1_bss_8E548;
                v15 = (v13 >> 1) - 1;
                v0 = *((u8 *)&lbl_1_bss_3C30 + v14 + lbl_1_bss_3C30.unk_A7 + 226);
                *(s32 *)&lbl_1_bss_8E538 = v0;
                *(s32 *)&lbl_1_bss_8E538 = v0 - v15;
                if ((s32)(v0 - v15) < 0)
                    *v12 = 0;
                else {
                    v16 = lbl_1_bss_8E51D;
                    if (*v12 >= ((v16 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v13))
                        *v12 = (u8)(v16 == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) - v13;
                }
                if (lbl_1_bss_8E51D == 4)
                    v17 = lbl_1_bss_3C30.unk_8;
                else
                    v17 = lbl_1_bss_3C30.unk_9;
                *v11 = (f32)(u32)v17 - (f32)(u32)lbl_1_bss_8E548;
            }
            fn_1_A2D84(0xA9010400);
        }
    }
}

// fn_1_14BC3C: empty in retail (single blr).
void fn_1_14BC3C(void) {}

static inline s32 clamp_value(s32 value, s32 minimum, s32 maximum) {
    if (value < minimum)
        return minimum;
    if (value > maximum)
        value = maximum;
    return value;
}

void fn_1_14BC40(void) {
    u32 visibleCount;
    lbl_1_bss_8E538 = 0;
    visibleCount = lbl_1_bss_8E548;
    lbl_1_bss_8E538 -= (((visibleCount >> 1) & 0x7f) - 1);
    lbl_1_bss_8E538 = clamp_value(lbl_1_bss_8E538, 0, 10 - visibleCount);
    lbl_1_bss_8E530 = 0.0f;
    lbl_1_bss_8E528 = lbl_801A66A4;
    fn_1_14BE30();
}

void fn_1_14BCBC(u8 *sel, s16 port) {
    fn_1_14BFD8(port, sel, 1);
    if ((lbl_1_bss_9F8[port].pressed.buttons >> 4) & 1) {
        lbl_1_bss_8E52C ^= 1;
    }
    fn_1_14A9D0(10, 1, 30, 180, 0, 0);
}

void fn_1_14BD44(u8 *sel, s16 port) {
    fn_1_14BFD8(port, sel, 0);
}

void fn_1_14BD74(void) {
    fn_1_14BFB8();
}

extern s32 fn_1_1555B0(s32);

static inline s32 clamp(s32 value, u8 visibleCount) {
    if (value < 0) {
        return 0;
    }
    if (value > 10 - visibleCount) {
        value = 10 - visibleCount;
    }
    return value;
}

void fn_1_14BD94(const u8 *arg0) {
    u8 visibleCount;

    lbl_1_bss_8E538 = 0;
    visibleCount = lbl_1_bss_8E548;
    lbl_1_bss_8E538 -= (((visibleCount >> 1) & 0x7F) - 1);
    lbl_1_bss_8E538 = clamp(lbl_1_bss_8E538, visibleCount);
    lbl_1_bss_8E530 = 0.0f;
    fn_1_1555B0(*arg0);
    fn_1_1556B4(lbl_1_bss_8E558, lbl_1_bss_8E559);
    lbl_1_bss_8E518 = 0;
    lbl_1_bss_8E528 = lbl_801A66A4;
}

extern s16 lbl_1_bss_960;

void fn_1_14BE30(void) {
    s32 active;
    lbl_1_bss_8E558 = 42;
    lbl_1_bss_8E559 = 0;
    fn_1_1556B4(42, 0);
    lbl_1_bss_8E528 = lbl_801A66A4;
    if (lbl_1_bss_960 == 2) {
        fn_1_A2D84(0xA9072000);
    }
    active = lbl_1_bss_8E540;
    if (active != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 190;
    }
    if (active == 0) {
        lbl_1_bss_8E540 = 1;
    }
}

void fn_1_14BED0(void) {
    GamePad *obj_9f8;

    fn_1_14BFD8(0, NULL, 1);
    fn_1_14A9D0(10, 1, 30, 180, 1, 0);

    if ((s32)lbl_1_bss_25BA0.unk_0 == 0) {
        obj_9f8 = &lbl_1_bss_9F8[0];
        if (((obj_9f8->pressed.buttons >> 8) & 1) != 0 && ((lbl_1_bss_D58.unk_8 >> 12) & 1) == 0) {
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

void fn_1_14BFB8(void) {
    if (lbl_1_bss_8E51D != 0) {
        lbl_1_bss_8E520 = 1;
    }
}

extern u32 lbl_801A66A0;
extern void fn_1_12EF80(s16, s16 *, s16 *);
extern s16 fn_1_12EF24(s16, s16);
extern s32 fn_1_F89E4(u8);

static inline void padPressed(s32 port, GamePadWord **out) {
    *out = (GamePadWord *)((u8 *)&lbl_1_bss_9F8[0].pressed + port * (s32)sizeof(GamePad));
}

#pragma opt_propagation off
void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2) {
    s32 right;
    s32 left;
    s32 confirm;
    s32 blocked;
    s32 dir;
    s16 result;
    s16 row;
    s16 col;
    s32 changed;
    s32 toggled;
    u32 sound;
    GamePadWord *trig;
    u8 visibleCount;

    blocked = PAD_BIT(lbl_1_bss_9F8[port].held.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[port].held.analog, 3) ||
              PAD_BIT(lbl_1_bss_9F8[port].held.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[port].held.analog, 2);
    padPressed(port, &trig);
    left =
        (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 0)) && !blocked;
    right =
        (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 1)) && !blocked;
    confirm = (trig->buttons >> 10) & 1;

    if (sel != NULL) {
        row = 0;
        col = 0;
        dir = 0;
        result = -1;
        fn_1_12EF80(*sel, &row, &col);
        if (left) {
            dir = -1;
            lbl_1_bss_8E55C = lbl_801A66A0;
        } else if (right) {
            dir = 1;
            lbl_1_bss_8E560 = lbl_801A66A0;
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
                lbl_1_bss_8E538 = 0;
                visibleCount = lbl_1_bss_8E548;
                lbl_1_bss_8E538 -= (((visibleCount >> 1) & 0x7F) - 1);
                lbl_1_bss_8E538 = clamp(lbl_1_bss_8E538, visibleCount);
                lbl_1_bss_8E530 = 0.0f;
                fn_1_1555B0(*sel);
                fn_1_1556B4(lbl_1_bss_8E558, lbl_1_bss_8E559);
                lbl_1_bss_8E518 = 0;
                lbl_1_bss_8E528 = lbl_801A66A4;
                fn_1_A2D84(0xA9010000);
            }
        }
    }

    if (arg2 != 0) {
        changed = 0;
        toggled = 0;
        if (confirm) {
            switch (lbl_1_bss_8E559) {
            case 0:
                lbl_1_bss_8E559 = 2;
                sound = 0xA9121900;
                break;
            case 2:
                lbl_1_bss_8E559 = 1;
                sound = 0xA9121A00;
                break;
            case 1:
                lbl_1_bss_8E559 = 0;
                sound = 0xA9121800;
                break;
            }
            toggled = 1;
            fn_1_A2D84(sound);
        }
        if (changed || toggled) {
            fn_1_1556B4(lbl_1_bss_8E558, lbl_1_bss_8E559);
            lbl_1_bss_8E538 = 0;
            visibleCount = lbl_1_bss_8E548;
            lbl_1_bss_8E538 -= (((visibleCount >> 1) & 0x7F) - 1);
            lbl_1_bss_8E538 = clamp(lbl_1_bss_8E538, visibleCount);
            lbl_1_bss_8E530 = 0.0f;
            lbl_1_bss_8E528 = lbl_801A66A4;
        }
    }
}
#pragma opt_propagation reset

#if VERSION == VERSION_USA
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

    lbl_1_bss_8E558 = 42;
    lbl_1_bss_8E559 = 0;
    fn_1_1556B4(42, 0);
    lbl_1_bss_8E564 = 0;
#if VERSION == VERSION_USA
    if ((*((s32 *)&lbl_801A66B4)) == 5) {
        lbl_1_bss_8E568 = name_pages_japanese[0].text;
        lbl_1_bss_8E56C = name_pages_japanese[0].count;
    } else {
        lbl_1_bss_8E568 = name_pages_english.page[0].text;
        lbl_1_bss_8E56C = name_pages_english.page[0].count;
    }
#elif VERSION == VERSION_PAL
    switch (*((s32 *)&lbl_801A66B4)) {
    case 0:
    default:
        lbl_1_bss_8E568 = name_pages_english.page[0].text;
        lbl_1_bss_8E56C = name_pages_english.page[0].count;
        break;
    case 1:
        lbl_1_bss_8E568 = name_pages_german.page[0].text;
        lbl_1_bss_8E56C = name_pages_german.page[0].count;
        break;
    case 2:
        lbl_1_bss_8E568 = name_pages_french.page[0].text;
        lbl_1_bss_8E56C = name_pages_french.page[0].count;
        break;
    case 3:
        lbl_1_bss_8E568 = name_pages_spanish.page[0].text;
        lbl_1_bss_8E56C = name_pages_spanish.page[0].count;
        break;
    case 4:
        lbl_1_bss_8E568 = name_pages_italian.page[0].text;
        lbl_1_bss_8E56C = name_pages_italian.page[0].count;
        break;
    }
#else
    lbl_1_bss_8E568 = name_pages_japanese[0].text;
    lbl_1_bss_8E56C = name_pages_japanese[0].count;
#endif
    lbl_1_bss_8E570 = 0;
    lbl_1_bss_8E574 = lbl_1_bss_8E56C - 1;
    /* The final byte of the name buffer is outside the clear loop. */
    for (i = 0; i < 0x13; i++) {
        lbl_1_bss_8E578[i] = 0;
    }

    name = (char *)&lbl_1_bss_718E0[0x5522];
    strncpy(lbl_1_bss_8E578, name, ((unsigned long)strlen(name)));
    lbl_1_bss_8E564 = ((unsigned long)strlen(name)) / 2;
#if VERSION != VERSION_JPN
    if ((*((s32 *)&lbl_801A66B4)) != 5) {
        lbl_1_bss_8E564 = ((unsigned long)strlen(name));
        strcpy((char *)buf, lbl_1_bss_8E578);
        src = buf;
        dst = lbl_1_bss_8E578;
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
    if (lbl_1_bss_8E564 == 0) {
        lbl_1_bss_8E574 = 0;
    }
    if ((s32)lbl_1_bss_8E520 != 0) {
        if (((s32)fn_1_155F7C()) != 0) {
            lbl_1_bss_8E520 = 0;
            lbl_1_bss_8E58C = 1;
            lbl_1_bss_8E590 = ((s32)fn_1_155F8C());
            fn_1_155FB4(name_entry_empty);
            lbl_1_bss_3C04 = 0x744;
            value = lbl_1_bss_8E590 - 2 < 0                      ? 0
                    : lbl_1_bss_8E590 - 2 > 10 - lbl_1_bss_8E548 ? 10 - lbl_1_bss_8E548
                                                                 : lbl_1_bss_8E590 - 2;
            lbl_1_bss_8E538 = value;
            lbl_1_bss_8E530 = value;
        } else {
            lbl_1_bss_8E520 = 0;
            lbl_1_bss_8E58C = 0;
            lbl_1_bss_3C04 = 0x294;
        }
    }
}

extern void fn_1_14CAC8(void);
extern u32 lbl_1_bss_3C04;

void fn_1_14C6F8(void) {

    s32 value;
    f32 scale;

    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    if (lbl_1_bss_8E58C != 0) {
        fn_1_14CAC8();
        return;
    }
    lbl_1_bss_8E51D = 5;
    value = fn_1_155F8C() - 2;
    if (value < 0) {
        value = 0;
    } else {
        if ((s32)fn_1_155F8C() - 2 > 10 - lbl_1_bss_8E548) {
            value = 10 - lbl_1_bss_8E548;
        } else {
            value = fn_1_155F8C() - 2;
        }
    }
    lbl_1_bss_8E538 = value;
    if ((s32)lbl_1_bss_8E540 != 0) {
        scale = value;
    } else {
        scale = 10 - lbl_1_bss_8E548;
    }
    lbl_1_bss_8E530 = scale;
    lbl_1_bss_3C04 = 0x294;
}

extern int fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_320A4(void);

// fn_1_14C7F4: empty in retail (single blr).
void fn_1_14C7F4(void) {}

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

// fn_1_14C964: empty in retail (single blr).
void fn_1_14C964(void) {}

void fn_1_14C968(void) {
    if (lbl_1_bss_3C30.unk_5 == 2) {
        fn_1_3FF90();
    }
    fn_1_C2454();
}

void fn_1_14C9A0(void) {
    int state = lbl_1_bss_5138.unk_E2;

    if (state != 0) {
        s32 bit = (lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1;
        if (lbl_1_bss_5138.unk_E2 != 0 && bit != 0) {
            if (lbl_1_bss_5138.unk_E0 >= 0xf && lbl_1_bss_5138.unk_E0 <= 0x78) {
                lbl_1_bss_5138.unk_E0 = 0x78;
            }
        }
    }

    if (state == 0 && fn_1_C24A4() == 0 && fn_1_B7C00() == 0) {
        fn_1_320A4();
        lbl_1_bss_8E51D = 0xa;
    }
}

// fn_1_14CA3C: empty in retail (single blr).
void fn_1_14CA3C(void) {}

// fn_1_14CA40: empty in retail (single blr).
void fn_1_14CA40(void) {}

// fn_1_14CA44: empty in retail (single blr).
void fn_1_14CA44(void) {}

// fn_1_14CA48: empty in retail (single blr).
void fn_1_14CA48(void) {}

// Arms the display update and refreshes it when the selected value exceeds the current one.
void fn_1_14CA4C(void) {

    u8 selected_limit;

    if (lbl_1_bss_8E51C != 0) {
        return;
    }

    lbl_1_bss_8E51C = 1;
    selected_limit = lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9;

    if (selected_limit > lbl_1_bss_8E548) {
        fn_1_A2D84(0xA9010400);
    }
}

extern void fn_1_A2DC4(u32 arg0);
extern int strncmp(const char *a, const char *b, size_t n);
extern void OSReport(const char *format, ...);
extern u8 *lbl_1_bss_25CD0[];

void fn_1_14CAC8(void) {
    char blank[2] = {0};
    s32 i;
    u16 bits12; /* lbl_1_bss_9F8[0].repeat.analog, declared first: retail colours it r3 */
    u16 bits10; /* lbl_1_bss_9F8[0].repeat.buttons */
    u32 buttons;

    if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 12)) { /* fzgx-allow: S2 retail reloads the buttons after this test */
        lbl_1_bss_8E574 = lbl_1_bss_8E56C - 1;
    }
    buttons = lbl_1_bss_9F8[0].pressed.buttons;
    if ((buttons >> 8) & 1) {
        fn_1_A2DC4(0xA9011100);
        if (lbl_1_bss_8E574 == lbl_1_bss_8E56C - 1) {
            lbl_1_bss_8E58C = 0;
            strncpy(&lbl_1_bss_8E578[lbl_1_bss_8E564 * 2], blank, 2);
            lbl_1_bss_8E578[lbl_1_bss_8E564 * 2] = 0;
            if ((u8)lbl_1_bss_8E578[0] == 0) {
#if VERSION == VERSION_JPN
                sprintf(lbl_1_bss_8E578, name_entry_format, lbl_1_rodata_9988);
#else
                if ((s32)lbl_801A66B4 == 5) {
                    sprintf(lbl_1_bss_8E578, name_entry_format, lbl_1_rodata_9988);
                } else {
                    sprintf(lbl_1_bss_8E578, name_entry_format, lbl_1_rodata_9994);
                }
#endif
            }
            fn_1_14CEB8((u8 *)lbl_1_bss_8E578);
            OSReport(name_entry_dec_format, lbl_1_bss_8E578);
            strncpy((char *)(lbl_1_bss_25CD0[0] + lbl_1_bss_8E590 * 32 + 8), lbl_1_bss_8E578, 16);
            fn_1_155FB4(lbl_1_bss_8E578);
            return;
        }
        lbl_1_bss_8E564++;
        if (lbl_1_bss_8E564 > 8) {
            lbl_1_bss_8E564 = 8;
        }
        strncpy(&lbl_1_bss_8E578[lbl_1_bss_8E564 * 2], lbl_1_bss_8E568, 2);
    } else if ((buttons >> 9) & 1) {
        fn_1_A2DC4(0xA9011000);
        if (lbl_1_bss_8E564 > 0) {
            strncpy(&lbl_1_bss_8E578[lbl_1_bss_8E564 * 2], blank, 2);
            lbl_1_bss_8E574 = 0;
            lbl_1_bss_8E564--;
            for (i = 0; i < lbl_1_bss_8E56C; i++) {
                if (strncmp(&lbl_1_bss_8E578[lbl_1_bss_8E564 * 2], &lbl_1_bss_8E568[i * 2], 2) == 0) {
                    lbl_1_bss_8E574 = i;
                }
            }
        }
    } else if (((bits10 = lbl_1_bss_9F8[0].repeat.buttons) & 1) || ((bits12 = lbl_1_bss_9F8[0].repeat.analog) & 1) ||
               ((bits10 >> 1) & 1) || ((bits12 >> 1) & 1)) {
        fn_1_A2DC4(0xA9011300);
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 0)) {
            lbl_1_bss_8E574--;
        } else if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 1)) {
            lbl_1_bss_8E574++;
        }
        lbl_1_bss_8E574 = (lbl_1_bss_8E574 + lbl_1_bss_8E56C) % lbl_1_bss_8E56C;
    } else if ((buttons >> 10) & 1) {
        fn_1_A2DC4(0xA9011300);
        lbl_1_bss_8E574 = 0;
        lbl_1_bss_8E570++;
#if VERSION == VERSION_USA
        lbl_1_bss_8E570 = (lbl_1_bss_8E570 + name_page_count) % name_page_count;
        if ((s32)lbl_801A66B4 == 5) {
            lbl_1_bss_8E568 = name_pages_japanese[lbl_1_bss_8E570].text;
            lbl_1_bss_8E56C = name_pages_japanese[lbl_1_bss_8E570].count;
        } else {
            lbl_1_bss_8E568 = name_pages_english.page[lbl_1_bss_8E570].text;
            lbl_1_bss_8E56C = name_pages_english.page[lbl_1_bss_8E570].count;
        }
#elif VERSION == VERSION_PAL
        lbl_1_bss_8E570 = (lbl_1_bss_8E570 + name_page_count) % name_page_count;
        switch ((s32)lbl_801A66B4) {
        case 0:
        default:
            lbl_1_bss_8E568 = name_pages_english.page[lbl_1_bss_8E570].text;
            lbl_1_bss_8E56C = name_pages_english.page[lbl_1_bss_8E570].count;
            break;
        case 1:
            lbl_1_bss_8E568 = name_pages_german.page[lbl_1_bss_8E570].text;
            lbl_1_bss_8E56C = name_pages_german.page[lbl_1_bss_8E570].count;
            break;
        case 2:
            lbl_1_bss_8E568 = name_pages_french.page[lbl_1_bss_8E570].text;
            lbl_1_bss_8E56C = name_pages_french.page[lbl_1_bss_8E570].count;
            break;
        case 3:
            lbl_1_bss_8E568 = name_pages_spanish.page[lbl_1_bss_8E570].text;
            lbl_1_bss_8E56C = name_pages_spanish.page[lbl_1_bss_8E570].count;
            break;
        case 4:
            lbl_1_bss_8E568 = name_pages_italian.page[lbl_1_bss_8E570].text;
            lbl_1_bss_8E56C = name_pages_italian.page[lbl_1_bss_8E570].count;
            break;
        }
#else
        lbl_1_bss_8E570 = (lbl_1_bss_8E570 + (s32)name_page_count) % (s32)name_page_count;
        lbl_1_bss_8E568 = name_pages_japanese[lbl_1_bss_8E570].text;
        lbl_1_bss_8E56C = name_pages_japanese[lbl_1_bss_8E570].count;
#endif
    }
    if (lbl_1_bss_8E564 == 8) {
        lbl_1_bss_8E594 = 1;
        lbl_1_bss_8E574 = lbl_1_bss_8E56C - 1;
    } else {
        lbl_1_bss_8E594 = 0;
    }
    strncpy(&lbl_1_bss_8E578[lbl_1_bss_8E564 * 2], &lbl_1_bss_8E568[lbl_1_bss_8E574 * 2], 2);
    strncpy((char *)(lbl_1_bss_25CD0[0] + lbl_1_bss_8E590 * 32 + 8), lbl_1_bss_8E578, 16);
    fn_1_155FB4(lbl_1_bss_8E578);
}

/* clears *flag unless the Shift-JIS character at s is the full-width form of the ASCII character c */
static inline void filter_ascii(u8 *flag, const char *s, u8 c) {
    u8 upper;
    u8 lower;

    if (c < 0x40) {
        upper = lower = c + 0x1F; /* digits */
    } else {
        upper = c - 1; /* lower-case letter: full-width upper case */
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
            if (p[0] == lbl_1_data_42CC8[k * 2] && p[1] == lbl_1_data_42CC8[k * 2 + 1]) {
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
            buf[0] = kana_words[k][j * 2];
            buf[1] = kana_words[k][j * 2 + 1];
            kana = strstr(lbl_1_rodata_9828, buf);
            if (kana == NULL) {
                if (!(p[0] == kana_words[k][j * 2] && p[1] == kana_words[k][j * 2 + 1])) {
                    lbl_1_bss_8E598[k] = 0;
                }
            } else {
                kana = kana + (lbl_1_rodata_98D4 - lbl_1_rodata_9828);
                if (!(p[0] == kana_words[k][j * 2] && p[1] == kana_words[k][j * 2 + 1]) &&
                    !(kana[0] == p[0] && kana[1] == p[1])) {
                    lbl_1_bss_8E598[k] = 0;
                }
            }
            if (kana_words[k][j * 2 + 2] == 0 && lbl_1_bss_8E598[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
        /* j-th character of every ASCII NG word still in the running */
        for (k = 0; k < 130; k++) {
            if (lbl_1_bss_8E62C[k] == 0) {
                continue;
            }
            filter_ascii(&lbl_1_bss_8E62C[k], (char *)p, lbl_1_data_43410[k][j]);
            if (lbl_1_data_43410[k][j + 1] == 0 && lbl_1_bss_8E62C[k] != 0) {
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
