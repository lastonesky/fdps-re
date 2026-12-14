/* RECONSTRUCTED (exact) — SAF effect dispatch chain
 * source: ../analysis/decomp/013ED0.c, 013FD0.c, 014140.c
 *
 * IDA signatures (verified from FDPS.EXE.i64):
 *   sub_13ED0(_DWORD *a1) -> _DWORD*
 *   sub_13FD0(_DWORD *a1) -> _DWORD*
 *   sub_14140(_DWORD *a1, char a2) -> int
 *
 * a1 is a 9-word (36-byte) render context:
 *   [0] dest buffer base, [1] stride (360), [2] height (240), [3] x, [4] y,
 *   [5] SAF base, [6] frame index, [7] blend gfx descriptor, [8] blend mode.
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
    int v2 = *(u16 *)(v6 + 7);        /* tile w (asm: zero-ext u16) */
    int v3 = *(u16 *)(v6 + 9);        /* tile h */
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
                    u32 dst32 = a1[0] + a1[1] * (u32)v5 + (u32)v4;  /* base + y*stride + x */
                    return (u32)sub_5664B(
                        frame, (intptr_t)dst32,
                        v2, (i16)v3, (int)a1[1],
                        (intptr_t)a1[7], (char)a1[8]);
                }
            }
        }
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_13FD0 @0x13FD0
 * PLATFORM-PATCH (de-guest): a1[5] is the SAF base REAL pointer.
 *
 * Hex-Rays splits the 36-byte memmove'd copy into named stack locals that
 * ALIAS the copy's fields (asm: var_3C=copy[3], var_38=copy[4],
 * var_30=copy[6]); the stores below are the live per-tile position/frame
 * data flow, NOT dead code. Draws a cols x rows tile grid; tile (j,i) blits
 * frame *v14 at (a1[3]+j*tile_w, a1[4]+i*tile_h). */
u32 sub_13FD0(EffectCtx a1) {
    intptr_t v13 = (intptr_t)a1[5];
    u32 result = (u32)(uintptr_t)a1;
    if (*(u16 *)(v13 + 22) > (int)a1[6] && (int)a1[6] >= 0) {
        int v6 = *(u16 *)(v13 + 7);      /* tile w */
        int v7 = *(u16 *)(v13 + 9);      /* tile h */
        intptr_t v14 = v13 + *(u32 *)(v13 + 4 * a1[6] + *(u32 *)(v13 + 24));
        int v8 = *(i16 *)(v14);          /* cols (asm movsx) */
        int v9 = *(i16 *)(v14 + 2);      /* rows */
        v14 += 4;
        EffectCtx v2;
        memcpy(v2, a1, 36);
        int i = 0, j;
        for (;;) {
            result = i;
            if (i >= v9) break;
            v2[3] = a1[3];               /* x resets to base each row */
            for (j = 0; j < v8; ++j) {
                v2[6] = (u32)(i32)*(i16 *)(v14);   /* tile frame index (movsx) */
                sub_13ED0(v2);
                v14 += 2;
                v2[3] += v6;             /* x += tile w */
            }
            v2[4] += v7;                 /* y += tile h */
            ++i;
        }
    }
    return result;
}

/* Blend descriptor for RLE cases 9/11 (sub_5738B/sub_57686 ABI: four intptr_t
 * slots holding GUEST LINEAR table addresses — same convention as sub_2CB30).
 * The original keeps it in adjacent stack cells and stores &v11 into the u32
 * copy[7]; a local's host address may not fit u32, so use one low-4GiB buffer. */
static intptr_t *fx_blend_gfx(void) {
    static intptr_t *g = NULL;
    if (!g) {
        g = (intptr_t *)fdps_malloc32(4 * sizeof(intptr_t));
        g[0] = 0x653F0;   /* 18*256-dword blend table base */
        g[2] = 0x643F0;   /* 16^3 RGB cube LUT base */
        g[3] = 0;
    }
    return g;
}

/* RECONSTRUCTED (exact) — sub_14140 @0x14140
 * PLATFORM-PATCH (de-guest): a1[5] is the SAF data REAL pointer (fdps_malloc32,
 * low 4GiB) — dereference directly. Per sub-frame (13-byte entry at frame+10)
 * the stores below write into the memmove'd copy (asm stack aliases:
 * var_40=copy[3], var_3C=copy[4], var_34=copy[6], var_2C=copy[8],
 * var_30=copy[7]) — the live position/frame/blend data flow to sub_13FD0. */
int sub_14140(EffectCtx a1, char a2) {
    intptr_t v12 = (intptr_t)a1[5];
    int v4 = (int)a1[6];
    intptr_t v3 = *(u16 *)(v12 + 12) > v4 && v4 >= 0
        ? v12 + *(u32 *)(v12 + 4 * v4 + *(u32 *)(v12 + 14)) : 0;
    int result = (int)v3;
    if (v3 != 0) {
        EffectCtx v5;
        intptr_t v14 = v3 + 10;
        memcpy(v5, a1, 36);
        for (int i = 0; ; ++i) {
            result = *(i16 *)(v3 + 8);    /* v15[4]: signed word at frame+8 (movsx [eax+8]) */
            if (result <= i) break;
            if (a1[8] == 0) {
                int v18 = *(u8 *)(v14 + 6);
                if (v18 == 0) {
                    v5[8] = 0;
                } else if (v18 == 1) {
                    intptr_t *gfx = fx_blend_gfx();
                    gfx[1] = 16 - *(i16 *)(v14 + 7);
                    v5[8] = 9;
                    v5[7] = (u32)(uintptr_t)gfx;
                }
            }
            v5[3] = a1[3] + (u32)*(i16 *)(v14 + 2);   /* x + sub-frame offset */
            v5[4] = a1[4] + (u32)*(i16 *)(v14 + 4);   /* y + sub-frame offset */
            v5[6] = *(u16 *)(v14);                    /* grid frame index */
            sub_13FD0(v5);
            v14 += 13;
        }
        if (a2 != 0) {
            /* asm: movsx word ptr [frame] — a 16-bit arg to the AIL stub.
             * (The original returns sub_142D0's value here; the stub is void.) */
            sub_142D0((int)v12, *(i16 *)(v3));
            return result;
        }
    }
    return result;
}
