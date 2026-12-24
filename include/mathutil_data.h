#ifndef MATHUTIL_DATA_H
#define MATHUTIL_DATA_H

#include "mathutil_lc.h"

/* The mathutil block (MathutilData, 0x1C0 bytes LCAlloc'd by avsystem.c), as C code reaches it: through this
   pointer (SMB1's `mathutilData` variable). Matrix A, the current matrix every mathutil call works on, is
   av_system_mathutil_data->mtxA; the inline kernels in mathutil_mtxA_*.h address the same block at LC_BASE. */
extern MathutilData *av_system_mathutil_data;

#endif
