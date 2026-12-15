/* RECONSTRUCTED (verbatim) — NPC interaction / event-phase helpers.
 * source: ../analysis/decomp/<EA>.c + <EA>.asm.txt for the functions below.
 * These close the three big interaction stubs (sub_15460, sub_16A90,
 * sub_1E3C0). Every expression follows the Hex-Rays output verbatim; only
 * platform seams (malloc/free/inp/int21h) are de-guested as documented in
 * fdps_orig.h. Capstone (tools/capstone_check.py) was used to resolve string
 * constants and verify ambiguous bit/shift idioms against the machine code. */
#include "fdps_orig.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* sub_56560 is a DOS interrupt-vector restore hook (no-op on host). It is
 * defined in game_title.c, which is not linked into the check target; provide
 * a weak definition so both link sets work. */
__attribute__((weak)) void sub_56560(void) { }
/* defined in game_event_conditions.c, not declared in header */
extern int sub_3A120(void), sub_3A1C0(void), sub_3A220(void), sub_3A2D0(void),
          sub_3A340(void), sub_3A3B0(void), sub_3A420(void), sub_3A480(void),
          sub_3A5B0(void), sub_3A630(void), sub_3A710(void), sub_3A780(void),
          sub_3A7E0(void), sub_3A840(void), sub_3A8A0(void), sub_3AA20(void),
          sub_3AA80(void);
extern void sub_3AAF0(void);
extern int funcs_12A33(int cond, int unit);
int funcs_12A48(int scene);
extern int sub_1FA00(int a1);

/* DOS getch shim: block until a key is pending, then consume it. */
static int fdps_getch(void) {
    while (!fdps_platform_inp(0) && FDPS_AT(i32,0x7001D)==FDPS_AT(i32,0x70019)) { }
    int tail = FDPS_AT(i32, 0x70019);
    int k = FDPS_AT(u8, 0x7000F + tail);
    FDPS_AT(i32, 0x70019) = (tail + 1) % 10;
    return k;
}

/* --- guest string constants (addresses read from original machine code) --- */
#define A_OPWIN1_WAV   0x6159Cu   /* "OpWin1.wav" (sub_16A90) */
#define A_MISC_VFS     0x60128u   /* "MISC.VFS"   (sub_1EAD0, machine code) */
#define A_TURN_SAF     0x617B0u   /* "Turn.saf"   (sub_1E810) */
#define A_CHESS_WAV    0x61600u   /* "Chess.wav"  (sub_184E0) */
#define A_BEEP_WAV     0x61E78u   /* "Beep.wav"   (sub_2B280) */
#define A_PLYPHASE_SAF 0x617A0u   /* (sub_1E3C0) */
#define A_ENYPHASE_SAF 0x61790u   /* (sub_1E3C0) */

/* ===================================================================== */
/* sub_432E0 @0x432E0 — DOS "check standard input status" (AH=0Bh/kbhit).
 * Original: if dword_60440 != 0 return 1; int21h AH=0Bh -> AL (0xFF if a
 * keystroke is pending), cbw/cwde, return (char)AL. On the host there is no
 * real DOS; the pending-key state lives in the keyboard ring buffer
 * (producer 0x7001D, consumer 0x70019, 10 slots at 0x7000F). */
int sub_432E0(int result) {
    if (FDPS_AT(i32, 0x60440) != 0) return 1;
    int pending = FDPS_AT(i32, 0x7001D) != FDPS_AT(i32, 0x70019);
    return (char)(pending ? 0xFF : 0);
}

/* ===================================================================== */
/* sub_2DD20 @0x2DD20 — grow the unit table by one 80-byte record.
 * Original allocates a throwaway rand() buffer (v4), grows the pool by one
 * record, copies the old pool into the new one, zeroes the tail, frees old. */
int sub_2DD20(int a1) {
    (void)a1;
    int v1 = rand() % 1024 + 1;
    void *v4 = malloc((size_t)v1);
    /* PLATFORM-PATCH: A_MAN_DATA is a guest LINEAR slot (0x78000) consumed
     * via sub_2CFA0()+FDPS_PTR by all callers. The original copies the pool
     * to a new malloc (growing capacity by one 80-byte record); on the host
     * the reserved slot is large enough, so keep it in place and clear the
     * newly available record. */
    int count = FDPS_AT(i32, A_MAN_COUNT);
    intptr_t slot = 0x78000u;
    FDPS_AT(u32, A_MAN_DATA) = (u32)slot;
    memset(FDPS_PTR(void, slot + 80 * count), 0, 80);
    free(v4);
    return (int)slot;
}

/* ===================================================================== */
/* sub_2DE50 @0x2DE50 — fire phase-condition callbacks indexed by the
 * scene's per-step table (dword_6013C, 3 bytes/step). */
int sub_2DE50(int a1) {
    int result = 0;
    intptr_t base = res_p(FDPS_AT(u32, 0x6013C));
    for (int i = 0; i < 16; ++i) {
        u8 *p = (u8 *)(base + 3 * i);
        if (p[3] == (u8)FDPS_AT(i32, 0x69CE8) && p[5] == (u8)a1) {
            funcs_12A33(p[4], 0);
        }
        result = i;
    }
    return result;
}

/* ===================================================================== */
/* sub_109F0 @0x109F0 — collect units within Manhattan distance a3 of tile
 * (a1,a2) filtered by side/state a5; write indices to a4 if non-null. */
