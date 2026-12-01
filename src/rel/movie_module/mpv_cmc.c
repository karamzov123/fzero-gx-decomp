#include "types.h"

typedef struct MPVMCContext MPVMCContext;
typedef void (*MPVMCFunction)(MPVMCContext *context);

struct MPVMCContext {
    MPVMCFunction functions[4];
    u8 pad_10[0x34];
};

typedef struct MPVOutputBlock {
    u8 *destination;
    s32 stride;
} MPVOutputBlock;

typedef struct MPVOutputBlocks {
    s32 count;
    MPVOutputBlock blocks[6];
} MPVOutputBlocks;

typedef struct MPVContext {
    u8 pad_000[0xCC];
    MPVMCContext mc;
    u8 pad_110[0x10];
    MPVOutputBlocks output_blocks;
    MPVOutputBlocks secondary_output_blocks;
    u8 pad_188[8];
    s32 conditions[16];
    u8 pad_1D0[0x80];
    s16 stride_250;
    s16 stride_252;
    u8 pad_254[0xCC0 - 0x254];
    u8 secondary_output[0x600];
} MPVContext;

void fn_12_2013C(MPVMCContext *context);
void fn_12_E0C8(MPVMCFunction functions[4]);

/* fzgx:begin fn_12_8AEC */
void fn_12_8AEC(MPVContext *context) {
    s32 count;

    if (context->conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    context->secondary_output_blocks.count = count;
    context->output_blocks.count = count;
}
/* fzgx:end fn_12_8AEC */

/* fzgx:begin fn_12_8B0C */
void fn_12_8B0C(MPVContext *context) {
    MPVOutputBlocks *output = &context->output_blocks;
    MPVOutputBlock *blocks = output->blocks;
    s32 count;
    s32 stride_250;
    s32 stride_252;

    if (context->conditions[5] == 0) {
        count = -1;
    } else {
        count = 4;
    }
    output->count = count;
    stride_250 = context->stride_250;
    blocks[0].stride = stride_250;
    blocks[1].stride = stride_250;
    stride_252 = context->stride_252;
    blocks[2].stride = stride_252;
    blocks[3].stride = stride_252;
    blocks[4].stride = stride_252;
    blocks[5].stride = stride_252;
}
/* fzgx:end fn_12_8B0C */

/* fzgx:begin fn_12_8B4C */
void fn_12_8B4C(MPVContext *context) {
    u8 *destination;
    MPVOutputBlocks *output;
    MPVOutputBlock *blocks;
    s32 count;
    s32 i;

    fn_12_E0C8(context->mc.functions);
    fn_12_2013C(&context->mc);
    output = &context->secondary_output_blocks;
    blocks = output->blocks;
    destination = context->secondary_output;
    if (context->conditions[5] == 0) {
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
/* fzgx:end fn_12_8B4C */
