/* RECONSTRUCTED (exact) — field/map sprite loading and battle-state reset
 * source: ../analysis/decomp/010B20.c, 023020.c, 024D40.c, 0227B0.c, 022720.c
 *
 * String constants and doubles resolved from FDPS.EXE.i64 via IDA MCP:
 *   aFieldVfs @0x600F8 "Field.vfs", aField1Vfs @0x60102 "Field1.vfs",
 *   aField2Vfs @0x6010D "Field2.vfs";
 *   dbl_61B1C / dbl_61B24 = 1.15.
 *
 * PLATFORM-PATCH: original flat pointers are intptr_t on the 64-bit host.
 */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* RECONSTRUCTED (exact) — sub_23020 @0x23020
 * Registers one CEL sprite sheet from an open file stream into the shared
 * sprite pool (dword_60138), returning its 0-based index. */
int sub_23020(int a1, intptr_t fp_arg) {
    FILE *fp = (FILE *)fp_arg;
    u32 v3[14];
    v3[13] = 10608;
    int v5 = 1440;
    fseek(fp, 15, SEEK_SET);
    u8 *buf = (u8 *)malloc(10608);
    if (fread(buf, 1, 10608, fp) != 10608) { free(buf); return -1; }
    for (int i = 0; i < 13; ++i)
        v3[i] = *(u32 *)(buf + 4 * (i + 12 * a1));
    int v4 = (int)(v3[12] - v3[0]);
    free(buf);

    /* PLATFORM-PATCH: the sprite pool pointer (dword_60138) is a 32-bit DOS
     * near pointer.  Stage the pool at a fixed emulated slot on the 64-bit
     * host; the slot is large enough for the ICON.CEL sheets. */
#define SPRITE_POOL_SLOT 0x30000u
    int count = FDPS_AT(i32, 0x69CF0);
    if (count != 0) {
        for (int i = 0; i < count; ++i)
            if (a1 == (int)FDPS_AT(u32, 0x64060 + 4 * i)) return i;
        FDPS_AT(u32, 0x64060 + 4 * count) = (u32)a1;
        u32 off = FDPS_AT(u32, 0x6411C);
        fseek(fp, (long)v3[0], SEEK_SET);
        fread(FDPS_PTR(void, SPRITE_POOL_SLOT + off), 1, (size_t)v4, fp);
        for (int i = 0; i < 12; ++i)
            *(u32 *)FDPS_PTR(void, SPRITE_POOL_SLOT + 4 * (i + 12 * count)) =
                (u32)(v3[i] - v3[0] + off);
        FDPS_AT(u32, 0x6411C) += (u32)v4;
        return FDPS_AT(i32, 0x69CF0)++;
    }
    FDPS_AT(u32, 0x64060) = (u32)a1;
    FDPS_AT(u32, 0x60138) = SPRITE_POOL_SLOT;
    fseek(fp, (long)v3[0], SEEK_SET);
    fread(FDPS_PTR(void, SPRITE_POOL_SLOT + v5), 1, (size_t)v4, fp);
    for (int i = 0; i < 12; ++i)
        *(u32 *)FDPS_PTR(void, SPRITE_POOL_SLOT + 4 * i) = v3[i] - v3[0] + v5;
    ++FDPS_AT(i32, 0x69CF0);
    FDPS_AT(u32, 0x6411C) = v5 + v4;
    return 0;
}

/* RECONSTRUCTED (exact) — sub_24D40 @0x24D40 */
int sub_24D40(int a1) {
    u32 v9 = FDPS_AT(u32, 0x653F0) + 80 * a1;
    u8 *u = FDPS_PTR(u8, v9);
    int v5 = *(i16 *)(u + 55);
    int v6 = *(i16 *)(u + 57);
    int v7 = *(i16 *)(u + 62);
    if (u[36] != 0) v7 += 15;
    int v8 = (i16)v7;
    for (int i = 0; i < 8; ++i) {
        if ((u[2 * i + 10] & 0x40) != 0) {
            u32 v10 = (u32)sub_18B30(u[2 * i + 11]);
            v5 += *(i16 *)FDPS_PTR(u8, v10 + 1);
            v6 += *(i16 *)FDPS_PTR(u8, v10 + 5);
            v8 += *(u16 *)FDPS_PTR(u8, v10 + 3);
            v7 += *(i16 *)FDPS_PTR(u8, v10 + 7);
        }
    }
    if (u[34] != 0) v5 = (int)((double)v5 * 1.15);
    if (u[35] != 0) v6 = (int)((double)v6 * 1.15);
    *(i16 *)(u + 72) = (i16)v5;
    *(i16 *)(u + 74) = (i16)v6;
    *(i16 *)(u + 76) = (i16)v8;
    *(i16 *)(u + 78) = (i16)v7;
    return v7;
}

