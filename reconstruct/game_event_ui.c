/* RECONSTRUCTED — field event menu / cursor rendering and event executor
 * source: ../analysis/decomp/014AA0.c, 014E90.c, 015850.c, 016120.c,
 *         0161A0.c, 0161F0.c, 0183C0.c (+ .asm.txt for register args)
 *
 * PLATFORM-PATCH: aOpwinWav/"FDE.SAV" are host resources; audio is a no-op
 * and the save file is addressed by name.  Every expression/branch of the
 * original control flow is retained.
 */
#include "fdps_orig.h"
#include <math.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* sub_15850: draw the four-direction command cursor at a3 (angle/step).
 * ASM 015850: cos(a3*0.06544979)*a3 and sin(...)*a3, not the bare trig
 * values suggested by Hex-Rays. */
int sub_15850(intptr_t a1, intptr_t a2, int a3, int a4) {
    intptr_t v11 = (intptr_t)malloc(86400);
    int v12 = sub_2D830();
    double ang = (double)a3 * 0.06544979;
    int cx = (int)(cos(ang) * (double)a3);
    int sy = (int)(sin(ang) * (double)a3);
    int dx = FDPS_AT(i32, 0x69CD4) - FDPS_AT(i32, 0x69CE4);
    int dy = FDPS_AT(i32, 0x69CCC) - FDPS_AT(i32, 0x69CE0);
    int xs[4] = { dx - cx, dx - sy, dx + sy, dx + cx };
    int ys[4] = { dy - sy, dy + cx, dy - cx, dy + sy }; /* asm var_40/3C/38/34 */
    u32 base = FDPS_AT(u32, 0x643C4);

    sub_2BCF0(v11);
    for (int i = 0; i < 4; ++i) {
        if (xs[i] >= -24 && xs[i] < 335 && ys[i] >= -24 && ys[i] < 215) {
            int v15 = (a4 == i) ? 26 : 27;
            intptr_t dst = v11 + 360 * (ys[i] + 24) + 24 + xs[i];
            u32 idx = *(u32 *)(void *)((intptr_t)a2 + 4 * i) + (u32)v15;
            sub_5664B((intptr_t)(base + *(u32 *)(void *)(intptr_t)(base + 4 * idx + 15)),
                      dst, 25, 22, 360, 0, 0);
            int idx2 = 36 * *(u32 *)(void *)((intptr_t)a2 + 4 * i)
                     + *(u32 *)(void *)((intptr_t)a1 + 4 * i);
            sub_5664B((intptr_t)(base + *(u32 *)(void *)(intptr_t)(base + 4 * (u32)idx2 + 15)),
                      dst, 25, 22, 360, 0, 0);
        }
    }
    if (v12 != -1) sub_2CB30(v12, v11);
    j___delay(2);
    sub_2F080(v11 + 8664, 360, (intptr_t)VGA_P(656644), 320, 312, 192);
    free((void *)v11);
    return 0;
}

int sub_16120(intptr_t a1, intptr_t a2, int a3) {
    (void)sub_2A1C0(0); /* aOpwinWav */
    for (int i = 1; i < 24; i += 4)
        sub_15850(a1, a2, i, a3);
    sub_15850(a1, a2, 24, a3);
    return sub_15850(a1, a2, 25, a3);
}

int sub_161A0(intptr_t a1, intptr_t a2, int a3) {
    int result = sub_2A1C0(0);
    for (int i = 23; i > 0; i -= 4)
        result = sub_15850(a1, a2, i, a3);
    return result;
}

/* sub_161F0: a1 unused (Hex-Rays __usercall artefact); a2=&dir state,
 * a3=&4-word menu-enable flags, a4=&selected command. */
int sub_161F0(int a1, intptr_t a2, int *a3, int *a4) {
    (void)a1;
    int v6 = 0, v5;
    while (v6 == 0) {
        v5 = (u8)sub_5652E();
        if (v5 == 1 || v5 == 83) v6 = -1;
        else if (v5 == 57 || v5 == 28) v6 = 1;
        else if (v5 == 72 && a3[0] == 0) *a4 = 0;
        else if (v5 == 80 && a3[3] == 0) *a4 = 3;
        else if (v5 == 75 && a3[1] == 0) *a4 = 1;
        else if (v5 == 77 && a3[2] == 0) *a4 = 2;
        sub_2E840();
        sub_15BD0();
        sub_15850(a2, (intptr_t)a3, 24, *a4);
    }
    return v6;
}

