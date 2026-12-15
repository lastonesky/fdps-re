/* RECONSTRUCTED (exact) — RLE variants 1, 2, 3 with colour mapping
 * source: ../analysis/decomp/0567FD.c/.asm.txt  (case 1)
 *         ../analysis/decomp/056895.c/.asm.txt  (case 2)
 *         ../analysis/decomp/056927.c/.asm.txt  (case 3)
 *
 * Token layout (from raw assembly, same as case 0):
 *   0x00-0x3F solid:   one raw byte -> colour, rep stosb n
 *   0x40-0x7F odd:     one raw byte -> colour, write at dst+1,dst+3,...
 *   0x80-0xBF literal: n raw bytes, each mapped, written sequentially
 *   0xC0-0xFF: case 1 re-maps n existing destination pixels through pal;
 *              cases 2/3 skip n pixels (add edi, ecx).
 * Colour mapping:
 *   case 1/2: al = *(pal + raw), pal = *(DWORD *)(gfx + 28)
 *   case 3:   al = gfx[29] + (gfx[30] & (gfx[28] + raw)) */

#include "fdps_orig.h"

/* case 1: 0xC0-FF re-maps the n destination pixels already in place */
char sub_567FD(u8 *src, u8 *dst, int pitch_delta, intptr_t gfx) {
    /* Original reads a 32-bit flat address at gfx+28; resolve it through
     * the emulated DOS address space, like every other original pointer. */
    u8 *pal = FDPS_PTR(u8, *(u32 *)((u8 *)(void *)gfx + 28));
    int rows = FDPS_AT(i16, 0x70022);
    while (rows != 0) {
        int bx = FDPS_AT(i16, 0x70024);
        while (bx != 0) {
            u8 token = *src++;
            u8 cl1 = (u8)(token << 1);
            int n = (token & 0x3F) + 1;
            if (token & 0x80) {
                if (cl1 & 0x80) {
                    /* 0xC0-FF: mov al,[edi]; mov al,[eax+ebp]; stosb; loop */
                    bx -= n;
                    for (int i = 0; i < n; ++i) {
                        u8 raw = *dst;
                        *dst++ = pal[raw];
                    }
                } else {
                    /* 0x80-BF: literal n bytes, each mapped */
                    bx -= n;
                    for (int i = 0; i < n; ++i) {
                        u8 raw = *src++;
                        *dst++ = pal[raw];
                    }
                }
            } else if (cl1 & 0x80) {
                /* odd: one raw byte mapped, write every other pixel */
                u8 c = pal[*src++];
                bx -= 2 * n;
                for (int i = 0; i < n; ++i) { ++dst; *dst++ = c; }
            } else {
                /* solid: one raw byte mapped, fill n */
                u8 c = pal[*src++];
                bx -= n;
                for (int i = 0; i < n; ++i) *dst++ = c;
            }
        }
        dst += pitch_delta;
        FDPS_AT(i16, 0x70022) = (i16)(rows - 1);
        rows = FDPS_AT(i16, 0x70022);
    }
    return 0;
}

/* case 2: 0xC0-FF is skip; other classes map through pal */
char sub_56895(u8 *src, u8 *dst, int pitch_delta, intptr_t gfx) {
    u8 *pal = (u8 *)(intptr_t)*(u32 *)((u8 *)(void *)gfx + 28);
    int rows = FDPS_AT(i16, 0x70022);
    while (rows != 0) {
        int bx = FDPS_AT(i16, 0x70024);
        while (bx != 0) {
            u8 token = *src++;
            u8 cl1 = (u8)(token << 1);
            int n = (token & 0x3F) + 1;
            if (token & 0x80) {
                if (cl1 & 0x80) {
                    dst += n; bx -= n; /* skip */
                } else {
                    bx -= n;
                    for (int i = 0; i < n; ++i) *dst++ = pal[*src++];
                }
            } else if (cl1 & 0x80) {
                u8 c = pal[*src++];
                bx -= 2 * n;
                for (int i = 0; i < n; ++i) { ++dst; *dst++ = c; }
            } else {
                u8 c = pal[*src++];
                bx -= n;
                for (int i = 0; i < n; ++i) *dst++ = c;
            }
        }
        dst += pitch_delta;
        FDPS_AT(i16, 0x70022) = (i16)(rows - 1);
        rows = FDPS_AT(i16, 0x70022);
    }
    return 0;
}

