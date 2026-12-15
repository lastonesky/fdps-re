/* RECONSTRUCTED (exact) — batch-1 port queue leaf/mid functions
 * source: ../analysis/decomp/025210.c, 027810.c, 03A050.c, 023950.c,
 *         015B80.c, 025110.c, 034290.c, 017520.c, 015BD0.c, 0320E0.c,
 *         02DDC0.c, 011E50.c, 0545F7.c, 012550.c, 011DA0.c, 0137E0.c,
 *         013670.c, 01F4E0.c, 0207F0.c, 0322E0.c
 * Every expression, constant and branch is copied verbatim from the Hex-Rays
 * pseudocode; only variable names may differ.
 *
 * PLATFORM-PATCH (throughout): the original is 32-bit and treats sub_2CFA0()'s
 * return as a real address.  On this 64-bit host sub_2CFA0 returns a *linear*
 * address, so every dereference is wrapped in FDPS_PTR()/FDPS_AT() to map it
 * into the loaded segment image (same treatment as sub_109B0 et al.).
 */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- 0x25210-0x2527F: count unit's free adjacency slots (0x80 flag clear) --- */
int sub_25210(int a1) {
    int v4 = 0;
    u8 *v2 = FDPS_PTR(u8, sub_2CFA0(a1));
    for (int i = 0; i < 8; ++i) {
        if ((v2[2 * i + 10] & 0x80) == 0)
            ++v4;
    }
    return v4;
}

/* --- 0x27810-0x278AB: expand a 5-byte unit bitmask into slot indices --- */
int sub_27810(int a1, intptr_t a2) {
    int v5 = 0;
    u8 *v3 = FDPS_PTR(u8, sub_2CFA0(a1));
    for (int i = 0; i < 5; ++i) {
        u8 v7 = v3[i + 26];
        for (int j = 0; j < 8; ++j) {
            if (((v7 >> j) & 1) != 0) {
                if (a2 != 0)
                    *(u8 *)(a2 + v5) = (u8)(j + 8 * i);
                ++v5;
            }
        }
    }
    return v5;
}

/* --- 0x3A050-0x3A111: battle-result state decision --- */
void sub_3A050(void) {
    if (FDPS_AT(i32, A_GAME_STATE) == 0) {
        FDPS_AT(i32, A_GAME_STATE) = 2;
        for (int i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
            u8 *v1 = FDPS_PTR(u8, sub_2CFA0(i));
            if (v1[6] == 0 && (v1[5] & 1) == 0)
                FDPS_AT(i32, A_GAME_STATE) = 0;
        }
        if (FDPS_AT(i32, A_SCENE_ID) == 16 || FDPS_AT(i32, A_SCENE_ID) == 21) {
            if (sub_109B0(3) != 0)
                FDPS_AT(i32, A_GAME_STATE) = 1;
        } else if (sub_109B0(0) != 0) {
            FDPS_AT(i32, A_GAME_STATE) = 1;
        }
    }
}

/* --- 0x23950-0x23A8D: copy-merge units across the duplicate table --- */
int sub_23950(void) {
    int result;
    for (int i = 0; ; ++i) {
        result = i;
        if (i >= FDPS_AT(i32, A_MAN_COUNT))
            break;
        u8 *v2 = FDPS_PTR(u8, sub_2CFA0(i));
        for (int j = 0; j < FDPS_AT(i32, 0x64114); ++j) {
            u8 *v1 = FDPS_PTR(u8, 80 * j + FDPS_AT(i32, 0x64108));
            if (v2[8] == v1[8] && (v2[8] != 0 || sub_109B0(i) == 0)) {
                memmove(v1, v2, 80);
                memset(v1 + 34, 0, 6);
                v1[5] &= 1u;
                if (v1[5] != 1)
                    *(u16 *)(v1 + 64) = *(u16 *)(v1 + 66);
                *(u16 *)(v1 + 68) = *(u16 *)(v1 + 70);
                if (v1[60] > 0x63u)
                    v1[60] = 0;
                sub_23A90(j);
            }
        }
    }
    return result;
}

/* --- 0x15B80-0x15BCF: draw one unit face sprite --- */
int sub_15B80(intptr_t a1, int a2, int a3) {
    return sub_5664B(
        FDPS_AT(i32, 0x643C4) + *(u32 *)(intptr_t)(FDPS_AT(u32, 0x643C4) + 4 * a3 + 15), /* dword_643C4 is a real ptr; table offset is relative to its VALUE */
        a1, 25, 22, a2, 0, 0);
}

