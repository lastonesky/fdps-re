/* RECONSTRUCTED (exact, with documented 64-bit platform patches)
 * source: ../analysis/decomp/024460.c, 024620.c, 024800.c, 024A10.c, 02F910.c
 *
 * The LOAD menu chain (title -> sub_24460):
 *   sub_24460 builds the "Load.cel" save-slot screen via sub_24800/sub_24A10,
 *   runs the slot selector sub_24620, then loads the chosen FDE.SAV slot and
 *   publishes scene/party fields.  sub_2F910 is the block-mosaic transition.
 *
 * PLATFORM-PATCH (64-bit host):
 *   - buffer pointers (malloc / resource buffers) are intptr_t, not int
 *   - dword_64108 is a guest LINEAR address -> FDPS_PTR()
 *   - dword_60138 (sprite pool) is the static linear slot 0x30000, never
 *     libc-free()d (same treatment as sub_22BB0/sub_39BE0)
 *   - string args to sub_2A110 are writable buffers (sub_2A110 uppercases)
 */

#include "fdps_orig.h"
#include <string.h>

intptr_t sub_24800(const char *name);
int sub_24620(intptr_t a1, int *a2);
int sub_24A10(intptr_t a1, int a2, u8 *a3);
int sub_2F910(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6,
              int a7, int a8, int a9, int a10, int a11);

/* --- 0x2F910: random block-mosaic transition between two 320x200 frames --- */
int sub_2F910(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6,
              int a7, int a8, int a9, int a10, int a11) {
    int v22 = a8 * a7;
    intptr_t v31 = (intptr_t)malloc((size_t)(4 * a8 * a7));
    int v19 = 0, i, j, k, m, n, ii;
    int v23, v24, v25, v26, v27, v28, v29, v30;
    for (i = 0; i < a8; ++i) {
        for (j = 0; j < a7; ++j) {
            *(i16 *)(v31 + v19) = (i16)j;
            *(i16 *)(v31 + v19 + 2) = (i16)i;
            v19 += 4;
        }
    }
    for (k = 0; k < v22; ++k) {
        int v11 = rand();
        int v12 = v11 % a8 * a7;
        int v13 = rand();
        int src = v12 + v13 % a7;
        intptr_t cur = v31 + 4 * k;
        intptr_t swp = v31 + 4 * src;
        v23 = *(i32 *)cur;
        *(i32 *)cur = *(i32 *)swp;
        *(i32 *)swp = v23;
    }
    v28 = a5 / a9 / a7;
    v30 = a6 / a10 / a8;
    if (a5 / a9 % a7 != 0) ++v28;
    if (a6 / a10 % a8 != 0) ++v30;
    for (m = 0; m < v22; ++m) {
        v26 = *(i16 *)(v31 + 4 * m);
        v27 = *(i16 *)(v31 + 4 * m + 2);
        for (n = 0; n < v30; ++n) {
            v25 = (v27 + a7 * n) * a10;
            for (ii = 0; ii < v28; ++ii) {
                v29 = a7 * ii + v26;
                if (v29 < a5 && v25 < a6) {
                    v24 = a2 != 0 ? a9 * v29 : 0;
                    sub_2F080(v24 + a1 + (intptr_t)a2 * v25, a2,
                              a9 * v29 + a3 + (intptr_t)a4 * v25, a4, a9, a10);
                }
            }
        }
        j___delay(a11);
    }
    free((void *)v31);
    return 0;
}

