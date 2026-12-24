#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/pad_state.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "game/flag_bit.h"
#include "game/pad.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "font.h"
#include "rel/main_rel/task_manager.h"


/* The work object of the name entry screen (one per screen, allocated in title_name_entry_init). */
typedef struct {
    u32 flags; /* flags */
    TaskManager *main_manager;
    TaskManager *disp_manager;
    u8 port;
    u8 page; /* alphabet index */
    u8 letter_index; /* index of the next letter */
    u8 row; /* letter case */
    s8 dial_speed;
    u8 dial_angle; /* strip rotation */
    u16 cursor_x; /* selection x */
    u8 up_arrow_timer; /* up arrow timer */
    u8 down_arrow_timer; /* down arrow timer */
    u8 left_arrow_timer; /* left pulse */
    u8 right_arrow_timer; /* right pulse */
    u32 main_task;
    u32 disp_task;
    u32 erase_bits;
    u8 pad_24[0x4];
    u8 name[0xE];
    u8 last_char; /* first byte of the eighth letter */
    u8 last_char_trail;
    u8 pad_38[0x2];
    u8 dial_pulse_timer; /* letter pulse ticks */
    u8 page_count;
    void *pages; /* NameEntryPage table */
} NameEntryWork;

/* One character page: cursor, character count, the three letter cases and the page title. */
typedef struct NameEntryPage {
    u16 cursor;
    u16 count;
    const char *row0;
    const char *row1;
    const char *row2;
    const char *label;
} NameEntryPage;


#include "game/mode.h"
#include "game/game_main.h"

#include "game/name_tables.h"
#include "rel/main_rel/driver_api.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "font_color.h"


extern TaskNode *event_finish_current(void);
extern void *av_copy_memset_lc(void *, s32, u32);
void title_name_entry_fixed_letter_task();
/* Character pages of the name entry screen: the page title, then the letters of each case
   (Shift JIS, two bytes per letter). The Japanese pages come first, then the English pages. */
