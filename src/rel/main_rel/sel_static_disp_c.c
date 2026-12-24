/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "game/mode.h"
#include "game/game_progress.h"
#include "game/save_data.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "dolphin/types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/rank_entries.h"
#include "game/pad.h"

#include "game/game_main.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/game_api.h"
#include "game/language.h"


extern u32 game_result_input_frames;
extern u16 game_view_end_timers[4];
extern s32 game_progress_is_course_owned(u8);
extern u32 result_get_rank(s32 index);
extern s32 ranking_load_course(s32);
extern void ranking_filter_and_sort(u8 car_filter, u8 sort_key);
extern s32 ranking_has_new_record(void);
extern s32 ranking_get_new_record_index(void);
extern void ranking_set_new_record_name(char *name);

/* One mode of the standings and name entry display: called when it starts, on every frame, and when it ends. */
typedef struct {
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
    char *name;
} DispMode;

/* One page of the name entry's character grid: two-byte characters and their count. */
typedef struct {
    char *chars;
    s32 count;
} NamePage;

void result_list_set_page_rows(u8 mode);
void result_none_init(void);
void result_none_main(void);
void result_none_exit(void);
void result_time_init(void);
void result_time_main(void);
void result_time_exit(void);
void result_gp_rank_init(void);
void result_gp_rank_main(void);
void result_gp_rank_exit(void);
void result_gp_total_init(void);
void result_gp_total_main(void);
void result_gp_total_exit(void);
void result_vs_rank_init(void);
void result_vs_rank_main(void);
void result_vs_rank_exit(void);
void result_vs_total_init(void);
void result_vs_total_main(void);
void result_vs_total_exit(void);
void result_tm_rank_init(void);
void result_tm_rank_main(void);
void result_tm_rank_exit(void);
void result_ranking_update_input(s16 port, u8 *sel, s32 allow_sort);
void result_tm_input_init(void);
void result_tm_input_main(void);
void result_tm_input_exit(void);
void result_practice_init(void);
void result_practice_main(void);
void result_practice_exit(void);
void result_to_menu_init(void);
void result_to_menu_main(void);
void result_to_menu_exit(void);
void result_mission_init(void);
void result_mission_main(void);
void result_mission_exit(void);
void result_list_speed_up_scroll(void);
void result_update_name_entry(void);
s32 name_entry_censor_name(u8 *name);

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
const char sels_str_asterisks_wide[] = "\201\226\201\226\201\226";
static const char default_name_japanese[] = "\203\107\203\164\203\133\203\215";
#if VERSION != VERSION_JPN
static const char default_name[] = "\202\145\201\174\202\171\202\144\202\161\202\156";
#endif

/* Names of the cabinet link states. Nothing reads them in this version. */
char *sel_static_c_link_state_names[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND", "SETUP",
    "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT", "CHALLENGER",
    "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK", "COURSE", "COURSE_OK",
    "COURSE_DATA", "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG", "CONFIG_OK", "COUNTERADJUST",
    "LINKWAIT", "LINKWAITOK", "LINKSEL", "LINKDELIVERYSTART", "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK",
    "COURSEVIEW", "COURSEVIEW_OK", "LINKREQ", "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR",
};

