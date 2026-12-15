#ifndef FDPS_ORIG_H
#define FDPS_ORIG_H

/* Ground truth: FDPS.EXE.i64, exported verbatim to ../analysis/decomp/<EA>.c.
 * Do not "improve" any expression in this tree without changing the source
 * pseudocode path recorded in the file header. */

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* HARNESS-ONLY 64-bit fix: blocks allocated with fdps_malloc32() live in the
 * low 4 GiB so they survive u32 storage. They must be released with munmap,
 * not libc free(). Route all free() calls through fdps_free32(), which
 * dispatches by allocation kind. platform.c defines FDPS_IMPL to opt out. */
void *fdps_malloc32(size_t size);
void  fdps_free32(void *p);
FILE *fdps_fopen_ci(const char *name, const char *mode);
intptr_t fdps_scratch_alloc(size_t size);  /* returns LINEAR address */
void fdps_scratch_free(intptr_t linear);
#ifndef FDPS_IMPL
#define free(p) fdps_free32((void *)(p))
#endif

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int16_t  i16;
typedef int32_t  i32;

/* Original linear address space, loaded from ../analysis/seg_*.bin. */
extern u8 *fdps_orig_mem;
extern u8 fdps_dac[256 * 3];
/* DAC writes (sub_22F10/sub_2EFD0) run on the game thread while the sokol
 * front-end renders on its own thread. A palette fade updates fdps_dac one
 * byte at a time via outp(); reading it mid-update produced randomly wrong
 * colours. These three helpers make each palette update a transaction and
 * give the renderer a consistent snapshot. */
void fdps_dac_begin(void);
void fdps_dac_end(void);
void fdps_dac_snapshot(u8 out[256 * 3]);
/* Same story for the 320x200 framebuffer: sub_2F080 blits a whole frame from
 * the game thread while the sokol front-end scans it out. Bracket the blit and
 * give the renderer a coherent 64000-byte snapshot. */
void fdps_vram_begin(void);
void fdps_vram_end(void);
void fdps_vram_snapshot(u8 out[320 * 200]);
void  fdps_platform_init(const char *analysis_dir);
int   fdps_platform_int386(int ax, void *regs_in, void *regs_out);
int   fdps_platform_int386x(int ax, void *a, void *b, void *c);
void  fdps_platform_outp(unsigned port, unsigned value);
unsigned fdps_platform_inp(unsigned port);
/* PLATFORM-PATCH: VGA vertical-retrace (VGA status port 0x3DA=986, bit 3).
 * Default mode returns the "retrace active" bit set so a single
 * `while ((inp&8)==0);` wait exits immediately (legacy behaviour).
 * Alternating mode flips bit 3 on each read, so the paired idiom
 * `while ((inp&8)==0); while ((inp&8)!=0);` (wait for one full vblank)
 * terminates deterministically on the host. Reset forces the first
 * read to return bit set. */
void  fdps_platform_vsync_alternating(int enable);
void  fdps_platform_vsync_reset(void);
/* HARNESS-ONLY: DOS timer-interrupt emulation. The original increments
 * dword_69D64 (frame counter) via a hardware timer; the reconstruction has
 * no such interrupt, so the scene harness can start a ticker thread (or
 * drive ticks manually) to keep `while(v == frame_counter);` waits moving. */
void  fdps_platform_ticker_start(int microseconds_per_tick);
void  fdps_platform_ticker_stop(void);
void  fdps_platform_frame_tick(void);
/* Feed a DOS scan code into the original keyboard ring buffer (0x7000F). */
void  fdps_platform_inject_key(int keycode);
void  fdps_platform_release_key(int keycode);
int   fdps_stub(unsigned ea, const char *what); /* prints + aborts */

/* Size of the emulated guest address space (image 0x00000..0xAFA9F plus a
 * high scratch region 0xC0000+). fdps_orig_mem is calloc'd to this. */
