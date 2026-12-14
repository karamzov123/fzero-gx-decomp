#include "types.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"
#include "rel/main_rel/rank_entries.h"
#include "rel/main_rel/credit_line.h"

extern u32 lbl_801A6410[];
extern void fn_1_46B4(u32, Obj_1_bss_8EF20_At0 *, char *, u32);
extern Obj_1_bss_8EF20_At0 *fn_1_4630(u32, u32, char *, u32);
extern void fn_1_451C(void);
extern void fn_1_A1340(void);
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_96A;
extern void fn_1_A1360(void);
extern void fn_1_A1364(void);
extern u8 lbl_1_bss_8F420[8];
extern void fn_80008BEC(void *dst, int value, int size);
extern void fn_1_1568C4(void *);
extern void fn_80008BA8(void *, void *, int);
extern void fn_1_1574E0();
extern void fn_8006B7B4();
extern void fn_8006B870(void);

extern void fn_1_1568C4(void *entry);

extern u32 lbl_801A6410[];
extern void fn_1_46B4(u32, Obj_1_bss_8EF20_At0 *, char *, u32);
extern Obj_1_bss_8EF20_At0 *fn_1_4630(u32, u32, char *, u32);
extern void fn_1_1569E8(void *entry);
extern void fn_1_12EF80(s16 value, s16 *out_0, s16 *out_1);
extern s32 fn_1_156218(u32 arg, void *out0, void *out1, void *out2);
extern u32 lbl_1_bss_8F3FC[9];


