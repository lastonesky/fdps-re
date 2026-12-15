/* RECONSTRUCTED (exact) — batch-3 high-fanin skeleton, layer 0
 * source: ../analysis/decomp/0444FC.c, 044509.c, 03D7B4.c, 03D7B9.c, 03D3E6.c,
 *         039A60.c, 02DA80.c, 039BE0.c, 022BB0.c, 02E840.c
 * Every expression, constant and branch is copied verbatim from the Hex-Rays
 * pseudocode; only variable names may differ.
 *
 * PLATFORM-PATCH: none for these (pure counters + fprintf to a FILE* held in
 * dword_69E7C; the host passes a real FILE* there, same as original).
 */

#include "fdps_orig.h"
#include <stdio.h>

/* Resource globals hold malloc32 pointers at runtime but guest linear
 * addresses in unit tests; accept both representations. */
static intptr_t fdps_res_ptr(u32 v) {
    return v < FDPS_MEM_SIZE ? (intptr_t)FDPS_PTR(void, v) : (intptr_t)v;
}
#include <stdlib.h>
#include <string.h>
extern char *strupr(char *);  /* DOS/Watcom, supplied by platform.c */

/* --- 0x444FC-0x44509 / 0x44509-0x44516: recursion-depth counter --- */
int sub_444FC(void) { return ++FDPS_AT(i32, 0x605F6); }
int sub_44509(void) { return --FDPS_AT(i32, 0x605F6); }

/* --- 0x3D7B4 / 0x3D7B9: thunks to the counter --- */
int sub_3D7B4(void) { return sub_444FC(); }
int sub_3D7B9(void) { return sub_44509(); }

/* --- 0x3D3E6-0x3D488: debug log line (timestamp + indent) --- */
int sub_3D3E6(void) {
    int v0 = sub_444FC();
    int v7 = FDPS_AT(i32, 0x69E64);
    int v1 = FDPS_AT(i32, 0x69E74);
    int v2 = FDPS_AT(i32, 0x69E70);
    int v3 = FDPS_AT(i32, 0x69E78);
    sub_44509();  /* original: sub_44509(a1: v0) - fn takes no args; v0 is a Hex-Rays void artefact */
    (void)v0;
    if (FDPS_AT(i32, 0x69E6C) == 1)
        fprintf((FILE *)(intptr_t)FDPS_AT(i32, 0x69E7C),
                "[%.02u:%.02u:%.02u.%.02u] ", v7, v1, v2, v3);
    else
        for (unsigned i = 0; i < 0xE; ++i)
            fprintf((FILE *)(intptr_t)FDPS_AT(i32, 0x69E7C), " ");
    for (int j = 1; j < FDPS_AT(i32, 0x69E6C); ++j)
        fprintf((FILE *)(intptr_t)FDPS_AT(i32, 0x69E7C), FDPS_PTR(char, 0x62279));
    return 1;
}

/* --- 0x39A60-0x39B0D: look up an uppercase name in a 26-byte-entry table ---
 * source: ../analysis/decomp/039A60.c
 * PLATFORM-PATCH: the original's adjacent stack vars (v9/v10/v11 over a
 * memmove'd 11-byte header, v5/v6/v7 over a 26-byte entry) are modelled with
 * explicit byte buffers + memcpy so the 64-bit host reproduces the exact
 * field offsets instead of relying on stack adjacency. a1 is a REAL pointer
 * (memmove reads it directly), caller-supplied. */
int sub_39A60(intptr_t a1, intptr_t a2, u32 *a3) {
    u8 v9[11];
    u16 v10;      /* header offset 5: entry-table displacement */
    u32 v11;      /* header offset 7: entry count */
    u8 entry[26];
    char name[13];
    int v7;       /* entry offset 22 */
    unsigned i;

    memcpy(v9, (void *)a1, 11);
    memcpy(&v10, v9 + 5, 2);
    memcpy(&v11, v9 + 7, 4);
    for (i = 0; i < v11; ++i) {
        memcpy(entry, (void *)(a1 + 26 * i + v10), 26);
        memcpy(name, entry, 13);
        char want[512];
        /* PLATFORM-PATCH: a2 may be a guest LINEAR address (built-in string
         * in seg_060000) or a host/C-literal pointer. */
        const char *src;
        if (a2 > 0 && (uint64_t)a2 < FDPS_MEM_SIZE)
            src = (const char *)FDPS_PTR(char, (u32)a2);
        else
            src = (const char *)a2;
        if (!src) src = "";
        snprintf(want, sizeof want, "%s", src);
        char *v3 = strupr(want);  /* DE-GUEST: caller may pass a C literal */
        if (strcmp(name, v3) == 0) {
            memcpy(a3, entry + 13, 4);  /* original: *a3 = v6 (entry+13, u32) */
            memcpy(&v7, entry + 22, 4);
            return (int)(a1 + v7);
        }
    }
    return 0;
}

