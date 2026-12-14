#!/usr/bin/env python3
"""fdps_le.py - FDPS.EXE 的 DOS/4GW LE 对象/段镜像提取（不依赖 port3）。

FDPS.EXE: 372789 B, md5 8a84a2619e7c94df49d89d0c08eb948d
LE 头位于文件 0x2A50，3 个对象：
    0  0x10000  vsize 0x479D0  code
    1  0x60000  vsize 0x0C3C0  data
    2  0x70000  vsize 0x54     data
入口 = obj[1].base + 0x33008 = 0x43008。

用法：
    python3 tools/fdps_le.py info
    python3 tools/fdps_le.py dump            # -> analysis/seg_*.bin + fdps_le.json
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
DEFAULT_EXE = "/home/ted/Projects/fdps-re/FDPS/FDPS.EXE"
KNOWN_MD5 = "8a84a2619e7c94df49d89d0c08eb948d"
PAGE = 0x1000


class LEError(Exception):
    pass


def _rd32(d: bytes, o: int) -> int:
    return struct.unpack_from("<I", d, o)[0]


def _rd16(d: bytes, o: int) -> int:
    return struct.unpack_from("<H", d, o)[0]


def find_le_header(d: bytes) -> int:
    for i in range(0, len(d) - 0x100):
        if d[i:i + 4] != b"LE\x00\x00":
            continue
        pages = _rd32(d, i + 0x14)
        objtab = _rd32(d, i + 0x40)
        objcnt = _rd32(d, i + 0x44)
        if 0 < pages <= 4096 and 0x40 <= objtab <= 0x1000 and 0 < objcnt <= 64:
            if i + objtab + objcnt * 24 <= len(d):
                return i
    raise LEError("no plausible LE header")


def parse(d: bytes) -> dict:
    h = find_le_header(d)
    pages = _rd32(d, h + 0x14)
    entry_obj = _rd32(d, h + 0x18)
    entry_off = _rd32(d, h + 0x1C)
    objtab = _rd32(d, h + 0x40)
    objcnt = _rd32(d, h + 0x44)
    last_page = _rd32(d, h + 0x2C)
    fixtab = _rd32(d, h + 0x68)
    fixrec = _rd32(d, h + 0x6C)
    objects = []
    for i in range(objcnt):
        e = h + objtab + i * 24
        vs, base, flags, pi, pc, _res = struct.unpack_from("<IIIIII", d, e)
        objects.append({"index": i + 1, "vsize": vs, "base": base,
                        "flags": flags, "page": pi, "pages": pc})
    entry_addr = None
    if 1 <= entry_obj <= objcnt:
        entry_addr = objects[entry_obj - 1]["base"] + entry_off
    return {
        "header": h,
        "md5": hashlib.md5(d).hexdigest(),
        "file_size": len(d),
        "pages": pages,
        "entry_obj": entry_obj,
        "entry_off": entry_off,
        "entry_addr": entry_addr,
        "objtab": objtab,
        "objcnt": objcnt,
        "last_page": last_page,
        "fixup_page_table": fixtab,
        "fixup_record_table": fixrec,
        "objects": objects,
    }


def extract_segments(d: bytes, info: dict) -> dict[int, bytearray]:
    h = info["header"]
    objs = info["objects"]
    spans = []
    for i, o in enumerate(objs):
        span = (o["pages"] - 1) * PAGE
        if i + 1 == len(objs):
            t = info["last_page"]
            if t == 0 or t > PAGE:
                t = o["vsize"] % PAGE or PAGE
            span += t
        else:
            span += PAGE
        spans.append(span)
    start = len(d) - sum(spans)
    if start < 0:
        raise LEError("object data start would be negative")

    buf: dict[int, bytearray] = {}
    cur = start
    for o, span in zip(objs, spans):
        b = bytearray(span)
        n = min(o["vsize"], span)
        b[:n] = d[cur:cur + n]
        buf[o["base"]] = b
        cur += span

    pt = h + info["fixup_page_table"]
    rt = h + info["fixup_record_table"]
    applied = skipped = 0
    for page in range(1, info["pages"] + 1):
        begin = _rd32(d, pt + (page - 1) * 4)
        end = _rd32(d, pt + page * 4)
        if end <= begin or end > len(d):
            continue
        o = next((x for x in objs if x["page"] <= page < x["page"] + x["pages"]), None)
        if o is None:
            continue
        page_off = (page - o["page"]) * PAGE
        b = buf[o["base"]]
        pos = begin
        while pos < end:
            t = d[rt + pos]
            if t == 0x00:
                pos += 1
                continue
            if t == 0x02:
                if pos + 5 > end:
                    break
                src = _rd16(d, rt + pos + 2)
                if src + 2 <= PAGE and page_off + src + 2 <= len(b):
                    struct.pack_into("<H", b, page_off + src, 0)
                pos += 5
                continue
            if t != 0x07:
                break
            b1 = d[rt + pos + 1]
            tsize = 2 + (b1 >> 4)
            if pos + 5 + tsize > end:
                break
            src = _rd16(d, rt + pos + 2)
            tobj = d[rt + pos + 4]
            tgt = int.from_bytes(d[rt + pos + 5: rt + pos + 5 + tsize], "little")
            if src > PAGE - 1 or tobj < 1 or tobj > len(objs):
                skipped += 1
                pos += 5 + tsize
                continue
            if page_off + src + 4 <= len(b):
                struct.pack_into("<I", b, page_off + src,
                                 (objs[tobj - 1]["base"] + tgt) & 0xFFFFFFFF)
                applied += 1
            pos += 5 + tsize
    info["object_data_start"] = start
    info["fixups_applied"] = applied
    info["fixups_skipped"] = skipped
    return buf


def cmd_info(args: argparse.Namespace) -> int:
    d = Path(args.exe).read_bytes()
    info = parse(d)
    print(f"file      {args.exe}")
    print(f"md5       {info['md5']}" + ("" if info["md5"] == KNOWN_MD5 else "  (WARNING: unexpected)"))
    print(f"LE header 0x{info['header']:X}")
    print(f"pages     {info['pages']}")
    print(f"entry     obj={info['entry_obj']} off=0x{info['entry_off']:X} -> 0x{info['entry_addr']:X}")
    print(f"objects   {info['objcnt']}")
    for o in info["objects"]:
        print(f"  {o['index']}  base=0x{o['base']:06X}  vsize=0x{o['vsize']:06X}"
              f"  page={o['page']:3d}  pages={o['pages']:3d}  flags=0x{o['flags']:X}")
    return 0


def cmd_dump(args: argparse.Namespace) -> int:
    d = Path(args.exe).read_bytes()
    info = parse(d)
    segs = extract_segments(d, info)
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    for base, b in segs.items():
        p = out / f"seg_{base:06X}.bin"
        p.write_bytes(b)
        print(f"wrote {p} ({len(b)} bytes)")
    manifest = out / "fdps_le.json"
    manifest.write_text(json.dumps(info, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {manifest}; object_data_start=0x{info['object_data_start']:X}, "
          f"fixups={info['fixups_applied']} skipped={info['fixups_skipped']}")
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--exe", default=DEFAULT_EXE)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("info").set_defaults(func=cmd_info)
    p = sub.add_parser("dump")
    p.add_argument("--out", default=str(HERE / "analysis"))
    p.set_defaults(func=cmd_dump)
    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except LEError as ex:
        print(f"fdps_le: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
