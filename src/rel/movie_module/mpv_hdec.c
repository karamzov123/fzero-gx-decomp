#include "types.h"
#include "byte_order.h"
#include "sofdec/mpv_tables.h"
#include "msl/string.h"
#include "sofdec/mpv.h"
#include "sofdec/sj.h"
#include "sofdec/mpv_context.h"

extern void mpvdec_ResetDcPredictors(MPVContext *context);
extern void mpvdec_ResetMotionInfo(MPVMotionInfo *motion);
extern void SJ_SplitChunk(const SJCK *chunk, s32 size, SJCK *head, SJCK *tail);
extern u8 *mpv_find_start_code_fwd(u8 *data, s32 size, u32 mask);
extern int mpv_classify_start_code(const u8 *data);
extern void mpvhdec_DecSlice();

extern int atoi(const char *str);
#include "sofdec/mpv.h"
extern s32 MPVABDEC_IntraBlock(MPVContext *context, MPVCodingBlock *block);
extern s32 MPVABDEC_IntraBlockDc11(MPVContext *context, MPVCodingBlock *block);
extern s32 MPVABDEC_NintraBlock(MPVContext *context, MPVCodingBlock *block);
void *memcpy(void *destination, const void *source, unsigned long size);
extern int mpvhdec_ParseSeqUserData(MPVContext *context, const u8 *data, int length);
extern s32 MPVCDEC_IntraBlocks(MPVContext *context);
extern s32 fn_12_72F4(MPVContext *context);
extern void MPVVLC_IndexToCoord(MPVContext *context, s32 index, MPVBlockOffsets *offsets, MPVPlaneSet *planes);
extern void MPVVLC_GetMacroblockOffset(MPVContext *context, s32 index, MPVBlockOffsets *offsets, MPVPlaneSet *planes);
extern void MPVVLC_SetEndFrame(MPVContext *context, s32 count);
extern void MPVUMC_CopyIntraBlocks(MPVContext *context, s32 count);
extern void MPVUMC_ReconstructI(MPVContext *context);
extern void MPVUMC_ReconstructP(MPVContext *context);
extern void MPVUMC_ReconstructB(MPVContext *context);
extern void MPVUMC_ReconstructSkipped(MPVContext *context);
extern void fn_12_77F4(MPVContext *context, s32 index, MPVBlockOffsets *offsets, MPVPlaneSet *planes);
extern void fn_12_7870(MPVContext *context, s32 index, MPVBlockOffsets *offsets, MPVPlaneSet *planes);
extern void fn_12_78C0(MPVContext *context, s32 count);
extern void fn_12_7940(MPVContext *context, s32 count);
extern void fn_12_86B8(MPVContext *context);
extern void fn_12_873C(MPVContext *context);
extern void fn_12_879C(MPVContext *context);
extern void fn_12_87FC(MPVContext *context);
extern void fn_12_89D4(MPVContext *context);
extern void fn_12_8A10(MPVContext *context);
extern void mpvdec_DecodeDMacroblocks(MPVContext *context, SJ *stream);
extern void mpvdec_DecodeBMacroblocks(MPVContext *context, SJ *stream);
extern void mpvdec_DecodePMacroblocks(MPVContext *context, SJ *stream);
extern void mpvdec_DecodeIMacroblocks(MPVContext *context, SJ *stream);
extern void UTY_MemcpyD(u32 *dst, u32 *src, u32 size);
extern void UTY_MemsetD(u32 *dst, u32 value, u32 count);

