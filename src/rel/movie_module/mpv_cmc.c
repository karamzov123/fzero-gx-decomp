#include "types.h"
#include "sofdec/mpv_context.h"

void fn_12_2013C(MPVMCContext *context);
void fn_12_E0C8(MPVMCFunction functions[4]);

void fn_12_8AEC(MPVContext *context) {
    s32 count;

    if (context->condition_state.conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    context->secondary_output_blocks.count = count;
    context->output_blocks.count = count;
}

void fn_12_8B0C(MPVContext *context) {
    MPVOutputBlocks *output = &context->output_blocks;
    MPVOutputBlock *blocks = output->blocks;
    s32 count;
    s32 stride_250;
    s32 stride_252;

    if (context->condition_state.conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    output->count = count;
    stride_250 = context->frame_buffers.backward.chroma_stride;
    blocks[0].stride = stride_250;
    blocks[1].stride = stride_250;
    stride_252 = context->frame_buffers.backward.luma_stride;
    blocks[2].stride = stride_252;
    blocks[3].stride = stride_252;
    blocks[4].stride = stride_252;
    blocks[5].stride = stride_252;
}

void fn_12_8B4C(MPVContext *context) {
    u8 *destination;
    MPVOutputBlocks *output;
    MPVOutputBlock *blocks;
    s32 count;
    s32 i;

    fn_12_E0C8(context->mc.functions08);
    fn_12_2013C(&context->mc);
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
