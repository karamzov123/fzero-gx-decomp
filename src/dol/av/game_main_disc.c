/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "byte_order.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dolphin/dvd.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "version.h"
#include "dolphin/gx.h"
#include "game/language.h"

struct Mtx44Struct {
    f32 m00;
    u8 pad_4[0x4];
    f32 m02;
    f32 m03;
    u8 pad_10[0x4];
    f32 m11;
    f32 m12;
    f32 m13;
    u8 pad_20[0x8];
    f32 m22;
    f32 m23;
    u8 pad_30[0x10];
};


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
    u8 code0_intensity; u8 code1_intensity; u8 code2_intensity; u8 code3_intensity;
} OSFontHeader;

typedef struct StringGroup {
    char **lines;
    s32 numStrings;
} StringGroup;

typedef struct {
    u16 button;
    u8 flags_to_right_paddle[7];
    s8 err;
} Rec8;

typedef struct {
    u16 button;
    u8 stickX_to_analogB[8];
    s8 err;
} RecC;

#define SPACE_WIDTH VERSION_SELECT(8.0, 8.0, 12.0)

#include "mathutil_data.h"
FontGlyph game_disc_font_glyphs[128];

StringGroup *disc_message_groups;
u32 disc_message_group_count;
s16 disc_font_glyph_count;
void (*disc_error_begin_callback)(void);
void (*disc_error_end_callback)(void);
void (*disc_error_poll_callback)(void);
s32 (*disc_error_skip_callback)(void);
u8 disc_read_busy;
u8 disc_error_reset_pressed;
u8 disc_error_reset_hold_frames;
#if VERSION != VERSION_JPN
u8 disc_error_in_poll_callback;
#endif

extern void GXSetTevColor(s32 id, GXColor color);
extern void gxutil_set_fog(f32 start, f32 buffer, s32 length);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void gx_cache_set_projection(struct Mtx44Struct *, s32);
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern BOOL DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
extern u16 OSGetFontEncode(void);
extern void *OSAllocFromArenaHi(u32, u32);
extern u32 OSLoadFont(OSFontHeader *, void *);
extern void *OSAllocFromArenaLo(u32, u32);
extern char *OSGetFontTexel(char *, void *, s32, s32, s32 *);
extern void DCStoreRange(void *, u32);
extern s32 DVDGetDriveStatus(void);
extern void render_claim_black_clear_color(void);
extern s32 av_frame_wait_draw_done(void);
extern void av_frame_show_buffer(void);
extern void av_frame_begin(void);
extern s32 OSGetResetSwitchState(void);
extern void PADRead(void *);
extern void LGRead(void *);
extern void (*av_frame_set_timeout_callback(void (*)(void)))(void);
extern void OSResetSystem(int, u32, int);
s32 disc_error_is_wide_char(u8 *str);
void disc_error_check(void);
void disc_error_set_poll_callback(void (*callback)(void));
void disc_error_check_reset(void);
void disc_error_set_skip_callback(s32 (*callback)(void));

#if VERSION == VERSION_JPN
char *discCoverOpenEnglish[2] = {
    "The Disc Cover is open.",
    "If you continue to play the game, please close the Disc Cover.",
};