static void (*const mpvhdec_tbl_768[5])(MPVContext *, SJ *) = {
    0, mpvdec_DecodeIMacroblocks, mpvdec_DecodePMacroblocks, mpvdec_DecodeBMacroblocks, mpvdec_DecodeDMacroblocks
};
static void (*const mpvhdec_tbl_77C[2][5])(MPVContext *, s32) = {
    { 0, 0, MPVUMC_CopyIntraBlocks, MPVVLC_SetEndFrame, 0 },
    { 0, 0, fn_12_7940, fn_12_78C0, 0 }
};
static const MPVOffsetFunction mpvhdec_tbl_7A4[2] = {
    MPVVLC_GetMacroblockOffset, fn_12_7870
};
static const MPVOffsetFunction mpvhdec_tbl_7AC[2] = {
    MPVVLC_IndexToCoord, fn_12_77F4
};
static void (*const mpvhdec_tbl_7B4[2][2][5])(MPVContext *) = {
    {
        { 0, MPVUMC_ReconstructSkipped, MPVUMC_ReconstructSkipped, MPVUMC_ReconstructSkipped, MPVUMC_ReconstructSkipped },
        { 0, fn_12_8A10, fn_12_8A10, fn_12_89D4, fn_12_8A10 }
    },
    {
        { 0, MPVUMC_ReconstructSkipped, MPVUMC_ReconstructSkipped, MPVUMC_ReconstructSkipped, MPVUMC_ReconstructSkipped },
        { 0, fn_12_89D4, fn_12_89D4, fn_12_89D4, fn_12_89D4 }
    }
};
static void (*const mpvhdec_tbl_804[2][5])(MPVContext *) = {
    { 0, 0, MPVUMC_ReconstructB, MPVUMC_ReconstructB, 0 },
    { 0, 0, fn_12_87FC, fn_12_879C, 0 }
};
static void (*const mpvhdec_tbl_82C[2][5])(MPVContext *) = {
    { 0, 0, 0, MPVUMC_ReconstructP, 0 },
    { 0, 0, 0, fn_12_873C, 0 }
};
static void (*const mpvhdec_tbl_854[2][5])(MPVContext *) = {
    { 0, 0, 0, MPVUMC_ReconstructI, 0 },
    { 0, 0, 0, fn_12_86B8, 0 }
};
extern SJ *SJMEM_Create(void *data, s32 size);
int MPVHDEC_DecHeader(void *handle, SJ *stream);
extern int MPVM2V_DecHeader(void *context, void *stream);
extern int mpvhdec_ReadUserData(MPVContext *context, const u8 *data, int length);
extern s32 mpvhdec_DecPicHeader(MPVContext *context, SJ *stream);
extern s32 mpvhdec_DecGscSj(MPVContext *context, SJ *stream);
extern int mpvhdec_DecSeqHeader(MPVContext *context, SJ *stream);

/* mpvhdec_DecSlice (shape from the CC0 MK Deception decomp, mpv_hdec.c) */
void mpvhdec_DecSlice(context, stream)
MPVContext *context;
SJ *stream;
{
    SJCK remainder;
    u32 bits;
    u32 next_bits;
    int bit_offset;
    const u32 *words;
    u32 first_bits;
    u32 second_word;
    u32 value;
    int consumed;

    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->header_chunk);
    words = (const u32 *)((uintptr_t)context->header_chunk.data & ~3);
    bit_offset = (context->header_chunk.data - (const u8 *)words) * 8;
    first_bits = BE32(words[0]);
    second_word = BE32(words[1]);
    words += 2;
    first_bits <<= bit_offset;
    if (bit_offset >= 32) {
        bit_offset -= 32;
        first_bits = second_word << bit_offset;
        second_word = BE32(*words++);
    }
    if (bit_offset != 0) {
        bits = second_word << bit_offset;
        value = first_bits | (second_word >> (32 - bit_offset));
    } else {
        value = first_bits;
        bits = second_word;
    }
    next_bits = BE32(*words++);

    context->macroblock_index = ((value & 0xFF) - 1) * context->condition_state.picture.macroblocks_per_row - 1;

    if (bit_offset >= 27) {
        bit_offset -= 27;
        if (bit_offset != 0) {
            bits |= next_bits >> (5 - bit_offset);
            context->quantizer_scale = bits >> 27;
            bits = next_bits << bit_offset;
        } else {
            context->quantizer_scale = bits >> 27;
            bits = next_bits;
        }
        next_bits = BE32(*words++);
    } else {
        context->quantizer_scale = bits >> 27;
        bits <<= 5;
        bit_offset += 5;
    }
    mpvdec_ResetMotionInfo(&context->forward_motion);
    mpvdec_ResetMotionInfo(&context->backward_motion);
    mpvdec_ResetDcPredictors(context);

    for (;;) {
        if ((bits >> 31) == 0) {
            bit_offset++;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                words++;
            }
            break;
        }
        bit_offset += 9;
        if (bit_offset >= 32) {
            bit_offset -= 32;
            bits = next_bits << bit_offset;
            next_bits = BE32(*words++);
        } else {
            bits <<= 9;
        }
        consumed = ((const u8 *)(words - 2) + ((bit_offset + 7) >> 3)) - context->header_chunk.data;
        if (context->header_chunk.len <= consumed) {
            return;
        }
    }

    context->header_bit_offset = bit_offset & 7;
    consumed = ((const u8 *)(words - 2) + ((bit_offset - context->header_bit_offset + 7) >> 3)) - context->header_chunk.data;
    SJ_SplitChunk(&context->header_chunk, consumed, &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    context->decode_macroblock(context, stream);
}