/* The modes by number (result_mode). */
DispMode result_modes[11] = {
    { result_time_init, result_time_main, result_time_exit, "time" },
    { result_gp_rank_init, result_gp_rank_main, result_gp_rank_exit, "gp_rank" },
    { result_gp_total_init, result_gp_total_main, result_gp_total_exit, "gp_total" },
    { result_vs_rank_init, result_vs_rank_main, result_vs_rank_exit, "vs_rank" },
    { result_vs_total_init, result_vs_total_main, result_vs_total_exit, "vs_total" },
    { result_tm_rank_init, result_tm_rank_main, result_tm_rank_exit, "tm_rank" },
    { result_tm_input_init, result_tm_input_main, result_tm_input_exit, "tm_input" },
    { result_practice_init, result_practice_main, result_practice_exit, "practice" },
    { result_to_menu_init, result_to_menu_main, result_to_menu_exit, "to_menu" },
    { result_mission_init, result_mission_main, result_mission_exit, "mission" },
    { result_none_init, result_none_main, result_none_exit, "none" },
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
s32 sel_static_disp_unused_s32_four = 4;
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

s32 result_ranking_scroll_page = 0;
#if VERSION == VERSION_PAL
/* the letters of the current language */
static char *wide_upper = NULL;
static char *wide_lower = NULL;
static u8 *ascii_upper = NULL;
static u8 *ascii_lower = NULL;
#endif
u8 result_list_scroll_fast = 0;
u8 result_mode = 0;
s32 result_name_entry_pending = 0;
u8 result_prev_mode = 0;
u32 result_anim_start_frame = 0;
u8 result_show_pilots = 0;
f32 result_list_race_scroll = 0;
f32 result_list_total_scroll = 0;
s32 result_list_race_target = 0;
s32 result_list_total_target = 0;
s32 result_list_race_shown = 0;
s32 result_list_total_shown = 0;
u8 result_page_rows = 0;
f32 result_list_previous_scroll = 0;
u8 result_list_count = 0;
u32 result_list_scroll_end = 0;
u8 result_ranking_car = 0;
u8 result_ranking_sort = 0;
u32 result_ranking_left_time = 0;
u32 result_ranking_right_time = 0;
s32 result_name_entry_cursor = 0;    /* name entry: the cursor's place in the name */
char *result_name_entry_chars = 0;  /* the page's characters, and their count */
s32 result_name_entry_char_count = 0;
s32 result_name_entry_page = 0;    /* the page, and the character chosen on it */
s32 result_name_entry_char = 0;
char name_entry_name[0x13]; /* the name */
s32 result_name_entry_active;
s32 result_name_entry_rank;
u8 result_name_entry_full;
u8 name_entry_japanese_matches[145];
u8 name_entry_ascii_matches[130];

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
char *result_get_wide_char(u8 *c) {
    s32 i;
    s32 upper_count;
    s32 lower_count;

    switch (main_language) {
    case LANGUAGE_ENGLISH:
    default:
        wide_upper = english_wide_upper;
        wide_lower = english_wide_lower;
        ascii_upper = english_upper;
        ascii_lower = english_lower;
        upper_count = sizeof(english_upper);
        lower_count = sizeof(english_lower);
        break;
    case LANGUAGE_GERMAN:
        wide_upper = german_wide_upper;
        wide_lower = german_wide_lower;
        ascii_upper = german_upper;
        ascii_lower = german_lower;
        upper_count = sizeof(german_upper);
        lower_count = sizeof(german_lower);
        break;
    case LANGUAGE_FRENCH:
        wide_upper = french_wide_upper;
        wide_lower = french_wide_lower;
        ascii_upper = french_upper;
        ascii_lower = french_lower;
        upper_count = sizeof(french_upper);
        lower_count = sizeof(french_lower);
        break;
    case LANGUAGE_SPANISH:
        wide_upper = spanish_wide_upper;
        wide_lower = spanish_wide_lower;
        ascii_upper = spanish_upper;
        ascii_lower = spanish_lower;
        upper_count = sizeof(spanish_upper);
        lower_count = sizeof(spanish_lower);
        break;
    case LANGUAGE_ITALIAN:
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

/* fzgx:begin result_init */
void result_init(void) {
    result_name_entry_pending = 1;
    result_prev_mode = 0xFF;
}
/* fzgx:end result_init */

/* fzgx:begin GameResultCtrl */
void GameResultCtrl(void) {
    s32 flag = 1;

    if ((game_race_state.flags & 0x8) == 0 && (game_race_state.flags & 0x1000) != 0) {
        if (game_result_input_delay_frames != 0) {
            flag = 0;
        } else {
            s32 i;

            for (i = 0; i < game_race_state.player_count; i++) {
                if (game_view_end_timers[i] != 0) {
                    flag = 0;
                    break;
                }
            }
        }

        if (result_prev_mode != result_mode) {
            if (result_prev_mode != 0xFF) {
                result_modes[result_prev_mode].exit();
            }
            result_prev_mode = result_mode;
            result_anim_start_frame = game_anim_frame_count;
            result_modes[result_mode].init();
        }

        result_list_set_page_rows(result_mode);

        if (flag != 0) {
            result_modes[result_mode].main();
            if (PAD_BIT(pad_buttons[0].pressed.buttons, 4)) {
                result_show_pilots ^= 1;
            }
        }
    }
}
/* fzgx:end GameResultCtrl */

/* fzgx:begin result_list_reset_scroll */
// Reset the static display state to its initial values.
void result_list_reset_scroll(void) {
    result_list_race_target = 0;
    result_list_race_scroll = 0.0f;
    result_list_total_scroll = 0.0f;
    result_list_total_target = 0;
    result_list_race_shown = 0;
    result_list_total_shown = 0;
}
/* fzgx:end result_list_reset_scroll */

/* fzgx:begin result_list_set_page_rows */
/* Rows on one page of a mode's list. */
void result_list_set_page_rows(u8 mode) {
    if (mode_current == MD_SEL) {
        result_page_rows = 4;
        return;
    }

    switch (mode) {
    case 5:
    case 6:
        result_page_rows = 4;
        return;
    case 3:
        result_page_rows = game_race_state.racer_count < 6 ? game_race_state.racer_count : 6;
        return;
    case 4:
        result_page_rows = game_race_state.player_count < 6 ? game_race_state.player_count : 6;
        return;
    default:
        result_page_rows = game_race_state.racer_count < 6 ? game_race_state.racer_count : 6;
        return;
    }
}
/* fzgx:end result_list_set_page_rows */

/* fzgx:begin result_none_init */
// result_none_init: empty in retail (single blr).
void result_none_init(void) {
}
/* fzgx:end result_none_init */

/* fzgx:begin result_none_main */
// result_none_main: empty in retail (single blr).
void result_none_main(void) {
}
/* fzgx:end result_none_main */

/* fzgx:begin result_none_exit */
// result_none_exit: empty in retail (single blr).
void result_none_exit(void) {
}
/* fzgx:end result_none_exit */

/* fzgx:begin result_time_init */
void result_time_init(void) {
    s32 index;
    s32 value;

    index = camera_get_current_view();
    result_get_rank(index);
    if (game_is_sound_enabled() != 0) {
        if (game_race_state.mode == 2) {
            value = result_get_rank(index);
            if (value + 1 > 30 ? 0 : value + 1 >= 1) {
                sound_play_time_attack_place_se((u8)(value + 1));
            }
        } else {
            sound_se_play(0xA9071F00);
        }
    }
}
/* fzgx:end result_time_init */

/* fzgx:begin result_time_main */
/* Entries of the list on show. */
#define LIST_COUNT() (result_mode == 4 ? game_race_state.player_count : game_race_state.racer_count)

/* One racer's record for the race, and for the series. */
#define RACER(n) (&game_race_state.players[n])

/* REVIEW NOTE: the five functions below are inferred. Their code stands written out, the same each time, wherever a
 * list is opened, and the file's constants come in the order that scroll_to_place, then jump_to_place, gives. */
static void result_set_mode(u8 mode) {
    result_mode = mode;
    result_list_scroll_fast = 0;
    result_list_set_page_rows(mode);
}

/* Aim for the player's place, in the race or in the series, and start from the far end of the list. */
static void scroll_to_place(s32 series) {
    f32 *pos;
    s32 *target;

    if (series) {
        pos = &result_list_total_scroll;
        target = &result_list_total_target;
        game_calc_standings();
        result_list_total_target = RACER(car_get_own_player_index())->rank;
        result_list_total_target -= result_page_rows / 2 - 1;
    } else {
        pos = &result_list_race_scroll;
        target = &result_list_race_target;
        result_list_race_target = RACER(car_get_own_player_index())->race_places[game_race_state.race_index];
        result_list_race_target -= result_page_rows / 2 - 1;
    }
    if (*target < 0) {
        *target = 0;
    } else if (*target >= LIST_COUNT() - result_page_rows) {
        *target = LIST_COUNT() - result_page_rows;
    }
    *pos = (f32)LIST_COUNT() - (f32)result_page_rows;
}

/* Show the player's place at once. */
static void jump_to_place(s32 series) {
    f32 *pos;
    s32 *target;

    if (series) {
        pos = &result_list_total_scroll;
        target = &result_list_total_target;
        game_calc_standings();
        result_list_total_target = RACER(car_get_own_player_index())->rank;
        result_list_total_target -= result_page_rows / 2 - 1;
    } else {
        pos = &result_list_race_scroll;
        target = &result_list_race_target;
        result_list_race_target = RACER(car_get_own_player_index())->race_places[game_race_state.race_index];
        result_list_race_target -= result_page_rows / 2 - 1;
    }
    if (*target < 0) {
        *target = 0;
    } else if (*target >= game_race_state.racer_count - result_page_rows) {
        *target = game_race_state.racer_count - result_page_rows;
    }
    *pos = *target;
}

/* Open a list of the race's places. */
static void open_race_places(u8 mode) {
    result_set_mode(mode);
    if (result_list_race_shown != 0) {
        jump_to_place(0);
    } else {
        scroll_to_place(0);
    }
}

/* Open a list of the series' places. */
static void open_series_places(u8 mode) {
    result_set_mode(mode);
    if (result_list_total_shown != 0) {
        jump_to_place(1);
    } else {
        scroll_to_place(1);
    }
}

void result_time_main(void) {
    if (game_exit_requested != 0) {
        return;
    }
    if (!PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
        return;
    }
    if ((game_race_state.flags & 0x4000000) != 0) {
        if (game_race_state.racer_count >= 2) {
            open_race_places(7);
        } else {
            result_mode = 8;
        }
    } else {
        switch (game_race_state.mode) {
        case 1:
            open_race_places(1);
            break;
        case 2:
            result_mode = 6;
            break;
        case 0:
        case 6:
            open_race_places(3);
            break;
        default:
            result_mode = 8;
            break;
        }
    }
}
/* fzgx:end result_time_main */

/* fzgx:begin result_time_exit */
// result_time_exit: empty in retail (single blr).
void result_time_exit(void) {
}
/* fzgx:end result_time_exit */

/* fzgx:begin result_list_update_scroll */
void result_list_update_scroll(u8 count, s32 ease_scroll, u32 start_delay, u32 end_frame, s32 final_return_flag, s32 is_total)
{
    f32 *pos;
    s32 *target;
    s32 n;
    u32 elapsed;
    f32 x;
    f32 k;
    f32 step;
    s32 near;

    result_list_count = count;
    result_list_scroll_end = end_frame;
    if (is_total != 0) {
        pos = &result_list_total_scroll;
        target = &result_list_total_target;
    } else {
        pos = &result_list_race_scroll;
        target = &result_list_race_target;
    }
    if ((game_anim_frame_count - result_anim_start_frame) > end_frame) {
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3)) {
            n = *target;
            if (n > 0) {
                *target = n - 1;
                sound_se_play(0xA9010400U);
            }
        } else if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2)) {
            n = *target;
            if (n < (result_list_count - result_page_rows)) {
                *target = n + 1;
                sound_se_play(0xA9010400U);
            }
        }
    }
    elapsed = game_anim_frame_count - result_anim_start_frame;
    if (elapsed > start_delay) {
        if (elapsed >= result_list_scroll_end) {
            *pos += 0.2f * (*target - *pos);
            *pos = (((*pos) < (0.0f)) ? (0.0f) : (((*pos) > (((f32)(result_list_count - result_page_rows)))) ? (((f32)(result_list_count - result_page_rows))) : (*pos)));
            n = *target;
            x = *pos;
            near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1));
            if (near != 0) {
                *pos = (f32)n;
            }
        } else {
            if (ease_scroll != 0) {
                if (result_list_scroll_fast != 0) {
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
            *pos = (((x) < (0.0f)) ? (0.0f) : (((x) > (((f32)(result_list_count - result_page_rows)))) ? (((f32)(result_list_count - result_page_rows))) : (x)));
            if ((s32)result_list_previous_scroll != (s32)*pos) {
                sound_se_play(0xA9010500U);
            }
            result_list_previous_scroll = *pos;
            n = *target;
            x = *pos;
            near = ((x > (n) + (0.1f)) ? 0 : ((x < (n) - (0.1f)) ? 0 : 1));
            if (near != 0) {
                *pos = (f32)n;
                elapsed = (u32)result_list_scroll_end;
                result_anim_start_frame = game_anim_frame_count - elapsed;
            }
        }
    }
    if (final_return_flag != 0) {
        return;
    }
}
/* fzgx:end result_list_update_scroll */

