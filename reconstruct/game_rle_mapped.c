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