/* --- 0x25110-0x251CB: find unit slot by adjacency class --- */
int sub_25110(int a1, int a2) {
    int v5 = 0, i;
    u8 *v3 = FDPS_PTR(u8, sub_2CFA0(a1));
    for (i = 0; ; ++i) {
        if (i >= 8)
            return -1;
        if ((v3[2 * i + 10] & 0x40) == 0)
            continue;
        v5 = *(u8 *)(intptr_t)res_p((u32)sub_18B30(v3[2 * i + 11]));
        if (a2 != 0)
            break;
        if (v5 > 0 && v5 <= 21)
            return i;
LABEL_4:
        ;
    }
    if (v5 <= 21 || v5 > 39)
        goto LABEL_4;
    return i;
}

/* --- 0x34290-0x34303: find a free slot index matching a2 --- */
int sub_34290(int a1, int a2) {
    int v3 = sub_25210(a1);
    int i;
    if (v3 == 0)
        return -1;
    for (i = 0; ; ++i) {
        if (i >= v3)
            return -1;
        if (sub_251D0(a1, i) == a2)
            break;
    }
    return i;
}

/* --- 0x17520-0x176D6: render a number as digit glyphs ---
 * PLATFORM-PATCH: v7 is _WORD[10] in the original but used as a byte string
 * (sprintf/strlen/strcat); modelled as u8[20] and the one 16-bit write
 * (v7[0] = word_615AC) done explicitly via u16*. */
unsigned int sub_17520(intptr_t a1, int a2, int a3, int a4, char a5) {
    unsigned int result;
    u8 v6[20], v7[20], v8[8];
    int v9, v10, i, v12;

    strcpy((char *)v8, "%.3d");
    v9 = 1;
    if (a4 != 0) {
        for (i = 0; i < a4; ++i)
            v9 *= 10;
        if (a3 < v9) {
            v8[2] = (u8)(a4 + 48);
            sprintf((char *)v7, (char *)v8, a3);
        } else {
            for (i = 0; i < a4; ++i)
                v7[i] = 63;
            v7[a4] = 0;
        }
    } else {
        sprintf((char *)v7, "%d", a3);
    }
    if (a5 != 0 && a3 >= 0) {
        strcpy((char *)v6, (char *)v7);
        *(u16 *)v7 = FDPS_AT(u16, 0x615AC);
        strcat((char *)v7, (char *)v6);
    }
    for (i = 0; ; ++i) {
        result = strlen((char *)v7);
        if (result <= (unsigned)i)
            break;
        v12 = v7[i];
        if ((unsigned)v12 >= 0x30 && v12 <= 57) {
            v12 -= 48;
        } else {
            switch (v12) {
                case '-': v12 = 11; break;
                case '+': v12 = 10; break;
                case '?': v12 = 12; break;
                default:  v12 = 0; break;
            }
        }
        /* decomp: dword_643DC + *(_DWORD *)(dword_643DC + ...). dword_643DC
         * holds a real FON resource pointer; read through it, not via FDPS_AT
         * on the global's own address (which would read neighbouring globals). */
        {
            intptr_t fon = (intptr_t)FDPS_AT(u32, 0x643DC);
            v10 = (int)(fon + *(u32 *)(fon + 4 * (v12 + 13 * FDPS_AT(i32, 0x6000C)) + 15));
        }
        sub_5664B(v10, a1 + 6 * i, 6, 8, a2, 0, 0);
    }
    return result;
}

/* --- 0x15BD0-0x15CE2: DAC palette ramp animation --- */
int sub_15BD0(void) {
    u8 v1[24], v2[24], v3[24];
    int result, i;
    memcpy(v2, FDPS_PTR(void, 0x14730), sizeof(v2));
    memcpy(v1, FDPS_PTR(void, 0x14748), sizeof(v1));
    memcpy(v3, FDPS_PTR(void, 0x14760), sizeof(v3));
    /* PLATFORM-PATCH: inp(986) VGA status -> platform shim */
    while ((fdps_platform_inp(986) & 8) == 0) ;
    result = FDPS_AT(i32, 0x63FBC);
    if (FDPS_AT(i32, 0x63FBC) != FDPS_AT(i32, 0x69D64)) {
        result = FDPS_AT(i32, 0x69D64);
        FDPS_AT(i32, 0x63FBC) = FDPS_AT(i32, 0x69D64);
        for (i = 0; i < 8; ++i) {
            /* PLATFORM-PATCH: outp(0x3C8/0x3C9) -> platform shim */
            fdps_platform_outp(968, (unsigned)(i + 8));
            fdps_platform_outp(969, v2[i + FDPS_AT(i32, 0x60014)]);
            fdps_platform_outp(969, v1[i + FDPS_AT(i32, 0x60014)]);
            fdps_platform_outp(969, v3[i + FDPS_AT(i32, 0x60014)]);
            result = i;
        }
        if (--FDPS_AT(i32, 0x60014) == -1)
            FDPS_AT(i32, 0x60014) = 15;
    }
    return result;
}

