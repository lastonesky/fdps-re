/* RECONSTRUCTED (exact) — resource teardown at shutdown
 * source: ../analysis/decomp/029410.c/.asm.txt  (sub_29410 @0x29410)
 *         ../analysis/decomp/056588.c/.asm.txt  (sub_56588 @0x56588)
 *
 * PLATFORM-PATCH: sub_56588 restored the original CS:IP interrupt vector via
 * DOS int 21h AX=2509.  On the host there is no DOS interrupt; the vector
 * words are left untouched and byte_70006 is set, as in the original.
 */

#include "fdps_orig.h"
#include <stdlib.h>

/* RECONSTRUCTED (exact except the interrupt) — sub_56588 @0x56588 */
int sub_56588(void) {
    /* original: push ds; mov edx,[70002]; mov ax,[70000]; mov ds,eax;
     *           mov eax,2509h; int 21h; pop ds */
    fdps_platform_int386x(0x2509,
        FDPS_PTR(void, 0x70002), FDPS_PTR(void, 0x70000), NULL);
    FDPS_AT(u8, 0x70006) = 0xFF;
    return 9481;
}

/* RECONSTRUCTED (exact) — sub_29410 @0x29410
 * Original Hex-Rays shows no arg, but the caller passes v5 (ignored). */
int sub_29410(int a1) {
    (void)a1;
    static const int fixed[] = {
        0x64108, 0x643BC, 0x643AC, 0x643CC, 0x643E4, 0x643C8, 0x643E0,
        0x643C4, 0x643D8, 0x643DC, 0x643B0, 0x643D4, 0x643D0, 0x643A4,
        0x643B4, 0x643A8, 0x643A0, 0x643C0
    };
    for (unsigned k = 0; k < sizeof fixed / sizeof fixed[0]; ++k)
        free((void *)(intptr_t)FDPS_AT(u32, fixed[k]));

    static const int guarded[] = {
        0x60124, 0x60120, 0x60144, 0x60138, 0x6013C, 0x60148, 0x69CD8
    };
    for (unsigned k = 0; k < sizeof guarded / sizeof guarded[0]; ++k) {
        u32 p = FDPS_AT(u32, guarded[k]);
        if (p != 0) free((void *)(intptr_t)p);
    }

    int n = FDPS_AT(i32, 0x69CDC);
    for (int i = 0; i < n; ++i) {
        free((void *)(intptr_t)FDPS_AT(u32, 0x69CB0 + 4 * i));
        free((void *)(intptr_t)FDPS_AT(u32, 0x69C20 + 4 * i));
        free((void *)(intptr_t)FDPS_AT(u32, 0x69C98 + 4 * i));
    }
    (void)sub_18A10();
    return sub_56588();
}
