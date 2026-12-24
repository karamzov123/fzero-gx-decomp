/* main_rel spline_d.c (original name unknown): game_progress_init..game_progress_is_ending_movie_unlocked_raw.
   Owns .text 0xF7A20..0xFA6C0, .rodata 0x6E38..0x7480, .data 0x3E910..0x3EED0 and
   .bss 0x7F0A0..0x84428. */
#include "types.h"
#include "game/mode.h"
#include "game/game_progress.h"
#include "game/name_tables.h"
#include "dolphin/os/OSTime.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "rel/main_rel/car_api.h"
#include "game/language.h"
#include "game/car_id.h"

extern void game_progress_set_chapter_owned(u8, u8);
extern s32 game_progress_is_chapter_owned(u8, u8);
extern void game_progress_unscramble(u8 *, u8 *);
extern void game_progress_scramble(GameProgress *, u8 *);
extern void game_progress_set_car_owned(s16);
extern s32 game_progress_is_car_owned(s16);
extern void game_progress_add_car_to_shop(s16 value);
extern int parts_get_flags(s16 value);
extern void game_progress_add_part_to_shop(s16 value);
extern void game_progress_set_part_owned(s16 value);
extern void game_progress_clear_owned_courses(void);
extern void game_progress_clear_new_courses(void);
extern void game_progress_clear_shop_courses(void);
extern void game_progress_clear_course_new(u32 value);
extern void game_progress_clear_music(void);
extern void game_progress_init_owned_music(void);
extern void game_progress_init_shop_music(void);
extern void game_progress_init_new_music(void);
extern void game_progress_remove_music_from_shop(s32 value);
extern void game_progress_clear_music_owned(s32 value);
extern void game_progress_clear_music_new(s32 value);
extern void game_progress_clear_owned_chapters(u8 index);
extern void game_progress_clear_shop_chapters(void);
extern void game_progress_clear_new_chapters(void);
extern void game_progress_clear_cleared_chapters(s32 value);
extern u32 game_progress_is_ending_movie_unlocked_raw(s32 index);
extern void game_get_race_state(RaceState *);

typedef struct {
    u64 cleared_head;
    u8 pad_8[0x18];
} GameProgressInitCleared;

GameProgressInitCleared game_progress_init_cleared;
GameProgress game_progress;
ProgressExtra *game_progress_extra;

extern s16 game_progress_count_owned_cars(void);
extern s32 game_progress_is_car_owned_or_in_shop(s16 value);
extern s32 game_progress_is_part_owned(s32 value);
extern int game_progress_is_part_in_shop(s16 value);
extern s32 game_progress_is_item_owned(s16 item);
extern s32 game_progress_is_item_in_shop(s16 item);

#if VERSION != VERSION_JPN
/* REVIEW NOTE: this function is reconstructed. Nothing calls it and the linker strips it (strip_allow.txt).
 * Evidence: its eleven format strings (.data 0x3E910..0x3E9B0 in USA and PAL; Japan does not have them). Their labels are
 * the four kinds of shop item that game_progress_is_item_owned (bought) and game_progress_is_item_in_shop (on sale) tell apart, the cars and the custom parts.
 * Inferred: the body and the name. Each value comes from the state that those functions read, "Num" under the cars is the
 * count of game_progress_count_owned_cars, the loop lengths are those of this file, and the 26 staff ghosts are items 16 to 41 of
 * shop_items. It takes the state by pointer, as game_progress_scramble does: a direct use here would put game_progress ahead
 * of game_progress_init_cleared in .bss. */
static void game_progress_print_shop_state(GameProgress *save) {
    char bits[76];
    s16 i;

    for (i = 0; i < 41; i++) {
        bits[i] = game_progress_is_car_owned(i) ? '1' : '0';
    }
    bits[i] = 0;
    OSReport("[Car   ]%s\n", bits);
    OSReport("Num %d\n", game_progress_count_owned_cars());
    for (i = 0; i < 41; i++) {
        bits[i] = game_progress_is_car_owned_or_in_shop(i) ? '1' : '0';
    }
    bits[i] = 0;
    OSReport("[C_Shop]%s\n", bits);
    for (i = 0; i < 75; i++) {
        bits[i] = game_progress_is_part_owned(i) ? '1' : '0';
    }
    bits[i] = 0;
    OSReport("[Parts ]%s\n", bits);
    for (i = 0; i < 75; i++) {
        bits[i] = game_progress_is_part_in_shop(i) ? '1' : '0';
    }
    bits[i] = 0;
    OSReport("[P_Shop]%s\n", bits);
    OSReport("[Course    ]%d\n", save->courses_owned);
    OSReport("[CourseShop]%d\n", save->courses_in_shop);
    OSReport("[Music     ]%d\n", save->music_owned);
    OSReport("[Music Shop]%d\n", save->music_in_shop);
    for (i = 0; i < 26; i++) {
        OSReport("[GhostShop%2d]%d\n", i, game_progress_is_item_in_shop(i + 16));
        OSReport("[Ghost    %2d]%d\n", i, game_progress_is_item_owned(i + 16));
    }
}
#endif

typedef struct { s16 id, kind, cost, content_id, ghost_course_id; } ShopItem;
typedef struct { ShopItem elements[44]; } ShopItemTable;
struct Table {
    const char *values[4][6];
};
typedef struct {
    const char *entries[44][6];
} LocalizedNames;

