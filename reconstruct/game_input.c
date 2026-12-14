/* RECONSTRUCTED (exact) — screen blit + timing helpers, Stage 4
 * source: ../analysis/decomp/02F080.c (sub_2F080 @0x2F080-0x2F11D)
 *         ../analysis/decomp/0309C0.c (sub_309C0 @0x309C0-0x30A30)
 *         ../analysis/decomp/030960.c (sub_30960 @0x30960-0x309B1)
 */

#include "fdps_orig.h"
#include <string.h>

/* DE-GUEST: callers pass either a real malloc pointer (low 4 GiB) or a
 * guest linear address such as 0xA0000 (655360). Map the latter into the
 * emulated image before dereferencing. */
static intptr_t host_p(intptr_t v) {
    if (v > 0 && v < (intptr_t)FDPS_MEM_SIZE)
        return (intptr_t)FDPS_PTR(void, (u32)v);
    return v;
}

int sub_2F080(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6) {
    intptr_t v9 = a2 ? host_p(a1) : a1;  /* a1 is a fill byte when a2 == 0 */
    a3 = host_p(a3);
    int i;
    /* The whole blit is one frame update. Hold the VRAM lock across it so the
     * sokol render thread never scans out a half-copied frame (SAF effects and
     * map redraws both land here). */
    fdps_vram_begin();
    if (a2 != 0) {
        for (i = 0; ; ++i) {
            if (i >= a6) break;
            memmove((void *)a3, (const void *)v9, (size_t)a5);
            v9 += a2;
            a3 += a4;
        }
    } else {
        for (i = 0; ; ++i) {
            if (i >= a6) break;
            memset((void *)a3, (int)a1, (size_t)a5);
            a3 += a4;
        }
    }
    fdps_vram_end();
    return i;
}

int sub_3C458(void);

int sub_309C0(void) {
    int result = FDPS_AT(i32, 0x69D74);
    if (FDPS_AT(i32, 0x69D74) != FDPS_AT(i32, 0x69D64)) {
        if (++FDPS_AT(i32, 0x60170) == 75) {
            if (FDPS_AT(i32, 0x69D54) != -1 && FDPS_AT(u8, 0x60008) != 0
                && sub_3C458())
                sub_3C5CB(FDPS_AT(i32, 0x69D54) + 1);
            FDPS_AT(i32, 0x60170) = 0;
        }
        FDPS_AT(i32, 0x69D74) = FDPS_AT(i32, 0x69D64);
        return FDPS_AT(i32, 0x69D64);
    }
    return result;
}

int sub_30960(int a1) {
    if (FDPS_AT(u8, 0x60008) == 0) a1 = -1;
    FDPS_AT(i32, 0x69D54) = a1;
    if (a1 == -1) return sub_3C217();
    if (FDPS_AT(u8, 0x60008) != 0) return sub_3C5CB(FDPS_AT(i32, 0x69D54) + 1);
    return a1;
}

/* RECONSTRUCTED (exact) — sub_2D830 @0x2D830-0x2D8DF
 * Returns the index of the non-party unit at the camera cell, or -1. */
int sub_2D830(void) {
    u8 *v1 = FDPS_PTR(u8, FDPS_AT(u32, A_MAN_DATA));
    int i;
    for (i = 0; ; ++i) {
        if (i >= FDPS_AT(i32, A_MAN_COUNT)) return -1;
        if (FDPS_AT(i32, 0x69CD4) / 24 == *v1 &&
            FDPS_AT(i32, 0x69CCC) / 24 == v1[1] &&
            sub_109B0(i) == 0)
            break;
        v1 += 80;
    }
    return i;
}