/* --- 0x2DA80-0x2DD15: draw the field/camp status panel ---
 * source: ../analysis/decomp/02DA80.c
 * PLATFORM-PATCH: dword_69CD8 unit records are linear (FDPS_PTR);
 * dword_60138/643C0/69C20 hold real resource pointers (kept as-is).
 * Link-verified only (needs real CEL/VFS resources). */
unsigned int sub_2DA80(intptr_t a1) {
    unsigned int result;
    int v2, v4, v5, v6;
    u32 v3;

    v5 = (FDPS_AT(i32, 0x69CD4) - FDPS_AT(i32, 0x69CE4)) / 24;
    result = (FDPS_AT(i32, 0x69CCC) - FDPS_AT(i32, 0x69CE0)) / 24;
    v6 = (int)result;
    if (FDPS_AT(u8, 0x60158) != 0 && FDPS_AT(u8, 0x60159) != 0) {
        sub_2B790(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24);
        if (v6 > 4 && v5 < 2) {
            FDPS_AT(i16, 0x6016C) = 292;
        } else if (v6 > 4 && v5 > 10) {
            FDPS_AT(i16, 0x6016C) = 25;
        }
        sub_2D930(FDPS_AT(i32, 0x643C0), 0, a1, 360, FDPS_AT(i16, 0x6016C), 160, 0, 0);
        sub_2D930(FDPS_AT(i32, 0x69C20), FDPS_AT(i16, 0x69D04), a1, 360,
                  FDPS_AT(i16, 0x6016C) + 9, 175, 0, 0);
        sub_17520((intptr_t)(a1 + FDPS_AT(i16, 0x6016C) + 59059), 360,
                  FDPS_AT(i32, 0x60040 + 4 * FDPS_AT(u8, 0x69D09)), 0, 1);
        sub_17520((intptr_t)(a1 + FDPS_AT(i16, 0x6016C) + 73099), 360,
                  FDPS_AT(i32, 0x60058 + 4 * FDPS_AT(u8, 0x69D09)), 0, 1);
        result = sub_2D830();
        if ((int)result != -1) {
            v2 = 80 * result + FDPS_AT(i32, 0x69CD8);
            v3 = (FDPS_AT(u32, 0x69D64) >> 2) & 3;
            if (v3 == 3) v3 = 1;
            sub_5664B(
                res_p(FDPS_AT(u32, 0x60138)) +
                    *(u32 *)(res_p(FDPS_AT(u32, 0x60138)) + 4 * (12 * *FDPS_PTR(u8, v2 + 2) + v3)),
                (intptr_t)(a1 + FDPS_AT(i16, 0x6016C) + 63009), 24, 24, 360, 0, 0);
            v4 = *(i16 *)FDPS_PTR(void, v2 + 64);
            if (v4 != *(i16 *)FDPS_PTR(void, v2 + 66))
                FDPS_AT(i32, 0x6000C) = 3;
            result = sub_17520((intptr_t)(a1 + FDPS_AT(i16, 0x6016C) + 68409), 360, v4, 4, 0);
            FDPS_AT(i32, 0x6000C) = 0;
        }
    }
    return result;
}

/* --- 0x39BE0-0x3A043: battle results / dropped-item panel ---
 * source: ../analysis/decomp/039BE0.c
 * Symbol constants resolved from the assembly + seg_060000.bin strings:
 *   aIconCel_1+1 = 0x61A04 "ICON.CEL";  aRb_1 = 0x6157C "rb";
 *   aMiscVfs     = 0x60128 "MISC.VFS"; aReliveCel = 0x620A4 "Relive.cel"
 * PLATFORM-PATCH: sub_23920() units are linear (FDPS_PTR); dword_60138 /
 * dword_643C4 / dword_643D0 hold real resource pointers; paired vblank ->
 * shim; sub_5652E(j) decomp arg is a Hex-Rays artefact (fn takes no args).
 * Link-verified only (needs real VFS/CEL resources). */
