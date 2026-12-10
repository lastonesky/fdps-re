#!/usr/bin/env python3
"""fdps_face_character.py - 角色名↔头像编辑器（支持一个角色多张头像）。

左栏：speaker id → 角色名（用对白样例辅助）
右栏：FACE.CEL 帧号 → 角色名（转职/不同表情可填同一个名字）
两栏输入都自动存 localStorage，导出一个 JSON：
  {"speakers": {...}, "faces": {...}}

用法：
  python3 tools/fdps_face_character.py
"""
from __future__ import annotations

import argparse
import base64
import json
from pathlib import Path

HTML = r"""<!doctype html>
<meta charset="utf-8">
<title>FDPS 角色名 ↔ 头像</title>
<style>
body{font:13px sans-serif;background:#111;color:#ddd;margin:10px}
.bar{position:sticky;top:0;background:#111;padding:6px 0;z-index:2;border-bottom:1px solid #444}
button{background:#333;color:#eee;border:1px solid #666;padding:4px 8px;margin-right:5px;cursor:pointer}
input{background:#222;color:#fff;border:1px solid #555;padding:2px 4px}
#cols{display:grid;grid-template-columns:1fr 1fr;gap:12px}
#speakers,#faces{max-height:78vh;overflow:auto;border:1px solid #333;padding:6px}
.row{padding:3px 0;border-bottom:1px solid #222}
.sid{display:inline-block;width:42px;color:#fc6;font:12px monospace}
.smp{color:#999}
.face{display:inline-block;width:132px;text-align:center;margin:2px;background:#1b1b1b;border:1px solid #333}
.face canvas{display:block;width:125px;height:100px;image-rendering:pixelated}
.face input{width:96px;margin-top:2px}
.fi{font:10px monospace;color:#888}
#stat{color:#8a8;font-size:12px}
</style>
<div class="bar">
  <button id="download">下载角色映射 JSON</button>
  <select id="pal">
    <option value="FDE">FDE.PAL</option>
    <option value="CHAPTER">CHAPTER.PAL</option>
    <option value="DYNASTY">DYNASTY.PAL</option>
    <option value="FIGHT">FIGHT.PAL</option>
    <option value="STBOARD">STBOARD.PAL</option>
  </select>
  <label><input type="checkbox" id="ext"> 显示扩展候选（反派/NPC）</label>
  <span id="stat"></span>
</div>
<div id="cols">
  <div><h3>说话人 → 角色名</h3><div id="speakers"></div></div>
  <div><h3>FACE.CEL 头像 → 角色名（可多张同名）</h3><div id="faces"></div></div>
</div>
<datalist id="names"></datalist>
<script>
const SHEETS=__SHEETS__;
const CONFIRMED=__CONFIRMED__;
const EXTENDED=__EXTENDED__;
const SPEAKERS=__SPEAKERS__;
const SEED=__SEED__;
const BASE=__BASE__;
const KEY='fdps_char_map_v1';
const COLS=16, FW=125, FH=100, N=160;
const img=new Image(); img.src='data:image/png;base64,'+SHEETS.FDE;
let MAP={speakers:{},faces:{}};
try{const x=JSON.parse(localStorage.getItem(KEY)||'null');if(x&&x.speakers&&x.faces)MAP=x;}catch(e){}
for(const k in BASE.speakers){if(!(k in MAP.speakers))MAP.speakers[k]=BASE.speakers[k];}
for(const k in BASE.faces){if(!(k in MAP.faces))MAP.faces[k]=BASE.faces[k];}
for(const s of SPEAKERS){if(!(s.speaker in MAP.speakers) && SEED[s.speaker]) MAP.speakers[s.speaker]=SEED[s.speaker];}
function save(){localStorage.setItem(KEY,JSON.stringify(MAP));updateStat();syncNames();}
function updateStat(){
  const a=Object.values(MAP.speakers).filter(x=>x).length,b=Object.values(MAP.faces).filter(x=>x).length;
  document.getElementById('stat').textContent='speaker '+a+'/'+SPEAKERS.length+' | 头像 '+b+'/'+N;
}
function makeInput(map,key,datalist){
  const inp=document.createElement('input');inp.type='text';inp.maxLength=12;
  inp.value=map[key]||'';inp.setAttribute('list','names');
  inp.oninput=()=>{map[key]=inp.value.trim();save();};return inp;
}
function syncNames(){
  const s=new Set();
  Object.values(MAP.speakers).forEach(x=>x&&s.add(x));
  Object.values(MAP.faces).forEach(x=>x&&s.add(x));
  CONFIRMED.forEach(n=>s.add(n));
  if(document.getElementById('ext').checked) EXTENDED.forEach(n=>s.add(n));
  const dl=document.getElementById('names');dl.innerHTML='';
  [...s].sort().forEach(n=>{const o=document.createElement('option');o.value=n;dl.appendChild(o);});
}
const sp=document.getElementById('speakers');
for(const s of SPEAKERS){
  const d=document.createElement('div');d.className='row';
  const id=document.createElement('span');id.className='sid';id.textContent='['+s.speaker+']';
  const inp=makeInput(MAP.speakers,s.speaker);
  const sm=document.createElement('span');sm.className='smp';sm.textContent=' '+s.samples.join(' / ')+' ('+s.lines+'行)';
  d.appendChild(id);d.appendChild(inp);d.appendChild(sm);sp.appendChild(d);
}
const fc=document.getElementById('faces');
const canvases=[];
for(let i=0;i<N;i++){
  const d=document.createElement('div');d.className='face';
  const c=document.createElement('canvas');c.width=FW;c.height=FH;
  const inp=makeInput(MAP.faces,i);
  const l=document.createElement('div');l.className='fi';l.textContent=i;
  d.appendChild(c);d.appendChild(inp);d.appendChild(l);fc.appendChild(d);
  canvases.push(c);
}
function redraw(){
  for(let i=0;i<N;i++) canvases[i].getContext('2d')
    .drawImage(img,(i%COLS)*FW,Math.floor(i/COLS)*FH,FW,FH,0,0,FW,FH);
}
img.onload=redraw;
document.getElementById('pal').onchange=(ev)=>{
  img.src='data:image/png;base64,'+SHEETS[ev.target.value];
};
document.getElementById('ext').onchange=syncNames;
document.getElementById('download').onclick=()=>{
  save();
  const blob=new Blob([JSON.stringify(MAP,null,2)],{type:'application/json'});
  const a=document.createElement('a');a.href=URL.createObjectURL(blob);
  a.download='character_face_map.json';a.click();
};
updateStat();syncNames();
</script>
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--paldir", default="/home/ted/Games/FDPS/fdps-re/analysis/cel_png/palettes")
    ap.add_argument("--names", default="/home/ted/Games/FDPS/fdps-re/analysis/name_candidates.json")
    ap.add_argument("--speakers", default="/home/ted/Games/FDPS/fdps-re/analysis/speaker_summary.json")
    ap.add_argument("--seed", default="/home/ted/Games/FDPS/fdps-re/analysis/speaker_name_seed.json")
    ap.add_argument("--base", default="/home/ted/Games/FDPS/fdps-re/analysis/character_face_auto.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/character_face_map.html")
    a = ap.parse_args()

    sheets = {}
    for p in sorted(Path(a.paldir).glob("FACE_*.png")):
        sheets[p.stem.replace("FACE_", "")] = base64.b64encode(p.read_bytes()).decode("ascii")
    if "FDE" not in sheets:
        raise SystemExit(f"no FACE_FDE.png in {a.paldir}")
    names = json.loads(Path(a.names).read_text(encoding="utf-8"))
    confirmed = names.get("confirmed", [])
    extended = names.get("extended", [])
    speakers = json.loads(Path(a.speakers).read_text(encoding="utf-8"))
    seed = json.loads(Path(a.seed).read_text(encoding="utf-8"))
    seed = {k: v for k, v in seed.items() if v and "的" not in v and "了" not in v}
    base = {"speakers": {}, "faces": {}}
    if Path(a.base).is_file():
        base = json.loads(Path(a.base).read_text(encoding="utf-8"))
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(HTML.replace("__SHEETS__", json.dumps(sheets))
                   .replace("__CONFIRMED__", json.dumps(confirmed, ensure_ascii=False))
                   .replace("__EXTENDED__", json.dumps(extended, ensure_ascii=False))
                   .replace("__BASE__", json.dumps(base, ensure_ascii=False))
                   .replace("__SPEAKERS__", json.dumps(speakers, ensure_ascii=False))
                   .replace("__SEED__", json.dumps(seed, ensure_ascii=False)), encoding="utf-8")
    print(f"wrote {out}: {len(speakers)} speakers, {len(seed)} name seeds, 160 faces")


if __name__ == "__main__":
    main()
