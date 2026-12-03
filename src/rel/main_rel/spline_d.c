/* main_rel spline_d.c (original name unknown): fn_1_F7A20..fn_1_FA69C.
   Owns .text 0xF7A20..0xFA6C0, .rodata 0x6E38..0x7480, .data 0x3E910..0x3EED0 and
   .bss 0x7F0A0..0x84428. */
#include "types.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"

struct fn_1_F65A0_Arg0;
extern void fn_80008BEC(void *dst, s32 value, u32 size);
typedef struct SplineTimeEntry {
    u32 time0;
    u32 time1;
    char name[16];
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
} SplineTimeEntry;

typedef struct SplineTimeTable {
    SplineTimeEntry entries[10];
    SplineTimeEntry best;
    s16 unk160;
    u8 unk162;
    u8 unk163;
    u8 unk164;
    u8 unk165;
    u8 unk166;
    u8 unk167;
    u8 unk168;
} SplineTimeTable;

extern void fn_1_F9CD0(u8, u8);
extern s32 fn_1_F9CA0(u8, u8);
extern void fn_1_F8918(u8 *, u8 *);
extern void fn_1_F85A0(Obj_1_bss_7F0C0 *, u8 *);
extern u16 lbl_1_data_414[36];
extern int fn_1_8D5F0(s16 value);
extern void fn_1_F7CAC(s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_1_F7F48(s16 value);
extern int fn_1_14D6D8(s16 value);
extern void fn_1_F83F0(s16 value);
extern void fn_1_F8214(s16 value);
extern void fn_1_F8A04(void);
extern void fn_1_F8A90(void);
extern void fn_1_F8A7C(void);
extern void fn_1_F8AFC(u32 value);
extern void fn_1_F8B64(void);
extern void fn_1_F8BA8(void);
extern void fn_1_F8B7C(void);
extern void fn_1_F8BD4(void);
extern void fn_1_F8C28(s32 value);
extern void fn_1_F8CCC(s32 value);
extern void fn_1_F8CA0(s32 value);
extern char *strcpy(char *dst, const char *src);
extern void fn_1_F9D04(u8 index);
extern void fn_1_F9D90(void);
extern void fn_1_F9E38(void);
extern void fn_1_F9EE4(s32 value);
extern u32 fn_1_FA69C(s32 index);
extern void fn_1_3EF14(void *);

typedef struct {
    u64 unk_0;
    u8 pad_8[0x18];
} SplineHeader_7F0A0;

SplineHeader_7F0A0 lbl_1_bss_7F0A0;
Obj_1_bss_7F0C0 lbl_1_bss_7F0C0;
u32 lbl_1_bss_84420;

extern void OSReport(const char *msg, ...);

#if VERSION != VERSION_JPN
/* WARNING: compiler-diff device, not original code. Stub for a debug dump retail stripped from
   USA and PAL (Japan has no such strings): it creates the unread format strings of .data 0x3E910..0x3E9B0 in retail order
   (strip_allow.txt). */
static void spline_d_stripped_0(char *car, s32 num, char *carShop, char *parts, char *partsShop,
                                s32 course, s32 courseShop, s32 music, s32 musicShop, s32 ghost) {
    OSReport("[Car   ]%s\n", car);
    OSReport("Num %d\n", num);
    OSReport("[C_Shop]%s\n", carShop);
    OSReport("[Parts ]%s\n", parts);
    OSReport("[P_Shop]%s\n", partsShop);
    OSReport("[Course    ]%d\n", course);
    OSReport("[CourseShop]%d\n", courseShop);
    OSReport("[Music     ]%d\n", music);
    OSReport("[Music Shop]%d\n", musicShop);
    OSReport("[GhostShop%2d]%d\n", ghost, ghost);
    OSReport("[Ghost    %2d]%d\n", ghost, ghost);
}
#endif

typedef struct { s16 unk_0, unk_2, unk_4, unk_6, unk_8; } fn_1_F9028_Element;
typedef struct { fn_1_F9028_Element elements[44]; } fn_1_F9028_Table;
struct Table {
    const char *values[4][6];
};
typedef struct {
    const char *entries[44][6];
} StringTable;

const fn_1_F9028_Table lbl_1_rodata_6E38 = {{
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
const struct Table lbl_1_rodata_6FF0 = {{
    {"Story", EURO("Story", "Aventure", "Historia", "Storia"), "\203X\203g\201[\203\212\201["},
    {"Course", EURO("Strecke", "Course", "Circuito", "Pista"), "\203R\201[\203X"},
    {"Ghost", EURO("Geist", "Fant\364me", "Fantasma", "Fantasma"), "\203S\201[\203X\203g"},
    {"Sound", EURO("Sound", "Son", "Sonido", "Musica"), "\203T\203E\203\223\203h"},
}};
const StringTable lbl_1_rodata_7050 = {{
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

extern void fn_1_F7B2C(void *);
extern void fn_1_F7E88(void);
extern void fn_1_F8048(void);
extern void fn_1_F82E0(void);
extern void fn_1_F8A18(void);
extern void fn_1_F89C0(void);
extern void fn_1_F8B24(void);
extern void fn_1_F9C6C(void);
extern void fn_1_F9E4C(void);
extern void fn_1_F9D24(void);
extern void fn_1_F9DA4(void);
extern void fn_1_FA1D8(u32, u32, SplineTimeTable *);
extern void fn_1_FA4D4(void);
extern void fn_1_FA61C(void);
extern u32 fn_800793D4(u8 *, u32, u32);

void fn_1_F7A20(void) {
    s32 i;

    lbl_1_bss_7F0A0.unk_0 = 0;
    fn_800793D4((u8 *)&lbl_1_bss_7F0C0, 0, 0x5360);
    lbl_1_bss_84420 = (u32)((u8 *)&lbl_1_bss_7F0C0 + 0x4B5C);
    fn_1_F7B2C(&lbl_1_bss_7F0C0);
    fn_1_F7E88();
    fn_1_F8048();
    fn_1_F82E0();
    fn_1_F8A18();
    fn_1_F89C0();
    fn_1_F8B24();
    fn_1_F9C6C();
    fn_1_F9E4C();
    fn_1_F9D24();
    fn_1_F9DA4();
    fn_1_F9CD0(0, 0);
    *(u32 *)((u8 *)&lbl_1_bss_7F0C0 + 0xF4) = 0;
    *(u32 *)((u8 *)&lbl_1_bss_7F0C0 + 0x48F8) = 0;
    for (i = 0; i < 0x30; i++) {
        fn_1_FA1D8(i / 6, i % 6, (SplineTimeTable *)((u8 *)&lbl_1_bss_7F0C0 + i * 0x180 + 0xF8));
    }
    ((u8 *)lbl_1_bss_84420)[0] = 0x7C;
    ((u8 *)lbl_1_bss_84420)[8] = 1;
    fn_1_FA4D4();
#if VERSION != VERSION_JPN
    fn_1_FA61C();
#endif
}
void fn_1_F7B2C(void *arg0) {
    s16 i;

    for (i = 0; i < 0x29; i++) {
        if (fn_1_8D5F0(i) & (1u << 31)) {
            fn_1_F7CAC(i);
        }
    }
}
s16 fn_1_F7B80(void) {
    s16 i;
    s16 count;

    count = 0;
    for (i = 0; i < 0x29; i++) {
        if (fn_1_F7BE4(i) != 0) {
            count++;
        }
    }
    return count;
}
s32 fn_1_F7BE4(s16 arg0) {
    u64 t0;
    u64 flags;
    s32 v1;
    t0 = 1ULL << arg0;
    flags = lbl_1_bss_7F0C0.unk_0;
    if ((flags & t0) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    return v1;
}
extern u64 __shl2i(u32, u32, s32);

s16 fn_1_F7C48(s16 arg) {
    u64 mask = (u64)1 << arg;
    u64 bits = lbl_1_bss_7F0C0.unk_48;
    s16 ret;

    if (bits & mask) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void fn_1_F7CAC(s16 value) {
    u64 mask = (u64)1 << value;

    lbl_1_bss_7F0C0.unk_0 |= mask;
    lbl_1_bss_7F0C0.unk_48 &= ~mask;
}
void fn_1_F7D18(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (!(fn_1_8D5F0(i) & 0x10000000)) {
            fn_1_F7F48(i);
        }
    }
}
void fn_1_F7D6C(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (fn_1_8D5F0(i) & 0x10000000) {
            fn_1_F7F48(i);
        }
    }
}
enum {
    SIGN_BIT = (u32)1 << 31
};

void fn_1_F7DC0(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (!(fn_1_14D6D8(i) & SIGN_BIT) &&
            !(fn_1_14D6D8(i) & 0x10000000)) {
            fn_1_F83F0(i);
        }
    }
}
void fn_1_F7E24(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & ((u32)1 << 31)) {
            if (!(fn_1_14D6D8(i) & 0x10000000)) {
                fn_1_F83F0(i);
            }
        }
    }
}
void fn_1_F7E88(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (fn_1_8D5F0(i) & 0x20000000) {
            fn_1_F7F48(i);
        }
    }
}
s32 fn_1_F7EDC(s16 value) {
    u64 result;
    u64 mask;

    result = (u64)1 << value;
    mask = lbl_1_bss_7F0C0.unk_0 | lbl_1_bss_7F0C0.unk_18;
    return (mask & result) != 0;
}

void fn_1_F7F48(s16 value) {
    Obj_1_bss_7F0C0 *p;
    u64 mask;
    u64 bit;
    /* WARNING: compiler-diff device, not original code: one-field flag; a plain s32 changes 337 disassembly lines */
    struct { s32 value; } cond;

    bit = (u64)1 << value;
    p = (Obj_1_bss_7F0C0 *)&lbl_1_bss_7F0C0;
    mask = p->unk_0 | p->unk_18;
    cond.value = 0;
    if (mask & bit) {
        cond.value = 1;
    }
    if (((0) == cond.value)) {
        if ((fn_1_8D5F0(value) & 0x20000000) == 0) {
            lbl_1_bss_7F0C0.unk_48 |= bit;
        }
    }
    p->unk_18 |= bit;
}
// Clears the spline state counters.
void fn_1_F8030(void) {
    lbl_1_bss_7F0C0.unk_48 = 0;
}
void fn_1_F8048(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & 0x40000000) {
            fn_1_F8214(i);
        }
    }
}
s32 fn_1_F809C(s32 value) {
    s16 index;
    u64 mask;
    s32 result;

    index = value;
    if (index > 63) {
        index = value - 64;
        mask = (u64)1 << index;
        if (lbl_1_bss_7F0C0.unk_10 & mask) {
            return 1;
        }
        result = 0;
    } else {
        mask = (u64)1 << index;
        if (lbl_1_bss_7F0C0.unk_8 & mask) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}
s32 fn_1_F8158(s32 value) {
    u64 mask;
    if ((s16)value > 63) {
        mask = __shl2i(0, 1, (s16)(value - 64));
        return (lbl_1_bss_7F0C0.unk_58 & mask) ? 1 : 0;
    }
    mask = __shl2i(0, 1, (s16)value);
    return (lbl_1_bss_7F0C0.unk_50 & mask) ? 1 : 0;
}
void fn_1_F8214(s16 value) {
    u64 mask;
    if (value > 63) {
        mask = 1ULL << (s16)(value - 64);
        lbl_1_bss_7F0C0.unk_10 |= mask;
        lbl_1_bss_7F0C0.unk_58 &= ~mask;
    } else {
        mask = 1ULL << value;
        lbl_1_bss_7F0C0.unk_8 |= mask;
        lbl_1_bss_7F0C0.unk_50 &= ~mask;
    }
}
void fn_1_F82E0(void) {
    s16 i;

    for (i = 0; i < 75; i++) {
        if (fn_1_14D6D8(i) & 0x20000000) {
            fn_1_F83F0(i);
        }
    }
}
int fn_1_F8334(s16 value) {
    u64 mask;

    if (value > 0x3f) {
        mask = 1ULL << (s16)(value - 0x40);
        return (lbl_1_bss_7F0C0.unk_28 & mask) != 0 ? 1 : 0;
    }

    mask = 1ULL << value;
    return (lbl_1_bss_7F0C0.unk_20 & mask) != 0 ? 1 : 0;
}
extern int fn_1_14D6D8(s16);

static inline int test_bits(u64 bits) {
    if (bits != 0) {
        return 1;
    }
    return 0;
}

void fn_1_F83F0(s16 arg0) {
    int v5 = 0;
    int v0;
    u64 mask;

    if (arg0 > 63) {
        mask = 1ULL << (s16)(arg0 - 64);
        v0 = test_bits(lbl_1_bss_7F0C0.unk_28 & mask);
    } else {
        mask = 1ULL << arg0;
        v0 = test_bits(lbl_1_bss_7F0C0.unk_20 & mask);
    }
    if (v0 == 0) {
        if ((fn_1_14D6D8(arg0) & 0x20000000) == 0) {
            v5 = 1;
        }
    }
    if (arg0 > 63) {
        mask = 1ULL << (s16)(arg0 - 64);
        lbl_1_bss_7F0C0.unk_28 |= mask;
        if (v5 == 1) {
            lbl_1_bss_7F0C0.unk_58 |= mask;
        }
    } else {
        mask = 1ULL << arg0;
        lbl_1_bss_7F0C0.unk_20 |= mask;
        if (v5 == 1) {
            lbl_1_bss_7F0C0.unk_50 |= mask;
        }
    }
}
void fn_1_F8580(void) {
    lbl_1_bss_7F0C0.unk_58 = 0;
    lbl_1_bss_7F0C0.unk_50 = 0;
}
extern u32 OSGetTick(void);
extern u32 lbl_801A63C0;

static inline s32 next_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
    return (lbl_801A63C0 >> 16) & 0x7fff;
}

