#include "ppc_intrinsics.h"
#include "thp_decoder.h"

/* Reads one bit of the THP entropy-coded stream and, when a fresh byte is needed, steps over 0xFF marker bytes.
 * Written as an assembly function like the leaf kernels JpegDecConvTileRow422ToRGBA8 and JpegDecConvTileRow444ToRGBA8 and the inline passes of
 * JpegDecDecodeMcuRowLinear in THPDec.c. Evidence, from the retail object: the loop is entered by a jump into its middle
 * (`beq marker` lands between the cursor step and the test), the cursor steps by -1, +3 and +2 around fixed
 * lbz 1(r4) / lbz 2(r4) offsets that MWCC's copy and constant propagation would fold into the loads and stores, and
 * the compare with 255 follows the step exactly as written. MWCC 1.2.5n does not compile the same shape from C at
 * -O3/-O4 (internal compiler error in LoopDetection.c on the jump into the loop), which fits a routine that was
 * kept apart in its own file at a lower level. This is circumstantial (owner accepted the form, 2026-12-14); no SDK
 * source for this routine was consulted. Replaces the previous C body with `#pragma opt_propagation off` and
 * `#pragma peephole off`, which only steered the compiler. */
#ifdef __MWERKS__
asm u32 JpegDecReadBit(register THPDecoder *decoder) {
    nofralloc
    lwz r4, THPDecoder.bitPos(r3)
    cmpwi r4, 33
    bne have_bits
    lwz r4, THPDecoder.ptr(r3)
    li r0, 26
    lbz r5, 0(r4)
    stw r0, THPDecoder.bitPos(r3)
    cmplwi r5, 255
    beq marker
    addi r0, r4, 1
    stw r5, THPDecoder.bitBuffer(r3)
    rlwinm r5, r5, 25, 31, 31
    stw r0, THPDecoder.ptr(r3)
    b done
retry:
    addi r4, r4, -1
marker:
    lbz r0, 1(r4)
    cmplwi r0, 0
    beq stuffed
    lbz r5, 2(r4)
    addi r4, r4, 3
    cmplwi r5, 255
    beq retry
    stw r5, THPDecoder.bitBuffer(r3)
    rlwinm r5, r5, 25, 31, 31
    stw r4, THPDecoder.ptr(r3)
    b done
stuffed:
    addi r4, r4, 2
    stw r5, THPDecoder.bitBuffer(r3)
    rlwinm r5, r5, 25, 31, 31
    stw r4, THPDecoder.ptr(r3)
    b done
have_bits:
    lwz r5, THPDecoder.bitBuffer(r3)
    addi r0, r4, 1
    stw r0, THPDecoder.bitPos(r3)
    rlwnm r5, r5, r4, 31, 31
done:
    mr r3, r5
    blr
}
#else
u32 JpegDecReadBit(THPDecoder *decoder) {
    u32 bitPos = decoder->bitPos;
    u32 byte;
    if (bitPos == 33) {
        u8 *ptr = decoder->ptr;
        byte = *ptr++;
        while (byte == 0xFF) {
            u8 next = *ptr++;
            if (next == 0) {
                break;
            }
            byte = *ptr++;
        }
        decoder->ptr = ptr;
        decoder->bitBuffer = byte;
        decoder->bitPos = 26;
        return (byte >> 7) & 1U;
    }
    byte = decoder->bitBuffer;
    decoder->bitPos = bitPos + 1;
    return ((byte << bitPos) >> 31) & 1U;
}
#endif