int sub_39BE0(void) {
    int result, v4 = 0, i, v6, v7, v8, v9, v11, v12, v16;
    intptr_t v13, v14, v15;  /* resource/buffer/sprite pointers stay pointer-width */
    u32 v3[31], v2, v10;
    /* decomp's loop var j / j=free(v14) is a Hex-Rays void artefact:
     * sub_5652E takes no args and the loop exits on v2, so free(v14) is
     * done explicitly at the end of each iteration instead. */

    memcpy(v3, FDPS_PTR(void, 0x39B10), 104);  /* qmemcpy(v3, dword_39B10, 104) */
    for (i = 0; ; ++i) {
        result = i;
        if (i >= FDPS_AT(i32, 0x64114))
            break;
        v11 = sub_23920(i);
        if (*(i16 *)FDPS_PTR(void, v11 + 64) == 0) {
            *(u8 *)((u8 *)&v3[26] + v4++) = (u8)i;
            *(i16 *)FDPS_PTR(void, v11 + 64) = *(i16 *)FDPS_PTR(void, v11 + 66);
            *FDPS_PTR(u8, v11 + 5) = 0;
            v7 = *FDPS_PTR(u8, v11 + 32);
            v8 = *FDPS_PTR(u8, v11 + 33);
            v6 = v8 * (int)v3[v7];
            FDPS_AT(i32, 0x643B8) -= v6;
        }
    }
    if (v4 != 0) {
        /* PLATFORM-PATCH: dword_60138 = SPRITE_POOL_SLOT is a static linear
         * slot inside fdps_orig_mem, not malloc'd — the original free() is a
         * no-op here (same treatment as sub_22BB0's scene-reload teardown). */
        FDPS_AT(i32, 0x69CF0) = 0;
        v9 = (int)(intptr_t)fopen(FDPS_PTR(char, 0x61A04), FDPS_PTR(char, 0x6157C));
        for (i = 0; i < FDPS_AT(i32, 0x64114); ++i)
            sub_23020(*FDPS_PTR(u8, FDPS_AT(i32, 0x64108) + 80 * i + 7), v9);
        fclose((FILE *)(intptr_t)v9);
        /* sub_2A110 takes real char* (calls strupr in place); segment image
         * is writable calloc memory, so FDPS_PTR gives a valid writable C string. */
        v13 = sub_2A110(FDPS_PTR(char, 0x60128), FDPS_PTR(char, 0x620A4));
        sub_56523(v13);
        for (;;) {
            v2 = (u8)sub_5652E();  /* decomp shows sub_5652E(j); fn takes no args */
            if (v2 <= 0x7F)
                break;
            v14 = (intptr_t)malloc(64000);
            memset((void *)(intptr_t)v14, 0, 64000);
            sub_2D930(v13, 0, v14, 320, 0, 0, 0, 0);
            for (i = 0; i < v4; ++i) {
                v12 = 16 * i + 23;
                v11 = sub_23920(*((u8 *)&v3[26] + i));
                v7 = *FDPS_PTR(u8, v11 + 32);
                v8 = *FDPS_PTR(u8, v11 + 33);
                v6 = v8 * (int)v3[v7];
                v10 = ((u32)FDPS_AT(i32, 0x69D64) >> 2) & 3;
                if (v10 == 3) v10 = 1;
                if (v4 < 7) {
                    sub_2D930(FDPS_AT(i32, 0x643C4), 42, v14, 320, 62, v12 + 3, 0, 0);
                    sub_2D930(FDPS_AT(i32, 0x643C4), 43, v14, 320, 87, v12 + 3, 0, 0);
                    sub_1FF30(FDPS_AT(i32, 0x643D0), *FDPS_PTR(u8, v11 + 8) + 1,
                              320 * v12 + v14 + 93, 320, 208, 0, 109);
                    sub_2D930(FDPS_AT(i32, 0x643C4), 58, v14, 320, 180, v12 + 4, 0, 0);
                    sub_17520(v14 + 199 + 320 * (v12 + 4), 320, v8, 2, 0);
                    sub_2D930(FDPS_AT(i32, 0x643C4), 41, v14, 320, 214, v12 + 3, 0, 0);
                    sub_17520(v14 + 227 + 320 * (v12 + 4), 320, v6, 6, 0);
                    v15 = res_p(FDPS_AT(u32, 0x60138)) +
                          *(u32 *)(res_p(FDPS_AT(u32, 0x60138)) + 4 * (12 * *((u8 *)&v3[26] + i) + v10));
                    sub_5664B(v15, v14 + 64 + 320 * (v12 - 13), 24, 24, 320, 0, 0);
                }
            }
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            memmove(FDPS_PTR(void, 0xA0000), (void *)(intptr_t)v14, 64000);
            while (v16 == FDPS_AT(i32, 0x69D64)) ;
            v16 = FDPS_AT(i32, 0x69D64);
            free((void *)(intptr_t)v14);  /* original: j = free(v14) in for-increment */
        }
        sub_56523(v2);
        if (FDPS_AT(i32, 0x643B8) < 0)
            FDPS_AT(i32, 0x643B8) = 0;
        free((void *)(intptr_t)v13);
        return 0;  /* original: return free(v13) */
    }
    return result;
}

