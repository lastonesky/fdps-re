/* RECONSTRUCTED (layout exact) — CEL / SAF / FON container decoding, Stage 2
 * source: ../analysis/decomp/02D930.c, 0177C0.c, 0140E0.c, 0144D0.c,
 *         014540.c, 014140.c, 01FEA0.c.
 *
 * The byte offsets and field widths here are the ones used by the original
 * functions.  results are checked against tools/fdps_cel.py, fdps_saf.py and
 * fdps_font.py by tools/fdps_container_verify.py (byte-for-byte).
 */

#include "game_container.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static u16 rd16le(const u8 *p) { return (u16)(p[0] | ((u16)p[1] << 8)); }
static i16 rd16le_s(const u8 *p) { return (i16)rd16le(p); }
static u32 rd32le(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}
static u16 rd16be(const u8 *p) { return (u16)(((u16)p[0] << 8) | p[1]); }

/* RECONSTRUCTED — sub_14540 @0x14540-0x146C2
 * source: ../analysis/decomp/014540.c, 014540.asm.txt
 * SAF playback state: a1[0]=frame, a1[1]=cell, a1[2]=SAF base.
 * PLATFORM-PATCH: original a1 is int* (32-bit near pointers); declared
 * intptr_t* here so a1[2] survives a 64-bit host. Expressions are verbatim. */
int sub_14540(intptr_t *a1, char a2) {
    if (a2 == 1) {
        a1[1] = 0;
        *a1 = 0;
        return 0;
    }
    intptr_t v7 = a1[2];
    int v6;
    if (*(u8 *)v7 == 83 || *(u8 *)(v7 + 1) == 65 || *(u8 *)(v7 + 2) == 70)
        v6 = *(u16 *)(v7 + 12);
    else
        v6 = 0;
    if (v6 != 0) {
        ++a1[1];
        intptr_t v5 = a1[2];
        int v4 = *a1;
        intptr_t v3;
        if (*(u16 *)(v5 + 12) > *a1 && v4 >= 0)
            v3 = (intptr_t)(u32)(4 * v4 + *(u32 *)(v5 + 14)) + v5;
        else
            v3 = 0;
        if (*(i16 *)(v3 + 2) > a1[1])
            return 0;
        a1[1] = 0;
        if (++*a1 < v6)
            return 0;
        a1[1] = 0;
        if (a2 != 0)
            *a1 = v6 - 1;
        else
            *a1 = 0;
        return 1;
    }
    return -1;
}

/* ---- CEL -------------------------------------------------------------- */

static int cel_increasing(const u32 *raw, size_t n, u32 size) {
    if (n == 0) return 0;
    for (size_t i = 0; i < n; ++i)
        if (raw[i] == 0 || raw[i] > size) return 0;
    for (size_t i = 1; i < n; ++i)
        if (raw[i] <= raw[i - 1]) return 0;
    return 1;
}

int fdps_cel_parse(const u8 *data, size_t size, FdpsCel *out) {
    static const u8 MAGIC[4] = { 'C', 'E', 'L', 1 };
    const size_t OFF_BASE = 15;
    memset(out, 0, sizeof *out);
    if (size < OFF_BASE + 4 || memcmp(data, MAGIC, 4) != 0) return -1;

    out->size = (u32)size;
    out->version = rd16be(data + 4);
    out->width = rd16le(data + 7);
    out->height = rd16le(data + 9);
    out->field_a = rd16be(data + 10);
    out->field_b = rd16le(data + 12);

    size_t maxn = (size - OFF_BASE) / 4;
    if (maxn < 2) return -1;
    u32 *raw = (u32 *)malloc(maxn * sizeof(u32));
    if (raw == NULL) return -1;
    for (size_t i = 0; i < maxn; ++i)
        raw[i] = rd32le(data + OFF_BASE + 4 * i);

    int derived = 0, count = 0;
    if (out->field_b > 0 && (size_t)out->field_b <= maxn &&
        cel_increasing(raw, out->field_b, (u32)size)) {
        count = out->field_b;
    } else {
        size_t n = 0;
        for (size_t i = 0; i < maxn; ++i) {
            if (raw[i] > size || (i && raw[i] <= raw[i - 1])) break;
            n = i + 1;
        }
        if (n < 2) { free(raw); return -1; }
        count = (raw[n - 1] == size) ? (int)(n - 1) : (int)n;
        derived = 1;
    }

    out->frame_count = count;
    out->count_derived = derived;
    out->terminal_is_filesize = (count < (int)maxn && raw[count] == size);
    out->offset_table_end = (u32)(OFF_BASE + 4 * (size_t)(count + (out->terminal_is_filesize ? 1 : 0)));

    out->frames = (FdpsCelFrame *)calloc((size_t)count, sizeof(FdpsCelFrame));
    if (out->frames == NULL) { free(raw); return -1; }
    for (int i = 0; i < count; ++i) {
        out->frames[i].start = raw[i];
        out->frames[i].end = (i + 1 < count) ? raw[i + 1] : (u32)size;
        if (out->frames[i].end < out->frames[i].start) { free(raw); fdps_cel_free(out); return -1; }
    }
    free(raw);
    return 0;
}