const ShopItemTable shop_items = {{
    {0, 0, 99, -1, -1},
    {1, 0, 99, -1, -1},
    {2, 0, 20, -1, -1},
    {3, 0, 25, -1, -1},
    {4, 0, 30, -1, -1},
    {5, 0, 35, -1, -1},
    {6, 0, 40, -1, -1},
    {7, 0, 50, -1, -1},
    {8, 0, 60, -1, -1},
    {9, 0, 70, -1, -1},
    {10, 1, 40, 36, -1},
    {11, 1, 40, 31, -1},
    {12, 1, 40, 32, -1},
    {13, 1, 40, 33, -1},
    {14, 1, 40, 34, -1},
    {15, 1, 40, 35, -1},
    {16, 2, 25, 6, 1},
    {17, 2, 25, 31, 16},
    {18, 2, 25, 29, 26},
    {19, 2, 25, 30, 8},
    {20, 2, 25, 23, 5},
    {21, 2, 25, 4, 14},
    {22, 2, 25, 8, 7},
    {23, 2, 25, 14, 11},
    {24, 2, 25, 26, 13},
    {25, 2, 25, 24, 3},
    {26, 2, 25, 28, 15},
    {27, 2, 25, 40, 10},
    {28, 2, 25, 32, 29},
    {29, 2, 25, 2, 9},
    {30, 2, 25, 5, 27},
    {31, 2, 25, 1, 24},
    {32, 2, 25, 33, 25},
    {33, 2, 25, 34, 17},
    {34, 2, 25, 13, 21},
    {35, 2, 25, 12, 28},
    {36, 2, 25, 11, 36},
    {37, 2, 25, 11, 31},
    {38, 2, 25, 10, 32},
    {39, 2, 25, 0, 33},
    {40, 2, 25, 9, 34},
    {41, 2, 25, 7, 35},
    {42, 3, 99, 1, -1},
    {43, 3, 99, 4, -1},
}};
/* The German, French, Spanish and Italian columns are filled only in the PAL release. */
#if VERSION == VERSION_PAL
#define EURO(de, fr, es, it) de, fr, es, it
#else
#define EURO(de, fr, es, it) "", "", "", ""
#endif
/* Japan has the original English title of chapter 9. */
#if VERSION == VERSION_JPN
#define CHAPTER_9_TITLE "Chapter 9 The Last Match: Enter the Supreme Creators"
#else
#define CHAPTER_9_TITLE "Chapter 9 Finale: Enter the Creators"
#endif
const struct Table shop_item_kind_names = {{
    {"Story", EURO("Story", "Aventure", "Historia", "Storia"), "\203X\203g\201[\203\212\201["},
    {"Course", EURO("Strecke", "Course", "Circuito", "Pista"), "\203R\201[\203X"},
    {"Ghost", EURO("Geist", "Fant\364me", "Fantasma", "Fantasma"), "\203S\201[\203X\203g"},
    {"Sound", EURO("Sound", "Son", "Sonido", "Musica"), "\203T\203E\203\223\203h"},
}};
const LocalizedNames shop_item_names = {{
    {"Prologue Black Shadow's Disgrace", EURO("Prolog Black Shadows Schande", "Prologue La disgr\342ce de Black Shadow", "Pr\363logo Black Shadow cae en desgracia", "Prologo La vergogna di Black Shadow"), "\203U\203X\203g\201[\203\212\201[\203I\203u\203L\203\203\203v\203e\203\223\203t\203@\203\213\203R\203\223 \203v\203\215\203\215\201[\203O"},
    {"Chapter 1 Captain Falcon Trains", EURO("Kapitel 1 Captain Falcons Training", "Chapitre 1 L'entra\356nement de Captain Falcon", "Cap\355tulo 1 El Captain Falcon se entrena", "Capitolo 1 Captain Falcon si allena"), "\221\3461\230b \203L\203\203\203v\203e\203\223\203t\203@\203\213\203R\203\223\202\314\223\301\214P"},
    {"Chapter 2 Goroh: The Vengeful Samurai", EURO("Kapitel 2 Goroh: Der rachs\374chtige Samurai", "Chapitre 2 Goroh: le samoura\357 vindicatif", "Cap\355tulo 2 Goroh: el samurai rencoroso", "Capitolo 2 Goroh: il samurai vendicativo"), "\221\3462\230b \225\234\217Q\202\314\203T\203\200\203\211\203C\203S\203\215\201["},
    {"Chapter 3 High Stakes in Mute City", EURO("Kapitel 3 Hohe Ziele in Mute City", "Chapitre 3 Rien ne va plus \340 Mute City", "Cap\355tulo 3 Doble o nada en Mute City", "Capitolo 3 Posta alta a Mute City"), "\221\3463\230b \203~\203\205\201[\203g\203V\203e\203B\202\305\221\345\217\237\225\211!"},
    {"Chapter 4 Challenge of the Bloody Chain", EURO("Kapitel 4 Herausforderung der Bloody Chain", "Chapitre 4 Le d\351fi de Bloody Chain", "Cap\355tulo 4 El desaf\355o de Bloody Chain", "Capitolo 4 La sfida dei Bloody Chain"), "\221\3464\230b \211F\222\210\226\\\221\226\221\260\202\314\222\247\220\355"},
    {"Chapter 5 Save Jody!", EURO("Kapitel 5 Rette Jody!", "Chapitre 5 Sauvez Jody!", "Cap\355tulo 5 Falcon salva a Jody", "Capitolo 5 Salva Jody!"), "\221\3465\230b \203W\203\207\203f\203B\202\360\213~\202\246!"},
    {"Chapter 6 Black Shadow's Trap", EURO("Kapitel 6 Black Shadows Falle", "Chapitre 6 Le pi\350ge de Black Shadow", "Cap\355tulo 6 La trampa de Black Shadow", "Capitolo 6 La trappola di Black Shadow"), "\221\3466\230b \203u\203\211\203b\203N\203V\203\203\203h\201[\202\314\343\251"},
    {"Chapter 7 The F-ZERO Grand Prix", EURO("Kapitel 7 Der F-ZERO Grand Prix", "Chapitre 7 Le Grand Prix F-ZERO", "Cap\355tulo 7 El Grand Prix F-ZERO", "Capitolo 7 Il Gran Premio F-ZERO"), "\221\3467\230b F-ZERO\203O\203\211\203\223\203v\203\212"},
    {"Chapter 8 Secrets of the Champion Belt", EURO("Kapitel 8 Die Geheimnisse des Siegerg\374rtels", "Chapitre 8 Le secret des ceintures", "Cap\355tulo 8 El secreto de los cinturones", "Capitolo 8 I segreti della cintura del campione"), "\221\3468\230b \203`\203\203\203\223\203s\203I\203\223\203x\203\213\203g\202\314\224\351\226\247"},
    {CHAPTER_9_TITLE, EURO("Kapitel 9 Finale: Die Sch\366pfer warten auf dich", "Chapitre 9 Finale: l'arriv\351e des cr\351ateurs", "Cap\355tulo 9 Final: los Creadores", "Capitolo 9 Finale: arrivano i creatori"), "\221\3469\230b \221n\221\242\216\345\202\306\202\314\215\305\217I\214\210\220\355"},
    {"AX Course %s", EURO("AX Strecke %s", "AX Course %s", "AX Circuito %s", "AX Pista %s"), "AX\203R\201[\203X %s"},
    {"AX Course %s", EURO("AX Strecke %s", "AX Course %s", "AX Circuito %s", "AX Pista %s"), "AX\203R\201[\203X %s"},
    {"AX Course %s", EURO("AX Strecke %s", "AX Course %s", "AX Circuito %s", "AX Pista %s"), "AX\203R\201[\203X %s"},
    {"AX Course %s", EURO("AX Strecke %s", "AX Course %s", "AX Circuito %s", "AX Pista %s"), "AX\203R\201[\203X %s"},
    {"AX Course %s", EURO("AX Strecke %s", "AX Course %s", "AX Circuito %s", "AX Pista %s"), "AX\203R\201[\203X %s"},
    {"AX Course %s", EURO("AX Strecke %s", "AX Course %s", "AX Circuito %s", "AX Pista %s"), "AX\203R\201[\203X %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Staff Ghost %s", EURO("Top-Geist %s", "Fant\364me des Cr\351ateurs %s", "Nave fantasma del equipo %s", "Staff Fantasma %s"), "\203X\203^\203b\203t\203S\201[\203X\203g %s"},
    {"Sounds of %s", EURO("%s Sound", "Musique de %s", "Sonidos de %s", "Suoni di %s"), "%s\202\314\203T\203E\203\223\203h"},
    {"Sounds of %s", EURO("%s Sound", "Musique de %s", "Sonidos de %s", "Suoni di %s"), "%s\202\314\203T\203E\203\223\203h"},
}};

