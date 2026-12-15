/* RECONSTRUCTED structure (callees still STUB)
 * source: ../analysis/decomp/01D960.c (sub_1D960 @0x1D960-0x1DCF8)
 *
 * The old host/fdps_game.c event VM used invented types 0..5 (including a
 * "money" event that does not exist here). The original reads 3-byte records:
 * byte+0 = kind, word+1 = parameter, and dispatches 0 / 1 / 2 / >=3 exactly
 * as below. Every call to an unreconstructed original aborts via fdps_stub. */

#include "fdps_orig.h"

void sub_1D960(int a1, int a2, u8 *a3) {
    u8 *v3;
    int v4, v5, v6, v7, v8, v9, v10;
    int i;
    int v12, v13, v14 = 0;
    intptr_t v15;

    if (a2 != 0) {
        v15 = sub_2CFA0(a1);
        sub_56523(v15);
        for (i = 0; i < a2; ++i) {
            v12 = *(i16 *)(a3 + 3 * i + 1);
            v3 = (u8 *)(3 * i + a3);
            v13 = (u8)*v3;
            if (*v3 != 0) {
                if (v13 == 1) {
                    if (FDPS_PTR(u8, v15)[6] != 2 || sub_109B0(a1) != 0)
                        return;
                    sub_20580(*(u8 *)(v15 + 7));
                    FDPS_AT(i32, 0x64038) = v12;
                    sub_1FF30((intptr_t)FDPS_AT(u32, 0x643D0), 489, 697418, 320, 208, 0, 109);
                    v10 = sub_203A0(1, 50);
                    sub_207F0(v10);
                    FDPS_AT(i32, 0x643B8) += FDPS_AT(i32, 0x64038);
                } else if (v13 == 2) {
                    /* Original: funcs_12A33[v12](a1) — event-condition callback
                     * table @0x6028C.  These callbacks read unit hidden-bits via
                     * sub_109B0 and set dword_69DA0 / draw the follow-up message.
                     * Leaving this as fdps_stub aborted every such plot event
                     * (parent leaves, prayer, walk-to/scene changes).  Wire it
                     * to the already reconstructed table implementation. */
                    funcs_12A33(v12, a1);
                } else if ((u8)*v3 >= 3u) {
                    if (v12 != 255 && v12 != -1)
                        sub_1FF30((intptr_t)FDPS_AT(u32, 0x60124), v12, 655360, 320, 208, 0, 109);
                    if (v13 == 4) {
                        FDPS_AT(i32, A_GAME_STATE) = 2;
                    } else if (v13 == 5) {
                        FDPS_AT(i32, A_GAME_STATE) = 1;
                    }
                }
            } else {
                if (FDPS_PTR(u8, v15)[6] != 2 || sub_109B0(a1) != 0)
                    return;
                FDPS_AT(i32, A_NAME_ENTRY_A) = v12 + 201;
                sub_20580(*(u8 *)(v15 + 7));
                sub_1FF30((intptr_t)FDPS_AT(u32, 0x643D0), 486, 697418, 320, 208, 0, 109);
                if (sub_25CF0(a1, (char)v12) == -1) {
                    v5 = sub_203A0(1, 30);
                    sub_207F0(v5);
                    j___delay(100);
                    sub_20580(*(u8 *)(v15 + 7));
                    v6 = sub_1FF30((intptr_t)FDPS_AT(u32, 0x643D0), 487, 697418, 320, 208, 0, 109);
                    v7 = sub_17980(v6);
                    if (v7 != 0) {
                        sub_207F0(v7);
                        sub_20580(*(u8 *)(v15 + 7));
                        sub_1FF30((intptr_t)FDPS_AT(u32, 0x643D0), 488, 697418, 320, 208, 0, 109);
                        v9 = sub_203A0(1, 50);
                        sub_207F0(v9);
                    } else {
                        sub_207F0(0);
                        v14 = 0;
                        if (sub_25990(a1, 0, &v14) == -1) {
                            j___delay(100);
                            sub_20580(*(u8 *)(v15 + 7));
                            sub_1FF30((intptr_t)FDPS_AT(u32, 0x643D0), 488, 697418, 320, 208, 0, 109);
                            v8 = sub_203A0(1, 50);
                            sub_207F0(v8);
                        } else {
                            sub_251D0(a1, v14);
                            sub_25C90(a1, v14);
                            sub_25CF0(a1, (char)v12);
                        }
                    }
                } else {
                    v4 = sub_203A0(1, 30);
                    sub_207F0(v4);
                }
            }
        }
        sub_56523(i);
    }
}