int MPV_MoveChunk(SJ *stream, int channel, int size) {
    SJCK chunk;
    int source_channel = channel;
    channel = channel == 0;
    stream->interface->get_chunk(stream, source_channel, size, &chunk);
    stream->interface->put_chunk(stream, channel, &chunk);
    return chunk.len;
}

static inline int C2C8_MPV_MoveChunk(SJ *stream, int channel, int size) {
    SJCK chunk;
    int source_channel = channel;
    channel = channel == 0;
    stream->interface->get_chunk(stream, source_channel,
                                                                             size, &chunk);
    stream->interface->put_chunk(stream, channel,
                                                                             &chunk);
    return chunk.len;
}

static inline int mpvhdec_ReadDelimSj(SJ *stream) {
    SJCK chunk;
    SJCK remainder;
    const u8 *delimiter;
    int delimiter_type;
    for (;;) {
        stream->interface->get_chunk(
            stream, 1, 0x7FFFFFFF, &chunk);
        if (chunk.len < 4) {
            stream->interface->unget_chunk(stream, 1,
                                                                                         &chunk);
            return 0;
        }
        delimiter = mpv_find_start_code_fwd(chunk.data, chunk.len, -1);
        if (delimiter != 0) {
            break;
        }
        SJ_SplitChunk(&chunk, chunk.len - 3, &chunk, &remainder);
        stream->interface->put_chunk(stream, 0, &chunk);
        stream->interface->unget_chunk(stream, 1,
                                                                                     &remainder);
    }
    delimiter_type = mpv_classify_start_code(delimiter);
    SJ_SplitChunk(&chunk, delimiter - chunk.data, &chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &chunk);
    stream->interface->unget_chunk(stream, 1,
                                                                                 &remainder);
    return delimiter_type;
}

static inline int mpvhdec_DetectDecoderMode(MPVContext *context, const u8 *data, int length) {
    const u8 *delimiter;
    int delimiter_type;
    if (context->field_12D4 != 0) {
        return context->field_12D4;
    }
    delimiter = mpv_find_start_code_fwd((u8 *)data, length, 0x40);
    if (delimiter == 0) {
        return context->field_12D4;
    }
    delimiter += 4;
    delimiter = mpv_find_start_code_fwd((u8 *)delimiter, length - (delimiter - data), -1);
    if (delimiter == 0) {
        return context->field_12D4;
    }
    delimiter_type = mpv_classify_start_code(delimiter);
    if (delimiter_type & 0x10) {
        context->field_12D4 = 2;
    } else if (delimiter_type != 0) {
        context->field_12D4 = 1;
    }
    return context->field_12D4;
}

static inline int mpvhdec_SeekPictureData(MPVContext *context, SJ *stream, int wanted_mask) {
    int condition;
    int error;
    int delimiter_type;
    condition =
        context->condition_state.conditions[1];
    if (context->field_12C0 != 0) {
        context->field_12C0 = 0;
        context->field_12C4++;
        context->error_info.decoded_count++;
        if (condition == 0) {
            return -2;
        }
        context->error_info.skipped_count++;
    }
    if (condition == 0) {
        error = -2;
    } else {
        error = -3;
    }
    for (;;) {
        delimiter_type = mpvhdec_ReadDelimSj(stream);
        if (delimiter_type == 0) {
            break;
        }
        if ((delimiter_type & wanted_mask) != 0) {
            error = 0;
            break;
        }
        if (C2C8_MPV_MoveChunk(stream, 1, 4) != 4) {
            break;
        }
    }
    return error;
}

int MPVHDEC_DecPicture(MPVContext *context, SJ *stream) {
    int error;

    context->field_12F4 =
        context->condition_state.conditions[7];
    for (;;) {
        SJCK chunk;

        error = mpvhdec_SeekPictureData((MPVContext *)context, stream, -1);
        if (error != 0) {
            return MPV_ReportError(context, error);
        }
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &chunk);
        stream->interface->unget_chunk(stream, 1, &chunk);
        if (chunk.len >= 4 && (mpv_classify_start_code(chunk.data) & 1) != 0) {
            mpvhdec_DecSlice(context, stream);
        } else {
            return 0;
        }
    }
}