extern void game_progress_set_default_cars_owned(void *);
extern void game_progress_add_default_cars_to_shop(void);
extern void game_progress_set_default_parts_owned(void);
extern void game_progress_add_default_parts_to_shop(void);
extern void game_progress_init_shop_courses(void);
extern void game_progress_init_owned_courses(void);
extern void game_progress_init_music(void);
extern void game_progress_init_owned_chapters(void);
extern void game_progress_init_cleared_chapters(void);
extern void game_progress_init_shop_chapters(void);
extern void game_progress_init_new_chapters(void);
extern void game_progress_init_course_records(u32, u32, CourseRecords *);
extern void game_progress_clear_asked_questions(void);
extern void game_progress_init_subtitles(void);
extern void *av_copy_memset_lc(u8 *, u32, u32);

void game_progress_init(void) {
    s32 i;

    game_progress_init_cleared.cleared_head = 0;
    av_copy_memset_lc((u8 *)&game_progress, 0, 0x5360);
    game_progress_extra = &game_progress.extra;
    game_progress_set_default_cars_owned(&game_progress);
    game_progress_add_default_cars_to_shop();
    game_progress_set_default_parts_owned();
    game_progress_add_default_parts_to_shop();
    game_progress_init_shop_courses();
    game_progress_init_owned_courses();
    game_progress_init_music();
    game_progress_init_owned_chapters();
    game_progress_init_cleared_chapters();
    game_progress_init_shop_chapters();
    game_progress_init_new_chapters();
    game_progress_set_chapter_owned(0, 0);
    game_progress.cleared_word = 0;
    game_progress.tickets = 0;
    for (i = 0; i < 0x30; i++) {
        game_progress_init_course_records(i / 6, i % 6, &game_progress.courses[0][i]);
    }
    game_progress_extra->unread_byte = 0x7C;
    game_progress_extra->view_preset = 1;
    game_progress_clear_asked_questions();
#if VERSION != VERSION_JPN
    game_progress_init_subtitles();
#endif
}
void game_progress_set_default_cars_owned(void *save) {
    s16 i;

    for (i = 0; i < 0x29; i++) {
        if (car_get_kind_flags(i) & (1u << 31)) {
            game_progress_set_car_owned(i);
        }
    }
}
s16 game_progress_count_owned_cars(void) {
    s16 i;
    s16 count;

    count = 0;
    for (i = 0; i < 0x29; i++) {
        if (game_progress_is_car_owned(i) != 0) {
            count++;
        }
    }
    return count;
}
s32 game_progress_is_car_owned(s16 car) {
    u64 car_bit;
    u64 flags;
    s32 owned;
    car_bit = 1ULL << car;
    flags = game_progress.cars_owned;
    if ((flags & car_bit) != 0) {
        owned = 1;
    } else {
        owned = 0;
    }
    return owned;
}

s32 game_progress_is_car_new(s16 car) {
    u64 mask = (u64)1 << car;
    u64 bits = game_progress.cars_new;
    s32 ret;

    if (bits & mask) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void game_progress_set_car_owned(s16 value) {
    u64 mask = (u64)1 << value;

    game_progress.cars_owned |= mask;
    game_progress.cars_new &= ~mask;
}
void game_progress_add_non_ax_cars_to_shop(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (!(car_get_kind_flags(i) & 0x10000000)) {
            game_progress_add_car_to_shop(i);
        }
    }
}
void game_progress_add_ax_cars_to_shop(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (car_get_kind_flags(i) & 0x10000000) {
            game_progress_add_car_to_shop(i);
        }
    }
}
enum {
    SIGN_BIT = (u32)1 << 31
};

void game_progress_add_non_ax_parts_to_shop(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (!(parts_get_flags(i) & SIGN_BIT) &&
            !(parts_get_flags(i) & 0x10000000)) {
            game_progress_add_part_to_shop(i);
        }
    }
}
void game_progress_add_ax_parts_to_shop(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (parts_get_flags(i) & ((u32)1 << 31)) {
            if (!(parts_get_flags(i) & 0x10000000)) {
                game_progress_add_part_to_shop(i);
            }
        }
    }
}
void game_progress_add_default_cars_to_shop(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (car_get_kind_flags(i) & 0x20000000) {
            game_progress_add_car_to_shop(i);
        }
    }
}
s32 game_progress_is_car_owned_or_in_shop(s16 value) {
    u64 bit;
    u64 cars;

    bit = (u64)1 << value;
    cars = game_progress.cars_owned | game_progress.cars_in_shop;
    return (cars & bit) != 0;
}

