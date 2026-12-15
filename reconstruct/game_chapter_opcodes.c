/* RECONSTRUCTED (verbatim) — chapter-event opcode handlers
 * source: ../analysis/decomp/021E00.c, 022090.c, 0220D0.c, 022190.c,
 *         0221B0.c, 022290.c, 0223E0.c, 022450.c, 0224C0.c, 039820.c
 * These are the leaf callees of sub_21620 (chapter event-script interpreter). */
#include "fdps_orig.h"
#include <string.h>

/* Resource globals: real malloc32 pointers at runtime, guest linear in tests. */
static intptr_t res_ptr_for_events(u32 v) {
    return v < FDPS_MEM_SIZE ? (intptr_t)FDPS_PTR(void, v) : (intptr_t)v;
}
#include <string.h>

/* sub_223E0: fade to black in 16 steps (opcode 0x0E) */
void sub_223E0(int a1) {
    for (int i = 0; i < 64; i += 4) {
        while ((fdps_platform_inp(986) & 8) == 0) ;
        sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255, -i, -i, -i);
        j___delay(a1);
    }
}

/* sub_22450: fade from black in 17 steps (opcode 0x0F) */
void sub_22450(int a1) {
    for (int i = 64; i >= 0; i -= 4) {
        while ((fdps_platform_inp(986) & 8) == 0) ;
        sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255, -i, -i, -i);
        j___delay(a1);
    }
}

/* sub_220D0: set unit facing + redraw (opcode 0x02) */
int sub_220D0(int a1, int a2) {
    FDPS_AT(i32, 0x69CD0) = 0;
    FDPS_AT(u8, 0x60159) = 0;
    int v3 = *(u8 *)(a2 + a1 + 1);
    int v4 = *(u8 *)(a2 + a1 + 2);
    intptr_t v7 = a2 + 3;
    for (int i = 0; i < v4; ++i)
        *FDPS_PTR(u8, sub_2CFA0(*(u8 *)(v7 + 2 * i + a1)) + 3) =
            *(u8 *)(a1 + v7 + 2 * i + 1);
    for (int j = 0; j < v3; ++j) sub_2BC40();
    FDPS_AT(i32, 0x69CD0) = 1;
    FDPS_AT(u8, 0x60159) = 1;
    return 2 * v4 + v7;
}

/* sub_221B0: toggle unit visibility flag i&1 over 7 passes (opcode 0x09) */
int sub_221B0(int a1, int a2) {
    int v5 = *(u8 *)(a2 + a1 + 1);
    intptr_t v7 = a2 + 2;
    FDPS_AT(i32, 0x69CD0) = 0;
    FDPS_AT(u8, 0x60159) = 0;
    for (int i = 1; i < 8; ++i) {
        for (int j = 0; j < v5; ++j)
            *FDPS_PTR(u8, sub_2CFA0(*(u8 *)(j + v7 + a1)) + 5) = i & 1;
        for (int k = 0; k < 3; ++k) sub_2BC40();
    }
    FDPS_AT(i32, 0x69CD0) = 1;
    FDPS_AT(u8, 0x60159) = 1;
    return v5 + v7;
}

/* sub_21E00: smoothly scroll camera to grid (x,y) (opcode 0x05) */
int sub_21E00(int a1, int a2) {
    int v3 = 24 * *(u8 *)(a2 + a1 + 1);
    int v4 = 24 * *(u8 *)(a2 + a1 + 2);
    int v6 = abs(v3 - FDPS_AT(i32, 0x69CE4));
    int v7 = abs(v4 - FDPS_AT(i32, 0x69CE0));
    int v8 = (v6 <= v7) ? v7 / 24 : v6 / 24;
    if (v8 != 0) {
        int v9 = (v3 - FDPS_AT(i32, 0x69CE4)) / v8;
        int v10 = (v4 - FDPS_AT(i32, 0x69CE0)) / v8;
        for (int i = 0; i < v8; ++i) {
            FDPS_AT(i32, 0x69CE4) += v9;
            FDPS_AT(i32, 0x69CE0) += v10;
            sub_2BC40();
        }
    }
    FDPS_AT(i32, 0x69CD4) = v3 + 24;
    FDPS_AT(i32, 0x69CCC) = v4 + 24;
    FDPS_AT(i32, 0x69CE4) = v3;
    FDPS_AT(i32, 0x69CE0) = v4;
    return a2 + 3;
}

