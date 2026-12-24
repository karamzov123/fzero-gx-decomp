#ifndef SOFDEC_MPVABDEC_H
#define SOFDEC_MPVABDEC_H

#include "types.h"
#include "sofdec/mpv_context.h"

s32 MPVABDEC_NintraBlock(MPVContext* ctx, MPVCodingBlock* block);
s32 MPVABDEC_IntraBlock(MPVContext* ctx, MPVCodingBlock* block);
s32 MPVABDEC_IntraBlockDc11(MPVContext* ctx, MPVCodingBlock* block);

#endif