int MPV_GoNextDelimSj(SJ *stream) {
    SJCK chunk;
    SJCK remainder;
    const u8 *delimiter;
    int delimiter_type;
    for (;;) {
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &chunk);
        if (chunk.len < 4) {
            stream->interface->unget_chunk(stream, 1, &chunk);
            delimiter_type = 0;
            break;
        }
        delimiter = ((const unsigned char *)mpv_find_start_code_fwd( (u8 *)(const unsigned char *)(chunk.data), chunk.len, -1));
        if (delimiter == 0) {
            SJ_SplitChunk( &chunk, chunk.len - 3, &chunk, &remainder);
            stream->interface->put_chunk(stream, 0, &chunk);
            stream->interface->unget_chunk(stream, 1, &remainder);
            continue;
        }
        delimiter_type = ((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(delimiter)));
        SJ_SplitChunk( &chunk, delimiter - chunk.data, &chunk, &remainder);
        stream->interface->put_chunk(stream, 0, &chunk);
        stream->interface->unget_chunk(stream, 1, &remainder);
        break;
    }
    return delimiter_type;
}

int mpvhdec_ParseSeqUserData(MPVContext *context, const u8 *data, int length) {
    const u8 *current;
    int offset;
    int result;
    result = 0;
    offset = 0;
    while (offset < length - 4) {
        current = data + offset;
        if (strncmp((const char *)(current += 4), "IDCPREC", 7) == 0) {
            if (atoi((const char *)current + 0x10) == 0) {
                context->field_12E4 = 0;
            } else {
                context->field_12E4 = 3;
            }
        }
        if (strncmp((const char *)current, "STCCODE", 7) == 0) {
            context->stc_code_0 = atoi((const char *)current + 0x10);
            context->stc_code_1 = atoi((const char *)current + 0x18);
            context->stc_code_2 = atoi((const char *)current + 0x20);
        }
        if (((int)mpv_classify_start_code( (const u8 *)(const unsigned char *)(current))) != 0) {
            break;
        }
        offset++;
    }
    if (context->field_12E4 == 0) {
        context->decode_intra_block = MPVABDEC_IntraBlock;
        context->y_dc_size = lbl_12_bss_6918;
        context->chroma_dc_size = lbl_12_bss_6914;
    } else {
        context->decode_intra_block = MPVABDEC_IntraBlockDc11;
        context->y_dc_size = lbl_12_bss_6910;
        context->chroma_dc_size = lbl_12_bss_690C;
    }
    if (context->stc_code_0 == 8) {
        result = -1;
    } else {
        if (context->field_12E4 == 0) {
            context->decode_intra_block = MPVABDEC_IntraBlock;
        } else {
            context->decode_intra_block = MPVABDEC_IntraBlockDc11;
        }
        context->decode_nonintra_block = MPVABDEC_NintraBlock;
    }
    return result;
}

int mpvhdec_ReadUserData(MPVContext *context, const u8 *data, int length) {
    int delimiter_result;
    int sequence_result;
    int index;
    s32 copy_size; /* A long, as the size parameter of get_chunk: retail keeps this copy. */
    SJ *user_sj;
    SJCK first;
    SJCK second;
    int picture_copy_size;
    int delimiter_offset;
    sequence_result = 0;
    delimiter_result = 0;
    delimiter_offset = 4;
    index = context->user_data_index;
    while (delimiter_offset < length - 3) {
        if ((int)mpv_classify_start_code(data + delimiter_offset) != 0) {
            break;
        }
        delimiter_offset++;
    }
    if (delimiter_offset == length - 3) {
        delimiter_result = -1;
    }
    copy_size = delimiter_offset;
    if (index == 1) {
        sequence_result = mpvhdec_ParseSeqUserData( (MPVContext *)(MPVContext *)(context), data, delimiter_offset);
    }
    user_sj = ((index)[context->user_streams]).stream;
    if (user_sj != 0) {
        (user_sj->interface)->get_chunk(
            user_sj, 0, copy_size, &first);
        memcpy(first.data, data, first.len);
        (user_sj->interface)->put_chunk(user_sj, 1,
                                                                                  &first);
        if (first.len < copy_size) {
            (user_sj->interface)->get_chunk(
                user_sj, 0, copy_size - first.len, &second);
            memcpy(second.data, data + first.len,
                   second.len);
            (user_sj->interface)->put_chunk(user_sj, 1,
                                                                                      &second);
        }
        if (((index)[context->user_streams]).callback !=
            0) {
            ((index)[context->user_streams]).callback(
                ((index)[context->user_streams])
                    .callback_argument,
                index);
        }
    }
    if (index == 3 &&
        context->picture_user.buffer != 0) {
        picture_copy_size =
            context->picture_user.capacity;
        if (copy_size < picture_copy_size) {
            picture_copy_size = copy_size;
        }
        context->picture_user.size = picture_copy_size;
        memcpy((context->picture_user.buffer), data,
               context->picture_user.size);
    }
    if (sequence_result != 0) {
        return sequence_result;
    }
    return delimiter_result;
}

