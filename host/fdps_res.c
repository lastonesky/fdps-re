#include "fdps_res.h"

#include <ctype.h>
#include <stdio.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t rd16be(const uint8_t *p) { return (uint16_t)((p[0] << 8) | p[1]); }
static uint32_t rd32le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static int ieq(const char *a, const char *b) {
    while (*a && *b) {
        if (toupper((unsigned char)*a) != toupper((unsigned char)*b)) return 0;
        ++a; ++b;
    }
    return *a == *b;
}

int fdps_vfs_load(const char *data_dir, const char *filename,
                  uint8_t **out, size_t *out_size) {
    DIR *dir = opendir(data_dir);
    if (!dir) return -1;
    struct dirent *de;
    while ((de = readdir(dir))) {
        const char *name = de->d_name;
        size_t n = strlen(name);
        if (n < 5 || strcasecmp(name + n - 4, ".VFS") != 0) continue;

        char path[1024];
        snprintf(path, sizeof path, "%s/%s", data_dir, name);
        FILE *f = fopen(path, "rb");
        if (!f) continue;
        fseek(f, 0, SEEK_END);
        long fsz = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (fsz < 8) { fclose(f); continue; }
        uint8_t *blob = malloc((size_t)fsz);
        if (!blob || fread(blob, 1, (size_t)fsz, f) != (size_t)fsz) {
            free(blob); fclose(f); continue;
        }
        fclose(f);

        if (memcmp(blob, "VFS\x01", 4) != 0) { free(blob); continue; }
        int dir_off = rd16be(blob + 4);
        int count = rd16be(blob + 6);
        long dir_end = (long)dir_off + (long)count * 26;
        if (dir_off < 8 || dir_end > fsz) { free(blob); continue; }

        int found = 0;
        for (int i = 0; i < count; ++i) {
            const uint8_t *e = blob + dir_off + i * 26;
            char ename[14] = {0};
            memcpy(ename, e, 13);
            uint32_t size = rd32le(e + 13);
            uint32_t off = rd32le(e + 22);
            if (!ieq(ename, filename)) continue;
            if ((long)off < dir_end || (long)off + (long)size > fsz) continue;
            *out = malloc(size ? size : 1);
            if (!*out) break;
            memcpy(*out, blob + off, size);
            *out_size = size;
            found = 1;
            break;
        }
        free(blob);
        if (found) { closedir(dir); return 0; }
    }
    closedir(dir);
    return -1;
}

void fdps_palette_parse(const uint8_t *pal, uint32_t rgba[256]) {
    for (int i = 0; i < 256; ++i) {
        uint8_t r = (uint8_t)((pal[3*i+0] << 2) | (pal[3*i+0] >> 4));
        uint8_t g = (uint8_t)((pal[3*i+1] << 2) | (pal[3*i+1] >> 4));
        uint8_t b = (uint8_t)((pal[3*i+2] << 2) | (pal[3*i+2] >> 4));
        rgba[i] = 0xFF000000u | ((uint32_t)b << 16) | ((uint32_t)g << 8) | r;
    }
}

int fdps_rle_decode(const uint8_t *buf, size_t len, int width, int height,
                    uint8_t *out) {
    size_t pos = 0;
    int dst = 0;
    for (int y = 0; y < height; ++y) {
        int bx = width;
        while (bx > 0) {
            if (pos >= len) return -1;
            uint8_t t = buf[pos++];
            int n = (t & 0x3F) + 1;
            int cls = t >> 6;
            if (cls == 0) {
                if (pos + 1 > len || n > bx) return -1;
                uint8_t c = buf[pos++];
                memset(out + dst, c, (size_t)n); dst += n; bx -= n;
            } else if (cls == 1) {
                if (pos + 1 > len || 2 * n > bx) return -1;
                uint8_t c = buf[pos++];
                for (int k = 0; k < n; ++k) out[dst + 2*k] = c;
                dst += 2*n; bx -= 2*n;
            } else if (cls == 2) {
                if (pos + (size_t)n > len || n > bx) return -1;
                memcpy(out + dst, buf + pos, (size_t)n);
                pos += (size_t)n; dst += n; bx -= n;
            } else {
                if (n > bx) return -1;
                memset(out + dst, 0, (size_t)n); dst += n; bx -= n;
            }
        }
        if (dst != (y + 1) * width) return -1;
    }
    return 0;
}

