/* RECONSTRUCTED structure (exact control flow; heavy-effect callees stubbed)
 * source: ../analysis/decomp/02A280.c (sub_2A280 @0x2A280-0x2A91F)
 *
 * Title/LOGO/menu loop. Save validity is checked with the reconstructed
 * sub_56627/sub_56608. Menu selection returns v10 (0=new,1=load,2=system,
 * 3=quit). All original framebuffer addresses and key codes are preserved. */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* PLATFORM-PATCH — sub_30CB0 @0x30CB0-0x30DA7 (video sequence).
 * The original installs a DOS interrupt hook, waits for a key, then
 * spawnlp()s fd.exe to play <name>.Vid/.Aud. Neither DOS spawn nor the
 * interrupt hook exist on the host; the observable effects (palette fade,
 * VRAM clear, audio reinit) are preserved. */
void sub_56560(void) { /* DOS interrupt-vector hook: no host equivalent */ }
void sub_30CB0(const char *a1) {
    (void)a1;
    (void)sub_3C217();
    u8 *pal = (u8 *)(intptr_t)FDPS_AT(u32, 0x643CC);
    if (pal) sub_22F10(pal, 0, 255, -64, -64, -64);
    memset(FDPS_PTR(void, 0xA0000), 0, 64000);
    if (pal) sub_22F10(pal, 0, 255, 0, 0, 0);
    sub_56560();
    (void)sub_30270(25);
}

