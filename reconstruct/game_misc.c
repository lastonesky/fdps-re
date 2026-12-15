/* RECONSTRUCTED (exact) — self-contained leaf helpers
 * source: ../analysis/decomp/030330.c, 030520.c, 0305A0.c, 036A40.c,
 *         0396D0.c, 02F120.c, 030350.c, 0304D0.c, 030540.c, 044CB2.c
 */

#include "fdps_orig.h"
#include <stdlib.h>
#include <string.h>

int sub_3D622(void);

int sub_30330(void) { return sub_3D622(); }

int sub_30520(int a1) {
    (void)a1; /* original calls rand(a1) but ignores the value */
    ++FDPS_AT(i32, 0x69D64);
    return rand();
}

int sub_305A0(int a1) {
    FDPS_AT(i32, 0x69D58) = a1;
    return a1;
}

void sub_36A40(void) { FDPS_AT(i32, A_GAME_STATE) = 1; }

int sub_396D0(intptr_t a1) { return *(u8 *)(a1 + 7); }

/* 0x44CB2-0x44CBE: return dword_605F2 (battle outcome/state flag).
 * ASM: mov eax, dword_605F2; retn (the pushes/pops are compiler stack noise). */
int sub_44CB2(void) { return FDPS_AT(i32, 0x605F2); }

int sub_2F120(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6) {
    int result, i, j;
    for (i = 0; ; ++i) {
        result = i;
        if (i >= a6) break;
        for (j = 0; j < a5; ++j) {
            if (*(u8 *)(j + a1) != 0)
                *(u8 *)(j + a3) = *(u8 *)(j + a1);
        }
        a1 += a2;
        a3 += a4;
    }
    return result;
}

/* --- battle grid helpers (grid at dword_60144: [flags,dist] per cell) --- */
int sub_10B20(void) {
    int result = 0;
    if (FDPS_AT(u32, A_GRID) != 0) {
        u8 *v4 = FDPS_PTR(u8, FDPS_AT(u32, A_GRID) + 4);
        int v1 = *(i16 *)FDPS_PTR(u8, FDPS_AT(u32, A_GRID));
        int v2 = *(i16 *)FDPS_PTR(u8, FDPS_AT(u32, A_GRID) + 2);
        for (int i = 0; ; ++i) {
            result = v2 * v1;
            if (v2 * v1 <= i) break;
            *v4 &= 0x3Fu;
            v4[1] = -1;
            v4 += 2;
        }
    }
    return result;
}

intptr_t sub_10DA0(int a1, int a2) {
    intptr_t result = FDPS_AT(u32, A_GRID) +
        2 * (a1 + a2 * (u16)*(i16 *)FDPS_PTR(u8, FDPS_AT(u32, A_GRID))) + 4;
    /* result is a guest LINEAR address */
    FDPS_AT(u8, result) |= 0x80u;
    return result;
}

intptr_t sub_119B0(int a1) {
    intptr_t result = 80 * a1 + (intptr_t)FDPS_AT(u32, A_MAN_DATA);
    /* result is a guest LINEAR address; map before dereferencing */
    FDPS_PTR(u8, result)[5] |= 0x80u;
    return result;
}

/* --- CEL container helpers --- */
intptr_t sub_140E0(intptr_t a1, int a2) {
    if (*(u16 *)(a1 + 12) > (u16)a2 && a2 >= 0)
        return *(u32 *)(4 * a2 + *(u32 *)(a1 + 14) + a1) + a1;
    return 0;
}

int sub_144D0(intptr_t a1) {
    if (*(u8 *)a1 == 83 || *(u8 *)(a1 + 1) == 65 || *(u8 *)(a1 + 2) == 70)
        return *(u16 *)(a1 + 12);
    return 0;
}

int sub_160D0(intptr_t a1) {
    int i;
    for (i = 0; ; ++i) {
        if (i >= 4) return -1;
        if (*(u32 *)(a1 + 4 * i) == 0) break;
    }
    return i; /* loop index at break */
}

/* --- screen rectangle clear (framebuffer A000) --- */
int sub_2E370(int a1, int a2, int a3, int a4) {
    intptr_t v5 = 320 * a2 + 0xA0000 + a1;
    for (int i = 0; ; ++i) {
        if (a4 - 1 <= i) break;
        memset(FDPS_PTR(void, v5), a3, (size_t)(a4 - 1));
        v5 += 320;
    }
    return a4 - 1;
}

/* --- DAC fade to RGB planes (platform-patched ports) --- */
int sub_2EFD0(char a1, intptr_t a2, intptr_t a3, intptr_t a4, int a5) {
    int i;
    while ((fdps_platform_inp(986) & 8) == 0) ;
    fdps_dac_begin();
    for (i = 0; ; ++i) {
        if (i >= a5) break;
        fdps_platform_outp(968, (unsigned char)(a1 + i));
        fdps_platform_outp(969, *(u8 *)(i + a2));
        fdps_platform_outp(969, *(u8 *)(i + a3));
        fdps_platform_outp(969, *(u8 *)(i + a4));
    }
    fdps_dac_end();
    return i;
}

/* --- keyboard repeat detection --- */
int sub_178E0(void) {
    int v0;
    int v2 = *(u8 *)sub_56509();
    if (v2 == FDPS_AT(i32, 0x63FC4)) {
        v0 = FDPS_AT(i32, 0x63FC8);
        if (FDPS_AT(i32, 0x63FC8) == FDPS_AT(i32, 0x69D64)) {
            v2 = 255;
        } else {
            if (++FDPS_AT(i32, 0x60018) < 5 || FDPS_AT(i32, 0x60018) % 3 != 0)
                v2 = 255;
            v0 = FDPS_AT(i32, 0x69D64);
            FDPS_AT(i32, 0x63FC8) = FDPS_AT(i32, 0x69D64);
        }
    } else {
        FDPS_AT(i32, 0x60018) = 0;
        v0 = v2;
        FDPS_AT(i32, 0x63FC4) = v2;
    }
    sub_56523(v0);
    return v2;
}

/* --- resource management --- */
int sub_18A10(void) {
    static const int addrs[] = {0x63FD8, 0x63FEC, 0x63FD4, 0x63FD0,
                                0x63FE0, 0x63FE4, 0x63FF0, 0x63FE8, 0x63FDC};
    for (unsigned k = 0; k < sizeof addrs / sizeof addrs[0]; ++k)
        free((void *)(intptr_t)FDPS_AT(u32, addrs[k]));
    return 0;
}