/* as a helper the shuffle body is large enough that MWCC unrolls its 100 passes by 2, as retail does */
static inline s32 rand_index(void) {
    return next_rand() % 32;
}

/* Encodes the block into dst: a key made from the time base is stored at +0x60 with its 32 bits in a shuffled
 * order, and every other byte is XORed with the generator seeded from it. fn_1_F8918 reverses it. */
void fn_1_F85A0(Obj_1_bss_7F0C0 *save, u8 *dst) {
    u8 order[32];
    u8 *src;
    u8 *hdr;
    u8 *out;
    u32 tick;
    u32 key;
    u32 i;
    u32 tmp;  /* u32, not u8: a u8 swaps tmp's and a's registers */
    u8 a;
    u8 b;

    tick = OSGetTick();
    key = (tick >> 14) + (tick << 18);
    lbl_801A63C0 = key ^ 0xcae87fb5;
    for (i = 0; i < 32; i++) {
        order[i] = i;
    }
    for (i = 0; i < 100; i++) {
        a = rand_index();
        b = rand_index();
        tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    /* tick is reused for the shuffled key: a fresh local takes a saved register that retail gives key */
    tick = 0;
    for (i = 0; i < 32; i++) {
        tick += ((key & (1 << order[i])) >> order[i]) << i;
    }
    src = (u8 *)save;
    hdr = src + 0x60;
    *(u32 *)hdr = tick;
    lbl_801A63C0 = tick ^ 0xcae87fb5;
    out = dst;
    for (i = 0; i < 0x5360; i++) {
        if (src < hdr || hdr + 4 <= src) {
            *out = *src ^ (next_rand() % 255 + 1);
        } else {
            *out = *src;
        }
        src++;
        out++;
    }
}

void fn_1_F8918(u8 *src, u8 *dst) {
    u8 *hdr = src + 0x60;
    u32 seed = *(u32 *)hdr ^ 0xcae87fb5;
    s32 value;
    u32 i;

    lbl_801A63C0 = seed;
    for (i = 0; i < 0x5360; i++) {
        if (src < hdr || hdr + 4 <= src) {
            seed = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
            lbl_801A63C0 = seed;
            value = (seed >> 16) & 0x7fff;
            *dst = *src ^ (value % 255 + 1);
        } else {
            *dst = *src;
        }
        src++;
        dst++;
    }
}
void fn_1_F89C0(void) {
    fn_1_F8A04();
    fn_1_F8A90();
}
// Returns the selected bit from the rolling flag mask.
u32 fn_1_F89E4(u8 value) {
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4672], (value + 1) & 0x1f, 31, 31);
}
// Clears the spline object's reset flag.
void fn_1_F8A04(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4672] = 0;
}
void fn_1_F8A18(void) {
    fn_1_F8A7C();
}
// Tests the spline flag selected by the low byte of the input.
u32 fn_1_F8A38(u32 value) {
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4673], ((value & 0xff) + 1) & 0x1f, 31, 31);
}
// Sets the spline flag selected by the low byte of the input.
void fn_1_F8A58(u32 value) {
    ((u32 *)&lbl_1_bss_7F0C0)[4673] |= 0x80000000u >> (value & 0xff);
}
// Clears the spline object's state field.
void fn_1_F8A7C(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4673] = 0;
}
void fn_1_F8A90(void) {
    u32 i;

    for (i = 0; (i & 0xff) < 6; i++) {
        fn_1_F8AFC(i);
    }
}
// Sets the spline state bit selected by the caller.
void fn_1_F8AD4(u32 value) {
    u32* state_word = (u32*)((u8*)&lbl_1_bss_7F0C0 + 0x4900);

    *state_word |= 0x80000000u >> ((value & 0xff) + 0x10);
}
struct fn_1_F8AFC_lbl_1_bss_7F0C0 {
    u8 pad_0[0x4900];
    u32 unk_4900;
};

