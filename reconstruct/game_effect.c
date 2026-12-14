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

/* RECONSTRUCTED (exact) — sub_13ED0 @0x13ED0
 * PLATFORM-PATCH (de-guest): a1[5] is the SAF base REAL pointer
 * (fdps_malloc32, low 4GiB) — dereference directly, not via FDPS_AT. */
u32 sub_13ED0(EffectCtx a1) {
    intptr_t v6 = (intptr_t)a1[5];
    int v2 = *(i16 *)(v6 + 7);
    int v3 = *(i16 *)(v6 + 9);
    int v4 = (int)a1[3];
    int v5 = (int)a1[4];
    u32 result = (u32)(uintptr_t)a1;
    if (*(u16 *)(v6 + 32) > (int)a1[6]) {
        result = (u32)(uintptr_t)a1;
        if ((int)a1[6] >= 0 && v4 > 0) {
            result = (u32)(a1[1] - v2);
            if ((int)result > v4 && v5 > 0) {
                result = (u32)(a1[2] - v3);
                if ((int)result > v5) {
                    intptr_t frame = v6 + *(u32 *)(v6 + 4 * a1[6] + *(u32 *)(v6 + 34));
                    return (u32)sub_5664B(
                        frame,
                        (int)(a1[1] * (u32)v5 + (u32)v4 + a1[0]),
                        v2, (i16)v3, (int)a1[1],
                        (intptr_t)a1[7], (char)a1[8]);
                }
            }
        }
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_13FD0 @0x13FD0
 * PLATFORM-PATCH (de-guest): a1[5] is the SAF base REAL pointer. */
u32 sub_13FD0(EffectCtx a1) {
    intptr_t v13 = (intptr_t)a1[5];
    u32 result = (u32)(uintptr_t)a1;
    if (*(u16 *)(v13 + 22) > (int)a1[6] && (int)a1[6] >= 0) {
        int v6 = *(i16 *)(v13 + 7);
        int v7 = *(i16 *)(v13 + 9);
        intptr_t v14 = v13 + *(u32 *)(v13 + 4 * a1[6] + *(u32 *)(v13 + 24));
        int v8 = *(i16 *)(v14);
        int v9 = *(i16 *)(v14 + 2);
        v14 += 4;
        EffectCtx v2;
        memcpy(v2, a1, 36);
        for (u32 i = 0; i < (u32)v9; ++i) {
            result = i;
            for (int j = 0; j < v8; ++j) {
                (void)*(i16 *)(v14); /* v5 read; unused by original */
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
    /* PLATFORM-PATCH (de-guest): a1[5] is the SAF data REAL pointer
     * (fdps_malloc32, low 4GiB) loaded by sub_39940 — dereference it directly
     * instead of via FDPS_AT, which would add the fdps_orig_mem base to a
     * real pointer. v3/v14 are derived real pointers (intptr_t). */
    intptr_t v12 = (intptr_t)a1[5];
    int v4 = (int)a1[6];
    intptr_t v3 = *(u16 *)(v12 + 12) > v4 && v4 >= 0
        ? v12 + *(u32 *)(v12 + 4 * v4 + *(u32 *)(v12 + 14)) : 0;
    int result = (int)v3;
    if (v3 != 0) {
        EffectCtx v5;
        intptr_t v14 = v3 + 10;
        u8 *v14p = (u8 *)(intptr_t)v14;
        memcpy(v5, a1, 36);
        for (int i = 0; ; ++i) {
            result = *(i16 *)(v3 + 8);    /* v15[4]: signed word at frame+8 (movsx [eax+8]) */
            if (result <= i) break;
            if (a1[8] == 0) {
                int v18 = v14p[6];
                if (v18 != 0) {
                    if (v18 == 1) {
                        (void)(16 - *(i16 *)(v14 + 7));
                    }
                }
            }
            /* Dead stores in the original (never written into the memmove'd
             * copy): v6=v14[1]+a1[3], v7=v14[2]+a1[4], v8=*v14 (u16). */
            (void)(*(i16 *)(v14 + 2) + a1[3]);
            (void)(*(i16 *)(v14 + 4) + a1[4]);
            (void)*(u16 *)(v14);
            sub_13FD0(v5);
            v14 += 13;
            v14p += 13;
        }
        if (a2 != 0) {
            sub_142D0((int)v12, *(i32 *)(v3));
            return result;
        }
    }
    return result;
}
