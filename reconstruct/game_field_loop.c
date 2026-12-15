/* RECONSTRUCTED (exact control flow; heavy event callees still explicit STUB)
 * source: ../analysis/decomp/02E3D0.c, 02E4A0.c, 02DEF0.c, 02E7A0.c, 02B870.c
 *
 * Field-map presentation and the original per-frame input loop. The four
 * presentation functions are verbatim ports; sub_2B870 keeps the original
 * key-repeat/state transitions, with unreconstructed interaction callees
 * routed to fdps_stub() rather than guessed defaults.
 */

#include "fdps_orig.h"
#include <string.h>

/* --- original globals (verbatim names from Hex-Rays) --- */
#define dword_60144   FDPS_AT(u32, 0x60144)
#define dword_60150   FDPS_AT(i32, 0x60150)
#define dword_643C4   FDPS_AT(u32, 0x643C4)
#define dword_643CC   FDPS_AT(u32, 0x643CC)
#define dword_69CB0   FDPS_AT(u32, 0x69CB0)
#define dword_69C20   FDPS_AT(u32, 0x69C20)
#define dword_69CD4   FDPS_AT(i32, 0x69CD4)
#define dword_69CCC   FDPS_AT(i32, 0x69CCC)
#define dword_69CE4   FDPS_AT(i32, 0x69CE4)
#define dword_69CE0   FDPS_AT(i32, 0x69CE0)
#define dword_69CEC   FDPS_AT(i32, 0x69CEC)
#define dword_69CF4   FDPS_AT(i32, 0x69CF4)
#define dword_69D04   FDPS_AT(i16, 0x69D04)
#define dword_69D64   FDPS_AT(i32, 0x69D64)
#define dword_69DA0   FDPS_AT(i32, 0x69DA0)
#define dword_69CD0   FDPS_AT(i32, 0x69CD0)
#define dword_69D90   FDPS_AT(i32, 0x69D90)
#define A_VRAM        0xA0000u
#define A_VRAM_COPY   655360u

/* sub_2E3D0 @0x2E3D0-0x2E49E: build a 24x24 sprite-strip table from the
 * loaded shape CEL (dword_69C20[0] is a guest-linear CEL pointer). */
u16 *sub_2E3D0(void) {
    int v2 = *(i16 *)(res_p(dword_69C20) + 11);
    u16 *v1 = (u16 *)malloc(576 * v2 + 6);
    if (v1 == NULL) {
        printf("Out of memory at rease shape !!!\n");
        exit(1);
    }
    v1[0] = 24;
    v1[1] = 24;
    v1[2] = (u16)v2;
    memset(v1 + 3, 0, 576 * v2);
    for (int i = 0; i < v2; ++i)
        sub_2D930(res_p(dword_69C20), i, (intptr_t)v1, 24, 6, 24 * i, 0, 0);
    return v1;
}

/* sub_2E4A0 @0x2E4A0-0x2E69C: scaled/rotated world-map window.
 * a5 holds 32-bit host pointers into the strip table built by sub_2E3D0
 * (the original stores them in a 0x4000-byte malloc block). */
int sub_2E4A0(intptr_t a1, int a2, int a3, int a4, u32 *a5) {
    int v17 = *(i16 *)(res_p(dword_69CB0) + 7);
    int v18 = *(i16 *)(res_p(dword_69CB0) + 9);
    int v10 = (a2 - 156 * a4) / 3072;
    int v12 = (a2 - 156 * a4) % 3072;
    int v11 = (a3 - 96 * a4) / 3072;
    int v13 = (a3 - 96 * a4) % 3072;
    if (v13 < 0) { v13 += 3072; --v11; }
    if (v12 < 0) { v12 += 3072; --v10; }
    int v15 = v10, v16 = v12;
    intptr_t v6 = a1 + 1284;
    memset((void *)a1, 0, 64000);
    for (int i = 0; i < 192; ++i) {
        int v14 = 24 * (v13 / 128);
        if (v11 >= 0 && v11 < v18) {
            intptr_t v7 = v14 + (intptr_t)res_p(a5[4 * (v10 + (v11 << 6))]);
            for (int j = 0; j < 312; ++j) {
                if (v10 >= 0 && v10 < v17)
                    *(u8 *)(v6 + j) = *(u8 *)(v7 + (v12 / 128));
                v12 += a4;
                if (v12 >= 3072) {
                    ++v10; v12 -= 3072;
                    v7 = (intptr_t)res_p(a5[4 * (v10 + (v11 << 6))]);
                }
            }
        }
        v10 = v15; v12 = v16;
        v13 += a4;
        if (v13 >= 3072) { ++v11; v13 -= 3072; }
        v6 += 320;
    }
    return 191;
}