#define FDPS_MEM_SIZE      0x100000u
/* Mode-13h VGA window: 320*200 bytes at guest linear 0xA0000. */
#define FDPS_VGA_BASE      0xA0000u
#define FDPS_VGA_SIZE      0xFA00u

/* Raw, unchecked fast path (used everywhere; addresses come from the segment
 * images or checked seams). For untrusted/computed guest addresses use the
 * checked seams below. */
#define FDPS_PTR(type, ea) ((type *)(void *)(fdps_orig_mem + (uintptr_t)(ea)))
#define FDPS_AT(type, ea)  (*FDPS_PTR(type, ea))

/* HARNESS-ONLY: the ONE conversion seam from a guest linear address to a host
 * pointer. Ported from FD2/port3 src/game/vga.h + tables.c. Returns NULL and
 * reports once on an out-of-range address instead of silently wrapping:
 *   - VGA_P: guest address inside the 0xA0000 mode-13h window.
 *   - FDPS_LIN_P: any guest address inside the emulated image.
 * IMPORTANT: never fold row/column arithmetic into the argument. Compute the
 * base pointer first, THEN add offsets in host pointer math, so a value like
 * 0xA0504 - 6*320 cannot wrap below 0xA0000 inside a uint32 and become a
 * ~+4GiB wild pointer (the FD2 0x9FD84 bug). */
u8 *fdps_vga_p(u32 addr, const char *ctx);
u8 *fdps_lin_p(u32 addr, const char *ctx);
#define VGA_P(addr)     fdps_vga_p((u32)(addr), __func__)
#define FDPS_LIN_P(addr) fdps_lin_p((u32)(addr), __func__)

/* Typed access for pointer-valued guest globals (de-guest rule). New code
 * should use these instead of raw FDPS_AT(u32,...) on the cells listed in
 * platform.c:fdps_ptr_cells. They validate that the stored u32 is a real
 * low-4GiB pointer (or 0) and refuse 64-bit pointers on store. */
void *fdps_ptr_load(u32 cell, const char *ctx);
void  fdps_ptr_store(u32 cell, void *p, const char *ctx);
#define PTR_LOAD(cell)  fdps_ptr_load((u32)(cell), __func__)
#define PTR_STORE(cell, p) fdps_ptr_store((u32)(cell), (void *)(p), __func__)

/* Resource/sprite table cells hold either a guest linear address (e.g.
 * SPRITE_POOL_SLOT) or a real malloc32 pointer depending on the code path.
 * Map both to a real host pointer so the table can be dereferenced. */
static inline intptr_t res_p(u32 v) {
    if (v == 0) return 0;
    return v < FDPS_MEM_SIZE ? (intptr_t)FDPS_PTR(void, v) : (intptr_t)v;
}
#define BYTE2(x)  (((x) >> 16) & 0xFF)
#define HIBYTE(x) (((x) >> 8) & 0xFF)

/* --- original addresses used by the reconstructed slice --- */
#define A_DISK_NO              0x643E0 /* aDiskNo */
#define A_DISK_NO_2            0x643EC /* aDiskNo_0 */
#define A_DISK_MODE            0x61C2C /* unk_61C2C */
#define A_CD_DRIVER            0x69D54 /* dword_69D54 */
#define A_CD_CHECK_RESULT      0x69CF0 /* dword_69CF0 */
#define A_EXIT_FLAG            0x643EB /* byte_643EB */
#define A_GAME_STATE           0x69DA0 /* dword_69DA0 */
#define A_SCENE_ID             0x69CF4 /* dword_69CF4 */
#define A_MAN_DATA             0x69CD8 /* dword_69CD8, 80-byte records */
#define A_MAN_COUNT            0x60150 /* dword_60150 */
#define A_GRID                 0x60144 /* dword_60144: [flags,dist] per cell */
#define A_GRID2                0x60148 /* dword_60148 */
#define A_MPL_PTR              0x69CB0 /* dword_69CB0[0] */
#define A_ATTR_PTR             0x69C98 /* dword_69C98[0] */
#define A_TILE                 0x69D04 /* word_69D04 */
#define A_TERRAIN_COST         0x69D09 /* byte_69D09 */
#define A_TERRAIN_FLAG0        0x69D08 /* byte_69D08 */
#define A_TERRAIN_FLAG1        0x69D0A /* byte_69D0A */
#define A_TERRAIN_FLAG3        0x69D0B /* byte_69D0B */
#define A_CELL_FLAG            0x69D0C /* byte_69D0C */
#define A_TERRAIN_RESULT       0x69D06 /* word_69D06 */
#define A_QX                   0x63C50 /* byte_63C50, 400 entries x2 banks */
#define A_QY                   0x63930 /* byte_63930, 400 entries x2 banks */
#define A_SCENE_FN_TABLE       0x29371 /* funcs_29371 */
#define A_EVENT_FN_TABLE       0x6028C /* funcs_12A33 */
#define A_NAME_ENTRY_A         0x64030 /* dword_64030 */
#define A_DIALOGUE_PTR         0x643D0 /* dword_643D0 */
#define A_GOLD                 0x643B8 /* dword_643B8 */
#define A_SCENE_TEXT_PTR       0x60124 /* dword_60124 */

