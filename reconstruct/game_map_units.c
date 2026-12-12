/* RECONSTRUCTED (exact) — map unit rendering helpers
 * source: ../analysis/decomp/02CA60.c/.asm.txt  (sub_2CA60 @0x2CA60)
 *         ../analysis/decomp/02CB30.c/.asm.txt  (sub_2CB30 @0x2CB30)
 *
 * PLATFORM-PATCH: original flat pointers in gfx structs are intptr_t.
 * RLE cases 9/11 are still explicit stubs; reaching them aborts cleanly.
 */

#include "fdps_orig.h"

/* Sprite-table globals come in two flavours: malloc32 resource pointers at
 * runtime, guest linear addresses in unit tests. Accept both. */
static intptr_t res_p(u32 v) {
    if (v == 0) return 0;
    return v < FDPS_MEM_SIZE ? (intptr_t)FDPS_PTR(void, v) : (intptr_t)v;
}

/* RECONSTRUCTED (exact) — sub_2CA60 @0x2CA60 */
int sub_2CA60(int a1, int a2) {
    static const u8 keys[5] = { '#', '"', '$', '%', '\'' };
    int v6 = 0;
    u32 v4 = FDPS_AT(u32, 0x69CD8) + 80 * a1;  /* original linear address */
    for (int i = 0; i < 5; ++i)
        if (*FDPS_PTR(u8, v4 + keys[i]) != 0) ++v6;
    if (v6 == 0) return -1;
    int v8 = a2 % v6 + 1;
    for (int i = 0; ; ++i) {
        if (i >= 5) return -1;
        if (*FDPS_PTR(u8, v4 + keys[i]) != 0 && --v8 == 0) return i;
    }
}

/* RECONSTRUCTED (exact) — sub_2CB30 @0x2CB30 */
int sub_2CB30(int a1, intptr_t a2) {
    /* PLATFORM-PATCH: the original passes &v3 where v3..v6 are adjacent stack
     * cells forming a 4-word gfx struct for RLE case 9/11.  sub_2CB30's asm
     * stores `offset dword_653F0` and `offset byte_643F0` - GUEST LINEAR
     * addresses, not values.  Build the same struct explicitly. */
    static intptr_t gfx[4] = { 0, 0, 0, 0 };
    gfx[0] = 0x653F0; gfx[2] = 0x643F0; gfx[3] = 0;
    if (FDPS_AT(i32, 0x69D64) != FDPS_AT(i32, 0x69D18)) {
        FDPS_AT(i32, 0x69D18) = FDPS_AT(i32, 0x69D64);
        FDPS_AT(i32, 0x69CC8) = (FDPS_AT(i32, 0x69CC8) + 1) % 16;
        FDPS_AT(i32, 0x69D1C) = (FDPS_AT(i32, 0x69D1C) + 1) % 25;
        if (FDPS_AT(i32, 0x69D1C) == 0) ++FDPS_AT(i32, 0x60168);
    }
    u8 *unit = FDPS_PTR(u8, FDPS_AT(u32, 0x69CD8) + 80 * a1);
    int v7 = 0, v15 = 0;
    int v14 = unit[7];
    int v18 = 24 * unit[0];
    int v10 = 24 * unit[1];
    int result = v10;
    if (v14 == 128) return result;

    int v11 = unit[2], v16 = unit[3], v13 = unit[4];
    int v17 = unit[5];
    if ((v17 & 1) == 0) {
        if (v16 != 0) {
            if (v16 == 1) v7 = -4;
            else if (v16 == 2) v15 = -4;
            else v7 = 4;
        } else v15 = 4;
        v18 += v13 * v7;
        v10 += v13 * v15 - 6;

        int v12 = (int)((u32)FDPS_AT(i32, 0x69CC8) >> 2);
        if ((FDPS_AT(i32, 0x69CC8) & 0x80000000u) != 0)
            v12 = (int)((FDPS_AT(i32, 0x69CC8) + 3) >> 2); /* CFSHL-adjusted div */
        if (v12 == 3) v12 = 1;
        if (unit[38] != 0) { v12 = 0; v18 += FDPS_AT(i32, 0x69CC8) % 2; }

        result = FDPS_AT(i32, 0x69CE4) - 24;
        if (result < v18) {
            result = FDPS_AT(i32, 0x69CE4) + 312;
            if (result > v18) {
                intptr_t v9 = v18 + a2 + 360 * (v10 - FDPS_AT(i32, 0x69CE0) + 24)
                         - FDPS_AT(i32, 0x69CE4) + 24;
                if (FDPS_AT(u8, 0x6014C) != 0) {
                    result = FDPS_AT(i32, 0x69CE0) - 26;
                    if (result < v10) {
                        result = FDPS_AT(i32, 0x69CE0) + 190;
                        if (result > v10 && v14 != 142 && v14 != 105 && v14 != 106 &&
                            (v14 < 36 || v14 > 39) && (v14 < 60 || v14 > 62)) {
                            intptr_t spr = res_p(FDPS_AT(u32, 0x643E0)) +
                                *(u32 *)(res_p(FDPS_AT(u32, 0x643E0)) + 4 * v12 + 15);
                            if ((v17 & 0x80) != 0)
                                return sub_5664B(res_p(FDPS_AT(u32, 0x643E0)) +
                                *(u32 *)(res_p(FDPS_AT(u32, 0x643E0)) + 19),
                                    v9 + 720, 24, 24, 360, (intptr_t)(gfx[1] = 10, gfx), 9);
                            return sub_5664B(spr, v9 + 720, 24, 24, 360,
                                             (intptr_t)(gfx[1] = 10, gfx), 9);
                        }
                    }
                } else {
                    result = FDPS_AT(i32, 0x69CE0) - 24;
                    if (result < v10) {
                        result = FDPS_AT(i32, 0x69CE0) + 192;
                        if (result > v10) {
                            v11 = 3 * v16 + 12 * v11;
                            intptr_t spr = res_p(FDPS_AT(u32, 0x60138)) +
                                *(u32 *)(res_p(FDPS_AT(u32, 0x60138)) + 4 * (v12 + v11));
                            if ((v17 & 0x80) != 0) {
                                spr = res_p(FDPS_AT(u32, 0x60138)) +
                                *(u32 *)(res_p(FDPS_AT(u32, 0x60138)) + 4 * v11 + 4);
                                sub_5664B(spr, v9, 24, 24, 360,
                                          (intptr_t)(gfx[1] = 8, gfx), 11);
                            } else if (v14 == 105 || v14 == 106 ||
                                       (v14 >= 36 && v14 <= 39)) {
                                sub_5664B(spr, v9, 24, 24, 360,
                                          (intptr_t)(gfx[1] = 7, gfx), 9);
                            } else {
                                sub_5664B(spr, v9, 24, 24, 360, 0, 0);
                            }
                            int idx = sub_2CA60(a1, FDPS_AT(i32, 0x60168));
                            if (idx != -1)
                                return sub_5664B(res_p(FDPS_AT(u32, 0x643D8)) +
                                *(u32 *)(res_p(FDPS_AT(u32, 0x643D8)) + 4 * idx + 15),
                                    v9 + 4680, 24, 11, 360, 0, 0);
                        }
                    }
                }
            }
        }
    }
    return result;
}
