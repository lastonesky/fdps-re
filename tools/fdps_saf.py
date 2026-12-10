#!/usr/bin/env python3
"""fdps_saf.py - FDPS 的 SAF 动画/精灵容器结构解析。

格式来自 FDPS.EXE 反编译（IDA）：
  sub_140E0 : N = u16[saf+12]; table = u32[saf+14]
              frame_i = saf + u32[table + 4*i]
  sub_14540 : magic SAF, N 帧；frame+2 = 显示单元数
  sub_14140 : frame+8 = 精灵记录数；记录从 frame+5 起，每条 13 字节
              记录字段：u16 glyph, i16 x, i16 y, u8 mode, i16 param

头部还含 5 个连续数据块（IDA 里按 14/18/24/28/34/38/44/48 累加）：
  block1 = [0, table)
  block2 = [table, end2)       帧表 + 帧结构
  block3 = [end2, end3)
  block4 = [end3, end4)
  block5 = [end4, EOF)

用法：
  python3 tools/fdps_saf.py info extracted/saf/FIGHT.VFS/ACT000.SAF
  python3 tools/fdps_saf.py dump extracted/saf/FIGHT.VFS/ACT000.SAF --out analysis/saf
  python3 tools/fdps_saf.py index --root extracted/saf --out analysis/saf_index.json
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path
from typing import Any

MAGIC = b"SAF\x06"


class SAFError(Exception):
    pass


def _u16(d: bytes, o: int) -> int:
    return struct.unpack_from("<H", d, o)[0]


def _i16(d: bytes, o: int) -> int:
    return struct.unpack_from("<h", d, o)[0]


def _u32(d: bytes, o: int) -> int:
    return struct.unpack_from("<I", d, o)[0]


def parse(data: bytes) -> dict[str, Any]:
    if len(data) < 52 or data[:4] != MAGIC:
        raise SAFError("not a SAF image (need SAF\\x06 and >=52 bytes)")

    n = _u16(data, 12)
    table = _u32(data, 14)
    b2size = _u32(data, 18)
    nseq = _u16(data, 22)
    seq_table = _u32(data, 24)
    b3size = _u32(data, 28)
    nspr = _u16(data, 32)
    spr_table = _u32(data, 34)
    b4size = _u32(data, 38)
    end4 = _u32(data, 44)
    b5size = _u32(data, 48)
    width = _u16(data, 7)
    height = _u16(data, 9)

    end2 = seq_table
    end3 = spr_table

    if table + b2size != end2 or end2 + b3size != end3 or end3 + b4size != end4 or end4 + b5size != len(data):
        raise SAFError(f"inconsistent section chain: table={table} b2={b2size} e2={end2} "
                       f"b3={b3size} e3={end3} b4={b4size} e4={end4} b5={b5size} size={len(data)}")
    if table < 52 or table + 4 * n > end2:
        raise SAFError(f"bad frame table: n={n} table={table} end2={end2}")
    if seq_table + 4 * nseq > end3:
        raise SAFError(f"bad sequence table: n={nseq} table={seq_table} end3={end3}")
    if spr_table + 4 * nspr > end4:
        raise SAFError(f"bad sprite table: n={nspr} table={spr_table} end4={end4}")

    offsets = list(struct.unpack_from(f"<{n}I", data, table))
    frames = []
    for i, o in enumerate(offsets):
        nxt = offsets[i + 1] if i + 1 < n else end2
        if o < table + 4 * n or o >= end2:
            raise SAFError(f"frame {i} offset 0x{o:X} outside frame block")
        size = nxt - o
        frame = {
            "index": i,
            "offset": o,
            "size": size,
            "id": _i16(data, o),
            "cells": _i16(data, o + 2),
            "unknown_04": _i16(data, o + 4),
            "sprites_declared": _i16(data, o + 8),
            "sprites": [],
        }
        ns = frame["sprites_declared"]
        if ns < 0 or ns > 256:
            raise SAFError(f"frame {i} declares {ns} sprites")
        for j in range(ns):
            s = o + 5 + 13 * j
            if s + 13 > o + size and j == 0:
                raise SAFError(f"frame {i} sprite record exceeds frame size {size}")
            frame["sprites"].append({
                "index": j,
                "glyph": _u16(data, s),
                "x": _i16(data, s + 2),
                "y": _i16(data, s + 4),
                "mode": data[s + 6],
                "param": _i16(data, s + 7),
            })
        frames.append(frame)

    seq_offsets = list(struct.unpack_from(f"<{nseq}I", data, seq_table))
    sequences = []
    for i, o in enumerate(seq_offsets):
        nxt = seq_offsets[i + 1] if i + 1 < nseq else end3
        if o < seq_table + 4 * nseq or o >= end3:
            raise SAFError(f"sequence {i} offset 0x{o:X} outside sequence block")
        cols, rows = struct.unpack_from("<HH", data, o)
        count = cols * rows
        if count > 4096 or o + 4 + 2 * count > nxt:
            raise SAFError(f"sequence {i} grid {cols}x{rows} exceeds its block")
        idx = list(struct.unpack_from(f"<{count}H", data, o + 4))
        sequences.append({"index": i, "offset": o, "size": nxt - o,
                          "cols": cols, "rows": rows, "sprites": idx})

    spr_offsets = list(struct.unpack_from(f"<{nspr}I", data, spr_table))
    sprites = []
    for i, o in enumerate(spr_offsets):
        nxt = spr_offsets[i + 1] if i + 1 < nspr else end4
        if o < spr_table + 4 * nspr or o >= end4:
            raise SAFError(f"sprite {i} offset 0x{o:X} outside sprite block")
        sprites.append({"index": i, "offset": o, "size": nxt - o})

    return {
        "size": len(data),
        "header": {
            "magic": MAGIC.decode("ascii", "replace"),
            "field_04": _u16(data, 4),
            "field_06": _u16(data, 6),
            "field_08": _u16(data, 8),
            "field_0a": _u16(data, 10),
            "animations": n,
            "frame_table": table,
            "width": width,
            "height": height,
            "sequences": nseq,
            "sequence_table": seq_table,
            "sprites": nspr,
            "sprite_table": spr_table,
        },
        "sections": [
            {"name": "header", "start": 0, "end": table, "size": table},
            {"name": "frames", "start": table, "end": end2, "size": b2size},
            {"name": "sequences", "start": end2, "end": end3, "size": b3size},
            {"name": "sprites", "start": end3, "end": end4, "size": b4size},
            {"name": "tail", "start": end4, "end": len(data), "size": b5size},
        ],
        "frames": frames,
        "sequences": sequences,
        "sprites": sprites,
    }


def cmd_info(args: argparse.Namespace) -> int:
    data = Path(args.file).read_bytes()
    x = parse(data)
    if args.json:
        print(json.dumps(x, ensure_ascii=False, indent=2))
        return 0
    h = x["header"]
    print(f"{args.file}: {x['size']} bytes, {h['animations']} animations, "
          f"table=0x{h['frame_table']:X}")
    for s in x["sections"]:
        print(f"  {s['name']:<8} 0x{s['start']:07X}..0x{s['end']:07X}  {s['size']:8d} bytes")
    for f in x["frames"][:12]:
        sp = ", ".join(f"g={s['glyph']:4d} xy=({s['x']:4d},{s['y']:4d}) m={s['mode']} p={s['param']}"
                       for s in f["sprites"])
        print(f"  frame {f['index']:3d} @{f['offset']:6d} size={f['size']:4d} "
              f"id={f['id']:3d} cells={f['cells']:2d} sprites={f['sprites_declared']}: {sp}")
    if len(x["frames"]) > 12:
        print(f"  ... {len(x['frames']) - 12} more frames")
    return 0


def cmd_dump(args: argparse.Namespace) -> int:
    data = Path(args.file).read_bytes()
    x = parse(data)
    out = Path(args.out) / Path(args.file).stem
    out.mkdir(parents=True, exist_ok=True)
    for s in x["sections"]:
        (out / f"{s['name']}.bin").write_bytes(data[s["start"]:s["end"]])
    (out / "meta.json").write_text(json.dumps(x, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"dumped {Path(args.file).name} sections+meta to {out}")
    return 0


def cmd_index(args: argparse.Namespace) -> int:
    root = Path(args.root)
    files = sorted(root.rglob("*.SAF")) + sorted(root.rglob("*.saf"))
    seen: set[Path] = set()
    items = []
    bad = []
    for p in files:
        if p in seen:
            continue
        seen.add(p)
        try:
            x = parse(p.read_bytes())
            h = x["header"]
            items.append({
                "file": str(p),
                "size": x["size"],
                "animations": h["animations"],
                "frame_table": h["frame_table"],
                "sequences": h["sequences"],
                "sprites": h["sprites"],
                "width": h["width"],
                "height": h["height"],
                "sections": x["sections"],
                "frames": [
                    {
                        "index": f["index"],
                        "offset": f["offset"],
                        "size": f["size"],
                        "id": f["id"],
                        "cells": f["cells"],
                        "sprites": f["sprites_declared"],
                    }
                    for f in x["frames"]
                ],
            })
        except (SAFError, OSError, struct.error) as ex:
            bad.append({"file": str(p), "error": str(ex)})
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps({"count": len(items), "bad": bad, "items": items},
                              ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"indexed {len(items)} SAF files ({len(bad)} bad) -> {out}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("info")
    p.add_argument("file")
    p.add_argument("--json", action="store_true")
    p.set_defaults(func=cmd_info)
    p = sub.add_parser("dump")
    p.add_argument("file")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/saf")
    p.set_defaults(func=cmd_dump)
    p = sub.add_parser("index")
    p.add_argument("--root", default="/home/ted/Games/FDPS/fdps-re/extracted/saf")
    p.add_argument("--out", default="/home/ted/Games/FDPS/fdps-re/analysis/saf_index.json")
    p.set_defaults(func=cmd_index)
    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except (SAFError, OSError, struct.error) as ex:
        print(f"fdps_saf: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