/* case 3: same layout as case 2; colour uses three bytes at gfx+28..30 */
char sub_56927(u8 *src, u8 *dst, intptr_t pitch_delta, intptr_t gfx) {
    u8 dh = *(u8 *)(gfx + 28);
    u8 dl = *(u8 *)(gfx + 29);
    u8 ah = *(u8 *)(gfx + 30);
    int rows = FDPS_AT(i16, 0x70022);
    while (rows != 0) {
        int bx = FDPS_AT(i16, 0x70024);
        while (bx != 0) {
            u8 token = *src++;
            u8 cl1 = (u8)(token << 1);
            int n = (token & 0x3F) + 1;
            if (token & 0x80) {
                if (cl1 & 0x80) { dst += n; bx -= n; }
                else {
                    bx -= n;
                    for (int i = 0; i < n; ++i) {
                        u8 c = (u8)(dh + *src++);
                        c = (u8)(c & ah);
                        c = (u8)(c + dl);
                        *dst++ = c;
                    }
                }
            } else if (cl1 & 0x80) {
                u8 c = (u8)(dh + *src++);
                c = (u8)(c & ah);
                c = (u8)(c + dl);
                bx -= 2 * n;
                for (int i = 0; i < n; ++i) { ++dst; *dst++ = c; }
            } else {
                u8 c = (u8)(dh + *src++);
                c = (u8)(c & ah);
                c = (u8)(c + dl);
                bx -= n;
                for (int i = 0; i < n; ++i) *dst++ = c;
            }
        }
        dst += pitch_delta;
        FDPS_AT(i16, 0x70022) = (i16)(rows - 1);
        rows = FDPS_AT(i16, 0x70022);
    }
    return 0;
}

/* RECONSTRUCTED (from asm) — sub_5738B @0x5738B (case 9) and
 * sub_57686 @0x57686 (case 11): RLE with RGB555 additive colour blend.
 *
 * Register ABI (.asm.txt): EDX=a1 pitch_delta -> dword_70030, EBP=gfx struct,
 * EDI=dst, ESI=src.  The gfx struct is the four adjacent stack cells v3..v6
 * built by sub_2CB30 (asm: `mov [ebp+var_40], offset dword_653F0`;
 * `mov [ebp+var_38], offset byte_643F0`):
 *   gfx[0] = 0x653F0  (linear base of an 18*256-dword blend table)
 *   gfx[1] = direction (7/8/10)
 *   gfx[2] = 0x643F0  (linear base of the 16^3 RGB cube LUT)
 *   gfx[3] = fixed colour index (case 11: the blend target)
 * Both are GUEST LINEAR addresses -> convert once with FDPS_PTR.
 *
 * dir>8: d=16-dir, tabA=base+(d<<10)+0,      tabB=base+(d<<10)+0x2400
 * dir<=8:d=dir,    tabA=base+(d<<10)+0x2400, tabB=base+(d<<10)+0
 * Blend per pixel:
 *   c = (tabA[sprite_byte] + tabB[dst_pixel]) >> 4 & 0x0F0F0F
 *   out = cube[ (c & 0xFFFF) | (c >> 12) ]
 * Case 11 blends against the FIXED index instead of dst:
 *   c = (tabA[sprite_byte] + tabB[gfx[3]]) >> 4 & 0x0F0F0F
 */
#include <stdio.h>
#include <string.h>

static inline u8 blend_pixel(u32 a, u8 dstpix, u32 *tab_b, u8 *cube) {
    u32 v = (a + tab_b[dstpix]) >> 4;
    v &= 0x0F0F0F;
    u8 out = cube[(v & 0xFFFF) | (v >> 12)];
    return out;
}

