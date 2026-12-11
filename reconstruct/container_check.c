/* Canonical container dump used by tools/fdps_container_verify.py.
 * Prints a deterministic text representation of the parsed CEL/SAF/FON
 * structures (and, optionally, decoded indexed pixels) so the C decoder can
 * be compared byte-for-byte with the independent Python tools.
 *
 * usage: container_check <cel|saf|fon> <file> [pixel_count]
 */

/* fdps_orig.h declares the original 3-arg game main; keep the harness 2-arg. */
#define main fdps_original_main_decl
#include "game_container.h"
#undef main
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static u8 *read_file(const char *path, size_t *size) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long n = ftell(f);
    if (n < 0 || fseek(f, 0, SEEK_SET) != 0) { fclose(f); return NULL; }
    u8 *buf = (u8 *)malloc((size_t)n + 1);
    if (buf == NULL) { fclose(f); return NULL; }
    if (n > 0 && fread(buf, 1, (size_t)n, f) != (size_t)n) { free(buf); fclose(f); return NULL; }
    fclose(f);
    *size = (size_t)n;
    return buf;
}

static void print_hex(const u8 *p, size_t n) {
    for (size_t i = 0; i < n; ++i) printf("%02x", p[i]);
}

static int dump_cel(const u8 *data, size_t size, int pixels) {
    FdpsCel c;
    if (fdps_cel_parse(data, size, &c) != 0) { fprintf(stderr, "CEL parse failed\n"); return 2; }
    printf("CEL size=%u version=%u width=%u height=%u field_a=%u field_b=%u "
           "frame_count=%d count_derived=%d offset_table_end=%u terminal=%d\n",
           c.size, c.version, c.width, c.height, c.field_a, c.field_b,
           c.frame_count, c.count_derived, c.offset_table_end, c.terminal_is_filesize);
    for (int i = 0; i < c.frame_count; ++i)
        printf("FRAME %d %u %u %u\n", i, c.frames[i].start, c.frames[i].end,
               c.frames[i].end - c.frames[i].start);
    int w = c.width, h = c.height;
    if (pixels > 0 && w > 0 && h > 0) {
        u8 *dst = (u8 *)malloc((size_t)w * h);
        if (dst == NULL) { fdps_cel_free(&c); return 2; }
        int limit = pixels < c.frame_count ? pixels : c.frame_count;
        for (int i = 0; i < limit; ++i) {
            const u8 *src = data + c.frames[i].start;
            size_t n = c.frames[i].end - c.frames[i].start;
            if (fdps_container_decode_rle(src, n, w, h, dst) == 0) {
                printf("PIXELS %d ", i);
                print_hex(dst, (size_t)w * h);
                putchar('\n');
            }
        }
        free(dst);
    }
    fdps_cel_free(&c);
    return 0;
}

static int dump_saf(const u8 *data, size_t size, int pixels) {
    FdpsSaf s;
    if (fdps_saf_parse(data, size, &s) != 0) { fprintf(stderr, "SAF parse failed\n"); return 2; }
    printf("SAF size=%u field_04=%u field_06=%u field_08=%u field_0a=%u "
           "animations=%u frame_table=%u width=%u height=%u sequences=%u "
           "sequence_table=%u sprites=%u sprite_table=%u\n",
           s.size, s.field_04, s.field_06, s.field_08, s.field_0a,
           s.animations, s.frame_table, s.width, s.height, s.sequences,
           s.sequence_table, s.sprites, s.sprite_table);
    for (int i = 0; i < 5; ++i)
        printf("SECTION %s %u %u %u\n", s.sections[i].name, s.sections[i].start,
               s.sections[i].end, s.sections[i].size);
    for (size_t i = 0; i < s.animations; ++i) {
        FdpsSafFrame *f = &s.frames[i];
        printf("FRAME %d %u %u %d %d %d %d\n", f->index, f->offset, f->size,
               f->id, f->cells, f->unknown_04, f->sprites_declared);
        for (int j = 0; j < f->sprites_declared; ++j) {
            FdpsSafSpriteRec *r = &f->sprites[j];
            printf("SPRITE %d %d %u %d %d %u %d\n", f->index, r->index,
                   r->glyph, r->x, r->y, r->mode, r->param);
        }
    }
    for (size_t i = 0; i < s.sequences; ++i) {
        FdpsSafSequence *q = &s.seqs[i];
        printf("SEQ %d %u %u %u %u\n", q->index, q->offset, q->size, q->cols, q->rows);
        for (size_t k = 0; k < q->count; ++k) printf("SEQITEM %d %u\n", q->index, q->items[k]);
    }
    for (size_t i = 0; i < s.sprites; ++i)
        printf("ENTRY %d %u %u\n", s.sprite_entries[i].index,
               s.sprite_entries[i].offset, s.sprite_entries[i].size);
    int w = s.width ? s.width : 24, h = s.height ? s.height : 24;
    if (pixels > 0) {
        u8 *dst = (u8 *)malloc((size_t)w * h);
        if (dst == NULL) { fdps_saf_free(&s); return 2; }
        int limit = pixels < (int)s.sprites ? pixels : (int)s.sprites;
        for (int i = 0; i < limit; ++i) {
            FdpsSafSprite *e = &s.sprite_entries[i];
            if ((u64)e->offset + e->size > size) { free(dst); fdps_saf_free(&s); return 2; }
            if (fdps_container_decode_rle(data + e->offset, e->size, w, h, dst) == 0) {
                printf("PIXELS %d ", i);
                print_hex(dst, (size_t)w * h);
                putchar('\n');
            }
        }
        free(dst);
    }
    fdps_saf_free(&s);
    return 0;
}

static int dump_fon(const u8 *data, size_t size, int pixels) {
    size_t glyphs;
    if (fdps_fon_parse(size, &glyphs) != 0) { fprintf(stderr, "FON parse failed\n"); return 2; }
    printf("FON size=%u glyphs=%u\n", (u32)size, (u32)glyphs);
    int limit = pixels > 0 ? pixels : 0;
    if (limit > (int)glyphs) limit = (int)glyphs;
    for (int g = 0; g < limit; ++g) {
        printf("GLYPH %d", g);
        for (int row = 0; row < FDPS_FON_GLYPH_H; ++row)
            printf(" %04x", fdps_fon_glyph_row(data, (size_t)g, row));
        putchar('\n');
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "usage: %s <cel|saf|fon> <file> [pixel_count]\n", argv[0]);
        return 2;
    }
    int pixels = argc > 3 ? atoi(argv[3]) : 0;
    size_t size = 0;
    u8 *data = read_file(argv[2], &size);
    if (data == NULL) { fprintf(stderr, "cannot read %s\n", argv[2]); return 2; }
    int rc;
    if (strcmp(argv[1], "cel") == 0) rc = dump_cel(data, size, pixels);
    else if (strcmp(argv[1], "saf") == 0) rc = dump_saf(data, size, pixels);
    else if (strcmp(argv[1], "fon") == 0) rc = dump_fon(data, size, pixels);
    else { fprintf(stderr, "unknown kind %s\n", argv[1]); rc = 2; }
    free(data);
    return rc;
}
