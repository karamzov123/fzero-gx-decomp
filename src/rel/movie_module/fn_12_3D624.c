#include "types.h"

/* CFT_Ycc420plnToArgb8888Init in CRI's library: the last function of cftyp422_ppc.c. It is a unit of its own here
 * because the two whole-assembly converters before it (fn_12_3CB74, fn_12_3D144) are assembly units. Data objects,
 * their order and -inline auto,deferred follow the CC0 MK Deception decomp (cftyp422_ppc.c: CFT_version, CFT_dummy,
 * y__r, cb_g, cb_b, cr_g, cr_r); deferred inlining emits .bss in reverse. The loop follows the CC0 Shadow the
 * Hedgehog decomp (src/CRI/cftcnv.c, fn_80409D20). */

static const char cft_version_string[] = "\nCRI CFT/GC Ver.1.29 Build:May  9 2003 15:17:25\n";

/* CFT_version, and a zero word */
const char *lbl_12_data_E98[2] = { cft_version_string, 0 };

const char *lbl_12_bss_1E080;                             /* CFT_dummy */
f32 lbl_12_bss_1DC80[256] __attribute__((aligned(32))); /* y__r */
f32 lbl_12_bss_1D880[256];                                /* cb_g */
f32 lbl_12_bss_1D480[256];                                /* cb_b */
f32 lbl_12_bss_1D080[256];                                /* cr_g */
f32 lbl_12_bss_1CC80[256];  /* cr_r */

/* Builds the five tables of the static YCbCr to RGB conversion, one entry per byte value. */
void fn_12_3D624(void) {
    s32 i;
    f32 *y;
    f32 *cb_g;
    f32 *cb_b;
    f32 *cr_r;
    f32 *cr_g;
    s32 level;
    f32 luma;

    lbl_12_bss_1E080 = lbl_12_data_E98[0];
    y = lbl_12_bss_1DC80;
    cb_g = lbl_12_bss_1D880;
    cb_b = lbl_12_bss_1D480;
    cr_r = lbl_12_bss_1CC80;
    cr_g = lbl_12_bss_1D080;
    for (i = 0; i < 256; i++, y++, cb_g++, cb_b++, cr_r++, cr_g++) {
        level = i - 16;
        luma = 1.164f * (f32)level;
        level = i - 128;
        *y = luma;
        *cb_g = -0.392f * (f32)level;
        *cb_b = 2.017f * (f32)level;
        *cr_r = 1.596f * (f32)level;
        *cr_g = -0.813f * (f32)level;
    }
}

/* WARNING: compiler-diff device, not original code: stands in for the earlier functions of cftyp422_ppc.c, whose
 * literals come first in the shared pool; without it 30 words differ (pool offsets). It goes away when this function
 * joins that file, which needs fn_12_3CB74 and fn_12_3D144 as kernels in it. */
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_primer(volatile f32 *p, s32 n) { /* volatile: retain literal-pool primer stores. */
    p[0] = 0.5f;
    p[0] = 2.017f;
    p[0] = -0.392f;
    p[0] = 0.0f;
    p[0] = -0.813f;
    p[0] = 1.596f;
    p[0] = 1.164f;
    p[0] = 127.0f;
    p[0] = 278.696f;
    p[0] = 255.0f;
    p[0] = (f32)n;
}
#pragma section code_type ".text"
