/* RECONSTRUCTED (exact) — MSCDEX/CD-audio init chain
 * source: ../analysis/decomp/03B9AF.c, 03B9E8.c, 03BD15.c, 03B84E.c, 03C3A6.c
 *         (and matching .asm.txt files)
 *
 * PLATFORM-PATCH: int386(2Fh)/int386x(31h) DOS interrupts go through the
 * platform shim.  Request/result blocks stay at their original addresses in
 * fdps_orig_mem, so all field extraction is verbatim and unit-testable.
 */

#include "fdps_orig.h"
#include <string.h>

/* RECONSTRUCTED (exact) — sub_3B9AF @0x3B9AF */
unsigned sub_3B9AF(int a1, u8 *a2, u8 *a3, u8 *a4) {
    *a4 = (u8)a1;
    *a3 = (u8)((a1 & 0xFF00) >> 8);
    unsigned result = (a1 & 0xFF0000u) >> 16;
    *a2 = (u8)result;
    return result;
}

/* RECONSTRUCTED (exact) — sub_3B9E8 @0x3B9E8 */
int sub_3B9E8(int a1) {
    u8 v2[4], v3[4], v4[8];
    sub_3B9AF(a1, v2, v4, v3);
    return 75 * v4[0] + 4500 * v2[0] + v3[0] - 150;
}

/* RECONSTRUCTED (exact except interrupt) — sub_3B84E @0x3B84E */
int sub_3B84E(void) {
    memset(FDPS_PTR(void, 0x69DF0), 0, 12);
    FDPS_AT(i16, 0x69DC8) = 256;
    FDPS_AT(i16, 0x69DCC) = 32;
    fdps_platform_int386x(0x31, FDPS_PTR(void, 0x69DC8),
                          FDPS_PTR(void, 0x69DAC), FDPS_PTR(void, 0x69DF0));
    FDPS_AT(i16, 0x69E54) = (i16)FDPS_AT(u32, 0x69DAC);
    FDPS_AT(u32, 0x69DE8) = 16 * (u16)FDPS_AT(u32, 0x69DAC);
    fdps_platform_int386x(0x31, FDPS_PTR(void, 0x69DC8),
                          FDPS_PTR(void, 0x69DAC), FDPS_PTR(void, 0x69DF0));
    FDPS_AT(u32, 0x69DA8) = (u16)FDPS_AT(u32, 0x69DAC) << 16;
    int result = 16 * (u16)FDPS_AT(u32, 0x69DAC);
    FDPS_AT(u32, 0x69DA4) = (u32)result;
    return result;
}

/* RECONSTRUCTED (exact except interrupt) — sub_3BD15 @0x3BD15 */
int sub_3BD15(void) {
    u16 v1[13] = {0};
    u8 v2[7];
    v1[0] = 26;
    v1[1] = 3;  /* PLATFORM-PATCH: original LOBYTE on uninitialised stack; zero-init */
    v1[6] = (u16)(v1[6] & 0x00FF);       /* HIBYTE(v1[6])=0 */
    v1[10] = 0;
    *(u32 *)&v1[11] = 0;
    *(u32 *)&v1[7] = FDPS_AT(u32, 0x69DA8);
    v1[9] = 7;
    memset(v2, 0, sizeof v2);
    v2[0] = 10;
    memcpy(FDPS_PTR(void, 0x69DE8), v1, 26);
    memcpy(FDPS_PTR(void, 0x69DA4), v2, 7);
    memcpy(v2, FDPS_PTR(void, 0x69DA4), 7);
    sub_3B8ED();
    memcpy(v2, FDPS_PTR(void, 0x69DA4), 7);
    memcpy(v1, FDPS_PTR(void, 0x69DE8), sizeof v1);
    memcpy(FDPS_PTR(void, 0x69E16), &v2[1], 6);
    FDPS_AT(u8, 0x69E06) = v2[1];
    FDPS_AT(u8, 0x69E07) = v2[2];
    sub_3B9AF(*(int *)&v2[3], FDPS_PTR(u8, 0x69E08),
              FDPS_PTR(u8, 0x69E09), FDPS_PTR(u8, 0x69E0A));
    FDPS_AT(u32, 0x69E0B) = (u32)sub_3B9E8(*(int *)&v2[3]);
    FDPS_AT(i16, 0x69E20) = *(i16 *)((char *)&v1[1] + 1);
    return *(int *)((char *)&v1[1] + 1);
}

/* RECONSTRUCTED (exact except interrupt) — sub_3C3A6 @0x3C3A6 */
int sub_3C3A6(int a1) {
    (void)a1;
    FDPS_AT(i16, 0x69DC8) = 5376;
    FDPS_AT(i16, 0x69DCC) = 0;
    fdps_platform_int386(0x2F, FDPS_PTR(void, 0x69DC8), FDPS_PTR(void, 0x69DAC));
    if (FDPS_AT(i16, 0x69DB0) == 0)
        return 0;
    FDPS_AT(i16, 0x69DFC) = FDPS_AT(i16, 0x69DB0);
    FDPS_AT(u8, 0x69DFE) = FDPS_AT(u8, 0x69DB4);
    if (FDPS_AT(i16, 0x69E54) == 0)
        sub_3B84E();
    sub_3BD15();
    if ((u16)FDPS_AT(i16, 0x69E20) == 33036)
        return 2;
    return 1;
}