void fn_1_F8AFC(u32 arg0) {
    u32 v0;
    v0 = ((struct fn_1_F8AFC_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4900;
    ((struct fn_1_F8AFC_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4900 = (v0 & ~((u32)0x80000000 >> ((arg0 & 0xFF) + 16)));
}
void fn_1_F8B24(void) {
    fn_1_F8B64();
    fn_1_F8BA8();
    fn_1_F8B7C();
    fn_1_F8BD4();
}
// Mark the spline state as initialized.
void fn_1_F8B50(void) {
    *(u32 *)((u8 *)&lbl_1_bss_7F0C0 + 0x4910) = 1;
}
// Clear the spline state counters.
void fn_1_F8B64(void) {
    ((u32 *)&lbl_1_bss_7F0C0)[4676] = 0;
    ((u32 *)&lbl_1_bss_7F0C0)[4677] = 0;
}
void fn_1_F8B7C(void) {
    fn_1_F8C28(0x80000000u);
    fn_1_F8C28(0x40000000u);
}
void fn_1_F8BA8(void) {
    fn_1_F8CCC(0x80000000u);
    fn_1_F8CCC(0x40000000u);
}
void fn_1_F8BD4(void) {
    fn_1_F8CA0(0);
    fn_1_F8CA0(1);
}
// Sets the bit corresponding to the spline index.
void fn_1_F8C00(s32 value) {
    value *= 2;
    (&lbl_1_bss_7F0C0.unk_104)[4676 - 65] |= (((u32)1 << 31) >> (31 - value));
}
// Clears the bit corresponding to the spline index.
void fn_1_F8C28(s32 value) {
    value *= 2;
    (&lbl_1_bss_7F0C0.unk_104)[4676 - 65] &= ~(((u32)1 << 31) >> (31 - value));
}
struct fn_1_F8C50_lbl_1_bss_7F0C0 {
    u8 pad_0[0x4910];
    u32 unk_4910;
};

u8 fn_1_F8C50(s32 arg0) {
    u32 shift = 32 - (arg0 * 2);
    u32 value = ((struct fn_1_F8C50_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0)->unk_4910;
    shift &= 31;
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(value, shift, 31, 31);
}
// Sets the bit corresponding to the supplied spline index.
void fn_1_F8C74(s32 value) {
    value *= 2;
    *((u32*)((u8*)&lbl_1_bss_7F0C0 + 0x4910)) |= (((u32)1 << 31) >> (31 - (value + 1)));
}
// Clears the bit corresponding to the spline index.
void fn_1_F8CA0(s32 value) {
    value *= 2;
    ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~(((u32)1 << 31) >> (31 - (value + 1)));
}
// Clears the bit selected by value from the spline state mask.
void fn_1_F8CCC(s32 value) {
    ((u32 *)&lbl_1_bss_7F0C0)[4677] &= ~(((u32)1 << 31) >> (31 - value));
}
struct Spline_Bss_4914 {
    u8 pad[0x4914];
    u32 val;
};

u8 fn_1_F8CF0(s32 shift) {
    u32 val = ((struct Spline_Bss_4914 *)&lbl_1_bss_7F0C0)->val;
    /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
    return PPC_RLWNM(val, (32 - shift) & 0x1F, 31, 31);
}
// Clamps the spline counter to its maximum permitted value.
u32 fn_1_F8D10(void) {
    u32 value = 99999;

    if (((u32 *)&lbl_1_bss_7F0C0)[4670] > value) {
        ((u32 *)&lbl_1_bss_7F0C0)[4670] = value;
    }
    return ((u32 *)&lbl_1_bss_7F0C0)[4670];
}
// Clamps the spline limit and stores it in the shared spline state.
void fn_1_F8D38(u32 value) {
    if (value > 0x1869F) {
        value = 0x1869F;
    }
    ((u32 *)&lbl_1_bss_7F0C0)[4670] = value;
}
extern void fn_80008BA8(void *, const void *, u32);

void fn_1_F8D5C(s16 index, fn_1_F9028_Element *dst) {
    fn_1_F9028_Table loc_8;

    loc_8 = lbl_1_rodata_6E38;
    fn_80008BA8(dst, &loc_8.elements[index], 10);
}
void fn_1_F8DC4(s16 index0, s16 index1, void *arg0) {
    struct Table table;

    table = lbl_1_rodata_6FF0;
    strcpy(arg0, table.values[index0][index1]);
}
extern const char *lbl_1_data_2AB54[22];
extern const char *lbl_1_data_2AA24[22];
extern const char *lbl_1_data_2BD54[111][6];

extern char *sprintf(char *buffer, const char *format, ...);

char *fn_1_F8E30(s16 index, s16 category, char *buffer) {
    StringTable table_a = lbl_1_rodata_7050;
    fn_1_F9028_Table table_b = lbl_1_rodata_6E38;
    s16 result[5];
    int idx = index;

    fn_80008BA8(result, &table_b.elements[idx], 10);

    switch (result[1]) {
    case 3:
        switch (category) {
        case 5:
            sprintf(buffer, table_a.entries[idx][category],
                    lbl_1_data_2AB54[result[3]]);
            break;
        default:
            sprintf(buffer, table_a.entries[idx][category],
                    lbl_1_data_2AA24[result[3]]);
            break;
        }
        break;
    case 1:
        sprintf(buffer, table_a.entries[idx][category],
                lbl_1_data_2BD54[result[3]][category]);
        break;
    case 2:
        sprintf(buffer, table_a.entries[idx][category],
                lbl_1_data_2BD54[result[4]][category]);
        break;
    default:
        strcpy(buffer, table_a.entries[idx][category]);
        break;
    }
    return buffer;
}
extern s32 fn_1_F21B8(s16);

static inline s16 fn_1_F9028_find_element_by_unk2(s16 unk_2, s16 nth) {
    fn_1_F9028_Element elem;
    s16 i;
    s16 count;

    i = 0;
    count = 0;
    for (; i < 44; i++) {
        fn_1_F8D5C(i, &elem);
        if (elem.unk_2 == unk_2) {
            if (count == nth) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

static inline s16 fn_1_F9028_get_element_index_in_unk2_group(s16 index) {
    fn_1_F9028_Element elem;
    s16 i;

    fn_1_F8D5C(index, &elem);
    for (i = 0; ; i++) {
        if (fn_1_F9028_find_element_by_unk2(elem.unk_2, i) == index) {
            return i;
        }
    }
}

static inline s32 check_case2(s16 arg) {
    return fn_1_F21B8(arg) != 0;
}

s32 fn_1_F9028(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9CA0(0, group_idx);
        break;
    case 1:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4672], ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = check_case2(elem.unk_8);
        break;
    case 3:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4677], (32 - group_idx) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern s32 fn_1_F9D44(u8 index);
extern s32 ghost_test_record_flag0(s16 value);

s32 fn_1_F9244(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9D44(group_idx) ? 1 : 0;
        break;
    case 1:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4673], ((u8)group_idx + 1) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = ghost_test_record_flag0(elem.unk_8) ? 1 : 0;
        break;
    case 3:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4676], (32 - group_idx * 2) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern void ghost_set_record_flag2(s16 value);

void fn_1_F946C(s16 arg0) {
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        fn_1_F9CD0(0, group_idx);
        break;
    case 1:
        ((u32 *)&lbl_1_bss_7F0C0)[4672] |= 0x80000000 >> (u8)group_idx;
        break;
    case 2:
        ghost_set_record_flag2(elem.unk_8);
        break;
    case 3:
        ((u32 *)&lbl_1_bss_7F0C0)[4677] |= 0x80000000 >> (31 - group_idx);
        break;
    }
}
extern s32 fn_1_F9DC4(u8 index);
extern s32 fn_1_F210C(s16 value);

s32 fn_1_F965C(s16 arg0) {
    s32 ret = 0;
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        ret = fn_1_F9DC4(group_idx) ? 1 : 0;
        break;
    case 1:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4672], ((u8)group_idx + 0x11) & 0x1F, 31, 31) != 0;
        break;
    case 2:
        ret = !fn_1_F210C(elem.unk_8);
        break;
    case 3:
        /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
        ret = (u8)PPC_RLWNM(((u32 *)&lbl_1_bss_7F0C0)[4676], (32 - (group_idx * 2 + 1)) & 0x1F, 31, 31) != 0;
        break;
    }

    return ret;
}
extern void fn_1_F9E10(u8 index);
extern void ghost_set_record_flag1(s16 value);

void fn_1_F9888(s16 arg0) {
    fn_1_F9028_Element elem;
    s16 group_idx;

    fn_1_F8D5C(arg0, &elem);
    group_idx = fn_1_F9028_get_element_index_in_unk2_group(arg0);

    switch (elem.unk_2) {
    case 0:
        fn_1_F9E10(group_idx);
        break;
    case 1:
        {
            u32 mask = 0x80000000 >> ((u8)group_idx + 16);
            ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~mask;
        }
        break;
    case 2:
        ghost_set_record_flag1(elem.unk_8);
        break;
    case 3:
        {
            u32 mask = 0x80000000 >> (31 - (group_idx * 2 + 1));
            ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~mask;
        }
        break;
    }
}

void fn_1_F9A80(void) {
    s16 i;

    fn_1_F9E38();
    for (i = 0; i < 2; i++) {
        ((u32 *)&lbl_1_bss_7F0C0)[4676] &= ~(0x80000000 >> (31 - (i * 2 + 1)));
    }
    for (i = 0; i < 6; i++) {
        ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~(0x80000000 >> (i + 16));
    }
    /* retail stores the word a seventh time with no new bit cleared */
    ((u32 *)&lbl_1_bss_7F0C0)[4672] &= ~0xFC00;

    for (i = 0; i < 44; i++) {
        fn_1_F9028_Element elem;
        s16 group_idx;

        fn_1_F8D5C(i, &elem);
        group_idx = fn_1_F9028_get_element_index_in_unk2_group(i);
        switch (elem.unk_2) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            if (ghost_test_record_flag0(elem.unk_8)) {
                ghost_set_record_flag1(elem.unk_8);
            }
            break;
        case 3:
            break;
        }
    }
}
void fn_1_F9C6C(void) {
    fn_1_F9D04(0);
    fn_1_F9D04(1);
    fn_1_F9D04(2);
}
s32 fn_1_F9CA0(u8 index, u8 shift) {
    return (&lbl_1_bss_7F0C0.unk_64)[index * 0x18] & (0x8000 >> shift);
}
// Sets the requested flag in an indexed spline record.
void fn_1_F9CD0(u8 index, u8 shift) {
    u16 *flags = &lbl_1_bss_7F0C0.unk_64;
    flags[index * 0x18] |= 0x8000 >> shift;
}
// Clear the selected spline entry's status field.
void fn_1_F9D04(u8 index) {
    (&lbl_1_bss_7F0C0.unk_64)[index * 0x18] = 0;
}
void fn_1_F9D24(void) {
    fn_1_F9D90();
}
// Tests the requested spline flag.
s32 fn_1_F9D44(u8 index) {
    return lbl_1_bss_7F0C0.unk_68 & (0x8000 >> index);
}
void fn_1_F9D68(u8 index) {
    lbl_1_bss_7F0C0.unk_68 |= 0x8000 >> index;
}
// Clear the spline object's active flags.
void fn_1_F9D90(void) {
    lbl_1_bss_7F0C0.unk_68 = 0;
}
void fn_1_F9DA4(void) {
    fn_1_F9E38();
}
// Return the bit selected by the low byte of the requested flag index.
s32 fn_1_F9DC4(u8 index) {
    return lbl_1_bss_7F0C0.unk_6A & (0x8000 >> index);
}
void fn_1_F9DE8(u8 index) {
    lbl_1_bss_7F0C0.unk_6A |= 0x8000 >> index;
}
// Clear the bit selected by the low byte of the shift amount.
void fn_1_F9E10(u8 index) {
    lbl_1_bss_7F0C0.unk_6A &= ~(0x8000 >> index);
}
// Clear the spline object's status field.
void fn_1_F9E38(void) {
    lbl_1_bss_7F0C0.unk_6A = 0;
}
void fn_1_F9E4C(void) {
    fn_1_F9EE4(0);
    fn_1_F9EE4(1);
    fn_1_F9EE4(2);
}
s32 fn_1_F9E80(u8 index, u8 shift) {
    return (&lbl_1_bss_7F0C0.unk_66)[index * 0x18] & (0x8000 >> shift);
}
void fn_1_F9EB0(u8 index, u8 shift) {
    u16 *flags = &lbl_1_bss_7F0C0.unk_66;
    flags[index * 0x18] |= 0x8000 >> shift;
}
// Reset one spline slot; USA and PAL also clear its working buffer.
void fn_1_F9EE4(s32 arg0) {
    (&lbl_1_bss_7F0C0.unk_66)[(arg0 & 0xFF) * 0x18] = 0;
#if VERSION != VERSION_JPN
    fn_80008BEC((u8 *)&lbl_1_bss_7F0C0 + ((arg0 & 0xFF) * 0x30) + 0x6C, 0, 0x28);
#endif
}
void fn_1_F9F2C(u8 a, u8 b, u8 c, u8 d) {
    s32 index;
    u8 *bits;

#if VERSION != VERSION_JPN
    if (a >= 0x29) {
        return;
    }
    if (b >= 4) {
        return;
    }
    if (c >= 5) {
        return;
    }
    if (d >= 5) {
        return;
    }

#endif
    index = b * 20 + a * 100 + c * 4 + d;
    bits = (u8 *)&lbl_1_bss_7F0C0;
    bits[0x4956 + index / 8] |= 1 << (index % 8);
}
void fn_1_F9FB4(void) {
    u32 ptr = lbl_1_bss_84420;

    if ((*(u8 *)(ptr + 0x1) & 1) == 0) {
        *(u8 *)(ptr + 0x1) |= 2;
    }

    ptr = lbl_1_bss_84420;
    *(u8 *)(ptr + 0x1) |= 1;
}
// Returns the low flag bit stored in the spline state.
u32 fn_1_F9FEC(void) {
    u32 ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 0x1)) & 1;
}
// Reads the second status byte and returns its bit-mask value.
u32 fn_1_FA004(void) {
    u32 ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 0x1)) & 2;
}
struct fn_1_FA01C_lbl_1_bss_84420 {
    u32 unk_0;
};

