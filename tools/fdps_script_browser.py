#!/usr/bin/env python3
"""fdps_script_browser.py - 生成带角色名与头像的完整对白剧本浏览器。

姓名来自 FDETXT00.TXT 的固定表（speaker+1），头像用 FACE.CEL 图集。
跳过 FDETXT00（本身是名字/道具表），其余 65 个 TXT 按章节组织。

用法：
  python3 tools/fdps_script_browser.py
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
from typing import Any

HTML = r"""<!doctype html><html lang="zh"><head><meta charset="utf-8">
<title>炎龙骑士团外传 - 完整剧本</title>
<style>
body{margin:0;background:#10131a;color:#dde3ee;font:14px/1.55 "Microsoft YaHei",sans-serif}
header{position:sticky;top:0;z-index:5;background:#171c27;padding:10px 16px;border-bottom:1px solid #2b3446}
h1{font-size:17px;margin:0 0 8px}
.controls{display:flex;gap:10px;flex-wrap:wrap;align-items:center}
input,select{background:#222a39;color:#e6ecf7;border:1px solid #3b465c;padding:6px 9px;border-radius:4px}
input{width:320px}
.hint{color:#8b97ad;font-size:12px}
.layout{display:flex;align-items:flex-start}
nav{width:190px;flex:0 0 190px;position:sticky;top:96px;max-height:calc(100vh - 110px);overflow:auto;
    background:#141924;border-right:1px solid #2b3446;padding:8px 0}
nav a{display:block;padding:3px 12px;color:#9fb0cb;text-decoration:none;font-size:12px}
nav a:hover,nav a.on{background:#23314a;color:#fff}
main{flex:1;padding:14px 20px;max-width:1100px}
.chapter{margin-bottom:26px;border-top:2px solid #2f4c7a;padding-top:8px}
.chapter h2{font-size:16px;color:#8fc0ff;margin:4px 0 10px}
.entry{background:#171d29;border-left:3px solid #39496a;margin:6px 0;padding:7px 11px;border-radius:3px}
.no{font-size:11px;color:#6f7d95;margin-right:8px}
.line{display:flex;gap:10px;align-items:flex-start;padding:3px 0}
.face{width:100px;height:80px;flex:0 0 100px;overflow:hidden;border:1px solid #354159;background:#0a0d14}
.face i{display:block;width:1600px;height:800px;background-image:url('../analysis/cel_png/FACE_sheet.png');
        background-repeat:no-repeat;transform-origin:0 0}
.bubble{flex:1}
.sp{font-weight:700;color:#ffd479}
.text{color:#e8edf6}
mark{background:#ffd447;color:#111;padding:0 1px}
</style></head><body>
<header><h1>炎龙骑士团外传 · 完整剧本</h1><div class="controls">
<input id="q" placeholder="搜索对白 / 说话人 / 章节">
<select id="chapter"><option value="">全部章节</option></select>
<select id="speaker"><option value="">全部说话人</option></select>
<span class="hint" id="stat"></span></div></header>
<div class="layout"><nav id="nav"></nav><main id="root"></main></div>
<script>
const DATA=__DATA__, NAMES=__NAMES__, FACES=__FACES__;
const nav=document.getElementById('nav'),root=document.getElementById('root');
const chapterSel=document.getElementById('chapter'),speakerSel=document.getElementById('speaker');
const spkSet=new Set();
DATA.forEach(c=>c.entries.forEach(e=>e.lines.forEach(l=>{if(l.speaker!==null)spkSet.add(l.speaker)})));
[...spkSet].sort((a,b)=>a-b).forEach(s=>{const o=document.createElement('option');o.value=s;
  o.textContent=NAMES[s]||('说话人 '+s);speakerSel.appendChild(o)});
DATA.forEach((c,i)=>{const o=document.createElement('option');o.value=i;o.textContent=c.file;chapterSel.appendChild(o);
  const a=document.createElement('a');a.href='#ch'+i;a.textContent=c.file+' · '+c.title;nav.appendChild(a)});
function esc(s){return s.replace(/[&<>]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;'}[c]))}
function faceHTML(sp){
  const f=FACES[String(sp)]; if(f===undefined||f<0) return '';
  const col=f%16,row=Math.floor(f/16);
  return '<div class="face"><i style="transform:scale(.8) translate(-'+(col*100)+'px,-'+(row*100)+'px)"></i></div>';
}
function render(){
  const q=document.getElementById('q').value.toLowerCase();
  const cf=chapterSel.value, sf=speakerSel.value;
  root.innerHTML='';let shown=0,total=0;
  DATA.forEach((c,ci)=>{
    if(cf!==''&&String(ci)!==cf)return;
    let h='';
    c.entries.forEach(e=>{
      const lines=[];
      e.lines.forEach(l=>{
        total++;
        if(sf!==''&&String(l.speaker)!==sf)return;
        const nm=l.speaker===null?'':(NAMES[l.speaker]||('['+l.speaker+']'));
        const hay=(c.file+' '+c.title+' '+(e.index)+' '+nm+' '+l.text).toLowerCase();
        if(q&&!hay.includes(q))return;
        let text=esc(l.text);
        if(q){const re=new RegExp(q.replace(/[.*+?^${}()|[\]\\]/g,'\\$&'),'ig');text=text.replace(re,m=>'<mark>'+m+'</mark>')}
        lines.push('<div class="line">'+(l.speaker===null?'':faceHTML(l.speaker))+
          '<div class="bubble">'+(l.speaker===null?'':'<span class="sp">'+esc(nm)+'</span><br>')+
          '<span class="text">'+text+'</span></div></div>');
      });
      if(!lines.length)return;
      shown++;
      h+='<div class="entry"><span class="no">#'+e.index+'</span>'+lines.join('')+'</div>';
    });
    if(h)root.insertAdjacentHTML('beforeend','<div class="chapter" id="ch'+ci+'"><h2>'+
      esc(c.file)+' · '+esc(c.title)+'</h2>'+h+'</div>');
  });
  document.getElementById('stat').textContent=shown+' 条显示 / '+total+' 条总行';
}
document.getElementById('q').oninput=render;chapterSel.onchange=render;speakerSel.onchange=render;render();
</script></body></html>
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dialogue", default="/home/ted/Games/FDPS/fdps-re/analysis/dialogue_final4.json")
    ap.add_argument("--names", default="/home/ted/Games/FDPS/fdps-re/analysis/character_face_auto.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/script_browser.html")
    a = ap.parse_args()

    data = json.loads(Path(a.dialogue).read_text(encoding="utf-8"))
    nm = json.loads(Path(a.names).read_text(encoding="utf-8"))
    chapters: list[dict[str, Any]] = []
    known = {str(k): v for k, v in nm.get("speakers", {}).items()}
    frame_of_name: dict[str, int] = {}
    for frame, name in nm.get("faces", {}).items():
        if name and name not in frame_of_name:
            frame_of_name[name] = int(frame)
    faces = {sid: frame_of_name[name] for sid, name in known.items() if name in frame_of_name}
    for f in data:
        if f["file"] == "FDETXT00":
            continue
        title = ""
        for e in f["entries"]:
            if e["lines"]:
                title = e["lines"][0]["text"].strip()
                break
        entries = [e for e in f["entries"] if any(ln.get("speaker") is not None for ln in e["lines"])]
        if entries:
            chapters.append({"file": f["file"], "title": title, "entries": entries})

    html = (HTML.replace("__DATA__", json.dumps(chapters, ensure_ascii=False))
            .replace("__NAMES__", json.dumps(known, ensure_ascii=False))
            .replace("__FACES__", json.dumps(faces, ensure_ascii=False)))
    p = Path(a.out)
    p.write_text(html, encoding="utf-8")
    print(f"wrote {p}: {len(chapters)} chapters, "
          f"{sum(len(c['entries']) for c in chapters)} dialogue blocks")


if __name__ == "__main__":
    main()
