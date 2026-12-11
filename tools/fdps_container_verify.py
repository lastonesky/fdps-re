#!/usr/bin/env python3
"""Byte-for-byte oracle check for the C-side CEL/SAF/FON container decoder.

The C implementation in reconstruct/game_container.c is derived from the
original decompilation (see its header).  This tool independently derives the
same canonical text from the Python container parsers and compares it with
reconstruct/container_check output.

Usage:
    python3 tools/fdps_container_verify.py one <cel|saf|fon> <file> [--pixels N]
    python3 tools/fdps_container_verify.py all
"""
from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(HERE / "tools"))

from fdps_cel import parse as cel_parse  # noqa: E402
from fdps_saf import parse as saf_parse  # noqa: E402
from fdps_font import parse_fon, glyph_rows  # noqa: E402
from fdps_saf_pixels import PixelError, rle_decode  # noqa: E402

CHECK_BIN = HERE / "reconstruct" / "container_check"
EXTRACTED = HERE / "extracted"


def cel_lines(data: bytes, pixels: int) -> list[str]:
    x = cel_parse(data)
    out = [
        "CEL size=%d version=%d width=%d height=%d field_a=%d field_b=%d "
        "frame_count=%d count_derived=%d offset_table_end=%d terminal=%d" % (
            x["size"], x["version"], x["width"], x["height"], x["field_a"],
            x["field_b"], x["frame_count"], int(x["count_derived"]),
            x["offset_table_end"], int(x["terminal_is_filesize"]))
    ]
    for f in x["frames"]:
        out.append("FRAME %d %d %d %d" % (f["index"], f["start"], f["end"], f["size"]))
    for f in x["frames"][:pixels]:
        try:
            pix, _ = rle_decode(data[f["start"]:f["end"]], x["width"], x["height"])
        except PixelError:
            continue  # frame uses another sub_5664B variant; C side skips too
        out.append("PIXELS %d %s" % (f["index"], bytes(pix).hex()))
    return out


def saf_lines(data: bytes, pixels: int) -> list[str]:
    x = saf_parse(data)
    h = x["header"]
    out = [
        "SAF size=%d field_04=%d field_06=%d field_08=%d field_0a=%d "
        "animations=%d frame_table=%d width=%d height=%d sequences=%d "
        "sequence_table=%d sprites=%d sprite_table=%d" % (
            x["size"], h["field_04"], h["field_06"], h["field_08"], h["field_0a"],
            h["animations"], h["frame_table"], h["width"], h["height"],
            h["sequences"], h["sequence_table"], h["sprites"], h["sprite_table"])
    ]
    for s in x["sections"]:
        out.append("SECTION %s %d %d %d" % (s["name"], s["start"], s["end"], s["size"]))
    for f in x["frames"]:
        out.append("FRAME %d %d %d %d %d %d %d" % (
            f["index"], f["offset"], f["size"], f["id"], f["cells"],
            f["unknown_04"], f["sprites_declared"]))
        for s in f["sprites"]:
            out.append("SPRITE %d %d %d %d %d %d %d" % (
                f["index"], s["index"], s["glyph"], s["x"], s["y"], s["mode"], s["param"]))
    for q in x["sequences"]:
        out.append("SEQ %d %d %d %d %d" % (
            q["index"], q["offset"], q["size"], q["cols"], q["rows"]))
        for sid in q["sprites"]:
            out.append("SEQITEM %d %d" % (q["index"], sid))
    for s in x["sprites"]:
        out.append("ENTRY %d %d %d" % (s["index"], s["offset"], s["size"]))
    w = h["width"] or 24
    ht = h["height"] or 24
    for s in x["sprites"][:pixels]:
        try:
            pix, _ = rle_decode(data[s["offset"]:s["offset"] + s["size"]], w, ht)
        except PixelError:
            continue
        out.append("PIXELS %d %s" % (s["index"], bytes(pix).hex()))
    return out


def fon_lines(data: bytes, pixels: int) -> list[str]:
    x = parse_fon(data)
    out = ["FON size=%d glyphs=%d" % (x["size"], x["glyphs"])]
    for g in range(min(pixels, x["glyphs"])):
        rows = glyph_rows(data, g)
        out.append("GLYPH %d %s" % (g, " ".join("%04x" % r for r in rows)))
    return out


GENERATORS = {"cel": cel_lines, "saf": saf_lines, "fon": fon_lines}


def run_check(kind: str, path: Path, pixels: int) -> tuple[bool, str]:
    if not CHECK_BIN.is_file():
        return False, "missing %s (run make -C reconstruct container-check)" % CHECK_BIN
    proc = subprocess.run([str(CHECK_BIN), kind, str(path), str(pixels)],
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if proc.returncode != 0:
        return False, "checker exited %d: %s" % (proc.returncode, proc.stderr.strip())
    try:
        expected = GENERATORS[kind](path.read_bytes(), pixels)
    except Exception as ex:  # noqa: BLE001 - oracle disagreement is a failure
        return False, "python oracle failed: %s" % ex
    actual = proc.stdout.splitlines()
    if expected == actual:
        return True, "%d lines" % len(expected)
    for i, (a, b) in enumerate(zip(expected, actual)):
        if a != b:
            if len(a) > 200:
                a = a[:200] + "..."
            if len(b) > 200:
                b = b[:200] + "..."
            return False, "line %d differs:\n  expected %s\n  actual   %s" % (i + 1, a, b)
    return False, "line count differs: expected %d, actual %d" % (len(expected), len(actual))


def collect(kind: str) -> list[Path]:
    suffix = {"cel": ("*.CEL", "*.cel"), "saf": ("*.SAF", "*.saf"), "fon": ("*.FON", "*.fon")}[kind]
    seen: set[Path] = set()
    out: list[Path] = []
    for pat in suffix:
        for p in EXTRACTED.rglob(pat):
            rp = p.resolve()
            if rp not in seen:
                seen.add(rp)
                out.append(p)
    return sorted(out)


def cmd_one(args: argparse.Namespace) -> int:
    ok, detail = run_check(args.kind, Path(args.file), args.pixels)
    print("%s %s: %s (%s)" % ("PASS" if ok else "FAIL", args.file, detail, args.kind))
    return 0 if ok else 1


def cmd_all(args: argparse.Namespace) -> int:
    total = failed = 0
    for kind in ("cel", "saf", "fon"):
        files = collect(kind)
        pixels = args.pixels.get(kind, 0)
        for p in files:
            total += 1
            ok, detail = run_check(kind, p, pixels)
            if not ok:
                failed += 1
                print("FAIL %s %s: %s" % (kind, p, detail))
        print("%s: %d files checked, %d failed (pixels=%d)" % (kind, len(files), failed, pixels))
    if failed == 0:
        print("container verify OK: %d CEL/SAF/FON files, structure byte-exact" % total)
    return 0 if failed == 0 else 1


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)
    one = sub.add_parser("one")
    one.add_argument("kind", choices=sorted(GENERATORS))
    one.add_argument("file")
    one.add_argument("--pixels", type=int, default=0)
    one.set_defaults(func=cmd_one)

    allp = sub.add_parser("all")
    allp.add_argument("--cel-pixels", type=int, default=0)
    allp.add_argument("--saf-pixels", type=int, default=0)
    allp.add_argument("--fon-pixels", type=int, default=0)
    allp.set_defaults(func=cmd_all)
    args = ap.parse_args()
    if args.cmd == "all":
        args.pixels = {"cel": args.cel_pixels, "saf": args.saf_pixels, "fon": args.fon_pixels}
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