int fdps_cel_frame(const uint8_t *cel, size_t cel_size, int frame,
                   uint8_t **pixels, int *w, int *h) {
    if (cel_size < 0x13 || memcmp(cel, "CEL\x01", 4) != 0) return -1;
    int cw = cel[7] | (cel[8] << 8);   /* width @+7 LE (sub_2D930) */
    int ch = cel[9] | (cel[10] << 8);  /* height @+9 LE */
    int count = cel[12] | (cel[13] << 8);
    const uint8_t *tab = cel + 0x0F;
    int maxn = (int)((cel_size - 0x0F) / 4);
    if (count <= 0 || count > maxn) return -1;
    if (frame < 0 || frame >= count) return -1;
    uint32_t start = rd32le(tab + 4 * frame);
    uint32_t end = (frame + 1 < count) ? rd32le(tab + 4 * (frame + 1)) : (uint32_t)cel_size;
    if (start >= end || end > cel_size) return -1;

    uint8_t *pix = malloc((size_t)cw * ch);
    if (!pix) return -1;
    if (fdps_rle_decode(cel + start, end - start, cw, ch, pix) != 0) {
        free(pix); return -1;
    }
    *pixels = pix; *w = cw; *h = ch;
    return 0;
}

/* ---------- SAF 动画 ---------- */

int fdps_saf_sequence(const uint8_t *saf, size_t saf_size, int seq_index,
                      uint8_t *fb, int fb_w, int fb_h) {
    if (saf_size < 52 || memcmp(saf, "SAF\x06", 4) != 0) return -1;
    int nseq = saf[22] | (saf[23] << 8);          /* u16 LE */
    uint32_t seq_table = rd32le(saf + 24);
    uint32_t spr_table = rd32le(saf + 34);
    int sw = (saf[6] << 8) | saf[7];              /* width @+6 BE */
    int sh = (saf[8] << 8) | saf[9];              /* height @+8 BE */
    if (sw <= 0) sw = 24;
    if (sh <= 0) sh = 24;
    if (seq_index < 0 || seq_index >= nseq) return -1;

    uint32_t so = rd32le(saf + seq_table + 4 * seq_index);
    uint32_t se = (seq_index + 1 < nseq)
                ? rd32le(saf + seq_table + 4 * (seq_index + 1))
                : rd32le(saf + 34);   /* sequence 区末尾 = sprite_table */
    if (so + 4 > saf_size || se > saf_size || se <= so) return -1;
    int cols = saf[so] | (saf[so+1] << 8);   /* LE, 与 fdps_saf.py 一致 */
    int rows = saf[so+2] | (saf[so+3] << 8);
    if (cols <= 0 || rows <= 0 || cols > 64 || rows > 64) return -1;

    int nspr = saf[32] | (saf[33] << 8);
    uint32_t *sprite_off = malloc((size_t)(nspr + 1) * sizeof(uint32_t));
    if (!sprite_off) return -1;
    for (int i = 0; i < nspr; ++i) sprite_off[i] = rd32le(saf + spr_table + 4 * i);
    sprite_off[nspr] = rd32le(saf + 44);

    /* sequence 就是完整画面，电脑位置已编码在各 sequence 的 tile 布局里；
     * frame 的 8.8 坐标属于另一套滚动用途，不用于此处的整屏播放。 */
    int ox = 0, oy = 0;

    uint8_t *tile = malloc((size_t)sw * sh);
    if (!tile) { free(sprite_off); return -1; }

    int rc = 0;
    for (int r = 0; r < rows && !rc; ++r) {
        for (int c = 0; c < cols && !rc; ++c) {
            int idxpos = 4 + 2 * (r * cols + c);
            if (so + idxpos + 2 > se) { rc = -1; break; }
            int gi = saf[so+idxpos] | (saf[so+idxpos+1] << 8);  /* LE */
            if (gi < 0 || gi >= nspr) continue;
            uint32_t a = sprite_off[gi], b = sprite_off[gi+1];
            if (b <= a || b > saf_size) continue;
            if (fdps_rle_decode(saf + a, b - a, sw, sh, tile) != 0) continue;
            int dx = ox + c * sw, dy = oy + r * sh;
            for (int y = 0; y < sh; ++y) {
                int fy = dy + y;
                if (fy < 0 || fy >= fb_h) continue;
                for (int x = 0; x < sw; ++x) {
                    int fx = dx + x;
                    if (fx < 0 || fx >= fb_w) continue;
                    fb[fy*fb_w+fx] = tile[y*sw+x];
                }
            }
        }
    }
    free(tile); free(sprite_off);
    return rc;
}

