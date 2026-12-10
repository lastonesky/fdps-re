#ifndef FDPS_RES_H
#define FDPS_RES_H

#include <stddef.h>
#include <stdint.h>

/* 从 data_dir 下所有 *.VFS 中查找文件名（大小写不敏感），返回 malloc 的数据与大小。
 * 返回 0 成功，-1 失败。调用者 free(*out)。 */
int fdps_vfs_load(const char *data_dir, const char *filename,
                  uint8_t **out, size_t *out_size);

/* 768 字节 6-bit 调色板 -> 256 个 0xAABBGGRR */
void fdps_palette_parse(const uint8_t *pal768, uint32_t rgba[256]);

/* CEL 帧解码：输入整个 CEL blob，frame 索引，输出 8-bit 索引像素（调用者 free）。
 * 返回 0 成功；w/h 填实际尺寸。 */
int fdps_cel_frame(const uint8_t *cel, size_t cel_size, int frame,
                   uint8_t **pixels, int *w, int *h);

/* RLE 解码（2-bit 控制），供 CEL/SAF 共用。 */
int fdps_rle_decode(const uint8_t *buf, size_t len, int width, int height,
                    uint8_t *out);

/* SAF 序列帧：把 sequence index 对应的 14x9（或任意 cols x rows）tile 动画
 * 解码到 320x200 的 8-bit 索引帧缓冲（调用者提供，已清零）。
 * 返回 0 成功；pal 只用于可选透明色判断，不改像素值。 */
int fdps_saf_sequence(const uint8_t *saf, size_t saf_size, int seq_index,
                      uint8_t *fb, int fb_w, int fb_h);

/* 16x16 点阵字形绘制：把 FON 中第 glyph 个字形画到索引帧缓冲。
 * color 是调色板索引，0 表示透明背景。 */
void fdps_glyph_draw(const uint8_t *fon, size_t fon_size, int glyph,
                     uint8_t *fb, int fb_w, int fb_h, int x, int y,
                     uint8_t color);

/* TXT 条目解析：把 TXT 的第 entry 个条目中第 line 行字形索引填到 out（最多 max）。
 * 返回实际字形数；speaker 通过 *speaker 返回（-1 表示无）。 */
int fdps_txt_line(const uint8_t *txt, size_t txt_size, int entry, int line,
                  uint16_t *out, int max, int *speaker);

/* WAV 音效加载：从 data_dir 的 MISC.VFS 中的 BASEWAV.VFS 提取指定 WAV。
 * 返回 malloc 的 8-bit PCM 数据与采样率（固定 11025Hz mono）。 */
int fdps_wav_load(const char *data_dir, const char *name,
                  uint8_t **out, size_t *out_size, int *sample_rate);

/* MPL 地图渲染：mpl (M000.MPL) + tileset (M000.CEL)，滚动到 camera_x/y 格子，
 * 输出到 320x200 的 8-bit 索引帧缓冲。返回 0 成功。 */
int fdps_map_render(const uint8_t *mpl, size_t mpl_size,
                    const uint8_t *tiles, size_t tiles_size,
                    int cam_x, int cam_y, uint8_t *fb, int fb_w, int fb_h);

#endif
