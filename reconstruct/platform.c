/* Minimal platform layer for the faithful reconstruction.
 * Everything that differs from the DOS original lives here. */
#define FDPS_IMPL  /* keep real free() here; fdps_free32() dispatches to it */
#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

u8 *fdps_orig_mem = NULL;
u8 fdps_dac[256 * 3];
static unsigned fdps_dac_index = 0;
static unsigned fdps_dac_component = 0;
/* The original is single-threaded and writes the DAC with outp(). The C port
 * renders from a second thread, so a fade seen half-written yields wrong
 * colours. outp() still writes fdps_dac byte-by-byte (golden-compatible);
 * callers bracket a whole palette update in begin/end, and the renderer takes
 * a mutex-protected snapshot instead of reading the live array. */
static pthread_mutex_t fdps_dac_lock = PTHREAD_MUTEX_INITIALIZER;

static pthread_mutex_t fdps_vram_lock = PTHREAD_MUTEX_INITIALIZER;

void fdps_dac_begin(void) { pthread_mutex_lock(&fdps_dac_lock); }
void fdps_dac_end(void)   { pthread_mutex_unlock(&fdps_dac_lock); }
void fdps_dac_snapshot(u8 out[256 * 3]) {
    pthread_mutex_lock(&fdps_dac_lock);
    memcpy(out, fdps_dac, 256 * 3);
    pthread_mutex_unlock(&fdps_dac_lock);
}

void fdps_vram_begin(void) { pthread_mutex_lock(&fdps_vram_lock); }
void fdps_vram_end(void)   { pthread_mutex_unlock(&fdps_vram_lock); }
void fdps_vram_snapshot(u8 out[320 * 200]) {
    pthread_mutex_lock(&fdps_vram_lock);
    memcpy(out, fdps_orig_mem + 0xA0000, 320 * 200);
    pthread_mutex_unlock(&fdps_vram_lock);
}

