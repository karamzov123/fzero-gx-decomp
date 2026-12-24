#ifndef SOFDEC_MPV_TABLES_H
#define SOFDEC_MPV_TABLES_H

#include "types.h"

/* The run/level code tables mpv_vlc.c builds (names from the CC0 MK Deception decomp). */
extern const u32 *mpvvlc_run_level_8; /* mpvvlc_run_level_8 */
extern const s16 *mpvvlc_run_level_4; /* mpvvlc_run_level_4 */
extern const s16 *mpvvlc_run_level_2; /* mpvvlc_run_level_2 */
extern const s16 *mpvvlc_run_level_1; /* mpvvlc_run_level_1 */
extern const s16 *mpvvlc_run_level_0a; /* mpvvlc_run_level_0a */
extern const s16 *mpvvlc_run_level_0b; /* mpvvlc_run_level_0b */
extern const s16 *mpvvlc_run_level_0c; /* mpvvlc_run_level_0c */

/* mpv_bdec.c: the default intra quantizer matrix and the zigzag scan, both in the DCT's order. */
extern u8 mpv_default_intra_matrix[64];
extern s8 mpv_scan_index_table[64];

#endif
