/* Dump RLE-decoded CEL frames as raw indexed pixels for comparison with
 * tools/fdps_saf_pixels.rle_decode (Python). Usage:
 *   ./fdps_rle_check <CEL file> <frame index> <out.bin> */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static u16 rd16(const u8 *p) { return (u16)(p[0] | (p[1] << 8)); }
static u32 rd32(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

int main(int argc, char **argv, char **envp) {
    (void)envp;
    if (argc != 4) { fprintf(stderr, "usage: rle_check CEL frame out.bin\n"); return 2; }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 2; }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    u8 *data = malloc((size_t)size);
    if (fread(data, 1, (size_t)size, f) != (size_t)size) { fclose(f); return 2; }
    fclose(f);
    if (memcmp(data, "CEL\x01", 4) != 0) { fprintf(stderr, "not CEL\n"); return 2; }

    int frame = atoi(argv[2]);
    int w = rd16(data + 7), h = rd16(data + 9);
    u32 off = rd32(data + 15 + 4 * frame);
    u32 end = rd32(data + 15 + 4 * (frame + 1));
    if (off >= (u32)size || end > (u32)size || end <= off) {
        fprintf(stderr, "bad frame offsets %u..%u (size %ld)\n", off, end, size);
        return 2;
    }

    fdps_platform_init("../analysis");
    FDPS_AT(i16, 0x70024) = (i16)w;
    FDPS_AT(i16, 0x70022) = (i16)h;
    u8 *dst = calloc((size_t)w * h, 1);
    sub_5677D(data + off, dst, 0);

    FILE *out = fopen(argv[3], "wb");
    fwrite(dst, 1, (size_t)w * h, out);
    fclose(out);
    printf("decoded frame %d: %dx%d from bytes %u..%u\n", frame, w, h, off, end);
    return 0;
}
