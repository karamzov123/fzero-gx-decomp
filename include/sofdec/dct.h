#ifndef SOFDEC_DCT_H
#define SOFDEC_DCT_H

#include "sofdec/mpv_context.h"
#include "types.h"

/* rel/movie_module/dct_ac.c */
void DCT_AcInit(void);
void DCT_AcIdctDouble(const double *input, double *output);
/* rel/movie_module/dct_fsri.c */
void DCT_FsriInit(void);
void DCT_FsriInitScaleTbl(float scale_table[64]);
void DCT_FsriClearParams(DctFsriParams *params);
void DCT_FsriSetGqr(void);
void DCT_FsriIdctAll(DctFsriParams *params);
void DCT_FsriIdctCbp(DctFsriParams *params);
void DCT_FsriInitScanTbl(const signed char source[64], signed char destination[64]);
/* rel/movie_module/dct_ver.c */
const char *DCT_GetVersion(void);

#endif