/* sub_183C0: option toggles menu. Original takes no stack args; the values
 * passed by sub_14AA0 are only used as the initial cursor/flags. */
int sub_183C0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8;
    int vdir[4], v5[4] = {0, 0, 0, 0};
    int v7 = 0, result = 0, v6;
    for (;;) {
        vdir[0] = FDPS_AT(u8, 0x60008) != 0 ? 13 : 49;
        vdir[1] = FDPS_AT(u8, 0x69D70) != 0 ? 14 : 50;
        vdir[2] = FDPS_AT(u8, 0x60010) != 0 ? 15 : 51;
        vdir[3] = FDPS_AT(u8, 0x60158) != 0 ? 24 : 60;
        sub_16120((intptr_t)vdir, (intptr_t)v5, v7);
        v6 = sub_161F0(0, (intptr_t)vdir, v5, &v7);
        result = sub_161A0((intptr_t)vdir, (intptr_t)v5, v7);
        if (v6 == -1) break;
        if (v7 != 0) {
            if (v7 == 2) FDPS_AT(u8, 0x60010) ^= 1;
            else if (v7 == 3) FDPS_AT(u8, 0x60158) ^= 1;
            else FDPS_AT(u8, 0x69D70) ^= 1;
        } else {
            FDPS_AT(u8, 0x60008) ^= 1;
            sub_30A30(FDPS_AT(i32, 0x69CF4), 0);
        }
    }
    return result;
}

/* sub_14E90: report / save menu. sub_17C90 (settings screen) is still an
 * explicit stub; the rest of the state machine is exact. */
int sub_14E90(void) {
    int vdir[4] = {23, FDPS_AT(i32, 0x146F0 + 4), FDPS_AT(i32, 0x146F0 + 8),
                   FDPS_AT(i32, 0x146F0 + 12)};
    int vflags[4] = {0, FDPS_AT(i32, 0x14700 + 4), FDPS_AT(i32, 0x14700 + 8),
                     FDPS_AT(i32, 0x14700 + 12)};
    int v24 = 0;
    if (access("FDE.SAV", 0) != 0) vflags[2] = 1;
    for (int i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        u8 *p = FDPS_PTR(u8, sub_2CFA0(i));
        if ((p[5] & 1) == 0 && (p[5] & 0x80) != 0) vflags[1] = 1;
    }
    for (;;) {
        int v22;
        v24 = 0;
        sub_16120((intptr_t)vdir, (intptr_t)vflags, 0);
        v22 = sub_161F0(0, (intptr_t)vdir, vflags, &v24);
        sub_161A0((intptr_t)vdir, (intptr_t)vflags, v24);
        sub_2BC40();
        if (v22 == -1) return -1;
        if (v24 != 3) break;
        sub_20580(0);
        int v0 = sub_1FF30(FDPS_AT(i32, 0x643D0), 496, 697418, 320, 208, 0, 109);
        v22 = sub_17980(v0);
        if (v22 == 0) {
            sub_1FF30(FDPS_AT(i32, 0x643D0), 497, 703498, 320, 208, 0, 109);
            sub_207F0(j___delay(200));
            FDPS_AT(u8, 0x643EB) = 1;
            return 1;
        }
        sub_1FF30(FDPS_AT(i32, 0x643D0), 498, 703498, 320, 208, 0, 109);
        sub_207F0(j___delay(500));
    }
    if (v24 == 0) {
        sub_17C90(vdir[0], vdir[1], vdir[2], vdir[3], vflags[0], vflags[1], vflags[2], vflags[3]);
        return 0;
    }
    if (v24 == 1) {
        sub_20580(0);
        int v3 = sub_1FF30(FDPS_AT(i32, 0x643D0), 499, 697418, 320, 208, 0, 109);
        int v22 = sub_17980(v3);
        int v5;
        if (v22 != 0) {
            sub_1FF30(FDPS_AT(i32, 0x643D0), 516, 703498, 320, 208, 0, 109);
            v5 = j___delay(300);
        } else {
            (void)sub_23DF0();
            sub_1FF30(FDPS_AT(i32, 0x643D0), 515, 703498, 320, 208, 0, 109);
            v5 = j___delay(200);
        }
        sub_56523(sub_207F0(v5));
        return 0;
    }
    /* v24 == 2: discard changes */
    sub_20580(0);
    int v7 = sub_1FF30(FDPS_AT(i32, 0x643D0), 517, 697418, 320, 208, 0, 109);
    int v22 = sub_17980(v7), v9;
    if (v22 != 0) {
        sub_1FF30(FDPS_AT(i32, 0x643D0), 519, 703498, 320, 208, 0, 109);
        v9 = sub_207F0(j___delay(300));
    } else {
        sub_1FF30(FDPS_AT(i32, 0x643D0), 518, 703498, 320, 208, 0, 109);
        sub_207F0(j___delay(200));
        v9 = sub_23DF0();
    }
    sub_56523(v9);
    return 0;
}

