#!/usr/bin/env python3
"""fdps_saf_pixels.py - 把 SAF 精灵解码成索引像素并渲染 PNG。

像素算法来自 IDA 反编译 sub_5677D（压缩模式 0），与 FD2 同为 2-bit token：
  n = (token & 0x3F) + 1
  token >> 6 == 0 : solid   1 字节颜色，连续写 n 像素（rep stosb）
  token >> 6 == 1 : odd     1 字节颜色，写在 dst+1,dst+3,...（inc edi; stosb; loop）
  token >> 6 == 2 : literal 读 n 字节，连续写（rep movsb，0x567D6: F3 A4）
  token >> 6 == 3 : skip    不读数据，前进 n 像素
odd 的 +1 偏移由 reconstruct/game_rle.c 的逐字节比对证实（FACE.CEL frame 0）。

调色板默认用 FDE.PAL（MISC.VFS，768 B，6-bit DAC），已由 FACE.CEL 目测确认。

用法：
  python3 tools/fdps_saf_pixels.py sprite extracted/saf/BACK00.SAF 0 --out analysis/saf_png/s0.png
  python3 tools/fdps_saf_pixels.py sheet extracted/saf/BACK00.SAF --out analysis/saf_png/BACK00_sheet.png
  python3 tools/fdps_saf_pixels.py sequence extracted/saf/BACK00.SAF 0 --out analysis/saf_png/BACK00_seq0.png
  python3 tools/fdps_saf_pixels.py previewall --out analysis/saf_preview
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
import zlib
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fdps_saf import SAFError, parse  # noqa: E402

REPO = Path(__file__).resolve().parent.parent
DEFAULT_PAL = str(REPO / "extracted" / "palettes" / "FDE.PAL")


def write_rgb_png(path: Path, width: int, height: int, rows: list[bytearray]) -> None:
    def chunk(tag: bytes, payload: bytes) -> bytes:
        c = struct.pack(">I", len(payload)) + tag + payload
        return c + struct.pack(">I", zlib.crc32(tag + payload) & 0xFFFFFFFF)

    raw = b"".join(b"\x00" + bytes(r) for r in rows)
    png = (b"\x89PNG\r\n\x1a\n"
           + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
           + chunk(b"IDAT", zlib.compress(raw, 9))
           + chunk(b"IEND", b""))
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


class PixelError(Exception):
    pass


def rle_decode(buf: bytes, width: int, height: int) -> tuple[bytearray, int]:
    out = bytearray(width * height)
    pos = 0
    dst = 0
    for _y in range(height):
        bx = width
        while bx > 0:
            if pos >= len(buf):
                raise PixelError("RLE ran past end of sprite data")
            t = buf[pos]
            pos += 1
            n = (t & 0x3F) + 1
            cls = t >> 6
            if cls == 0:
                if pos + 1 > len(buf) or n > bx:
                    raise PixelError(f"solid run {n} invalid (left={bx})")
                c = buf[pos]
                pos += 1
                out[dst:dst + n] = bytes([c]) * n
                dst += n
                bx -= n
            elif cls == 1:
                if pos + 1 > len(buf) or 2 * n > bx:
                    raise PixelError(f"odd run {n} invalid (left={bx})")
                c = buf[pos]
                pos += 1
                # Original sub_5677D does `inc edi; stosb; loop`: the first
                # pixel of an odd run is at dst+1, not dst. Confirmed by the
                # byte-exact C port against FACE.CEL frame 0 (3 odd tokens).
                for k in range(n):
                    out[dst + 2 * k + 1] = c
                dst += 2 * n
                bx -= 2 * n
            elif cls == 2:
                if pos + n > len(buf) or n > bx:
                    raise PixelError(f"literal run {n} invalid (left={bx})")
                out[dst:dst + n] = buf[pos:pos + n]
                pos += n
                dst += n
                bx -= n
            else:
                if n > bx:
                    raise PixelError(f"skip run {n} invalid (left={bx})")
                dst += n
                bx -= n
        if dst != (_y + 1) * width:
            raise PixelError(f"row {_y} ended at {dst}, expected {(_y + 1) * width}")
    return out, pos


def load_palette(path: str | Path) -> list[tuple[int, int, int]]:
    d = Path(path).read_bytes()
    if len(d) < 768:
        raise PixelError(f"palette {path} is {len(d)} bytes, need 768")
    return [tuple((d[3 * i + k] << 2) | (d[3 * i + k] >> 4) for k in range(3))
            for i in range(256)]


def decode_sprites(data: bytes, info: dict[str, Any]) -> tuple[list[bytearray], list[str]]:
    w = info["header"]["width"] or 24
    h = info["header"]["height"] or 24
    out: list[bytearray] = []
    errs: list[str] = []
    for s in info["sprites"]:
        blob = data[s["offset"]:s["offset"] + s["size"]]
        try:
            pix, _used = rle_decode(blob, w, h)
            out.append(pix)
        except PixelError as ex:
            out.append(bytearray(w * h))
            errs.append(f"sprite {s['index']}: {ex}")
    return out, errs


def render_grid(images: list[bytearray], w: int, h: int, scale: int, cols: int,
                pal: list[tuple[int, int, int]], bg: int = 0) -> tuple[int, int, list[bytearray]]:
    if not images:
        images = [bytearray(w * h)]
    rows = (len(images) + cols - 1) // cols
    W, H = cols * w * scale, rows * h * scale
    img = [bytearray([bg]) * (W * 3) for _ in range(H)]
    for i, pix in enumerate(images):
        cx, cy = (i % cols) * w * scale, (i // cols) * h * scale
        for y in range(h):
            for x in range(w):
                r, g, b = pal[pix[y * w + x]]
                for sy in range(scale):
                    dst = img[cy + y * scale + sy]
                    dst[(cx + x * scale) * 3:(cx + (x + 1) * scale) * 3] = bytes([r, g, b]) * scale
    return W, H, img


def cmd_sprite(a: argparse.Namespace) -> int:
    data = Path(a.file).read_bytes()
    info = parse(data)
    imgs, errs = decode_sprites(data, info)
    if a.index >= len(imgs):
        raise PixelError(f"sprite index {a.index} out of range (0..{len(imgs)-1})")
    pal = load_palette(a.pal)
    W, H, img = render_grid([imgs[a.index]], info["header"]["width"], info["header"]["height"],
                            a.scale, 1, pal)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    write_rgb_png(Path(a.out), W, H, img)
    print(f"wrote {a.out} sprite#{a.index}" + (f" ({errs[0]})" if errs and a.index == 0 else ""))
    return 0


def cmd_sheet(a: argparse.Namespace) -> int:
    data = Path(a.file).read_bytes()
    info = parse(data)
    imgs, errs = decode_sprites(data, info)
    pal = load_palette(a.pal)
    W, H, img = render_grid(imgs, info["header"]["width"], info["header"]["height"],
                            a.scale, a.cols, pal)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    write_rgb_png(Path(a.out), W, H, img)
    meta = Path(a.out).with_suffix(".json")
    meta.write_text(json.dumps({"sprites": info["sprites"], "errors": errs}, ensure_ascii=False, indent=2),
                    encoding="utf-8")
    print(f"wrote {a.out} ({len(imgs)} sprites, {len(errs)} decode errors); meta {meta}")
    return 0


def cmd_sequence(a: argparse.Namespace) -> int:
    data = Path(a.file).read_bytes()
    info = parse(data)
    if a.index >= len(info["sequences"]):
        raise PixelError(f"sequence {a.index} out of range")
    seq = info["sequences"][a.index]
    imgs, errs = decode_sprites(data, info)
    w, h = info["header"]["width"], info["header"]["height"]
    picks = [imgs[i] if 0 <= i < len(imgs) else bytearray(w * h) for i in seq["sprites"]]
    pal = load_palette(a.pal)
    W, H, img = render_grid(picks, w, h, a.scale, seq["cols"], pal)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    write_rgb_png(Path(a.out), W, H, img)
    print(f"wrote {a.out} sequence#{a.index} {seq['cols']}x{seq['rows']} "
          f"({seq['cols']*w*a.scale}x{seq['rows']*h*a.scale}); sprite errors={len(errs)}")
    return 0


def cmd_previewall(a: argparse.Namespace) -> int:
    root = Path(a.root)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    pal = load_palette(a.pal)
    files = sorted(root.rglob("*.SAF"))
    ok = bad = 0
    for p in files:
        try:
            data = p.read_bytes()
            info = parse(data)
            if not info["sequences"]:
                bad += 1
                continue
            imgs, _errs = decode_sprites(data, info)
            seq = info["sequences"][0]
            w, h = info["header"]["width"], info["header"]["height"]
            picks = [imgs[i] if 0 <= i < len(imgs) else bytearray(w * h) for i in seq["sprites"]]
            W, H, img = render_grid(picks, w, h, a.scale, seq["cols"], pal)
            write_rgb_png(out / (p.stem + ".png"), W, H, img)
            ok += 1
        except (SAFError, PixelError, OSError, struct.error) as ex:
            bad += 1
            if a.verbose:
                print(f"skip {p.name}: {ex}", file=sys.stderr)
    print(f"rendered {ok} SAF previews to {out} ({bad} skipped)")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pal", default=DEFAULT_PAL)
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("sprite")
    p.add_argument("file")
    p.add_argument("index", type=int)
    p.add_argument("--out", required=True)
    p.add_argument("--scale", type=int, default=4)
    p.set_defaults(func=cmd_sprite)

    p = sub.add_parser("sheet")
    p.add_argument("file")
    p.add_argument("--out", required=True)
    p.add_argument("--cols", type=int, default=10)
    p.add_argument("--scale", type=int, default=2)
    p.set_defaults(func=cmd_sheet)

    p = sub.add_parser("sequence")
    p.add_argument("file")
    p.add_argument("index", type=int, default=0)
    p.add_argument("--out", required=True)
    p.add_argument("--scale", type=int, default=2)
    p.set_defaults(func=cmd_sequence)

    p = sub.add_parser("previewall")
    p.add_argument("--root", default=str(REPO / "extracted" / "saf"))
    p.add_argument("--out", default=str(REPO / "analysis" / "saf_preview"))
    p.add_argument("--scale", type=int, default=2)
    p.add_argument("-v", "--verbose", action="store_true")
    p.set_defaults(func=cmd_previewall)

    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except (SAFError, PixelError, OSError, struct.error) as ex:
        print(f"fdps_saf_pixels: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