/* fzgx:begin result_gp_rank_init */
void result_gp_rank_init(void) {
    if (result_list_race_shown != 0) {
        result_anim_start_frame = game_anim_frame_count - 0xbe;
    }
    if (result_list_race_shown == 0) {
        result_list_race_shown = 1;
    }
}
/* fzgx:end result_gp_rank_init */

/* fzgx:begin result_gp_rank_main */
void result_gp_rank_main(void) {
    result_list_update_scroll(LIST_COUNT(), 1, 30, 180, 1, 0);
    if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) && !PAD_BIT(pad_any_buttons.pressed.buttons, 12)) {
        if (game_anim_frame_count - result_anim_start_frame >= 195) {
            open_series_places(2);
            sound_se_play(0xA9010400);
        } else {
            result_list_speed_up_scroll();
        }
    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
        result_mode = 0;
        sound_se_play(0xA9010400);
    }
}
/* fzgx:end result_gp_rank_main */

/* fzgx:begin result_gp_rank_exit */
// result_gp_rank_exit: empty in retail (single blr).
void result_gp_rank_exit(void) {
}
/* fzgx:end result_gp_rank_exit */

/* fzgx:begin result_gp_total_init */
void result_gp_total_init(void) {
    int flag = result_list_total_shown;

    if (flag != 0) {
        result_anim_start_frame = game_anim_frame_count - 0xbe;
    }
    if (flag == 0) {
        result_list_total_shown = 1;
    }
}
/* fzgx:end result_gp_total_init */

