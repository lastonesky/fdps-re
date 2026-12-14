#!/usr/bin/env python3
"""fdps_runtime.py - 外传最小运行时：资源装载 + 调色板 + RLE 精灵绘制。

把 IDA 逆向出的资源路径在 Python 里复刻，输出 PPM/PNG 帧，用于验证
工具链与引擎语义；不是完整游戏重实现。

用法：
  python3 host/fdps_runtime.py --data /home/ted/Projects/fdps-re/FDPS --face 0 --out host/frame.ppm
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(TOOLS))

from fdps_cel import parse as parse_cel  # noqa: E402
from fdps_cel_pixels import decode_frames  # noqa: E402
from fdps_saf_pixels import write_rgb_png  # noqa: E402
from fdps_vfs import parse_vfs, read_entry, VFSError  # noqa: E402


def parse_palette(blob: bytes) -> list[tuple[int, int, int]]:
    if len(blob) < 768:
        raise ValueError(f"palette is {len(blob)} bytes, need 768")
    return [tuple((blob[3 * i + k] << 2) | (blob[3 * i + k] >> 4) for k in range(3))
            for i in range(256)]


def find_in_vfs(data_dir: Path, filename: str) -> bytes:
    target = filename.upper()
    for p in data_dir.glob("*.VFS"):
        blob = p.read_bytes()
        if blob[:4] != b"VFS\x01":
            continue
        try:
            info = parse_vfs(blob)
        except VFSError:
            continue
        for e in info["entries"]:
            if e["name"].upper() == target and e["inline"]:
                return read_entry(blob, e)
    raise FileNotFoundError(filename)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--data", default="/home/ted/Projects/fdps-re/FDPS")
    ap.add_argument("--face", type=int, default=0)
    ap.add_argument("--palette", default="FDE.PAL")
    ap.add_argument("--out", default="host/frame.png")
    a = ap.parse_args()

    data_dir = Path(a.data)
    face = find_in_vfs(data_dir, "FACE.CEL")
    info = parse_cel(face)
    imgs, errs = decode_frames(face, info)
    if not (0 <= a.face < len(imgs)):
        raise SystemExit(f"face index out of range 0..{len(imgs)-1}")
    pal = parse_palette(find_in_vfs(data_dir, a.palette))
    w, h = info["width"], info["height"]
    pix = imgs[a.face]
    rows = [bytearray(x for idx in pix[y * w:(y + 1) * w] for x in pal[idx]) for y in range(h)]
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    if out.suffix.lower() == ".png":
        write_rgb_png(out, w, h, rows)
    else:
        with out.open("wb") as f:
            f.write(f"P6\n{w} {h}\n255\n".encode())
            for row in rows:
                f.write(row)
    print(f"wrote {out}: FACE.CEL frame {a.face} {w}x{h}, decode errors={len(errs)}")


if __name__ == "__main__":
    main()