/* --- 0x24A10: draw one save-slot panel into the load screen buffer --- */
int sub_24A10(intptr_t a1, int a2, u8 *a3) {
    char v4[32];
    int v5, v6, v7, v8, v9, v10;
    intptr_t v11, v12, v14;
    FILE *v13;

    if (a3[2560] == 255)
        return sub_1FF30(res_p(FDPS_AT(u32, 0x643D0)), 521, a1 + 6820,
                         a2, 208, 0, 109);

    /* PLATFORM-PATCH: sprite pool is the static linear slot; drop the
     * original free() so fdps_free32() never sees a guest address. */
    if (FDPS_AT(i32, 0x69CF0) != 0) {
        u32 pool = FDPS_AT(u32, 0x60138);
        if (pool >= FDPS_MEM_SIZE) free((void *)(intptr_t)pool);
    }
    FDPS_AT(i32, 0x69CF0) = 0;
    v13 = fopen("ICON.CEL", "rb");
    sub_23020(a3[7], (intptr_t)v13);
    fclose(v13);
    {
        intptr_t pool = res_p(FDPS_AT(u32, 0x60138));
        v12 = pool + *(u32 *)(pool + 4);
    }
    sub_15B80(a1 + 6 + 26 * a2, a2, 42);
    sub_15B80(a1 + 31 + 26 * a2, a2, 43);
    sub_15B80(a1 + 39 + 19 * a2, a2, 55);
    sub_15B80(a1 + 60 + 19 * a2, a2, 56);
    sub_15B80(a1 + 93 + 20 * a2, a2, 57);
    sub_5664B(v12, a1 + 8 + 10 * a2, 24, 24, a2, 0, 0);
    v9 = a3[33];
    v14 = (intptr_t)(a3 + 2560);
    v5 = *(u32 *)(v14 - 4);
    v6 = *(u32 *)(v14 - 8);
    v7 = *(u32 *)(v14 - 12);
    v8 = *(u32 *)(v14 - 16);
    v10 = *a3 + 1;
    {
        char vfs[16] = "Field.vfs";
        snprintf(v4, sizeof v4, "fdetxt%02d.txt", v10);
        v11 = (intptr_t)sub_2A110(vfs, v4);
    }
    sub_1FF30(v11, 1, a1 + 6837, a2, 208, 0, 109);
    free((void *)v11);
    sub_17520(a1 + 67 + 19 * a2, a2, v9, 2, 0);
    FDPS_AT(i32, 0x6000C) = 3;
    sub_17520(a1 + 67 + 29 * a2, a2, v10, 2, 0);
    FDPS_AT(i32, 0x6000C) = 1;
    sub_17520(a1 + 100 + 19 * a2, a2, v5, 2, 0);
    sub_17520(a1 + 81 + 19 * a2, a2, v6, 2, 0);
    FDPS_AT(i32, 0x6000C) = 2;
    sub_17520(a1 + 100 + 29 * a2, a2, v8, 2, 0);
    {
        int result = (int)sub_17520(a1 + 81 + 29 * a2, a2, v7, 2, 0);
        FDPS_AT(i32, 0x6000C) = 0;
        return result;
    }
}

/* --- 0x24800: compose the three save-slot panels onto "Load.cel" --- */
intptr_t sub_24800(const char *a1) {
    char vfs_misc[16] = "MISC.VFS";
    intptr_t v2 = (intptr_t)sub_2A110(vfs_misc, a1);
    intptr_t v3 = (intptr_t)malloc(64000);
    intptr_t v4;
    FILE *fp;
    int i, j;

    sub_2D930(v2, 0, v3, 320, 0, 0, 0, 0);
    free((void *)v2);
    v4 = (intptr_t)malloc(22987);
    fp = fopen("FDE.SAV", "rb");
    if (fp != NULL) {
        fread((void *)v4, 1, 22987, fp);
        sub_56627((u8 *)v4, 22987);
        fclose(fp);
    } else {
        memset((void *)v4, 0xFF, 22987);
    }
    for (i = 0; i < 3; ++i) {
        intptr_t slot = 2600 * i + v4 + 12587;
        FDPS_AT(i32, 0x640F8 + 4 * i) = (*(u8 *)(slot + 2560) != 255);
        sub_24A10(v3 + 13 + 320 * (52 * i + 26), 320, (u8 *)slot);
    }
    free((void *)v4);
    if (FDPS_AT(i32, 0x69CF0) != 0) {
        u32 pool = FDPS_AT(u32, 0x60138);
        if (pool >= FDPS_MEM_SIZE) free((void *)(intptr_t)pool);
    }
    FDPS_AT(i32, 0x69CF0) = 0;
    fp = fopen("ICON.CEL", "rb");
    for (j = 0; j < FDPS_AT(i32, 0x64114); ++j)
        sub_23020(FDPS_PTR(u8, FDPS_AT(u32, 0x64108))[80 * j + 7], (intptr_t)fp);
    fclose(fp);
    return v3;
}