/* fzgx:begin result_gp_total_main */
void result_gp_total_main(void) {
    game_calc_standings();
    if (game_exit_requested != 0) {
        return;
    }
    result_list_update_scroll(LIST_COUNT(), 1, 30, 180, 0, 1);
    if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) && !PAD_BIT(pad_any_buttons.pressed.buttons, 12)) {
        if (game_anim_frame_count - result_anim_start_frame >= 195) {
            result_mode = 8;
            sound_se_play(0xA9010400);
        } else {
            result_list_speed_up_scroll();
        }
    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
        open_race_places(1);
        sound_se_play(0xA9010400);
    }
}
/* fzgx:end result_gp_total_main */

/* fzgx:begin result_gp_total_exit */
// result_gp_total_exit: empty in retail (single blr).
void result_gp_total_exit(void) {
}
/* fzgx:end result_gp_total_exit */

/* fzgx:begin result_vs_rank_init */


void result_vs_rank_init(void) {
    s32 i;
    RankEntry *e;
    GamePlayer *rec;
    s32 flag;

    /* copy the first 10 seats of the list at +0xE and fields of their records */
    for (i = 0; i < 10; i++) {
        e = &ranking_sorted_entries.entries[i];
        e->car = game_race_state.rank_order[i];
        rec = &game_race_state.players[e->car];
        e->total_time = rec->race_times[game_race_state.race_index];
        e->best_lap_time = rec->best_lap_times[game_race_state.race_index];
        e->max_speed = rec->max_speeds[game_race_state.race_index];
        e->stock_car = rec->stock_car;
        e->balance = rec->balance;
    }
    if (game_is_sound_enabled() != 0) {
        sound_se_play(0xA9070000);
    }
    flag = result_list_race_shown;
    if (flag != 0) {
        result_anim_start_frame = (game_anim_frame_count) - 0xbe;
    }
    if (flag == 0) {
        result_list_race_shown = 1;
    }
}
/* fzgx:end result_vs_rank_init */

/* fzgx:begin result_vs_rank_main */
void result_vs_rank_main(void) {
    if (game_exit_requested != 0) {
        return;
    }
    result_list_update_scroll(LIST_COUNT(), 1, 30, 180, 1, 0);
    if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) && !PAD_BIT(pad_any_buttons.pressed.buttons, 12)) {
        if (game_anim_frame_count - result_anim_start_frame >= 195) {
            open_series_places(4);
            sound_se_play(0xA9010400);
        } else {
            result_list_speed_up_scroll();
        }
    }
}
/* fzgx:end result_vs_rank_main */

/* fzgx:begin result_vs_rank_exit */
// result_vs_rank_exit: empty in retail (single blr).
void result_vs_rank_exit(void) {
}
/* fzgx:end result_vs_rank_exit */

/* fzgx:begin result_vs_total_init */
void result_vs_total_init(void) {
    s32 flag = result_list_total_shown;
    if (flag != 0) {
        result_anim_start_frame = game_anim_frame_count - 0xbe;
    }
    if (flag == 0) {
        result_list_total_shown = 1;
    }
}
/* fzgx:end result_vs_total_init */

/* fzgx:begin result_vs_total_main */
void result_vs_total_main(void) {
    game_calc_standings();
    if (game_exit_requested != 0) {
        return;
    }
    result_list_update_scroll(LIST_COUNT(), 1, 30, 180, 0, 1);
    if (PAD_BIT(pad_buttons[0].pressed.buttons, 8) && !PAD_BIT(pad_any_buttons.pressed.buttons, 12)) {
        if (game_anim_frame_count - result_anim_start_frame >= 195) {
            result_mode = 8;
            sound_se_play(0xA9010400);
        } else {
            result_list_speed_up_scroll();
        }
    } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
        open_race_places(3);
        sound_se_play(0xA9010400);
    }
}
/* fzgx:end result_vs_total_main */

/* fzgx:begin result_vs_total_exit */
// result_vs_total_exit: empty in retail (single blr).
void result_vs_total_exit(void) {
}
/* fzgx:end result_vs_total_exit */

/* fzgx:begin result_ranking_init */
#define CLAMP(x, low, high) ((x) < (low) ? (low) : (x) > (high) ? (high) : (x))

