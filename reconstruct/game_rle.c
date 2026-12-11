/* RECONSTRUCTED (exact) — 2-bit RLE sprite decoder, Stage 3
 * source: ../analysis/decomp/05677D.asm.txt (sub_5677D @0x5677D-0x567FD)
 *         ../analysis/decomp/05677D.c
 *
 * Register ABI recovered from the assembly (Hex-Rays __usercall):
 *   ESI = source token stream (lodsb),  EDI = destination (stosb/movsb)
 *   EDX = pitch delta added after each row (edi += edx)
 *   BX  = remaining pixels in row (word_70024 = width)
 *   word_70022 = row count (set by sub_5664B from its 4th arg = height)
 *
 * Raw bytes settle a Hex-Rays ambiguity at 0x567D6: F3 A4 = rep movsb,
 * so class 0x80-0xBF is a literal copy (qmemcpy), NOT a solid fill.
 * Branch tests use the carry of the FIRST shl (cl1 & 0x80 == bit6 of token):
 *   0x00-0x3F solid:   1 colour byte, rep stosb
 *   0x40-0x7F odd:     1 colour byte, every other pixel (inc edi; stosb; loop)
 *   0x80-0xBF literal: n bytes copied (rep movsb)
 *   0xC0-0xFF skip:    advance EDI by n without reading
 * with n = (token & 0x3F) + 1 in every class. */

#include "fdps_orig.h"
#include <string.h>

char sub_5677D(u8 *src, u8 *dst, int pitch_delta) {
    u8 *esi = src;
    u8 *edi = dst;
    int edx = pitch_delta;

    while (FDPS_AT(i16, 0x70022) != 0) {
        int bx = FDPS_AT(i16, 0x70024);
        while (bx != 0) {
            u8 token = *esi++;
            /* CF of `shl cl,1` is the bit shifted OUT, not a result bit:
             *   first CF  = bit7(token)  -> token & 0x80
             *   second CF = bit6(token)  -> (token << 1) & 0x80 */
            u8 cl1 = (u8)(token << 1);
            int n = (token & 0x3F) + 1;      /* shr cl,2; inc cl */

            if (token & 0x80) {
                /* token >= 0x80: branch at 0x56789 taken */
                if (cl1 & 0x80) {
                    /* 0xC0-0xFF: skip — add edi, ecx */
                    edi += n;
                    bx -= n;
                } else {
                    /* 0x80-0xBF: literal — rep movsb (0x567D6: F3 A4) */
                    memcpy(edi, esi, (size_t)n);
                    esi += n;
                    edi += n;
                    bx -= n;
                }
            } else {
                /* token < 0x80: second shl at 0x5678F */
                u8 color = 0;
                if (cl1 & 0x80) {
                    /* 0x40-0x7F: odd — lodsb; inc edi; stosb; loop */
                    color = *esi++;
                    bx -= 2 * n;
                    for (int i = 0; i < n; ++i) {
                        ++edi;
                        *edi++ = color;
                    }
                } else {
                    /* 0x00-0x3F: solid — lodsb; rep stosb */
                    color = *esi++;
                    bx -= n;
                    memset(edi, color, (size_t)n);
                    edi += n;
                }
            }
        }
        edi += edx;
        FDPS_AT(i16, 0x70022) = (i16)(FDPS_AT(i16, 0x70022) - 1);
    }
    return 0;
}

/* RECONSTRUCTED (exact) — sub_5735D @0x5735D-0x5738B, case 8
 * source: ../analysis/decomp/05735D.asm.txt
 * Tail-call wrapper: dst += (height-1)*pitch; pitch = -(pitch+width);
 * then jump sub_5677D. Produces a vertically mirrored decode. */
char sub_5735D(u8 *src, u8 *dst) {
    int pitch = (u16)FDPS_AT(i16, 0x7002E);
    int height = (u16)FDPS_AT(i16, 0x70022);
    int width = (u16)FDPS_AT(i16, 0x70024);
    u8 *adjusted = dst + (u16)(height - 1) * (u16)pitch;
    int delta = -(int)(u16)(pitch + width);
    return sub_5677D(src, adjusted, delta);
}
