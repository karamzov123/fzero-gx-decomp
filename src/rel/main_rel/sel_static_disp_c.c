/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "version.h"
#include "dolphin/types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/rank_entries.h"
#include "game/pad.h"

extern u32 lbl_801A66A0;
extern u32 lbl_801A66A4;
extern s32 lbl_801A66B4;
extern u32 lbl_1_bss_3C04;
extern u16 lbl_1_bss_50EC[10];
extern u8 *lbl_1_bss_25CD0[];
extern u8 lbl_1_bss_718E0[];
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern char *strncpy(char *dst, const char *src, size_t n);
extern int strncmp(const char *a, const char *b, size_t n);
extern size_t strlen(const char *str);
extern char *strstr(const char *str, const char *needle);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void OSReport(const char *format, ...);
extern s32 fn_1_5910(void);
extern void fn_1_320A4(void);
extern void fn_1_3F2A0(void);
extern s32 fn_1_3F864(void);
extern void fn_1_3FF90(void);
extern int fn_1_8623C(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_A2DC4(u32 arg0);
extern void fn_1_A52B0(u8 value);
extern u8 fn_1_B7C00(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern s32 fn_1_F89E4(u8);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern u32 fn_1_149FB4(s32 index);
extern s32 fn_1_1555B0(s32);
extern void fn_1_1556B4(u8 arg0, u8 arg1);
extern s32 fn_1_155F7C(void);
extern s32 fn_1_155F8C(void);
extern void fn_1_155FB4(char *arg);

/* One mode of the standings and name entry display: called when it starts, on every frame, and when it ends. */
typedef struct {
    void (*enter)(void);
    void (*update)(void);
    void (*leave)(void);
    char *name;
} DispMode;

/* One page of the name entry's character grid: two-byte characters and their count. */
typedef struct {
    char *chars;
    s32 count;
} NamePage;

void fn_1_14A1AC(u8 mode);
void fn_1_14A278(void);
void fn_1_14A27C(void);
void fn_1_14A280(void);
void fn_1_14A284(void);
void fn_1_14A328(void);
void fn_1_14A9CC(void);
void fn_1_14AE94(void);
void fn_1_14AED4(void);
void fn_1_14B1B8(void);
void fn_1_14B1BC(void);
void fn_1_14B1FC(void);
void fn_1_14B4FC(void);
void fn_1_14B500(void);
void fn_1_14B62C(void);
void fn_1_14B8F8(void);
void fn_1_14B8FC(void);
void fn_1_14B93C(void);
void fn_1_14BC3C(void);
void fn_1_14BE30(void);
void fn_1_14BED0(void);
void fn_1_14BFB8(void);
void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2);
void fn_1_14C35C(void);
void fn_1_14C6F8(void);
void fn_1_14C7F4(void);
void fn_1_14C7F8(void);
void fn_1_14C864(void);
void fn_1_14C964(void);
void fn_1_14C968(void);
void fn_1_14C9A0(void);
void fn_1_14CA3C(void);
void fn_1_14CA40(void);
void fn_1_14CA44(void);
void fn_1_14CA48(void);
void fn_1_14CA4C(void);
void fn_1_14CAC8(void);
s32 fn_1_14CEB8(u8 *name);

/* Shift-JIS: the hiragana, and the katakana in the same order. */
static const char hiragana[] =
    "\202\240\202\242\202\244\202\246\202\250\202\251\202\253\202\255\202\257\202\261\202\263\202\265"
    "\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\310\202\311\202\312\202\313"
    "\202\314\202\315\202\320\202\323\202\326\202\331\202\334\202\335\202\336\202\337\202\340\202\342"
    "\202\344\202\346\202\347\202\350\202\351\202\352\202\353\202\355\202\356\202\357\202\360\202\361"
    "\202\244\202\252\202\254\202\256\202\260\202\262\202\264\202\266\202\270\202\272\202\274\202\276"
    "\202\300\202\303\202\305\202\307\202\316\202\321\202\324\202\327\202\332\202\317\202\322\202\325"
    "\202\330\202\333\202\237\202\241\202\243\202\245\202\247\202\301\202\341\202\343\202\345\202\354";
static const char katakana[] =
    "\203\101\203\103\203\105\203\107\203\111\203\112\203\114\203\116\203\120\203\122\203\124\203\126"
    "\203\130\203\132\203\134\203\136\203\140\203\143\203\145\203\147\203\151\203\152\203\153\203\154"
    "\203\155\203\156\203\161\203\164\203\167\203\172\203\175\203\176\203\200\203\201\203\202\203\204"
    "\203\206\203\210\203\211\203\212\203\213\203\214\203\215\203\217\203\220\203\221\203\222\203\223"
    "\203\224\203\113\203\115\203\117\203\121\203\123\203\125\203\127\203\131\203\133\203\135\203\137"
    "\203\141\203\144\203\146\203\150\203\157\203\162\203\165\203\170\203\173\203\160\203\163\203\166"
    "\203\171\203\174\203\100\203\102\203\104\203\106\203\110\203\142\203\203\203\205\203\207\203\216";
/* Shift-JIS: three asterisks (not used), "efuzero" in katakana and "F-ZERO". */
const char lbl_1_rodata_9980[] = "\201\226\201\226\201\226";
static const char default_name_japanese[] = "\203\107\203\164\203\133\203\215";
#if VERSION != VERSION_JPN
static const char default_name[] = "\202\145\201\174\202\171\202\144\202\161\202\156";
#endif

/* Names of the cabinet link states. Nothing reads them in this version. */
char *lbl_1_data_42A78[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND", "SETUP",
    "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT", "CHALLENGER",
    "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK", "COURSE", "COURSE_OK",
    "COURSE_DATA", "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST",
    "LINKWAIT", "LINKWAITOK", "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK",
    "COURSEVIEW", "COURSEVIEW_OK", "LINKREQ", "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR",
};

/* The modes by number (lbl_1_bss_8E51D). */
DispMode lbl_1_data_42B94[11] = {
    { fn_1_14A284, fn_1_14A328, fn_1_14A9CC, "time" },
    { fn_1_14AE94, fn_1_14AED4, fn_1_14B1B8, "gp_rank" },
    { fn_1_14B1BC, fn_1_14B1FC, fn_1_14B4FC, "gp_total" },
    { fn_1_14B500, fn_1_14B62C, fn_1_14B8F8, "vs_rank" },
    { fn_1_14B8FC, fn_1_14B93C, fn_1_14BC3C, "vs_total" },
    { fn_1_14BE30, fn_1_14BED0, fn_1_14BFB8, "tm_rank" },
    { fn_1_14C35C, fn_1_14C6F8, fn_1_14C7F4, "tm_input" },
    { fn_1_14C7F8, fn_1_14C864, fn_1_14C964, "practice" },
    { fn_1_14C968, fn_1_14C9A0, fn_1_14CA3C, "to_menu" },
    { fn_1_14CA40, fn_1_14CA44, fn_1_14CA48, "mission" },
    { fn_1_14A278, fn_1_14A27C, fn_1_14A280, "none" },
};

/* The name entry's characters, in Shift-JIS. The last two of a page are its space and end marks. */
static char japanese_letters[] =
    "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153"
    "\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167"
    "\202\170\202\171\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212"
    "\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226"
    "\202\227\202\230\202\231\202\232\202\117\202\120\202\121\202\122\202\123\202\124\202\125\202\126"
    "\202\127\202\130\201\347\201\350";
static char japanese_symbols[] =
    "\201\101\201\102\201\114\201\115\201\105\201\103\201\104\201\106\201\107\201\110\201\111\201\173"
    "\201\174\201\136\201\201\201\203\201\204\201\117\201\121\201\140\201\142\201\165\201\166\201\151"
    "\201\152\201\157\201\160\201\155\201\156\201\217\201\220\201\223\201\224\201\225\201\226\201\227"
    "\201\347\201\350";
static char japanese_hiragana[] =
    "\202\240\202\242\202\244\202\246\202\250\202\251\202\253\202\255\202\257\202\261\202\263\202\265"
    "\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\310\202\311\202\312\202\313"
    "\202\314\202\315\202\320\202\323\202\326\202\331\202\334\202\335\202\336\202\337\202\340\202\342"
    "\202\344\202\346\202\347\202\350\202\351\202\352\202\353\202\355\202\356\202\357\202\360\202\361"
    "\202\252\202\254\202\256\202\260\202\262\202\264\202\266\202\270\202\272\202\274\202\276\202\300"
    "\202\303\202\305\202\307\202\316\202\321\202\324\202\327\202\332\202\317\202\322\202\325\202\330"
    "\202\333\202\237\202\241\202\243\202\245\202\247\202\301\202\341\202\343\202\345\202\354\201\347"
    "\201\350";
static char japanese_katakana[] =
    "\203\101\203\103\203\105\203\107\203\111\203\112\203\114\203\116\203\120\203\122\203\124\203\126"
    "\203\130\203\132\203\134\203\136\203\140\203\143\203\145\203\147\203\151\203\152\203\153\203\154"
    "\203\155\203\156\203\161\203\164\202\326\203\172\203\175\203\176\203\200\203\201\203\202\203\204"
    "\203\206\203\210\203\211\203\212\203\213\203\214\203\215\203\217\203\220\203\221\203\222\203\223"
    "\203\224\203\113\203\115\203\117\203\121\203\123\203\125\203\127\203\131\203\133\203\135\203\137"
    "\203\141\203\144\203\146\203\150\203\157\203\162\203\165\202\327\203\173\203\160\203\163\203\166"
    "\202\330\203\174\203\100\203\102\203\104\203\106\203\110\203\225\203\226\203\142\203\203\203\205"
    "\203\207\203\216\201\347\201\350";
#if VERSION == VERSION_USA
static char wide_upper[] =
    "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153"
    "\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167"
    "\202\170\202\171\201\347\201\350";
static char wide_lower[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\201\347\201\350";
static char wide_symbols[] =
    "\201\103\201\104\201\110\201\111\201\173\201\174\201\136\201\137\201\201\201\203\201\204\201\106"
    "\201\107\201\114\201\115\201\117\201\121\201\142\201\151\201\152\201\155\201\156\201\157\201\160"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201\350";
static char wide_digits[] =
    "\202\117\202\120\202\121\202\122\202\123\202\124\202\125\202\126\202\127\202\130\201\347\201\350";
/* the single-byte characters that the full-width ones stand for, in the same order */
static u8 ascii_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ  ";
static u8 ascii_lower[] = "abcdefghijklmnopqrstuvwxyz  ";
static u8 ascii_symbols[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
static u8 ascii_digits[] = "0123456789  ";
#elif VERSION == VERSION_PAL
/* Each language has its letters as Shift-JIS full-width characters and as the single-byte characters they stand
 * for, in the same order. */
static char english_wide_upper[] =
    "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153"
    "\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167"
    "\202\170\202\171\201\347\201\350";
static char english_wide_lower[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\201\347\201\350";
static u8 english_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ  ";
static u8 english_lower[] = "abcdefghijklmnopqrstuvwxyz  ";
static char german_wide_upper[] =
    "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153"
    "\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167"
    "\202\170\202\171\206\304\206\326\206\334\201\347\201\350";
static char german_wide_lower[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\337\206\344\206\366\206\374\201\347\201\350";
static u8 german_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC4\xD6\xDC  ";
static u8 german_lower[] = "abcdefghijklmnopqrstuvwxyz\xDF\xE4\xF6\xFC  ";
static char french_wide_upper[] =
    "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153"
    "\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167"
    "\202\170\202\171\206\302\206\300\206\304\206\307\206\311\206\310\206\312\206\313\206\316\206\317"
    "\206\324\206\275\206\326\206\331\206\333\206\334\201\347\201\350";
static char french_wide_lower[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\342\206\340\206\344\206\347\206\351\206\350\206\352\206\353\206\356\206\357"
    "\206\364\206\276\206\366\206\371\206\373\206\374\201\347\201\350";
static u8 french_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC2\xC0\xC4\xC7\xC9\xC8\xCA\xCB\xCE\xCF\xD4\xBD\xD6\xD9\xDB\xDC  ";
static u8 french_lower[] = "abcdefghijklmnopqrstuvwxyz\xE2\xE0\xE4\xE7\xE9\xE8\xEA\xEB\xEE\xEF\xF4\xBE\xF6\xF9\xFB\xFC  ";
static char spanish_wide_upper[] =
    "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153"
    "\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167"
    "\202\170\202\171\206\301\206\311\206\315\206\321\206\323\206\332\206\334\201\347\201\350";
static char spanish_wide_lower[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\341\206\351\206\355\206\361\206\363\206\372\206\374\201\347\201\350";
static u8 spanish_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC1\xC9\xCD\xD1\xD3\xDA\xDC  ";
static u8 spanish_lower[] = "abcdefghijklmnopqrstuvwxyz\xE1\xE9\xED\xF1\xF3\xFA\xFC  ";
static char italian_wide_upper[] =
    "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153"
    "\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167"
    "\202\170\202\171\206\300\206\310\206\311\206\314\206\322\206\331\201\347\201\350";
static char italian_wide_lower[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\340\206\350\206\351\206\354\206\362\206\371\201\347\201\350";
static u8 italian_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC0\xC8\xC9\xCC\xD2\xD9  ";
static u8 italian_lower[] = "abcdefghijklmnopqrstuvwxyz\xE0\xE8\xE9\xEC\xF2\xF9  ";
static char wide_symbols[] =
    "\201\103\201\104\201\110\201\111\201\173\201\174\201\136\201\137\201\201\201\203\201\204\201\106"
    "\201\107\201\114\201\115\201\117\201\121\201\142\201\151\201\152\201\155\201\156\201\157\201\160"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\100";
static char wide_digits[] =
    "\202\117\202\120\202\121\202\122\202\123\202\124\202\125\202\126\202\127\202\130";
static u8 ascii_symbols[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
static u8 ascii_digits[] = "0123456789";
#endif

static NamePage japanese_pages[4] = {
    { japanese_letters, sizeof(japanese_letters) / 2 },
    { japanese_symbols, sizeof(japanese_symbols) / 2 },
    { japanese_hiragana, sizeof(japanese_hiragana) / 2 },
    { japanese_katakana, sizeof(japanese_katakana) / 2 },
};
static s32 page_count = 4;
#if VERSION == VERSION_USA
static NamePage english_pages[4] = {
    { wide_upper, sizeof(wide_upper) / 2 },
    { wide_lower, sizeof(wide_lower) / 2 },
    { wide_symbols, sizeof(wide_symbols) / 2 },
    { wide_digits, sizeof(wide_digits) / 2 },
};
s32 lbl_1_data_43008 = 4;
#elif VERSION == VERSION_PAL
static NamePage english_pages[4] = {
    { english_wide_upper, sizeof(english_wide_upper) / 2 },
    { english_wide_lower, sizeof(english_wide_lower) / 2 },
    { wide_symbols, sizeof(wide_symbols) / 2 },
    { wide_digits, sizeof(wide_digits) / 2 },
};
s32 english_page_count = 4;
static NamePage german_pages[4] = {
    { german_wide_upper, sizeof(german_wide_upper) / 2 },
    { german_wide_lower, sizeof(german_wide_lower) / 2 },
    { wide_symbols, sizeof(wide_symbols) / 2 },
    { wide_digits, sizeof(wide_digits) / 2 },
};
s32 german_page_count = 4;
static NamePage french_pages[4] = {
    { french_wide_upper, sizeof(french_wide_upper) / 2 },
    { french_wide_lower, sizeof(french_wide_lower) / 2 },
    { wide_symbols, sizeof(wide_symbols) / 2 },
    { wide_digits, sizeof(wide_digits) / 2 },
};
s32 french_page_count = 4;
static NamePage spanish_pages[4] = {
    { spanish_wide_upper, sizeof(spanish_wide_upper) / 2 },
    { spanish_wide_lower, sizeof(spanish_wide_lower) / 2 },
    { wide_symbols, sizeof(wide_symbols) / 2 },
    { wide_digits, sizeof(wide_digits) / 2 },
};
s32 spanish_page_count = 4;
static NamePage italian_pages[4] = {
    { italian_wide_upper, sizeof(italian_wide_upper) / 2 },
    { italian_wide_lower, sizeof(italian_wide_lower) / 2 },
    { wide_symbols, sizeof(wide_symbols) / 2 },
    { wide_digits, sizeof(wide_digits) / 2 },
};
s32 italian_page_count = 4;
#endif

s32 lbl_1_bss_8E518 = 0;
#if VERSION == VERSION_PAL
/* the letters of the current language */
static char *wide_upper = NULL;
static char *wide_lower = NULL;
static u8 *ascii_upper = NULL;
static u8 *ascii_lower = NULL;
#endif
u8 lbl_1_bss_8E51C = 0;
u8 lbl_1_bss_8E51D = 0;
s32 lbl_1_bss_8E520 = 0;
u8 lbl_1_bss_8E524 = 0;
u32 lbl_1_bss_8E528 = 0;
u8 lbl_1_bss_8E52C = 0;
f32 lbl_1_bss_8E530 = 0;
f32 lbl_1_bss_8E534 = 0;
s32 lbl_1_bss_8E538 = 0;
s32 lbl_1_bss_8E53C = 0;
s32 lbl_1_bss_8E540 = 0;
s32 lbl_1_bss_8E544 = 0;
u8 lbl_1_bss_8E548 = 0;
f32 lbl_1_bss_8E54C = 0;
u8 lbl_1_bss_8E550 = 0;
u32 lbl_1_bss_8E554 = 0;
u8 lbl_1_bss_8E558 = 0;
u8 lbl_1_bss_8E559 = 0;
u32 lbl_1_bss_8E55C = 0;
u32 lbl_1_bss_8E560 = 0;
s32 lbl_1_bss_8E564 = 0;    /* name entry: the cursor's place in the name */
char *lbl_1_bss_8E568 = 0;  /* the page's characters, and their count */
s32 lbl_1_bss_8E56C = 0;
s32 lbl_1_bss_8E570 = 0;    /* the page, and the character chosen on it */
s32 lbl_1_bss_8E574 = 0;
char lbl_1_bss_8E578[0x13]; /* the name */
s32 lbl_1_bss_8E58C;
s32 lbl_1_bss_8E590;
u8 lbl_1_bss_8E594;
u8 lbl_1_bss_8E598[145];
u8 lbl_1_bss_8E62C[130];

#if VERSION == VERSION_USA
/* Full-width form of a single-byte character, or NULL. */
static char *to_wide(u8 c) {
    u32 i;

    for (i = 0; i < sizeof(ascii_upper); i++) {
        if (c == ascii_upper[i]) {
            return &wide_upper[i * 2];
        }
    }
    for (i = 0; i < sizeof(ascii_lower); i++) {
        if (c == ascii_lower[i]) {
            return &wide_lower[i * 2];
        }
    }
    for (i = 0; i < sizeof(ascii_symbols); i++) {
        if (c == ascii_symbols[i]) {
            return &wide_symbols[i * 2];
        }
    }
    for (i = 0; i < sizeof(ascii_digits); i++) {
        if (c == ascii_digits[i]) {
            return &wide_digits[i * 2];
        }
    }
    return NULL;
}
#elif VERSION == VERSION_PAL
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
            return &wide_upper[i * 2];
        }
    }
    for (i = 0; i < lower_count; i++) {
        if (*c == ascii_lower[i]) {
            return &wide_lower[i * 2];
        }
    }
    for (i = 0; i < (s32)sizeof(ascii_symbols); i++) {
        if (*c == ascii_symbols[i]) {
            return &wide_symbols[i * 2];
        }
    }
    for (i = 0; i < (s32)sizeof(ascii_digits); i++) {
        if (*c == ascii_digits[i]) {
            return &wide_digits[i * 2];
        }
    }
    return NULL;
}
#endif

/* fzgx:begin fn_1_14A00C */
void fn_1_14A00C(void) {
    lbl_1_bss_8E520 = 1;
    lbl_1_bss_8E524 = 0xFF;
}
/* fzgx:end fn_1_14A00C */

/* fzgx:begin GameResultCtrl */
void GameResultCtrl(void) {
    s32 flag = 1;

    if ((lbl_1_bss_3C30.unk_0 & 0x8) == 0 && (lbl_1_bss_3C30.unk_0 & 0x1000) != 0) {
        if (lbl_1_bss_38200 != 0) {
            flag = 0;
        } else {
            s32 i;

            for (i = 0; i < lbl_1_bss_3C30.unk_8; i++) {
                if (lbl_1_bss_50EC[i] != 0) {
                    flag = 0;
                    break;
                }
            }
        }

        if (lbl_1_bss_8E524 != lbl_1_bss_8E51D) {
            if (lbl_1_bss_8E524 != 0xFF) {
                lbl_1_data_42B94[lbl_1_bss_8E524].leave();
            }
            lbl_1_bss_8E524 = lbl_1_bss_8E51D;
            lbl_1_bss_8E528 = lbl_801A66A4;
            lbl_1_data_42B94[lbl_1_bss_8E51D].enter();
        }

        fn_1_14A1AC(lbl_1_bss_8E51D);

        if (flag != 0) {
            lbl_1_data_42B94[lbl_1_bss_8E51D].update();
            if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 4)) {
                lbl_1_bss_8E52C ^= 1;
            }
        }
    }
}
/* fzgx:end GameResultCtrl */

/* fzgx:begin fn_1_14A17C */
// Reset the static display state to its initial values.
void fn_1_14A17C(void) {
    lbl_1_bss_8E538 = 0;
    lbl_1_bss_8E530 = 0.0f;
    lbl_1_bss_8E534 = 0.0f;
    lbl_1_bss_8E53C = 0;
    lbl_1_bss_8E540 = 0;
    lbl_1_bss_8E544 = 0;
}
/* fzgx:end fn_1_14A17C */

/* fzgx:begin fn_1_14A1AC */
/* Rows on one page of a mode's list. */
void fn_1_14A1AC(u8 mode) {
    if (lbl_1_bss_960 == 1) {
        lbl_1_bss_8E548 = 4;
        return;
    }

    switch (mode) {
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
void fn_1_14A284(void) {
    s32 index;
    s32 value;

    index = fn_1_5910();
    fn_1_149FB4(index);
    if (fn_1_3F864() != 0) {
        if (lbl_1_bss_3C30.unk_5 == 2) {
            value = fn_1_149FB4(index);
            if (value + 1 > 30 ? 0 : value + 1 >= 1) {
                fn_1_A52B0(value + 1);
            }
        } else {
            fn_1_A2D84(0xA9071F00);
        }
    }
}
/* fzgx:end fn_1_14A284 */

/* fzgx:begin fn_1_14A328 */
/* Entries of the list on show. */
#define LIST_COUNT() (lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9)

/* One racer's record for the race, and for the series. */
#define RACER(n) ((u8 *)&lbl_1_bss_3C30 + (n) * 0xA0)

/* REVIEW NOTE: the five functions below are inferred. Their code stands written out, the same each time, wherever a
 * list is opened, and the file's constants come in the order that scroll_to_place, then jump_to_place, gives. */
static void change_mode(u8 mode) {
    lbl_1_bss_8E51D = mode;
    lbl_1_bss_8E51C = 0;
    fn_1_14A1AC(mode);
}

/* Aim for the player's place, in the race or in the series, and start from the far end of the list. */
static void scroll_to_place(s32 series) {
    f32 *pos;
    s32 *target;

    if (series) {
        pos = &lbl_1_bss_8E534;
        target = &lbl_1_bss_8E53C;
        fn_1_3F2A0();
        lbl_1_bss_8E53C = RACER(fn_1_8623C())[0xDC];
        lbl_1_bss_8E53C -= lbl_1_bss_8E548 / 2 - 1;
    } else {
        pos = &lbl_1_bss_8E530;
        target = &lbl_1_bss_8E538;
        lbl_1_bss_8E538 = RACER(fn_1_8623C())[lbl_1_bss_3C30.unk_A7 + 0xE2];
        lbl_1_bss_8E538 -= lbl_1_bss_8E548 / 2 - 1;
    }
    if (*target < 0) {
        *target = 0;
    } else if (*target >= LIST_COUNT() - lbl_1_bss_8E548) {
        *target = LIST_COUNT() - lbl_1_bss_8E548;
    }
    *pos = (f32)LIST_COUNT() - (f32)lbl_1_bss_8E548;
}

/* Show the player's place at once. */
static void jump_to_place(s32 series) {
    f32 *pos;
    s32 *target;

    if (series) {
        pos = &lbl_1_bss_8E534;
        target = &lbl_1_bss_8E53C;
        fn_1_3F2A0();
        lbl_1_bss_8E53C = RACER(fn_1_8623C())[0xDC];
        lbl_1_bss_8E53C -= lbl_1_bss_8E548 / 2 - 1;
    } else {
        pos = &lbl_1_bss_8E530;
        target = &lbl_1_bss_8E538;
        lbl_1_bss_8E538 = RACER(fn_1_8623C())[lbl_1_bss_3C30.unk_A7 + 0xE2];
        lbl_1_bss_8E538 -= lbl_1_bss_8E548 / 2 - 1;
    }
    if (*target < 0) {
        *target = 0;
    } else if (*target >= lbl_1_bss_3C30.unk_9 - lbl_1_bss_8E548) {
        *target = lbl_1_bss_3C30.unk_9 - lbl_1_bss_8E548;
    }
    *pos = *target;
}

/* Open a list of the race's places. */
static void open_race_places(u8 mode) {
    change_mode(mode);
    if (lbl_1_bss_8E540 != 0) {
        jump_to_place(0);
    } else {
        scroll_to_place(0);
    }
}

/* Open a list of the series' places. */
static void open_series_places(u8 mode) {
    change_mode(mode);
    if (lbl_1_bss_8E544 != 0) {
        jump_to_place(1);
    } else {
        scroll_to_place(1);
    }
}

void fn_1_14A328(void) {
    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    if (!PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8)) {
        return;
    }
    if ((lbl_1_bss_3C30.unk_0 & 0x4000000) != 0) {
        if (lbl_1_bss_3C30.unk_9 >= 2) {
            open_race_places(7);
        } else {
            lbl_1_bss_8E51D = 8;
        }
    } else {
        switch (lbl_1_bss_3C30.unk_5) {
        case 1:
            open_race_places(1);
            break;
        case 2:
            lbl_1_bss_8E51D = 6;
            break;
        case 0:
        case 6:
            open_race_places(3);
            break;
        default:
            lbl_1_bss_8E51D = 8;
            break;
        }
    }
}
/* fzgx:end fn_1_14A328 */

/* fzgx:begin fn_1_14A9CC */
// fn_1_14A9CC: empty in retail (single blr).
void fn_1_14A9CC(void) {
}
/* fzgx:end fn_1_14A9CC */

/* fzgx:begin fn_1_14A9D0 */
void fn_1_14A9D0(u8 count, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5)
{
    f32 *pos;
    s32 *target;
    s32 n;
    u32 elapsed;
    f32 x;
    f32 k;
    f32 step;
    s32 near;

    lbl_1_bss_8E550 = count;
    lbl_1_bss_8E554 = arg3;
    if (arg5 != 0) {
        pos = &lbl_1_bss_8E534;
        target = &lbl_1_bss_8E53C;
    } else {
        pos = &lbl_1_bss_8E530;
        target = &lbl_1_bss_8E538;
    }
    if ((lbl_801A66A4 - lbl_1_bss_8E528) > arg3) {
        if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 3)) {
            n = *target;
            if (n > 0) {
                *target = n - 1;
                fn_1_A2D84(0xA9010400U);
            }
        } else if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[0].repeat.analog, 2)) {
            n = *target;
            if (n < (lbl_1_bss_8E550 - lbl_1_bss_8E548)) {
                *target = n + 1;
                fn_1_A2D84(0xA9010400U);
            }
        }
    }
    elapsed = lbl_801A66A4 - lbl_1_bss_8E528;
    if (elapsed > arg2) {
        if (elapsed >= lbl_1_bss_8E554) {
            *pos += 0.2f * (*target - *pos);
            *pos = (((*pos) < (0.0f)) ? (0.0f) : (((*pos) > (((f32)(lbl_1_bss_8E550 - lbl_1_bss_8E548)))) ? (((f32)(lbl_1_bss_8E550 - lbl_1_bss_8E548))) : (*pos)));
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
        *pos = (((x) < (0.0f)) ? (0.0f) : (((x) > (((f32)(lbl_1_bss_8E550 - lbl_1_bss_8E548)))) ? (((f32)(lbl_1_bss_8E550 - lbl_1_bss_8E548))) : (x)));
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
            lbl_1_bss_8E528 = lbl_801A66A4 - elapsed;
        }
    }
done:
    if (arg4 != 0) {
        return;
    }
}
/* fzgx:end fn_1_14A9D0 */

/* fzgx:begin fn_1_14AE94 */
void fn_1_14AE94(void) {
    if (lbl_1_bss_8E540 != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 0xbe;
    }
    if (lbl_1_bss_8E540 == 0) {
        lbl_1_bss_8E540 = 1;
    }
}
/* fzgx:end fn_1_14AE94 */

/* fzgx:begin fn_1_14AED4 */
void fn_1_14AED4(void) {
    fn_1_14A9D0(LIST_COUNT(), 1, 30, 180, 1, 0);
    if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8) && !PAD_BIT(lbl_1_bss_D58.unk_8, 12)) {
        if (lbl_801A66A4 - lbl_1_bss_8E528 >= 195) {
            open_series_places(2);
            fn_1_A2D84(0xA9010400);
        } else {
            fn_1_14CA4C();
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)) {
        lbl_1_bss_8E51D = 0;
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
void fn_1_14B1FC(void) {
    fn_1_3F2A0();
    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    fn_1_14A9D0(LIST_COUNT(), 1, 30, 180, 0, 1);
    if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8) && !PAD_BIT(lbl_1_bss_D58.unk_8, 12)) {
        if (lbl_801A66A4 - lbl_1_bss_8E528 >= 195) {
            lbl_1_bss_8E51D = 8;
            fn_1_A2D84(0xA9010400);
        } else {
            fn_1_14CA4C();
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)) {
        open_race_places(1);
        fn_1_A2D84(0xA9010400);
    }
}
/* fzgx:end fn_1_14B1FC */

