#!/usr/bin/env python3
"""fdps_glyph_editor.py - 分页 + 自动保存的字形映射编辑器。

每次输入立刻写入浏览器 localStorage，不会因页面卡死/误关而丢失。
点“下载映射 JSON”直接保存文件，不依赖长时间停留。

用法：
  python3 tools/fdps_glyph_editor.py
"""
from __future__ import annotations

import argparse
import base64
import json
from pathlib import Path

HTML = r"""<!doctype html>
<meta charset="utf-8">
<title>FDPS 字形映射编辑器</title>
<style>
body{font:13px sans-serif;background:#111;color:#ddd;margin:10px}
.bar{position:sticky;top:0;background:#111;padding:6px 0;z-index:2;border-bottom:1px solid #444}
button{background:#333;color:#eee;border:1px solid #666;padding:4px 8px;margin-right:5px;cursor:pointer}
button:disabled{opacity:.4;cursor:default}
input[type=text]{width:34px;background:#222;color:#fff;border:1px solid #555;text-align:center;font-size:15px}
#filter{background:#222;color:#fff;border:1px solid #555;padding:4px;width:150px}
select{background:#222;color:#fff;border:1px solid #555;padding:4px}
.cell{display:inline-block;width:84px;text-align:center;background:#1b1b1b;border:1px solid #333;margin:2px;padding:3px;vertical-align:top}
.cell canvas{background:#000;image-rendering:pixelated;vertical-align:middle}
.idx{font:10px monospace;color:#888;display:block}
.conf{font:9px monospace;color:#587}
#grid{min-height:200px}
.hint{color:#8a8;font-size:12px;margin-left:8px}
</style>
<div class="bar">
  <button id="prev">上一页</button><button id="next">下一页</button>
  <select id="sort">
    <option value="conf">低置信度优先</option>
    <option value="index">按索引</option>
    <option value="empty">未映射优先</option>
  </select>
  <input id="filter" placeholder="过滤索引/字符">
  <button id="download">下载映射 JSON</button>
  <span id="stat" class="hint"></span>
</div>
<div id="grid"></div>
<script>
const FON_B64="__FON__";
const OCR=__OCR__;
const KEY='__KEY__';
const PAGE=80;
const raw=atob(FON_B64), fon=new Uint8Array(raw.length);
for(let i=0;i<raw.length;i++) fon[i]=raw.charCodeAt(i);
let MAP={};
try{MAP=JSON.parse(localStorage.getItem(KEY)||'{}');}catch(e){MAP={};}
for(const e of OCR){
  const g=e.glyph;
  if(!(g in MAP) && e.prefill) MAP[g]=e.prefill;
}
let page=0, list=[];
function save(){localStorage.setItem(KEY,JSON.stringify(MAP));}
function draw(c,idx){
  const s=2,ctx=c.getContext('2d');c.width=16*s;c.height=16*s;
  ctx.fillStyle='#000';ctx.fillRect(0,0,c.width,c.height);ctx.fillStyle='#fff';
  for(let y=0;y<16;y++){
    const bits=(fon[idx*32+y*2]<<8)|fon[idx*32+y*2+1];
    for(let x=0;x<16;x++) if(bits&(1<<(15-x))) ctx.fillRect(x*s,y*s,s,s);
  }
}
function rebuild(){
  const q=document.getElementById('filter').value.toLowerCase();
  const mode=document.getElementById('sort').value;
  list=OCR.filter(e=>!q || String(e.glyph).includes(q) || (e.text||'').includes(q));
  if(mode==='index') list.sort((a,b)=>a.glyph-b.glyph);
  else if(mode==='conf') list.sort((a,b)=>(a.conf||0)-(b.conf||0));
  else list.sort((a,b)=>(MAP[a.glyph]?1:0)-(MAP[b.glyph]?1:0) || a.glyph-b.glyph);
  page=0; render();
}
function render(){
  const grid=document.getElementById('grid'); grid.innerHTML='';
  const start=page*PAGE, end=Math.min(start+PAGE,list.length);
  for(let k=start;k<end;k++){
    const e=list[k], d=document.createElement('div'); d.className='cell';
    const c=document.createElement('canvas'); draw(c,e.glyph);
    const inp=document.createElement('input'); inp.type='text'; inp.maxLength=1;
    inp.value=MAP[e.glyph]||''; inp.dataset.glyph=e.glyph;
    inp.oninput=()=>{MAP[e.glyph]=inp.value.trim(); save(); updateStat();};
    const idx=document.createElement('span'); idx.className='idx'; idx.textContent=e.glyph;
    const cf=document.createElement('span'); cf.className='conf';
    cf.textContent=' c'+e.conf+(e.votes?' v'+e.votes:'');
    d.appendChild(c);d.appendChild(document.createElement('br'));d.appendChild(inp);
    d.appendChild(idx);d.appendChild(cf);grid.appendChild(d);
  }
  document.getElementById('prev').disabled=page===0;
  document.getElementById('next').disabled=end>=list.length;
  updateStat();
}
function updateStat(){
  const n=Object.values(MAP).filter(x=>x).length;
  document.getElementById('stat').textContent=
    '已映射 '+n+'/'+OCR.length+'  |  第 '+(page+1)+'/'+Math.ceil(list.length/PAGE)+' 页（每页自动保存）';
}
function download(){
  save();
  const blob=new Blob([JSON.stringify(MAP,null,2)],{type:'application/json'});
  const a=document.createElement('a');a.href=URL.createObjectURL(blob);
  a.download='glyph_map_cd_user.json';a.click();
}
document.getElementById('prev').onclick=()=>{if(page>0){page--;render();}};
document.getElementById('next').onclick=()=>{if((page+1)*PAGE<list.length){page++;render();}};
document.getElementById('download').onclick=download;
document.getElementById('filter').oninput=rebuild;
document.getElementById('sort').onchange=rebuild;
rebuild();
</script>
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--fon", default="/home/ted/Games/FDPS/fdps-re/extracted/FDETXT.CD.FON")
    ap.add_argument("--ocr", default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_cd_ocr.json")
    ap.add_argument("--map", dest="mapfile",
                    default="/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_cd_strict.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/fdps_glyph_editor.html")
    ap.add_argument("--only-remaining", action="store_true",
                    help="只显示尚未映射的字形（配合 --map 作为基线）")
    a = ap.parse_args()

    fon = base64.b64encode(Path(a.fon).read_bytes()).decode("ascii")
    ocr = json.loads(Path(a.ocr).read_text(encoding="utf-8"))["entries"]
    context_path = Path("/home/ted/Games/FDPS/fdps-re/analysis/glyph_map_context.json")
    votes = {}
    if context_path.is_file():
        for e in json.loads(context_path.read_text(encoding="utf-8"))["entries"]:
            votes[e["glyph"]] = e.get("votes", 0)
    seed = {}
    if Path(a.mapfile).is_file():
        seed = {str(k): v for k, v in json.loads(Path(a.mapfile).read_text(encoding="utf-8")).items()}
    if a.only_remaining:
        ocr = [e for e in ocr if str(e["glyph"]) not in seed]
        key = "fdps_glyph_map_remaining_v1"
    else:
        key = "fdps_glyph_map_v2"
    for e in ocr:
        g = e["glyph"]
        if str(g) in seed:
            e["prefill"] = seed[str(g)]
        if g in votes:
            e["votes"] = votes[g]
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(HTML.replace("__FON__", fon).replace("__OCR__", json.dumps(ocr, ensure_ascii=False))
                   .replace("__KEY__", key), encoding="utf-8")
    print(f"wrote {out}: {len(ocr)} glyphs, paginated 80/page, localStorage autosave")


if __name__ == "__main__":
    main()
