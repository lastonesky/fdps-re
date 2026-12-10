#!/usr/bin/env python3
"""fdps_dialogue_export.py - 用字形映射把结构化对白导出为可读文本。

用法：
  python3 tools/fdps_dialogue_export.py \
      --textdir analysis/text \
      --map analysis/glyph_map_cd_seed.json \
      --out analysis/dialogue_cd_ocr.txt
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any


def load_map(path: str | Path) -> dict[str, str]:
    d = json.loads(Path(path).read_text(encoding="utf-8"))
    if isinstance(d, list):
        return {str(x["glyph"]): x["text"] for x in d if x.get("text")}
    return {str(k): v for k, v in d.items() if v}


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--textdir", default="/home/ted/Games/FDPS/fdps-re/analysis/text")
    ap.add_argument("--map", dest="mapfile", default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_cd_seed.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/dialogue_cd_ocr.txt")
    ap.add_argument("--json", dest="jsonout", default="/home/ted/Games/FDPS/fdps-re/analysis/dialogue_cd_ocr.json")
    a = ap.parse_args(argv)

    m = load_map(a.mapfile)
    lines_out: list[str] = []
    structured: list[dict[str, Any]] = []
    files = sorted(Path(a.textdir).glob("*.json"))
    total = known = 0
    for p in files:
        d = json.loads(p.read_text(encoding="utf-8"))
        fileobj = {"file": p.stem, "entries": []}
        for e in d["entries"]:
            ent = {"file": p.stem, "index": e["index"], "lines": []}
            lines_out.append(f"== {p.stem} / {e['index']} ==")
            for ln in e["lines"]:
                speaker = ln.get("speaker")
                text_parts = []
                for g in ln["glyphs"]:
                    total += 1
                    ch = m.get(str(g))
                    if ch:
                        known += 1
                        text_parts.append(ch)
                    else:
                        text_parts.append(f"〈{g}〉")
                text = "".join(text_parts)
                prefix = f"[{speaker}] " if speaker is not None else ""
                lines_out.append(prefix + text)
                ent["lines"].append({"speaker": speaker, "text": text, "glyphs": ln["glyphs"]})
            fileobj["entries"].append(ent)
        structured.append(fileobj)
    Path(a.out).write_text("\n".join(lines_out) + "\n", encoding="utf-8")
    Path(a.jsonout).write_text(json.dumps(structured, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {a.out} and {a.jsonout}: {known}/{total} glyphs mapped "
          f"({100.0 * known / total if total else 0:.1f}%)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