int sub_109F0(int a1, int a2, int a3, int a4, int a5) {
    int v5 = 0, v10 = 0;
    for (int i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
        intptr_t v11 = (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * i;
        int v8 = FDPS_AT(u8, v11 + 1);
        int d = abs((int)(unsigned char)FDPS_AT(u8, v11) - a1);
        int v9 = abs(v8 - a2) + d;
        if ((FDPS_AT(u8, v11 + 5) & 1) == 0 && v9 < a3 &&
            (a5 == 0 && FDPS_AT(u8, v11 + 6) == 0 ||
             a5 == 1 && FDPS_AT(u8, v11 + 6) != 0 ||
             a5 == 2 && FDPS_AT(u8, v11 + 6) == 2 && (FDPS_AT(u8, v11 + 5) & 0x80) != 0 ||
             a5 == 3 && FDPS_AT(u8, v11 + 6) == 2)) {
            if (a4 != 0) FDPS_AT(u8, a4 + v10) = (u8)i;
            ++v10;
        }
    }
    (void)v5;
    return v10;
}

/* ===================================================================== */
/* sub_25FB0 @0x25FB0 — does unit a1's class (field 32) share an attribute
 * with unit a2's class? scans 6 bytes of the class table. */
int sub_25FB0(int a1, int a2) {
    u8 *v3 = FDPS_PTR(u8, sub_2CFA0(a1));   /* sub_2CFA0 returns LINEAR addr */
    intptr_t v4 = res_p((u32)sub_18B90(v3[32]));
    int v6 = *(u8 *)(intptr_t)res_p((u32)sub_18B30(a2));
    for (int i = 0; ; ++i) {
        if (i >= 6) return 0;
        if (*(u8 *)(v4 + i) == v6) break;
    }
    return 1;
}

/* ===================================================================== */
/* sub_26040 @0x26040 — clear same-tier attribute flags on unit a1's slots
 * then set slot a2 to 64. */
int sub_26040(int a1, int a2) {
    intptr_t v5 = (intptr_t)sub_2CFA0(a1);
    intptr_t v4 = (intptr_t)sub_2CFA0(a1);
    int v7 = *(u8 *)(intptr_t)res_p((u32)sub_18B30(FDPS_AT(u8, v4 + 2 * a2 + 11)));
    for (int i = 0; i < 8; ++i) {
        if ((FDPS_AT(u8, v5 + 2 * i + 10) & 0x40) != 0) {
            intptr_t v2 = res_p((u32)sub_18B30(FDPS_AT(u8, v5 + 2 * i + 11)));
            if (*(u8 *)v2 != 0 &&
                ((v7 <= 21 && (unsigned char)*(u8 *)v2 <= 0x15u) ||
                 (v7 > 21 && (unsigned char)*(u8 *)v2 > 0x15u)))
                FDPS_AT(u8, v5 + 2 * i + 10) = 0;
        }
    }
    intptr_t result = v5 + 2 * a2;
    FDPS_AT(u8, result + 10) = 64;
    return (int)result;
}

/* ===================================================================== */
/* sub_1EA50 @0x1EA50 — render the round counter dword_69CE8 as digits into
 * an EffectCtx: digit glyph in a1[6], step x-position in a1[3]. */
unsigned int sub_1EA50(u32 *a1) {
    char v2[16];
    sprintf(v2, "%d", FDPS_AT(i32, 0x69CE8));
    unsigned int result = 0;
    for (unsigned int i = 0; ; ++i) {
        result = (unsigned int)strlen(v2);
        if (result <= i) break;
        a1[6] = (unsigned char)v2[i] - 47;
        sub_14140(a1, 0);
        a1[3] += 28;
    }
    return result;
}

/* ===================================================================== */
/* sub_2A210 @0x2A210 — open a resource, abort (exit 1) if not found. */
int sub_2A210(const char *a1) {
    u32 v2[1];
    FDPS_AT(u32, 0x643EC) = (u32)sub_39A60((intptr_t)FDPS_AT(u32, 0x643BC),
                                            (intptr_t)a1, v2);
    if (FDPS_AT(u32, 0x643EC) == 0) {
        printf("File not found: %s\n", a1);
        exit(1);
    }
    return (int)FDPS_AT(u32, 0x643EC);
}

/* ===================================================================== */
/* sub_2FBD0 @0x2FBD0 — scale-blit a tile sheet with nearest-neighbour sample.
 * Pure computation; verified against the original with Unicorn I/O fuzzing. */
static u8 *fdps_any_ptr(intptr_t v) {
    if (v > 0 && (uint64_t)v < FDPS_MEM_SIZE)
        return (u8 *)FDPS_PTR(void, (u32)v);
    return (u8 *)v;
}

int sub_2FBD0(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7, int a8) {
    u8 *src = fdps_any_ptr(a1), *dst = fdps_any_ptr(a3);
    int v12 = a5 / a7;
    if (a5 % a7 != 0) ++v12;
    int v13 = a6 / a8;
    if (a6 % a8 != 0) ++v13;
    int v17 = a8 / 2;
    int v15 = a8, v19 = 0;
    int result = 0;
    for (int i = 0; ; ++i) {
        result = i;
        if (i >= v13) break;
        int v14 = a7, v16 = a7 / 2, v18 = 0;
        if (a8 + v19 > a6) v15 = a6 - v19;
        for (int j = 0; j < v12; ++j) {
            if (a7 + v18 > a5) v14 = a5 - v18;
            intptr_t v21 = (intptr_t)dst;
            for (int k = 0; k < v15; ++k) {
                memset((void *)(v18 + v21),
                       src[v16 + a2 * v17], /* Hex-Rays: v16 + a2*v17 + a1 */
                       (size_t)v14);
                v21 += a4;
            }
            v18 += v14;
            v16 += a7;
            if (v16 >= a5) {
                v14 = a5 % a7;
                v16 = a5 - a5 % a7;
            }
        }
        v19 += v15;
        dst += a8 * a4;
        v17 += a8;
        if (v17 >= a6) {
            v15 = a6 % a8;
            v17 = a6 - a6 % a8;
        }
    }
    return result;
}

/* ===================================================================== */
/* sub_1ECC0 @0x1ECC0 — play a SAF effect to completion (round-phase intro).
 * `v3[0] = malloc(&loc_16480)` is a Hex-Rays quirk: v3 is EffectCtx[9] whose
 * [0] is the scratch buffer and [1..8] are the adjacent fields (cf. sub_2A920).
 * `v4[3]` is the SAF playback state passed to sub_14540. */
int sub_1ECC0(intptr_t a1, intptr_t a2) {
    FDPS_EffectCtx v3 = {0};
    intptr_t v4[3] = {0, 0, 0};
    int v5 = 0, v6 = 0;
    void *scratch = fdps_malloc32(0x16480); /* original malloc(91264) */
    v3[0] = (u32)(uintptr_t)scratch;
    v3[1] = 368; v3[2] = 248; v3[3] = 24; v3[4] = 24; v3[5] = (u32)a1;
    v3[7] = 0; v3[8] = 0;
    v4[2] = (intptr_t)a1;
    sub_14540(v4, 1);
    while (v6 == 0) {
        sub_2F080(a2, 320, (intptr_t)scratch + 8856,
                  368, 320, 200);
        v3[6] = (u32)v4[0];
        sub_14140(v3, 1);
        sub_2F080((intptr_t)scratch + 8856, 368, (intptr_t)FDPS_VGA_BASE,
                  320, 320, 200);
        while (v5 == FDPS_AT(i32, 0x69D64)) ;
        v5 = FDPS_AT(i32, 0x69D64);
        v6 = sub_14540(v4, 0);
    }
    fdps_free32(scratch);
    return v6;
}

/* ===================================================================== */
/* sub_1E810 @0x1E810 — "TURN <n>" countdown animation around a SAF.
 * v2[13] is dword_1C250 (13 i32 offsets, machine-code verified);
 * v3 is an EffectCtx whose [5] is the Turn.saf handle (cf. sub_2A920). */
int sub_1E810(intptr_t a1) {
    static const i32 dword_1C250[13] = {
        -60, -20, 10, 35, 50, 65, 75, 80, 85, 90, 92, 91, 90
    };
    FDPS_EffectCtx v3 = {0};
    int v4, v7 = 0, v8 = 0, v9 = 0, v10 = 0, i;
    void *v11 = fdps_malloc32(86400);
    v3[1] = 360; v3[2] = 240;
    v3[4] = 92;
    v3[5] = (u32)sub_2A210((const char *)FDPS_PTR(char, A_TURN_SAF));
    v3[0] = (u32)(uintptr_t)v11;
    for (i = 0; i < 13; ++i) {
        sub_2F080(a1 + 1284, 320,
                  (intptr_t)v11 + 8664, 360, 312, 192);
        /* ASM: var_24 aliases ctx[3] (x) and var_18 aliases ctx[6] (frame).
         * Hex-Rays renders them as locals v4/v7; they must be stored back
         * into the EffectCtx before sub_14140/sub_1EA50. */
        v4 = dword_1C250[i] + 20;
        v7 = 0;
        v3[3] = (u32)v4;
        v3[6] = (u32)v7;
        sub_14140(v3, 1);
        v4 = 300 - dword_1C250[i];
        v3[3] = (u32)v4;
        sub_1EA50(v3);
        sub_2F080((intptr_t)v11 + 8664, 360, 656644, 320, 312, 192);
        while (v10 == FDPS_AT(i32, 0x69D64)) ;
        v10 = FDPS_AT(i32, 0x69D64);
    }
    j___delay(500);
    for (i = 10; i >= 0; --i) {
        sub_2F080(a1 + 1284, 320,
                  (intptr_t)v11 + 8664, 360, 312, 192);
        /* ASM: var_24 aliases ctx[3] (x) and var_18 aliases ctx[6] (frame).
         * Hex-Rays renders them as locals v4/v7; they must be stored back
         * into the EffectCtx before sub_14140/sub_1EA50. */
        v4 = dword_1C250[i] + 20;
        v7 = 0;
        v3[3] = (u32)v4;
        v3[6] = (u32)v7;
        sub_14140(v3, 1);
        v4 = 300 - dword_1C250[i];
        v3[3] = (u32)v4;
        sub_1EA50(v3);
        sub_2F080((intptr_t)v11 + 8664, 360, 656644, 320, 312, 192);
        while (v10 == FDPS_AT(i32, 0x69D64)) ;
        v10 = FDPS_AT(i32, 0x69D64);
    }
    (void)v4; (void)v7; (void)v8; (void)v9;
    fdps_free32(v11);
    return 0;
}

/* ===================================================================== */
/* sub_278B0 @0x278B0 — animated face/portrait scroll during an event.
 * __CFSHL__ idioms are signed-divide compensation; dword_64390 is a
 * non-negative frame snapshot so v15=(x>>3)&1, v12=(x%16)>>2. */
int sub_278B0(intptr_t a1, intptr_t a2, int a3, int a4, int a5) {
    u8 v6[40];
    int v7, v12, v13, v14, v15, v16;
    v16 = sub_27810(a3, (intptr_t)v6);
    for (;;) {
        v13 = sub_178E0();
        if (v13 <= 127) break;
        if (FDPS_AT(i32, 0x69D64) != FDPS_AT(i32, 0x64390)) {
            int x = FDPS_AT(i32, 0x64390);
            sub_15BD0();
            v15 = (x >> 3) & 1;
            sub_2F080(a2, 151, (intptr_t)a1 + 15192, 320, 151, 149);
            sub_276C0(a3, a4, a5, (intptr_t)a1 + 15192, 320);
            if (a4 != 0)
                sub_15B80((intptr_t)a1 + 15900, 320, v15 + 68);
            if (a4 + 8 < v16)
                sub_15B80((intptr_t)a1 + 61340, 320, v15 + 70);
            intptr_t v7p = (intptr_t)malloc(86400);
            intptr_t v8p = (intptr_t)malloc(64000);
            if (FDPS_AT(u8, 0x60070) != 0) {
                sub_2F080((intptr_t)res_p(FDPS_AT(u32, 0x63FB4)) + 1284, 320,
                          v7p + 8664, 360, 312, 192);
                memmove((void *)v8p, (void *)(intptr_t)res_p(FDPS_AT(u32, 0x63FB4)), 64000);
            } else {
                sub_2BCF0((intptr_t)v7p);
                memset((void *)v8p, 0, 64000);
                sub_2F080(v7p + 8664, 360, v8p + 1284, 320, 312, 192);
            }
            free((void *)v7p);
            v12 = (x % 16) >> 2;
            if (v12 == 3) v12 = 1;
            intptr_t v9p = (intptr_t)malloc(576);
            sub_2D930(FDPS_AT(i32, 0x643E0), 3, v9p, 24, 0, 0, 0, 0);
            if (v12 < 0) v12 = 0;
            intptr_t v11p = (intptr_t)sub_2CFA0(a3);
            int v14 = (FDPS_AT(u8, 0x60070) != 0) ? a3 : FDPS_AT(u8, v11p + 2);
            int v10 = FDPS_AT(i32, 0x60138) +
                *(i32 *)(FDPS_AT(i32, 0x60138) + 48 * v14 + 4 * v12);
            sub_5664B(v10, v9p, 24, 24, 24, 0, 0);
            sub_2F080(v9p, 24, (intptr_t)a1 + 3361, 320, 24, 24);
            sub_2F080((intptr_t)a1 + 15, 320, v8p + 15, 320, 291, 200);
            memmove(FDPS_PTR(void, FDPS_VGA_BASE), (void *)v8p, 64000);
            free((void *)v8p);
            free((void *)v9p);
            FDPS_AT(i32, 0x64390) = FDPS_AT(i32, 0x69D64);
        }
    }
    return v13;
}

/* ===================================================================== */
/* sub_184E0 @0x184E0 — terrain/interact prompt at the current tile.
 * 697418 is the dialogue resource (guest linear); 0x61600="Chess.wav". */
int sub_184E0(int a1) {
    int v11, v12, v14, v15, v17 = 0, result;
    sub_2B790(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24);
    v12 = FDPS_AT(i16, 0x69D06);
    result = FDPS_AT(u8, 0x69D08) & 0x60;
    int v16 = result;
    if ((FDPS_AT(u8, 0x69D08) & 0x60) != 0 && result != 96) {
        result = FDPS_AT(i16, 0x69D06);
        intptr_t base6013C = res_p(FDPS_AT(u32, 0x6013C));
        if (FDPS_AT(u8, 0x640D8 + v12) == 0) {
            v11 = sub_2CFA0(a1);
            sub_20580(FDPS_AT(u8, v11 + 7));
            int v2 = (v16 & 0x60) == 0x20
                ? sub_1FF30(FDPS_AT(i32, 0x643D0), 522, 697418, 320, 208, 0, 109)
                : sub_1FF30(FDPS_AT(i32, 0x643D0), 523, 697418, 320, 208, 0, 109);
            int v3 = sub_17980(v2);
            if (v3 != 0) {
                sub_207F0(v3);
                sub_20580(FDPS_AT(u8, v11 + 7));
                int v10 = sub_1FF30(FDPS_AT(i32, 0x643D0), 524, 697418, 320, 208, 0, 109);
                return sub_207F0(v10);
            } else {
                sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61600)); /* Chess.wav */
                v14 = *(i16 *)(base6013C + 3 * v12 + 84);
                if (*(u8 *)(3 * v12 + base6013C + 83) != 0) {
                    if (*(u8 *)(3 * v12 + base6013C + 83) == 1) {
                        sub_207F0(*(u8 *)(3 * v12 + base6013C + 83));
                        sub_20580(FDPS_AT(u8, v11 + 7));
                        FDPS_AT(i32, 0x64038) = v14;
                        int v8 = v14 != 0
                            ? sub_1FF30(FDPS_AT(i32, 0x643D0), 530, 697418, 320, 208, 0, 109)
                            : sub_1FF30(FDPS_AT(i32, 0x643D0), 529, 697418, 320, 208, 0, 109);
                        sub_207F0(v8);
                        FDPS_AT(i32, 0x643B8) += FDPS_AT(i32, 0x64038);
                        FDPS_AT(u8, 0x640D8 + v12) = 1;
                        return sub_2E6A0(); /* Hex-Rays shows arg v12; asm: no push */
                    } else {
                        sub_207F0(j___delay(200));
                        return funcs_12A33(v14, a1);
                    }
                } else {
                    FDPS_AT(i32, 0x64030) = v14 + 201;
                    sub_207F0(v14 + 201);
                    sub_20580(FDPS_AT(u8, v11 + 7));
                    sub_1FF30(FDPS_AT(i32, 0x643D0), 525, 697418, 320, 208, 0, 109);
                    if (sub_25CF0(a1, v14) == -1) {
                        int v5 = sub_1FF30(FDPS_AT(i32, 0x643D0), 526, 697418, 320, 208, 0, 109);
                        int v13 = sub_17980(v5);
                        sub_207F0(v13);
                        if (v13 != 0) {
                            sub_20580(FDPS_AT(u8, v11 + 7));
                            int v7 = sub_1FF30(FDPS_AT(i32, 0x643D0), 528, 697418, 320, 208, 0, 109);
                            return sub_207F0(v7);
                        } else {
                            int v6;
                            if (sub_25990(a1, 0, &v17) == -1) {
                                sub_20580(FDPS_AT(u8, v11 + 7));
                                v6 = sub_1FF30(FDPS_AT(i32, 0x643D0), 528, 697418, 320, 208, 0, 109);
                            } else {
                                v15 = sub_251D0(a1, v17);
                                sub_25C90(a1, v17);
                                sub_25CF0(a1, v14);
                                *(i16 *)(3 * v12 + base6013C + 84) = (i16)v15;
                                sub_20580(FDPS_AT(u8, v11 + 7));
                                FDPS_AT(i32, 0x64034) = v15 + 201;
                                v6 = sub_1FF30(FDPS_AT(i32, 0x643D0), 527, 697418, 320, 208, 0, 109);
                            }
                            return sub_207F0(v6);
                        }
                    } else {
                        FDPS_AT(u8, 0x640D8 + v12) = 1;
                        int v4 = sub_207F0(v12);
                        return sub_2E6A0(); /* Hex-Rays shows arg v4; asm: no push */
                    }
                }
            }
        }
    }
    return result;
}