/* read N bits (N < 32) from the cached big-endian bit window */
#define GET_BITS(n, dst)                                        \
    if (shift >= 32 - (n)) {                                    \
        shift -= 32 - (n);                                      \
        if (shift != 0) {                                       \
            current |= next >> ((n) - shift);                   \
            dst = (u32)current >> (32 - (n));                   \
            current = next << shift;                            \
        } else {                                                \
            dst = (u32)current >> (32 - (n));                   \
            current = next;                                     \
        }                                                       \
        next = BE32(*p++);                                            \
    } else {                                                    \
        dst = (u32)current >> (32 - (n));                       \
        current <<= (n);                                        \
        shift += (n);                                           \
    }

#define SKIP_BIT()                                              \
    if (shift == 31) {                                          \
        current = next;                                         \
        next = BE32(*p++);                                            \
        shift = 0;                                              \
    } else {                                                    \
        current <<= 1;                                          \
        shift++;                                                \
    }

s32 mpvhdec_DecPicHeader(MPVContext *ctx, SJ *movie) {
    SJCK result;
    u32 word;
    s32 shift;
    u32 next;
    u32 current;
    u32 cur;
    u32 *p;
    u32 value;
    s32 type;
    s32 f_code;
    s32 ne;
    s32 mode;

    ctx->user_data_index = 3;
    movie->interface->get_chunk(movie, 1, 0x7fffffff, &ctx->header_chunk);
    p = (u32 *)((uintptr_t)ctx->header_chunk.data & ~3);
    shift = ((u8 *)ctx->header_chunk.data - (u8 *)p) * 8;
    word = BE32(p[1]);
    p += 2;
    if (shift >= 32) { word = BE32(*p++); shift -= 32; }
    cur = word;
    if (shift != 0) cur = word << shift;
    next = BE32(*p++);
    current = cur;

    GET_BITS(10, ctx->condition_state.picture.temporal_reference)
    GET_BITS(3, value)
    ctx->condition_state.picture.picture_type = value;
    GET_BITS(16, ctx->vbv_delay)

    type = ctx->condition_state.picture.picture_type;
    if (type == 2 || type == 3) {
        ctx->forward_motion.full_pel = current >> 31;
        SKIP_BIT()
        GET_BITS(3, f_code)
        ctx->forward_motion.r_size = --f_code;
        ctx->forward_motion.shift = 27 - f_code;
        ctx->forward_motion.limit = 1 << f_code;
    }
    if (type == 3) {
        ctx->backward_motion.full_pel = current >> 31;
        SKIP_BIT()
        GET_BITS(3, f_code)
        ctx->backward_motion.r_size = --f_code;
        ctx->backward_motion.shift = 27 - f_code;
        ctx->backward_motion.limit = 1 << f_code;
    }

    ne = ctx->condition_state.conditions[6] != 3;
    mode = ctx->condition_state.conditions[4];
    ctx->decode_macroblock = mpvhdec_tbl_768[type];
    ctx->skip_macroblocks = mpvhdec_tbl_77C[ne][type];
    ctx->decode_intra_blocks = MPVCDEC_IntraBlocks;
    ctx->decode_nonintra_blocks = fn_12_72F4;
    ctx->motion_intra = mpvhdec_tbl_7B4[mode][ne][type];
    ctx->motion_backward = mpvhdec_tbl_82C[ne][type];
    ctx->motion_forward = mpvhdec_tbl_804[ne][type];
    ctx->motion_bidirect = mpvhdec_tbl_854[ne][type];
    ctx->motion_skipped = ctx->motion_forward;

    /* skip extra information: 1-bit flag followed by an 8-bit byte */
    for (;;) {
        if ((current >> 31) == 0) {
            shift++;
            if (shift >= 32) {
                shift -= 32;
                p++;
            }
            break;
        }
        shift += 9;
        if (shift >= 32) {
            shift -= 32;
            current = next << shift;
            next = BE32(*p++);
        } else {
            current <<= 9;
        }
        if (ctx->header_chunk.len <= (s32)(((u8 *)(p - 2) + ((shift + 7) >> 3)) - ctx->header_chunk.data)) {
            return -3;
        }
    }

    ctx->header_bit_offset = shift & 7;
    SJ_SplitChunk(&ctx->header_chunk, ((u8 *)(p - 2) + ((shift - ctx->header_bit_offset + 7) >> 3)) - ctx->header_chunk.data, &ctx->header_chunk, &result);
    movie->interface->put_chunk(movie, 0, &ctx->header_chunk);
    movie->interface->unget_chunk(movie, 1, &result);
    return 0;
}

