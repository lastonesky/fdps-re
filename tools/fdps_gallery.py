#!/usr/bin/env python3
"""fdps_gallery.py - 生成本地资源浏览页，汇总 SAF/CEL 预览与文字查看器。"""
from __future__ import annotations

import argparse
import html
from pathlib import Path

HTML = """<!doctype html>
<meta charset="utf-8">
<title>FDPS 资源浏览</title>
<style>
body{font:13px sans-serif;background:#111;color:#ddd;margin:12px}
h1{font-size:18px} h2{font-size:15px;margin-top:22px;border-bottom:1px solid #444;padding-bottom:4px}
a{color:#6cf} .grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(180px,1fr));gap:8px}
.card{background:#1b1b1b;border:1px solid #333;padding:5px;text-align:center}
.card img{max-width:100%;height:120px;object-fit:contain;background:#000;image-rendering:pixelated}
.card div{font:11px monospace;color:#aaa;margin-top:3px;overflow:hidden;text-overflow:ellipsis}
</style>
<h1>炎龙骑士团外传 — 资源浏览</h1>
<p>
  <a href="fdps_text_viewer.html">对白 / 字形查看器</a> ·
  <a href="font_diff_viewer.html">本地 vs CD 字形对照</a> ·
  <a href="fdps_glyph_editor_last3.html">最后 3 个字形（已完成）</a> ·
  <a href="dialogue_final.html">全对白阅读器（可搜索）</a> ·
  <a href="character_face_map.html">角色名↔头像（新）</a> ·
  <a href="palette_compare.html">调色板对照</a> ·
  <a href="sav_layout.json">存档布局</a> ·
  <a href="fdps_font_atlas.png">字形总图（CD）</a> ·
  <a href="cd/chapter_tracks.json">章节→CD 音轨表</a> ·
  <a href="cd/audio_index.json">音轨索引</a>
</p>
__SECTIONS__
"""


def section(title: str, folder: Path, web: str) -> str:
    files = sorted([p for p in folder.glob("*.png")], key=lambda x: x.name.lower()) if folder.is_dir() else []
    if not files:
        return ""
    cards = []
    for p in files:
        src = html.escape(f"{web}/{p.name}")
        name = html.escape(p.name)
        cards.append(f'<div class="card"><a href="{src}"><img src="{src}" loading="lazy"></a>'
                     f'<div>{name}</div></div>')
    return f"<h2>{html.escape(title)} ({len(files)})</h2><div class='grid'>" + "".join(cards) + "</div>"


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--root", default="/home/ted/Games/FDPS/fdps-re/analysis")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/resource_gallery.html")
    a = ap.parse_args()
    root = Path(a.root)
    sections = [
        section("CEL 预览", root / "cel_preview", "cel_preview"),
        section("SAF 序列预览", root / "saf_preview", "saf_preview"),
        section("CEL 精灵表", root / "cel_png", "cel_png"),
        section("SAF 精灵表", root / "saf_png", "saf_png"),
    ]
    Path(a.out).write_text(HTML.replace("__SECTIONS__", "\n".join(sections)), encoding="utf-8")
    print(f"wrote {a.out}")


if __name__ == "__main__":
    main()