void fdps_cel_free(FdpsCel *c) {
    if (c == NULL) return;
    free(c->frames);
    c->frames = NULL;
    c->frame_count = 0;
}

/* ---- SAF -------------------------------------------------------------- */

int fdps_saf_parse(const u8 *data, size_t size, FdpsSaf *out) {
    static const u8 MAGIC[4] = { 'S', 'A', 'F', 6 };
    memset(out, 0, sizeof *out);
    if (size < 52 || memcmp(data, MAGIC, 4) != 0) return -1;

    out->size = (u32)size;
    out->field_04 = rd16le(data + 4);
    out->field_06 = rd16le(data + 6);
    out->field_08 = rd16le(data + 8);
    out->field_0a = rd16le(data + 10);
    out->animations = rd16le(data + 12);
    out->frame_table = rd32le(data + 14);
    u32 b2size = rd32le(data + 18);
    out->sequences = rd16le(data + 22);
    out->sequence_table = rd32le(data + 24);
    u32 b3size = rd32le(data + 28);
    out->sprites = rd16le(data + 32);
    out->sprite_table = rd32le(data + 34);
    u32 b4size = rd32le(data + 38);
    u32 end4 = rd32le(data + 44);
    u32 b5size = rd32le(data + 48);
    out->width = rd16le(data + 7);
    out->height = rd16le(data + 9);

    u32 end2 = out->sequence_table;
    u32 end3 = out->sprite_table;

    if ((u64)out->frame_table + b2size != end2) return -1;
    if ((u64)end2 + b3size != end3 || (u64)end3 + b4size != end4 ||
        (u64)end4 + b5size != size) return -1;
    if (out->frame_table < 52 ||
        (u64)out->frame_table + 4ULL * out->animations > end2) return -1;
    if ((u64)out->sequence_table + 4ULL * out->sequences > end3) return -1;
    if ((u64)out->sprite_table + 4ULL * out->sprites > end4) return -1;

    out->sections[0] = (FdpsSection){ "header", 0, out->frame_table, out->frame_table };
    out->sections[1] = (FdpsSection){ "frames", out->frame_table, end2, b2size };
    out->sections[2] = (FdpsSection){ "sequences", end2, end3, b3size };
    out->sections[3] = (FdpsSection){ "sprites", end3, end4, b4size };
    out->sections[4] = (FdpsSection){ "tail", end4, (u32)size, b5size };

    size_t nf = out->animations, ns = out->sequences, nsp = out->sprites;
    out->frames = (FdpsSafFrame *)calloc(nf ? nf : 1, sizeof(FdpsSafFrame));
    out->seqs = (FdpsSafSequence *)calloc(ns ? ns : 1, sizeof(FdpsSafSequence));
    out->sprite_entries = (FdpsSafSprite *)calloc(nsp ? nsp : 1, sizeof(FdpsSafSprite));
    if (out->frames == NULL || out->seqs == NULL || out->sprite_entries == NULL) {
        fdps_saf_free(out); return -1;
    }

    for (size_t i = 0; i < nf; ++i) {
        u32 o = rd32le(data + out->frame_table + 4 * i);
        u32 nxt = (i + 1 < nf) ? rd32le(data + out->frame_table + 4 * (i + 1)) : end2;
        if (o < out->frame_table + 4 * nf || o >= end2) { fdps_saf_free(out); return -1; }
        FdpsSafFrame *f = &out->frames[i];
        f->index = (int)i; f->offset = o; f->size = nxt - o;
        f->id = rd16le_s(data + o);
        f->cells = rd16le_s(data + o + 2);
        f->unknown_04 = rd16le_s(data + o + 4);
        f->sprites_declared = rd16le_s(data + o + 8);
        int nrec = f->sprites_declared;
        if (nrec < 0 || nrec > 256) { fdps_saf_free(out); return -1; }
        if (nrec > 0) {
            f->sprites = (FdpsSafSpriteRec *)calloc((size_t)nrec, sizeof(FdpsSafSpriteRec));
            if (f->sprites == NULL) { fdps_saf_free(out); return -1; }
        }
        for (int j = 0; j < nrec; ++j) {
            u32 s = o + 5 + 13u * (u32)j;
            if (j == 0 && s + 13 > o + f->size) { fdps_saf_free(out); return -1; }
            if ((u64)s + 13 > size) { fdps_saf_free(out); return -1; }
            FdpsSafSpriteRec *r = &f->sprites[j];
            r->index = j;
            r->glyph = rd16le(data + s);
            r->x = rd16le_s(data + s + 2);
            r->y = rd16le_s(data + s + 4);
            r->mode = data[s + 6];
            r->param = rd16le_s(data + s + 7);
        }
    }

    for (size_t i = 0; i < ns; ++i) {
        u32 o = rd32le(data + out->sequence_table + 4 * i);
        u32 nxt = (i + 1 < ns) ? rd32le(data + out->sequence_table + 4 * (i + 1)) : end3;
        if (o < out->sequence_table + 4 * ns || o >= end3) { fdps_saf_free(out); return -1; }
        FdpsSafSequence *q = &out->seqs[i];
        q->index = (int)i; q->offset = o; q->size = nxt - o;
        q->cols = rd16le(data + o); q->rows = rd16le(data + o + 2);
        size_t cnt = (size_t)q->cols * q->rows;
        if (cnt > 4096 || (u64)o + 4 + 2ULL * cnt > nxt) { fdps_saf_free(out); return -1; }
        q->count = cnt;
        if (cnt > 0) {
            q->items = (u16 *)malloc(cnt * sizeof(u16));
            if (q->items == NULL) { fdps_saf_free(out); return -1; }
            for (size_t k = 0; k < cnt; ++k) q->items[k] = rd16le(data + o + 4 + 2 * k);
        }
    }

    for (size_t i = 0; i < nsp; ++i) {
        u32 o = rd32le(data + out->sprite_table + 4 * i);
        u32 nxt = (i + 1 < nsp) ? rd32le(data + out->sprite_table + 4 * (i + 1)) : end4;
        if (o < out->sprite_table + 4 * nsp || o >= end4) { fdps_saf_free(out); return -1; }
        out->sprite_entries[i].index = (int)i;
        out->sprite_entries[i].offset = o;
        out->sprite_entries[i].size = nxt - o;
    }
    return 0;
}

