#include "types.h"
#include "version.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"

/* The name-entry screen of the option menu: the character pages, the letter tasks, the input and the draw task. */

#include "font.h"
#include "rel/main_rel/task.h"

/* lbl_4_bss_5680: the name-entry work area */
typedef struct {
    u32 unk_0; /* 11 loads, 6 stores */
    u32 unk_4; /* 1 loads, 1 stores */
    u32 unk_8; /* 4 loads, 1 stores */
    u8 unk_C; /* 8 loads, 1 stores */
    u8 unk_D; /* 5 loads, 4 stores */
    u8 unk_E; /* 10 loads, 3 stores */
    u8 unk_F; /* 3 loads, 12 stores */
    s8 unk_10; /* 1 loads, 0 stores */
    u8 unk_11; /* 2 loads, 1 stores */
    u16 unk_12; /* 3 loads, 3 stores */
    u8 unk_14; /* 2 loads, 2 stores */
    u8 unk_15; /* 2 loads, 2 stores */
    u8 unk_16; /* 2 loads, 2 stores */
    u8 unk_17; /* 2 loads, 2 stores */
    u32 unk_18; /* 1 loads, 1 stores */
    u32 unk_1C; /* 1 loads, 1 stores */
    u32 unk_20; /* 3 loads, 2 stores */
    u8 pad_24[0x4];
    u8 name[0xE]; /* the name: two bytes for each character */
    u8 unk_36; /* 2 loads, 1 stores */
    u8 unk_37; /* 0 loads, 1 stores */
    u8 pad_38[0x2];
    u8 unk_3A; /* 2 loads, 2 stores */
    u8 unk_3B; /* 5 loads, 2 stores */
    u32 unk_3C; /* 4 loads, 2 stores */
} Obj_4_bss_5680_Target;

typedef struct { u8 r, g, b, a; } MenuColor;

/* One page of the character table: the cursor, the character count, up to three character rows and the page name. */
typedef struct {
    u16 cursor;
    u16 count;
    const char *rows[3];
    const char *label;
} NameEntryPage;

extern s16 lbl_1_bss_960;
extern s32 lbl_801A66B4;
extern u32 lbl_801A66A0;
extern u32 lbl_801A6410;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern GamePad lbl_1_bss_9F8[4];
/* The analog inputs of one port; only the stick is read here. */
typedef struct PadStick {
    s8 stickX;
    u8 pad_1[0xF];
} PadStick;
extern PadStick lbl_1_bss_A48[];
extern u32 lbl_1_data_418D4[];

