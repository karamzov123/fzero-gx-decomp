#include "types.h"
#include "game/flag_bit.h"
#include "game/pad.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "font.h"
#include "rel/main_rel/__AXDSPTask.h"

typedef unsigned long size_t;

/* The work object of the name entry screen (one per screen, allocated in fn_8_F9E4). */
typedef struct {
    u32 unk_0; /* flags */
    u32 unk_4;
    u32 unk_8;
    u8 unk_C;
    u8 unk_D; /* alphabet index */
    u8 unk_E; /* name length */
    u8 unk_F; /* letter case */
    s8 unk_10;
    u8 unk_11; /* strip rotation */
    u16 unk_12; /* selection x */
    u8 unk_14; /* tab pulse */
    u8 unk_15; /* up pulse */
    u8 unk_16; /* left pulse */
    u8 unk_17; /* right pulse */
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u8 pad_24[0x4];
    u8 name[0xE];
    u8 unk_36; /* name complete */
    u8 unk_37;
    u8 pad_38[0x2];
    u8 unk_3A; /* letter pulse ticks */
    u8 unk_3B;
    u32 unk_3C; /* NameEntryAlphabet table */
} Obj_4_bss_5680_Target;
typedef Obj_4_bss_5680_Target Obj_10_bss_55CD8_Target;

/* One character page: cursor, character count, the three letter cases and the page title. */
typedef struct NameEntryAlphabet {
    u16 selected_character;
    u16 reserved;
    const char *capital;
    const char *small;
    const char *signs;
    const char *label;
} NameEntryAlphabet;

typedef struct NameEntryRGBA {
    u8 r, g, b, a;
} NameEntryRGBA;

extern s16 lbl_1_bss_960;
extern GamePad lbl_1_bss_9F8[4];
/* The analog inputs of one port; only the stick is read here. */
typedef struct PadStick {
    s8 stickX;
    u8 pad_1[0xF];
} PadStick;
extern PadStick lbl_1_bss_A48[];
extern s32 lbl_801A66B4;
extern u32 lbl_801A66A0;
extern u32 lbl_801A6410;
extern void *lbl_1_data_418D4[];
extern const FontDrawPacket lbl_1_rodata_26F8;

extern s32 strncmp(const char *, const char *, size_t);
extern char *strncpy(char *, const char *, size_t);
extern char *strcat(char *, const char *);
extern size_t strlen(const char *);
extern int sprintf(char *, const char *, ...);
extern void *memset(void *, int, u32);
extern void *fn_1_45D0(u32, u32, const char *, u32);
extern void fn_1_435C(u32);
extern void fn_1_A2D84(u32);
extern void fn_1_46B4(u32, u32, const char *, int);
extern u32 fn_1_4060(void);
extern u32 fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495C8(u8);
extern void fn_1_49514(NameEntryRGBA);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4955C(f32, f32);
extern char *strcpy(char *, const char *);
extern void *fn_800793D4(void *, s32, u32);
void fn_8_D630();
/* Character pages of the name entry screen: the page title, then the letters of each case
   (Shift JIS, two bytes per letter). The Japanese pages come first, then the English pages. */