/* --- Owned .data --- */
char lbl_1_data_49B08[10] __attribute__((aligned(8))) = "ranking.c";
char lbl_1_data_49B14[9] __attribute__((aligned(4))) = "********";

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_49B20[8] __attribute__((aligned(4))) = {
    0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset

char lbl_1_data_49B28[] __attribute__((aligned(4))) = "STAFF CREDITS";
char lbl_1_data_49B38[] __attribute__((aligned(4))) = "PRODUCER";
char lbl_1_data_49B44[] __attribute__((aligned(4))) = "TOSHIHIRO NAGOSHI";
char lbl_1_data_49B58[] __attribute__((aligned(4))) = "DIRECTOR";
char lbl_1_data_49B64[] __attribute__((aligned(4))) = "HIROYUKI SAKAMOTO";
char lbl_1_data_49B78[] __attribute__((aligned(4))) = "PROGRAM DIRECTOR";
char lbl_1_data_49B8C[] __attribute__((aligned(4))) = "TETSUYA KAKU";
char lbl_1_data_49B9C[] __attribute__((aligned(4))) = "COURSE DESIGN DIRECTOR";
char lbl_1_data_49BB4[] __attribute__((aligned(4))) = "JUNICHI YAMADA";
char lbl_1_data_49BC4[] __attribute__((aligned(4))) = "STAGE DESIGN DIRECTOR";
char lbl_1_data_49BDC[] __attribute__((aligned(4))) = "DAISUKE SATO";
char lbl_1_data_49BEC[] __attribute__((aligned(4))) = "MOTION DESIGN DIRECTOR";
char lbl_1_data_49C04[] __attribute__((aligned(4))) = "MANABU TSUKAMOTO";
char lbl_1_data_49C18[] __attribute__((aligned(4))) = "CHARACTER DESIGN DIRECTOR";
char lbl_1_data_49C34[] __attribute__((aligned(4))) = "SANAE TAKEDA";
char lbl_1_data_49C44[] __attribute__((aligned(4))) = "PROGRAMMERS";
char lbl_1_data_49C50[] __attribute__((aligned(4))) = "YOSHINORI SUZUKI";
char lbl_1_data_49C64[] __attribute__((aligned(4))) = "NAOHIRO HIRAO";
char lbl_1_data_49C74[] __attribute__((aligned(4))) = "YUTAKA ITO";
char lbl_1_data_49C80[] __attribute__((aligned(4))) = "KAZUNORI OYAMA";
char lbl_1_data_49C90[] __attribute__((aligned(4))) = "NORIO HAGA";
char lbl_1_data_49C9C[] __attribute__((aligned(4))) = "HIROHITO HORINO";
char lbl_1_data_49CAC[] __attribute__((aligned(4))) = "KOUJI TOKIEDA";
char lbl_1_data_49CBC[] __attribute__((aligned(4))) = "NOBUYUKI MIURA";
char lbl_1_data_49CCC[] __attribute__((aligned(4))) = "SHOJI KATSURAGAWA";
char lbl_1_data_49CE0[] __attribute__((aligned(4))) = "TOYO TERAMOTO";
char lbl_1_data_49CF0[] __attribute__((aligned(4))) = "CHARACTER & MACHINE DESIGNERS";
char lbl_1_data_49D10[] __attribute__((aligned(4))) = "TOSHIHIRO FUJIMAKI";
char lbl_1_data_49D24[] __attribute__((aligned(4))) = "JUN YUKAWA";
char lbl_1_data_49D30[] __attribute__((aligned(4))) = "NAOKI SOMEYA";
char lbl_1_data_49D40[] __attribute__((aligned(4))) = "MICHIHIKO HATOYAMA";
char lbl_1_data_49D54[] __attribute__((aligned(4))) = "STAGE DESIGNERS";
char lbl_1_data_49D64[] __attribute__((aligned(4))) = "YUKIO ODA";
char lbl_1_data_49D70[] __attribute__((aligned(4))) = "KEN-ICHIRO YASUTOMI";
char lbl_1_data_49D84[] __attribute__((aligned(4))) = "NOBUAKI MITAKE";
char lbl_1_data_49D94[] __attribute__((aligned(4))) = "MARI SASAKI";
char lbl_1_data_49DA0[] __attribute__((aligned(4))) = "MIHO NAKAMURA";
char lbl_1_data_49DB0[] __attribute__((aligned(4))) = "HIROKI KOIKE";
char lbl_1_data_49DC0[] __attribute__((aligned(4))) = "    (AVANT Inc.)";
char lbl_1_data_49DD4[] __attribute__((aligned(4))) = "EIKO TAKAHASHI";
char lbl_1_data_49DE4[] __attribute__((aligned(4))) = "MOTION DESIGNERS";
char lbl_1_data_49DF8[] __attribute__((aligned(4))) = "MICHIO SHIRAKO";
char lbl_1_data_49E08[] __attribute__((aligned(4))) = "KENTARO NINA";
char lbl_1_data_49E18[] __attribute__((aligned(4))) = "TAKAYUKI SORIMACHI";
char lbl_1_data_49E2C[] __attribute__((aligned(4))) = "2D GRAPHICS DESIGNERS";
char lbl_1_data_49E44[] __attribute__((aligned(4))) = "CHIGAKU FUKUHARA";
char lbl_1_data_49E58[] __attribute__((aligned(4))) = "SAIZO NAGAI";
char lbl_1_data_49E64[] __attribute__((aligned(4))) = "PLANNERS";
char lbl_1_data_49E70[] __attribute__((aligned(4))) = "EIGO KASAHARA";
char lbl_1_data_49E80[] __attribute__((aligned(4))) = "TAKESHI OGUCHI";
char lbl_1_data_49E90[] __attribute__((aligned(4))) = "MUSIC";
char lbl_1_data_49E98[] __attribute__((aligned(4))) = "HIDENORI SHOJI";
char lbl_1_data_49EA8[] __attribute__((aligned(4))) = "MUSIC ENGINEER";
char lbl_1_data_49EB8[] __attribute__((aligned(4))) = "MIXED BY";
char lbl_1_data_49EC4[] __attribute__((aligned(4))) = " LEFTBROWN";
char lbl_1_data_49ED0[] __attribute__((aligned(4))) = "MIXED AT";
char lbl_1_data_49EDC[] __attribute__((aligned(4))) = " MUSICA TECHNOLOGY LTD.";
char lbl_1_data_49EF4[] __attribute__((aligned(4))) = "THEME SONGS FOR THE CHARACTERS";
char lbl_1_data_49F14[] __attribute__((aligned(4))) = "COMPOSED BY";
char lbl_1_data_49F20[] __attribute__((aligned(4))) = " DAIKI KASHO";
char lbl_1_data_49F30[] __attribute__((aligned(4))) = "LYRICS BY";
char lbl_1_data_49F3C[] __attribute__((aligned(4))) = " ALAN BRAY";
#if VERSION != VERSION_JPN
char lbl_1_data_49F48[] __attribute__((aligned(4))) = "SOUND EFFECTS";
#else
char lbl_1_data_49F48[] __attribute__((aligned(4))) = "SOUND EFFECT";
#endif
char lbl_1_data_49F58[] __attribute__((aligned(4))) = "HARUYOSHI TOMITA";
char lbl_1_data_49F6C[] __attribute__((aligned(4))) = "PUBLICITY";
char lbl_1_data_49F78[] __attribute__((aligned(4))) = "KOJI UEDA";
char lbl_1_data_49F84[] __attribute__((aligned(4))) = "MASAE OHTOSHI";
char lbl_1_data_49F94[] __attribute__((aligned(4))) = "PUBLICITY DESIGNERS";
char lbl_1_data_49FA8[] __attribute__((aligned(4))) = "AKIRA YAMANAKA";
char lbl_1_data_49FB8[] __attribute__((aligned(4))) = "AKIKO YOSHIZAWA";
char lbl_1_data_49FC8[] __attribute__((aligned(4))) = "MOVIE PRODUCER";
char lbl_1_data_49FD8[] __attribute__((aligned(4))) = "YOSHIMI FUJII";
char lbl_1_data_49FE8[] __attribute__((aligned(4))) = "MOVIE DIRECTORS";
char lbl_1_data_49FF8[] __attribute__((aligned(4))) = "TOSHIHIKO KAWAI";
char lbl_1_data_4A008[] __attribute__((aligned(4))) = "ATSUSHI ABE";
char lbl_1_data_4A014[] __attribute__((aligned(4))) = "SHIMMEI KAWAHARA";
char lbl_1_data_4A028[] __attribute__((aligned(4))) = "MOVIE PRODUCTION";
char lbl_1_data_4A03C[] __attribute__((aligned(4))) = "AVANT Inc.";
char lbl_1_data_4A048[] __attribute__((aligned(4))) = "DIGITAL MEDIA LAB.,Inc.";
char lbl_1_data_4A060[] __attribute__((aligned(4))) = "WILCO DREAM STUDIO Inc.";
char lbl_1_data_4A078[] __attribute__((aligned(4))) = "NICE+DAY Inc.";
char lbl_1_data_4A088[] __attribute__((aligned(4))) = "NOVA Inc.";
char lbl_1_data_4A094[] __attribute__((aligned(4))) = "THANKS TO";
char lbl_1_data_4A0A0[] __attribute__((aligned(4))) = "KAZUHIRO IZAKI";
char lbl_1_data_4A0B0[] __attribute__((aligned(4))) = "YUKINOBU ARIKAWA";
char lbl_1_data_4A0C4[] __attribute__((aligned(4))) = "SAKAE OSUMI";
char lbl_1_data_4A0D0[] __attribute__((aligned(4))) = "NINTENDO";
char lbl_1_data_4A0DC[] __attribute__((aligned(4))) = "SHIGERU MIYAMOTO";
char lbl_1_data_4A0F0[] __attribute__((aligned(4))) = "SUPERVISOR";
char lbl_1_data_4A0FC[] __attribute__((aligned(4))) = "TAKAYA IMAMURA";
#if VERSION != VERSION_PAL
char lbl_1_data_4A10C[] __attribute__((aligned(4))) = "COORDINATOR";
#else
char lbl_1_data_4A10C[] __attribute__((aligned(4))) = "COORDINATION";
#endif
char lbl_1_data_4A118[] __attribute__((aligned(4))) = "KENSHIRO UEDA";
char lbl_1_data_4A128[] __attribute__((aligned(4))) = "TAKESHI FURUTA";
char lbl_1_data_4A138[] __attribute__((aligned(4))) = "PROJECT MANAGEMENT";
char lbl_1_data_4A14C[] __attribute__((aligned(4))) = "KENJI MIKI";
char lbl_1_data_4A158[] __attribute__((aligned(4))) = "TECHNICAL SUPPORT";
char lbl_1_data_4A16C[] __attribute__((aligned(4))) = "HIRONOBU KAKUI";
#if VERSION != VERSION_PAL
char lbl_1_data_4A17C[] __attribute__((aligned(4))) = "YOSHIHITO IKEBATA";
#endif
#if VERSION == VERSION_USA
char lbl_1_data_4A190[] __attribute__((aligned(4))) = "NORTH AMERICAN LOCALIZATION";
#endif
#if VERSION == VERSION_PAL
char credit_toru_inage[] __attribute__((aligned(4))) = "TORU INAGE";
char credit_european_localization[] __attribute__((aligned(4))) = "EUROPEAN LOCALIZATION";
char credit_product_localization_team[] __attribute__((aligned(4))) = "PRODUCT LOCALIZATION TEAM";
char credit_andy_fey[] __attribute__((aligned(4))) = "ANDY FEY";
char credit_english_text[] __attribute__((aligned(4))) = "ENGLISH TEXT";
#endif
#if VERSION != VERSION_JPN
char lbl_1_data_4A1AC[] __attribute__((aligned(4))) = "WILLIAM BARNES";
char lbl_1_data_4A1BC[] __attribute__((aligned(4))) = "NATE BIHLDORFF";
#endif
#if VERSION == VERSION_USA
char lbl_1_data_4A1CC[] __attribute__((aligned(4))) = "LOCALIZATION MANAGEMENT";
char lbl_1_data_4A1E4[] __attribute__((aligned(4))) = "JEFF MILLER";
char lbl_1_data_4A1F0[] __attribute__((aligned(4))) = "LESLIE SWAN";
#endif
#if VERSION == VERSION_PAL
char credit_translation[] __attribute__((aligned(4))) = "TRANSLATION";
char credit_german[] __attribute__((aligned(4))) = "GERMAN";
char credit_daniel_schaefers[] __attribute__((aligned(4))) = "DANIEL SCHAEFERS";
char credit_martina_deimel[] __attribute__((aligned(4))) = "MARTINA DEIMEL";
char credit_helge_friedrich[] __attribute__((aligned(4))) = "HELGE FRIEDRICH";
char credit_french[] __attribute__((aligned(4))) = "FRENCH";
char credit_pierre_sanchez[] __attribute__((aligned(4))) = "PIERRE SANCHEZ";
char credit_angelique_blanchemaison[] __attribute__((aligned(4))) = "ANGELIQUE BLANCHEMAISON";
char credit_zadia_messerli[] __attribute__((aligned(4))) = "ZADIA MESSERLI";
char credit_spanish[] __attribute__((aligned(4))) = "SPANISH";
char credit_palma_sanchez_de_moya_rodriguez[] __attribute__((aligned(4))) = "PALMA SANCHEZ DE MOYA RODRIGUEZ";
char credit_miguel_lopez_genicio[] __attribute__((aligned(4))) = "MIGUEL LOPEZ GENICIO";
char credit_ivan_garrido_gonzalez[] __attribute__((aligned(4))) = "IVAN GARRIDO GONZALEZ";
char credit_italian[] __attribute__((aligned(4))) = "ITALIAN";
char credit_christian_massi[] __attribute__((aligned(4))) = "CHRISTIAN MASSI";
char credit_andrea_salvi[] __attribute__((aligned(4))) = "ANDREA SALVI";
char credit_marina_paris[] __attribute__((aligned(4))) = "MARINA PARIS";
char credit_validation_and_testing_team[] __attribute__((aligned(4))) = "VALIDATION AND TESTING TEAM";
#endif
char lbl_1_data_4A1FC[] __attribute__((aligned(4))) = "SPECIAL THANKS";
char lbl_1_data_4A20C[] __attribute__((aligned(4))) = "NARUHISA KAWANO";
char lbl_1_data_4A21C[] __attribute__((aligned(4))) = "TADASHI SUGIYAMA";
char lbl_1_data_4A230[] __attribute__((aligned(4))) = "KEIZOH OHTA";
#if VERSION == VERSION_USA
char lbl_1_data_4A23C[] __attribute__((aligned(4))) = "TATSUMI KIMISHIMA";
char lbl_1_data_4A250[] __attribute__((aligned(4))) = "MIKE FUKUDA";
#endif
#if VERSION == VERSION_PAL
char credit_hitomi_naitoh[] __attribute__((aligned(4))) = "HITOMI NAITOH";
#endif
#if VERSION != VERSION_JPN
char lbl_1_data_4A25C[] __attribute__((aligned(4))) = "NOA PRODUCT TESTING";
char lbl_1_data_4A270[] __attribute__((aligned(4))) = "SUPER MARIO CLUB";
#else
char lbl_1_data_4A270[] __attribute__((aligned(4))) = "SUPERMARIO CLUB";
#endif
char lbl_1_data_4A284[] __attribute__((aligned(4))) = "EXECUTIVE PRODUCER";
char lbl_1_data_4A298[] __attribute__((aligned(4))) = "SATORU IWATA";
char lbl_1_data_4A2A8[] __attribute__((aligned(4))) = "All Rights of Original \"F-ZERO\" games, including the copyrights of";
char lbl_1_data_4A2EC[] __attribute__((aligned(4))) = "Game, Scenario, Music and Program, reserved by Nintendo.";
char lbl_1_data_4A328[] __attribute__((aligned(4))) = "Excluding the foregoing, Copyright of Program newly developed";
char lbl_1_data_4A368[] __attribute__((aligned(4))) = "by SEGA reserved by SEGA. Copyright of Music composed by daiki kasho,";
char lbl_1_data_4A3B0[] __attribute__((aligned(4))) = "reserved by daiki kasho. \"F-ZERO GX\" copyrights of Game, Scenario";
char lbl_1_data_4A3F4[] __attribute__((aligned(4))) = "and Music except the above, reserved by Nintendo and SEGA.";

CreditLine lbl_1_data_4A430[] __attribute__((aligned(4))) = {
    {80, 0, 16, 0, 0, 20, 20, 1, 0xFFFFFFFF, lbl_1_data_49B28},
#if VERSION != VERSION_JPN
    {160, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B38},
#else
    {320, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B38},
#endif
    {32, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49B44},
#if VERSION != VERSION_JPN
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B58},
#else
    {160, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B58},
#endif
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49B64},
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B78},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49B8C},
    {90, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B9C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49BB4},
    {90, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49BC4},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49BDC},
    {90, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49BEC},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C04},
    {90, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49C18},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C34},
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49C44},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C50},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C64},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C74},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C80},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C90},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C9C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CAC},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CBC},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CCC},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CE0},
    {120, 0, 16, 0, 0, 14, 16, 0, 0x00FFFFFF, lbl_1_data_49CF0},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D10},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D24},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D30},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D40},
    {90, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49D54},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D64},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D70},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D84},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D94},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DA0},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DB0},
    {22, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DC0},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DD4},
    {22, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DC0},
    {90, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49DE4},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DF8},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E08},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E18},
    {90, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49E2C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E44},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E58},
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49E64},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E70},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E80},
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49E90},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E98},
    {60, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49EA8},
    {24, 0, 32, 0, 0, 14, 14, 1, 0xFFFFFFFF, lbl_1_data_49EB8},
    {18, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49EC4},
    {24, 0, 32, 0, 0, 14, 14, 1, 0xFFFFFFFF, lbl_1_data_49ED0},
    {18, 0, 32, 0, 0, 14, 18, 1, 0xFFFFFFFF, lbl_1_data_49EDC},
    {60, 0, 16, 0, 0, 14, 16, 0, 0x00FFFFFF, lbl_1_data_49EF4},
    {24, 0, 32, 0, 0, 14, 14, 1, 0xFFFFFFFF, lbl_1_data_49F14},
    {18, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F20},
    {24, 0, 32, 0, 0, 14, 14, 1, 0xFFFFFFFF, lbl_1_data_49F30},
    {18, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F3C},
    {60, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F48},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F58},
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F6C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F78},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F84},
    {60, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F94},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49FA8},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49FB8},
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49FC8},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49FD8},
    {40, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49FE8},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49FF8},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A008},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A014},
    {40, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A028},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A03C},
    {24, 0, 32, 0, 0, 15, 18, 1, 0xFFFFFFFF, lbl_1_data_4A048},
    {24, 0, 32, 0, 0, 15, 18, 1, 0xFFFFFFFF, lbl_1_data_4A060},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A078},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A088},
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A094},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0A0},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0B0},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0C4},
#if VERSION != VERSION_JPN
    {160, 0, 16, 0, 0, 24, 20, 2, 0xFF0000FF, lbl_1_data_4A0D0},