/* ===================================================================== */
/* sub_25D70 @0x25D70 — equipment/item selection menu loop. */
int sub_25D70(int a1) {
    int v2, v3, v4, v6 = 0, i;
    u8 v7_sel;
    intptr_t v10 = (intptr_t)sub_16830();
    intptr_t v9 = (intptr_t)malloc(64000);
    memmove((void *)v9, FDPS_PTR(void, FDPS_VGA_BASE), 64000);
    intptr_t v8 = (intptr_t)malloc(22499);
    intptr_t v10b = (intptr_t)malloc(10625);
    sub_2F080(v10 + 15192, 320, v8, 151, 151, 149);
    sub_2F080(v10 + 35539, 320, v10b, 125, 125, 85);
    sub_162F0(a1, v10);
    sub_24E70(a1, 0, v10 + 15192, 320);
    sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61B2C)); /* OpWin1.wav */
    for (i = 0; i < 9; ++i) sub_16E70(v9, v10, i);
    for (;;) {
        v3 = sub_25AF0(a1, 0, v10, v8, (u32 *)&v6);
        v2 = v6;
        v4 = FDPS_AT(u8, (intptr_t)sub_2CFA0(a1) + 2 * v2 + 11);
        if (v3 == -1 || sub_25210(a1) == 0) break;
        if (sub_25FB0(a1, v4) != 0) {
            sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61B44)); /* Equip.wav */
            sub_26040(a1, v6);
            sub_24D40(a1);
            sub_2F080(v10b, 125, v10 + 35539, 320, 125, 85);
            sub_162F0(a1, v10);
        }
    }
    sub_168D0(v10, v9);
    free((void *)v10);
    free((void *)v8);
    free((void *)v10b);
    (void)v7_sel;
    return (int)v9; /* original returns free(v9) */
}

/* ===================================================================== */
/* sub_28100 @0x28100 — actor portrait selection loop (arrow/scroll keys). */
int sub_28100(int a1, intptr_t a2, intptr_t a3, int *a4, int *a5) {
    u8 v6[40];
    int v7, v8, v9, v10, v11, v12;
    v8 = sub_27810(a1, (intptr_t)v6);
    v11 = sub_2CFA0(a1);
    v9 = FDPS_AT(u8, v11 + 2);
    do {
        for (;;) {
            for (;;) {
                for (;;) {
                    sub_2F080(a3, 151, (intptr_t)a2 + 15192, 320, 151, 149);
                    sub_276C0(a1, *a4, *a5, (intptr_t)a2 + 15192, 320);
                    v7 = sub_278B0(a2, a3, a1, *a4, *a5);
                    if (v7 != 72) break;
                    if (*a5 != 0 && *a4 > --*a5) *a4 = *a5;
                }
                if (v7 != 80) break;
                if (v8 - 1 > *a5 && *a4 + 8 <= ++*a5) *a4 = *a5 - 7;
            }
            if (v7 != 28 && v7 != 57) break;
            v12 = (int)(intptr_t)res_p((u32)sub_18BC0((unsigned char)v6[*a5]));
            v10 = *(u8 *)(intptr_t)(v12 + 5);
            if (FDPS_AT(i16, v11 + 68) >= v10) return 1;
        }
    } while (v7 != 1 && v7 != 83);
    return -1;
}

/* ===================================================================== */
/* sub_2B280 @0x2B280 — field movement / camera input loop.
 * a3 is a u8* array of unit ids (a2 = count). Camera bounds and tile flags
 * are the same verbatim expressions as sub_2B870. */
