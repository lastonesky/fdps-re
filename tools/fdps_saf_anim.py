#!/usr/bin/env python3
"""fdps_saf_anim.py - 按 IDA 反编译的 sub_14140/sub_13FD0 语义播放 SAF 动画。

关键（之前理解错的地方）：
  - 播放单位是 frame（animation），不是 sequence 的静态网格。
  - frame 内 sprite 记录 x/y 是 8.8 定点（256=1px），逐帧变化产生运动。
  - sprite.glyph 指向一个 tile 网格：u16 cols, u16 rows, 后跟 cols*rows 个 tile 索引；
    每个 tile 用 header 的 width/height（24x24）做 RLE 解码。
  - sub_14540 用 frame[+2] 的 cells 数控制每帧停留几个 tick。

用法：
  python3 tools/fdps_saf_anim.py frame extracted/saf/LOGO.SAF 100 \
      --pal extracted/palettes/DYNASTY.PAL --out analysis/logo_frame100.png
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fdps_saf import parse  # noqa: E402
from fdps_saf_pixels import rle_decode, write_rgb_png, load_palette  # noqa: E402


def render_frame(data: bytes, info: dict, frame_idx: int,
                 pal: list, scroll_x: int = 0, scroll_y: int = 0):
    w = info["header"]["width"] or 24
    h = info["header"]["height"] or 24
    fb = bytearray(320 * 200)
    frame = info["frames"][frame_idx]

    # frame 的 glyph 是 sequence 索引（sub_13FD0 用 saf+24 的 sequence table）
    # sequence = cols x rows 个 tile 索引，每个 tile 是 RLE 的 w×h 精灵
    sprite_cache: dict[int, bytearray] = {}

    def get_sprite(tile_idx: int) -> bytearray:
        if tile_idx in sprite_cache:
            return sprite_cache[tile_idx]
        sprites = info["sprites"]
        if tile_idx < 0 or tile_idx >= len(sprites):
            return bytearray(w * h)
        s = sprites[tile_idx]
        raw = data[s["offset"]:s["offset"] + s["size"]]
        try:
            pix, _ = rle_decode(raw, w, h)
        except Exception:
            pix = bytearray(w * h)
        sprite_cache[tile_idx] = pix
        return pix

    def get_sequence(seq_idx: int):
        seqs = info["sequences"]
        if seq_idx < 0 or seq_idx >= len(seqs):
            return []
        return seqs[seq_idx]["sprites"], seqs[seq_idx]["cols"]

    # 实际播放：sub_14540 推进 frame index，用它作为 sequence 索引
    # frame 记录里的 glyph 恒为 0，sequence[frame_index] 才是逐帧画面
    seq_idx = frame_idx
    # 8.8 定点偏移来自 frame 的第一条 sprite 记录
    rec = frame["sprites"][0] if frame["sprites"] else {"x": 0, "y": 0}
    ox = (rec["x"] >> 8) + scroll_x
    oy = (rec["y"] >> 8) + scroll_y
    for glyph in [seq_idx]:
        tiles, cols = get_sequence(glyph)
        for ti, tile_idx in enumerate(tiles):
            tx, ty = ti % cols, ti // cols
            pix = get_sprite(tile_idx)
            dx, dy = ox + tx * w, oy + ty * h
            for yy in range(h):
                fy = dy + yy
                if fy < 0 or fy >= 200:
                    continue
                for xx in range(w):
                    fx = dx + xx
                    if fx < 0 or fx >= 320:
                        continue
                    fb[fy * 320 + fx] = pix[yy * w + xx]
    return fb


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("frame", type=int)
    ap.add_argument("--pal", default="/home/ted/Games/FDPS/fdps-re/extracted/palettes/DYNASTY.PAL")
    ap.add_argument("--out", required=True)
    ap.add_argument("--scale", type=int, default=2)
    a = ap.parse_args()

    data = Path(a.file).read_bytes()
    info = parse(data)
    pal = load_palette(a.pal)
    fb = render_frame(data, info, a.frame, pal)

    s = a.scale
    W, H = 320 * s, 200 * s
    rows = []
    for y in range(H):
        row = bytearray()
        sy = y // s
        for x in range(W):
            c = pal[fb[sy * 320 + x // s]]
            row += bytes(c)
        rows.append(row)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    write_rgb_png(Path(a.out), W, H, rows)
    print(f"wrote {a.out}: frame {a.frame}, {W}x{H}")


if __name__ == "__main__":
    main()
