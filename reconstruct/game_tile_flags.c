/* RECONSTRUCTED (exact) — map tile visibility flag helpers
 * source: ../analysis/decomp/010B90.c, 010C30.c
 *
 * IDA signatures (verified):
 *   int __cdecl sub_10B90(int)
 *   _BYTE *__cdecl sub_10C30(int, int)
 *
 * sub_10B90 walks the 80-byte man-data records and marks passability for
 * player (a1=0) or NPC (a1!=0) units.  sub_10C30 sets the 0x80 adjacency /
 * 0x40 centre bits in the tile-attribute grid at dword_60144.
 */
#include "fdps_orig.h"

/* RECONSTRUCTED (exact) — sub_10C30 @0x10C30 */
u8 *sub_10C30(int a1, int a2) {
    u8 *result = NULL;
    u32 base = FDPS_AT(u32, 0x60144);
    if (base != 0) {
        int v7 = FDPS_AT(i16, base);
        int v8 = FDPS_AT(i16, base + 2);
        if (a1 != 0)
            *FDPS_PTR(u8, base + 2 * (a1 - 1 + a2 * FDPS_AT(i16, base)) + 4) |= 0x80;
        if (a2 != 0)
            *FDPS_PTR(u8, base + 2 * (a1 + (a2 - 1) * FDPS_AT(i16, base)) + 4) |= 0x80;
        if (v7 - 1 > a1)
            *FDPS_PTR(u8, base + 2 * (a1 + 1 + a2 * FDPS_AT(i16, base)) + 4) |= 0x80;
        if (v8 - 1 > a2)
            *FDPS_PTR(u8, base + 2 * (a1 + (a2 + 1) * FDPS_AT(i16, base)) + 4) |= 0x80;
        result = FDPS_PTR(u8, base + 2 * (a1 + v7 * a2) + 4);
        *result |= 0x40;
    }
    return result;
}

/* RECONSTRUCTED (exact) — sub_10B90 @0x10B90 */
int sub_10B90(int a1) {
    u32 base = FDPS_AT(u32, 0x69CD8);
    int result = 0;
    for (int i = 0; ; ++i) {
        result = i;
        if (i >= FDPS_AT(i32, 0x60150)) break;
        u8 *v3 = FDPS_PTR(u8, base + 80 * i);
        if ((v3[5] & 1) == 0 &&
            ((a1 == 0 && v3[6] != 0) || (a1 != 0 && v3[6] == 0)))
            sub_10C30(*v3, v3[1]);
    }
    return result;
}