/* --- reconstructed functions (exact Hex-Rays ports) --- */
int8_t  sub_56627(u8 *a1, int a2);              /* 0x56627 save deobfuscate */
int     sub_56608(u8 *a1, int a2);              /* 0x56608 save checksum */
i16     sub_2B790(int a1, int a2);              /* 0x2B790 terrain lookup */
int     sub_10DE0(u8 *a1, int a2, int a3, int a4); /* 0x10DE0 Dijkstra */
int     sub_109B0(int a1);                      /* 0x109B0 party flag */
void    sub_1D960(int a1, int a2, u8 *a3);      /* 0x1D960 event VM */
int     fdps_game_main(int argc, char **argv, char **envp); /* 0x291F0 */
int     main(int argc, char **argv, char **envp); /* host entry shim */

/* Stage 1 helpers */
int  sub_2AC20(int a1);
int  sub_2AC50(i16 a1);
int  sub_2AC80(u8 a1);
int  sub_2ACB0(u8 a1, u8 a2, u8 a3);
int  sub_2D8E0(void);
int  sub_23920(int a1);
int  sub_18AA0(int a1); int sub_18AD0(int a1); int sub_18B00(int a1);
int  sub_18B30(int a1); int sub_18B60(int a1); int sub_18B90(int a1);
int  sub_18BC0(int a1); int sub_18BF0(int a1); int sub_18C20(int a1);
char *sub_56509(void);
int  sub_56510(void);
int  sub_56523(int a1); /* callers pass an ignored arg (Watcom cdecl) */
char sub_5652E(void);

/* CD-audio device request (DOS int 31h via platform shim) */
char sub_3BE38(i16 a1);
int  sub_3C1C2(int a1, int a2);
int  sub_3C573(void);
int  sub_3C5CB(i16 a1);
unsigned sub_3B9AF(int a1, u8 *a2, u8 *a3, u8 *a4);
int  sub_3B9E8(int a1);
int  sub_3B84E(void);
int  sub_3BD15(void);
int  sub_3B8ED(void);
int  sub_3C217(void);

/* Battle unit setup */
int  sub_23A90(int a1);
int  sub_23B90(int a1);

int  sub_23280(int a1, intptr_t a2, char a3);
int  sub_23800(int a1, int a2, char a3);
int  sub_21F30(int a1, int a2);
int  sub_1DD00(int a1);
i16 *sub_1E340(i16 *a1, u8 *a2, int a3);
int sub_304D0(int a1);
int  sub_300F0(intptr_t a1, int a2, intptr_t a3, int a4, intptr_t a5, int a6,
               int a7, int a8, intptr_t a9, intptr_t a10, int a11);
i16 *sub_1E340(i16 *a1, u8 *a2, int a3);
int sub_304D0(int a1);
int  sub_300F0(intptr_t a1, int a2, intptr_t a3, int a4, intptr_t a5, int a6,
               int a7, int a8, intptr_t a9, intptr_t a10, int a11);
