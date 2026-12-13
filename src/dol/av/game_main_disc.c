/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "version.h"
#include "dolphin/gx.h"

struct Mtx44Struct {
    f32 unk_0;
    u8 pad_4[0x4];
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x4];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    u8 pad_20[0x8];
    f32 unk_28;
    f32 unk_2C;
    u8 pad_30[0x10];
};

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct {
    void *image;
    u16 code;
    u16 width;
} FontGlyph;

typedef struct {
    u32 dummy[8];
} GXTexObj;

typedef struct OSFontHeader {
    u16 fontType; u16 firstChar; u16 lastChar; u16 invalChar;
    u16 ascent; u16 descent; u16 width; u16 leading;
    u16 cellWidth; u16 cellHeight; u32 sheetSize;
    u16 sheetFormat; u16 sheetColumn; u16 sheetRow; u16 sheetWidth;
    u16 sheetHeight; u16 widthTable; u32 sheetImage; u32 sheetFullSize;
    u8 c0; u8 c1; u8 c2; u8 c3;
} OSFontHeader;

typedef struct StringGroup {
    char **lines;
    s32 numStrings;
} StringGroup;

typedef struct {
    u16 unk00;
    u8 unk02[7];
    s8 unk09;
} Rec8;

typedef struct {
    u16 unk00;
    u8 unk02[8];
    s8 unk0A;
} RecC;

#define SPACE_WIDTH VERSION_SELECT(8.0, 8.0, 12.0)

extern u32 lbl_801A6D00[2];
FontGlyph lbl_8015B940[128];

StringGroup *lbl_801A66F4;
u32 lbl_801A66F0;
s16 lbl_801A66EC;
void (*lbl_801A66E8)(void);
void (*lbl_801A66E4)(void);
void (*lbl_801A66E0)(void);
s32 (*lbl_801A66DC)(void);
u8 lbl_801A66DB;
u8 lbl_801A66DA;
u8 lbl_801A66D9;
#if VERSION != VERSION_JPN
u8 lbl_801A66D8;
#endif

extern u32 GXLoadPosMtxImm(u32, u32);
extern u32 GXSetTevColor(u32, GXColor);
extern void fn_80071ED4(u32, f32, f32);
extern u32 fn_80072CC4(u32, u32, u32, u32, u32);
extern u32 fn_80072D64(u32, u32, u32, u32, u32, u32);
extern u32 fn_80072EDC(u32, u32);
extern u32 fn_800734A8(u32, u32, u32, u32);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void fn_8007245C(u32);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_80073678(u32);
extern void fn_800737E4(struct Mtx44Struct *, s32);
extern void fn_80073C6C(s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80074918(u8, s32, u8);
extern void lbl_8006D758(void);
extern void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, u8);
extern void GXInvalidateTexAll(void);
extern void fn_80073778(GXTexObj *, s32);
extern void GXBegin(s32, s32, u16);
extern u32 DVDReadAsyncPrio(u32, u32, u32, u32, u32, u32);
extern u32 OSGetArenaHi(void);
extern u32 OSGetFontEncode(void);
extern void *OSAllocFromArenaHi(u32, u32);
extern u32 OSLoadFont(OSFontHeader *, void *);
extern void *OSAllocFromArenaLo(u32, u32);
extern void OSGetFontTexel(u8 *, void *, u32, u32, u32 *);
extern void DCStoreRange(void *, u32);
extern void OSSetArenaHi(u32);
extern s32 DVDGetDriveStatus(void);
extern int strcmp(const char *, const char *);
extern void fn_80007B68(void);
extern s32 fn_8006FDEC(void);
extern void fn_8006FEFC(void);
extern void fn_8006FD1C(void);
extern s32 OSGetResetSwitchState(void);
extern void PADRead(void *);
extern void fn_8006B470(void *);
extern u32 fn_8006FFCC(u32);
extern void VIWaitForRetrace(void);
extern void OSResetSystem(int, u32, int);
extern void VISetBlack(u32);