void result_ranking_init(void) {
    result_list_race_target = 0;
    result_list_race_target -= result_page_rows / 2 - 1;
    result_list_race_target = CLAMP(result_list_race_target, 0, 10 - result_page_rows);
    result_list_race_scroll = 0.0f;
    result_anim_start_frame = game_anim_frame_count;
    result_tm_rank_init();
}
/* fzgx:end result_ranking_init */

/* fzgx:begin result_ranking_update */
void result_ranking_update(u8 *sel, s16 port) {
    result_ranking_update_input(port, sel, 1);
    if ((pad_buttons[port].pressed.buttons >> 4) & 1) {
        result_show_pilots ^= 1;
    }
    result_list_update_scroll(10, 1, 30, 180, 0, 0);
}
/* fzgx:end result_ranking_update */

/* fzgx:begin result_ranking_update_course */
void result_ranking_update_course(u8 *sel, s16 port) {
    result_ranking_update_input(port, sel, 0);
}
/* fzgx:end result_ranking_update_course */

/* fzgx:begin result_ranking_exit */
void result_ranking_exit(void) {
    result_tm_rank_exit();
}
/* fzgx:end result_ranking_exit */

/* fzgx:begin result_ranking_reload */
void result_ranking_reload(const u8 *course) {
    result_list_race_target = 0;
    result_list_race_target -= result_page_rows / 2 - 1;
    result_list_race_target = CLAMP(result_list_race_target, 0, 10 - result_page_rows);
    result_list_race_scroll = 0.0f;
    ranking_load_course(*course);
    ranking_filter_and_sort(result_ranking_car, result_ranking_sort);
    result_ranking_scroll_page = 0;
    result_anim_start_frame = game_anim_frame_count;
}
/* fzgx:end result_ranking_reload */

/* fzgx:begin result_tm_rank_init */
void result_tm_rank_init(void) {
    result_ranking_car = 42;
    result_ranking_sort = 0;
    ranking_filter_and_sort(42, 0);
    result_anim_start_frame = game_anim_frame_count;
    if (mode_current == MD_GAME) {
        sound_se_play(0xA9072000);
    }
    if (result_list_race_shown != 0) {
        result_anim_start_frame = game_anim_frame_count - 190;
    }
    if (result_list_race_shown == 0) {
        result_list_race_shown = 1;
    }
}
/* fzgx:end result_tm_rank_init */

/* fzgx:begin result_tm_rank_main */
void result_tm_rank_main(void) {
    GamePad *first_pad;

    result_ranking_update_input(0, NULL, 1);
    result_list_update_scroll(10, 1, 30, 180, 1, 0);

    if (game_exit_requested == 0) {
        first_pad = &pad_buttons[0];
        if (((first_pad->pressed.buttons >> 8) & 1) != 0
            && ((pad_any_buttons.pressed.buttons >> 12) & 1) == 0) {
            if (game_anim_frame_count - result_anim_start_frame >= 0xc3) {
                result_mode = 8;
                sound_se_play(0xa9010400);
            } else {
                result_list_speed_up_scroll();
            }
        } else if (((first_pad->pressed.buttons >> 9) & 1) != 0) {
            result_mode = 0;
            sound_se_play(0xa9010400);
        }
    }
}
/* fzgx:end result_tm_rank_main */

/* fzgx:begin result_tm_rank_exit */
void result_tm_rank_exit(void) {
    if (result_mode != 0) {
        result_name_entry_pending = 1;
    }
}
/* fzgx:end result_tm_rank_exit */

/* fzgx:begin result_ranking_update_input */
void result_ranking_update_input(s16 port, u8 *sel, s32 allow_sort) {
    s32 right;
    s32 left;
    s32 change_sort;
    s32 blocked;
    s32 dir;
    s16 result;
    s16 cup;
    s16 index;
    s32 changed;
    s32 toggled;
    u32 sound;
    s32 next;

    blocked = PAD_BIT(pad_buttons[port].held.buttons, 3) || PAD_BIT(pad_buttons[port].held.analog, 3) || PAD_BIT(pad_buttons[port].held.buttons, 2) || PAD_BIT(pad_buttons[port].held.analog, 2);
    next = PAD_BIT(pad_buttons[port].pressed.buttons, 11);
    left = (PAD_BIT(pad_buttons[port].repeat.buttons, 0) || PAD_BIT(pad_buttons[port].repeat.analog, 0)) && !blocked;
    right = (PAD_BIT(pad_buttons[port].repeat.buttons, 1) || PAD_BIT(pad_buttons[port].repeat.analog, 1)) && !blocked;
    change_sort = PAD_BIT(pad_buttons[port].pressed.buttons, 10);

    if (sel != NULL) {
        cup = 0;
        index = 0;
        dir = 0;
        result = -1;
        sels_find_cup_course(*sel, &cup, &index);
        if (left) {
            dir = -1;
            result_ranking_left_time = game_frame_count;
        } else if (right) {
            dir = 1;
            result_ranking_right_time = game_frame_count;
        }
        if (dir != 0) {
            for (index += dir; index >= 0 && index <= 5; index += dir) {
                result = sels_get_cup_course(cup, index);
                if (cup == 5 && ((index == 5 && !game_progress_is_course_owned(0)) || (index != 5 && !game_progress_is_course_owned(index + 1)))) {
                    result = -1;
                }
                if (result != -1) {
                    break;
                }
            }
            if (result != -1 && *sel != result) {
                *sel = result;
                result_list_race_target = 0;
                result_list_race_target -= result_page_rows / 2 - 1;
                result_list_race_target = CLAMP(result_list_race_target, 0, 10 - result_page_rows);
                result_list_race_scroll = 0.0f;
                ranking_load_course(*sel);
                ranking_filter_and_sort(result_ranking_car, result_ranking_sort);
                result_ranking_scroll_page = 0;
                result_anim_start_frame = game_anim_frame_count;
                sound_se_play(0xA9010000);
            }
        }
    }

    if (allow_sort != 0) {
        changed = 0;
        toggled = 0;
        if (change_sort) {
            switch (result_ranking_sort) {
            case 0:
                result_ranking_sort = 2;
                sound = 0xA9121900;
                break;
            case 2:
                result_ranking_sort = 1;
                sound = 0xA9121A00;
                break;
            case 1:
                result_ranking_sort = 0;
                sound = 0xA9121800;
                break;
            }
            toggled = 1;
            sound_se_play(sound);
        }
        if (changed != 0 || toggled != 0) {
            ranking_filter_and_sort(result_ranking_car, result_ranking_sort);
            result_list_race_target = 0;
            result_list_race_target -= result_page_rows / 2 - 1;
            result_list_race_target = CLAMP(result_list_race_target, 0, 10 - result_page_rows);
            result_list_race_scroll = 0.0f;
            result_anim_start_frame = game_anim_frame_count;
        }
    }
}
/* fzgx:end result_ranking_update_input */