/* --- 0x320E0-0x3214F: draw three face sprites + a gold number --- */
unsigned int sub_320E0(int a1, int a2) {
    for (int i = 0; i < 3; ++i)
        sub_15B80(a1 + 25 * i, a2, i + 52);
    return sub_17520(a1 + 4 * a2 + 19, a2, FDPS_AT(i32, 0x643B8), 8, 0);
}

/* --- 0x2DDC0-0x2DE4A: pathfind then read terrain result --- */
int sub_2DDC0(int a1, int a2, int a3) {
    int result;
    sub_2B790(a1, a2);
    result = FDPS_AT(u8, A_TERRAIN_FLAG0) & 0x60;
    if ((FDPS_AT(u8, A_TERRAIN_FLAG0) & 0x60) == 0 && FDPS_AT(i16, A_TERRAIN_RESULT) != 0) {
        u8 *grid = (u8 *)res_p(FDPS_AT(u32, 0x6013C));
        result = grid[2 * FDPS_AT(i16, A_TERRAIN_RESULT) + 50];
        if (grid[2 * FDPS_AT(i16, A_TERRAIN_RESULT) + 49] != 255) {
            result = grid[2 * FDPS_AT(i16, A_TERRAIN_RESULT) + 50];
            if (result == a3) {
                result = grid[2 * FDPS_AT(i16, A_TERRAIN_RESULT) + 49];
                FDPS_AT(i32, 0x69D90) = result;
            }
        }
    }
    return result;
}

/* --- 0x11E50-0x120C4: gather units matching an area-of-effect filter --- */
int sub_11E50(int a1, int a2, intptr_t a3, int a4, signed int a5, int a6) {
    int v6, v7, n, m, i, k, j, v16 = 0;
    u8 *v10;
    u8 *v11;
    int v17 = *(i16 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID));
    int v18 = *(i16 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID) + 2);
    if (a4 >= 16) {
        int v19 = a4 - 16;
        for (i = 0; i < v17; ++i) {
            if ((int)abs(i - a1) <= v19)
                *(u8 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID) + 2 * (i + v17 * a2) + 5) = 0;
        }
        for (j = 0; j < v18; ++j) {
            if ((int)abs(j - a2) <= v19)
                *(u8 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID) + 2 * (a1 + v17 * j) + 5) = 0;
        }
    } else {
        v6 = sub_18B60(0);
        sub_10DE0((u8 *)res_p((u32)v6), a1, a2, a4);
        if (a5 != 0) {
            v11 = FDPS_PTR(u8, FDPS_AT(u32, A_GRID) + 5);
            for (k = 0; k < v18; ++k) {
                for (m = 0; m < v17; ++m) {
                    v7 = abs(m - a1);
                    if ((int)(abs(k - a2) + v7) < a5)
                        *v11 = -1;
                    v11 += 2;
                }
            }
        }
    }
    for (n = 0; n < FDPS_AT(i32, A_MAN_COUNT); ++n) {
        v10 = FDPS_PTR(u8, sub_2CFA0(n));
        if ((v10[5] & 1) == 0
            && FDPS_AT(u8, 2 * (*v10 + v17 * v10[1]) + FDPS_AT(u32, A_GRID) + 5) != 255
            && ((a6 == 0 && v10[6] == 0) || (a6 == 1 && v10[6] != 0)
                || (a6 == 2 && v10[6] == 1) || (a6 == 3 && v10[6] == 2))) {
            if (a3 != 0)
                *(u8 *)(a3 + v16) = (u8)n;
            ++v16;
        }
    }
    return v16;
}

/* --- 0x545F7-0x545FD: return address of static BSS buffer unk_6A3B0 --- */
intptr_t sub_545F7(void) { return 0x6A3B0; }

/* --- 0x12550-0x125B4: unit class is one of 22/23/24/31/37 --- */
int sub_12550(int a1) {
    int v2 = FDPS_PTR(u8, sub_2CFA0(a1))[32];
    return v2 == 22 || v2 == 23 || v2 == 24 || v2 == 31 || v2 == 37;
}

