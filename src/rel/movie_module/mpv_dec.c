#include "types.h"
typedef struct MPVContext MPVContext;
#include "sofdec/sj.h"

typedef void (*fn1_t)(void *);

typedef void (*fn0_t)(u32);

typedef struct fn_12_8F80_SJCK {
    union {
        unsigned char padding_extent[8];
        struct {
            unsigned char *data;
        } view_data;
        struct {
            unsigned char padding_len[4];
            int len;
        } view_len;
    } fields;
} fn_12_8F80_SJCK;

typedef struct fn_12_8F80_SJInterface fn_12_8F80_SJInterface;

typedef struct fn_12_8F80_SJ fn_12_8F80_SJ;

struct fn_12_8F80_SJInterface {
    union {
        unsigned char padding_extent[48];
        struct {
            unsigned char padding_get_chunk[24];
            void (*get_chunk)(fn_12_8F80_SJ *sj, int channel, int max_size, fn_12_8F80_SJCK *chunk);
        } view_get_chunk;
        struct {
            unsigned char padding_unget_chunk[28];
            void (*unget_chunk)(fn_12_8F80_SJ *sj, int channel, fn_12_8F80_SJCK *chunk);
        } view_unget_chunk;
        struct {
            unsigned char padding_put_chunk[32];
            void (*put_chunk)(fn_12_8F80_SJ *sj, int channel, fn_12_8F80_SJCK *chunk);
        } view_put_chunk;
    } fields;
};

struct fn_12_8F80_SJ {
    union {
        unsigned char padding_extent[4];
        struct {
            const fn_12_8F80_SJInterface *interface;
        } view_interface;
    } fields;
};

struct Sig_fn_800589BC_fn_800589BC_Arg2 { u8 lab_pad[8]; u32 unk_0, unk_4; };

struct Sig_fn_800589BC_fn_800589BC_Arg3 { u32 unk_0, unk_4; };

typedef struct MovieBits {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    u32 *field_c;
} MovieBits;

typedef struct MovieCode {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_c;
} MovieCode;

typedef struct fn_12_8F80_2_SJCK {
    union {
        unsigned char padding_extent[8];
        struct {
            unsigned char *data;
        } fn_12_8F80_view_data;
        struct {
            unsigned char padding_len[4];
            int len;
        } fn_12_8F80_view_len;
    } fn_12_8F80_fields;
} fn_12_8F80_2_SJCK;

typedef struct fn_12_8F80_2_SJ fn_12_8F80_2_SJ;

typedef struct fn_12_8F80_2_SJInterface fn_12_8F80_2_SJInterface;

struct fn_12_8F80_2_SJInterface {
    union {
        unsigned char padding_extent[48];
        struct {
            unsigned char padding_get_chunk[24];
            void (*get_chunk)(fn_12_8F80_2_SJ *sj, int channel, int max_size, fn_12_8F80_2_SJCK *chunk);
        } fn_12_8F80_view_get_chunk;
        struct {
            unsigned char padding_unget_chunk[28];
            void (*unget_chunk)(fn_12_8F80_2_SJ *sj, int channel, fn_12_8F80_2_SJCK *chunk);
        } fn_12_8F80_view_unget_chunk;
        struct {
            unsigned char padding_put_chunk[32];
            void (*put_chunk)(fn_12_8F80_2_SJ *sj, int channel, fn_12_8F80_2_SJCK *chunk);
        } fn_12_8F80_view_put_chunk;
    } fn_12_8F80_fields;
};

struct fn_12_8F80_2_SJ {
    union {
        unsigned char padding_extent[4];
        struct {
            const fn_12_8F80_2_SJInterface *interface;
        } fn_12_8F80_view_interface;
    } fn_12_8F80_fields;
};
extern void fn_800589BC(const SJCK *, s32, SJCK *, SJCK *);
extern s16 *lbl_12_bss_6934;
extern s16 *lbl_12_bss_6930;
extern s16 *lbl_12_bss_6928;
extern s16 *lbl_12_bss_691C;
extern int MPV_GoNextDelimSj(SJ *stream);
extern s32 fn_12_9594(MovieBits *state, MovieCode *code, s32 *out, s32 *base);
extern s16 *lbl_12_bss_6944;
extern s16 *lbl_12_bss_6940;
extern u32 lbl_12_bss_6924;
extern u32 lbl_12_bss_6920;

typedef void (*fn1_t)(void *);
typedef void (*fn0_t)(u32);

struct fn_12_8BD8_ctx {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_c;
    u32 pad1[103];
    u32 unk_1ac;
    fn0_t unk_1b0;
    u32 unk_1b4;
    u32 pad2[57];
    fn1_t unk_29c;
    u32 pad3;
    fn1_t unk_2a4;
    u32 pad4[5];
    u32 unk_2bc;
    u32 pad5[18];
    s32 unk_308;
    s32 unk_30c;
    s32 unk_310;
    u32 pad6[1005];
    /* The buffered input chunk and bit offset within its first byte. */
    SJCK chunk;
    s32 unk_12d0;
    u32 pad7[8];
    s32 unk_12f4;
};


