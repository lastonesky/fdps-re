#!/usr/bin/env python3
"""fdps_glyph_map_io.py - 用 TSV 表格在电子表格软件里校正字形映射。

不依赖浏览器，适合大批量人工校对。

用法：
  python3 tools/fdps_glyph_map_io.py export --out analysis/glyph_map.tsv
  # 用 LibreOffice / Excel 打开 TSV，只改 char 列
  python3 tools/fdps_glyph_map_io.py import analysis/glyph_map.tsv --out analysis/glyph_map_user.json
"""
from __future__ import annotations

import argparse
import csv
import json
from pathlib import Path

DEFAULT_SEED = "/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_cd_strict.json"
DEFAULT_OCR = "/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_cd_ocr.json"
DEFAULT_CTX = "/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_context.json"


def load_seed(path: str) -> dict[str, str]:
    d = json.loads(Path(path).read_text(encoding="utf-8"))
    return {str(k): v for k, v in d.items() if v}


def cmd_export(a: argparse.Namespace) -> int:
    seed = load_seed(a.seed)
    ocr = {str(e["glyph"]): e for e in json.loads(Path(a.ocr).read_text(encoding="utf-8"))["entries"]}
    votes = {}
    p = Path(a.ctx)
    if p.is_file():
        votes = {str(e["glyph"]): e.get("votes", 0)
                 for e in json.loads(p.read_text(encoding="utf-8"))["entries"]}
    glyphs = [g for g in range(1792) if str(g) not in seed] if a.only_remaining else list(range(1792))
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["glyph", "char", "ocr", "conf", "votes"])
        for g in glyphs:
            k = str(g)
            e = ocr.get(k, {})
            w.writerow([g, seed.get(k, ""), e.get("text") or "", e.get("conf", ""), votes.get(k, "")])
    print(f"wrote {out} ({len(glyphs)} rows)")
    return 0


def cmd_merge(a: argparse.Namespace) -> int:
    m = load_seed(a.base)
    m.update(load_seed(a.extra))
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(m, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"merged {len(m)} mappings -> {out}")
    return 0


def cmd_import(a: argparse.Namespace) -> int:
    m: dict[str, str] = {}
    with Path(a.file).open(encoding="utf-8", newline="") as f:
        r = csv.DictReader(f, delimiter="\t")
        for row in r:
            g = (row.get("glyph") or "").strip()
            ch = (row.get("char") or "").strip()
            if g.isdigit() and ch:
                m[g] = ch[0]
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(m, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"imported {len(m)} mappings -> {out}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("export")
    p.add_argument("--seed", default=DEFAULT_SEED)
    p.add_argument("--ocr", default=DEFAULT_OCR)
    p.add_argument("--ctx", default=DEFAULT_CTX)
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map.tsv")
    p.add_argument("--only-remaining", action="store_true")
    p.set_defaults(func=cmd_export)
    p = sub.add_parser("merge")
    p.add_argument("base")
    p.add_argument("extra")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_merged.json")
    p.set_defaults(func=cmd_merge)
    p = sub.add_parser("import")
    p.add_argument("file")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_user.json")
    p.set_defaults(func=cmd_import)
    a = ap.parse_args(argv)
    return a.func(a)


if __name__ == "__main__":
    raise SystemExit(main())
