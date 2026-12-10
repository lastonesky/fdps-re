#!/usr/bin/env python3
"""fdps_font.py - FDPS 的 16x16 点阵字体与 TXT 对白索引流解析。

FDETXT.FON: 57344 B = 1792 glyph * 32 B，无文件头。
  每个字形 16 行 x 2 字节（大端位序，bit15 在最左）。

FDETXTxx.TXT: 开头是 u16 LE 偏移表（单调递增），随后每项是一串 u16：
  0xFFFF 作为换行/分隔，其余值即字形索引。

用法：
  python3 tools/fdps_font.py info extracted/FDETXT.FON
  python3 tools/fdps_font.py atlas extracted/FDETXT.FON --out analysis/fdps_font_atlas.png
  python3 tools/fdps_font.py txt extracted/FDETXT00.TXT --out analysis/text
  python3 tools/fdps_font.py txtall --root extracted --out analysis/text
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
import zlib
from pathlib import Path
from typing import Any

GLYPH_BYTES = 32
GLYPH_W = GLYPH_H = 16
DEFAULT_FON = "/home/ted/Games/FDPS/fdps-re/extracted/FDETXT.CD.FON"


class FontError(Exception):
    pass


def parse_fon(data: bytes) -> dict[str, Any]:
    if not data or len(data) % GLYPH_BYTES:
        raise FontError(f"FON size {len(data)} is not a multiple of {GLYPH_BYTES}")
    return {"size": len(data), "glyphs": len(data) // GLYPH_BYTES}


def glyph_rows(data: bytes, idx: int) -> list[int]:
    o = idx * GLYPH_BYTES
    if o < 0 or o + GLYPH_BYTES > len(data):
        raise FontError(f"glyph {idx} out of range")
    return [struct.unpack_from(">H", data, o + 2 * y)[0] for y in range(GLYPH_H)]


def write_png(path: Path, width: int, height: int, rows: list[bytearray]) -> None:
    def chunk(tag: bytes, payload: bytes) -> bytes:
        c = struct.pack(">I", len(payload)) + tag + payload
        return c + struct.pack(">I", zlib.crc32(tag + payload) & 0xFFFFFFFF)

    raw = b"".join(b"\x00" + bytes(r) for r in rows)
    png = (b"\x89PNG\r\n\x1a\n"
           + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 0, 0, 0, 0))
           + chunk(b"IDAT", zlib.compress(raw, 9))
           + chunk(b"IEND", b""))
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(png)


def cmd_info(args: argparse.Namespace) -> int:
    d = Path(args.file).read_bytes()
    x = parse_fon(d)
    print(f"{args.file}: {x['size']} bytes, {x['glyphs']} glyphs (16x16, 32 B each)")
    for g in range(min(4, x["glyphs"])):
        print(f" glyph {g}: " + " ".join(f"{r:04X}" for r in glyph_rows(d, g)))
    return 0


def cmd_atlas(args: argparse.Namespace) -> int:
    d = Path(args.file).read_bytes()
    info = parse_fon(d)
    cols = args.cols
    cell = 18  # 16 glyph + 1px border each side
    rows_n = (info["glyphs"] + cols - 1) // cols
    W, H = cols * cell, rows_n * cell
    img = [bytearray([255]) * W for _ in range(H)]
    for g in range(info["glyphs"]):
        cx, cy = (g % cols) * cell + 1, (g // cols) * cell + 1
        for y, bits in enumerate(glyph_rows(d, g)):
            for x in range(GLYPH_W):
                if bits & (1 << (15 - x)):
                    img[cy + y][cx + x] = 0
    write_png(Path(args.out), W, H, img)
    print(f"wrote {args.out} ({W}x{H}, {info['glyphs']} glyphs, {cols} columns)")
    return 0


# 来自 FDPS.EXE sub_1FF30（IDA 反编译）的对白流控制码
CTRL_END = 0xFFFF      # -1  结束
CTRL_NEWLINE = 0xFFFE  # -2  换行
CTRL_SPECIAL = 0xFFFD  # -3  特殊全屏演出
CTRL_NEST1 = 0xFFFC    # -4  递归对白 A（参数在全局）
CTRL_NEST2 = 0xFFFB    # -5  递归对白 B
CTRL_NUMBER = 0xFFFA   # -6  插入全局数值
CTRL_SPEAKER_A = 0xFFEF  # -17 头像/说话人 A，后跟 1 个 u16 id
CTRL_SPEAKER_B = 0xFFEE  # -18 头像/说话人 B，后跟 1 个 u16 id

CTRL_NAMES = {
    CTRL_END: "end", CTRL_NEWLINE: "newline", CTRL_SPECIAL: "special",
    CTRL_NEST1: "nest_a", CTRL_NEST2: "nest_b", CTRL_NUMBER: "number",
    CTRL_SPEAKER_A: "speaker_a", CTRL_SPEAKER_B: "speaker_b",
}


def parse_stream(raw: list[int]) -> dict[str, Any]:
    lines: list[dict[str, Any]] = []
    events: list[dict[str, Any]] = []
    speaker: int | None = None
    glyphs: list[int] = []
    invalid: list[int] = []

    def flush() -> None:
        if glyphs:
            lines.append({"speaker": speaker, "glyphs": list(glyphs)})
            glyphs.clear()

    i = 0
    while i < len(raw):
        v = raw[i]
        if v == CTRL_END:
            break
        if v in (CTRL_SPEAKER_A, CTRL_SPEAKER_B):
            flush()
            if i + 1 < len(raw):
                sp = raw[i + 1]
                events.append({"pos": i, "code": hex(v), "kind": CTRL_NAMES[v], "speaker": sp})
                speaker = sp
                i += 2
            else:
                events.append({"pos": i, "code": hex(v), "kind": CTRL_NAMES[v], "speaker": None})
                i += 1
            continue
        if v == CTRL_NEWLINE:
            flush()
            events.append({"pos": i, "code": hex(v), "kind": "newline"})
            i += 1
            continue
        if v in (CTRL_SPECIAL, CTRL_NEST1, CTRL_NEST2, CTRL_NUMBER):
            flush()
            events.append({"pos": i, "code": hex(v), "kind": CTRL_NAMES[v]})
            i += 1
            continue
        if v >= 0xFF00:
            flush()
            events.append({"pos": i, "code": hex(v), "kind": "unknown_control"})
            i += 1
            continue
        glyphs.append(v)
        if v >= 1792:
            invalid.append(v)
        i += 1
    flush()
    return {"lines": lines, "events": events, "invalid_glyphs": invalid}


def parse_txt(data: bytes) -> dict[str, Any]:
    if len(data) < 2:
        raise FontError("empty TXT")
    vals = struct.unpack_from(f"<{len(data) // 2}H", data, 0)
    n = 0
    for i, v in enumerate(vals):
        if v > len(data) or (i and v <= vals[i - 1]):
            break
        n = i + 1
    if n == 0:
        raise FontError("no offset table")
    entries = []
    offsets = list(vals[:n])
    for i, off in enumerate(offsets):
        end = offsets[i + 1] if i + 1 < n else len(data)
        if end < off:
            raise FontError(f"entry {i} end < start")
        raw = list(struct.unpack_from(f"<{(end - off) // 2}H", data, off))
        parsed = parse_stream(raw)
        entries.append({
            "index": i, "offset": off, "end": end, "raw_count": len(raw),
            "lines": parsed["lines"], "events": parsed["events"],
            "invalid_glyphs": parsed["invalid_glyphs"],
        })
    return {"size": len(data), "entry_count": n, "entries": entries}


def cmd_txt(args: argparse.Namespace) -> int:
    p = Path(args.file)
    x = parse_txt(p.read_bytes())
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    dst = out / (p.stem + ".json")
    dst.write_text(json.dumps(x, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {dst}: {x['entry_count']} entries")
    return 0


def cmd_txtall(args: argparse.Namespace) -> int:
    root = Path(args.root)
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    files = sorted(root.rglob("*.TXT"))
    n = 0
    total = 0
    for p in files:
        try:
            x = parse_txt(p.read_bytes())
        except (FontError, struct.error) as ex:
            print(f"skip {p}: {ex}", file=sys.stderr)
            continue
        dst = out / (p.stem + ".json")
        dst.write_text(json.dumps(x, ensure_ascii=False, indent=2), encoding="utf-8")
        n += 1
        total += x["entry_count"]
    print(f"wrote {n} TXT json files ({total} entries) to {out}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("info")
    p.add_argument("file", nargs="?", default=DEFAULT_FON)
    p.set_defaults(func=cmd_info)
    p = sub.add_parser("atlas")
    p.add_argument("file", nargs="?", default=DEFAULT_FON)
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/fdps_font_atlas.png")
    p.add_argument("--cols", type=int, default=64)
    p.set_defaults(func=cmd_atlas)
    p = sub.add_parser("txt")
    p.add_argument("file")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/text")
    p.set_defaults(func=cmd_txt)
    p = sub.add_parser("txtall")
    p.add_argument("--root", default="/home/ted/Games/FDPS/fdps-re/extracted")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/text")
    p.set_defaults(func=cmd_txtall)
    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except (FontError, OSError, struct.error) as ex:
        print(f"fdps_font: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
