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
    u8 *a2 = *src;
    int v2 = FDPS_AT(i16, 0x70024);
    int result = 0;
    u8 token = 0, v4 = 0;
    int n = 0;

    do {
        while (1) {
            while (1) {
                token = *a2++;
                v4 = (u8)(token << 1);
                result = token;
                if (token & 0x80) break;
                n = (token & 0x3F) + 1;
                if (v4 & 0x80) {
                    ++a2;
                    v2 -= 2 * n;
                    if (v2 == 0) { *src = a2; return (char)result; }
                } else {
                    v2 -= n;
                    ++a2;
                    if (v2 == 0) { *src = a2; return (char)result; }
                }
            }
            /* token < 0 */
            n = (token & 0x3F) + 1;
            if (v4 & 0x80) break;
            v2 -= n;
            a2 += n;
            if (v2 == 0) { *src = a2; return (char)result; }
        }
        v2 -= n;
    } while (v2 != 0);
    *src = a2;
    return (char)result;
}

char sub_569CE(intptr_t gfx, u8 *dst, u8 *src) {
    u16 v3;
    i16 v4, v5;
    unsigned i;
    int result = 0;

    FDPS_AT(i16, 0x70028) = *(i16 *)(gfx + 28);
    FDPS_AT(i16, 0x7002A) = *(i16 *)(gfx + 30);
    FDPS_AT(i16, 0x7002C) = FDPS_AT(i16, 0x7002A);
    FDPS_AT(i16, 0x70026) = FDPS_AT(i16, 0x7002A);
    FDPS_AT(i32, 0x70030) = (u16)(FDPS_AT(i16, 0x7002E) - FDPS_AT(i16, 0x70028));
    v3 = FDPS_AT(i16, 0x70024);

    do {
        v4 = FDPS_AT(i16, 0x70028);
        v5 = FDPS_AT(i16, 0x70028);
        {
            u8 token = *src++;
            u8 v7 = (u8)(token << 1);
            result = token;
            if (token & 0x80) {
                int n = (token & 0x3F) + 1;
                if (v7 & 0x80) {
                    /* 0xC0-FF: advance dst cells, skipping src bytes */
                    int v15 = n;
                    do {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            if (--v15 == 0) goto ROW_ADVANCE;
                        }
                        v5 = (i16)(v5 - v3);
                        ++dst;
                        --v4;
                    } while (v4 != 0);
                } else {
                    /* 0x80-BF: literal n bytes written to successive cells */
                    int v14 = n;
                    do {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            ++src;
                            if (--v14 == 0) goto ROW_ADVANCE;
                        }
                        v5 = (i16)(v5 - v3);
                        result = *src;
                        *dst++ = *src;
                        --v4;
                    } while (v4 != 0);
                }
            } else {
                u8 v9 = (u8)(token << 2);
                int n = (v9 >> 2) + 1;
                if (v7 & 0x80) {
                    int v11 = 2 * n;
                    u8 colour = *src++;
                    int v12 = 0;
                    do {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            v12 ^= 1;
                            if (--v11 == 0) goto ROW_ADVANCE;
                        }
                        v5 = (i16)(v5 - v3);
                        if (v12 != 0) *dst = colour;
                        ++dst;
                        --v4;
                    } while (v4 != 0);
                } else {
                    int v10 = n;
                    u8 colour = *src++;
                    do {
                        while (v5 < (i16)v3) {
                            v5 = (i16)(v5 + FDPS_AT(i16, 0x70028));
                            if (--v10 == 0) goto ROW_ADVANCE;
                        }
                        v5 = (i16)(v5 - v3);
                        *dst++ = colour;
                        --v4;
                    } while (v4 != 0);
                }
            }
        }
    ROW_ADVANCE:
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
