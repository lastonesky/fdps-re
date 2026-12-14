/* Verification of the reconstructed pure-logic slices. */

#include "fdps_orig.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* case 9/11 reconstructed in game_rle_mapped.c (not in the common header) */
char sub_5738B(int a1, intptr_t gfx, u8 *dst, u8 *src);
char sub_57686(int a1, intptr_t gfx, u8 *dst, u8 *src);

int main(int argc, char **argv, char **envp) {
    (void)argc; (void)argv; (void)envp;

    fdps_platform_init("../analysis");

    /* --- sub_56627 / sub_56608 --- */
    u8 buf[64];
    for (int i = 0; i < 64; ++i) buf[i] = (u8)(i * 7 + 3);
    sub_56627(buf, 64);
    sub_56627(buf, 64);
    for (int i = 0; i < 64; ++i) assert(buf[i] == (u8)(i * 7 + 3));
    for (int i = 0; i < 64; ++i) buf[i] = (u8)i;
    int expected = 0;
    for (int i = 0; i < 60; ++i) expected += buf[i];
    assert(sub_56608(buf, 64) == expected);

    /* --- sub_2CFA0 / sub_109B0 / sub_2D8E0 --- */
    FDPS_AT(u32, 0x69CD8) = 0x60000u + 0x1000u;
    FDPS_AT(i32, A_MAN_COUNT) = 2;
    u8 *rec = FDPS_PTR(u8, 0x61000);
    memset(rec, 0, 160);
    rec[5] = 1;
    assert(sub_2CFA0(0) == 0x61000);
    assert(sub_109B0(0) == 1);
    rec[5] = 0;
    assert(sub_109B0(0) == 0);
    FDPS_PTR(u8, 0x61050)[5] = 0x80; /* record 1 = 0x61000 + 80 */
    sub_2D8E0();
    assert((FDPS_PTR(u8, 0x61050)[5] & 0x80) == 0);

    /* --- sub_25CF0 --- */
    memset(rec, 0, 80);
    rec[10] = 0x80;
    assert(sub_25CF0(0, 42) == 1);
    assert(rec[10] == 0 && rec[11] == 42);

    /* --- Stage 1 byte helpers --- */
    assert(sub_2AC20(0x123456) == 0x12);
    assert(sub_2AC50((i16)0x1234) == 0x12);
    assert(sub_2AC80((u8)0x123) == 0x23);
    assert(sub_2ACB0(1, 2, 3) == 0x010203); /* a3 | a2<<8 | a1<<16 */

    /* --- Stage 1 record-base helpers --- */
    FDPS_AT(i32, 0x64108) = 0x62000;
    assert(sub_23920(3) == 0x62000 + 240);
    FDPS_AT(i32, 0x63FD8) = 0x63000;
    assert(sub_18AA0(2) == 0x63000 + 48);

    /* --- keyboard ring buffer --- */
    FDPS_AT(i32, 0x70019) = 3;
    FDPS_AT(i32, 0x7001D) = 2;
    assert(sub_56523(0) == 3 && FDPS_AT(i32, 0x7001D) == 3);
    assert(sub_56509() == FDPS_PTR(char, 0x70006));
    FDPS_PTR(char, 0x7000F)[3] = (char)72;
    FDPS_AT(i32, 0x70019) = 3;
    FDPS_AT(i32, 0x7001D) = 2;
    assert(sub_5652E() == 72 && FDPS_AT(i32, 0x70019) == 4);

    /* --- Stage 2 VFS layer against original MISC.VFS ---
     * The original reads only 13 bytes of the VFS filename, so callers must
     * pass a short name from the game directory (as FDPS.EXE does). */
    /* <GAME_DIR>: override with FDPS_GAME_DIR; default is <REPO>/FDPS. */
    const char *game_dir = getenv("FDPS_GAME_DIR");
    assert(chdir(game_dir != NULL ? game_dir : "../FDPS") == 0);
    u32 *idx = sub_39820((intptr_t)"MISC.VFS");
    assert(idx != NULL);
    assert(idx[0] == 208); /* MISC.VFS u32 LE count at +7 */
    {
        char name[16] = "FDE.PAL"; /* original callers pass writable buffers */
        int n = sub_39700((intptr_t)name, (u8 *)idx);
        assert(n >= 0);
        int size = (int)*(u32 *)((u8 *)idx + 26 * n + 30);
        assert(size == 768);
        char name2[16] = "FDE.PAL";
        intptr_t data = sub_39940(name2, (intptr_t)idx);
        assert(data != 0);
        assert(size == 768);
        free((void *)data);
    }
    free(idx);

    /* --- Stage 3 DAC palette --- */
    u8 rgb[9] = {10, 20, 30, 40, 50, 60, 70, 80, 90};
    assert(sub_22F10(rgb, 0, 2, 0, 0, 0) == 3);
    assert(fdps_dac[0] == 10 && fdps_dac[1] == 20 && fdps_dac[2] == 30);
    assert(fdps_dac[6] == 63 && fdps_dac[7] == 63 && fdps_dac[8] == 63); /* clamp at 63 */

    /* --- Stage 3 font blitter: 16x16 glyph, bit15 = leftmost pixel ---
     * Glyph with only bit15 set in the first row byte must light pixel 0. */
    FDPS_AT(u8, 0x6403C) = 16;   /* width in pixels */
    FDPS_AT(u8, 0x6403D) = 1;    /* rows to draw */
    u8 glyph[32] = {0};
    glyph[0] = 0x80;             /* bit15 of row 0 -> pixel (0,0) */
    u8 screen[16 * 16] = {0};
    sub_1FEA0((intptr_t)screen, 16, glyph, 7);
    assert(screen[0] == 7);
    assert(screen[1] == 0 && screen[15] == 0);
    FDPS_AT(u8, 0x6403D) = 16;   /* restore for other code */

    /* --- Stage 3 dialogue stream: plain glyphs + newline + number ---
     * A TXT entry is a u16 offset table; entry 0 points to the glyph stream. */
    FDPS_AT(i32, 0x6404F) = 1;   /* line height multiplier */
    FDPS_AT(i32, 0x6404B) = 16;  /* glyph advance */
    FDPS_AT(i32, 0x643D4) = 0;   /* no font data needed: a5=color 0 skips draw */
    u8 txt[32] = {0};
    *(u16 *)(txt + 0) = 4;       /* offset of entry 0 stream */
    *(u16 *)(txt + 2) = 8;       /* offset of entry 1 */
    *(i16 *)(txt + 4) = 65;      /* glyph 'A' */
    *(i16 *)(txt + 6) = -1;      /* end */
    int end = sub_1FF30((intptr_t)txt, 0, 0x70000, 320, 0, 0, 0);
    assert(end == 0x70000 + 16); /* one glyph advanced by 0x6404B */

    /* --- RLE mapped variants: one row 8px, solid n=3 raw colour 5 --- */
    {
        /* Palette lives in the emulated DOS address space (original flat
         * pointer semantics); gfx+28 holds that 32-bit address. */
        const u32 PAL_ADDR = 0x71000;
        u8 *pal = FDPS_PTR(u8, PAL_ADDR);
        for (int i = 0; i < 256; ++i) pal[i] = (u8)(i + 1);
        u8 gfx[64] = {0};
        *(u32 *)(gfx + 28) = PAL_ADDR;
        u8 tok[4] = {0x02, 5, 0, 0}; /* token 0x02: solid n=3, raw colour 5 */
        u8 dst[8] = {0};
        FDPS_AT(i16, 0x70024) = 3; /* one solid run of 3 fills the row */
        FDPS_AT(i16, 0x70022) = 1;
        sub_567FD(tok, dst, 0, (uintptr_t)gfx);
        assert(dst[0] == 6 && dst[1] == 6 && dst[2] == 6); /* pal[5]=6 */
        assert(dst[3] == 0);

        u8 tok3[4] = {0x02, 5, 0, 0};
        u8 dst3[8] = {0};
        gfx[28] = 0x10; gfx[29] = 0x20; gfx[30] = 0x0F;
        FDPS_AT(i16, 0x70024) = 3;
        FDPS_AT(i16, 0x70022) = 1;
        sub_56927(tok3, dst3, 0, (uintptr_t)gfx);
        u8 expect = (u8)(0x20 + (0x0F & (0x10 + 5)));
        assert(dst3[0] == expect && dst3[1] == expect && dst3[2] == expect);
    }

    /* --- RLE case 9 (sub_5738B): RGB555 additive blend via gfx ABI.
     * gfx[0]=0x653F0 (blend-table linear base), [1]=dir=10, [2]=0x643F0
     * (RGB cube), [3]=0.  dir>8 => d=6, tabA=base+6*1024, tabB=+0x2400.
     * One solid pixel with sprite colour index 1 blends tabA[1]+tabB[dst]. */
    {
        intptr_t gfx[4] = { 0x653F0, 10, 0x643F0, 0 };
        u32 *tab_a = FDPS_PTR(u32, 0x653F0 + (6 << 10));
        u32 *tab_b = FDPS_PTR(u32, 0x653F0 + (6 << 10) + 0x2400);
        u8 *cube = FDPS_PTR(u8, 0x643F0);
        tab_a[0] = 0; tab_a[1] = 0x001010;
        tab_b[0] = 0;
        for (int i = 0; i < 4096; ++i) cube[i] = (u8)(i & 0xFF);
        FDPS_AT(i16, 0x70024) = 1; FDPS_AT(i16, 0x70022) = 1;
        FDPS_AT(i32, 0x70030) = 0;
        u8 src9[4] = { 0x00, 0x01, 0, 0 };  /* solid n=1, colour index 1 */
        u8 dst9[8] = { 0 };
        sub_5738B(0, (intptr_t)gfx, dst9, src9);
        u32 v = (tab_a[1] + tab_b[0]) >> 4;  /* 0x101 */
        u8 expect9 = cube[(v & 0xFFFF) | (v >> 12)];
        assert(dst9[0] == expect9 && dst9[0] != 0);
    }

    /* --- Stage 2 exact port: sub_14540 SAF playback advance --- */
    {
        u8 *saf = (u8 *)calloc(256, 1);
        memcpy(saf, "SAF\x06", 4);
        *(u16 *)(saf + 12) = 2;              /* two frames */
        *(u32 *)(saf + 14) = 52;             /* frame table */
        *(u32 *)(saf + 52) = 60;
        *(u32 *)(saf + 56) = 80;
        *(u16 *)(saf + 60 + 2) = 1;          /* frame 0 cells */
        *(u16 *)(saf + 80 + 2) = 1;          /* frame 1 cells */
        intptr_t st[3] = {0, 0, (intptr_t)saf};
        assert(sub_14540(st, 1) == 0 && st[0] == 0 && st[1] == 0);
        assert(sub_14540(st, 0) == 0 && st[0] == 1 && st[1] == 0);
        assert(sub_14540(st, 0) == 1 && st[0] == 0 && st[1] == 0);
        free(saf);
    }

    /* --- CD-audio device request: sub_3B8ED / sub_3C217 --- */
    memset(FDPS_PTR(void, 0x69DE8), 0xAA, 13);
    FDPS_AT(u8, 0x69DFE) = 0x5A;
    FDPS_AT(i16, 0x69E54) = 0x1234;
    (void)sub_3C217();
    assert(*(u8 *)FDPS_PTR(void, 0x69DE8) == 13);
    assert(*(u8 *)(FDPS_PTR(void, 0x69DE8) + 2) == 0x85);
    assert(FDPS_AT(i32, 0x69E3E) == 5392);
    assert(FDPS_AT(i32, 0x69E3A) == 0x5A);
    assert(FDPS_AT(i16, 0x69E44) == 0x1234);
    assert(FDPS_AT(i16, 0x69DC8) == 768);
    assert(FDPS_AT(u8, 0x69DCC) == '/' && FDPS_AT(u8, 0x69DCD) == 0);
    assert(FDPS_AT(u32, 0x69DDC) == 0x69E22);
    /* sub_3C217 copies the response back and extracts word_69E20 */

    /* --- CD init chain: sub_3B9AF / sub_3B9E8 / sub_3B84E / sub_3C3A6 --- */
    {
        u8 a2 = 0, a3 = 0, a4 = 0;
        assert(sub_3B9AF(0x123456, &a2, &a3, &a4) == 0x12);
        assert(a2 == 0x12 && a3 == 0x34 && a4 == 0x56);
        /* sub_3B9E8: sub_3B9AF(a1, v2, v4, v3) -> v2=0x12, v4=0x34, v3=0x56 */
        assert(sub_3B9E8(0x123456) == 75 * 0x34 + 4500 * 0x12 + 0x56 - 150);
        int r = sub_3B84E();
        assert(r == 0 && FDPS_AT(i16, 0x69DC8) == 256 &&
               FDPS_AT(i16, 0x69DCC) == 32 && FDPS_AT(i16, 0x69E54) == 0);
        FDPS_AT(i16, 0x69DB0) = 0;
        assert(sub_3C3A6(0) == 0);
        FDPS_AT(i16, 0x69DB0) = 1;
        FDPS_AT(i16, 0x69E54) = 1;
        int rc = sub_3C3A6(0);  /* sub_3BD15 overwrites word_69E20 from request */
        assert(rc == 1 || rc == 2);
    }

    /* --- CD status chain: sub_3BE38 / 3C1C2 / 3C573 / 3C5CB --- */
    {
        FDPS_AT(u8, 0x69E07) = 0;      /* force the else branch of sub_3C573 */
        FDPS_AT(i32, 0x69E0B) = 4242;
        FDPS_AT(i32, 0x69E01) = 1111;
        assert(sub_3C573() == 4242);
        assert(FDPS_AT(i32, 0x69DEC) == 1111 && FDPS_AT(i32, 0x69DE4) == 4242);

        /* sub_3BE38's return depends on the DOS request result block, so only
         * its deterministically assigned globals are asserted here. */
        FDPS_AT(u8, 0x69E07) = 20;
        FDPS_AT(i16, 0x69DFF) = 2;     /* 2+1 <= 20 -> both 3BE38 calls */
        (void)sub_3C573();
        assert(FDPS_AT(i16, 0x69DFF) == 2);  /* restored by the 2nd 3BE38 call */

        /* sub_3C1C2 writes the extracted status word to word_69E20. */
        (void)sub_3C1C2(100, 150);
        assert(FDPS_AT(u32, 0x69DE8) != 0);  /* request block was populated */

        /* sub_3C5CB calls sub_3C217 first; no crash with a valid index. */
        (void)sub_3C5CB(3);
        assert(FDPS_AT(i16, 0x69DFF) == 3);  /* last 3BE38 call sets a1 */
    }

    /* --- Map unit key selection: sub_2CA60 --- */
    {
        u8 *unit = FDPS_PTR(u8, 0x6D000);  /* scratch in the emulated address space */
        FDPS_AT(u32, 0x69CD8) = 0x6D000;
        memset(unit, 0, 80);
        assert(sub_2CA60(0, 0) == -1);     /* no keys set */
        unit['#'] = 1; unit['$'] = 1;      /* two selectable keys */
        assert(sub_2CA60(0, 0) == 0);
        assert(sub_2CA60(0, 1) == 2);
        assert(sub_2CA60(0, 2) == 0);      /* wraps: 2 % 2 + 1 = 1 -> first */
    }

    /* --- Battle unit setup: sub_23A90 equipment bonus --- */
    {
        FDPS_AT(u32, 0x64108) = 0x6E000;
        FDPS_AT(u32, 0x63FE0) = 0x6F000;
        u8 *b = FDPS_PTR(u8, 0x6E000);
        memset(b, 0, 80);
        *(i16 *)(b + 55) = 10; *(i16 *)(b + 57) = 20;
        *(i16 *)(b + 62) = 5;   /* v2[31] at byte 62 */
        *(i16 *)(b + 10) = 0;   /* equipment word i=0 no 0x40 bit */
        assert(sub_23A90(0) == 5);
        assert(*(i16 *)(b + 72) == 10 && *(i16 *)(b + 74) == 20 &&
               *(i16 *)(b + 76) == 5 && *(i16 *)(b + 78) == 5);
    }

    /* --- IDA-recovered string constants for sub_18920 --- */
    assert(strcmp(FDPS_PTR(const char, 0x6160C), "Friaprda.dat") == 0);
    assert(strcmp(FDPS_PTR(const char, 0x61619 + 3), "FriLevUp.dat") == 0);
    assert(strcmp(FDPS_PTR(const char, 0x6165F + 1), "MagicDat.dat") == 0);
    assert(strcmp(FDPS_PTR(const char, 0x61680), "RankUp.dat") == 0);
    assert(strcmp(FDPS_PTR(const char, 0x61E41 + 3), "StSel.cel") == 0);
    assert(strcmp(FDPS_PTR(const char, 0x61E4E + 2), "StBoard.cel") == 0);

    /* --- Palette nearest-colour: sub_2AF40 --- */
    {
        u8 pal[768];
        memset(pal, 0, sizeof pal);
        assert(sub_2AF40(0, 0, 0, pal) == 0);       /* exact first entry */
        pal[3] = 4;
        assert(sub_2AF40(4, 0, 0, pal) == 1);       /* exact second entry */
        pal[4] = 100;
        assert(sub_2AF40(0, 100, 0, pal) == 1);
    }

    /* --- Field map loading: sub_10B20 / sub_24D40 --- */
    {
        u8 *tile = FDPS_PTR(u8, 0x6C000);
        memset(tile, 0, 32);
        *(i16 *)tile = 2;
        *(i16 *)(tile + 2) = 2;
        for (int i = 0; i < 4; ++i) {
            tile[4 + 2 * i] = 0xFF;
            tile[5 + 2 * i] = 0xFF;
        }
        FDPS_AT(u32, 0x60144) = 0x6C000;
        sub_10B20();
        for (int i = 0; i < 4; ++i) {
            assert((tile[4 + 2 * i] & 0xC0) == 0);
            assert(tile[5 + 2 * i] == (u8)-1);
        }
        FDPS_AT(u32, 0x60144) = 0;

        u8 *unit = FDPS_PTR(u8, 0x6D000);
        memset(unit, 0, 80);
        *(i16 *)(unit + 55) = 10;
        *(i16 *)(unit + 57) = 20;
        *(i16 *)(unit + 62) = 30;
        unit[34] = 0; unit[35] = 0; unit[36] = 0;
        FDPS_AT(u32, 0x653F0) = 0x6D000;  /* unit array base */
        assert(sub_24D40(0) == 30);
        assert(*(i16 *)(unit + 78) == 30);
    }

    /* --- Map scrolling: sub_2D550 camera stepper --- */
    {
        u8 *dims = FDPS_PTR(u8, 0x6C100);
        *(i16 *)dims = 20;          /* map width in tiles */
        *(i16 *)(dims + 2) = 15;    /* map height in tiles */
        FDPS_AT(u32, 0x60144) = 0x6C100;
        FDPS_AT(i32, 0x69CD4) = 120;   /* camera x = 5 tiles */
        FDPS_AT(i32, 0x69CCC) = 120;   /* camera y = 5 tiles */
        FDPS_AT(i32, 0x69CE0) = 0;
        FDPS_AT(i32, 0x69CE4) = 0;
        FDPS_AT(i32, 0x69CD0) = 0;     /* no forced redraw */
        assert(sub_2D550(120, 144) == 1);
        assert(FDPS_AT(i32, 0x69CD4) == 120);
        assert(FDPS_AT(i32, 0x69CCC) == 144);
        assert(sub_2D550(144, 144) == 1);
        assert(FDPS_AT(i32, 0x69CD4) == 144);
        assert(FDPS_AT(i32, 0x69CCC) == 144);  /* y unchanged */
        FDPS_AT(u32, 0x60144) = 0;
    }

    /* --- SAF effect dispatch: sub_14140 / sub_13FD0 / sub_13ED0 --- */
    {
        u8 *saf = (u8 *)fdps_malloc32(256); /* de-guest: low-4GiB real ptr, fits u32 EffectCtx[5] */
        memset(saf, 0, 256);
        memcpy(saf, "SAF\x06", 4);
        *(u16 *)(saf + 12) = 1;      /* one frame */
        *(u32 *)(saf + 14) = 64;     /* frame table at +64 */
        *(u32 *)(saf + 64) = 80;     /* frame 0 at +80 */
        *(u16 *)(saf + 80 + 8) = 1;  /* v15[4]: sub-frame count, int16 at frame+8 */
        FDPS_EffectCtx fx = {0};
        fx[0] = 0x6D000; fx[1] = 368; fx[2] = 248;
        fx[3] = 24; fx[4] = 24; fx[5] = (u32)(uintptr_t)saf; fx[6] = 0;
        /* a2=0 avoids the audio stub; return value is v15[4] */
        assert(sub_14140(fx, 0) == 1);
        fx[6] = 1;                   /* frame index out of range */
        assert(sub_14140(fx, 0) == 0);
        free(saf);
    }

    /* --- SAF grid playback: sub_13FD0 draws a cols x rows tile grid; each
     * tile uses its own frame index and advances the destination (asm:
     * copy[3] = a1[3] per row, += tile_w per column; copy[4] += tile_h per
     * row; copy[6] = movsx [tile_ptr]). Plain blit (mode 0) so the output
     * bytes identify which tile frame was drawn where. --- */
    {
        u8 *saf = (u8 *)fdps_malloc32(512);
        memset(saf, 0, 512);
        *(u16 *)(saf + 7) = 2;         /* tile w */
        *(u16 *)(saf + 9) = 2;         /* tile h */
        *(u16 *)(saf + 22) = 1;        /* grid frame count (sub_13FD0) */
        *(u32 *)(saf + 24) = 28;       /* grid table */
        *(u32 *)(saf + 28) = 104;      /* grid frame 0 at +104 */
        *(u16 *)(saf + 32) = 2;        /* tile frame count (sub_13ED0) */
        *(u32 *)(saf + 34) = 40;       /* tile frame table */
        *(u32 *)(saf + 40) = 128;      /* tile frame 0 at +128 */
        *(u32 *)(saf + 44) = 144;      /* tile frame 1 at +144 */
        *(i16 *)(saf + 104) = 2;       /* cols */
        *(i16 *)(saf + 106) = 2;       /* rows */
        *(u16 *)(saf + 108) = 0; *(u16 *)(saf + 110) = 1;
        *(u16 *)(saf + 112) = 0; *(u16 *)(saf + 114) = 1;  /* tile frame ids */
        /* RLE: solid run of 2 px (token 0x01), two rows each */
        saf[128] = 0x01; saf[129] = 0xAA; saf[130] = 0x01; saf[131] = 0xAA;
        saf[144] = 0x01; saf[145] = 0xBB; saf[146] = 0x01; saf[147] = 0xBB;
        u8 *dst = (u8 *)fdps_malloc32(360 * 240);
        memset(dst, 0, 360 * 240);
        FDPS_EffectCtx fx = {0};
        fx[0] = (u32)(uintptr_t)dst; fx[1] = 360; fx[2] = 240;
        fx[3] = 10; fx[4] = 20;
        fx[5] = (u32)(uintptr_t)saf; fx[6] = 0;
        sub_13FD0(fx);
        assert(dst[20 * 360 + 10] == 0xAA && dst[20 * 360 + 11] == 0xAA &&
               dst[21 * 360 + 10] == 0xAA && dst[21 * 360 + 11] == 0xAA);
        assert(dst[20 * 360 + 12] == 0xBB && dst[21 * 360 + 13] == 0xBB);
        assert(dst[22 * 360 + 10] == 0xAA && dst[23 * 360 + 11] == 0xAA);
        assert(dst[22 * 360 + 12] == 0xBB && dst[23 * 360 + 13] == 0xBB);
        assert(dst[20 * 360 + 14] == 0 && dst[24 * 360 + 10] == 0);  /* outside */
        free(saf); free(dst);
    }

    /* --- Full effect chain: sub_14140 -> sub_13FD0 -> sub_13ED0 ->
     * sub_5664B case 9 (sub_5738B RGB555 additive blend). The sub-frame
     * entry with v18==1 must configure copy[7]=&gfx and copy[8]=9 so the
     * tile blends instead of copying — a plain copy would write colour 5,
     * the blend writes cube[(tab_a[5]+tab_b[0])>>4 ...] = 2. --- */
    {
        u8 *saf = (u8 *)fdps_malloc32(512);
        memset(saf, 0, 512);
        *(u16 *)(saf + 7) = 2; *(u16 *)(saf + 9) = 2;
        *(u16 *)(saf + 12) = 1;        /* top frame count (sub_14140) */
        *(u32 *)(saf + 14) = 18;       /* top frame table (field +14..+17) */
        *(u32 *)(saf + 18) = 64;       /* table entry at +18: frame 0 at +64 */
        *(i16 *)(saf + 64 + 8) = 1;    /* one sub-frame entry at +74 */
        *(u16 *)(saf + 74) = 0;        /* grid frame 0 */
        *(i16 *)(saf + 76) = 0; *(i16 *)(saf + 78) = 0;   /* no offsets */
        *(u8 *)(saf + 80) = 1;         /* v18 = 1: blend mode 9 */
        *(i16 *)(saf + 81) = 6;        /* dir = 16 - 6 = 10 */
        *(u16 *)(saf + 22) = 1;        /* grid count */
        *(u32 *)(saf + 24) = 28;
        *(u32 *)(saf + 28) = 104;
        *(i16 *)(saf + 104) = 1; *(i16 *)(saf + 106) = 1;  /* 1x1 grid */
        *(u16 *)(saf + 108) = 0;       /* tile frame 0 */
        *(u16 *)(saf + 32) = 1;        /* tile frame count */
        *(u32 *)(saf + 34) = 38;       /* tile frame table at +38 */
        *(u32 *)(saf + 38) = 128;
        saf[128] = 0x01; saf[129] = 5; saf[130] = 0x01; saf[131] = 5;
        /* blend tables for dir=10: d=6, tabA at +6*1024, tabB at +0x2400 */
        u32 *tab_a = FDPS_PTR(u32, 0x653F0 + (6 << 10));
        u32 *tab_b = FDPS_PTR(u32, 0x653F0 + (6 << 10) + 0x2400);
        u8 *cube = FDPS_PTR(u8, 0x643F0);
        tab_a[5] = 0x002020; tab_b[0] = 0;
        for (int i = 0; i < 4096; ++i) cube[i] = (u8)(i & 0xFF);
        u8 *dst = (u8 *)fdps_malloc32(360 * 240);
        memset(dst, 0, 360 * 240);
        FDPS_EffectCtx fx = {0};
        fx[0] = (u32)(uintptr_t)dst; fx[1] = 360; fx[2] = 240;
        fx[3] = 10; fx[4] = 20;
        fx[5] = (u32)(uintptr_t)saf; fx[6] = 0;
        assert(sub_14140(fx, 0) == 1);
        u32 v = (0x002020u + 0) >> 4;               /* 0x202 */
        v &= 0x0F0F0F;
        u8 expect = cube[(v & 0xFFFF) | (v >> 12)];  /* = 2 */
        assert(expect == 2 && expect != 5);
        assert(dst[20 * 360 + 10] == expect && dst[20 * 360 + 11] == expect &&
               dst[21 * 360 + 10] == expect && dst[21 * 360 + 11] == expect);
        assert(dst[20 * 360 + 12] == 0);            /* outside the tile */
        free(saf); free(dst);
    }

    /* --- RLE case 9 literal class (0x80-BF): n DISTINCT colour bytes, one
     * blended store each (asm: `loop` target is the lodsb). One reused byte
     * would desync the stream against real SAF data. --- */
    {
        intptr_t gfx[4] = { 0x653F0, 10, 0x643F0, 0 };
        u32 *tab_a = FDPS_PTR(u32, 0x653F0 + (6 << 10));
        u32 *tab_b = FDPS_PTR(u32, 0x653F0 + (6 << 10) + 0x2400);
        u8 *cube = FDPS_PTR(u8, 0x643F0);
        tab_a[1] = 0x001010; tab_a[5] = 0x002020; tab_b[0] = 0;
        for (int i = 0; i < 4096; ++i) cube[i] = (u8)(i & 0xFF);
        FDPS_AT(i16, 0x70024) = 2; FDPS_AT(i16, 0x70022) = 1;
        FDPS_AT(i32, 0x70030) = 0;
        u8 srcl[4] = { 0x81, 1, 5, 0 };   /* literal n=2: bytes 1 then 5 */
        u8 dstl[4] = { 0 };
        sub_5738B(0, (intptr_t)gfx, dstl, srcl);
        u32 v1 = (tab_a[1] + tab_b[0]) >> 4; v1 &= 0x0F0F0F;
        u8 e1 = cube[(v1 & 0xFFFF) | (v1 >> 12)];
        u32 v5 = (tab_a[5] + tab_b[0]) >> 4; v5 &= 0x0F0F0F;
        u8 e5 = cube[(v5 & 0xFFFF) | (v5 >> 12)];
        assert(e1 != e5);
        assert(dstl[0] == e1 && dstl[1] == e5);
    }

    /* --- RLE case 11 (sub_57686): blends against the FIXED index G[3],
     * never against dst (asm: value = tabA[byte] + tabB[G3]). --- */
    {
        intptr_t gfx[4] = { 0x653F0, 10, 0x643F0, 3 };   /* G[3] = 3 */
        u32 *tab_a = FDPS_PTR(u32, 0x653F0 + (6 << 10));
        u32 *tab_b = FDPS_PTR(u32, 0x653F0 + (6 << 10) + 0x2400);
        u8 *cube = FDPS_PTR(u8, 0x643F0);
        tab_a[5] = 0x002020; tab_b[3] = 0x000404;
        for (int i = 0; i < 4096; ++i) cube[i] = (u8)(i & 0xFF);
        FDPS_AT(i16, 0x70024) = 2; FDPS_AT(i16, 0x70022) = 1;
        FDPS_AT(i32, 0x70030) = 0;
        u8 src11[2] = { 0x01, 5 };        /* solid n=2, byte 5 */
        u8 dst11[2] = { 0x77, 0x77 };     /* dst must NOT affect the output */
        sub_57686(0, (intptr_t)gfx, dst11, src11);
        u32 v = (tab_a[5] + tab_b[3]) >> 4;
        v &= 0x0F0F0F;                 /* asm: and eax, 0x0F0F0F per channel */
        u8 e = cube[(v & 0xFFFF) | (v >> 12)];
        assert(dst11[0] == e && dst11[1] == e);
    }

    /* --- Tile visibility flags: sub_10C30 / sub_10B90 --- */
    {
        u8 *grid = FDPS_PTR(u8, 0x6B000);
        memset(grid, 0, 256);
        FDPS_AT(u32, 0x60144) = 0x6B000;  /* grid base */
        *(i16 *)grid = 4;                 /* width in tiles */
        *(i16 *)(grid + 2) = 4;           /* height in tiles */
        u8 *c = sub_10C30(1, 1);          /* centre of tile (1,1) */
        assert(c != NULL && *c == 0x40);
        /* left (0,1), right (2,1), up (1,0), down (1,2) all flagged 0x80 */
        assert((grid[4 + 2 * (0 + 4 * 1)] & 0x80) != 0);
        assert((grid[4 + 2 * (2 + 4 * 1)] & 0x80) != 0);
        assert((grid[4 + 2 * (1 + 4 * 0)] & 0x80) != 0);
        assert((grid[4 + 2 * (1 + 4 * 2)] & 0x80) != 0);
        FDPS_AT(u32, 0x60144) = 0;
    }

    /* --- COD event executor: sub_23280 (a3!=0 skips tile search) --- */
    {
        /* COD map data at 0x60140: enough for one 6-word event record */
        u8 *cod = FDPS_PTR(u8, 0x6C800);
        memset(cod, 0, 64);
        FDPS_AT(u32, 0x60140) = 0x6C800;
        FDPS_AT(i16, 0x6C800 + 11) = 3;   /* target x */
        FDPS_AT(i16, 0x6C800 + 13) = 4;   /* target y */

        u8 *map = FDPS_PTR(u8, 0x6C600);
        memset(map, 0, 64);
        FDPS_AT(u32, 0x6013C) = 0x6C600;
        FDPS_AT(u8, 0x6C600 + 2) = 1;     /* one map entry */
        u8 *e = map + 131;
        e[1] = 0;                         /* v9 < 60 -> sub_18AA0/18AD0 branch */
        e[4] = 2;                         /* v15 */
        e[0] = 7;                         /* v18 */
        FDPS_AT(u32, 0x63FD8) = 0x6CB00; /* sub_18AA0 base */
        FDPS_AT(u32, 0x63FEC) = 0x6CC00; /* sub_18AD0 base */
        memset(FDPS_PTR(u8, 0x6CB00), 0, 32);
        memset(FDPS_PTR(u8, 0x6CC00), 0, 32);

        u8 *grid = FDPS_PTR(u8, 0x6C400);
        memset(grid, 0, 64);
        FDPS_AT(u32, 0x60144) = 0x6C400;
        *(i16 *)grid = 4; *(i16 *)(grid + 2) = 4;

        FILE *icon = fopen("ICON.CEL", "rb");
        assert(icon != NULL);
        FDPS_AT(i32, 0x60150) = 0;
        sub_23280(0, (intptr_t)icon, 1);  /* a3!=0: v10/v11 from COD */
        fclose(icon);
        u8 *unit = FDPS_PTR(u8, FDPS_AT(u32, 0x69CD8));
        assert(unit[0] == 3 && unit[1] == 4);   /* spawn x/y */
        assert(unit[6] == 7);                   /* v18 */
        assert(FDPS_AT(i32, 0x60150) == 1);
        FDPS_AT(u32, 0x60144) = 0;
    }

    /* --- Palette transform: sub_2FDA0 --- */
    {
        /* palette block at a7: 16*1024 ints, source/dest in emulated space */
        u32 pal = 0x50000;
        u8 *src = FDPS_PTR(u8, 0x52000);
        u8 *dst = FDPS_PTR(u8, 0x53000);
        memset(src, 0, 8);
        memset(dst, 0xFF, 8);
        src[0] = 1; src[1] = 2;
        for (int k = 0; k < 4096; ++k)
            *(u32 *)FDPS_PTR(void, pal + 4 * k) = (u32)k * 0x00010001u;
        /* a10<=8 branch: v13=0, v14=2304, v17=(a10<<10)+a7 */
        assert(sub_2FDA0(0x52000, 4, 0x53000, 4, 2, 1,
                         (int)pal, 0x54000, 0, 8) == 1);
        assert(dst[0] != 0xFF || dst[1] != 0xFF);  /* wrote something */
    }

    /* --- Two-source palette transform: sub_2FFC0 --- */
    {
        /* Original is 32-bit flat: all pointer args are real pointer values
         * (decomp derefs with *(_DWORD *) directly). Use malloc'd buffers. */
        u32 *pal = (u32 *)calloc(1, 0x10000 + 9216 + 16);  /* a9 table base */
        u8 *s1 = (u8 *)calloc(1, 16);
        u8 *s2 = (u8 *)calloc(1, 16);
        u8 *dst = (u8 *)malloc(16);
        u8 *cube = (u8 *)calloc(1, 0x10000);  /* a10 cube base */
        memset(dst, 0xFF, 16);
        s1[0] = 1; s2[0] = 2;
        for (int k = 0; k < 4096; ++k) pal[k] = (u32)k * 0x00010001u;
        /* a11<=8: sources s1/s2, dest dst, 2 pixels x 1 row */
        assert(sub_2FFC0((intptr_t)s1, 4, (intptr_t)s2, 4, (intptr_t)dst, 4,
                         2, 1, (intptr_t)pal, (intptr_t)cube, 8) == 1);
        assert(dst[0] != 0xFF || dst[1] != 0xFF);
        free(cube); free(dst); free(s2); free(s1); free(pal);
    }

    /* --- Sprite draw sort: sub_2BFB0 --- */
    {
        u32 *order = (u32 *)FDPS_PTR(void, 0x6A000);
        FDPS_AT(i32, 0x69CDC) = 4;
        FDPS_AT(u8, 0x69CFE + 0) = 5;
        FDPS_AT(u8, 0x69CFE + 1) = 1;
        FDPS_AT(u8, 0x69CFE + 2) = 9;
        FDPS_AT(u8, 0x69CFE + 3) = 3;
        sub_2BFB0(0x6A000);
        assert(order[0] == 1 && order[1] == 3 && order[2] == 0 && order[3] == 2);
        FDPS_AT(i32, 0x69CDC) = 0;
    }

    /* --- Cursor viewport blit: sub_2C9B0 / sub_2C430 --- */
    {
        FDPS_AT(i32, 0x69CE4) = 24;
        FDPS_AT(i32, 0x69CE0) = 24;
        /* x=0 < 24 -> early return with a1; no blit */
        assert(sub_2C9B0(0, 0, 0, 0) == 0);
        /* y=0 < 24 -> no blit */
        assert(sub_2C9B0(48, 0, 0, 0) == 0);

        u8 *grid = FDPS_PTR(u8, 0x6B800);
        memset(grid, 0, 64);
        *(i16 *)grid = 8;
        FDPS_AT(u32, 0x60144) = 0x6B800;
        FDPS_AT(i32, 0x69CD4) = 48;
        FDPS_AT(i32, 0x69CCC) = 48;
        FDPS_AT(i32, 0x69CD0) = 6;   /* case 6: clear a tile flag */
        grid[2 * (8 * 2 + 2) + 5] = 0xFF;   /* base + 36 + 5 */
        sub_2C430(0);
        assert(FDPS_AT(u8, 0x6B800 + 2 * (8 * 2 + 2) + 5) == 0);
        FDPS_AT(i32, 0x69CD0) = 0;
        FDPS_AT(u32, 0x60144) = 0;
    }

    /* --- Map draw dispatcher: sub_2BCF0 (empty sprite list) --- */
    {
        FDPS_AT(i32, 0x69CDC) = 0;
        FDPS_AT(i32, 0x60150) = 0;      /* no units -> sub_2CFD0 is a no-op */
        FDPS_AT(i32, 0x69D14) = FDPS_AT(i32, 0x69D64);
        FDPS_AT(i32, 0x69CD0) = 0;      /* cursor switch: default */
        FDPS_AT(u8, 0x6014C) = 0;
        assert(sub_2BCF0(0) == 0);
        /* tick-change path with no units still advances the tick marker */
        FDPS_AT(i32, 0x69D14) = FDPS_AT(i32, 0x69D64) + 1;
        assert(sub_2BCF0(0) == 0);
        assert(FDPS_AT(i32, 0x69D14) == FDPS_AT(i32, 0x69D64));
        FDPS_AT(i32, 0x69CDC) = 0;
    }

    /* --- Platform shims --- */
    {
        /* Checked address-conversion seam (VGA_P / FDPS_LIN_P).
         * Ported from FD2/port3: one seam, bounds-checked, and no uint32
         * arithmetic folded into the address argument. */
        assert(VGA_P(FDPS_VGA_BASE) == FDPS_PTR(u8, 0xA0000));
        assert(VGA_P(0xA0504) == FDPS_PTR(u8, 0xA0504));
        /* the FD2 0x9FD84 bug: 0xA0504 - 6*320 wraps below 0xA0000 in uint32;
         * the seam must reject it instead of returning a wild +4GiB pointer. */
        assert(VGA_P(0xA0504u - 6u * 320u) == NULL);
        /* correct idiom: convert the base first, then offset in host math */
        assert(VGA_P(0xA0504) - 6u * 320u == FDPS_PTR(u8, 0x9FD84));
        assert(FDPS_LIN_P(0x60120) == FDPS_PTR(u8, 0x60120));
        assert(FDPS_LIN_P(0x200000) == NULL);  /* beyond emulated image */
        /* Typed pointer-cell access (de-guest rule): a real low-4GiB pointer
         * round-trips; a 64-bit pointer is refused (would truncate). */
        {
            void *lowp = (void *)(uintptr_t)0x12345000u;
            void *highp = (void *)(uintptr_t)0x555555555000ull;
            u32 saved = FDPS_AT(u32, 0x643CC);
            PTR_STORE(0x643CC, lowp);
            assert(PTR_LOAD(0x643CC) == lowp);
            PTR_STORE(0x643CC, highp);          /* refused, logged */
            assert(PTR_LOAD(0x643CC) == lowp);  /* unchanged */
            PTR_STORE(0x643CC, (void *)(uintptr_t)saved);
            assert(PTR_LOAD(0x643CC) != NULL || saved == 0);
            assert(PTR_LOAD(0x60150) == NULL);  /* 0x60150 is scalar, not ptr cell */
        }

        assert(j___delay(12345) == 0);
        /* default READY mode: lone `while((inp&8)==0);` exits at once */
        fdps_platform_vsync_reset();
        assert((fdps_platform_inp(986) & 8) != 0);
        /* DEADLOCK GUARD: a `while((inp&8)!=0);` in READY mode would hang on
         * a pure-constant shim; after VSYNC_GUARD repeats bit 3 auto-flips,
         * so this loop terminates without any mode switch. */
        fdps_platform_vsync_reset();
        while ((fdps_platform_inp(986) & 8) != 0) ;
        /* ALTERNATING mode: paired full-vblank idiom terminates.
         * Sequence after reset: 8 (==0 wait exits), 0 (!=0 wait exits), 8... */
        fdps_platform_vsync_alternating(1);
        fdps_platform_vsync_reset();
        assert((fdps_platform_inp(986) & 8) != 0); /* ==0 loop would exit */
        assert((fdps_platform_inp(986) & 8) == 0); /* !=0 loop would exit */
        assert((fdps_platform_inp(986) & 8) != 0); /* phase closed */
        /* mimic sub_322E0's 9 inner + 1 outer paired vblanks: 10 pairs.
         * Alternating phase is closed per pair, so all 20 reads terminate. */
        fdps_platform_vsync_reset();
        for (int k = 0; k < 10; ++k) {
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
        }
        assert((fdps_platform_inp(986) & 8) != 0); /* still in phase after 10 pairs */
        /* sub_2BC40 mixed idiom: lone `==0` (outer), then sub_2E840's
         * internal sub_2EFD0 `==0`, then `!=0` (outer end). In alternating
         * mode each wait needs at most 2 reads to see its exit value, so
         * this mixed sequence cannot deadlock regardless of phase. */
        fdps_platform_vsync_reset();
        while ((fdps_platform_inp(986) & 8) == 0) ;    /* sub_2BC40 outer */
        while ((fdps_platform_inp(986) & 8) == 0) ;    /* sub_2EFD0 inside sub_2E840 */
        while ((fdps_platform_inp(986) & 8) != 0) ;    /* sub_2BC40 outer end */
        fdps_platform_vsync_alternating(0);        /* restore READY for later tests */
        /* sub_20C30 is an integration path: it loads CHAPTER.SAF via a 32-bit
         * near pointer into the 9-word effect context, which a 64-bit host
         * cannot exercise without the real DOS loader.  Its vsync/delay
         * dependencies are validated above. */
    }

    /* --- sub_44CB2: return dword_605F2 (battle state flag) --- */
    {
        i32 saved = FDPS_AT(i32, 0x605F2);
        FDPS_AT(i32, 0x605F2) = 0;
        assert(sub_44CB2() == 0);
        FDPS_AT(i32, 0x605F2) = -1;
        assert(sub_44CB2() == -1);
        FDPS_AT(i32, 0x605F2) = 0x12345678;
        assert(sub_44CB2() == 0x12345678);
        FDPS_AT(i32, 0x605F2) = saved;
    }

    /* --- batch-1 leaf/mid functions (game_batch1.c) --- */
    {
        u32 saved_man = FDPS_AT(u32, A_MAN_DATA);
        i32 saved_cnt = FDPS_AT(i32, A_MAN_COUNT);
        i32 saved_state = FDPS_AT(i32, A_GAME_STATE);
        i32 saved_scene = FDPS_AT(i32, A_SCENE_ID);
        u8 *rec = FDPS_PTR(u8, 0x61000);
        FDPS_AT(u32, A_MAN_DATA) = 0x61000;

        /* sub_25210: 8 slots at +10,+12,+14,...,+24; count 0x80-bit-clear */
        memset(rec, 0, 80);
        rec[10] = 0x80; rec[12] = 0x80;  /* slots 0,1 occupied; 2..7 free */
        assert(sub_25210(0) == 6);

        /* sub_27810: expand 5-byte bitmask at +26..+30 into slot indices */
        memset(rec, 0, 80);
        u8 out[64];
        memset(out, 0xCC, sizeof out);
        rec[26] = 0x05;  /* bits 0 and 2 -> indices 0,2 */
        rec[27] = 0x01;  /* bit 0 -> index 8 */
        assert(sub_27810(0, (intptr_t)out) == 3);
        assert(out[0] == 0 && out[1] == 2 && out[2] == 8);

        /* sub_3A050: battle state decision; no units -> stays 2 (idle scene) */
        memset(rec, 0, 80);
        FDPS_AT(i32, A_MAN_COUNT) = 0;
        FDPS_AT(i32, A_GAME_STATE) = 0;
        FDPS_AT(i32, A_SCENE_ID) = 0;
        sub_3A050();
        assert(FDPS_AT(i32, A_GAME_STATE) == 2);

        /* sub_23950: empty unit table -> returns A_MAN_COUNT (0) */
        FDPS_AT(i32, A_MAN_COUNT) = 0;
        assert(sub_23950() == 0);

        /* sub_25110: no 0x40 adjacency bits -> -1 (safe leaf path) */
        memset(rec, 0, 80);
        assert(sub_25110(0, 0) == -1);

        /* sub_34290: scan free slots (0x80 clear at +10,+12,...) for a2 value.
         * sub_251D0(i) reads rec[2*i+11]; free slot 0 has value 7. */
        memset(rec, 0, 80);
        rec[11] = 7;   /* slot 0 value; slot 0 at +10 has 0x80 clear -> free */
        rec[12] = 0x80; /* slot 1 occupied */
        assert(sub_34290(0, 7) == 0);   /* first free slot matches 7 */
        assert(sub_34290(0, 99) == -1); /* no free slot has value 99 */

        /* sub_2DDC0 is link-verified only: it starts with sub_2B790() pathfinding
         * which resets byte_69D08/word_69D06, so its output is driven entirely
         * by a fully initialised battle grid (too fragile to fake here). */

        /* sub_15BD0: DAC ramp; force animation tick (63FBC != 69D64).
         * dword_60014=1 -> v2/v1/v3[1+i] written to DAC index 8+i. */
        {
            i32 saved_tick = FDPS_AT(i32, 0x63FBC);
            i32 saved_phase = FDPS_AT(i32, 0x60014);
            FDPS_AT(i32, 0x63FBC) = -1;
            FDPS_AT(i32, 0x69D64) = 5;
            FDPS_AT(i32, 0x60014) = 1;
            assert(sub_15BD0() == 7);           /* last loop index */
            /* DAC index 8 -> fdps_dac[24..26] = v2[1],v1[1],v3[1] */
            assert(fdps_dac[24] == 0x0b && fdps_dac[25] == 0x25 && fdps_dac[26] == 0x15);
            assert(FDPS_AT(i32, 0x60014) == 0); /* 1-1 = 0 (not -1) */
            FDPS_AT(i32, 0x63FBC) = saved_tick;
            FDPS_AT(i32, 0x60014) = saved_phase;
        }

        /* sub_545F7: returns address of static BSS buffer */
        assert(sub_545F7() == 0x6A3B0);

        /* sub_12550: unit class in {22,23,24,31,37} */
        FDPS_PTR(u8, sub_2CFA0(0))[32] = 22;
        assert(sub_12550(0) == 1);
        FDPS_PTR(u8, sub_2CFA0(0))[32] = 5;
        assert(sub_12550(0) == 0);

        /* sub_11DA0: collect passable cells (2x2 grid, cells at +5 stride 2) */
        {
            i32 saved_gridp = FDPS_AT(i32, A_GRID);
            u8 *g = FDPS_PTR(u8, 0x6F000); /* scratch in BSS area */
            memset(g, 0, 40);
            *(i16 *)g = 2; *(i16 *)(g + 2) = 2;
            g[5] = 0; g[7] = 255;   /* row0: cell(0,0) passable, (1,0) blocked */
            g[9] = 0; g[11] = 0;    /* row1: both passable */
            FDPS_AT(u32, A_GRID) = 0x6F000;
            u8 pairs[16];
            int n = sub_11DA0((intptr_t)pairs);
            assert(n == 3);
            assert(pairs[0] == 0 && pairs[1] == 0);  /* (x=0,y=0) */
            assert(pairs[2] == 0 && pairs[3] == 1);  /* (x=0,y=1) */
            assert(pairs[4] == 1 && pairs[5] == 1);  /* (x=1,y=1) */
            FDPS_AT(u32, A_GRID) = saved_gridp;
        }

        /* sub_1F4E0: status-entry render; put unit (5,5) inside camera window */
        {
            i32 saved_cx = FDPS_AT(i32, 0x69CE4);
            i32 saved_cy = FDPS_AT(i32, 0x69CE0);
            i32 saved_idx = FDPS_AT(i32, 0x64378);
            memset(rec, 0, 80);
            rec[0] = 5; rec[1] = 5;       /* unit a3 x,y */
            FDPS_AT(i32, 0x69CE4) = 120;  /* camera x tile*24 */
            FDPS_AT(i32, 0x69CE0) = 120;  /* camera y tile*24 */
            FDPS_AT(i32, 0x64378) = 0;
            assert(sub_1F4E0(123, 48, 0) == 3);  /* last loop index */
            assert(FDPS_AT(u8, 0x641E8) == 0);   /* unit index 0 */
            assert(FDPS_AT(u8, 0x64120) == 2 && FDPS_AT(u8, 0x64121) == 8);
            assert(FDPS_AT(i32, 0x64378) == 4);
            FDPS_AT(i32, 0x69CE4) = saved_cx;
            FDPS_AT(i32, 0x69CE0) = saved_cy;
            FDPS_AT(i32, 0x64378) = saved_idx;
        }

        /* sub_13670: a6=0 steps -> 0 matches, camera globals restored */
        {
            i32 saved_cx = FDPS_AT(i32, 0x69CD4);
            i32 saved_cy = FDPS_AT(i32, 0x69CCC);
            FDPS_AT(i32, 0x69CD4) = 120;
            FDPS_AT(i32, 0x69CCC) = 120;
            assert(sub_13670(0, 0, 0, 0, 0, 0, 0) == 0);
            assert(FDPS_AT(i32, 0x69CD4) == 120 && FDPS_AT(i32, 0x69CCC) == 120);
            FDPS_AT(i32, 0x69CD4) = saved_cx;
            FDPS_AT(i32, 0x69CCC) = saved_cy;
        }

        /* sub_137E0: target unit with byte[38]!=0 -> -1 (early return) */
        memset(rec, 0, 80);
        FDPS_PTR(u8, sub_2CFA0(1))[38] = 1;
        assert(sub_137E0(0, 1) == -1);

        /* sub_11E50: AoE filter with a4>=16 clears grid flags; no units -> 0. */
        {
            i32 saved_gridp = FDPS_AT(i32, A_GRID);
            i32 saved_cnt2 = FDPS_AT(i32, A_MAN_COUNT);
            u8 *g = FDPS_PTR(u8, 0x6F000);
            memset(g, 0, 80);
            *(i16 *)g = 4;    /* width  */
            *(i16 *)(g + 2) = 4; /* height */
            FDPS_AT(u32, A_GRID) = 0x6F000;
            FDPS_AT(i32, A_MAN_COUNT) = 0;
            /* a4=16 -> v19=0, clears flags in row/column 0; no units to collect */
            assert(sub_11E50(0, 0, 0, 16, 0, 0) == 0);
            FDPS_AT(i32, A_GRID) = saved_gridp;
            FDPS_AT(i32, A_MAN_COUNT) = saved_cnt2;
        }

        FDPS_AT(u32, A_MAN_DATA) = saved_man;
        FDPS_AT(i32, A_MAN_COUNT) = saved_cnt;
        FDPS_AT(i32, A_GAME_STATE) = saved_state;
        FDPS_AT(i32, A_SCENE_ID) = saved_scene;
    }

    /* --- batch-3 layer 0: recursion-depth counters + thunks --- */
    {
        i32 saved = FDPS_AT(i32, 0x605F6);
        FDPS_AT(i32, 0x605F6) = 10;
        assert(sub_444FC() == 11 && FDPS_AT(i32, 0x605F6) == 11);
        assert(sub_44509() == 10 && FDPS_AT(i32, 0x605F6) == 10);
        assert(sub_3D7B4() == 11);
        assert(sub_3D7B9() == 10);
        assert(FDPS_AT(i32, 0x605F6) == 10);
        FDPS_AT(i32, 0x605F6) = saved;
    }

    /* --- batch-3: sub_39A60 uppercase-name table lookup --- */
    {
        /* header 11 bytes: name[0..4], u16 table_offset@5, u32 count@7 */
        u8 table[11 + 2 * 26];
        memset(table, 0, sizeof table);
        memcpy(table, "KEYAB", 5);
        u16 off = 11; memcpy(table + 5, &off, 2);
        u32 cnt = 2;  memcpy(table + 7, &cnt, 4);
        u8 *e0 = table + 11, *e1 = table + 11 + 26;
        memcpy(e0, "ALPHA\0", 6);  u32 val0 = 100; memcpy(e0 + 13, &val0, 4); i32 ret0 = 7; memcpy(e0 + 22, &ret0, 4);
        memcpy(e1, "BETA\0", 5);   u32 val1 = 200; memcpy(e1 + 13, &val1, 4); i32 ret1 = 9; memcpy(e1 + 22, &ret1, 4);
        char key[8] = "alpha";
        u32 out = 0;
        int r = sub_39A60((intptr_t)table, (intptr_t)key, &out);
        assert(r == (int)((intptr_t)table + 7) && out == 100);  /* hit entry 0 */
        char miss[8] = "gamma";
        out = 0;
        assert(sub_39A60((intptr_t)table, (intptr_t)miss, &out) == 0);
    }

    /* --- batch-3: funcs_2A82E chapter dispatch (out-of-range is a no-op) --- */
    {
        FDPS_AT(i32, 0x69CF4) = 30;   /* == table length: must not dispatch */
        funcs_2A82E();
        FDPS_AT(i32, 0x69CF4) = -1;
        funcs_2A82E();
    }

    /* --- batch-3: sub_30790 audio dispatch honours the init flags --- */
    {
        FDPS_AT(u8, 0x69D70) = 0;
        FDPS_AT(u8, 0x69D71) = 0;
        assert(sub_30790((u8 *)"", 1, -1, -1) == -1);  /* not initialised */
    }

    /* --- sub_21620 opcode handlers: audio no-op --- */
    assert(sub_304D0(0) == 0);   /* AIL audio disabled on host -> not ready */

    printf("FDPS reconstruction checks passed\n");
    return 0;
}