char *insertDiscEnglish[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *wrongDiscEnglish[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *discReadErrorEnglish[5] = {
    "The Game Disc could not be read.",
    "",
    "Please read",
    "the Nintendo GameCube Instruction Booklet",
    "for more information.",
};

char *discFatalErrorEnglish[6] = {
    "An error has occurred.",
    "",
    "Press the POWER Button to turn off",
    "the Nintendo GameCube.",
    "",
    "Follow the instructions in the Instruction Booklet.",
};

char *readingDiscEnglish[1] = {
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
char *discCoverOpenEnglish[3] = {
    "The Disc Cover is open.",
    "If you want to continue the game,",
    "please close the Disc Cover.",
};

char *insertDiscEnglish[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *wrongDiscEnglish[2] = {
    "Please insert",
    "the F-ZERO GX Game Disc.",
};

char *discReadErrorEnglish[5] = {
    "The Game Disc could not be read.",
    "",
    "Please read",
    "the Nintendo GameCube Instruction Booklet",
    "for more information.",
};

char *discFatalErrorEnglish[5] = {
    "An error has occurred.",
    "",
    "Turn the power off and refer to",
    "the Nintendo GameCube Instruction Booklet",
    "for further instructions.",
};

char *readingDiscEnglish[1] = {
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
StringGroup discMessagesEnglish[6] = {
    {discCoverOpenEnglish, 2},
    {insertDiscEnglish, 2},
    {wrongDiscEnglish, 2},
    {discReadErrorEnglish, 5},
    {discFatalErrorEnglish, 6},
    {readingDiscEnglish, 1},
};
#else
StringGroup discMessagesEnglish[6] = {
    {discCoverOpenEnglish, 3},
    {insertDiscEnglish, 2},
    {wrongDiscEnglish, 2},
    {discReadErrorEnglish, 5},
    {discFatalErrorEnglish, 5},
    {readingDiscEnglish, 1},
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
    FontGlyph *glyph = game_disc_font_glyphs;
    s32 i;

    for (i = 0; i < disc_font_glyph_count; i++, glyph++) {
        if (glyph->code == code) {
            return glyph;
        }
    }
    return NULL;
}

#if VERSION == VERSION_PAL
#include "game/game_main.h"

/* Adds the glyphs of one string that the cache does not hold yet. */
static inline void CacheText(u8 *text) {
    s32 count;
    FontGlyph *glyph;
    s32 i;
    u8 *start;
    u32 code;
    u32 width;

    count = disc_font_glyph_count;
    while (*text != 0) {
        start = text;
        if (disc_error_is_wide_char(text)) {
            code = BE16(*(u16 *)text);
            text += 2;
        } else {
            code = *text;
            text++;
        }
        if (code == 32) continue;
        glyph = game_disc_font_glyphs;
        for (i = 0; i < count; i++, glyph++) {
            if (glyph->code == code) break;
        }
        if (i < count) continue;
        glyph->code = code;
        glyph->image = OSAllocFromArenaLo(0x120, 32);
        OSGetFontTexel((char *)start, glyph->image, 0, 6, (s32 *)&width);
        DCStoreRange(glyph->image, 0x120);
        glyph->width = width;
        count++;
    }
    disc_font_glyph_count = count;
}

/* Builds the glyph cache from the messages of all five languages. */
static void InitFontCache(void) {
    StringGroup *group;
    void *font;
    void *font_load_buffer;
    uintptr_t arena;
    s32 groupIndex;
    u32 language;
    char **strings;
    s32 stringIndex;

    arena = (uintptr_t)OSGetArenaHi();
    font = OSAllocFromArenaHi(0x10120, 32);
    font_load_buffer = OSAllocFromArenaHi(0x3000, 32);
    OSLoadFont((OSFontHeader *)font, font_load_buffer);
    for (language = LANGUAGE_ENGLISH; language <= LANGUAGE_ITALIAN; language++) {
        switch (language) {
        case LANGUAGE_ENGLISH:
            disc_message_groups = discMessagesEnglish;
            disc_message_group_count = 6;
            break;
        case LANGUAGE_GERMAN:
            disc_message_groups = discMessagesGerman;
            disc_message_group_count = 6;
            break;
        case LANGUAGE_FRENCH:
            disc_message_groups = discMessagesFrench;
            disc_message_group_count = 6;
            break;
        case LANGUAGE_SPANISH:
            disc_message_groups = discMessagesSpanish;
            disc_message_group_count = 6;
            break;
        case LANGUAGE_ITALIAN:
            disc_message_groups = discMessagesItalian;
            disc_message_group_count = 6;
            break;
        }
        group = disc_message_groups;
        for (groupIndex = 0; groupIndex < (s32)disc_message_group_count; groupIndex++, group++) {
            strings = group->lines;
            for (stringIndex = 0; stringIndex < group->numStrings; stringIndex++, strings++) {
                CacheText((u8 *)*strings);
            }
        }
    }
    OSSetArenaHi((void *)arena);
}
#endif

void disc_error_setup_draw(void) {
    GXColor color = {0, 255, 0, 255};
    struct Mtx44Struct mtx;

    gxutil_set_vtx_desc_direct(8704);
    gx_cache_set_num_chans(0);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tev_op(0, 0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_color_in(0, 15, 2, 8, 4);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 1, 4, 2);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
    GXSetTevColor(1, color);
    gx_cache_set_z_mode(1, 7, 0);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    gxutil_set_fog(0.0f, 100.0f, 0);
    gx_cache_set_cull_mode(2);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);
    C_MTXOrtho(&mtx, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    gx_cache_set_projection(&mtx, 1);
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

void disc_error_draw_string(f32 x, f32 y, f32 z, u8 *str) {
    GXTexObj obj;
    FontGlyph *glyph;
    u32 code;
    f32 nz;
    f32 y2;
    f32 x2;

    nz = -z;
    while (*str != 0) {
        if (disc_error_is_wide_char(str)) {
            code = BE16(*(u16 *)str);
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
        gx_cache_load_tex_obj(&obj, 0);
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

    render_claim_black_clear_color();
    switch (main_language) {
    case LANGUAGE_ENGLISH:
        disc_message_groups = discMessagesEnglish;
        disc_message_group_count = 6;
        break;
    case LANGUAGE_GERMAN:
        disc_message_groups = discMessagesGerman;
        disc_message_group_count = 6;
        break;
    case LANGUAGE_FRENCH:
        disc_message_groups = discMessagesFrench;
        disc_message_group_count = 6;
        break;
    case LANGUAGE_SPANISH:
        disc_message_groups = discMessagesSpanish;
        disc_message_group_count = 6;
        break;
    case LANGUAGE_ITALIAN:
        disc_message_groups = discMessagesItalian;
        disc_message_group_count = 6;
        break;
    }
    if (msg >= 0) {
        disc_error_setup_draw();
        group = &disc_message_groups[msg];
        for (i = 0; i < group->numStrings; i++) {
            s32 width = get_text_width((u8 *)group->lines[i]);
            f32 x = 320.0 - 0.5 * width;
            f32 y = 240.0 - 0.5 * (24.0 * group->numStrings) + 24.0 * i;

            disc_error_draw_string(x, y, 10.0f, (u8 *)group->lines[i]);
        }
    }
    av_frame_wait_draw_done();
    av_frame_show_buffer();
    av_frame_begin();
}

s32 disc_error_is_wide_char(u8 *str) {
    if (OSGetFontEncode() == 1 && (*str & 0x80)) {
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
        if (disc_error_is_wide_char(str)) {
            code = BE16(*(u16 *)str);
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
s32 disc_error_is_wide_char(u8 *str) {
    return ((*str >> 7) & 0x1);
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
            code = BE16(*(u16 *)str);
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

void disc_read_done_callback(s32 result, DVDFileInfo *fileInfo) {
    if (result == -1) { return; }
    disc_read_busy = 0;
}

s32 disc_read_sync(DVDFileInfo *fileInfo, void *buffer, s32 length, s32 offset) {
    disc_read_busy = 1;
    DVDReadAsyncPrio(fileInfo, buffer, length, offset, disc_read_done_callback, 2);
    while ((s8)disc_read_busy != 0) {
        disc_error_check();
    }
    return fileInfo->length;
}

#if VERSION != VERSION_PAL
/* Builds the glyph cache for every string group. Written as a static helper:
 * its locals are inline-scope objects, which coalesce the allocation results
 * the way retail does (as plain locals of disc_error_init they leave two copies). */
static inline void InitFontCache(void) {
    void *font_load_buffer;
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
    uintptr_t arena;

    if (OSGetFontEncode() == 1) {
        disc_message_groups = VERSION_SELECT(discMessagesEnglish, discMessagesEnglish, discMessagesJapanese);
        disc_message_group_count = 6;
    } else {
        disc_message_groups = discMessagesEnglish;
        disc_message_group_count = 6;
    }
    arena = (uintptr_t)OSGetArenaHi();
    if (OSGetFontEncode() == 1) {
        font = OSAllocFromArenaHi(0x90EE4, 32);
        font_load_buffer = OSAllocFromArenaHi(0x4D000, 32);
    } else {
        font = OSAllocFromArenaHi(0x10120, 32);
        font_load_buffer = OSAllocFromArenaHi(0x3000, 32);
    }
    OSLoadFont((OSFontHeader *)font, font_load_buffer);
    group = disc_message_groups;
    for (groupIndex = 0; groupIndex < (s32)disc_message_group_count; groupIndex++, group++) {
        strings = group->lines;
        for (stringIndex = 0; stringIndex < group->numStrings; stringIndex++, strings++) {
            text = (u8 *)*strings;
            count = disc_font_glyph_count;
            while ((code = *text) != 0) {
                start = text;
                if (code & 0x80) {
                    code = BE16(*(u16 *)text);
                    text += 2;
                } else {
                    text++;
                }
                if (code == 32) continue;
                glyph = game_disc_font_glyphs;
                for (i = 0; i < count; i++, glyph++) {
                    if (glyph->code == code) break;
                }
                if (i < count) continue;
                glyph->code = code;
                glyph->image = OSAllocFromArenaLo(0x120, 32);
                OSGetFontTexel((char *)start, glyph->image, 0, 6, (s32 *)&width);
                DCStoreRange(glyph->image, 0x120);
                glyph->width = width;
                count++;
            }
            disc_font_glyph_count = count;
        }
    }
    OSSetArenaHi((void *)arena);
    disc_error_set_poll_callback(disc_error_check_reset);
    disc_error_set_skip_callback(0);
}
#endif

void disc_error_init(void) {
#if VERSION == VERSION_PAL
    disc_message_groups = discMessagesEnglish;
    disc_message_group_count = 6;
#endif
    InitFontCache();
#if VERSION == VERSION_PAL
    disc_error_set_poll_callback(disc_error_check_reset);
    disc_error_set_skip_callback(0);
#endif
}

#if VERSION != VERSION_PAL
static inline void show_message(s32 msg) {
    StringGroup *group;
    s32 i;

    render_claim_black_clear_color();
    if (msg >= 0) {
        disc_error_setup_draw();
        group = &disc_message_groups[msg];
        for (i = 0; i < group->numStrings; i++) {
            disc_error_draw_string(320.0 - 0.5 * get_text_width((u8 *)group->lines[i]),
                        240.0 - 0.5 * (24.0 * group->numStrings) + 24.0 * i,
                        10.0f, (u8 *)group->lines[i]);
        }
    }
    av_frame_wait_draw_done();
    av_frame_show_buffer();
    av_frame_begin();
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

void disc_error_check(void) {
    s32 status;
    s32 shown;
    s32 msg;

    if (disc_error_skip_callback != NULL && disc_error_skip_callback() != 0) {
        return;
    }
    msg = -1;
    shown = 0;
    do {
        status = DVDGetDriveStatus();
        if (status != -1) {
#if VERSION != VERSION_JPN
            disc_error_in_poll_callback = 1;
#endif
            disc_error_poll_callback();
#if VERSION != VERSION_JPN
            disc_error_in_poll_callback = 0;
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
                if (disc_error_begin_callback != NULL) {
                    disc_error_begin_callback();
                }
                shown = 1;
            }
            show_message(msg);
        }
    } while (!is_done(status, shown));
    if (shown && disc_error_end_callback != NULL) {
        disc_error_end_callback();
    }
}

void (*disc_error_set_begin_callback(void (*value)(void)))(void) {
    void (*old_value)(void) = disc_error_begin_callback;
    disc_error_begin_callback = value;
    return old_value;
}

void (*disc_error_set_end_callback(void (*callback)(void)))(void) {
    void (*previous)(void) = disc_error_end_callback;
    disc_error_end_callback = callback;
    return previous;
}

void disc_error_set_poll_callback(void (*callback)(void)) {
    disc_error_poll_callback = callback;
}

void disc_error_check_reset(void) {
    RecC pads[4];
    Rec8 wheels[4];
    RecC *p;
    u32 j;
    u32 i;
    u32 n;
    f64 d;

    PADRead(pads);
    LGRead(wheels);

    p = pads;
    for (j = 0; j < 4; j++) {
        if (wheels[j].err != -1) {
            p[j].button = wheels[j].button;
            p[j].err = 0;
        }
    }
    for (j = 0; j < 4; j++) {
        if (p[j].err == -3) {
            p[j].button = 0;
        }
    }

    if (disc_error_reset_pressed == 1 && OSGetResetSwitchState() == 0) {
        disc_error_reset_hold_frames = 255;
    }
    if (OSGetResetSwitchState() != 0) {
        disc_error_reset_pressed = 1;
    }

    d = disc_error_reset_hold_frames;
    if (d > 30.0) {
        VIWaitForRetrace();
        VISetBlack(1);
        av_frame_set_timeout_callback(0);
        av_frame_wait_draw_done();
        av_frame_show_buffer();
        OSResetSystem(0, 0, 0);
    }

    n = 0;
    for (i = 4; i != 0; i--) {
        if ((p->button & 0x1600) == 0x1600) {
            disc_error_reset_hold_frames++;
            break;
        }
        p++;
        n++;
    }
    if (n == 4) {
        disc_error_reset_hold_frames = 0;
    }
}

void disc_error_set_skip_callback(s32 (*callback)(void)) {
    disc_error_skip_callback = callback;
}

#if VERSION != VERSION_JPN
int disc_error_is_in_poll_callback(void) {
    return disc_error_in_poll_callback;
}
#endif