/* fzgx:begin result_tm_input_init */
#if VERSION == VERSION_USA
#define IS_ONE_BYTE(c) ((c) < 0x80)
#define TO_WIDE(src) to_wide(*(src))
#elif VERSION == VERSION_PAL

/* A one-byte character, not the first byte of a two-byte one. The PAL font has accented letters above 0xA0. */
#define IS_ONE_BYTE(c) ((c) < 0x80 || (u8)(c) >= 0xA0)
#define TO_WIDE(src) result_get_wide_char(src)
#endif

void result_tm_input_init(void) {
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

    result_ranking_car = 42;
    result_ranking_sort = 0;
    ranking_filter_and_sort(42, 0);
    result_name_entry_cursor = 0;
#if VERSION == VERSION_USA
    if (main_language == LANGUAGE_JAPANESE) {
        result_name_entry_chars = japanese_pages[0].chars;
        result_name_entry_char_count = japanese_pages[0].count;
    } else {
        result_name_entry_chars = english_pages[0].chars;
        result_name_entry_char_count = english_pages[0].count;
    }
#elif VERSION == VERSION_PAL
    switch (main_language) {
    case LANGUAGE_ENGLISH:
    default:
        result_name_entry_chars = english_pages[0].chars;
        result_name_entry_char_count = english_pages[0].count;
        break;
    case LANGUAGE_GERMAN:
        result_name_entry_chars = german_pages[0].chars;
        result_name_entry_char_count = german_pages[0].count;
        break;
    case LANGUAGE_FRENCH:
        result_name_entry_chars = french_pages[0].chars;
        result_name_entry_char_count = french_pages[0].count;
        break;
    case LANGUAGE_SPANISH:
        result_name_entry_chars = spanish_pages[0].chars;
        result_name_entry_char_count = spanish_pages[0].count;
        break;
    case LANGUAGE_ITALIAN:
        result_name_entry_chars = italian_pages[0].chars;
        result_name_entry_char_count = italian_pages[0].count;
        break;
    }
#else
    result_name_entry_chars = japanese_pages[0].chars;
    result_name_entry_char_count = japanese_pages[0].count;
#endif
    result_name_entry_page = 0;
    result_name_entry_char = result_name_entry_char_count - 1;
    for (i = 0; i < sizeof(name_entry_name); i++) {
        name_entry_name[i] = 0;
    }

    name = memcard_game_data.name;
    strncpy(name_entry_name, name, strlen(name));
    result_name_entry_cursor = strlen(name) / 2;
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        result_name_entry_cursor = strlen(name);
        strcpy((char *)buf, name_entry_name);
        src = buf;
        dst = name_entry_name;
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
    if (result_name_entry_cursor == 0) {
        result_name_entry_char = 0;
    }
    if (result_name_entry_pending != 0) {
        if (ranking_has_new_record() != 0) {
            result_name_entry_pending = 0;
            result_name_entry_active = 1;
            result_name_entry_rank = ranking_get_new_record_index();
            ranking_set_new_record_name("");
            game_result_input_frames = 0x744;
            value = result_name_entry_rank - 2 < 0 ? 0
                : result_name_entry_rank - 2 > 10 - result_page_rows ? 10 - result_page_rows
                : result_name_entry_rank - 2;
            result_list_race_target = value;
            result_list_race_scroll = value;
        } else {
            result_name_entry_pending = 0;
            result_name_entry_active = 0;
            game_result_input_frames = 0x294;
        }
    }
}
/* fzgx:end result_tm_input_init */

/* fzgx:begin result_tm_input_main */
void result_tm_input_main(void) {
    s32 value;

    if (game_exit_requested != 0) {
        return;
    }
    if (result_name_entry_active != 0) {
        result_update_name_entry();
        return;
    }
    result_mode = 5;
    value = ranking_get_new_record_index() - 2 < 0 ? 0
        : ranking_get_new_record_index() - 2 > 10 - result_page_rows ? 10 - result_page_rows
        : ranking_get_new_record_index() - 2;
    result_list_race_target = value;
    if (result_list_race_shown != 0) {
        result_list_race_scroll = value;
    } else {
        result_list_race_scroll = 10 - result_page_rows;
    }
    game_result_input_frames = 0x294;
}
/* fzgx:end result_tm_input_main */

/* fzgx:begin result_tm_input_exit */
// result_tm_input_exit: empty in retail (single blr).
void result_tm_input_exit(void) {
}
/* fzgx:end result_tm_input_exit */