/* --- 0x22BB0-0x22DF7: load a map's unit records from mapNN.cod ---
 * source: ../analysis/decomp/022BB0.c
 * Symbol constants: aIconCel+1=0x61A04 "ICON.CEL"; aRb_2+1=0x61A00 "rb";
 *   aFieldVfs=0x600F8 "Field.vfs"; "map%02d.cod"=0x61A10.
 * PLATFORM-PATCH: dword_69CD8 is a LINEAR address in this host (see
 * sub_2CFA0 / UNIT_ARRAY_SLOT), so the original malloc(80*n) is replaced
 * by the reserved linear slot 0x78000; source records at dword_64108 are
 * also linear (FDPS_PTR). dword_60140 (VFS data) and v8 (FILE*) are real
 * pointers. Link-verified only (needs real Field.vfs / mapNN.cod). */
int sub_22BB0(int a1) {
    char v1, v3[32];
    u8 *v4;
    int v5, v6, i, v11;
    FILE *v8;
    (void)v11;

    sub_227B0();
    if (FDPS_AT(i32, 0x69CF0) != 0) {
        /* PLATFORM-PATCH: dword_60138 is a static linear slot
         * (SPRITE_POOL_SLOT=0x30000) inside fdps_orig_mem, not a malloc ptr.
         * The original free() must not be applied to it on scene reload. */
    }
    FDPS_AT(i32, 0x69CF0) = 0;
    v8 = fopen(FDPS_PTR(char, 0x61A04), FDPS_PTR(char, 0x61A00));
    sprintf(v3, "map%02d.cod", a1);
    if (FDPS_AT(i32, 0x60140) != 0)
        free((void *)(intptr_t)FDPS_AT(i32, 0x60140));
    /* sub_2A110 takes real char*: pass writable segment-image strings. */
    FDPS_AT(i32, 0x60140) = (int)(intptr_t)sub_2A110(FDPS_PTR(char, 0x600F8), v3);
    if (FDPS_AT(i32, 0x60150) != 0) {
        /* original: free(dword_69CD8). Host uses a static linear slot
         * (0x78000) inside fdps_orig_mem - it must NOT be free()d. Same
         * treatment as game_cod_events.c's no-op realloc. */
    }
    /* PLATFORM-PATCH: the original gates the whole unit-setup loop on
     * dword_64118 (map.dat preset-unit count). When a map has zero preset
     * units but the party is non-empty (dword_64114>0) - e.g. scene 32 -
     * the loop is skipped and the player (built by sub_23B90(0)) never
     * enters the scene unit table. Add the party explicitly in that case.
     * The COD event pass below (sub_23800) then appends map units after it. */
    {
        int preset = FDPS_AT(i32, 0x64118);
        int party = FDPS_AT(i32, 0x64114);
        int total = preset > party ? preset : party;
        FDPS_AT(i32, 0x60150) = total;
        if (total != 0) {
        /* original: dword_69CD8 = malloc(80*n); host keeps a linear slot */
        FDPS_AT(u32, 0x69CD8) = 0x78000;
        for (i = 0; i < total; ++i) {
            v6 = sub_2CFA0(i);                 /* linear target record */
            v5 = 80 * i + FDPS_AT(i32, 0x64108); /* linear source record */
            /* PLATFORM-PATCH: dword_60140 is a real VFS pointer (de-guest
             * rule). Guard the preset-unit coordinate read: when this map has
             * no preset units the cod offset is outside the resource. */
            intptr_t codbase = fdps_res_ptr(FDPS_AT(u32, 0x60140));
            intptr_t vp = codbase + 6 * (i + FDPS_AT(i32, 0x6410C)) + 11;
            v4 = (u8 *)vp;
            if (i < party) {
                memmove(FDPS_PTR(void, v6), FDPS_PTR(void, v5), 80);
                if (preset != 0) {
                    *FDPS_PTR(u8, v6) = v4[0];
                    *FDPS_PTR(u8, v6 + 1) = v4[2];
                } else {
                    /* No preset spawn for this map: place party members from
                     * FDPS_PARTY_XY (debug/enumeration) or leave at 0. */
                    const char *pxy = getenv("FDPS_PARTY_XY");
                    if (pxy) {
                        int gx, gy;
                        if (sscanf(pxy, "%d,%d", &gx, &gy) == 2) {
                            *FDPS_PTR(u8, v6) = (u8)gx;
                            *FDPS_PTR(u8, v6 + 1) = (u8)gy;
                        }
                    }
                }
                v1 = (char)sub_23020(*FDPS_PTR(u8, v6 + 7), (intptr_t)v8);
                *FDPS_PTR(u8, v6 + 2) = (u8)v1;
                *FDPS_PTR(u8, v6 + 3) = 0;
                *FDPS_PTR(u8, v6 + 4) = 0;
                *FDPS_PTR(u8, v6 + 5) = 0;
                *FDPS_PTR(u8, v6 + 6) = 2;
                *FDPS_PTR(u8, v6 + 49) = 0xFF;
                *(i16 *)FDPS_PTR(void, v6 + 64) = *(i16 *)FDPS_PTR(void, v6 + 66);
                *(i16 *)FDPS_PTR(void, v6 + 68) = *(i16 *)FDPS_PTR(void, v6 + 70);
                memset(FDPS_PTR(void, v6 + 34), 0, 6);
                sub_24D40(i);
            } else {
                memset(FDPS_PTR(void, v6), 0, 80);
                *FDPS_PTR(u8, v6 + 5) = 1;
            }
        }
        }
    }
    free((void *)(intptr_t)FDPS_AT(i32, 0x60140));
    FDPS_AT(i32, 0x60140) = 0;
    fclose(v8);
    return sub_23800(a1, 0, 1);
}

