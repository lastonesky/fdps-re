#!/usr/bin/env python3
"""fdps_cel_pixels.py - 用 SAF 的 RLE 解码器渲染 CEL 帧。

IDA 反编译 sub_2D930 证实：
  frame_ptr = cel + u32[cel + 15 + 4*frame_index]
  width     = i16[cel + 7]
  height    = u16[cel + 9]
  帧数据是同一套 sub_5664B 2-bit RLE（与 SAF 精灵完全相同）。

用法：
  python3 tools/fdps_cel_pixels.py frame extracted/FACE.CEL 0 --out analysis/cel_png/face0.png
  python3 tools/fdps_cel_pixels.py sheet extracted/FACE.CEL --out analysis/cel_png/FACE.png
  python3 tools/fdps_cel_pixels.py previewall --out analysis/cel_preview
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fdps_cel import CELError, parse  # noqa: E402
from fdps_saf_pixels import (PixelError, load_palette, rle_decode,  # noqa: E402
                             write_rgb_png)

DEFAULT_PAL = "/home/ted/Games/FDPS/fdps-re/extracted/palettes/FDE.PAL"


def decode_frames(data: bytes, info: dict[str, Any]) -> tuple[list[bytearray], list[str]]:
    w, h = info["width"], info["height"]
    imgs: list[bytearray] = []
    errs: list[str] = []
    for f in info["frames"]:
        blob = data[f["start"]:f["end"]]
        try:
            pix, used = rle_decode(blob, w, h)
            imgs.append(pix)
            last = f["index"] == len(info["frames"]) - 1
            if used != len(blob) and not last:
                errs.append(f"frame {f['index']}: used {used}/{len(blob)}")
        except PixelError as ex:
            imgs.append(bytearray(w * h))
            errs.append(f"frame {f['index']}: {ex}")
    return imgs, errs


def render_grid(images: list[bytearray], w: int, h: int, scale: int, cols: int,
                pal: list[tuple[int, int, int]]) -> tuple[int, int, list[bytearray]]:
    if not images:
        images = [bytearray(w * h)]
    rows = (len(images) + cols - 1) // cols
    W, H = cols * w * scale, rows * h * scale
    img = [bytearray(W * 3) for _ in range(H)]
    for i, pix in enumerate(images):
        cx, cy = (i % cols) * w * scale, (i // cols) * h * scale
        for y in range(h):
            for x in range(w):
                r, g, b = pal[pix[y * w + x]]
                for sy in range(scale):
                    dst = img[cy + y * scale + sy]
                    dst[(cx + x * scale) * 3:(cx + (x + 1) * scale) * 3] = bytes([r, g, b]) * scale
    return W, H, img


def cmd_frame(a: argparse.Namespace) -> int:
    data = Path(a.file).read_bytes()
    info = parse(data)
    imgs, errs = decode_frames(data, info)
    if a.index >= len(imgs):
        raise PixelError(f"frame {a.index} out of range (0..{len(imgs)-1})")
    pal = load_palette(a.pal)
    W, H, img = render_grid([imgs[a.index]], info["width"], info["height"], a.scale, 1, pal)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    write_rgb_png(Path(a.out), W, H, img)
    print(f"wrote {a.out} frame#{a.index}" + (f" ({errs[a.index]})" if a.index < len(errs) else ""))
    return 0


def cmd_sheet(a: argparse.Namespace) -> int:
    data = Path(a.file).read_bytes()
    info = parse(data)
    imgs, errs = decode_frames(data, info)
    pal = load_palette(a.pal)
    W, H, img = render_grid(imgs, info["width"], info["height"], a.scale, a.cols, pal)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    write_rgb_png(Path(a.out), W, H, img)
    meta = Path(a.out).with_suffix(".json")
    meta.write_text(json.dumps({"file": a.file, "frames": len(imgs),
                                "width": info["width"], "height": info["height"],
                                "errors": errs[:50]}, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {a.out} ({len(imgs)} frames, {len(errs)} errors); meta {meta}")
    return 0


def cmd_previewall(a: argparse.Namespace) -> int:
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    pal = load_palette(a.pal)
    files = sorted(Path(a.root).rglob("*.CEL")) + sorted(Path(a.root).rglob("*.cel"))
    seen: set[Path] = set()
    ok = bad = 0
    for p in files:
        if p in seen:
            continue
        seen.add(p)
        try:
            data = p.read_bytes()
            info = parse(data)
            imgs, errs = decode_frames(data, info)
            if not imgs:
                bad += 1
                continue
            picks = imgs[:a.frames]
            W, H, img = render_grid(picks, info["width"], info["height"], a.scale, len(picks), pal)
            write_rgb_png(out / (p.stem + ".png"), W, H, img)
            ok += 1
            if errs and a.verbose:
                print(f"{p.name}: {len(errs)} frame errors", file=sys.stderr)
        except (CELError, PixelError, OSError, struct.error) as ex:
            bad += 1
            if a.verbose:
                print(f"skip {p}: {ex}", file=sys.stderr)
    print(f"rendered {ok} CEL previews to {out} ({bad} skipped)")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pal", default=DEFAULT_PAL)
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("frame")
    p.add_argument("file")
    p.add_argument("index", type=int)
    p.add_argument("--out", required=True)
    p.add_argument("--scale", type=int, default=4)
    p.set_defaults(func=cmd_frame)

    p = sub.add_parser("sheet")
    p.add_argument("file")
    p.add_argument("--out", required=True)
    p.add_argument("--cols", type=int, default=10)
    p.add_argument("--scale", type=int, default=1)
    p.set_defaults(func=cmd_sheet)

    p = sub.add_parser("previewall")
    p.add_argument("--root", default="/home/ted/Games/FDPS/fdps-re/extracted")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/cel_preview")
    p.add_argument("--frames", type=int, default=8)
    p.add_argument("--scale", type=int, default=2)
    p.add_argument("-v", "--verbose", action="store_true")
    p.set_defaults(func=cmd_previewall)

    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except (CELError, PixelError, OSError, struct.error) as ex:
        print(f"fdps_cel_pixels: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
