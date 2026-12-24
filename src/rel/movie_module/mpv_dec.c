#include "types.h"
#include "byte_order.h"
#include "sofdec/sj.h"
#include "sofdec/mpv_context.h"

extern void SJ_SplitChunk(const SJCK *, s32, SJCK *, SJCK *);
extern s16 *mpvvlc_mbai_b_0;
extern s16 *mpvvlc_mbai_b_1;
extern s16 *mpvvlc_b_mbtype;
extern s16 *mpvvlc_cbp;
extern int MPV_GoNextDelimSj(SJ *stream);
extern s32 mpvdec_MotionSub(MPVBitReader *state, MPVMotionInfo *motion, s32 *out, s32 *base);
extern s16 *mpvvlc_mbai_i_0;
extern s16 *mpvvlc_mbai_i_1;
extern s16 *mpvvlc_motion_0;
extern s16 *mpvvlc_motion_1;

static inline void mpvdec_CallMacroblockCallback(MPVContext *context) {
    void (*callback)(void *) = (void (*)(void *))context->condition_state.conditions[8];
    void *argument = (void *)context->condition_state.conditions[9];
    callback(argument);
}

void mpvdec_DecodeDMacroblocks(MPVContext *context, SJ *stream) {
    SJCK rest_chunk_a;
    SJCK rest_chunk_b;
    s32 sh8;
    u32 bit_window;
    u32 next_word;
    s32 sh;
    const u32 *ptr;
    u32 scratch_value;
    u32 v;
    u32 code;
    u32 t;
    s32 increment;
    u8 encoded_increment;
    s32 old;
    intptr_t n;

    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->chunk);

    ptr = (const u32 *)((uintptr_t)context->chunk.data & ~3);
    sh = ((u8 *)context->chunk.data - (u8 *)ptr) * 8;
    bit_window = BE32(ptr[0]) << sh;
    next_word = BE32(ptr[1]);
    ptr += 2;
    sh += context->chunk_bit_offset;
    if (sh >= 32) {
        sh -= 32;
        bit_window = next_word << sh;
        next_word = BE32(ptr[0]);
        ptr++;
    } else {
        bit_window <<= context->chunk_bit_offset;
    }

    for (;;) {
        v = bit_window >> 9;
        if (sh > 9) {
            v |= next_word >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = context->macroblock_index;
        /* Stuffing and escape codes retry without testing the start delimiter. */
        for (;;) {
            code = bit_window >> 20;
            if (sh > 20) {
                code |= next_word >> (52 - sh);
            }
            if ((code >> 8) == 0) {
                t = mpvvlc_mbai_i_0[code];
            } else {
                t = mpvvlc_mbai_i_1[code >> 6];
            }
            scratch_value = t & 0xF;
            sh += scratch_value;
            if (sh >= 32) {
                sh -= 32;
                bit_window = next_word << sh;
                next_word = BE32(ptr[0]);
                ptr++;
            } else {
                bit_window <<= scratch_value;
            }
            encoded_increment = (t >> 2) & 0xFF;
            increment = encoded_increment >> 2;
            if (increment == 0x22) {
                continue;
            }
            if (increment == 0x23) {
                context->macroblock_index += 0x21;
                continue;
            }
            break;
        }
        if (increment == 0x24) {
            scratch_value = -2;
        } else {
            context->macroblock_index += increment;
            context->macroblock_type = t >> 10;
            if (context->macroblock_index > context->last_macroblock_index) {
                scratch_value = -2;
            } else {
                scratch_value = context->macroblock_index - old;
            }
        }
        scratch_value = scratch_value + 0x10000;
        if ((u32)scratch_value == 0xFFFE) {
            break;
        }
        context->bit_reader.bits = bit_window;
        context->bit_reader.next_bits = next_word;
        context->bit_reader.bit_offset = sh;
        context->bit_reader.words = ptr;
        context->decode_intra_blocks(context);
        context->reconstruct_intra(context);
        if (--context->callback_countdown <= 0) {
            context->callback_countdown = context->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(context);
        }
        bit_window = context->bit_reader.bits;
        next_word = context->bit_reader.next_bits;
        sh = context->bit_reader.bit_offset;
        ptr = context->bit_reader.words;
        /* This variant reads one continuation bit after each decoded block. */
        scratch_value = bit_window >> 31;
        if (sh == 31) {
            bit_window = next_word;
            next_word = BE32(*ptr++);
            sh = 0;
        } else {
            bit_window <<= 1;
            sh++;
        }
        if (scratch_value != 1) {
            break;
        }
        sh8 = sh & 7;
        n = (uintptr_t)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (uintptr_t)context->chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (context->chunk.len - n > 0x800) {
            continue;
        }
        SJ_SplitChunk(&context->chunk, (s32)n, &context->chunk, &rest_chunk_a);
        stream->interface->put_chunk(stream, 0, &context->chunk);
        stream->interface->unget_chunk(stream, 1, &rest_chunk_a);
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->chunk);
        ptr = (const u32 *)((uintptr_t)context->chunk.data & ~3);
        sh = ((u8 *)context->chunk.data - (u8 *)ptr) * 8;
        bit_window = BE32(ptr[0]) << sh;
        next_word = BE32(ptr[1]);
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            bit_window = next_word << sh;
            next_word = BE32(ptr[0]);
            ptr++;
        } else {
            bit_window <<= sh8;
        }
    }

    context->chunk_bit_offset = sh & 7;
    /* The reader runs two words ahead of the consumed bits. */
    n = (uintptr_t)ptr - 8 + ((sh - context->chunk_bit_offset + 7) >> 3) - (uintptr_t)context->chunk.data;
    SJ_SplitChunk(&context->chunk, (s32)n, &context->chunk, &rest_chunk_b);
    stream->interface->put_chunk(stream, 0, &context->chunk);
    stream->interface->unget_chunk(stream, 1, &rest_chunk_b);
    MPV_GoNextDelimSj( stream);
}