int sub_2B280(int a1, int a2, u8 *a3) {
    intptr_t v4 = 0, v5, i, v7 = 0, v8 = 0, v9, v10, v11, v12, v13, v14, v16 = 0;
    intptr_t v17 = 0x70006; /* LAST-KEY cell as linear address (sub_56509 origin) */
    char v21 = 0, v18;
    int v12w = 24 * (int)FDPS_AT(i16, (intptr_t)FDPS_AT(u32, 0x60144));
    int v13w = 24 * (int)FDPS_AT(i16, (intptr_t)FDPS_AT(u32, 0x60144) + 2);
    int v10t = a2;
    if (a1 == 6) { v10t = a2; a2 = 0; }
    v9 = FDPS_AT(i32, 0x69CD0);
    if (FDPS_AT(i32, 0x69CD0) > 1) v9 = FDPS_AT(i32, 0x69CD0) - 1;
    if (a2 != 0) {
        int v7u = a3[0];
        if (FDPS_AT(u8, (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * v7u + 7) != 121)
            sub_2D550(24 * FDPS_AT(u8, (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * v7u),
                      24 * FDPS_AT(u8, (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * v7u + 1));
    }
    *FDPS_PTR(char, v17) = -1;
    while (v18 = 0, 1) {
        (void)v18;
        sub_309C0();
        int key = FDPS_AT(u8, v17);
        if (key == v16) ++v11; else { v16 = key; v11 = 0; }
        if (key == 1 || key == 83) { v18 = -1; FDPS_AT(u8, v17) = 0xFF; break; }
        else if (key == 57 || key == 28) {
            if (a1 == 6) {
                v21 = 0;
                for (i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
                    if (24 * FDPS_AT(u8, (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * i) == FDPS_AT(i32, 0x69CD4) &&
                        24 * FDPS_AT(u8, (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * i + 1) == FDPS_AT(i32, 0x69CCC) &&
                        sub_109B0(i) == 0) v21 = 1;
                }
                if (v21 == 0) {
                    intptr_t v14p = res_p((u32)sub_18B60(
                        FDPS_AT(u8, (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * v10t + 32) + 1));
                    sub_2B790(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24);
                    if (*(u8 *)(v14p + FDPS_AT(u8, 0x69D09)) < 0x14u) return 1;
                }
            } else if (a1 != 5) {
                sub_2B790(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24);
                if (FDPS_AT(u8, 0x69D0C) != 255) {
                    if (a1 == 4) return 1;
                    if (sub_109F0(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                                  v9, 0, a1) != 0) v18 = 1;
                }
            }
        } else if ((key == 44 || key == 76) && a2 != 0) {
            if (++v8 == a2) v8 = 0;
            intptr_t v4p = (intptr_t)FDPS_AT(u32, A_MAN_DATA) + 80 * a3[v8];
            sub_2D550(24 * FDPS_AT(u8, v4p), 24 * FDPS_AT(u8, v4p + 1));
        }
        if (v11 == 0 || v11 > 5) {
            if (key == 72 && FDPS_AT(i32, 0x69CCC) >= 24) {
                FDPS_AT(i32, 0x69CCC) -= 24;
                sub_2A1C0((intptr_t)FDPS_PTR(char, A_BEEP_WAV));
            } else if (key == 80 && v13w - 24 > FDPS_AT(i32, 0x69CCC)) {
                FDPS_AT(i32, 0x69CCC) += 24;
                sub_2A1C0((intptr_t)FDPS_PTR(char, A_BEEP_WAV));
            } else if (key == 75 && FDPS_AT(i32, 0x69CD4) >= 24) {
                FDPS_AT(i32, 0x69CD4) -= 24;
                sub_2A1C0((intptr_t)FDPS_PTR(char, A_BEEP_WAV));
            } else if (key == 77 && v12w - 24 > FDPS_AT(i32, 0x69CD4)) {
                FDPS_AT(i32, 0x69CD4) += 24;
                sub_2A1C0((intptr_t)FDPS_PTR(char, A_BEEP_WAV));
            }
        }
        int v20 = FDPS_AT(i32, 0x69CD4) - FDPS_AT(i32, 0x69CE4);
        int v19 = FDPS_AT(i32, 0x69CCC) - FDPS_AT(i32, 0x69CE0);
        if (FDPS_AT(i32, 0x69CE4) >= 24 && v20 < 24) FDPS_AT(i32, 0x69CE4) -= 24;
        if (v20 > 264 && v12w - 312 > FDPS_AT(i32, 0x69CE4)) FDPS_AT(i32, 0x69CE4) += 24;
        if (FDPS_AT(i32, 0x69CE0) >= 24 && v19 < 24) FDPS_AT(i32, 0x69CE0) -= 24;
        if (v19 > 144 && v13w - 192 > FDPS_AT(i32, 0x69CE0)) FDPS_AT(i32, 0x69CE0) += 24;
        sub_2BC40();
        if (v18 != 0) break;
    }
    return v18;
}

/* ===================================================================== */
/* sub_27BF0 @0x27BF0 — choose an interact target from a radial menu. */
int sub_27BF0(int a1) {
    u8 v2[100], v3[100], v4[40];
    int v5, v6 = 0, v7 = 0, i, v9, v11, v13, v14, v17, v18;
    intptr_t v10;
    u8 *v12, *v15, *v16;
    do {
        v10 = (intptr_t)sub_16830();
        intptr_t v13p = (intptr_t)malloc(64000);
        memmove((void *)v13p, FDPS_PTR(void, FDPS_VGA_BASE), 64000);
        intptr_t v11p = (intptr_t)malloc(22499);
        sub_2F080(v10 + 15192, 320, v11p, 151, 151, 149);
        sub_162F0(a1, v10);
        sub_276C0(a1, v6, v7, v10 + 15192, 320);
        v12 = (u8 *)sub_2CFA0(a1);
        v14 = v12[2];
        for (i = 0; i < 9; ++i) sub_16E70(v13p, v10, i);
        v5 = sub_28100(a1, v10, v11p, &v6, &v7);
        sub_168D0(v10, v13p);
        free((void *)v10); free((void *)v11p); free((void *)v13p);
        if (v5 == -1) return -1;
        sub_27810(a1, (intptr_t)v4);
        v16 = (u8 *)res_p((u32)sub_18BC0((unsigned char)v4[v7]));
        FDPS_AT(i32, 0x69CD0) = v16[4] + 2;
        v17 = v16[3];
        if (v17 != 0) {
            v18 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                            (intptr_t)v3, v17, 0, v16[6]);
            v5 = sub_2B280(v16[6], v18, v3);
            sub_10B20();
            if (v17 <= 15) {
                v18 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                                (intptr_t)v3, v16[4], 0, v16[6]);
            } else {
                v15 = (u8 *)sub_2CFA0(a1);
                v18 = sub_13670(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                                (intptr_t)v3, v15[0], v15[1], v17 - 16, 1);
                sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61600)); /* Chess.wav */
            }
        } else {
            v17 = FDPS_AT(i32, 0x69CD0) - 2;
            FDPS_AT(i32, 0x69CD0) = 1;
            v18 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                            (intptr_t)v3, v17, 0, 0);
            v5 = 4;
            if (v18 == 0) v5 = 5;
            v5 = sub_2B280(v5, 0, v3);
        }
        if (v5 == 1 && v4[v7] == 21) {
            sub_10B20();
            if (v3[0] == a1) v5 = -1;
            if (v5 == 1) v5 = sub_2B280(6, v3[0], NULL);
            if (v5 == 1) {
                FDPS_AT(i32, 0x6437C) = FDPS_AT(i32, 0x69CD4) / 24;
                FDPS_AT(i32, 0x64380) = FDPS_AT(i32, 0x69CCC) / 24;
                FDPS_AT(i32, 0x69CD0) = 0;
                sub_2D7E0(a1);
                FDPS_AT(i32, 0x69CD0) = 1;
            }
        }
        sub_10B20();
        if (v5 == 1) {
            sub_1A4A0(a1, (unsigned char)v4[v7], v18, v3);
            v9 = sub_26150((int)v2);
            sub_1D690();
            sub_1D960(a1, v9, v2);
            i = v12[33];
            if (v12[7] > 8u) i += 30;
            FDPS_AT(i32, 0x69CEC) /= i;
            sub_1DD00(a1);
        }
        FDPS_AT(i32, 0x69CD0) = 1;
        sub_2D7E0(a1);
        v13 = v13; /* keep name parity with decomp */
    } while (v5 != 1);
    return 1;
}

/* ===================================================================== */
/* sub_25280 @0x25280 — main interaction menu (talk / item / equip / drop). */
int sub_25280(int a1) {
    int v1, v2, v3, v4, v5, v12, v13, v14, v15, v16, v17, v18,
        v19, v20, v22, v23, v26, v27 = -1, i;
    u8 v6[52];
    u32 v7[4] = {7, FDPS_AT(i32, 0x24D20 + 4), FDPS_AT(i32, 0x24D20 + 8),
                 FDPS_AT(i32, 0x24D20 + 12)};
    int vflags[4] = {0, FDPS_AT(i32, 0x24D30 + 4), FDPS_AT(i32, 0x24D30 + 8),
                     FDPS_AT(i32, 0x24D30 + 12)};
    u8 v28;
    u8 *v21, *v24;
    (void)v1; (void)v2; (void)v3; (void)v4; (void)v5;
    for (;;) {
        if (sub_25210(a1) == 0) return v27;
        v23 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                        0, 1, 1, 3);
        sub_10B20();
        if (v23 == 0) vflags[1] = 1;
        v26 = sub_160D0((intptr_t)vflags);
        sub_16120((intptr_t)v7, (intptr_t)vflags, v26);
        v12 = sub_161F0(0, (intptr_t)v7, vflags, &v26);
        sub_161A0((intptr_t)v7, (intptr_t)vflags, v26);
        sub_2BC40();
        v13 = FDPS_AT(i32, 0x69CD4);
        v14 = FDPS_AT(i32, 0x69CCC);
        if (v12 == -1) return v27;
        switch (v26) {
        case 0:
            for (;;) {
                v12 = sub_25990(a1, 1, &v26);
                if (v12 != -1) {
                    v5 = v26;
                    v12 = FDPS_AT(u8, sub_2CFA0(a1) + 2 * v5 + 11);
                    v24 = (u8 *)res_p((u32)sub_18B30(v12));
                    FDPS_AT(i32, 0x69CD0) = v24[18] + 2;
                    v28 = v24[13] == 28;
                    v16 = v24[16];
                    v15 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                                    (intptr_t)v6, v16, v28, v24[21]);
                    v12 = sub_2B280(v24[21], v15, v6);
                    sub_10B20();
                    FDPS_AT(i32, 0x69CD0) = 1;
                    if (v16 <= 15)
                        v15 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                                        (intptr_t)v6, v24[18], 0, v24[21]);
                    else
                        v15 = sub_13670(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                                        (intptr_t)v6, v13 / 24, v14 / 24, v16 - 16, 1);
                    sub_10B20();
                    if (v24[13] == 28 || v24[13] == 25) {
                        v22 = sub_2CFA0(a1);
                        if (v12 != -1) v12 = sub_2B280(6, v6[0], NULL);
                        if (v12 != -1) {
                            FDPS_AT(i32, 0x6437C) = FDPS_AT(i32, 0x69CD4) / 24;
                            FDPS_AT(i32, 0x64380) = FDPS_AT(i32, 0x69CCC) / 24;
                            FDPS_AT(i32, 0x69CD0) = 0;
                            sub_2D7E0(a1);
                            FDPS_AT(i32, 0x69CD0) = 1;
                        }
                    }
                    if (v12 != -1) { sub_26270(a1, v26, v15, v6); sub_119B0(a1); return 1; }
                    FDPS_AT(i32, 0x69CD0) = 0;
                    sub_2D7E0(a1);
                    FDPS_AT(i32, 0x69CD0) = 1;
                    v12 = 1;
                }
                if (v12 != 1) break; /* goto LABEL_2 -> outer loop */
            }
            break;
        case 1:
            v26 = 0;
            v12 = sub_25990(a1, 0, &v26);
            if (v12 != -1) {
                v21 = (u8 *)malloc(100);
                v23 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                                (int)v21, 1, 1, 3);
                FDPS_AT(i32, 0x69CD0) = 1;
                v12 = sub_2B280(3, v23, v21);
                v18 = sub_2D830();
                sub_10B20();
                sub_2D550(v13, v14);
                v1 = (int)(intptr_t)v21; free(v21); sub_56523(v1);
                if (v12 != -1) {
                    v4 = v26;
                    v17 = FDPS_AT(u8, sub_2CFA0(a1) + 2 * v4 + 11);
                    if (sub_25CF0(v18, v17) == -1) {
                        v19 = v26; v26 = 0;
                        v12 = sub_25990(v18, 0, &v26);
                        if (v12 != -1) {
                            v3 = v26;
                            v20 = FDPS_AT(u8, sub_2CFA0(v18) + 2 * v3 + 11);
                            sub_25C90(v18, v26);
                            sub_25CF0(v18, v17);
                            sub_25C90(a1, v19);
                            sub_25CF0(a1, v20);
                            sub_24D40(v18);
                            sub_24D40(a1);
                            v27 = 2;
                        }
                    } else {
                        sub_25C90(a1, v26);
                        sub_24D40(a1);
                        v27 = 2;
                    }
                }
            }
            break;
        case 2:
            sub_25D70(a1);
            break;
        default:
            v26 = 0;
            v12 = sub_25990(a1, 0, &v26);
            if (v12 != -1) sub_25C90(a1, v26);
            sub_24D40(a1);
            break;
        }
    }
}

