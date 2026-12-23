#include "types.h"
#include "byte_order.h"
#include "sofdec/sj.h"
#include "sofdec/mpv_context.h"

extern void SJ_SplitChunk(const SJCK *, s32, SJCK *, SJCK *);
extern s16 *lbl_12_bss_6934;
extern s16 *lbl_12_bss_6930;
extern s16 *lbl_12_bss_6928;
extern s16 *lbl_12_bss_691C;
extern int MPV_GoNextDelimSj(SJ *stream);
extern s32 mpvdec_MotionSub(MPVBitReader *state, MPVMotionInfo *code, s32 *out, s32 *base);
extern s16 *lbl_12_bss_6944;
extern s16 *lbl_12_bss_6940;
extern s16 *lbl_12_bss_6924;
extern s16 *lbl_12_bss_6920;

static inline void mpvdec_CallMacroblockCallback(MPVContext *context) {
    void (*callback)(void *) = (void (*)(void *))context->condition_state.conditions[8];
    void *argument = (void *)context->condition_state.conditions[9];
    callback(argument);
}

void mpvdec_DecodeDMacroblocks(MPVContext *arg0, SJ *arg1) {
    SJCK localA;
    SJCK localB;
    s32 sh8;
    u32 w0;
    u32 w1;
    s32 sh;
    const u32 *ptr;
    u32 v_2;
    u32 v;
    u32 code;
    u32 t;
    s32 len;
    u8 run_code;
    s32 old;
    intptr_t n;

    arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);

    ptr = (const u32 *)((uintptr_t)arg0->header_chunk.data & ~3);
    sh = ((u8 *)arg0->header_chunk.data - (u8 *)ptr) * 8;
    w0 = BE32(ptr[0]) << sh;
    w1 = BE32(ptr[1]);
    ptr += 2;
    sh += arg0->header_bit_offset;
    if (sh >= 32) {
        sh -= 32;
        w0 = w1 << sh;
        w1 = BE32(ptr[0]);
        ptr++;
    } else {
        w0 <<= arg0->header_bit_offset;
    }

    for (;;) {
        v = w0 >> 9;
        if (sh > 9) {
            v |= w1 >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = arg0->macroblock_index;
        /* Stuffing and escape codes retry without testing the start delimiter. */
        for (;;) {
            code = w0 >> 20;
            if (sh > 20) {
                code |= w1 >> (52 - sh);
            }
            if ((code >> 8) == 0) {
                t = lbl_12_bss_6944[code];
            } else {
                t = lbl_12_bss_6940[code >> 6];
            }
            v_2 = t & 0xF;
            sh += v_2;
            if (sh >= 32) {
                sh -= 32;
                w0 = w1 << sh;
                w1 = BE32(ptr[0]);
                ptr++;
            } else {
                w0 <<= v_2;
            }
            run_code = (t >> 2) & 0xFF;
            len = run_code >> 2;
            if (len == 0x22) {
                continue;
            }
            if (len == 0x23) {
                arg0->macroblock_index += 0x21;
                continue;
            }
            break;
        }
        if (len == 0x24) {
            v_2 = -2;
        } else {
            arg0->macroblock_index += len;
            arg0->field_310 = t >> 10;
            if (arg0->macroblock_index > arg0->last_macroblock_index) {
                v_2 = -2;
            } else {
                v_2 = arg0->macroblock_index - old;
            }
        }
        v_2 = v_2 + 0x10000;
        if ((u32)v_2 == 0xFFFE) {
            break;
        }
        arg0->bit_reader.bits = w0;
        arg0->bit_reader.next_bits = w1;
        arg0->bit_reader.bit_offset = sh;
        arg0->bit_reader.words = ptr;
        arg0->decode_intra_blocks(arg0);
        arg0->motion_intra(arg0);
        if (--arg0->field_12F4 <= 0) {
            arg0->field_12F4 = arg0->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(arg0);
        }
        w0 = arg0->bit_reader.bits;
        w1 = arg0->bit_reader.next_bits;
        sh = arg0->bit_reader.bit_offset;
        ptr = arg0->bit_reader.words;
        /* This variant reads one continuation bit after each decoded block. */
        v_2 = w0 >> 31;
        if (sh == 31) {
            w0 = w1;
            w1 = BE32(*ptr++);
            sh = 0;
        } else {
            w0 <<= 1;
            sh++;
        }
        if (v_2 != 1) {
            break;
        }
        sh8 = sh & 7;
        n = (uintptr_t)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (uintptr_t)arg0->header_chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (arg0->header_chunk.len - n > 0x800) {
            continue;
        }
        SJ_SplitChunk(&arg0->header_chunk, (s32)n, &arg0->header_chunk, &localA);
        arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
        arg1->interface->unget_chunk(arg1, 1, &localA);
        arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);
        ptr = (const u32 *)((uintptr_t)arg0->header_chunk.data & ~3);
        sh = ((u8 *)arg0->header_chunk.data - (u8 *)ptr) * 8;
        w0 = BE32(ptr[0]) << sh;
        w1 = BE32(ptr[1]);
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            w0 = w1 << sh;
            w1 = BE32(ptr[0]);
            ptr++;
        } else {
            w0 <<= sh8;
        }
    }

    arg0->header_bit_offset = sh & 7;
    /* The reader runs two words ahead of the consumed bits. */
    n = (uintptr_t)ptr - 8 + ((sh - arg0->header_bit_offset + 7) >> 3) - (uintptr_t)arg0->header_chunk.data;
    SJ_SplitChunk(&arg0->header_chunk, (s32)n, &arg0->header_chunk, &localB);
    arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
    arg1->interface->unget_chunk(arg1, 1, &localB);
    MPV_GoNextDelimSj( arg1);
}

