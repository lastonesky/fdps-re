/* RECONSTRUCTED (exact) — VFS resource layer, Stage 2
 * source: ../analysis/decomp/039700.c (sub_39700 @0x39700-0x39783)
 *         ../analysis/decomp/039820.c (sub_39820 @0x39820-0x3993A)
 *         ../analysis/decomp/039940.c (sub_39940 @0x39940-0x39A57)
 *         ../analysis/decomp/02A110.c (sub_2A110 @0x2A110-0x2A1B7)
 *
 * On-disk layout confirmed against tools/fdps_vfs.py:
 *   +5  u16 LE dir offset, +7 u32 LE count, entries 26 bytes from dir offset.
 *   index buffer: [0..3]=count, [4..16]=VFS filename, [17..]=directory.
 */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char *strupr(char *);

int sub_39700(intptr_t a1, u8 *a2) {
    u8 v4[16];
    int v6 = -1;
    int v5 = *a2;
    for (int i = 0; i < v5; ++i) {
        memcpy(v4, &a2[26 * i + 17], 13);
        /* DE-GUEST: the original uppercases a writable data-segment string.
         * Many host callers pass C literals; uppercase a local copy instead. */
        char name[512];
        snprintf(name, sizeof name, "%s", (const char *)a1);
        char *v2 = strupr(name);
        if (strcmp((char *)v4, v2) == 0)
            return i;
    }
    return v6;
}

u32 *sub_39820(intptr_t a1) {
    FILE *v3 = fdps_fopen_ci((const char *)a1, "rb");  /* DOS case-insensitive */
    u32 *v5 = NULL;
    if (v3 != 0) {
        u32 v4;
        i16 v6;
        fseek(v3, 7, 0);
        fread(&v4, 4, 1, v3);
        fseek(v3, 5, 0);
        fread(&v6, 2, 1, v3);
        v5 = (u32 *)malloc(26 * v4 + 17);
        if (v5 != NULL) {
            memset(v5, 0, 17);
            v5[0] = v4;
            int v1 = strlen((const char *)a1);
            memcpy(v5 + 1, (const void *)a1, v1);
            fseek(v3, v6, 0);
            fread((char *)v5 + 17, 26 * v4, 1, v3);
        }
        fclose(v3);
    }
    return v5;
}

intptr_t sub_39940(const char *a1, intptr_t a2) {
    char v3[16];
    /* a2 is a malloc'd index buffer pointer, not an original linear address. */
    int v4 = sub_39700((intptr_t)a1, (u8 *)(intptr_t)a2);
    intptr_t v7 = 0;
    if (v4 == -1) {
        printf("Can't find the string: %s\n", a1);
    } else {
        memcpy(v3, (const void *)(a2 + 4), 13);
        FILE *v8 = fdps_fopen_ci(v3, "rb");  /* DOS case-insensitive */
        if (v8 != 0) {
            int v5 = (int)*(u32 *)(a2 + 26 * v4 + 30);
            /* resource pointers are stored in u32 globals by callers -> must
             * live in the low 4 GiB on a 64-bit host */
            v7 = (intptr_t)fdps_malloc32(v5);
            if (v7 != 0) {
                int v6 = (int)*(u32 *)(a2 + 26 * v4 + 39);
                fseek(v8, v6, 0);
                fread((void *)v7, v5, 1, v8);
            } else {
                printf("Can't allocate memory for VFS_file: %s(%dbytes)\n", a1, v5);
            }
            fclose(v8);
        } else {
            printf("Can't open the source VFS_file: %s\n", v3);
        }
    }
    return v7;
}

intptr_t sub_2A110(const char *a1, const char *a2) {
    u32 *v3 = sub_39820((intptr_t)a1);
    if (v3 == NULL) {
        printf("file not found: '%s'\n", a1);
        exit(1);
    }
    intptr_t v4 = sub_39940(a2, (intptr_t)v3);
    if (v4 == 0) {
        /* Original: sub_56510(v3, a2, &v4) — the callee ignores its args. */
        (void)sub_56510();
        exit(1);
    }
    free(v3);
    return v4;
}