void fdps_saf_free(FdpsSaf *s) {
    if (s == NULL) return;
    if (s->frames != NULL) {
        for (size_t i = 0; i < s->animations; ++i) free(s->frames[i].sprites);
        free(s->frames);
    }
    if (s->seqs != NULL) {
        for (size_t i = 0; i < s->sequences; ++i) free(s->seqs[i].items);
        free(s->seqs);
    }
    free(s->sprite_entries);
    memset(s, 0, sizeof *s);
}

/* ---- FON -------------------------------------------------------------- */

int fdps_fon_parse(size_t size, size_t *glyph_count) {
    if (size == 0 || size % FDPS_FON_GLYPH_BYTES != 0) return -1;
    *glyph_count = size / FDPS_FON_GLYPH_BYTES;
    return 0;
}

u16 fdps_fon_glyph_row(const u8 *data, size_t glyph_index, int row) {
    return rd16be(data + glyph_index * FDPS_FON_GLYPH_BYTES + 2 * (size_t)row);
}

/* ---- RLE -------------------------------------------------------------- */

/* Harness-side guard: the original sub_5677D trusts its token stream and has
 * no bounds checks.  Some CEL frames use one of the other sub_5664B variants
 * instead of this 2-bit decoder, so validate with the same rules as the Python
 * oracle (tools/fdps_saf_pixels.py:rle_decode) before calling it.  This check
 * is NOT part of the reconstructed game logic. */
static int rle_stream_valid(const u8 *src, size_t src_size, int width, int height) {
    size_t pos = 0;
    for (int y = 0; y < height; ++y) {
        int left = width;
        while (left > 0) {
            if (pos >= src_size) return 0;
            u8 t = src[pos++];
            int n = (t & 0x3F) + 1;
            int cls = t >> 6;
            if (cls == 0) {               /* solid: 1 colour byte */
                if (pos + 1 > src_size || n > left) return 0;
                ++pos;
                left -= n;
            } else if (cls == 1) {        /* odd: 1 colour byte, 2*n pixels */
                if (pos + 1 > src_size || 2 * n > left) return 0;
                ++pos;
                left -= 2 * n;
            } else if (cls == 2) {        /* literal: n bytes */
                if (pos + (size_t)n > src_size || n > left) return 0;
                pos += (size_t)n;
                left -= n;
            } else {                      /* skip: no data */
                if (n > left) return 0;
                left -= n;
            }
        }
    }
    return 1;
}

int fdps_container_decode_rle(const u8 *src, size_t src_size, int width, int height, u8 *dst) {
    if (width <= 0 || height <= 0 || src == NULL || dst == NULL) return -1;
    if ((size_t)width * height == 0 || width > 0x7FFF || height > 0x7FFF) return -1;
    if (!rle_stream_valid(src, src_size, width, height)) return -1;
    if (fdps_orig_mem == NULL) {
        fdps_orig_mem = (u8 *)calloc(0x80000, 1);
        if (fdps_orig_mem == NULL) return -1;
    }
    FDPS_AT(i16, 0x70022) = (i16)height; /* word_70022: row count */
    FDPS_AT(i16, 0x70024) = (i16)width;  /* word_70024: pixels per row */
    memset(dst, 0, (size_t)width * (size_t)height);
    sub_5677D((u8 *)src, dst, 0);
    /* sub_5677D aborts on a malformed stream; reaching here means it consumed
     * height rows.  The verified Python oracle supplies matching streams. */
    (void)src_size;
    return 0;
}