/* sub_2DEF0 @0x2DEF0-0x2E366: F1 world-map overlay + wait-for-key loop. */
int sub_2DEF0(void) {
    int v16 = 4, v18 = 640, v21 = 7, v22 = -1;
    /* Original literal at 0x2B024: 28 00 00 00 b4 00 00 00 d6 00 00 00
     * (= 40, 180, 214), followed by v5[2] = dword_2B028[1]. */
    int v5[3] = {40, 180, (int)FDPS_AT(u32, 0x2B028 + 4)};
    int v24 = *(i16 *)(res_p(dword_69CB0) + 7);
    int v25 = *(i16 *)(res_p(dword_69CB0) + 9);
    int v26 = dword_69CE4 / 24;
    int v27 = dword_69CE0 / 24;
    u8 *v11 = (u8 *)malloc(64000);
    u16 *v7 = sub_2E3D0();
    if (v25 > 40) { v16 = 3; v18 = 896; }
    int v12 = 1536 * 13 + 3072 * v26;
    int v13 = 1536 * 8 + 3072 * v27;
    int v14 = 1536 * v24;
    int v15 = 1536 * v25;
    u32 *v8 = (u32 *)fdps_malloc32(0x4000);
    for (int i = 0; i < v25; ++i)
        for (int j = 0; j < v24; ++j) {
            sub_2B790(j, i);
            v8[4 * (j + (i << 6))] = (u32)(uintptr_t)(v7 + 576 * dword_69D04 + 6);
        }
    for (int j = 1; j < 8; ++j) {
        int v3a = (v14 - v12) * (j + 1);
        int v3b = (j + 1) * (v15 - v13);
        sub_2E4A0((intptr_t)v11,
                  v12 + (v3a / 8), v13 + (v3b / 8),
                  j * v18 / 7 + 128, v8);
        memmove(FDPS_PTR(void, A_VRAM), v11, 64000);
    }
    int v2 = sub_56523(7);
    int v19 = 0;
    while ((u8)sub_5652E() > 0x7Fu) {
        int v20 = dword_69D64;
        if (dword_69D64 - v19 < 2) {
            if (v20 - v19 >= 0) continue;
        }
        for (int k = 0; k < dword_60150; ++k) {
            u8 *unit = FDPS_PTR(u8, (u32)FDPS_AT(u32, 0x69CD8) + 80 * k);
            if ((unit[5] & 1) == 0)
                sub_2E370(unit[0] * v16 + 160 - v16 * v24 / 2,
                          unit[1] * v16 + 100 - v16 * v25 / 2,
                          v21 + v5[unit[6]], v16);
        }
        sub_2E370(dword_69CD4 / 24 * v16 + 160 - v16 * v24 / 2,
                  dword_69CCC / 24 * v16 + 100 - v16 * v25 / 2,
                  v21 + 130, v16);
        v21 += v22;
        if (v21 >= 8) { v22 = -v22; v21 += v22; }
        v19 = dword_69D64;
    }
    for (int j = 6; j > 0; --j) {
        int v3 = (v14 - v12) * (j + 1);
        int v3b = (j + 1) * (v15 - v13);
        sub_2E4A0((intptr_t)v11,
                  v12 + (v3 / 8), v13 + (v3b / 8),
                  j * v18 / 7 + 128, v8);
        memmove(FDPS_PTR(void, A_VRAM), v11, 64000);
    }
    free(v7);
    free(v11);
    fdps_free32(v8);
    return v2;
}

