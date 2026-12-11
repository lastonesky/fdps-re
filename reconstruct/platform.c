/* Minimal platform layer for the faithful reconstruction.
 * Everything that differs from the DOS original lives here. */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

u8 *fdps_orig_mem = NULL;
u8 fdps_dac[256 * 3];
static unsigned fdps_dac_index = 0;
static unsigned fdps_dac_component = 0;

void fdps_platform_init(const char *analysis_dir) {
    if (fdps_orig_mem) return;
    /* Original program addresses run from 0x10000 to 0x702A5; the VGA
     * framebuffer at 0xA0000 is mapped as a platform shim so screen writes
     * from reconstructed drawing code stay inside the emulated space. */
    fdps_orig_mem = (u8 *)calloc(0xB0000, 1);
    if (!fdps_orig_mem) { perror("calloc"); exit(1); }

    static const struct { unsigned base; const char *name; size_t max; } segs[] = {
        { 0x10000, "seg_010000.bin", 0x47D00 },
        { 0x60000, "seg_060000.bin", 0xC3C0  },
        { 0x70000, "seg_070000.bin", 0x54    },
    };
    for (unsigned i = 0; i < sizeof segs / sizeof segs[0]; ++i) {
        char path[1024];
        snprintf(path, sizeof path, "%s/%s", analysis_dir, segs[i].name);
        FILE *f = fopen(path, "rb");
        if (!f) { fprintf(stderr, "FDPS: cannot open %s\n", path); continue; }
        size_t n = fread(fdps_orig_mem + segs[i].base, 1, segs[i].max, f);
        fclose(f);
        printf("FDPS: mapped %s @0x%X (%zu bytes)\n", segs[i].name, segs[i].base, n);
    }
}

int fdps_platform_int386(int ax, void *regs_in, void *regs_out) {
    /* PLATFORM-PATCH: original main() uses int 10h AX=0x0013 (mode 13h) and
     * AX=0x0003 (text). There is no real-mode interrupt on the host; the
     * framebuffer is supplied by the host layer instead. */
    (void)regs_in; (void)regs_out;
    if ((ax & 0xFF) == 0x10)
        printf("FDPS: PLATFORM-PATCH int10h AH=%u ignored\n", (unsigned)((ax >> 8) & 0xFF));
    return 0;
}

/* PLATFORM-PATCH: Watcom int386x(ax, in, out, es) — the DOS CD-audio device
 * request uses AX=31h with three far pointers.  No real-mode interrupt on the
 * host; leave the request/result blocks untouched (the reconstructed code
 * reads their fields) and report success. */
int fdps_platform_int386x(int ax, void *regs_in, void *regs_out, void *es) {
    (void)regs_in; (void)regs_out; (void)es;
    if (ax != 0x31)
        printf("FDPS: PLATFORM-PATCH int386x AX=%u ignored\n", (unsigned)ax);
    return 0;
}

void fdps_platform_outp(unsigned port, unsigned value) {
    /* PLATFORM-PATCH: VGA DAC ports 0x3C8 (index) / 0x3C9 (data).
     * The original writes them with outp(); here they fill fdps_dac[] so the
     * palette can be verified against the decompilation and passed to a
     * modern renderer. */
    if (port == 968) {
        fdps_dac_index = value & 0xFF;
        fdps_dac_component = 0;
    } else if (port == 969) {
        unsigned pos = 3 * fdps_dac_index + fdps_dac_component;
        if (pos < sizeof fdps_dac) fdps_dac[pos] = (u8)(value & 0xFF);
        fdps_dac_component = (fdps_dac_component + 1) % 3;
    }
}

/* PLATFORM-PATCH: VGA vertical-retrace emulation for port 0x3DA (986), bit 3.
 * Two modes, both deterministic (no real-time dependency, golden-friendly):
 *   READY (default): always return bit 3 set. A lone `while((inp&8)==0);`
 *     wait exits on the first read. This is the legacy behaviour and keeps
 *     existing reconstruction tests unchanged.
 *   ALTERNATING: bit 3 flips on every read, starting set after reset. The
 *     original's full-vblank idiom `while((inp&8)==0); while((inp&8)!=0);`
 *     therefore consumes two reads and terminates. Paired loops are
 *     phase-closed (a full vblank ends with bit 3 back in the start state).
 * Callers that begin a new scene should fdps_platform_vsync_reset() so the
 * first read is predictable. */
static int fdps_vsync_alternating = 0;
static int fdps_vsync_phase = 0;   /* 0 -> bit set; 1 -> bit clear */

void fdps_platform_vsync_alternating(int enable) {
    fdps_vsync_alternating = enable ? 1 : 0;
    fdps_vsync_phase = 0;
}

void fdps_platform_vsync_reset(void) {
    fdps_vsync_phase = 0;
}

unsigned fdps_platform_inp(unsigned port) {
    if (port != 986)
        return 0;
    if (!fdps_vsync_alternating)
        return 8;                       /* READY: retrace bit always set */
    unsigned v = fdps_vsync_phase ? 0 : 8;
    fdps_vsync_phase ^= 1;
    return v;
}

/* PLATFORM-PATCH: Watcom j___delay(ms) -> _delay(ms).  Timing is not game
 * logic and the host has no DOS delay interrupt; captured golden frames are
 * taken at deterministic points, so a no-op keeps reconstruction testable. */
int j___delay(int a1) {
    (void)a1;
    return 0;
}

/* PLATFORM-PATCH: DOS/Watcom strupr is not in glibc; supply the same
 * in-place uppercase behaviour so the resource layer stays verbatim. */
char *strupr(char *s) {
    for (char *p = s; *p; ++p)
        if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');
    return s;
}

int fdps_stub(unsigned ea, const char *what) {
    fprintf(stderr, "FDPS: UNRECONSTRUCTED original function 0x%X (%s)\n", ea, what);
    abort();
}
