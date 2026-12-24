#ifndef SOFDEC_MPV_H
#define SOFDEC_MPV_H

#include "types.h"
#include "sofdec/sj.h"

extern s8 *mpvvlc_y_dcsiz; /* mpvvlc_y_dcsiz */
extern s8 *mpvvlc_c_dcsiz; /* mpvvlc_c_dcsiz */
extern s8 *mpvvlc2_y_dcsiz; /* mpvvlc2_y_dcsiz */
extern s8 *mpvvlc2_c_dcsiz; /* mpvvlc2_c_dcsiz */

int MPV_MoveChunk(SJ* stream, int channel, int size);
int MPV_GoNextDelimSj(SJ* stream);

#endif