/* fzgx:begin fn_1_14B4FC */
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
void fn_1_14B62C(void) {
    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    fn_1_14A9D0(LIST_COUNT(), 1, 30, 180, 1, 0);
    if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8) && !PAD_BIT(lbl_1_bss_D58.unk_8, 12)) {
        if (lbl_801A66A4 - lbl_1_bss_8E528 >= 195) {
            open_series_places(4);
            fn_1_A2D84(0xA9010400);
        } else {
            fn_1_14CA4C();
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
void fn_1_14B93C(void) {
    fn_1_3F2A0();
    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    fn_1_14A9D0(LIST_COUNT(), 1, 30, 180, 0, 1);
    if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 8) && !PAD_BIT(lbl_1_bss_D58.unk_8, 12)) {
        if (lbl_801A66A4 - lbl_1_bss_8E528 >= 195) {
            lbl_1_bss_8E51D = 8;
            fn_1_A2D84(0xA9010400);
        } else {
            fn_1_14CA4C();
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 9)) {
        open_race_places(3);
        fn_1_A2D84(0xA9010400);
    }
}
/* fzgx:end fn_1_14B93C */

/* fzgx:begin fn_1_14BC3C */
// fn_1_14BC3C: empty in retail (single blr).
void fn_1_14BC3C(void) {
}
/* fzgx:end fn_1_14BC3C */

