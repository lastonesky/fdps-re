/* Minimal executable probe: render the FDPS title *menu* frame using only
 * reconstructed functions.  This is a harness (like check.c), not game logic.
 *
 * source of the drawing sequence: ../analysis/decomp/02A280.c lines 96-133
 * (the second while loop of sub_2A280, with v10=0 and all menu_flags=0).
 *
 * Output: shots/title.idx (64000 indexed pixels) + shots/title.dac (768 bytes
 * 6-bit DAC).  tools/fdps_shot.py converts these to a 320x200 RGB PNG.
 */

/* fdps_orig.h declares the original 3-arg main; keep the harness 2-arg. */
#define main fdps_original_main_decl
#include "fdps_orig.h"
#undef main
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* <GAME_DIR> / <REPO> per docs/METHODOLOGY.md; override with env vars. */
static const char *env_or(const char *name, const char *fallback) {
    const char *v = getenv(name);
    return v != NULL ? v : fallback;
}

int main(int argc, char **argv, char **envp) {
    (void)argc; (void)argv; (void)envp;

    fdps_platform_init("../analysis");
    /* Resolve the shot directory to an absolute path BEFORE chdir(<GAME_DIR>). */
    char shot_dir[1024];
    const char *repo = env_or("FDPS_REPO_DIR", ".");
    if (repo[0] == '/') {
        snprintf(shot_dir, sizeof shot_dir, "%s/shots", repo);
    } else {
        char cwd[512];
        if (getcwd(cwd, sizeof cwd) == NULL) { perror("getcwd"); return 2; }
        snprintf(shot_dir, sizeof shot_dir, "%s/%s/shots", cwd, repo);
    }
    mkdir(shot_dir, 0755);
    if (chdir(env_or("FDPS_GAME_DIR", "../FDPS")) != 0) {
        perror("chdir");
        return 2;
    }

    /* sub_2A110 -> sub_39700 calls strupr(a1), so names must be writable. */
    char vfs_name[16] = "MISC.VFS";
    char pal_name[16] = "StBoard.pal";
    char sel_name[16] = "StSel.cel";
    char board_name[16] = "StBoard.cel";
    intptr_t pal = sub_2A110(vfs_name, pal_name);
    sub_22F10((u8 *)pal, 0, 255, 0, 0, 0);
    free((void *)pal);

    intptr_t sel = sub_2A110(vfs_name, sel_name);
    intptr_t board = sub_2A110(vfs_name, board_name);

    u8 *fb = (u8 *)malloc(64000);
    if (fb == NULL) return 2;
    memset(fb, 0, 64000);

    /* sub_2D930(v20, 0, v21, 320, 0, 0, 0, 0) */
    sub_2D930(board, 0, (intptr_t)fb, 320, 0, 0, 0, 0);

    /* for i in 0..3: sub_2D930(v17, v14 + 3*i, v21, 320, 119, 17*i+72, 0, 0)
     * v10 = 0, menu_flags[] = 0 -> v14 = (i == 0) ? 1 : 0. */
    for (int i = 0; i < 4; ++i) {
        int v14 = (i == 0) ? 1 : 0;
        sub_2D930(sel, v14 + 3 * i, (intptr_t)fb, 320, 119, 17 * i + 72, 0, 0);
    }

    char path[1100];
    snprintf(path, sizeof path, "%s/title.idx", shot_dir);
    FILE *f = fopen(path, "wb");
    if (f == NULL) { perror(path); return 2; }
    fwrite(fb, 1, 64000, f);
    fclose(f);
    snprintf(path, sizeof path, "%s/title.dac", shot_dir);
    f = fopen(path, "wb");
    if (f == NULL) { perror(path); return 2; }
    fwrite(fdps_dac, 1, sizeof fdps_dac, f);
    fclose(f);

    printf("rendered title menu frame -> %s/title.idx + title.dac\n", shot_dir);
    free(fb);
    free((void *)sel);
    free((void *)board);
    return 0;
}