/* --- 0x24620: save-slot selector loop (up/down + confirm/cancel) --- */
int sub_24620(intptr_t a1, int *a2) {
    int v8 = 0;
    u32 v5;
    int v6 = 0;
    int v7;
    intptr_t v9;
    intptr_t v10;
    char vfs_misc[16] = "MISC.VFS";
    char vfs_loadkon[16] = "LoadKon.cel";
    v10 = (intptr_t)sub_2A110(vfs_misc, vfs_loadkon);
    while (v8 == 0) {
        v5 = (u8)sub_5652E();
        if ((int)v5 < 0x7F) {
            switch (v5) {
            case 0x48:
            case 0x4B:
                *a2 = (*a2 + 2) % 3;
                sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61B04)); /* Beep.wav */
                break;
            case 0x4D:
            case 0x50:
                *a2 = (*a2 + 1) % 3;
                sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61B04)); /* Beep.wav */
                break;
            case 1:
                v8 = -1;
                break;
            default:
                if ((v5 == 57 || v5 == 28) &&
                    (FDPS_AT(i32, 0x64104) == 0 ||
                     FDPS_AT(i32, 0x640F8 + 4 * *a2) != 0)) {
                    v8 = 1;
                    sub_2A1C0((intptr_t)FDPS_PTR(char, 0x61B10)); /* Sure.wav */
                }
                break;
            }
        }
        v9 = (intptr_t)malloc(64000);
        memmove((void *)v9, (void *)a1, 64000);
        v7 = ((u32)FDPS_AT(i32, 0x69D64) >> 2) & 3;
        if (v7 == 3) v7 = 1;
        sub_2D930(v10, v7, v9, 320, 10, 52 * *a2 + 25, 0, 0);
        sub_15BD0();
        while ((fdps_platform_inp(986) & 8) != 0)
            ;
        fdps_vram_begin();
        memmove(FDPS_PTR(void, 0xA0000), (void *)v9, 64000);
        fdps_vram_end();
        while (v6 == FDPS_AT(i32, 0x69D64))
            ;
        v6 = FDPS_AT(i32, 0x69D64);
        free((void *)v9);
    }
    free((void *)v10);
    return v8;
}

/* --- 0x24460: LOAD flow (slot menu -> mosaic -> read selected save) --- */
int sub_24460(intptr_t a1) {
    int v7 = 0;
    int v8, v13;
    intptr_t v2, v3, v4;
    FILE *v6;
    u8 *v5;

    FDPS_AT(i32, 0x64104) = 1;
    v2 = sub_24800("Load.cel");
    sub_2F910(v2, 320, 0xA0000, 320, 320, 200, 16, 16, 4, 3, 1);
    v8 = sub_24620(v2, &v7);
    free((void *)v2);
    if (v8 == 1) {
        v3 = (intptr_t)malloc(22987);
        v6 = fopen("FDE.SAV", "rb");
        fread((void *)v3, 1, 22987, v6);
        sub_56627((u8 *)v3, 22987);
        fclose(v6);
        v4 = v3 + 2600 * v7 + 12587;
        memmove(FDPS_PTR(void, FDPS_AT(u32, 0x64108)), (void *)v4, 2560);
        v5 = (u8 *)(v4 + 2560);
        FDPS_AT(i32, 0x69CF4) = *v5;
        FDPS_AT(i32, 0x64114) = v5[1];
        FDPS_AT(i32, 0x643B8) = *(u32 *)(v5 + 2);
        FDPS_AT(u8, 0x60158) = v5[6];
        FDPS_AT(u8, 0x60010) = v5[7];
        FDPS_AT(u8, 0x60008) = v5[8];
        FDPS_AT(u8, 0x69D70) = v5[9];
        if (FDPS_AT(u8, 0x60070) == 0)
            FDPS_AT(i32, 0x64110) = *(i32 *)(v5 - 20);
        free((void *)v3);
    }
    sub_2F910(a1, 320, 0xA0000, 320, 320, 200, 16, 16, 4, 3, 1);
    v13 = v8;
    return v13;
}

