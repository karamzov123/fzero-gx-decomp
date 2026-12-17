#ifndef SOFDEC_MPV_H
#define SOFDEC_MPV_H

#include "types.h"
#include "sofdec/sj.h"

extern s8 *lbl_12_bss_6918; /* mpvvlc_y_dcsiz */
extern s8 *lbl_12_bss_6914; /* mpvvlc_c_dcsiz */
extern s8 *lbl_12_bss_6910; /* mpvvlc2_y_dcsiz */
extern s8 *lbl_12_bss_690C; /* mpvvlc2_c_dcsiz */

int MPV_MoveChunk(SJ* stream, int channel, int size);
int MPV_GoNextDelimSj(SJ* stream);

#endif
