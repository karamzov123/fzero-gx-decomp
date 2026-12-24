/* MSL C locale.c (Metrowerks runtime library).
 * The game never calls setlocale, so the linker strips it. Its "C" stays in
 * the string pool of the file, after "." and "" of __lconv. */
#include "msl/locale.h"
#include "msl/string.h"
#include "types.h"

#define CHAR_MAX 127

#define LC_FIRST 0
#define LC_LAST 5



/* __lconv */
struct lconv __lconv = {
    ".", "", "", "", "", "", "", "", "",
    CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
    "",
    CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
};

char *setlocale(int category, const char *locale) {
    if (!locale || !strcmp(locale, "C") || !strcmp(locale, "")) {
        if (category >= LC_FIRST && category <= LC_LAST) {
            return "C";
        }
    }
    return NULL;
}