#else
    {240, 0, 16, 0, 0, 24, 20, 2, 0xFF0000FF, lbl_1_data_4A0D0},
#endif
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B38},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0DC},
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A0F0},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0FC},
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A10C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A118},
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F6C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A128},
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A138},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A14C},
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A158},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A16C},
#if VERSION != VERSION_PAL
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A17C},
#endif
#if VERSION == VERSION_USA
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A190},
#endif
#if VERSION == VERSION_PAL
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_toru_inage},
    {118, 0, 16, 0, 0, 16, 16, 7, 0x80FF80FF, credit_european_localization},  /* fzgx-allow: A1 RGBA colour */
    {32, 0, 24, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_product_localization_team},
    {32, 0, 24, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A10C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_andy_fey},
    {32, 0, 24, 0, 0, 16, 16, 0, 0x00FFFFFF, credit_english_text},
#endif
#if VERSION != VERSION_JPN
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A1AC},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A1BC},
#endif
#if VERSION == VERSION_USA
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A1CC},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A1E4},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A1F0},
#endif
#if VERSION != VERSION_PAL
    {48, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A1FC},
#else
    {32, 0, 24, 0, 0, 16, 16, 0, 0x00FFFFFF, credit_translation},
    {28, 0, 24, 0, 0, 16, 14, 8, 0xFFFF80FF, credit_german},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_daniel_schaefers},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_martina_deimel},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_helge_friedrich},
    {28, 0, 24, 0, 0, 16, 14, 8, 0xFFFF80FF, credit_french},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_pierre_sanchez},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_angelique_blanchemaison},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_zadia_messerli},
    {28, 0, 24, 0, 0, 16, 14, 8, 0xFFFF80FF, credit_spanish},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_palma_sanchez_de_moya_rodriguez},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_miguel_lopez_genicio},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_ivan_garrido_gonzalez},
    {32, 0, 24, 0, 0, 16, 14, 8, 0xFFFF80FF, credit_italian},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_christian_massi},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_andrea_salvi},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_marina_paris},
    {32, 0, 24, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_validation_and_testing_team},
    {118, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A1FC},
#endif
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A20C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A21C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A230},
#if VERSION == VERSION_USA
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A23C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A250},
#endif
#if VERSION == VERSION_PAL
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, credit_hitomi_naitoh},
#endif
#if VERSION != VERSION_JPN
    {32, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A25C},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A270},
#else
    {32, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A270},
#endif
    {120, 0, 16, 0, 0, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A284},
    {24, 0, 32, 0, 0, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A298},
    {480, 0, 320, 0, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A2A8},
    {18, 0, 320, 0, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A2EC},
    {18, 0, 320, 0, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A328},
    {18, 0, 320, 0, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A368},
    {18, 0, 320, 0, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A3B0},
    {18, 0, 320, 0, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A3F4},
#if VERSION != VERSION_PAL
    {-2, 7590, 0, 0, 0, 0, 0, 0, 0x00FFFFFF, 0},
#else
    {-2, 8398, 0, 0, 0, 0, 0, 0, 0x00FFFFFF, 0},
#endif
};

#if VERSION != VERSION_PAL
char lbl_1_data_4B1C0[] __attribute__((aligned(4))) = "HIROKI KOIKE              ";
char lbl_1_data_4B1DC[] __attribute__((aligned(4))) = "                     (AVANT Inc.)";
char lbl_1_data_4B200[4] __attribute__((aligned(4))) = "";
char lbl_1_data_4B204[] __attribute__((aligned(4))) = "EIKO TAKAHASHI          ";
char lbl_1_data_4B220[] __attribute__((aligned(4))) = "                                  (AVANT Inc.)";
char lbl_1_data_4B250[] __attribute__((aligned(4))) = "MUSIC COMPOSER";
char lbl_1_data_4B260[] __attribute__((aligned(4))) = "PRODUCT MANAGER";
char lbl_1_data_4B270[] __attribute__((aligned(4))) = "KENTARO NEMOTO";
char lbl_1_data_4B280[] __attribute__((aligned(4))) = "MECHANICAL ENGINEERS";
char lbl_1_data_4B298[] __attribute__((aligned(4))) = "MOTOHIKO HIGASHIGUCHI";
char lbl_1_data_4B2B0[] __attribute__((aligned(4))) = "OTOH YASHIMA";
char lbl_1_data_4B2C0[] __attribute__((aligned(4))) = "KENJI MATSUO";
char lbl_1_data_4B2D0[] __attribute__((aligned(4))) = "TOSHIYA YAMAGUCHI";
char lbl_1_data_4B2E4[] __attribute__((aligned(4))) = "CABINET DESIGNERS";
char lbl_1_data_4B2F8[] __attribute__((aligned(4))) = "SATOSHI DOI";
char lbl_1_data_4B304[] __attribute__((aligned(4))) = "YASUHIRO WADA";
char lbl_1_data_4B314[] __attribute__((aligned(4))) = "YASUKI HARUTA";
char lbl_1_data_4B324[] __attribute__((aligned(4))) = "reserved by daiki kasho. \"F-ZERO AX\" copyrights of Game, Scenario";
#endif

CreditLine lbl_1_data_4B368[] __attribute__((aligned(4))) = {
#if VERSION != VERSION_PAL
    {355, 320, 320, 192, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B38},
    {-1, 0, 0, 32, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49B44},
    {700, 320, 320, 32, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B58},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49B64},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B78},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49B8C},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B9C},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49BB4},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49BC4},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49BDC},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49BEC},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C04},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49C18},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C34},
    {1045, 320, 320, 96, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49C44},
    {1045, 320, 180, 128, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C50},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C74},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C90},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CAC},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CCC},
    {1045, 320, 460, 128, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C64},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C80},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49C9C},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CBC},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49CE0},
    {1045, 320, 320, 288, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49E64},
    {1045, 320, 180, 320, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E70},
    {1045, 320, 460, 320, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E80},
    {1390, 320, 320, 72, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49CF0},
    {1390, 320, 180, 96, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D10},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D30},
    {1390, 320, 460, 96, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D24},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D40},
    {1390, 320, 320, 152, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49D54},
    {1390, 320, 180, 176, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D64},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D84},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DA0},
    {-1, 0, 0, 24, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B1C0},
    {-1, 0, 0, 0, 1, 12, 20, 1, 0xFFFFFFFF, lbl_1_data_4B1DC},
    {1390, 320, 460, 176, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D70},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49D94},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B200},
    {-1, 0, 0, 24, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B204},
    {-1, 0, 0, 0, 1, 12, 20, 1, 0xFFFFFFFF, lbl_1_data_4B220},
    {1390, 320, 320, 288, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49DE4},
    {1390, 320, 180, 312, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49DF8},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E18},
    {1390, 320, 460, 312, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E08},
    {1390, 320, 320, 368, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49E2C},
    {1390, 320, 180, 392, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E44},
    {1390, 320, 460, 392, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E58},
    {1735, 320, 320, 72, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4B250},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49E98},
    {1735, 320, 320, 144, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F48},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F58},
    {1735, 320, 320, 224, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F6C},
    {1735, 320, 180, 248, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F78},
    {1735, 320, 460, 248, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49F84},
    {1735, 320, 320, 296, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F94},
    {1735, 320, 180, 320, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49FA8},
    {1735, 320, 460, 320, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_49FB8},
    {1735, 320, 320, 372, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4B260},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B270},
    {2080, 320, 320, 72, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4B280},
    {2080, 320, 180, 96, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B298},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B2B0},
    {2080, 320, 460, 96, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B2C0},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B2D0},
    {2080, 320, 320, 168, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4B2E4},
    {2080, 320, 180, 192, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B2F8},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B304},
    {2080, 320, 460, 192, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4B314},
    {2080, 320, 320, 288, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A094},
    {2080, 320, 180, 312, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0A0},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0C4},
    {2080, 320, 460, 312, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0B0},
    {2080, 320, 320, 380, 1, 18, 18, 5, 0x00FFFFFF, lbl_1_data_4B200},
    {2435, 320, 320, 48, 1, 24, 20, 2, 0xFF0000FF, lbl_1_data_4A0D0},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49B38},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0DC},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A0F0},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A0FC},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A10C},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A118},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_49F6C},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A128},
    {-1, 0, 0, 48, 1, 16, 16, 0, 0x00FFFFFF, lbl_1_data_4A138},
    {-1, 0, 0, 24, 1, 18, 18, 1, 0xFFFFFFFF, lbl_1_data_4A14C},
    {4700, 500, 320, 170, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A2A8},
    {-1, 0, 0, 24, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A2EC},
    {-1, 0, 0, 24, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A328},
    {-1, 0, 0, 24, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A368},
    {-1, 0, 0, 24, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4B324},
    {-1, 0, 0, 24, 1, 14, 16, 6, 0xFFFFFFFF, lbl_1_data_4A3F4},