/* ---------- FON / TXT ---------- */

void fdps_glyph_draw(const uint8_t *fon, size_t fon_size, int glyph,
                     uint8_t *fb, int fb_w, int fb_h, int x, int y, uint8_t color) {
    if (glyph < 0 || (size_t)(glyph + 1) * 32 > fon_size) return;
    const uint8_t *g = fon + glyph * 32;
    for (int row = 0; row < 16; ++row) {
        uint16_t bits = (uint16_t)((g[2*row] << 8) | g[2*row+1]);
        int fy = y + row;
        if (fy < 0 || fy >= fb_h) continue;
        for (int col = 0; col < 16; ++col) {
            if (!(bits & (0x8000u >> col))) continue;
            int fx = x + col;
            if (fx < 0 || fx >= fb_w) continue;
            fb[fy*fb_w+fx] = color;
        }
    }
}

int fdps_txt_line(const uint8_t *txt, size_t txt_size, int entry, int line,
                  uint16_t *out, int max, int *speaker) {
    if (txt_size < 2) return -1;
    uint32_t offs[4096]; int n = 0;
    while ((size_t)(n * 2) + 2 <= txt_size && n < 4096) {
        uint32_t v = (uint32_t)(txt[2*n] | (txt[2*n+1] << 8));
        if (v > txt_size || (n && v <= offs[n-1])) break;
        offs[n++] = v;
    }
    if (entry < 0 || entry >= n) return -1;
    /* 旧版本 offset 是 LE，这里修正 */
    uint32_t start = offs[entry];
    uint32_t end = (entry + 1 < n) ? offs[entry+1] : (uint32_t)txt_size;
    if (start >= end || end > txt_size) return -1;

    int sp = -1, outn = 0, curline = 0;
    for (uint32_t p = start; p + 1 < end && outn < max; p += 2) {
        uint16_t v = (uint16_t)(txt[p] | (txt[p+1] << 8));
        if (v == 0xFFFF) break;                 /* CTRL_END */
        if (v == 0xFFFE) { curline++; continue; } /* newline */
        if (v == 0xFFEF || v == 0xFFF0) {        /* speaker A/B */
            if (p + 3 < end) {
                sp = (uint16_t)(txt[p+2] | (txt[p+3] << 8));
                p += 2;
            }
            continue;
        }
        if (v >= 0xFF00) continue;
        if (curline == line) out[outn++] = v;
    }
    if (speaker) *speaker = sp;
    return outn;
}

/* ---------- CD 音轨 ---------- */

static int cue_lba(const char *s) {
    int m = 0, sec = 0, fr = 0;
    if (sscanf(s, "%d:%d:%d", &m, &sec, &fr) != 3) return -1;
    return (m * 60 + sec) * 75 + fr;
}

