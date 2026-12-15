/* RECONSTRUCTED, Stage 3
 * source: ../analysis/decomp/022F10.c (sub_22F10 @0x22F10-0x23017)
 *         ../analysis/decomp/02D930.c (sub_2D930 @0x2D930-0x2D9A5)
 *         ../analysis/decomp/05664B.c (sub_5664B @0x5664B-0x5677D)
 *
 * outp(968, index) / outp(969, value) are DOS DAC port writes; they are
 * redirected to fdps_platform_outp(), which records them in fdps_dac[].
 * sub_5664B dispatches to 13 __usercall RLE variants; those variants are
 * still explicit stubs because their register ABI cannot be called from C. */

#include "fdps_orig.h"

int sub_56B9A(int a1, int a2, int a3, int a4);
int sub_56E84(int a1, int a2, int a3, int a4);
char sub_5738B(int a1, intptr_t gfx, u8 *dst, u8 *src);
char sub_57686(int a1, intptr_t gfx, u8 *dst, u8 *src);
char sub_57503(int a1, intptr_t gfx, u8 *dst, u8 *src);
int sub_577E4(int a1, int a2, int a3, int a4);

int sub_2D930(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7, char a8) {
    /* PLATFORM-PATCH: original a1 is a 32-bit flat CEL pointer and the
     * decomp reads *(_WORD*)(a1+7/+9).  The frame-offset line already uses a
     * direct host dereference; on a 64-bit host the width/height must be read
     * the same way.  FDPS_AT() here would add fdps_orig_mem to a malloc()
     * pointer and read unrelated memory. */
    return sub_5664B(
        (intptr_t)(*(u32 *)(intptr_t)(4 * a2 + a1 + 15) + a1),
        a3 + a4 * a6 + a5,
        *(i16 *)(intptr_t)(a1 + 7),
        *(u16 *)(intptr_t)(a1 + 9),
        a4, a7, a8);
}

int sub_5664B(intptr_t a1, intptr_t a2, int a3, i16 a4, int a5, intptr_t a6, char a7) {
    (void)a1; (void)a2; (void)a6; /* unused in the original body too */
    int v7 = a5 - a3;
    i16 v8 = (i16)((a4 & 0xFF) | ((i16)a7 << 8));
    FDPS_AT(i16, 0x7002E) = (i16)a5;
    FDPS_AT(i16, 0x70024) = (i16)a3;
    FDPS_AT(i16, 0x70022) = a4;
    switch (a7) {
        /* Original sets ESI=a1, EDI=a2, EDX=(a5-a3) and word_70024/70022
         * before the call; sub_5677D reads those as src/dst/pitch. */
        case 0:  return sub_5677D((u8 *)(intptr_t)a1, (u8 *)(intptr_t)a2, v7);
        /* cases 1-3 read the colour-table base from a6 (gfx struct);
         * a6 is sub_5664B's 6th argument, passed through EBP. */
        case 1:  return sub_567FD((u8 *)(intptr_t)a1, (u8 *)(intptr_t)a2, v7, (intptr_t)a6);
        case 2:  return sub_56895((u8 *)(intptr_t)a1, (u8 *)(intptr_t)a2, v7, (intptr_t)a6);
        case 3:  return sub_56927((u8 *)(intptr_t)a1, (u8 *)(intptr_t)a2, (intptr_t)v7, (intptr_t)a6);
        case 4:  return sub_569CE((intptr_t)a6, (u8 *)(intptr_t)a2, (u8 *)(intptr_t)a1);
        case 5:  return sub_56B9A(0, v7, v8, 0);
        case 6:  return sub_56E84(0, v7, v8, 0);
        case 7:  return sub_572C1((u8 *)(intptr_t)a2, (u8 *)(intptr_t)a1);
        case 8:  return sub_5735D((u8 *)(intptr_t)a1, (u8 *)(intptr_t)a2);
        /* case 9/11: EDX=pitch_delta(a5-a3), EBP=gfx(a6), EDI=dst(a2), ESI=src(a1) */
        case 9:  return sub_5738B(v7, a6, (u8 *)(intptr_t)a2, (u8 *)(intptr_t)a1);
        case 10: return sub_57503(v7, a6, (u8 *)(intptr_t)a2, (u8 *)(intptr_t)a1);
        case 11: return sub_57686(v7, a6, (u8 *)(intptr_t)a2, (u8 *)(intptr_t)a1);
        case 12: return sub_577E4(0, v7, v8, 0);
        default: return 0;
    }
}


int sub_22F10(u8 *a1, int a2, int a3, int a4, int a5, int a6) {
    int result;
    fdps_dac_begin();
    while (1) {
        result = a2;
        if (a2 > a3) break;
        fdps_platform_outp(968, a2);
        int v8 = *a1 + a4;
        if (v8 <= 63) {
            if (v8 < 0) v8 &= ~0xFF;
            fdps_platform_outp(969, v8);
        } else {
            fdps_platform_outp(969, 63);
        }
        int v9 = a1[1] + a5;
        if (v9 <= 63) {
            if (v9 < 0) v9 &= ~0xFF;
            fdps_platform_outp(969, v9);
        } else {
            fdps_platform_outp(969, 63);
        }
        int v10 = a1[2] + a6;
        if (v10 <= 63) {
            if (v10 < 0) v10 &= ~0xFF;
            fdps_platform_outp(969, v10);
        } else {
            fdps_platform_outp(969, 63);
        }
        a1 += 3;
        ++a2;
    }
    fdps_dac_end();
    return result;
}
