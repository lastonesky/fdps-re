#!/usr/bin/env python3
"""fdps_name_candidates.py - 按“类型”提取角色名候选。

分两级：
  confirmed：FDETXT00 entry 1..15，游戏内置角色名表（可靠）
  extended ：全对白里短纯中文行，按类型排除关卡/胜利条件/道具/武器/
             法术/职业/单位类别后剩下的候选（含大量反派名，需人工确认）

输出 analysis/name_candidates.json:
  {"confirmed": [...], "extended": [...]}
"""
from __future__ import annotations

import argparse
import json
import re
from pathlib import Path

BAD_CHARS = set("党吗呢吧啊哦嗯的")
BAD_TYPE_WORDS = (
    "章", "全灭", "死亡", "胜利", "条件", "撤退",
    "宝石", "之珠", "徽章", "指环", "手套", "拳套", "水晶", "药水", "药草",
    "回复剂", "解毒剂", "退麻剂", "之械", "之袍", "之炮", "之也", "之爪",
    "刀", "弓", "剑", "枪", "杖", "盾", "甲", "炮", "袍", "衣", "服",
    "术", "魔法", "法术", "之炎", "之火", "之箭", "之泉", "之风", "之祝福",
    "大祭司", "骑士", "魔导士", "武士", "弓兵", "飞兵", "佣兵", "村民",
    "剑圣", "战士", "僧侣", "法师", "祭司", "村长", "村妇", "骑兵", "步兵",
    "弓箭手", "卫兵", "禁卫队", "铠甲武士", "暗黑骑士", "地狱骑士",
    "魔族", "兽人", "龙族", "人类", "妖鬼", "死灵", "幽现", "拳士", "武斗家",
    "魔神", "妖魔", "恶灵", "岩石", "机械", "其他", "光束炮座", "宝箱",
)


def short_cjk(t: str, lo: int = 2, hi: int = 6) -> bool:
    return lo <= len(t) <= hi and re.fullmatch(r"[\u4e00-\u9fff]+", t) is not None


def bad_type(t: str) -> bool:
    return any(w in t for w in BAD_TYPE_WORDS) or any(ch in t for ch in BAD_CHARS)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dialogue", default="/home/ted/Games/FDPS/fdps-re/analysis/dialogue_final4.json")
    ap.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/name_candidates.json")
    a = ap.parse_args()

    d = json.loads(Path(a.dialogue).read_text(encoding="utf-8"))
    confirmed: list[str] = []
    f00 = next((x for x in d if x["file"] == "FDETXT00"), None)
    if f00:
        for e in f00["entries"]:
            if 1 <= e["index"] <= 15:
                for ln in e["lines"]:
                    t = ln["text"].strip()
                    if short_cjk(t, 1, 4) and t not in confirmed:
                        confirmed.append(t)

    seen = set(confirmed)
    extended: list[str] = []
    counts: dict[str, int] = {}
    for f in d:
        for e in f["entries"]:
            for ln in e["lines"]:
                t = ln["text"].strip()
                if not short_cjk(t) or bad_type(t):
                    continue
                if any(w in t for w in ("套件", "药", "弹", "斩", "柱", "降临",
                                        "隧道", "危机", "追击", "发现", "捡到",
                                        "往下走", "价值", "手段", "可知道",
                                        "命令", "击倒", "与")):
                    continue
                counts[t] = counts.get(t, 0) + 1
    for t in sorted(counts, key=lambda x: (-counts[x], x)):
        if t not in seen:
            extended.append(t)
            seen.add(t)

    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps({"confirmed": confirmed, "extended": extended},
                              ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {out}: confirmed={len(confirmed)} extended={len(extended)}")
    print(" confirmed: " + " / ".join(confirmed))
    print(" extended sample: " + " / ".join(extended[:40]))


if __name__ == "__main__":
    main()