void fdps_platform_init(const char *analysis_dir) {
    if (fdps_orig_mem) return;
    /* Original program addresses run from 0x10000 to 0x702A5; the VGA
     * framebuffer at 0xA0000 is mapped as a platform shim so screen writes
     * from reconstructed drawing code stay inside the emulated space. */
    /* 0x100000: 0x00000-0xA0000 original image + VGA, 0xC0000+ reserved
     * for harness scratch buffers used as linear addresses. */
    fdps_orig_mem = (u8 *)calloc(0x100000, 1);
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
 *   READY (default): bit 3 initially set, so a lone `while((inp&8)==0);`
 *     exits on the first read (legacy behaviour). DEADLOCK GUARD: if the
 *     same value is read VSYNC_GUARD times in a row, bit 3 auto-flips. This
 *     lets a `while((inp&8)!=0);` wait (which the pure-constant legacy shim
 *     would hang on) escape without requiring the caller to switch modes.
 *   ALTERNATING: bit 3 flips on every read, starting set after reset. The
 *     original's full-vblank idiom `while((inp&8)==0); while((inp&8)!=0);`
 *     consumes two reads and terminates; paired loops stay phase-closed.
 * Callers starting a new scene should fdps_platform_vsync_reset() so the
 * first read is predictable. */
#define VSYNC_GUARD 4
static int fdps_vsync_alternating = 0;
static int fdps_vsync_phase = 0;   /* 0 -> bit set; 1 -> bit clear */
static int fdps_vsync_last = 8;    /* last returned bit-3 value */
static int fdps_vsync_streak = 0;  /* consecutive reads of the same value */

void fdps_platform_vsync_alternating(int enable) {
    fdps_vsync_alternating = enable ? 1 : 0;
    fdps_platform_vsync_reset();
}

void fdps_platform_vsync_reset(void) {
    fdps_vsync_phase = 0;
    fdps_vsync_last = 8;
    fdps_vsync_streak = 0;
}

unsigned fdps_platform_inp(unsigned port) {
    if (port != 986)
        return 0;
    unsigned v;
    if (fdps_vsync_alternating) {
        v = fdps_vsync_phase ? 0 : 8;
        fdps_vsync_phase ^= 1;
    } else {
        /* READY: hold the set bit, but auto-flip after VSYNC_GUARD repeats
         * so any `while((inp&8)!=0);` loop cannot spin forever. */
        if (fdps_vsync_streak >= VSYNC_GUARD) {
            v = fdps_vsync_last ? 0 : 8;
            fdps_vsync_streak = 0;
        } else {
            v = (unsigned)fdps_vsync_last;
        }
    }
    if (v == (unsigned)fdps_vsync_last)
        ++fdps_vsync_streak;
    else
        fdps_vsync_streak = 1;
    fdps_vsync_last = (int)v;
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

/* --- HARNESS-ONLY: DOS timer-interrupt emulation -----------------------
 * The original advances dword_69D64 (frame counter) from a hardware timer
 * IRQ0. Reconstructed code has `while (v == dword_69D64);` waits that need
 * this counter to move. The scene harness starts a ticker thread; single-run
 * tests can call fdps_platform_frame_tick() directly instead. */
#include <pthread.h>
#include <unistd.h>
static pthread_t fdps_ticker;
static volatile int fdps_ticker_on = 0;
static int fdps_tick_us = 16000;  /* ~60 Hz, matches original vblank */

void fdps_platform_frame_tick(void) {
    FDPS_AT(i32, 0x69D64) = FDPS_AT(i32, 0x69D64) + 1;
}

static void *fdps_ticker_thread(void *arg) {
    (void)arg;
    while (fdps_ticker_on) {
        usleep(fdps_tick_us);
        fdps_platform_frame_tick();
    }
    return NULL;
}

void fdps_platform_ticker_start(int microseconds_per_tick) {
    if (fdps_ticker_on) return;
    if (microseconds_per_tick > 0) fdps_tick_us = microseconds_per_tick;
    fdps_ticker_on = 1;
    pthread_create(&fdps_ticker, NULL, fdps_ticker_thread, NULL);
}

void fdps_platform_ticker_stop(void) {
    if (!fdps_ticker_on) return;
    fdps_ticker_on = 0;
    pthread_join(fdps_ticker, NULL);
}

/* --- HARNESS-ONLY: 32-bit address space allocator ----------------------
 * The original is a 32-bit DOS program: many globals store resource pointers
 * in u32 slots (FDPS_AT(u32,...)) and read them back as pointers. On 64-bit
 * hosts a normal malloc() pointer truncated to u32 becomes invalid. Allocating
 * these blocks with MAP_32BIT keeps them representable in 32 bits, so every
 * existing u32 store/load works unchanged. fdps_free32() routes pointer back
 * to munmap for these blocks, to plain free() otherwise. */
#include <sys/mman.h>
#define FDPS_M32_MAX 4096
static struct { void *ptr; size_t size; } fdps_m32_tab[FDPS_M32_MAX];
static int fdps_m32_count = 0;

void *fdps_malloc32(size_t size) {
    if (size == 0) size = 1;
    void *p = mmap(NULL, size, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (p == MAP_FAILED) return NULL;
    if (fdps_m32_count < FDPS_M32_MAX) {
        fdps_m32_tab[fdps_m32_count].ptr = p;
        fdps_m32_tab[fdps_m32_count].size = size;
        ++fdps_m32_count;
    }
    return p;
}

void fdps_free32(void *p) {
    if (!p) return;
    /* Never pass a guest-linear slot (e.g. 0x78000 unit table, 0x79000
     * roster, 0x7A000 grid, 0x30000 sprite pool) to libc free(). */
    if ((uintptr_t)p < (uintptr_t)FDPS_MEM_SIZE) return;
    for (int i = 0; i < fdps_m32_count; ++i) {
        if (fdps_m32_tab[i].ptr == p) {
            munmap(p, fdps_m32_tab[i].size);
            fdps_m32_tab[i].ptr = NULL;
            return;
        }
    }
    free(p);
}

/* --- HARNESS-ONLY: DOS case-insensitive fopen --------------------------
 * The original VFS/CEL names are mixed case (e.g. "Field.vfs") but the
 * extracted game directory stores them upper-case ("FIELD.VFS"). DOS was
 * case-insensitive; Linux is not. Try the exact name, then scan cwd. */
#include <dirent.h>
#include <ctype.h>
FILE *fdps_fopen_ci(const char *name, const char *mode) {
    FILE *f = fopen(name, mode);
    if (f) return f;
    DIR *d = opendir(".");
    if (!d) return NULL;
    struct dirent *e;
    char lower[512];
    size_t n = strlen(name);
    if (n >= sizeof lower) { closedir(d); return NULL; }
    for (size_t i = 0; i < n; ++i) lower[i] = (char)tolower((unsigned char)name[i]);
    lower[n] = 0;
    while ((e = readdir(d)) != NULL) {
        char el[512];
        size_t k = strlen(e->d_name);
        if (k >= sizeof el) continue;
        for (size_t i = 0; i < k; ++i) el[i] = (char)tolower((unsigned char)e->d_name[i]);
        el[k] = 0;
        if (strcmp(el, lower) == 0) {
            f = fopen(e->d_name, mode);
            closedir(d);
            return f;
        }
    }
    closedir(d);
    return NULL;
}

/* --- HARNESS-ONLY: linear scratch allocator ---------------------------
 * Original code malloc()s 86400-byte scratch buffers and passes them to
 * drawing helpers as LINEAR addresses (FDPS_PTR(base+...)). On a 64-bit host
 * a real malloc pointer cannot serve as a linear offset into fdps_orig_mem.
 * Allocate such scratch from a reserved high region of the emulated address
 * space and return the linear offset. Bump-only; free is a no-op (harness
 * renders one frame at a time, so a fresh slot each call is safe). */
#define FDPS_SCRATCH_BASE 0xC0000u
#define FDPS_SCRATCH_LIMIT 0x100000u
static unsigned fdps_scratch_next = FDPS_SCRATCH_BASE;
intptr_t fdps_scratch_alloc(size_t size) {
    unsigned need = (unsigned)((size + 15) & ~15u);
    if (fdps_scratch_next + need > FDPS_SCRATCH_LIMIT) {
        fdps_scratch_next = FDPS_SCRATCH_BASE;  /* wrap: assume previous scratch retired */
    }
    intptr_t off = fdps_scratch_next;
    fdps_scratch_next += need;
    memset(fdps_orig_mem + off, 0, size);
    return off;  /* LINEAR address, use with FDPS_PTR */
}
void fdps_scratch_free(intptr_t off) { (void)off; }

/* --- HARNESS-ONLY: single conversion seam for guest addresses ----------
 * Pattern from FD2/port3 src/game/vga.h: every naked 0xA0000/0xA0504/656644
 * cast must go through one checked function. Two bug classes this prevents:
 *   (1) uint32 wrap: VGA_P(0xA0504u - 6u*320u) -> 0x9FD84 < 0xA0000, the
 *       subtraction inside the macro wraps to ~+4GiB and yields a wild pointer.
 *       Do base conversion FIRST, then apply row offsets in host pointer math.
 *   (2) naked integer passed where a pointer is expected (e.g. sub_2F080 dst),
 *       which on a 64-bit host addresses absolute 0xA0000 and segfaults.
 */
#include <inttypes.h>
static int fdps_vga_oob_reported = 0;
u8 *fdps_vga_p(u32 addr, const char *ctx) {
    if (addr < FDPS_VGA_BASE || addr >= FDPS_VGA_BASE + FDPS_VGA_SIZE) {
        if (!fdps_vga_oob_reported) {
            fprintf(stderr,
                "FDPS: VGA address 0x%08" PRIx32 " out of [0xA0000,0xAFA00) at %s\n",
                addr, ctx ? ctx : "?");
            fdps_vga_oob_reported = 1;
        }
        return NULL;
    }
    return FDPS_PTR(u8, addr);
}

/* Guest linear (segment-image) address -> host pointer with bounds check.
 * Covers 0x00000..0xBFFFF (image + VGA); NULL on anything outside. */
u8 *fdps_lin_p(u32 addr, const char *ctx) {
    if (addr >= FDPS_MEM_SIZE) {
        if (!fdps_vga_oob_reported) {
            fprintf(stderr,
                "FDPS: linear address 0x%08" PRIx32 " >= 0x%" PRIx32 " at %s\n",
                addr, (u32)FDPS_MEM_SIZE, ctx ? ctx : "?");
            fdps_vga_oob_reported = 1;
        }
        return NULL;
    }
    return FDPS_PTR(u8, addr);
}

void fdps_platform_inject_key(int keycode) {
    if (!fdps_orig_mem) return;
    /* Original IRQ1 ISR sub_565A7: byte_70006 is always set to the raw scan
     * code; make codes (<0x80) are also queued in the 10-slot ring at
     * 0x7000F with producer index 0x7001D. The field loop (sub_2B870/sub_2B280)
     * polls byte_70006 directly, while menus consume the ring via sub_5652E. */
    u8 code = (u8)keycode;
    FDPS_AT(u8, 0x70006) = code;
    FDPS_AT(u8, 0x70021) = code;
    int tail = FDPS_AT(i32, 0x7001D);
    FDPS_PTR(char, 0x7000F)[tail] = (char)code;
    FDPS_AT(i32, 0x7001D) = (tail + 1) % 10;
}

void fdps_platform_release_key(int keycode) {
    if (!fdps_orig_mem) return;
    /* Break code = make code | 0x80: ISR stores it in byte_70006/70021 but
     * does NOT enqueue it into the ring buffer. */
    u8 code = (u8)(keycode | 0x80);
    FDPS_AT(u8, 0x70006) = code;
    FDPS_AT(u8, 0x70021) = code;
}

/* --- HARNESS-ONLY: typed access to pointer-valued guest globals ----------
 * De-guest rule (from FD2/port3 src/include/fd2_native.h): a 4-byte guest cell
 * that holds a POINTER must never be read/written as a plain i32/u32 on a
 * 64-bit host. Here such cells are kept in the u32 image but the stored value
 * is a low-4GiB fdps_malloc32 address (0 guaranteed = "not loaded"), so the
 * value is representable. These helpers are the checked seam: use them in new
 * restoration work instead of raw FDPS_AT(u32,...) for pointer globals.
 * They also document which addresses are pointer-valued (the membership list).
 */
static const u32 fdps_ptr_cells[] = {
    /* VFS resource pointers (loaded by sub_2A110 / sub_39940) */
    0x643CC, 0x643E4, 0x643C8, 0x643C4, 0x643E0, 0x643D8, 0x643B4,
    0x643DC, 0x643A8, 0x643A0, 0x643AC, 0x643BC, 0x643C0, 0x643D0,
    0x643D4, 0x643A4, 0x643B0,
    /* map/unit resource pointers */
    0x60124, 0x6013C, 0x60148, 0x60140, 0x60120, 0x60138,
    /* tile/palette arrays: one base + 4-byte stride */
    0x69CB0, 0x69C20, 0x69C98,
};
static int fdps_is_ptr_cell(u32 ea) {
    for (unsigned i = 0; i < sizeof fdps_ptr_cells / sizeof fdps_ptr_cells[0]; ++i) {
        u32 c = fdps_ptr_cells[i];
        /* arrays cover a stride range: 0x69CB0/0x69C20/0x69C98 hold up to 64 entries */
        if (ea == c) return 1;
        if ((c == 0x69CB0 || c == 0x69C20 || c == 0x69C98) && ea >= c && ea < c + 4 * 64) return 1;
    }
    return 0;
}
void *fdps_ptr_load(u32 cell, const char *ctx) {
    if (!fdps_is_ptr_cell(cell)) {
        fprintf(stderr, "FDPS: fdps_ptr_load(0x%" PRIx32 ") is not a pointer cell at %s\n", cell, ctx?ctx:"?");
        return NULL;
    }
    u32 v = FDPS_AT(u32, cell);
    if (v == 0) return NULL;
    /* fdps_malloc32 addresses are < 4GiB; anything with the high bit set or
     * inside the guest image range means a wrong (linear) value was stored. */
    if ((v & 0x80000000u) || v < 0x10000u) {
        fprintf(stderr, "FDPS: pointer cell 0x%" PRIx32 " holds non-pointer 0x%" PRIx32 " at %s\n", cell, v, ctx?ctx:"?");
        return NULL;
    }
    return (void *)(uintptr_t)v;
}
void fdps_ptr_store(u32 cell, void *p, const char *ctx) {
    if (!fdps_is_ptr_cell(cell)) {
        fprintf(stderr, "FDPS: fdps_ptr_store(0x%" PRIx32 ") is not a pointer cell at %s\n", cell, ctx?ctx:"?");
        return;
    }
    uintptr_t v = (uintptr_t)p;
    if (v > 0xFFFFFFFFu) {
        fprintf(stderr, "FDPS: refusing to store 64-bit pointer in cell 0x%" PRIx32 " at %s (use fdps_malloc32)\n", cell, ctx?ctx:"?");
        return;
    }
    FDPS_AT(u32, cell) = (u32)v;
}