void fn_12_8BD8(struct fn_12_8BD8_ctx *arg0, SJ *arg1) {
    SJCK localA;
    SJCK localB;
    s32 sh8;
    u32 w0;
    u32 w1;
    s32 sh;
    u32 *ptr;
    u32 v_2;
    u32 v;
    u32 code;
    u32 t;
    s32 len;
    u8 run_code;
    s32 old;
    s32 n;

    arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->chunk);

    ptr = (u32 *)((u32)arg0->chunk.data & ~3);
    sh = ((u32)arg0->chunk.data - (u32)ptr) * 8;
    w0 = ptr[0] << sh;
    w1 = ptr[1];
    ptr += 2;
    sh += arg0->unk_12d0;
    if (sh >= 32) {
        sh -= 32;
        w0 = w1 << sh;
        w1 = ptr[0];
        ptr++;
    } else {
        w0 <<= arg0->unk_12d0;
    }

    for (;;) {
        v = w0 >> 9;
        if (sh > 9) {
            v |= w1 >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = arg0->unk_308;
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
                w1 = ptr[0];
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
                arg0->unk_308 += 0x21;
                continue;
            }
            break;
        }
        if (len == 0x24) {
            v_2 = -2;
        } else {
            arg0->unk_308 += len;
            arg0->unk_310 = t >> 10;
            if (arg0->unk_308 > arg0->unk_30c) {
                v_2 = -2;
            } else {
                v_2 = arg0->unk_308 - old;
            }
        }
        v_2 = v_2 + 0x10000;
        if ((u32)v_2 == 0xFFFE) {
            break;
        }
        arg0->unk_0 = w0;
        arg0->unk_4 = w1;
        arg0->unk_8 = sh;
        arg0->unk_c = (u32)ptr;
        arg0->unk_29c(arg0);
        arg0->unk_2a4(arg0);
        if (--arg0->unk_12f4 <= 0) {
            arg0->unk_12f4 = arg0->unk_1ac;
            arg0->unk_1b0(arg0->unk_1b4);
        }
        w0 = arg0->unk_0;
        w1 = arg0->unk_4;
        sh = arg0->unk_8;
        ptr = (u32 *)arg0->unk_c;
        /* This variant reads one continuation bit after each decoded block. */
        v_2 = w0 >> 31;
        if (sh == 31) {
            w0 = w1;
            w1 = *ptr++;
            sh = 0;
        } else {
            w0 <<= 1;
            sh++;
        }
        if (v_2 != 1) {
            break;
        }
        sh8 = sh & 7;
        n = (u32)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (u32)arg0->chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (arg0->chunk.len - n > 0x800) {
            continue;
        }
        fn_800589BC(&arg0->chunk, n, &arg0->chunk, &localA);
        arg1->interface->put_chunk(arg1, 0, &arg0->chunk);
        arg1->interface->unget_chunk(arg1, 1, &localA);
        arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->chunk);
        ptr = (u32 *)((u32)arg0->chunk.data & ~3);
        sh = ((u32)arg0->chunk.data - (u32)ptr) * 8;
        w0 = ptr[0] << sh;
        w1 = ptr[1];
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            w0 = w1 << sh;
            w1 = ptr[0];
            ptr++;
        } else {
            w0 <<= sh8;
        }
    }

    arg0->unk_12d0 = sh & 7;
    /* The reader runs two words ahead of the consumed bits. */
    n = (u32)ptr - 8 + ((sh - arg0->unk_12d0 + 7) >> 3) - (u32)arg0->chunk.data;
    fn_800589BC(&arg0->chunk, n, &arg0->chunk, &localB);
    arg1->interface->put_chunk(arg1, 0, &arg0->chunk);
    arg1->interface->unget_chunk(arg1, 1, &localB);
    MPV_GoNextDelimSj( (SJ *)((fn_12_8F80_SJ *)(SJ *)(arg1)));
}



typedef struct MPVContext MPVContext;

typedef struct MPVMotionInfo {
    union {
        unsigned char padding_extent[36];
        struct {
            unsigned char padding_previous_horizontal[16];
            s32 previous_horizontal;
        } view_previous_horizontal;
        struct {
            unsigned char padding_previous_vertical[20];
            s32 previous_vertical;
        } view_previous_vertical;
        struct {
            unsigned char padding_horizontal[24];
            s32 horizontal;
        } view_horizontal;
        struct {
            unsigned char padding_vertical[28];
            s32 vertical;
        } view_vertical;
    } fn_12_8F80_fields;
} MPVMotionInfo;

typedef struct MPVPictureAttributes {
    union {
        unsigned char padding_extent[104];
        struct {
            unsigned char padding_macroblocks_per_row[8];
            int macroblocks_per_row;
        } view_macroblocks_per_row;
    } fn_12_8F80_fields;
} MPVPictureAttributes;

typedef struct MPVBitReader {
    union {
        unsigned char padding_extent[16];
        struct {
            u32 bits;
        } view_bits;
        struct {
            unsigned char padding_next_bits[4];
            u32 next_bits;
        } view_next_bits;
        struct {
            unsigned char padding_bit_offset[8];
            s32 bit_offset;
        } view_bit_offset;
        struct {
            unsigned char padding_words[12];
            const u32 *words;
        } view_words;
    } fn_12_8F80_fields;
} MPVBitReader;

