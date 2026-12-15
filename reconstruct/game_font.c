/* RECONSTRUCTED (exact) — 1-bit font glyph blitter, Stage 3
 * source: ../analysis/decomp/01FEA0.c (sub_1FEA0 @0x1FEA0-0x1FF26)
 *         ../analysis/decomp/01FD50.c (sub_1FD50 @0x1FD50-0x1FE91)
 *
 * Glyph data: 16 rows x 2 bytes, big-endian bit order (bit15 = leftmost).
 * The original reads a fresh 16-bit row every 8 pixels (j & 7) == 0. */

#include "fdps_orig.h"

int sub_1FEA0(intptr_t a1, int a2, u8 *a3, char a4) {
    int result = 0;
    /* a1 is a real destination pointer here (callers in the game convert the
     * guest linear address once via fdps_lin_p; direct tests pass a host
     * buffer). Row arithmetic stays in host pointer space. */
    uintptr_t dst = (uintptr_t)a1;
    for (int i = 0; (unsigned char)FDPS_AT(u8, 0x6403D) > i; ++i) {
        for (int j = 0; (unsigned char)FDPS_AT(u8, 0x6403C) > j; ++j) {
            char v8;
            if ((j & 7) != 0) {
                v8 = (char)(v8 * 2);
            } else {
                u8 *v5 = a3++;
                v8 = (char)*v5;
            }
            if (v8 < 0)
                *(u8 *)(dst + j) = (u8)a4;
        }
        dst += a2;
    }
    result = FDPS_AT(u8, 0x6403D);
    return result;
}

int sub_1FD50(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7) {
    int result = FDPS_AT(i32, 0x64046) * a4;
    intptr_t v11 = (intptr_t)(FDPS_AT(i32, 0x64046) * a4) + a3;
    /* PLATFORM-PATCH: a1 can be a guest LINEAR address (0x70000 in tests,
     * 0xAA2CA in the VGA window) OR a host buffer pointer (save-slot screen,
     * malloc'd scratch). Map only guest-range values via the checked seam;
     * larger values are already host pointers. All row arithmetic happens in
     * host pointer space so a1-a2 cannot wrap in uint32 (FD2 0x9FD84 bug). */
    uintptr_t dst;
    if (a1 > 0 && (uint64_t)a1 < FDPS_MEM_SIZE)
        dst = (uintptr_t)fdps_lin_p((u32)a1, "sub_1FD50");
    else
        dst = (uintptr_t)a1;
    if (!dst) return result;
    if (a6 != 0) {
        uintptr_t v10 = dst;
        for (int i = 0; ; ++i) {
            result = FDPS_AT(u8, 0x6403D);
            if ((unsigned char)FDPS_AT(u8, 0x6403D) <= i) break;
            for (int j = 0; (unsigned char)FDPS_AT(u8, 0x6403C) > j; ++j)
                *(u8 *)(v10 + j) = (u8)a6;
            v10 += a2;
        }
    }
    if (FDPS_AT(u8, 0x6404A) != 0) {
        sub_1FEA0((intptr_t)(dst + a2), a2, (u8 *)(intptr_t)v11, (char)a7);
        sub_1FEA0((intptr_t)(dst - 1), a2, (u8 *)(intptr_t)v11, (char)a7);
        sub_1FEA0((intptr_t)(dst - a2), a2, (u8 *)(intptr_t)v11, (char)a7);
        result = sub_1FEA0((intptr_t)(dst + 1), a2, (u8 *)(intptr_t)v11, (char)a7);
    } else if (a7 != 0) {
        result = sub_1FEA0((intptr_t)(dst + a2 * FDPS_AT(i32, 0x64042) + FDPS_AT(i32, 0x6403E)),
                           a2, (u8 *)(intptr_t)v11, (char)a7);
    }
    if (a5 != 0)
        return sub_1FEA0((intptr_t)dst, a2, (u8 *)(intptr_t)v11, (char)a5);
    return result;
}
