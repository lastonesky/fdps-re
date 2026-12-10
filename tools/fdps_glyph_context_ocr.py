#!/usr/bin/env python3
"""fdps_glyph_context_ocr.py - 批量整行 OCR 给字形映射投票（一次调用识别多行）。

相比逐行启动 tesseract，这里把若干行拼成一张长图，用 --psm 6 tsv
一次识别，再按 y 坐标把结果分回每一行；速度通常快 5~10 倍。

用法：
  python3 tools/fdps_glyph_context_ocr.py --chunk 100
  python3 tools/fdps_glyph_context_ocr.py --limit 200 --verbose
"""
from __future__ import annotations

import argparse
import collections
import json
import os
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path
from typing import Any

HERE = Path(__file__).resolve().parent
DEFAULT_FON = "/home/ted/Games/FDPS/fdps-re/extracted/FDETXT.CD.FON"
TESSDATA = HERE / "tessdata"


def write_png(path: Path, width: int, height: int, rows: list[bytearray]) -> None:
    def chunk(tag: bytes, payload: bytes) -> bytes:
        c = struct.pack(">I", len(payload)) + tag + payload
        return c + struct.pack(">I", zlib.crc32(tag + payload) & 0xFFFFFFFF)

    raw = b"".join(b"\x00" + bytes(r) for r in rows)
    png = (b"\x89PNG\r\n\x1a\n"
           + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 0, 0, 0, 0))
           + chunk(b"IDAT", zlib.compress(raw, 9))
           + chunk(b"IEND", b""))
    path.write_bytes(png)


def render_row(fon: bytes, glyphs: list[int], scale: int, pad: int) -> tuple[int, int, list[bytearray]]:
    cell = 16 * scale
    W = 2 * pad + len(glyphs) * cell
    H = 16 * scale + 2 * pad
    img = [bytearray([255]) * W for _ in range(H)]
    for i, g in enumerate(glyphs):
        if g * 32 + 32 > len(fon):
            continue
        x0 = pad + i * cell
        for y in range(16):
            bits = struct.unpack_from(">H", fon, g * 32 + y * 2)[0]
            for x in range(16):
                if not (bits & (1 << (15 - x))):
                    continue
                for sy in range(scale):
                    yy = pad + y * scale + sy
                    img[yy][x0 + x * scale:x0 + (x + 1) * scale] = bytes([0]) * scale
    return W, H, img


def render_batch(fon: bytes, batch: list[list[int]], scale: int, pad: int,
                 row_gap: int) -> tuple[int, int, list[bytearray], int]:
    rows = [render_row(fon, gs, scale, pad) for gs in batch]
    W = max(r[0] for r in rows)
    line_h = max(r[1] for r in rows)
    out = []
    for _r_w, _r_h, img in rows:
        for line in img:
            out.append(bytearray(line) + bytearray([255]) * (W - len(line)))
        out.extend(bytearray([255]) * W for _ in range(row_gap))
    H = len(out)
    return W, H, out, line_h + row_gap


def ocr_tsv(path: Path, env: dict[str, str]) -> list[tuple[int, int, str, float]]:
    try:
        r = subprocess.run(["tesseract", str(path), "stdout", "-l", "chi_sim",
                            "--psm", "6", "tsv"], capture_output=True, text=True,
                           env=env, timeout=120)
    except subprocess.TimeoutExpired:
        return []
    if r.returncode != 0:
        return []
    items = []
    for line in r.stdout.splitlines():
        p = line.split("\t")
        if len(p) < 12 or p[0] != "5":
            continue
        text = "\t".join(p[11:]).strip()
        if not text:
            continue
        try:
            left, top, w, h = (int(p[6]), int(p[7]), int(p[8]), int(p[9]))
            conf = float(p[10])
        except ValueError:
            continue
        items.append((left, top + h / 2, text, conf))
    return items


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--fon", default=DEFAULT_FON)
    ap.add_argument("--textdir", default="/home/ted/Games/FDPS/fdps-re/analysis/text")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_context.json")
    ap.add_argument("--scale", type=int, default=3)
    ap.add_argument("--pad", type=int, default=6)
    ap.add_argument("--row-gap", type=int, default=8)
    ap.add_argument("--chunk", type=int, default=100, help="每次 tesseract 处理的行数")
    ap.add_argument("--min-len", type=int, default=2)
    ap.add_argument("--max-len", type=int, default=40)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args(argv)

    fon = Path(a.fon).read_bytes()
    env = dict(os.environ)
    env["TESSDATA_PREFIX"] = str(TESSDATA)

    jobs: list[tuple[str, int, list[int]]] = []
    for p in sorted(Path(a.textdir).glob("*.json")):
        d = json.loads(p.read_text(encoding="utf-8"))
        for e in d["entries"]:
            for ln in e["lines"]:
                gs = ln["glyphs"]
                if a.min_len <= len(gs) <= a.max_len:
                    jobs.append((p.stem, e["index"], gs))
    if a.limit:
        jobs = jobs[:a.limit]

    votes: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    used = aligned = 0
    with tempfile.TemporaryDirectory(prefix="fdps-ctx-") as td:
        tmp = Path(td) / "batch.png"
        for start in range(0, len(jobs), a.chunk):
            batch = jobs[start:start + a.chunk]
            W, H, rows, row_pitch = render_batch(
                fon, [x[2] for x in batch], a.scale, a.pad, a.row_gap)
            write_png(tmp, W, H, rows)
            items = ocr_tsv(tmp, env)
            byrow: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
            for left, cy, text, conf in items:
                ri = int((cy - a.pad) // row_pitch)
                if 0 <= ri < len(batch):
                    byrow[ri].append((left, text))
            for ri, (_fname, _eidx, gs) in enumerate(batch):
                used += 1
                chars = sorted(byrow.get(ri, []))
                text = "".join(t for _x, t in chars)
                if len(text) == len(gs):
                    aligned += 1
                    for g, ch in zip(gs, text):
                        votes[g][ch] += 1
            if a.verbose:
                print(f"batch {start // a.chunk + 1}/{(len(jobs) + a.chunk - 1) // a.chunk} "
                      f"aligned={aligned}", file=sys.stderr)

    result = []
    for g in sorted(votes):
        ch, n = votes[g].most_common(1)[0]
        result.append({"glyph": g, "text": ch, "votes": n,
                       "candidates": votes[g].most_common(5)})
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps({"lines_used": used, "lines_aligned": aligned, "entries": result},
                              ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {out}: {used} lines, {aligned} aligned, {len(result)} glyphs voted")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
