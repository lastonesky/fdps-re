/* RECONSTRUCTED (exact except marked platform patches)
 * source: ../analysis/decomp/0291F0.c (main @0x291F0-0x292EE)
 *
 * String addresses were taken from the original segment image:
 *   0x61BE0 "DISK.NO", 0x61C30 "Disk.no", 0x61C2C "rt", 0x61C37 "%s". */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char **argv, char **envp) {
    (void)argc; (void)argv; (void)envp;
    int v3, v4, v5, v6, v12;
    u16 v10[14] = {0};
    char v11;

    /* PLATFORM-PATCH: load the original data image so 0x60000.. addresses
     * used by the reconstructed functions keep their original meaning. */
    fdps_platform_init("../analysis");

    if (access(FDPS_PTR(const char, 0x61BE0), 0) != 0) {
        printf("\nCan't found file 'Disk.No' !!!\a\n");
        printf("Please use install function.\n");
        exit(1);
    }
    FILE *fp = fopen(FDPS_PTR(const char, 0x61C30), FDPS_PTR(const char, 0x61C2C));
    fscanf(fp, FDPS_PTR(const char, 0x61C37), &v11);
    fscanf(fp, FDPS_PTR(const char, 0x61C37), &v11);
    fscanf(fp, FDPS_PTR(const char, 0x61C37), FDPS_PTR(char, 0x643E8));
    v3 = fclose(fp);

    FDPS_AT(i32, 0x69D54) = -1;
    v12 = (i16)sub_3C3A6(v3);
    if (v12 != 1) {
        printf("Fatal error: CDROM is not install!!!\a\n");
        printf("Check your CDROM please!!!\n");
        exit(1);
    }
    v4 = sub_30270(25);
    sub_29630(v4);

    v10[0] = 19;
    fdps_platform_int386(16, v10, v10);   /* PLATFORM-PATCH: int 10h, mode 13h */

    FDPS_AT(i32, 0x69CF0) = 0;
    FDPS_AT(i32, 0x69CDC) = 0;
    FDPS_AT(u8,  0x643EB) = 0;
    FDPS_AT(i32, A_GAME_STATE) = 0;

    v5 = sub_2A280();
    while (FDPS_AT(u8, 0x643EB) == 0) {
        sub_2B870();
        v5 = FDPS_AT(i32, A_GAME_STATE);
        if (FDPS_AT(i32, A_GAME_STATE) != 0) {
            if ((unsigned)FDPS_AT(i32, A_GAME_STATE) <= 1) {
                sub_2A920();
                v5 = sub_2A280();
            } else if (FDPS_AT(i32, A_GAME_STATE) == 2) {
                /* STUB: original calls funcs_29371[g_scene_id](); the table
                 * holds original machine code that is not reconstructed. */
                fdps_stub(A_SCENE_FN_TABLE + 4 * (unsigned)FDPS_AT(i32, A_SCENE_ID),
                          "funcs_29371");
                v6 = 0; /* unreachable */
                v5 = sub_30F80(v6);
            }
        }
        FDPS_AT(i32, A_GAME_STATE) = 0;
    }
    (void)sub_29410(v5);  /* original: v7 = sub_29410(v5), v7 ignored */
    (void)sub_30330();    /* original passes v7, ignored by callee */
    (void)sub_3C217();
    v10[0] = 3;
    fdps_platform_int386(16, v10, v10);   /* PLATFORM-PATCH: int 10h, text mode */
    return printf("\nThank you for playing Flame Dragon Plus!! \n\n");
}
