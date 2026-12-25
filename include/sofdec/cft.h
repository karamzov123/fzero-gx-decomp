#ifndef SOFDEC_CFT_H
#define SOFDEC_CFT_H

#include "types.h"
#include "rel/main_rel/bg_for.h"

typedef unsigned char CFTConvTable[256];
typedef float CFTMtx3D[3][3];

/* rel/movie_module/cftyp422_ppc.c */
void CFT_Ycc420plnToArgb8888Init(void);

/* rel/movie_module/cftcoladj.c */
void CFT_BuildColorAdjTables(CFTConvTable luma, CFTConvTable chroma_u, CFTConvTable chroma_v);
void CFT_InvertMtx3D(CFTMtx3D matrix, CFTMtx3D inverse);

/* rel/movie_module/cftcoladj.c */
void CFT_Mat3Mul(CFTMtx3D a, CFTMtx3D b, CFTMtx3D out);

#endif