#endif
    {-2, 5100, 0, 0, 0, 0, 0, 0, 0x00FFFFFF, 0},
};

#if VERSION != VERSION_PAL /* ranking_b.c defines it for PAL */
CreditLine lbl_1_data_4BDCC[] __attribute__((aligned(4))) = {
    {420, 160, 320, 192, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49B38},
    {-1, 0, 0, 30, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49B44},
    {580, 160, 320, 30, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49B58},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49B64},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49B78},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49B8C},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49B9C},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49BB4},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49BC4},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49BDC},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49BEC},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C04},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49C18},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C34},
    {740, 160, 320, 96, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49C44},
    {740, 160, 180, 118, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C50},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C74},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C90},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49CAC},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49CCC},
    {740, 160, 460, 118, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C64},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C80},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49C9C},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49CBC},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49CE0},
    {740, 160, 320, 264, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49E64},
    {740, 160, 180, 286, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49E70},
    {740, 160, 460, 286, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49E80},
    {900, 160, 320, 42, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49CF0},
    {900, 160, 180, 64, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D10},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D30},
    {900, 160, 460, 64, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D24},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D40},
    {900, 160, 320, 120, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49D54},
    {900, 160, 180, 142, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D64},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D84},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49DA0},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B1C0},
    {-1, 0, 0, 0, 1, 12, 20, 1, 0xFFFFFFFF, lbl_1_data_4B1DC},
    {900, 160, 460, 142, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D70},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49D94},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B200},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B204},
    {-1, 0, 0, 0, 1, 12, 20, 1, 0xFFFFFFFF, lbl_1_data_4B220},
    {900, 160, 320, 242, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49DE4},
    {900, 160, 180, 264, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49DF8},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49E18},
    {900, 160, 460, 264, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49E08},
    {900, 160, 320, 320, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49E2C},
    {900, 160, 180, 342, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49E44},
    {900, 160, 460, 342, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49E58},
    {1060, 160, 320, 72, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4B250},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49E98},
    {1060, 160, 320, 128, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49F48},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49F58},
    {1060, 160, 320, 200, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49F6C},
    {1060, 160, 180, 222, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49F78},
    {1060, 160, 460, 222, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49F84},
    {1060, 160, 320, 260, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49F94},
    {1060, 160, 180, 282, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49FA8},
    {1060, 160, 460, 282, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_49FB8},
    {1060, 160, 320, 336, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4B260},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B270},
    {1220, 160, 320, 42, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4B280},
    {1220, 160, 180, 64, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B298},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B2B0},
    {1220, 160, 460, 64, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B2C0},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B2D0},
    {1220, 160, 320, 132, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4B2E4},
    {1220, 160, 180, 154, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B2F8},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B304},
    {1220, 160, 460, 154, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4B314},
    {1220, 160, 320, 240, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4A094},
    {1220, 160, 180, 264, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A0A0},
    {-1, 0, 0, 22, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A0C4},
    {1220, 160, 460, 264, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A0B0},
    {1220, 160, 320, 340, 1, 18, 20, 5, 0x00FFFFFF, lbl_1_data_4B200},
    {1380, 160, 320, 42, 1, 24, 20, 2, 0xFF0000FF, lbl_1_data_4A0D0},
    {-1, 0, 0, 42, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49B38},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A0DC},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4A0F0},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A0FC},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4A10C},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A118},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_49F6C},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A128},
    {-1, 0, 0, 40, 1, 16, 18, 0, 0x00FFFFFF, lbl_1_data_4A138},
    {-1, 0, 0, 20, 1, 18, 20, 1, 0xFFFFFFFF, lbl_1_data_4A14C},
    {-2, 1820, 0, 0, 0, 0, 0, 0, 0x00FFFFFF, 0},
};
#endif

/* --- Owned .bss --- */
RankEntry *lbl_1_bss_8EF20[16] __attribute__((aligned(32)));
u32 s_ranking_course_id;
Obj_1_bss_8EF68 lbl_1_bss_8EF68 __attribute__((aligned(8)));
u32 lbl_1_bss_8F3E0 __attribute__((aligned(32)));
s32 lbl_1_bss_8F3E4;
char s_ranking_player_name[0x11];
u32 lbl_1_bss_8F3FC[9];
u8 lbl_1_bss_8F420[8] __attribute__((aligned(32)));
Obj_1_bss_8F428 lbl_1_bss_8F428;

// Rebuild the ranking object when the previous one has been consumed.
void fn_1_1554D0(void) {
    Obj_1_bss_8EF20_At0 *obj = (Obj_1_bss_8EF20_At0 *)lbl_1_bss_8EF20[0];

    if (obj != 0) {
        fn_1_46B4(lbl_801A6410[0], obj, lbl_1_data_49B08, 0xD50);
        lbl_1_bss_8EF20[0] = 0;
    }

    if (lbl_1_bss_8EF20[0] == 0) {
        lbl_1_bss_8EF20[0] =
            (RankEntry *)fn_1_4630(lbl_801A6410[0], 0x230, lbl_1_data_49B08, 0xD55);
    }
}

void fn_1_15555C(void) {
    Obj_1_bss_8EF20_At0 *obj = (Obj_1_bss_8EF20_At0 *)lbl_1_bss_8EF20[0];
    if (obj != 0) {
        fn_1_46B4(lbl_801A6410[0], obj, lbl_1_data_49B08, 0xD63);
        lbl_1_bss_8EF20[0] = 0;
    }
}

s32 fn_1_1555B0(s32 value) {
    u8 *state = (u8 *)&lbl_1_bss_8EF20;
    s16 index_0;
    s16 index_1;
    u8 *table;
    u32 i;
    s32 j;
    u8 *dst;

    if (*(u32 *)state == 0) {
        return 0;
    }

    *(u32 *)(state + 0x40) = value;
    fn_1_12EF80(value, &index_0, &index_1);
    table = (u8 *)&lbl_1_bss_7F0C0 + (index_1 + index_0 * 6) * 0x180;

    for (i = 0; i < 10; i++) {
        fn_80008BA8((void *)(*(u32 *)state + i * 0x38), table + i * 0x20 + 0xf8, 0x20);
    }

    fn_80008BEC(state + 0x48, 0, 0x230);
    dst = state + 0x48;

    for (j = 0; j < 10; j++, dst += 0x38) {
        fn_80008BA8(dst, (void *)(*(u32 *)state + j * 0x38), 0x38);
    }

    return 1;
}

extern void fn_1_12EF80(s16 value, s16 *out_0, s16 *out_1);
extern void fn_1_3EF14(void *);
extern char *strncpy(char *, const char *, size_t);
extern size_t strlen(const char *);

typedef struct {
    u32 unk_0;
    u32 unk_4;
    char name[0x10];
    u16 unk_18;
    u8 unk_1A;
    u8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 pad_21[0x17];
} RankRecord;

typedef struct {
    u32 flags;
    u8 pad_4[0x1440];
    RankRecord e;
    u8 pad_147C[0x3C];
} RankBuf;




/* fn_1_1555B0, inlined into its caller */
static inline s32 fn_1_1555B0_local(s32 value) {
    s16 index_0;
    s16 index_1;
    u8 *table;
    u32 i;
    s32 j;

    if (lbl_1_bss_8EF20[0] == 0) {
        return 0;
    }

    s_ranking_course_id = value;
    fn_1_12EF80(value, &index_0, &index_1);
    table = (u8 *)&lbl_1_bss_7F0C0 + (index_1 + index_0 * 6) * 0x180;

    for (i = 0; i < 10; i++) {
        fn_80008BA8((void *)((u32)lbl_1_bss_8EF20[0] + i * 0x38), table + i * 0x20 + 0xf8, 0x20);
    }

    fn_80008BEC(lbl_1_bss_8EF68.entries, 0, 0x230);
    for (j = 0; j < 10; j++) {
        fn_80008BA8(&lbl_1_bss_8EF68.entries[j], (void *)((u32)lbl_1_bss_8EF20[0] + j * 0x38), 0x38);
    }

    return 112;
}

static inline s32 clamp10(s32 n) {
    return n < 0 ? 0 : (n > 10 ? 10 : n);
}

static inline void fn_1_1556B4_loop10(s32 count, u8 arg0, RankEntry *dst) {
    s32 i;
        for (i = clamp10(count); i < 10; i++) {
            dst[i].unk_0 = 0x0633B3E7;
            dst[i].unk_4 = 0x0633B3E7;
            strncpy(dst[i].name, (char *)lbl_1_data_49B14, strlen((char *)lbl_1_data_49B14));
            dst[i].unk_18 = 0;
            if (arg0 == 0x29) {
                dst[i].unk_1A = 0x29;
            } else if (arg0 == 0x2A) {
                dst[i].unk_1A = 6;
            } else {
                dst[i].unk_1A = arg0;
            }
            dst[i].unk_1B = dst[i].unk_1A;
            dst[i].unk_1C = 0x32;
            dst[i].unk_1D = 0;
            dst[i].unk_1E = 0;
            dst[i].unk_1F = 0;
            dst[i].unk_20 = 0xFF;
        }
}

