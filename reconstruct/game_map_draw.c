/* RECONSTRUCTED (exact) — map sprite draw helpers
 * source: ../analysis/decomp/02BFB0.c, 02C0C0.c
 *
 * IDA signatures:
 *   int __cdecl sub_2BFB0(int)                      (sort by byte_69CFE)
 *   int __cdecl sub_2C0C0(int,int,int,int,int,int,int,int)  (tile draw)
 *
 * sub_2C0C0 draws a 9x14 tile window with wrap-around and palette animation,
 * calling the reconstructed sub_5664B blitter.  Original near pointers are
 * 32-bit addresses in the emulated address space.
 */
#include "fdps_orig.h"
#include <string.h>
#include <stdlib.h>

/* RECONSTRUCTED (exact) — sub_2BFB0 @0x2BFB0 */
int sub_2BFB0(int a1) {
    int result;
    int i, j, k, v5;
    for (i = 0; i < FDPS_AT(i32, 0x69CDC); ++i)
        *(u32 *)FDPS_PTR(void, a1 + 4 * i) = (u32)i;
    for (j = 0; ; ++j) {
        result = FDPS_AT(i32, 0x69CDC) - 1;
        if (result <= j) break;
        for (k = 0; FDPS_AT(i32, 0x69CDC) - j - 1 > k; ++k) {
            u32 l = *(u32 *)FDPS_PTR(void, a1 + 4 * k);
            u32 r = *(u32 *)FDPS_PTR(void, a1 + 4 * k + 4);
            if (FDPS_AT(u8, 0x69CFE + l) > FDPS_AT(u8, 0x69CFE + r)) {
                v5 = (int)l;
                *(u32 *)FDPS_PTR(void, a1 + 4 * k) = r;
                *(u32 *)FDPS_PTR(void, a1 + 4 * k + 4) = (u32)v5;
            }
        }
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_2C0C0 @0x2C0C0 */
int sub_2C0C0(intptr_t a1, intptr_t a2, intptr_t a3, intptr_t a4, int a5, int a6, intptr_t a7, int a8) {
    int result = 0;
    int v10, j, v16, v17, v18, v19, v20, v21, v22, v23, v24, v27, i;
    intptr_t v25, v26, v32;  /* pointer arithmetic: keep 64-bit */
    char v29, v30, v31;
    u8 v13[14];
    v32 = a7 + 17;
    /* Original stack block [ebp-64..-54]: gfx[0]=0x653F0 blend tables,
     * gfx[1]=direction/palette selector, gfx[2]=0x643F0 RGB cube,
     * gfx[3]=dword_60154 fixed colour index. Modelled as intptr_t[4]. */
    intptr_t gfx[4] = { 0x653F0, 0, 0x643F0, 0 };
    gfx[3] = FDPS_AT(i32, 0x60154);
    memcpy(v13, FDPS_PTR(u8, 0x2B010), sizeof v13);
    FDPS_AT(i32, 0x6015C) = (FDPS_AT(i32, 0x6015C) + 1) % 56;
    if (FDPS_AT(i32, 0x60164) == 0)
        FDPS_AT(i32, 0x60164) = FDPS_AT(i32, 0x69D64);
    if ((u32)(FDPS_AT(i32, 0x69D64) - FDPS_AT(i32, 0x60164)) > 3) {
        FDPS_AT(u8, 0x60160) = (u8)(FDPS_AT(u8, 0x60160) ^ 1);
        FDPS_AT(i32, 0x60164) = FDPS_AT(i32, 0x69D64);
    }
    /* a2/a3/a4 are real resource pointers (malloc'd VFS data), NOT linear
     * addresses into fdps_orig_mem - dereference directly like sub_2D930. */
    v20 = *(i16 *)(intptr_t)(a2 + 7);
    v21 = *(i16 *)(intptr_t)(a2 + 9);
    v16 = a5 / 24;
    v23 = a5 % 24;
    v17 = a6 / 24;
    result = a6 / 24;
    v24 = a6 % 24;
    if (a5 < 0) { result = v16--; v23 += 24; }
    if (a6 < 0) { result = v17--; v24 += 24; }
    for (i = 0; i < 9; ++i) {
        v25 = a1 + 360 * (24 * i + 24 - v24) + 24 - v23;
        for (j = 0; j < 14; ++j) {
            v19 = v17 + i;
            v18 = v16 + j;
            if (v18 < 0 || v18 >= v20) { v18 %= v20; if (v18 < 0) v18 += v20; }
            if (v19 < 0 || v19 >= v21) { v19 %= v21; if (v19 < 0) v19 += v21; }
            v27 = 2 * (v18 + v20 * v19);
            v22 = *(i16 *)(intptr_t)(v27 + a2 + 11);
            if (a8 != 0) {
                v30 = (char)*(u8 *)(intptr_t)(v32 + 4 * v22);
                v31 = v30 & 7;
                if (v31 == 1) {
                    v22 += FDPS_AT(i32, 0x60160);
                } else if (v31 == 2) {
                    v22 += 96 * (((u32)FDPS_AT(i32, 0x69D64) >> 2) & 3);
                }
                v26 = *(u32 *)(intptr_t)(4 * v22 + a3 + 15) + a3;
                if (v30 < 0) {
                    v10 = *(u8 *)(intptr_t)(4 * v22 + v32 + 1);
                    gfx[1] = v10;
                    sub_5664B(v26, v25 + 24 * j, 24, 24, 360,
                              (intptr_t)gfx, 9);
                } else if (FDPS_AT(u8, v27 + a4 + 5) == 255) {  /* a4 = linear grid base */
                    sub_5664B(v26, v25 + 24 * j, 24, 24, 360, 0, 0);
                } else {
                    gfx[1] = v13[FDPS_AT(i32, 0x6015C) >> 2];
                    v29 = (char)(a8 == 1 ? 10 : 9);
                    sub_5664B(v26, v25 + 24 * j, 24, 24, 360,
                              (intptr_t)gfx, v29);
                }
            } else {
                v26 = *(u32 *)(intptr_t)(4 * v22 + a3 + 15) + a3;
                sub_5664B(v26, v25 + 24 * j, 24, 24, 360, 0, 0);
            }
        }
        result = i;
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_2C9B0 @0x2C9B0 */
int sub_2C9B0(int a1, int a2, int a3, intptr_t a4) {
    int result = a1;
    if (a1 >= FDPS_AT(i32, 0x69CE4)) {
        result = FDPS_AT(i32, 0x69CE4) + 312;
        if (FDPS_AT(i32, 0x69CE4) + 312 > a1) {
            result = a2;
            if (a2 >= FDPS_AT(i32, 0x69CE0)) {
                result = FDPS_AT(i32, 0x69CE0) + 192;
                if (FDPS_AT(i32, 0x69CE0) + 192 > a2)
                    return sub_5664B(
                        FDPS_AT(i32, 0x643C8) + *(u32 *)(intptr_t)(FDPS_AT(i32, 0x643C8) + 4 * a3 + 15),
                        a1 + 360 * (a2 - FDPS_AT(i32, 0x69CE0) + 24) - FDPS_AT(i32, 0x69CE4) + 24 + a4,
                        24, 24, 360, 0, 0);
            }
        }
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_2C430 @0x2C430 */
int sub_2C430(intptr_t a1) {
    int result = 0;
    int cx = FDPS_AT(i32, 0x69CD4);
    int cy = FDPS_AT(i32, 0x69CCC);
    switch (FDPS_AT(i32, 0x69CD0)) {
    case 1:
        return sub_2C9B0(cx, cy, 0, a1);
    case 2:
        return sub_2C9B0(cx, cy, 1, a1);
    case 3:
        sub_2C9B0(cx, cy, 14, a1);
        sub_2C9B0(cx, cy - 24, 2, a1);
        sub_2C9B0(cx - 24, cy, 3, a1);
        sub_2C9B0(cx + 24, cy, 4, a1);
        return sub_2C9B0(cx, cy + 24, 5, a1);
    case 4:
        sub_2C9B0(cx, cy, 1, a1);
        sub_2C9B0(cx, cy - 48, 2, a1);
        sub_2C9B0(cx - 48, cy, 3, a1);
        sub_2C9B0(cx + 48, cy, 4, a1);
        sub_2C9B0(cx, cy + 48, 5, a1);
        sub_2C9B0(cx - 24, cy - 24, 6, a1);
        sub_2C9B0(cx + 24, cy - 24, 7, a1);
        sub_2C9B0(cx - 24, cy + 24, 8, a1);
        sub_2C9B0(cx + 24, cy + 24, 9, a1);
        sub_2C9B0(cx, cy - 24, 10, a1);
        sub_2C9B0(cx - 24, cy, 11, a1);
        sub_2C9B0(cx + 24, cy, 12, a1);
        return sub_2C9B0(cx, cy + 24, 13, a1);
    case 5:
        sub_2C9B0(cx, cy, 1, a1);
        sub_2C9B0(cx, cy - 72, 2, a1);
        sub_2C9B0(cx - 72, cy, 3, a1);
        sub_2C9B0(cx + 72, cy, 4, a1);
        sub_2C9B0(cx, cy + 72, 5, a1);
        sub_2C9B0(cx - 24, cy - 48, 6, a1);
        sub_2C9B0(cx - 48, cy - 24, 6, a1);
        sub_2C9B0(cx + 24, cy - 48, 7, a1);
        sub_2C9B0(cx + 48, cy - 24, 7, a1);
        sub_2C9B0(cx - 24, cy + 48, 8, a1);
        sub_2C9B0(cx - 48, cy + 24, 8, a1);
        sub_2C9B0(cx + 24, cy + 48, 9, a1);
        sub_2C9B0(cx + 48, cy + 24, 9, a1);
        sub_2C9B0(cx, cy - 48, 10, a1);
        sub_2C9B0(cx - 48, cy, 11, a1);
        sub_2C9B0(cx + 48, cy, 12, a1);
        sub_2C9B0(cx, cy + 48, 13, a1);
        sub_2C9B0(cx - 24, cy - 24, 14, a1);
        sub_2C9B0(cx + 24, cy - 24, 15, a1);
        sub_2C9B0(cx - 24, cy + 24, 17, a1);
        return sub_2C9B0(cx + 24, cy + 24, 16, a1);
    case 6:
        result = FDPS_AT(i32, 0x60144)
               + 2 * (FDPS_AT(i16, FDPS_AT(i32, 0x60144)) * (cy / 24) + cx / 24);
        FDPS_AT(u8, result + 5) = 0;
        break;
    default:
        break;
    }
    return result;
}
