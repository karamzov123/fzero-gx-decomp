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

/* An image number in this release. Japan lacks one image in each of the groups 0x86.., 0x94.. and 0xA1.., so the
 * numbers after it are one lower there. Use it only for those later numbers. */
#define IMAGE_ID(id) VERSION_SELECT(id, id, (id) - 1)

#endif
