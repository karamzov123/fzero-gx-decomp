#include "types.h"

const char dct_version_string[] = "\nCRI DCT/GC Ver.1.803 Build:May  9 2003 15:17:44\n\0"
                                 "Append: MW2407 GC05Sep2002Patch3\n";

const char *dct_version_pointer;

const char *DCT_GetVersion(void) {
    dct_version_pointer = dct_version_string;
    return dct_version_pointer;
}
