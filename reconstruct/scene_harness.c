/* Scene replay harness — drives reconstructed functions to render a stable
 * frame and exports the 0xA0000 indexed framebuffer + DAC for golden diff.
 *
 * This is a HARNESS (like check.c / title_probe.c), not game logic. It supplies
 * the DOS runtime services the reconstruction lacks: a frame-counter ticker
 * (IRQ0 emulation) and scripted keyboard injection. Non-pixel platform paths
 * (CD check, video playback, audio) are handled by the existing platform shim
 * and are not driven here.
 *
 * Usage: scene_harness <scene> [game_dir] [out_dir]
 *   scene: title | field_spawn
 * Output: <out_dir>/<scene>.idx (64000 bytes) + <scene>.dac (768 bytes)
 */
#define main fdps_original_main_decl
#include "fdps_orig.h"
#undef main
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

static const char *env_or(const char *n, const char *fb) {
    const char *v = getenv(n);
    return v ? v : fb;
}

/* Inject a key into the original ring buffer at 0x7000F (head 0x70019,
 * tail 0x7001D). Matches sub_5652E's consumer exactly. Used by interactive
 * scenes (intro/move); title/field_spawn render without input. */
static void inject_key(int keycode) __attribute__((unused));
static void inject_key(int keycode) {
    int head = FDPS_AT(i32, 0x70019);
    FDPS_PTR(char, 0x7000F)[head] = (char)keycode;
    FDPS_AT(i32, 0x70019) = (head + 1) % 10;
}

static void export_frame(const char *dir, const char *name) {
    char path[1200];
    snprintf(path, sizeof path, "%s/%s.idx", dir, name);
    FILE *f = fopen(path, "wb");
    if (!f) { perror(path); return; }
    fwrite(FDPS_PTR(void, 0xA0000), 1, 64000, f);
    fclose(f);
    snprintf(path, sizeof path, "%s/%s.dac", dir, name);
    f = fopen(path, "wb");
    if (!f) { perror(path); return; }
    fwrite(fdps_dac, 1, sizeof fdps_dac, f);
    fclose(f);
    printf("harness: exported %s frame -> %s/%s.idx + .dac\n", name, dir, name);
}

/* ---- title: the title-menu frame, rendered by the exact draw sequence
 * from sub_2A280 (decomp lines 96-133) via reconstructed primitives. ---- */
static void render_title(const char *dir) {
    char vfs[16] = "MISC.VFS";
    char pal[16] = "StBoard.pal";
    char sel[16] = "StSel.cel";
    char board[16] = "StBoard.cel";
    intptr_t p = sub_2A110(vfs, pal);
    sub_22F10((u8 *)p, 0, 255, 0, 0, 0);
    free((void *)p);
    intptr_t s = sub_2A110(vfs, sel);
    intptr_t b = sub_2A110(vfs, board);
    if (getenv("FDPS_DUMP_UNITS")) {
        int n = FDPS_AT(i32, 0x60150);
        fprintf(stderr, "units=%d base=0x%x d64114=%d\n", n, FDPS_AT(u32, 0x69CD8), FDPS_AT(i32, 0x64114));
        for (int k = 0; k < n && k < 8; ++k) {
            u8 *u = FDPS_PTR(u8, FDPS_AT(u32, 0x69CD8) + 80 * k);
            fprintf(stderr, "  u[%d]: x=%d y=%d dir=%d spr=%d f5=%02x f6=%02x f38=%d\n",
                    k, u[0], u[1], u[2], u[7], u[5], u[6], u[38]);
        }
    }
    memset(FDPS_PTR(void, 0xA0000), 0, 64000);
    sub_2D930(b, 0, (intptr_t)FDPS_PTR(void, 0xA0000), 320, 0, 0, 0, 0);
    for (int i = 0; i < 4; ++i)
        sub_2D930(s, (i == 0 ? 1 : 0) + 3 * i,
                  (intptr_t)FDPS_PTR(void, 0xA0000), 320, 119, 17 * i + 72, 0, 0);
    free((void *)s);
    free((void *)b);
    export_frame(dir, "title");
}

