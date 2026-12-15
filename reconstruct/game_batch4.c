/* RECONSTRUCTED (exact) — batch-4 remaining READY TODO functions
 * sources: ../analysis/decomp/017980.c, 02E6A0.c, 0276C0.c, 024E70.c
 * Every expression, constant and branch is copied verbatim; only variable
 * names may differ. PLATFORM-PATCH:
 *   - framebuffer constants 0xA9609/0xA0504 -> FDPS_PTR
 *   - sub_2CFA0 / sub_18B30 / sub_18BC0 return linear addresses -> FDPS_PTR
 *   - sub_2A110 returns a real pointer; dword_69CB0[0] is used as such here
 *   - paired vblank -> shim (deadlock guard makes mode irrelevant)
 *   - sub_5652E(v)/free() void-return artefacts handled per project convention
 * All are link-verified (need real VFS/CEL resources to execute).
 */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* --- 0x17980-0x17C82: menu selection loop with left/right toggle --- */
int sub_17980(int a1) {
    u8 *v3;
    intptr_t v4;
    int v5 = 0, v6 = 0, v7 = 0, v1;
    u32 v8;

    sub_56523(a1);
    v3 = (u8 *)malloc(22046);
    sub_2F080((intptr_t)FDPS_PTR(void, 0xA9609), 320, (intptr_t)v3, 302, 302, 73);
    *v3 = 0; v3[301] = 0; v3[21744] = 0; v3[22045] = 0;
    while (v7 == 0) {
        sub_2E840();
        v4 = (intptr_t)malloc(86400);
        if (FDPS_AT(u8, 0x60070) != 0)
            sub_2F080((intptr_t)FDPS_PTR(void, 0xA0504), 320, v4 + 8664, 360, 312, 192);
        else
            sub_2BCF0(v4);
        sub_2F120((intptr_t)v3, 302, v4 + 50429, 360, 302, 73);
        if (FDPS_AT(u32, 0x60120) != 0)
            sub_5664B(FDPS_AT(i32, 0x60120), v4 + 39632, 125, 100, 360, 0, 0);
        if (v6 != 0) {
            sub_2D930(FDPS_AT(i32, 0x643E0), 8, v4, 360, 249, 123, 0, 0);
            sub_2D930(FDPS_AT(i32, 0x643E0), v5 / 3 % 4 + 9, v4, 360, 275, 123, 0, 0);
        } else {
            sub_2D930(FDPS_AT(i32, 0x643E0), 13, v4, 360, 275, 123, 0, 0);
            sub_2D930(FDPS_AT(i32, 0x643E0), v5 / 3 % 4 + 4, v4, 360, 249, 123, 0, 0);
        }
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080(v4 + 8664, 360, (intptr_t)FDPS_PTR(void, 0xA0504), 320, 312, 192);
        while (v5 == FDPS_AT(i32, 0x69D64)) ;
        v5 = FDPS_AT(i32, 0x69D64);
        free((void *)(intptr_t)v4);
        v1 = 0;  /* original: v1 = free(v4) (void in ISO C) */
        (void)v1;
        v8 = (u8)sub_5652E();  /* decomp sub_5652E(v1): fn takes no args */
        if (v8 < 0x7F) {
            switch (v8) {
                case 0x1C: case 0x39: v7 = 1; break;
                case 0x01: case 0x53: v7 = 1; v6 = -1; break;
                case 0x4B: v6 = 0; break;
                case 0x4D: v6 = 1; break;
                default: break;
            }
        }
    }
    free(v3);
    return v6;
}

/* --- 0x2E6A0-0x2E792: count reachable cells, clear their UI marks --- */
int sub_2E6A0(void) {
    i16 *v1;
    int j, i, v4, v5, v6, v7, result = 0;
    intptr_t map = (intptr_t)FDPS_AT(u32, 0x69CB0);  /* real pointer */
    intptr_t ui  = (intptr_t)FDPS_AT(u32, 0x60148);
    v4 = *(i16 *)(map + 7);
    v5 = *(i16 *)(map + 9);
    v6 = *(i16 *)(ui + 7);
    for (i = 0; ; ++i) {
        result = i;
        if (i >= v5) break;
        for (j = 0; j < v4; ++j) {
            sub_2B790(j, i);
            v7 = FDPS_AT(u8, 0x69D08) & 0x60;
            if ((v7 == 32 || v7 == 96) && FDPS_AT(u8, 0x640D8 + FDPS_AT(i16, 0x69D06)) != 0) {
                v1 = (i16 *)(map + 2 * (j + v4 * i) + 11);
                ++*v1;
                *(u8 *)(ui + j + v6 * i + 16) = 0;
            }
        }
    }
    return result;
}