u32 fn_1_FA01C(void) {
    u32 v0;
    v0 = ((struct fn_1_FA01C_lbl_1_bss_84420 *)&lbl_1_bss_84420)->unk_0;
    *(u8 *)((u8 *)v0 + 1) = (*(u8 *)((u8 *)v0 + 1) & 0xFFFFFFFD);
    return v0;
}
void fn_1_FA038(void) {
    u32 ptr = lbl_1_bss_84420;

    if ((*(u8 *)(ptr + 2) & 1) == 0) {
        *(u8 *)(ptr + 2) |= 2;
    }

    ptr = lbl_1_bss_84420;
    *(u8 *)(ptr + 2) |= 1;
}
u32 fn_1_FA070(void) {
    u32 ptr = lbl_1_bss_84420;
    // Test the object's low flag bit.
    return (*(u8 *)(ptr + 2)) & 1;
}
u32 fn_1_FA088(void) {
    u32 ptr = lbl_1_bss_84420;
    return (*(u8 *)(ptr + 2)) & 2;
}
struct fn_1_FA0A0_lbl_1_bss_84420 {
    u32 unk_0;
};

u32 fn_1_FA0A0(void) {
    u32 v0;
    v0 = ((struct fn_1_FA0A0_lbl_1_bss_84420 *)&lbl_1_bss_84420)->unk_0;
    *(u8 *)((u8 *)v0 + 2) = (*(u8 *)((u8 *)v0 + 2) & 0xFFFFFFFD);
    return v0;
}
typedef struct {
    u8 pad_0[0x4900];
    u32 flags;
} SplineGlobalState;

