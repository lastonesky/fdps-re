/* RECONSTRUCTED — DOS CD-audio device request layer
 * source: ../analysis/decomp/03B8ED.c/.asm.txt  (sub_3B8ED @0x3B8ED)
 *         ../analysis/decomp/03C217.c/.asm.txt  (sub_3C217 @0x3C217)
 *
 * PLATFORM-PATCH: the original calls int386x(0x31, ...) (MSCDEX device
 * request).  On the host this goes through fdps_platform_int386(); the request
 * and result blocks are still the original addresses in fdps_orig_mem, so the
 * memcpy/field-extraction logic is verbatim and testable.
 */

#include "fdps_orig.h"
#include <stdio.h>
#include <string.h>

/* RECONSTRUCTED (exact except the marked interrupt) — sub_3B8ED */
int sub_3B8ED(void) {
    memset(FDPS_PTR(void, 0x69DF0), 0, 12);
    memset(FDPS_PTR(void, 0x69E22), 0, 50);
    FDPS_AT(i32, 0x69E3E) = 5392;            /* 0x1510 */
    FDPS_AT(i32, 0x69E3A) = FDPS_AT(u8, 0x69DFE);
    FDPS_AT(i32, 0x69E32) = 0;
    FDPS_AT(i16, 0x69E44) = FDPS_AT(i16, 0x69E54);
    FDPS_AT(i16, 0x69DC8) = 768;             /* 0x300 */
    FDPS_AT(u8, 0x69DCC) = 0x2F;
    FDPS_AT(u8, 0x69DCD) = 0;
    FDPS_AT(i16, 0x69DD0) = 0;
    FDPS_AT(u16, 0x69DF0) = 0;               /* original: mov word_69DF0, ds */
    FDPS_AT(u32, 0x69DDC) = 0x69E22;
    int result = fdps_platform_int386x(0x31,
        FDPS_PTR(void, 0x69DC8), FDPS_PTR(void, 0x69DAC), FDPS_PTR(void, 0x69DF0));
    if (FDPS_AT(i32, 0x69DC4) != 0)
        return printf("DEVICE REQUEST FAILED!!!\n");
    return result;
}

/* RECONSTRUCTED (exact) — sub_3C217 */
int sub_3C217(void) {
    u8 v2[13];
    v2[0] = 13;
    v2[1] = 0;
    v2[2] = (u8)-123;                        /* 0x85 */
    int v0 = (int)(intptr_t)memcpy(FDPS_PTR(void, 0x69DE8), v2, 13);
    sub_3B8ED();
    (void)v0;                                /* original passes memcpy result */
    memcpy(v2, FDPS_PTR(void, 0x69DE8), sizeof v2);
    FDPS_AT(i16, 0x69E20) = *(i16 *)&v2[3];
    return *(int *)&v2[3];
}