/* mpvhdec_DecGscSj: the group-of-pictures header (time code and link flags). */
/* mpvhdec_DecGscSj: the group-of-pictures header (time code and link flags). */
s32 mpvhdec_DecGscSj(MPVContext *context, SJ *stream) {
    SJCK remainder;
    u32 next_bits;
    u32 bits;
    u32 word;
    s32 bit_offset;
    u32 value;
    const u32 *words;

    context->user_data_index = 2;
    context->condition_state.picture.group_count++;
    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->header_chunk);
    words = (const u32 *)((uintptr_t)context->header_chunk.data & ~3);
    word = BE32(words[1]);
    bit_offset = (context->header_chunk.data - (u8 *)words) << 3;
    words += 2;
    if (bit_offset >= 32) {
        word = BE32(*words++);
        bit_offset -= 32;
    }
    if (bit_offset != 0) {
        word <<= bit_offset;
    }
    next_bits = BE32(*words++);
    bits = word;

    if (bit_offset >= 7) {
        bit_offset -= 7;
        if (bit_offset != 0) {
            bits |= next_bits >> (25 - bit_offset);
            value = bits >> 7;
            bits = next_bits << bit_offset;
        } else {
            value = bits >> 7;
            bits = next_bits;
        }
        next_bits = BE32(*words++);
    } else {
        value = bits >> 7;
        bits <<= 25;
        bit_offset += 25;
    }

    context->condition_state.picture.time_code_pictures = value & 0x3F;
    context->condition_state.picture.time_code_seconds = (value >> 6) & 0x3F;
    context->condition_state.picture.time_code_minutes = (value >> 13) & 0x3F;
    context->condition_state.picture.time_code_hours = (value >> 19) & 0x1F;
    context->condition_state.picture.drop_frame_flag = value >> 24;

    context->link_flag_0 = bits >> 31;
    if (bit_offset == 31) {
        bits = next_bits;
        bit_offset = 0;
        words++;
    } else {
        bits <<= 1;
        bit_offset++;
    }

    context->link_flag_1 = bits >> 31;
    if (bit_offset == 31) {
        bit_offset = 0;
        words++;
    } else {
        bit_offset++;
    }

    context->header_bit_offset = bit_offset & 7;
    SJ_SplitChunk(&context->header_chunk,
                  (const u8 *)(words - 2) + ((bit_offset - context->header_bit_offset + 7) >> 3) - context->header_chunk.data,
                  &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    return 0;
}


/* read n bits (n < 32) from the cached big-endian bit window */
#define GET_BITS(n, dst)                                        \
    if (shift >= 32 - (n)) {                                    \
        shift -= 32 - (n);                                      \
        if (shift != 0) {                                       \
            current |= next >> ((n) - shift);                   \
            dst = (u32)current >> (32 - (n));                   \
            current = next << shift;                            \
        } else {                                                \
            dst = (u32)current >> (32 - (n));                   \
            current = next;                                     \
        }                                                       \
        next = BE32(*p++);                                            \
    } else {                                                    \
        dst = (u32)current >> (32 - (n));                       \
        current <<= (n);                                        \
        shift += (n);                                           \
    }
/* read one bit */
#define GET_BIT(dst)                                            \
    dst = (u32)current >> 31;                                   \
    if (shift == 31) {                                          \
        current = next;                                         \
        next = BE32(*p++);                                            \
        shift = 0;                                              \
    } else {                                                    \
        current <<= 1;                                          \
        shift++;                                                \
    }
#define SKIP_BITS(n)                                            \
    shift += (n);                                               \
    if (shift >= 32) {                                          \
        shift -= 32;                                            \
        current = next << shift;                                \
        next = BE32(*p++);                                            \
    } else {                                                    \
        current <<= (n);                                        \
    }

