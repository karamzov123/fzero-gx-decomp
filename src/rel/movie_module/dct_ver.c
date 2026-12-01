#include "types.h"

const char lbl_12_rodata_5B8[] = "\nCRI DCT/GC Ver.1.803 Build:May  9 2003 15:17:44\n\0"
                                 "Append: MW2407 GC05Sep2002Patch3\n";

const char *lbl_12_bss_BA0;

/* fzgx:begin fn_12_4E14 */
const char *fn_12_4E14(void) {
    lbl_12_bss_BA0 = lbl_12_rodata_5B8;
    return lbl_12_bss_BA0;
}
/* fzgx:end fn_12_4E14 */