static inline void mpvdec_InitMacroblockReader(const u8 *data, int extra_offset, const u32 **words, u32 *bits, u32 *next_bits, int *bit_offset) { *words = (const u32 *)((unsigned long)data & ~3UL);
    *bit_offset = (int)(data - (const u8 *)*words) * 8;
    *bits = (*words)[0];
    *next_bits = (*words)[1];
    *bits <<= *bit_offset;
    *words += 2;
    *bit_offset += extra_offset;
    if (*bit_offset >= 32) {
        *bit_offset -= 32;
        *bits = *next_bits << *bit_offset;
        *next_bits = *(*words)++;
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
        stream, 1, 0x7FFFFFFF, &context->header_chunk);
    mpvdec_InitMacroblockReader(
        context->header_chunk.data,
        context->header_bit_offset, &words, &bits, &next_bits, &bit_offset);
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
                descriptor = lbl_12_bss_6934[peek];
            } else {
                descriptor = lbl_12_bss_6930[peek >> 6];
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
                context->field_310 = (u32)descriptor >> 10;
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
        if ((context->field_310 & 0x20) == 0) {
            int descriptor;
            u8 length;
            peek = bits >> 26;
            if (bit_offset > 26) {
                peek |= next_bits >> (58 - bit_offset);
            }
            descriptor = lbl_12_bss_6928[peek];
            context->field_310 = (u32)descriptor >> 8;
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
        if ((context->field_310 & 0x10) != 0) {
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
        if ((context->field_310 & 8) != 0) {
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
        if ((context->field_310 & 4) != 0) {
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
        if ((context->field_310 & 2) != 0) {
            s16 descriptor;
            u8 length;
            peek = bits >> 23;
            if (bit_offset > 23) {
                peek |= next_bits >> (55 - bit_offset);
            }
            descriptor = lbl_12_bss_691C[peek];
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
        if ((context->field_310 & 1) != 0) {
            context->decode_intra_blocks(context);
            context->motion_intra(context);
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
                &context->motion_skipped;
            context->motion_skipped =
                motion_modes[(context->field_310 & 0xC) >> 2];
            if (context->cbp_mask != 0) {
                context->decode_nonintra_blocks(context);
            }
            context->motion_skipped(context);
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if (--context->field_12F4 <= 0) {
            context->field_12F4 =
                context->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(context);
        }
        bits = context->bit_reader.bits;
        next_bits = context->bit_reader.next_bits;
        bit_offset = context->bit_reader.bit_offset;
        words = context->bit_reader.words;
        residual_offset = ((7) & (bit_offset));
        consumed = ((const u8 *)(words - 2) + ((bit_offset - residual_offset + 7) >> 3)) -
                   (const u8 *)context->header_chunk.data;
        if (context->header_chunk.len - consumed <=
            0x800) {
            SJ_SplitChunk( &context->header_chunk, consumed, &context->header_chunk, &refill_remainder);
            stream->interface->put_chunk(
                stream, 0, &context->header_chunk);
            stream->interface->unget_chunk(
                stream, 1, &refill_remainder);
            stream->interface->get_chunk(
                stream, 1, 0x7FFFFFFF, &context->header_chunk);
            mpvdec_InitMacroblockReader(
                context->header_chunk.data,
                residual_offset, &words, &bits, &next_bits, &bit_offset);
        }
        first_macroblock = 0;
    }
    context->header_bit_offset = ((7) & (bit_offset));
    consumed = ((const u8 *)(words - 2) +
                ((bit_offset - context->header_bit_offset + 7) >> 3)) -
               (const u8 *)context->header_chunk.data;
    SJ_SplitChunk( &context->header_chunk, consumed, &context->header_chunk, &final_remainder);
    stream->interface->put_chunk(
        stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1,
                                                                                 &final_remainder);
    MPV_GoNextDelimSj( stream);
}

/* mpvdec_MotionSub, from the CC0 MK Deception reconstruction (mpv_dec.c); no pragma. */
s32 mpvdec_MotionSub(MPVBitReader *state, MPVMotionInfo *code, s32 *out, s32 *base) {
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
    s32 r_size = code->r_size;
    s32 shift = code->shift;

    if (bit_offset > 21) {
        peek |= next_bits >> (53 - bit_offset);
    }
    if ((peek >> 7) == 0) {
        entry = lbl_12_bss_6924[peek];
    } else {
        entry = lbl_12_bss_6920[peek >> 6];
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
                delta = (code->limit - 1) - residual;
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
        if (code->full_pel != 0) {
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

extern s16 *lbl_12_bss_693C;
extern s16 *lbl_12_bss_6938;
extern s16 *lbl_12_bss_692C;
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
        stream, 1, 0x7FFFFFFF, &context->header_chunk);
    mpvdec_InitMacroblockReader(
        context->header_chunk.data,
        context->header_bit_offset, &words, &bits, &next_bits, &bit_offset);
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
                descriptor = lbl_12_bss_693C[peek];
            } else {
                descriptor = lbl_12_bss_6938[peek >> 6];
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
                context->field_310 = (u32)descriptor >> 10;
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
        if ((context->field_310 & 0x20) == 0) {
            int descriptor;
            u8 length;
            peek = bits >> 27;
            if (bit_offset > 27) {
                peek |= next_bits >> (59 - bit_offset);
            }
            descriptor = lbl_12_bss_692C[peek];
            context->field_310 = (u32)descriptor >> 8;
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
        if ((context->field_310 & 0x10) != 0) {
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
        if ((context->field_310 & 8) != 0) {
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
        if ((context->field_310 & 2) != 0) {
            s16 descriptor;
            u8 length;
            peek = bits >> 23;
            if (bit_offset > 23) {
                peek |= next_bits >> (55 - bit_offset);
            }
            descriptor = lbl_12_bss_691C[peek];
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
        if ((context->field_310 & 1) != 0) {
            context->decode_intra_blocks(context);
            context->motion_intra(context);
        } else {
            if (context->cbp_mask != 0) {
                context->decode_nonintra_blocks(context);
            }
            context->motion_forward(context);
            context->dc_predictor_y = 0x400;
            context->dc_predictor_cr = 0x400;
            context->dc_predictor_cb = 0x400;
        }
        if (--context->field_12F4 <= 0) {
            context->field_12F4 =
                context->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(context);
        }
        bits = context->bit_reader.bits;
        next_bits = context->bit_reader.next_bits;
        bit_offset = context->bit_reader.bit_offset;
        words = context->bit_reader.words;
        residual_offset = ((7) & (bit_offset));
        consumed = ((const u8 *)(words - 2) + ((bit_offset - residual_offset + 7) >> 3)) -
                   (const u8 *)context->header_chunk.data;
        if (context->header_chunk.len - consumed <=
            0x800) {
            SJ_SplitChunk( &context->header_chunk, consumed, &context->header_chunk, &refill_remainder);
            stream->interface->put_chunk(
                stream, 0, &context->header_chunk);
            stream->interface->unget_chunk(
                stream, 1, &refill_remainder);
            stream->interface->get_chunk(
                stream, 1, 0x7FFFFFFF, &context->header_chunk);
            mpvdec_InitMacroblockReader(
                context->header_chunk.data,
                residual_offset, &words, &bits, &next_bits, &bit_offset);
        }
        first_macroblock = 0;
    }
    context->header_bit_offset = ((7) & (bit_offset));
    consumed = ((const u8 *)(words - 2) +
                ((bit_offset - context->header_bit_offset + 7) >> 3)) -
               (const u8 *)context->header_chunk.data;
    SJ_SplitChunk( &context->header_chunk, consumed, &context->header_chunk, &final_remainder);
    stream->interface->put_chunk(
        stream, 0, &context->header_chunk);
    stream->interface->unget_chunk(stream, 1,
                                                                                 &final_remainder);
    MPV_GoNextDelimSj( stream);
}

void mpvdec_DecodeIMacroblocks(MPVContext *arg0, SJ *arg1) {
    SJCK localA;
    SJCK localB;
    s32 sh8;
    u32 w0;
    u32 w1;
    s32 sh;
    const u32 *ptr;
    u32 v_2;
    u32 v;
    u32 code;
    u32 t;
    s32 len;
    u8 run_code;
    s32 old;
    intptr_t n;

    arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);

    ptr = (const u32 *)((uintptr_t)arg0->header_chunk.data & ~3);
    sh = ((u8 *)arg0->header_chunk.data - (u8 *)ptr) * 8;
    w0 = BE32(ptr[0]) << sh;
    w1 = BE32(ptr[1]);
    ptr += 2;
    sh += arg0->header_bit_offset;
    if (sh >= 32) {
        sh -= 32;
        w0 = w1 << sh;
        w1 = BE32(ptr[0]);
        ptr++;
    } else {
        w0 <<= arg0->header_bit_offset;
    }

    for (;;) {
        v = w0 >> 9;
        if (sh > 9) {
            v |= w1 >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = arg0->macroblock_index;
        /* Stuffing and escape codes retry without testing the start delimiter. */
        for (;;) {
            code = w0 >> 20;
            if (sh > 20) {
                code |= w1 >> (52 - sh);
            }
            if ((code >> 8) == 0) {
                t = lbl_12_bss_6944[code];
            } else {
                t = lbl_12_bss_6940[code >> 6];
            }
            v_2 = t & 0xF;
            sh += v_2;
            if (sh >= 32) {
                sh -= 32;
                w0 = w1 << sh;
                w1 = BE32(ptr[0]);
                ptr++;
            } else {
                w0 <<= v_2;
            }
            run_code = (t >> 2) & 0xFF;
            len = run_code >> 2;
            if (len == 0x22) {
                continue;
            }
            if (len == 0x23) {
                arg0->macroblock_index += 0x21;
                continue;
            }
            break;
        }
        if (len == 0x24) {
            v_2 = -2;
        } else {
            arg0->macroblock_index += len;
            arg0->field_310 = t >> 10;
            if (arg0->macroblock_index > arg0->last_macroblock_index) {
                v_2 = -2;
            } else {
                v_2 = arg0->macroblock_index - old;
            }
        }
        v_2 = v_2 + 0x10000;
        if ((u32)v_2 == 0xFFFE) {
            break;
        }
        if (arg0->field_310 & 0x10) {
            if (sh >= 27) {
                sh -= 27;
                if (sh != 0) {
                    w0 |= w1 >> (5 - sh);
                    v_2 = w0 >> 27;
                    w0 = w1 << sh;
                } else {
                    v_2 = w0 >> 27;
                    w0 = w1;
                }
                w1 = BE32(ptr[0]);
                ptr++;
            } else {
                v_2 = w0 >> 27;
                w0 <<= 5;
                sh += 5;
            }
            arg0->quantizer_scale = v_2;
        }
        arg0->bit_reader.bits = w0;
        arg0->bit_reader.next_bits = w1;
        arg0->bit_reader.bit_offset = sh;
        arg0->bit_reader.words = ptr;
        arg0->decode_intra_blocks(arg0);
        arg0->motion_intra(arg0);
        if (--arg0->field_12F4 <= 0) {
            arg0->field_12F4 = arg0->condition_state.conditions[7];
            mpvdec_CallMacroblockCallback(arg0);
        }
        w0 = arg0->bit_reader.bits;
        w1 = arg0->bit_reader.next_bits;
        sh = arg0->bit_reader.bit_offset;
        ptr = arg0->bit_reader.words;
        sh8 = sh & 7;
        n = (uintptr_t)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (uintptr_t)arg0->header_chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (arg0->header_chunk.len - n > 0x800) {
            continue;
        }
        SJ_SplitChunk(&arg0->header_chunk, (s32)n, &arg0->header_chunk, &localA);
        arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
        arg1->interface->unget_chunk(arg1, 1, &localA);
        arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->header_chunk);
        ptr = (const u32 *)((uintptr_t)arg0->header_chunk.data & ~3);
        sh = ((u8 *)arg0->header_chunk.data - (u8 *)ptr) * 8;
        w0 = BE32(ptr[0]) << sh;
        w1 = BE32(ptr[1]);
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            w0 = w1 << sh;
            w1 = BE32(ptr[0]);
            ptr++;
        } else {
            w0 <<= sh8;
        }
    }

    arg0->header_bit_offset = sh & 7;
    /* The reader runs two words ahead of the consumed bits. */
    n = (uintptr_t)ptr - 8 + ((sh - arg0->header_bit_offset + 7) >> 3) - (uintptr_t)arg0->header_chunk.data;
    SJ_SplitChunk(&arg0->header_chunk, (s32)n, &arg0->header_chunk, &localB);
    arg1->interface->put_chunk(arg1, 0, &arg0->header_chunk);
    arg1->interface->unget_chunk(arg1, 1, &localB);
    MPV_GoNextDelimSj( arg1);
}