static inline void mpvdec_InitMacroblockReader(const u8 *data, int extra_offset, const u32 **words, u32 *bits, u32 *next_bits, int *bit_offset) { *words = (const u32 *)((unsigned long)data & ~3UL);
    *bit_offset = (int)(data - (const u8 *)*words) * 8;
    *bits = BE32((*words)[0]);
    *next_bits = BE32((*words)[1]);
    *bits <<= *bit_offset;
    *words += 2;
    *bit_offset += extra_offset;
    if (*bit_offset >= 32) {
        *bit_offset -= 32;
        *bits = *next_bits << *bit_offset;
        *next_bits = BE32(*(*words)++);
    } else {
        *bits <<= extra_offset;
    }
}

void mpvdec_DecodeBMacroblocks(MPVContext *context, SJ *stream) {
    SJCK refill_remainder;
    SJCK final_remainder;
    int bit_offset;
    u32 bits;
    u32 next_bits;
    const u32 *words;
    u32 peek;
    u32 delta;
    u32 quantizer;
    int residual_offset;
    int consumed;
    int first_macroblock = 1;
    stream->interface->get_chunk(
        stream, 1, 0x7FFFFFFF, &context->chunk);
    mpvdec_InitMacroblockReader(
        context->chunk.data,
        context->chunk_bit_offset, &words, &bits, &next_bits, &bit_offset);
    for (;;) {
        int old_index;
        s16 descriptor;
        peek = bits;
        peek = peek >> 9;
        if (bit_offset > 9) {
            peek |= next_bits >> (41 - bit_offset);
        }
        if (((0) == (peek))) {
            break;
        }
        old_index = context->macroblock_index;
        for (;;) {
            int descriptor;
            u8 code_length;
            u8 encoded_increment;
            int increment;
            peek = bits >> 21;
            if (bit_offset > 21) {
                peek |= next_bits >> (53 - bit_offset);
            }
            if ((peek >> 7) == 0) {
                descriptor = mpvvlc_mbai_b_0[peek];
            } else {
                descriptor = mpvvlc_mbai_b_1[peek >> 6];
            }
            code_length = descriptor & 0xF;
            bit_offset += code_length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = BE32(*words++);
            } else {
                bits <<= code_length;
            }
            encoded_increment = (u32)descriptor >> 2;
            increment = encoded_increment >> 2;
            if (increment == 34) {
                continue;
            }
            if (increment == 35) {
                context->macroblock_index += 33;
                continue;
            }
            if (increment == 36) {
                delta = (u32)-2;
            } else {
                context->macroblock_index += increment;
                context->macroblock_type = (u32)descriptor >> 10;
                if (context->macroblock_index >
                    context->last_macroblock_index) {
                    delta = (u32)-2;
                } else {
                    delta = context->macroblock_index - old_index;
                }
            }
            break;
        }
        if (delta == (u32)-2) {
            break;
        }
        if (!first_macroblock && delta > 1) {
            context->skip_macroblocks(context, delta);
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if ((context->macroblock_type & 0x20) == 0) {
            int descriptor;
            u8 length;
            peek = bits >> 26;
            if (bit_offset > 26) {
                peek |= next_bits >> (58 - bit_offset);
            }
            descriptor = mpvvlc_b_mbtype[peek];
            context->macroblock_type = (u32)descriptor >> 8;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = BE32(*words++);
            } else {
                bits <<= length;
            }
        }
        if ((context->macroblock_type & 0x10) != 0) {
            if (bit_offset >= 27) {
                bit_offset -= 27;
                if (bit_offset != 0) {
                    bits |= next_bits >> (5 - bit_offset);
                    quantizer = bits >> 27;
                    bits = next_bits << bit_offset;
                } else {
                    quantizer = bits >> 27;
                    bits = next_bits;
                }
                next_bits = BE32(*words++);
            } else {
                quantizer = bits >> 27;
                bits <<= 5;
                bit_offset += 5;
            }
            context->quantizer_scale = quantizer;
        }
        if ((context->macroblock_type & 8) != 0) {
            int horizontal_result;
            int vertical_result;
            context->bit_reader.bits = bits;
            context->bit_reader.next_bits = next_bits;
            context->bit_reader.bit_offset =
                bit_offset;
            context->bit_reader.words = words;
            horizontal_result =
                mpvdec_MotionSub( &context->bit_reader, &context->forward_motion,
                           &context->forward_motion.horizontal,
                           &context->forward_motion.previous_horizontal);
            vertical_result = mpvdec_MotionSub( &context->bit_reader, &context->forward_motion,
                &context->forward_motion.vertical,
                &context->forward_motion.previous_vertical);
            bits = context->bit_reader.bits;
            next_bits = context->bit_reader.next_bits;
            bit_offset =
                context->bit_reader.bit_offset;
            words = context->bit_reader.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        }
        if ((context->macroblock_type & 4) != 0) {
            int horizontal_result;
            int vertical_result;
            context->bit_reader.bits = bits;
            context->bit_reader.next_bits = next_bits;
            context->bit_reader.bit_offset =
                bit_offset;
            context->bit_reader.words = words;
            horizontal_result =
                mpvdec_MotionSub( &context->bit_reader, &context->backward_motion,
                           &context->backward_motion.horizontal,
                           &context->backward_motion.previous_horizontal);
            vertical_result = mpvdec_MotionSub( &context->bit_reader, &context->backward_motion,
                &context->backward_motion.vertical,
                &context->backward_motion.previous_vertical);
            bits = context->bit_reader.bits;
            next_bits = context->bit_reader.next_bits;
            bit_offset =
                context->bit_reader.bit_offset;
            words = context->bit_reader.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        }
        if ((context->macroblock_type & 2) != 0) {
            s16 descriptor;
            u8 length;
            peek = bits >> 23;
            if (bit_offset > 23) {
                peek |= next_bits >> (55 - bit_offset);
            }
            descriptor = mpvvlc_cbp[peek];
            context->cbp_mask = ((u32)(u16)descriptor << 16) & 0xFFF00000;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = BE32(*words++);
            } else {
                bits <<= length;
            }
        } else {
            context->cbp_mask = 0;
        }
        context->bit_reader.bits = bits;
        context->bit_reader.next_bits = next_bits;
        context->bit_reader.bit_offset = bit_offset;
        context->bit_reader.words = words;
        if ((context->macroblock_type & 1) != 0) {
            context->decode_intra_blocks(context);
            context->reconstruct_intra(context);
            context->forward_motion.previous_horizontal = 0;
            context->forward_motion.previous_vertical = 0;
            context->forward_motion.horizontal =
                0;
            context->forward_motion.vertical = 0;
            context->backward_motion.previous_horizontal = 0;
            context->backward_motion.previous_vertical = 0;
            context->backward_motion.horizontal =
                0;
            context->backward_motion.vertical = 0;
        } else {
            void (**motion_modes)(MPVContext *) =
                &context->reconstruct_skipped;
            context->reconstruct_skipped =
                motion_modes[(context->macroblock_type & 0xC) >> 2];
            if (context->cbp_mask != 0) {
                context->decode_nonintra_blocks(context);
            }
            context->reconstruct_skipped(context);
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if (--context->callback_countdown <= 0) {
            context->callback_countdown =
                context->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(context);
        }
        bits = context->bit_reader.bits;
        next_bits = context->bit_reader.next_bits;
        bit_offset = context->bit_reader.bit_offset;
        words = context->bit_reader.words;
        residual_offset = ((7) & (bit_offset));
        consumed = ((const u8 *)(words - 2) + ((bit_offset - residual_offset + 7) >> 3)) -
                   (const u8 *)context->chunk.data;
        if (context->chunk.len - consumed <=
            0x800) {
            SJ_SplitChunk( &context->chunk, consumed, &context->chunk, &refill_remainder);
            stream->interface->put_chunk(
                stream, 0, &context->chunk);
            stream->interface->unget_chunk(
                stream, 1, &refill_remainder);
            stream->interface->get_chunk(
                stream, 1, 0x7FFFFFFF, &context->chunk);
            mpvdec_InitMacroblockReader(
                context->chunk.data,
                residual_offset, &words, &bits, &next_bits, &bit_offset);
        }
        first_macroblock = 0;
    }
    context->chunk_bit_offset = ((7) & (bit_offset));
    consumed = ((const u8 *)(words - 2) +
                ((bit_offset - context->chunk_bit_offset + 7) >> 3)) -
               (const u8 *)context->chunk.data;
    SJ_SplitChunk( &context->chunk, consumed, &context->chunk, &final_remainder);
    stream->interface->put_chunk(
        stream, 0, &context->chunk);
    stream->interface->unget_chunk(stream, 1,
                                                                                 &final_remainder);
    MPV_GoNextDelimSj( stream);
}