/* ===================================================================== */
/* sub_1EAD0 @0x1EAD0 — load+fade a phase SAF (enemy/player intro). */
intptr_t sub_1EAD0(intptr_t a1) {
    const char *saf_name = (a1 > 0 && (uint64_t)a1 < FDPS_MEM_SIZE)
                         ? (const char *)FDPS_PTR(char, (u32)a1)
                         : (const char *)a1;
    char nm[64];
    snprintf(nm, sizeof nm, "%s", saf_name);
    intptr_t v3 = (intptr_t)sub_2A110((const char *)FDPS_PTR(char, 0x60128), nm);
    intptr_t v2 = (intptr_t)malloc(64000), v4 = (intptr_t)malloc(64000);
    memmove((void *)v2, FDPS_PTR(void, FDPS_VGA_BASE), 64000);
    memmove((void *)v4, FDPS_PTR(void, FDPS_VGA_BASE), 64000);
    int v7 = 0, i, j;
    for (i = 1; i < 6; ++i) {
        sub_2FDA0(v2, 320, FDPS_VGA_BASE, 320, 320, 200,
                  (intptr_t)FDPS_PTR(void, 0x653F0),
                  (intptr_t)FDPS_PTR(void, 0x643F0), 0, i);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        while (v7 == FDPS_AT(i32, 0x69D64)) ;
        v7 = FDPS_AT(i32, 0x69D64);
    }
    memmove((void *)v2, FDPS_PTR(void, FDPS_VGA_BASE), 64000);
    /* Original sub_2A110 uppercased the input string in place; our DE-GUEST
     * version does not, so compare the uppercased copy to "PLYPHASE.SAF". */
    {
        char up[64];
        snprintf(up, sizeof up, "%s", saf_name);
        char *u = up;
        for (char *q = u; *q; ++q)
            if (*q >= 'a' && *q <= 'z') *q = (char)(*q - 'a' + 'A');
        if (strcmp(u, (const char *)FDPS_PTR(char, 0x617C0)) == 0)
            sub_1E810(v2);
    }
    sub_1ECC0(v3, v2);
    free((void *)v2);
    for (j = 5; j > 0; --j) {
        sub_2FDA0(v4, 320, FDPS_VGA_BASE, 320, 320, 200,
                  (intptr_t)FDPS_PTR(void, 0x653F0),
                  (intptr_t)FDPS_PTR(void, 0x643F0), 0, j);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        while (v7 == FDPS_AT(i32, 0x69D64)) ;
        v7 = FDPS_AT(i32, 0x69D64);
    }
    free((void *)v3);
    free((void *)v4);
    return 0;
}

/* ===================================================================== */
/* sub_12960 @0x12960 — enemy-phase NPC stepping pass. */
int sub_12960(void) {
    int result = 0, i, j;
    for (i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
        FDPS_AT(i32, 0x69CD0) = 0;
        sub_2DD20(0);
        u8 *v3 = FDPS_PTR(u8, sub_2CFA0(i));
        FDPS_AT(i32, 0x69D90) = 255;
        if (v3[6] == 0 && (v3[5] & 0x81) == 0 && v3[38] == 0) {
            sub_13420(i, 0);
            sub_13040(i, 0);
            if (FDPS_AT(i32, 0x63F88) >= 6 || FDPS_AT(i32, 0x63F8C) >= 6)
                sub_10010(i, 0);
        }
        if (FDPS_AT(i32, 0x69D90) != 255)
            funcs_12A33(FDPS_AT(i32, 0x69D90), i);
        result = funcs_12A48(FDPS_AT(i32, 0x69CF4));
        if (FDPS_AT(i32, 0x69DA0) != 0) return result;
    }
    for (j = 0; ; ++j) {
        result = j;
        if (j >= FDPS_AT(i32, A_MAN_COUNT)) break;
        u8 *v4 = FDPS_PTR(u8, sub_2CFA0(j));
        FDPS_AT(i32, 0x69D90) = 255;
        if (v4[6] == 0 && (v4[5] & 0x81) == 0 && v4[38] == 0)
            sub_10010(j, 0);
        if (FDPS_AT(i32, 0x69D90) != 255)
            funcs_12A33(FDPS_AT(i32, 0x69D90), j);
        result = funcs_12A48(FDPS_AT(i32, 0x69CF4));
        if (FDPS_AT(i32, 0x69DA0) != 0) break;
    }
    return result;
}

/* ===================================================================== */
/* sub_12B20 @0x12B20 — player-phase NPC stepping pass. */
int sub_12B20(void) {
    int result = 0, i;
    FDPS_AT(i32, 0x69CD0) = 0;
    for (i = 0; ; ++i) {
        result = i;
        if (i >= FDPS_AT(i32, A_MAN_COUNT)) break;
        FDPS_AT(i32, 0x69CD0) = 0;
        sub_2DD20(0);
        u8 *v2 = FDPS_PTR(u8, sub_2CFA0(i));
        FDPS_AT(i32, 0x69D90) = 255;
        if (v2[6] == 1 && (v2[5] & 0x81) == 0 && v2[38] == 0)
            sub_10010(i, 1);
        if (FDPS_AT(i32, 0x69D90) != 255)
            funcs_12A33(FDPS_AT(i32, 0x69D90), i);
        result = funcs_12A48(FDPS_AT(i32, 0x69CF4));
        if (FDPS_AT(i32, 0x69DA0) != 0) break;
    }
    return result;
}

/* ===================================================================== */
/* sub_30A30 @0x30A30 — scene-pack reload / disk-swap prompt.
 * The original checks Pack.vfs; byte_60008 gates the multi-CD path. */
int sub_30A30(int a1, int a2) {
    int v2, i, v4, v5, v6, v7, v8, v15, v13 = 0;
    char v10[60], v11[64];
    memcpy(v10, FDPS_PTR(void, 0x30230), sizeof v10); /* per-scene pack table */
    int v14 = 0;
    v2 = sub_3C217();
    while (v14 == 0) {
        i = sub_56588();
        for (;;) {
            v4 = sub_432E0(i);
            if (v4 == 0) break;
            v4 = fdps_getch();
        }
        /* PLATFORM-PATCH: DOS path "<root>\Pack.vfs" -> host path. Disk.no
         * root is ".", so use bare "Pack.vfs"; also check existence with the
         * case-insensitive host opener instead of access(). */
        {
            const char *root = (const char *)FDPS_PTR(char, 0x643E8);
            if (strcmp(root, ".") == 0 || root[0] == 0)
                snprintf(v11, sizeof v11, "Pack.vfs");
            else
                snprintf(v11, sizeof v11, "%s/Pack.vfs", root);
            FILE *pf = fdps_fopen_ci(v11, "rb");
            v2 = pf ? 0 : -1;
            if (pf) fclose(pf);
        }
        v15 = v2 & 0xFF;
        if ((v15 & 0xFF) == 0) {
            intptr_t v12 = (intptr_t)sub_2A110(v11, (const char *)FDPS_PTR(char, 0x61EC8));
            v2 = *(u8 *)(intptr_t)v12 - 48; /* sub_2A110 returns real ptr */
            v13 = v2;
        }
        if (v15 != 0 && a1 >= 18 || a1 >= 18 && v13 == 1) {
            sub_20580(40);
            v5 = sub_1FF30(FDPS_AT(i32, 0x643D0), 547, 697418, 320, 208, 0, 109);
            fdps_getch();
            sub_1FF30(FDPS_AT(i32, 0x643D0), 554, 697418, 320, 208, 0, 109);
            v6 = j___delay(20000);
            v2 = sub_207F0(v6);
        } else if (v15 != 0 && a1 < 18 || a1 < 18 && v13 == 2) {
            sub_20580(40);
            v7 = sub_1FF30(FDPS_AT(i32, 0x643D0), 546, 697418, 320, 208, 0, 109);
            fdps_getch();
            sub_1FF30(FDPS_AT(i32, 0x643D0), 554, 697418, 320, 208, 0, 109);
            v8 = j___delay(20000);
            v2 = sub_207F0(v8);
        } else {
            v14 = 1;
        }
    }
    sub_56560();
    if (FDPS_AT(u8, 0x60008) != 0) {
        FDPS_AT(i32, 0x69D54) = v10[2 * a1 + a2];
        return sub_3C5CB(FDPS_AT(i32, 0x69D54) + 1);
    } else {
        FDPS_AT(i32, 0x69D54) = -1;
        return sub_3C217();
    }
}