int  sub_21F30(int a1, int a2);
int  sub_1DD00(int a1);
i16 *sub_1E340(i16 *a1, u8 *a2, int a3);
int sub_304D0(int a1);
int  sub_300F0(intptr_t a1, int a2, intptr_t a3, int a4, intptr_t a5, int a6,
               int a7, int a8, intptr_t a9, intptr_t a10, int a11);
i16 *sub_1E340(i16 *a1, u8 *a2, int a3);
int sub_304D0(int a1);
int  sub_300F0(intptr_t a1, int a2, intptr_t a3, int a4, intptr_t a5, int a6,
               int a7, int a8, intptr_t a9, intptr_t a10, int a11);
void sub_223E0(int a1);
void sub_22450(int a1);
int  sub_220D0(int a1, int a2);
int  sub_221B0(int a1, int a2);
int  sub_21E00(int a1, int a2);
int  sub_224C0(int a1, int a2);
int  sub_225D0(void);
int  sub_22290(int a1);
int  sub_28590(int a1, int a2);
int  sub_13C20(int a1, int a2, int a3, int a4);
int  sub_17730(intptr_t a1, int a2, int a3, int a4);
int  sub_28EB0(int a1);
int  sub_19230(intptr_t a1, int a2, int a3, int a4);
int  sub_274B0(int a1);
int  sub_27570(int a1, int a2);
int  sub_125C0(int a1, int a2, int a3);
int  sub_28430(int a1, int a2);
int  sub_13E10(int a1, u8 *a2);
int  sub_1EDE0(intptr_t a1, int a2, int a3, char a4);
u8  *sub_1C2B0(int a1, int a2);
int  sub_27040(int a1, int a2);
u32 *sub_1D5A0(u32 *a1, int a2);
int  sub_118F0(int a1, int a2);
u32 *sub_1A350(int a1, int a2, int *a3, u32 *a4, int a5);
int  sub_2D0F0(int a1);
int  sub_2D210(int a1);
int  sub_2D320(int a1);
int  sub_2D430(int a1);
int  sub_1F660(int a1);
int  sub_1F7A0(int a1);
int  sub_1FBD0(int a1, int a2);
int  sub_28F40(int a1, int a2);
int  sub_132B0(int a1, int a2, int a3);
int  sub_2FEB0(intptr_t a1, int a2, intptr_t a3, int a4, int a5,
              int a6, intptr_t a7, intptr_t a8, int a9, int a10);
