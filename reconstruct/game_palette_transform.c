/* RECONSTRUCTED (exact) — palette-indexed rotate blits
 * source: ../analysis/decomp/02FDA0.c, 02FFC0.c
 *
 * sub_2FDA0: int __cdecl(10 ints) — single-source blit with base colour a9.
 * sub_2FFC0: int __cdecl(11 ints) — two-source blit; palette table at a9,
 *   output table at a10, rotate count a11.
 *
 * All pointers are original 32-bit near pointers; on the 64-bit host they
 * are addresses in the emulated space (FDPS_AT/FDPS_PTR).
 */
#include "fdps_orig.h"

static u8 *fdps_blit_ptr(intptr_t v) {
    /* resource/table values < 1 MiB are guest linear; larger are host ptrs */
    if (v > 0 && (uint64_t)v < FDPS_MEM_SIZE)
        return (u8 *)FDPS_PTR(void, (u32)v);
    return (u8 *)v;
}

int sub_2FDA0(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6,
              intptr_t a7, intptr_t a8, int a9, int a10) {
    int result;
    int i, j;
    int v13, v14, v15, v16;
    u8 *tab, *cube, *src = fdps_blit_ptr(a1), *dst = fdps_blit_ptr(a3);

    if (a10 > 8) {
        v13 = 2304;
        v14 = 0;
        a10 = 16 - a10;
    } else {
        v13 = 0;
        v14 = 2304;
    }
    {
        intptr_t v17 = (intptr_t)(a10 << 10) + a7;
        tab = fdps_blit_ptr(v17);
    }
    cube = fdps_blit_ptr(a8);
    v15 = *(i32 *)(tab + 4 * (v13 + a9));
    for (i = 0; ; ++i) {
        result = i;
        if (i >= a6) break;
        for (j = 0; j < a5; ++j) {
            v16 = ((*(i32 *)(tab + 4 * (v14 + src[j])) + v15) >> 4) & 0xF0F0F;
            dst[j] = cube[((v16 >> 12) | (u16)v16)];
        }
        src += a2;
        dst += a4;
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_2FFC0 @0x2FFC0 */
int sub_2FFC0(intptr_t a1, int a2, intptr_t a3, int a4, intptr_t a5, int a6,
              int a7, int a8, intptr_t a9, intptr_t a10, int a11) {
    int result;
    int i, j, v14, v15;
    intptr_t v16;  /* swaps a1/a3 (intptr_t) - must stay pointer-width */

    if (a11 > 8) {
        v16 = a1; a1 = a3; a3 = v16;
        v14 = a2; a2 = a4; a4 = v14;
        a11 = 16 - a11;
    }
    for (i = 0; ; ++i) {
        result = i;
        if (i >= a8) break;
        for (j = 0; j < a7; ++j) {
            /* All params are 32-bit-flat real pointers (decomp: *(_DWORD*)).
             * Direct host dereference: FDPS_AT would add fdps_orig_mem base. */
            v15 = ((*(u32 *)(intptr_t)((a11 << 10) + a9 + 4 * *(u8 *)(intptr_t)(j + a3) + 9216)
                   + *(u32 *)(intptr_t)((a11 << 10) + a9 + 4 * *(u8 *)(intptr_t)(j + a1))) >> 4) & 0xF0F0F;
            *(u8 *)(intptr_t)(j + a5) = *(u8 *)(intptr_t)(((v15 >> 12) | (u16)v15) + a10);
        }
        a1 += a2;
        a3 += a4;
        a5 += a6;
    }
    return result;
}