/* case 11 blends against a pre-resolved fixed table entry (no dst read). */
static inline u8 blend_fixed(u32 a, u32 fixed, u8 *cube) {
    u32 v = (a + fixed) >> 4;
    v &= 0x0F0F0F;
    return cube[(v & 0xFFFF) | (v >> 12)];
}

/* case 9: solid/odd/literal pixels each blend against the CURRENT dst value. */
char sub_5738B(int a1, intptr_t gfx, u8 *dst, u8 *src) {
    FDPS_AT(i32, 0x70030) = a1;   /* asm: mov ds:dword_70030, edx (pitch delta) */
    intptr_t *G = (intptr_t *)gfx;
    u8 *cube = FDPS_PTR(u8, G[2]);
    u32 dir = (u32)G[1];
    u32 d = dir > 8 ? (16 - dir) : dir;
    u32 shift_a = dir > 8 ? 0 : 0x2400, shift_b = dir > 8 ? 0x2400 : 0;
    u32 *tab_a = FDPS_PTR(u32, G[0] + (d << 10) + shift_a);
    u32 *tab_b = FDPS_PTR(u32, G[0] + (d << 10) + shift_b);
    int bx = (u16)FDPS_AT(i16, 0x70024);
    int rows = (u16)FDPS_AT(i16, 0x70022);
    u32 a = 0;
    while (rows-- != 0) {
        bx = (u16)FDPS_AT(i16, 0x70024);
        while (bx != 0) {
            u8 token = *src++;
            u8 cl1 = (u8)(token << 1);
            int n = (token & 0x3F) + 1;
            if (token & 0x80) {
                if (cl1 & 0x80) {            /* 0xC0-FF: skip */
                    dst += n; bx -= n;
                } else {                     /* 0x80-BF: literal — n DISTINCT
                                              * bytes (asm loop re-lodsb's) */
                    bx -= n;
                    for (int i = 0; i < n; ++i) {
                        a = tab_a[*src++];
                        *dst = blend_pixel(a, *dst, tab_b, cube); dst++;
                    }
                }
            } else if (cl1 & 0x80) {         /* 0x40-7F: odd (blend every 2nd) */
                a = tab_a[*src++]; bx -= 2 * n;
                for (int i = 0; i < n; ++i) { dst++; *dst = blend_pixel(a, *dst, tab_b, cube); dst++; }
            } else {                         /* 0x00-3F: solid */
                a = tab_a[*src++]; bx -= n;
                for (int i = 0; i < n; ++i) { *dst = blend_pixel(a, *dst, tab_b, cube); dst++; }
            }
        }
        dst += FDPS_AT(i32, 0x70030);   /* asm: add edi, ds:dword_70030 (32-bit) */
    }
    return 0;
}

/* case 11 (asm 0x57686): blend each sprite byte against the FIXED index
 * G[3] — the body never reads dst. Classes: 0x00-3F solid (1 byte, rep
 * stosb), 0x40-7F odd (1 byte, every other pixel), 0x80-BF literal (n
 * distinct bytes, one blended store each), 0xC0-FF skip. */