/* sub_14AA0: field event executor. */
int sub_14AA0(void) {
    int vdir[4] = {22, FDPS_AT(i32, 0x146D0 + 4), FDPS_AT(i32, 0x146D0 + 8),
                   FDPS_AT(i32, 0x146D0 + 12)};
    int vflags[4] = {0, FDPS_AT(i32, 0x146E0 + 4), FDPS_AT(i32, 0x146E0 + 8),
                     FDPS_AT(i32, 0x146E0 + 12)};
    int v25 = 0, v24, v26, i;
    FDPS_AT(i32, 0x69CD0) = 0;
    FDPS_AT(u8, 0x60159) = 0;
    for (;;) {
        for (;;) {
            sub_16120((intptr_t)vdir, (intptr_t)vflags, v25);
            v24 = sub_161F0(0, (intptr_t)vdir, vflags, &v25);
            for (i = 23; i > 0; i -= 4)
                sub_15850((intptr_t)vdir, (intptr_t)vflags, i, v25);
            int v0 = sub_2BC40();
            if (v24 == -1) {
                FDPS_AT(i32, 0x69CD0) = 1;
                FDPS_AT(u8, 0x60159) = 1;
                return 0;
            }
            if (v25 != 0) break;
            v26 = sub_14E90();
            if (v26 != -1) {
                FDPS_AT(i32, 0x69CD0) = 1;
                FDPS_AT(u8, 0x60159) = 1;
                return v26;
            }
        }
        if (v25 == 1) break;
        if (v25 == 2) {
            sub_183C0(vdir[0], vdir[1], vdir[2], vdir[3], vflags[0], vflags[1], vflags[2], vflags[3]);
        } else if (v25 == 3) {
            sub_20580(0);
            int v5 = sub_1FF30(FDPS_AT(i32, 0x643D0), 493, 697418, 320, 208, 0, 109);
            v24 = sub_17980(v5);
            if (v24 == 0) {
                sub_1FF30(FDPS_AT(i32, 0x643D0), 494, 703498, 320, 208, 0, 109);
                sub_207F0(j___delay(300));
                sub_1E3C0();
                FDPS_AT(u8, 0x60159) = 0;
                FDPS_AT(u8, 0x60159) = 1;
                return 0;
            }
            sub_1FF30(FDPS_AT(i32, 0x643D0), 495, 703498, 320, 208, 0, 109);
            sub_207F0(j___delay(300));
        }
        sub_20580(0);
        int v1 = sub_1FF30(FDPS_AT(i32, 0x643D0), 490, 697418, 320, 208, 0, 109);
        v24 = sub_17980(v1);
        if (v24 == 0) break;
        sub_1FF30(FDPS_AT(i32, 0x643D0), 492, 703498, 320, 208, 0, 109);
        sub_207F0(j___delay(300));
    }
    sub_1FF30(FDPS_AT(i32, 0x643D0), 491, 703498, 320, 208, 0, 109);
    sub_207F0(j___delay(300));
    int v21 = FDPS_AT(i32, 0x69CD4) / 24, v22 = FDPS_AT(i32, 0x69CCC) / 24;
    FDPS_AT(i32, 0x69CD0) = 0;
    FDPS_AT(u8, 0x60159) = 0;
    for (i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        u8 *p = FDPS_PTR(u8, sub_2CFA0(i));
        if ((p[5] & 0x85) == 0 && p[6] == 2 && p[38] == 0) {
            int v19 = p[0], v20 = p[1];
            sub_2D550(24 * v19, 24 * v20);
            FDPS_AT(i32, 0x69D90) = 255;
            sub_119E0(v21, v22, i, 1);
            if (FDPS_AT(i32, 0x69D90) != 255)
                funcs_12A33(FDPS_AT(i32, 0x69D90), i);
            sub_119B0(i);
        }
    }
    sub_1E3C0();
    FDPS_AT(i32, 0x69CD0) = 1;
    FDPS_AT(u8, 0x60159) = 1;
    sub_2D8E0();
    return 0;
}
