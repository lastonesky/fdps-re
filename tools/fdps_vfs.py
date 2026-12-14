#!/usr/bin/env python3
"""fdps_vfs.py - 炎龙骑士团外传 VFS 容器解析（只读原数据，输出写到本项目内）。

已验证的格式（FDPS，1998）：

    magic    "VFS\\x01"
    +0x04    u16 BE  目录表偏移（通常为 35 = 0x23）
    +0x06    u16 BE  条目数
    +0x08    ..目录偏移-1 发行商横幅，例如 "Dynasty Information Co.,"
    目录     每条 26 字节：
               +0x00  char[13]  NUL 结尾文件名
               +0x0D  u32 LE   size
               +0x11  u32 LE   size2（本样本中始终等于 size）
               +0x15  u32 LE   data_offset << 8（低 8 位恒 0）

目录结束位置通常就是第一条数据的起点。VFS 可嵌套（PACK.VFS/MISC.VFS）。

用法：
    python3 tools/fdps_vfs.py list
    python3 tools/fdps_vfs.py list --vfs MISC.VFS
    python3 tools/fdps_vfs.py catalog
    python3 tools/fdps_vfs.py extract --vfs MISC.VFS --filter '\\.WAV$'
    python3 tools/fdps_vfs.py extract --all --ext wav
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path
from typing import Any

MAGIC = b"VFS\x01"
ENTRY_SIZE = 26
NAME_SIZE = 13
DEFAULT_DATA = "/home/ted/Projects/fdps-re/FDPS"
HERE = Path(__file__).resolve().parent.parent


class VFSError(Exception):
    pass


def _u16be(d: bytes, o: int) -> int:
    return struct.unpack_from(">H", d, o)[0]


def parse_vfs(data: bytes) -> dict[str, Any]:
    if data[:4] != MAGIC:
        raise VFSError("not a VFS image (magic mismatch)")
    if len(data) < 8:
        raise VFSError("truncated VFS header")
    dir_off = _u16be(data, 4)
    count = _u16be(data, 6)
    dir_end = dir_off + count * ENTRY_SIZE
    if dir_off < 8 or dir_end > len(data):
        raise VFSError(f"bad directory: off={dir_off} count={count} end={dir_end} size={len(data)}")
    banner = data[8:dir_off].lstrip(b"\x00").split(b"\x00", 1)[0]
    entries = []
    for i in range(count):
        e = data[dir_off + i * ENTRY_SIZE: dir_off + (i + 1) * ENTRY_SIZE]
        name = e[:NAME_SIZE].split(b"\x00", 1)[0].decode("ascii", "replace")
        size, size2, _pad, off = struct.unpack_from("<IIBI", e, NAME_SIZE)
        if not name or off < dir_end:
            raise VFSError(f"entry {i} ({name!r}) has bad offset 0x{off:X}")
        inline = off <= len(data) and off + size <= len(data)
        entries.append({
            "index": i,
            "name": name,
            "size": size,
            "size2": size2,
            "offset": off,
            "inline": inline,
        })
    return {
        "magic": "VFS1",
        "size": len(data),
        "banner": banner.decode("ascii", "replace"),
        "dir_offset": dir_off,
        "dir_end": dir_end,
        "count": count,
        "entries": entries,
    }


def read_entry(data: bytes, e: dict[str, Any]) -> bytes:
    if not e["inline"]:
        return b""
    return data[e["offset"]:e["offset"] + e["size"]]


def _safe_name(name: str) -> str:
    name = name.replace("\\", "/").split("/")[-1]
    name = re.sub(r"[^A-Za-z0-9._~+-]", "_", name)
    return name or "_"


def walk(data: bytes, prefix: str = "", depth: int = 0, max_depth: int = 4):
    """产出 (相对路径, entry, blob)。遇到嵌套 VFS 会继续展开。"""
    info = parse_vfs(data)
    for e in info["entries"]:
        rel = f"{prefix}/{e['name']}" if prefix else e["name"]
        blob = read_entry(data, e) if e["inline"] else None
        yield rel, e, blob
        if blob is not None and depth < max_depth and e["name"].upper().endswith(".VFS") and blob[:4] == MAGIC:
            yield from walk(blob, rel, depth + 1, max_depth)


def list_vfs_files(data_dir: Path) -> list[str]:
    """只返回真正以 VFS\\x01 开头的文件；PACK1.VFS 其实是 ARJ，跳过。"""
    out: list[str] = []
    for p in sorted(data_dir.iterdir()):
        if p.suffix.lower() != ".vfs" or not p.is_file():
            continue
        try:
            with p.open("rb") as f:
                if f.read(4) == MAGIC:
                    out.append(p.name)
        except OSError:
            continue
    return out


def open_vfs(data_dir: Path, name: str) -> bytes:
    p = data_dir / name
    if not p.is_file():
        raise VFSError(f"no such VFS: {p}")
    return p.read_bytes()


def cmd_list(args: argparse.Namespace) -> int:
    data_dir = Path(args.data)
    names = [args.vfs] if args.vfs else list_vfs_files(data_dir)
    out = []
    for name in names:
        info = parse_vfs(open_vfs(data_dir, name))
        out.append({
            "file": name,
            "banner": info["banner"],
            "dir_offset": info["dir_offset"],
            "dir_end": info["dir_end"],
            "count": info["count"],
            "size": info["size"],
            "entries": info["entries"],
        })
        if not args.json:
            print(f"== {name}  {info['count']} entries  {info['size']} bytes  banner={info['banner']!r}")
            print(f"   dir {info['dir_offset']}..{info['dir_end']}, data starts 0x{info['dir_end']:X}")
            for e in info["entries"]:
                mark = "" if e["inline"] else "  [external]"
                print(f"   {e['index']:4d}  {e['name']:<16}  size={e['size']:9d}  "
                      f"off=0x{e['offset']:08X}{mark}")
    if args.json:
        print(json.dumps(out, ensure_ascii=False, indent=2))
    return 0


def cmd_catalog(args: argparse.Namespace) -> int:
    data_dir = Path(args.data)
    catalog = []
    for name in list_vfs_files(data_dir):
        data = open_vfs(data_dir, name)
        info = parse_vfs(data)
        item = {k: v for k, v in info.items() if k != "entries"}
        item["file"] = name
        item["nested"] = []
        for rel, e, blob in walk(data, name):
            item["nested"].append({
                "path": rel,
                "size": e["size"],
                "offset": e["offset"],
                "inline": e["inline"],
                "is_vfs": blob is not None and blob[:4] == MAGIC,
            })
        catalog.append(item)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(catalog, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"wrote {out} ({len(catalog)} top-level VFS, "
          f"{sum(len(x['nested']) for x in catalog)} entries incl. nested)")
    return 0


def cmd_extract(args: argparse.Namespace) -> int:
    data_dir = Path(args.data)
    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)
    names = list_vfs_files(data_dir) if args.all else ([args.vfs] if args.vfs else [])
    if not names:
        raise VFSError("give --vfs NAME or --all")
    rx = re.compile(args.filter, re.I) if args.filter else None
    ext = {x.lower().lstrip(".") for group in (args.ext or []) for x in group}
    n = skipped = 0
    for name in names:
        data = open_vfs(data_dir, name)
        top = _safe_name(name)
        for rel, e, blob in walk(data, top):
            rel = rel.replace(top + "/", "", 1)
            if not e["inline"] or blob is None:
                skipped += 1
                continue
            if rx and not rx.search(rel):
                continue
            if ext and rel.rsplit(".", 1)[-1].lower() not in ext:
                continue
            dst = out_dir / rel
            # A nested VFS container is yielded as a file *before* its children;
            # if a child needs it as a directory, the raw container file is
            # redundant (its contents are extracted as a tree) - replace it.
            if dst.parent.exists() and dst.parent.is_file():
                dst.parent.unlink()
            dst.parent.mkdir(parents=True, exist_ok=True)
            dst.write_bytes(blob)
            n += 1
            if args.verbose:
                print(f"{rel}  {len(blob)} bytes")
    print(f"extracted {n} files to {out_dir}" + (f", skipped {skipped} non-inline" if skipped else ""))
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--data", default=DEFAULT_DATA, help="游戏数据目录（默认 %(default)s）")
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("list", help="列出 VFS 目录项")
    p.add_argument("--vfs", help="只列一个 VFS（默认全部顶层 VFS）")
    p.add_argument("--json", action="store_true")
    p.set_defaults(func=cmd_list)

    p = sub.add_parser("catalog", help="写出完整目录 JSON")
    p.add_argument("--out", default=str(HERE / "analysis" / "vfs_catalog.json"))
    p.set_defaults(func=cmd_catalog)

    p = sub.add_parser("extract", help="提取条目")
    p.add_argument("--vfs", help="按顶层 VFS 文件名提取")
    p.add_argument("--all", action="store_true", help="提取所有顶层 VFS")
    p.add_argument("--filter", help="对相对路径做正则过滤")
    p.add_argument("--ext", action="append", nargs="+", help="按扩展名过滤，可重复或一次多个")
    p.add_argument("--out", default=str(HERE / "extracted"))
    p.add_argument("-v", "--verbose", action="store_true")
    p.set_defaults(func=cmd_extract)

    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except VFSError as ex:
        print(f"fdps_vfs: {ex}", file=sys.stderr)
        return 2
    except BrokenPipeError:
        sys.stdout.close()
        return 0


if __name__ == "__main__":
    raise SystemExit(main())
