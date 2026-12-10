#!/usr/bin/env python3
"""fdps_font_ocr.py - 用 Tesseract chi_sim 给 16x16 点阵字形生成候选汉字。

每个字形渲染成放大的白底黑字 PNG，以 --psm 10 单字模式识别，输出置信度。
需要 chi_sim.traineddata（已随项目放在 tools/tessdata/）。

用法：
  python3 tools/fdps_font_ocr.py --limit 100
  python3 tools/fdps_font_ocr.py --out analysis/glyph_map_cd_ocr.json
"""
from __future__ import annotations

import argparse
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


def render_glyph(data: bytes, idx: int, scale: int, pad: int) -> tuple[int, int, list[bytearray]]:
    if idx * 32 + 32 > len(data):
        raise ValueError(f"glyph {idx} out of range")
    W = H = 16 * scale + 2 * pad
    img = [bytearray([255]) * W for _ in range(H)]
    for y in range(16):
        bits = struct.unpack_from(">H", data, idx * 32 + y * 2)[0]
        for x in range(16):
            if not (bits & (1 << (15 - x))):
                continue
            for sy in range(scale):
                row = img[pad + y * scale + sy]
                row[pad + x * scale:pad + (x + 1) * scale] = bytes([0]) * scale
    return W, H, img


def ocr_one(path: Path, env: dict[str, str], psm: int = 10) -> tuple[str | None, float, str]:
    cmd = ["tesseract", str(path), "stdout", "-l", "chi_sim", "--psm", str(psm), "tsv"]
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, env=env, timeout=15)
    except subprocess.TimeoutExpired:
        return None, -1.0, "TIMEOUT"
    if r.returncode != 0:
        return None, -1.0, (r.stderr or "ERR")[:120]
    best_text = None
    best_conf = -1.0
    for line in r.stdout.splitlines():
        parts = line.split("\t")
        if len(parts) < 12:
            continue
        text = parts[-1].strip()
        try:
            conf = float(parts[10])
        except ValueError:
            continue
        if text and conf > best_conf:
            best_text, best_conf = text, conf
    return best_text, best_conf, ""


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--fon", default=DEFAULT_FON)
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_cd_ocr.json")
    ap.add_argument("--scale", type=int, default=5)
    ap.add_argument("--pad", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0, help="只跑前 N 个字形（调试用）")
    ap.add_argument("--start", type=int, default=0)
    ap.add_argument("--min-conf", type=float, default=0.0)
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args(argv)

    data = Path(a.fon).read_bytes()
    n = len(data) // 32
    if len(data) % 32:
        raise SystemExit(f"bad FON size {len(data)}")
    env = dict(os.environ)
    env["TESSDATA_PREFIX"] = str(TESSDATA)

    entries: list[dict[str, Any]] = []
    end = n if not a.limit else min(n, a.start + a.limit)
    with tempfile.TemporaryDirectory(prefix="fdps-ocr-") as td:
        tmp = Path(td) / "g.png"
        for i in range(a.start, end):
            W, H, rows = render_glyph(data, i, a.scale, a.pad)
            write_png(tmp, W, H, rows)
            text, conf, err = ocr_one(tmp, env)
            if conf < a.min_conf:
                text = None
            entries.append({"glyph": i, "text": text, "conf": round(conf, 2), "err": err})
            if a.verbose and (i - a.start) % 100 == 0:
                print(f"ocr {i}/{end}: {text!r} {conf:.1f}", file=sys.stderr)
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps({"font": a.fon, "lang": "chi_sim", "entries": entries},
                              ensure_ascii=False, indent=2), encoding="utf-8")
    good = sum(1 for e in entries if e["text"])
    print(f"wrote {out}: {len(entries)} glyphs, {good} with OCR text")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