static const char title_name_entry_str_alnum_title_jpn[] = "\x89p\x90\x94";
static const char title_name_entry_chars_alnum[] = "\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X\x81\xe7\x81\xe8";
static const char title_name_entry_chars_alnum_2[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@";
static const char title_name_entry_str_symbols_title_jpn[] = "\x8bL\x8d\x86";
static const char title_name_entry_chars_symbols_jpn[] = "\x81\x41\x81\x42\x81L\x81M\x81\x45\x81\x43\x81\x44\x81\x46\x81G\x81H\x81I\x81{\x81|\x81^\x81\x81\x81\x83\x81\x84\x81O\x81Q\x81`\x81\x62\x81u\x81v\x81i\x81j\x81o\x81p\x81m\x81n\x81\x8f\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\xe7\x81\xe8";
static const char title_name_entry_str_hiragana_title[] = "\x82\xd0\x82\xe7\x82\xaa\x82\xc8";
static const char title_name_entry_chars_hiragana[] = "\x82\xa0\x82\xa2\x82\xa4\x82\xa6\x82\xa8\x82\xa9\x82\xab\x82\xad\x82\xaf\x82\xb1\x82\xb3\x82\xb5\x82\xb7\x82\xb9\x82\xbb\x82\xbd\x82\xbf\x82\xc2\x82\xc4\x82\xc6\x82\xc8\x82\xc9\x82\xca\x82\xcb\x82\xcc\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xdc\x82\xdd\x82\xde\x82\xdf\x82\xe0\x82\xe2\x82\xe4\x82\xe6\x82\xe7\x82\xe8\x82\xe9\x82\xea\x82\xeb\x82\xed\x82\xee\x82\xef\x82\xf0\x82\xf1\x82\xaa\x82\xac\x82\xae\x82\xb0\x82\xb2\x82\xb4\x82\xb6\x82\xb8\x82\xba\x82\xbc\x82\xbe\x82\xc0\x82\xc3\x82\xc5\x82\xc7\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x82\x9f\x82\xa1\x82\xa3\x82\xa5\x82\xa7\x82\xc1\x82\xe1\x82\xe3\x82\xe5\x82\xec\x81\xe7\x81\xe8";
static const char title_name_entry_chars_hiragana_2[] = "\x82\x9f\x82\xa1\x82\xa3\x82\xa5\x82\xa7\x82\xaa\x82\xac\x82\xae\x82\xb0\x82\xb2\x82\xb4\x82\xb6\x82\xb8\x82\xba\x82\xbc\x82\xbe\x82\xc0\x82\xc1\x82\xc5\x82\xc7\x81@\x81@\x81@\x81@\x81@\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x81@\x81@\x81@\x81@\x81@\x82\xe1\x82\xe3\x82\xe5\x81@\x81@\x81@\x81@\x81@\x82\xec\x81@\x81@\x81@\x81@\x82\xa9\x82\xab\x82\xad\x82\xaf\x82\xb1\x82\xb3\x82\xb5\x82\xb7\x82\xb9\x82\xbb\x82\xbd\x82\xbf\x82\xc2\x82\xc4\x82\xc6\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xa0\x82\xa2\x82\xa4\x82\xa6\x82\xa8\x82\xc2\x82\xe2\x82\xe4\x82\xe6\x82\xed\x81@\x81@";
static const char title_name_entry_chars_hiragana_3[] = "\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xc3\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xc1\x81@\x81@\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x81@\x81@\x81@\x81@\x81@\x82\xc3\x81@\x81@\x81@\x81@\x81@\x81@";
static const char title_name_entry_str_katakana_title[] = "\x83J\x83^\x83J\x83i";
static const char title_name_entry_chars_katakana[] = "\x83\x41\x83\x43\x83\x45\x83G\x83I\x83J\x83L\x83N\x83P\x83R\x83T\x83V\x83X\x83Z\x83\\\x83^\x83`\x83\x63\x83\x65\x83g\x83i\x83j\x83k\x83l\x83m\x83n\x83q\x83t\x82\xd6\x83z\x83}\x83~\x83\x80\x83\x81\x83\x82\x83\x84\x83\x86\x83\x88\x83\x89\x83\x8a\x83\x8b\x83\x8c\x83\x8d\x83\x8f\x83\x90\x83\x91\x83\x92\x83\x93\x83\x94\x83K\x83M\x83O\x83Q\x83S\x83U\x83W\x83Y\x83[\x83]\x83_\x83\x61\x83\x64\x83\x66\x83h\x83o\x83r\x83u\x82\xd7\x83{\x83p\x83s\x83v\x82\xd8\x83|\x83@\x83\x42\x83\x44\x83\x46\x83H\x83\x95\x83\x96\x83\x62\x83\x83\x83\x85\x83\x87\x83\x8e\x81\xe7\x81\xe8";
static const char title_name_entry_chars_katakana_2[] = "\x83@\x83\x42\x83\x44\x83\x46\x83H\x83K\x83M\x83O\x83Q\x83S\x83U\x83W\x83Y\x83[\x83]\x83_\x83\x61\x83\x62\x83\x66\x83h\x81@\x81@\x81@\x81@\x81@\x83o\x83r\x83u\x82\xd7\x83{\x81@\x81@\x81@\x81@\x81@\x83\x83\x83\x85\x83\x87\x81@\x81@\x81@\x81@\x81@\x83\x8e\x81@\x81@\x81@\x81@\x83\x45\x83J\x83L\x83N\x83P\x83R\x83T\x83V\x83X\x83Z\x83\\\x83^\x83`\x83\x63\x83\x65\x83g\x83p\x83s\x83v\x82\xd8\x83|\x83n\x83q\x83t\x82\xd6\x83z\x83\x41\x83\x43\x83\x45\x83G\x83I\x83J\x83P\x83\x63\x83\x84\x83\x86\x83\x88\x83\x8f\x81@\x81@";
static const char title_name_entry_chars_katakana_3[] = "\x81@\x81@\x83\x94\x81@\x81@\x83\x95\x81@\x81@\x83\x96\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x64\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83p\x83s\x83v\x82\xd8\x83|\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x44\x83\x95\x81@\x81@\x83\x96\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x62\x81@\x81@\x83n\x83q\x83t\x82\xd6\x83z\x83o\x83r\x83u\x82\xd7\x83{\x81@\x81@\x83\x94\x81@\x81@\x83K\x83Q\x83\x64\x81@\x81@\x81@\x81@\x81@\x81@";
static const char title_name_entry_str_capital_letters[] = "Capital Letters";
static const char title_name_entry_chars_capitals[] = "\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x81\xe7\x81\xe8";
static const char title_name_entry_str_small_letters[] = "Small Letters";
static const char title_name_entry_chars_small[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x81\xe7\x81\xe8";
static const char title_name_entry_str_signs[] = "Signs";
static const char title_name_entry_chars_signs[] = "\x81\x43\x81\x44\x81H\x81I\x81{\x81|\x81^\x81_\x81\x81\x81\x83\x81\x84\x81\x46\x81G\x81L\x81M\x81O\x81Q\x81\x62\x81i\x81j\x81m\x81n\x81o\x81p\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\xe7\x81\xe8";
static const char title_name_entry_str_numbers[] = "Numbers";
static const char title_name_entry_chars_digits[] = "\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X\x81\xe7\x81\xe8";

#if VERSION == VERSION_PAL
static const char name_entry_german_capitals_label[] = "Gro\337buchstaben";
static const char name_entry_german_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\304\206\326\206\334\201\347\201\350";
static const char name_entry_german_small_label[] = "Kleinbuchstaben";
static const char name_entry_german_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\337\206\344\206\366\206\374\201\347\201\350";
static const char name_entry_german_signs_label[] = "Zeichen";
static const char name_entry_german_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201\350";
static const char name_entry_german_numbers_label[] = "Zahlen";
static const char name_entry_german_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
static const char name_entry_french_capitals_label[] = "Majuscules";
static const char name_entry_french_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\302\206\300\206\304\206\307\206\311\206\310\206\312\206\313\206\316\206\317"
    "\206\324\206\275\206\326\206\331\206\333\206\334\201\347\201\350";
static const char name_entry_french_small_label[] = "Minuscules";
static const char name_entry_french_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\342\206\340\206\344\206\347\206\351\206\350\206\352\206\353\206\356\206\357"
    "\206\364\206\276\206\366\206\371\206\373\206\374\201\347\201\350";
static const char name_entry_french_signs_label[] = "Symboles";
static const char name_entry_french_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201\350";
static const char name_entry_french_numbers_label[] = "Chiffres";
static const char name_entry_french_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
static const char name_entry_spanish_capitals_label[] = "May\372sculas";
static const char name_entry_spanish_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\301\206\311\206\315\206\321\206\323\206\332\206\334\201\347\201\350";
static const char name_entry_spanish_small_label[] = "Min\372sculas";
static const char name_entry_spanish_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\341\206\351\206\355\206\361\206\363\206\372\206\374\201\347\201\350";
static const char name_entry_spanish_signs_label[] = "S\355mbolos";
static const char name_entry_spanish_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\206\277\206\241\201\347\201\350";
static const char name_entry_spanish_numbers_label[] = "N\372meros";
static const char name_entry_spanish_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
static const char name_entry_italian_capitals_label[] = "Maiuscole";
static const char name_entry_italian_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\300\206\310\206\311\206\314\206\322\206\331\201\347\201\350";
static const char name_entry_italian_small_label[] = "Minuscole";
static const char name_entry_italian_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\340\206\350\206\351\206\354\206\362\206\371\201\347\201\350";
static const char name_entry_italian_signs_label[] = "Simboli";
static const char name_entry_italian_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201\350";
static const char name_entry_italian_numbers_label[] = "Numeri";
static const char name_entry_italian_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
#endif

/* Japanese pages. */
NameEntryPage title_name_entry_japanese_pages[4] = {
    { 0, 0x40, title_name_entry_chars_alnum, title_name_entry_chars_alnum_2, NULL, title_name_entry_str_alnum_title_jpn },
    { 0, 0x26, title_name_entry_chars_symbols_jpn, NULL, NULL, title_name_entry_str_symbols_title_jpn },
    { 0, 0x55, title_name_entry_chars_hiragana, title_name_entry_chars_hiragana_2, title_name_entry_chars_hiragana_3, title_name_entry_str_hiragana_title },
    { 0, 0x58, title_name_entry_chars_katakana, title_name_entry_chars_katakana_2, title_name_entry_chars_katakana_3, title_name_entry_str_katakana_title },
};
/* English pages. */
NameEntryPage title_name_entry_latin_pages[4] = {
    { 0, 0x1C, title_name_entry_chars_capitals, NULL, NULL, title_name_entry_str_capital_letters },
    { 0, 0x1C, title_name_entry_chars_small, NULL, NULL, title_name_entry_str_small_letters },
    { 0, 0x20, title_name_entry_chars_signs, NULL, NULL, title_name_entry_str_signs },
    { 0, 0x0C, title_name_entry_chars_digits, NULL, NULL, title_name_entry_str_numbers },
};

#if VERSION == VERSION_PAL
/* The character pages of the other PAL languages, in the same order. */
NameEntryPage name_entry_pages_german[4] = {
    { 0, 0x1F, name_entry_german_capitals, NULL, NULL, name_entry_german_capitals_label },
    { 0, 0x20, name_entry_german_small, NULL, NULL, name_entry_german_small_label },
    { 0, 0x20, name_entry_german_signs, NULL, NULL, name_entry_german_signs_label },
    { 0, 0x0C, name_entry_german_numbers, NULL, NULL, name_entry_german_numbers_label },
};

NameEntryPage name_entry_pages_french[4] = {
    { 0, 0x2C, name_entry_french_capitals, NULL, NULL, name_entry_french_capitals_label },
    { 0, 0x2C, name_entry_french_small, NULL, NULL, name_entry_french_small_label },
    { 0, 0x20, name_entry_french_signs, NULL, NULL, name_entry_french_signs_label },
    { 0, 0x0C, name_entry_french_numbers, NULL, NULL, name_entry_french_numbers_label },
};

NameEntryPage name_entry_pages_spanish[4] = {
    { 0, 0x23, name_entry_spanish_capitals, NULL, NULL, name_entry_spanish_capitals_label },
    { 0, 0x23, name_entry_spanish_small, NULL, NULL, name_entry_spanish_small_label },
    { 0, 0x22, name_entry_spanish_signs, NULL, NULL, name_entry_spanish_signs_label },
    { 0, 0x0C, name_entry_spanish_numbers, NULL, NULL, name_entry_spanish_numbers_label },
};

NameEntryPage name_entry_pages_italian[4] = {
    { 0, 0x22, name_entry_italian_capitals, NULL, NULL, name_entry_italian_capitals_label },
    { 0, 0x22, name_entry_italian_small, NULL, NULL, name_entry_italian_small_label },
    { 0, 0x20, name_entry_italian_signs, NULL, NULL, name_entry_italian_signs_label },
    { 0, 0x0C, name_entry_italian_numbers, NULL, NULL, name_entry_italian_numbers_label },
};

/* The pages of each language (main_language), and how many it has. */
NameEntryPage *name_entry_pages[6] = {
    title_name_entry_latin_pages,
    name_entry_pages_german,
    name_entry_pages_french,
    name_entry_pages_spanish,
    name_entry_pages_italian,
    title_name_entry_japanese_pages,
};
s32 name_entry_page_counts[6] = {4, 4, 4, 4, 4, 4};
#endif

NameEntryWork *title_name_entry_work = 0;
u8 title_name_entry_closing;
u8 title_name_entry_resume_requested;

/* fzgx:begin title_name_entry_fixed_letter_task */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
struct NameEntryLetter {
u8 state;
u8 timer;
char letter[2];
u16 x;
u16 y;
u16 target_x;
u16 target_y;
u8 index;
GXColor color;
};
static inline s32 title_name_entry_sign(s32 x) { return x < 0 ? -1 : x > 0; }
void title_name_entry_fixed_letter_task(struct NameEntryLetter *letter)
{
    struct NameEntryLetter *p;
    u8 name[4];
    GXColor ph;
    FontDrawPacket packet;
    f32 f;
    u32 t;
    u32 bit_index;
    s32 e;
    p = letter;
    if (title_name_entry_closing != 0) {
        alloc_free_to_heap(__OSCurrHeap, p, "name_entry.c", VERSION_SELECT(251, 351, 251));
        event_finish_current();
        return;
    }
    bit_index = (p->index + 1) & 0x1F;
    t = title_name_entry_work->erase_bits;
    if (PPC_RLWNM(t, bit_index, 31, 31) != 0) {
        if (p->state != 1 || p->timer != 0x18) {
            p->state = 4;
            p->timer = 0x10;
            title_name_entry_work->erase_bits &= ~(0x80000000U >> p->index);
            if (strncmp(p->letter, "\x81@", 2) == 0) {
                strncpy(p->letter, "\x81\xe7", 2);
                name[0] = p->letter[0];
                name[1] = p->letter[1];
            }
        }
    }
    name[0] = p->letter[0];
    name[1] = p->letter[1];
    name[2] = 0;
    font_reset();
    font_set_type(0x2A);
    font_set_align(9);
    switch (p->state) {
    case 1:
        {
            u16 cur_x = p->x;
            s32 delta_x = p->target_x - cur_x;
            f64 dd = 0.21 * delta_x;
            if ((s32)dd != 0) {
                p->x = (cur_x + dd);
            } else {
                e = title_name_entry_sign(delta_x);
                p->x += e;
            }
            {
                u16 cur_y = p->y;
                s32 delta_y = p->target_y - cur_y;
                dd = 0.21 * delta_y;
                if ((s32)dd != 0) {
                    p->y = (cur_y + dd);
                } else {
                    e = title_name_entry_sign(delta_y);
                    p->y += e;
                }
            }
        }
        font_set_color(p->color);
        font_set_pos(p->x, p->y);
        {
            f64 scale_d = 1.6666666666666667 * (0.5 + (0x18 - p->timer) / 48.0f);
            font_set_scale(scale_d, scale_d);
        }
        if (p->timer == 1) {
            p->state = 2;
            p->x = p->target_x;
            p->y = p->target_y;
        }
        break;
    case 2:
        if (p->timer == 0) {
            p->timer = 4;
            sound_se_play(0xA9010100);
        }
        ph = p->color;
        {
            f32 quarter = 0.25f;
            f = p->timer * quarter;
            {
                ph.r += (255 - ph.r) * f;
                ph.g += (255 - ph.g) * f;
                ph.b += (255 - ph.b) * f;
            }
        }
        font_set_color(ph);
        font_set_pos(p->x, p->y);
        {
            f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * f);
            font_set_scale(scale_d, scale_d);
        }
        packet = sprite_default_packet;
        packet.image = 0x8F09;
        packet.x = p->x;
        packet.y = p->y;
        packet.z = 0.13f;
        packet.scale_x = packet.scale_y = (1.5 + 2.0 * f);
        packet.flags = 0xA;
        SprToBuf((FontDrawPacket *)&packet);
        if (p->timer == 1) {
            p->state = 3;
            if (strncmp(p->letter, "\x81\xe7", 2) == 0) {
                strncpy(p->letter, "\x81@", 2);
                name[0] = p->letter[0];
                name[1] = p->letter[1];
            }
        }
        break;
    case 3:
        font_set_color(p->color);
        font_set_pos(p->x, p->y);
        font_set_scale(1.6666666f, 1.6666666f);
        break;
    case 4:
        if (p->timer == 0) {
            alloc_free_to_heap(__OSCurrHeap, p, "name_entry.c", VERSION_SELECT(361, 461, 361));
            event_finish_current();
            return;
        }
        font_set_color(p->color);
        font_set_pos(p->x, p->y);
        {
            f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * (f32)(0x10 - p->timer));
            font_set_scale(scale_d, scale_d);
        }
        {
            f32 alpha = p->timer;
            alpha *= 0.0625f;
            font_set_alpha(alpha);
        }
        break;
    }
#if VERSION == VERSION_PAL
    font_enable_flags(0x80000000U);
#endif
    font_print((const char *)name);
    p->timer--;
}
/* fzgx:end title_name_entry_fixed_letter_task */

