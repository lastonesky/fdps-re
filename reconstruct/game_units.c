/* RECONSTRUCTED (exact) — unit-record helpers, Stage 1/2
 * source: ../analysis/decomp/0251D0.c, 025C90.c, 026150.c, 02D7E0.c,
 *         029050.c, 0293D0.c, 028280.c, 02CFD0.c
 */

#include "fdps_orig.h"
#include <stdlib.h>
#include <string.h>

#define __CFSHL__(x, n) (((x) >> (32 - (n))) & 1)

int sub_251D0(int a1, int a2) {
    /* PLATFORM-PATCH: sub_2CFA0 returns a linear address; map it into the
     * loaded segment image (was previously cast directly -> invalid pointer). */
    u8 *p = FDPS_PTR(u8, sub_2CFA0(a1));
    return *(p + 2 * a2 + 11);
}

int sub_25C90(int a1, int a2) {
    /* PLATFORM-PATCH: sub_2CFA0 returns a linear address; map for access.
     * Return value stays linear (project convention for record addresses). */
    intptr_t v3 = sub_2CFA0(a1);
    u8 *p = FDPS_PTR(u8, v3);
    memmove(p + 2 * a2 + 10, p + 2 * a2 + 12, 2 * (7 - a2));
    *(u8 *)(p + 24) = 0x80;
    return (int)v3;
}

int sub_26150(intptr_t a1) {
    int i, v3 = 0;
    for (i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
        u8 *v4 = FDPS_PTR(u8, sub_2CFA0(i));
        if ((*(v4 + 5) & 1) == 0 && *(v4 + 49) != 255
            && *(i16 *)(v4 + 64) <= 0)
            memmove((void *)(a1 + 3 * v3++), (const void *)(v4 + 49), 3);
    }
    return v3;
}

int sub_2D7E0(int a1) {
    u8 *p = FDPS_PTR(u8, FDPS_AT(u32, A_MAN_DATA) + 80 * a1);
    return sub_2D550(24 * p[0], 24 * p[1]);
}

int sub_29050(int a1) {
    u8 *v2 = FDPS_PTR(u8, sub_2CFA0(a1));
    return *(v2 + 32) == 25
        || (*(v2 + 32) >= 0x21u && *(v2 + 32) <= 0x22u)
        || (*(v2 + 32) >= 0x24u && *(v2 + 32) <= 0x26u)
        || (*(v2 + 7) >= 0x3Cu && *(v2 + 7) <= 0x44u);
}

intptr_t sub_293D0(intptr_t a1, const char *a2, int *a3) {
    *a3 = (int)sub_39940(a2, a1);
    if (*a3 == 0) {
        (void)sub_56510();
        exit(1);
    }
    return (intptr_t)a3;
}

int sub_28280(int a1, int a2) {
    int v3[2];
    intptr_t v4 = sub_2CFA0(a1);
    int v5 = (a2 - (__CFSHL__(a2 >> 31, 3) + 8 * (a2 >> 31))) >> 3;
    v3[0] = 134480385;
    v3[1] = FDPS_AT(i32, 0x27634);
    return *(FDPS_PTR(u8, v4 + v5 + 26)) |= *((u8 *)v3 + a2 % 8);
}

/* RECONSTRUCTED (exact) — sub_2D9B0 @0x2D9B0-0x2DA78
 * Find a unit by speaker id; returns its index, or -1. The second
 * lookup over dword_64108 exists only when a2 == NULL in the original. */
int sub_2D9B0(int a1, intptr_t *a2) {
    intptr_t v3 = (intptr_t)FDPS_AT(u32, A_MAN_DATA);
    int i, j;
    *a2 = 0;
    for (i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i) {
        if (*FDPS_PTR(u8, v3 + 8) == (u8)a1) {
            *a2 = v3;
            if (sub_109B0(i) == 0) return i;
        }
        v3 += 80;
    }
    if (a2 == NULL) {
        intptr_t v4 = (intptr_t)FDPS_AT(u32, 0x64108);
        for (j = 0; j < FDPS_AT(i32, 0x64114); ++j) {
            if (*FDPS_PTR(u8, v4 + 8) == (u8)a1)
                FDPS_AT(u32, 0) = (u32)v4; /* original: MEMORY[0] = v4 */
            v4 += 80;
        }
    }
    return -1;
}

int sub_2CFD0(intptr_t a1) {
    int result = 0, j;
    FDPS_AT(u8, 0x6014C) = 1;
    for (int i = 0; i < FDPS_AT(i32, A_MAN_COUNT); ++i)
        sub_2CB30(i, a1);
    FDPS_AT(u8, 0x6014C) = 0;
    for (j = 0; ; ++j) {
        result = j;
        if (j >= FDPS_AT(i32, A_MAN_COUNT)) break;
        sub_2CB30(j, a1);
    }
    return result;
}