/* ===================================================================== */
/* Event callbacks 19..30 of the funcs_12A48 table at 0x6028C.
 * source: ../analysis/decomp/03ABF0.c .. 03B7C0.c (verbatim).
 * The first 18 entries are funcs_12A33 (game_event_conditions.c). */
static int call_3A050(void) { sub_3A050(); return 0; }
static int call_3AF80(void) { sub_3A050(); return 0; } /* sub_3AF80 == sub_3A050 */
static int call_3AAF0(void) { sub_3AAF0(); return 0; }

void sub_3ABF0(void) {
    if (FDPS_AT(u8, 0x640E9) != 0) {
        if (sub_109B0(4) != 0 || sub_109B0(77) != 0) {
            if (sub_109B0(77) != 0) {
                sub_1FF30(FDPS_AT(i32, 0x60124), 17, FDPS_VGA_BASE, 320, 208, 0, 109);
                int v1 = sub_34290(4, 165);
                if (v1 != -1) sub_25C90(4, v1);
                sub_25CF0(4, 166);
            } else {
                sub_1FF30(FDPS_AT(i32, 0x60124), 18, FDPS_VGA_BASE, 320, 208, 0, 109);
            }
            FDPS_AT(i32, 0x69DA0) = 2;
        }
    } else {
        sub_3A050();
    }
    if (FDPS_AT(i32, 0x69CE8) <= 20 && FDPS_AT(i32, 0x69DA0) == 2 &&
        FDPS_AT(u8, 0x640E9) == 0 && sub_109B0(4) == 0 &&
        sub_34290(4, 165) != -1) {
        sub_23800(FDPS_AT(i32, 0x69CF4), 2, 0);
        sub_1FF30(FDPS_AT(i32, 0x60124), 13, FDPS_VGA_BASE, 320, 208, 0, 109);
        sub_20580(35);
        int v0 = sub_1FF30(FDPS_AT(i32, 0x60124), 14, 697418, 320, 208, 0, 109);
        int v2 = sub_17980(v0);
        sub_207F0(0);
        if (v2 != 0) {
            sub_1FF30(FDPS_AT(i32, 0x60124), 15, 697418, 320, 208, 0, 109);
        } else {
            sub_1FF30(FDPS_AT(i32, 0x60124), 16, FDPS_VGA_BASE, 320, 208, 0, 109);
            for (int i = 0; i < 77; ++i) {
                intptr_t v4 = (intptr_t)sub_2CFA0(i);
                if (i != 4) FDPS_AT(u8, v4 + 5) = 1;
            }
            FDPS_AT(i32, 0x69DA0) = 0;
        }
        FDPS_AT(u8, 0x640E9) = 1;
    }
}

/* sub_368D0 @0x368D0 — set low nibble of byte 52 over a range of units. */
int sub_368D0(int a1, int a2, char a3) {
    int result;
    for (;;) {
        result = a1;
        if (a1 > a2) break;
        intptr_t v5 = (intptr_t)sub_2CFA0(a1);
        FDPS_AT(u8, v5 + 52) = (FDPS_AT(u8, v5 + 52) & 0xF0) | (u8)a3;
        ++a1;
    }
    return result;
}

int sub_3AEC0(void) {
    int result = 0;
    if (FDPS_AT(i32, 0x69CE8) <= 17) {
        sub_368D0(FDPS_AT(i32, 0x69CE8) + 12, FDPS_AT(i32, 0x69CE8) + 12, 0);
        sub_368D0(FDPS_AT(i32, 0x69CE8) + 29, FDPS_AT(i32, 0x69CE8) + 29, 0);
        result = sub_368D0(FDPS_AT(i32, 0x69CE8) + 46, FDPS_AT(i32, 0x69CE8) + 46, 0);
    }
    sub_3A050();
    return result;
}
void sub_3AF80(void) { sub_3A050(); }
int sub_3AFE0(void) {
    int result = sub_109B0(3);
    if (result != 0) FDPS_AT(i32, 0x69DA0) = 1;
    return result;
}
int sub_3B050(void) {
    int result = sub_109B0(3);
    if (result != 0) FDPS_AT(i32, 0x69DA0) = 1;
    else {
        result = sub_109B0(31);
        if (result != 0) {
            result = sub_1FF30(FDPS_AT(i32, 0x60124), 20, FDPS_VGA_BASE, 320, 208, 0, 109);
            FDPS_AT(i32, 0x69DA0) = 1;
        }
    }
    return result;
}
void sub_3B140(void) {
    if (FDPS_AT(u8, 0x640E9) != 0) {
        if (sub_109B0(4) != 0 || sub_109B0(82) != 0) {
            if (sub_109B0(82) != 0) {
                sub_1FF30(FDPS_AT(i32, 0x60124), 25, FDPS_VGA_BASE, 320, 208, 0, 109);
                int v1 = sub_34290(4, 166);
                if (v1 != -1) sub_25C90(4, v1);
                sub_25CF0(4, 167);
            } else {
                sub_1FF30(FDPS_AT(i32, 0x60124), 26, FDPS_VGA_BASE, 320, 208, 0, 109);
            }
            FDPS_AT(i32, 0x69DA0) = 2;
        }
    } else {
        sub_3A050();
    }
    if (FDPS_AT(i32, 0x69CE8) <= 25 && FDPS_AT(i32, 0x69DA0) == 2 &&
        FDPS_AT(u8, 0x640E9) == 0 && sub_109B0(4) == 0 &&
        sub_34290(4, 166) != -1) {
        sub_23800(FDPS_AT(i32, 0x69CF4), 7, 0);
        sub_1FF30(FDPS_AT(i32, 0x60124), 21, FDPS_VGA_BASE, 320, 208, 0, 109);
        sub_20580(35);
        int v0 = sub_1FF30(FDPS_AT(i32, 0x60124), 22, 697418, 320, 208, 0, 109);
        int v2 = sub_17980(v0);
        sub_207F0(0);
        if (v2 != 0) {
            sub_1FF30(FDPS_AT(i32, 0x60124), 24, 697418, 320, 208, 0, 109);
        } else {
            sub_1FF30(FDPS_AT(i32, 0x60124), 23, FDPS_VGA_BASE, 320, 208, 0, 109);
            for (int i = 0; FDPS_AT(i32, A_MAN_COUNT) - 1 > i; ++i) {
                intptr_t v4 = (intptr_t)sub_2CFA0(i);
                if (i != 4) FDPS_AT(u8, v4 + 5) = 1;
            }
            FDPS_AT(i32, 0x69DA0) = 0;
        }
        FDPS_AT(u8, 0x640E9) = 1;
    }
}
int sub_3B420(void) {
    int result;
    if (sub_109B0(12) != 0 && sub_109B0(13) != 0 && sub_109B0(14) != 0)
        FDPS_AT(i32, 0x69DA0) = 2;
    result = sub_109B0(0);
    if (result != 0) FDPS_AT(i32, 0x69DA0) = 1;
    return result;
}
int sub_3B4D0(void) {
    int result;
    if (sub_109B0(12) != 0 && sub_109B0(13) != 0 &&
        sub_109B0(14) != 0 && sub_109B0(15) != 0)
        FDPS_AT(i32, 0x69DA0) = 2;
    if (sub_109B0(0) != 0) FDPS_AT(i32, 0x69DA0) = 1;
    result = FDPS_AT(u8, 0x640E8);
    if (FDPS_AT(u8, 0x640E8) == 1) {
        result = sub_109B0(91);
        if (result != 0) FDPS_AT(i32, 0x69DA0) = 1;
    }
    return result;
}
int sub_3B610(void) {
    int result;
    if (sub_109B0(12) != 0) FDPS_AT(i32, 0x69DA0) = 2;
    result = sub_109B0(0);
    if (result != 0) FDPS_AT(i32, 0x69DA0) = 1;
    return result;
}
void sub_3B700(void) { sub_3A050(); }
void sub_3B760(void) { sub_3A050(); }
int sub_3B7C0(void) {
    int result = sub_109B0(0);
    if (result != 0) FDPS_AT(i32, 0x69DA0) = 1;
    return result;
}

static int call_3ABF0(void), call_3B140(void), call_3B700(void), call_3B760(void);
/* funcs_12A48[30] @0x6028C — scene event-tick callbacks. Entries 0..17
 * are funcs_12A33 (declared in fdps_orig.h); 18..29 below. */