/* fzgx:begin title_name_entry_line_task */
/* One line of letters on the screen (one per alphabet page), created in title_name_entry_init. */
typedef struct NameEntryLine {
    u8 page;
    s8 offset_x;
    u8 cursor;
    u8 pad_3;
    u16 y;
    f32 glyph_size;
} NameEntryLine;

#include "dol/boot_picture.h"
extern char *strncat(char *, const char *, size_t);
extern GXColor color_pulse(GXColor from, GXColor to, f32 speed);
static f32 name_entry_glyph_size(s32 index) {
    switch (index) {
    case 0:
        return 32.0f;
    case 1:
        return 24.0f;
    default:
        return 18.0f;
    }
}

/* Draws one line of the letter strip: 21 letters centred on the page's cursor. */
void title_name_entry_line_task(NameEntryLine *line) {
    NameEntryPage *alphabet;
    char *text;
    s32 target_y;
    char *mark;
    s32 end;
    s32 diff;
    s32 offset;
    s32 sign;
    f64 step;
    f32 size;
    char *left;
    char *right;
    GXColor color;
    FontDrawPacket packet;

    av_copy_memset_lc(boot_picture_image_ptr, 0, 1024);
    text = (char *)boot_picture_image_ptr;
    if (title_name_entry_closing != 0) {
        alloc_free_to_heap(__OSCurrHeap, line, "name_entry.c", VERSION_SELECT(465, 566, 465));
        event_finish_current();
        return;
    }
    font_reset();
    font_set_type(42);
    font_set_align(9);
    font_set_spacing(12.0f, 0.0f);
    alphabet = &((NameEntryPage *)title_name_entry_work->pages)[line->page];
    if (alphabet->cursor - 10 >= 0 && alphabet->cursor + 11 <= alphabet->count) {
        strncpy(text, alphabet->row0 + (alphabet->cursor - 10) * 2, 42);
    } else if (alphabet->cursor < 10) {
        end = alphabet->count + alphabet->cursor - 10;
        if (end < 0) {
            strcpy(text, alphabet->row0 + alphabet->cursor * 2);
            strcat(text, alphabet->row0);
            strncat(text, alphabet->row0, (end + 10) * 2);
        } else {
            strcpy(text, alphabet->row0 + end * 2);
            end = alphabet->cursor + 11;
            if (end > alphabet->count) {
                strcat(text, alphabet->row0);
                strncat(text, alphabet->row0, (end - alphabet->count) * 2);
            } else {
                strncat(text, alphabet->row0, end * 2);
            }
        }
    } else {
        strcpy(text, alphabet->row0 + (alphabet->cursor - 10) * 2);
        strncat(text, alphabet->row0, (alphabet->cursor + 11 - alphabet->count) * 2);
    }
    if (line->page == title_name_entry_work->page) {
        left = (char *)boot_picture_image_ptr + 44;
        right = (char *)boot_picture_image_ptr + 88;
        strncpy(left, text + 6, 14);
        strncpy(right, text + 22, 14);
        sprintf(text, "%s\x81@\x81@\x81@%s", left, right);
    }
    diff = line->page - title_name_entry_work->page;
    if (diff < 0) {
        diff += 4;
    }
    switch (diff) {
    case 0: {
        GXColor white = {255, 255, 255, 0};
        target_y = 178;
        size = name_entry_glyph_size(0);
        color = white;
        break;
    }
    case 1: {
        GXColor cyan = {0, 255, 255, 0};
        target_y = 276;
        size = name_entry_glyph_size(1);
        color = cyan;
        break;
    }
    case 2: {
        GXColor cyan = {0, 255, 255, 0};
        target_y = 313;
        size = name_entry_glyph_size(2);
        color = cyan;
        break;
    }
    case 3: {
        GXColor cyan = {0, 255, 255, 0};
        target_y = 84;
        size = name_entry_glyph_size(1);
        color = cyan;
        break;
    }
    }
    diff = target_y - line->y;
    step = 0.2 * diff;
    if ((s32)step != 0) {
        line->y += step;
    } else {
        line->y += title_name_entry_sign(diff);
    }
    line->glyph_size += 0.2 * (size - line->glyph_size);
    if (line->cursor + 1 == alphabet->cursor || line->cursor - 1 > alphabet->cursor) {
        line->offset_x = 36;
    } else if (line->cursor - 1 == alphabet->cursor || line->cursor + 1 < alphabet->cursor) {
        line->offset_x = -36;
    }
    diff = -line->offset_x;
    step = 0.2 * diff;
    if ((s32)step != 0) {
        line->offset_x += step;
    } else {
        line->offset_x += title_name_entry_sign(diff);
    }
    line->cursor = alphabet->cursor;
    mark = strstr(text, "\x81\xe8");
    while (mark != NULL) {
        offset = (mark - text) / 2 - (strlen(text) - 1) / 4;
        packet = sprite_default_packet;
        packet.image = 0x8F0E;
        packet.x = line->offset_x + 320 + offset * line->glyph_size;
        if (PPC_ABS(offset) > 0) {
            sign = 1;
            if (offset < 0) {
                sign = -1;
            }
            packet.x += 12.0 * (sign * PPC_ABS(offset));
        }
        packet.y = line->y;
        packet.z = 10.1f;
        packet.flags = 10;
        packet.scale_x = packet.scale_y = line->glyph_size / 24.0;
        {
            GXColor black = {0, 0, 0, 255};
            GXColor white = {255, 255, 255, 255};
            packet.color = color_pulse(black, white, 1.0f);
        }
        SprToBuf(&packet);
        mark = strstr(mark + 2, "\x81\xe8");
    }
    font_set_pos(line->offset_x + 320, line->y);
    font_set_scale(line->glyph_size / 24.0, line->glyph_size / 24.0);
    font_set_color(color);
    font_set_z(10.0f);
    font_print(text);
}
/* fzgx:end title_name_entry_line_task */

