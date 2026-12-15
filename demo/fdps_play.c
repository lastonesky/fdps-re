/* fdps_play - real front end for the faithful reconstruction.
 *
 * Unlike fdps_demo (a hand-arranged title-menu demo), this program runs the
 * reconstructed DOS main() at 0x291F0 verbatim: LOGO -> title -> new game /
 * load -> scene dispatch -> field loop. The front end only supplies what the
 * DOS machine provided: a 320x200 indexed framebuffer, a frame ticker, and
 * a keyboard ring buffer. Game logic stays entirely in reconstruct/.
 *
 * Controls: arrows move / select, Enter confirms, Space advances dialogue,
 * Esc is passed through to the game as DOS scan code 1 (cancel/back), F1 opens
 * the original world map. Close the window to quit the front end.
 */

#define SOKOL_NO_ENTRY
#include <stdatomic.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "render.h"
#include "sokol_app.h"
#include "sokol_log.h"
#include "sokol_time.h"

extern uint8_t *fdps_orig_mem;
void fdps_dac_snapshot(uint8_t out[256 * 3]);
void fdps_vram_snapshot(uint8_t out[320 * 200]);
int fdps_game_main(int argc, char **argv, char **envp);
void fdps_platform_inject_key(int keycode);
void fdps_platform_release_key(int keycode);

static atomic_int game_ready = 0;
static atomic_int game_done = 0;
static pthread_t game_thread;
static uint32_t bgra[320 * 200];
static uint8_t dac_frame[256 * 3];
static uint8_t vram_frame[320 * 200];

/* Headless key script for regression runs: FDPS_KEYS=28,57,72 injects DOS
 * scan codes at a fixed cadence. Normal interactive play ignores this. */
static int script_keys[64];
static int script_count = 0;
static int script_pending_release = -1;
static int script_release_frame = 0;
static void parse_key_script(void) {
    const char *s = getenv("FDPS_KEYS");
    if (!s) return;
    while (*s && script_count < 64) {
        while (*s == ',' || *s == ' ') ++s;
        if (!*s) break;
        script_keys[script_count++] = atoi(s);
        while (*s && *s != ',') ++s;
    }
}

static void *run_game(void *arg) {
    (void)arg;
    int rc = fdps_game_main(0, NULL, NULL);
    fprintf(stderr, "fdps_play: reconstructed main returned %d\n", rc);
    atomic_store(&game_done, 1);
    return NULL;
}

static void publish(void) {
    if (!atomic_load(&game_ready) || !fdps_orig_mem) return;
    fdps_vram_snapshot(vram_frame);
    fdps_dac_snapshot(dac_frame);

    /* Diagnostic: auto-capture a frame that is overwhelmingly one dark-red
     * index (the "whole screen turns dark red" symptom). Logs scene id and
     * dialogue resource so we can identify which scene triggers it. */
    if (getenv("FDPS_RED_DETECT")) {
        static int red_dumped = 0;
        int red = 0;
        for (int i = 0; i < 320 * 200; ++i) {
            uint8_t p = vram_frame[i];
            if (p >= 41 && p <= 46) ++red;
        }
        if (red > 320 * 200 * 85 / 100 && !red_dumped) {
            int scene = *(int *)(fdps_orig_mem + 0x69CF4);
            fprintf(stderr, "REDFRAME: red=%d/64000 scene=%d\n", red, scene);
            FILE *f = fopen("/tmp/fdps_redframe.idx", "wb");
            if (f) { fwrite(vram_frame, 1, 64000, f); fclose(f); }
            f = fopen("/tmp/fdps_redframe.dac", "wb");
            if (f) { fwrite(dac_frame, 1, sizeof dac_frame, f); fclose(f); }
            red_dumped = 1;
        }
    }

    for (int i = 0; i < 320 * 200; ++i) {
        uint8_t p = vram_frame[i];
        uint8_t r = (uint8_t)((dac_frame[3 * p + 0] << 2) | (dac_frame[3 * p + 0] >> 4));
        uint8_t g = (uint8_t)((dac_frame[3 * p + 1] << 2) | (dac_frame[3 * p + 1] >> 4));
        uint8_t b = (uint8_t)((dac_frame[3 * p + 2] << 2) | (dac_frame[3 * p + 2] >> 4));
        bgra[i] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
    }
}