/* --- 0x11DA0-0x11E4B: collect passable grid cells into a1 as (x,y) pairs --- */
int sub_11DA0(intptr_t a1) {
    int v4 = 0;
    u8 *v7 = FDPS_PTR(u8, FDPS_AT(u32, A_GRID) + 5);
    int v5 = *(i16 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID));
    int v6 = *(i16 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID) + 2);
    for (int i = 0; i < v6; ++i) {
        for (int j = 0; j < v5; ++j) {
            if (*v7 != 255) {
                *(u8 *)a1 = (u8)j;
                *(u8 *)(a1 + 1) = (u8)i;
                a1 += 2;
                ++v4;
            }
            v7 += 2;
        }
    }
    return v4;
}

/* --- 0x137E0-0x138E1: are two units adjacent with a passable link? --- */
int sub_137E0(int a1, int a2) {
    u8 *v3 = FDPS_PTR(u8, sub_2CFA0(a1));
    u8 *v4 = FDPS_PTR(u8, sub_2CFA0(a2));
    if (v4[38] != 0)
        return -1;
    int v5 = abs((int)v3[0] - (int)v4[0]);
    if ((int)abs((int)v3[1] - (int)v4[1]) + v5 != 1)
        return -1;
    int v6 = sub_25110(a2, 0);
    if (v6 == -1)
        return -1;
    int v7 = sub_251D0(a2, v6);
    if (*(u8 *)(res_p((u32)sub_18B30(v7)) + 11) == 1)
        return 1;
    return -1;
}

/* --- 0x13670-0x137DE: step camera along a direction collecting matching units --- */
int sub_13670(int a1, int a2, int a3, int a4, int a5, int a6, int a7) {
    int v8 = 0, v9 = 0, v16 = 0;
    int v14 = 24 * *(i16 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID));
    int v15 = 24 * *(i16 *)FDPS_PTR(void, FDPS_AT(u32, A_GRID) + 2);
    if (a4 == a1) {
        if (a5 <= a2) v9 = 24; else v9 = -24;
    } else if (a4 <= a1) {
        v8 = 24;
    } else {
        v8 = -24;
    }
    int v11 = FDPS_AT(i32, 0x69CD4), v12 = FDPS_AT(i32, 0x69CCC);
    FDPS_AT(i32, 0x69CD4) = 24 * a4;
    FDPS_AT(i32, 0x69CCC) = 24 * a5;
    for (int i = 0; i < a6; ++i) {
        FDPS_AT(i32, 0x69CD4) += v8;
        FDPS_AT(i32, 0x69CCC) += v9;
        if (FDPS_AT(i32, 0x69CD4) < v14 && FDPS_AT(i32, 0x69CD4) >= 0
            && FDPS_AT(i32, 0x69CCC) < v15 && FDPS_AT(i32, 0x69CCC) >= 0) {
            int v13 = sub_2D830();
            if (v13 != -1) {
                u8 *v17 = FDPS_PTR(u8, sub_2CFA0(v13));
                if ((a7 == 0 && v17[6] != 0) || (a7 != 0 && v17[6] == 0)) {
                    *(u8 *)(intptr_t)(v16 + a3) = (u8)v13;
                    ++v16;
                }
            }
        }
    }
    FDPS_AT(i32, 0x69CD4) = v11;
    FDPS_AT(i32, 0x69CCC) = v12;
    return v16;
}

/* --- 0x1F4E0-0x1F656: render a unit's status entry into the menu tables --- */
int sub_1F4E0(int a1, char a2, int a3) {
    char v4[8];
    u8 *v5;
    int v6, v7, i, v9 = 3, v10 = 0, result;

    strcpy(v4, "    ");
    v5 = FDPS_PTR(u8, sub_2CFA0(a3));
    v6 = v5[0];
    v7 = v5[1];
    result = FDPS_AT(i32, 0x69CE4) / 24 - 1;
    if (result < v6) {
        result = FDPS_AT(i32, 0x69CE4) / 24 + 13;
        if (result > v6) {
            result = FDPS_AT(i32, 0x69CE0) / 24 - 1;
            if (result <= v7) {
                result = FDPS_AT(i32, 0x69CE0) / 24 + 8;
                if (result >= v7) {
                    result = sprintf(v4, "%d", a1);
                    for (i = 0; i < 4; ++i) {
                        FDPS_AT(u8, 0x64120 + i + FDPS_AT(i32, 0x64378)) = (u8)(6 * i + 2);
                        FDPS_AT(u8, 0x641E8 + i + FDPS_AT(i32, 0x64378)) = (u8)a3;
                        if ((int)strlen(v4) <= v9)
                            FDPS_AT(u8, 0x642B0 + i + FDPS_AT(i32, 0x64378)) = 0xFF;
                        else
                            FDPS_AT(u8, 0x642B0 + i + FDPS_AT(i32, 0x64378)) = (u8)(v4[v10++] + a2 - 48);
                        --v9;
                        result = i;
                    }
                    FDPS_AT(i32, 0x64378) += 4;
                }
            }
        }
    }
    return result;
}