int fdps_cd_open(fdps_cd_stream_t *st, const char *data_dir, int track_no) {
    memset(st, 0, sizeof *st);
    char cue_path[1024], bin_path[1024];
    snprintf(cue_path, sizeof cue_path, "%s/CD/DISK_A.cue", data_dir);
    snprintf(bin_path, sizeof bin_path, "%s/CD/DISK_A.bin", data_dir);
    FILE *cf = fopen(cue_path, "r");
    if (!cf) return -1;
    char line[256];
    int cur = 0, want_start = -1, want_end = -1, found = 0;
    while (fgets(line, sizeof line, cf)) {
        char *p = line;
        while (*p == ' ' || *p == '\t') p++;
        if (strncmp(p, "TRACK", 5) == 0) {
            int n = 0;
            if (sscanf(p + 5, "%d", &n) == 1) cur = n;
        } else if (strncmp(p, "INDEX", 5) == 0) {
            char ts[32] = {0};
            if (sscanf(p + 5, "%*d %31s", ts) == 1) {
                int lba = cue_lba(ts);
                if (lba >= 0) {
                    if (cur == track_no) {
                        if (!found) { want_start = lba; found = 1; }
                    } else if (found && cur > track_no && want_end < 0) {
                        want_end = lba;  /* 下一条轨的起点即本轨终点 */
                    }
                }
            }
        }
    }
    fclose(cf);
    if (!found || want_start < 0) return -1;
    if (want_end < 0) {
        /* 下一条 AUDIO 轨起始，或文件尾 */
        FILE *bf = fopen(bin_path, "rb");
        if (!bf) return -1;
        fseek(bf, 0, SEEK_END);
        want_end = (int)(ftell(bf) / 2352);
        fclose(bf);
    }
    st->bin = fopen(bin_path, "rb");
    if (!st->bin) return -1;
    st->start = (long)want_start * 2352;
    st->end = (long)want_end * 2352;
    st->pos = st->start;
    return 0;
}

int fdps_cd_read(fdps_cd_stream_t *st, float *out, int nframes) {
    if (!st->bin || st->pos >= st->end) return 0;
    /* 每扇区 2352B = 588 个 16-bit 立体声帧 */
    int got = 0, want = nframes;
    uint8_t sector[2352];
    while (got < want && st->pos + 2352 <= st->end) {
        if (fseek(st->bin, st->pos, SEEK_SET) != 0) break;
        if (fread(sector, 1, 2352, st->bin) != 2352) break;
        st->pos += 2352;
        int frames = 2352 / 4;
        for (int i = 0; i < frames && got < want; ++i) {
            int16_t l = (int16_t)(sector[4*i] | (sector[4*i+1] << 8));
            int16_t r = (int16_t)(sector[4*i+2] | (sector[4*i+3] << 8));
            out[2*got]   = l / 32768.0f;
            out[2*got+1] = r / 32768.0f;
            got++;
        }
    }
    return got;
}

void fdps_cd_close(fdps_cd_stream_t *st) {
    if (st->bin) { fclose(st->bin); st->bin = NULL; }
    st->pos = st->end = st->start = 0;
}

/* ---------- WAV 音效 ---------- */

/* 内部：从 VFS blob 找条目数据（不递归） */
static const uint8_t *vfs_find_blob(const uint8_t *blob, size_t size,
                                    const char *name, size_t *out_size) {
    if (size < 8 || memcmp(blob, "VFS\x01", 4) != 0) return NULL;
    int dir = (blob[4] << 8) | blob[5];
    int cnt = (blob[6] << 8) | blob[7];
    if (dir < 8 || (size_t)dir + (size_t)cnt * 26 > size) return NULL;
    for (int i = 0; i < cnt; ++i) {
        const uint8_t *e = blob + dir + i * 26;
        char en[14] = {0};
        memcpy(en, e, 13);
        if (strcasecmp(en, name) != 0) continue;
        uint32_t sz = rd32le(e + 13);
        uint32_t off = rd32le(e + 22);
        if ((size_t)off + sz > size) return NULL;
        *out_size = sz;
        return blob + off;
    }
    return NULL;
}