void sub_26200(int a1, intptr_t a2, int a3);
int  sub_282F0(int a1, int a2, int a3);
void sub_1F8E0(int a1, intptr_t a2, int a3);
int  sub_120D0(int a1);
int  sub_2D060(int a1, intptr_t a2, int a3);
int  sub_192F0(int a1, int a2, int a3);
int  sub_170B0(int a1, intptr_t a2, int a3, char a4);
int  sub_170B0(int a1, intptr_t a2, int a3, char a4);
int  sub_25AF0(int a1, int a2, intptr_t a3, intptr_t a4, u32 *a5);
int  sub_13040(int a1, int a2);
int  sub_162F0(int a1, intptr_t a2);
int  sub_13920(int a1, int a2, int a3);
int  sub_13040(int a1, int a2);
int  sub_162F0(int a1, intptr_t a2);
int  sub_13920(int a1, int a2, int a3);
int  sub_12230(int a1, int a2);
int  sub_1CAD0(int a1, int a2, int a3, int a4, int a5, int a6);
void sub_26FA0(int a1, intptr_t a2, int a3);
int  sub_12230(int a1, int a2);
int  sub_1CAD0(int a1, int a2, int a3, int a4, int a5, int a6);
void sub_26FA0(int a1, intptr_t a2, int a3);
char sub_168D0(intptr_t a1, intptr_t a2);
int  sub_285E0(void);
int  sub_10760(void);
int  sub_194C0(int a1, int a2, int a3, int *a4, int *a5, int a6);
int  sub_13420(int a1, int a2);
char sub_168D0(intptr_t a1, intptr_t a2);
int  sub_285E0(void);
int  sub_10760(void);
int  sub_194C0(int a1, int a2, int a3, int *a4, int *a5, int a6);
int  sub_13420(int a1, int a2);
int  sub_1EF10(int a1, int a2);
int *sub_1CD90(int a1, int a2);
int  sub_1EF10(int a1, int a2);
int *sub_1CD90(int a1, int a2);
int  sub_1C4F0(int a1, int a2);
int  sub_1C370(int a1, int a2, u32 *a3);
int  sub_290D0(int a1);
void sub_142D0(int a1, int a2);
void sub_3C0BF(void);
int  sub_11460(int a1, int a2, u8 *a3, int a4, int a5, char a6);
int  sub_119E0(int a1, int a2, int a3, int a4);
int  sub_19F60(int a1, int a2, u32 *a3);
int  sub_126B0(int a1, int a2);
int  sub_127C0(int a1, int a2);
int *sub_45CC0(int a1);
int  sub_288C0(int a1, int a2, int a3, u8 *a4);
int  sub_196B0(int a1, int a2, int a3, int *a4, int *a5, int a6, int a7);
int  sub_26270(int a1, int a2, int a3, u8 *a4);
int  sub_18D50(int a1, int a2);
int  sub_27150(int a1, int a2);
int  sub_1A4A0(int a1, int a2, int a3, u8 *a4);
int  sub_13C90(int a1, int a2);
int  sub_12E50(int a1, int a2);
int  sub_12C10(int a1, int a2);
int  sub_10010(int a1, int a2);
u32 *sub_39820(intptr_t a1);
int  sub_2FDA0(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6,
              intptr_t a7, intptr_t a8, int a9, int a10);
int  sub_2FFC0(intptr_t a1, int a2, intptr_t a3, int a4, intptr_t a5, int a6,
              int a7, int a8, intptr_t a9, intptr_t a10, int a11);
int  sub_2BFB0(int a1);
int  sub_20C30(void);
int  sub_2BCF0(intptr_t a1);
int  sub_2C0C0(intptr_t a1, intptr_t a2, intptr_t a3, intptr_t a4, int a5, int a6, intptr_t a7, int a8);
int  sub_2C9B0(int a1, int a2, int a3, intptr_t a4);
int  sub_2C430(intptr_t a1);

/* Map tile visibility flags */
u8  *sub_10C30(int a1, int a2);
int  sub_10B90(int a1);

/* Map scrolling / redraw */
int  sub_2BC40(void);
int  sub_2D550(int a1, int a2);

/* Field/map loading */
int  sub_10B20(void);
int  sub_23020(int a1, intptr_t fp);
int  sub_24D40(int a1);
void sub_227B0(void);
int  sub_22720(void);

/* Map unit rendering */
int  sub_2CA60(int a1, int a2);
int  sub_2CB30(int a1, intptr_t a2);

/* Shutdown teardown */
int  sub_56588(void);
int  sub_29410(int a1);

/* Core resource init */
int  sub_18920(intptr_t a1);
void sub_29630(int a1);
void sub_2ACF0(intptr_t a1);
int  sub_2AF40(int a1, int a2, int a3, u8 *a4);

/* Stage 2 resource layer */
int  sub_14540(intptr_t *a1, char a2);  /* 0x14540 SAF playback advance */
int  sub_39700(intptr_t a1, u8 *a2);
intptr_t sub_39940(const char *a1, intptr_t a2);
intptr_t sub_2A110(const char *a1, const char *a2);

