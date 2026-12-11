/* RECONSTRUCTED (exact) — CD-audio status query chain
 * source: ../analysis/decomp/03BE38.c/.asm.txt  (sub_3BE38 @0x3BE38)
 *         ../analysis/decomp/03C1C2.c/.asm.txt  (sub_3C1C2 @0x3C1C2)
 *         ../analysis/decomp/03C573.c/.asm.txt  (sub_3C573 @0x3C573)
 *         ../analysis/decomp/03C5CB.c/.asm.txt  (sub_3C5CB @0x3C5CB)
 *
 * PLATFORM-PATCH: sub_3B8ED already routes the MSCDEX interrupt through the
 * platform shim; these functions only build request blocks and extract fields.
 * Uninitialised stack bytes that Hex-Rays shows via LOBYTE/HIBYTE are explicitly
 * zero-initialised here for host determinism (marked where applicable).
 */

#include "fdps_orig.h"
#include <string.h>

/* RECONSTRUCTED (exact) — sub_3BE38 @0x3BE38 */
char sub_3BE38(i16 a1) {
    u16 v2[13] = {0};
    u16 v3[4] = {0};
    v2[0] = 26;
    v2[1] = 0x0300;  /* asm: var_23=0 (low), var_22=3 (high) */
    *(u32 *)&v2[11] = 0;
    v2[10] = 0;
    v2[6] &= 0x00FF;                      /* HIBYTE=0 */
    *(u32 *)&v2[7] = FDPS_AT(u32, 0x69DA8);
    v2[9] = 7;
    v3[0] = 11;                           /* LOBYTE=11, HIBYTE=a1 -> set below */
    v3[0] |= (u16)((u16)a1 << 8);
    memcpy(FDPS_PTR(void, 0x69DE8), v2, 26);
    memcpy(FDPS_PTR(void, 0x69DA4), v3, 7);
    sub_3B8ED();
    memcpy(v2, FDPS_PTR(void, 0x69DE8), sizeof v2);
    memcpy(v3, FDPS_PTR(void, 0x69DA4), 7);
    FDPS_AT(i16, 0x69E20) = *(i16 *)((char *)&v2[1] + 1);
    FDPS_AT(i32, 0x69E01) = sub_3B9E8(*(int *)&v3[1]);
    FDPS_AT(i16, 0x69DFF) = a1;
    FDPS_AT(u8, 0x69E05) = (u8)(v3[3] & 0xD0);
    return (char)(v3[3] & 0xD0);
}

/* RECONSTRUCTED (exact) — sub_3C1C2 @0x3C1C2 */
int sub_3C1C2(int a1, int a2) {
    u16 v4[11] = {0};
    v4[0] = 22;
    v4[1] = 0x84;                         /* asm: var_17=0, var_16=84h
                                           * (decomp LOBYTE=-124, high byte 0) */
    v4[6] &= 0x00FF;                      /* HIBYTE=0 */
    *(u32 *)&v4[7] = (u32)a1;
    *(u32 *)&v4[9] = (u32)(a2 - a1);
    int v3 = (int)(intptr_t)memcpy(FDPS_PTR(void, 0x69DE8), v4, 22);
    (void)v3;                             /* original passes memcpy result */
    sub_3B8ED();
    memcpy(v4, FDPS_PTR(void, 0x69DE8), sizeof v4);
    FDPS_AT(i16, 0x69E20) = *(i16 *)((char *)&v4[1] + 1);
    return *(int *)((char *)&v4[1] + 1);
}

/* RECONSTRUCTED (exact) — sub_3C573 @0x3C573 */
int sub_3C573(void) {
    FDPS_AT(i32, 0x69DEC) = FDPS_AT(i32, 0x69E01);
    i16 v0 = FDPS_AT(i16, 0x69DFF);
    if ((int)v0 + 1 <= (int)FDPS_AT(u8, 0x69E07)) {
        sub_3BE38((i16)(v0 + 1));
        FDPS_AT(i32, 0x69DE4) = FDPS_AT(i32, 0x69E01);
        return sub_3BE38(v0);
    }
    FDPS_AT(i32, 0x69DE4) = FDPS_AT(i32, 0x69E0B);
    return FDPS_AT(i32, 0x69E0B);
}

/* RECONSTRUCTED (exact) — sub_3C5CB @0x3C5CB */
int sub_3C5CB(i16 a1) {
    sub_3C217();
    sub_3BE38(a1);
    sub_3C573();
    return sub_3C1C2(FDPS_AT(i32, 0x69DEC), FDPS_AT(i32, 0x69DE4));
}