/* --- 0x207F0-0x20A35: dialogue portrait strip + slide-in --- ---
 * source: ../analysis/decomp/0207F0.c
 * PLATFORM-PATCH: 0xA0000 framebuffer -> FDPS_PTR; inp(986) -> vsync shim.
 * CONTRACT: contains paired full-vblank loops; caller must run in
 * fdps_platform_vsync_alternating(1) mode (SET BY THE SCENE/Demo LAYER).
 * Not exercised by check.c (needs real SAF/palette resources from VFS). */
int sub_207F0(int a1) {
    (void)a1;  /* original signature omits the arg; callers pass one but body ignores it */
    u32 v1[6];
    intptr_t v2, v3, v4, v7; int i, v6;  /* malloc ptrs stay pointer-width */

    memcpy(v1, FDPS_PTR(void, 0x1FD38), sizeof(v1));
    v3 = (intptr_t)malloc(86400);
    sub_2BCF0(v3);
    v2 = (intptr_t)malloc(64000);
    memset((void *)v2, 0, 64000);
    sub_2F080(v3 + 8664, 360, v2 + 1284, 320, 312, 192);
    v4 = (intptr_t)malloc(64000);
    free((void *)v3);
    v7 = (intptr_t)malloc(22046);
    memset((void *)v7, 0, 22046);
    sub_2D930(FDPS_AT(i32, 0x643B4), 0, v7, 302, 0, 0, 0, 0);
    for (i = 5; i >= 0; --i) {
        memmove((void *)v4, (void *)v2, 64000);
        v6 = 200 - (int)v1[i];
        if (v6 > 73) v6 = 73;
        sub_2FFC0(v7, 302, (intptr_t)v4 + 320 * (intptr_t)v1[i] + 9, 320,
                  (intptr_t)v4 + 320 * (intptr_t)v1[i] + 9, 320, 302, v6,
                  (intptr_t)FDPS_PTR(void, 0x653F0), (intptr_t)FDPS_PTR(void, 0x643F0), 2 * i + 5);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        memmove(FDPS_PTR(void, 0xA0000), (void *)v4, 64000);
    }
    while ((fdps_platform_inp(986) & 8) == 0) ;
    while ((fdps_platform_inp(986) & 8) != 0) ;
    memmove(FDPS_PTR(void, 0xA0000), (void *)v2, 64000);
    free((void *)v4);
    free((void *)v2);
    free((void *)(intptr_t)v7);
    return 0;  /* original: `return free(v7);` (free returns void) */
}

/* --- 0x322E0-0x32472: 9-step slide-in of a 320x200 sprite over the framebuffer ---
 * source: ../analysis/decomp/0322E0.c
 * PLATFORM-PATCH: 0xA0000 -> FDPS_PTR; paired vsync -> shim (alternating mode).
 * Link-verified only (needs real VFS sprite at dword_69D84). */
int sub_322E0(int a1, char a2) {
    int i, v5, v6, v7;
    intptr_t v3;  /* malloc ptr stays pointer-width (de-guest) */
    if (FDPS_AT(u32, 0x60120) != 0)
        free((void *)(intptr_t)FDPS_AT(u32, 0x60120));
    FDPS_AT(u32, 0x60120) = 0;
    v3 = (intptr_t)malloc(64000);
    for (i = 0; i <= 8; ++i) {
        v7 = a2 != 0 ? 8 - i : i;
        memmove((void *)(intptr_t)v3, (void *)(intptr_t)a1, 64000);
        v6 = 312 * v7 / 8;
        if (v6 == 0) v6 = 4;
        v5 = 76 * v7 / 8;
        if (v5 == 0) v5 = 2;
        sub_2D930(FDPS_AT(i32, 0x69D84), 0, v3, 320,
                  -136 * v7 / 8 + 140, 41 * v7 / 8 + 80,
                  (v5 << 16) + v6, 4);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        memmove(FDPS_PTR(void, 0xA0000), (void *)(intptr_t)v3, 64000);
    }
    free((void *)v3);
    return 0;  /* original: `return free(v3);` */
}
