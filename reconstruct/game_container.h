#ifndef FDPS_GAME_CONTAINER_H
#define FDPS_GAME_CONTAINER_H

/* CEL / SAF / FON container decoding for the faithful reconstruction.
 *
 * Every field below is taken from the on-disk layout recovered from the
 * original decompilation; no field is inferred from the Python helpers alone:
 *   CEL  ../analysis/decomp/02D930.c  (frame = cel + u32[cel+15+4*i],
 *                                     w = i16[cel+7], h = u16[cel+9])
 *        ../analysis/decomp/0177C0.c  (fseek(4*frame+15), read start/end)
 *   SAF  ../analysis/decomp/0140E0.c  (N = u16[+12], table = u32[+14])
 *        ../analysis/decomp/0144D0.c  (magic "SAF")
 *        ../analysis/decomp/014540.c  (N frames, frame+2 = display cells)
 *        ../analysis/decomp/014140.c  (frame+8 records, 13 B each from +5)
 *   FON  ../analysis/decomp/01FEA0.c  (16x16, 1-bit big-endian glyph atlas)
 *
 * The Python tools (tools/fdps_cel.py, fdps_saf.py, fdps_font.py) are used
 * only as an independent byte-for-byte oracle, never as a source of layout.
 */

#include "fdps_orig.h"

/* ---- CEL ---- */
typedef struct {
    u32 start;
    u32 end;
} FdpsCelFrame;

typedef struct {
    u32 size;
    u16 version;
    u16 width;
    u16 height;
    u16 field_a;
    u16 field_b;
    int frame_count;
    int count_derived;
    u32 offset_table_end;
    int terminal_is_filesize;
    FdpsCelFrame *frames;
} FdpsCel;

int  fdps_cel_parse(const u8 *data, size_t size, FdpsCel *out);
void fdps_cel_free(FdpsCel *c);

/* ---- SAF ---- */
typedef struct {
    int index;
    u16 glyph;
    i16 x;
    i16 y;
    u8  mode;
    i16 param;
} FdpsSafSpriteRec;

typedef struct {
    int index;
    u32 offset;
    u32 size;
    i16 id;
    i16 cells;
    i16 unknown_04;
    i16 sprites_declared;
    FdpsSafSpriteRec *sprites;
} FdpsSafFrame;

typedef struct {
    int index;
    u32 offset;
    u32 size;
    u16 cols;
    u16 rows;
    u16 *items;
    size_t count;
} FdpsSafSequence;

typedef struct {
    int index;
    u32 offset;
    u32 size;
} FdpsSafSprite;

typedef struct {
    const char *name;
    u32 start;
    u32 end;
    u32 size;
} FdpsSection;

typedef struct {
    u32 size;
    u16 field_04, field_06, field_08, field_0a;
    u16 animations;
    u32 frame_table;
    u16 width, height;
    u16 sequences;
    u32 sequence_table;
    u16 sprites;
    u32 sprite_table;
    FdpsSection sections[5];
    FdpsSafFrame *frames;
    FdpsSafSequence *seqs;
    FdpsSafSprite *sprite_entries;
} FdpsSaf;

int  fdps_saf_parse(const u8 *data, size_t size, FdpsSaf *out);
void fdps_saf_free(FdpsSaf *s);

/* ---- FON ---- */
#define FDPS_FON_GLYPH_BYTES 32
#define FDPS_FON_GLYPH_W 16
#define FDPS_FON_GLYPH_H 16

int  fdps_fon_parse(size_t size, size_t *glyph_count);
u16  fdps_fon_glyph_row(const u8 *data, size_t glyph_index, int row);

/* ---- shared RLE pixel decode (reuses the verified sub_5677D) ----
 * Sets the original word_70022/70024 row/column globals before calling the
 * reconstructed decoder. Returns 0 on success, -1 if source ran out. */
int  fdps_container_decode_rle(const u8 *src, size_t src_size,
                               int width, int height, u8 *dst);

#endif /* FDPS_GAME_CONTAINER_H */