typedef struct MPVDecoderFields {
    union {
        unsigned char padding_extent[168];
        struct {
            unsigned char padding_field_1AC[28];
            s32 field_1AC;
        } view_field_1AC;
        struct {
            unsigned char padding_callback[32];
            void (*callback)(void *argument);
        } view_callback;
        struct {
            unsigned char padding_callback_argument[36];
            void *callback_argument;
        } view_callback_argument;
        struct {
            unsigned char padding_picture[64];
            MPVPictureAttributes picture;
        } view_picture;
    } fn_12_8F80_fields;
} MPVDecoderFields;

typedef union MPVConditionState {
    union {
        unsigned char padding_extent[168];
        struct {
            MPVDecoderFields decoder;
        } view_decoder;
    } fn_12_8F80_fields;
} MPVConditionState;

struct MPVContext {
    union {
        unsigned char padding_extent[4992];
        struct {
            MPVBitReader bit_reader;
        } view_bit_reader;
        struct {
            unsigned char padding_condition_state[400];
            MPVConditionState condition_state;
        } view_condition_state;
        struct {
            unsigned char padding_skip_macroblocks[664];
            void (*skip_macroblocks)(MPVContext *, int);
        } view_skip_macroblocks;
        struct {
            unsigned char padding_decode_intra_blocks[668];
            int (*decode_intra_blocks)(void *);
        } view_decode_intra_blocks;
        struct {
            unsigned char padding_decode_nonintra_blocks[672];
            int (*decode_nonintra_blocks)(void *);
        } view_decode_nonintra_blocks;
        struct {
            unsigned char padding_motion_intra[676];
            void (*motion_intra)(MPVContext *);
        } view_motion_intra;
        struct {
            unsigned char padding_motion_skipped[680];
            void (*motion_skipped)(MPVContext *);
        } view_motion_skipped;
        struct {
            unsigned char padding_motion_forward[688];
            void (*motion_forward)(MPVContext *);
        } view_motion_forward;
        struct {
            unsigned char padding_quantizer_scale[700];
            u32 quantizer_scale;
        } view_quantizer_scale;
        struct {
            unsigned char padding_forward_motion[704];
            MPVMotionInfo forward_motion;
        } view_forward_motion;
        struct {
            unsigned char padding_backward_motion[740];
            MPVMotionInfo backward_motion;
        } view_backward_motion;
        struct {
            unsigned char padding_macroblock_index[776];
            s32 macroblock_index;
        } view_macroblock_index;
        struct {
            unsigned char padding_macroblock_row[824];
            s32 macroblock_row;
        } view_macroblock_row;
        struct {
            unsigned char padding_macroblock_column[828];
            s32 macroblock_column;
        } view_macroblock_column;
        struct {
            unsigned char padding_last_macroblock_index[780];
            s32 last_macroblock_index;
        } view_last_macroblock_index;
        struct {
            unsigned char padding_field_344[784];
            u32 field_344;
        } view_field_344;
        struct {
            unsigned char padding_cbp_mask[788];
            s32 cbp_mask;
        } view_cbp_mask;
        struct {
            unsigned char padding_dc_predictor_y[792];
            s32 dc_predictor_y;
        } view_dc_predictor_y;
        struct {
            unsigned char padding_dc_predictor_cb[796];
            s32 dc_predictor_cb;
        } view_dc_predictor_cb;
        struct {
            unsigned char padding_dc_predictor_cr[800];
            s32 dc_predictor_cr;
        } view_dc_predictor_cr;
        struct {
            unsigned char padding_header_chunk[4808];
            fn_12_8F80_2_SJCK header_chunk;
        } view_header_chunk;
        struct {
            unsigned char padding_field_12d0[4816];
            s32 field_12d0;
        } view_field_12d0;
        struct {
            unsigned char padding_field_1310[4880];
            s32 field_1310;
        } view_field_1310;
        struct {
            unsigned char padding_field_1324[4852];
            s32 field_1324;
        } view_field_1324;
    } fn_12_8F80_fields;
};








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