/* fzgx:begin title_name_entry_main_task */
/* Creates the letter object that flies from the strip to its place in the name. */
static inline void name_entry_fly_letter(u8 index, const char *letter, GXColor color) {
    struct NameEntryLetter *e = alloc_from_heap(__OSCurrHeap, 0x12, "name_entry.c", VERSION_SELECT(212, 312, 212));

    e->target_x = index * 56 + 0x7E;
    e->target_y = 0x17A;
    e->state = 1;
    e->timer = 0x18;
    e->x = 0x140;
    e->y = 0xB2;
    e->letter[0] = letter[0];
    e->letter[1] = letter[1];
    e->color = color;
    e->index = index;
    event_set_manager(title_name_entry_work->disp_manager);
    event_set("name_entry_fixed_letter", (TaskCallback)title_name_entry_fixed_letter_task, e, 0xB);
}

void title_name_entry_main_task(void *context) {
    char letter[2];
    NameEntryPage *page;
    const char *src;
    s32 pos;
    s32 added;
    s32 erased;
    s32 changed;
    s32 i;

    added = 0;
    erased = 0;
    changed = 0;
    if (FLAG_BIT(title_name_entry_work->flags, 31) && title_name_entry_resume_requested == 0) {
        return;
    }
    page = (NameEntryPage *)title_name_entry_work->pages + title_name_entry_work->page;
    if (PAD_BIT(pad_buttons[title_name_entry_work->port].pressed.buttons, 12)) {
        if (page->cursor == page->count - 1) {
            title_name_entry_work->flags |= 0x20000000;
            sound_se_play(0xA9010F00);
        } else {
            NameEntryPage *page_iter;

#if VERSION != VERSION_JPN
            title_name_entry_work->row = 0;
#endif
            page_iter = (NameEntryPage *)title_name_entry_work->pages;
            for (i = 0; i < title_name_entry_work->page_count; i++, page_iter++) {
                page_iter->cursor = page_iter->count - 1;
            }
            sound_se_play(0xA9010F00);
        }
    } else if (PAD_BIT(pad_buttons[title_name_entry_work->port].pressed.buttons, 8) && title_name_entry_resume_requested == 0) {
        if (page->cursor == page->count - 1) {
            title_name_entry_work->flags |= 0x20000000;
            sound_se_play(0xA9010F00);
        } else {
            pos = title_name_entry_work->letter_index;
            added = 1;
            if (title_name_entry_work->letter_index == 7 && title_name_entry_work->last_char != 0) {
                erased = 1;
            }
            switch (title_name_entry_work->row) {
            case 0:
                src = page->row0 + page->cursor * 2;
                break;
            case 1:
                src = page->row1 + page->cursor * 2;
                break;
            case 2:
                src = page->row2 + page->cursor * 2;
                break;
            }
            strncpy(letter, src, 2);
            if (strncmp(src, "\x81\xe7", 2) == 0) {
                strncpy((char *)&title_name_entry_work->name[title_name_entry_work->letter_index * 2], "\x81@", 2);
            } else {
                strncpy((char *)&title_name_entry_work->name[title_name_entry_work->letter_index * 2], src, 2);
            }
            if (title_name_entry_work->letter_index < 7) {
                title_name_entry_work->letter_index++;
            } else {
                NameEntryPage *page_iter = (NameEntryPage *)title_name_entry_work->pages;
                s32 j;

                for (j = 0; j < title_name_entry_work->page_count; j++, page_iter++) {
                    page_iter->cursor = page_iter->count - 1;
                }
            }
            title_name_entry_work->row = 0;
        }
    } else if (PAD_BIT(pad_buttons[title_name_entry_work->port].pressed.buttons, 9) && title_name_entry_resume_requested == 0) {
        erased = title_name_entry_work->letter_index != 0;
        if (title_name_entry_work->letter_index == 7 && title_name_entry_work->last_char != 0) {
            title_name_entry_work->last_char = 0;
            title_name_entry_work->last_char_trail = 0;
        } else {
            if (title_name_entry_work->letter_index != 0) {
                title_name_entry_work->letter_index--;
            }
            for (i = title_name_entry_work->letter_index; i <= 7; i++) {
                if (i < 7) {
                    title_name_entry_work->name[i * 2] = title_name_entry_work->name[i * 2 + 2];
                    title_name_entry_work->name[i * 2 + 1] = title_name_entry_work->name[i * 2 + 3];
                } else {
                    title_name_entry_work->name[i * 2] = 0;
                    title_name_entry_work->name[i * 2 + 1] = 0;
                }
            }
        }
        title_name_entry_work->row = 0;
        pos = title_name_entry_work->letter_index;
    } else if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 3) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 3)) {
        if (title_name_entry_work->page == 0) {
            title_name_entry_work->page = title_name_entry_work->page_count - 1;
        } else {
            title_name_entry_work->page--;
        }
        title_name_entry_work->row = 0;
    } else if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 2) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 2)) {
        if (title_name_entry_work->page == title_name_entry_work->page_count - 1) {
            title_name_entry_work->page = 0;
        } else {
            title_name_entry_work->page++;
        }
        title_name_entry_work->row = 0;
    } else if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 0) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 0) ||
               PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 8)) {
        if (page->cursor == 0) {
            page->cursor = page->count - 1;
        } else {
            page->cursor--;
        }
        title_name_entry_work->row = 0;
    } else if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 1) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 1) ||
               PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 9)) {
        if (page->cursor == page->count - 1) {
            page->cursor = 0;
        } else {
            page->cursor++;
        }
        title_name_entry_work->row = 0;
    } else if (PAD_BIT(pad_buttons[title_name_entry_work->port].pressed.buttons, 11)) {
        changed = 1;
        title_name_entry_work->row++;
        if (title_name_entry_work->row > 2) {
            title_name_entry_work->row = 0;
        } else if (title_name_entry_work->row == 1) {
            if (page->row1 == NULL) {
                changed = 0;
                title_name_entry_work->row = 0;
            } else if (strncmp(page->row1 + page->cursor * 2, "\x81@", 2) == 0) {
                changed = 0;
                title_name_entry_work->row = 0;
            }
        } else if (title_name_entry_work->row == 2) {
            if (page->row2 == NULL) {
                title_name_entry_work->row = 0;
            } else if (strncmp(page->row2 + page->cursor * 2, "\x81@", 2) == 0) {
                title_name_entry_work->row = 0;
            }
        }
    }
    {
        s32 previous = title_name_entry_work->dial_speed;

        title_name_entry_work->dial_speed = pad_axes[title_name_entry_work->port].held.stickX >> 2;
        if (title_name_entry_work->dial_speed == 0) {
            if (pad_axes[title_name_entry_work->port].held.stickX > 0) {
                title_name_entry_work->dial_speed = 1;
            } else if (pad_axes[title_name_entry_work->port].held.stickX < 0) {
                title_name_entry_work->dial_speed = -1;
            } else {
                title_name_entry_work->dial_speed = previous < 0 ? -1 : 1;
            }
        }
        title_name_entry_work->dial_angle -= title_name_entry_work->dial_speed;
    }
    {
        s32 diff = title_name_entry_work->letter_index * 56 + 98 - title_name_entry_work->cursor_x;
        f64 step = 0.3 * diff;

        if ((s32)step != 0) {
            title_name_entry_work->cursor_x += step;
        } else {
            title_name_entry_work->cursor_x += diff < 0 ? -1 : diff > 0;
        }
    }
    if (title_name_entry_work->up_arrow_timer != 0) {
        title_name_entry_work->up_arrow_timer--;
    }
    if (title_name_entry_work->down_arrow_timer != 0) {
        title_name_entry_work->down_arrow_timer--;
    }
    if (title_name_entry_work->left_arrow_timer != 0) {
        title_name_entry_work->left_arrow_timer--;
    }
    if (title_name_entry_work->right_arrow_timer != 0) {
        title_name_entry_work->right_arrow_timer--;
    }
    if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 3) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 3)) {
        title_name_entry_work->up_arrow_timer = 8;
    }
    if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 2) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 2)) {
        title_name_entry_work->down_arrow_timer = 8;
    }
    if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 0) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 0) ||
        PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 8)) {
        title_name_entry_work->left_arrow_timer = 8;
    }
    if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 1) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 1) ||
        PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 9)) {
        title_name_entry_work->right_arrow_timer = 8;
    }
    if (added) {
        GXColor color = {0, 255, 255, 0};

        name_entry_fly_letter(pos, letter, color);
    }
    if (erased) {
        title_name_entry_work->erase_bits |= 0x80000000U >> pos;
    }
    if (added) {
        title_name_entry_work->dial_pulse_timer = 12;
    }
    if (added) {
        sound_se_play(0xA9010F00);
    }
    if (erased) {
        sound_se_play(0xA9010200);
    }
    if (changed) {
        sound_se_play(0xA9010000);
    }
    if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 3) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 3) ||
        PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 2) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 2)) {
        sound_se_play(0xA9010000);
    }
    if (PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 0) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 0) ||
        PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 8) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.buttons, 1) ||
        PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 1) || PAD_BIT(pad_buttons[title_name_entry_work->port].repeat.analog, 9)) {
        sound_se_play(0xA9010000);
    }
    if (title_name_entry_resume_requested != 0) {
        sound_se_play(0xA9010200);
        FLAG_CLEAR(title_name_entry_work->flags, 31);
    }
    title_name_entry_resume_requested = 0;
}
/* fzgx:end title_name_entry_main_task */

