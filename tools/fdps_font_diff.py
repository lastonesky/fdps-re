#!/usr/bin/env python3
"""fdps_font_diff.py - 对比本地改版与 CD 原版 FDETXT.FON。

生成：
  analysis/font_diff.json       每个字形的差异列表
  analysis/font_diff_viewer.html 两栏点阵对照（本地 vs CD）

用法：
  python3 tools/fdps_font_diff.py \
      --local extracted/FDETXT.FON \
      --cd analysis/cd/font/FDETXT.FON \
      --out analysis/font_diff_viewer.html
"""
from __future__ import annotations

import argparse
import base64
import json
from pathlib import Path

HTML = r"""<!doctype html>
<meta charset="utf-8">
<title>FDPS 字形对照：本地 vs CD</title>
<style>
body{font:13px sans-serif;background:#111;color:#ddd;margin:12px}
.bar{position:sticky;top:0;background:#111;padding:6px 0;z-index:2}
.cell{display:inline-block;width:86px;text-align:center;margin:2px;background:#1b1b1b;border:1px solid #333;padding:3px}
.cell canvas{background:#000;image-rendering:pixelated;vertical-align:middle}
.idx{font:10px monospace;color:#888;display:block}
h1{font-size:17px}
</style>
<div class="bar"><h1>本地改版（左） vs CD 原版（右） — 共 __N__ 个不同字形</h1></div>
<div id="grid"></div>
<script>
const A=atob("__A__"), B=atob("__B__");
const fa=new Uint8Array(A.length), fb=new Uint8Array(B.length);
for(let i=0;i<A.length;i++){fa[i]=A.charCodeAt(i);fb[i]=B.charCodeAt(i);}
const DIFF=__DIFF__;
function draw(canvas, fon, idx){
  const s=2, ctx=canvas.getContext('2d'); canvas.width=16*s; canvas.height=16*s;
  ctx.fillStyle='#000'; ctx.fillRect(0,0,canvas.width,canvas.height); ctx.fillStyle='#fff';
  for(let y=0;y<16;y++){
    const bits=(fon[idx*32+y*2]<<8)|fon[idx*32+y*2+1];
    for(let x=0;x<16;x++) if(bits&(1<<(15-x))) ctx.fillRect(x*s,y*s,s,s);
  }
}
const grid=document.getElementById('grid');
for(const i of DIFF){
  const d=document.createElement('div'); d.className='cell';
  const c1=document.createElement('canvas'); draw(c1,fa,i);
  const c2=document.createElement('canvas'); draw(c2,fb,i);
  d.appendChild(c1); d.appendChild(document.createTextNode(' | ')); d.appendChild(c2);
  const s=document.createElement('span'); s.className='idx'; s.textContent=i; d.appendChild(s);
  grid.appendChild(d);
}
</script>
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--local", default="/home/ted/Games/FDPS/fdps-re/extracted/FDETXT.FON")
    ap.add_argument("--cd", default="/home/ted/Games/FDPS/fdps-re/analysis/cd/font/FDETXT.FON")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/font_diff_viewer.html")
    a = ap.parse_args()

    fa = Path(a.local).read_bytes()
    fb = Path(a.cd).read_bytes()
    if len(fa) != len(fb) or len(fa) % 32:
        raise SystemExit(f"font sizes mismatch: {len(fa)} vs {len(fb)}")
    diff = []
    for g in range(len(fa) // 32):
        if fa[g * 32:(g + 1) * 32] != fb[g * 32:(g + 1) * 32]:
            diff.append(g)
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    js = (HTML.replace("__N__", str(len(diff)))
          .replace("__A__", base64.b64encode(fa).decode("ascii"))
          .replace("__B__", base64.b64encode(fb).decode("ascii"))
          .replace("__DIFF__", json.dumps(diff)))
    out.write_text(js, encoding="utf-8")
    j = out.with_suffix(".json")
    j.write_text(json.dumps({"local": a.local, "cd": a.cd, "glyph_count": len(fa) // 32,
                             "differing": diff}, indent=2), encoding="utf-8")
    print(f"wrote {out} ({len(diff)} differing glyphs); {j}")


if __name__ == "__main__":
    main()
