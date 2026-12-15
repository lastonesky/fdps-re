/* RECONSTRUCTED structure (exact control flow; heavy-effect callees stubbed)
 * source: ../analysis/decomp/01FF30.c (sub_1FF30 @0x1FF30-0x2039E, 75 callers)
 *
 * Token stream control codes (u16): -1 end, -2 newline, -3 full-screen
 * cutscene, -4/-5 recursive dialogue, -6 decimal number, -17/-18 speaker
 * portrait. All other values are glyph indices passed to sub_1FD50. */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

intptr_t sub_1FF30(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7) {
    char v12[12];
    int v13 = 0;
    int v14, v15, v17 = FDPS_AT(i32, 0x6404F), v18, v19 = 0;
    intptr_t v20 = a3;
    u8 *v21 = NULL;
    intptr_t v21_out = 0;
    intptr_t v22; int v23;
    i16 *v24 = (i16 *)((intptr_t)(unsigned short)*(i16 *)(a1 + 2 * a2) + a1);

    while (*v24 != -1) {
        int v7 = *v24;
        v14 = v7;
        if (v7 == -2) {
            v20 = ++v13 * v17 * a4 + a3;
            ++v24;
        } else {
            switch (v14) {
                case -3:
                    (void)sub_56523(v7);
                    (void)sub_203A0(1, 100);
                    v22 = (intptr_t)malloc(86400);
                    if (FDPS_AT(u8, 0x60070) != 0) {
                        sub_2F080((intptr_t)VGA_P(656644), 320, v22 + 8664, 360, 312, 192);
                        sub_2D930((intptr_t)FDPS_AT(u32, 0x69D84), 0, v22, 360, 24, 141, 0, 0);
                    } else {
                        sub_2BCF0(v22);
                        sub_2D930((intptr_t)FDPS_AT(u32, 0x643B4), 0, v22, 360, 29, 140, 0, 0);
                    }
                    {
                        void *face = PTR_LOAD(0x60120);
                        if (face) sub_5664B((intptr_t)face, v22 + 39632, 125, 100, 360, 0, 0);
                    }
                    while ((fdps_platform_inp(986) & 8) == 0)
                        ;
                    while ((fdps_platform_inp(986) & 8) != 0)
                        ;
                    sub_2F080(v22 + 8664, 360, (intptr_t)VGA_P(656644), 320, 312, 192);
                    free((void *)v22);
                    v13 = 0;
                    a3 = FDPS_AT(u8, 0x60070) != 0 ? 697300 : 697418;
                    v20 = a3;
                    ++v24;
                    break;
                case -4:
                    v20 = sub_1FF30(res_p(FDPS_AT(u32, 0x643D0)), FDPS_AT(i32, 0x64030),
                                    v20, a4, 208, 0, 109);
                    ++v24;
                    break;
                case -5:
                    v20 = sub_1FF30(res_p(FDPS_AT(u32, 0x643D0)), FDPS_AT(i32, 0x64034),
                                    v20, a4, 208, 0, 109);
                    ++v24;
                    break;
                case -6:
                    sprintf(v12, "%d", FDPS_AT(i32, 0x64038));
                    v23 = (u8)strlen(v12);
                    for (int i = 0; v23 > i; ++i) {
                        sub_1FD50(v20, a4, res_p(FDPS_AT(u32, 0x643D4)),
                                  (unsigned char)v12[i] - 48, a5, a6, a7);
                        v20 += 16;
                    }
                    ++v24;
                    break;
                case -17:
                    if (v19 != 0) { (void)sub_203A0(1, 100); sub_207F0(0); }
                    v15 = v24[1];
                    v18 = sub_2D9B0(v15, &v21_out);
                    /* PLATFORM-PATCH: sub_2D9B0 outputs a linear record address. */
                    v21 = v21_out ? FDPS_PTR(u8, v21_out) : NULL;
                    if (v21 != NULL) v15 = v21[7];
                    if (v18 == -1) sub_20A40(-1, 0, v15);
                    else sub_20A40(*v21, v21[1], v15);
                    v13 = 0; a3 = 697418; v20 = 697418;
                    v24 += 2; v19 = 1;
                    break;
                case -18:
                    if (v19 != 0) { (void)sub_203A0(1, 100); sub_207F0(0); }
                    v18 = v24[1];
                    v21 = FDPS_PTR(u8, sub_2CFA0(v18));
                    v15 = v21[7];
                    sub_20A40(*v21, v21[1], v15);
                    v13 = 0; a3 = 697418; v20 = 697418;
                    v24 += 2; v19 = 1;
                    break;
                default:
                    sub_1FD50(v20, a4, res_p(FDPS_AT(u32, 0x643D4)), v14, a5, a6, a7);
                    v20 += FDPS_AT(i32, 0x6404B);
                    ++v24;
                    break;
            }
        }
    }
    if (v19 != 0) { (void)sub_203A0(1, 100); sub_207F0(0); }
    return v20;
}
