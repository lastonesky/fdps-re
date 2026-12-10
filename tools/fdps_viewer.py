#!/usr/bin/env python3
"""fdps_viewer.py - 生成自包含的 HTML 字形/对白查看器。

没有现成的 Unicode 映射，所以查看器把 TXT 里的 u16 字形索引直接渲染成
FDETXT.FON 的 16x16 点阵；用户可以肉眼认字，再逐步建立 glyphs.json。

用法：
  python3 tools/fdps_viewer.py \
      --fon extracted/FDETXT.FON \
      --txtdir analysis/text \
      --out analysis/fdps_text_viewer.html
"""
from __future__ import annotations

import argparse
import base64
import json
from pathlib import Path

HTML = r"""<!doctype html>
<meta charset="utf-8">
<title>FDPS 字形 / 对白查看器</title>
<style>
body{font:13px sans-serif;background:#111;color:#ddd;margin:12px}
h1{font-size:18px} h2{font-size:15px;margin-top:24px;border-bottom:1px solid #444;padding-bottom:4px}
.bar{position:sticky;top:0;background:#111;padding:8px 0;z-index:2}
button{background:#333;color:#eee;border:1px solid #666;padding:4px 8px;margin-right:6px;cursor:pointer}
#grid{display:grid;grid-template-columns:repeat(32,auto);gap:2px}
.cell{width:74px;text-align:center;font:10px monospace;color:#888}
.cell canvas{display:block;margin:0 auto;background:#000;border:1px solid #333}
.entry{margin:2px 0;padding:3px 4px;border-bottom:1px solid #222;white-space:nowrap;overflow:auto}
.entry .no{display:inline-block;width:58px;color:#666;font:11px monospace;vertical-align:top}
.spk{display:inline-block;color:#6cf;font:11px monospace;margin-right:6px;width:34px}
.line{display:block;height:20px}
.line canvas{display:inline-block;vertical-align:middle;margin-right:1px;background:#000}
.small canvas{width:8px;height:8px;image-rendering:pixelated}
.big canvas{width:16px;height:16px;image-rendering:pixelated}
</style>
<div class="bar">
  <h1>炎龙骑士团外传 — 字形 / 对白查看器</h1>
  <label>字形大小 <select id="size"><option value="1">小</option><option value="2" selected>大</option></select></label>
  <button id="toggleGrid">隐藏字形总表</button>
  <span id="stat"></span>
</div>
<div id="grid"></div>
<div id="texts"></div>
<script>
const FON_B64 = __FON__;
const TEXTS = __TEXTS__;
const raw = atob(FON_B64);
const fon = new Uint8Array(raw.length);
for (let i=0;i<raw.length;i++) fon[i]=raw.charCodeAt(i);

function drawGlyph(canvas, idx, scale=1){
  const ctx=canvas.getContext('2d');
  canvas.width=16*scale; canvas.height=16*scale;
  ctx.fillStyle='#000'; ctx.fillRect(0,0,canvas.width,canvas.height);
  if(idx*32+32>fon.length) return;
  ctx.fillStyle='#fff';
  for(let y=0;y<16;y++){
    const bits=(fon[idx*32+y*2]<<8)|fon[idx*32+y*2+1];
    for(let x=0;x<16;x++) if(bits & (1<<(15-x))) ctx.fillRect(x*scale,y*scale,scale,scale);
  }
}
const grid=document.getElementById('grid');
for(let i=0;i<fon.length/32;i++){
  const d=document.createElement('div'); d.className='cell';
  const c=document.createElement('canvas'); drawGlyph(c,i,2); c.title='glyph '+i;
  const s=document.createElement('div'); s.textContent=i;
  d.appendChild(c); d.appendChild(s); grid.appendChild(d);
}
const box=document.getElementById('texts');
let total=0;
for(const t of TEXTS){
  const h=document.createElement('h2'); h.textContent=t.name+' ('+t.entries.length+' 条)'; box.appendChild(h);
  for(const e of t.entries){
    total++;
    const row=document.createElement('div'); row.className='entry';
    const no=document.createElement('span'); no.className='no'; no.textContent=e.index; row.appendChild(no);
    const body=document.createElement('span');
    for(const line of e.lines){
      const ld=document.createElement('div'); ld.className='line';
      if(line.speaker!==null && line.speaker!==undefined){
        const sp=document.createElement('span'); sp.className='spk'; sp.textContent='['+line.speaker+']'; ld.appendChild(sp);
      }
      for(const g of line.glyphs){
        const c=document.createElement('canvas'); drawGlyph(c,g,2); c.title='glyph '+g; ld.appendChild(c);
      }
      body.appendChild(ld);
    }
    row.appendChild(body); box.appendChild(row);
  }
}
document.getElementById('stat').textContent = (fon.length/32)+' glyphs, '+total+' entries';
document.getElementById('size').onchange=(ev)=>{
  const big=ev.target.value==='2';
  document.querySelectorAll('.entry').forEach(e=>e.classList.toggle('big',big));
  document.querySelectorAll('.entry').forEach(e=>e.classList.toggle('small',!big));
};
document.getElementById('toggleGrid').onclick=()=>{
  grid.style.display = (grid.style.display==='none')?'grid':'none';
};
</script>
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--fon", default="/home/ted/Games/FDPS/fdps-re/extracted/FDETXT.CD.FON")
    ap.add_argument("--txtdir", default="/home/ted/Games/FDPS/fdps-re/analysis/text")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/fdps_text_viewer.html")
    a = ap.parse_args()

    fon_b64 = base64.b64encode(Path(a.fon).read_bytes()).decode("ascii")
    texts = []
    for p in sorted(Path(a.txtdir).glob("*.json")):
        d = json.loads(p.read_text(encoding="utf-8"))
        texts.append({
            "name": p.stem,
            "entries": [
                {"index": e["index"], "lines": e["lines"]}
                for e in d.get("entries", [])
            ],
        })
    html = HTML.replace("__FON__", json.dumps(fon_b64)).replace("__TEXTS__", json.dumps(texts, ensure_ascii=False))
    Path(a.out).write_text(html, encoding="utf-8")
    print(f"wrote {a.out} ({len(texts)} files, {sum(len(t['entries']) for t in texts)} entries)")


if __name__ == "__main__":
    main()