extern void *fn_1_45D0(u32, u32, const char *, u32);
extern void fn_1_46B4(u32, u32, const char *, int);
extern void fn_1_435C(u32);
extern u32 fn_1_426C(u32);
extern u32 fn_1_4060(void);
extern void fn_1_411A4(u32);
extern u32 fn_1_412A0(u32);
extern void fn_1_47F74(s32);
extern u32 fn_1_48140(u32);
extern u32 fn_1_A8F78(void);
extern void fn_1_A2D84(u32);
extern s32 fn_1_14CEB8(u32);
extern u32 fn_1_134AD4(void);
extern void fn_1_133DBC(void *);
extern void fn_1_1380F0(void *);
extern u32 fn_1_13ABA8(u32);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495C8(u8);
extern void fn_1_49514(MenuColor);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_4954C(f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_4A0D8(const char *);
extern f32 lbl_8006D188(s16);
extern u32 fn_800793D4(void *, s32, u32);
extern u32 strcpy(void *, const void *);
extern char *strstr(const char *, const char *);
extern char *strncat(char *, const char *, size_t);
extern void *memset(void *, int, u32);
extern char *strncpy(char *, const char *, size_t);
extern char *strcat(char *, const char *);
extern s32 strncmp(const char *, const char *, size_t);
extern int sprintf(char *, const char *, ...);
extern size_t strlen(const char *);

const char lbl_4_rodata_410[] = "\211p\220\224";
const char lbl_4_rodata_418[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r"
    "\202s\202t\202u\202v\202w\202x\202y\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202"
    "\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202"
    "\224\202\225\202\226\202\227\202\230\202\231\202\232\202O\202P\202Q\202R\202S\202T\202U\202V\202"
    "W\202X\201\347\201\350";
const char lbl_4_rodata_49C[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o"
    "\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\201@\201@\201@\201@\201@\201@\201@\201@\201@"
    "\201@\201@\201@";
const char lbl_4_rodata_520[] = "\213L\215\206";
const char lbl_4_rodata_528[] =
    "\201A\201B\201L\201M\201E\201C\201D\201F\201G\201H\201I\201{\201|\201^\201\201\201\203\201\204"
    "\201O\201Q\201`\201b\201u\201v\201i\201j\201o\201p\201m\201n\201\217\201\220\201\223\201\224\201"
    "\225\201\226\201\227\201\347\201\350";
const char lbl_4_rodata_578[] = "\202\320\202\347\202\252\202\310";
const char lbl_4_rodata_584[] =
    "\202\240\202\242\202\244\202\246\202\250\202\251\202\253\202\255\202\257\202\261\202\263\202\265"
    "\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\310\202\311\202\312\202\313"
    "\202\314\202\315\202\320\202\323\202\326\202\331\202\334\202\335\202\336\202\337\202\340\202\342"
    "\202\344\202\346\202\347\202\350\202\351\202\352\202\353\202\355\202\356\202\357\202\360\202\361"
    "\202\252\202\254\202\256\202\260\202\262\202\264\202\266\202\270\202\272\202\274\202\276\202\300"
    "\202\303\202\305\202\307\202\316\202\321\202\324\202\327\202\332\202\317\202\322\202\325\202\330"
    "\202\333\202\237\202\241\202\243\202\245\202\247\202\301\202\341\202\343\202\345\202\354\201\347"
    "\201\350";
const char lbl_4_rodata_630[] =
    "\202\237\202\241\202\243\202\245\202\247\202\252\202\254\202\256\202\260\202\262\202\264\202\266"
    "\202\270\202\272\202\274\202\276\202\300\202\301\202\305\202\307\201@\201@\201@\201@\201@\202"
    "\316\202\321\202\324\202\327\202\332\201@\201@\201@\201@\201@\202\341\202\343\202\345\201@\201@"
    "\201@\201@\201@\202\354\201@\201@\201@\201@\202\251\202\253\202\255\202\257\202\261\202\263\202"
    "\265\202\267\202\271\202\273\202\275\202\277\202\302\202\304\202\306\202\317\202\322\202\325\202"
    "\330\202\333\202\315\202\320\202\323\202\326\202\331\202\240\202\242\202\244\202\246\202\250\202"
    "\302\202\342\202\344\202\346\202\355\201@\201@";
const char lbl_4_rodata_6DC[] =
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\202\303"
    "\201@\201@\201@\201@\201@\201@\201@\202\317\202\322\202\325\202\330\202\333\201@\201@\201@\201@"
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@"
    "\201@\201@\201@\201@\201@\201@\201@\202\301\201@\201@\202\315\202\320\202\323\202\326\202\331"
    "\202\316\202\321\202\324\202\327\202\332\201@\201@\201@\201@\201@\202\303\201@\201@\201@\201@"
    "\201@\201@";
const char lbl_4_rodata_788[] = "\203J\203^\203J\203i";
const char lbl_4_rodata_794[] =
    "\203A\203C\203E\203G\203I\203J\203L\203N\203P\203R\203T\203V\203X\203Z\203\134\203^\203`\203c"
    "\203e\203g\203i\203j\203k\203l\203m\203n\203q\203t\202\326\203z\203}\203~\203\200\203\201\203"
    "\202\203\204\203\206\203\210\203\211\203\212\203\213\203\214\203\215\203\217\203\220\203\221\203"
    "\222\203\223\203\224\203K\203M\203O\203Q\203S\203U\203W\203Y\203[\203]\203_\203a\203d\203f\203h"
    "\203o\203r\203u\202\327\203{\203p\203s\203v\202\330\203|\203@\203B\203D\203F\203H\203\225\203"
    "\226\203b\203\203\203\205\203\207\203\216\201\347\201\350";
const char lbl_4_rodata_848[] =
    "\203@\203B\203D\203F\203H\203K\203M\203O\203Q\203S\203U\203W\203Y\203[\203]\203_\203a\203b\203f"
    "\203h\201@\201@\201@\201@\201@\203o\203r\203u\202\327\203{\201@\201@\201@\201@\201@\203\203\203"
    "\205\203\207\201@\201@\201@\201@\201@\203\216\201@\201@\201@\201@\203E\203J\203L\203N\203P\203R"
    "\203T\203V\203X\203Z\203\134\203^\203`\203c\203e\203g\203p\203s\203v\202\330\203|\203n\203q\203t"
    "\202\326\203z\203A\203C\203E\203G\203I\203J\203P\203c\203\204\203\206\203\210\203\217\201@\201@";
const char lbl_4_rodata_8FC[] =
    "\201@\201@\203\224\201@\201@\203\225\201@\201@\203\226\201@\201@\201@\201@\201@\201@\201@\201@"
    "\203d\201@\201@\201@\201@\201@\201@\201@\203p\203s\203v\202\330\203|\201@\201@\201@\201@\201@"
    "\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\203D\203\225\201@\201@\203\226"
    "\201@\201@\201@\201@\201@\201@\201@\201@\203b\201@\201@\203n\203q\203t\202\326\203z\203o\203r"
    "\203u\202\327\203{\201@\201@\203\224\201@\201@\203K\203Q\203d\201@\201@\201@\201@\201@\201@";
const char lbl_4_rodata_9B0[] = "Capital Letters";
const char lbl_4_rodata_9C0[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r"
    "\202s\202t\202u\202v\202w\202x\202y\201\347\201\350";
const char lbl_4_rodata_9FC[] = "Small Letters";
const char lbl_4_rodata_A0C[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\201\347\201\350";
const char lbl_4_rodata_A48[] = "Signs";
const char lbl_4_rodata_A50[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F\201G\201L\201M\201O\201Q"
    "\201b\201i\201j\201m\201n\201o\201p\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201"
    "\350";
const char lbl_4_rodata_A94[] = "Numbers";
const char lbl_4_rodata_A9C[] = "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";

#if VERSION == VERSION_PAL
const char name_entry_german_capitals_label[] = "Gro\337buchstaben";
const char name_entry_german_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\304\206\326\206\334\201\347\201\350";
const char name_entry_german_small_label[] = "Kleinbuchstaben";
const char name_entry_german_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\337\206\344\206\366\206\374\201\347\201\350";
const char name_entry_german_signs_label[] = "Zeichen";
const char name_entry_german_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201\350";
const char name_entry_german_numbers_label[] = "Zahlen";
const char name_entry_german_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
const char name_entry_french_capitals_label[] = "Majuscules";
const char name_entry_french_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\302\206\300\206\304\206\307\206\311\206\310\206\312\206\313\206\316\206\317"
    "\206\324\206\275\206\326\206\331\206\333\206\334\201\347\201\350";
const char name_entry_french_small_label[] = "Minuscules";
const char name_entry_french_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\342\206\340\206\344\206\347\206\351\206\350\206\352\206\353\206\356\206\357"
    "\206\364\206\276\206\366\206\371\206\373\206\374\201\347\201\350";
const char name_entry_french_signs_label[] = "Symboles";
const char name_entry_french_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201\350";
const char name_entry_french_numbers_label[] = "Chiffres";
const char name_entry_french_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
const char name_entry_spanish_capitals_label[] = "May\372sculas";
const char name_entry_spanish_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\301\206\311\206\315\206\321\206\323\206\332\206\334\201\347\201\350";
const char name_entry_spanish_small_label[] = "Min\372sculas";
const char name_entry_spanish_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\341\206\351\206\355\206\361\206\363\206\372\206\374\201\347\201\350";
const char name_entry_spanish_signs_label[] = "S\355mbolos";
const char name_entry_spanish_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\206\277\206\241\201\347\201\350";
const char name_entry_spanish_numbers_label[] = "N\372meros";
const char name_entry_spanish_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
const char name_entry_italian_capitals_label[] = "Maiuscole";
const char name_entry_italian_capitals[] =
    "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k"
    "\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w"
    "\202x\202y\206\300\206\310\206\311\206\314\206\322\206\331\201\347\201\350";
const char name_entry_italian_small_label[] = "Minuscole";
const char name_entry_italian_small[] =
    "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214"
    "\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230"
    "\202\231\202\232\206\340\206\350\206\351\206\354\206\362\206\371\201\347\201\350";
const char name_entry_italian_signs_label[] = "Simboli";
const char name_entry_italian_signs[] =
    "\201C\201D\201H\201I\201{\201|\201^\201_\201\201\201\203\201\204\201F"
    "\201G\201L\201M\201O\201Q\201b\201i\201j\201m\201n\201o\201p"
    "\201\220\201\223\201\224\201\225\201\226\201\227\201\347\201\350";
const char name_entry_italian_numbers_label[] = "Numeri";
const char name_entry_italian_numbers[] =
    "\202O\202P\202Q\202R\202S\202T\202U\202V\202W\202X\201\347\201\350";
#endif

/* The character pages of the Japanese version: letters and digits, symbols, hiragana, katakana. */
NameEntryPage lbl_4_data_2F78[4] = {
    {0, 0x40, {lbl_4_rodata_418, lbl_4_rodata_49C, NULL}, lbl_4_rodata_410},
    {0, 0x26, {lbl_4_rodata_528, NULL, NULL}, lbl_4_rodata_520},
    {0, 0x55, {lbl_4_rodata_584, lbl_4_rodata_630, lbl_4_rodata_6DC}, lbl_4_rodata_578},
    {0, 0x58, {lbl_4_rodata_794, lbl_4_rodata_848, lbl_4_rodata_8FC}, lbl_4_rodata_788},
};

/* The character pages of the other versions: capital letters, small letters, signs, numbers. */
NameEntryPage lbl_4_data_2FC8[4] = {
    {0, 0x1C, {lbl_4_rodata_9C0, NULL, NULL}, lbl_4_rodata_9B0},
    {0, 0x1C, {lbl_4_rodata_A0C, NULL, NULL}, lbl_4_rodata_9FC},
    {0, 0x20, {lbl_4_rodata_A50, NULL, NULL}, lbl_4_rodata_A48},
    {0, 0x0C, {lbl_4_rodata_A9C, NULL, NULL}, lbl_4_rodata_A94},
};

#if VERSION == VERSION_PAL
/* The character pages of the other PAL languages, in the same order. */
NameEntryPage name_entry_pages_german[4] = {
    {0, 0x1F, {name_entry_german_capitals, NULL, NULL}, name_entry_german_capitals_label},
    {0, 0x20, {name_entry_german_small, NULL, NULL}, name_entry_german_small_label},
    {0, 0x20, {name_entry_german_signs, NULL, NULL}, name_entry_german_signs_label},
    {0, 0x0C, {name_entry_german_numbers, NULL, NULL}, name_entry_german_numbers_label},
};

NameEntryPage name_entry_pages_french[4] = {
    {0, 0x2C, {name_entry_french_capitals, NULL, NULL}, name_entry_french_capitals_label},
    {0, 0x2C, {name_entry_french_small, NULL, NULL}, name_entry_french_small_label},
    {0, 0x20, {name_entry_french_signs, NULL, NULL}, name_entry_french_signs_label},
    {0, 0x0C, {name_entry_french_numbers, NULL, NULL}, name_entry_french_numbers_label},
};

NameEntryPage name_entry_pages_spanish[4] = {
    {0, 0x23, {name_entry_spanish_capitals, NULL, NULL}, name_entry_spanish_capitals_label},
    {0, 0x23, {name_entry_spanish_small, NULL, NULL}, name_entry_spanish_small_label},
    {0, 0x22, {name_entry_spanish_signs, NULL, NULL}, name_entry_spanish_signs_label},
    {0, 0x0C, {name_entry_spanish_numbers, NULL, NULL}, name_entry_spanish_numbers_label},
};

NameEntryPage name_entry_pages_italian[4] = {
    {0, 0x22, {name_entry_italian_capitals, NULL, NULL}, name_entry_italian_capitals_label},
    {0, 0x22, {name_entry_italian_small, NULL, NULL}, name_entry_italian_small_label},
    {0, 0x20, {name_entry_italian_signs, NULL, NULL}, name_entry_italian_signs_label},
    {0, 0x0C, {name_entry_italian_numbers, NULL, NULL}, name_entry_italian_numbers_label},
};

/* The pages of each language (lbl_801A66B4), and how many it has. */
NameEntryPage *name_entry_pages[6] = {
    lbl_4_data_2FC8,
    name_entry_pages_german,
    name_entry_pages_french,
    name_entry_pages_spanish,
    name_entry_pages_italian,
    lbl_4_data_2F78,
};
s32 name_entry_page_counts[6] = {4, 4, 4, 4, 4, 4};
#endif

Obj_4_bss_5680_Target *lbl_4_bss_5680 = NULL;
u8 lbl_4_bss_5684;
u8 lbl_4_bss_5685;

/* fzgx:begin fn_4_ADF4 */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#pragma pack(1)
struct fn_8_D630_obj {
u8 unk_0;
u8 unk_1;
char name[2];
u16 unk_4;
u16 unk_6;
u16 unk_8;
u16 unk_A;
u8 unk_C;
MenuColor color;
};
#pragma pack()
static inline s32 fn_4_ADF4_sign(s32 x) { return x < 0 ? -1 : x > 0; }
void fn_4_ADF4(struct fn_8_D630_obj *arg0)
{
struct fn_8_D630_obj *p;
u8 name[4];
MenuColor ph;
FontDrawPacket loc_20;
f32 f;
f32 scale;
u32 t;
u32 n2;
s32 e;
p = arg0;
if (lbl_4_bss_5684 != 0) {
fn_1_46B4(lbl_801A6410, (u32)p, "name_entry.c", VERSION_SELECT(251, 351, 251));
fn_1_4060();
return;
}
n2 = (p->unk_C + 1) & 0x1F;
t = lbl_4_bss_5680->unk_20;
/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
if (PPC_RLWNM(t, n2, 31, 31) != 0) {
if (p->unk_0 != 1 || p->unk_1 != 0x18) {
p->unk_0 = 4;
p->unk_1 = 0x10;
lbl_4_bss_5680->unk_20 &= ~(0x80000000U >> p->unk_C);
if (strncmp(p->name, "\x81@", 2) == 0) {
strncpy(p->name, "\x81\xe7", 2);
name[0] = p->name[0];
name[1] = p->name[1];
}
}
}
name[0] = p->name[0];
name[1] = p->name[1];
name[2] = 0;
fn_1_49410();
fn_1_494DC(0x2A);
fn_1_495C8(9);
switch (p->unk_0) {
case 1:
{
u16 c4 = p->unk_4;
s32 t4 = p->unk_8 - c4;
f64 dd = 0.21 * t4;
if ((s32)dd != 0) {
p->unk_4 = (c4 + dd);
} else {
e = fn_4_ADF4_sign(t4);
p->unk_4 += e;
}
{
u16 c6 = p->unk_6;
s32 t6 = p->unk_A - c6;
dd = 0.21 * t6;
if ((s32)dd != 0) {
p->unk_6 = (c6 + dd);
} else {
e = fn_4_ADF4_sign(t6);
p->unk_6 += e;
}
}
}
fn_1_49514(p->color);
fn_1_496FC(p->unk_4, p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (0.5 + (0x18 - p->unk_1) / 48.0f);
fn_1_4955C(scale_d, scale_d);
}
if (p->unk_1 == 1) {
p->unk_0 = 2;
p->unk_4 = p->unk_8;
p->unk_6 = p->unk_A;
}
break;
case 2:
if (p->unk_1 == 0) {
p->unk_1 = 4;
fn_1_A2D84(0xA9010100);
}
ph = p->color;
{
f32 quarter = 0.25f;
f = p->unk_1 * quarter;
{
ph.r += (255 - ph.r) * f;
ph.g += (255 - ph.g) * f;
ph.b += (255 - ph.b) * f;
}
}
fn_1_49514(ph);
fn_1_496FC(p->unk_4, p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * f);
fn_1_4955C(scale_d, scale_d);
}
loc_20 = lbl_1_rodata_26F8;
loc_20.image = 0x8F09;
loc_20.x = p->unk_4;
loc_20.y = p->unk_6;
loc_20.z = 0.13f;
loc_20.scale_x = loc_20.scale_y = (1.5 + 2.0 * f);
loc_20.flags = 0xA;
fn_1_4F734((FontDrawPacket *)&loc_20);
if (p->unk_1 == 1) {
p->unk_0 = 3;
if (strncmp(p->name, "\x81\xe7", 2) == 0) {
strncpy(p->name, "\x81@", 2);
name[0] = p->name[0];
name[1] = p->name[1];
}
}
break;
case 3:
fn_1_49514(p->color);
fn_1_496FC(p->unk_4, p->unk_6);
fn_1_4955C(1.6666666f, 1.6666666f);
break;
case 4:
if (p->unk_1 == 0) {
fn_1_46B4(lbl_801A6410, (u32)p, "name_entry.c", VERSION_SELECT(361, 461, 361));
fn_1_4060();
return;
}
fn_1_49514(p->color);
fn_1_496FC(p->unk_4, p->unk_6);
{
f64 scale_d = 1.6666666666666667 * (1.0 + 0.5 * (f32)(0x10 - p->unk_1));
fn_1_4955C(scale_d, scale_d);
}
{
f32 alpha = p->unk_1;
alpha *= 0.0625f;
fn_1_495A0(alpha);
}
break;
}
#if VERSION == VERSION_PAL
fn_1_495B0(0x80000000U);
#endif
fn_1_4A0D8((const char *)name);
p->unk_1--;
}
/* fzgx:end fn_4_ADF4 */

/* fzgx:begin fn_4_B528 */
typedef MenuColor Sig_fn_800081C8_Color;
extern GXColor fn_800081C8(Sig_fn_800081C8_Color, Sig_fn_800081C8_Color, f32);
extern char *lbl_801A63D0;

/* One line of letters on the screen (one per character page), created in fn_4_D1A8. */
typedef struct NameEntryLine {
    u8 page;
    s8 offset_x;
    u8 cursor;
    u8 pad_3;
    u16 y;
    f32 scale;
} NameEntryLine;

/* The glyph size of each column of the name line. */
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
void fn_4_B528(NameEntryLine *line) {
    NameEntryPage *page;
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
    MenuColor color;
    FontDrawPacket packet;

    fn_800793D4(lbl_801A63D0, 0, 1024);
    text = lbl_801A63D0;
    if (lbl_4_bss_5684 != 0) {
        fn_1_46B4(lbl_801A6410, (u32)line, "name_entry.c", VERSION_SELECT(465, 566, 465));
        fn_1_4060();
        return;
    }
    fn_1_49410();
    fn_1_494DC(42);
    fn_1_495C8(9);
    fn_1_4966C(12.0f, 0.0f);
    page = &((NameEntryPage *)lbl_4_bss_5680->unk_3C)[line->page];
    if (page->cursor - 10 >= 0 && page->cursor + 11 <= page->count) {
        strncpy(text, page->rows[0] + (page->cursor - 10) * 2, 42);
    } else if (page->cursor < 10) {
        end = page->count + page->cursor - 10;
        if (end < 0) {
            strcpy(text, page->rows[0] + page->cursor * 2);
            strcat(text, page->rows[0]);
            strncat(text, page->rows[0], (end + 10) * 2);
        } else {
            strcpy(text, page->rows[0] + end * 2);
            end = page->cursor + 11;
            if (end > page->count) {
                strcat(text, page->rows[0]);
                strncat(text, page->rows[0], (end - page->count) * 2);
            } else {
                strncat(text, page->rows[0], end * 2);
            }
        }
    } else {
        strcpy(text, page->rows[0] + (page->cursor - 10) * 2);
        strncat(text, page->rows[0], (page->cursor + 11 - page->count) * 2);
    }
    if (line->page == lbl_4_bss_5680->unk_D) {
        left = lbl_801A63D0 + 44;
        right = lbl_801A63D0 + 88;
        strncpy(left, text + 6, 14);
        strncpy(right, text + 22, 14);
        sprintf(text, "%s\201@\201@\201@%s", left, right);
    }
    diff = line->page - lbl_4_bss_5680->unk_D;
    if (diff < 0) {
        diff += 4;
    }
    switch (diff) {
    case 0: {
        MenuColor white = {255, 255, 255, 0};
        target_y = 178;
        size = name_entry_glyph_size(0);
        color = white;
        break;
    }
    case 1: {
        MenuColor cyan = {0, 255, 255, 0};
        target_y = 276;
        size = name_entry_glyph_size(1);
        color = cyan;
        break;
    }
    case 2: {
        MenuColor cyan = {0, 255, 255, 0};
        target_y = 313;
        size = name_entry_glyph_size(2);
        color = cyan;
        break;
    }
    case 3: {
        MenuColor cyan = {0, 255, 255, 0};
        target_y = 84;
        size = name_entry_glyph_size(1);
        color = cyan;
        break;
    }
    }
    diff = target_y - line->y;
    step = 0.2 * diff;
    if ((s32)step != 0) {
        line->y = line->y + step;
    } else {
        line->y += fn_4_ADF4_sign(diff);
    }
    line->scale += 0.2 * (size - line->scale);
    if (line->cursor + 1 == page->cursor || line->cursor - 1 > page->cursor) {
        line->offset_x = 36;
    } else if (line->cursor - 1 == page->cursor || line->cursor + 1 < page->cursor) {
        line->offset_x = -36;
    }
    diff = -line->offset_x;
    step = 0.2 * diff;
    if ((s32)step != 0) {
        line->offset_x = line->offset_x + step;
    } else {
        line->offset_x += fn_4_ADF4_sign(diff);
    }
    line->cursor = page->cursor;
    mark = strstr(text, "\201\350");
    while (mark != NULL) {
        offset = (mark - text) / 2 - (strlen(text) - 1) / 4;
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F0E;
        packet.x = (f32)(line->offset_x + 320) + (f32)offset * line->scale;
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
        packet.scale_x = packet.scale_y = line->scale / 24.0;
        {
            MenuColor black = {0, 0, 0, 255};
            MenuColor white = {255, 255, 255, 255};
            packet.color = fn_800081C8(black, white, 1.0f);
        }
        fn_1_4F734(&packet);
        mark = strstr(mark + 2, "\201\350");
    }
    fn_1_496FC(line->offset_x + 320, line->y);
    fn_1_4955C(line->scale / 24.0, line->scale / 24.0);
    fn_1_49514(color);
    fn_1_4954C(10.0f);
    fn_1_4A0D8(text);
}
/* fzgx:end fn_4_B528 */

/* fzgx:begin fn_4_BC04 */
/* Creates the letter object that flies from the strip to its place in the name. */
static inline void name_entry_fly_letter(u8 index, const char *letter, MenuColor color) {
    struct fn_8_D630_obj *e = fn_1_45D0(lbl_801A6410, 0x12, "name_entry.c", VERSION_SELECT(212, 312, 212));

    e->unk_8 = index * 56 + 0x7E;
    e->unk_A = 0x17A;
    e->unk_0 = 1;
    e->unk_1 = 0x18;
    e->unk_4 = 0x140;
    e->unk_6 = 0xB2;
    e->name[0] = letter[0];
    e->name[1] = letter[1];
    e->color = color;
    e->unk_C = index;
    fn_1_435C(lbl_4_bss_5680->unk_8);
    fn_1_3F8C("name_entry_fixed_letter", (TaskCallback)fn_4_ADF4, e, 0xB);
}

void fn_4_BC04(void) {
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
    /* WARNING: compiler-diff device, not original code: the __rlwinm flag test. Retail loads lbl_4_bss_5680 again
     * after this check; with a plain `unk_0 >> 31` MWCC keeps the pointer (100 rows). */
    if (PPC_RLWINM(lbl_4_bss_5680->unk_0, 1, 31, 31) && lbl_4_bss_5685 == 0) {
        return;
    }
    page = (NameEntryPage *)lbl_4_bss_5680->unk_3C + lbl_4_bss_5680->unk_D;
    if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].pressed.buttons, 12)) {
        if (page->cursor == page->count - 1) {
            lbl_4_bss_5680->unk_0 |= 0x20000000;
            fn_1_A2D84(0xA9010F00);
        } else {
            NameEntryPage *end;

#if VERSION != VERSION_JPN
            lbl_4_bss_5680->unk_F = 0;
#endif
            end = (NameEntryPage *)lbl_4_bss_5680->unk_3C;
            for (i = 0; i < lbl_4_bss_5680->unk_3B; i++, end++) {
                end->cursor = end->count - 1;
            }
            fn_1_A2D84(0xA9010F00);
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].pressed.buttons, 8) && lbl_4_bss_5685 == 0) {
        if (page->cursor == page->count - 1) {
            lbl_4_bss_5680->unk_0 |= 0x20000000;
            fn_1_A2D84(0xA9010F00);
        } else {
            pos = lbl_4_bss_5680->unk_E;
            added = 1;
            if (lbl_4_bss_5680->unk_E == 7 && lbl_4_bss_5680->unk_36 != 0) {
                erased = 1;
            }
            switch (lbl_4_bss_5680->unk_F) {
            case 0:
                src = page->rows[0] + page->cursor * 2;
                break;
            case 1:
                src = page->rows[1] + page->cursor * 2;
                break;
            case 2:
                src = page->rows[2] + page->cursor * 2;
                break;
            }
            strncpy(letter, src, 2);
            if (strncmp(src, "\201\347", 2) == 0) {
                strncpy((char *)&lbl_4_bss_5680->name[lbl_4_bss_5680->unk_E * 2], "\201@", 2);
            } else {
                strncpy((char *)&lbl_4_bss_5680->name[lbl_4_bss_5680->unk_E * 2], src, 2);
            }
            if (lbl_4_bss_5680->unk_E < 7) {
                lbl_4_bss_5680->unk_E++;
            } else {
                NameEntryPage *end = (NameEntryPage *)lbl_4_bss_5680->unk_3C;
                s32 j;

                for (j = 0; j < lbl_4_bss_5680->unk_3B; j++, end++) {
                    end->cursor = end->count - 1;
                }
            }
            lbl_4_bss_5680->unk_F = 0;
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].pressed.buttons, 9) && lbl_4_bss_5685 == 0) {
        erased = lbl_4_bss_5680->unk_E != 0;
        if (lbl_4_bss_5680->unk_E == 7 && lbl_4_bss_5680->unk_36 != 0) {
            lbl_4_bss_5680->unk_36 = 0;
            lbl_4_bss_5680->unk_37 = 0;
        } else {
            if (lbl_4_bss_5680->unk_E != 0) {
                lbl_4_bss_5680->unk_E--;
            }
            for (i = lbl_4_bss_5680->unk_E; i <= 7; i++) {
                if (i < 7) {
                    lbl_4_bss_5680->name[i * 2] = lbl_4_bss_5680->name[i * 2 + 2];
                    lbl_4_bss_5680->name[i * 2 + 1] = lbl_4_bss_5680->name[i * 2 + 3];
                } else {
                    lbl_4_bss_5680->name[i * 2] = 0;
                    lbl_4_bss_5680->name[i * 2 + 1] = 0;
                }
            }
        }
        lbl_4_bss_5680->unk_F = 0;
        pos = lbl_4_bss_5680->unk_E;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 3)) {
        if (lbl_4_bss_5680->unk_D == 0) {
            lbl_4_bss_5680->unk_D = lbl_4_bss_5680->unk_3B - 1;
        } else {
            lbl_4_bss_5680->unk_D--;
        }
        lbl_4_bss_5680->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 2)) {
        if (lbl_4_bss_5680->unk_D == lbl_4_bss_5680->unk_3B - 1) {
            lbl_4_bss_5680->unk_D = 0;
        } else {
            lbl_4_bss_5680->unk_D++;
        }
        lbl_4_bss_5680->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 0) ||
               PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 8)) {
        if (page->cursor == 0) {
            page->cursor = page->count - 1;
        } else {
            page->cursor--;
        }
        lbl_4_bss_5680->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 1) ||
               PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 9)) {
        if (page->cursor == page->count - 1) {
            page->cursor = 0;
        } else {
            page->cursor++;
        }
        lbl_4_bss_5680->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].pressed.buttons, 11)) {
        changed = 1;
        lbl_4_bss_5680->unk_F++;
        if (lbl_4_bss_5680->unk_F > 2) {
            lbl_4_bss_5680->unk_F = 0;
        } else if (lbl_4_bss_5680->unk_F == 1) {
            if (page->rows[1] == NULL) {
                changed = 0;
                lbl_4_bss_5680->unk_F = 0;
            } else if (strncmp(page->rows[1] + page->cursor * 2, "\201@", 2) == 0) {
                changed = 0;
                lbl_4_bss_5680->unk_F = 0;
            }
        } else if (lbl_4_bss_5680->unk_F == 2) {
            if (page->rows[2] == NULL) {
                lbl_4_bss_5680->unk_F = 0;
            } else if (strncmp(page->rows[2] + page->cursor * 2, "\201@", 2) == 0) {
                lbl_4_bss_5680->unk_F = 0;
            }
        }
    }
    {
        s32 previous = lbl_4_bss_5680->unk_10;

        lbl_4_bss_5680->unk_10 = lbl_1_bss_A48[lbl_4_bss_5680->unk_C].stickX >> 2;
        if (lbl_4_bss_5680->unk_10 == 0) {
            if (lbl_1_bss_A48[lbl_4_bss_5680->unk_C].stickX > 0) {
                lbl_4_bss_5680->unk_10 = 1;
            } else if (lbl_1_bss_A48[lbl_4_bss_5680->unk_C].stickX < 0) {
                lbl_4_bss_5680->unk_10 = -1;
            } else {
                lbl_4_bss_5680->unk_10 = previous < 0 ? -1 : 1;
            }
        }
        lbl_4_bss_5680->unk_11 -= lbl_4_bss_5680->unk_10;
    }
    {
        s32 diff = lbl_4_bss_5680->unk_E * 56 + 98 - lbl_4_bss_5680->unk_12;
        f64 step = 0.3 * diff;

        if ((s32)step != 0) {
            lbl_4_bss_5680->unk_12 += step;
        } else {
            lbl_4_bss_5680->unk_12 += diff < 0 ? -1 : diff > 0;
        }
    }
    if (lbl_4_bss_5680->unk_14 != 0) {
        lbl_4_bss_5680->unk_14--;
    }
    if (lbl_4_bss_5680->unk_15 != 0) {
        lbl_4_bss_5680->unk_15--;
    }
    if (lbl_4_bss_5680->unk_16 != 0) {
        lbl_4_bss_5680->unk_16--;
    }
    if (lbl_4_bss_5680->unk_17 != 0) {
        lbl_4_bss_5680->unk_17--;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 3)) {
        lbl_4_bss_5680->unk_14 = 8;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 2)) {
        lbl_4_bss_5680->unk_15 = 8;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 0) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 8)) {
        lbl_4_bss_5680->unk_16 = 8;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 1) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 9)) {
        lbl_4_bss_5680->unk_17 = 8;
    }
    if (added) {
        MenuColor color = {0, 255, 255, 0};

        name_entry_fly_letter(pos, letter, color);
    }
    if (erased) {
        lbl_4_bss_5680->unk_20 |= 0x80000000U >> pos;
    }
    if (added) {
        lbl_4_bss_5680->unk_3A = 12;
    }
    if (added) {
        fn_1_A2D84(0xA9010F00);
    }
    if (erased) {
        fn_1_A2D84(0xA9010200);
    }
    if (changed) {
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 3) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 2)) {
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 0) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 8) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.buttons, 1) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_4_bss_5680->unk_C].repeat.analog, 9)) {
        fn_1_A2D84(0xA9010000);
    }
    if (lbl_4_bss_5685 != 0) {
        fn_1_A2D84(0xA9010200);
        lbl_4_bss_5680->unk_0 &= ~0x80000000U;
    }
    lbl_4_bss_5685 = 0;
}
/* fzgx:end fn_4_BC04 */

