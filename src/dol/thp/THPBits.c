#include "ppc_intrinsics.h"
#include "thp_decoder.h"

#pragma opt_propagation off
#pragma peephole off
u32 fn_8003D42C(THPDecoder *decoder) {
    u32 bit;
    u32 position;
    u8 *cursor;
    u8 *next;
    if (decoder->bitPos == 33) {
        cursor = decoder->ptr;
        {
            u32 state = 26;
            bit = *cursor;
            decoder->bitPos = state;
        }
        if (bit != 255) {
            next = cursor + 1;
            decoder->bitBuffer = bit;
            bit = (bit >> 7) & 1;
            decoder->ptr = next;
        } else {
            /* Resume marker scanning at its shared test. */
            goto test;
retry:
            cursor--;
test:
            if (cursor[1] != 0) {
                bit = cursor[2];
                cursor += 3;
                if (bit == 255) {
                    /* Skip another marker triple. */
                    goto retry;
                }
                decoder->bitBuffer = bit;
                bit = (bit >> 7) & 1;
                decoder->ptr = cursor;
            } else {
                cursor += 2;
                decoder->bitBuffer = bit;
                bit = (bit >> 7) & 1;
                decoder->ptr = cursor;
            }
        }
    } else {
        position = decoder->bitPos;
        bit = decoder->bitBuffer;
        decoder->bitPos = position + 1;
        bit = PPC_RLWNM(bit, position, 31, 31);
    }
    return bit;
}
#pragma peephole reset