void fn_12_8F80(MPVContext *context, fn_12_8F80_2_SJ *stream) {
    fn_12_8F80_2_SJCK refill_remainder;
    fn_12_8F80_2_SJCK final_remainder;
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
    stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_get_chunk.get_chunk(
        stream, 1, 0x7FFFFFFF, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
    mpvdec_InitMacroblockReader(
        context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data,
        context->fn_12_8F80_fields.view_field_12d0.field_12d0, &words, &bits, &next_bits, &bit_offset);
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
        old_index = context->fn_12_8F80_fields.view_macroblock_index.macroblock_index;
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
                next_bits = *words++;
            } else {
                bits <<= code_length;
            }
            encoded_increment = (u32)descriptor >> 2;
            increment = encoded_increment >> 2;
            if (increment == 34) {
                continue;
            }
            if (increment == 35) {
                context->fn_12_8F80_fields.view_macroblock_index.macroblock_index += 33;
                continue;
            }
            if (increment == 36) {
                delta = (u32)-2;
            } else {
                context->fn_12_8F80_fields.view_macroblock_index.macroblock_index += increment;
                context->fn_12_8F80_fields.view_field_344.field_344 = (u32)descriptor >> 10;
                if (context->fn_12_8F80_fields.view_macroblock_index.macroblock_index >
                    context->fn_12_8F80_fields.view_last_macroblock_index.last_macroblock_index) {
                    delta = (u32)-2;
                } else {
                    delta = context->fn_12_8F80_fields.view_macroblock_index.macroblock_index - old_index;
                }
            }
            break;
        }
        if (delta == (u32)-2) {
            break;
        }
        if (!first_macroblock && delta > 1) {
            context->fn_12_8F80_fields.view_skip_macroblocks.skip_macroblocks(context, delta);
            context->fn_12_8F80_fields.view_dc_predictor_y.dc_predictor_y = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cr.dc_predictor_cr = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cb.dc_predictor_cb = 0x400;
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 0x20) == 0) {
            int descriptor;
            u8 length;
            peek = bits >> 26;
            if (bit_offset > 26) {
                peek |= next_bits >> (58 - bit_offset);
            }
            descriptor = lbl_12_bss_6928[peek];
            context->fn_12_8F80_fields.view_field_344.field_344 = (u32)descriptor >> 8;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = *words++;
            } else {
                bits <<= length;
            }
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 0x10) != 0) {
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
                next_bits = *words++;
            } else {
                quantizer = bits >> 27;
                bits <<= 5;
                bit_offset += 5;
            }
            context->fn_12_8F80_fields.view_quantizer_scale.quantizer_scale = quantizer;
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 8) != 0) {
            int horizontal_result;
            int vertical_result;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits = bits;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits = next_bits;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset =
                bit_offset;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words = words;
            horizontal_result =
                fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->fn_12_8F80_fields.view_bit_reader.bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->fn_12_8F80_fields.view_forward_motion.forward_motion),
                           &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields
                                .view_horizontal.horizontal,
                           &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields
                                .view_previous_horizontal.previous_horizontal);
            vertical_result = fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->fn_12_8F80_fields.view_bit_reader.bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->fn_12_8F80_fields.view_forward_motion.forward_motion),
                &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_vertical.vertical,
                &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_vertical
                     .previous_vertical);
            bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits;
            next_bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits;
            bit_offset =
                context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset;
            words = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 4) != 0) {
            int horizontal_result;
            int vertical_result;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits = bits;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits = next_bits;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset =
                bit_offset;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words = words;
            horizontal_result =
                fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->fn_12_8F80_fields.view_bit_reader.bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->fn_12_8F80_fields.view_backward_motion.backward_motion),
                           &context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields
                                .view_horizontal.horizontal,
                           &context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields
                                .view_previous_horizontal.previous_horizontal);
            vertical_result = fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->fn_12_8F80_fields.view_bit_reader.bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->fn_12_8F80_fields.view_backward_motion.backward_motion),
                &context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields.view_vertical.vertical,
                &context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields.view_previous_vertical
                     .previous_vertical);
            bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits;
            next_bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits;
            bit_offset =
                context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset;
            words = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 2) != 0) {
            s16 descriptor;
            u8 length;
            peek = bits >> 23;
            if (bit_offset > 23) {
                peek |= next_bits >> (55 - bit_offset);
            }
            descriptor = lbl_12_bss_691C[peek];
            context->fn_12_8F80_fields.view_cbp_mask.cbp_mask = ((u32)(u16)descriptor << 16) & 0xFFF00000;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = *words++;
            } else {
                bits <<= length;
            }
        } else {
            context->fn_12_8F80_fields.view_cbp_mask.cbp_mask = 0;
        }
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits = bits;
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits = next_bits;
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset = bit_offset;
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words = words;
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 1) != 0) {
            context->fn_12_8F80_fields.view_decode_intra_blocks.decode_intra_blocks(context);
            context->fn_12_8F80_fields.view_motion_intra.motion_intra(context);
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_horizontal
                .previous_horizontal = 0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_vertical
                .previous_vertical = 0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_horizontal.horizontal =
                0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_vertical.vertical = 0;
            context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields.view_previous_horizontal
                .previous_horizontal = 0;
            context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields.view_previous_vertical
                .previous_vertical = 0;
            context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields.view_horizontal.horizontal =
                0;
            context->fn_12_8F80_fields.view_backward_motion.backward_motion.fn_12_8F80_fields.view_vertical.vertical = 0;
        } else {
            void (**motion_modes)(MPVContext *) =
                &context->fn_12_8F80_fields.view_motion_skipped.motion_skipped;
            context->fn_12_8F80_fields.view_motion_skipped.motion_skipped =
                motion_modes[(context->fn_12_8F80_fields.view_field_344.field_344 & 0xC) >> 2];
            if (context->fn_12_8F80_fields.view_cbp_mask.cbp_mask != 0) {
                context->fn_12_8F80_fields.view_decode_nonintra_blocks.decode_nonintra_blocks(context);
            }
            context->fn_12_8F80_fields.view_motion_skipped.motion_skipped(context);
            context->fn_12_8F80_fields.view_dc_predictor_y.dc_predictor_y = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cr.dc_predictor_cr = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cb.dc_predictor_cb = 0x400;
        }
        if (--context->fn_12_8F80_fields.view_field_1324.field_1324 <= 0) {
            context->fn_12_8F80_fields.view_field_1324.field_1324 =
                context->fn_12_8F80_fields.view_condition_state.condition_state.fn_12_8F80_fields.view_decoder.decoder
                    .fn_12_8F80_fields.view_field_1AC.field_1AC;
            context->fn_12_8F80_fields.view_condition_state.condition_state.fn_12_8F80_fields.view_decoder.decoder.fn_12_8F80_fields
                .view_callback.callback(
                    context->fn_12_8F80_fields.view_condition_state.condition_state.fn_12_8F80_fields.view_decoder.decoder
                        .fn_12_8F80_fields.view_callback_argument.callback_argument);
        }
        bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits;
        next_bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits;
        bit_offset = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset;
        words = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words;
        residual_offset = ((7) & (bit_offset));
        consumed = ((const u8 *)(words - 2) + ((bit_offset - residual_offset + 7) >> 3)) -
                   (const u8 *)context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data;
        if (context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_len.len - consumed <=
            0x800) {
            fn_800589BC( (const SJCK *)(const fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), consumed, (SJCK *)(fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), (SJCK *)(fn_12_8F80_2_SJCK *)(&refill_remainder));
            stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_put_chunk.put_chunk(
                stream, 0, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
            stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_unget_chunk.unget_chunk(
                stream, 1, &refill_remainder);
            stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_get_chunk.get_chunk(
                stream, 1, 0x7FFFFFFF, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
            mpvdec_InitMacroblockReader(
                context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data,
                residual_offset, &words, &bits, &next_bits, &bit_offset);
        }
        first_macroblock = 0;
    }
    context->fn_12_8F80_fields.view_field_12d0.field_12d0 = ((7) & (bit_offset));
    consumed = ((const u8 *)(words - 2) +
                ((bit_offset - context->fn_12_8F80_fields.view_field_12d0.field_12d0 + 7) >> 3)) -
               (const u8 *)context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data;
    fn_800589BC( (const SJCK *)(const fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), consumed, (SJCK *)(fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), (SJCK *)(fn_12_8F80_2_SJCK *)(&final_remainder));
    stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_put_chunk.put_chunk(
        stream, 0, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
    stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_unget_chunk.unget_chunk(stream, 1,
                                                                                 &final_remainder);
    MPV_GoNextDelimSj( (SJ *)(fn_12_8F80_2_SJ *)(stream));
}

/* --- rel/movie_module/fn_12_9594.c --- */



/* WARNING: compiler-diff device, not original code: opt_lifetimes off for fn_12_9594 (11 diff lines without it: the (s8) token keeps its own register and is copied into index; 7 spellings of token/index/shift tried, and a natural rewrite with named delta/residual/adjust locals: 78-89 lines, since retail keeps one register per variable across r29-r31 and reuses nb's r11 for the adjust). */
#pragma opt_lifetimes off
s32 fn_12_9594(MovieBits *state, MovieCode *code, s32 *out, s32 *base) {
    u32 bits;
    s32 count;
    u32 word;
    u32 *ptr;
    s32 ret;
    s32 value;
    s32 index;
    s32 shift;
    s32 nb;
    ret = 0;
    bits = state->field_0;
    count = state->field_8;
    word = state->field_4;
    ptr = (state->field_c);
    nb = code->field_4;
{
    s32 sg;
    sg = code->field_8;
    index = bits >> 21;
    if (count > 21)
        index |= word >> (53 - count);

    if (((u32)index >> 7) == 0)
        value = *(s16 *)(*(u32 *)&lbl_12_bss_6924 + ((u32)index << 1));
    else
        value = *(s16 *)(*(u32 *)&lbl_12_bss_6920 + (((u32)index >> 6) << 1));

{
    s32 token;
    token = (s8)value;
    index = token;
    if (token == 0x7f) {
        ret = -1;
    } else {
        shift = (u16)value >> 8;
        count += shift;
        if (count >= 0x20) {
            count -= 0x20;
            bits = word << count;
            word = *ptr++;
        } else {
            bits <<= shift;
        }
        if (index == 0) {
            *out = *base;
        } else {
            if (nb != 0) {
                if (count >= 0x20 - nb) {
                    count -= 0x20 - nb;
                    if (count != 0) {
                        bits |= word >> (nb - count);
                        value = bits >> (0x20 - nb);
                        bits = word << count;
                    } else {
                        value = bits >> (0x20 - nb);
                        bits = word;
                    }
                    shift = *ptr++;
                    word = shift;
                } else {
                    value = bits >> (0x20 - nb);
                    count += nb;
                    bits <<= nb;
                }
                token = code->field_c - 1 - value;
                index <<= nb;
                if (index > 0)
                    index -= token;
                else
                    index += token;
            }
            index += *base;
            *out = (index << sg) >> sg;
            *base = *out;
        }
        if (code->field_0 != 0)
            *out <<= 1;
    }
}
    }
    state->field_0 = bits;
    state->field_4 = word;
    state->field_8 = count;
    state->field_c = ptr;
    return ret;
}

#pragma opt_lifetimes reset

/* --- rel/movie_module/fn_12_9730.c --- */
/* --- rel/movie_module/fn_12_9730.c --- */
typedef struct MovieModule {
    u8 _pad0[0x318];
    u32 field_318;
    u32 field_31c;
    u32 field_320;
} MovieModule;

void fn_12_9730(MovieModule *module) {
    module->field_318 = 0x400;
    module->field_320 = 0x400;
    module->field_31c = 0x400;
}

/* --- rel/movie_module/fn_12_9744.c --- */
typedef struct MovieState {
    u8 _pad10[0x10];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1c;
} MovieState;

void fn_12_9744(MovieState *movie) {
    movie->field_10 = 0;
    movie->field_14 = 0;
    movie->field_18 = 0;
    movie->field_1c = 0;
}

extern s16 *lbl_12_bss_693C;
extern s16 *lbl_12_bss_6938;
extern s16 *lbl_12_bss_692C;
extern int MPV_GoNextDelimSj(SJ *);

/* Decodes the macroblocks of a P picture (forward prediction only). */
void fn_12_975C(MPVContext *context, fn_12_8F80_2_SJ *stream) {
    fn_12_8F80_2_SJCK refill_remainder;
    fn_12_8F80_2_SJCK final_remainder;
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
    stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_get_chunk.get_chunk(
        stream, 1, 0x7FFFFFFF, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
    mpvdec_InitMacroblockReader(
        context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data,
        context->fn_12_8F80_fields.view_field_12d0.field_12d0, &words, &bits, &next_bits, &bit_offset);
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
        old_index = context->fn_12_8F80_fields.view_macroblock_index.macroblock_index;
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
                next_bits = *words++;
            } else {
                bits <<= code_length;
            }
            encoded_increment = (u32)descriptor >> 2;
            increment = encoded_increment >> 2;
            if (increment == 34) {
                continue;
            }
            if (increment == 35) {
                context->fn_12_8F80_fields.view_macroblock_index.macroblock_index += 33;
                continue;
            }
            if (increment == 36) {
                delta = (u32)-2;
            } else {
                context->fn_12_8F80_fields.view_macroblock_index.macroblock_index += increment;
                context->fn_12_8F80_fields.view_field_344.field_344 = (u32)descriptor >> 10;
                if (context->fn_12_8F80_fields.view_macroblock_index.macroblock_index >
                    context->fn_12_8F80_fields.view_last_macroblock_index.last_macroblock_index) {
                    delta = (u32)-2;
                } else {
                    delta = context->fn_12_8F80_fields.view_macroblock_index.macroblock_index - old_index;
                }
            }
            break;
        }
        if (delta == (u32)-2) {
            break;
        }
        if (!first_macroblock && delta > 1) {
            context->fn_12_8F80_fields.view_skip_macroblocks.skip_macroblocks(context, delta);
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_horizontal
                .previous_horizontal = 0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_vertical
                .previous_vertical = 0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_horizontal.horizontal =
                0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_vertical.vertical = 0;
            context->fn_12_8F80_fields.view_dc_predictor_y.dc_predictor_y = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cr.dc_predictor_cr = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cb.dc_predictor_cb = 0x400;
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 0x20) == 0) {
            int descriptor;
            u8 length;
            peek = bits >> 27;
            if (bit_offset > 27) {
                peek |= next_bits >> (59 - bit_offset);
            }
            descriptor = lbl_12_bss_692C[peek];
            context->fn_12_8F80_fields.view_field_344.field_344 = (u32)descriptor >> 8;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = *words++;
            } else {
                bits <<= length;
            }
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 0x10) != 0) {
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
                next_bits = *words++;
            } else {
                quantizer = bits >> 27;
                bits <<= 5;
                bit_offset += 5;
            }
            context->fn_12_8F80_fields.view_quantizer_scale.quantizer_scale = quantizer;
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 8) != 0) {
            int horizontal_result;
            int vertical_result;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits = bits;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits = next_bits;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset =
                bit_offset;
            context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words = words;
            horizontal_result =
                fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->fn_12_8F80_fields.view_bit_reader.bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->fn_12_8F80_fields.view_forward_motion.forward_motion),
                           &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields
                                .view_horizontal.horizontal,
                           &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields
                                .view_previous_horizontal.previous_horizontal);
            vertical_result = fn_12_9594( (MovieBits *)(MPVBitReader *)(&context->fn_12_8F80_fields.view_bit_reader.bit_reader), (MovieCode *)(MPVMotionInfo *)(&context->fn_12_8F80_fields.view_forward_motion.forward_motion),
                &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_vertical.vertical,
                &context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_vertical
                     .previous_vertical);
            bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits;
            next_bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits;
            bit_offset =
                context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset;
            words = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words;
            if ((horizontal_result | vertical_result) != 0) {
                break;
            }
        } else {
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_horizontal
                .previous_horizontal = 0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_previous_vertical
                .previous_vertical = 0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_horizontal.horizontal =
                0;
            context->fn_12_8F80_fields.view_forward_motion.forward_motion.fn_12_8F80_fields.view_vertical.vertical = 0;
        }
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 2) != 0) {
            s16 descriptor;
            u8 length;
            peek = bits >> 23;
            if (bit_offset > 23) {
                peek |= next_bits >> (55 - bit_offset);
            }
            descriptor = lbl_12_bss_691C[peek];
            context->fn_12_8F80_fields.view_cbp_mask.cbp_mask = ((u32)(u16)descriptor << 16) & 0xFFF00000;
            length = descriptor & 0xff;
            bit_offset += length;
            if (bit_offset >= 32) {
                bit_offset -= 32;
                bits = next_bits << bit_offset;
                next_bits = *words++;
            } else {
                bits <<= length;
            }
        } else {
            context->fn_12_8F80_fields.view_cbp_mask.cbp_mask = 0;
        }
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits = bits;
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits = next_bits;
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset = bit_offset;
        context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words = words;
        if ((context->fn_12_8F80_fields.view_field_344.field_344 & 1) != 0) {
            context->fn_12_8F80_fields.view_decode_intra_blocks.decode_intra_blocks(context);
            context->fn_12_8F80_fields.view_motion_intra.motion_intra(context);
        } else {
            if (context->fn_12_8F80_fields.view_cbp_mask.cbp_mask != 0) {
                context->fn_12_8F80_fields.view_decode_nonintra_blocks.decode_nonintra_blocks(context);
            }
            context->fn_12_8F80_fields.view_motion_forward.motion_forward(context);
            context->fn_12_8F80_fields.view_dc_predictor_y.dc_predictor_y = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cr.dc_predictor_cr = 0x400;
            context->fn_12_8F80_fields.view_dc_predictor_cb.dc_predictor_cb = 0x400;
        }
        if (--context->fn_12_8F80_fields.view_field_1324.field_1324 <= 0) {
            context->fn_12_8F80_fields.view_field_1324.field_1324 =
                context->fn_12_8F80_fields.view_condition_state.condition_state.fn_12_8F80_fields.view_decoder.decoder
                    .fn_12_8F80_fields.view_field_1AC.field_1AC;
            context->fn_12_8F80_fields.view_condition_state.condition_state.fn_12_8F80_fields.view_decoder.decoder.fn_12_8F80_fields
                .view_callback.callback(
                    context->fn_12_8F80_fields.view_condition_state.condition_state.fn_12_8F80_fields.view_decoder.decoder
                        .fn_12_8F80_fields.view_callback_argument.callback_argument);
        }
        bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bits.bits;
        next_bits = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_next_bits.next_bits;
        bit_offset = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_bit_offset.bit_offset;
        words = context->fn_12_8F80_fields.view_bit_reader.bit_reader.fn_12_8F80_fields.view_words.words;
        residual_offset = ((7) & (bit_offset));
        consumed = ((const u8 *)(words - 2) + ((bit_offset - residual_offset + 7) >> 3)) -
                   (const u8 *)context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data;
        if (context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_len.len - consumed <=
            0x800) {
            fn_800589BC( (const SJCK *)(const fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), consumed, (SJCK *)(fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), (SJCK *)(fn_12_8F80_2_SJCK *)(&refill_remainder));
            stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_put_chunk.put_chunk(
                stream, 0, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
            stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_unget_chunk.unget_chunk(
                stream, 1, &refill_remainder);
            stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_get_chunk.get_chunk(
                stream, 1, 0x7FFFFFFF, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
            mpvdec_InitMacroblockReader(
                context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data,
                residual_offset, &words, &bits, &next_bits, &bit_offset);
        }
        first_macroblock = 0;
    }
    context->fn_12_8F80_fields.view_field_12d0.field_12d0 = ((7) & (bit_offset));
    consumed = ((const u8 *)(words - 2) +
                ((bit_offset - context->fn_12_8F80_fields.view_field_12d0.field_12d0 + 7) >> 3)) -
               (const u8 *)context->fn_12_8F80_fields.view_header_chunk.header_chunk.fn_12_8F80_fields.fn_12_8F80_view_data.data;
    fn_800589BC( (const SJCK *)(const fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), consumed, (SJCK *)(fn_12_8F80_2_SJCK *)(&context->fn_12_8F80_fields.view_header_chunk.header_chunk), (SJCK *)(fn_12_8F80_2_SJCK *)(&final_remainder));
    stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_put_chunk.put_chunk(
        stream, 0, &context->fn_12_8F80_fields.view_header_chunk.header_chunk);
    stream->fn_12_8F80_fields.fn_12_8F80_view_interface.interface->fn_12_8F80_fields.fn_12_8F80_view_unget_chunk.unget_chunk(stream, 1,
                                                                                 &final_remainder);
    MPV_GoNextDelimSj( (SJ *)(fn_12_8F80_2_SJ *)(stream));
}

