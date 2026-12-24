#include "types.h"
#include "byte_order.h"

extern int adx_decode_ste_as_mono_sw;
const int adx_signed_nibble[16] __attribute__((aligned(32))) = {
    0, 1, 2, 3, 4, 5, 6, 7, -8, -7, -6, -5, -4, -3, -2, -1
};

#define CLAMP_SAMPLE(x)                 \
    if (x > 32767 || x < -32768) {  \
        if (x < -32768) {             \
            x = -32768;               \
        } else if (x > 32767) {       \
            x = 32767;                \
        }                               \
    }

/* Two-tap history prediction, converted from the coefficients' twelve fractional bits. */
static inline int PredictSample(int c0, int c1, int high, int previous) {
    int value = c0 * high;
    value += c1 * previous;
    return value >> 12;
}

int ADX_DecodeSte4AsSte(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment);
int ADX_DecodeSte4AsMono(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment);

/* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
 * keeps the dead address compares below alive until register allocation. */
#pragma opt_dead_assignments off
int ADX_DecodeSte4(const s8 *input, int num_samples, short *output_l, short delay_l[2],
                short *output_r, short delay_r[2], short coefficient0, short coefficient1,
                short *random_state, short random_multiplier, short random_increment) {
    int result;
    int escaped;
    short increment;
    short multiplier;
    short *state;

    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * copies of the stack parameters, needed by the address compares below. */
    state = random_state;
    multiplier = random_multiplier;
    increment = random_increment;
    if (adx_decode_ste_as_mono_sw == 0) {
        result = ADX_DecodeSte4AsSte(input, num_samples, output_l, delay_l, output_r, delay_r,
                             coefficient0, coefficient1, state, multiplier, increment);
    } else {
        result = ADX_DecodeSte4AsMono(input, num_samples, output_l, delay_l, output_r, delay_r,
                             coefficient0, coefficient1, state, multiplier, increment);
    }
    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * dead compares of the stack-parameter addresses. They mark the slots as escaped, which gives retail's load
     * order, and emit nothing. */
    escaped = (intptr_t)&random_state == result;
    escaped = (intptr_t)&random_multiplier == result;
    escaped = (intptr_t)&random_increment == result;
    return result;
}
#pragma opt_dead_assignments reset

/* Part of the device marked at the end compares of ADX_DecodeSte4AsSte: keeps those dead
 * compares alive until register allocation. */