void fn_1_1556B4(u8 arg0, u8 arg1) {
    RankEntry t;
    RankEntry tmp[10];
    RankBuf buf;
    u8 arg0_local = arg0;
    s32 i;
    RankEntry *e;
    s32 count;
    s32 front;
    s32 back;
    u32 x;
    RankEntry *list;
    u32 y;
    s32 j;
    RankRecord *r;

    if (lbl_1_bss_8EF20[0] == 0) {
        return;
    }

    fn_1_1555B0_local(s_ranking_course_id);

    e = lbl_1_bss_8EF20[0];
    count = 0;
    for (i = 0; i < 10; i++, e++) {
        if (arg0_local == 0x2A && e->unk_0 != 0) {
            e->flag = 1;
            count++;
        } else {
            e->flag = 0;
        }
    }

    if (arg0_local != 0x2A) {
        e = lbl_1_bss_8EF20[0];
        count = 0;
        for (i = 0; i < 10; i++, e++) {
            if (arg0_local == 0x29) {
                if (e->unk_1A > 0x29) {
                    e->flag = 1;
                    count++;
                }
            } else if (e->unk_1A == arg0_local && e->unk_0 != 0) {
                e->flag = 1;
                count++;
            }
        }
    }

    e = lbl_1_bss_8EF20[0];
    front = 0;
    back = 9;
    for (i = 0; i < 10; i++, e++) {
        if (e->flag == 1) {
            tmp[front] = *e;
            front++;
        } else {
            tmp[back] = *e;
            back--;
        }
    }
    fn_80008BA8(lbl_1_bss_8EF20[0], tmp, 0x230);

    list = lbl_1_bss_8EF20[0];
    switch (arg1) {
    case 0:
    default:
        {
            s32 i;
            s32 j;

            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    x = list[i].unk_0;
                    y = list[j].unk_0;
                    if (x > y || (x == 0 && y != 0)) {
                        t = list[i];
                        list[i] = list[j];
                        list[j] = t;
                    }
                }
            }
        }
        break;
    case 1:
        {
            s32 i;
            s32 j;

            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    x = list[i].unk_18;
                    y = list[j].unk_18;
                    if (x < y || (x == 0 && y != 0)) {
                        t = list[i];
                        list[i] = list[j];
                        list[j] = t;
                    }
                }
            }
        }
        break;
    case 2:
        {
            s32 i;
            s32 j;

            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    x = list[i].unk_4;
                    y = list[j].unk_4;
                    if (x > y || (x == 0 && y != 0)) {
                        t = list[i];
                        list[i] = list[j];
                        list[j] = t;
                    }
                }
            }
        }
        break;
    }

    fn_80008BEC(lbl_1_bss_8EF68.entries, 0, 0x230);
    {
        RankEntry *list;
        for (i = 0; i < clamp10(count); i++) {
            list = lbl_1_bss_8EF20[0];
            lbl_1_bss_8EF68.entries[i].unk_0 = list[i].unk_0;
            lbl_1_bss_8EF68.entries[i].unk_4 = list[i].unk_4;
            lbl_1_bss_8EF68.entries[i].unk_18 = list[i].unk_18;
            lbl_1_bss_8EF68.entries[i].unk_1A = list[i].unk_1A;
            lbl_1_bss_8EF68.entries[i].unk_1B = list[i].unk_1B;
            lbl_1_bss_8EF68.entries[i].unk_1C = list[i].unk_1C;
            lbl_1_bss_8EF68.entries[i].unk_1D = list[i].unk_1D;
            lbl_1_bss_8EF68.entries[i].unk_1E = list[i].unk_1E;
            lbl_1_bss_8EF68.entries[i].unk_1F = list[i].unk_1F;
            lbl_1_bss_8EF68.entries[i].unk_20 = list[i].unk_20;
            strncpy(lbl_1_bss_8EF68.entries[i].name, list[i].name, 0x10);
        }

        fn_1_1556B4_loop10(count, arg0_local, lbl_1_bss_8EF68.entries);
    }

    lbl_1_bss_8F3E0 = 0;
    lbl_1_bss_8F3E4 = -1;
    fn_1_3EF14(&buf);
    if (buf.flags & 0x1000) {
        r = &buf.e;
        e = lbl_1_bss_8EF20[0];
        for (i = 9; i >= 0; i--) {
            if (r->unk_0 == e[i].unk_0 && r->unk_18 == e[i].unk_18 && r->unk_1A == e[i].unk_1A
                && r->unk_1B == e[i].unk_1B && r->unk_1C == e[i].unk_1C && r->unk_1D == e[i].unk_1D
                && r->unk_1E == e[i].unk_1E && r->unk_1F == e[i].unk_1F) {
                lbl_1_bss_8F3E4 = i;
                lbl_1_bss_8F3E0 = 1;
                break;
            }
        }
    }
}

u32 fn_1_155F7C(void) {
    return lbl_1_bss_8F3E0;
}

u32 fn_1_155F8C(void) {
    return lbl_1_bss_8F3E4;
}

void fn_1_155F9C(u32 value) {
    lbl_1_bss_8F3E0 = value;
}

void fn_1_155FA8(u32 value) {
    lbl_1_bss_8F3E4 = value;
}


typedef unsigned char u8;
typedef unsigned short u16;

typedef float f32;
typedef double f64;

typedef unsigned long size_t;

/* lbl_1_bss_8EF20: .bss size 0x48, 5 refs from ranking.c */
typedef struct {
f32 unk_0; /* 12 loads, 6 stores */
u32 unk_4; /* 2 loads, 0 stores */
f64 unk_8; /* 8 loads, 6 stores */
f64 unk_10; /* 8 loads, 6 stores */
u16 unk_18; /* 10 loads, 6 stores */
u8 unk_1A; /* 2 loads, 0 stores */
u8 pad_1B[0x5];
f64 unk_20; /* 8 loads, 6 stores */
f64 unk_28; /* 8 loads, 6 stores */
f64 unk_30; /* 9 loads, 10 stores */
u32 unk_38; /* 2 loads, 0 stores */
u8 pad_3C[0x16];
u8 unk_52; /* 2 loads, 0 stores */
u8 pad_53[0x15];
u8 unk_68; /* 0 loads, 4 stores */
u8 pad_69[0x7];
u32 unk_70; /* 1 loads, 0 stores */
u8 pad_74[0x2C];
u8 unk_A0; /* 0 loads, 2 stores */
u8 pad_A1[0x7];
u32 unk_A8; /* 1 loads, 0 stores */
u8 pad_AC[0x2C];
u8 unk_D8; /* 0 loads, 2 stores */
u8 pad_D9[0x7];
u32 unk_E0; /* 1 loads, 0 stores */
u8 pad_E4[0x2C];
u8 unk_110; /* 0 loads, 2 stores */
} Obj_1_bss_8EF20_At0_np_fn_1_155FB4;
typedef struct {
Obj_1_bss_8EF20_At0_np_fn_1_155FB4 *unk_0; /* 17 loads, 3 stores */
u8 pad_4[0x3C];
u32 unk_40; /* 1 loads, 2 stores */
u8 pad_44[0x4];
} Obj_1_bss_8EF20_np_fn_1_155FB4;

extern void fn_1_3EF14(void *);
extern char *strncpy(char *, const char *, size_t);
void fn_1_155FB4(char *arg) {
    RankBuf buf;
    RankRecord *r;
    RankEntry *list;
    s32 i;

    strncpy(s_ranking_player_name, arg, 0x10);
    s_ranking_player_name[0x10] = 0;
    fn_1_3EF14(&buf);
    if (buf.flags & 0x1000) {
        r = &buf.e;
        list = lbl_1_bss_8EF20[0];
        for (i = 9; i >= 0; i--) {
            if (list[i].unk_0 == r->unk_0 && list[i].unk_18 == r->unk_18 && list[i].unk_1A == r->unk_1A
                && list[i].unk_1B == r->unk_1B && list[i].unk_1C == r->unk_1C && list[i].unk_1D == r->unk_1D
                && list[i].unk_1E == r->unk_1E && list[i].unk_1F == r->unk_1F) {
                strncpy(list[i].name, arg, 0x10);
                break;
            }
        }
        for (i = 9; i >= 0; i--) {
            if (lbl_1_bss_8EF68.entries[i].unk_0 == r->unk_0 && lbl_1_bss_8EF68.entries[i].unk_18 == r->unk_18
                && lbl_1_bss_8EF68.entries[i].unk_1A == r->unk_1A
                && lbl_1_bss_8EF68.entries[i].unk_1B == r->unk_1B && lbl_1_bss_8EF68.entries[i].unk_1C == r->unk_1C
                && lbl_1_bss_8EF68.entries[i].unk_1D == r->unk_1D
                && lbl_1_bss_8EF68.entries[i].unk_1E == r->unk_1E && lbl_1_bss_8EF68.entries[i].unk_1F == r->unk_1F) {
                strncpy(lbl_1_bss_8EF68.entries[i].name, arg, 0x10);
                break;
            }
        }
    }
}

u32 *fn_1_156198(u32 arg0) {
    u32 *v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    struct { u32 a[14]; } loc_78;
    struct { u32 a[14]; } loc_40;
    struct { u32 a[14]; } loc_8;
    /* frame */
    u32 t0;
    t0 = fn_1_156218(arg0, &loc_78, &loc_40, &loc_8);
    if ((s32)t0 == 0) {
        v0 = 0;
    } else {
        v1 = loc_78.a[2];
        v2 = loc_78.a[3];
        v3 = loc_78.a[4];
        v4 = loc_78.a[5];
        v5 = loc_78.a[6];
        v6 = loc_78.a[7];
        lbl_1_bss_8F3FC[0] = loc_78.a[0];
        lbl_1_bss_8F3FC[1] = loc_78.a[1];
        lbl_1_bss_8F3FC[2] = v1;
        lbl_1_bss_8F3FC[3] = v2;
        lbl_1_bss_8F3FC[4] = v3;
        lbl_1_bss_8F3FC[5] = v4;
        lbl_1_bss_8F3FC[6] = v5;
        lbl_1_bss_8F3FC[7] = v6;
        v0 = lbl_1_bss_8F3FC;
    }
    return v0;
}

typedef struct {
    u32 words[8];
} fn_1_156218_RankingRecord;

typedef struct {
    u8 pad[0x18];
    u16 value;
} fn_1_156218_RankingValue;