/* --- 0x2E840-0x2EFC2: per-scene DAC palette cycling animation ---
 * source: ../analysis/decomp/02E840.c
 * Hex-Rays shows 40+ adjacent stack vars (u8/u16/u32/u64 tables) filled by
 * qmemcpy from 0x2Bxxx static data; these are modelled as explicit u8 arrays
 * with exactly the byte layout sub_2EFD0 reads (byte pointers + idx).
 * The `(x - (__CFSHL__(x>>31,2)+4*(x>>31))) >> 2` idiom is the compiler's
 * signed-division-by-4 expansion; the counter is 0..59 so it equals x/4.
 * Only the selected table/count differs per scene id (dword_69CF4).
 */
static const u8 P_v5[29]  = {0x18,0x1e,0x23,0x2a,0x2f,0x35,0x3b,0x36,0x31,0x2c,0x26,0x21,0x1c,0x18,0x13,0x18,0x1e,0x23,0x2a,0x2f,0x35,0x3b,0x36,0x31,0x2c,0x26,0x21,0x1c,0x18};
static const u8 P_v2[29]  = {0x00,0x00,0x02,0x04,0x06,0x09,0x0c,0x0a,0x07,0x05,0x04,0x02,0x02,0x00,0x00,0x00,0x00,0x02,0x04,0x06,0x09,0x0c,0x0a,0x07,0x05,0x04,0x02,0x02,0x00};
static const u8 P_v6[29]  = {0x02,0x04,0x07,0x0b,0x0f,0x13,0x19,0x12,0x10,0x0c,0x08,0x06,0x03,0x02,0x00,0x02,0x04,0x07,0x0b,0x0f,0x13,0x19,0x12,0x10,0x0c,0x08,0x06,0x03,0x02};
static const u8 P_v7[29]  = {0x0e,0x0f,0x10,0x12,0x13,0x15,0x15,0x1c,0x23,0x2a,0x21,0x19,0x11,0x0f,0x0e,0x0e,0x0f,0x10,0x12,0x13,0x15,0x15,0x1c,0x23,0x2a,0x21,0x19,0x11,0x0f};
static const u8 P_v1[30]  = {0x02,0x02,0x02,0x03,0x03,0x04,0x04,0x06,0x08,0x0c,0x08,0x05,0x03,0x02,0x02,0x02,0x02,0x02,0x03,0x03,0x04,0x04,0x06,0x08,0x0c,0x08,0x05,0x03,0x02,0x02};
static const u8 P_v9[29]  = {0x00,0x00,0x00,0x00,0x02,0x02,0x02,0x03,0x06,0x09,0x05,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x02,0x02,0x03,0x06,0x09,0x05,0x02,0x00,0x00};
static const u8 P_v3[29]  = {0x18,0x1c,0x20,0x23,0x28,0x2c,0x2f,0x33,0x31,0x2c,0x26,0x21,0x1c,0x18,0x14,0x18,0x1c,0x20,0x23,0x28,0x2c,0x2f,0x33,0x31,0x2c,0x26,0x21,0x1c,0x18};
static const u8 P_v8[29]  = {0x00,0x00,0x02,0x04,0x06,0x08,0x0b,0x0e,0x03,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x04,0x06,0x08,0x0b,0x0e,0x03,0x02,0x02,0x00,0x00,0x00};
static const u8 P_v12[29] = {0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x02,0x03,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x02,0x03,0x02,0x02,0x00,0x00,0x00};
static const u8 P_v15[21] = {0x1c,0x20,0x23,0x28,0x2b,0x28,0x26,0x25,0x21,0x1e,0x1c,0x1c,0x20,0x23,0x28,0x2b,0x28,0x26,0x25,0x21,0x1e};
static const u8 P_v14[21] = {0x0a,0x08,0x05,0x09,0x0b,0x08,0x07,0x04,0x07,0x08,0x0a,0x0a,0x08,0x05,0x09,0x0b,0x08,0x07,0x04,0x07,0x08};
static const u8 P_v13[21] = {0x00,0x00,0x00,0x02,0x04,0x03,0x02,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x04,0x03,0x02,0x02,0x00,0x00};
static const u8 P_v11[29] = {0x00,0x00,0x02,0x04,0x06,0x04,0x03,0x03,0x02,0x04,0x06,0x09,0x05,0x02,0x00,0x00,0x00,0x02,0x04,0x06,0x04,0x03,0x03,0x02,0x04,0x06,0x09,0x05,0x02};
static const u8 P_v10[29] = {0x05,0x05,0x06,0x07,0x08,0x07,0x06,0x06,0x06,0x07,0x08,0x0a,0x07,0x06,0x05,0x05,0x05,0x06,0x07,0x08,0x07,0x06,0x06,0x06,0x07,0x08,0x0a,0x07,0x06};
static const u8 P_v4[29]  = {0x0d,0x0f,0x11,0x13,0x15,0x12,0x13,0x12,0x11,0x13,0x15,0x19,0x15,0x11,0x0d,0x0d,0x0f,0x11,0x13,0x15,0x12,0x13,0x12,0x11,0x13,0x15,0x19,0x15,0x11};
static const u8 P_v30[] = "93-(*,.1393-(*,.1";
static const u8 P_v35[] = "%&(*(&%%&(*(&";
static const u8 P_v40[] = ";7137;713";
static const u8 P_v38[] = "<9369<936";
static const u8 P_v39[] = "><:;<><:;";
static const u8 T8_r[]  = {0x35,0x26,0x18,0x0b,0x10,0x15,0x1b,0x21,0x26,0x35,0x26,0x18};
static const u8 T8_g[]  = {0x12,0x0c,0x07,0x03,0x04,0x06,0x09,0x0a,0x0c,0x12,0x0c,0x07};
static const u8 T21_r[] = {0x08,0x06,0x04,0x02,0x04,0x06,0x08,0x08,0x06,0x04};
static const u8 T21_g[] = {0x08,0x06,0x04,0x02,0x04,0x06,0x08,0x08,0x06,0x04};
static const u8 T28_r[] = {0x02,0x04,0x0c,0x13,0x14,0x14,0x0f,0x08,0x04,0x02,0x02,0x04};
static const u8 T28_g[] = {0x09,0x05,0x07,0x0b,0x0f,0x0c,0x09,0x06,0x06,0x09,0x09,0x05};
static const u8 T28_b[] = {0x13,0x12,0x15,0x17,0x19,0x17,0x15,0x15,0x12,0x13,0x13,0x12};