int sub_2A280(void) {
    int v10 = 0, v13 = 0, v12 = 0;
    int v3_gfx[5];
    u8 menu_flags[4] = {0, 0, 0, 0};
    int v25 = 0, v26 = 0, v15 = 0;

    (void)sub_56523(0);
    FDPS_AT(u8, 0x60159) = 1;
    FDPS_AT(i32, 0x64110) = 0;

    /* Save-file validity check (exact reconstructed functions) */
    FILE *fp = fopen("FDE.SAV", "rb");
    if (fp != 0) {
        u8 *buf = malloc(22987);
        if (fread(buf, 1, 22987, fp) == 22987) {
            sub_56627(buf, 22987);
            u8 *v19 = buf + 12483;
            if (sub_56608(buf, 22987) == (int)*(u32 *)(buf + 22983) && v19[2] != 255)
                menu_flags[1] = 0; /* original: *((WORD*)&v22+1) = 0 */
        }
        free(buf);
        fclose(fp);
    }

    while (v25 == 0) {
        (void)sub_3C217();
        v13 = 0;
        intptr_t pal = (intptr_t)sub_2A110("MISC.VFS", "DYNASTY.PAL");
        /* DE-GUEST: fx[0] is a u32 field in FDPS_EffectCtx, so the scratch
         * buffer must live below 4 GiB (same convention as VFS resources). */
        v3_gfx[0] = (int)(intptr_t)fdps_malloc32(86400);
        v3_gfx[1] = 368; v3_gfx[2] = 248; v3_gfx[3] = 24; v3_gfx[4] = 24;
        intptr_t logo = (intptr_t)sub_2A110("MISC.VFS", "LOGO.SAF");
        intptr_t v8[3] = {0, 0, logo};
        sub_14540(v8, 1);
        sub_22F10((u8 *)pal, 0, 255, 0, 0, 0);
        free((void *)pal);

        /* Original sub_21620 passes a 9-word effect context (see sub_20C30):
         * [0] buffer, [1/2] size, [3/4] tile, [5] SAF base, [6] frame. */
        FDPS_EffectCtx fx = {0};
        fx[0] = (u32)v3_gfx[0];
        fx[1] = 368; fx[2] = 248; fx[3] = 24; fx[4] = 24;
        fx[5] = (u32)logo;
        fx[6] = 0; fx[7] = 0; fx[8] = 0;
        while (v13 == 0) {
            sub_14140(fx, 1);
            fx[6] = (u32)v8[0];   /* advance to the frame SAF state selected */
            v13 = sub_14540(v8, 0);
            if ((u8)sub_5652E() < 0x80u) v13 = 1;
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            sub_2F080((intptr_t)v3_gfx[0] + 8856, 368, 0xA0000, 320, 320, 200);
            while (v12 == FDPS_AT(i32, 0x69D64)) ;
            v12 = FDPS_AT(i32, 0x69D64);
        }
        free((void *)(intptr_t)v3_gfx[0]);
        free((void *)logo);
        if (getenv("FDPS_KEY_DEBUG")) fprintf(stderr, "title: LOGO loop exited\n");
        v13 = 0;

        char fde_name[16];
        sprintf(fde_name, "FD%d", v26 + 1);
        sub_30CB0(fde_name);
        FDPS_AT(u8, 0x60008) = 1;
        sub_30960(1);

        while (v13 == 0) {
            /* IDA strings: 0x61e41 "fieStSel.cel"+3 -> "StSel.cel",
             *             0x61e4e "ndStBoard.cel"+2 -> "StBoard.cel".
             * sub_2A110 uppercases its args via strupr -> writable buffers. */
            char n_vfs[16] = "MISC.VFS", n_sel[16] = "StSel.cel";
            char n_board[16] = "StBoard.cel", n_pal[16] = "StBoard.pal";
            intptr_t sel = (intptr_t)sub_2A110(n_vfs, n_sel);
            intptr_t board = (intptr_t)sub_2A110(n_vfs, n_board);
            intptr_t pal2 = (intptr_t)sub_2A110(n_vfs, n_pal);
            sub_22F10((u8 *)pal2, 0, 255, 0, 0, 0);
            intptr_t v21 = (intptr_t)malloc(64000);
            int v27 = 0;
            v15 = 1500;
            if (getenv("FDPS_KEY_DEBUG")) fprintf(stderr, "title: menu loop entered\n");
            while (v27 == 0) {
                int v23 = (u8)sub_5652E();
                if (getenv("FDPS_KEY_DEBUG") && v23 != 0xFF)
                    fprintf(stderr, "title menu key=%d selected=%d\n", v23, v10);
                if ((v23 == 28 || v23 == 57) && menu_flags[v10] == 0) {
                    v27 = 1;
                } else if (v23 == 72) {
                    v10 = (v10 + 3) % 4;
                } else if (v23 == 80) {
                    v10 = (v10 + 1) % 4;
                }
                memset((void *)v21, 0, 64000);
                sub_2D930(board, 0, v21, 320, 0, 0, 0, 0);
                for (int i = 0; i < 4; ++i) {
                    int v14 = (v10 == i) ? 1 : menu_flags[i];
                    sub_2D930(sel, v14 + 3 * i, v21, 320, 119, 17 * i + 72, 0, 0);
                }
                while ((fdps_platform_inp(986) & 8) == 0) ;
                while ((fdps_platform_inp(986) & 8) != 0) ;
                memmove(FDPS_PTR(void, 0xA0000), (const void *)v21, 64000);
                while (v12 == FDPS_AT(i32, 0x69D64)) ;
                v12 = FDPS_AT(i32, 0x69D64);
                if (--v15 == 0) v27 = 1;
            }
            for (int i = 0; i < 10; ++i) {
                while ((fdps_platform_inp(986) & 8) == 0) ;
                sub_22F10((u8 *)pal2, 0, 255, -6 * i, -6 * i, -6 * i);
                while (v12 == FDPS_AT(i32, 0x69D64)) ;
                v12 = FDPS_AT(i32, 0x69D64);
            }
            memset(FDPS_PTR(void, 0xA0000), 0, 64000);
            free((void *)sel); free((void *)board); free((void *)v21);
            free((void *)pal2);
            sub_22F10((u8 *)(intptr_t)FDPS_AT(u32, 0x643CC), 0, 255, 0, 0, 0);

            if (v15 != 0) {
                if (v10 != 0) {
                    if (v10 == 1) {
                        intptr_t v16 = (intptr_t)malloc(64000);
                        memset((void *)v16, 0, 64000);
                        v13 = sub_24460(v16);
                        if (v13 == -1) v13 = 0;
                        free((void *)v16);
                        FDPS_AT(u8, 0x60131) = 1;
                        if (v13 == 1) v13 = sub_30F80(FDPS_AT(i32, 0x69DA0));
                    } else if (v10 == 2) {
                        sub_23DF0();
                        v13 = 1;
                    } else {
                        v13 = 1;
                        FDPS_AT(u8, 0x643EB) = 1;
                    }
                } else {
                    FDPS_AT(i32, 0x64114) = 0;
                    FDPS_AT(i32, 0x69CF4) = 0;
                    FDPS_AT(u8, 0x60158) = 0;
                    funcs_2A82E();
                    FDPS_AT(u8, 0x60158) = 1;
                    v13 = 1;
                }
                FDPS_AT(i32, 0x69CD0) = 1;
            }
            if (v15 == 0) v13 = 1;
        }
        if (v15 != 0) v25 = 1;
        v26 = (v26 + 1) % 2;
    }
    return v10;
}