/* fzgx:begin fn_4_C768 */
/* Packet templates are copied in full, including the callback and texture fields. */
struct NameEntryPacketWords {
    u32 words[22];
};

/* Retail builds the add colour in signed byte channels (u8 channels reschedule the loads), then copies it as one word. */
struct NameEntryColor {
    s8 r, g, b, a;
};

static inline f32 name_entry_pulse_scale(u8 c) {
    if (c > 9) {
        return (0.5 + (f32)(c - 10) / 6.0);
    }
    return (0.5 + (f32)(10 - c) / 20.0);
}
void fn_4_C768(void) {

    FontDrawPacket packet;
    u8 buf[3];
    f32 pulse_scale;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 cursor_scale;
    u32 char_index;
    u32 empty_index;
    u32 text_index;
    u32 cursor_x;
    u8 *text;
    NameEntryPage *alphabet;
    fn_1_49410();
    {
        u8 c = lbl_4_bss_5680->unk_3A;
        alphabet = (NameEntryPage *)lbl_4_bss_5680->unk_3C + lbl_4_bss_5680->unk_D;
        if (c != 0) {
            pulse_scale = name_entry_pulse_scale(c);
            lbl_4_bss_5680->unk_3A--;
        } else {
            pulse_scale = 1.0f;
        }
        fn_1_134AD4();
        if (lbl_1_bss_960 != 3) {
            packet = lbl_1_rodata_26F8;
            packet.image = 0x8F0C;
            packet.x = (167.0f);
            packet.y = (38.0f);
            packet.z = (0.5f);
            packet.flags = 0xA;
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        if (((lbl_4_bss_5680->unk_0) >> 0x1FU) == 0) {
#if VERSION == VERSION_PAL
            char *prompts[6] = {
                "Please enter your name.",
                "Bitte gib deinen Namen ein.",
                "Veuillez entrer votre nom.",
                "Introduce tu nombre.",
                "Inserisci il tuo nome.",
                "\226\274\221O\202\360\223\374\202\352\202\304\202\255\202\276\202\263\202\242\201B",
            };

            fn_1_1380F0(prompts[lbl_801A66B4]);
#else
            if (lbl_801A66B4 == 5) {
                fn_1_1380F0("\x96\xbc\x91O\x82\xf0\x93\xfc\x82\xea\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42");
            } else {
                fn_1_1380F0("Please enter your name.  ");
            }
#endif
        } else {
            fn_1_1380F0((void *)lbl_1_data_418D4[lbl_801A66B4]);
        }
        fn_1_13ABA8(VERSION_SELECT(0x18000000U, 0x14000000U, 0x18000000U));
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F0A;
        packet.x = (0.0f);
        packet.y = (68.0f);
        packet.z = (10.1999998f);
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.x = (320.0f);
        packet.flags |= 0x80000;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F08;
        packet.x = (140.0f);
        packet.y = (98.0f);
        packet.z = (0.189999998f);
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.x = (320.0f);
        packet.flags |= 0x80000;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F05;
        packet.x = (320.0f);
        packet.y = (178.0f);
        packet.z = (0.180000007f);
        packet.flags = 0xA;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F06;
        packet.x = (320.0f);
        packet.y = (178.0f);
        packet.z = (0.170000002f);
        packet.flags = 0xA;
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F0B;
        empty_index = 0;
        char_index = 0x62;
        packet.y = (352.0f);
        packet.z = (0.159999996f);
        do {
            packet.x = char_index;
            fn_1_4F734((FontDrawPacket *)&packet);
            empty_index += 1;
            char_index += 0x38;
        } while (empty_index < 8);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F07;
        packet.x = (320.0f);
        packet.y = (178.0f);
        packet.z = (0.150000006f);
        packet.flags = 0xA;
        packet.rotation_z = ((lbl_4_bss_5680->unk_11 << 8) & 0xFF00);
        if ((1.0) != pulse_scale) {
            packet.scale_y = pulse_scale;
            packet.scale_x = pulse_scale;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = lbl_1_rodata_26F8;
        packet.x = (320.0f);
        packet.z = (0.140000001f);
        packet.flags = 0xA;
        packet.image = 0x8F0D;
        packet.y = (110.0f);
        {
            u32 v = lbl_4_bss_5680->unk_14;
            struct NameEntryColor tab_color = {0, 0, 0, 0};
                        tab_color.r = ((v * 0x10) & 0xF0);
            tab_color.g = ((v * 0x10) & 0xF0);
            tab_color.b = ((v * 0x10) & 0xF0);
            *(u32 *)&packet.color_add = *(u32 *)&tab_color;
            temp_f0 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0;
            packet.scale_x = temp_f0;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.y = (250.0f);
        packet.image = 0x8F02;
        {
            u32 v = lbl_4_bss_5680->unk_15;
            struct NameEntryColor left_color = {0, 0, 0, 0};
                        left_color.r = ((v * 0x10) & 0xF0);
            left_color.g = ((v * 0x10) & 0xF0);
            left_color.b = ((v * 0x10) & 0xF0);
            *(u32 *)&packet.color_add = *(u32 *)&left_color;
            temp_f0_2 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_2;
            packet.scale_x = temp_f0_2;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet = lbl_1_rodata_26F8;
        packet.y = (180.0f);
        packet.z = (0.140000001f);
        packet.x = (250.0f);
        packet.flags = 0xA;
        packet.image = 0x8F04;
        {
            u32 v = lbl_4_bss_5680->unk_16;
            struct NameEntryColor right_color = {0, 0, 0, 0};
                        right_color.r = ((v * 0x10) & 0xF0);
            right_color.g = ((v * 0x10) & 0xF0);
            right_color.b = ((v * 0x10) & 0xF0);
            *(u32 *)&packet.color_add = *(u32 *)&right_color;
            temp_f0_3 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_3;
            packet.scale_x = temp_f0_3;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.x = (390.0f);
        packet.flags |= 0x80000;
        {
            u32 v = lbl_4_bss_5680->unk_17;
            struct NameEntryColor cursor_color = {0, 0, 0, 0};
                        cursor_color.r = (u8)((v * 0x10) & 0xF0);
            cursor_color.g = (u8)((v * 0x10) & 0xF0);
            cursor_color.b = (u8)((v * 0x10) & 0xF0);
            *(u32 *)&packet.color_add = *(u32 *)&cursor_color;
            temp_f0_4 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_4;
            packet.scale_x = temp_f0_4;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        if (lbl_4_bss_5680->unk_E != 7 || lbl_4_bss_5680->unk_36 == 0) {
            packet = lbl_1_rodata_26F8;
            packet.y = (378.0f);
            packet.image = 0x8F09;
            packet.z = (0.129999995f);
            cursor_scale = 1.1 + 0.25 * lbl_8006D188((s16)((lbl_801A66A0 << 8) & 0xFF00));
            packet.flags = 0xA;
            packet.scale_y = cursor_scale;
            packet.scale_x = cursor_scale;
            text_index = lbl_4_bss_5680->unk_E;
            cursor_x = (text_index * 0x38) + 0x7C;
            while (text_index < 8) {
                packet.x = (f32)cursor_x;
                fn_1_4F734((FontDrawPacket *)&packet);
                cursor_x += 0x38;
                text_index += 1;
            }
        }
        if (((lbl_4_bss_5680->unk_0) >> 0x1FU) == 0) {
            /* WARNING: compiler-diff device, not original code (packet copy through a word view:
               the cast store ends the cached lbl_4_bss_5680 load; a plain FontDrawPacket copy is 141 words) */
            *(struct NameEntryPacketWords *)&packet =
                *(const struct NameEntryPacketWords *)&lbl_1_rodata_26F8;
            packet.image = 0x8F00;
            packet.x = (lbl_4_bss_5680->unk_12);
            packet.y = (346.0f);
            packet.z = (0.119999997f);
            fn_1_4F734((FontDrawPacket *)&packet);
            packet.image = 0x8F01;
            packet.y = (397.0f);
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        memset(buf, 0, 3);
        switch (lbl_4_bss_5680->unk_F) {
        case 0:
        default:
            text = (u8 *)(alphabet->rows[0] + alphabet->cursor * 2);
            break;
        case 1:
            text = (u8 *)(alphabet->rows[1] + alphabet->cursor * 2);
            break;
        case 2:
            text = (u8 *)(alphabet->rows[2] + alphabet->cursor * 2);
            break;
        }
        strncpy((char *)buf, (const char *)text, 2);
        fn_1_49410();
        fn_1_494DC(0x2A);
        fn_1_495C8(9);
        fn_1_496FC((321.0f), (178.0f));
        {
            f64 t = (2.1666666666666665) * pulse_scale;
            fn_1_4955C(t, t);
        }
#if VERSION == VERSION_PAL
        fn_1_495B0(0x80000000U);
#endif
        fn_1_4A0D8((const char *)buf);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8F03;
        packet.x = (118.0f);
        packet.y = (118.0f);
        packet.z = (0.189999998f);
        fn_1_4F734((FontDrawPacket *)&packet);
        fn_1_49410();
        fn_1_494DC(0x2A);
        fn_1_496FC((140.0f), (118.0f));
        {
            MenuColor color = {0x00, 0xFF, 0xFF, 0x00};
            fn_1_49514(color);
        }
        if (lbl_801A66B4 == 5) {
            fn_1_4955C((0.625f), (0.625f));
        } else {
            fn_1_4955C((0.5f), (0.5f));
            fn_1_49590((0.300000012f));
            fn_1_495B0(0x80000000U);
        }
        fn_1_4A0D8(alphabet->label);
        fn_1_133DBC((void *)1);
    }
}
/* fzgx:end fn_4_C768 */

/* fzgx:begin fn_4_D1A8 */
typedef union Word8 {
u32 w;
f32 f;
} Word8;
typedef struct Node {
u8 unk_0;
u8 pad_1[3];
u16 unk_4;
Word8 unk_8;
s8 unk_c;
u8 pad_d[0x5];
u16 unk_12;
u8 pad_14[0x4];
u32 unk_18;
u32 unk_1c;
u8 pad_20[0x1b];
u8 unk_3b;
u32 unk_3c;
} Node;

/* Creates the letter object for one character of the name. */
static inline void name_entry_add_letter(u8 index, const u8 *ch, MenuColor color) {
    struct fn_8_D630_obj *e;

    e = fn_1_45D0(lbl_801A6410, 0x12, "name_entry.c", VERSION_SELECT(212, 312, 212));
    e->unk_8 = index * 0x38 + 0x7E;
    e->unk_A = 0x17A;
    e->unk_0 = 2;
    e->unk_1 = 0;
    e->unk_4 = e->unk_8;
    e->unk_6 = e->unk_A;
    e->name[0] = ch[0];
    e->name[1] = ch[1];
    e->color = color;
    e->unk_C = index;
    fn_1_3F8C("name_entry_fixed_letter", (TaskCallback)fn_4_ADF4, e, 0xB);
}

/* Gives an empty name the default name and creates its letter objects. */
static void name_entry_set_default_name(void) {
    u8 *ptr;
    u32 i;

    ptr = lbl_4_bss_5680->name;
    if (*ptr == 0) {
        if (lbl_801A66B4 == 5) {
            strcpy(ptr, "\203G\203t\203[\203\215");
        } else {
            strcpy(ptr, "\202e\201|\202y\202d\202q\202n");
        }
        {
            MenuColor color = {0x00, 0xFF, 0xFF, 0x00};

            fn_1_435C(lbl_4_bss_5680->unk_8);
            i = 0;
            while (lbl_4_bss_5680->name[i * 2] != 0) {
                name_entry_add_letter(i, &lbl_4_bss_5680->name[i * 2], color);
                i++;
            }
        }
        lbl_4_bss_5680->unk_E = i;
    }
}

void fn_4_D1A8(u32 arg0, u32 arg1, u8 arg2) {
Node *n;
u32 i;

u16 *clear;
lbl_4_bss_5680 = (Obj_4_bss_5680_Target *)fn_1_45D0(lbl_801A6410, 0x40, "name_entry.c", VERSION_SELECT(1263, 1363, 1261));
fn_800793D4(lbl_4_bss_5680, 0, 0x40);
lbl_4_bss_5680->unk_4 = arg0;
lbl_4_bss_5680->unk_8 = arg1;
fn_1_435C(arg0);
lbl_4_bss_5680->unk_18 = fn_1_3F8C("name_entry_main", (TaskCallback)fn_4_BC04, 0, 0xa);
fn_1_47F74(0x8f);
if (lbl_1_bss_960 != 1) {
fn_1_47F74(0x9a);
fn_1_47F74(0x9e);
fn_1_411A4(1);
}
fn_1_435C(arg1);
lbl_4_bss_5680->unk_1C = fn_1_3F8C("name_entry_disp_main", (TaskCallback)fn_4_C768, 0, 0xa);
#if VERSION == VERSION_PAL
lbl_4_bss_5680->unk_3C = (u32)name_entry_pages[lbl_801A66B4];
lbl_4_bss_5680->unk_3B = name_entry_page_counts[lbl_801A66B4];
#else
if (lbl_801A66B4 == 5) {
lbl_4_bss_5680->unk_3C = (u32)lbl_4_data_2F78;
lbl_4_bss_5680->unk_3B = 4;
} else {
lbl_4_bss_5680->unk_3C = (u32)lbl_4_data_2FC8;
lbl_4_bss_5680->unk_3B = 4;
}
#endif
i = 0;
while (i < lbl_4_bss_5680->unk_3B) {
n = (Node *)fn_1_45D0(lbl_801A6410, 0xc, "name_entry.c", VERSION_SELECT(421, 522, 421));
fn_800793D4(n, 0, 0xc);
n->unk_0 = i;
switch ((u8)i) {
case 0:
n->unk_4 = 0xb2;
n->unk_8.f = name_entry_glyph_size(0);
break;
case 1:
n->unk_4 = 0x114;
n->unk_8.f = name_entry_glyph_size(1);
break;
case 2:
n->unk_4 = 0x139;
n->unk_8.f = name_entry_glyph_size(2);
break;
case 3:
n->unk_4 = 0x54;
n->unk_8.f = name_entry_glyph_size(1);
break;
}
fn_1_3F8C("name_entry_line", (TaskCallback)fn_4_B528, n, 0xb);
i++;
}
lbl_4_bss_5680->unk_C = arg2;
i = 0;
clear = (u16 *)lbl_4_bss_5680->unk_3C;
while (i < lbl_4_bss_5680->unk_3B) {
*clear = 0;
i++;
}
lbl_4_bss_5680->unk_12 = 0x62;
fn_1_A2D84(0xa9100000U);
lbl_4_bss_5684 = 0;
lbl_4_bss_5685 = 0;
}
/* fzgx:end fn_4_D1A8 */

/* fzgx:begin fn_4_D420 */
s32 fn_4_D420(void) {
    s32 bit;
    s32 res;
    u32 i;

    res = 0;
    if ((lbl_4_bss_5680->unk_0 >> 30) & 1) {
        {
            MenuColor color = {0x00, 0xFF, 0xFF, 0x00};

            fn_1_435C(lbl_4_bss_5680->unk_8);
            i = 0;
            while (lbl_4_bss_5680->name[i * 2] != 0) {
                name_entry_add_letter(i, &lbl_4_bss_5680->name[i * 2], color);
                i++;
            }
        }
        {
            u32 flags = lbl_4_bss_5680->unk_0;
            /* Retail reloads the target pointer after reading its flags. */
            /* WARNING: compiler-diff device, not original code (no-op pointer cast on the store target: retail reloads the pointer, carried from main) */
            (*(Obj_4_bss_5680_Target * *)&lbl_4_bss_5680)->unk_0 = flags & ~0x40000000;
        }
    }
    if (lbl_4_bss_5680->unk_0 >> 31) {
        return 1;
    }
    if (((lbl_4_bss_5680->unk_0 >> 29) & 1) || ((lbl_4_bss_5680->unk_0 >> 28) & 1)) {
        fn_1_A2D84(0xA9010100);
        lbl_4_bss_5680->unk_0 &= ~0x20000000;
        lbl_4_bss_5680->unk_0 &= ~0x10000000;
        lbl_4_bss_5680->unk_0 |= 0x80000000;
        if (fn_1_14CEB8((u32)lbl_4_bss_5680->name) != 0) {
            bit = 0;
            lbl_4_bss_5680->unk_0 |= 0x40000000;
            while (lbl_4_bss_5680->name[bit * 2] != 0) {
                lbl_4_bss_5680->unk_20 |= 0x80000000 >> bit;
                bit++;
            }
        }
        name_entry_set_default_name();
        res = 1;
    }
    return res;
}
/* fzgx:end fn_4_D420 */

/* fzgx:begin fn_4_D760 */
// Initialize the option name-entry state and dispatch the next menu resources.
void fn_4_D760(void) {
    lbl_4_bss_5684 = 1;
    fn_1_435C(lbl_4_bss_5680->unk_4);
    fn_1_426C(lbl_4_bss_5680->unk_18);
    fn_1_A8F78();
    fn_1_48140(143);

    if (lbl_1_bss_960 != 1) {
        if (lbl_1_bss_960 != 3) {
            fn_1_412A0(1);
            fn_1_48140(154);
        }
        fn_1_48140(158);
    }

    fn_1_435C(lbl_4_bss_5680->unk_8);
    fn_1_426C(lbl_4_bss_5680->unk_1C);
    fn_1_46B4(lbl_801A6410, (u32)lbl_4_bss_5680, "name_entry.c", VERSION_SELECT(1378, 1482, 1376));
    lbl_4_bss_5680 = 0;
}
/* fzgx:end fn_4_D760 */

/* fzgx:begin fn_4_D848 */
// Copies the name-entry data into the active name-entry buffer.
void fn_4_D848(u32 arg0) {
    strcpy((void *)arg0, lbl_4_bss_5680->name);
}
/* fzgx:end fn_4_D848 */

/* fzgx:begin fn_4_D878 */
void fn_4_D878(void) {
    lbl_4_bss_5685 = 1;
}
/* fzgx:end fn_4_D878 */