/* sub_224C0: relative camera move by (dx,dy) repeated n times (opcode 0x10) */
int sub_224C0(int a1, int a2) {
    int v3 = FDPS_AT(i32, 0x69CE4), v4 = FDPS_AT(i32, 0x69CE0);
    int v5 = *(u8 *)(a2 + a1 + 1);
    int v7 = *(u8 *)(a2 + a1 + 2);
    intptr_t v12 = a2 + 3;
    char v11 = FDPS_AT(u8, 0x60159);
    FDPS_AT(u8, 0x60159) = 0;
    for (int i = 0; i < v7; ++i) {
        int v9 = *(u8 *)(v12 + a1); if (v9 > 0x7F) v9 -= 256;
        int v10 = *(u8 *)(v12 + a1 + 1); if (v10 > 0x7F) v10 -= 256;
        v12 += 2;
        FDPS_AT(i32, 0x69CE4) = v9 + v3;
        FDPS_AT(i32, 0x69CE0) = v10 + v4;
        for (int j = 0; j < v5; ++j) sub_2BC40();
    }
    FDPS_AT(i32, 0x69CE4) = v3;
    FDPS_AT(i32, 0x69CE0) = v4;
    FDPS_AT(u8, 0x60159) = v11;
    return (int)v12;
}

/* sub_225D0: 3-way yes/no confirmation dialog (opcode 0x11) */
int sub_225D0(void) {
    int v3 = 3;
    sub_20580(122);
    int v0 = sub_1FF30(FDPS_AT(i32, 0x60124), 16, 697418, 320, 208, 0, 109);
    int v4 = sub_17980(v0);
    sub_207F0(0);
    if (v4 != 0) {
        sub_20580(122);
        int v1 = sub_1FF30(FDPS_AT(i32, 0x60124), 19, 697418, 320, 208, 0, 109);
        int v5 = sub_17980(v1);
        sub_207F0(0);
        if (v5 != 0)
            sub_1FF30(FDPS_AT(i32, 0x60124), 21, 655360, 320, 208, 0, 109);
        else {
            sub_1FF30(FDPS_AT(i32, 0x60124), 20, 655360, 320, 208, 0, 109);
            v3 = 2;
        }
    } else {
        sub_1FF30(FDPS_AT(i32, 0x60124), 17, 655360, 320, 208, 0, 109);
        v3 = 1;
    }
    sub_1FF30(FDPS_AT(i32, 0x60124), 18, 655360, 320, 208, 0, 109);
    return v3;
}

/* sub_22290: SAF effect playback (opcode 0x06) */
int sub_22290(int a1) {
    u32 v2[9] = {0};
    /* PLATFORM-PATCH (de-guest): the scratch buffer is dereferenced directly
     * by sub_2BCF0/sub_2F080, so it must be a real low-4GiB pointer that fits
     * in the u32 EffectCtx slot (plain malloc() would truncate on 64-bit). */
    v2[0] = (u32)(uintptr_t)fdps_malloc32(86400);
    v2[1] = 360; v2[2] = 240; v2[3] = 24; v2[4] = 24;
    v2[5] = (u32)a1; v2[7] = 0; v2[8] = 0;
    int v5 = 0;
    int v3 = sub_144D0((intptr_t)a1);
    for (int i = 0; i < v3; ++i) {
        v2[6] = (u32)i;
        intptr_t v6 = sub_140E0((intptr_t)a1, i);
        for (int j = 0; *(i16 *)(v6 + 2) > j; ++j) {
            sub_2BCF0((intptr_t)v2[0]);
            sub_14140(v2, 1);
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            /* PLATFORM-PATCH (de-guest): a3 is the guest VRAM linear dest
             * (0xA0504); sub_2F080 dereferences it directly, so map it to a
             * real pointer (same convention as sub_207F0/sub_20580). */
            sub_2F080((intptr_t)v2[0] + 8664, 360, (intptr_t)FDPS_PTR(void, 656644), 320, 312, 192);
            while (v5 == FDPS_AT(i32, 0x69D64)) ;
            v5 = FDPS_AT(i32, 0x69D64);
        }
    }
    free((void *)(uintptr_t)v2[0]);
    return 0;
}

