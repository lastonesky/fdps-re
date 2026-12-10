#!/usr/bin/env python3
"""fdps_auto_character_map.py - 从游戏数据生成说话人/头像姓名表。

固定规则（不是推测）：
  FDETXT00.TXT 的 entry (speaker_id + 1) 就是该说话人的名字。
  已用 68 个说话人核对：
    sp2  = entry3  = 费塔加   （台词自称"我是魔导士费塔加"）
    sp64 = entry65 = 塞克斯   （台词提到凯因巴）
    sp67 = entry68 = 凯因巴   （咯咯咯笑声）
    sp117= entry118= 假索尔   （台词自称国王/索尔）
  对主角 sp0..14，同时 FACE.CEL 帧号 = speaker_id，
  用户手填的 15 个头像对应与名字表逐项吻合。

用法：
  python3 tools/fdps_auto_character_map.py
"""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path
from typing import Any

ANCHOR_FACES = {
    0: "兰迪斯", 1: "法莲娜", 2: "费塔加", 3: "裘娜", 4: "亚克",
    5: "玛丽安", 6: "克利安", 7: "琴琴", 8: "布兰多", 9: "盖亚",
    10: "珊", 11: "兰斯洛特", 12: "索尔", 13: "卡里斯", 14: "亚雷斯",
}


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dialogue", default="/home/ted/Games/FDPS/fdps-re/analysis/dialogue_final4.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/character_face_auto.json")
    a = ap.parse_args()

    d = json.loads(Path(a.dialogue).read_text(encoding="utf-8"))
    f00 = next((x for x in d if x["file"] == "FDETXT00"), None)
    if f00 is None:
        raise SystemExit("FDETXT00 not found in dialogue json")
    name_of: dict[int, str] = {}
    for e in f00["entries"]:
        if not e["lines"]:
            continue
        text = e["lines"][0]["text"].strip()
        if not re.fullmatch(r"[\u4e00-\u9fff]{1,6}", text):
            continue
        if "党" in text or "․" in text:
            continue
        name_of[e["index"]] = text

    speakers_used = sorted({ln["speaker"] for f in d for e in f["entries"]
                            for ln in e["lines"] if ln.get("speaker") is not None})
    speakers: dict[str, str] = {}
    for sid in speakers_used:
        name = name_of.get(sid + 1)
        if name:
            speakers[str(sid)] = name

    faces: dict[str, str] = {str(k): v for k, v in ANCHOR_FACES.items()}

    out: dict[str, Any] = {
        "source_note": "speaker -> FDETXT00 entry (speaker+1); face frames from confirmed 15 anchors",
        "speakers": speakers,
        "faces": faces,
        "unnamed_speakers": [str(s) for s in speakers_used if str(s) not in speakers],
    }
    p = Path(a.out)
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(json.dumps(out, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {p}: {len(speakers)} speakers, {len(faces)} faces; "
          f"unnamed={out['unnamed_speakers']}")
    print("  " + " / ".join(f"{k}:{v}" for k, v in sorted(speakers.items(), key=lambda x: int(x[0]))))


if __name__ == "__main__":
    main()
