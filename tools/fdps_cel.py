#!/usr/bin/env python3
"""fdps_cel.py - CEL 帧容器结构探测与帧dump（FDPS）。

已观察：
    magic "CEL\\x01"
    +0x04 u16 BE 版本（15）
    +0x06 u16 BE 宽
    +0x08 u16 BE 高
    +0x0A u16 BE 字段 A（FACE=160, ICON=128，疑似调色板色数）
    +0x0C u16 LE 字段 B（FACE=512, ICON=519，帧数的候选）
    +0x0F u32 LE 结束偏移表

FACE.CEL: 160 帧 125x100，偏移表末项 == 文件大小。
ICON.CEL: 519 帧 24x24，偏移表末项 185875 < 文件大小，尾部还有数据（未解码）。

用法：
    python3 tools/fdps_cel.py info FILE
    python3 tools/fdps_cel.py dump FILE --out analysis/cel/
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

MAGIC = b"CEL\x01"
OFF_BASE = 0x0F


class CELError(Exception):
    pass


def _u16be(d: bytes, o: int) -> int:
    return struct.unpack_from(">H", d, o)[0]


def _u16le(d: bytes, o: int) -> int:
    return struct.unpack_from("<H", d, o)[0]


def _increasing(offs: list[int], size: int) -> bool:
    return all(0 < x <= size for x in offs) and all(b > a for a, b in zip(offs, offs[1:]))


def parse(data: bytes) -> dict:
    if data[:4] != MAGIC:
        raise CELError("not a CEL image")
    if len(data) < OFF_BASE + 4:
        raise CELError("truncated CEL header")
    ver = _u16be(data, 4)
    w = _u16le(data, 7)   # 游戏 sub_2D930 从 +7/+9 按小端读
    h = _u16le(data, 9)
    field_a = _u16be(data, 10)
    field_b = _u16le(data, 12)
    maxn = (len(data) - OFF_BASE) // 4
    if maxn < 2:
        raise CELError("no offset table")
    raw = list(struct.unpack_from(f"<{maxn}I", data, OFF_BASE))

    derived = False
    count = 0
    if 0 < field_b <= maxn and _increasing(raw[:field_b], len(data)):
        count = field_b
    else:
        n = 0
        for i, x in enumerate(raw):
            if x > len(data) or (i and x <= raw[i - 1]):
                break
            n = i + 1
        if n < 2:
            raise CELError("cannot locate offset table")
        count = n - 1 if raw[n - 1] == len(data) else n
        derived = True

    frames = []
    for i in range(count):
        start = raw[i]
        end = raw[i + 1] if i + 1 < count else len(data)
        if end < start:
            raise CELError(f"frame {i} has end < start")
        frames.append({"index": i, "start": start, "end": end, "size": end - start})

    terminal = count < len(raw) and raw[count] == len(data)
    return {
        "size": len(data),
        "version": ver,
        "width": w,
        "height": h,
        "field_a": field_a,
        "field_b": field_b,
        "frame_count": count,
        "count_derived": derived,
        "offset_table_end": OFF_BASE + 4 * (count + (1 if terminal else 0)),
        "terminal_is_filesize": terminal,
        "frames": frames,
    }


def info(path: Path, as_json: bool) -> int:
    data = path.read_bytes()
    x = parse(data)
    if as_json:
        print(json.dumps(x, ensure_ascii=False, indent=2))
        return 0
    print(f"{path.name}: {x['width']}x{x['height']}, ver={x['version']}, "
          f"field_a={x['field_a']}, field_b={x['field_b']}")
    print(f"  frames={x['frame_count']}" + (" (derived)" if x["count_derived"] else " (from field_b)"))
    print(f"  offsets end=0x{x['offset_table_end']:X}, terminal==filesize: {x['terminal_is_filesize']}")
    for f in x["frames"][:8]:
        print(f"    {f['index']:4d}  0x{f['start']:07X}..0x{f['end']:07X}  {f['size']:7d} bytes")
    if x["frame_count"] > 8:
        print(f"    ... {x['frame_count'] - 8} more")
    return 0


def dump(path: Path, out: Path) -> int:
    data = path.read_bytes()
    x = parse(data)
    stem = path.stem
    d = out / stem
    d.mkdir(parents=True, exist_ok=True)
    for f in x["frames"]:
        (d / f"frame_{f['index']:04d}.bin").write_bytes(data[f["start"]:f["end"]])
    (d / "meta.json").write_text(json.dumps(x, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"dumped {x['frame_count']} frames of {path.name} to {d}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("info")
    p.add_argument("file")
    p.add_argument("--json", action="store_true")
    p.set_defaults(func=lambda a: info(Path(a.file), a.json))
    p = sub.add_parser("dump")
    p.add_argument("file")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/cel")
    p.set_defaults(func=lambda a: dump(Path(a.file), Path(a.out)))
    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except CELError as ex:
        print(f"fdps_cel: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