static inline s32 game_progress_has_bit(u64 mask, u64 bit) {
    s32 result = 0;

    if (mask & bit) {
        result = 1;
    }
    return result;
}

void game_progress_add_car_to_shop(s16 value) {
    GameProgress *p;
    u64 mask;
    u64 bit;

    bit = (u64)1 << value;
    p = &game_progress;
    mask = p->cars_owned | p->cars_in_shop;
    if (game_progress_has_bit(mask, bit) == 0) {
        if ((car_get_kind_flags(value) & 0x20000000) == 0) {
            game_progress.cars_new |= bit;
        }
    }
    p->cars_in_shop |= bit;
}
void game_progress_clear_new_cars(void) {
    game_progress.cars_new = 0;
}
void game_progress_set_default_parts_owned(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (parts_get_flags(i) & 0x40000000) {
            game_progress_set_part_owned(i);
        }
    }
}
s32 game_progress_is_part_owned(s32 value) {
    s16 index;
    u64 mask;
    s32 result;

    index = value;
    if (index > 63) {
        index = value - 64;
        mask = (u64)1 << index;
        if (game_progress.parts_owned_64 & mask) {
            return 1;
        }
        result = 0;
    } else {
        mask = (u64)1 << index;
        if (game_progress.parts_owned_0 & mask) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}
s32 game_progress_is_part_new(s32 value) {
    u64 mask;
    if ((s16)value > 63) {
        mask = ((u64)1 << (s16)(value - 64));
        return (game_progress.parts_new_64 & mask) ? 1 : 0;
    }
    mask = ((u64)1 << (s16)value);
    return (game_progress.parts_new_0 & mask) ? 1 : 0;
}
void game_progress_set_part_owned(s16 value) {
    u64 mask;
    if (value > 63) {
        mask = 1ULL << (s16)(value - 64);
        game_progress.parts_owned_64 |= mask;
        game_progress.parts_new_64 &= ~mask;
    } else {
        mask = 1ULL << value;
        game_progress.parts_owned_0 |= mask;
        game_progress.parts_new_0 &= ~mask;
    }
}
void game_progress_add_default_parts_to_shop(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (parts_get_flags(i) & 0x20000000) {
            game_progress_add_part_to_shop(i);
        }
    }
}
int game_progress_is_part_in_shop(s16 value) {
    u64 mask;

    if (value > 0x3f) {
        mask = 1ULL << (s16)(value - 0x40);
        return (game_progress.parts_in_shop_64 & mask) != 0 ? 1 : 0;
    }

    mask = 1ULL << value;
    return (game_progress.parts_in_shop_0 & mask) != 0 ? 1 : 0;
}
extern int parts_get_flags(s16);

static inline int game_progress_has_any_bit(u64 bits) {
    if (bits != 0) {
        return 1;
    }
    return 0;
}

void game_progress_add_part_to_shop(s16 part) {
    int is_new = 0;
    int in_shop;
    u64 mask;

    if (part > 63) {
        mask = 1ULL << (s16)(part - 64);
        in_shop = game_progress_has_any_bit(game_progress.parts_in_shop_64 & mask);
    } else {
        mask = 1ULL << part;
        in_shop = game_progress_has_any_bit(game_progress.parts_in_shop_0 & mask);
    }
    if (in_shop == 0) {
        if ((parts_get_flags(part) & 0x20000000) == 0) {
            is_new = 1;
        }
    }
    if (part > 63) {
        mask = 1ULL << (s16)(part - 64);
        game_progress.parts_in_shop_64 |= mask;
        if (is_new == 1) {
            game_progress.parts_new_64 |= mask;
        }
    } else {
        mask = 1ULL << part;
        game_progress.parts_in_shop_0 |= mask;
        if (is_new == 1) {
            game_progress.parts_new_0 |= mask;
        }
    }
}
void game_progress_clear_new_parts(void) {
    game_progress.parts_new_64 = 0;
    game_progress.parts_new_0 = 0;
}
extern u32 game_rand_seed;

static inline s32 game_progress_next_rand(void) {
    game_rand_seed = game_rand_seed * 0x676a4b6b + 0x33cb;
    return (game_rand_seed >> 16) & 0x7fff;
}

/* as a helper the shuffle body is large enough that MWCC unrolls its 100 passes by 2, as retail does */
static inline s32 game_progress_rand_key_bit(void) {
    return game_progress_next_rand() % 32;
}

/* Encodes the block into dst: a key made from the time base is stored at +0x60 with its 32 bits in a shuffled
 * order, and every other byte is XORed with the generator seeded from it. game_progress_unscramble reverses it. */
void game_progress_scramble(GameProgress *save, u8 *dst) {
    u8 order[32];
    u8 *src;
    u8 *key_pos;
    u8 *out;
    u32 tick;
    u32 key;
    u32 i;
    s32 swap_value;
    u8 a;
    u8 b;

    tick = OSGetTick();
    key = (tick >> 14) + (tick << 18);
    game_rand_seed = key ^ 0xcae87fb5;
    for (i = 0; i < 32; i++) {
        order[i] = i;
    }
    for (i = 0; i < 100; i++) {
        a = game_progress_rand_key_bit();
        b = game_progress_rand_key_bit();
        swap_value = order[a];
        order[a] = order[b];
        order[b] = swap_value;
    }
    /* tick is reused for the shuffled key: a fresh local takes a saved register that retail gives key */
    tick = 0;
    for (i = 0; i < 32; i++) {
        tick += ((key & (1 << order[i])) >> order[i]) << i;
    }
    src = (u8 *)save;
    key_pos = src + 0x60;
    *(u32 *)key_pos = tick;
    game_rand_seed = tick ^ 0xcae87fb5;
    out = dst;
    for (i = 0; i < 0x5360; i++) {
        if (src < key_pos || key_pos + 4 <= src) {
            *out = *src ^ (game_progress_next_rand() % 255 + 1);
        } else {
            *out = *src;
        }
        src++;
        out++;
    }
}