s32 fn_80006334(u8 *arg0);
void fn_8000659C(void);
void fn_80006914(void (*arg0)(void));
void fn_8000691C(void);
void fn_80006AEC(s32 (*arg0)(void));

#if VERSION == VERSION_JPN
char *lbl_80121F1C[2] = {
    "The Disc Cover is open.",
    "If you continue to play the game, please close the Disc Cover.",
};

char *lbl_801A63D8[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *lbl_801A63E0[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *lbl_80121FC8[5] = {
    "The Game Disc could not be read.",
    "",
    "Please read",
    "the Nintendo GameCube Instruction Booklet",
    "for more information.",
};

char *lbl_80122030[6] = {
    "An error has occurred.",
    "",
    "Press the POWER Button to turn off",
    "the Nintendo GameCube.",
    "",
    "Follow the instructions in the Instruction Booklet.",
};

char *lbl_801A63EC[1] = {
    "Now reading Game Disc.",
};
#endif

#if VERSION != VERSION_USA
/* Shift-JIS text, used when the console font is Japanese. */
char *discCoverOpenJapanese[3] = {
    "\x83\x66\x83\x42\x83\x58\x83\x4e\x83\x4a\x83\x6f\x81\x5b\x82\xaa\x8a\x4a\x82\xa2\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42", /* The Disc Cover is open. */
    "\x83\x51\x81\x5b\x83\x80\x82\xf0\x91\xb1\x82\xaf\x82\xe9\x8f\xea\x8d\x87\x82\xcd\x81\x41", /* If you want to continue the game, */
    "\x83\x66\x83\x42\x83\x58\x83\x4e\x83\x4a\x83\x6f\x81\x5b\x82\xf0\x95\xc2\x82\xdf\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42", /* please close the Disc Cover. */
};

char *insertDiscJapanese[2] = {
    "\x82\x65\x81\x7c\x82\x79\x82\x64\x82\x71\x82\x6e\x81\x40\x82\x66\x82\x77\x82\xcc", /* the F-ZERO GX */
    "\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x83\x5a\x83\x62\x83\x67\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42", /* Please insert the disc. */
};

char *wrongDiscJapanese[2] = {
    "\x82\x65\x81\x7c\x82\x79\x82\x64\x82\x71\x82\x6e\x81\x40\x82\x66\x82\x77\x82\xcc", /* the F-ZERO GX */
    "\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x83\x5a\x83\x62\x83\x67\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42", /* Please insert the disc. */
};

char *discReadErrorJapanese[4] = {
    "\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x93\xc7\x82\xdf\x82\xdc\x82\xb9\x82\xf1\x82\xc5\x82\xb5\x82\xbd\x81\x42", /* The disc could not be read. */
    "",
    "\x82\xad\x82\xed\x82\xb5\x82\xad\x82\xcd\x81\x41\x96\x7b\x91\xcc\x82\xcc\x8e\xe6\x88\xb5\x90\xe0\x96\xbe\x8f\x91\x82\xf0", /* For details, the console Instruction Booklet */
    "\x82\xa8\x93\xc7\x82\xdd\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42", /* please read. */
};

char *discFatalErrorJapanese[4] = {
    "\x83\x47\x83\x89\x81\x5b\x82\xaa\x94\xad\x90\xb6\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42", /* An error has occurred. */
    "",
    "\x96\x7b\x91\xcc\x82\xcc\x83\x70\x83\x8f\x81\x5b\x83\x7b\x83\x5e\x83\x93\x82\xf0\x89\x9f\x82\xb5\x82\xc4\x93\x64\x8c\xb9\x82\xf0\x82\x6e\x82\x65\x82\x65\x82\xc9\x82\xb5\x81\x41", /* Press the POWER Button to turn the power off, */
    "\x96\x7b\x91\xcc\x82\xcc\x8e\xe6\x88\xb5\x90\xe0\x96\xbe\x8f\x91\x82\xcc\x8e\x77\x8e\xa6\x82\xc9\x8f\x5d\x82\xc1\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42", /* follow the console Instruction Booklet. */
};

char *readingDiscJapanese[1] = {
    "\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x93\xc7\x82\xf1\x82\xc5\x82\xa2\x82\xdc\x82\xb7\x81\x42", /* Reading the disc. */
};
#endif

#if VERSION != VERSION_JPN
char *lbl_80121F1C[3] = {
    "The Disc Cover is open.",
    "If you want to continue the game,",
    "please close the Disc Cover.",
};

char *lbl_801A63D8[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *lbl_801A63E0[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *lbl_80121FC8[5] = {
    "The Game Disc could not be read.",
    "",
    "Please read",
    "the Nintendo GameCube Instruction Booklet",
    "for more information.",
};

char *lbl_80122030[5] = {
    "An error has occurred.",
    "",
    "Turn the power off and refer to",
    "the Nintendo GameCube Instruction Booklet",
    "for further instructions.",
};

char *lbl_801A63EC[1] = {
    VERSION_SELECT("Reading the Game Disc.", "Reading the Game Disc...", NULL),
};
#endif

#if VERSION == VERSION_PAL
char *discCoverOpenGerman[3] = {
    "Der Disc-Deckel ist ge\xF6" "ffnet.",
    "Bitte den Disc-Deckel schlie\xDF" "en,",
    "um mit dem Spiel fortzufahren.",
};

char *insertDiscGerman[2] = {
    "Bitte lege die",
    "F-ZERO GX Game Disc ein.",
};

char *wrongDiscGerman[2] = {
    "Bitte lege die",
    "F-ZERO GX Game Disc ein.",
};

char *discReadErrorGerman[4] = {
    "Die Game Disc kann nicht gelesen werden.",
    "",
    "Bitte lesen Sie die Bedienungsanleitung, um",
    "weitere Informationen zu erhalten.",
};

char *discFatalErrorGerman[4] = {
    "Ein Fehler ist aufgetreten.",
    "Bitte schalten Sie den Nintendo GameCube aus",
    "und lesen Sie die Bedienungsanleitung,",
    "um weitere Informationen zu erhalten.",
};

char *readingDiscGerman[1] = {
    "Game Disc wird gelesen...",
};

char *discCoverOpenFrench[3] = {
    "Le couvercle est ouvert.",
    "Pour continuer \xE0 jouer,",
    "veuillez fermer le couvercle.",
};

char *discCoverOpenSpanish[3] = {
    "La tapa est\xE1 abierta.",
    "Si quieres seguir jugando,",
    "debes cerrar la tapa.",
};

char *discCoverOpenItalian[3] = {
    "Il coperchio del disco \xE8 aperto.",
    "Per continuare a giocare chiudi",
    "il coperchio del disco.",
};

char *insertDiscFrench[1] = {
    "Veuillez ins\xE9rer le disque F-ZERO GX.",
};

char *insertDiscSpanish[1] = {
    "Coloca el disco de F-ZERO GX.",
};

char *insertDiscItalian[1] = {
    "Inserisci il disco di gioco F-ZERO GX.",
};

char *wrongDiscFrench[1] = {
    "Veuillez ins\xE9rer le disque F-ZERO GX.",
};

char *wrongDiscSpanish[1] = {
    "Coloca el disco de F-ZERO GX.",
};

char *wrongDiscItalian[1] = {
    "Inserisci il disco di gioco F-ZERO GX.",
};

char *discReadErrorFrench[5] = {
    "La lecture du disque a \xE9" "chou\xE9.",
    "",
    "Veuillez vous r\xE9" "f\xE9rer au manuel",
    "d'instructions Nintendo GameCube",
    "pour de plus amples informations.",
};

char *discReadErrorSpanish[5] = {
    "No se puede leer el disco.",
    "",
    "Consulta el manual de instrucciones",
    "de Nintendo GameCube para",
    "obtener m\xE1s informaci\xF3n.",
};

char *discReadErrorItalian[5] = {
    "Impossibile leggere il disco di gioco.",
    "",
    "Per ulteriori indicazioni consulta",
    "il manuale di istruzioni",
    "del Nintendo GameCube.",
};

char *discFatalErrorFrench[4] = {
    "Une erreur est survenue.",
    "Eteignez la console et r\xE9" "f\xE9rez-vous",
    "au manuel d'instructions Nintendo GameCube",
    "pour de plus amples informations.",
};

char *discFatalErrorSpanish[4] = {
    "Se ha producido un error.",
    "Apaga la consola y consulta",
    "el manual de instrucciones de Nintendo GameCube",
    "para obtener m\xE1s informaci\xF3n.",
};

char *discFatalErrorItalian[4] = {
    "Si \xE8 verificato un errore.",
    "Spegni e consulta il manuale",
    "di istruzioni del Nintendo GameCube",
    "per ulteriori indicazioni.",
};

char *readingDiscFrench[1] = {
    "Lecture du disque en cours...",
};

char *readingDiscSpanish[1] = {
    "Leyendo el disco...",
};

char *readingDiscItalian[1] = {
    "Lettura del disco di gioco in corso\x85",
};
#endif

#if VERSION != VERSION_USA
StringGroup discMessagesJapanese[6] = {
    {discCoverOpenJapanese, 3},
    {insertDiscJapanese, 2},
    {wrongDiscJapanese, 2},
    {discReadErrorJapanese, 4},
    {discFatalErrorJapanese, 4},
    {readingDiscJapanese, 1},
};
#endif

#if VERSION == VERSION_JPN
StringGroup lbl_8012205C[6] = {
    {lbl_80121F1C, 2},
    {lbl_801A63D8, 2},
    {lbl_801A63E0, 2},
    {lbl_80121FC8, 5},
    {lbl_80122030, 6},
    {lbl_801A63EC, 1},
};
#else
StringGroup lbl_8012205C[6] = {
    {lbl_80121F1C, 3},
    {lbl_801A63D8, 2},
    {lbl_801A63E0, 2},
    {lbl_80121FC8, 5},
    {lbl_80122030, 5},
    {lbl_801A63EC, 1},
};
#endif

#if VERSION == VERSION_PAL
StringGroup discMessagesGerman[6] = {
    {discCoverOpenGerman, 3},
    {insertDiscGerman, 2},
    {wrongDiscGerman, 2},
    {discReadErrorGerman, 4},
    {discFatalErrorGerman, 4},
    {readingDiscGerman, 1},
};

StringGroup discMessagesFrench[6] = {
    {discCoverOpenFrench, 3},
    {insertDiscFrench, 1},
    {wrongDiscFrench, 1},
    {discReadErrorFrench, 5},
    {discFatalErrorFrench, 4},
    {readingDiscFrench, 1},
};

StringGroup discMessagesSpanish[6] = {
    {discCoverOpenSpanish, 3},
    {insertDiscSpanish, 1},
    {wrongDiscSpanish, 1},
    {discReadErrorSpanish, 5},
    {discFatalErrorSpanish, 4},
    {readingDiscSpanish, 1},
};

StringGroup discMessagesItalian[6] = {
    {discCoverOpenItalian, 3},
    {insertDiscItalian, 1},
    {wrongDiscItalian, 1},
    {discReadErrorItalian, 5},
    {discFatalErrorItalian, 4},
    {readingDiscItalian, 1},
};
#endif

static inline FontGlyph *find_glyph(s32 code) {
    FontGlyph *glyph = lbl_8015B940;
    s32 i;

    for (i = 0; i < lbl_801A66EC; i++, glyph++) {
        if (glyph->code == code) {
            return glyph;
        }
    }
    return NULL;
}

#if VERSION == VERSION_PAL
extern s32 lbl_801A66B4; /* console language */

/* Adds the glyphs of one string that the cache does not hold yet. */
static inline void CacheText(u8 *text) {
    s32 count;
    FontGlyph *glyph;
    s32 i;
    u8 *start;
    u32 code;
    u32 width;

    count = lbl_801A66EC;
    while (*text != 0) {
        start = text;
        if (fn_80006334(text)) {
            code = *(u16 *)text;
            text += 2;
        } else {
            code = *text;
            text++;
        }
        if (code == 32) continue;
        glyph = lbl_8015B940;
        for (i = 0; i < count; i++, glyph++) {
            if (glyph->code == code) break;
        }
        if (i < count) continue;
        glyph->code = code;
        glyph->image = OSAllocFromArenaLo(0x120, 32);
        OSGetFontTexel(start, glyph->image, 0, 6, &width);
        DCStoreRange(glyph->image, 0x120);
        glyph->width = width;
        count++;
    }
    lbl_801A66EC = count;
}

/* Builds the glyph cache from the messages of all five languages. */
static void InitFontCache(void) {
    StringGroup *group;
    void *font;
    void *temp;
    u32 arena;
    s32 groupIndex;
    u32 language;
    char **strings;
    s32 stringIndex;

    arena = OSGetArenaHi();
    font = OSAllocFromArenaHi(0x10120, 32);
    temp = OSAllocFromArenaHi(0x3000, 32);
    OSLoadFont((OSFontHeader *)font, temp);
    for (language = 0; language <= 4; language++) {
        switch (language) {
        case 0:
            lbl_801A66F4 = lbl_8012205C;
            lbl_801A66F0 = 6;
            break;
        case 1:
            lbl_801A66F4 = discMessagesGerman;
            lbl_801A66F0 = 6;
            break;
        case 2:
            lbl_801A66F4 = discMessagesFrench;
            lbl_801A66F0 = 6;
            break;
        case 3:
            lbl_801A66F4 = discMessagesSpanish;
            lbl_801A66F0 = 6;
            break;
        case 4:
            lbl_801A66F4 = discMessagesItalian;
            lbl_801A66F0 = 6;
            break;
        }
        group = lbl_801A66F4;
        for (groupIndex = 0; groupIndex < (s32)lbl_801A66F0; groupIndex++, group++) {
            strings = group->lines;
            for (stringIndex = 0; stringIndex < group->numStrings; stringIndex++, strings++) {
                CacheText((u8 *)*strings);
            }
        }
    }
    OSSetArenaHi(arena);
}
#endif

void fn_80005EDC(void) {
    GXColor color = {0, 255, 0, 255};
    struct Mtx44Struct mtx;

    fn_8007245C(8704);
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_80072EDC(0, 0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 15, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    GXSetTevColor(1, color);
    fn_80074918(1, 7, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_80071ED4(0, 0.0f, 100.0f);
    fn_80072864(2);
    lbl_8006D758();
    GXLoadPosMtxImm(lbl_801A6D00[0], 0);
    C_MTXOrtho(&mtx, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    fn_800737E4(&mtx, 1);
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = 255;
    GXSetTevColor(1, color);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    GXSetTevColor(2, color);
}

void fn_800060D8(f32 x, f32 y, f32 z, u8 *str) {
    GXTexObj obj;
    FontGlyph *glyph;
    u32 code;
    f32 nz;
    f32 y2;
    f32 x2;

    nz = -z;
    while (*str != 0) {
        if (fn_80006334(str)) {
            code = *(u16 *)str;
            str += 2;
        } else {
            code = *str;
            str += 1;
        }
        if (code == 0x20) {
            x += SPACE_WIDTH;
            continue;
        }
        glyph = find_glyph(code);
        if (glyph == NULL) {
            continue;
        }
        GXInitTexObj(&obj, glyph->image, 24, 24, 0, 0, 0, 0);
        GXInvalidateTexAll();
        fn_80073778(&obj, 0);
        y2 = 24.0 + y;
        x2 = x + glyph->width;
        GXBegin(0x80, 7, 4);
        GX_WRITE_F32(x);
        GX_WRITE_F32(y);
        GX_WRITE_F32(nz);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(x2);
        GX_WRITE_F32(y);
        GX_WRITE_F32(nz);
        GX_WRITE_F32(glyph->width / 24.0);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(x2);
        GX_WRITE_F32(y2);
        GX_WRITE_F32(nz);
        GX_WRITE_F32(glyph->width / 24.0);
        GX_WRITE_F32(1.0f);
        GX_WRITE_F32(x);
        GX_WRITE_F32(y2);
        GX_WRITE_F32(nz);
        GX_WRITE_F32(0.0f);
        GX_WRITE_F32(1.0f);
        x += glyph->width;
    }
}

#if VERSION == VERSION_PAL
s32 get_text_width(u8 *str);

static void show_message(s32 msg) {
    StringGroup *group;
    s32 i;

    fn_80007B68();
    switch (lbl_801A66B4) {
    case 0:
        lbl_801A66F4 = lbl_8012205C;
        lbl_801A66F0 = 6;
        break;
    case 1:
        lbl_801A66F4 = discMessagesGerman;
        lbl_801A66F0 = 6;
        break;
    case 2:
        lbl_801A66F4 = discMessagesFrench;
        lbl_801A66F0 = 6;
        break;
    case 3:
        lbl_801A66F4 = discMessagesSpanish;
        lbl_801A66F0 = 6;
        break;
    case 4:
        lbl_801A66F4 = discMessagesItalian;
        lbl_801A66F0 = 6;
        break;
    }
    if (msg >= 0) {
        fn_80005EDC();
        group = &lbl_801A66F4[msg];
        for (i = 0; i < group->numStrings; i++) {
            s32 width = get_text_width((u8 *)group->lines[i]);
            f32 x = 320.0 - 0.5 * width;
            f32 y = 240.0 - 0.5 * (24.0 * group->numStrings) + 24.0 * i;

            fn_800060D8(x, y, 10.0f, (u8 *)group->lines[i]);
        }
    }
    fn_8006FDEC();
    fn_8006FEFC();
    fn_8006FD1C();
}

s32 fn_80006334(u8 *arg0) {
    if ((OSGetFontEncode() & 0xFFFF) == 1 && (*arg0 & 0x80)) {
        return 1;
    }
    return 0;
}

s32 get_text_width(u8 *str) {
    s32 width = 0;
    u32 code;
    FontGlyph *glyph;

    while (*str != 0) {
        if (strcmp((char *)str, "\x81\x42") == 0) {
            break;
        }
        if (strcmp((char *)str, "\x81\x41") == 0) {
            break;
        }
        if (fn_80006334(str)) {
            code = *(u16 *)str;
            str += 2;
        } else {
            code = *str;
            str += 1;
        }
        if (code == 0x20) {
            width += SPACE_WIDTH;
            continue;
        }
        glyph = find_glyph(code);
        if (glyph != NULL) {
            width += glyph->width;
        }
    }
    return width;
}
#else
s32 fn_80006334(u8 *arg0) {
    return ((*arg0 >> 7) & 0x1);
}

static inline u32 is_wide(u8 *str) {
    return (*str >> 7) & 1;
}

static inline s32 get_text_width(u8 *str) {
    s32 width = 0;
    u32 code;
    FontGlyph *glyph;

    while (*str != 0) {
        if (strcmp((char *)str, "\x81\x42") == 0) {
            break;
        }
        if (strcmp((char *)str, "\x81\x41") == 0) {
            break;
        }
        if (is_wide(str)) {
            code = *(u16 *)str;
            str += 2;
        } else {
            code = *str;
            str += 1;
        }
        if (code == 0x20) {
            width += SPACE_WIDTH;
            continue;
        }
        glyph = find_glyph(code);
        if (glyph != NULL) {
            width += glyph->width;
        }
    }
    return width;
}
#endif

void fn_80006340(u32 arg0) {
    if ((s32)arg0 == -1) { return; }
    lbl_801A66DB = 0;
}

u32 fn_80006354(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    lbl_801A66DB = 1;
    DVDReadAsyncPrio(arg0, arg1, arg2, arg3, (u32)fn_80006340, 2);
    while ((s8)lbl_801A66DB != 0) {
        fn_8000659C();
    }
    return *(u32 *)(arg0 + 52);
}

#if VERSION != VERSION_PAL
/* Builds the glyph cache for every string group. Written as a static helper:
 * its locals are inline-scope objects, which coalesce the allocation results
 * the way retail does (as plain locals of fn_800063AC they leave two copies). */
static inline void InitFontCache(void) {
    void *temp;
    u32 code;
    s32 i;
    u32 width;
    u8 *text;
    s32 count;
    FontGlyph *glyph;
    u8 *start;
    void *font;
    StringGroup *group;
    s32 groupIndex;
    char **strings;
    s32 stringIndex;
    u32 arena;

    if ((OSGetFontEncode() & 0xFFFF) == 1) {
        lbl_801A66F4 = VERSION_SELECT(lbl_8012205C, lbl_8012205C, discMessagesJapanese);
        lbl_801A66F0 = 6;
    } else {
        lbl_801A66F4 = lbl_8012205C;
        lbl_801A66F0 = 6;
    }
    arena = OSGetArenaHi();
    if ((OSGetFontEncode() & 0xFFFF) == 1) {
        font = OSAllocFromArenaHi(0x90EE4, 32);
        temp = OSAllocFromArenaHi(0x4D000, 32);
    } else {
        font = OSAllocFromArenaHi(0x10120, 32);
        temp = OSAllocFromArenaHi(0x3000, 32);
    }
    OSLoadFont((OSFontHeader *)font, temp);
    group = lbl_801A66F4;
    for (groupIndex = 0; groupIndex < (s32)lbl_801A66F0; groupIndex++, group++) {
        strings = group->lines;
        for (stringIndex = 0; stringIndex < group->numStrings; stringIndex++, strings++) {
            text = (u8 *)*strings;
            count = lbl_801A66EC;
            while ((code = *text) != 0) {
                start = text;
                if (code & 0x80) {
                    code = *(u16 *)text;
                    text += 2;
                } else {
                    text++;
                }
                if (code == 32) continue;
                glyph = lbl_8015B940;
                for (i = 0; i < count; i++, glyph++) {
                    if (glyph->code == code) break;
                }
                if (i < count) continue;
                glyph->code = code;
                glyph->image = OSAllocFromArenaLo(0x120, 32);
                OSGetFontTexel(start, glyph->image, 0, 6, &width);
                DCStoreRange(glyph->image, 0x120);
                glyph->width = width;
                count++;
            }
            lbl_801A66EC = count;
        }
    }
    OSSetArenaHi(arena);
    fn_80006914(fn_8000691C);
    fn_80006AEC(0);
}
#endif

void fn_800063AC(u32 arg0, u32 arg1, u32 arg2) {
#if VERSION == VERSION_PAL
    lbl_801A66F4 = lbl_8012205C;
    lbl_801A66F0 = 6;
#endif
    InitFontCache();
#if VERSION == VERSION_PAL
    fn_80006914(fn_8000691C);
    fn_80006AEC(0);
#endif
}

#if VERSION != VERSION_PAL
static inline void show_message(s32 msg) {
    StringGroup *group;
    s32 i;

    fn_80007B68();
    if (msg >= 0) {
        fn_80005EDC();
        group = &lbl_801A66F4[msg];
        for (i = 0; i < group->numStrings; i++) {
            fn_800060D8(320.0 - 0.5 * get_text_width((u8 *)group->lines[i]),
                        240.0 - 0.5 * (24.0 * group->numStrings) + 24.0 * i,
                        10.0f, (u8 *)group->lines[i]);
        }
    }
    fn_8006FDEC();
    fn_8006FEFC();
    fn_8006FD1C();
}
#endif

static inline BOOL is_done(s32 status, s32 shown) {
    if (status == 0) {
        return TRUE;
    }
    if (!shown && status == 1) {
        return TRUE;
    }
    return FALSE;
}

void fn_8000659C(void) {
    s32 status;
    s32 shown;
    s32 msg;

    if (lbl_801A66DC != NULL && lbl_801A66DC() != 0) {
        return;
    }
    msg = -1;
    shown = 0;
    do {
        status = DVDGetDriveStatus();
        if (status != -1) {
#if VERSION != VERSION_JPN
            lbl_801A66D8 = 1;
#endif
            lbl_801A66E0();
#if VERSION != VERSION_JPN
            lbl_801A66D8 = 0;
#endif
        }
        switch (status) {
        case 4:
            msg = 1;
            break;
        case 5:
            msg = 0;
            break;
        case 6:
            msg = 2;
            break;
        case 11:
            msg = 3;
            break;
        case -1:
            msg = 4;
            break;
        default:
            if (shown) {
                msg = 5;
            }
            break;
        case 0:
            msg = -1;
            break;
        }
        if (msg >= 0) {
            if (!shown) {
                if (lbl_801A66E8 != NULL) {
                    lbl_801A66E8();
                }
                shown = 1;
            }
            show_message(msg);
        }
    } while (!is_done(status, shown));
    if (shown && lbl_801A66E4 != NULL) {
        lbl_801A66E4();
    }
}

void (*fn_800068F4(void (*value)(void)))(void) {
    void (*old_value)(void) = lbl_801A66E8;
    lbl_801A66E8 = value;
    return old_value;
}

void (*fn_80006904(void (*arg0)(void)))(void) {
    void (*v0)(void) = lbl_801A66E4;
    lbl_801A66E4 = arg0;
    return v0;
}

void fn_80006914(void (*arg0)(void)) {
    lbl_801A66E0 = arg0;
}

void fn_8000691C(void) {
    RecC sp30[4];
    Rec8 sp8[4];
    RecC *p;
    u32 j;
    u32 i;
    u32 n;
    f64 d;

    PADRead(sp30);
    fn_8006B470(sp8);

    p = sp30;
    for (j = 0; j < 4; j++) {
        if (sp8[j].unk09 != -1) {
            p[j].unk00 = sp8[j].unk00;
            p[j].unk0A = 0;
        }
    }
    for (j = 0; j < 4; j++) {
        if (p[j].unk0A == -3) {
            p[j].unk00 = 0;
        }
    }

    if (lbl_801A66DA == 1 && OSGetResetSwitchState() == 0) {
        lbl_801A66D9 = 255;
    }
    if (OSGetResetSwitchState() != 0) {
        lbl_801A66DA = 1;
    }

    d = lbl_801A66D9;
    if (d > 30.0) {
        VIWaitForRetrace();
        VISetBlack(1);
        fn_8006FFCC(0);
        fn_8006FDEC();
        fn_8006FEFC();
        OSResetSystem(0, 0, 0);
    }

    n = 0;
    for (i = 4; i != 0; i--) {
        if ((p->unk00 & 0x1600) == 0x1600) {
            lbl_801A66D9++;
            break;
        }
        p++;
        n++;
    }
    if (n == 4) {
        lbl_801A66D9 = 0;
    }
}

void fn_80006AEC(s32 (*arg0)(void)) {
    lbl_801A66DC = arg0;
}

#if VERSION != VERSION_JPN
u8 fn_80006AF4(void) {
    return lbl_801A66D8;
}
#endif