/* fzgx:begin fn_1_14BC40 */
#define CLAMP(x, low, high) ((x) < (low) ? (low) : (x) > (high) ? (high) : (x))

void fn_1_14BC40(void) {
    lbl_1_bss_8E538 = 0;
    lbl_1_bss_8E538 -= lbl_1_bss_8E548 / 2 - 1;
    lbl_1_bss_8E538 = CLAMP(lbl_1_bss_8E538, 0, 10 - lbl_1_bss_8E548);
    lbl_1_bss_8E530 = 0.0f;
    lbl_1_bss_8E528 = lbl_801A66A4;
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

/* fzgx:begin fn_1_14BD94 */
void fn_1_14BD94(const u8 *arg0) {
    lbl_1_bss_8E538 = 0;
    lbl_1_bss_8E538 -= lbl_1_bss_8E548 / 2 - 1;
    lbl_1_bss_8E538 = CLAMP(lbl_1_bss_8E538, 0, 10 - lbl_1_bss_8E548);
    lbl_1_bss_8E530 = 0.0f;
    fn_1_1555B0(*arg0);
    fn_1_1556B4(lbl_1_bss_8E558, lbl_1_bss_8E559);
    lbl_1_bss_8E518 = 0;
    lbl_1_bss_8E528 = lbl_801A66A4;
}
/* fzgx:end fn_1_14BD94 */

/* fzgx:begin fn_1_14BE30 */
void fn_1_14BE30(void) {
    lbl_1_bss_8E558 = 42;
    lbl_1_bss_8E559 = 0;
    fn_1_1556B4(42, 0);
    lbl_1_bss_8E528 = lbl_801A66A4;
    if (lbl_1_bss_960 == 2) {
        fn_1_A2D84(0xA9072000);
    }
    if (lbl_1_bss_8E540 != 0) {
        lbl_1_bss_8E528 = lbl_801A66A4 - 190;
    }
    if (lbl_1_bss_8E540 == 0) {
        lbl_1_bss_8E540 = 1;
    }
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

/* fzgx:begin fn_1_14BFD8 */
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
    GamePadWord *pressed;

    blocked = PAD_BIT(lbl_1_bss_9F8[port].held.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[port].held.analog, 3) || PAD_BIT(lbl_1_bss_9F8[port].held.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[port].held.analog, 2);
    /* WARNING: compiler-diff device, not original code: 18 rows without it. Read as an array of pads that
     * starts at the first pad's pressed word, the pointer is worked out before the repeat word is read, as in
     * retail. The address is the same as &lbl_1_bss_9F8[port].pressed, but that plain spelling leaves 166 rows
     * (GC/2.5), a GamePad pointer for all the reads 266, and one pointer each for the repeat and pressed words
     * 274. What retail does: `blocked` reads the held words through the array index (lhzx), then the base is
     * materialised again and one add gives the pad's address, which serves the first repeat.buttons read (offset
     * 16), a pointer to the repeat word (add 16, used for the `right` read of repeat.buttons) and the pressed
     * pointer (add 8), while both repeat.analog reads go through the index again. So the original mixed pointer
     * reads of the buttons halves with indexed reads of the analog halves; the form that does that is not known.
     * Round 5, GC/2.5: with the pointers left unused the `blocked` part already matches (34 rows), so only a live
     * pointer makes the compiler form the pad address once in the first block. 54 combinations of pad, repeat and
     * pressed pointers with index, pad-> and pointer read sites, an inline accessor taking the port, pointers declared
     * or defined at five other places, `(u8 *)lbl + port * 20` (151), `&lbl[0].pressed + port * 5` (153) and a local
     * `pads = lbl` (142) all fail; a separate `s32 idx = port` for the pointers reaches 22 (two mulli). Only a base of
     * lbl + 8 folded into the symbol and indexed with the GamePad stride gives retail's tree. */
    pressed = &((GamePad *)&lbl_1_bss_9F8[0].pressed)[port].held;
    left = (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 0)) && !blocked;
    right = (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 1)) && !blocked;
    confirm = PAD_BIT(pressed->buttons, 10);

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
                lbl_1_bss_8E538 -= lbl_1_bss_8E548 / 2 - 1;
                lbl_1_bss_8E538 = CLAMP(lbl_1_bss_8E538, 0, 10 - lbl_1_bss_8E548);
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
        if (changed != 0 || toggled != 0) {
            fn_1_1556B4(lbl_1_bss_8E558, lbl_1_bss_8E559);
            lbl_1_bss_8E538 = 0;
            lbl_1_bss_8E538 -= lbl_1_bss_8E548 / 2 - 1;
            lbl_1_bss_8E538 = CLAMP(lbl_1_bss_8E538, 0, 10 - lbl_1_bss_8E548);
            lbl_1_bss_8E530 = 0.0f;
            lbl_1_bss_8E528 = lbl_801A66A4;
        }
    }
}
/* fzgx:end fn_1_14BFD8 */