/* mpvdec_MotionSub, from the CC0 MK Deception reconstruction (mpv_dec.c); no pragma. */
s32 mpvdec_MotionSub(MPVBitReader *state, MPVMotionInfo *motion, s32 *out, s32 *base) {
    u32 bits = state->bits;
    s32 bit_offset = state->bit_offset;
    u32 next_bits = state->next_bits;
    const u32 *words = state->words;
    u32 peek = bits >> 21;
    s32 motion_code;
    s32 entry;
    u8 code_length;
    u32 residual;
    s32 delta;
    s32 scaled_code;
    s32 result = 0;
    s32 r_size = motion->r_size;
    s32 shift = motion->shift;

    if (bit_offset > 21) {
        peek |= next_bits >> (53 - bit_offset);
    }
    if ((peek >> 7) == 0) {
        entry = mpvvlc_motion_0[peek];
    } else {
        entry = mpvvlc_motion_1[peek >> 6];
    }

    motion_code = (s8)entry;
    if (motion_code == 0x7F) {
        result = -1;
    } else {
        code_length = (entry >> 8) & 0xFF;
        bit_offset += code_length;
        if (bit_offset >= 32) {
            bit_offset -= 32;
            bits = next_bits << bit_offset;
            next_bits = BE32(*words++);
        } else {
            bits <<= code_length;
        }

        if (motion_code == 0) {
            *out = *base;
        } else {
            if (r_size != 0) {
                s32 residual_shift = 32 - r_size;
                if (bit_offset >= residual_shift) {
                    bit_offset -= residual_shift;
                    if (bit_offset != 0) {
                        bits |= next_bits >> (r_size - bit_offset);
                        residual = bits >> residual_shift;
                        bits = next_bits << bit_offset;
                    } else {
                        residual = bits >> residual_shift;
                        bits = next_bits;
                    }
                    next_bits = BE32(*words++);
                } else {
                    residual = bits >> residual_shift;
                    bit_offset += r_size;
                    bits <<= r_size;
                }
                delta = (motion->limit - 1) - residual;
                scaled_code = (s32)((u32)motion_code << r_size);
                if (scaled_code > 0) {
                    motion_code = scaled_code - delta;
                } else {
                    motion_code = scaled_code + delta;
                }
            }
            motion_code += *base;
            *out = (s32)((u32)motion_code << shift) >> shift;
            *base = *out;
        }
        if (motion->full_pel != 0) {
            *out *= 2;
        }
    }

    state->bits = bits;
    state->next_bits = next_bits;
    state->bit_offset = bit_offset;
    state->words = words;
    return result;
}

