/* RECONSTRUCTED (exact) — 2D tiled RLE variant 4 and its skip helper
 * source: ../analysis/decomp/0569CE.c/.asm.txt (sub_569CE @0x569CE-0x56B39)
 *         ../analysis/decomp/056B39.c (sub_56B39 @0x56B39-0x56B9A)
 *
 * 2D layout from gfx+28/+30 (tile w/h) and word_7002E (row pitch):
 *   word_70028=tile w, word_7002A=tile h, word_7002C=rows remaining,
 *   word_70026=row counter, dword_70030=pitch - tile w.
 * sub_56B39 only advances the source past one full RLE row (no output). */

#include "fdps_orig.h"

/* RECONSTRUCTED (exact) — sub_572C1 @0x572C1-0x5735D (case 7)
 * Horizontal mirror: writes from dst+width-1 backwards; row advance uses
 * word_7002E (pitch). Token layout: solid/odd/solid/literal. */
char sub_572C1(u8 *dst, u8 *src) {
    int v4 = (u16)FDPS_AT(i16, 0x7002E);
    int v3, result = 0;
    u8 *v5;
    u8 token = 0, v7 = 0;

    do {
        v3 = (u16)FDPS_AT(i16, 0x70024);
        v5 = dst + v3 - 1;
        do {
            while (1) {
                while (1) {
                    token = *src++;
                    v7 = (u8)(token << 1);
                    result = token;
                    if (token & 0x80) break;
                    int n = (token & 0x3F) + 1;
                    if (v7 & 0x80) {
                        v3 -= 2 * n;
                        u8 colour = *src++;
                        for (int i = 0; i < n; ++i) { --v5; *v5 = colour; --v5; }
                        if ((u16)v3 == 0) goto ROW_ADV7;
                    } else {
                        v3 -= n;
                        u8 colour = *src++;
                        for (int i = 0; i < n; ++i) *v5-- = colour;
                        if ((u16)v3 == 0) goto ROW_ADV7;
                    }
                }
                /* token < 0 */
                int n = (token & 0x3F) + 1;
                if (v7 & 0x80) {
                    v5 -= n;
                    v3 -= n;
                    if ((u16)v3 == 0) goto ROW_ADV7;
                } else {
                    v3 -= n;
                    for (int i = 0; i < n; ++i) { result = *src++; *v5-- = result; }
                    if ((u16)v3 == 0) goto ROW_ADV7;
                }
            }
        } while ((u16)v3 != 0);
    ROW_ADV7:
        dst = v5 + v4;
        FDPS_AT(i16, 0x70022) = (i16)(FDPS_AT(i16, 0x70022) - 1);
    } while (FDPS_AT(i16, 0x70022) != 0);
    return (char)result;
}

char sub_56B39(u8 **src) {
    /* ASM 056B39.asm.txt, verified with capstone + Unicorn single-step.
     * lodsb at 0x56B40 advances ESI by 1 for EVERY token. Then per class:
     *   00-3F (0x56B58): sub bx,cx; INC ESI    -> ESI += 1(lodsb)+1 = +2
     *   40-7F (0x56B67): INC ESI; sub bx,cx x2 -> ESI += 2, BX -= 2n
     *   80-BF (0x56B81): sub bx,cx; ADD ESI,ECX -> ESI += 1+n
     *   C0-FF (0x56B91): sub bx,cx              -> ESI += 1
     * n = (token & 0x3F) + 1. BX is 16-bit; loop until exactly zero. */
    u8 *a2 = *src;
    i16 v2 = FDPS_AT(i16, 0x70024);
    u8 token, b1;
    int n;

    for (;;) {
        token = *a2++;                 /* lodsb: ESI +1 */
        b1 = (u8)(token << 1);
        n = (token & 0x3F) + 1;
        if (token & 0x80) {
            if (b1 & 0x80) {           /* C0-FF: sub bx,cx only */
                v2 = (i16)(v2 - n);
            } else {                   /* 80-BF: sub bx,cx; add esi,ecx */
                v2 = (i16)(v2 - n);
                a2 += n;
            }
        } else {
            if (b1 & 0x80) {           /* 40-7F: inc esi; sub bx,cx x2 */
                ++a2;
                v2 = (i16)(v2 - 2 * n);
            } else {                   /* 00-3F: sub bx,cx; inc esi */
                v2 = (i16)(v2 - n);
                ++a2;
            }
        }
        if (v2 == 0) { *src = a2; return (char)token; }
    }
}