/* ---- field_spawn: load map units then redraw the map one frame.
 * Requires Field.vfs / mapNN.cod in the game dir; if the resource path is
 * unavailable the reconstructed loader aborts (fdps_stub), so this path is
 * only exercised when the data is present. ---- */
static int render_field_common(const char *dir, const char *base,
                               int def_scene, int def_cx, int def_cy) {
    /* Resource init (palettes/CEL/FON) -> map init (loads mapNN.dat, units
     * via sub_22BB0) -> redraw one frame -> export. Scene/camera overridable
     * via env so a golden frame's exact map state can be located by enumeration.
     * Golden field_spawn = scene 32 / camera (48,120), 95.8% exact pixels. */
    int scene = def_scene;
    const char *se = getenv("FDPS_SCENE");
    if (se) scene = atoi(se);
    sub_29630(0);
    /* PLATFORM-PATCH: the original sets the VGA DAC via a BIOS int 10h in
     * sub_29630. On the host, drive the DAC through the reconstructed
     * sub_22F10 with the loaded FDE.PAL, as title_probe already does. */
    sub_22F10((u8 *)(intptr_t)FDPS_AT(u32, 0x643CC), 0, 255, 0, 0, 0);
    FDPS_AT(i32, 0x69CF4) = scene;     /* scene id (FDPS_SCENE) */
    FDPS_AT(i32, 0x69CF0) = 0;
    /* Full chapter init (sub_23B90 creates the party unit) vs bare map load.
     * The original calls funcs_2A82E[scene](); for scene 0 that is sub_20E60. */
    if (getenv("FDPS_CHAPTER_INIT")) {
        /* Minimal chapter-0 setup: sub_20E60 creates the party via sub_23B90(0)
         * then loads the map. Skip sub_21620 (icon/portrait setup, 274 lines)
         * and sub_20C30 (teardown) which are not needed for sprite rendering. */
        extern int sub_23B90(int);
        FDPS_AT(i32, 0x64114) = 0;         /* new game: empty party */
        (void)sub_23B90(0);                /* create the hero */
        (void)sub_22720();                 /* load map */
    } else {
        (void)sub_22720();
    }
    /* Opt-in smoke test of the reconstructed chapter event interpreter.
     * Off by default: it drives vsync loops and SAF playback that the golden
     * field scenes deliberately skip. */
    if (getenv("FDPS_RUN_21620")) {
        const char *icon = getenv("FDPS_21620_ICON");
        if (!icon) icon = "ICON00.DAT";
        fprintf(stderr, "RUN_21620: calling sub_21620(\"%s\")\n", icon);
        int rc = sub_21620(icon);
        fprintf(stderr, "RUN_21620: returned %d\n", rc);
    }
    /* Camera must be set AFTER sub_22720 (which zeroes it). */
    { const char *cx = getenv("FDPS_CAMX"), *cy = getenv("FDPS_CAMY");
      FDPS_AT(i32, 0x69CE4) = cx ? atoi(cx) : def_cx;
      FDPS_AT(i32, 0x69CE0) = cy ? atoi(cy) : def_cy; }
    { const char *px = getenv("FDPS_PLAYX"), *py = getenv("FDPS_PLAYY");
      if (px) FDPS_AT(i32, 0x69CD4) = atoi(px);   /* player world X (pixels) */
      if (py) FDPS_AT(i32, 0x69CCC) = atoi(py); } /* player world Y (pixels) */
    if (getenv("FDPS_DUMP_UNITS")) {
        int n = FDPS_AT(i32, 0x60150);
        fprintf(stderr, "units=%d base=0x%x d64114=%d\n", n, FDPS_AT(u32, 0x69CD8), FDPS_AT(i32, 0x64114));
        for (int k = 0; k < n && k < 8; ++k) {
            u8 *u = FDPS_PTR(u8, FDPS_AT(u32, 0x69CD8) + 80 * k);
            fprintf(stderr, "  u[%d]: x=%d y=%d dir=%d spr=%d f5=%02x f6=%02x f38=%d\n",
                    k, u[0], u[1], u[2], u[7], u[5], u[6], u[38]);
        }
    }
    memset(FDPS_PTR(void, 0xA0000), 0, 64000);
    sub_2BC40();                       /* full map redraw */
    char name[64];
    if (getenv("FDPS_SCENE")) snprintf(name, sizeof name, "%s_%d", base, scene);
    else snprintf(name, sizeof name, "%s", base);
    export_frame(dir, name);
    return 0;
}
static int render_field_spawn(const char *dir) { return render_field_common(dir, "field_spawn", 32, 48, 120); }
/* golden intro_line0 = scene 32 / camera (24,72), 95.57% exact (enumerated).
 * Remaining diff is two unit sprites (event/unit-table state). */
