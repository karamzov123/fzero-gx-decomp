#ifndef SOFDEC_MPV_TABLES_H
#define SOFDEC_MPV_TABLES_H

#include "types.h"

/* The run/level code tables mpv_vlc.c builds (names from the CC0 MK Deception decomp). */
extern const u32 *lbl_12_bss_68F0; /* mpvvlc_run_level_8 */
extern const s16 *lbl_12_bss_68F4; /* mpvvlc_run_level_4 */
extern const s16 *lbl_12_bss_68F8; /* mpvvlc_run_level_2 */
extern const s16 *lbl_12_bss_68FC; /* mpvvlc_run_level_1 */
extern const s16 *lbl_12_bss_6900; /* mpvvlc_run_level_0a */
extern const s16 *lbl_12_bss_6904; /* mpvvlc_run_level_0b */
extern const s16 *lbl_12_bss_6908; /* mpvvlc_run_level_0c */

/* mpv_bdec.c: the default intra quantizer matrix and the zigzag scan, both in the DCT's order. */
extern u8 lbl_12_bss_4DC0[64];
extern s8 lbl_12_bss_4E00[64];

#endif