int mpvhdec_DecSeqHeader(MPVContext *context, SJ *stream) {
    SJCK remainder;
    s32 width;
    s32 i;
    s32 j;
    u32 flag;
    u32 next;
    s32 shift;
    uintptr_t current;
    u32 *p;
    u32 value;
    uintptr_t word;

    context->user_data_index = 1;
    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->header_chunk);
    p = (u32 *)((uintptr_t)context->header_chunk.data & ~3);
    shift = ((u8 *)context->header_chunk.data - (u8 *)p) * 8;
    word = BE32(p[1]);
    p += 2;
    if (shift >= 32) {
        word = BE32(*p++);
        shift -= 32;
    }
    if (shift != 0) {
        word <<= shift;
    }
    next = BE32(*p++);
    current = word;

    GET_BITS(12, context->condition_state.picture.width)
    GET_BITS(12, context->condition_state.picture.height)
    GET_BITS(4, context->aspect_ratio)
    GET_BITS(4, value)
    context->condition_state.picture.frame_rate_code = value;
    GET_BITS(18, context->bit_rate)
    SKIP_BITS(1)
    GET_BITS(10, context->vbv_buffer_units)
    GET_BIT(context->constrained_parameters)
    GET_BIT(flag)
    if (flag != 0) {
        for (i = 0; i < 64; i++) {
            GET_BITS(8, value)
            context->intra_quant_matrix[lbl_12_bss_4E00[i]] = value;
        }
    } else {
        UTY_MemcpyD((u32 *)context->intra_quant_matrix, (u32 *)lbl_12_bss_4DC0, 16);
    }
    GET_BIT(flag)
    if (flag != 0) {
        for (j = 0; j < 64; j++) {
            GET_BITS(8, value)
            context->nonintra_quant_matrix[lbl_12_bss_4E00[j]] = value;
        }
    } else {
        UTY_MemsetD((u32 *)context->nonintra_quant_matrix, 0x10101010, 16);
    }

    context->condition_state.picture.macroblocks_per_row = (context->condition_state.picture.width + 15) >> 4;
    context->condition_state.picture.macroblock_rows = (context->condition_state.picture.height + 15) >> 4;
    context->last_macroblock_index = context->condition_state.picture.macroblock_rows * context->condition_state.picture.macroblocks_per_row - 1;
    /* the bit-window words are dead here and are reused below: next as the table index, current/word as the
     * cursor and end of the 0x654 macroblock_positions entries, j/i as the two counters (retail's register
     * assignment follows that reuse) */
    width = context->condition_state.picture.macroblocks_per_row;
    next = context->condition_state.conditions[6] != 3;
    if (width * context->condition_state.picture.macroblock_rows < 0x654) {
        current = (uintptr_t)context->macroblock_positions;
        word = current + 0xca8;
        j = 0;
        i = 0;
        while (current < word) {
            if (i >= width) {
                i = 0;
                j++;
            }
            ((u8 *)current)[0] = j;
            ((u8 *)current)[1] = i;
            current += 2;
            i++;
        }
        context->get_offsets = mpvhdec_tbl_7A4[next];
    } else {
        context->get_offsets = mpvhdec_tbl_7AC[next];
    }

    context->header_bit_offset = shift & 7;
    SJ_SplitChunk( &context->header_chunk, ((const u8 *)(p - 2) + ((shift - context->header_bit_offset + 7) >> 3)) - context->header_chunk.data, &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    return 0;
}

s32 MPVHDEC_DecHeaderMem(void *arg0, SJCK *args, s32 *result) {
    s32 status;
    s32 elapsed;
    SJ *movie;

    movie = SJMEM_Create(args->data, args->len);
    if (movie == 0) {
        return -1;
    }
    status = MPVHDEC_DecHeader(arg0, movie);
    elapsed = movie->interface->get_num_data(movie, 1);
    *result = args->len - elapsed;
    movie->interface->destroy(movie);
    return status;
}

static inline int C2C8_MPV_GoNextDelimSj(SJ *stream) {
    SJCK chunk;
    SJCK remainder;
    const u8 *delimiter;
    int delimiter_type;
    for (;;) {
        stream->interface->get_chunk(
            stream, 1, 0x7FFFFFFF, &chunk);
        if (chunk.len < 4) {
            stream->interface->unget_chunk(stream, 1,
                                                                                         &chunk);
            delimiter_type = 0;
            break;
        }
        delimiter = mpv_find_start_code_fwd(chunk.data, chunk.len, -1);
        if (delimiter == 0) {
            SJ_SplitChunk(&chunk, chunk.len - 3, &chunk, &remainder);
            stream->interface->put_chunk(stream, 0,
                                                                                     &chunk);
            stream->interface->unget_chunk(
                stream, 1, &remainder);
            continue;
        }
        delimiter_type = mpv_classify_start_code(delimiter);
        SJ_SplitChunk(&chunk, delimiter - chunk.data, &chunk, &remainder);
        stream->interface->put_chunk(stream, 0, &chunk);
        stream->interface->unget_chunk(stream, 1,
                                                                                     &remainder);
        break;
    }
    return delimiter_type;
}