/* --- 0x276C0-0x2780D: draw an 8-slot item/inventory row --- */
int sub_276C0(int a1, int a2, int a3, intptr_t a4, int a5) {
    u8 v6[40];
    int result, v7, i, v9, v10;
    intptr_t v11, v12;

    result = sub_27810(a1, (int)(intptr_t)v6);
    v7 = result;
    if (result != 0) {
        for (i = 0; i < 8; ++i) {
            v10 = i + a2;
            if (i + a2 < v7) {
                if (a3 == v10)
                    sub_2D930(FDPS_AT(i32, 0x643A8), 0, a4, a5, 0, 17 * i + 8, 0, 0);
                v9 = v6[v10];
                v12 = res_p((u32)sub_18BC0(v9));
                sub_15B80(a4 + a5 * (17 * i + 9) + 3, a5, 32);
                sub_1FF30(FDPS_AT(i32, 0x643D0), v9 + 446, a4 + a5 * (17 * i + 8) + 19, a5, 208, 0, 109);
                v11 = a4 + a5 * (17 * i + 13) + 102;
                sub_15B80(v11, a5, 66);
                sub_17520(v11 + 22, a5, *(u8 *)(v12 + 5), 4, 0);
            }
            result = i;
        }
    }
    return result;
}

/* --- 0x24E70-0x2510D: draw a unit's 8 status icons + numbers --- */
int sub_24E70(int a1, u32 a2, intptr_t a3, int a4) {
    u8 *v5;
    int result, v6, i, v9, v11;
    intptr_t v7;
    char v10;

    result = sub_2CFA0(a1);
    v6 = result;
    if (a2 < 8)
        result = sub_2D930(FDPS_AT(i32, 0x643A8), 0, a3, a4, 0, 17 * a2 + 8, 0, 0);
    for (i = 0; i < 8; ++i) {
        v10 = *(char *)FDPS_PTR(void, 2 * i + v6 + 10);
        if ((v10 & 0x80) == 0) {
            v9 = *FDPS_PTR(u8, 2 * i + v6 + 11);
            v5 = (u8 *)res_p((u32)sub_18B30(v9));
            if (*v5 != 0 && *v5 <= 0x15)
                v11 = 29;
            else if (*v5 != 0 && *v5 <= 0x27)
                v11 = 30;
            else
                v11 = 31;
            if ((v10 & 0x40) != 0)
                v11 += 4;
            sub_15B80(a3 + a4 * (17 * i + 9) + 3, a4, v11);
            sub_1FF30(FDPS_AT(i32, 0x643D0), v9 + 201, a3 + a4 * (17 * i + 8) + 19, a4, 208, 0, 109);
            v7 = a3 + a4 * (17 * i + 13) + 102;
            if (*v5 != 0 && *v5 <= 0x15) {
                sub_15B80(v7, a4, 64);
                sub_17520(a3 + a4 * (17 * i + 13) + 124, a4, *(i16 *)(v5 + 1), 4, 0);
            } else if (*v5 > 0x27) {
                if (v5[13] == 11) {
                    sub_15B80(v7, a4, 62);
                    sub_17520(a3 + a4 * (17 * i + 13) + 124, a4, *(i16 *)(v5 + 14), 4, 0);
                } else if (v5[13] == 12) {
                    sub_15B80(v7, a4, 63);
                    sub_17520(a3 + a4 * (17 * i + 13) + 124, a4, *(i16 *)(v5 + 14), 4, 0);
                } else {
                    sub_15B80(v7, a4, 67);
                }
            } else {
                sub_15B80(v7, a4, 65);
                sub_17520(a3 + a4 * (17 * i + 13) + 124, a4, *(i16 *)(v5 + 5), 4, 0);
            }
        }
        result = i;
    }
    return result;
}

/* --- 0x16E70-0x170AC: scroll a 320x200 image with a staggered wipe ---
 * source: ../analysis/decomp/016E70.c
 * static tables at 0x14778/1479C/147C0/147E4 are 9-i32 arrays from seg_010000.
 * a1 = source pixel buffer (real ptr), a2 = destination (real ptr), a3 = phase. */
int sub_16E70(intptr_t a1, intptr_t a2, int a3) {
    i32 v7[9], v6[9], v5[9], v4[9];
    int v8, v9;
    intptr_t v10 = (intptr_t)malloc(64000);
    memcpy(v7, FDPS_PTR(void, 0x14778), sizeof v7);
    memcpy(v6, FDPS_PTR(void, 0x1479C), sizeof v6);
    memcpy(v5, FDPS_PTR(void, 0x147C0), sizeof v5);
    memcpy(v4, FDPS_PTR(void, 0x147E4), sizeof v4);
    memmove((void *)(intptr_t)v10, (void *)(intptr_t)a1, 64000);
    if (v7[a3] >= 0) { v8 = 133; v9 = v7[a3]; }
    else { v8 = v7[a3] + 133; v9 = 0; }
    sub_2F080(a2 + 148 - v8, 320, v9 + v10, 320, v8, 108);
    sub_2F080(a2 + 34575, 320, v10 + 320 * v6[a3] + 15, 320, 133, 200 - v6[a3]);
    v8 = 320 - v5[a3];
    if (v8 > 158) v8 = 158;
    sub_2F080(a2 + 14228, 320, v5[a3] + v10 + 14080, 320, v8, 156);
    v8 = v4[a3] + 44;
    sub_2F080(a2 + 320 * (44 - v8) + 148, 320, v10 + 148, 320, 158, v8);
    j___delay(15);
    while ((fdps_platform_inp(986) & 8) == 0) ;
    while ((fdps_platform_inp(986) & 8) != 0) ;
    memmove(FDPS_PTR(void, 0xA0000), (void *)(intptr_t)v10, 64000);
    free((void *)(intptr_t)v10);
    return 0;  /* original: return free(v10) */
}