#pragma opt_dead_assignments off
int ADX_DecodeSte4AsSte(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment) {
    int multiplier;
    short *state;
    short increment;
    int c0;
    int c1;
    int older_left;
    int older_right;
    int previous_right;
    int previous_left;
    int block;
    int packed_left;
    int packed_right;
    short gain_left;
    short gain_right;
    int i;
    int escaped;

    /* Part of the device marked at the end compares: copies of the stack parameters, needed by those compares. */
    state = random_state;
    c1 = coefficient1;
    c0 = coefficient0;
    multiplier = random_multiplier;
    increment = random_increment;
    previous_left = delay_left[0];
    older_left = delay_left[1];
    previous_right = delay_right[0];
    older_right = delay_right[1];
    for (block = 0; block < num_samples / 2; block++) {
        short code;

        code = BE_S16(*(const short *)input);
        if (code & 0x8000) return block * 2;
        gain_left = ((code ^ *state) & 0x1fff) + 1;
        *state = increment + *state * multiplier;
        *state &= 0x7fff;
        code = BE_S16(*(const short *)(input + 18));
        if (code & 0x8000) return block * 2;
        gain_right = ((code ^ *state) & 0x1fff) + 1;
        *state = increment + *state * multiplier;
        *state &= 0x7fff;
        input += 2;
        for (i = 0; i < 16; i++) {
            int decoded_right;
            int low_left;
            int low_right;

            packed_left = input[0];
            packed_right = input[18];
            input++;
            older_left = (packed_left >> 4) * gain_left +
                ((c0 * previous_left + c1 * older_left) >> 12);
            CLAMP_SAMPLE(older_left);
            decoded_right = (packed_right >> 4) * gain_right;
            decoded_right += (c0 * previous_right + c1 * older_right) >> 12;
            CLAMP_SAMPLE(decoded_right);
            output_left[0] = older_left;
            low_left = adx_signed_nibble[packed_left & 15];
            output_right[0] = decoded_right;
            low_right = adx_signed_nibble[packed_right & 15];
            previous_left = low_left * gain_left +
                PredictSample(c0, c1, older_left, previous_left);
            CLAMP_SAMPLE(previous_left);
            previous_right = low_right * gain_right +
                PredictSample(c0, c1, decoded_right, previous_right);
            CLAMP_SAMPLE(previous_right);
            output_left[1] = previous_left;
            older_right = decoded_right;
            output_left += 2;
            output_right[1] = previous_right;
            output_right += 2;
        }
        input += 18;
    }
    /* WARNING: compiler-diff device, not original code: dead compares of the stack-parameter addresses, kept by
     * `opt_dead_assignments off` around this function. They change the whole allocation, beyond the escape in
     * docs/CRI_COMPILER.md. */
    escaped = (intptr_t)&random_state == num_samples;
    escaped = (intptr_t)&random_multiplier == num_samples;
    escaped = (intptr_t)&random_increment == num_samples;
    delay_left[0] = previous_left;
    delay_left[1] = older_left;
    delay_right[0] = previous_right;
    delay_right[1] = older_right;
    return num_samples;
}
#pragma opt_dead_assignments reset

/* WARNING: compiler-diff device, not original code: keeps the dead arm in the inner loop and the parameter copies
 * alive until register allocation. */
#pragma opt_propagation off
/* Part of the device marked at the end compares of ADX_DecodeSte4AsMono: keeps
 * those dead compares alive until register allocation. */
