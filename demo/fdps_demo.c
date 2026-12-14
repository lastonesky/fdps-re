/* fdps_demo - playable title-menu demo built ONLY from reconstructed code.
 *
 * Every visual byte comes from the faithful reconstruction:
 *   sub_2A110 (VFS) -> sub_22F10 (DAC) -> sub_2D930 -> sub_5664B -> sub_5677D
 * The same chain produces reconstruct/shots/title.png, which matches the
 * DOSBox-X original golden 0/64000 pixels.
 *
 * The sokol backend and render.h are reused verbatim from FD2 port3
 * (the proven 320x200 BGRA presentation seam).
 *
 * Controls: Up/Down select menu item, Enter highlights, Escape quits.
 * Paths: the demo binary is installed into <GAME_DIR> (FDPS/) and run from
 * there; <GAME_DIR> = cwd (override FDPS_GAME_DIR), <REPO> = parent of
 * <GAME_DIR> (override FDPS_REPO), i.e. analysis lives at ../analysis.
 */

#define SOKOL_NO_ENTRY
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "render.h"
#include "sokol_app.h"
#include "sokol_log.h"
#include "sokol_time.h"

/* Original reconstructed functions from ../reconstruct/fdps_orig.h */
extern uint8_t fdps_dac[256 * 3];
void fdps_platform_init(const char *analysis_dir);
/* Reconstructed resources use fdps_malloc32 (low-4GiB mmap); free them with
 * the matching shim, not libc free(). */
void fdps_free32(void *p);
intptr_t sub_2A110(const char *a1, const char *a2);
int sub_22F10(uint8_t *a1, int a2, int a3, int a4, int a5, int a6);
int sub_2D930(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7, char a8);

static uint8_t fb[320 * 200];
static uint32_t bgra[320 * 200];
static int selected = 0;
static int dirty = 1;

static void render_title(void) {
    char n_vfs[16] = "MISC.VFS", n_pal[16] = "StBoard.pal";
    char n_sel[16] = "StSel.cel", n_board[16] = "StBoard.cel";
    intptr_t pal = sub_2A110(n_vfs, n_pal);
    sub_22F10((uint8_t *)pal, 0, 255, 0, 0, 0);
    fdps_free32((void *)pal);

    intptr_t sel = sub_2A110(n_vfs, n_sel);
    intptr_t board = sub_2A110(n_vfs, n_board);
    memset(fb, 0, sizeof fb);
    sub_2D930(board, 0, (intptr_t)fb, 320, 0, 0, 0, 0);
    for (int i = 0; i < 4; ++i) {
        int v14 = (i == selected) ? 1 : 0;
        sub_2D930(sel, v14 + 3 * i, (intptr_t)fb, 320, 119, 17 * i + 72, 0, 0);
    }
    fdps_free32((void *)sel);
    fdps_free32((void *)board);
    dirty = 0;
}

static void publish(void) {
    for (int i = 0; i < 320 * 200; ++i) {
        uint8_t idx = fb[i];
        /* DOSBox expands 6-bit DAC as (v<<2)|(v>>4) */
        uint8_t r = (uint8_t)((fdps_dac[3 * idx + 0] << 2) | (fdps_dac[3 * idx + 0] >> 4));
        uint8_t g = (uint8_t)((fdps_dac[3 * idx + 1] << 2) | (fdps_dac[3 * idx + 1] >> 4));
        uint8_t b = (uint8_t)((fdps_dac[3 * idx + 2] << 2) | (fdps_dac[3 * idx + 2] >> 4));
        /* render_sokol.c shader samples 0x00RRGGBB (FD2 fd2_video.c contract). */
        bgra[i] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
    }
}

static void init_cb(void) {
    const char *game_dir = getenv("FDPS_GAME_DIR");
    const char *repo = getenv("FDPS_REPO");
    if (game_dir == NULL) game_dir = ".";
    if (repo == NULL) repo = "..";

    char analysis[512];
    snprintf(analysis, sizeof analysis, "%s/%s/analysis", game_dir, repo);
    fdps_platform_init(analysis);
    if (chdir(game_dir) != 0) { perror("chdir <GAME_DIR>"); exit(1); }

    render_desc desc = { NULL, 320, 200, 3 };
    if (render_init(&desc) != 0) { fprintf(stderr, "render_init failed\n"); exit(1); }
    render_title();
    publish();
}

static void frame_cb(void) {
    if (dirty) { render_title(); publish(); }
    render_present(bgra, 320, 200);
}

static void event_cb(const sapp_event *ev) {
    if (ev->type == SAPP_EVENTTYPE_KEY_DOWN) {
        switch (ev->key_code) {
        case SAPP_KEYCODE_UP:
            selected = (selected + 3) % 4; dirty = 1; break;
        case SAPP_KEYCODE_DOWN:
            selected = (selected + 1) % 4; dirty = 1; break;
        case SAPP_KEYCODE_ESCAPE:
            sapp_request_quit(); break;
        default: break;
        }
    }
    if (ev->type == SAPP_EVENTTYPE_QUIT_REQUESTED) render_shutdown();
}

static void cleanup_cb(void) { render_shutdown(); }

static sapp_desc make_desc(void) {
    sapp_desc d;
    memset(&d, 0, sizeof d);
    d.init_cb = init_cb;
    d.frame_cb = frame_cb;
    d.event_cb = event_cb;
    d.cleanup_cb = cleanup_cb;
    d.width = 320 * 3;
    d.height = 200 * 3;
    d.window_title = "FDPS - faithful reconstruction (title demo)";
    d.gl.major_version = 3;
    d.gl.minor_version = 3;
    d.logger.func = slog_func;
    return d;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    sapp_desc desc = make_desc();
    sapp_run(&desc);
    return 0;
}