/* --- 0x1F310-0x1F4E0: 22-step scroll of the status menu ---
 * source: ../analysis/decomp/01F310.c */
void sub_1F310(void) {
    u8 v0[28];
    u8 *v1;
    int v2, i, j, v6, v7;
    memcpy(v0, FDPS_PTR(void, 0x1C284), 24);
    v0[24] = 15;
    if (FDPS_AT(i32, 0x64378) != 0) {
        for (i = 0; i < 22; ++i) {
            intptr_t v3b = (intptr_t)malloc(86400);
            sub_2BCF0(v3b);
            for (j = 0; j < FDPS_AT(i32, 0x64378); ++j) {
                if (FDPS_AT(u8, 0x642B0 + j) != 0xFF) {
                    v1 = FDPS_PTR(u8, sub_2CFA0(FDPS_AT(u8, 0x641E8 + j)));
                    v2 = *v1;
                    v7 = v1[1];
                    sub_2D930(FDPS_AT(i32, 0x643DC), FDPS_AT(u8, 0x642B0 + j), v3b, 360,
                              24 * v2 - FDPS_AT(i32, 0x69CE4) + FDPS_AT(u8, 0x64120 + j) + 24,
                              v0[i + j % 4] + 24 * v7 - FDPS_AT(i32, 0x69CE0) + 21, 0, 0);
                }
            }
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            sub_2F080(v3b + 8664, 360, (intptr_t)FDPS_PTR(void, 0xA0504), 320, 312, 192);
            while (v6 == FDPS_AT(i32, 0x69D64)) ;
            v6 = FDPS_AT(i32, 0x69D64);
            free((void *)v3b);
        }
        j___delay(500);
        FDPS_AT(i32, 0x64378) = 0;
    }
}

/* --- 0x16830-0x168C9: load/decode STATUS.CEL into a fresh 64000 buffer ---
 * source: ../analysis/decomp/016830.c
 * sub_39820 takes a real char*; segment strings are writable. */
intptr_t sub_16830(void) {
    intptr_t v1, v2, v3;
    v1 = (intptr_t)sub_39820((intptr_t)FDPS_PTR(char, 0x60128));
    v2 = sub_39940((const char *)FDPS_PTR(char, 0x61590), v1);
    v3 = (intptr_t)malloc(64000);
    free((void *)v1);
    sub_5664B(*(u32 *)(intptr_t)(v2 + 15) + v2, v3, 320, 200, 320, 0, 0);
    free((void *)v2);
    return v3;
}

/* --- 0x26DD0-0x26F99: play a 2-frame-per-step effect SAF on a unit set ---
 * source: ../analysis/decomp/026DD0.c
 * EffectCtx is v4[0..4] + adjacent v5/v6/v7/v8 (9 words): [5]=SAF handle,
 * [6]=step index, [7]/[8]=0. a1=unit count, a2=unit-index byte array (real
 * ptr), a3=VFS resource name (real char*). */
int sub_26DD0(int a1, intptr_t a2, const char *a3) {
    u32 v4[9];
    intptr_t v5;
    int v6, v10 = 0, v11, i, k, j;
    bool v13;
    u8 *v15;

    v4[0] = (u32)(intptr_t)fdps_malloc32(86400);
    v4[1] = 360; v4[2] = 240;
    v5 = sub_2A110(FDPS_PTR(char, 0x60128), a3);  /* "MISC.VFS" */
    v4[5] = (u32)v5;
    v4[7] = 0; v4[8] = 0;  /* original: v7 = 0; v8 = 0 (EffectCtx[7]/[8]) */
    v11 = sub_144D0(v5);
    for (i = 0; i < v11; ++i) {
        for (j = 0; j < 2; ++j) {
            sub_2BCF0((intptr_t)v4[0]);
            v6 = i; v4[6] = (u32)v6;
            for (k = 0; k < a1; ++k) {
                v15 = FDPS_PTR(u8, sub_2CFA0(*(u8 *)(intptr_t)(k + a2)));
                v4[3] = (u32)(24 * *v15 - FDPS_AT(i32, 0x69CE4) - 24);
                v4[4] = (u32)(24 * v15[1] - FDPS_AT(i32, 0x69CE0) - 30);
                v13 = (k == 0 && j == 0);
                sub_14140(v4, (char)v13);
            }
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            sub_2F080(v4[0] + 8664, 360, (intptr_t)FDPS_PTR(void, 0xA0504), 320, 312, 192);
            while (v10 == FDPS_AT(i32, 0x69D64)) ;
            v10 = FDPS_AT(i32, 0x69D64);
        }
    }
    free((void *)(intptr_t)v4[0]);
    free((void *)v5);
    return 0;  /* original: return free(v5) */
}