/* sub_21F30: animated unit rotation over 6 steps (opcode 0x01) */
int sub_21F30(int a1, int a2) {
    FDPS_AT(i32, 0x69CD0) = 0;
    FDPS_AT(u8, 0x60159) = 0;
    int v4 = *(u8 *)(a2 + a1 + 1);
    int v5 = *(u8 *)(a2 + a1 + 2);
    int v6 = *(u8 *)(a2 + a1 + 3);
    intptr_t v12 = a2 + 4;
    for (int i = 0; i < v5; ++i) {
        for (int j = 1; j <= 6; ++j) {
            for (int k = 0; k < v4; ++k) {
                for (int m = 0; m < v6; ++m) {
                    u8 *v11 = FDPS_PTR(u8, sub_2CFA0(*(u8 *)(v12 + 2 * m + a1)));
                    v11[3] = *(u8 *)(a1 + v12 + 2 * m + 1);
                    if (j == 6) {
                        if (k == 0) {
                            v11[4] = 0;
                            if (v11[3] != 0) {
                                if (v11[3] == 1) --v11[0];
                                else if (v11[3] == 2) --v11[1];
                                else ++v11[0];
                            } else ++v11[1];
                        }
                    } else v11[4] = (u8)j;
                }
                sub_2BC40();
                sub_2E840();
            }
        }
    }
    FDPS_AT(i32, 0x69CD0) = 1;
    FDPS_AT(u8, 0x60159) = 1;
    return 2 * v6 + v12;
}

/* sub_1E340: random value in [a2[0],a2[1]] -> digits (opcode helper) */
i16 *sub_1E340(i16 *a1, u8 *a2, int a3) {
    int v4 = *a2;
    int v5 = a2[1] - v4;
    if (v5 != 0) v5 = rand() % v5;
    FDPS_AT(i32, 0x64038) = v5 + v4;
    sub_17520((intptr_t)a3, 164, v5 + v4, 0, 0);
    *a1 += (i16)FDPS_AT(i32, 0x64038);
    return a1;
}

/* sub_304D0: AIL driver-ready check — platform no-op (audio disabled) */
int sub_304D0(int a1) { (void)a1; return 0; }

/* sub_300F0: RLE-style additive blend blit (11-arg __cdecl).
 * a1=src row ptr, a2=src stride, a3=src2 row ptr, a4=src2 stride,
 * a5=dst row ptr, a6=dst stride, a7=cols, a8=rows,
 * a9=blend table base (intptr_t), a10=RGB cube (intptr_t), a11=direction. */
int sub_300F0(intptr_t a1, int a2, intptr_t a3, int a4, intptr_t a5, int a6,
              int a7, int a8, intptr_t a9, intptr_t a10, int a11) {
    intptr_t v16 = a1, v18 = a1, v17 = a1;
    if (a11 > 8) {
        intptr_t t = a1; a1 = a3; a3 = t;
        int t2 = a2; a2 = a4; a4 = t2;
        a11 = 16 - a11;
    }
    int result = 0;
    for (int i = 0; i < a8; ++i) {
        result = i;
        for (int j = 0; j < a7; ++j) {
            if (*(u8 *)(j + v18) != 0) {
                /* a9/a10 are guest LINEAR addresses (&dword_653F0/&byte_643F0) */
                u8 *tbl = FDPS_PTR(u8, a9);
                u8 *cube = FDPS_PTR(u8, a10);
                u32 v15 = ((*(u32 *)(tbl + (a11 << 10) + 4 * *(u8 *)(j + a3) + 9216)
                         + *(u32 *)(tbl + (a11 << 10) + 4 * *(u8 *)(j + a1))) >> 4) & 0x0F0F0F;
                *(u8 *)(j + a5) = cube[(v15 >> 12) | (v15 & 0xFFFF)];
            }
        }
        a1 += a2; a3 += a4; v18 += v16; a5 += a6;
    }
    return result;
}

