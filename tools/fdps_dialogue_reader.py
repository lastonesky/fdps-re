#!/usr/bin/env python3
"""fdps_dialogue_reader.py - 生成可直接阅读/搜索的全对白网页。

输入是 fdps_dialogue_export.py 的 JSON，字形映射已 100% 完成。

用法：
  python3 tools/fdps_dialogue_reader.py \
      --json analysis/dialogue_final3.json \
      --out analysis/dialogue_final.html
"""
from __future__ import annotations

import argparse
import json
from collections import Counter
from pathlib import Path

HTML = r"""<!doctype html>
<meta charset="utf-8">
<title>炎龙骑士团外传 — 全对白（CD 简体字体映射）</title>
<style>
body{font:14px/1.5 sans-serif;background:#111;color:#ddd;margin:12px}
.bar{position:sticky;top:0;background:#111;padding:8px 0;z-index:2;border-bottom:1px solid #444}
input,select{background:#222;color:#eee;border:1px solid #555;padding:5px;margin-right:6px}
input{width:240px}
.file{margin-top:18px;border-bottom:1px solid #444;padding-bottom:3px;color:#6cf;font-weight:bold}
.entry{margin:8px 0 12px 0;padding-left:10px;border-left:2px solid #333}
.no{color:#777;font:11px monospace;margin-right:8px}
.speaker{display:inline-block;min-width:44px;color:#fc6;font:12px monospace}
.line{margin:2px 0}
mark{background:#650;color:#fff}
.hint{color:#8a8;font-size:12px}
</style>
<div class="bar">
  <input id="q" placeholder="搜索对白 / 文件 / 条目号">
  <select id="spk"><option value="">全部说话人</option></select>
  <span id="stat" class="hint"></span>
</div>
<div id="root"></div>
<script>
const DATA=__DATA__;
const NAMES=__NAMES__;
const root=document.getElementById('root');
const spk=document.getElementById('spk');
const speakers=new Set();
DATA.forEach(f=>f.entries.forEach(e=>e.lines.forEach(l=>{if(l.speaker!==null) speakers.add(l.speaker);})));
[...speakers].sort((a,b)=>a-b).forEach(s=>{const o=document.createElement('option');o.value=s;o.textContent=(NAMES[s]||('说话人 '+s));spk.appendChild(o);});
function esc(s){return s.replace(/[&<>]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;'}[c]));}
function render(){
  const q=document.getElementById('q').value.toLowerCase();
  const sf=spk.value;
  root.innerHTML='';let shown=0,total=0;
  for(const f of DATA){
    let fh='';
    for(const e of f.entries){
      const lines=[];
      for(const l of e.lines){
        total++;
        if(sf!=='' && String(l.speaker)!==sf) continue;
        const hay=(f.file+' '+(e.index)+' '+(l.speaker===null?'':l.speaker)+' '+l.text).toLowerCase();
        if(q && !hay.includes(q)) continue;
        let text=esc(l.text);
        if(q){const re=new RegExp(q.replace(/[.*+?^${}()|[\]\\]/g,'\\$&'),'ig');text=text.replace(re,m=>'<mark>'+m+'</mark>');}
        const sp=(l.speaker===null)?'':('<span class="speaker">'+(NAMES[l.speaker]||('['+l.speaker+']'))+'</span>');
        lines.push('<div class="line">'+sp+text+'</div>');
      }
      if(!lines.length) continue;
      shown++;
      fh+='<div class="entry"><span class="no">'+f.file+' / '+e.index+'</span>'+lines.join('')+'</div>';
    }
    if(fh) root.insertAdjacentHTML('beforeend','<div class="file">'+esc(f.file)+'</div>'+fh);
  }
  document.getElementById('stat').textContent=shown+' 条显示 / '+total+' 条总行数';
}
document.getElementById('q').oninput=render;
spk.onchange=render;
render();
</script>
"""


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--json", default="/home/ted/Games/FDPS/fdps-re/analysis/dialogue_final4.json")
    ap.add_argument("--map", dest="mapfile",
                    default="/home/ted/Games/FDPS/fdps-re/analysis/character_face_auto.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/dialogue_final.html")
    a = ap.parse_args()
    data = json.loads(Path(a.json).read_text(encoding="utf-8"))
    name_map: dict[str, str] = {}
    if Path(a.mapfile).is_file():
        name_map = json.loads(Path(a.mapfile).read_text(encoding="utf-8")).get("speakers", {})
    speakers = Counter()
    entries = 0
    for f in data:
        for e in f["entries"]:
            entries += 1
            for ln in e["lines"]:
                if ln.get("speaker") is not None:
                    speakers[ln["speaker"]] += 1
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(HTML.replace("__DATA__", json.dumps(data, ensure_ascii=False))
                   .replace("__NAMES__", json.dumps(name_map, ensure_ascii=False)), encoding="utf-8")
    print(f"wrote {out}: {len(data)} files, {entries} entries, "
          f"{len(speakers)} speaker ids")


if __name__ == "__main__":
    main()