int sub_2E840(void) {
    int result, idx;
    u32 sc;
    sub_309C0();
    result = FDPS_AT(i32, 0x69D20);
    if (FDPS_AT(i32, 0x69D20) != FDPS_AT(i32, 0x69D64)) {
        sc = (u32)FDPS_AT(i32, 0x69CF4);
        if (sc < 0x15) {
            if (sc >= 2) {
                if (sc <= 2) {
                    FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 60;
                    idx = FDPS_AT(i32, 0x69D24) / 4;
                    sub_2EFD0(240, (intptr_t)(P_v5 + idx), (intptr_t)(P_v2 + idx), (intptr_t)(P_v6 + idx), 15);
                } else if (sc >= 8) {
                    if (sc <= 8) {
                        FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 36;
                        idx = FDPS_AT(i32, 0x69D24) / 4;
                        sub_2EFD0(246, (intptr_t)(P_v30 + idx), (intptr_t)(T8_r + idx), (intptr_t)(T8_g + idx), 9);
                    } else if (sc == 20) {
                        FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 60;
                        idx = FDPS_AT(i32, 0x69D24) / 4;
                        sub_2EFD0(240, (intptr_t)(P_v7 + idx), (intptr_t)(P_v1 + idx), (intptr_t)(P_v9 + idx), 15);
                    }
                }
                FDPS_AT(i32, 0x69D20) = FDPS_AT(i32, 0x69D64);
                return FDPS_AT(i32, 0x69D64);
            }
            if (sc != 0) {
                FDPS_AT(i32, 0x69D20) = FDPS_AT(i32, 0x69D64);
                return FDPS_AT(i32, 0x69D64);
            }
        } else {
            if (sc <= 0x15) {
                FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 28;
                idx = FDPS_AT(i32, 0x69D24) / 4;
                sub_2EFD0(248, (intptr_t)(P_v35 + idx), (intptr_t)(T21_r + idx), (intptr_t)(T21_g + idx), 7);
                FDPS_AT(i32, 0x69D20) = FDPS_AT(i32, 0x69D64);
                return FDPS_AT(i32, 0x69D64);
            }
            if (sc < 0x1A) {
                if (sc <= 0x16) {
                    FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 60;
                    idx = FDPS_AT(i32, 0x69D24) / 4;
                    sub_2EFD0(240, (intptr_t)(P_v3 + idx), (intptr_t)(P_v8 + idx), (intptr_t)(P_v12 + idx), 15);
                } else if (sc == 23) {
                    FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 44;
                    idx = FDPS_AT(i32, 0x69D24) / 4;
                    sub_2EFD0(240, (intptr_t)(P_v15 + idx), (intptr_t)(P_v14 + idx), (intptr_t)(P_v13 + idx), 11);
                }
                FDPS_AT(i32, 0x69D20) = FDPS_AT(i32, 0x69D64);
                return FDPS_AT(i32, 0x69D64);
            }
            if (sc > 0x1A) {
                if (sc <= 0x1C) {
                    FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 40;
                    idx = FDPS_AT(i32, 0x69D24) / 4;
                    sub_2EFD0(245, (intptr_t)(T28_r + idx), (intptr_t)(T28_g + idx), (intptr_t)(T28_b + idx), 10);
                } else if (sc == 29) {
                    FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 60;
                    idx = FDPS_AT(i32, 0x69D24) / 4;
                    sub_2EFD0(240, (intptr_t)(P_v11 + idx), (intptr_t)(P_v10 + idx), (intptr_t)(P_v4 + idx), 15);
                }
                FDPS_AT(i32, 0x69D20) = FDPS_AT(i32, 0x69D64);
                return FDPS_AT(i32, 0x69D64);
            }
        }
        /* default animation (sc==0 or 0x1A) */
        FDPS_AT(i32, 0x69D24) = (FDPS_AT(i32, 0x69D24) + 1) % 20;
        idx = FDPS_AT(i32, 0x69D24) / 4;
        sub_2EFD0(240, (intptr_t)(P_v40 + idx), (intptr_t)(P_v38 + idx), (intptr_t)(P_v39 + idx), 5);
        FDPS_AT(i32, 0x69D20) = FDPS_AT(i32, 0x69D64);
        return FDPS_AT(i32, 0x69D64);
    }
    return result;
}