#pragma opt_dead_assignments off
int ADX_DecodeSte4AsMono(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment) {
    const s8 *src = input;
    short *dst_left = output_left;
    short *dst_right = output_right;
    int multiplier;
    short *state;
    short increment;
    int c0;
    int c1;
    int older_left;
    int older_right;
    int previous_right;
    int previous_left;
    int block;
    int packed_left;
    int packed_right;
    short gain_left;
    short gain_right;
    int i;
    int num_blocks;
    int escaped;

    num_blocks = num_samples / 2;
    /* Part of the device marked at the end compares: copies of the stack parameters, needed by those compares. */
    state = random_state;
    c1 = coefficient1;
    c0 = coefficient0;
    multiplier = random_multiplier;
    increment = random_increment;
    previous_left = delay_left[0];
    older_left = delay_left[1];
    previous_right = delay_right[0];
    older_right = delay_right[1];
    for (block = 0; block < num_blocks; block++) {
        short code;

        code = BE_S16(*(const short *)src);
        if (code & 0x8000) return block * 2;
        gain_left = ((code ^ *state) & 0x1fff) + 1;
        *state = increment + *state * multiplier;
        *state &= 0x7fff;
        code = BE_S16(*(const short *)(src + 18));
        if (code & 0x8000) return block * 2;
        gain_right = ((code ^ *state) & 0x1fff) + 1;
        *state = increment + *state * multiplier;
        *state &= 0x7fff;
        src += 2;
        for (i = 0; i < 16; i++) {
            int decoded_right;
            int low_left;
            int low_right;
            int mixed;
            int product;
            int sum;
            int shifted;
            int zero;

            packed_left = src[0];
            packed_right = src[18];
            src++;
            older_left = (packed_left >> 4) * gain_left +
                ((c0 * previous_left + c1 * older_left) >> 12);
            CLAMP_SAMPLE(older_left);
            decoded_right = (packed_right >> 4) * gain_right +
                ((c0 * previous_right + c1 * older_right) >> 12);
            CLAMP_SAMPLE(decoded_right);
            older_right = decoded_right;
            mixed = (older_left + decoded_right) * 7 / 10;
            CLAMP_SAMPLE(mixed);
            dst_right[0] = mixed;
            dst_left[0] = mixed;
            low_left = adx_signed_nibble[packed_left & 15];
            low_right = adx_signed_nibble[packed_right & 15];
            /* WARNING: compiler-diff device, not original code: the split prediction and the dead `zero` arm fix the
             * inner loop's register order. The honest form is one expression and CLAMP_SAMPLE. Technique (not code)
             * from the RE4 decomp (adonis-singh/re4). */
            product = low_left * gain_left;
            sum = c0 * older_left + c1 * previous_left;
            shifted = sum >> 12;
            previous_left = product + shifted;
            if (previous_left > 32767 || previous_left < -32768) {
                if (previous_left < -32768) {
                    previous_left = -32768;
                } else if (previous_left > 32767) {
                    previous_left = 32767;
                }
                zero = 0;
                if (zero != 0) {
                    older_right = shifted + 1;
                    older_left = sum;
                }
            }

            previous_right = low_right * gain_right +
                ((c0 * older_right + c1 * previous_right) >> 12);
            CLAMP_SAMPLE(previous_right);
            mixed = (previous_left + previous_right) * 7 / 10;
            CLAMP_SAMPLE(mixed);
            dst_right[1] = mixed;
            dst_left[1] = mixed;
            dst_left += 2;
            dst_right += 2;
        }
        src += 18;
    }
    /* WARNING: compiler-diff device, not original code: dead compares of the stack-parameter addresses, kept by
     * `opt_dead_assignments off`, as in ADX_DecodeSte4AsSte. */
    escaped = (intptr_t)&random_state == num_samples;
    escaped = (intptr_t)&random_multiplier == num_samples;
    escaped = (intptr_t)&random_increment == num_samples;
    delay_left[0] = previous_left;
    delay_left[1] = older_left;
    delay_right[0] = previous_right;
    delay_right[1] = older_right;
    return num_samples;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset

/* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
 * keeps the dead address compare below alive until register allocation. */
#pragma opt_dead_assignments off
int ADX_DecodeMono4(const s8 *input, int num_blocks, short *output, short delay[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment) {
    int block;
    int i;
    int older;
    int previous;
    int code;
    int key;
    short gain;
    int packed;
    int decoded;
    int quantized;
    int escaped;
    int increment;

    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * a copy of random_increment, needed by the address compare below. The rest of the body is MK Deception's
     * ADX_DecodeMono4 (CC0). */
    increment = random_increment;
    previous = delay[0];
    older = delay[1];
    for (block = 0; block < num_blocks; block++) {
        code = BE_S16(*(const short *)input);
        if (code & 0x8000) return block;
        key = *random_state;
        gain = ((code ^ key) & 0x1fff) + 1;
        key = increment + key * random_multiplier;
        *random_state = key;
        *random_state = *random_state & 0x7fff;
        input += 2;
        for (i = 0; i < 16; i++) {
            packed = input[0];
            input++;
            decoded = (packed >> 4) * gain +
                ((coefficient0 * previous + coefficient1 * older) >> 12);
            CLAMP_SAMPLE(decoded);
            quantized = adx_signed_nibble[packed & 15];
            output[0] = decoded;
            previous = quantized * gain +
                ((coefficient0 * decoded + coefficient1 * previous) >> 12);
            CLAMP_SAMPLE(previous);
            output[1] = previous;
            older = decoded;
            output += 2;
        }
    }
    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * a dead compare of the stack parameter's address. It marks the slot as escaped, which gives retail's load
     * order, and emits nothing. */
    escaped = (intptr_t)&random_increment == num_blocks;
    delay[0] = previous;
    delay[1] = older;
    return num_blocks;
}
#pragma opt_dead_assignments reset