u32 fn_1_FA0BC(s32 mode) {
    if (mode == 1) {
        u32 flags = ((SplineGlobalState *)&lbl_1_bss_7F0C0)->flags;
        s16 i;

        for (i = 1; i < 6; i++) {
            /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
            if (PPC_RLWNM(flags, ((((u8)i) + 1) & 0x1f), 31, 31) == 0) {
                return 0;
            }
        }
        return 1;
    } else {
        u32 flags = ((SplineGlobalState *)&lbl_1_bss_7F0C0)->flags;
        s16 i;

        for (i = 0; i < 6; i++) {
            /* WARNING: compiler-diff device, not original code: variable-count rlwnm bit test; no C spelling emits rlwnm (MWCC_IDIOMS dead end); possibly an original intrinsic */
            if (PPC_RLWNM(flags, ((((u8)i) + 1) & 0x1f), 31, 31) != 0) {
                return 1;
            }
        }
        return 0;
    }
}
void fn_1_FA154(u32 byte_index, u32 bit_index) {
    u32 index;
    u32 ptr;
    u32 bit;
    u32 addr;
    index = byte_index & 0xff;
    ptr = lbl_1_bss_84420;
    bit = bit_index & 0xff;
    addr = ptr;
    addr = addr + index;
    *(u8 *)(3 + addr) |= 1 << bit;
}
u32 fn_1_FA180(u8 arg0, u8 arg1) {
    u8 *ptr = (u8 *)lbl_1_bss_84420;
    u32 bit = 1 << arg1;
    u32 val = (ptr + arg0)[3];
    return val & bit;
}
u32 fn_1_FA1A8(u32 arg0) {
#if VERSION == VERSION_JPN
    return fn_1_FA69C((s16)arg0);
#else
    u32 t0;
    t0 = fn_1_FA69C((s16)arg0);
    return (((-t0) | t0) >> 31);
#endif
}

