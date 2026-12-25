#ifndef GAME_LANGUAGE_H
#define GAME_LANGUAGE_H

#include "version.h"

/* Values of main_language and of the language fields copied from it. */
enum {
    LANGUAGE_ENGLISH,
    LANGUAGE_GERMAN,
    LANGUAGE_FRENCH,
    LANGUAGE_SPANISH,
    LANGUAGE_ITALIAN,
    LANGUAGE_JAPANESE,
};

/* The German, French, Spanish and Italian columns of a text table: only the PAL release fills them. */
#if VERSION == VERSION_PAL
#define EUROPEAN_TEXT(de, fr, es, it) de, fr, es, it
#else
#define EUROPEAN_TEXT(de, fr, es, it) "", "", "", ""
#endif

#endif
