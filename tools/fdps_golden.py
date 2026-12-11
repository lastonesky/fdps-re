#!/usr/bin/env python3
"""Golden snapshot comparison for the FDPS faithful reconstruction.

Usage:
    python3 tools/fdps_golden.py selftest
    python3 tools/fdps_golden.py compare --scene title
    python3 tools/fdps_golden.py compare --a golden.png --b actual.png
    python3 tools/fdps_golden.py report

Golden snapshots live in analysis/golden/<scene>.png (recorded from DOSBox-X).
Reconstructed snapshots live in reconstruct/shots/<scene>.png.
"""

from __future__ import annotations

import argparse
import json
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent.parent
GOLDEN = HERE / "analysis" / "golden"
ACTUAL = HERE / "reconstruct" / "shots"
SCENARIOS = GOLDEN / "scenarios.json"


def load_image(path: Path) -> np.ndarray:
    with Image.open(path) as im:
        return np.asarray(im.convert("RGB"), dtype=np.int16)


def image_diff(a: np.ndarray, b: np.ndarray) -> dict:
    if a.shape != b.shape:
        return {
            "same": False,
            "reason": "shape mismatch",
            "golden_shape": list(a.shape),
            "actual_shape": list(b.shape),
        }
    d = np.abs(a - b)
    mask = np.any(d != 0, axis=2)
    n = int(mask.sum())
    result = {
        "same": n == 0,
        "different_pixels": n,
        "total_pixels": int(mask.size),
        "max_channel_diff": int(d.max()),
    }
    if n:
        ys, xs = np.nonzero(mask)
        result["first_difference_xy"] = [int(xs[0]), int(ys[0])]
    return result


def compare_files(a: Path, b: Path) -> dict:
    if not a.is_file():
        return {"same": False, "error": f"missing golden: {a}"}
    if not b.is_file():
        return {"same": False, "error": f"missing actual: {b}"}
    result = image_diff(load_image(a), load_image(b))
    result["golden"] = str(a)
    result["actual"] = str(b)
    return result


def compare_scene(name: str) -> dict:
    result = compare_files(GOLDEN / f"{name}.png", ACTUAL / f"{name}.png")
    result["scene"] = name
    return result


def selftest() -> int:
    with tempfile.TemporaryDirectory() as td:
        t = Path(td)
        a = np.zeros((8, 8, 3), dtype=np.uint8)
        a[2, 3] = [255, 0, 0]
        Image.fromarray(a).save(t / "a.png")
        Image.fromarray(a).save(t / "b.png")
        c = a.copy()
        c[4, 5, 1] = 77
        Image.fromarray(c).save(t / "c.png")
        identical = compare_files(t / "a.png", t / "b.png")
        modified = compare_files(t / "a.png", t / "c.png")
        ok = identical["same"] and not modified["same"] and modified["different_pixels"] == 1
        print(json.dumps({"identical": identical, "modified": modified, "ok": ok}, indent=2))
    return 0 if ok else 1


def record_check() -> int:
    """Verify the recorded golden set is intact and 320x200."""
    if not SCENARIOS.is_file():
        print(f"missing {SCENARIOS}", file=sys.stderr)
        return 2
    manifest = json.loads(SCENARIOS.read_text(encoding="utf-8"))
    rows = []
    for s in manifest["scenarios"]:
        p = GOLDEN / (s["name"] + ".png")
        if not p.is_file():
            rows.append({"scene": s["name"], "status": "MISSING"})
            continue
        with Image.open(p) as im:
            a = np.asarray(im.convert("RGB"))
        ok = a.shape == (200, 320, 3)
        rows.append({"scene": s["name"], "status": "OK" if ok else "BAD_SIZE",
                     "shape": list(a.shape), "bytes": p.stat().st_size})
    print(json.dumps(rows, ensure_ascii=False, indent=2))
    return 0 if all(r["status"] == "OK" for r in rows
                    if r["scene"] in {s["name"] for s in manifest["scenarios"]
                                      if s.get("verified_pixel_stable")}) else 1


def report() -> int:
    if not SCENARIOS.is_file():
        print(f"missing {SCENARIOS}", file=sys.stderr)
        return 2
    manifest = json.loads(SCENARIOS.read_text(encoding="utf-8"))
    rows = []
    for s in manifest["scenarios"]:
        golden_exists = (GOLDEN / (s["name"] + ".png")).is_file()
        r = compare_scene(s["name"])
        status = "PASS" if r.get("same") else (
            "NO_GOLDEN" if not golden_exists and "missing golden" in str(r.get("error", ""))
            else "FAIL")
        rows.append({
            "scene": s["name"],
            "description": s.get("description", ""),
            "golden": "recorded" if golden_exists else s.get("status", "needs_recording"),
            "status": status,
            "detail": r.get("error") or r.get("different_pixels"),
        })
    print(json.dumps(rows, ensure_ascii=False, indent=2))
    return 0 if all(r["status"] == "PASS" for r in rows) else 1


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="cmd", required=True)

    sub.add_parser("selftest")
    sub.add_parser("record-check")
    sub.add_parser("report")

    c = sub.add_parser("compare")
    c.add_argument("--scene")
    c.add_argument("--a", type=Path)
    c.add_argument("--b", type=Path)

    rec = sub.add_parser("record")
    rec.add_argument("--scene", required=True)
    rec.add_argument("--keys", default=None)
    rec.add_argument("--warmup", type=float, default=None)
    rec.add_argument("--out", type=Path)

    args = p.parse_args()

    if args.cmd == "selftest":
        return selftest()
    if args.cmd == "record-check":
        return record_check()
    if args.cmd == "report":
        return report()
    if args.cmd == "compare":
        if args.scene:
            r = compare_scene(args.scene)
        elif args.a and args.b:
            r = compare_files(args.a, args.b)
        else:
            p.error("compare needs --scene or --a/--b")
        print(json.dumps(r, ensure_ascii=False, indent=2))
        return 0 if r.get("same") else 1
    if args.cmd == "record":
        import subprocess

        manifest = json.loads(SCENARIOS.read_text(encoding="utf-8"))
        sc = next((s for s in manifest["scenarios"] if s["name"] == args.scene), None)
        if sc is None:
            print(f"unknown scene {args.scene}", file=sys.stderr)
            return 2
        cmd = [sys.executable, str(HERE / "tools" / "fdps_golden_record.py"),
               "record", "--scene", args.scene,
               "--keys", args.keys if args.keys is not None else sc.get("keys", ""),
               "--warmup", str(args.warmup if args.warmup is not None
                               else manifest.get("defaults", {}).get("warmup", 14))]
        if args.out:
            cmd += ["--out", str(args.out)]
        return subprocess.call(cmd)
    return 2


if __name__ == "__main__":
    sys.exit(main())