/* --- 0x2BC40-0x2BCEF: full map redraw (fanin 41) ---
 * source: ../analysis/decomp/02BC40.c
 * PLATFORM-PATCH: scratch buffer is a real malloc pointer; 656644 = 0xA0504
 * framebuffer linear addr -> FDPS_PTR; vsync -> shim; return free(void) -> 0.
 * Link-verified only. NOTE: the mix of a lone `while==0` + sub_2E840's
 * internal vsync + `while!=0` exercises the alternating shim's phase; no
 * host run here (needs real VFS resources). */
int sub_2BC40(void) {
    /* scratch is a real pointer; drawing chain keeps it 64-bit (intptr_t
     * signatures) and writes it directly via sub_5677D. */
    intptr_t v1 = (intptr_t)malloc(86400);
    sub_2BCF0(v1);
    sub_2DA80(v1);
    while ((fdps_platform_inp(986) & 8) == 0) ;
    sub_2E840();
    while ((fdps_platform_inp(986) & 8) != 0) ;
    sub_2F080(v1 + 8664, 360, (intptr_t)FDPS_PTR(void, 0xA0504), 320, 312, 192);
    while (FDPS_AT(i32, 0x69D10) == FDPS_AT(i32, 0x69D64)) ;
    FDPS_AT(i32, 0x69D10) = FDPS_AT(i32, 0x69D64);
    free((void *)v1);
    return 0;  /* original: return free(v1) */
}

/* --- 0x39B80-0x39BD7: clear unit HP then run death animation ---
 * source: ../analysis/decomp/039B80.c
 * PLATFORM-PATCH: sub_2CFA0 returns a linear address -> FDPS_PTR. */
int sub_39B80(void) {
    for (int i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        u8 *v2 = FDPS_PTR(u8, sub_2CFA0(i));
        if (v2[6] == 0)
            *(i16 *)FDPS_PTR(void, sub_2CFA0(i) + 64) = 0;
    }
    return sub_1D690();
}

/* --- 0x1D690-0x1D956: death/explosion animation for cleared units ---
 * source: ../analysis/decomp/01D690.c
 * PLATFORM-PATCH: sub_2CFA0 records are linear (FDPS_PTR); aExploSaf
 * 0x6176C "Explo.Saf" -> real char* via FDPS_PTR; dword_643BC holds a real
 * SAF pointer; paired vblank -> shim; free(void) return -> 0.
 * Link-verified only (needs real BASEANI.SAF / effect resources). */
