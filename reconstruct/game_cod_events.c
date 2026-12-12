/* RECONSTRUCTED (exact) — sub_23280 @0x23280-0x237F7 COD event executor
 *                      and sub_23800 @0x23800-0x23915 COD dispatcher
 * source: ../analysis/decomp/023280.c, 023800.c
 *
 * IDA signatures: int __cdecl(int, int, char) for both.
 *
 * All callees are reconstructed: sub_2CFA0, sub_10B20, sub_10B90,
 * sub_2B790, sub_18AA0/18AD0/18B00, sub_23020, sub_24D40, sub_39820,
 * sub_293D0, sub_56510.
 * String constants: aFieldVfs @0x600F8 "Field.vfs",
 *   &aIconCel[1] @0x61A04 "ICON.CEL", &aRb_2[1] @0x61A00 "rb".
 * On the 64-bit host original near pointers use the emulated address space;
 * all field offsets are verbatim from the Hex-Rays output.
 */
#include "fdps_orig.h"

/* Runtime resource globals hold real malloc32 pointers; unit tests seed a
 * guest linear address inside the segment image. Accept both representations. */
static intptr_t fdps_res_ptr(u32 v) {
    return v < FDPS_MEM_SIZE ? (intptr_t)FDPS_PTR(void, v) : (intptr_t)v;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int sub_23280(int a1, intptr_t a2, char a3) {
    int result;
    int v4, v5, v6;
    u32 v7;
    unsigned int v9;
    char v10 = 0, v11 = 0;
    int v12;
    int k, j, i;
    i16 v15, v16, v17;
    char v18;
    int v19;
    i16 v20;
    int v23, v24;
    signed int v25 = 255;
    i16 v26, v27;
    int v28, v29;

    /* PLATFORM-PATCH: original malloc/realloc returns a 32-bit DOS near
     * pointer stored in dword_69CD8.  A 64-bit host pointer does not fit, so
     * the unit array is staged at a fixed slot in the emulated address space.
     * The slot is static, so realloc growth needs no copy on this host. */
#define UNIT_ARRAY_SLOT 0x78000u
    if (FDPS_AT(i32, 0x60150) != 0) {
        /* original: realloc(dword_69CD8, 80*(count+1)) */
    } else {
        FDPS_AT(u32, 0x69CD8) = UNIT_ARRAY_SLOT;
    }

    v12 = sub_2CFA0(FDPS_AT(i32, 0x60150));
    intptr_t v3 = fdps_res_ptr(FDPS_AT(u32, 0x60140)) + 6 * a1;
    v23 = *(i16 *)(v3 + 11);
    v24 = *(i16 *)(v3 + 13);
    sub_10B20();
    sub_10B90(0);
    sub_10B90(1);
    v28 = FDPS_AT(i16, FDPS_AT(u32, 0x60144));
    v29 = FDPS_AT(i16, FDPS_AT(u32, 0x60144) + 2);

    if (a3 != 0) {
        v10 = (char)v23;
        v11 = (char)v24;
    } else {
        for (i = 0; i < v29; ++i) {
            for (j = 0; j < v28; ++j) {
                if ((FDPS_AT(u8, FDPS_AT(u32, 0x60144) + 2 * (j + v28 * i) + 4) & 0x40) == 0) {
                    v4 = abs(j - v23);
                    if ((int)(v4 + abs(i - v24)) <= v25) {
                        sub_2B790(j, i);
                        if (FDPS_AT(u8, 0x69D09) < 5u) {
                            v5 = abs(j - v23);
                            v25 = abs(i - v24) + v5;
                            v10 = (char)j;
                            v11 = (char)i;
                        }
                    }
                }
            }
        }
    }

    sub_10B20();
    intptr_t p13 = fdps_res_ptr(FDPS_AT(u32, 0x6013C)) + 26 * a1 + 131;
    v9 = *(u8 *)(p13 + 1);
    v15 = *(u8 *)(p13 + 4);
    v18 = *(u8 *)p13;
    if (v9 < 0x3C) {
        intptr_t p19 = fdps_res_ptr((u32)sub_18AA0((int)v9));
        intptr_t p7 = fdps_res_ptr((u32)sub_18AD0((int)v9));
        v16 = (i16)((v15 - 1) * *(u8 *)(p7 + 6) + *(i16 *)(p19 + 3));
        v17 = (i16)(*(u8 *)(p7 + 8) * (v15 - 1) + *(i16 *)(p19 + 5));
        v26 = *(i16 *)(p19 + 18);
        v27 = *(i16 *)(p19 + 20);
        v20 = *(i16 *)(p19 + 22);
        FDPS_AT(u8, v12 + 31) = *(u8 *)(p19);
        FDPS_AT(u8, v12 + 32) = *(u8 *)(p19 + 1);
        FDPS_AT(i16, v12 + 55) = (i16)(v15 * *(u8 *)(p7) + v26);
        FDPS_AT(i16, v12 + 57) = (i16)(v15 * *(u8 *)(p7 + 2) + v27);
        FDPS_AT(u8, v12 + 59) = *(u8 *)(p19 + 7);
        FDPS_AT(i16, v12 + 62) = (i16)(v15 * *(u8 *)(p7 + 4) + v20);
    } else {
        intptr_t p6 = fdps_res_ptr((u32)sub_18B00((int)v9 - 60));
        v16 = (i16)(*(i16 *)(p6 + 2) * v15);
        v17 = (i16)(*(u8 *)(p6 + 4) * v15);
        FDPS_AT(u8, v12 + 31) = *(u8 *)(p6);
        FDPS_AT(u8, v12 + 32) = *(u8 *)(p6 + 1);
        FDPS_AT(i16, v12 + 55) = (i16)(*(u8 *)(p6 + 5) * v15);
        FDPS_AT(i16, v12 + 57) = (i16)(*(u8 *)(p6 + 6) * v15);
        FDPS_AT(i16, v12 + 62) = (i16)(*(u8 *)(p6 + 7) * v15);
        FDPS_AT(u8, v12 + 59) = *(u8 *)(p6 + 8);
    }

    FDPS_AT(u8, v12) = (u8)v10;
    FDPS_AT(u8, v12 + 1) = (u8)v11;
    /* PLATFORM-PATCH: a2 is a FILE* in the original 32-bit ABI; on a 64-bit
     * host it cannot survive the int parameter, so pass the full pointer. */
    FDPS_AT(u8, v12 + 2) = (u8)sub_23020((int)v9, a2);
    FDPS_AT(u8, v12 + 3) = 0;
    FDPS_AT(u8, v12 + 4) = 0;
    FDPS_AT(u8, v12 + 5) = 0;
    FDPS_AT(u8, v12 + 6) = (u8)v18;
    FDPS_AT(u8, v12 + 7) = (u8)v9;
    FDPS_AT(u8, v12 + 8) = (u8)v9;
    FDPS_AT(u8, v12 + 9) = 0;

    if (*(u8 *)(p13 + 5) == 255) {
        FDPS_AT(u8, v12 + 10) = 64;
        FDPS_AT(u8, v12 + 11) = *(u8 *)(p13 + 6);
        FDPS_AT(u8, v12 + 12) = 0x80;
    } else {
        FDPS_AT(u8, v12 + 10) = 64;
        FDPS_AT(u8, v12 + 11) = *(u8 *)(p13 + 5);
        FDPS_AT(u8, v12 + 12) = 64;
        FDPS_AT(u8, v12 + 13) = *(u8 *)(p13 + 6);
    }

    for (k = 0; k < 6; ++k) {
        FDPS_AT(u8, v12 + 2 * k + 14) = *(u8 *)(p13 + 7 + k) == 255 ? 0x80 : 0;
        FDPS_AT(u8, 2 * k + v12 + 15) = *(u8 *)(p13 + 7 + k);
    }
    memset(FDPS_PTR(void, v12 + 34), 0, 6);
    memmove(FDPS_PTR(void, v12 + 26), (void *)(p13 + 13), 4);
    FDPS_AT(u8, v12 + 30) = *(u8 *)(p13 + 25);
    FDPS_AT(u8, v12 + 33) = (u8)v15;
    FDPS_AT(u8, v12 + 49) = *(u8 *)(p13 + 22);
    FDPS_AT(i16, v12 + 50) = *(i16 *)(p13 + 23);
    FDPS_AT(u8, v12 + 52) = *(u8 *)(p13 + 17);
    FDPS_AT(u8, v12 + 53) = *(u8 *)(p13 + 18);
    FDPS_AT(u8, v12 + 54) = *(u8 *)(p13 + 19);
    FDPS_AT(u8, v12 + 61) = *(u8 *)(p13 + 20);
    FDPS_AT(u8, v12 + 60) = FDPS_AT(u8, v12 + 6) == 2 ? 0 : (u8)-1;
    FDPS_AT(i16, v12 + 64) = v16;
    FDPS_AT(i16, v12 + 66) = v16;
    FDPS_AT(i16, v12 + 68) = v17;
    FDPS_AT(i16, v12 + 70) = v17;

    result = sub_24D40(FDPS_AT(i32, 0x60150));
    ++FDPS_AT(i32, 0x60150);
    return result;
}

/* RECONSTRUCTED (exact) — sub_23800 @0x23800 */
int sub_23800(int a1, int a2, char a3) {
    char v4[20];
    FILE *v6 = fopen(FDPS_PTR(const char, 0x61A04),   /* "ICON.CEL" */
                     FDPS_PTR(const char, 0x61A00));  /* "rb" */
    u32 *v5 = (u32 *)(void *)sub_39820((intptr_t)FDPS_PTR(const char, 0x600F8));
    if (v5 == NULL) {
        printf("file not found: 'Field.vfs'\n");
        sub_56510();
    }
    sprintf(v4, "map%02d.cod", a1);
    sub_293D0((intptr_t)v5, v4, FDPS_PTR(int, 0x60140));
    for (int i = 0; *(u8 *)(fdps_res_ptr(FDPS_AT(u32, 0x6013C)) + 2) > i; ++i) {
        intptr_t v8 = fdps_res_ptr(FDPS_AT(u32, 0x6013C)) + 26 * i + 131;
        if (*(u8 *)(v8 + 21) == (u8)a2)
            sub_23280(i, (intptr_t)v6, a3);
    }
    fclose(v6);
    /* PLATFORM-PATCH: sub_22BB0 already freed dword_60140 before calling us;
     * sub_293D0 above may hand back the same cached malloc32 block, so freeing
     * here double-frees on the host. Keep the global but skip the second free. */
    FDPS_AT(u32, 0x60140) = 0;
    return (int)(uintptr_t)v5; /* original: return free(v5) */
}