void mpvdec_ResetDcPredictors(MPVContext *context) {
    context->dc_predictor_y = 0x400;
    context->dc_predictor_cr = 0x400;
    context->dc_predictor_cb = 0x400;
}

void mpvdec_ResetMotionInfo(MPVMotionInfo *motion) {
    motion->previous_horizontal = 0;
    motion->previous_vertical = 0;
    motion->horizontal = 0;
    motion->vertical = 0;
}

extern s16 *mpvvlc_mbai_p_0;
extern s16 *mpvvlc_mbai_p_1;
extern s16 *mpvvlc_p_mbtype;
extern int MPV_GoNextDelimSj(SJ *);

/* Decodes the macroblocks of a P picture (forward prediction only). */
void mpvdec_DecodePMacroblocks(MPVContext *context, SJ *stream) {
    SJCK refill_remainder;
    SJCK final_remainder;
    int bit_offset;
    u32 bits;
    u32 next_bits;
    const u32 *words;
    u32 peek;
    u32 delta;
    u32 quantizer;
    int residual_offset;
    int consumed;
    int first_macroblock = 1;
    stream->interface->get_chunk(
        stream, 1, 0x7FFFFFFF, &context->chunk);
    mpvdec_InitMacroblockReader(
        context->chunk.data,
        context->chunk_bit_offset, &words, &bits, &next_bits, &bit_offset);
    for (;;) {
        int old_index;
        peek = bits;
        peek = peek >> 9;
        if (bit_offset > 9) {
            peek |= next_bits >> (41 - bit_offset);
        }
        if (((0) == (peek))) {
            break;
        }
        old_index = context->macroblock_index;
        for (;;) {
            int descriptor;
            u8 code_length;
            u8 encoded_increment;
            int increment;
            peek = bits >> 21;
            if (bit_offset > 21) {
                peek |= next_bits >> (53 - bit_offset);
            }
            if ((peek >> 7) == 0) {
                descriptor = mpvvlc_mbai_p_0[peek];
            } else {
                descriptor = mpvvlc_mbai_p_1[peek >> 6];
            }
            code_length = descriptor & 0xF;
            bit_offset += code_length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = BE32(*words++);
            } else {
                bits <<= code_length;
            }
            encoded_increment = (u32)descriptor >> 2;
            increment = encoded_increment >> 2;
            if (increment == 34) {
                continue;
            }
            if (increment == 35) {
                context->macroblock_index += 33;
                continue;
            }
            if (increment == 36) {
                delta = (u32)-2;
            } else {
                context->macroblock_index += increment;
                context->macroblock_type = (u32)descriptor >> 10;
                if (context->macroblock_index >
                    context->last_macroblock_index) {
                    delta = (u32)-2;
                } else {
                    delta = context->macroblock_index - old_index;
                }
            }
            break;
        }
        if (delta == (u32)-2) {
            break;
        }
        if (!first_macroblock && delta > 1) {
            context->skip_macroblocks(context, delta);
            context->forward_motion.previous_horizontal = 0;
            context->forward_motion.previous_vertical = 0;
            context->forward_motion.horizontal =
                0;
            context->forward_motion.vertical = 0;
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if ((context->macroblock_type & 0x20) == 0) {
            int descriptor;
            u8 length;
            peek = bits >> 27;
            if (bit_offset > 27) {
                peek |= next_bits >> (59 - bit_offset);
            }
            descriptor = mpvvlc_p_mbtype[peek];
            context->macroblock_type = (u32)descriptor >> 8;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = BE32(*words++);
            } else {
                bits <<= length;
            }
        }
        if ((context->macroblock_type & 0x10) != 0) {
            if (bit_offset >= 27) {
                bit_offset -= 27;
                if (bit_offset != 0) {
                    bits |= next_bits >> (5 - bit_offset);
                    quantizer = bits >> 27;
                    bits = next_bits << bit_offset;
                } else {
                    quantizer = bits >> 27;
                    bits = next_bits;
                }
                next_bits = BE32(*words++);
            } else {
                quantizer = bits >> 27;
                bits <<= 5;
                bit_offset += 5;
            }
            context->quantizer_scale = quantizer;
        }
        if ((context->macroblock_type & 8) != 0) {
            int horizontal_result;
            int vertical_result;
            context->bit_reader.bits = bits;
            context->bit_reader.next_bits = next_bits;
            context->bit_reader.bit_offset =
                bit_offset;
            context->bit_reader.words = words;
            horizontal_result =
                mpvdec_MotionSub( &context->bit_reader, &context->forward_motion,
                           &context->forward_motion.horizontal,
                           &context->forward_motion.previous_horizontal);
            vertical_result = mpvdec_MotionSub( &context->bit_reader, &context->forward_motion,
                &context->forward_motion.vertical,
                &context->forward_motion.previous_vertical);
            bits = context->bit_reader.bits;
            next_bits = context->bit_reader.next_bits;
            bit_offset =
                context->bit_reader.bit_offset;
            words = context->bit_reader.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        } else {
            context->forward_motion.previous_horizontal = 0;
            context->forward_motion.previous_vertical = 0;
            context->forward_motion.horizontal =
                0;
            context->forward_motion.vertical = 0;
        }
        if ((context->macroblock_type & 2) != 0) {
            s16 descriptor;
            u8 length;
            peek = bits >> 23;
            if (bit_offset > 23) {
                peek |= next_bits >> (55 - bit_offset);
            }
            descriptor = mpvvlc_cbp[peek];
            context->cbp_mask = ((u32)(u16)descriptor << 16) & 0xFFF00000;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = BE32(*words++);
            } else {
                bits <<= length;
            }
        } else {
            context->cbp_mask = 0;
        }
        context->bit_reader.bits = bits;
        context->bit_reader.next_bits = next_bits;
        context->bit_reader.bit_offset = bit_offset;
        context->bit_reader.words = words;
        if ((context->macroblock_type & 1) != 0) {
            context->decode_intra_blocks(context);
            context->reconstruct_intra(context);
        } else {
            if (context->cbp_mask != 0) {
                context->decode_nonintra_blocks(context);
            }
            context->reconstruct_forward(context);
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if (--context->callback_countdown <= 0) {
            context->callback_countdown =
                context->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(context);
        }
        bits = context->bit_reader.bits;
        next_bits = context->bit_reader.next_bits;
        bit_offset = context->bit_reader.bit_offset;
        words = context->bit_reader.words;
        residual_offset = ((7) & (bit_offset));
        consumed = ((const u8 *)(words - 2) + ((bit_offset - residual_offset + 7) >> 3)) -
                   (const u8 *)context->chunk.data;
        if (context->chunk.len - consumed <=
            0x800) {
            SJ_SplitChunk( &context->chunk, consumed, &context->chunk, &refill_remainder);
            stream->interface->put_chunk(
                stream, 0, &context->chunk);
            stream->interface->unget_chunk(
                stream, 1, &refill_remainder);
            stream->interface->get_chunk(
                stream, 1, 0x7FFFFFFF, &context->chunk);
            mpvdec_InitMacroblockReader(
                context->chunk.data,
                residual_offset, &words, &bits, &next_bits, &bit_offset);
        }
        first_macroblock = 0;
    }
    context->chunk_bit_offset = ((7) & (bit_offset));
    consumed = ((const u8 *)(words - 2) +
                ((bit_offset - context->chunk_bit_offset + 7) >> 3)) -
               (const u8 *)context->chunk.data;
    SJ_SplitChunk( &context->chunk, consumed, &context->chunk, &final_remainder);
    stream->interface->put_chunk(
        stream, 0, &context->chunk);
    stream->interface->unget_chunk(stream, 1,
                                                                                 &final_remainder);
    MPV_GoNextDelimSj( stream);
}