/* sub_1DD00: level-up / damage number animation (called by sub_21620) */
int sub_1DD00(int a1) {
    intptr_t v4 = sub_2CFA0(a1);
    int v14 = FDPS_AT(u8, v4 + 33);
    int result = FDPS_AT(u8, v4 + 7);
    int v16 = result;
    if (FDPS_AT(i32, 0x69CEC) == 0) return result;
    result = sub_109B0(a1);
    if (result != 0) return result;
    if (v16 == 9 && v14 == 99) return result;
    if (v16 != 9 && v14 == 40) return result;
    FDPS_AT(i32, 0x69CD0) = 0;
    sub_2D7E0(a1);
    if (FDPS_AT(i32, 0x69CEC) > 99) FDPS_AT(i32, 0x69CEC) = 99;
    u8 *v5 = FDPS_PTR(u8, sub_2CFA0(a1));
    intptr_t v3 = res_ptr_for_events(FDPS_AT(u32, 0x63FEC)) + 11 * v5[7];
    int v20 = v5[60] + FDPS_AT(i32, 0x69CEC);
    intptr_t v18 = 24 * *v5 - FDPS_AT(i32, 0x69CE4) + 24;
    int v19 = 24 * v5[1] - FDPS_AT(i32, 0x69CE0) + 32;
    u8 *v9 = (u8 *)calloc(320, 1);
    sub_2D930((intptr_t)FDPS_AT(u32, 0x643C4), 35, (intptr_t)v9, 40, 0, 0, 0, 0);
    sub_17520((intptr_t)(v9 + 18), 40, FDPS_AT(i32, 0x69CEC), 0, 0);
    int v21 = 0;
    for (int i = 6; i < 36; i += 2) {
        int v25 = i > 24 ? 24 : i;
        u8 *v7 = (u8 *)malloc(86400);
        sub_2BCF0((intptr_t)v7);
        sub_300F0((intptr_t)v9, 40,
                  (intptr_t)(v18 + v7 + 360 * (v19 - v25)), 360,
                  (intptr_t)(v18 + v7 + 360 * (v19 - v25)), 360,
                  40, 8, 0x653F0, 0x643F0, v25 / 3 + 8);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)v7 + 8664, 360, 656644, 320, 312, 192);
        while (v21 == FDPS_AT(i32, 0x69D64)) ;
        v21 = FDPS_AT(i32, 0x69D64);
        free(v7);
    }
    free(v9);
    if (v20 >= 100) {
        intptr_t v11 = sub_2A110("MISC.VFS", "LEVUP.WAV");
        int v17 = sub_30790((u8 *)v11, 1, -1, -1);
        sub_56523(0);
        ++v5[33];
        u8 *v10 = (u8 *)malloc(10824);
        sub_2D930((intptr_t)FDPS_AT(u32, 0x643A0), 0, (intptr_t)v10, 164, 0, 0, 0, 0);
        int v12 = FDPS_AT(u8, v3 + 10);
        if (v12 != 255) {
            intptr_t v6 = res_ptr_for_events(FDPS_AT(u32, 0x63FD8)) + 24 * v12;
            for (int j = 0; j < 6; ++j) {
                if (v5[33] == *(u8 *)(2 * j + v6)) {
                    int v13 = FDPS_AT(u8, 2 * j + v6 + 1);
                    sub_1FF30((intptr_t)FDPS_AT(u32, 0x643D0), v13 + 446,
                              (intptr_t)(v10 + 7452), 164, 208, 0, 109);
                    sub_28280(a1, v13);
                }
            }
        }
        v20 -= 100;
        int v15 = v5[33];
        sub_17520((intptr_t)(v10 + 2662), 164, v15, 0, 0);
        sub_1E340((i16 *)(v5 + 55), (u8 *)v3, (int)(intptr_t)(v10 + 2771));
        sub_1E340((i16 *)(v5 + 57), (u8 *)(v3 + 2), (int)(intptr_t)(v10 + 4247));
        sub_1E340((i16 *)(v5 + 62), (u8 *)(v3 + 4), (int)(intptr_t)(v10 + 5723));
        sub_1E340((i16 *)(v5 + 66), (u8 *)(v3 + 6), (int)(intptr_t)(v10 + 4302));
        sub_1E340((i16 *)(v5 + 70), (u8 *)(v3 + 8), (int)(intptr_t)(v10 + 5778));
        int v2 = sub_24D40(a1);
        for (int k = 250; k != 0; --k) {
            if ((u8)sub_5652E() <= 0x7F) break;
            u8 *v8 = (u8 *)malloc(86400);
            sub_2BCF0((intptr_t)v8);
            sub_2F080((intptr_t)v10, 164, (intptr_t)(v8 + 31778), 360, 164, 66);
            int v24 = (v21 % 16) >> 2;
            if (v24 == 3) v24 = 1;
            intptr_t pool = res_ptr_for_events(FDPS_AT(u32, 0x60138));
            sub_5664B(pool + *(u32 *)(pool + 48 * v5[2] + 4 * v24),
                      (intptr_t)(v8 + 36528), 24, 24, 360, 0, 0);
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            sub_2F080((intptr_t)v8 + 8664, 360, 656644, 320, 312, 192);
            while (v21 == FDPS_AT(i32, 0x69D64)) ;
            v21 = FDPS_AT(i32, 0x69D64);
            free(v8);
            v2 = 0;
        }
        if ((v16 == 9 && v15 == 99) || v15 == 40) v20 = 0;
        free(v10);
        while (sub_304D0(v17) != 0) ;
        free((void *)v11);
    }
    v5[60] = (u8)v20;
    FDPS_AT(i32, 0x69CEC) = 0;
    FDPS_AT(i32, 0x69CD0) = 1;
    return sub_56523(0);
}