static inline void mpvhdec_ConsumeDelim(MPVContext *context, SJ *stream) {
    SJCK remainder;
    s32 bits;
    u32 *p;
    u32 initial;
    s32 cnt;
    u8 *cursor;
    stream->interface->get_chunk(
        stream, 1, 0x7FFFFFFF, &context->header_chunk);
    p = (u32 *)((uintptr_t)context->header_chunk.data & ~3);
    initial = BE32(p[1]);
    bits = ((u8 *)context->header_chunk.data - (u8 *)p) * 8;
    p += 2;
    if (bits >= 32) {
        bits -= 32;
        initial = BE32(*p++);
    }
    if (bits) {
        initial <<= bits;
    }
    context->header_bit_offset = bits & 7;
    cnt = (bits - context->header_bit_offset + 7) >> 3;
    cursor = (u8 *)(p - 1) + cnt;
    SJ_SplitChunk(&context->header_chunk, cursor - context->header_chunk.data, &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    C2C8_MPV_GoNextDelimSj(stream);
}

static inline void mpvhdec_ConsumeUserData(MPVContext *context, SJ *stream) {
    SJCK remainder;
    s32 bits;
    u32 *p;
    u32 initial;
    s32 cnt;
    u8 *cursor;
    stream->interface->get_chunk(
        stream, 1, 0x7FFFFFFF, &context->header_chunk);
    p = (u32 *)((uintptr_t)context->header_chunk.data & ~3);
    initial = BE32(p[1]);
    bits = ((u8 *)context->header_chunk.data - (u8 *)p) * 8;
    p += 2;
    if (bits >= 32) {
        bits -= 32;
        initial = BE32(*p++);
    }
    if (bits) {
        initial <<= bits;
    }
    mpvhdec_ReadUserData((MPVContext *)context, context->header_chunk.data,
               context->header_chunk.len);
    context->header_bit_offset = bits & 7;
    cnt = (bits - context->header_bit_offset + 7) >> 3;
    cursor = (u8 *)(p - 1) + cnt;
    SJ_SplitChunk(&context->header_chunk, cursor - context->header_chunk.data, &context->header_chunk, &remainder);
    stream->interface->put_chunk(stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1, &remainder);
    C2C8_MPV_GoNextDelimSj(stream);
}

int MPVHDEC_DecHeader(void *handle, SJ *stream) {
    MPVContext *context = handle;
    SJCK initial_chunk;
    SJCK chunk;
    const u8 *chunk_data;
    int chunk_len;
    int delimiter_type;
    int error;
    if (MPV_CheckHandle(context) != 0) {
        return MPV_ReportError(0, 0xFF03020C);
    }
    context->picture_user.size = 0;
    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF,
                                                                             &initial_chunk);
    stream->interface->unget_chunk(stream, 1,
                                                                                 &initial_chunk);
    chunk_data = initial_chunk.data;
    chunk_len = initial_chunk.len;
    if (mpvhdec_DetectDecoderMode(context, chunk_data, chunk_len) == 2) {
        return MPVM2V_DecHeader(context, stream);
    }
    for (;;) {
        error = mpvhdec_SeekPictureData(context, stream, -1);
        if (error != 0) {
            return MPV_ReportError(context, error);
        }
        stream->interface->get_chunk(
            stream, 1, 0x7FFFFFFF, &chunk);
        stream->interface->unget_chunk(stream, 1,
                                                                                     &chunk);
        delimiter_type =
            chunk.len < 4 ? 0 : mpv_classify_start_code(chunk.data);
        if (delimiter_type == 0 || (delimiter_type & 3) != 0) {
            break;
        }
        switch (delimiter_type) {
        case 0x40:
            mpvhdec_DecSeqHeader(context, stream);
            break;
        case 8:
            mpvhdec_DecGscSj(context, stream);
            break;
        case 4:
            mpvhdec_DecPicHeader(context, stream);
            break;
        case 0x10:
            mpvhdec_ConsumeDelim(context, stream);
            break;
        case 0x20:
            mpvhdec_ConsumeUserData(context, stream);
            break;
        }
    }
    return error;
}

/* MPV_GetPicUsr */
void MPV_GetPicUsr(MPVContext *context, void **buffer, s32 *size) {
    if (buffer != 0) {
        *buffer = context->picture_user.buffer;
    }
    if (size != 0) {
        *size = context->picture_user.size;
    }
}

/* MPV_SetPicUsrBuf */
void MPV_SetPicUsrBuf(MPVContext *context, void *buffer, s32 capacity) {
    context->picture_user.buffer = buffer;
    context->picture_user.capacity = capacity;
    context->picture_user.size = 0;
}

/* MPV_SetUsrSj */
void MPV_SetUsrSj(MPVContext *context, s32 index, SJ *stream, void (*callback)(void *argument, s32 index), void *argument) {
    MPVUserStream *user_stream = &context->user_streams[index];
    user_stream->stream = stream;
    user_stream->callback = callback;
    user_stream->callback_argument = argument;
}
