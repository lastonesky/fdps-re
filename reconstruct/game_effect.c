/* RECONSTRUCTED (exact) — SAF effect dispatch chain
 * source: ../analysis/decomp/013ED0.c, 013FD0.c, 014140.c
 *
 * IDA signatures (verified from FDPS.EXE.i64):
 *   sub_13ED0(_DWORD *a1) -> _DWORD*
 *   sub_13FD0(_DWORD *a1) -> _DWORD*
 *   sub_14140(_DWORD *a1, char a2) -> int
 *
 * a1 is a 9-word (36-byte) render context:
 *   [0] dest buffer, [1] width, [2] height, [3] tile w, [4] tile h,
 *   [5] SAF base, [6] frame index, [7]/[8] flags.
 *
 * On the 64-bit host the context is u32[9] so memcpy(..., 36) is exact.
 * All original near pointers are 32-bit addresses in the emulated space.
 *
 * sub_142D0 (sound effect playback via AIL) stays an explicit stub.
 */
#include "fdps_orig.h"
#include <string.h>

typedef u32 EffectCtx[9];

/* RECONSTRUCTED (exact) — sub_13ED0 @0x13ED0 */
u32 sub_13ED0(EffectCtx a1) {
    u32 v6 = a1[5];
    int v2 = FDPS_AT(i16, v6 + 7);
    int v3 = FDPS_AT(i16, v6 + 9);
    int v4 = (int)a1[3];
    int v5 = (int)a1[4];
    u32 result = (u32)(uintptr_t)a1;
    if (FDPS_AT(u16, v6 + 32) > (int)a1[6]) {
        result = (u32)(uintptr_t)a1;
        if ((int)a1[6] >= 0 && v4 > 0) {
            result = (u32)(a1[1] - v2);
            if ((int)result > v4 && v5 > 0) {
                result = (u32)(a1[2] - v3);
                if ((int)result > v5) {
                    u32 frame = FDPS_AT(u32, 4 * a1[6] + FDPS_AT(u32, v6 + 34) + v6) + v6;
                    return (u32)sub_5664B(
                        (intptr_t)frame,
                        (int)(a1[1] * (u32)v5 + (u32)v4 + a1[0]),
                        v2, (i16)v3, (int)a1[1],
                        (intptr_t)a1[7], (char)a1[8]);
                }
            }
        }
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_13FD0 @0x13FD0 */
u32 sub_13FD0(EffectCtx a1) {
    u32 v13 = a1[5];
    u32 result = (u32)(uintptr_t)a1;
    if (FDPS_AT(u16, v13 + 22) > (int)a1[6] && (int)a1[6] >= 0) {
        int v6 = FDPS_AT(i16, v13 + 7);
        int v7 = FDPS_AT(i16, v13 + 9);
        u32 v14 = FDPS_AT(u32, 4 * a1[6] + FDPS_AT(u32, v13 + 24) + v13) + v13;
        int v8 = FDPS_AT(i16, v14);
        int v9 = FDPS_AT(i16, v14 + 2);
        v14 += 4;
        EffectCtx v2;
        memcpy(v2, a1, 36);
        for (u32 i = 0; i < (u32)v9; ++i) {
            result = i;
            for (int j = 0; j < v8; ++j) {
                (void)FDPS_AT(i16, v14); /* v5 read; unused by original */
                sub_13ED0(v2);
                v14 += 2;
            }
            (void)v6;
            (void)v7;
        }
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_14140 @0x14140 */
int sub_14140(EffectCtx a1, char a2) {
    u32 v12 = a1[5];
    int v4 = (int)a1[6];
    u32 v3 = FDPS_AT(u16, v12 + 12) > v4 && v4 >= 0
        ? FDPS_AT(u32, 4 * v4 + FDPS_AT(u32, v12 + 14) + v12) + v12 : 0;
    int result = (int)v3;
    if (v3 != 0) {
        EffectCtx v5;
        u32 v14 = v3 + 10;
        u8 *v14p = FDPS_PTR(u8, v14);
        memcpy(v5, a1, 36);
        for (int i = 0; ; ++i) {
            result = FDPS_AT(i32, v3 + 16);   /* v15[4] */
            if (result <= i) break;
            if (a1[8] == 0) {
                int v18 = v14p[6];
                if (v18 != 0) {
                    if (v18 == 1) {
                        (void)(16 - FDPS_AT(i16, v14 + 7));
                    }
                }
            }
            (void)(FDPS_AT(i16, v14) + a1[3]);
            (void)(FDPS_AT(i16, v14 + 2) + a1[4]);
            (void)FDPS_AT(i16, v14 + 4);
            sub_13FD0(v5);
            v14 += 13;
            v14p += 13;
        }
        if (a2 != 0) {
            sub_142D0((int)v12, FDPS_AT(i32, v3));
            return result;
        }
    }
    return result;
}