static const char lbl_8_rodata_408[] = "\x89p\x90\x94";
static const char lbl_8_rodata_410[] = "\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X\x81\xe7\x81\xe8";
static const char lbl_8_rodata_494[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@";
static const char lbl_8_rodata_518[] = "\x8bL\x8d\x86";
static const char lbl_8_rodata_520[] = "\x81\x41\x81\x42\x81L\x81M\x81\x45\x81\x43\x81\x44\x81\x46\x81G\x81H\x81I\x81{\x81|\x81^\x81\x81\x81\x83\x81\x84\x81O\x81Q\x81`\x81\x62\x81u\x81v\x81i\x81j\x81o\x81p\x81m\x81n\x81\x8f\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\xe7\x81\xe8";
static const char lbl_8_rodata_570[] = "\x82\xd0\x82\xe7\x82\xaa\x82\xc8";
static const char lbl_8_rodata_57C[] = "\x82\xa0\x82\xa2\x82\xa4\x82\xa6\x82\xa8\x82\xa9\x82\xab\x82\xad\x82\xaf\x82\xb1\x82\xb3\x82\xb5\x82\xb7\x82\xb9\x82\xbb\x82\xbd\x82\xbf\x82\xc2\x82\xc4\x82\xc6\x82\xc8\x82\xc9\x82\xca\x82\xcb\x82\xcc\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xdc\x82\xdd\x82\xde\x82\xdf\x82\xe0\x82\xe2\x82\xe4\x82\xe6\x82\xe7\x82\xe8\x82\xe9\x82\xea\x82\xeb\x82\xed\x82\xee\x82\xef\x82\xf0\x82\xf1\x82\xaa\x82\xac\x82\xae\x82\xb0\x82\xb2\x82\xb4\x82\xb6\x82\xb8\x82\xba\x82\xbc\x82\xbe\x82\xc0\x82\xc3\x82\xc5\x82\xc7\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x82\x9f\x82\xa1\x82\xa3\x82\xa5\x82\xa7\x82\xc1\x82\xe1\x82\xe3\x82\xe5\x82\xec\x81\xe7\x81\xe8";
static const char lbl_8_rodata_628[] = "\x82\x9f\x82\xa1\x82\xa3\x82\xa5\x82\xa7\x82\xaa\x82\xac\x82\xae\x82\xb0\x82\xb2\x82\xb4\x82\xb6\x82\xb8\x82\xba\x82\xbc\x82\xbe\x82\xc0\x82\xc1\x82\xc5\x82\xc7\x81@\x81@\x81@\x81@\x81@\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x81@\x81@\x81@\x81@\x81@\x82\xe1\x82\xe3\x82\xe5\x81@\x81@\x81@\x81@\x81@\x82\xec\x81@\x81@\x81@\x81@\x82\xa9\x82\xab\x82\xad\x82\xaf\x82\xb1\x82\xb3\x82\xb5\x82\xb7\x82\xb9\x82\xbb\x82\xbd\x82\xbf\x82\xc2\x82\xc4\x82\xc6\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xa0\x82\xa2\x82\xa4\x82\xa6\x82\xa8\x82\xc2\x82\xe2\x82\xe4\x82\xe6\x82\xed\x81@\x81@";
static const char lbl_8_rodata_6D4[] = "\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xc3\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xcf\x82\xd2\x82\xd5\x82\xd8\x82\xdb\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x82\xc1\x81@\x81@\x82\xcd\x82\xd0\x82\xd3\x82\xd6\x82\xd9\x82\xce\x82\xd1\x82\xd4\x82\xd7\x82\xda\x81@\x81@\x81@\x81@\x81@\x82\xc3\x81@\x81@\x81@\x81@\x81@\x81@";
static const char lbl_8_rodata_780[] = "\x83J\x83^\x83J\x83i";
static const char lbl_8_rodata_78C[] = "\x83\x41\x83\x43\x83\x45\x83G\x83I\x83J\x83L\x83N\x83P\x83R\x83T\x83V\x83X\x83Z\x83\\\x83^\x83`\x83\x63\x83\x65\x83g\x83i\x83j\x83k\x83l\x83m\x83n\x83q\x83t\x82\xd6\x83z\x83}\x83~\x83\x80\x83\x81\x83\x82\x83\x84\x83\x86\x83\x88\x83\x89\x83\x8a\x83\x8b\x83\x8c\x83\x8d\x83\x8f\x83\x90\x83\x91\x83\x92\x83\x93\x83\x94\x83K\x83M\x83O\x83Q\x83S\x83U\x83W\x83Y\x83[\x83]\x83_\x83\x61\x83\x64\x83\x66\x83h\x83o\x83r\x83u\x82\xd7\x83{\x83p\x83s\x83v\x82\xd8\x83|\x83@\x83\x42\x83\x44\x83\x46\x83H\x83\x95\x83\x96\x83\x62\x83\x83\x83\x85\x83\x87\x83\x8e\x81\xe7\x81\xe8";
static const char lbl_8_rodata_840[] = "\x83@\x83\x42\x83\x44\x83\x46\x83H\x83K\x83M\x83O\x83Q\x83S\x83U\x83W\x83Y\x83[\x83]\x83_\x83\x61\x83\x62\x83\x66\x83h\x81@\x81@\x81@\x81@\x81@\x83o\x83r\x83u\x82\xd7\x83{\x81@\x81@\x81@\x81@\x81@\x83\x83\x83\x85\x83\x87\x81@\x81@\x81@\x81@\x81@\x83\x8e\x81@\x81@\x81@\x81@\x83\x45\x83J\x83L\x83N\x83P\x83R\x83T\x83V\x83X\x83Z\x83\\\x83^\x83`\x83\x63\x83\x65\x83g\x83p\x83s\x83v\x82\xd8\x83|\x83n\x83q\x83t\x82\xd6\x83z\x83\x41\x83\x43\x83\x45\x83G\x83I\x83J\x83P\x83\x63\x83\x84\x83\x86\x83\x88\x83\x8f\x81@\x81@";
static const char lbl_8_rodata_8F4[] = "\x81@\x81@\x83\x94\x81@\x81@\x83\x95\x81@\x81@\x83\x96\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x64\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83p\x83s\x83v\x82\xd8\x83|\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x44\x83\x95\x81@\x81@\x83\x96\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x83\x62\x81@\x81@\x83n\x83q\x83t\x82\xd6\x83z\x83o\x83r\x83u\x82\xd7\x83{\x81@\x81@\x83\x94\x81@\x81@\x83K\x83Q\x83\x64\x81@\x81@\x81@\x81@\x81@\x81@";
static const char lbl_8_rodata_9A8[] = "Capital Letters";
static const char lbl_8_rodata_9B8[] = "\x82`\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y\x81\xe7\x81\xe8";
static const char lbl_8_rodata_9F4[] = "Small Letters";
static const char lbl_8_rodata_A04[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9a\x81\xe7\x81\xe8";
static const char lbl_8_rodata_A40[] = "Signs";
static const char lbl_8_rodata_A48[] = "\x81\x43\x81\x44\x81H\x81I\x81{\x81|\x81^\x81_\x81\x81\x81\x83\x81\x84\x81\x46\x81G\x81L\x81M\x81O\x81Q\x81\x62\x81i\x81j\x81m\x81n\x81o\x81p\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\xe7\x81\xe8";
static const char lbl_8_rodata_A8C[] = "Numbers";
static const char lbl_8_rodata_A94[] = "\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X\x81\xe7\x81\xe8";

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
NameEntryAlphabet lbl_8_data_A1E8[4] = {
    { 0, 0x40, lbl_8_rodata_410, lbl_8_rodata_494, NULL, lbl_8_rodata_408 },
    { 0, 0x26, lbl_8_rodata_520, NULL, NULL, lbl_8_rodata_518 },
    { 0, 0x55, lbl_8_rodata_57C, lbl_8_rodata_628, lbl_8_rodata_6D4, lbl_8_rodata_570 },
    { 0, 0x58, lbl_8_rodata_78C, lbl_8_rodata_840, lbl_8_rodata_8F4, lbl_8_rodata_780 },
};
/* English pages. */
NameEntryAlphabet lbl_8_data_A238[4] = {
    { 0, 0x1C, lbl_8_rodata_9B8, NULL, NULL, lbl_8_rodata_9A8 },
    { 0, 0x1C, lbl_8_rodata_A04, NULL, NULL, lbl_8_rodata_9F4 },
    { 0, 0x20, lbl_8_rodata_A48, NULL, NULL, lbl_8_rodata_A40 },
    { 0, 0x0C, lbl_8_rodata_A94, NULL, NULL, lbl_8_rodata_A8C },
};

#if VERSION == VERSION_PAL
/* The character pages of the other PAL languages, in the same order. */
NameEntryAlphabet name_entry_pages_german[4] = {
    { 0, 0x1F, name_entry_german_capitals, NULL, NULL, name_entry_german_capitals_label },
    { 0, 0x20, name_entry_german_small, NULL, NULL, name_entry_german_small_label },
    { 0, 0x20, name_entry_german_signs, NULL, NULL, name_entry_german_signs_label },
    { 0, 0x0C, name_entry_german_numbers, NULL, NULL, name_entry_german_numbers_label },
};

NameEntryAlphabet name_entry_pages_french[4] = {
    { 0, 0x2C, name_entry_french_capitals, NULL, NULL, name_entry_french_capitals_label },
    { 0, 0x2C, name_entry_french_small, NULL, NULL, name_entry_french_small_label },
    { 0, 0x20, name_entry_french_signs, NULL, NULL, name_entry_french_signs_label },
    { 0, 0x0C, name_entry_french_numbers, NULL, NULL, name_entry_french_numbers_label },
};

NameEntryAlphabet name_entry_pages_spanish[4] = {
    { 0, 0x23, name_entry_spanish_capitals, NULL, NULL, name_entry_spanish_capitals_label },
    { 0, 0x23, name_entry_spanish_small, NULL, NULL, name_entry_spanish_small_label },
    { 0, 0x22, name_entry_spanish_signs, NULL, NULL, name_entry_spanish_signs_label },
    { 0, 0x0C, name_entry_spanish_numbers, NULL, NULL, name_entry_spanish_numbers_label },
};

NameEntryAlphabet name_entry_pages_italian[4] = {
    { 0, 0x22, name_entry_italian_capitals, NULL, NULL, name_entry_italian_capitals_label },
    { 0, 0x22, name_entry_italian_small, NULL, NULL, name_entry_italian_small_label },
    { 0, 0x20, name_entry_italian_signs, NULL, NULL, name_entry_italian_signs_label },
    { 0, 0x0C, name_entry_italian_numbers, NULL, NULL, name_entry_italian_numbers_label },
};

/* The pages of each language (lbl_801A66B4), and how many it has. */
NameEntryAlphabet *name_entry_pages[6] = {
    lbl_8_data_A238,
    name_entry_pages_german,
    name_entry_pages_french,
    name_entry_pages_spanish,
    name_entry_pages_italian,
    lbl_8_data_A1E8,
};
s32 name_entry_page_counts[6] = {4, 4, 4, 4, 4, 4};
#endif

Obj_4_bss_5680_Target *lbl_8_bss_550 = 0;
u8 lbl_8_bss_554;
u8 lbl_8_bss_555;

/* fzgx:begin fn_8_D630 */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32);

#pragma pack(1)
struct NameEntryLetter {
u8 unk_0;
u8 unk_1;
char name[2];
u16 unk_4;
u16 unk_6;
u16 unk_8;
u16 unk_A;
u8 unk_C;
NameEntryRGBA color;
};
#pragma pack()
static inline s32 fn_4_ADF4_sign(s32 x) { return x < 0 ? -1 : x > 0; }
void fn_8_D630(struct NameEntryLetter *arg0)
{
struct NameEntryLetter *p;
u8 name[4];
NameEntryRGBA ph;
FontDrawPacket loc_20;
f32 f;
f32 scale;
u32 t;
u32 n2;
s32 e;
p = arg0;
if (lbl_8_bss_554 != 0) {
fn_1_46B4(lbl_801A6410, (u32)p, "name_entry.c", VERSION_SELECT(251, 351, 251));
fn_1_4060();
return;
}
n2 = (p->unk_C + 1) & 0x1F;
t = lbl_8_bss_550->unk_20;
if (PPC_RLWNM(t, n2, 31, 31) != 0) {
if (p->unk_0 != 1 || p->unk_1 != 0x18) {
p->unk_0 = 4;
p->unk_1 = 0x10;
lbl_8_bss_550->unk_20 &= ~(0x80000000U >> p->unk_C);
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
loc_20 = *(FontDrawPacket *)(&lbl_1_rodata_26F8);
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
/* fzgx:end fn_8_D630 */

/* fzgx:begin fn_8_DD64 */
/* One line of letters on the screen (one per alphabet page), created in fn_8_F9E4. */
typedef struct NameEntryLine {
    u8 page;
    s8 offset_x;
    u8 cursor;
    u8 pad_3;
    u16 y;
    f32 scale;
} NameEntryLine;

extern char *lbl_801A63D0;
extern char *strncat(char *, const char *, size_t);
extern char *strstr(const char *, const char *);
extern GXColor fn_800081C8(NameEntryRGBA, NameEntryRGBA, f32);
extern void fn_1_4954C(f32);
extern void fn_1_4966C(f32, f32);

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
void fn_8_DD64(NameEntryLine *line) {
    NameEntryAlphabet *alphabet;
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
    NameEntryRGBA color;
    FontDrawPacket packet;

    fn_800793D4(lbl_801A63D0, 0, 1024);
    text = lbl_801A63D0;
    if (lbl_8_bss_554 != 0) {
        fn_1_46B4(lbl_801A6410, (u32)line, "name_entry.c", VERSION_SELECT(465, 566, 465));
        fn_1_4060();
        return;
    }
    fn_1_49410();
    fn_1_494DC(42);
    fn_1_495C8(9);
    fn_1_4966C(12.0f, 0.0f);
    alphabet = &((NameEntryAlphabet *)lbl_8_bss_550->unk_3C)[line->page];
    if (alphabet->selected_character - 10 >= 0 && alphabet->selected_character + 11 <= alphabet->reserved) {
        strncpy(text, alphabet->capital + (alphabet->selected_character - 10) * 2, 42);
    } else if (alphabet->selected_character < 10) {
        end = alphabet->reserved + alphabet->selected_character - 10;
        if (end < 0) {
            strcpy(text, alphabet->capital + alphabet->selected_character * 2);
            strcat(text, alphabet->capital);
            strncat(text, alphabet->capital, (end + 10) * 2);
        } else {
            strcpy(text, alphabet->capital + end * 2);
            end = alphabet->selected_character + 11;
            if (end > alphabet->reserved) {
                strcat(text, alphabet->capital);
                strncat(text, alphabet->capital, (end - alphabet->reserved) * 2);
            } else {
                strncat(text, alphabet->capital, end * 2);
            }
        }
    } else {
        strcpy(text, alphabet->capital + (alphabet->selected_character - 10) * 2);
        strncat(text, alphabet->capital, (alphabet->selected_character + 11 - alphabet->reserved) * 2);
    }
    if (line->page == lbl_8_bss_550->unk_D) {
        left = lbl_801A63D0 + 44;
        right = lbl_801A63D0 + 88;
        strncpy(left, text + 6, 14);
        strncpy(right, text + 22, 14);
        sprintf(text, "%s\x81@\x81@\x81@%s", left, right);
    }
    diff = line->page - lbl_8_bss_550->unk_D;
    if (diff < 0) {
        diff += 4;
    }
    switch (diff) {
    case 0: {
        NameEntryRGBA white = {255, 255, 255, 0};
        target_y = 178;
        size = name_entry_glyph_size(0);
        color = white;
        break;
    }
    case 1: {
        NameEntryRGBA cyan = {0, 255, 255, 0};
        target_y = 276;
        size = name_entry_glyph_size(1);
        color = cyan;
        break;
    }
    case 2: {
        NameEntryRGBA cyan = {0, 255, 255, 0};
        target_y = 313;
        size = name_entry_glyph_size(2);
        color = cyan;
        break;
    }
    case 3: {
        NameEntryRGBA cyan = {0, 255, 255, 0};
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
    if (line->cursor + 1 == alphabet->selected_character || line->cursor - 1 > alphabet->selected_character) {
        line->offset_x = 36;
    } else if (line->cursor - 1 == alphabet->selected_character || line->cursor + 1 < alphabet->selected_character) {
        line->offset_x = -36;
    }
    diff = -line->offset_x;
    step = 0.2 * diff;
    if ((s32)step != 0) {
        line->offset_x = line->offset_x + step;
    } else {
        line->offset_x += fn_4_ADF4_sign(diff);
    }
    line->cursor = alphabet->selected_character;
    mark = strstr(text, "\x81\xe8");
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
            NameEntryRGBA black = {0, 0, 0, 255};
            NameEntryRGBA white = {255, 255, 255, 255};
            packet.color = fn_800081C8(black, white, 1.0f);
        }
        fn_1_4F734(&packet);
        mark = strstr(mark + 2, "\x81\xe8");
    }
    fn_1_496FC(line->offset_x + 320, line->y);
    fn_1_4955C(line->scale / 24.0, line->scale / 24.0);
    fn_1_49514(color);
    fn_1_4954C(10.0f);
    fn_1_4A0D8(text);
}
/* fzgx:end fn_8_DD64 */

/* fzgx:begin fn_8_E440 */
/* Creates the letter object that flies from the strip to its place in the name. */
static inline void name_entry_fly_letter(u8 index, const char *letter, NameEntryRGBA color) {
    struct NameEntryLetter *e = fn_1_45D0(lbl_801A6410, 0x12, "name_entry.c", VERSION_SELECT(212, 312, 212));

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
    fn_1_435C(lbl_8_bss_550->unk_8);
    fn_1_3F8C("name_entry_fixed_letter", (TaskCallback)fn_8_D630, e, 0xB);
}

void fn_8_E440(void) {
    char letter[2];
    NameEntryAlphabet *page;
    const char *src;
    s32 pos;
    s32 added;
    s32 erased;
    s32 changed;
    s32 i;

    added = 0;
    erased = 0;
    changed = 0;
    if (FLAG_BIT(lbl_8_bss_550->unk_0, 31) && lbl_8_bss_555 == 0) {
        return;
    }
    page = (NameEntryAlphabet *)lbl_8_bss_550->unk_3C + lbl_8_bss_550->unk_D;
    if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].pressed.buttons, 12)) {
        if (page->selected_character == page->reserved - 1) {
            lbl_8_bss_550->unk_0 |= 0x20000000;
            fn_1_A2D84(0xA9010F00);
        } else {
            NameEntryAlphabet *end;

#if VERSION != VERSION_JPN
            lbl_8_bss_550->unk_F = 0;
#endif
            end = (NameEntryAlphabet *)lbl_8_bss_550->unk_3C;
            for (i = 0; i < lbl_8_bss_550->unk_3B; i++, end++) {
                end->selected_character = end->reserved - 1;
            }
            fn_1_A2D84(0xA9010F00);
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].pressed.buttons, 8) && lbl_8_bss_555 == 0) {
        if (page->selected_character == page->reserved - 1) {
            lbl_8_bss_550->unk_0 |= 0x20000000;
            fn_1_A2D84(0xA9010F00);
        } else {
            pos = lbl_8_bss_550->unk_E;
            added = 1;
            if (lbl_8_bss_550->unk_E == 7 && lbl_8_bss_550->unk_36 != 0) {
                erased = 1;
            }
            switch (lbl_8_bss_550->unk_F) {
            case 0:
                src = page->capital + page->selected_character * 2;
                break;
            case 1:
                src = page->small + page->selected_character * 2;
                break;
            case 2:
                src = page->signs + page->selected_character * 2;
                break;
            }
            strncpy(letter, src, 2);
            if (strncmp(src, "\x81\xe7", 2) == 0) {
                strncpy((char *)&lbl_8_bss_550->name[lbl_8_bss_550->unk_E * 2], "\x81@", 2);
            } else {
                strncpy((char *)&lbl_8_bss_550->name[lbl_8_bss_550->unk_E * 2], src, 2);
            }
            if (lbl_8_bss_550->unk_E < 7) {
                lbl_8_bss_550->unk_E++;
            } else {
                NameEntryAlphabet *end = (NameEntryAlphabet *)lbl_8_bss_550->unk_3C;
                s32 j;

                for (j = 0; j < lbl_8_bss_550->unk_3B; j++, end++) {
                    end->selected_character = end->reserved - 1;
                }
            }
            lbl_8_bss_550->unk_F = 0;
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].pressed.buttons, 9) && lbl_8_bss_555 == 0) {
        erased = lbl_8_bss_550->unk_E != 0;
        if (lbl_8_bss_550->unk_E == 7 && lbl_8_bss_550->unk_36 != 0) {
            lbl_8_bss_550->unk_36 = 0;
            lbl_8_bss_550->unk_37 = 0;
        } else {
            if (lbl_8_bss_550->unk_E != 0) {
                lbl_8_bss_550->unk_E--;
            }
            for (i = lbl_8_bss_550->unk_E; i <= 7; i++) {
                if (i < 7) {
                    lbl_8_bss_550->name[i * 2] = lbl_8_bss_550->name[i * 2 + 2];
                    lbl_8_bss_550->name[i * 2 + 1] = lbl_8_bss_550->name[i * 2 + 3];
                } else {
                    lbl_8_bss_550->name[i * 2] = 0;
                    lbl_8_bss_550->name[i * 2 + 1] = 0;
                }
            }
        }
        lbl_8_bss_550->unk_F = 0;
        pos = lbl_8_bss_550->unk_E;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 3)) {
        if (lbl_8_bss_550->unk_D == 0) {
            lbl_8_bss_550->unk_D = lbl_8_bss_550->unk_3B - 1;
        } else {
            lbl_8_bss_550->unk_D--;
        }
        lbl_8_bss_550->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 2)) {
        if (lbl_8_bss_550->unk_D == lbl_8_bss_550->unk_3B - 1) {
            lbl_8_bss_550->unk_D = 0;
        } else {
            lbl_8_bss_550->unk_D++;
        }
        lbl_8_bss_550->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 0) ||
               PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 8)) {
        if (page->selected_character == 0) {
            page->selected_character = page->reserved - 1;
        } else {
            page->selected_character--;
        }
        lbl_8_bss_550->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 1) ||
               PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 9)) {
        if (page->selected_character == page->reserved - 1) {
            page->selected_character = 0;
        } else {
            page->selected_character++;
        }
        lbl_8_bss_550->unk_F = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].pressed.buttons, 11)) {
        changed = 1;
        lbl_8_bss_550->unk_F++;
        if (lbl_8_bss_550->unk_F > 2) {
            lbl_8_bss_550->unk_F = 0;
        } else if (lbl_8_bss_550->unk_F == 1) {
            if (page->small == NULL) {
                changed = 0;
                lbl_8_bss_550->unk_F = 0;
            } else if (strncmp(page->small + page->selected_character * 2, "\x81@", 2) == 0) {
                changed = 0;
                lbl_8_bss_550->unk_F = 0;
            }
        } else if (lbl_8_bss_550->unk_F == 2) {
            if (page->signs == NULL) {
                lbl_8_bss_550->unk_F = 0;
            } else if (strncmp(page->signs + page->selected_character * 2, "\x81@", 2) == 0) {
                lbl_8_bss_550->unk_F = 0;
            }
        }
    }
    {
        s32 previous = lbl_8_bss_550->unk_10;

        lbl_8_bss_550->unk_10 = lbl_1_bss_A48[lbl_8_bss_550->unk_C].stickX >> 2;
        if (lbl_8_bss_550->unk_10 == 0) {
            if (lbl_1_bss_A48[lbl_8_bss_550->unk_C].stickX > 0) {
                lbl_8_bss_550->unk_10 = 1;
            } else if (lbl_1_bss_A48[lbl_8_bss_550->unk_C].stickX < 0) {
                lbl_8_bss_550->unk_10 = -1;
            } else {
                lbl_8_bss_550->unk_10 = previous < 0 ? -1 : 1;
            }
        }
        lbl_8_bss_550->unk_11 -= lbl_8_bss_550->unk_10;
    }
    {
        s32 diff = lbl_8_bss_550->unk_E * 56 + 98 - lbl_8_bss_550->unk_12;
        f64 step = 0.3 * diff;

        if ((s32)step != 0) {
            lbl_8_bss_550->unk_12 += step;
        } else {
            lbl_8_bss_550->unk_12 += diff < 0 ? -1 : diff > 0;
        }
    }
    if (lbl_8_bss_550->unk_14 != 0) {
        lbl_8_bss_550->unk_14--;
    }
    if (lbl_8_bss_550->unk_15 != 0) {
        lbl_8_bss_550->unk_15--;
    }
    if (lbl_8_bss_550->unk_16 != 0) {
        lbl_8_bss_550->unk_16--;
    }
    if (lbl_8_bss_550->unk_17 != 0) {
        lbl_8_bss_550->unk_17--;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 3)) {
        lbl_8_bss_550->unk_14 = 8;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 2)) {
        lbl_8_bss_550->unk_15 = 8;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 0) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 8)) {
        lbl_8_bss_550->unk_16 = 8;
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 1) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 9)) {
        lbl_8_bss_550->unk_17 = 8;
    }
    if (added) {
        NameEntryRGBA color = {0, 255, 255, 0};

        name_entry_fly_letter(pos, letter, color);
    }
    if (erased) {
        lbl_8_bss_550->unk_20 |= 0x80000000U >> pos;
    }
    if (added) {
        lbl_8_bss_550->unk_3A = 12;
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
    if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 3) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 2)) {
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 0) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 8) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.buttons, 1) ||
        PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_8_bss_550->unk_C].repeat.analog, 9)) {
        fn_1_A2D84(0xA9010000);
    }
    if (lbl_8_bss_555 != 0) {
        fn_1_A2D84(0xA9010200);
        lbl_8_bss_550->unk_0 &= ~0x80000000U;
    }
    lbl_8_bss_555 = 0;
}
/* fzgx:end fn_8_E440 */