int funcs_12A48(int scene) {
    static int (*const table[30])(void) = {
        sub_3A120, sub_3A1C0, sub_3A220, sub_3A2D0, sub_3A340, sub_3A3B0,
        sub_3A420, sub_3A480, sub_3A5B0, sub_3A630, sub_3A710, sub_3A780,
        sub_3A7E0, sub_3A840, sub_3A8A0, sub_3AA20, sub_3AA80, call_3AAF0,
        call_3ABF0, sub_3AEC0, call_3AF80, sub_3AFE0, sub_3B050, call_3B140,
        sub_3B420, sub_3B4D0, sub_3B610, call_3B700, call_3B760, sub_3B7C0
    };
    if (scene < 0 || scene >= 30) return 0;
    return table[scene]();
}
/* wrappers turning void callbacks into int for the shared table */
static int call_3ABF0(void) { sub_3ABF0(); return 0; }
static int call_3B140(void) { sub_3B140(); return 0; }
static int call_3B700(void) { sub_3B700(); return 0; }
static int call_3B760(void) { sub_3B760(); return 0; }

/* ===================================================================== */
/* sub_15CF0 @0x15CF0 — interaction selector (walk/talk/item/equip).
 * Full state machine, source: ../analysis/decomp/015CF0.c verbatim. */
int sub_15CF0(int a1, intptr_t a2, int *a3, int a4) {
    int i, v8, v10, v11, v12, v13, v15, v16, v17, v18, v19, v20, v21, v22, v23 = -1;
    u8 *v14;
    u8 v9[32];
    for (;;) {
        /* LABEL: outer */
        for (;;) {
            /* innermost */
            *a3 = 0;
            FDPS_AT(i32, 0x69CEC) = 0;
            v11 = sub_25110(a1, 0);
            if (v11 == -1) {
                *a3 = 1;
            } else {
                v12 = sub_251D0(a1, v11);
                intptr_t v13p = res_p((u32)sub_18B30(v12));
                v16 = *(u8 *)(v13p + 11);
                v17 = *(u8 *)(v13p + 12);
                if (sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                              0, v17, v16, 0) == 0)
                    *a3 = 1;
                sub_10B20();
            }
            if (sub_25210(a1) == 0) a3[2] = 1;
            if (sub_27810(a1, 0) == 0) a3[1] = 1;
            intptr_t v15p = (intptr_t)sub_2CFA0(a1);
            if (FDPS_AT(u8, v15p + 39) != 0) a3[1] = 1;
            for (i = 0; i < 4; ++i) { if (a3[i] == 0) break; }
            v8 = (i >= 4) ? -1 : i;
            v21 = v8;
            sub_16120(a2, (intptr_t)a3, v8);
            v10 = sub_161F0(0, a2, a3, &v21);
            sub_161A0(a2, (intptr_t)a3, v21);
            sub_2BC40();
            if (v10 == -1) return v23;
            if (v21 != 0) break;
            v18 = FDPS_AT(i32, 0x69CD4);
            v19 = FDPS_AT(i32, 0x69CCC);
            v14 = (u8 *)malloc(100);
            v12 = sub_11E50(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24,
                            (intptr_t)v14, v17, v16, 0);
            FDPS_AT(i32, 0x69CD0) = 1;
            v10 = sub_2B280(0, v12, v14);
            sub_10B20();
            free(v14); sub_56523(0);
            if (v10 != -1) {
                v20 = sub_2D830();
                sub_1C2B0(a1, v20);
                sub_18D50(a1, v20);
                v22 = sub_26150((intptr_t)v9);
                sub_1D690(); /* Hex-Rays shows arg; asm: no push */
                FDPS_AT(i32, 0x69CEC) = 15 * FDPS_AT(i32, 0x69CEC) / 10;
                sub_1DD00(a1);
                sub_1D960(a1, v22, v9);
                sub_56523(sub_119B0(a1));
                return 1;
            }
            sub_2D550(v18, v19);
        }
        if (v21 != 1) break;
        v10 = sub_27BF0(a1);
        if (v10 != -1) { sub_119B0(a1); FDPS_AT(u8, 0x60159) = 1; return 1; }
    }
    if (v21 != 2) {
        /* fall to epilogue */
    } else {
        v10 = sub_25280(a1);
        if (v10 == 2) v23 = 1;
        else if (v10 != -1) { FDPS_AT(i32, 0x69CEC) = 0; return 1; }
    }
    if (a4 == 0) sub_120D0(a1);
    sub_184E0(a1);
    sub_119B0(a1);
    return 1;
}

/* ===================================================================== */
/* sub_1E3C0 @0x1E3C0 — event wrap-up: advance ENY/PLY phases.
 * Source: ../analysis/decomp/01E3C0.c verbatim. */
int sub_1E3C0(void) {
    int result = 0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v13, v14,
        v15, v16, v18, v19, v20, v21, i, j;
    char v22 = 0;
    FDPS_AT(u8, 0x60159) = 0;
    intptr_t scratch = (intptr_t)malloc(86400);
    sub_2BCF0((intptr_t)scratch);
    for (i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
        intptr_t v7p = (intptr_t)sub_2CFA0(i);
        v18 = FDPS_AT(i16, v7p + 64);
        v11 = FDPS_AT(i16, v7p + 66);
        if (FDPS_AT(u8, v7p + 6) == 2 &&
            (FDPS_AT(u8, v7p + 5) & 0x81) == 0 &&
            FDPS_AT(u8, v7p + 37) == 0 && FDPS_AT(u8, v7p + 38) == 0 &&
            v18 != v11) {
            v19 = v11 / 5 + v18;
            if (v19 > v11) v19 = FDPS_AT(i16, v7p + 66);
            FDPS_AT(i16, v7p + 64) = (i16)v19;
            sub_1EDE0((intptr_t)scratch, i, 65280, 3);
            v22 = 1;
        }
    }
    while ((fdps_platform_inp(986) & 8) == 0) ;
    while ((fdps_platform_inp(986) & 8) != 0) ;
    sub_2F080(scratch + 8664, 360, 656644, 320, 312, 192);
    if (v22 != 0) sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61598)); /* aRestWav_0 */
    j___delay(40);
    free((void *)scratch);
    sub_2BC40();
    sub_2DE50(1);
    result = sub_1FA00(1);
    if (FDPS_AT(i32, 0x69DA0) == 0) {
        result = sub_12B20();
        if (FDPS_AT(i32, 0x69DA0) == 0) {
            v1 = sub_1EAD0((intptr_t)FDPS_PTR(char, A_ENYPHASE_SAF));
            sub_2D8E0(); /* arg v1 discarded per asm */
            sub_2DE50(0);
            result = sub_1FA00(0);
            if (FDPS_AT(i32, 0x69DA0) == 0) {
                sub_30A30(FDPS_AT(i32, 0x69CF4), 1);
                result = sub_12960();
                if (FDPS_AT(i32, 0x69DA0) == 0) {
                    ++FDPS_AT(i32, 0x69CE8);
                    v2 = sub_1EAD0((intptr_t)FDPS_PTR(char, A_PLYPHASE_SAF));
                    FDPS_AT(i32, 0x69CD0) = 0;
                    sub_2D8E0(); /* arg v2 discarded per asm */
                    sub_30A30(FDPS_AT(i32, 0x69CF4), 0);
                    sub_2DE50(2);
                    sub_1FA00(2);
                    v13 = sub_34290(4, 166);
                    if (v13 == -1) v13 = sub_34290(4, 167);
                    if (v13 != -1) {
                        u8 *v8p = (u8 *)sub_2CFA0(4);
                        if ((FDPS_AT(u8, v8p + 2 * v13 + 10) & 0x40) != 0 &&
                            FDPS_AT(u8, v8p + 5) == 0 &&
                            FDPS_AT(i16, v8p + 68) != FDPS_AT(i16, v8p + 70)) {
                            v14 = sub_27570(4, 15);
                            sub_2D7E0(4);
                            v3 = sub_1F4E0(v14, 13, 4);
                            sub_1F310(); /* arg discarded per asm */
                        }
                    }
                    v15 = sub_34290(8, 177);
                    if (v15 != -1) {
                        u8 *v9p = (u8 *)sub_2CFA0(8);
                        if ((FDPS_AT(u8, v9p + 2 * v15 + 10) & 0x40) != 0 &&
                            FDPS_AT(u8, v9p + 5) == 0 &&
                            FDPS_AT(i16, v9p + 68) != FDPS_AT(i16, v9p + 70)) {
                            v16 = sub_27570(8, 15);
                            sub_2D7E0(8);
                            v4 = sub_1F4E0(v16, 13, 8);
                            sub_1F310(); /* arg discarded per asm */
                        }
                    }
                    for (j = 0; j < FDPS_AT(i32, A_MAN_COUNT); ++j) {
                        u8 *v10p = (u8 *)sub_2CFA0(j);
                        if (sub_34290(j, 179) != -1 &&
                            FDPS_AT(u8, v10p + 5) == 0 &&
                            FDPS_AT(i16, v10p + 68) != FDPS_AT(i16, v10p + 70)) {
                            v20 = sub_27570(j, 15);
                            sub_2D7E0(j);
                            v5 = sub_1F4E0(v20, 13, j);
                            sub_1F310(); /* arg discarded per asm */
                        }
                    }
                    FDPS_AT(i32, 0x69CD0) = 1;
                    v6 = sub_109B0(0);
                    if (v6 == 0) v6 = sub_2D7E0(0);
                    result = sub_56523(v6);
                    FDPS_AT(u8, 0x60159) = 1;
                }
            }
        }
    }
    return result;
}

/* ===================================================================== */
/* sub_15460 @0x15460 — full NPC dialogue interaction.
 * Source: ../analysis/decomp/015460.c verbatim. */
