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

int ADX_DecodeSte4AsSte(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment);
int ADX_DecodeSte4AsMono(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment);

/* Every decoder here is plain C except for one thing: retail loads the parameters passed on the stack later than our
 * compiler does (docs/CRI_COMPILER.md). The pragma is a COMPILER STAND-IN: it keeps the unused values that stand in for that. */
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
     * the copies of the stack parameters, this unused value and `opt_dead_assignments off`. They mark the parameters'
     * slots as escaped, which gives retail's load order, and emit nothing. */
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
    escaped = (intptr_t)&random_state ^ (intptr_t)&random_multiplier ^ (intptr_t)&random_increment;
    return result;
}

int ADX_DecodeSte4AsSte(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment) {
    const s8 *src = input;
    int older_left;
    int older_right;
    int previous_right;
    int previous_left;
    int block;
    int packed_left;
    int packed_right;
    short gain_left;
    short gain_right;
    short code;
    int decoded;
    int num_blocks;
    int i;
    int increment;
    int multiplier;
    short *state;
    int escaped;

    num_blocks = num_samples / 2;
    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * the copies of the stack parameters, this unused value and `opt_dead_assignments off`. They mark the parameters'
     * slots as escaped, which gives retail's load order, and emit nothing. */
    state = random_state;
    multiplier = random_multiplier;
    increment = random_increment;
    escaped = (intptr_t)&random_state ^ (intptr_t)&random_multiplier ^ (intptr_t)&random_increment;
    previous_left = delay_left[0];
    older_left = delay_left[1];
    previous_right = delay_right[0];
    older_right = delay_right[1];
    for (block = 0; block < num_blocks; block++) {
        code = BE_S16(*(const short *)src);
        if (code & 0x8000) return block * 2;
        gain_left = ((code ^ *state) & 0x1fff) + 1;
        *state = *state * multiplier + increment;
        *state &= 0x7fff;
        code = BE_S16(*(const short *)(src + 18));
        if (code & 0x8000) return block * 2;
        gain_right = ((code ^ *state) & 0x1fff) + 1;
        *state = *state * multiplier + increment;
        *state &= 0x7fff;
        src += 2;
        for (i = 0; i < 16; i++) {
            packed_left = src[0];
            packed_right = src[18];
            src++;
            decoded = (packed_left >> 4) * gain_left +
                ((coefficient0 * previous_left + coefficient1 * older_left) >> 12);
            CLAMP_SAMPLE(decoded);
            older_left = previous_left;
            previous_left = decoded;
            decoded = (packed_right >> 4) * gain_right +
                ((coefficient0 * previous_right + coefficient1 * older_right) >> 12);
            CLAMP_SAMPLE(decoded);
            older_right = previous_right;
            previous_right = decoded;
            packed_left = adx_signed_nibble[packed_left & 15];
            packed_right = adx_signed_nibble[packed_right & 15];
            *output_left++ = previous_left;
            *output_right++ = previous_right;
            decoded = packed_left * gain_left +
                ((coefficient0 * previous_left + coefficient1 * older_left) >> 12);
            CLAMP_SAMPLE(decoded);
            older_left = previous_left;
            previous_left = decoded;
            decoded = packed_right * gain_right +
                ((coefficient0 * previous_right + coefficient1 * older_right) >> 12);
            CLAMP_SAMPLE(decoded);
            older_right = previous_right;
            previous_right = decoded;
            *output_left++ = previous_left;
            *output_right++ = previous_right;
        }
        src += 18;
    }
    delay_left[0] = previous_left;
    delay_left[1] = older_left;
    delay_right[0] = previous_right;
    delay_right[1] = older_right;
    return num_samples;
}

int ADX_DecodeSte4AsMono(const s8 *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment) {
    const s8 *src = input;
    int older_left;
    int older_right;
    int previous_right;
    int previous_left;
    int block;
    int packed_left;
    int packed_right;
    short gain_left;
    short gain_right;
    short code;
    int decoded;
    int num_blocks;
    int i;
    int increment;
    int multiplier;
    short *state;
    int escaped;

    num_blocks = num_samples / 2;
    /* WARNING: compiler-diff device, not original code (suspected CRI compiler difference, docs/CRI_COMPILER.md):
     * the copies of the stack parameters, this unused value and `opt_dead_assignments off`. They mark the parameters'
     * slots as escaped, which gives retail's load order, and emit nothing. */
    state = random_state;
    multiplier = random_multiplier;
    increment = random_increment;
    escaped = (intptr_t)&random_state ^ (intptr_t)&random_multiplier ^ (intptr_t)&random_increment;
    previous_left = delay_left[0];
    older_left = delay_left[1];
    previous_right = delay_right[0];
    older_right = delay_right[1];
    for (block = 0; block < num_blocks; block++) {
        code = BE_S16(*(const short *)src);
        if (code & 0x8000) return block * 2;
        gain_left = ((code ^ *state) & 0x1fff) + 1;
        *state = *state * multiplier + increment;
        *state &= 0x7fff;
        code = BE_S16(*(const short *)(src + 18));
        if (code & 0x8000) return block * 2;
        gain_right = ((code ^ *state) & 0x1fff) + 1;
        *state = *state * multiplier + increment;
        *state &= 0x7fff;
        src += 2;
        for (i = 0; i < 16; i++) {
            packed_left = src[0];
            packed_right = src[18];
            src++;
            decoded = (packed_left >> 4) * gain_left +
                ((coefficient0 * previous_left + coefficient1 * older_left) >> 12);
            CLAMP_SAMPLE(decoded);
            older_left = previous_left;
            previous_left = decoded;
            decoded = (packed_right >> 4) * gain_right +
                ((coefficient0 * previous_right + coefficient1 * older_right) >> 12);
            CLAMP_SAMPLE(decoded);
            older_right = previous_right;
            previous_right = decoded;
            decoded = (previous_left + previous_right) * 7 / 10;
            CLAMP_SAMPLE(decoded);
            packed_left = adx_signed_nibble[packed_left & 15];
            packed_right = adx_signed_nibble[packed_right & 15];
            *output_left++ = *output_right++ = decoded;
            decoded = packed_left * gain_left +
                ((coefficient0 * previous_left + coefficient1 * older_left) >> 12);
            CLAMP_SAMPLE(decoded);
            older_left = previous_left;
            previous_left = decoded;
            decoded = packed_right * gain_right +
                ((coefficient0 * previous_right + coefficient1 * older_right) >> 12);
            CLAMP_SAMPLE(decoded);
            older_right = previous_right;
            previous_right = decoded;
            decoded = (previous_left + previous_right) * 7 / 10;
            CLAMP_SAMPLE(decoded);
            *output_left++ = *output_right++ = decoded;
        }
        src += 18;
    }
    delay_left[0] = previous_left;
    delay_left[1] = older_left;
    delay_right[0] = previous_right;
    delay_right[1] = older_right;
    return num_samples;
}

/* The body is MK Deception's ADX_DecodeMono4 (CC0). */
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
     * the copy of the stack parameter, this unused value and `opt_dead_assignments off`. They mark the parameter's
     * slot as escaped, which gives retail's load order, and emit nothing. */
    increment = random_increment;
    escaped = (intptr_t)&random_increment ^ num_blocks;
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
    delay[0] = previous;
    delay[1] = older;
    return num_blocks;
}
#pragma opt_dead_assignments reset