/* sub_2E7A0 @0x2E7A0-0x2E839: field "no interactable unit left" check. */
int sub_2E7A0(void) {
    int v3 = 1;
    int result = 0;
    for (int i = 0; i < dword_60150; ++i) {
        result = i;
        u8 *v2 = FDPS_PTR(u8, (u32)FDPS_AT(u32, 0x69CD8) + 80 * i);
        if ((v2[5] & 0x81) == 0 && v2[6] == 2 && v2[38] == 0)
            v3 = 0;
    }
    if (v3 == 1) return sub_1E3C0();
    return result;
}

/* sub_2B870 @0x2B870-0x2BC3D: original field-map per-frame loop. */
int sub_2B870(void) {
    int result = 0;
    int v11 = 0, v12 = 0, v13 = 0, v20 = 0, v22 = 0;
    u8 *v10 = (u8 *)sub_56509();
    *v10 = 0xFF;
    int v15 = 24 * FDPS_AT(i16, FDPS_AT(u32, 0x60144));
    int v16 = 24 * FDPS_AT(i16, FDPS_AT(u32, 0x60144) + 2);
    while (v13 == 0) {
        sub_309C0();
        int v14 = (u8)*v10;
        if (v14 == v11) {
            ++v12;
        } else {
            v11 = v14;
            v12 = 0;
        }
        if (v12 != 0 && v12 <= 5) {
            if (v14 == 59) {
                (void)sub_2DEF0();
            } else if (v14 == 60 || v14 == 71) {
                int v3 = sub_56523(sub_5652E());
                v22 = sub_2D830();
                if (v22 != -1) goto LABEL_52;
            }
        } else if (v14 == 72 && dword_69CCC >= 24) {
            dword_69CCC -= 24;
            sub_2A1C0(0x61E78); /* aBeepWav_1 "Beep.wav" (machine-code verified) */
        } else if (v14 == 80 && v16 - 24 > dword_69CCC) {
            dword_69CCC += 24;
            sub_2A1C0(0x61C6C);
        } else if (v14 == 75 && dword_69CD4 >= 24) {
            dword_69CD4 -= 24;
            sub_2A1C0(0x61C6C);
        } else if (v14 == 77 && v15 - 24 > dword_69CD4) {
            dword_69CD4 += 24;
            sub_2A1C0(0x61C6C);
        } else if (v14 == 1 || v14 == 44 || v14 == 76 || v14 == 83) {
            int v19 = v20;
            for (int i = 0; i < dword_60150; ++i) {
                u8 *u = FDPS_PTR(u8, (u32)FDPS_AT(u32, 0x69CD8) + 80 * v19);
                if ((u[5] & 0x85) == 0 && u[6] == 2) {
                    sub_2D550(24 * u[0], 24 * u[1]);
                    v20 = (v19 + 1) % dword_60150;
                    break;
                }
                v19 = (v19 + 1) % dword_60150;
            }
        } else if (v14 == 57 || v14 == 28) {
            int v2 = sub_56523(sub_5652E());
            v22 = sub_2D830();
            if (v22 == -1) {
                v13 = sub_14AA0();
                goto LABEL_53;
            }
            dword_69CEC = 0;
            u8 *v4 = FDPS_PTR(u8, (u32)FDPS_AT(u32, 0x69CD8) + 80 * v22);
            if (v4[6] != 2 || (v4[5] & 0x80) != 0 || v4[38] != 0) {
LABEL_52:
                (void)sub_16A90(v22);
                goto LABEL_53;
            }
            (void)sub_15460(v22);
            if (dword_69DA0 == 0)
                (void)sub_2E7A0();
        }
LABEL_53:
        int v17 = dword_69CD4 - dword_69CE4;
        int v18 = dword_69CCC - dword_69CE0;
        if (dword_69CE4 >= 24 && v17 < 24) dword_69CE4 -= 24;
        if (v17 > 264 && v15 - 312 > dword_69CE4) dword_69CE4 += 24;
        if (dword_69CE0 >= 24 && v18 < 24) dword_69CE0 -= 24;
        if (v18 > 144 && v16 - 192 > dword_69CE0) dword_69CE0 += 24;
        result = sub_2BC40();
        if (dword_69DA0 != 0) v13 = 1;
    }
    return result;
}