/* fzgx:begin fn_1_14C35C */
#if VERSION == VERSION_USA
#define IS_ONE_BYTE(c) ((c) < 0x80)
#define TO_WIDE(src) to_wide(*(src))
#elif VERSION == VERSION_PAL

/* A one-byte character, not the first byte of a two-byte one. The PAL font has accented letters above 0xA0. */
#define IS_ONE_BYTE(c) ((c) < 0x80 || (u8)(c) >= 0xA0)
#define TO_WIDE(src) fn_1_14A87C(src)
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
    if (lbl_801A66B4 == 5) {
        lbl_1_bss_8E568 = japanese_pages[0].chars;
        lbl_1_bss_8E56C = japanese_pages[0].count;
    } else {
        lbl_1_bss_8E568 = english_pages[0].chars;
        lbl_1_bss_8E56C = english_pages[0].count;
    }
#elif VERSION == VERSION_PAL
    switch (lbl_801A66B4) {
    case 0:
    default:
        lbl_1_bss_8E568 = english_pages[0].chars;
        lbl_1_bss_8E56C = english_pages[0].count;
        break;
    case 1:
        lbl_1_bss_8E568 = german_pages[0].chars;
        lbl_1_bss_8E56C = german_pages[0].count;
        break;
    case 2:
        lbl_1_bss_8E568 = french_pages[0].chars;
        lbl_1_bss_8E56C = french_pages[0].count;
        break;
    case 3:
        lbl_1_bss_8E568 = spanish_pages[0].chars;
        lbl_1_bss_8E56C = spanish_pages[0].count;
        break;
    case 4:
        lbl_1_bss_8E568 = italian_pages[0].chars;
        lbl_1_bss_8E56C = italian_pages[0].count;
        break;
    }