void game_progress_unscramble(u8 *src, u8 *dst) {
    u8 *key_pos = src + 0x60;
    u32 seed = *(u32 *)key_pos ^ 0xcae87fb5;
    s32 value;
    u32 i;

    game_rand_seed = seed;
    for (i = 0; i < 0x5360; i++) {
        if (src < key_pos || key_pos + 4 <= src) {
            seed = game_rand_seed * 0x676a4b6b + 0x33cb;
            game_rand_seed = seed;
            value = (seed >> 16) & 0x7fff;
            *dst = *src ^ (value % 255 + 1);
        } else {
            *dst = *src;
        }
        src++;
        dst++;
    }
}
void game_progress_init_owned_courses(void) {
    game_progress_clear_owned_courses();
    game_progress_clear_new_courses();
}
// Returns the selected bit from the rolling flag mask.
u32 game_progress_is_course_owned(u8 value) {
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    return PPC_RLWNM(game_progress.courses_owned, (value + 1) & 0x1f, 31, 31);
}
void game_progress_clear_owned_courses(void) {
    game_progress.courses_owned = 0;
}
void game_progress_init_shop_courses(void) {
    game_progress_clear_shop_courses();
}
// Tests the spline flag selected by the low byte of the input.
int game_progress_is_course_in_shop(u8 value) {
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    return PPC_RLWNM(game_progress.courses_in_shop, ((value & 0xff) + 1) & 0x1f, 31, 31);
}
void game_progress_add_course_to_shop(u32 value) {
    game_progress.courses_in_shop |= 0x80000000u >> (value & 0xff);
}
void game_progress_clear_shop_courses(void) {
    game_progress.courses_in_shop = 0;
}
void game_progress_clear_new_courses(void) {
    u32 i;

    for (i = 0; (i & 0xff) < 6; i++) {
        game_progress_clear_course_new(i);
    }
}
void game_progress_set_course_new(u32 value) {
    game_progress.courses_owned |= 0x80000000u >> ((value & 0xff) + 0x10);
}
void game_progress_clear_course_new(u32 course) {
    u32 courses;
    courses = game_progress.courses_owned;
    game_progress.courses_owned = (courses & ~((u32)0x80000000 >> ((course & 0xFF) + 16)));
}
void game_progress_init_music(void) {
    game_progress_clear_music();
    game_progress_init_owned_music();
    game_progress_init_shop_music();
    game_progress_init_new_music();
}
void game_progress_reset_shop_music_to_mute_city(void) {
    game_progress.music_in_shop = 1;
}
void game_progress_clear_music(void) {
    game_progress.music_in_shop = 0;
    game_progress.music_owned = 0;
}
void game_progress_init_shop_music(void) {
    game_progress_remove_music_from_shop(0x80000000u);
    game_progress_remove_music_from_shop(0x40000000u);
}
void game_progress_init_owned_music(void) {
    game_progress_clear_music_owned(0x80000000u);
    game_progress_clear_music_owned(0x40000000u);
}
void game_progress_init_new_music(void) {
    game_progress_clear_music_new(0);
    game_progress_clear_music_new(1);
}
void game_progress_add_music_to_shop(s32 value) {
    value *= 2;
    game_progress.music_in_shop |= (((u32)1 << 31) >> (31 - value));
}
void game_progress_remove_music_from_shop(s32 value) {
    value *= 2;
    game_progress.music_in_shop &= ~(((u32)1 << 31) >> (31 - value));
}
u8 game_progress_is_music_in_shop(s32 music) {
    u32 shift = 32 - (music * 2);
    u32 value = game_progress.music_in_shop;
    shift &= 31;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    return PPC_RLWNM(value, shift, 31, 31);
}
void game_progress_set_music_new(s32 value) {
    value *= 2;
    game_progress.music_in_shop |= (((u32)1 << 31) >> (31 - (value + 1)));
}
void game_progress_clear_music_new(s32 value) {
    value *= 2;
    game_progress.music_in_shop &= ~(((u32)1 << 31) >> (31 - (value + 1)));
}
void game_progress_clear_music_owned(s32 value) {
    game_progress.music_owned &= ~(((u32)1 << 31) >> (31 - value));
}
u8 game_progress_is_music_owned(s32 shift) {
    u32 val = game_progress.music_owned;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    return PPC_RLWNM(val, (32 - shift) & 0x1F, 31, 31);
}
u32 game_progress_get_tickets(void) {
    u32 value = 99999;

    if (game_progress.tickets > value) {
        game_progress.tickets = value;
    }
    return game_progress.tickets;
}
void game_progress_set_tickets(u32 value) {
    if (value > 0x1869F) {
        value = 0x1869F;
    }
    game_progress.tickets = value;
}
void game_progress_get_item(s16 index, ShopItem *dst) {
    ShopItemTable table;

    table = shop_items;
    mem_util_copy(dst, &table.elements[index], 10);
}
char *game_progress_get_item_kind_name(s16 kind, s16 language, char *buffer) {
    struct Table table;

    table = shop_item_kind_names;
    return strcpy(buffer, table.values[kind][language]);
}



char *game_progress_get_item_name(s16 index, s16 language, char *buffer) {
    LocalizedNames table_a = shop_item_names;
    ShopItemTable table_b = shop_items;
    s16 result[5];
    int idx = index;

    mem_util_copy(result, &table_b.elements[idx], 10);

    switch (result[1]) {
    case 3:
        switch (language) {
        case LANGUAGE_JAPANESE:
            sprintf(buffer, table_a.entries[idx][language],
                    background_venue_names_jp[result[3]]);
            break;
        default:
            sprintf(buffer, table_a.entries[idx][language],
                    background_venue_names[result[3]]);
            break;
        }
        break;
    case 1:
        sprintf(buffer, table_a.entries[idx][language],
                background_course_names_by_language[result[3]][language]);
        break;
    case 2:
        sprintf(buffer, table_a.entries[idx][language],
                background_course_names_by_language[result[4]][language]);
        break;
    default:
        strcpy(buffer, table_a.entries[idx][language]);
        break;
    }
    return buffer;
}
extern s32 ghost_is_staff_ghost_owned(s32);

