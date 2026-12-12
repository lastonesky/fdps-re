/* RECONSTRUCTED (exact) — sub_20C30 @0x20C30-0x20E5D
 * source: ../analysis/decomp/020C30.c
 * IDA signature: int() (no args); 9-word effect context on the stack.
 *
 * Chapter-title introduction: loads CHAPTER.SAF / CHAPTER.PAL from
 * MISC.VFS, clears the VGA buffer, draws the title via sub_14140 (now
 * reconstructed), then fades the palette in and out via j___delay (now a
 * platform shim).  vsync polling uses fdps_platform_inp which returns the
 * deterministic "ready" bit on the host.
 */
#include "fdps_orig.h"
#include <stdlib.h>
#include <string.h>

int sub_20C30(void) {
    u32 v1[9];
    int v2, i, v4;

    v2 = (u32)sub_2A110("MISC.VFS", "CHAPTER.SAF");
    v4 = (u32)sub_2A110("MISC.VFS", "CHAPTER.PAL");
    memset(FDPS_PTR(void, 0xA0000), 0, 64000);
    v1[0] = (u32)(uintptr_t)malloc(86400);
    v1[1] = 368;
    v1[2] = 248;
    v1[7] = 0;
    v1[8] = 0;
    v1[3] = 24;
    v1[4] = 24;
    v1[6] = FDPS_AT(i32, 0x69CF4);
    v1[5] = v2;
    sub_22F10(FDPS_PTR(u8, FDPS_AT(u32, 0x643CC)), 0, 255, -64, -64, -64);
    sub_14140(v1, 0);
    /* FIX: third arg is a destination POINTER; naked 0xA0000 is wrong on 64-bit.
     * Compute base via the checked VGA seam (no arithmetic folded into uint32). */
    sub_2F080(v1[0] + 8856, 368, (intptr_t)VGA_P(FDPS_VGA_BASE), 320, 320, 200);
    for (i = 16; i >= 0; --i) {
        while ((fdps_platform_inp(986) & 8) == 0) ;
        sub_22F10((u8 *)(uintptr_t)v4, 0, 255, -4 * i, -4 * i, -4 * i);
        j___delay(80);
    }
    j___delay(1000);
    for (i = 1; i <= 16; ++i) {
        while ((fdps_platform_inp(986) & 8) == 0) ;
        sub_22F10((u8 *)(uintptr_t)v4, 0, 255, -4 * i, -4 * i, -4 * i);
        j___delay(80);
    }
    memset(FDPS_PTR(void, 0xA0000), 0, 64000);
    sub_22F10(FDPS_PTR(u8, FDPS_AT(u32, 0x643CC)), 0, 255, 0, 0, 0);
    free((void *)(uintptr_t)v2);
    free((void *)(uintptr_t)v4);
    free((void *)(uintptr_t)v1[0]);  /* original: return free(v1[0]) */
    return 0;
}