int sub_15460(int a1) {
    int v1, v2, v12, v15, v16, v17, v18, v19, v20, v21 = 0;
    int vdir[4] = {3, FDPS_AT(i32, 0x14710 + 4), FDPS_AT(i32, 0x14710 + 8),
                   FDPS_AT(i32, 0x14710 + 12)};
    int vflags[4] = {0, FDPS_AT(i32, 0x14720 + 4), FDPS_AT(i32, 0x14720 + 8),
                     FDPS_AT(i32, 0x14720 + 12)};
    u8 *v13, *v14;
    v14 = FDPS_PTR(u8, sub_2CFA0(a1));
    v19 = v14[59];
    v13 = (u8 *)malloc(v19 ? v19 : 1);
    v20 = v14[32];
    FDPS_AT(i32, 0x6015C) = 20;
    while (v21 == 0) {
        sub_2DD20(vdir[0]);
        v14 = FDPS_PTR(u8, sub_2CFA0(a1));
        FDPS_AT(i32, 0x69D90) = 255;
        v12 = sub_18B60(v20 + 1);
        u8 *terr_tbl = (u8 *)res_p((u32)v12);
        sub_10B90(1);
        v16 = FDPS_AT(i32, 0x69CD4) / 24;
        v17 = FDPS_AT(i32, 0x69CCC) / 24;
        sub_10DE0(terr_tbl, v16, v17, v19);
        sub_118F0(a1, 1);
        v15 = sub_2B280(4, 0, NULL);
        sub_10B20();
        if (v15 == -1) {
            sub_2D550(24 * v16, 24 * v17);
            v21 = 1;
        } else {
            FDPS_AT(u8, 0x60159) = 0;
            sub_10B90(1);
            sub_10DE0(terr_tbl, v16, v17, v19);
            v18 = sub_11460(v16, v17, v13,
                            FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24, 0);
            sub_10B20();
            FDPS_AT(i32, 0x69CD0) = 0;
            v1 = sub_2D550(24 * v16, 24 * v17);
            if (v18 != 0 && v18 != -1) {
                v2 = v14[8];
                if (v2 != 7) { v2 = v14[8]; if (v2 != 3) vflags[1] = 1; }
                sub_56523(v2);
                sub_2D060(a1, (intptr_t)v13, v18);
                FDPS_AT(u8, 0x60159) = 1;
                v15 = sub_15CF0(a1, (intptr_t)vdir, vflags, 1);
                if (v15 != -1 || FDPS_AT(i32, 0x60004) != 0) {
                    sub_119B0(a1);
                    sub_2DDC0(*v14, v14[1], 1);
                    v21 = 1;
                } else {
                    v14 = FDPS_PTR(u8, FDPS_AT(u32, A_MAN_DATA) + 80 * a1);
                    *v14 = (u8)v16;
                    v14[1] = (u8)v17;
                    FDPS_AT(i32, 0x69CD0) = 1;
                    sub_2D550(24 * v16, 24 * v17);
                }
                FDPS_AT(u8, 0x60159) = 1;
            } else if (v18 == 0) {
                vflags[1] = 0;
                sub_56523(v1);
                FDPS_AT(u8, 0x60159) = 1;
                v15 = sub_15CF0(a1, (intptr_t)vdir, vflags, 0);
                if (v15 == -1) {
                    FDPS_AT(i32, 0x69CD0) = 1;
                    if (FDPS_AT(i32, 0x60004) != 0) {
                        sub_119B0(a1);
                        sub_2DDC0(*v14, v14[1], 1);
                        v21 = 1;
                    }
                } else {
                    sub_119B0(a1);
                    v21 = 1;
                }
                FDPS_AT(u8, 0x60159) = 1;
            }
        }
    }
    FDPS_AT(i32, 0x69CD0) = 1;
    free(v13);
    if (FDPS_AT(i32, 0x69D90) != 255)
        funcs_12A33(FDPS_AT(i32, 0x69D90), a1);
    return funcs_12A48(FDPS_AT(i32, 0x69CF4));
}

/* ===================================================================== */
/* sub_1FA00 @0x1FA00 — per-phase unit position/timer updates.
 * Source: ../analysis/decomp/01FA00.c verbatim. */
int sub_1FA00_impl(int a1) {
    int result = 0, k, v3, v4, v5, v6, i, j;
    u8 v9[4];
    for (i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
        v3 = sub_2CFA0(i);
        if (FDPS_AT(u8, v3 + 37) != 0 &&
            FDPS_AT(u8, v3 + 6) == (u8)a1 && (FDPS_AT(u8, v3 + 5) & 1) == 0) {
            v5 = FDPS_AT(i16, v3 + 64);
            FDPS_AT(i32, 0x64038) = FDPS_AT(i16, v3 + 66) / 10;
            v6 = v5 - FDPS_AT(i32, 0x64038);
            if (v6 < 0) v6 = 0;
            FDPS_AT(i16, v3 + 64) = (i16)v6;
            FDPS_AT(i32, 0x69CD0) = 0;
            sub_2D7E0(i);
            v9[0] = (u8)i;
            sub_26DD0(1, (intptr_t)v9, (const char *)FDPS_PTR(char, 0x617DC));
            sub_1F4E0(FDPS_AT(i32, 0x64038), 0, i);
            sub_1F310();
            FDPS_AT(i32, 0x69CD0) = 1;
        }
    }
    sub_1D690();
    (void)funcs_12A48(FDPS_AT(i32, 0x69CF4));
    for (j = 0; ; ++j) {
        result = j;
        if (j >= FDPS_AT(i32, A_MAN_COUNT)) break;
        v4 = sub_2CFA0(j);
        for (k = 0; k < 6; ++k) {
            if (FDPS_AT(u8, v4 + 6) == (u8)a1 &&
                (FDPS_AT(u8, v4 + 5) & 1) == 0 &&
                FDPS_AT(u8, v4 + 34 + k) != 0 &&
                --FDPS_AT(u8, v4 + 34 + k) == 0) {
                FDPS_AT(i32, 0x69CD0) = 0;
                sub_24D40(j);
            }
        }
    }
    return result;
}
int sub_1FA00(int a1) { return sub_1FA00_impl(a1); } /* resolves extern callers */

/* ===================================================================== */
/* sub_16A90 @0x16A90 — actor portrait/approach interaction.
 * Source: ../analysis/decomp/016A90.c verbatim. */
int sub_16A90(int a1) {
    u8 v4[40];
    int result = 0, v2, v3, i, v10, v11;
    intptr_t v5 = (intptr_t)sub_2CFA0(a1);
    if (FDPS_AT(u8, v5 + 7) < 0x24u || (result = FDPS_AT(u8, v5 + 7)) > 0x27u) {
        v5 = (intptr_t)sub_16830();
        FDPS_AT(u8, 0x63FB8) = FDPS_AT(u8, 0x60159);
        FDPS_AT(u8, 0x60159) = 0;
        if (FDPS_AT(u8, 0x60070) == 0) sub_2BC40();
        sub_2A1C0((intptr_t)FDPS_PTR(char, A_OPWIN1_WAV));
        intptr_t v6m = (intptr_t)malloc(64000);
        memmove((void *)v6m, FDPS_PTR(void, FDPS_VGA_BASE), 64000);
        intptr_t v8m = (intptr_t)malloc(22499);
        sub_2F080(v5 + 15192, 320, v8m, 151, 151, 149);
        sub_162F0(a1, v5);
        sub_24E70(a1, 0xFFFFFFFFu, v5 + 15192, 320);
        intptr_t v7p = (intptr_t)sub_2CFA0(a1);
        v10 = FDPS_AT(u8, v7p + 2);
        for (i = 0; i < 9; ++i) sub_16E70(v6m, v5, i);
        sub_170B0(1, v5, v10, 1);
        v2 = sub_27810(a1, (intptr_t)v4);
        v11 = v2;
        if (v2 != 0) {
            for (i = 2; i < 12; i += 2) {
                sub_2FBD0(v5 + 15192, 320, 670552, 320, 151, 149, i, i);
                while ((fdps_platform_inp(986) & 8) == 0) ;
                while ((fdps_platform_inp(986) & 8) != 0) ;
            }
            sub_2F080(v8m, 151, v5 + 15192, 320, 151, 149);
            sub_276C0(a1, 0, -1, v5 + 15192, 320);
            for (i = 11; i >= 1; i -= 2) {
                sub_2FBD0(v5 + 15192, 320, 670552, 320, 151, 149, i, i);
                while ((fdps_platform_inp(986) & 8) == 0) ;
                while ((fdps_platform_inp(986) & 8) != 0) ;
            }
            sub_278B0(v5, v8m, a1, 0, -1);
            if (v11 > 8) {
                sub_276C0(a1, 8, -1, v8m, 151);
                for (i = 1; i < 16; i += 2) {
                    sub_2FFC0(v8m, 151, v5 + 15192, 320, 670552, 320,
                              151, 149, (intptr_t)FDPS_PTR(void, 0x653F0),
                              (intptr_t)FDPS_PTR(void, 0x643F0), i);
                    while ((fdps_platform_inp(986) & 8) == 0) ;
                    while ((fdps_platform_inp(986) & 8) != 0) ;
                }
                sub_2F080(v8m, 151, v5 + 15192, 320, 151, 149);
                sub_278B0(v5, v8m, a1, 8, -1);
            }
        }
        sub_168D0(v5, v6m);
        free((void *)v5);
        free((void *)v6m);
        free((void *)v8m);
        v3 = 0; /* original: v3 = free(v8), result flows to sub_56523 */
        return sub_56523(v3);
    }
    return result;
}
