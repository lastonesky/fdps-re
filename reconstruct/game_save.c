/* RECONSTRUCTED (exact)
 * source: ../analysis/decomp/056627.c  (sub_56627 @0x56627-0x5664B)
 *         ../analysis/decomp/056608.c  (sub_56608 @0x56608-0x56627)
 *
 * Hex-Rays original:
 *   v5 = __ROL2__(v5 - 28652, 3);
 * __ROL2__ is a 16-bit rotate-left by 3; 28652 == 0x6FEC, so this is the
 * same stream as state = state + 0x9014 followed by the rotate. */

#include "fdps_orig.h"

int8_t sub_56627(u8 *a1, int a2) {
    u8 *v2 = a1;
    u8 *v3 = a1;
    i16 v5 = 165;
    int8_t v6;
    int8_t result = 0;

    do {
        v6 = (int8_t)*v2++;
        u16 x = (u16)(v5 - 28652);
        v5 = (i16)(u16)((x << 3) | (x >> 13));   /* __ROL2__(..., 3) */
        result = (int8_t)((u8)v5 ^ (u8)v6);
        *v3++ = (u8)result;
        --a2;
    } while (a2 != 0);
    return result;
}

int sub_56608(u8 *a1, int a2) {
    int v3 = a2 - 4;
    int v4 = 0;
    int v5 = 0;
    do {
        v5 = *a1++;
        v4 += v5;
        --v3;
    } while (v3 != 0);
    return v4;
}
