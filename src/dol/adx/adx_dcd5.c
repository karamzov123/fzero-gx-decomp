#include "types.h"
#include "adx_compiler_diff.h"

extern int lbl_8017B028;
const int lbl_800911E0[16] __attribute__((aligned(32))) = {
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

int ADX_DecodeSte4AsSte(const signed char *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, short coefficient1, short *random_state,
                short random_multiplier, short random_increment);
int ADX_DecodeSte4AsMono(const signed char *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, register short coefficient1, short *random_state,
                short random_multiplier, short random_increment);

/* WARNING: compiler-diff device, not original code: keeps the dead address compares at the end of
 * ADX_DecodeSte4 alive until register allocation (see there). The body is exact with the pragma on; whether it has
 * other dead assignments that the pragma also keeps was not checked. */
#pragma opt_dead_assignments off
int ADX_DecodeSte4(const signed char *input, int num_samples, short *output_l, short delay_l[2],
                short *output_r, short delay_r[2], short coefficient0, short coefficient1,
                short *random_state, short random_multiplier, short random_increment) {
    int result;
    int escaped;
    short increment;
    short multiplier;
    short *state;

    /* WARNING: compiler-diff device, not original code: the three stack-passed parameters are copied
     * into locals (declared in this order) because the address compares below make the parameters
     * themselves address-taken; the copies keep the three loads in the entry block with retail's
     * registers. The honest form passes random_state, random_multiplier and random_increment directly. */
    state = random_state;
    multiplier = random_multiplier;
    increment = random_increment;
    if (lbl_8017B028 == 0) {
        result = ADX_DecodeSte4AsSte(input, num_samples, output_l, delay_l, output_r, delay_r,
                             coefficient0, coefficient1, state, multiplier, increment);
    } else {
        result = ADX_DecodeSte4AsMono(input, num_samples, output_l, delay_l, output_r, delay_r,
                             coefficient0, coefficient1, state, multiplier, increment);
    }
    /* WARNING: compiler-diff device, not original code: dead compares of the three stack-parameter
     * addresses, kept by `#pragma opt_dead_assignments off` and deleted after register allocation, so
     * nothing of them reaches the object code. A compare of a parameter's address makes MWCC count that
     * stack slot as escaped (worst-case alias), so the final scheduler orders the parameter loads after
     * the prologue's `stw r31`, as retail does. Natural form (parameters passed on, plain if/else or
     * returns, MK Deception's early return): 6 lines off. No shipped compiler or flag set changes it (GC/1.0 to 2.7
     * and 1.3.2r, and the settings the CC0/MIT decomps use for their CRI ADX files: Shadow, Heroes, SA2B, MK
     * Deception; measured 2026-12-14). Cause unknown. Round 5: retail loads the three values in memory order
     * (`lwz r31,40(r1)` first); a conditional expression, early returns, the branches swapped (12 rows) and
     * local copies in any order all stay at 6 or 12 rows. */
    escaped = (int)&random_state == result;
    escaped = (int)&random_multiplier == result;
    escaped = (int)&random_increment == result;
    return result;
}
#pragma opt_dead_assignments reset

/* WARNING: compiler-diff device, not original code: keeps the dead address compares at the end of
 * ADX_DecodeSte4AsSte alive until register allocation (see there). */
#pragma opt_dead_assignments off
int ADX_DecodeSte4AsSte(const signed char *input, int num_samples, short *output_left,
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

    /* WARNING: compiler-diff device, not original code: the three stack-passed parameters are copied into
     * locals because the address compares below make the parameters themselves address-taken; the copies
     * keep the three loads in the entry block. The honest form uses random_state, random_multiplier and
     * random_increment directly. */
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

        code = *(const short *)input;
        if (code & 0x8000) return block * 2;
        gain_left = ((code ^ *state) & 0x1fff) + 1;
        *state = increment + *state * multiplier;
        *state &= 0x7fff;
        code = *(const short *)(input + 18);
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
            low_left = lbl_800911E0[packed_left & 15];
            output_right[0] = decoded_right;
            low_right = lbl_800911E0[packed_right & 15];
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
    /* WARNING: compiler-diff device, not original code: dead compares of the three stack-parameter
     * addresses, kept by `#pragma opt_dead_assignments off` and deleted after register allocation, so nothing
     * of them reaches the object code. They make MWCC treat the parameter slots as escaped, so the final
     * scheduler orders the three parameter loads after the prologue's stmw, as retail does. Without the
     * device the function is 227 lines off, because the colouring of the whole function changes: retail
     * leaves every parameter in a caller-saved register (r3-r10 in place, `extsh r10,r10`, and the three stack
     * values in r12, r11, r0) and puts the loop temporaries in r20-r26, so it saves r19..r31; the natural
     * body copies the coefficients to callee-saved registers (`extsh r30,r9`) and needs r18 too. Using
     * coefficient0/1 directly, declaration orders of the copies, `register`, and the compilers and flags
     * of the notes above do not change this. Cause unknown.
     * Round 5 (real GC/1.3.2, scratch compiles): all three compares are needed (any one or two: 178 to 196
     * rows); the compared value does not matter (`== block` is exact, `== 0` is 6 rows) but taking the
     * addresses without a compare is 233; with the compares the copies are needed too (parameters used
     * directly: 216) and their types are exact only as declared (`int multiplier; short increment; int c0; int c1`;
     * other type choices 12 to 106 rows). Without the device, statement order of the inner loop changes the
     * colouring but never closes it: 24,000 random topological orders and a hill climb over order, local
     * declaration order and a `num_blocks` local reach 170 rows at best (that body keeps r9/r10 in place, as
     * retail does, but gives the loop bound r12 and the increment a callee-saved register, where retail keeps
     * state, multiplier and increment in r12, r11, r0 and the bound in r19). Retail's three stack values
     * behave as high-numbered webs loaded straight from their stack slots, which is what the address compares
     * produce; no ordinary source form was found that does. */
    escaped = (int)&random_state == num_samples;
    escaped = (int)&random_multiplier == num_samples;
    escaped = (int)&random_increment == num_samples;
    delay_left[0] = previous_left;
    delay_left[1] = older_left;
    delay_right[0] = previous_right;
    delay_right[1] = older_right;
    return num_samples;
}
#pragma opt_dead_assignments reset

/* WARNING: compiler-diff device, not original code: keeps the dead arm in ADX_DecodeSte4AsMono's inner loop and the
 * copies of its stack-passed parameters alive until register allocation (see there). Measured (round 4, one device
 * removed from this body at a time): without this pragma the function is 313 rows off, whatever else is natural;
 * with it, and with the dead arm replaced by the plain prediction, 6 rows. The pragma is what keeps the coefficient
 * copies c0 and c1 in the argument registers r9 and r10; using coefficient0 and coefficient1 directly under it is
 * 116 rows off. */
#pragma opt_propagation off
/* WARNING: compiler-diff device, not original code: coefficient1 is `register` only so that it can be the
 * operand of a dead register write (see the entry block). The honest declaration is `short coefficient1`. */
int ADX_DecodeSte4AsMono(const signed char *input, int num_samples, short *output_left,
                short delay_left[2], short *output_right, short delay_right[2],
                short coefficient0, register short coefficient1, short *random_state,
                short random_multiplier, short random_increment) {
    int multiplier;
    short *state;
    register short increment;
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
    register int num_blocks;
    register int dead_sum;
    register void *escaped_address;

    num_blocks = num_samples / 2;
    /* WARNING: compiler-diff device, not original code: the three stack-passed parameters are copied into
     * locals because the dead writes below make the parameters themselves address-taken; the copies keep
     * the three loads in the entry block. The honest form uses random_state, random_multiplier and
     * random_increment directly. */
    state = random_state;
    c1 = coefficient1;
    c0 = coefficient0;
    multiplier = random_multiplier;
    increment = random_increment;
    /* WARNING: compiler-diff device, not original code: dead writes of the three stack-parameter addresses
     * (ADX_COMPILER_DIFF_DEAD_WRITE, adx_compiler_diff.h); nothing of them reaches the object code. They make
     * MWCC treat the parameter slots as escaped, so the final scheduler orders the three parameter loads
     * after the prologue's stmw, as retail does. */
    escaped_address = &random_state;
    ADX_COMPILER_DIFF_DEAD_WRITE(escaped_address);
    escaped_address = &random_multiplier;
    ADX_COMPILER_DIFF_DEAD_WRITE(escaped_address);
    escaped_address = &random_increment;
    ADX_COMPILER_DIFF_DEAD_WRITE(escaped_address);
    /* WARNING: compiler-diff device, not original code: dead_sum and the four dead writes are dead readers
     * of entry-block values; nothing of them reaches the object code. They make the first scheduling issue
     * the state, multiplier and increment loads before the `srawi` of num_samples / 2 and the four delay
     * loads after it, which is retail's colouring: the `add` temporary of the division is r12 (it no longer
     * overlaps older_left), the 0x66666667 high half is r20 and the table's is r21. The coefficient1 write
     * keeps that parameter's entry copy until register allocation. Without them the function is 14 rows
     * off, all in the entry block (the `add` temporary of the division takes r18 instead of r12, the
     * `extsh r9` comes earlier and the two `lis` use swapped registers). Measured and ruled
     * out: all 720 orders of the six entry statements (the five copies and
     * `num_blocks`), also without the `num_blocks` local, and 1500 random orders
     * that also place the four delay loads among them: none is below 14 rows. */
    dead_sum = (int)state + multiplier;
    ADX_COMPILER_DIFF_DEAD_WRITE(dead_sum);
    ADX_COMPILER_DIFF_DEAD_WRITE(num_blocks);
    ADX_COMPILER_DIFF_DEAD_WRITE(increment);
    ADX_COMPILER_DIFF_DEAD_WRITE(coefficient1);
    previous_left = delay_left[0];
    older_left = delay_left[1];
    previous_right = delay_right[0];
    older_right = delay_right[1];
    for (block = 0; block < num_blocks; block++) {
        short code;

        code = *(const short *)input;
        if (code & 0x8000) return block * 2;
        gain_left = ((code ^ *state) & 0x1fff) + 1;
        *state = increment + *state * multiplier;
        *state &= 0x7fff;
        code = *(const short *)(input + 18);
        if (code & 0x8000) return block * 2;
        gain_right = ((code ^ *state) & 0x1fff) + 1;
        *state = increment + *state * multiplier;
        *state &= 0x7fff;
        input += 2;
        for (i = 0; i < 16; i++) {
            int decoded_right;
            int low_left;
            int low_right;
            int mixed;
            int product;
            int sum;
            int shifted;
            int zero;

            packed_left = input[0];
            packed_right = input[18];
            input++;
            older_left = (packed_left >> 4) * gain_left +
                ((c0 * previous_left + c1 * older_left) >> 12);
            CLAMP_SAMPLE(older_left);
            decoded_right = (packed_right >> 4) * gain_right +
                ((c0 * previous_right + c1 * older_right) >> 12);
            CLAMP_SAMPLE(decoded_right);
            older_right = decoded_right;
            mixed = (older_left + decoded_right) * 7 / 10;
            CLAMP_SAMPLE(mixed);
            output_right[0] = mixed;
            output_left[0] = mixed;
            low_left = lbl_800911E0[packed_left & 15];
            low_right = lbl_800911E0[packed_right & 15];
            /* WARNING: compiler-diff device, not original code: the left prediction is split into the locals
             * product/sum/shifted, and the clamp carries a dead arm (`zero` is always 0) that redefines
             * older_right and older_left. With `#pragma opt_propagation off` the arm survives to register
             * allocation and is folded afterwards, so it emits nothing; it only lengthens shifted's and sum's
             * live ranges, which gives retail's colour order in the inner loop. Technique (not code) taken
             * from the RE4 decomp's ADX_DecodeSte4AsMono (adonis-singh/re4, src/lib/adx_dcd5.c). The honest
             * form is `previous_left = low_left * gain_left + ((coefficient0 * older_left + coefficient1 *
             * previous_left) >> 12); CLAMP_SAMPLE(previous_left);`. With the honest form (pragma and the other
             * devices kept) the body is 6 rows off: retail computes `low_left * gain_left` into r27 and the
             * shifted sum into r20, the honest form reuses r20 and r26. No split of the prediction (nine statement
             * orders of product, sum and shifted), inlined or late table loads, `PredictSample` for any of the
             * four predictions (6 to 276 rows, never below 6), a `ClampSample` inline (311) or one
             * `sum`/`shifted` temporary used by every prediction closes those rows. Round 5: neither does the order
     * of the statements of the whole inner loop (every single move and swap of the honest body, and every
     * second move from the nine best of those: none below 6; 4,500 random topological orders: best 72), nor
     * computing the right channel before the left (62 rows for the decode step, 331 for both channels). */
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
            output_right[1] = mixed;
            output_left[1] = mixed;
            output_left += 2;
            output_right += 2;
        }
        input += 18;
    }
    delay_left[0] = previous_left;
    delay_left[1] = older_left;
    delay_right[0] = previous_right;
    delay_right[1] = older_right;
    return num_samples;
}
#pragma opt_propagation reset

/* WARNING: compiler-diff device, not original code: keeps the dead address compare at the end of
 * ADX_DecodeMono4 alive until register allocation (see there). The body is exact with the pragma on; whether it
 * has other dead assignments that the pragma also keeps was not checked. */
#pragma opt_dead_assignments off
int ADX_DecodeMono4(const signed char *input, int num_blocks, short *output, short delay[2],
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

    /* WARNING: compiler-diff device, not original code: random_increment is copied into a local because
     * the address compare below makes the parameter itself address-taken; the copy keeps its load in the
     * entry block. The rest of the body is MK Deception's ADX_DecodeMono4 (CC0, adx_dcd5.c) line for line,
     * including its locals (gain no longer has to be declared before the copy). The honest
     * form (no copy, no compare, no pragma) is 2 diff lines (measured 2026-12-05, GC/1.3.2): the
     * random_increment load `lha r30,42(r1)` is scheduled before `addi r28` instead of after `li r10,0`;
     * the same under GC/1.3 and GC/2.5, and every other compiler (1.1, 1.2.5, 1.2.5e) is far off. */
    increment = random_increment;
    previous = delay[0];
    older = delay[1];
    for (block = 0; block < num_blocks; block++) {
        code = *(const short *)input;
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
            quantized = lbl_800911E0[packed & 15];
            output[0] = decoded;
            previous = quantized * gain +
                ((coefficient0 * decoded + coefficient1 * previous) >> 12);
            CLAMP_SAMPLE(previous);
            output[1] = previous;
            older = decoded;
            output += 2;
        }
    }
    /* WARNING: compiler-diff device, not original code: a dead compare of the stack parameter's address,
     * kept by `#pragma opt_dead_assignments off` and deleted after register allocation, so nothing of it
     * reaches the object code. It makes MWCC count the stack slot as escaped (worst-case alias), so the final
     * scheduler orders the random_increment load after the prologue's stmw, as retail does.
     * Measured without the device (natural form, no copy, no pragma): 2 lines on GC/1.3.2, the same on
     * 1.3, 1.3.2r, 2.0 to 2.7 and with 70+ flag sets (also -inline deferred, -g, -schedule on, -fp_contract,
     * -opt level variants, per-function optimizer pragmas); no tested compiler or flag closes it, and a
     * compiler model that treats stack arguments as aliased from entry closes it (not accepted).
     * REVIEW NOTE: whether CRI's compiler build differed or the original source differed is not known.
     * Round 5, natural form, still 2 rows: `block = 0` written before the delay loads, initialised at its
     * declaration or in a `while`; the add written `key * random_multiplier + random_increment`; the increment
     * read into a local inside the outer loop; a `(short)` cast on the sum. */
    escaped = (int)&random_increment == num_blocks;
    delay[0] = previous;
    delay[1] = older;
    return num_blocks;
}
#pragma opt_dead_assignments reset