/* fzgx:begin result_practice_init */
void result_practice_init(void) {
    s32 state;

    if (game_is_sound_enabled() != 0) {
        sound_se_play(0xa9070000);
    }

    state = result_list_race_shown;
    if (state != 0) {
        result_anim_start_frame = game_anim_frame_count - 0xbe;
    }
    if (state == 0) {
        result_list_race_shown = 1;
    }
}
/* fzgx:end result_practice_init */

/* fzgx:begin result_practice_main */
void result_practice_main(void) {
    GamePad *pad;
    u8 count;

    if (game_exit_requested != 0) {
        return;
    }

    if (result_mode == 4) {
        count = game_race_state.player_count;
    } else {
        count = game_race_state.racer_count;
    }

    result_list_update_scroll(count, 1, 30, 180, 1, 0);

    pad = &pad_buttons[0];
    if (((pad->pressed.buttons >> 8) & 1) != 0) {
        if (((pad_any_buttons.pressed.buttons >> 12) & 1) == 0) {
            if (game_anim_frame_count - result_anim_start_frame >= 0xC3) {
                result_mode = 8;
                sound_se_play(0xA9010400);
            } else {
                result_list_speed_up_scroll();
            }
            return;
        }
    }

    if (((pad->pressed.buttons >> 9) & 1) == 0) {
        return;
    }

    result_mode = 0;
    sound_se_play(0xA9010400);
}
/* fzgx:end result_practice_main */

/* fzgx:begin result_practice_exit */
// result_practice_exit: empty in retail (single blr).
void result_practice_exit(void) {
}
/* fzgx:end result_practice_exit */

/* fzgx:begin result_to_menu_init */
void result_to_menu_init(void) {
    if (game_race_state.mode == 2) {
        game_start_prize_message_in_game();
    }
    memcard_init_game_save();
}
/* fzgx:end result_to_menu_init */

/* fzgx:begin result_to_menu_main */
void result_to_menu_main(void) {
    int state = game_prize_message.active;

    if (state != 0) {
        s32 bit = (pad_buttons[0].pressed.buttons >> 8) & 1;
        if (game_prize_message.active != 0 && bit != 0) {
            if (game_prize_message.timer >= 0xf &&
                game_prize_message.timer <= 0x78) {
                game_prize_message.timer = 0x78;
            }
        }
    }

    if (state == 0 &&
        memcard_update_game_save() == 0 &&
        memcard_get_busy_slots() == 0) {
        game_open_result_menu();
        result_mode = 0xa;
    }
}
/* fzgx:end result_to_menu_main */

/* fzgx:begin result_to_menu_exit */
// result_to_menu_exit: empty in retail (single blr).
void result_to_menu_exit(void) {
}
/* fzgx:end result_to_menu_exit */

/* fzgx:begin result_mission_init */
// result_mission_init: empty in retail (single blr).
void result_mission_init(void) {
}
/* fzgx:end result_mission_init */

/* fzgx:begin result_mission_main */
// result_mission_main: empty in retail (single blr).
void result_mission_main(void) {
}
/* fzgx:end result_mission_main */

/* fzgx:begin result_mission_exit */
// result_mission_exit: empty in retail (single blr).
void result_mission_exit(void) {
}
/* fzgx:end result_mission_exit */

/* fzgx:begin result_list_speed_up_scroll */
// Makes the opening scroll of the list faster; plays the sound only if the list is longer than a page.
void result_list_speed_up_scroll(void) {
    if (result_list_scroll_fast != 0) {
        return;
    }

    result_list_scroll_fast = 1;
    if ((result_mode == 4 ? game_race_state.player_count : game_race_state.racer_count) > result_page_rows) {
        sound_se_play(0xA9010400);
    }
}
/* fzgx:end result_list_speed_up_scroll */

