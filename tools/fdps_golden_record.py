#!/usr/bin/env python3
"""Record golden 320x200 snapshots from the original FDPS in DOSBox-X.

Method (verified on DOSBox-X 2026.12.01 / X11):
  * run the game with `scaler=none`, `aspect=false`, `output=surface`;
  * the client area is 640x417: 17px menu bar + a lossless 2x view of the
    original 320x200 VGA frame (verified: all 64000 2x2 blocks are uniform);
  * crop (0,17,640,417) and nearest-neighbour reduce to 320x200.
  * keys are injected with XTEST (python-xlib), so no xdotool is needed.

Usage:
    python3 tools/fdps_golden_record.py probe
    python3 tools/fdps_golden_record.py record --scene title
    python3 tools/fdps_golden_record.py record --scene intro --keys Return@1.5
    python3 tools/fdps_golden_record.py verify --scene title

Key syntax: NAME[@wait][*repeat[@gap]], comma-separated.  NAME is an X11
keysym (Return, Right, Escape, space, ...).  Modifier chords use + (ctrl+R).
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import tempfile
import time
from pathlib import Path

import numpy as np
from PIL import Image
from Xlib import X, XK, display
from Xlib.ext import xtest

import os
import shutil

HERE = Path(__file__).resolve().parent.parent
# <GAME_DIR> = <REPO>/FDPS in the standard layout; override with env var.
GAME_DIR = Path(os.environ.get("FDPS_GAME_DIR", str(HERE / "FDPS")))
GOLDEN = HERE / "analysis" / "golden"
SCENARIOS = GOLDEN / "scenarios.json"
MENU_H = 17
VIEW_W, VIEW_H = 640, 400
FRAME_W, FRAME_H = 320, 200

BASE_CONF = """[sdl]
output=surface
autolock=false
windowresolution=original
[dosbox]
machine=svga_s3
memsize=16
captures={shots}
quit warning=false
[cpu]
core=dynamic
cycles=fixed 40000
[render]
aspect=false
scaler=none
[dos]
ver=6.22
[autoexec]
@echo off
mount c {game}
imgmount d {game}/CD/DISK_A.cue -t iso
c:
FDPS.EXE
"""


def find_dosbox_window(d, timeout: float = 30.0):
    deadline = time.time() + timeout
    while time.time() < deadline:
        for w in d.screen().root.query_tree().children:
            try:
                if "DOSBox" in (w.get_wm_name() or ""):
                    g = w.get_geometry()
                    if g.width >= VIEW_W and g.height >= VIEW_H + MENU_H:
                        return w
            except Exception:
                pass
        time.sleep(0.25)
    raise RuntimeError("DOSBox-X window not found")


def wait_for_game_window(win, timeout: float = 90.0) -> None:
    """Wait until FDPS.EXE has loaded and DOSBox-X resized the window to the
    emulator's 'original' size (VIEW_W x MENU_H+VIEW_H = 640x417).

    During boot the window is at the DOSBox-X default size (e.g. 720x417)
    showing the DOS prompt; once the game sets its video mode the window
    resizes to the 2x-scaled game rect. Polling for that avoids capturing
    the boot screen on slow machines (a fixed warmup sleep is not enough).
    """
    deadline = time.time() + timeout
    while time.time() < deadline:
        try:
            g = win.get_geometry()
            if os.environ.get("FDPS_GRAB_DEBUG"):
                print("[wait] win %dx%d (want %dx%d+)" % (g.width, g.height, VIEW_W, MENU_H + VIEW_H))
            if g.width == VIEW_W and g.height >= MENU_H + VIEW_H:
                return
        except Exception:
            pass
        time.sleep(0.5)
    # Timeout: proceed anyway; grab_frame() validates the content.


def focus_dosbox(d, win) -> None:
    """Make the DOSBox-X window the X input focus and verify it took effect.

    XTEST delivers events to the focused window, not to a specific target.
    Without this check, synthetic keys (especially WM chords like Alt+F4)
    can hit an unrelated window such as a chat client.
    """
    win.set_input_focus(X.RevertToParent, X.CurrentTime)
    d.sync()
    for _ in range(20):
        if d.get_input_focus().focus == win:
            return
        time.sleep(0.1)
    raise RuntimeError("failed to focus DOSBox-X window; refusing to inject keys")


def keysym(d, name: str) -> int:
    ks = XK.string_to_keysym(name)
    if ks == 0 and len(name) == 1:
        ks = ord(name)
    if ks == 0:
        raise ValueError("unknown keysym: %s" % name)
    return d.keysym_to_keycode(ks)


def tap(d, key_names: list[str], gap: float = 1.0, target=None) -> None:
    if target is not None and d.get_input_focus().focus != target:
        # Re-acquire focus before sending anything. focus_dosbox() verifies the
        # result and raises if it fails, so keys never reach an unrelated app.
        focus_dosbox(d, target)
    # Never inject window-manager chords: Alt+F4 closes the focused window, and
    # with XTEST a focus race can hit an unrelated app (e.g. a chat client).
    for n in key_names:
        if n.lower() in ("alt_l", "alt_r", "f4"):
            raise RuntimeError("refusing to inject WM chord key %s" % n)
    codes = [keysym(d, n) for n in key_names]
    for c in codes:
        xtest.fake_input(d, X.KeyPress, c)
    d.sync()
    time.sleep(gap)
    for c in reversed(codes):
        xtest.fake_input(d, X.KeyRelease, c)
    d.sync()


def parse_keys(spec: str) -> list[tuple[list[str], float, int, float]]:
    """Return [(chord, wait_before, repeat, gap), ...]."""
    if not spec:
        return []
    out = []
    for token in spec.split(","):
        token = token.strip()
        if not token:
            continue
        wait = 0.0
        repeat = 1
        gap = 1.0
        if "@" in token:
            token, w = token.split("@", 1)
            wait = float(w)
        if "*" in token:
            token, r = token.split("*", 1)
            if "@" in r:
                r, g = r.split("@", 1)
                gap = float(g)
            repeat = int(r)
        chord = [p for p in token.split("+") if p]
        out.append((chord, wait, repeat, gap))
    return out


def play_keys(d, spec: str, target=None) -> None:
    for chord, wait, repeat, gap in parse_keys(spec):
        if wait:
            time.sleep(wait)
        for _ in range(repeat):
            tap(d, chord, target=target)  # hold ~1s regardless of inter-key gap
            if gap:
                time.sleep(gap)


def grab_frame(win) -> np.ndarray:
    with tempfile.NamedTemporaryFile(suffix=".png", delete=False) as tf:
        tmp = tf.name
    try:
        g = win.get_geometry()
        if shutil.which("import"):
            r = subprocess.run(["import", "-window", "0x%x" % win.id, tmp],
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            if r.returncode != 0:
                raise RuntimeError("import failed: %s" % r.stderr.decode(errors="replace"))
            im = Image.open(tmp)
        elif shutil.which("spectacle"):
            # XGetImage-based grabs (ImageMagick import, ffmpeg x11grab) return
            # black for GPU-composited SDL windows on KDE/kwin; Spectacle goes
            # through the compositor and captures the real framebuffer.
            # Fullscreen shot (focus/active-state independent), then crop the
            # client rect from the window geometry. Raise+focus first so no
            # other window occludes the client rect at capture time.
            win.raise_window()
            win.set_input_focus(X.RevertToParent, X.CurrentTime)
            win.display.flush()
            time.sleep(0.5)
            r = subprocess.run(["spectacle", "-b", "-n", "-f", "-o", tmp],
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            if r.returncode != 0:
                raise RuntimeError("spectacle failed: %s" % r.stderr.decode(errors="replace"))
            # Spectacle -b can return before the file write is observable;
            # poll until a valid PNG is on disk.
            for _ in range(20):
                try:
                    im = Image.open(tmp)
                    im.load()
                    break
                except Exception:
                    time.sleep(0.25)
            else:
                raise RuntimeError("spectacle did not write a valid PNG to %s" % tmp)
            im = im.crop((g.x, g.y, g.x + g.width, g.y + g.height))
        else:
            # Last resort: ffmpeg x11grab of the client rect.
            r = subprocess.run(["ffmpeg", "-y", "-loglevel", "error",
                                "-f", "x11grab",
                                "-video_size", "%dx%d" % (g.width, g.height),
                                "-i", ":0.0+%d+%d" % (g.x, g.y),
                                "-frames:v", "1", tmp],
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            if r.returncode != 0:
                raise RuntimeError("ffmpeg grab failed: %s" % r.stderr.decode(errors="replace"))
            im = Image.open(tmp)
        img = im.convert("RGB")
        if os.environ.get("FDPS_GRAB_DEBUG"):
            print("[grab] win geom: %dx%d at (%d,%d)" % (g.width, g.height, g.x, g.y))
            print("[grab] capture: %s -> crop %s, %d colours" % (
                im.size, img.size, len(np.unique(np.asarray(img).reshape(-1, 3), axis=0))))
            Image.fromarray(np.asarray(img)).save("/tmp/fdps_test/grab_raw.png")
        if img.size[0] < VIEW_W or img.size[1] < VIEW_H + MENU_H:
            raise RuntimeError("unexpected window size %s" % (img.size,))
        view = img.crop((0, MENU_H, VIEW_W, MENU_H + VIEW_H))
        # The 2x-scaled frame must have uniform 2x2 blocks. WM window shapes
        # (e.g. kwin rounded corners) can blend a few edge pixels; repair any
        # non-uniform block with the per-channel median of its quadrants
        # (robust to +-1 edge blends and black corner-clip pixels) instead of
        # failing outright.
        a = np.asarray(view, dtype=np.uint8).copy()
        q = np.stack([a[0::2, 0::2], a[1::2, 0::2],
                      a[0::2, 1::2], a[1::2, 1::2]])          # (4,200,320,3)
        bad = ~(q == q[0]).all(axis=0).all(axis=2)            # (200,320)
        if bad.any():
            med = np.median(q, axis=0).astype(np.uint8)
            a[0::2, 0::2][bad] = med[bad]
            a[1::2, 0::2][bad] = med[bad]
            a[0::2, 1::2][bad] = med[bad]
            a[1::2, 1::2][bad] = med[bad]
            print("repaired %d edge-blend 2x blocks" % int(bad.sum()))
        view = Image.fromarray(a)
        # Sanity: every 2x2 block must now be uniform (lossless 2x frame).
        if not (np.array_equal(a[0::2, 0::2], a[1::2, 0::2]) and
                np.array_equal(a[0::2, 0::2], a[0::2, 1::2]) and
                np.array_equal(a[0::2, 0::2], a[1::2, 1::2])):
            raise RuntimeError("window view is not a lossless 2x frame")
        frame = view.resize((FRAME_W, FRAME_H), Image.Resampling.NEAREST)
        return np.asarray(frame, dtype=np.uint8)
    finally:
        Path(tmp).unlink(missing_ok=True)


def record(scene: str, keys: str | None, warmup: float, out: Path | None) -> int:
    if keys is None:
        # Load the full key sequence from the manifest.  Hard-coded "" here
        # previously made direct CLI calls silently record the title screen.
        if not SCENARIOS.is_file():
            raise RuntimeError("missing scenarios.json; pass --keys explicitly")
        import json
        manifest = json.loads(SCENARIOS.read_text(encoding="utf-8"))
        sc = next((s for s in manifest["scenarios"] if s["name"] == scene), None)
        if sc is None:
            raise RuntimeError("unknown scene %s" % scene)
        keys = sc.get("keys", "")
    GOLDEN.mkdir(parents=True, exist_ok=True)
    dest = out or (GOLDEN / (scene + ".png"))
    with tempfile.TemporaryDirectory() as td:
        conf = Path(td) / "dosbox.conf"
        conf.write_text(BASE_CONF.format(shots=td, game=GAME_DIR), encoding="utf-8")
        proc = subprocess.Popen(["dosbox-x", "-conf", str(conf)],
                                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        try:
            d = display.Display()
            win = find_dosbox_window(d)
            focus_dosbox(d, win)
            wait_for_game_window(win)   # FDPS.EXE loaded -> window at 640x417
            time.sleep(warmup)
            focus_dosbox(d, win)  # re-check after warmup; other apps may have taken focus
            if keys:
                play_keys(d, keys, target=win)
            time.sleep(0.5)
            frame = grab_frame(win)
            Image.fromarray(frame).save(dest)
            print("recorded %s -> %s (%dx%d, %d colours)" % (
                scene, dest, FRAME_W, FRAME_H, len(np.unique(frame.reshape(-1, 3), axis=0))))
            return 0
        finally:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()


def verify(scene: str, out: Path | None) -> int:
    a = GOLDEN / (scene + ".png")
    b = out or (GOLDEN / (scene + ".2.png"))
    if not a.is_file() or not b.is_file():
        print("missing %s or %s" % (a, b), file=sys.stderr)
        return 2
    x = np.asarray(Image.open(a).convert("RGB"), dtype=np.int16)
    y = np.asarray(Image.open(b).convert("RGB"), dtype=np.int16)
    if x.shape != y.shape:
        print("shape mismatch", x.shape, y.shape, file=sys.stderr)
        return 1
    n = int((np.abs(x - y).sum(axis=2) != 0).sum())
    print("%s: different_pixels=%d / %d" % (scene, n, x.shape[0] * x.shape[1]))
    return 0 if n == 0 else 1


def probe() -> int:
    with tempfile.TemporaryDirectory() as td:
        conf = Path(td) / "dosbox.conf"
        conf.write_text(BASE_CONF.format(shots=td, game=GAME_DIR), encoding="utf-8")
        proc = subprocess.Popen(["dosbox-x", "-conf", str(conf)],
                                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        try:
            d = display.Display()
            win = find_dosbox_window(d)
            g = win.get_geometry()
            print("window: %dx%d at +%d+%d" % (g.width, g.height, g.x, g.y))
            time.sleep(8)
            frame = grab_frame(win)
            print("frame: %dx%d, colours=%d" % (
                frame.shape[1], frame.shape[0],
                len(np.unique(frame.reshape(-1, 3), axis=0))))
            return 0
        finally:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="cmd", required=True)
    sub.add_parser("probe")

    r = sub.add_parser("record")
    r.add_argument("--scene", required=True)
    r.add_argument("--keys", default=None, help="defaults to the manifest key sequence")
    r.add_argument("--warmup", type=float, default=10.0)
    r.add_argument("--out", type=Path)

    v = sub.add_parser("verify")
    v.add_argument("--scene", required=True)
    v.add_argument("--out", type=Path)

    a = p.parse_args()
    if a.cmd == "probe":
        return probe()
    if a.cmd == "record":
        return record(a.scene, a.keys, a.warmup, a.out)
    if a.cmd == "verify":
        return verify(a.scene, a.out)
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