s32 fn_1_156218(u32 id, void *out0, void *out1, void *out2)
{
    fn_1_156218_RankingRecord *record = (fn_1_156218_RankingRecord *)out0;
    fn_1_156218_RankingValue *value = (fn_1_156218_RankingValue *)out1;
    fn_1_156218_RankingRecord *extra = (fn_1_156218_RankingRecord *)out2;
    s16 row;
    s16 column;
    s32 index;
    s32 i;

    fn_1_12EF80(id, &row, &column);
    index = column + row * 6;
    for (i = 0; i < 10; i++) {
        if (((fn_1_156218_RankingValue *)((u8 *)&lbl_1_bss_7F0C0 + index * 0x180 + i * 0x20 + 0xF8))->value != 0) {
            *record = *(fn_1_156218_RankingRecord *)((u8 *)&lbl_1_bss_7F0C0.unk_F8 + index * 0x180 + i * 0x20);
            *extra = *(fn_1_156218_RankingRecord *)((u8 *)&lbl_1_bss_7F0C0.unk_238 + index * 0x180);
            value->value = *(u16 *)((u8 *)&lbl_1_bss_7F0C0.unk_258 + index * 0x180);
            return 1;
        }
    }
    *record = *(fn_1_156218_RankingRecord *)((u8 *)&lbl_1_bss_7F0C0.unk_F8 + index * 0x180);
    *extra = *(fn_1_156218_RankingRecord *)((u8 *)&lbl_1_bss_7F0C0.unk_238 + index * 0x180);
    value->value = *(u16 *)((u8 *)&lbl_1_bss_7F0C0.unk_258 + index * 0x180);
    return 0;
}

u16 fn_1_1563E8(u8 *data, s32 len) {
    u16 table[256];
    u32 i;
    u32 j;
    u16 crc;

    for (i = 0; i <= 0xff; i++) {
        crc = i;
        for (j = 0; j < 8; j++) {
            crc = (crc & 1) ? ((crc >> 1) ^ 0x8408) : (crc >> 1);
        }
        table[i] = crc;
    }

    crc = 0xFFFF;
    while (--len >= 0) {
        crc = (crc >> 8) ^ table[(crc & 0xff) ^ *data++];
    }

    return (crc ^ 0xFFFF) & 0xFFFF;
}

void fn_1_1564D0(void) {
    fn_1_451C();
    fn_1_A1340();
    if (lbl_1_bss_962 != 0x7d) {
        lbl_1_bss_96A = 0x7d;
    }
}

void fn_1_156510(void) {
    fn_1_A1360();
}

// fn_1_156530: empty in retail (single blr).
void fn_1_156530(void) {
}

void fn_1_156534(void) {
    fn_1_A1364();
}

// fn_1_156554: empty in retail (single blr).
void fn_1_156554(void) {
}

// fn_1_156558: empty in retail (single blr).
void fn_1_156558(void) {
}

// fn_1_15655C: empty in retail (single blr).
void fn_1_15655C(void) {
}

// fn_1_156560: empty in retail (single blr).
void fn_1_156560(void) {
}

// fn_1_156564: empty in retail (single blr).
void fn_1_156564(void) {
}

// fn_1_156568: empty in retail (single blr).
void fn_1_156568(void) {
}

void fn_1_15656C(void) {
    lbl_1_bss_8F420[0] = 0;
}

// fn_1_15657C: empty in retail (single blr).
void fn_1_15657C(void) {
}

// fn_1_156580: empty in retail (single blr).
void fn_1_156580(void) {
}

// fn_1_156584: empty in retail (single blr).
void fn_1_156584(void) {
}

// fn_1_156588: empty in retail (single blr).
void fn_1_156588(void) {
}

// fn_1_15658C: empty in retail (single blr).
void fn_1_15658C(void) {
}

// fn_1_156590: empty in retail (single blr).
void fn_1_156590(void) {
}

// fn_1_156594: empty in retail (single blr).
void fn_1_156594(void) {
}

// fn_1_156598: empty in retail (single blr).
void fn_1_156598(void) {
}

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u8 unk_30;
    u8 pad_31[3];
    f32 unk_34;
    u8 pad_38[0x1c];
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C;
    u32 unk_60;
    u32 unk_64;
    u32 unk_68;
    u32 unk_6C;
    u32 unk_70;
    u32 unk_74;
    u32 unk_78;
    u32 unk_7C;
    u8 unk_80;
    u8 pad_81[3];
    f32 unk_84;
    u8 pad_88[0x18];
} fn_1_15659C_RankingEntry;

extern void fn_80008BEC(void *dst, int value, int size);

// Clears both ranking entries to their default sentinel values.
void fn_1_15659C(void) {
    fn_1_15659C_RankingEntry *obj;
    f32 value;
    int i;

    fn_80008BEC(&lbl_1_bss_8F428, 0, 0x140);
    obj = (fn_1_15659C_RankingEntry *)&lbl_1_bss_8F428;
    value = 0.0f;
    for (i = 0; i < 2; i++) {
        obj->unk_4 = -1;
        obj->unk_C = -1;
        obj->unk_10 = -1;
        obj->unk_14 = -1;
        obj->unk_1C = -1;
        obj->unk_20 = -1;
        obj->unk_18 = -1;
        obj->unk_8 = -1;
        obj->unk_24 = -1;
        obj->unk_28 = -1;
        obj->unk_2C = -1;
        obj->unk_34 = value;
        obj->unk_30 = 0;
        obj->unk_54 = -1;
        obj->unk_5C = -1;
        obj->unk_60 = -1;
        obj->unk_64 = -1;
        obj->unk_6C = -1;
        obj->unk_70 = -1;
        obj->unk_68 = -1;
        obj->unk_58 = -1;
        obj->unk_74 = -1;
        obj->unk_78 = -1;
        obj->unk_7C = -1;
        obj->unk_84 = value;
        obj->unk_80 = 0;
        obj++;
    }
}

typedef Obj_1_bss_8F428 RankingEntry;

// Initializes one ranking entry and registers it with the ranking system.
void fn_1_15665C(void *owner, s32 index) {
    RankingEntry *entry;

    entry = (RankingEntry *)((u8 *)&lbl_1_bss_8F428 + index * 0x50);
    fn_80008BEC(entry, 0, 0x50);
    entry->unk_0 = 0;
    entry->unk_4 = (u32)owner;
    entry->unk_8 = -1;
    entry->unk_C = -1;
    entry->unk_10 = -1;
    entry->unk_14 = -1;
    entry->unk_1C = -1;
    entry->unk_20 = -1;
    entry->unk_18 = -1;
    entry->unk_24 = -1;
    entry->unk_28 = -1;
    entry->unk_2C = -1;
    entry->unk_34 = 0.0f;
    fn_1_1568C4(entry);
}

// Updates the indexed ranking entry's value through the shared ranking helper.
void fn_1_1566F8(s32 index, void *arg) {
    fn_80008BA8(&lbl_1_bss_8F428.unk_34 + index * 0x14, arg, 0x1c);
}

// Clears the indexed ranking entry's status and score markers.
void fn_1_156730(s32 index) {
    u32 *entry = &lbl_1_bss_8F428.unk_0 + index * 0x14;

    entry[0] = 0;
    entry[1] = -1;
}

// Processes the indexed ranking entry unless its status marks it as unused.
void fn_1_156754(s32 index) {
    u32 *entry = &lbl_1_bss_8F428.unk_0 + index * 0x14;

    if (entry[1] + 0x10000 != 0xffff) {
        fn_1_1569E8(entry);
        fn_1_1568C4(entry);
    }
}

extern void fn_1_1569A0(void *);
extern void fn_1_156B18(void *);

typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x2c];
    f32 unk_34;
    u8 pad_38[0x14];
    u8 unk_4c;
} fn_1_1567A8_Entry;

extern void fn_1_156C08(void *);
extern void fn_1_156D9C(void *);
extern void fn_1_157070();
extern void fn_1_156F54();
extern void fn_1_157200();
extern void fn_1_157358();
extern void fn_1_1576B4();
extern void fn_1_157598();

void fn_1_1567A8(s32 index) {
    fn_1_1567A8_Entry *entry;
    u32 value;
    f32 field_value;

    entry = (fn_1_1567A8_Entry *)&lbl_1_bss_8F428 + index;
    value = entry->unk_4;
    if (entry->unk_4 + 0x10000 != 0xffff) {
        field_value = entry->unk_34;
        if (0.0f == field_value) {
            if (entry->unk_4 + 0x10000 == 0xffff) {
                return;
            } else {
                fn_1_1569E8(entry);
                fn_1_1568C4(entry);
                return;
            }
        } else if (entry->unk_4c & 0x80) {
            fn_1_156B18(entry);
            fn_1_1568C4(entry);
        } else {
            fn_1_1569A0(entry);
            fn_1_156C08(entry);
            fn_1_156D9C(entry);
            fn_1_157070(entry);
            fn_1_156F54(entry);
            fn_1_157200(entry);
            fn_1_157358(entry);
        }
        fn_1_1576B4(entry);
        fn_1_157598(entry);
    }
}

// Refreshes an entry when its ranking value is not the invalid sentinel.
void fn_1_156884(s32 index) {
    Obj_1_bss_8F428 *entry;
    u32 value;

    entry = (Obj_1_bss_8F428 *)((u8 *)&lbl_1_bss_8F428 + index * 0x50);
    value = entry->unk_4;
    if (value + 0x10000 != 0xffff) {
        fn_1_1574E0(entry, value);
    }
}

typedef struct {
    u32 flags;
    u32 value;
    u32 key;
} fn_1_1568C4_RankingState;

typedef struct {
    u8 field8;
    u8 _pad9[3];
    s32 fieldC;
    s32 field10;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 field17;
    u16 field18;
    u16 field1A;
    u8 _pad1C[0x14];
} fn_1_1568C4_RankingConfig;

extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern s32 fn_8006B6F8();