/* Stage 3 palette + sprite dispatch + RLE + font */
int  sub_22F10(u8 *a1, int a2, int a3, int a4, int a5, int a6);
char sub_5677D(u8 *src, u8 *dst, int pitch_delta);
/* RLE colour-mapping variants: pal = *(u8 **)(gfx + 28) */
char sub_567FD(u8 *src, u8 *dst, int pitch_delta, intptr_t gfx);
char sub_56895(u8 *src, u8 *dst, int pitch_delta, intptr_t gfx);
char sub_56927(u8 *src, u8 *dst, intptr_t pitch_delta, intptr_t gfx);
char sub_569CE(intptr_t gfx, u8 *dst, u8 *src);
char sub_56B39(u8 **src);
char sub_572C1(u8 *dst, u8 *src);
char sub_5735D(u8 *src, u8 *dst);
int  sub_1FEA0(intptr_t a1, int a2, u8 *a3, char a4);
intptr_t sub_1FF30(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7);
int  sub_1FD50(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7);
int  sub_2D9B0(int a1, intptr_t *a2);
int  sub_20A40(int a1, int a2, int a3);  /* 0x20A40 reconstructed in game_batch2.c */
void sub_177C0(intptr_t a1, int a2, int a3);  /* 0x177C0 FACE.CEL loader */
int  sub_2D930(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6, int a7, char a8);
int  sub_5664B(intptr_t a1, intptr_t a2, int a3, i16 a4, int a5, intptr_t a6, char a7);