void mpvdec_DecodeIMacroblocks(MPVContext *context, SJ *stream) {
    SJCK rest_chunk_a;
    SJCK rest_chunk_b;
    s32 sh8;
    u32 bit_window;
    u32 next_word;
    s32 sh;
    const u32 *ptr;
    u32 scratch_value;
    u32 v;
    u32 code;
    u32 t;
    s32 increment;
    u8 encoded_increment;
    s32 old;
    intptr_t n;

    stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->chunk);

    ptr = (const u32 *)((uintptr_t)context->chunk.data & ~3);
    sh = ((u8 *)context->chunk.data - (u8 *)ptr) * 8;
    bit_window = BE32(ptr[0]) << sh;
    next_word = BE32(ptr[1]);
    ptr += 2;
    sh += context->chunk_bit_offset;
    if (sh >= 32) {
        sh -= 32;
        bit_window = next_word << sh;
        next_word = BE32(ptr[0]);
        ptr++;
    } else {
        bit_window <<= context->chunk_bit_offset;
    }

    for (;;) {
        v = bit_window >> 9;
        if (sh > 9) {
            v |= next_word >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = context->macroblock_index;
        /* Stuffing and escape codes retry without testing the start delimiter. */
        for (;;) {
            code = bit_window >> 20;
            if (sh > 20) {
                code |= next_word >> (52 - sh);
            }
            if ((code >> 8) == 0) {
                t = mpvvlc_mbai_i_0[code];
            } else {
                t = mpvvlc_mbai_i_1[code >> 6];
            }
            scratch_value = t & 0xF;
            sh += scratch_value;
            if (sh >= 32) {
                sh -= 32;
                bit_window = next_word << sh;
                next_word = BE32(ptr[0]);
                ptr++;
            } else {
                bit_window <<= scratch_value;
            }
            encoded_increment = (t >> 2) & 0xFF;
            increment = encoded_increment >> 2;
            if (increment == 0x22) {
                continue;
            }
            if (increment == 0x23) {
                context->macroblock_index += 0x21;
                continue;
            }
            break;
        }
        if (increment == 0x24) {
            scratch_value = -2;
        } else {
            context->macroblock_index += increment;
            context->macroblock_type = t >> 10;
            if (context->macroblock_index > context->last_macroblock_index) {
                scratch_value = -2;
            } else {
                scratch_value = context->macroblock_index - old;
            }
        }
        scratch_value = scratch_value + 0x10000;
        if ((u32)scratch_value == 0xFFFE) {
            break;
        }
        if (context->macroblock_type & 0x10) {
            if (sh >= 27) {
                sh -= 27;
                if (sh != 0) {
                    bit_window |= next_word >> (5 - sh);
                    scratch_value = bit_window >> 27;
                    bit_window = next_word << sh;
                } else {
                    scratch_value = bit_window >> 27;
                    bit_window = next_word;
                }
                next_word = BE32(ptr[0]);
                ptr++;
            } else {
                scratch_value = bit_window >> 27;
                bit_window <<= 5;
                sh += 5;
            }
            context->quantizer_scale = scratch_value;
        }
        context->bit_reader.bits = bit_window;
        context->bit_reader.next_bits = next_word;
        context->bit_reader.bit_offset = sh;
        context->bit_reader.words = ptr;
        context->decode_intra_blocks(context);
        context->reconstruct_intra(context);
        if (--context->callback_countdown <= 0) {
            context->callback_countdown = context->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(context);
        }
        bit_window = context->bit_reader.bits;
        next_word = context->bit_reader.next_bits;
        sh = context->bit_reader.bit_offset;
        ptr = context->bit_reader.words;
        sh8 = sh & 7;
        n = (uintptr_t)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (uintptr_t)context->chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (context->chunk.len - n > 0x800) {
            continue;
        }
        SJ_SplitChunk(&context->chunk, (s32)n, &context->chunk, &rest_chunk_a);
        stream->interface->put_chunk(stream, 0, &context->chunk);
        stream->interface->unget_chunk(stream, 1, &rest_chunk_a);
        stream->interface->get_chunk(stream, 1, 0x7FFFFFFF, &context->chunk);
        ptr = (const u32 *)((uintptr_t)context->chunk.data & ~3);
        sh = ((u8 *)context->chunk.data - (u8 *)ptr) * 8;
        bit_window = BE32(ptr[0]) << sh;
        next_word = BE32(ptr[1]);
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            bit_window = next_word << sh;
            next_word = BE32(ptr[0]);
            ptr++;
        } else {
            bit_window <<= sh8;
        }
    }

    context->chunk_bit_offset = sh & 7;
    /* The reader runs two words ahead of the consumed bits. */
    n = (uintptr_t)ptr - 8 + ((sh - context->chunk_bit_offset + 7) >> 3) - (uintptr_t)context->chunk.data;
    SJ_SplitChunk(&context->chunk, (s32)n, &context->chunk, &rest_chunk_b);
    stream->interface->put_chunk(stream, 0, &context->chunk);
    stream->interface->unget_chunk(stream, 1, &rest_chunk_b);
    MPV_GoNextDelimSj( stream);
}