void fn_1_1568C4(void *arg) {
    fn_1_1568C4_RankingState *state = (fn_1_1568C4_RankingState *)arg;
    u32 value;
    s32 success;
    fn_1_1568C4_RankingConfig config;
    u32 key;

    config.field8 = 7;
    config.fieldC = -1;
    config.field15 = config.field14 = config.field10 = success = 0;
    config.field16 = config.field17 = 0x55;
    config.field18 = config.field1A = 0x55;

    value = state->value;
    key = state->key;
    if (((0x10000) + key) == 0xffff) {
        if (fn_8006B55C(value, &state->key, &config) >= 0) {
            success = 1;
        }
    } else {
        if (fn_8006B628(key, &config) >= 0) {
            success = 1;
        }
    }

    if (success != 0 && (state->flags & 1) == 0 &&
        fn_8006B6F8(state->key) >= 0) {
        state->flags |= 1;
    }
}

typedef struct {
    u32 flags;
    u8 _pad04[4];
    void *data;
} fn_1_1569A0_State;

void fn_1_1569A0(void *arg) {
    fn_1_1569A0_State *state = (fn_1_1569A0_State *)arg;
    if (state->flags & 1) {
        fn_8006B7B4(state->data);
        state->flags &= ~1;
    }
}

typedef struct {
    u32 flags;
    u8 _pad04[8];
    void *data0;
    void *data1;
    void *data2;
    s32 value;
    void *data3;
    void *data4;
    u8 _pad24[4];
    void *data5;
    void *data6;
} fn_1_1569E8_State;

/* Releases pending ranking resources and resets their status flags. */
void fn_1_1569E8(void *entry) {
    fn_1_1569E8_State *state = (fn_1_1569E8_State *)entry;

    if (state->flags & 4) {
        fn_8006B7B4(state->data1);
        state->flags &= ~4;
    }
    if (state->flags & 2) {
        fn_8006B7B4(state->data0);
        state->flags &= ~2;
    }
    if (state->flags & 8) {
        fn_8006B7B4(state->data2);
        state->flags &= ~8;
    }
    if (state->flags & 0x20) {
        fn_8006B7B4(state->data3);
        state->flags &= ~0x20;
    }
    if (state->flags & 0x40) {
        fn_8006B7B4(state->data4);
        state->flags &= ~0x40;
    }
    if ((u32)(state->value + 0x10000) != 0xffff) {
        fn_8006B870();
        state->value = -1;
    }
    state->flags &= ~0x10;
    if (state->flags & 0x80) {
        fn_8006B7B4(state->data5);
        state->flags &= ~0x80;
    }
    if (state->flags & 0x100) {
        fn_8006B7B4(state->data6);
        state->flags &= ~0x100;
    }
}

typedef struct {
    u32 flags;
    u8 _pad04[8];
    void *data0;
    void *data1;
    void *data2;
    s32 value;
    void *data3;
    void *data4;
} fn_1_156B18_State;

void fn_1_156B18(void *arg) {
    fn_1_156B18_State *state = (fn_1_156B18_State *)arg;
    if (state->flags & 4) {
        fn_8006B7B4(state->data1);
        state->flags &= ~4;
    }
    if (state->flags & 2) {
        fn_8006B7B4(state->data0);
        state->flags &= ~2;
    }
    if (state->flags & 8) {
        fn_8006B7B4(state->data2);
        state->flags &= ~8;
    }
    if (state->flags & 32) {
        fn_8006B7B4(state->data3);
        state->flags &= ~32;
    }
    if (state->flags & 64) {
        fn_8006B7B4(state->data4);
        state->flags &= ~64;
    }
    if ((u32)(state->value + 0x10000) != 0xffff) {
        fn_8006B870();
        state->value = -1;
    }
    state->flags &= ~0x10;
}

typedef struct Sig_fn_8006B55C_Fn8006B55CFlags { u8 flag7:1; u8 flag6:1; u8 rest:6; } Sig_fn_8006B55C_Fn8006B55CFlags;
typedef struct Sig_fn_8006B55C_Fn8006B55CData {
    u8 flags_pad[4]; Sig_fn_8006B55C_Fn8006B55CFlags flags; u8 _pad0[3];
    u16 value; u8 _pad1[0x44]; u8 payload[1];
} Sig_fn_8006B55C_Fn8006B55CData;
typedef struct {
    u32 flags; Sig_fn_8006B55C_Fn8006B55CData *data; u32 pad8; u32 handle;
    u8 pad10[0x28]; f32 value; f32 delta;
} Sig_fn_1_156C08_Entry;
/* Starts the request on a handle (opening the handle first if it is unset); nonzero on success. */
static inline int ranking_open_request(u32 *handle, void *owner, void *request) {
    int success = 0;
    u32 h = *handle;

    if (h + 0x10000 == 0xffff) {
        if (fn_8006B55C(owner, handle, request) >= 0) {
            success = 1;
        }
    } else {
        if (fn_8006B628(h, request) >= 0) {
            success = 1;
        }
    }
    return success;
}

typedef struct {
    u8 type;
    u8 _pad01[3];
    s32 value04;
    s32 value08;
    u16 width;
    u16 height;
    s32 value10;
    s32 value14;
    u8 value18;
    u8 value19;
    u8 _pad1a[10];
} Request_6C08;

void fn_1_156C08(void *arg0_p) {
    Sig_fn_1_156C08_Entry *arg0 = (Sig_fn_1_156C08_Entry *)arg0_p;
    f32 v1; f32 v3; s32 v13_2; f32 v7; s32 negative;
    Request_6C08 loc_8;
    v1 = -1.899999976158142f;
    (void)v1; (void)v1;
    v1 = (f32)(v1 * arg0->delta);
    if (v1 > 25.0f) v1 = 25.0f;
    else if (v1 < -25.0f) v1 = -25.0f;
    v1 += arg0->value;
    negative = v1 < 0.0f;
    v7 = PPC_FABS(v1);
    if (v7 > 30.0f) {
        v7 = (f32)(1.5f * (v7 - 30.0f)) + 30.0f;
        if (v7 > 170.0f) {
            v7 = (f32)(0.5f * (v7 - 170.0f)) + 170.0f;
            if (v7 > 248.0f) v7 = 248.0f;
        }
    }
    if (negative) v7 = -v7;
    loc_8.type = 0;
    loc_8.value04 = -1;
    loc_8.value08 = 0;
    loc_8.width = (s32)v7;
    loc_8.height = 90;
    loc_8.value10 = 0;
    loc_8.value14 = 0;
    loc_8.value18 = 0;
    loc_8.value19 = 190;
    if (ranking_open_request(&arg0->handle, arg0->data, &loc_8) && (arg0->flags & 2) == 0) {
        if (fn_8006B6F8(arg0->handle) >= 0) arg0->flags |= 2;
    }
}

typedef struct {
    s32 unk_00;
    void *unk_04;
    u8 _pad_08[0x10];
    u32 unk_18;
    u8 _pad_1c[0x24];
    f32 unk_40;
    f32 unk_44;
    u8 _pad_48[4];
    u8 unk_4c;
    u8 unk_4d;
} RankSlot;

typedef struct {
    s8 unk_00;
    u8 _pad_01[3];
    u32 unk_04;
    u32 unk_08;
    u8 unk_0c;
    u8 _pad_0d;
    u16 unk_0e;
    s16 unk_10;
    s16 unk_12;
    u16 unk_14;
    s32 unk_18;
    s32 unk_1c;
    s8 unk_20;
    s8 unk_21;
} RankEntry_D9C;


void fn_1_156D9C(void *slot_p)
{
    RankSlot *slot = (RankSlot *)slot_p;
    u32 digit;
    s32 idx;
    RankEntry_D9C entry;

    if (slot->unk_4c & 1) {
        f32 v = 10.0f * slot->unk_44;
        if (v > 60.0f) {
            v = 60.0f;
        }
        idx = ((s32)v + 10) & 0xff;
    } else {
        f32 c = 1.0f - (slot->unk_40 / 1000.0f);
        f32 v;
        if (c < 0.1f) {
            c = 0.1f;
        }
        if ((v = 10.0f * slot->unk_44) > 60.0f) {
            v = 60.0f;
        }
        idx = ((10.0f + v) * c);
    }

    digit = (u8)(*((u8 *)&lbl_1_data_49B20 + slot->unk_4d % 5));

    entry.unk_04 = -1;
    entry.unk_0e = 0x5a;
    entry.unk_08 = 0;
    entry.unk_0c = idx;
    entry.unk_10 = 0x3c;
    entry.unk_00 = digit;
    entry.unk_12 = 0;
    entry.unk_14 = 0;
    entry.unk_18 = 0;
    entry.unk_1c = 0;
    entry.unk_20 = 0;
    entry.unk_21 = 0;

    if (ranking_open_request(&slot->unk_18, slot->unk_04, &entry) && !(slot->unk_00 & 0x10)) {
        if (fn_8006B6F8(slot->unk_18) >= 0) {
            slot->unk_00 |= 0x10;
        }
    }
}

typedef struct {
    u32 flags;
    void *resource;
    u8 _pad08[0xc];
    u32 key;
    u8 _pad18[0x34];
    u8 status;
} RankingState;

typedef struct {
    u8 kind;
    u8 _pad01[3];
    u32 size;
    u32 value;
    u8 limit;
    u8 _pad0d;
    u16 span;
    u16 duration;
    u16 _pad12;
    u16 _pad14;
    u32 count;
    u32 rate;
    u8 _pad20;
    u8 _pad21;
} Request;

extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern s32 fn_8006B6F8();


