/* RECONSTRUCTED (exact) — sub_2BCF0 @0x2BCF0-0x2BFA1
 * source: ../analysis/decomp/02BCF0.c
 * IDA signature: int __cdecl(int a1)
 *
 * Two-pass map sprite draw pass: advances unit offsets on tick change,
 * sorts sprite indices (sub_2BFB0), draws background/foreground units in
 * priority order (sub_2C0C0), then overlays cursor and unit labels
 * (sub_2C430, sub_2CFD0).  This completes the map drawing chain.
 */
#include "fdps_orig.h"

int sub_2BCF0(intptr_t a1) {
    int result = 0;
    int i, v3, v4, v6;
    /* sub_2BFB0 writes `order` through a LINEAR address (FDPS_PTR), so the
     * scratch array must live in the emulated address space, not on the
     * 64-bit host stack (whose pointer truncates to a bogus linear address). */
    int ord_lin = (int)fdps_scratch_alloc(64);
#define ORD(k) FDPS_AT(i32, ord_lin + 4 * (k))

    if (FDPS_AT(i32, 0x69D14) != FDPS_AT(i32, 0x69D64)) {
        for (i = 0; i < FDPS_AT(i32, 0x69CDC); ++i) {
            FDPS_AT(i32, 0x69BF0 + 4 * i) += FDPS_AT(i32, 0x69C50 + 4 * i);
            FDPS_AT(i32, 0x69C08 + 4 * i) += FDPS_AT(i32, 0x69C38 + 4 * i);
        }
        FDPS_AT(i32, 0x69D14) = FDPS_AT(i32, 0x69D64);
    }
    sub_2BFB0(ord_lin);
    for (i = 0; i < FDPS_AT(i32, 0x69CDC); ++i) {
        v6 = ORD(i);
        if (FDPS_AT(u8, 0x69CFE + v6) < 0xAu) {
            v3 = (FDPS_AT(i32, 0x69BF0 + 4 * v6) + FDPS_AT(i32, 0x69C80 + 4 * v6) * FDPS_AT(i32, 0x69CE4)) >> 3;
            v4 = (FDPS_AT(i32, 0x69C08 + 4 * v6) + FDPS_AT(i32, 0x69C68 + 4 * v6) * FDPS_AT(i32, 0x69CE0)) >> 3;
            sub_2C0C0(a1, FDPS_AT(i32, 0x69CB0 + 4 * v6), FDPS_AT(i32, 0x69C20 + 4 * v6),
                      FDPS_AT(i32, 0x60144), v3, v4,
                      FDPS_AT(i32, 0x69C98 + 4 * v6), FDPS_AT(u8, 0x69CF8 + v6));
        }
    }
    sub_2C430(a1);
    sub_2CFD0(a1);
    for (i = 0; ; ++i) {
        result = i;
        if (i >= FDPS_AT(i32, 0x69CDC)) break;
        v6 = ORD(i);
        if (FDPS_AT(u8, 0x69CFE + v6) > 0xAu) {
#undef ORD
            v3 = (FDPS_AT(i32, 0x69BF0 + 4 * v6) + FDPS_AT(i32, 0x69C80 + 4 * v6) * FDPS_AT(i32, 0x69CE4)) >> 3;
            v4 = (FDPS_AT(i32, 0x69C08 + 4 * v6) + FDPS_AT(i32, 0x69C68 + 4 * v6) * FDPS_AT(i32, 0x69CE0)) >> 3;
            sub_2C0C0(a1, FDPS_AT(i32, 0x69CB0 + 4 * v6), FDPS_AT(i32, 0x69C20 + 4 * v6),
                      FDPS_AT(i32, 0x60144), v3, v4,
                      FDPS_AT(i32, 0x69C98 + 4 * v6), FDPS_AT(u8, 0x69CF8 + v6));
        }
    }
    return result;
}