/* Stage 1/2 unit helpers */
int  sub_251D0(int a1, int a2);
int  sub_25C90(int a1, int a2);
int  sub_26150(intptr_t a1);
int  sub_2D7E0(int a1);
int  sub_29050(int a1);
intptr_t sub_293D0(intptr_t a1, const char *a2, int *a3);
int  sub_28280(int a1, int a2);
int  sub_2CFD0(intptr_t a1);
int  sub_2F080(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6);
int  sub_309C0(void);
int  sub_30960(int a1);
int  sub_2D830(void);
int  sub_30330(void);
int  sub_30520(int a1);
int  sub_305A0(int a1);
void sub_36A40(void);
int  sub_396D0(intptr_t a1);
int  sub_44CB2(void);                    /* 0x44CB2 return dword_605F2 */
/* batch-1 leaf/mid functions (game_batch1.c) */
int  sub_25210(int a1);
int  sub_27810(int a1, intptr_t a2);
void sub_3A050(void);
int  sub_23950(void);
int  sub_15B80(intptr_t a1, int a2, int a3);
int  sub_25110(int a1, int a2);
int  sub_34290(int a1, int a2);
unsigned int sub_17520(intptr_t a1, int a2, int a3, int a4, char a5);
int  sub_15BD0(void);
unsigned int sub_320E0(int a1, int a2);
int  sub_2DDC0(int a1, int a2, int a3);
int  sub_11E50(int a1, int a2, intptr_t a3, int a4, signed int a5, int a6);
intptr_t sub_545F7(void);
int  sub_12550(int a1);
int  sub_11DA0(intptr_t a1);
int  sub_137E0(int a1, int a2);
int  sub_13670(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
int  sub_1F4E0(int a1, char a2, int a3);
int  sub_322E0(int a1, char a2);  /* 0x322E0 reconstructed in game_batch1.c */
/* batch-3 layer 0 (game_batch3.c) */
int  sub_444FC(void);
int  sub_44509(void);
int  sub_3D7B4(void);
int  sub_3D7B9(void);
int  sub_3D3E6(void);
int  sub_39A60(intptr_t a1, intptr_t a2, u32 *a3);
unsigned int sub_2DA80(intptr_t a1);
int  sub_39BE0(void);
int  sub_22BB0(int a1);
int  sub_2E840(void);
int  sub_2BC40(void);
int  sub_39B80(void);
int  sub_1D690(void);
/* batch-4 remaining READY TODO (game_batch4.c) */
int  sub_2E6A0(void);
int  sub_276C0(int a1, int a2, int a3, intptr_t a4, int a5);
int  sub_24E70(int a1, u32 a2, intptr_t a3, int a4);
int  sub_16E70(intptr_t a1, intptr_t a2, int a3);
void sub_1F310(void);
intptr_t sub_16830(void);
int  sub_26DD0(int a1, intptr_t a2, const char *a3);
int  sub_2F120(intptr_t a1, int a2, intptr_t a3, int a4, int a5, int a6);
int  sub_3D622(void);
intptr_t sub_10DA0(int a1, int a2);
intptr_t sub_119B0(int a1);
intptr_t sub_140E0(intptr_t a1, int a2);
int  sub_144D0(intptr_t a1);
int  sub_160D0(intptr_t a1);
int  sub_2E370(int a1, int a2, int a3, int a4);
int  sub_2EFD0(char a1, intptr_t a2, intptr_t a3, intptr_t a4, int a5);
int  sub_178E0(void);
int  sub_18A10(void);
int  sub_21620(const char *a1);
int  sub_20C30(void);

/* --- not yet reconstructed: aborting stubs, no invented behaviour --- */
int  sub_3C3A6(int a1);
int  sub_30270(int a1);
int  sub_2A280(void);
/* SAF effect dispatch: 9-word render context (36 bytes) */
typedef u32 FDPS_EffectCtx[9];
u32  sub_13ED0(FDPS_EffectCtx a1);
u32  sub_13FD0(FDPS_EffectCtx a1);
int  sub_14140(FDPS_EffectCtx a1, char a2);
void sub_142D0(int a1, int a2);
void sub_30CB0(const char *a1);
int  sub_24460(intptr_t a1);
int  sub_23DF0(void);                          /* 0x23DF0 save-data load */
intptr_t sub_1EAD0(intptr_t a1);
int  sub_1ECC0(intptr_t a1, intptr_t a2);
int  sub_1E810(intptr_t a1);
int  sub_30A30(int a1, int a2);                 /* 0x30A30 map reload */
void funcs_2A82E(void);
int  funcs_29371(void);                        /* 0x29371 scene init dispatch */
int  funcs_12A33(int cond, int unit);          /* 0x6028C event condition table */
u16 *sub_2E3D0(void);                          /* 0x2E3D0 world-map shape table */
int  sub_2E4A0(intptr_t a1, int a2, int a3, int a4, u32 *a5);
int  sub_2DEF0(void);                          /* 0x2DEF0 world-map overlay */
int  sub_2E7A0(void);                          /* 0x2E7A0 win condition */
int  sub_2B870(void);                          /* 0x2B870 field main loop */
int  sub_14AA0(void);                          /* 0x14AA0 event executor */
int  sub_15850(intptr_t a1, intptr_t a2, int a3, int a4); /* 0x15850 command cursor */
int  sub_16120(intptr_t a1, intptr_t a2, int a3);         /* 0x16120 menu paint */
int  sub_161A0(intptr_t a1, intptr_t a2, int a3);         /* 0x161A0 menu erase */
int  sub_161F0(int a1, intptr_t a2, int *a3, int *a4); /* 0x161F0 menu input */
int  sub_14E90(void);                          /* 0x14E90 report/save menu */
int  sub_183C0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
int  sub_17C90(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
int  sub_15460(int a1);                        /* 0x15460 unit interaction */
int  sub_16A90(int a1);                        /* 0x16A90 status panel */
int  sub_1E3C0(void);                          /* 0x1E3C0 field aftermath */
int  sub_2A1C0(intptr_t a1);
int  sub_30270(int a1);   /* AIL startup (platform no-op) */
int  sub_30790(u8 *a1, int a2, int a3, int a4);
int  sub_2B870(void);
int  sub_2A920(void);
int  sub_30F80(int a1);

int  sub_3C217(void);
int  sub_2CFA0(int a1);
int  sub_20580(int a1);
int  sub_203A0(int a1, int a2);
int  sub_207F0(int a1);   /* 0x207F0 reconstructed in game_batch1.c */
int j___delay(int a1);
int  sub_17980(int a1);
int  sub_25CF0(int a1, char a2);
int  sub_25990(int a1, int a2, int *a3);

#endif
