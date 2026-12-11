/* RECONSTRUCTED (exact) — battle unit setup and equipment-bonus helper
 * source: ../analysis/decomp/023A90.c/.asm.txt  (sub_23A90 @0x23A90)
 *         ../analysis/decomp/023B90.c/.asm.txt  (sub_23B90 @0x23B90)
 *
 * PLATFORM-PATCH: original flat pointers are accessed through FDPS_PTR.
 */

#include "fdps_orig.h"
#include <string.h>

/* RECONSTRUCTED (exact) — sub_23A90 @0x23A90 */
int sub_23A90(int a1) {
    i16 *v2 = FDPS_PTR(i16, FDPS_AT(u32, 0x64108) + 80 * a1);
    i16 v5 = *(i16 *)((char *)v2 + 55);
    i16 v6 = *(i16 *)((char *)v2 + 57);
    int v7 = v2[31];
    i16 v8 = v2[31];
    for (int i = 0; i < 8; ++i) {
        if ((v2[i + 5] & 0x40) != 0) {
            int v3 = sub_18B30(HIBYTE(v2[i + 5]));
            v5 += *(i16 *)FDPS_PTR(u8, v3 + 1);
            v6 += *(i16 *)FDPS_PTR(u8, v3 + 5);
            v8 += *(i16 *)FDPS_PTR(u8, v3 + 3);
            v7 += *(i16 *)FDPS_PTR(u8, v3 + 7);
        }
    }
    v2[36] = v5;
    v2[37] = v6;
    v2[38] = v8;
    v2[39] = (i16)v7;
    return v7;
}

/* RECONSTRUCTED (exact) — sub_23B90 @0x23B90 */
int sub_23B90(int a1) {
    u32 v2 = FDPS_AT(u32, 0x64108) + 80 * FDPS_AT(i32, 0x64114);
    u32 v3 = (u32)sub_18AA0(a1);
    u8 *v4 = FDPS_PTR(u8, (u32)sub_18AD0(a1));
    i16 v5 = *FDPS_PTR(u8, v3 + 2);
    i16 v6 = (i16)((v5 - 1) * v4[6] + *(i16 *)FDPS_PTR(u8, v3 + 3));
    i16 v7 = (i16)((v5 - 1) * v4[8] + *(i16 *)FDPS_PTR(u8, v3 + 5));
    i16 v9 = *(i16 *)FDPS_PTR(u8, v3 + 18);
    i16 v10 = *(i16 *)FDPS_PTR(u8, v3 + 20);
    i16 v11 = *(i16 *)FDPS_PTR(u8, v3 + 22);
    u8 *p = FDPS_PTR(u8, v2);
    p[5] = 0; p[6] = 2; p[7] = (u8)a1; p[8] = (u8)a1; p[9] = 0;
    p[10] = 64;
    p[11] = *FDPS_PTR(u8, v3 + 12);
    p[12] = 64;
    p[13] = *FDPS_PTR(u8, v3 + 13);
    for (int i = 0; i < 4; ++i) {
        p[2 * i + 14] = (*FDPS_PTR(u8, v3 + 14 + i) == 255) ? 0x80 : 0;
        p[2 * i + 15] = *FDPS_PTR(u8, v3 + 14 + i);
    }
    p[22] = 0x80; p[24] = 0x80;
    memcpy(p + 26, FDPS_PTR(void, v3 + 8), 4);
    p[30] = 0;
    p[31] = *FDPS_PTR(u8, v3);
    p[32] = *FDPS_PTR(u8, v3 + 1);
    p[33] = (u8)v5;
    memset(p + 34, 0, 6);
    p[49] = (u8)-1;
    *(i16 *)(p + 55) = (i16)(*v4 * v5 + v9);
    *(i16 *)(p + 57) = (i16)(v4[2] * v5 + v10);
    p[59] = *FDPS_PTR(u8, v3 + 7);
    p[60] = 0;
    *(i16 *)(p + 62) = (i16)(v5 * v4[4] + v11);
    *(i16 *)(p + 64) = v6;
    *(i16 *)(p + 66) = v6;
    *(i16 *)(p + 68) = v7;
    *(i16 *)(p + 70) = v7;
    int result = sub_23A90(FDPS_AT(i32, 0x64114));
    ++FDPS_AT(i32, 0x64114);
    return result;
}
