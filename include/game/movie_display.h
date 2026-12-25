#ifndef GAME_MOVIE_DISPLAY_H
#define GAME_MOVIE_DISPLAY_H

/* How the movie module shows the next movie (defined and cleared in main_rel's _prolog.c). The module that asks for
   a movie fills it; movie.c copies it when the movie starts. Hand-owned. */
#include "types.h"

/* MovieDisplay.skip_mask, MovieDisplay.skipped */
#define MOVIE_SKIP_A 0x1
#define MOVIE_SKIP_B 0x2
#define MOVIE_SKIP_START 0x4

/* MovieDisplay.kind */
enum {
    MOVIE_KIND_MOVIE,
    MOVIE_KIND_CREDITS,      /* the lines of the credits tests */
    MOVIE_KIND_STAFF_ROLL    /* the story movies in a small window beside the staff roll */
};

typedef struct MovieDisplay {
    /* +0x00 */ s8 language;   /* subtitle language, -1 for none */
    /* +0x01 */ s8 furigana;
    /* +0x02 */ s8 background;
    /* +0x03 */ s8 kind;
    /* +0x04 */ s16 width;
    /* +0x06 */ s16 height;
    /* +0x08 */ s16 x;
    /* +0x0A */ s16 y;
    /* +0x0C */ f32 scale_x;
    /* +0x10 */ f32 scale_y;
    /* +0x14 */ s8 skip_mask;  /* which buttons end the movie: MOVIE_SKIP_* */
    /* +0x15 */ s8 opening;    /* title.c: position in the attract loop, kept between movies */
    /* +0x16 */ s8 logo;
    /* +0x17 */ s8 pad_port;   /* -1: any port */
    /* +0x18 */ s16 volume;    /* -1: the default */
    /* +0x1C */ s32 skipped;   /* written by movie.c: the skip_mask bit that ended the movie, 0 if it played out */
} MovieDisplay;

extern MovieDisplay movie_display;
extern char movie_script_commands[31][64];     /* _prolog.c: movie playlist / script commands */
extern const char *movie_ending_codes[41]; /* _prolog.c: ending movie file name stems */

#endif
