#include "types.h"
#include "sofdec/mpv_context.h"

extern void MPVMC16_ClearFuncTbl(MPVMCContext *context);
extern void MPVMC08_ClearFuncTbl(MPVMCFunctionTable *table);

void MPVCMC_InitSecondaryBlocks(MPVContext *context) {
    u8 *destination;
    MPVOutputBlocks *output;
    MPVOutputBlock *blocks;
    s32 count;
    s32 i;

    MPVMC08_ClearFuncTbl(&context->mc.functions08);
    MPVMC16_ClearFuncTbl(&context->mc);
    output = &context->secondary_output_blocks;
    blocks = output->blocks;
    destination = context->prediction;
    if (context->condition_state.conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    output->count = count;
    for (i = 0; i < 6; i++) {
        blocks[i].destination = destination;
    }
    for (i = 0; i < 6; i++) {
        blocks[i].stride = 8;
    }
}

void MPVCMC_SetOutputStrides(MPVContext *context) {
    MPVOutputBlocks *output = &context->output_blocks;
    MPVOutputBlock *blocks = output->blocks;
    s32 count;
    s32 chroma_stride;
    s32 luma_stride;

    if (context->condition_state.conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    output->count = count;
    chroma_stride = context->frame_buffers.backward.chroma_stride;
    blocks[0].stride = chroma_stride;
    blocks[1].stride = chroma_stride;
    luma_stride = context->frame_buffers.backward.luma_stride;
    blocks[2].stride = luma_stride;
    blocks[3].stride = luma_stride;
    blocks[4].stride = luma_stride;
    blocks[5].stride = luma_stride;
}

void MPVCMC_SetBlockCounts(MPVContext *context) {
    s32 count;

    if (context->condition_state.conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    context->secondary_output_blocks.count = count;
    context->output_blocks.count = count;
}
