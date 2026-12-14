/* RECONSTRUCTED (exact) — small leaf helpers, Stage 1
 * source: ../analysis/decomp/02AC20.c, 02AC50.c, 02AC80.c, 02ACB0.c,
 *         02D8E0.c, 023920.c, 018AA0.c, 018AD0.c, 018B00.c, 018B30.c,
 *         018B60.c, 018B90.c, 018BC0.c, 018BF0.c, 018C20.c,
 *         056509.c, 056510.c, 056523.c, 05652E.c
 *
 * All of these are pointer arithmetic, byte extraction or the keyboard ring
 * buffer. No device I/O is performed here. */

#include "fdps_orig.h"
#include <string.h>

/* --- 0x2AC20 / 0x2AC50 / 0x2AC80 / 0x2ACB0: byte helpers --- */
int sub_2AC20(int a1) { return BYTE2(a1); }
int sub_2AC50(i16 a1) { return HIBYTE(a1); }
int sub_2AC80(u8 a1)  { return a1; }
int sub_2ACB0(u8 a1, u8 a2, u8 a3) { return a3 | (a2 << 8) | (a1 << 16); }

/* --- 0x2D8E0: clear the 0x80 flag on every ManData record --- */
int sub_2D8E0(void) {
    int i;
    for (i = 0; ; ++i) {
        if (i >= FDPS_AT(i32, A_MAN_COUNT)) break;
        FDPS_PTR(u8, sub_2CFA0(i))[5] &= ~0x80u;
    }
    return i;
}

/* --- record-base helpers --- */
int sub_23920(int a1) { return 80 * a1 + FDPS_AT(i32, 0x64108); }
int sub_18AA0(int a1) { return 24 * a1 + FDPS_AT(i32, 0x63FD8); }
int sub_18AD0(int a1) { return 11 * a1 + FDPS_AT(i32, 0x63FEC); }
int sub_18B00(int a1) { return 10 * a1 + FDPS_AT(i32, 0x63FD4); }
int sub_18B30(int a1) { return 23 * a1 + FDPS_AT(i32, 0x63FE0); }
int sub_18B60(int a1) { return 10 * a1 + FDPS_AT(i32, 0x63FD0); }
int sub_18B90(int a1) { return  6 * a1 + FDPS_AT(i32, 0x63FE4); }
int sub_18BC0(int a1) { return  7 * a1 + FDPS_AT(i32, 0x63FF0); }
int sub_18BF0(int a1) { return 12 * a1 + FDPS_AT(i32, 0x63FE8); }
int sub_18C20(int a1) { return 12 * a1 + FDPS_AT(i32, 0x63FDC); }

/* --- keyboard ring buffer (0x70006 / 0x7000F / 0x70019 / 0x7001D) --- */
char *sub_56509(void) { return FDPS_PTR(char, 0x70006); }

int sub_56510(void) {
    int result;
    do
        result = FDPS_AT(i32, 0x70019);
    while (FDPS_AT(i32, 0x70019) == FDPS_AT(i32, 0x7001D));
    FDPS_AT(i32, 0x7001D) = FDPS_AT(i32, 0x70019);
    return result;
}

int sub_56523(int a1) {
    (void)a1; /* original callers pass an argument the callee ignores */
    FDPS_AT(i32, 0x7001D) = FDPS_AT(i32, 0x70019);
    return FDPS_AT(i32, 0x70019);
}

char sub_5652E(void) {
    char result = -1;
    if (getenv("FDPS_KEY_DEBUG") && FDPS_AT(i32, 0x70019) != FDPS_AT(i32, 0x7001D))
        fprintf(stderr, "sub_5652E: key=%d head=%d tail=%d\n",
                (int)(u8)FDPS_PTR(char, 0x7000F)[FDPS_AT(i32, 0x70019)],
                FDPS_AT(i32, 0x70019), FDPS_AT(i32, 0x7001D));
    if (FDPS_AT(i32, 0x70019) != FDPS_AT(i32, 0x7001D)) {
        result = FDPS_PTR(char, 0x7000F)[FDPS_AT(i32, 0x70019)++];
        if (FDPS_AT(i32, 0x70019) == 10)
            FDPS_AT(i32, 0x70019) = 0;
    }
    return result;
}