int sub_1D690(void) {
    u32 v1[80];
    /* Original declares _DWORD v2[5] then v3/v4/v5/v6 as adjacent stack vars;
     * sub_14140 receives &v2 as a 9-word EffectCtx: [5]=v3 (explosion SAF),
     * [6]=v4 (frame index k), [7]=v5, [8]=v6. Modelled as one u32 v2[9]. */
    u32 v2[9];
    int i, v8 = 0, j, k, v13, v15, v16;
    u8 *v14;

    for (i = 0; ; ++i) {
        if (i >= FDPS_AT(i32, 0x60150))
            break;
        v14 = FDPS_PTR(u8, sub_2CFA0(i));
        if ((v14[5] & 1) == 0 && *(i16 *)(v14 + 64) == 0)
            v1[v8++] = (u32)i;
    }
    if (v8 != 0) {
        for (j = 0; j < 13; ++j) {
            for (i = 0; i < v8; ++i)
                FDPS_PTR(u8, sub_2CFA0(v1[i]))[3] = (u8)(j % 4);
            sub_2BC40();
        }
        for (i = 0; i < v8; ++i)
            FDPS_PTR(u8, sub_2CFA0(v1[i]))[5] = 1;
        v2[0] = (u32)(intptr_t)fdps_malloc32(86400);
        v2[1] = 360;
        v2[2] = 240;
        v2[5] = (u32)sub_39A60(FDPS_AT(i32, 0x643BC), (intptr_t)FDPS_PTR(char, 0x6176C), (u32 *)&v15);
        v2[7] = 0; v2[8] = 0;  /* original v5 = 0; v6 = 0 */
        v15 = sub_144D0((int)v2[5]);
        for (k = 0; k < v15; ++k) {
            sub_2BCF0((intptr_t)v2[0]);
            for (i = 0; i < v8; ++i) {
                v14 = FDPS_PTR(u8, sub_2CFA0(v1[i]));
                v2[3] = (u32)(24 * *v14 - FDPS_AT(i32, 0x69CE4));
                v2[4] = (u32)(24 * v14[1] - FDPS_AT(i32, 0x69CE0) - 6);
                v2[6] = (u32)k;  /* original: v4 = k -> EffectCtx[6] */
                v16 = (i == 0);
                (void)v16;
                sub_14140(v2, (char)(i == 0));  /* v2 is u32[9] = FDPS_EffectCtx */
            }
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            sub_2F080(v2[0] + 8664, 360, (intptr_t)FDPS_PTR(void, 0xA0504), 320, 312, 192);
            while (v13 == FDPS_AT(i32, 0x69D64)) ;
            v13 = FDPS_AT(i32, 0x69D64);
        }
        free((void *)(intptr_t)v2[0]);
        return 0;  /* original: return free(v2[0]) */
    }
    return FDPS_AT(i32, 0x60150);  /* original: result = i on break = 60150 */
}

/* RECONSTRUCTED (exact call sequence) — sub_2A920 @0x2A920
 * Game-over fade: wait for SAF playback to finish, then 16-step fade-out.
 * The original's `v2 = malloc(&loc_16480)` is a Hex-Rays quirk: v2 is the
 * EffectCtx[0] scratch buffer; v3..v10 are the adjacent ctx fields. */
int sub_2A920(void) {
    int v13 = 0, v14, v16 = 0;
    FDPS_EffectCtx ctx = {0};
    void *scratch = fdps_malloc32(64000);
    memmove(scratch, FDPS_PTR(void, 0xA0000), 64000);
    ctx[0] = (u32)(uintptr_t)scratch;
    ctx[1] = 368; ctx[2] = 248; ctx[3] = 24; ctx[4] = 24;
    intptr_t v16res = sub_2A110("MISC.VFS", "GAMEOVER.SAF");
    ctx[5] = (u32)v16res;
    ctx[6] = 1; ctx[7] = 0; ctx[8] = (u32)v16res;
    do {
        sub_2F080((intptr_t)scratch, 320,
                  (intptr_t)scratch + 8856, 368, 320, 200);
        sub_14140(ctx, 1);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)scratch + 8856, 368,
                  (intptr_t)FDPS_PTR(void, 0xA0000), 320, 320, 200);
        while (v13 == FDPS_AT(i32, 0x69D64)) ;
        v13 = FDPS_AT(i32, 0x69D64);
        v14 = sub_14540((intptr_t *)ctx, 0);
    } while (v14 == 0);
    for (int i = 0; i < 16; ++i) {
        sub_2FDA0((intptr_t)scratch, 320,
                  (intptr_t)scratch + 8856, 368, 320, 200,
                  (intptr_t)FDPS_PTR(void, 0x653F0),
                  (intptr_t)FDPS_PTR(void, 0x643F0), 111, i);
        sub_14140(ctx, 1);
        sub_14140(ctx, 31);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)scratch + 8856, 368,
                  (intptr_t)FDPS_PTR(void, 0xA0000), 320, 320, 200);
        while (v13 == FDPS_AT(i32, 0x69D64)) ;
        v13 = FDPS_AT(i32, 0x69D64);
    }
    free((void *)v16res);
    fdps_free32(scratch);
    (void)sub_56523(0);
    return sub_56510();
}
