/* RECONSTRUCTED (exact)
 * source: ../analysis/decomp/025CF0.c (sub_25CF0 @0x25CF0-0x25D6B)
 * The first slot with bit 0x80 set is selected and the bit is cleared. */

#include "fdps_orig.h"

int sub_25CF0(int a1, char a2) {
    int v3 = sub_2CFA0(a1);
    int i;
    for (i = 0; ; ++i) {
        if (i >= 8) return -1;
        if ((FDPS_PTR(u8, v3)[2 * i + 10] & 0x80) != 0) break;
    }
    FDPS_PTR(u8, v3)[2 * i + 10] = 0;
    FDPS_PTR(u8, v3)[2 * i + 11] = (u8)a2;
    return 1;
}