extern u32 fn_1_F2740(u32, u32);
extern char *strncpy(char *, const char *, size_t);
extern s32 lbl_801A66B4;

/* Japan lists Super Arrow before Mrs. Arrow; the later releases swap them. */
#if VERSION == VERSION_JPN
static u8 lbl_1_data_3ECF0[10] = {6, 4, 5, 2, 1, 25, 19, 20, 22, 21};
#else
static u8 lbl_1_data_3ECF0[10] = {6, 4, 5, 2, 1, 25, 20, 19, 22, 21};
#endif
static char *lbl_1_data_3EDC0[10] = {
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
static char *lbl_1_data_3EEA4[10] = {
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

/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 312 disassembly lines (spline/fn_1_FA1D8.c) */
#pragma opt_common_subs off
void fn_1_FA1D8(u32 arg0, u32 arg1, SplineTimeTable *table) {
    s32 i;
    s32 k;
    u32 packed;
    u32 min0;
    u32 sec0;
    u32 min1;
    u32 sec1;

    packed = fn_1_F2740(arg0, arg1);
    min0 = (packed >> 20) & 0xFF;
    sec0 = (packed >> 12) & 0xFF;
    min1 = min0;
    sec1 = sec0;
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

    table->unk160 = 0;
    table->unk162 = 6;
    table->unk165 = 50;
    table->unk164 = 6;
    table->unk166 = 0xFF;
    table->unk167 = 0xFF;
    table->unk168 = 0xFF;
    table->unk163 = 1;
    table->best.time0 = 0x93B3E7;
    table->best.unk18 = 0;
    table->best.time1 = 0;
    table->best.unk1A = 6;
    table->best.unk1C = 50;
    table->best.unk1B = 6;
    table->best.unk1D = 0xFF;
    table->best.unk1E = 0xFF;
    table->best.unk1F = 0xFF;

    for (i = 0; i < 10; i++) {
        table->entries[i].time0 = (min0 << 20) | (sec0 << 12);
        table->entries[i].time1 = (min1 << 20) | (sec1 << 12);
        table->entries[i].unk1A = lbl_1_data_3ECF0[i];
        table->entries[i].unk18 = 0;
        table->entries[i].unk1C = 50;
        table->entries[i].unk1B = lbl_1_data_3ECF0[i];
        table->entries[i].unk1D = 0xFF;
        table->entries[i].unk1E = 0xFF;
        table->entries[i].unk1F = 0xFF;
#if VERSION == VERSION_JPN
        strncpy(table->entries[i].name, lbl_1_data_3EDC0[i], 16);
#else
        if (lbl_801A66B4 == 5) {
            strncpy(table->entries[i].name, lbl_1_data_3EDC0[i], 16);
        } else {
            strncpy(table->entries[i].name, lbl_1_data_3EEA4[i], 16);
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
#pragma opt_common_subs reset
// Store the value when initialization permits the update.
void fn_1_FA450(u8 value) {
    u8 local[0x14c0];

    if (lbl_1_bss_960 == 2) {
        fn_1_3EF14(local);
        if ((*(u32 *)local & 0x800) == 0) {
            *(u8 *)(lbl_1_bss_84420 + 8) = value;
        }
    } else {
        *(u8 *)(lbl_1_bss_84420 + 8) = value;
    }
}
// Return the byte at offset 0x8 from the spline object referenced by the global.
u8 fn_1_FA4C0(void) {
    return *(u8 *)(lbl_1_bss_84420 + 0x8);
}
/* View of the object lbl_1_bss_84420 points to (the header types the pointer as u32). */
struct SplineWork {
    u8 pad_0[0xa];
    s16 unk_a[41];
};

void fn_1_FA4D4(void) {
    s16 i;
    struct SplineWork *work;

    for (i = 0; i < 41; i++) {
        work = (struct SplineWork *)lbl_1_bss_84420;
        work->unk_a[i] = 0;
    }
}

void fn_1_FA5A8(s16 index, u8 bit) {
    u32 base;
    u16 value;

    if (index >= 0x29) {
        return;
    }

    base = lbl_1_bss_84420;
    base += index << 1;
    value = *(u16 *)(base + 0xa);
    *(u16 *)((u8 *)base + 0xa) = value | (1 << bit);
}

u32 fn_1_FA5E0(u32 arg0, u32 arg1) {
    s16 v0;
    u32 v1;
    u32 v2;
    v0 = arg0;
    v1 = arg0;
    if (v0 >= 41) {
    v1 = 0;
    return v1;
    }
    v1 = 1;
    v2 = (v1 << (arg1 & 0xFF));
    v1 = (lbl_1_bss_84420 + (v0 << 1));
    v1 = *(u16 *)(v1 + 10);
    v1 = (v1 & v2);
    return v1;
}
/* The spline state flag functions exist only in USA and PAL. */
#if VERSION != VERSION_JPN
/* PAL starts with the spline state flag set; the other releases clear it. */
void fn_1_FA61C(void) {
#if VERSION == VERSION_PAL
    ((u8 *)lbl_1_bss_84420)[0x85] |= 1;
#else
    ((u8 *)lbl_1_bss_84420)[0x85] &= 0xfe;
#endif
}
// Returns whether the spline state flag is enabled.
u8 fn_1_FA638(void) {
    return ((u8*)lbl_1_bss_84420)[0x85] & 1;
}
// Toggle the enabled bit in the spline state.
void fn_1_FA650(void) {
    u8* state = (u8*)lbl_1_bss_84420;

    if (state[0x85] & 1) {
        state[0x85] &= 0xfe;
    } else {
        state[0x85] |= 1;
    }
}
#endif

void fn_1_FA67C(s32 index) {
    u8 *base;

    if (index >= 0x29) {
        return;
    }
    base = (u8 *)lbl_1_bss_84420;
    base[index + 0x5c] = 1;
}
// Return the spline entry value for an in-range index.
u32 fn_1_FA69C(s32 index) {
    u8 *base;

    if (index >= 0x29) {
        return 0;
    }
    base = (u8 *)lbl_1_bss_84420;
    return base[index + 0x5c];
}