/* fzgx:begin result_update_name_entry */
void result_update_name_entry(void) {
    char blank[2] = {0};
    s32 i;
    u16 bits12;  /* pad_buttons[0].repeat.analog, declared first: retail colours it r3 */
    u16 bits10;  /* pad_buttons[0].repeat.buttons */
    u32 buttons;

    if (PAD_BIT(pad_buttons[0].pressed.buttons, 12)) {  /* retail reloads the buttons after this test */
        result_name_entry_char = result_name_entry_char_count - 1;
    }
    buttons = pad_buttons[0].pressed.buttons;
    if ((buttons >> 8) & 1) {
        sound_se_play_always(0xA9011100);
        if (result_name_entry_char == result_name_entry_char_count - 1) {
            result_name_entry_active = 0;
            strncpy(&name_entry_name[result_name_entry_cursor * 2], blank, 2);
            name_entry_name[result_name_entry_cursor * 2] = 0;
            if ((u8)name_entry_name[0] == 0) {
#if VERSION == VERSION_JPN
                sprintf(name_entry_name, "%s", default_name_japanese);
#else
                if (main_language == LANGUAGE_JAPANESE) {
                    sprintf(name_entry_name, "%s", default_name_japanese);
                } else {
                    sprintf(name_entry_name, "%s", default_name);
                }
#endif
            }
            name_entry_censor_name((u8 *)name_entry_name);
            OSReport("name_entry_name DEC: %s\n", name_entry_name);
            strncpy(game_course_records->ranking[result_name_entry_rank].name, name_entry_name, 16);
            ranking_set_new_record_name(name_entry_name);
            return;
        }
        result_name_entry_cursor++;
        if (result_name_entry_cursor > 8) {
            result_name_entry_cursor = 8;
        }
        strncpy(&name_entry_name[result_name_entry_cursor * 2], result_name_entry_chars, 2);
    } else if ((buttons >> 9) & 1) {
        sound_se_play_always(0xA9011000);
        if (result_name_entry_cursor > 0) {
            strncpy(&name_entry_name[result_name_entry_cursor * 2], blank, 2);
            result_name_entry_char = 0;
            result_name_entry_cursor--;
            for (i = 0; i < result_name_entry_char_count; i++) {
                if (strncmp(&name_entry_name[result_name_entry_cursor * 2], &result_name_entry_chars[i * 2], 2) == 0) {
                    result_name_entry_char = i;
                }
            }
        }
    } else if (((bits10 = pad_buttons[0].repeat.buttons) & 1) || ((bits12 = pad_buttons[0].repeat.analog) & 1) || ((bits10 >> 1) & 1) ||
               ((bits12 >> 1) & 1)) {
        sound_se_play_always(0xA9011300);
        if (PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT(pad_buttons[0].repeat.analog, 0)) {
            result_name_entry_char--;
        } else if (PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT(pad_buttons[0].repeat.analog, 1)) {
            result_name_entry_char++;
        }
        result_name_entry_char = (result_name_entry_char + result_name_entry_char_count) % result_name_entry_char_count;
    } else if ((buttons >> 10) & 1) {
        sound_se_play_always(0xA9011300);
        result_name_entry_char = 0;
        result_name_entry_page++;
#if VERSION == VERSION_USA
        result_name_entry_page = (result_name_entry_page + page_count) % page_count;
        if (main_language == LANGUAGE_JAPANESE) {
            result_name_entry_chars = japanese_pages[result_name_entry_page].chars;
            result_name_entry_char_count = japanese_pages[result_name_entry_page].count;
        } else {
            result_name_entry_chars = english_pages[result_name_entry_page].chars;
            result_name_entry_char_count = english_pages[result_name_entry_page].count;
        }
#elif VERSION == VERSION_PAL
        result_name_entry_page = (result_name_entry_page + page_count) % page_count;
        switch (main_language) {
        case LANGUAGE_ENGLISH:
        default:
            result_name_entry_chars = english_pages[result_name_entry_page].chars;
            result_name_entry_char_count = english_pages[result_name_entry_page].count;
            break;
        case LANGUAGE_GERMAN:
            result_name_entry_chars = german_pages[result_name_entry_page].chars;
            result_name_entry_char_count = german_pages[result_name_entry_page].count;
            break;
        case LANGUAGE_FRENCH:
            result_name_entry_chars = french_pages[result_name_entry_page].chars;
            result_name_entry_char_count = french_pages[result_name_entry_page].count;
            break;
        case LANGUAGE_SPANISH:
            result_name_entry_chars = spanish_pages[result_name_entry_page].chars;
            result_name_entry_char_count = spanish_pages[result_name_entry_page].count;
            break;
        case LANGUAGE_ITALIAN:
            result_name_entry_chars = italian_pages[result_name_entry_page].chars;
            result_name_entry_char_count = italian_pages[result_name_entry_page].count;
            break;
        }
#else
        result_name_entry_page = (result_name_entry_page + page_count) % page_count;
        result_name_entry_chars = japanese_pages[result_name_entry_page].chars;
        result_name_entry_char_count = japanese_pages[result_name_entry_page].count;
#endif
    }
    if (result_name_entry_cursor == 8) {
        result_name_entry_full = 1;
        result_name_entry_char = result_name_entry_char_count - 1;
    } else {
        result_name_entry_full = 0;
    }
    strncpy(&name_entry_name[result_name_entry_cursor * 2], &result_name_entry_chars[result_name_entry_char * 2], 2);
    strncpy(game_course_records->ranking[result_name_entry_rank].name, name_entry_name, 16);
    ranking_set_new_record_name(name_entry_name);
}
/* fzgx:end result_update_name_entry */

/* fzgx:begin name_entry_censor_name */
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
s32 name_entry_censor_name(u8 *name) {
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

    mem_util_set(name_entry_japanese_matches, 1, 0x91);
    mem_util_set(name_entry_ascii_matches, 1, 0x82);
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
            if (name_entry_japanese_matches[k] == 0) {
                continue;
            }
            buf[0] = (u8)ng_words_japanese[k][j * 2];
            buf[1] = (u8)ng_words_japanese[k][j * 2 + 1];
            kana = (u8 *)strstr(hiragana, (char *)buf);
            if (kana == NULL) {
                if (!(p[0] == (u8)ng_words_japanese[k][j * 2] && p[1] == (u8)ng_words_japanese[k][j * 2 + 1])) {
                    name_entry_japanese_matches[k] = 0;
                }
            } else {
                kana = kana + (katakana - hiragana);
                if (!(p[0] == (u8)ng_words_japanese[k][j * 2] && p[1] == (u8)ng_words_japanese[k][j * 2 + 1]) &&
                    !(kana[0] == p[0] && kana[1] == p[1])) {
                    name_entry_japanese_matches[k] = 0;
                }
            }
            if ((u8)ng_words_japanese[k][j * 2 + 2] == 0 && name_entry_japanese_matches[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
        /* j-th character of every ASCII NG word still in the running */
        for (k = 0; k < 130; k++) {
            if (name_entry_ascii_matches[k] == 0) {
                continue;
            }
            filter_ascii(&name_entry_ascii_matches[k], (char *)p, (u8)ng_words[k][j]);
            if ((u8)ng_words[k][j + 1] == 0 && name_entry_ascii_matches[k] != 0) {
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
            if (name_entry_japanese_matches[k] != 0) {
                found = 1;
                goto mark; /* NG word found: overwrite the whole name */
            }
        }
        for (k = 0; k < 130; k++) {
            if (name_entry_ascii_matches[k] != 0) {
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
/* fzgx:end name_entry_censor_name */