/* RECONSTRUCTED (exact) — sub_227B0 @0x227B0 */
void sub_227B0(void) {
    int count = FDPS_AT(i32, 0x69CDC);
    for (int i = 0; i < count; ++i) {
        free(PTR_LOAD(0x69CB0 + 4 * i));
        free(PTR_LOAD(0x69C20 + 4 * i));
        free(PTR_LOAD(0x69C98 + 4 * i));
    }
    if (PTR_LOAD(0x60124) != NULL)
        free(PTR_LOAD(0x60124));

    char name[32];
    char vfs[16];
    snprintf(name, sizeof name, "fdetxt%02d.txt", FDPS_AT(i32, 0x69CF4) + 1);
    snprintf(vfs, sizeof vfs, "%s", FDPS_PTR(const char, 0x600F8));
    /* de-guest rule: these u32 cells hold POINTERS -> use typed accessors */
    PTR_STORE(0x60124, sub_2A110(vfs, name));

    if (PTR_LOAD(0x6013C) != NULL)
        free(PTR_LOAD(0x6013C));
    snprintf(name, sizeof name, "map%02d.dat", FDPS_AT(i32, 0x69CF4));
    PTR_STORE(0x6013C, sub_2A110(vfs, name));
    /* resource pointers from sub_2A110 are real pointers (low-4GiB mmap),
     * not linear addresses into fdps_orig_mem - use them directly */
    u8 *hdr = (u8 *)PTR_LOAD(0x6013C);
    FDPS_AT(i32, 0x64118) = hdr[1];
    FDPS_AT(i32, 0x6410C) = hdr[2];

    if (PTR_LOAD(0x60148) != NULL)
        free(PTR_LOAD(0x60148));
    snprintf(name, sizeof name, "M%02d.dtl", FDPS_AT(i32, 0x69CF4));
    char vfs1[16];
    snprintf(vfs1, sizeof vfs1, "%s", FDPS_PTR(const char, 0x60102));
    PTR_STORE(0x60148, sub_2A110(vfs1, name));

    snprintf(name, sizeof name, "dsc%02d.dat", FDPS_AT(i32, 0x69CF4));
    char vfs2[16];
    snprintf(vfs2, sizeof vfs2, "%s", FDPS_PTR(const char, 0x6010D));
    u32 *dsc = (u32 *)(void *)sub_2A110(vfs2, name);
    FDPS_AT(i32, 0x69CDC) = (int)dsc[0];
    for (int i = 0; i < FDPS_AT(i32, 0x69CDC); ++i) {
        int v8 = 8 * i + 1;
        FDPS_AT(u32, 0x69BF0 + 4 * i) = dsc[v8];
        FDPS_AT(u32, 0x69C08 + 4 * i) = dsc[v8 + 1];
        FDPS_AT(u32, 0x69C80 + 4 * i) = dsc[v8 + 2];
        FDPS_AT(u32, 0x69C68 + 4 * i) = dsc[v8 + 3];
        FDPS_AT(u32, 0x69C50 + 4 * i) = dsc[v8 + 4];
        FDPS_AT(u32, 0x69C38 + 4 * i) = dsc[v8 + 5];
        FDPS_AT(u8, 0x69CFE + i) = (u8)dsc[v8 + 6];
        FDPS_AT(u8, 0x69CF8 + i) = (u8)dsc[v8 + 7];
        snprintf(name, sizeof name, "m%02d%d.mpl", FDPS_AT(i32, 0x69CF4), i);
        PTR_STORE(0x69CB0 + 4 * i, sub_2A110(vfs1, name));
        snprintf(name, sizeof name, "m%02d%d.cel", FDPS_AT(i32, 0x69CF4), i);
        PTR_STORE(0x69C20 + 4 * i, sub_2A110(vfs1, name));
        snprintf(name, sizeof name, "attr%02d%d.dat", FDPS_AT(i32, 0x69CF4), i);
        PTR_STORE(0x69C98 + 4 * i, sub_2A110(vfs2, name));
    }
    free(dsc);
    /* PLATFORM-PATCH: dword_60144 is consumed as a LINEAR base (FDPS_PTR)
     * by all grid helpers. Reserve a linear slot, not a truncated 64-bit
     * malloc pointer (which would map to a bogus address). */
    u8 *mpl = (u8 *)PTR_LOAD(0x69CB0);
    int v7 = *(i16 *)(mpl + 7);
    int v5 = *(i16 *)(mpl + 9);
    (void)v5;
    FDPS_AT(u32, 0x60144) = 0x7A000;
    *(i16 *)FDPS_PTR(u8, 0x7A000) = (i16)v7;
    *(i16 *)FDPS_PTR(u8, 0x7A000 + 2) = (i16)v5;
    sub_10B20();
}

/* RECONSTRUCTED (exact) — sub_22720 @0x22720 */
int sub_22720(void) {
    FDPS_AT(i32, 0x69CD0) = 0;
    FDPS_AT(i32, 0x69DA0) = 0;
    /* FIX: the original calls sub_22BB0(dword_69CF4) here, which loads map
     * resources AND the unit table (sub_22BB0 internally calls sub_227B0).
     * Calling sub_227B0 directly skipped unit loading entirely - this is why
     * every field scene had an empty unit table and no sprites. */
    sub_22BB0(FDPS_AT(i32, 0x69CF4));
    memset(FDPS_PTR(void, 0x640D8), 0, 32);
    FDPS_AT(i32, 0x69CE4) = 0;
    FDPS_AT(i32, 0x69CE0) = 0;
    FDPS_AT(i32, 0x69CD4) = 0;
    FDPS_AT(i32, 0x69CCC) = 0;
    FDPS_AT(i32, 0x69CD0) = 1;
    FDPS_AT(i32, 0x69CE8) = 1;
    return sub_56523(0);
}