char sub_569CE(intptr_t gfx, u8 *dst, u8 *src) {
    u8 *const src0 = src;  /* ASM: row-advance reloads ESI from entry value */
    u16 v3;
    i16 v4, v5;
    unsigned i;
    int result = 0;

    /* ASM: mov dx,[ebp+1Ch] / mov dx,[ebp+1Eh] -- Hex-Rays mis-rendered
     * these stack-param offsets as "a1+28/a1+30" (28dec=0x1C, 30dec=0x1E).
     * a6 is a PACKED pair: low16=tile-width(v10), high16=tile-height(v11).
     * It is NOT a pointer; dereferencing 0x20004 gave bogus word_7002C=20480. */
    FDPS_AT(i16, 0x70028) = (i16)(u16)(gfx & 0xFFFF);
    FDPS_AT(i16, 0x7002A) = (i16)(u16)((gfx >> 16) & 0xFFFF);
    FDPS_AT(i16, 0x7002C) = FDPS_AT(i16, 0x7002A);
    FDPS_AT(i16, 0x70026) = FDPS_AT(i16, 0x7002A);
    FDPS_AT(i32, 0x70030) = (u16)(FDPS_AT(i16, 0x7002E) - FDPS_AT(i16, 0x70028));
    v3 = FDPS_AT(i16, 0x70024);

    /* One outer row per word_7002C; LABEL_3 (loc_56A21) re-reads the next
     * token without advancing the row. Row advance (loc_56AF4) happens only
     * when a tile is completely filled (v4 reaches 0). */
    do {
        v4 = FDPS_AT(i16, 0x70028);
        v5 = FDPS_AT(i16, 0x70028);
    NEXT_TOKEN:
        {
            u8 token = *src++;
            u8 v7 = (u8)(token << 1);
            result = token;
            if (token & 0x80) {
                int n = (token & 0x3F) + 1;
                if (v7 & 0x80) {
                    /* 0xC0-FF: skip dst cells */
                    int v15 = n;
                    for (;;) {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            if (--v15 == 0) goto NEXT_TOKEN;
                        }
                        v5 = (i16)(v5 - v3);
                        ++dst;
                        if (--v4 == 0) goto ROW_ADVANCE;
                    }
                } else {
                    /* 0x80-BF: literal bytes */
                    int v14 = n;
                    for (;;) {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            ++src;
                            if (--v14 == 0) goto NEXT_TOKEN;
                        }
                        v5 = (i16)(v5 - v3);
                        result = *src;
                        *dst++ = *src;
                        if (--v4 == 0) goto ROW_ADVANCE;
                    }
                }
            } else {
                u8 v9 = (u8)(token << 2);
                int n = (v9 >> 2) + 1;
                if (v7 & 0x80) {
                    /* 0x40-7F: checkerboard colour */
                    int v11 = 2 * n;
                    u8 colour = *src++;
                    int v12 = 0;
                    for (;;) {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            v12 ^= 1;
                            if (--v11 == 0) goto NEXT_TOKEN;
                        }
                        v5 = (i16)(v5 - v3);
                        if (v12 != 0) *dst = colour;
                        ++dst;
                        if (--v4 == 0) goto ROW_ADVANCE;
                    }
                } else {
                    /* 0x00-3F: solid colour */
                    int v10 = n;
                    u8 colour = *src++;
                    for (;;) {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            if (--v10 == 0) goto NEXT_TOKEN;
                        }
                        v5 = (i16)(v5 - v3);
                        *dst++ = colour;
                        if (--v4 == 0) goto ROW_ADVANCE;
                    }
                }
            }
        }
    ROW_ADVANCE:
        src = src0;  /* ASM 0x56AF4: pop esi restores entry ESI before the for loop */
        for (i = FDPS_AT(i16, 0x70026);
             i <= (unsigned)FDPS_AT(i16, 0x70022);
             i += FDPS_AT(i16, 0x7002A))
            result = sub_56B39(&src);
        FDPS_AT(i16, 0x70026) = (i16)(i - FDPS_AT(i16, 0x70022));
        dst += FDPS_AT(i32, 0x70030);
        FDPS_AT(i16, 0x7002C) = (i16)(FDPS_AT(i16, 0x7002C) - 1);
    } while (FDPS_AT(i16, 0x7002C) != 0);
    return (char)result;
}