/* --- 0x23DF0: CONTINUE from FDE.SAV (restore map/party/units/camera) --- */
int sub_23DF0(void) {
    char vfs_misc[16] = "MISC.VFS";
    char pal_name[16] = "Fde.pal";
    char fde_name[16] = "FDE.SAV";
    char icon_name[16] = "ICON.CEL";
    char saf_name[16] = "PlyPhase.saf";
    intptr_t v5;
    FILE *fp;
    int i;

    v5 = (intptr_t)malloc(22987);
    if (v5 == 0) {
        printf("Out of Memory on get save buffer!!!\n");
        exit(1);
    }
    fp = fopen(fde_name, "rb");
    fread((void *)v5, 1, 22987, fp);
    fclose(fp);
    sub_56627((u8 *)v5, 22987);
    if (sub_56608((u8 *)v5, 22987) != *(u32 *)(v5 + 22983)) {
        sub_20580(0);
        intptr_t v0 = sub_1FF30(res_p(FDPS_AT(u32, 0x643D0)), 520, 697418,
                                320, 208, 0, 109);
        sub_207F0((int)v0);
    }
    memmove(FDPS_PTR(void, FDPS_AT(u32, 0x64108)), (void *)(v5 + 2211), 2560);
    if (PTR_LOAD(0x643CC) != NULL)
        free(PTR_LOAD(0x643CC));
    PTR_STORE(0x643CC, sub_2A110(vfs_misc, pal_name));
    FDPS_AT(i32, 0x69CF4) = *(u8 *)(v5 + 12485);
    sub_227B0();
    if (PTR_LOAD(0x6013C) != NULL)
        free(PTR_LOAD(0x6013C));
    {
        void *mapbuf = fdps_malloc32(2211);
        if (!mapbuf) {
            printf(" Out of Memory at get fieldadr!!!\n");
            exit(1);
        }
        PTR_STORE(0x6013C, mapbuf);
        memmove(mapbuf, (void *)v5, 2211);
        FDPS_AT(i32, 0x64118) = ((u8 *)mapbuf)[1];
        FDPS_AT(i32, 0x6410C) = ((u8 *)mapbuf)[2];
    }
    /* PLATFORM-PATCH: unit table lives at the linear slot expected by
     * sub_2CFA0; the old slot is static and must not be libc-free()d. */
    FDPS_AT(i32, 0x60150) = *(u8 *)(v5 + 12484);
    FDPS_AT(u32, 0x69CD8) = 0x78000u;
    memmove(FDPS_PTR(void, 0x78000u), (void *)(v5 + 4771),
            (size_t)(80 * FDPS_AT(i32, 0x60150)));
    memmove(FDPS_PTR(void, 0x640D8), (void *)(v5 + 12451), 32);
    if (FDPS_AT(i32, 0x69CF0) != 0) {
        u32 pool = FDPS_AT(u32, 0x60138);
        if (pool >= FDPS_MEM_SIZE) free((void *)(intptr_t)pool);
    }
    fp = fopen(icon_name, "rb");
    FDPS_AT(i32, 0x69CF0) = 0;
    for (i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        u8 *rec = FDPS_PTR(u8, 0x78000u + 80 * i);
        rec[2] = (u8)sub_23020(rec[7], (intptr_t)fp);
    }
    fclose(fp);
    FDPS_AT(i32, 0x69CE8) = *(u8 *)(v5 + 12483);
    FDPS_AT(i32, 0x69CE4) = 24 * *(u8 *)(v5 + 12486);
    FDPS_AT(i32, 0x69CE0) = 24 * *(u8 *)(v5 + 12487);
    FDPS_AT(i32, 0x69CD4) = 24 * *(u8 *)(v5 + 12488);
    FDPS_AT(i32, 0x69CCC) = 24 * *(u8 *)(v5 + 12489);
    FDPS_AT(i32, 0x64114) = *(u8 *)(v5 + 12492);
    FDPS_AT(i32, 0x643B8) = *(u32 *)(v5 + 12493);
    FDPS_AT(u8, 0x60010) = *(u8 *)(v5 + 12497);
    FDPS_AT(u8, 0x60158) = *(u8 *)(v5 + 12498);
    FDPS_AT(u8, 0x60008) = *(u8 *)(v5 + 12499);
    FDPS_AT(u8, 0x69D70) = *(u8 *)(v5 + 12500);
    free((void *)v5);
    (void)sub_2E6A0();
    (void)sub_2BC40();
    sub_1EAD0((intptr_t)saf_name);
    return sub_30A30(FDPS_AT(i32, 0x69CF4), 0);
}
