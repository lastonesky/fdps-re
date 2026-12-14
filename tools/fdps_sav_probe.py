#!/usr/bin/env python3
"""fdps_sav_probe.py - 按 FDPS 反编译结果解析 FDE.SAV。

偏移来自 sub_23DF0（读档）/ sub_22BB0（新游戏）/ sub_39820 等：
  2211 (0x08A3)  32 x 80 队伍记录
  4771 (0x12A3)  ManData 记录，条数 = byte[12484]
  12451          byte[32] 标志块
  12483..12500   全局标量（含 CD 音轨开关 byte[12499]）
  12587 + 2600*i 存档槽

用法：
  python3 tools/fdps_sav_probe.py info
  python3 tools/fdps_sav_probe.py dump --out analysis/fde_sav_struct.json
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path
from typing import Any

sys.path.insert(0, str(Path(__file__).resolve().parent))
from fdps_sav import SAVE_SIZE, checksum_ok, deobfuscate  # noqa: E402

DEFAULT_SAV = "/home/ted/Projects/fdps-re/FDPS/FDE.SAV"
DEFAULT_NAMES = "/home/ted/Projects/fdps-re/analysis/character_face_auto.json"


def load_names(path: str | Path = DEFAULT_NAMES) -> tuple[dict[int, str], dict[int, str]]:
    d = json.loads(Path(path).read_text(encoding="utf-8"))
    by_speaker = {int(k): v for k, v in d.get("speakers", {}).items() if v}
    by_face = {int(k): v for k, v in d.get("faces", {}).items() if v}
    return by_speaker, by_face


def name_for(r: dict[str, Any], by_speaker: dict[int, str], by_face: dict[int, str]) -> str:
    return (by_speaker.get(r["speaker"])
            or by_face.get(r["face"])
            or by_face.get(r["speaker"])
            or "")

PARTY_BASE = 2211
PARTY_COUNT = 32
MAN_BASE = 4771
FLAGS_BASE = 12451
MAN_COUNT_OFF = 12484
SCENARIO_OFF = 12485
SLOT_BASE = 12587
SLOT_SIZE = 2600
SLOT_TABLE = 0xA00

GLOBALS = {
    12483: "byte_69CE8",
    12484: "dword_60150 / ManData 条数",
    12485: "dword_69CF4 / 当前章节",
    12486: "dword_69CE4 除 24",
    12487: "dword_69CE0 除 24",
    12488: "dword_69CD4 除 24",
    12489: "dword_69CCC 除 24",
    12492: "dword_64114 / 场上角色数",
    12497: "byte_60010",
    12498: "byte_60158",
    12499: "byte_60008 / CD 音轨开关",
    12500: "byte_69D70",
}


def load_sav(path: str | Path) -> bytearray:
    raw = bytearray(Path(path).read_bytes())
    if len(raw) != SAVE_SIZE:
        raise ValueError(f"{path}: {len(raw)} != {SAVE_SIZE}")
    return deobfuscate(raw)


def record(r: bytes, i: int, kind: str) -> dict[str, Any]:
    return {
        "index": i,
        "kind": kind,
        "pair": struct.unpack_from("<H", r, 0)[0],
        "flag5": r[5],
        "faction": r[6],
        "face": r[7],
        "speaker": r[8],
        "level": r[0x21],
        "hp": struct.unpack_from("<H", r, 0x40)[0],
        "hp_max": struct.unpack_from("<H", r, 0x42)[0],
        "mp": struct.unpack_from("<H", r, 0x44)[0],
        "mp_max": struct.unpack_from("<H", r, 0x46)[0],
    }


def parse(b: bytearray) -> dict[str, Any]:
    man_count = b[MAN_COUNT_OFF]
    man = [record(b[MAN_BASE + 80 * i: MAN_BASE + 80 * (i + 1)], i, "man")
           for i in range(man_count)]
    party = [record(b[PARTY_BASE + 80 * i: PARTY_BASE + 80 * (i + 1)], i, "party")
             for i in range(PARTY_COUNT)]
    slots = []
    for i in range(4):
        base = SLOT_BASE + SLOT_SIZE * i
        slots.append({
            "slot": i,
            "scene_id": b[base + SLOT_TABLE],
            "party_count": b[base + SLOT_TABLE + 1],
            "money": struct.unpack_from("<I", b, base + SLOT_TABLE + 2)[0],
        })
    g = {}
    for off, name in GLOBALS.items():
        g[name] = {"offset": off, "value": b[off]}
    g["dword_643B8"] = {"offset": 12493, "value": struct.unpack_from("<I", b, 12493)[0]}
    return {
        "size": len(b),
        "checksum_ok": checksum_ok(b),
        "flags": list(b[FLAGS_BASE:FLAGS_BASE + 32]),
        "scenario": b[SCENARIO_OFF],
        "man_count": man_count,
        "man_data": man,
        "party": party,
        "slots": slots,
        "globals": g,
    }


def cmd_info(a: argparse.Namespace) -> int:
    b = load_sav(a.file)
    x = parse(b)
    by_speaker, by_face = load_names(a.names)
    print(f"{a.file}: {x['size']} bytes, checksum {'OK' if x['checksum_ok'] else 'BAD'}")
    print(f"scenario={x['scenario']}  ManData={x['man_count']}  flags={x['flags']}")
    print("globals:")
    for name, e in x["globals"].items():
        print(f"  {e['offset']:5d} {name:<32} = {e['value']}")
    print("ManData records:")
    for r in x["man_data"]:
        nm = name_for(r, by_speaker, by_face)
        print(f"  {r['index']:2d} {nm:<8} pair=0x{r['pair']:04X} face={r['face']:3d} "
              f"speaker={r['speaker']:3d} faction={r['faction']} lv={r['level']:3d} "
              f"hp={r['hp']}/{r['hp_max']}")
    print("party records (non-empty):")
    for r in x["party"]:
        if r["pair"] or r["face"] or r["speaker"]:
            nm = name_for(r, by_speaker, by_face)
            print(f"  {r['index']:2d} {nm:<8} pair=0x{r['pair']:04X} face={r['face']:3d} "
                  f"speaker={r['speaker']:3d} lv={r['level']:3d} hp={r['hp']}/{r['hp_max']}")
    print("slots:", x["slots"])
    return 0


def cmd_dump(a: argparse.Namespace) -> int:
    x = parse(load_sav(a.file))
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(x, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {out}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-f", "--file", default=DEFAULT_SAV)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("info")
    p.add_argument("--names", default="/home/ted/Projects/fdps-re/analysis/character_face_auto.json")
    p.set_defaults(func=cmd_info)
    p = sub.add_parser("dump")
    p.add_argument("--out", default="/home/ted/Projects/fdps-re/analysis/fde_sav_struct.json")
    p.set_defaults(func=cmd_dump)
    a = ap.parse_args(argv)
    try:
        return a.func(a)
    except (ValueError, OSError, struct.error) as ex:
        print(f"fdps_sav_probe: {ex}", file=sys.stderr)
        return 2
    except BrokenPipeError:
        return 0


if __name__ == "__main__":
    raise SystemExit(main())