static int render_intro_line0(const char *dir) { return render_field_common(dir, "intro_line0", 32, 24, 72); }
/* field_move: field map + a dialogue box. The golden frame shows the story
 * line "愿我以神力護持..." in the bottom box. Token index is enumerated via
 * FDPS_DLGTOKEN over TXT00 (0x643D0); default finds the best match. */
static int render_field_move(const char *dir) {
    int rc = render_field_common(dir, "field_move_base", 32, 48, 120);
    const char *te = getenv("FDPS_DLGTOKEN");
    if (te) {
        int tok = atoi(te);
        /* a3=697418 (0xAA2CA) is the bottom dialogue-box VRAM offset;
         * a4=320 pitch, a5=208 box height, a7=109 palette/flags. */
        sub_1FF30((intptr_t)FDPS_AT(u32, 0x643D0), tok, 697418, 320, 208, 0, 109);
        export_frame(dir, "field_move");
    }
    return rc;
}

int main(int argc, char **argv, char **envp) {
    (void)envp;
    if (argc < 2) {
        fprintf(stderr, "usage: scene_harness <scene> [game_dir] [out_dir]\n");
        return 2;
    }
    const char *scene = argv[1];

    fdps_platform_init("../analysis");
    char out[1024];
    const char *repo = env_or("FDPS_REPO_DIR", ".");
    if (repo[0] == '/') snprintf(out, sizeof out, "%s/shots", repo);
    else {
        char cwd[512]; getcwd(cwd, sizeof cwd);
        snprintf(out, sizeof out, "%s/%s/shots", cwd, repo);
    }
    mkdir(out, 0755);
    const char *gdir = (argc > 2) ? argv[2] : env_or("FDPS_GAME_DIR", "../FDPS");
    if (chdir(gdir) != 0) { perror(gdir); return 2; }

    /* DOS IRQ0 frame-counter emulation: starts at a deterministic value. */
    FDPS_AT(i32, 0x69D64) = 0;
    /* IRQ0 simulation; period configurable via FDPS_TICKER_US for faster smoke runs. */
    {
        const char *te = getenv("FDPS_TICKER_US");
        if (!getenv("FDPS_NO_TICKER"))
            fdps_platform_ticker_start(te ? atoi(te) : 16000);
    }

    int rc = 0;
    if (strcmp(scene, "title") == 0) {
        render_title(out);
    } else if (strcmp(scene, "field_spawn") == 0) {
        rc = render_field_spawn(out);
    } else if (strcmp(scene, "intro_line0") == 0) {
        rc = render_intro_line0(out);
    } else if (strcmp(scene, "field_move") == 0) {
        rc = render_field_move(out);
    } else {
        fprintf(stderr, "harness: unknown scene '%s'\n", scene);
        rc = 2;
    }

    fdps_platform_ticker_stop();
    return rc;
}