/* fzgx:begin title_name_entry_disp_main_task */
/* Colors use a packed word at the font boundary and signed byte channels internally. */
struct NameEntryColor {
    s8 channels[4];
};










#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
static inline f32 name_entry_pulse_scale(u8 c) {
    if (c > 9) {
        return (0.5 + (f32)(c - 10) / 6.0);
    }
    return (0.5 + (f32)(10 - c) / 20.0);
}
void title_name_entry_disp_main_task(void *context) {
    FontDrawPacket packet;
    u8 buf[3];
    f32 pulse_scale;
    f32 cursor_scale;
    u32 slot_x;
    u32 slot_index;
    u32 empty_slot;
    u32 empty_slot_x;
    u8 *text;
    NameEntryPage *alphabet;
    font_reset();
    {
        alphabet = (NameEntryPage *)title_name_entry_work->pages + title_name_entry_work->page;
        if (title_name_entry_work->dial_pulse_timer != 0) {
            pulse_scale = name_entry_pulse_scale(title_name_entry_work->dial_pulse_timer);
            title_name_entry_work->dial_pulse_timer--;
        } else {
            pulse_scale = 1.0f;
        }
        SelS_DispSpriteBG();
        if (mode_current != 3) {
            packet = sprite_default_packet;
            packet.image = 0x8F0C;
            packet.x = 167.0f;
            packet.y = 38.0f;
            packet.z = 0.5f;
            packet.flags = 0xA;
            SprToBuf(&packet);
        }
        if (!FLAG_BIT(title_name_entry_work->flags, 31)) {
#if VERSION == VERSION_PAL
            char *prompts[6] = {
                "Please enter your name.",
                "Bitte gib deinen Namen ein.",
                "Veuillez entrer votre nom.",
                "Introduce tu nombre.",
                "Inserisci il tuo nome.",
                "\x96\xbc\x91O\x82\xf0\x93\xfc\x82\xea\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
            };

            sels_disp_message_bar(prompts[main_language]);
#else
            if (main_language == 5) {
                sels_disp_message_bar("\x96\xbc\x91O\x82\xf0\x93\xfc\x82\xea\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42");
            } else {
                sels_disp_message_bar("Please enter your name.  ");
            }
#endif
        } else {
            sels_disp_message_bar((void *)sels_wait_messages[main_language]);
        }
        sels_disp_button_guide(VERSION_SELECT(0x18000000U, 0x14000000U, 0x18000000U));
        packet = sprite_default_packet;
        packet.image = 0x8F0A;
        packet.x = 0.0f;
        packet.y = 68.0f;
        packet.z = 10.1999998f;
        SprToBuf(&packet);
        packet.x = 320.0f;
        packet.flags |= 0x80000;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x8F08;
        packet.x = 140.0f;
        packet.y = 98.0f;
        packet.z = 0.189999998f;
        SprToBuf(&packet);
        packet.x = 320.0f;
        packet.flags |= 0x80000;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x8F05;
        packet.x = 320.0f;
        packet.y = 178.0f;
        packet.z = 0.180000007f;
        packet.flags = 0xA;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x8F06;
        packet.x = 320.0f;
        packet.y = 178.0f;
        packet.z = 0.170000002f;
        packet.flags = 0xA;
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x8F0B;
        slot_index = 0;
        slot_x = 0x62;
        packet.y = 352.0f;
        packet.z = 0.159999996f;
        do {
            packet.x = slot_x;
            SprToBuf(&packet);
            slot_index += 1;
            slot_x += 0x38;
        } while (slot_index < 8);
        packet = sprite_default_packet;
        packet.image = 0x8F07;
        packet.x = 320.0f;
        packet.y = 178.0f;
        packet.z = 0.150000006f;
        packet.flags = 0xA;
        packet.rotation_z = ((title_name_entry_work->dial_angle << 8) & 0xFF00);
        if ((1.0) != pulse_scale) {
            packet.scale_y = pulse_scale;
            packet.scale_x = pulse_scale;
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.x = 320.0f;
        packet.z = 0.140000001f;
        packet.flags = 0xA;
        packet.image = 0x8F0D;
        packet.y = 110.0f;
        {
            u32 v = title_name_entry_work->up_arrow_timer;
            struct NameEntryColor up_color = {0, 0, 0, 0};
                        up_color.channels[0] = (v * 0x10) & 0xF0;
            up_color.channels[1] = (v * 0x10) & 0xF0;
            up_color.channels[2] = (v * 0x10) & 0xF0;
            *(u32 *)&packet.color_add = *(u32 *)&up_color;
            packet.scale_x = packet.scale_y = 1.0 + v / 12.0;
        }
        SprToBuf(&packet);
        packet.y = 250.0f;
        packet.image = 0x8F02;
        {
            u32 v = title_name_entry_work->down_arrow_timer;
            struct NameEntryColor down_color = {0, 0, 0, 0};
                        down_color.channels[0] = (v * 0x10) & 0xF0;
            down_color.channels[1] = (v * 0x10) & 0xF0;
            down_color.channels[2] = (v * 0x10) & 0xF0;
            *(u32 *)&packet.color_add = *(u32 *)&down_color;
            packet.scale_x = packet.scale_y = 1.0 + v / 12.0;
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.y = 180.0f;
        packet.z = 0.140000001f;
        packet.x = 250.0f;
        packet.flags = 0xA;
        packet.image = 0x8F04;
        {
            u32 v = title_name_entry_work->left_arrow_timer;
            struct NameEntryColor left_color = {0, 0, 0, 0};
                        left_color.channels[0] = (v * 0x10) & 0xF0;
            left_color.channels[1] = (v * 0x10) & 0xF0;
            left_color.channels[2] = (v * 0x10) & 0xF0;
            *(u32 *)&packet.color_add = *(u32 *)&left_color;
            packet.scale_x = packet.scale_y = 1.0 + v / 12.0;
        }
        SprToBuf(&packet);
        packet.x = 390.0f;
        packet.flags |= 0x80000;
        {
            u32 v = title_name_entry_work->right_arrow_timer;
            struct NameEntryColor right_color = {0, 0, 0, 0};
            right_color.channels[0] = (v * 0x10) & 0xF0;
            right_color.channels[1] = (v * 0x10) & 0xF0;
            right_color.channels[2] = (v * 0x10) & 0xF0;
            *(u32 *)&packet.color_add = *(u32 *)&right_color;
            packet.scale_x = packet.scale_y = 1.0 + v / 12.0;
        }
        SprToBuf(&packet);
        if (title_name_entry_work->letter_index != 7 || title_name_entry_work->last_char == 0) {
            packet = sprite_default_packet;
            packet.y = 378.0f;
            packet.image = 0x8F09;
            packet.z = 0.129999995f;
            cursor_scale = 1.1 + 0.25 * mathutil_sin((game_frame_count << 8) & 0xFF00);
            packet.flags = 0xA;
            packet.scale_y = cursor_scale;
            packet.scale_x = cursor_scale;
            empty_slot = title_name_entry_work->letter_index;
            empty_slot_x = (empty_slot * 0x38) + 0x7C;
            while (empty_slot < 8) {
                packet.x = empty_slot_x;
                SprToBuf(&packet);
                empty_slot_x += 0x38;
                empty_slot += 1;
            }
        }
        if (!FLAG_BIT(title_name_entry_work->flags, 31)) {
            packet = sprite_default_packet;
            packet.image = 0x8F00;
            packet.x = (title_name_entry_work->cursor_x);
            packet.y = 346.0f;
            packet.z = 0.119999997f;
            SprToBuf(&packet);
            packet.image = 0x8F01;
            packet.y = 397.0f;
            SprToBuf(&packet);
        }
        memset(buf, 0, 3);
        switch (title_name_entry_work->row) {
        case 0:
        default:
            text = (u8 *)(alphabet->row0 + alphabet->cursor * 2);
            break;
        case 1:
            text = (u8 *)(alphabet->row1 + alphabet->cursor * 2);
            break;
        case 2:
            text = (u8 *)(alphabet->row2 + alphabet->cursor * 2);
            break;
        }
        strncpy((char *)buf, (const char *)text, 2);
        font_reset();
        font_set_type(0x2A);
        font_set_align(9);
        font_set_pos((321.0f), 178.0f);
        {
            f64 t = 2.1666666666666665 * pulse_scale;
            font_set_scale(t, t);
        }
#if VERSION == VERSION_PAL
        font_enable_flags(0x80000000U);
#endif
        font_print((const char *)buf);
        packet = sprite_default_packet;
        packet.image = 0x8F03;
        packet.x = 118.0f;
        packet.y = 118.0f;
        packet.z = 0.189999998f;
        SprToBuf(&packet);
        font_reset();
        font_set_type(0x2A);
        font_set_pos((140.0f), 118.0f);
        {
            GXColor color = {0x00, 0xFF, 0xFF, 0x00};
            font_set_color(color);
        }
        if (main_language == 5) {
            font_set_scale((0.625f), 0.625f);
        } else {
            font_set_scale((0.5f), 0.5f);
            font_set_space_scale((0.300000012f));
            font_enable_flags(0x80000000U);
        }
        font_print(alphabet->label);
        SelS_DispPolygonBG((void *)1);
    }
}
/* fzgx:end title_name_entry_disp_main_task */

/* fzgx:begin title_name_entry_init */
/* Creates the letter object for one character of the name. */
static void name_entry_add_letter(u8 index, u8 *ch, GXColor *color) {
    struct NameEntryLetter *e;

    e = alloc_from_heap(__OSCurrHeap, 0x12, "name_entry.c", VERSION_SELECT(212, 312, 212));
    e->target_x = index * 0x38 + 0x7E;
    e->target_y = 0x17A;
    e->state = 2;
    e->timer = 0;
    e->x = e->target_x;
    e->y = e->target_y;
    e->letter[0] = ch[0];
    e->letter[1] = ch[1];
    e->color = *color;
    e->index = index;
    event_set("name_entry_fixed_letter", (TaskCallback)title_name_entry_fixed_letter_task, e, 0xB);
}

/* Gives an empty name the default name and creates its letter objects. */
static void name_entry_set_name_if_empty(void) {
    u32 i;

    if (title_name_entry_work->name[0] == 0) {
        if (main_language == 5) {
            strcpy((char *)title_name_entry_work->name, "\x83G\x83t\x83[\x83\x8d");
        } else {
            strcpy((char *)title_name_entry_work->name, "\x82\x65\x81|\x82y\x82\x64\x82q\x82n");
        }
        {
            GXColor color = {0x00, 0xFF, 0xFF, 0x00};

            event_set_manager(title_name_entry_work->disp_manager);
            for (i = 0; title_name_entry_work->name[i * 2] != 0; i++) {
                name_entry_add_letter(i, &title_name_entry_work->name[i * 2], &color);
            }
        }
        title_name_entry_work->letter_index = i;
    }
}
extern void scene_models_load(u32);
extern void title_name_entry_line_task();
extern void title_name_entry_main_task(void *context);
extern void title_name_entry_disp_main_task(void *context);

typedef union Word8 {
u32 w;
f32 f;
} Word8;
typedef struct NameEntryLineInit {
u8 page;
u8 pad_1[3];
u16 y;
Word8 glyph_size;
s8 port;
u8 pad_d[0x5];
u16 cursor_x;
u8 pad_14[0x4];
u32 unused_word;
u32 unused_second_word;
u8 pad_20[0x1b];
u8 page_count;
u32 pages;
} NameEntryLineInit;
void title_name_entry_init(TaskManager *main_manager, TaskManager *disp_manager, u8 port) {
    NameEntryLineInit *n;
    u32 i;
    u16 *clear;
    title_name_entry_work = (NameEntryWork *)alloc_from_heap(__OSCurrHeap, sizeof(NameEntryWork), "name_entry.c", VERSION_SELECT(0x4EF, 0x553, 0x4ED));
    av_copy_memset_lc(title_name_entry_work, 0, sizeof(*title_name_entry_work));
    title_name_entry_work->main_manager = main_manager;
    title_name_entry_work->disp_manager = disp_manager;
    event_set_manager(main_manager);
    title_name_entry_work->main_task = event_set("name_entry_main", title_name_entry_main_task, 0, 0xa);
    bitmap_load(0x8f);
    if (mode_current != 1) {
        bitmap_load(0x9a);
        bitmap_load(0x9e);
        scene_models_load(1);
    }
    event_set_manager(disp_manager);
    title_name_entry_work->disp_task = event_set("name_entry_disp_main", title_name_entry_disp_main_task, 0, 0xa);
#if VERSION == VERSION_PAL
    title_name_entry_work->pages = name_entry_pages[main_language];
    title_name_entry_work->page_count = name_entry_page_counts[main_language];
#else
    if (main_language == 5) {
        title_name_entry_work->pages = title_name_entry_japanese_pages;
        title_name_entry_work->page_count = 4;
    } else {
        title_name_entry_work->pages = title_name_entry_latin_pages;
        title_name_entry_work->page_count = 4;
    }
#endif
    for (i = 0; i < title_name_entry_work->page_count; i++) {
        n = (NameEntryLineInit *)alloc_from_heap(__OSCurrHeap, 0xc, "name_entry.c", VERSION_SELECT(421, 522, 421));
        av_copy_memset_lc(n, 0, 0xc);
        n->page = i;
        switch ((u8)i) {
        case 0:
            n->y = 0xb2;
            n->glyph_size.f = 32.0f;
            break;
        case 1:
            n->y = 0x114;
            n->glyph_size.f = 24.0f;
            break;
        case 2:
            n->y = 0x139;
            n->glyph_size.f = 18.0f;
            break;
        case 3:
            n->y = 0x54;
            n->glyph_size.f = 24.0f;
            break;
        }
        event_set("name_entry_line", (TaskCallback)title_name_entry_line_task, n, 0xb);
    }
    title_name_entry_work->port = port;
    clear = (u16 *)title_name_entry_work->pages;
    for (i = 0; i < title_name_entry_work->page_count; i++) {
        *clear = 0;
    }
    title_name_entry_work->cursor_x = 0x62;
    sound_se_play(0xa9100000U);
    title_name_entry_closing = 0;
    title_name_entry_resume_requested = 0;
}
/* fzgx:end title_name_entry_init */

/* fzgx:begin title_name_entry_update */













extern s32 name_entry_censor_name(u8 *);

s32 title_name_entry_update(void) {
    s32 bit;
    s32 res;
    u32 i;

    res = 0;
        if (FLAG_BIT(title_name_entry_work->flags, 30)) {
        {
            GXColor color = {0x00, 0xFF, 0xFF, 0x00};

            event_set_manager(title_name_entry_work->disp_manager);
            for (i = 0; title_name_entry_work->name[i * 2] != 0; i++) {
                name_entry_add_letter(i, &title_name_entry_work->name[i * 2], &color);
            }
        }
        FLAG_CLEAR(title_name_entry_work->flags, 30);
    }
    if (FLAG_BIT(title_name_entry_work->flags, 31)) {
        return 1;
    }
    if (FLAG_BIT(title_name_entry_work->flags, 29) || FLAG_BIT(title_name_entry_work->flags, 28)) {
        sound_se_play(0xA9010100);
        FLAG_CLEAR(title_name_entry_work->flags, 29);
        FLAG_CLEAR(title_name_entry_work->flags, 28);
        title_name_entry_work->flags |= 0x80000000;
        if (name_entry_censor_name((u8 *)title_name_entry_work + 0x28) != 0) {
            bit = 0;
            title_name_entry_work->flags |= 0x40000000;
            while (((u8 *)title_name_entry_work)[0x28 + bit * 2] != 0) {
                title_name_entry_work->erase_bits |= 0x80000000 >> bit;
                bit++;
            }
        }
        name_entry_set_name_if_empty();
        res = 1;
    }
    return res;
}

/* fzgx:end title_name_entry_update */

/* fzgx:begin title_name_entry_exit */
extern void scene_models_free(int value);
void title_name_entry_exit(void) {
    title_name_entry_closing = 1;
    event_set_manager(title_name_entry_work->main_manager);
    event_remove(title_name_entry_work->main_task);
    debug_text_clear();
    bitmap_free(0x8f);

    if (mode_current != 1) {
        if (mode_current != 3) {
            scene_models_free(1);
            bitmap_free(0x9a);
        }
        bitmap_free(0x9e);
    }

    event_set_manager(title_name_entry_work->disp_manager);
    event_remove(title_name_entry_work->disp_task);
    alloc_free_to_heap(__OSCurrHeap, title_name_entry_work, "name_entry.c", VERSION_SELECT(0x562, 0x5CA, 0x560));
    title_name_entry_work = 0;
}
/* fzgx:end title_name_entry_exit */

void title_name_entry_get_name(char *dest) {
    strcpy(dest, (const char *)title_name_entry_work->name);
}

void title_name_entry_resume(void) {
    title_name_entry_resume_requested = 1;
}
