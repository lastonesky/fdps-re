#!/usr/bin/env python3
"""fdps_cd.py - 解析外传 CD CUE/BIN：音轨提取 + ISO9660 数据轨提取。

CUE 里 TRACK 01 是 MODE1/2352 数据轨，其余 AUDIO 轨每扇区 2352 字节，
本身就是 44.1kHz 16-bit 立体声 PCM（无 header），直接拼上 WAV 头即可。

用法：
  python3 tools/fdps_cd.py info /home/ted/Projects/fdps-re/FDPS/CD/DISK_A.cue
  python3 tools/fdps_cd.py audio /home/ted/Projects/fdps-re/FDPS/CD/DISK_A.cue --out analysis/cd_audio/A
  python3 tools/fdps_cd.py iso /home/ted/Projects/fdps-re/FDPS/CD/DISK_A.bin --out analysis/cd_iso/A
  python3 tools/fdps_cd.py all --dir /home/ted/Projects/fdps-re/FDPS/CD --out analysis/cd
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
import wave
from pathlib import Path
from typing import Any

SECTOR = 2352
USER = 2048
USER_OFF = 16
SAMPLE_RATE = 44100


class CDError(Exception):
    pass


def parse_cue(path: str | Path) -> dict[str, Any]:
    txt = Path(path).read_text(encoding="utf-8", errors="replace")
    p = Path(path)
    m = re.search(r'FILE\s+"([^"]+)"\s+BINARY', txt, re.I)
    if not m:
        raise CDError(f"no FILE ... BINARY in {path}")
    bin_path = p.parent / m.group(1)
    if not bin_path.is_file():
        raise CDError(f"missing BIN: {bin_path}")
    tracks = []
    cur: dict[str, Any] | None = None
    for line in txt.splitlines():
        m = re.search(r"TRACK\s+(\d+)\s+(\S+)", line, re.I)
        if m:
            cur = {"number": int(m.group(1)), "type": m.group(2).upper(), "lba": None}
            tracks.append(cur)
            continue
        m = re.search(r"INDEX\s+01\s+(\d+):(\d+):(\d+)", line)
        if m and cur is not None:
            mm, ss, ff = (int(x) for x in m.groups())
            cur["lba"] = (mm * 60 + ss) * 75 + ff
    if not tracks or any(t["lba"] is None for t in tracks):
        raise CDError(f"bad CUE track list: {path}")
    size = bin_path.stat().st_size
    nsec = size // SECTOR
    for i, t in enumerate(tracks):
        t["start_byte"] = t["lba"] * SECTOR
        t["end_lba"] = tracks[i + 1]["lba"] if i + 1 < len(tracks) else nsec
        t["sectors"] = t["end_lba"] - t["lba"]
        t["duration"] = t["sectors"] / 75.0
    return {"cue": str(p), "bin": str(bin_path), "size": size, "tracks": tracks}


def cmd_info(a: argparse.Namespace) -> int:
    x = parse_cue(a.cue)
    print(f"{a.cue} -> {x['bin']} ({x['size']} bytes, {x['size']//SECTOR} sectors)")
    for t in x["tracks"]:
        print(f"  track {t['number']:2d} {t['type']:<12} LBA {t['lba']:7d}..{t['end_lba']:7d} "
              f"sectors={t['sectors']:6d}  {t['duration']:7.2f}s")
    return 0


def cmd_audio(a: argparse.Namespace) -> int:
    x = parse_cue(a.cue)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    bin_path = Path(x["bin"])
    written = 0
    with bin_path.open("rb") as f:
        for t in x["tracks"]:
            if t["type"] != "AUDIO" or t["sectors"] <= 0:
                continue
            if a.track and t["number"] not in a.track:
                continue
            f.seek(t["start_byte"])
            data = f.read(t["sectors"] * SECTOR)
            if len(data) != t["sectors"] * SECTOR:
                raise CDError(f"track {t['number']} short read")
            p = out / f"track{t['number']:02d}.wav"
            with wave.open(str(p), "wb") as w:
                w.setnchannels(2)
                w.setsampwidth(2)
                w.setframerate(SAMPLE_RATE)
                w.writeframes(data)
            written += 1
            if a.verbose:
                print(f"wrote {p} ({t['duration']:.2f}s)")
    print(f"wrote {written} WAV tracks to {out}")
    return 0


def _read_sector(f, lba: int) -> bytes:
    f.seek(lba * SECTOR + USER_OFF)
    d = f.read(USER)
    if len(d) != USER:
        raise CDError(f"short read at LBA {lba}")
    return d


def _parse_dir_record(d: bytes, off: int) -> tuple[dict[str, Any], int] | None:
    if off >= len(d):
        return None
    ln = d[off]
    if ln == 0:
        return None
    if off + ln > len(d):
        raise CDError(f"directory record overruns at {off}")
    lba = struct.unpack_from("<I", d, off + 2)[0]
    size = struct.unpack_from("<I", d, off + 10)[0]
    flags = d[off + 25]
    idlen = d[off + 32]
    name = d[off + 33:off + 33 + idlen].decode("ascii", "replace").split("\x00", 1)[0].strip()
    return {"lba": lba, "size": size, "dir": bool(flags & 0x02), "name": name, "record_len": ln}, off + ln


def parse_iso(bin_path: str | Path) -> dict[str, Any]:
    p = Path(bin_path)
    with p.open("rb") as f:
        pvd = _read_sector(f, 16)
    if pvd[0] != 1 or pvd[1:6] != b"CD001":
        raise CDError(f"not ISO9660: {p}")
    vol = pvd[40:72].decode("ascii", "replace").strip()
    root_rec, _ = _parse_dir_record(pvd, 156)  # type: ignore[misc]
    if root_rec is None:
        raise CDError("no root directory record in PVD")
    return {"bin": str(p), "volume": vol, "root_lba": root_rec["lba"],
            "root_size": root_rec["size"]}


def _walk_iso(f, lba: int, size: int, prefix: str, files: list[dict[str, Any]], depth: int = 0) -> None:
    if depth > 12:
        return
    nsec = (size + USER - 1) // USER
    data = b"".join(_read_sector(f, lba + i) for i in range(nsec))
    off = 0
    while True:
        r = _parse_dir_record(data, off)
        if r is None:
            break
        rec, off = r
        name = rec["name"]
        if not name or name in (".", "..") or ord(name[0]) < 2:
            off = r[1]
            continue
        rel = f"{prefix}/{name}" if prefix else name
        if rec["dir"]:
            _walk_iso(f, rec["lba"], rec["size"], rel, files, depth + 1)
        else:
            files.append({"path": rel, "lba": rec["lba"], "size": rec["size"]})


def cmd_iso(a: argparse.Namespace) -> int:
    info = parse_iso(a.bin)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    files: list[dict[str, Any]] = []
    with Path(info["bin"]).open("rb") as f:
        _walk_iso(f, info["root_lba"], info["root_size"], "", files)
        for e in files:
            rel = e["path"].lstrip("/").replace(";1", "")
            dst = out / rel
            dst.parent.mkdir(parents=True, exist_ok=True)
            nsec = (e["size"] + USER - 1) // USER
            blob = b"".join(_read_sector(f, e["lba"] + i) for i in range(nsec))[:e["size"]]
            dst.write_bytes(blob)
    manifest = out / "iso_files.json"
    manifest.write_text(json.dumps({"volume": info["volume"], "files": files},
                                   ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"volume={info['volume']!r} extracted {len(files)} files to {out}")
    return 0


def cmd_all(a: argparse.Namespace) -> int:
    d = Path(a.dir)
    out = Path(a.out)
    for tag in ("A", "B"):
        cue = d / f"DISK_{tag}.cue"
        binp = d / f"DISK_{tag}.bin"
        if not cue.is_file() or not binp.is_file():
            print(f"skip DISK_{tag}: missing", file=sys.stderr)
            continue
        cmd_audio(argparse.Namespace(cue=str(cue), out=str(out / "audio" / tag),
                                     track=None, verbose=False))
        cmd_iso(argparse.Namespace(bin=str(binp), out=str(out / "iso" / tag)))
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("info")
    p.add_argument("cue")
    p.set_defaults(func=cmd_info)
    p = sub.add_parser("audio")
    p.add_argument("cue")
    p.add_argument("--out", required=True)
    p.add_argument("--track", type=int, action="append")
    p.add_argument("-v", "--verbose", action="store_true")
    p.set_defaults(func=cmd_audio)
    p = sub.add_parser("iso")
    p.add_argument("bin")
    p.add_argument("--out", required=True)
    p.set_defaults(func=cmd_iso)
    p = sub.add_parser("all")
    p.add_argument("--dir", default="/home/ted/Projects/fdps-re/FDPS/CD")
    p.add_argument("--out", default="/home/ted/Projects/fdps-re/analysis/cd")
    p.set_defaults(func=cmd_all)
    args = ap.parse_args(argv)
    try:
        return args.func(args)
    except (CDError, OSError, struct.error) as ex:
        print(f"fdps_cd: {ex}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
