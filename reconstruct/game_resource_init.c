/* RECONSTRUCTED (exact) — load core DAT resources into VFS-index buffers
 * source: ../analysis/decomp/018920.c/.asm.txt  (sub_18920 @0x18920)
 *
 * String addresses recovered from FDPS.EXE.i64 via IDA MCP; see
 * ../analysis/generated/strings_060000.txt.  The original decomp uses string+N
 * notation to skip junk prefix bytes painted into the string table:
 *   0x6160c "Friaprda.dat"          0x61619 "|@PFriLevUp.dat" +3
 *   0x6162c "Item.dat"              0x61638 "EnemyDat.dat"
 *   0x61648 "ProMap.dat"            0x61654 "ProEqu.dat"
 *   0x6165f "IMagicDat.dat" +1      0x61670 "GetMgTab.dat"
 *   0x61680 "RankUp.dat"
 */

#include "fdps_orig.h"

int sub_18920(intptr_t a1) {
    sub_293D0(a1, FDPS_PTR(const char, 0x6160C), (int *)FDPS_PTR(void, 0x63FD8));
    sub_293D0(a1, FDPS_PTR(const char, 0x61619 + 3), (int *)FDPS_PTR(void, 0x63FEC));
    sub_293D0(a1, FDPS_PTR(const char, 0x6162C), (int *)FDPS_PTR(void, 0x63FE0));
    sub_293D0(a1, FDPS_PTR(const char, 0x61638), (int *)FDPS_PTR(void, 0x63FD4));
    sub_293D0(a1, FDPS_PTR(const char, 0x61648), (int *)FDPS_PTR(void, 0x63FD0));
    sub_293D0(a1, FDPS_PTR(const char, 0x61654), (int *)FDPS_PTR(void, 0x63FE4));
    sub_293D0(a1, FDPS_PTR(const char, 0x6165F + 1), (int *)FDPS_PTR(void, 0x63FF0));
    sub_293D0(a1, FDPS_PTR(const char, 0x61670), (int *)FDPS_PTR(void, 0x63FE8));
    return sub_293D0(a1, FDPS_PTR(const char, 0x61680), (int *)FDPS_PTR(void, 0x63FDC));
}
