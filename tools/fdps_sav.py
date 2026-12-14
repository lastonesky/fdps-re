#!/usr/bin/env python3
"""fdps_sav.py - FDE.SAV 只读分析（FDPS）。

已验证：与炎龙2的 FD2.SAV 完全相同的尺寸/混淆/校验：
    22987 = 0x59CB 字节
    state = 0xA5; 每字节 state = rol16(state + 0x9014, 3); b ^= state & 0xFF
    尾部 u32 = sum(前 n-4 字节)（在解混淆后的缓冲区上计算字段）

下面这些字段偏移是“沿用 FD2 布局的假设”，需要用游戏实机/枚举确认：
    0x08A3  u8[0xA00]  队伍记录表（32 x 80）
    0x30A3  u8[0x20]   标志块
    0x30C3  u8[18]     场景字段
    0x30CD  u32 LE     金钱
    12587 + 2600*i + 0xA00  第 i 个存档槽的场景 id（0xFF = 空）

本工具默认只读，不会写回任何存档。

用法：
    python3 tools/fdps_sav.py info
    python3 tools/fdps_sav.py peek --start 0x30C3 --len 64
    python3 tools/fdps_sav.py dump --out analysis/fde_sav.plain
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

SAVE_SIZE = 0x59CB
DEFAULT_SAV = "/home/ted/Projects/fdps-re/FDPS/FDE.SAV"
SLOT_BASE = 12587
SLOT_SIZE = 2600
SLOT_TABLE = 0xA00
REC_STRIDE = 80

# 与 FD2 相同的假设布局（待 FDPS 验证）
HEAD_PARTY = 0x08A3
HEAD_FLAGS = 0x30A3
HEAD_SCENE = 0x30C3
HEAD_MONEY = 0x30CD


def deobfuscate(buf: bytearray) -> bytearray:
    state = 0x00A5
    for i in range(len(buf)):
        state = (state + 0x9014) & 0xFFFF
        state = ((state << 3) | (state >> 13)) & 0xFFFF
        buf[i] ^= state & 0xFF
    return buf


def checksum_ok(plain: bytes | bytearray) -> bool:
    return sum(plain[:-4]) == struct.unpack_from("<I", plain, len(plain) - 4)[0]


def load(path: str | Path) -> bytearray:
    raw = bytearray(Path(path).read_bytes())
    if len(raw) != SAVE_SIZE:
        raise ValueError(f"{path}: size {len(raw)} != {SAVE_SIZE}")
    return deobfuscate(raw)


def info(path: str | Path, as_json: bool = False, assume_fd2: bool = False) -> int:
    p = Path(path)
    plain = load(p)
    ok = checksum_ok(plain)
    scene = list(plain[HEAD_SCENE:HEAD_SCENE + 18])
    money = int.from_bytes(plain[HEAD_MONEY:HEAD_MONEY + 4], "little")
    slots = [plain[SLOT_BASE + SLOT_SIZE * i + SLOT_TABLE] for i in range(4)]
    rec_count = scene[1] if assume_fd2 and len(scene) > 1 else 0
    roster = []
    if 0 < rec_count <= 32:
        for i in range(rec_count):
            r = plain[HEAD_PARTY + REC_STRIDE * i: HEAD_PARTY + REC_STRIDE * (i + 1)]
            roster.append({
                "i": i,
                "pair": struct.unpack_from("<H", r, 0)[0],
                "icon": r[2],
                "flag": r[5],
                "faction": r[6],
                "portrait": r[7],
                "join_key": r[8],
                "level": r[0x21],
                "hp": struct.unpack_from("<H", r, 0x40)[0],
                "hp_max": struct.unpack_from("<H", r, 0x42)[0],
                "mp": struct.unpack_from("<H", r, 0x44)[0],
                "mp_max": struct.unpack_from("<H", r, 0x46)[0],
            })
    result = {
        "file": str(p),
        "size": len(plain),
        "checksum_ok": ok,
        "stored_checksum": struct.unpack_from("<I", plain, len(plain) - 4)[0],
        "computed_checksum": sum(plain[:-4]),
        "scene_fields_assumed": scene,
        "money_assumed": money,
        "slot_scene_ids": slots,
        "roster_count_assumed": rec_count,
        "roster_assumed": roster,
    }
    if as_json:
        print(__import__("json").dumps(result, ensure_ascii=False, indent=2))
        return 0
    print(f"{p}: {len(plain)} bytes, checksum {'OK' if ok else 'MISMATCH'}")
    print(f"  stored=0x{result['stored_checksum']:08X} computed=0x{result['computed_checksum']:08X}")
    print(f"  scene[0..17] (FD2 假设) = {scene}")
    print(f"  money (FD2 假设) = {money}")
    print(f"  slot scene ids = {[hex(x) for x in slots]}")
    if not assume_fd2:
        print("  roster: 未启用 FD2 布局假设（加 --assume-fd2 才解析；目前结果不可信）")
    else:
        print(f"  roster records (FD2 假设) = {rec_count}")
    for r in roster:
        print(f"    #{r['i']:2d} pair=0x{r['pair']:04X} icon={r['icon']:3d} "
              f"faction={r['faction']} lv={r['level']:3d} "
              f"hp={r['hp']}/{r['hp_max']} mp={r['mp']}/{r['mp_max']}")
    return 0


def peek(path: str | Path, start: int, length: int) -> int:
    plain = load(path)
    end = min(start + length, len(plain))
    for off in range(start, end, 16):
        chunk = plain[off:min(off + 16, end)]
        hexs = " ".join(f"{x:02X}" for x in chunk)
        asc = "".join(chr(x) if 32 <= x < 127 else "." for x in chunk)
        print(f"{off:08X}  {hexs:<47}  {asc}")
    return 0


def dump(path: str | Path, out: str | Path) -> int:
    plain = load(path)
    p = Path(out)
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_bytes(plain)
    print(f"wrote deobfuscated save to {p} ({len(plain)} bytes)")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-f", "--file", default=DEFAULT_SAV)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("info")
    p.add_argument("--json", action="store_true")
    p.add_argument("--assume-fd2", action="store_true",
                   help="强制按 FD2 的队伍记录偏移解析（外传未验证，输出可能无意义）")
    p.set_defaults(func=lambda a: info(a.file, a.json, a.assume_fd2))
    p = sub.add_parser("peek")
    p.add_argument("--start", type=lambda x: int(x, 0), default=0)
    p.add_argument("--len", type=lambda x: int(x, 0), default=64)
    p.set_defaults(func=lambda a: peek(a.file, a.start, a.len))
    p = sub.add_parser("dump")
    p.add_argument("--out", default="/home/ted/Projects/fdps-re/analysis/fde_sav.plain")
    p.set_defaults(func=lambda a: dump(a.file, a.out))
    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except (ValueError, OSError) as ex:
        print(f"fdps_sav: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