static void init_cb(void) {
    const char *game_dir = getenv("FDPS_GAME_DIR");
    if (!game_dir) game_dir = ".";
    if (chdir(game_dir) != 0) { perror("chdir <GAME_DIR>"); exit(1); }

    render_desc desc = { NULL, 320, 200, 3 };
    if (render_init(&desc) != 0) { fprintf(stderr, "render_init failed\n"); exit(1); }
    parse_key_script();

    /* fdps_game_main loads ../analysis relative to the game directory. */
    atomic_store(&game_ready, 1);
    pthread_create(&game_thread, NULL, run_game, NULL);
}

static void frame_cb(void) {
    static int frames = 0, injected = 0;
    ++frames;
    if (script_pending_release >= 0 && frames >= script_release_frame) {
        fdps_platform_release_key(script_pending_release);
        script_pending_release = -1;
    }
    static int interval = 0;
    if (!interval) { const char *iv = getenv("FDPS_KEY_INTERVAL"); interval = iv ? atoi(iv) : 120; }
    if (interval < 30) interval = 30;
    if (atomic_load(&game_ready) && injected < script_count && frames > 180 &&
        (frames - 180) % interval == 0) {
        int key = script_keys[injected++];
        int hb = fdps_orig_mem ? *(int *)(fdps_orig_mem + 0x70019) : -1;
        fdps_platform_inject_key(key);
        script_pending_release = key;
        script_release_frame = frames + 2;
        if (getenv("FDPS_KEY_DEBUG") && fdps_orig_mem) {
            /* ring head/tail live at guest 0x70019 / 0x7001D */
            int h = *(int *)(fdps_orig_mem + 0x70019);
            int t = *(int *)(fdps_orig_mem + 0x7001D);
            fprintf(stderr, "inject frame=%d key=%d before=%d head=%d tail=%d\n", frames, key, hb, h, t);
        }
    }
    publish();
    render_present(bgra, 320, 200);
    if (atomic_load(&game_done)) sapp_request_quit();
    /* Debug seam: dump the guest framebuffer once for headless verification. */
    static int dumped = 0, dump_at = 0;
    const char *path = getenv("FDPS_DUMP_VRAM");
    if (!dump_at) { const char *df = getenv("FDPS_DUMP_FRAME"); dump_at = df ? atoi(df) : 720; }
    if (path && !dumped && frames > dump_at && atomic_load(&game_ready) && fdps_orig_mem) {
        static int burst = 0, burst_n = 0;
        if (!burst_n) { const char *bn = getenv("FDPS_DUMP_BURST"); burst_n = bn ? atoi(bn) : 1; }
        if (burst < burst_n) {
            char idx[1024], dac[1024];
            snprintf(idx, sizeof idx, "%s_%d.idx", path, burst);
            snprintf(dac, sizeof dac, "%s_%d.dac", path, burst);
            FILE *f = fopen(idx, "wb");
            if (f) { fwrite(vram_frame, 1, 64000, f); fclose(f); }
            f = fopen(dac, "wb");
            if (f) { fwrite(dac_frame, 1, sizeof dac_frame, f); fclose(f); }
            ++burst;
        }
        if (burst >= burst_n) dumped = 1;
    }
}

static int dos_key(sapp_keycode k) {
    switch (k) {
    case SAPP_KEYCODE_UP:    return 72;
    case SAPP_KEYCODE_DOWN:  return 80;
    case SAPP_KEYCODE_LEFT:  return 75;
    case SAPP_KEYCODE_RIGHT: return 77;
    case SAPP_KEYCODE_ENTER: return 28;
    case SAPP_KEYCODE_SPACE: return 57;
    case SAPP_KEYCODE_ESCAPE:return 1;
    case SAPP_KEYCODE_F1:    return 59;
    case SAPP_KEYCODE_F2:    return 60;
    default: return 0;
    }
}

static void event_cb(const sapp_event *ev) {
    if (ev->type == SAPP_EVENTTYPE_KEY_DOWN && atomic_load(&game_ready)) {
        int k = dos_key(ev->key_code);
        if (k) fdps_platform_inject_key(k);
        /* PLATFORM-PATCH: Esc must reach the game (DOS scan code 1) so the
         * original LOAD/menu cancel logic runs and returns to the title menu.
         * The front end exits via the game's own Quit item or closing the
         * window, not by swallowing Esc. */
    }
    if (ev->type == SAPP_EVENTTYPE_KEY_UP && atomic_load(&game_ready)) {
        int k = dos_key(ev->key_code);
        if (k) fdps_platform_release_key(k);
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
    d.window_title = "FDPS - faithful reconstruction";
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