/* fzgx:begin fn_8_EFA4 */
/* Colors use a packed word at the font boundary and signed byte channels internally. */
struct NameEntryColor {
    s8 channels[4];
};










extern u32 fn_1_134AD4(void);
extern void fn_1_133DBC(void *);
extern void fn_1_1380F0(void *);
extern u32 fn_1_13ABA8(u32);
extern f32 lbl_8006D188(s16);
extern void fn_1_49590(f32);

static inline f32 name_entry_pulse_scale(u8 c) {
    if (c > 9) {
        return (0.5 + (f32)(c - 10) / 6.0);
    }
    return (0.5 + (f32)(10 - c) / 20.0);
}
void fn_8_EFA4(void) {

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
    NameEntryAlphabet *alphabet;
    fn_1_49410();
    {
        u8 c = lbl_8_bss_550->unk_3A;
        alphabet = (NameEntryAlphabet *)lbl_8_bss_550->unk_3C + lbl_8_bss_550->unk_D;
        if (c != 0) {
            pulse_scale = name_entry_pulse_scale(c);
            lbl_8_bss_550->unk_3A--;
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
        if (!FLAG_BIT(lbl_8_bss_550->unk_0, 31)) {
#if VERSION == VERSION_PAL
            char *prompts[6] = {
                "Please enter your name.",
                "Bitte gib deinen Namen ein.",
                "Veuillez entrer votre nom.",
                "Introduce tu nombre.",
                "Inserisci il tuo nome.",
                "\x96\xbc\x91O\x82\xf0\x93\xfc\x82\xea\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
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
            fn_1_1380F0(lbl_1_data_418D4[lbl_801A66B4]);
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
        packet.rotation_z = ((lbl_8_bss_550->unk_11 << 8) & 0xFF00);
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
            u32 v = lbl_8_bss_550->unk_14;
            struct NameEntryColor tab_color = {0, 0, 0, 0};
                        tab_color.channels[0] = ((v * 0x10) & 0xF0);
            tab_color.channels[1] = ((v * 0x10) & 0xF0);
            tab_color.channels[2] = ((v * 0x10) & 0xF0);
            *(u32 *)&packet.color_add = *(u32 *)&tab_color;
            temp_f0 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0;
            packet.scale_x = temp_f0;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.y = (250.0f);
        packet.image = 0x8F02;
        {
            u32 v = lbl_8_bss_550->unk_15;
            struct NameEntryColor left_color = {0, 0, 0, 0};
                        left_color.channels[0] = ((v * 0x10) & 0xF0);
            left_color.channels[1] = ((v * 0x10) & 0xF0);
            left_color.channels[2] = ((v * 0x10) & 0xF0);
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
            u32 v = lbl_8_bss_550->unk_16;
            struct NameEntryColor right_color = {0, 0, 0, 0};
                        right_color.channels[0] = ((v * 0x10) & 0xF0);
            right_color.channels[1] = ((v * 0x10) & 0xF0);
            right_color.channels[2] = ((v * 0x10) & 0xF0);
            *(u32 *)&packet.color_add = *(u32 *)&right_color;
            temp_f0_3 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_3;
            packet.scale_x = temp_f0_3;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        packet.x = (390.0f);
        packet.flags |= 0x80000;
        {
            u32 v = lbl_8_bss_550->unk_17;
            struct NameEntryColor cursor_color = {0, 0, 0, 0};
                        cursor_color.channels[0] = (u8)((v * 0x10) & 0xF0);
            cursor_color.channels[1] = (u8)((v * 0x10) & 0xF0);
            cursor_color.channels[2] = (u8)((v * 0x10) & 0xF0);
            *(u32 *)&packet.color_add = *(u32 *)&cursor_color;
            temp_f0_4 = ((1.0) + v / (12.0));
            packet.scale_y = temp_f0_4;
            packet.scale_x = temp_f0_4;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
        if (lbl_8_bss_550->unk_E != 7 || lbl_8_bss_550->unk_36 == 0) {
            packet = lbl_1_rodata_26F8;
            packet.y = (378.0f);
            packet.image = 0x8F09;
            packet.z = (0.129999995f);
            cursor_scale = 1.1 + 0.25 * lbl_8006D188((s16)((lbl_801A66A0 << 8) & 0xFF00));
            packet.flags = 0xA;
            packet.scale_y = cursor_scale;
            packet.scale_x = cursor_scale;
            text_index = lbl_8_bss_550->unk_E;
            cursor_x = (text_index * 0x38) + 0x7C;
            while (text_index < 8) {
                packet.x = (f32)cursor_x;
                fn_1_4F734((FontDrawPacket *)&packet);
                cursor_x += 0x38;
                text_index += 1;
            }
        }
        if (!FLAG_BIT(lbl_8_bss_550->unk_0, 31)) {
            packet = lbl_1_rodata_26F8;
            packet.image = 0x8F00;
            packet.x = (lbl_8_bss_550->unk_12);
            packet.y = (346.0f);
            packet.z = (0.119999997f);
            fn_1_4F734((FontDrawPacket *)&packet);
            packet.image = 0x8F01;
            packet.y = (397.0f);
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        memset(buf, 0, 3);
        switch (lbl_8_bss_550->unk_F) {
        case 0:
        default:
            text = (u8 *)(alphabet->capital + alphabet->selected_character * 2);
            break;
        case 1:
            text = (u8 *)(alphabet->small + alphabet->selected_character * 2);
            break;
        case 2:
            text = (u8 *)(alphabet->signs + alphabet->selected_character * 2);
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
            struct NameEntryRGBA color = {0x00, 0xFF, 0xFF, 0x00};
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
/* fzgx:end fn_8_EFA4 */

/* fzgx:begin fn_8_F9E4 */
/* Creates the letter object for one character of the name. */
static void name_entry_add_letter(u8 index, const u8 *ch, NameEntryRGBA color) {
    struct NameEntryLetter *e;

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
    fn_1_3F8C("name_entry_fixed_letter", (TaskCallback)fn_8_D630, e, 0xB);
}

/* Gives an empty name the default name and creates its letter objects. */
static void name_entry_set_default_name(void) {
    u8 *ptr;
    u32 i;

    ptr = lbl_8_bss_550->name;
    if (*ptr == 0) {
        if (lbl_801A66B4 == 5) {
            strcpy((char *)ptr, "\x83G\x83t\x83[\x83\x8d");
        } else {
            strcpy((char *)ptr, "\x82\x65\x81|\x82y\x82\x64\x82q\x82n");
        }
        {
            NameEntryRGBA color = {0x00, 0xFF, 0xFF, 0x00};

            fn_1_435C(lbl_8_bss_550->unk_8);
            i = 0;
            while (lbl_8_bss_550->name[i * 2] != 0) {
                name_entry_add_letter(i, &lbl_8_bss_550->name[i * 2], color);
                i++;
            }
        }
        lbl_8_bss_550->unk_E = i;
    }
}
extern void *fn_1_45D0(u32, u32, const char *, u32);
extern void fn_1_435C(u32);
extern void fn_1_47F74(s32);
extern void fn_1_411A4(u32);
extern void fn_8_DD64();
extern void fn_8_E440(void);
extern void fn_8_EFA4(void);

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
typedef struct {
u8 pad_0[0x700];
f32 unk_700;
f32 unk_704;
f32 unk_708;
} RData;
void fn_8_F9E4(u32 arg0, u32 arg1, u8 arg2) {
Node *n;
u32 i;
u16 *clear;
lbl_8_bss_550 = (Obj_4_bss_5680_Target *)fn_1_45D0(lbl_801A6410, 0x40, "name_entry.c", VERSION_SELECT(0x4EF, 0x553, 0x4ED));
fn_800793D4(lbl_8_bss_550, 0, 0x40);
lbl_8_bss_550->unk_4 = arg0;
lbl_8_bss_550->unk_8 = arg1;
fn_1_435C(arg0);
lbl_8_bss_550->unk_18 = fn_1_3F8C("name_entry_main", (TaskCallback)fn_8_E440, 0, 0xa);
fn_1_47F74(0x8f);
if (lbl_1_bss_960 != 1) {
fn_1_47F74(0x9a);
fn_1_47F74(0x9e);
fn_1_411A4(1);
}
fn_1_435C(arg1);
lbl_8_bss_550->unk_1C = fn_1_3F8C("name_entry_disp_main", (TaskCallback)fn_8_EFA4, 0, 0xa);
#if VERSION == VERSION_PAL
lbl_8_bss_550->unk_3C = (u32)name_entry_pages[lbl_801A66B4];
lbl_8_bss_550->unk_3B = name_entry_page_counts[lbl_801A66B4];
#else
if (lbl_801A66B4 == 5) {
lbl_8_bss_550->unk_3C = (u32)lbl_8_data_A1E8;
lbl_8_bss_550->unk_3B = 4;
} else {
lbl_8_bss_550->unk_3C = (u32)lbl_8_data_A238;
lbl_8_bss_550->unk_3B = 4;
}
#endif
i = 0;
while (i < lbl_8_bss_550->unk_3B) {
n = (Node *)fn_1_45D0(lbl_801A6410, 0xc, "name_entry.c", VERSION_SELECT(421, 522, 421));
fn_800793D4(n, 0, 0xc);
n->unk_0 = i;
switch ((u8)i) {
case 0:
n->unk_4 = 0xb2;
n->unk_8.f = (32.0f);
break;
case 1:
n->unk_4 = 0x114;
n->unk_8.f = (24.0f);
break;
case 2:
n->unk_4 = 0x139;
n->unk_8.f = (18.0f);
break;
case 3:
n->unk_4 = 0x54;
n->unk_8.f = (24.0f);
break;
}
fn_1_3F8C("name_entry_line", (TaskCallback)fn_8_DD64, n, 0xb);
i++;
}
lbl_8_bss_550->unk_C = arg2;
i = 0;
clear = (u16 *)lbl_8_bss_550->unk_3C;
while (i < lbl_8_bss_550->unk_3B) {
*clear = 0;
i++;
}
lbl_8_bss_550->unk_12 = 0x62;
fn_1_A2D84(0xa9100000U);
lbl_8_bss_554 = 0;
lbl_8_bss_555 = 0;
}
/* fzgx:end fn_8_F9E4 */

/* fzgx:begin fn_8_FC5C */
typedef int fn_8_FC5C_BOOL;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 unk_F;
    u8 unk_10;
    u8 unk_11;
    u16 unk_12;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u8 pad_24[0x4];
    u8 unk_28;
    u8 pad_29[0xD];
    u8 unk_36;
    u8 unk_37;
    u8 pad_38[0x2];
    u8 unk_3A;
    u8 unk_3B;
    u32 unk_3C;
} fn_8_FC5C_Obj_10_bss_55CD8_Target;












extern s32 fn_1_14CEB8(u32);
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    u8 unk_C;
    u8 pad_D[0x3];
    u32 unk_10;
} Entry_4_D420;
typedef struct { u32 v; } Word;

s32 fn_8_FC5C(void) {
    s32 bit;
    s32 res;
    u32 i;

    res = 0;
        if (FLAG_BIT(lbl_8_bss_550->unk_0, 30)) {
        {
            NameEntryRGBA color = {0x00, 0xFF, 0xFF, 0x00};

            fn_1_435C(lbl_8_bss_550->unk_8);
            i = 0;
            while (lbl_8_bss_550->name[i * 2] != 0) {
                name_entry_add_letter(i, &lbl_8_bss_550->name[i * 2], color);
                i++;
            }
        }
        {
            u32 flags = lbl_8_bss_550->unk_0;
            /* WARNING: compiler-diff device, not original code (no-op pointer cast on the store target): retail reads
             * the flags, loads the pointer again, then clears the bit. `&= ~0x40000000` keeps the pointer (6 rows). */
            (*(Obj_4_bss_5680_Target * *)&lbl_8_bss_550)->unk_0 = flags & ~0x40000000;
        }
    }
    if (FLAG_BIT(lbl_8_bss_550->unk_0, 31)) {
        return 1;
    }
    if (FLAG_BIT(lbl_8_bss_550->unk_0, 29) || FLAG_BIT(lbl_8_bss_550->unk_0, 28)) {
        fn_1_A2D84(0xA9010100);
        lbl_8_bss_550->unk_0 &= ~0x20000000;
        lbl_8_bss_550->unk_0 &= ~0x10000000;
        lbl_8_bss_550->unk_0 |= 0x80000000;
        if (fn_1_14CEB8((u32)lbl_8_bss_550 + 0x28) != 0) {
            bit = 0;
            lbl_8_bss_550->unk_0 |= 0x40000000;
            while (((u8 *)lbl_8_bss_550)[0x28 + bit * 2] != 0) {
                lbl_8_bss_550->unk_20 |= 0x80000000 >> bit;
                bit++;
            }
        }
        name_entry_set_default_name();
        res = 1;
    }
    return res;
}

/* fzgx:end fn_8_FC5C */

/* fzgx:begin fn_8_FF9C */
extern void fn_1_426C(u32 value);
extern void fn_1_A8F78(void);
extern void fn_1_48140(int value);
extern void fn_1_412A0(int value);
void fn_8_FF9C(void) {
    lbl_8_bss_554 = 1;
    fn_1_435C(lbl_8_bss_550->unk_4);
    fn_1_426C(lbl_8_bss_550->unk_18);
    fn_1_A8F78();
    fn_1_48140(0x8f);

    if (lbl_1_bss_960 != 1) {
        if (lbl_1_bss_960 != 3) {
            fn_1_412A0(1);
            fn_1_48140(0x9a);
        }
        fn_1_48140(0x9e);
    }

    fn_1_435C(lbl_8_bss_550->unk_8);
    fn_1_426C(lbl_8_bss_550->unk_1C);
    fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_550, "name_entry.c", VERSION_SELECT(0x562, 0x5CA, 0x560));
    lbl_8_bss_550 = 0;
}
/* fzgx:end fn_8_FF9C */

void fn_8_10084(u32 arg0) {
    strcpy((char *)arg0, (const char *)lbl_8_bss_550->name);
}

void fn_8_100B4(void) {
    lbl_8_bss_555 = 1;
}