char sub_57686(int a1, intptr_t gfx, u8 *dst, u8 *src) {
    FDPS_AT(i32, 0x70030) = a1;   /* asm: mov ds:dword_70030, edx */
    intptr_t *G = (intptr_t *)gfx;
    u8 *cube = FDPS_PTR(u8, G[2]);
    u32 dir = (u32)G[1];
    u32 d = dir > 8 ? (16 - dir) : dir;
    u32 shift_a = dir > 8 ? 0 : 0x2400, shift_b = dir > 8 ? 0x2400 : 0;
    u32 *tab_a = FDPS_PTR(u32, G[0] + (d << 10) + shift_a);
    u32 *tab_b = FDPS_PTR(u32, G[0] + (d << 10) + shift_b);
    u32 fixed = tab_b[(u32)G[3]];   /* asm: a = paired_tab[G3], fixed for all rows */
    int bx = (u16)FDPS_AT(i16, 0x70024);
    int rows = (u16)FDPS_AT(i16, 0x70022);
    while (rows-- != 0) {
        bx = (u16)FDPS_AT(i16, 0x70024);
        while (bx != 0) {
            u8 token = *src++;
            u8 cl1 = (u8)(token << 1);
            int n = (token & 0x3F) + 1;
            if (token & 0x80) {
                if (cl1 & 0x80) {            /* 0xC0-FF: skip */
                    dst += n; bx -= n;
                } else {                     /* 0x80-BF: literal, one byte each */
                    bx -= n;
                    for (int i = 0; i < n; ++i)
                        *dst++ = blend_fixed(tab_a[*src++], fixed, cube);
                }
            } else if (cl1 & 0x80) {         /* 0x40-7F: odd */
                bx -= 2 * n;
                u8 c = blend_fixed(tab_a[*src++], fixed, cube);
                for (int i = 0; i < n; ++i) { dst++; *dst = c; dst++; }
            } else {                         /* 0x00-3F: solid (rep stosb) */
                bx -= n;
                u8 c = blend_fixed(tab_a[*src++], fixed, cube);
                memset(dst, c, (size_t)n); dst += n;
            }
        }
        dst += FDPS_AT(i32, 0x70030);
    }
    return 0;
}


/* case 10 (asm 0x57503): same fixed-index blend tables as case 11, but
 * 0xC0-FF re-blends the n EXISTING destination pixels in place (instead of
 * skipping). Layout: 00-3F solid, 40-7F odd, 80-BF literal, C0-FF in-place. */
char sub_57503(int a1, intptr_t gfx, u8 *dst, u8 *src) {
    FDPS_AT(i32, 0x70030) = a1;
    intptr_t *G = (intptr_t *)gfx;
    u8 *cube = FDPS_PTR(u8, G[2]);
    u32 dir = (u32)G[1];
    u32 d = dir > 8 ? (16 - dir) : dir;
    /* ASM 57503: fixed table (used with G[3]) is +0x2400 when dir>8,
     * sprite table is +0x2400 when dir<=8 (opposite of case 11). */
    u32 fixed_shift = dir > 8 ? 0x2400 : 0;
    u32 sprite_shift = dir > 8 ? 0 : 0x2400;
    u32 *tab_fixed = FDPS_PTR(u32, G[0] + (d << 10) + fixed_shift);
    u32 *tab_sprite = FDPS_PTR(u32, G[0] + (d << 10) + sprite_shift);
    u32 fixed = tab_fixed[(u32)G[3]];
    int rows = (u16)FDPS_AT(i16, 0x70022);
    while (rows-- != 0) {
        int bx = (u16)FDPS_AT(i16, 0x70024);
        while (bx != 0) {
            u8 token = *src++;
            u8 cl1 = (u8)(token << 1);
            int n = (token & 0x3F) + 1;
            if (token & 0x80) {
                if (cl1 & 0x80) {            /* 0xC0-FF: remap dst in place */
                    bx -= n;
                    for (int i = 0; i < n; ++i) {
                        *dst = blend_fixed(tab_sprite[*dst], fixed, cube);
                        dst++;
                    }
                } else {                     /* 0x80-BF: literal */
                    bx -= n;
                    for (int i = 0; i < n; ++i)
                        *dst++ = blend_fixed(tab_sprite[*src++], fixed, cube);
                }
            } else if (cl1 & 0x80) {         /* 0x40-7F: odd */
                bx -= 2 * n;
                u8 c = blend_fixed(tab_sprite[*src++], fixed, cube);
                for (int i = 0; i < n; ++i) { dst++; *dst = c; dst++; }
            } else {                         /* 0x00-3F: solid */
                bx -= n;
                u8 c = blend_fixed(tab_sprite[*src++], fixed, cube);
                memset(dst, c, (size_t)n); dst += n;
            }
        }
        dst += FDPS_AT(i32, 0x70030);
    }
    return 0;
}