void fn_1_156F54(RankingState *state) {
    Request request;

    if (state->status & 8) {
        request.kind = 4;
        request.size = 0x17c;
        request.value = 0;
        request.limit = 0xa0;
        request.span = 0x5a;
        request.duration = 0x1e;
        request._pad12 = 0;
        request._pad14 = 0;
        request.count = 5;
        request.rate = 100;
        request._pad20 = 0;
        request._pad21 = 0;

        if (!(state->flags & 8)) {
            if (ranking_open_request(&state->key, state->resource, &request) && !(state->flags & 8)) {
                if (fn_8006B6F8(state->key) >= 0) {
                    state->flags |= 8;
                }
            }
        } else {
            fn_8006B6F8(state->key);
        }
    }
}

extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern s32 fn_8006B6F8();

typedef struct {
    u32 flags;
    u32 value04;
    u8 unk08[8];
    u32 handle10;
    u8 unk14[0x20];
    f32 value34;
    u8 unk38[0x10];
    f32 value48;
    u8 flags4c;
} State;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    u32 unk4;
    u32 unk8;
    u8 unkc;
    u8 padd;
    u16 unke;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[2];
    u32 unk18;
    u32 unk1c;
    u8 unk20;
    u8 unk21;
} Request_7070;

void fn_1_157070(State *state) {
    Request_7070 request;
    f32 amount;

    if (state->flags4c & 4) {
        amount = -state->value48 / state->value34;
        amount = (amount - 2.0f) / 2.8000002f;
        if (amount > 1.0f) {
            amount = 1.0f;
        } else if (amount < 0.0f) {
            amount = 0.0f;
        }

        request.unk0 = 2;
        request.unk4 = (s32)(600.0f * amount) + 300;
        request.unk8 = 0;
        request.unkc = (s32)(140.0f * amount) + 80;
        request.unke = 90;
        request.unk10 = 100;
        request.unk12 = 0;
        request.unk14 = 0;
        request.unk18 = 5;
        request.unk1c = 200;
        request.unk20 = 0;
        request.unk21 = 0;

        if (!(state->flags & 4)) {
            if (ranking_open_request(&state->handle10, (void *)state->value04, &request) && !(state->flags & 4)) {
                if (fn_8006B6F8(state->handle10) >= 0) {
                    state->flags |= 4;
                }
            }
        } else {
            fn_8006B6F8(state->handle10);
        }
    }
}


extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern s32 fn_8006B6F8();

typedef struct {
    u32 flags;
    void *arg04;
    u8 _pad08[0x14];
    u32 entry;
    u8 _pad20[0x18];
    f32 value;
    u8 _pad3c[0x10];
    u8 status;
} RankingState_7200;

typedef struct {
    u8 kind;
    u8 _pad01[3];
    s32 value0c;
    s32 value10;
    u8 value14;
    u16 value16;
    u16 value18;
    u16 value1a;
    u16 value1c;
    s32 value20;
    s32 value24;
    u8 value28;
    u8 value29;
} RankingRequest;

void fn_1_157200(RankingState_7200 *state) {
    if (state->status & 0x10) {
        RankingRequest request;

        request.kind = 5;
        request.value0c = 330;
        request.value10 = 0;
        request.value14 = 240;
#if VERSION == VERSION_JPN
        request.value16 = 90;
#else
        if (state->value > 5.0f) {
            request.value16 = 90;
        } else if (state->value < -5.0f) {
            request.value16 = 270;
        } else {
            request.value16 = 0;
        }
#endif

        request.value18 = 40;
        request.value1a = 0;
        request.value1c = 0;
        request.value20 = 2;
        request.value24 = 10;
        request.value28 = 0;
        request.value29 = 0;

        if (!(state->flags & 0x20)) {
            if (ranking_open_request(&state->entry, state->arg04, &request) && !(state->flags & 0x20) &&
                fn_8006B6F8(state->entry) >= 0) {
                state->flags |= 0x20;
            }
        } else {
            fn_8006B6F8(state->entry);
        }
    }
}

extern void fn_8006B7B4();
extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern s32 fn_8006B6F8();

typedef struct {
    u32 flags;
    void *field04;
    u8 _pad08[0x18];
    u32 data;
    u8 _pad24[0x0c];
    u8 value30;
    u8 _pad31[0x0f];
    f32 value40;
    u8 _pad44[8];
    u8 enabled4c;
} fn_1_157358_RankingState;

typedef struct {
    u8 type;
    u8 _pad01[3];
    s32 value04;
    s32 value08;
    u8 value0c;
    u8 _pad0d;
    s16 width;
    s16 height;
    s16 x;
    s16 y;
    s32 value18;
    s32 value1c;
    u8 value20;
    u8 value21;
} Packet;

void fn_1_157358(fn_1_157358_RankingState *state) {
    f32 value;
    Packet packet;

    if (state->enabled4c & 0x20) {
        value = state->value40 / 700.0f;
        if (value > 1.0f) {
            value = 1.0f;
        }
        value *= 150.0f;

        if (state->flags & 0x40) {
            u8 converted = value;
            if (converted == state->value30) {
                return;
            }
        }
        state->value30 = value;
    } else {
        if (!(state->flags & 0x40)) {
            return;
        }
        fn_8006B7B4(state->data);
        state->flags &= ~0x40;
        return;
    }

    packet.type = 2;
    packet.value04 = -1;
    packet.value08 = 0;
    packet.value0c = state->value30;
    packet.width = 0x5a;
    packet.height = 0x28;
    packet.x = 0;
    packet.y = 0;
    packet.value18 = 0;
    packet.value1c = 0;
    packet.value20 = 0;
    packet.value21 = 0;

    if (ranking_open_request(&state->data, state->field04, &packet) && !(state->flags & 0x40)) {
        if (fn_8006B6F8(state->data) >= 0) {
            state->flags |= 0x40;
        }
    }
}

#include "types.h"

extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern void fn_8006B7B4();
extern s32 fn_8006B6F8();

typedef struct {
    u8 _pad00[4];
    void *owner;
    u8 _pad08[0x1c];
    u32 value;
} fn_1_1574E0_RankingState;

typedef struct {
    u8 type;
    u8 _pad01[3];
    u32 duration;
    u32 flags;
    u8 strength;
    u8 _pad0d;
    s16 angle;
    s16 value10;
    s16 value12;
    s16 value14;
    u32 value18;
    u32 value1c;
    u8 value20;
    u8 value21;
} fn_1_1574E0_RankingConfig;

void fn_1_1574E0(fn_1_1574E0_RankingState *state) {
    u32 value = state->value;

    if (value + 0x10000u == 0xffffu) {
        fn_1_1574E0_RankingConfig config;
        void *owner;

        config.type = 2;
        config.duration = 300;
        config.flags = 0;
        config.strength = 100;
        config.angle = 90;
        config.value10 = 15;
        config.value12 = 0;
        config.value14 = 0;
        config.value18 = 0;
        config.value1c = 0;
        config.value20 = 0;
        config.value21 = 0;

        owner = state->owner;
        if (value + 0x10000u == 0xffffu) {
            fn_8006B55C(owner, &state->value, &config);
        } else {
            fn_8006B628(value, &config);
        }
    } else {
        fn_8006B7B4(value);
    }

    fn_8006B6F8(state->value);
}

extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern s32 fn_8006B6F8();

typedef struct {
    u32 flags;
    void *owner;
    u8 _pad08[0x20];
    u32 value;
    u8 _pad2c[0x20];
    u8 state;
} fn_1_157598_RankingState;

typedef struct {
    u8 type;
    u8 _pad01[3];
    u32 duration;
    u32 flags;
    u8 strength;
    u8 _pad0d;
    s16 angle;
    s16 value10;
    s16 value12;
    s16 value14;
    u32 value18;
    u32 value1c;
    u8 value20;
    u8 value21;
} fn_1_157598_RankingConfig;

void fn_1_157598(fn_1_157598_RankingState *state) {
    fn_1_157598_RankingConfig config;

    if (!(state->state & 0x40)) {
        return;
    }

    config.type = 4;
    config.duration = 700;
    config.flags = 0;
    config.strength = 250;
    config.angle = 90;
    config.value10 = 100;
    config.value12 = 0;
    config.value14 = 0;
    config.value18 = 20;
    config.value1c = 200;
    config.value20 = 0;
    config.value21 = 0;

    if (!(((0x80) & state->flags))) {
        if (ranking_open_request(&state->value, state->owner, &config)) {
            if (!(((0x80) & state->flags))) {
                if (fn_8006B6F8(state->value) >= 0) {
                    state->flags |= 0x80;
                }
            }
        }
    } else {
        fn_8006B6F8(state->value);
    }
}

extern s32 fn_8006B55C();
extern s32 fn_8006B628();
extern s32 fn_8006B6F8();

typedef struct {
    u8 field00;
    u8 _pad01[3];
    u32 field04;
    u32 field08;
    u8 field0c;
    u8 _pad0d[1];
    u16 field0e;
    u16 field10;
    u16 field12;
    u16 field14;
    u32 field18;
    u32 field1c;
    u8 field20;
    u8 field21;
} RankingConfig_76B4;

typedef struct {
    u32 flags;
    void *field04;
    u8 _pad08[0x24];
    u32 data;
    u8 _pad30[0x1c];
    u8 enabled;
} RankingState_76B4;


void fn_1_1576B4(RankingState_76B4 *state) {
    RankingConfig_76B4 config;

    if (state->enabled & 2) {
        config.field00 = 4;
        config.field04 = 0x258;
        config.field08 = 0;
        config.field0c = 0xfa;
        config.field0e = 0x32;
        config.field10 = 0x96;
        config.field12 = 0;
        config.field14 = 0;
        config.field18 = 0x14;
        config.field1c = 0x64;
        config.field20 = 0;
        config.field21 = 0;

        if (!(((0x100) & state->flags))) {
            if (ranking_open_request(&state->data, state->field04, &config) && !(((0x100) & state->flags)) &&
                fn_8006B6F8(state->data) >= 0) {
                state->flags |= 0x100;
            }
        } else {
            fn_8006B6F8(state->data);
        }
    }
}