int fdps_wav_load(const char *data_dir, const char *name,
                  uint8_t **out, size_t *out_size, int *sample_rate) {
    /* 直接读磁盘上的 MISC.VFS（它不是 VFS 内的条目） */
    char path[1024];
    snprintf(path, sizeof path, "%s/MISC.VFS", data_dir);
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    fseek(f, 0, SEEK_END); long fsz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *misc = malloc((size_t)fsz);
    if (!misc || fread(misc, 1, (size_t)fsz, f) != (size_t)fsz) { free(misc); fclose(f); return -1; }
    fclose(f);
    size_t misc_sz = (size_t)fsz;
    size_t bw_sz = 0;
    const uint8_t *bw = vfs_find_blob(misc, misc_sz, "BASEWAV.VFS", &bw_sz);
    if (!bw) { free(misc); return -1; }
    size_t wav_sz = 0;
    const uint8_t *wav = vfs_find_blob(bw, bw_sz, name, &wav_sz);
    if (!wav || wav_sz < 44 || memcmp(wav, "RIFF", 4) != 0) { free(misc); return -1; }
    /* 找 data chunk */
    size_t pos = 12;
    const uint8_t *pcm = NULL; size_t pcm_sz = 0;
    int rate = 11025;
    while (pos + 8 <= wav_sz) {
        uint32_t cs = rd32le(wav + pos + 4);
        if (memcmp(wav + pos, "fmt ", 4) == 0 && cs >= 16)
            rate = (int)rd32le(wav + pos + 12);
        if (memcmp(wav + pos, "data", 4) == 0) {
            pcm = wav + pos + 8; pcm_sz = cs; break;
        }
        pos += 8 + cs + (cs & 1);
    }
    if (!pcm) { free(misc); return -1; }
    *out = malloc(pcm_sz ? pcm_sz : 1);
    if (!*out) { free(misc); return -1; }
    memcpy(*out, pcm, pcm_sz);
    *out_size = pcm_sz;
    *sample_rate = rate;
    free(misc);
    return 0;
}

/* ---------- MPL 地图 ---------- */

int fdps_map_render(const uint8_t *mpl, size_t mpl_size,
                    const uint8_t *tiles, size_t tiles_size,
                    int cam_x, int cam_y, uint8_t *fb, int fb_w, int fb_h) {
    if (mpl_size < 11) return -1;
    int mw = mpl[7] | (mpl[8] << 8);
    int mh = mpl[9] | (mpl[10] << 8);
    if (mw <= 0 || mh <= 0 || mw > 128 || mh > 128) return -1;
    size_t need = 11 + (size_t)mw * mh * 2;
    if (need > mpl_size) return -1;

    int tw = tiles[7] | (tiles[8] << 8);
    int th = tiles[9] | (tiles[10] << 8);
    if (tw <= 0 || th <= 0 || tw > 64 || th > 64) return -1;

    /* tile 帧偏移表 @+15 (CEL 每帧 offset u32 LE) */
    uint32_t toff = 15;
    int nframes = (int)((tiles_size - toff) / 4);
    if (nframes < 2) return -1;

    /* 屏幕能显示的 tile 数 */
    int cols = fb_w / tw + 1, rows = fb_h / th + 1;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int mx = cam_x + c, my = cam_y + r;
            if (mx < 0 || my < 0 || mx >= mw || my >= mh) continue;
            int ti = mpl[11 + 2 * (my * mw + mx)] | (mpl[12 + 2 * (my * mw + mx)] << 8);
            if (ti < 0 || ti >= nframes) continue;
            uint32_t a = rd32le(tiles + toff + 4 * ti);
            uint32_t b = rd32le(tiles + toff + 4 * (ti + 1));
            if (b <= a || b > tiles_size) continue;
            uint8_t px[64 * 64];
            if (fdps_rle_decode(tiles + a, b - a, tw, th, px) != 0) continue;
            int dx = c * tw, dy = r * th;
            for (int y = 0; y < th; ++y) {
                int fy = dy + y;
                if (fy < 0 || fy >= fb_h) continue;
                for (int x = 0; x < tw; ++x) {
                    int fx = dx + x;
                    if (fx < 0 || fx >= fb_w) continue;
                    fb[fy * fb_w + fx] = px[y * tw + x];
                }
            }
        }
    }
    return 0;
}
