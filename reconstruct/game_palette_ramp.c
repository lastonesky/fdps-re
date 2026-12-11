/* RECONSTRUCTED (exact) — palette ramp cache builder
 * source: ../analysis/decomp/02ACF0.c/.asm.txt  (sub_2ACF0 @0x2ACF0)
 *         ../analysis/decomp/02AF40.c/.asm.txt  (sub_2AF40 @0x2AF40)
 *
 * dword_2ABD0 (18 dwords) resolved from FDPS.EXE.i64 via IDA MCP:
 *   0,1,2,3,4,5,6,7,8,0x10,0xF,0xE,0xD,0xC,0xB,0xA,0x9,0x8
 */

#include "fdps_orig.h"

/* RECONSTRUCTED (exact) — sub_2AF40 @0x2AF40: nearest palette entry */
int sub_2AF40(int a1, int a2, int a3, u8 *a4) {
    int best = 10000000;
    int idx = 256;
    for (int i = 0; i < 256; ++i) {
        int dr = a1 - *a4++;
        int dg = a2 - *a4++;
        int db = a3 - *a4++;
        int dist = dr * dr + dg * dg + db * db;
        if (dist < best) { best = dist; idx = i; }
    }
    return idx;
}

/* RECONSTRUCTED (exact) — sub_2ACF0 @0x2ACF0 */
void sub_2ACF0(intptr_t a1) {
    static const u32 ramp[18] = {
        0,1,2,3,4,5,6,7,8,0x10,0xF,0xE,0xD,0xC,0xB,0xA,0x9,0x8
    };
    int v1, v2, v13 = 0;
    u8 *pal = (u8 *)(void *)a1;
    u8 *out = FDPS_PTR(u8, 0x643F0);
    u32 *table = FDPS_PTR(u32, 0x653F0);
    u32 *lut = FDPS_PTR(u32, 0x657F0);

    for (int i = 0; i < 256; ++i) {
        table[i] = 0;
        u32 v6 = (u8)(4 * pal[3 * i + 2])
               | ((u32)(u8)(4 * pal[3 * i]) << 16)
               | ((u32)(u8)(4 * pal[3 * i + 1]) << 8);
        v1 = (sub_2AC20((int)v6) & 0xF0) << 12;
        v2 = (16 * (sub_2AC50((int)v6) & 0xF0)) | v1;
        lut[i] = (u32)(v2 | ((sub_2AC80((int)v6) & 0xF0) >> 4));
    }
    for (int j = 2; j < 18; ++j) {
        u32 v5 = ramp[j];
        u32 v4 = (u32)j << 8;
        for (int i = 0; i < 256; ++i)
            table[i + v4] = v5 * lut[i];
    }
    for (int k = 0; k < 16; ++k)
        for (int m = 0; m < 16; ++m)
            for (int n = 0; n < 16; ++n)
                out[v13++] = (u8)sub_2AF40(4 * m, 4 * k, 4 * n, pal);
}