#else
    lbl_1_bss_8E568 = japanese_pages[0].chars;
    lbl_1_bss_8E56C = japanese_pages[0].count;
#endif
    lbl_1_bss_8E570 = 0;
    lbl_1_bss_8E574 = lbl_1_bss_8E56C - 1;
    for (i = 0; i < sizeof(lbl_1_bss_8E578); i++) {
        lbl_1_bss_8E578[i] = 0;
    }

    name = (char *)&lbl_1_bss_718E0[0x5522];
    strncpy(lbl_1_bss_8E578, name, strlen(name));
    lbl_1_bss_8E564 = strlen(name) / 2;
#if VERSION != VERSION_JPN
    if (lbl_801A66B4 != 5) {
        lbl_1_bss_8E564 = strlen(name);
        strcpy((char *)buf, lbl_1_bss_8E578);
        src = buf;
        dst = lbl_1_bss_8E578;
        while (*src != 0) {
            u32 c = *src;

            if (IS_ONE_BYTE(c)) {
                wide = TO_WIDE(src);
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
    if (lbl_1_bss_8E520 != 0) {
        if (fn_1_155F7C() != 0) {
            lbl_1_bss_8E520 = 0;
            lbl_1_bss_8E58C = 1;
            lbl_1_bss_8E590 = fn_1_155F8C();
            fn_1_155FB4("");
            lbl_1_bss_3C04 = 0x744;
            value = lbl_1_bss_8E590 - 2 < 0 ? 0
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
/* fzgx:end fn_1_14C35C */

/* fzgx:begin fn_1_14C6F8 */
void fn_1_14C6F8(void) {
    s32 value;

    if ((s32)lbl_1_bss_25BA0.unk_0 != 0) {
        return;
    }
    if (lbl_1_bss_8E58C != 0) {
        fn_1_14CAC8();
        return;
    }
    lbl_1_bss_8E51D = 5;
    value = fn_1_155F8C() - 2 < 0 ? 0
        : fn_1_155F8C() - 2 > 10 - lbl_1_bss_8E548 ? 10 - lbl_1_bss_8E548
        : fn_1_155F8C() - 2;
    lbl_1_bss_8E538 = value;
    if (lbl_1_bss_8E540 != 0) {
        lbl_1_bss_8E530 = value;
    } else {
        lbl_1_bss_8E530 = 10 - lbl_1_bss_8E548;
    }
    lbl_1_bss_3C04 = 0x294;
}
/* fzgx:end fn_1_14C6F8 */

/* fzgx:begin fn_1_14C7F4 */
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
// Arms the display update and refreshes it when the selected value exceeds the current one.
void fn_1_14CA4C(void) {
    if (lbl_1_bss_8E51C != 0) {
        return;
    }

    lbl_1_bss_8E51C = 1;
    if ((lbl_1_bss_8E51D == 4 ? lbl_1_bss_3C30.unk_8 : lbl_1_bss_3C30.unk_9) > lbl_1_bss_8E548) {
        fn_1_A2D84(0xA9010400);
    }
}
/* fzgx:end fn_1_14CA4C */

/* fzgx:begin fn_1_14CAC8 */
void fn_1_14CAC8(void) {
    char blank[2] = {0};
    s32 i;
    u16 bits12;  /* lbl_1_bss_9F8[0].repeat.analog, declared first: retail colours it r3 */
    u16 bits10;  /* lbl_1_bss_9F8[0].repeat.buttons */
    u32 buttons;

    if (PAD_BIT(lbl_1_bss_9F8[0].pressed.buttons, 12)) {  /* fzgx-allow: S2 retail reloads the buttons after this test */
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
                sprintf(lbl_1_bss_8E578, "%s", default_name_japanese);
#else
                if (lbl_801A66B4 == 5) {
                    sprintf(lbl_1_bss_8E578, "%s", default_name_japanese);
                } else {
                    sprintf(lbl_1_bss_8E578, "%s", default_name);
                }
#endif
            }
            fn_1_14CEB8((u8 *)lbl_1_bss_8E578);
            OSReport("name_entry_name DEC: %s\n", lbl_1_bss_8E578);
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
    } else if (((bits10 = lbl_1_bss_9F8[0].repeat.buttons) & 1) || ((bits12 = lbl_1_bss_9F8[0].repeat.analog) & 1) || ((bits10 >> 1) & 1) ||
               ((bits12 >> 1) & 1)) {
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
        lbl_1_bss_8E570 = (lbl_1_bss_8E570 + page_count) % page_count;
        if (lbl_801A66B4 == 5) {
            lbl_1_bss_8E568 = japanese_pages[lbl_1_bss_8E570].chars;
            lbl_1_bss_8E56C = japanese_pages[lbl_1_bss_8E570].count;
        } else {
            lbl_1_bss_8E568 = english_pages[lbl_1_bss_8E570].chars;
            lbl_1_bss_8E56C = english_pages[lbl_1_bss_8E570].count;
        }
#elif VERSION == VERSION_PAL
        lbl_1_bss_8E570 = (lbl_1_bss_8E570 + page_count) % page_count;
        switch (lbl_801A66B4) {
        case 0:
        default:
            lbl_1_bss_8E568 = english_pages[lbl_1_bss_8E570].chars;
            lbl_1_bss_8E56C = english_pages[lbl_1_bss_8E570].count;
            break;
        case 1:
            lbl_1_bss_8E568 = german_pages[lbl_1_bss_8E570].chars;
            lbl_1_bss_8E56C = german_pages[lbl_1_bss_8E570].count;
            break;
        case 2:
            lbl_1_bss_8E568 = french_pages[lbl_1_bss_8E570].chars;
            lbl_1_bss_8E56C = french_pages[lbl_1_bss_8E570].count;
            break;
        case 3:
            lbl_1_bss_8E568 = spanish_pages[lbl_1_bss_8E570].chars;
            lbl_1_bss_8E56C = spanish_pages[lbl_1_bss_8E570].count;
            break;
        case 4:
            lbl_1_bss_8E568 = italian_pages[lbl_1_bss_8E570].chars;
            lbl_1_bss_8E56C = italian_pages[lbl_1_bss_8E570].count;
            break;
        }
#else
        lbl_1_bss_8E570 = (lbl_1_bss_8E570 + page_count) % page_count;
        lbl_1_bss_8E568 = japanese_pages[lbl_1_bss_8E570].chars;
        lbl_1_bss_8E56C = japanese_pages[lbl_1_bss_8E570].count;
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
/* fzgx:end fn_1_14CAC8 */

/* fzgx:begin fn_1_14CEB8 */
/* The name entry refuses these words: in letters, and in Shift-JIS. */
static char *ng_words[130] = {
    "4skin", "69", "anal", "anus", "arse", "arshole", "ass", "baps", "bastard", "beaver", "bellend", "bitch",
    "blojob", "blowjob", "blowme", "bollock", "bollox", "boner", "boobs", "bottom", "bum", "butt", "cack",
    "chinco", "chinko", "chinpo", "clit", "cock", "coon", "crack", "crammit", "crap", "cum", "cunny", "cunt",
    "cuntish", "dick", "dildo", "dirtbox", "dumbwop", "dyke", "fag", "fanny", "felatio", "felchin", "flanges",
    "forskin", "frig", "fuck", "gash", "gay", "gonads", "hardon", "homo", "hooker", "incest", "jerkoff",
    "jew", "jism", "jiz", "kike", "kkk", "knob", "lesbian", "lesbo", "luvplum", "luvpump", "manko", "massdb8",
    "melons", "minge", "mother", "mufdive", "muff", "nigger", "nignog", "nonce", "omanko", "omeko", "oral",
    "pakki", "penis", "pisflap", "pislips", "piss", "ponce", "poof", "prick", "pubes", "pussy", "queer",
    "quim", "rape", "rectum", "retard", "rsole", "rswipe", "scrote", "scrotum", "scumbag", "sex", "shag",
    "shit", "shoveit", "slag", "slappa", "slapper", "slut", "sperm", "spic", "spunk", "stiffy", "suck",
    "tadger", "tits", "tinco", "tinko", "tinpo", "titwank", "titz", "toejob", "toss", "turd", "twat",
    "vagina", "wank", "whore", "willy", "wog", "xx",
};
static char *ng_words_japanese[145] = {
    "\202\240\202\250\202\251\202\361", "\202\240\202\255\202\337",
    "\202\240\202\267\202\331\201\133\202\351", "\202\240\202\267\202\331\202\250\202\351",
    "\202\240\202\273\202\261", "\202\240\202\310\202\351", "\202\240\202\312\202\267",
    "\202\242\202\251\202\255\202\263\202\242", "\202\242\202\255\201\133", "\202\242\202\255\202\244",
    "\202\242\202\264\202\350", "\202\242\202\301\202\255\201\133", "\202\242\202\301\202\255\202\244",
    "\202\242\202\312\202\262\202\353\202\265", "\202\242\202\334\202\347\202\277\202\250",
    "\202\242\202\361\202\257\201\133", "\202\242\202\361\202\257\202\242",
    "\202\242\202\361\202\261\201\133", "\202\242\202\361\202\261\202\244", "\202\242\202\361\202\333",
    "\202\242\202\361\202\340\202\244", "\203\224\202\237\202\254\202\310",
    "\203\224\202\240\202\254\202\310", "\202\244\202\267\202\314\202\353", "\202\244\202\361\202\261",
    "\202\250\202\251\202\267", "\202\250\202\277\202\361\202\277\202\361", "\202\250\202\310\202\311",
    "\202\250\202\310\202\351", "\202\250\202\310\202\330\202\301\202\306",
    "\202\250\202\310\202\330\202\302\202\306", "\202\250\202\334\202\355\202\350",
    "\202\250\202\334\202\361\202\261", "\202\250\202\337\202\261", "\202\250\202\361\202\332\202\244",
    "\202\251\202\275\202\337", "\202\251\202\275\202\355", "\202\252\202\277\202\341\202\337",
    "\202\252\202\334\202\361\202\266\202\351", "\202\252\202\361\202\265\202\341",
    "\202\253\202\361\202\275\202\334", "\202\253\202\277\202\252\202\242",
    "\202\255\202\277\202\305\202\265\202\346", "\202\255\202\277\202\305\202\265\202\353",
    "\202\255\202\277\202\305\202\267\202\351", "\202\255\202\350\202\306\202\350\202\267",
    "\202\255\202\353\202\361\202\332", "\202\255\202\361\202\311",
    "\202\257\202\302\202\314\202\240\202\310", "\202\257\202\306\202\244",
    "\202\261\201\133\202\334\202\361", "\202\261\202\244\202\340\202\361",
    "\202\261\202\250\202\334\202\361", "\202\261\202\251\202\242\202\361", "\202\261\202\266\202\253",
    "\202\261\202\353\202\267", "\202\261\202\361\202\307\201\133\202\336",
    "\202\261\202\361\202\307\202\244\202\336", "\202\261\202\361\202\307\202\250\202\336",
    "\202\262\202\244\202\251\202\361", "\202\264\201\133\202\337\202\361",
    "\202\264\202\240\202\337\202\361", "\202\263\202\361\202\267\202\257",
    "\202\265\202\261\202\265\202\261", "\202\265\202\261\202\351",
    "\202\265\202\341\202\255\202\315\202\277", "\202\266\202\341\202\301\202\325",
    "\202\265\202\310\202\277\202\255", "\202\265\202\341\202\271\202\242",
    "\202\267\202\251\202\306\202\353", "\202\267\202\330\202\351\202\334",
    "\202\270\202\350\202\271\202\361", "\202\271\202\301\202\255\202\267",
    "\202\271\202\302\202\255\202\267", "\202\271\202\336\202\265", "\202\271\202\361\202\270\202\350",
    "\202\271\202\361\202\267\202\242\202\323", "\202\275\202\277\202\361\202\332\202\244",
    "\202\275\202\334\202\253\202\361", "\202\277\202\255\202\321", "\202\277\202\345\202\361",
    "\202\277\202\361\202\251\202\267", "\202\277\202\361\202\260", "\202\277\202\361\202\261",
    "\202\277\202\361\202\277\202\361", "\202\277\202\361\202\316", "\202\277\202\361\202\333",
    "\202\302\202\361\202\332", "\202\304\202\261\202\253", "\202\305\202\251\202\334\202\347",
    "\202\304\202\361\202\251\202\361", "\202\304\202\361\202\332\202\244", "\202\307\202\266\202\361",
    "\202\307\202\340\202\350", "\202\306\202\351\202\261\202\323\202\353",
    "\202\306\202\351\202\261\202\324\202\353", "\202\311\202\252\201\133", "\202\311\202\256\202\353",
    "\202\316\202\242\202\275", "\202\316\202\242\202\324", "\202\317\202\242\202\317\202\361",
    "\202\316\202\251\202\277\202\345\202\361", "\202\315\202\255\202\277",
    "\202\316\202\275\201\133\202\257\202\361", "\202\316\202\275\202\240\202\257\202\361",
    "\202\315\202\350\202\302\202\257", "\202\321\201\133\202\277\202\255",
    "\202\321\202\242\202\277\202\255", "\202\321\202\301\202\261", "\202\320\202\311\202\361",
    "\202\320\202\341\202\255\202\265\202\345\202\244", "\202\323\202\237\202\301\202\255",
    "\202\323\202\237\202\302\202\255", "\202\323\202\240\202\301\202\255",
    "\202\323\202\240\202\302\202\255", "\202\323\202\246\202\347", "\202\323\202\245\202\347",
    "\202\323\202\351\202\277\202\361", "\202\324\202\301\202\261\202\353\202\267",
    "\202\324\202\302\202\261\202\353\202\267", "\202\325\202\301\202\265\201\133",
    "\202\325\202\301\202\265\202\242", "\202\325\202\302\202\265\201\133",
    "\202\325\202\302\202\265\202\242", "\202\324\202\347\202\255", "\202\331\201\133\202\257\201\133",
    "\202\331\201\133\202\257\202\242", "\202\331\202\244\202\257\201\133",
    "\202\331\202\244\202\257\202\242", "\202\333\202\261\202\277\202\361",
    "\202\333\202\350\202\261\202\244", "\202\334\202\275\202\361\202\253", "\202\334\202\342\202\255",
    "\202\334\202\361\202\261", "\202\334\202\361\202\266\202\351", "\202\335\202\302\202\255\202\277",
    "\202\337\202\301\202\251\202\277", "\202\337\202\255\202\347", "\202\340\202\350\202\334\202\361",
    "\202\347\202\324\202\266\202\343\201\133\202\267", "\202\351\202\361\202\330\202\361",
    "\202\352\202\242\202\325", "\202\353\202\361\202\317\202\350", "\202\355\202\254\202\310",
    "\202\355\202\352\202\337",
};

/* clears *flag unless the Shift-JIS character at s is the full-width form of the ASCII character c */
static inline void filter_ascii(u8 *flag, const char *s, u32 c) {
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
            if (p[0] == (u8)japanese_symbols[k * 2] && p[1] == (u8)japanese_symbols[k * 2 + 1]) {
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
            buf[0] = (u8)ng_words_japanese[k][j * 2];
            buf[1] = (u8)ng_words_japanese[k][j * 2 + 1];
            kana = (u8 *)strstr(hiragana, (char *)buf);
            if (kana == NULL) {
                if (!(p[0] == (u8)ng_words_japanese[k][j * 2] && p[1] == (u8)ng_words_japanese[k][j * 2 + 1])) {
                    lbl_1_bss_8E598[k] = 0;
                }
            } else {
                kana = kana + (katakana - hiragana);
                if (!(p[0] == (u8)ng_words_japanese[k][j * 2] && p[1] == (u8)ng_words_japanese[k][j * 2 + 1]) &&
                    !(kana[0] == p[0] && kana[1] == p[1])) {
                    lbl_1_bss_8E598[k] = 0;
                }
            }
            if ((u8)ng_words_japanese[k][j * 2 + 2] == 0 && lbl_1_bss_8E598[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
        /* j-th character of every ASCII NG word still in the running */
        for (k = 0; k < 130; k++) {
            if (lbl_1_bss_8E62C[k] == 0) {
                continue;
            }
            filter_ascii(&lbl_1_bss_8E62C[k], (char *)p, (u8)ng_words[k][j]);
            if ((u8)ng_words[k][j + 1] == 0 && lbl_1_bss_8E62C[k] != 0) {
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
