/* RECONSTRUCTED (exact) — sub_2D550 @0x2D550-0x2D7DF
 * source: ../analysis/decomp/02D550.c, 02D550.asm.txt
 * Map scrolling: steps the camera (dword_69CD4/dword_69CCC) toward a target
 * tile in 24-pixel increments, clamping the view window and asking
 * sub_2BC40 to redraw whenever the window moves or a forced flag is set.
 */
#include "fdps_orig.h"
#include <stdlib.h>

int sub_2D550(int a1, int a2) {
    int result;
    int v3, v4, v5, v6, v7, v8, v9, v10, v11, i, v13, v14;

    v8 = 24 * *(i16 *)FDPS_PTR(u8, FDPS_AT(u32, 0x60144));
    v9 = 24 * *(i16 *)FDPS_PTR(u8, FDPS_AT(u32, 0x60144) + 2);
    v6 = a1 - FDPS_AT(i32, 0x69CD4);
    result = a2 - FDPS_AT(i32, 0x69CCC);
    v7 = result;
    if (a1 != FDPS_AT(i32, 0x69CD4) || v7 != 0) {
        v3 = abs(v6);
        v4 = abs(v7);
        if (v3 <= v4) {
            v10 = abs(v7) / 24;
            v13 = v7 / v10;
            v11 = v6;
        } else {
            v10 = abs(v6) / 24;
            v11 = v6 / v10;
            v13 = v7;
        }
        for (i = 0; ; ++i) {
            result = i;
            if (i >= v10) break;
            v14 = 0;
            v5 = abs(v6);
            if (v5 <= abs(v7)) {
                FDPS_AT(i32, 0x69CCC) += v13;
                FDPS_AT(i32, 0x69CD4) += v11 / v10;
                v11 = v11 % v10 + v6;
            } else {
                FDPS_AT(i32, 0x69CD4) += v11;
                FDPS_AT(i32, 0x69CCC) += v13 / v10;
                v13 = v13 % v10 + v7;
            }
            if (FDPS_AT(i32, 0x69CCC) - FDPS_AT(i32, 0x69CE0) > 144) {
                FDPS_AT(i32, 0x69CE0) = FDPS_AT(i32, 0x69CCC) - 144;
                if (FDPS_AT(i32, 0x69CCC) - 144 + 192 > v9)
                    FDPS_AT(i32, 0x69CE0) = v9 - 192;
                v14 = 1;
            }
            if (FDPS_AT(i32, 0x69CCC) - FDPS_AT(i32, 0x69CE0) < 24) {
                FDPS_AT(i32, 0x69CE0) = FDPS_AT(i32, 0x69CCC) - 24;
                if (FDPS_AT(i32, 0x69CCC) - 24 < 0)
                    FDPS_AT(i32, 0x69CE0) = 0;
                v14 = 1;
            }
            if (FDPS_AT(i32, 0x69CD4) - FDPS_AT(i32, 0x69CE4) > 216) {
                FDPS_AT(i32, 0x69CE4) = FDPS_AT(i32, 0x69CD4) - 216;
                if (FDPS_AT(i32, 0x69CD4) - 216 + 312 > v8)
                    FDPS_AT(i32, 0x69CE4) = v8 - 312;
                v14 = 1;
            }
            if (FDPS_AT(i32, 0x69CD4) - FDPS_AT(i32, 0x69CE4) < 24) {
                FDPS_AT(i32, 0x69CE4) = FDPS_AT(i32, 0x69CD4) - 24;
                if (FDPS_AT(i32, 0x69CD4) - 24 < 0)
                    FDPS_AT(i32, 0x69CE4) = 0;
                v14 = 1;
            }
            if (FDPS_AT(i32, 0x69CD0) != 0 || v14 == 1)
                sub_2BC40();
        }
    }
    return result;
}