typedef void (*fn1_t)(void *);
typedef void (*fn0_t)(u32);

struct fn_12_9D08_ctx {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_c;
    u32 pad1[103];
    u32 unk_1ac;
    fn0_t unk_1b0;
    u32 unk_1b4;
    u32 pad2[57];
    fn1_t unk_29c;
    u32 pad3;
    fn1_t unk_2a4;
    u32 pad4[5];
    u32 unk_2bc;
    u32 pad5[18];
    s32 unk_308;
    s32 unk_30c;
    s32 unk_310;
    u32 pad6[1005];
    /* The buffered input chunk and bit offset within its first byte. */
    SJCK chunk;
    s32 unk_12d0;
    u32 pad7[8];
    s32 unk_12f4;
};


void fn_12_9D08(struct fn_12_9D08_ctx *arg0, SJ *arg1) {
    SJCK localA;
    SJCK localB;
    s32 sh8;
    u32 w0;
    u32 w1;
    s32 sh;
    u32 *ptr;
    u32 v_2;
    u32 v;
    u32 code;
    u32 t;
    s32 len;
    u8 run_code;
    s32 old;
    s32 n;

    arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->chunk);

    ptr = (u32 *)((u32)arg0->chunk.data & ~3);
    sh = ((u32)arg0->chunk.data - (u32)ptr) * 8;
    w0 = ptr[0] << sh;
    w1 = ptr[1];
    ptr += 2;
    sh += arg0->unk_12d0;
    if (sh >= 32) {
        sh -= 32;
        w0 = w1 << sh;
        w1 = ptr[0];
        ptr++;
    } else {
        w0 <<= arg0->unk_12d0;
    }

    for (;;) {
        v = w0 >> 9;
        if (sh > 9) {
            v |= w1 >> (41 - sh);
        }
        if (v == 0) {
            break;
        }
        old = arg0->unk_308;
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
                w1 = ptr[0];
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
                arg0->unk_308 += 0x21;
                continue;
            }
            break;
        }
        if (len == 0x24) {
            v_2 = -2;
        } else {
            arg0->unk_308 += len;
            arg0->unk_310 = t >> 10;
            if (arg0->unk_308 > arg0->unk_30c) {
                v_2 = -2;
            } else {
                v_2 = arg0->unk_308 - old;
            }
        }
        v_2 = v_2 + 0x10000;
        if ((u32)v_2 == 0xFFFE) {
            break;
        }
        if (arg0->unk_310 & 0x10) {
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
                w1 = ptr[0];
                ptr++;
            } else {
                v_2 = w0 >> 27;
                w0 <<= 5;
                sh += 5;
            }
            arg0->unk_2bc = v_2;
        }
        arg0->unk_0 = w0;
        arg0->unk_4 = w1;
        arg0->unk_8 = sh;
        arg0->unk_c = (u32)ptr;
        arg0->unk_29c(arg0);
        arg0->unk_2a4(arg0);
        if (--arg0->unk_12f4 <= 0) {
            arg0->unk_12f4 = arg0->unk_1ac;
            arg0->unk_1b0(arg0->unk_1b4);
        }
        w0 = arg0->unk_0;
        w1 = arg0->unk_4;
        sh = arg0->unk_8;
        ptr = (u32 *)arg0->unk_c;
        sh8 = sh & 7;
        n = (u32)ptr;
        n += ((sh - sh8 + 7) >> 3);
        n -= 8;
        n -= (u32)arg0->chunk.data;
        /* Split off the consumed prefix when fewer than 2 KiB remain. */
        if (arg0->chunk.len - n > 0x800) {
            continue;
        }
        fn_800589BC(&arg0->chunk, n, &arg0->chunk, &localA);
        arg1->interface->put_chunk(arg1, 0, &arg0->chunk);
        arg1->interface->unget_chunk(arg1, 1, &localA);
        arg1->interface->get_chunk(arg1, 1, 0x7FFFFFFF, &arg0->chunk);
        ptr = (u32 *)((u32)arg0->chunk.data & ~3);
        sh = ((u32)arg0->chunk.data - (u32)ptr) * 8;
        w0 = ptr[0] << sh;
        w1 = ptr[1];
        ptr += 2;
        sh += sh8;
        if (sh >= 32) {
            sh -= 32;
            w0 = w1 << sh;
            w1 = ptr[0];
            ptr++;
        } else {
            w0 <<= sh8;
        }
    }

    arg0->unk_12d0 = sh & 7;
    /* The reader runs two words ahead of the consumed bits. */
    n = (u32)ptr - 8 + ((sh - arg0->unk_12d0 + 7) >> 3) - (u32)arg0->chunk.data;
    fn_800589BC(&arg0->chunk, n, &arg0->chunk, &localB);
    arg1->interface->put_chunk(arg1, 0, &arg0->chunk);
    arg1->interface->unget_chunk(arg1, 1, &localB);
    MPV_GoNextDelimSj( (SJ *)((fn_12_8F80_SJ *)(SJ *)(arg1)));
}
