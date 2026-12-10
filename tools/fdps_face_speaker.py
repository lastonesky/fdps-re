#!/usr/bin/env python3
"""fdps_face_speaker.py - 生成“说话人 ↔ FACE.CEL 头像帧”对照编辑器。

左栏是对白里出现的 68 个 speaker id 及样例台词，右栏是 FACE.CEL 的 160 张头像。
为每个 speaker 填头像帧号，自动存 localStorage，可导出 JSON。

用法：
  python3 tools/fdps_face_speaker.py
"""
from __future__ import annotations

import argparse
import base64
import json
from pathlib import Path

HTML = r"""<!doctype html>
<meta charset="utf-8">
<title>FDPS 说话人 ↔ 头像帧对照</title>
<style>
body{font:13px sans-serif;background:#111;color:#ddd;margin:10px}
.bar{position:sticky;top:0;background:#111;padding:6px 0;z-index:2;border-bottom:1px solid #444}
button{background:#333;color:#eee;border:1px solid #666;padding:4px 8px;margin-right:5px;cursor:pointer}
input{background:#222;color:#fff;border:1px solid #555;width:52px;text-align:center}
#cols{display:grid;grid-template-columns:1fr 1fr;gap:12px}
#speakers,#faces{max-height:78vh;overflow:auto;border:1px solid #333;padding:6px}
.row{padding:3px 0;border-bottom:1px solid #222}
.sid{display:inline-block;width:42px;color:#fc6;font:12px monospace}
.smp{color:#999}
.face{display:inline-block;width:132px;text-align:center;margin:2px;background:#1b1b1b;border:1px solid #333}
.face canvas{display:block;width:125px;height:100px;image-rendering:pixelated}
.fi{font:10px monospace;color:#888}
#stat{color:#8a8;font-size:12px}
</style>
<div class="bar">
  <button id="download">下载映射 JSON</button>
  <span id="stat"></span>
</div>
<div id="cols">
  <div><h3>说话人（填头像帧号）</h3><div id="speakers"></div></div>
  <div><h3>FACE.CEL 头像帧</h3><div id="faces"></div></div>
</div>
<script>
const SHEET_B64="__SHEET__";
const SPEAKERS=__SPEAKERS__;
const KEY='fdps_speaker_face_v1';
const COLS=16, FW=125, FH=100, N=160;
const img=new Image(); img.src='data:image/png;base64,'+SHEET_B64;
let MAP={}; try{MAP=JSON.parse(localStorage.getItem(KEY)||'{}');}catch(e){MAP={};}
function save(){localStorage.setItem(KEY,JSON.stringify(MAP));updateStat();}
function updateStat(){const n=Object.values(MAP).filter(x=>x!==''&&x!=null).length;
 document.getElementById('stat').textContent=n+'/'+SPEAKERS.length+' 个说话人已指定头像';}
const sp=document.getElementById('speakers');
for(const s of SPEAKERS){
  const d=document.createElement('div');d.className='row';
  const id=document.createElement('span');id.className='sid';id.textContent='['+s.speaker+']';
  const inp=document.createElement('input');inp.type='number';inp.min=0;inp.max=159;
  inp.value=(s.speaker in MAP)?MAP[s.speaker]:'';
  inp.oninput=()=>{MAP[s.speaker]=inp.value===''?'':parseInt(inp.value);save();};
  const sm=document.createElement('span');sm.className='smp';sm.textContent=' '+s.samples.join(' / ')+' ('+s.lines+'行)';
  d.appendChild(id);d.appendChild(inp);d.appendChild(sm);sp.appendChild(d);
}
const fc=document.getElementById('faces');
img.onload=()=>{
  for(let i=0;i<N;i++){
    const d=document.createElement('div');d.className='face';
    const c=document.createElement('canvas');c.width=FW;c.height=FH;
    const ctx=c.getContext('2d');
    ctx.drawImage(img,(i%COLS)*FW,Math.floor(i/COLS)*FH,FW,FH,0,0,FW,FH);
    const l=document.createElement('div');l.className='fi';l.textContent=i;
    d.appendChild(c);d.appendChild(l);fc.appendChild(d);
  }
};
document.getElementById('download').onclick=()=>{
  save();
  const blob=new Blob([JSON.stringify(MAP,null,2)],{type:'application/json'});
  const a=document.createElement('a');a.href=URL.createObjectURL(blob);
  a.download='speaker_face_map.json';a.click();
};
updateStat();
</script>
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--sheet", default="/home/ted/Games/FDPS/fdps-re/analysis/cel_png/FACE_sheet.png")
    ap.add_argument("--speakers", default="/home/ted/Games/FDPS/fdps-re/analysis/speaker_summary.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/face_speaker_map.html")
    a = ap.parse_args()

    sheet = base64.b64encode(Path(a.sheet).read_bytes()).decode("ascii")
    speakers = json.loads(Path(a.speakers).read_text(encoding="utf-8"))
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(HTML.replace("__SHEET__", sheet).replace("__SPEAKERS__", json.dumps(speakers, ensure_ascii=False)),
                   encoding="utf-8")
    print(f"wrote {out} ({len(speakers)} speakers, 160 faces)")


if __name__ == "__main__":
    main()