static inline s16 game_progress_find_item_by_kind(s16 kind, s16 nth) {
    ShopItem elem;
    s16 i;
    s16 count;

    i = 0;
    count = 0;
    for (; i < 44; i++) {
        game_progress_get_item(i, &elem);
        if (elem.kind == kind) {
            if (count == nth) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

static inline s16 game_progress_get_item_index_in_kind(s16 index) {
    ShopItem elem;
    s16 i;

    game_progress_get_item(index, &elem);
    for (i = 0; ; i++) {
        if (game_progress_find_item_by_kind(elem.kind, i) == index) {
            return i;
        }
    }
}

s32 game_progress_is_item_owned(s16 item) {
    s32 ret = 0;
    ShopItem elem;
    s16 group_idx;

    game_progress_get_item(item, &elem);
    group_idx = game_progress_get_item_index_in_kind(item);

    switch (elem.kind) {
    case 0:
        ret = game_progress_is_chapter_owned(0, group_idx);
        break;
    case 1:
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        ret = PPC_RLWNM(game_progress.courses_owned, ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
ret = ghost_is_staff_ghost_owned(elem.ghost_course_id) ? 1 : 0;
        break;
    case 3:
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        ret = (u8)PPC_RLWNM(game_progress.music_owned, (32 - group_idx) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern s32 game_progress_is_chapter_in_shop(u8 index);
#ifdef __MWERKS__
extern s32 ghost_is_staff_ghost_in_shop(s16 course);
#else
extern u32 ghost_is_staff_ghost_in_shop(s32 course);
#endif

s32 game_progress_is_item_in_shop(s16 item) {
    s32 ret = 0;
    ShopItem elem;
    s16 group_idx;

    game_progress_get_item(item, &elem);
    group_idx = game_progress_get_item_index_in_kind(item);

    switch (elem.kind) {
    case 0:
        ret = game_progress_is_chapter_in_shop(group_idx) ? 1 : 0;
        break;
    case 1:
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        ret = PPC_RLWNM(game_progress.courses_in_shop, ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = ghost_is_staff_ghost_in_shop(elem.ghost_course_id) ? 1 : 0;
        break;
    case 3:
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        ret = (u8)PPC_RLWNM(game_progress.music_in_shop, (32 - group_idx * 2) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern void ghost_set_staff_ghost_owned(s32 value);

void game_progress_set_item_owned(s16 item) {
    ShopItem elem;
    s16 group_idx;

    game_progress_get_item(item, &elem);
    group_idx = game_progress_get_item_index_in_kind(item);

    switch (elem.kind) {
    case 0:
        game_progress_set_chapter_owned(0, group_idx);
        break;
    case 1:
        game_progress.courses_owned |= 0x80000000 >> (u8)group_idx;
        break;
    case 2:
        ghost_set_staff_ghost_owned(elem.ghost_course_id);
        break;
    case 3:
        game_progress.music_owned |= 0x80000000 >> (31 - group_idx);
        break;
    }
}
extern s32 game_progress_is_chapter_new(u8 index);
extern u32 ghost_is_staff_ghost_new_cleared(s32 value);

s32 game_progress_is_item_new(s16 item) {
    s32 ret = 0;
    ShopItem elem;
    s16 group_idx;

    game_progress_get_item(item, &elem);
    group_idx = game_progress_get_item_index_in_kind(item);

    switch (elem.kind) {
    case 0:
        ret = game_progress_is_chapter_new(group_idx) ? 1 : 0;
        break;
    case 1:
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        ret = (u8)PPC_RLWNM(game_progress.courses_owned, ((u8)group_idx + 0x11) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = !ghost_is_staff_ghost_new_cleared(elem.ghost_course_id);
        break;
    case 3:
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        ret = (u8)PPC_RLWNM(game_progress.music_in_shop, (32 - (group_idx * 2 + 1)) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern void game_progress_clear_chapter_new(u8 index);
extern void ghost_clear_staff_ghost_new(s32 value);

void game_progress_clear_item_new(s16 item) {
    ShopItem elem;
    s16 group_idx;

    game_progress_get_item(item, &elem);
    group_idx = game_progress_get_item_index_in_kind(item);

    switch (elem.kind) {
    case 0:
        game_progress_clear_chapter_new(group_idx);
        break;
    case 1:
        {
            u32 mask = 0x80000000 >> ((u8)group_idx + 16);
            game_progress.courses_owned &= ~mask;
        }
        break;
    case 2:
        ghost_clear_staff_ghost_new(elem.ghost_course_id);
        break;
    case 3:
        {
            u32 mask = 0x80000000 >> (31 - (group_idx * 2 + 1));
            game_progress.music_in_shop &= ~mask;
        }
        break;
    }
}

void game_progress_clear_new_items(void) {
    s16 i;

    game_progress_clear_new_chapters();
    for (i = 0; i < 2; i++) {
        game_progress.music_in_shop &= ~(0x80000000 >> (31 - (i * 2 + 1)));
    }
    for (i = 0; i < 6; i++) {
        game_progress.courses_owned &= ~(0x80000000 >> (i + 16));
    }
    /* retail stores the word a seventh time with no new bit cleared */
    game_progress.courses_owned &= ~0xFC00;

    for (i = 0; i < 44; i++) {
        ShopItem elem;
        s16 group_idx;

        game_progress_get_item(i, &elem);
        group_idx = game_progress_get_item_index_in_kind(i);
        switch (elem.kind) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            if (ghost_is_staff_ghost_in_shop(elem.ghost_course_id)) {
                ghost_clear_staff_ghost_new(elem.ghost_course_id);
            }
            break;
        case 3:
            break;
        }
    }
}
void game_progress_init_owned_chapters(void) {
    game_progress_clear_owned_chapters(0);
    game_progress_clear_owned_chapters(1);
    game_progress_clear_owned_chapters(2);
}
s32 game_progress_is_chapter_owned(u8 index, u8 shift) {
    return game_progress.story[index].chapters_owned & (0x8000 >> shift);
}
void game_progress_set_chapter_owned(u8 index, u8 shift) {
    game_progress.story[index].chapters_owned |= 0x8000 >> shift;
}
void game_progress_clear_owned_chapters(u8 index) {
    game_progress.story[index].chapters_owned = 0;
}
void game_progress_init_shop_chapters(void) {
    game_progress_clear_shop_chapters();
}
s32 game_progress_is_chapter_in_shop(u8 index) {
    return game_progress.story[0].chapters_in_shop & (0x8000 >> index);
}
void game_progress_add_chapter_to_shop(u8 index) {
    game_progress.story[0].chapters_in_shop |= 0x8000 >> index;
}
void game_progress_clear_shop_chapters(void) {
    game_progress.story[0].chapters_in_shop = 0;
}
void game_progress_init_new_chapters(void) {
    game_progress_clear_new_chapters();
}
// Return the bit selected by the low byte of the requested flag index.
s32 game_progress_is_chapter_new(u8 index) {
    return game_progress.story[0].chapters_new & (0x8000 >> index);
}
void game_progress_set_chapter_new(u8 index) {
    game_progress.story[0].chapters_new |= 0x8000 >> index;
}
// Clear the bit selected by the low byte of the shift amount.
void game_progress_clear_chapter_new(u8 index) {
    game_progress.story[0].chapters_new &= ~(0x8000 >> index);
}
void game_progress_clear_new_chapters(void) {
    game_progress.story[0].chapters_new = 0;
}
void game_progress_init_cleared_chapters(void) {
    game_progress_clear_cleared_chapters(0);
    game_progress_clear_cleared_chapters(1);
    game_progress_clear_cleared_chapters(2);
}
s32 game_progress_is_chapter_cleared(u8 index, u8 shift) {
    return game_progress.story[index].chapters_cleared & (0x8000 >> shift);
}
void game_progress_set_chapter_cleared(u8 index, u8 shift) {
    game_progress.story[index].chapters_cleared |= 0x8000 >> shift;
}
void game_progress_clear_cleared_chapters(s32 index) {
    game_progress.story[(u8)index].chapters_cleared = 0;
#if VERSION != VERSION_JPN
    mem_util_set(game_progress.story[(u8)index].times, 0, sizeof(game_progress.story[0].times));
#endif
}
void game_progress_set_gp_race_finished(u8 car, u8 class_id, u8 cup, u8 race_index) {
    s32 index;

#if VERSION != VERSION_JPN
    if (car >= 0x29) {
        return;
    }
    if (class_id >= 4) {
        return;
    }
    if (cup >= 5) {
        return;
    }
    if (race_index >= 5) {
        return;
    }

#endif
    index = class_id * 20 + car * 100 + cup * 4 + race_index;
    game_progress.gp_races_finished[index / 8] |= 1 << (index % 8);
}
void game_progress_unlock_master_class(void) {
    if ((game_progress_extra->master_class_flags & 1) == 0) {
        game_progress_extra->master_class_flags |= 2;
    }
    game_progress_extra->master_class_flags |= 1;
}
u32 game_progress_is_master_class_unlocked(void) {
    return game_progress_extra->master_class_flags & 1;
}
// Reads the second status byte and returns its bit-mask value.
u32 game_progress_is_master_class_new(void) {
    return game_progress_extra->master_class_flags & 2;
}
void game_progress_clear_master_class_new(void) {
    game_progress_extra->master_class_flags &= ~2;
}
void game_progress_unlock_diamond_cup(void) {
    if ((game_progress_extra->diamond_cup_flags & 1) == 0) {
        game_progress_extra->diamond_cup_flags |= 2;
    }
    game_progress_extra->diamond_cup_flags |= 1;
}
u32 game_progress_is_diamond_cup_unlocked(void) {
    return game_progress_extra->diamond_cup_flags & 1;
}
u32 game_progress_is_diamond_cup_new(void) {
    return game_progress_extra->diamond_cup_flags & 2;
}
void game_progress_clear_diamond_cup_new(void) {
    game_progress_extra->diamond_cup_flags &= ~2;
}
u32 game_progress_is_ax_cup_unlocked(s32 for_grand_prix) {
    if (for_grand_prix == 1) {
        u32 flags = game_progress.courses_owned;
        s16 i;

        for (i = 1; i < 6; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(flags, ((((u8)i) + 1) & 0x1f), 31, 31) == 0) {
                return 0;
            }
        }
        return 1;
    } else {
        u32 flags = game_progress.courses_owned;
        s16 i;

        for (i = 0; i < 6; i++) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(flags, ((((u8)i) + 1) & 0x1f), 31, 31) != 0) {
                return 1;
            }
        }
        return 0;
    }
}
void game_progress_set_cup_won(u8 class_id, u8 cup) {
    game_progress_extra->cups_won[class_id] |= 1 << cup;
}
u32 game_progress_is_cup_won(u8 class_id, u8 cup) {
    return game_progress_extra->cups_won[class_id] & (1 << cup);
}
u32 game_progress_is_ending_movie_unlocked(u32 car) {
#if VERSION == VERSION_JPN
    return game_progress_is_ending_movie_unlocked_raw((s16)car);
#else
    u32 raw_unlocked;
    raw_unlocked = game_progress_is_ending_movie_unlocked_raw((s16)car);
    return (((-raw_unlocked) | raw_unlocked) >> 31);
#endif
}

extern u32 ghost_get_staff_time(u32, u32);
#include "game/game_main.h"

/* Japan lists Super Arrow before Mrs. Arrow; the later releases swap them. */
#if VERSION == VERSION_JPN
static u8 game_default_record_car_ids[10] = {6, 4, 5, 2, 1, 25, 19, 20, 22, 21};
#else
static u8 game_default_record_car_ids[10] = {6, 4, 5, 2, 1, 25, 20, 19, 22, 21};
#endif
static char *game_default_record_driver_names_jpn[10] = {
    "\202b.\203t\203@\203\213\203R\203\223\201@",
    "\203T\203\200\203\211\203C\201@\203S\203\215\201[",
    "\203s\203R\201@\201@\201@\201@\201@\201@",
    "\203X\203`\203\205\203\217\201[\203g\201@\201@",
    "\203W\203\207\203f\203B\201@\201@\201@\201@",
    "\203W\203\207\203\223\201@\203^\203i\203J\201@",
#if VERSION == VERSION_JPN
    "\203X\201[\203p\201[\201@\203A\203\215\201[",
    "\203~\203Z\203X\201@\203A\203\215\201[\201@",
#else
    "\203~\203Z\203X\201@\203A\203\215\201[\201@",
    "\203X\201[\203p\201[\201@\203A\203\215\201[",
#endif
    "\203j\201[\203\213\203Z\203\223\201@\201@\201@",
    "\203S\203}\201[\201\225\203V\203I\201[\201@"
};
#if VERSION != VERSION_JPN
static char *game_default_record_driver_names_latin[10] = {
    "\202b.\202e\202`\202k\202b\202n\202m",
    "\202f\202n\202q\202n\202g\201@\201@\201@",
    "\202o\202h\202b\202n\201@\201@\201@\201@",
    "\202r\202s\202d\202v\202`\202q\202s\201@",
    "\202i\202n\202c\202x\201@\201@\201@\201@",
    "\202s\202`\202m\202`\202j\202`\201@\201@",
    "\202l.\202`\202q\202q\202n\202v\201@",
    "\202r.\202`\202q\202q\202n\202v\201@",
    "\202m\202d\202d\202k\202r\202d\202m\201@",
    "\202f\201\225\202r\201@\201@\201@\201@\201@"
};
#endif

void game_progress_init_course_records(u32 cup, u32 course_index, CourseRecords *table) {
    s32 i;
    s32 k;
    u32 packed;
    u32 min0;
    u32 sec0;
    u32 min1;
    u32 sec1;

    packed = ghost_get_staff_time(cup, course_index);
    min1 = min0 = (packed >> 20) & 0xFF;
    sec1 = sec0 = (packed >> 12) & 0xFF;
    min0 *= 4;
    sec0 *= 4;
    min1 *= 1.5;
    sec1 *= 1.5;
    for (k = 0; k < 5; k++) {
        if (sec0 >= 60) {
            sec0 -= 60;
            min0++;
        }
    }
    for (k = 0; k < 3; k++) {
        if (sec1 >= 60) {
            sec1 -= 60;
            min1++;
        }
    }

    table->max_speed = 0;
    table->max_speed_car = CAR_BFALCON;
    table->max_speed_balance = 50;
    table->max_speed_stock_car = CAR_BFALCON;
    table->max_speed_body = 0xFF;
    table->max_speed_cockpit = 0xFF;
    table->max_speed_booster = 0xFF;
    table->unread_cup_course_flag = 1;
    table->best_lap.time = 0x93B3E7;
    table->best_lap.speed = 0;
    table->best_lap.lap = 0;
    table->best_lap.car = CAR_BFALCON;
    table->best_lap.balance = 50;
    table->best_lap.stock_car = CAR_BFALCON;
    table->best_lap.body = 0xFF;
    table->best_lap.cockpit = 0xFF;
    table->best_lap.booster = 0xFF;

    for (i = 0; i < 10; i++) {
        table->ranking[i].time = (min0 << 20) | (sec0 << 12);
        table->ranking[i].lap = (min1 << 20) | (sec1 << 12);
        table->ranking[i].car = game_default_record_car_ids[i];
        table->ranking[i].speed = 0;
        table->ranking[i].balance = 50;
        table->ranking[i].stock_car = game_default_record_car_ids[i];
        table->ranking[i].body = 0xFF;
        table->ranking[i].cockpit = 0xFF;
        table->ranking[i].booster = 0xFF;
#if VERSION == VERSION_JPN
        strncpy(table->ranking[i].name, game_default_record_driver_names_jpn[i], 16);
#else
        if (main_language == LANGUAGE_JAPANESE) {
            strncpy(table->ranking[i].name, game_default_record_driver_names_jpn[i], 16);
        } else {
            strncpy(table->ranking[i].name, game_default_record_driver_names_latin[i], 16);
        }
#endif
        sec0++;
        if (sec0 >= 60) {
            min0++;
            sec0 -= 60;
        }
        sec1++;
        if (sec1 >= 60) {
            min1++;
            sec1 -= 60;
        }
    }
}
// Stores the value preset of this the mode.
void game_progress_set_view_preset(s32 value) {
    RaceState race;

    if (mode_current == MD_GAME) {
        game_get_race_state(&race);
        if ((race.flags & 0x800) == 0) {
            game_progress_extra->view_preset = value;
        }
    } else {
        game_progress_extra->view_preset = value;
    }
}
u8 game_progress_get_view_preset(void) {
    return game_progress_extra->view_preset;
}
void game_progress_clear_asked_questions(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        game_progress_extra->questions_asked[i] = 0;
    }
}

void game_progress_set_question_asked(s16 index, u8 bit) {
    if (index >= 41) {
        return;
    }
    game_progress_extra->questions_asked[index] |= 1 << bit;
}

u32 game_progress_is_question_asked(s16 index, u8 bit) {
    if (index >= 41) {
        return 0;
    }
    return game_progress_extra->questions_asked[index] & (1 << bit);
}
/* The subtitle flag functions exist only in USA and PAL. */
#if VERSION != VERSION_JPN
/* PAL starts with subtitles on; the other releases start with them off. */
void game_progress_init_subtitles(void) {
#if VERSION == VERSION_PAL
    game_progress_extra->subtitle_flags |= 1;
#else
    game_progress_extra->subtitle_flags &= ~1;
#endif
}
u8 game_progress_is_subtitles_on(void) {
    return game_progress_extra->subtitle_flags & 1;
}
void game_progress_toggle_subtitles(void) {
    if (game_progress_extra->subtitle_flags & 1) {
        game_progress_extra->subtitle_flags &= ~1;
    } else {
        game_progress_extra->subtitle_flags |= 1;
    }
}
#endif

void game_progress_unlock_ending_movie(s32 index) {
    if (index >= 41) {
        return;
    }
    game_progress_extra->ending_movies_unlocked[index] = 1;
}
u32 game_progress_is_ending_movie_unlocked_raw(s32 index) {
    if (index >= 41) {
        return 0;
    }
    return game_progress_extra->ending_movies_unlocked[index];
}
