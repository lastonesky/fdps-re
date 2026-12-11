#!/usr/bin/env python3
"""Byte-for-byte compare the C port of sub_5677D against the Python decoder.

The Python decoder is the independently derived oracle in fdps_saf_pixels.py.
Both decode the same real CEL/SAF frames to raw 8-bit indexed pixels.
"""

import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(HERE / "tools"))

from fdps_cel import parse as parse_cel          # noqa: E402
from fdps_saf import parse as parse_saf          # noqa: E402
from fdps_saf_pixels import rle_decode           # noqa: E402


def c_decode(cel_path: Path, frame: int, out: Path) -> bytes:
    exe = HERE / "reconstruct" / "fdps_rle_check"
    subprocess.run([str(exe), str(cel_path), str(frame), str(out)], check=True,
                   cwd=HERE / "reconstruct")
    return out.read_bytes()


def check_cel(path: Path, frames: list[int]) -> list[dict]:
    data = path.read_bytes()
    info = parse_cel(data)
    w, h = info["width"], info["height"]
    results = []
    with tempfile.TemporaryDirectory() as td:
        for i in frames:
            if i >= len(info["frames"]):
                continue
            f = info["frames"][i]
            blob = data[f["start"]:f["end"]]
            py, used = rle_decode(blob, w, h)
            out = Path(td) / f"f{i}.bin"
            c = c_decode(path, i, out)
            same = bytes(py) == c
            first = next((k for k in range(min(len(py), len(c))) if py[k] != c[k]), None)
            results.append({
                "file": path.name, "frame": i, "w": w, "h": h,
                "py_bytes": used, "c_bytes": len(c),
                "same": same, "first_diff": first,
            })
    return results


def main() -> int:
    samples = [
        (HERE / "extracted" / "FACE.CEL", [0, 1, 10, 63]),
        (HERE / "extracted" / "STSEL.CEL", [0, 1, 2]),
    ]
    all_results = []
    for path, frames in samples:
        if path.is_file():
            all_results += check_cel(path, frames)

    ok = all(r["same"] for r in all_results) if all_results else False
    for r in all_results:
        print(("PASS " if r["same"] else "FAIL ") +
              f"{r['file']}#{r['frame']} {r['w']}x{r['h']} "
              f"py_used={r['py_bytes']} c_out={r['c_bytes']} first_diff={r['first_diff']}")
    print("RLE decoder byte-exact:" , ok)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
