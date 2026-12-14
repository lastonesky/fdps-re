/* RECONSTRUCTED (verbatim) — funcs_12A33 condition callbacks
 * source: ../analysis/decomp/03A120.c .. 03AAF0.c
 *         table at original linear 0x6028C (18 entries, read from seg image)
 *
 * These are the conditions evaluated by sub_14AA0 / sub_1E3C0 after an
 * event sets dword_69D90. They set game_state (0/1/2) and sometimes draw a
 * message; all callee semantics are preserved. */

#include "fdps_orig.h"

#define dword_69DA0  FDPS_AT(i32, 0x69DA0)
#define dword_69CE8  FDPS_AT(i32, 0x69CE8)
#define dword_60124  FDPS_AT(u32, 0x60124)
#define byte_640E8   FDPS_AT(u8, 0x640E8)
#define byte_640E9   FDPS_AT(u8, 0x640E9)
#define A_VRAM       0xA0000u

/* Hex-Rays renders `return sub_3A050();` for a void callee; preserve the
 * observable call and supply the ignored int result on the host. */
static int call_3A050(void) { sub_3A050(); return 0; }

int sub_3A120(void) {
    sub_3A050();
    int result = sub_109B0(2);
    if (result != 0) {
        result = sub_1FF30((intptr_t)dword_60124, 15, A_VRAM, 320, 208, 0, 109);
        dword_69DA0 = 1;
    }
    return result;
}
int sub_3A1C0(void) { return call_3A050(); }
int sub_3A220(void) {
    int result = sub_109B0(0);
    if (result != 0) {
        dword_69DA0 = 1;
    } else {
        result = sub_109B0(4);
        if (result != 0) {
            result = sub_1FF30((intptr_t)dword_60124, 13, A_VRAM, 320, 208, 0, 109);
            dword_69DA0 = 2;
        }
    }
    return result;
}
static int party3(void) {
    sub_3A050();
    int result = sub_109B0(3);
    if (result != 0) dword_69DA0 = 1;
    return result;
}
int sub_3A2D0(void) { return party3(); }
int sub_3A340(void) { return party3(); }
int sub_3A3B0(void) { return party3(); }
int sub_3A420(void) { return call_3A050(); }
int sub_3A480(void) {
    if (sub_109B0(0) != 0) dword_69DA0 = 1;
    if (dword_69CE8 > 3 && sub_109B0(19) != 0) dword_69DA0 = 1;
    int result = sub_109B0(15);
    if (result != 0) {
        result = sub_109B0(16);
        if (result != 0) {
            result = sub_109B0(17);
            if (result != 0) {
                result = sub_109B0(18);
                if (result != 0) {
                    if (byte_640E9 != 0) {
                        result = sub_1FF30((intptr_t)dword_60124, 35, A_VRAM, 320, 208, 0, 109);
                        dword_69DA0 = 2;
                    } else {
                        dword_69DA0 = 1;
                        return sub_1FF30((intptr_t)dword_60124, 27, A_VRAM, 320, 208, 0, 109);
                    }
                }
            }
        }
    }
    return result;
}
int sub_3A5B0(void) {
    sub_3A050();
    int result = sub_109B0(6);
    if (result != 0 || (result = sub_109B0(7)) != 0) dword_69DA0 = 1;
    return result;
}
int sub_3A630(void) {
    int v2 = 0;
    for (int i = 0; i < 8; ++i) {
        u8 *u = FDPS_PTR(u8, (u32)sub_2CFA0(i));
        if (u[1] == 23 || sub_109B0(i) != 0) ++v2;
    }
    int result = sub_109B0(0);
    if (result != 0) {
        dword_69DA0 = 1;
    } else if (v2 == 8) {
        dword_69DA0 = 2;
    }
    return result;
}
int sub_3A710(void) {
    sub_3A050();
    int result = sub_109B0(8);
    if (result != 0) dword_69DA0 = 1;
    return result;
}
int sub_3A780(void) { return call_3A050(); }
int sub_3A7E0(void) { return call_3A050(); }
int sub_3A840(void) { return call_3A050(); }
int sub_3A8A0(void) {
    if (byte_640E8 == 0) return call_3A050();
    int result = 0;
    if (sub_109B0(4) != 0 || (result = sub_109B0(53)) != 0) {
        if (sub_109B0(4) != 0) {
            result = sub_1FF30((intptr_t)dword_60124, 22, A_VRAM, 320, 208, 0, 109);
        } else {
            sub_1FF30((intptr_t)dword_60124, 23, A_VRAM, 320, 208, 0, 109);
            result = sub_25210(4);
            if (result != 8) {
                sub_1FF30((intptr_t)dword_60124, 24, A_VRAM, 320, 208, 0, 109);
                result = sub_25CF0(4, 165);
            }
        }
        dword_69DA0 = 2;
    }
    return result;
}
int sub_3AA20(void) { return call_3A050(); }
int sub_3AA80(void) { return party3(); }
void sub_3AAF0(void) { sub_3A050(); }
static int call_3AAF0(void) { sub_3AAF0(); return 0; }

/* funcs_12A33: 18 adjacent u32 function pointers at 0x6028C in seg_060000.bin */
int funcs_12A33(int cond, int unit) {
    (void)unit;  /* original callbacks ignore the unit-id argument */
    static int (*const table[18])(void) = {
        sub_3A120, sub_3A1C0, sub_3A220, sub_3A2D0,
        sub_3A340, sub_3A3B0, sub_3A420, sub_3A480,
        sub_3A5B0, sub_3A630, sub_3A710, sub_3A780,
        sub_3A7E0, sub_3A840, sub_3A8A0, sub_3AA20,
        sub_3AA80, call_3AAF0
    };
    if (cond < 0 || cond >= 18) return 0;
    return table[cond]();
}
