#!/usr/bin/env python3
"""Convert a reconstructed indexed frame + DAC dump to a 320x200 RGB PNG.

    python3 tools/fdps_shot.py reconstruct/shots/title

Reads <stem>.idx (64000 bytes of 8-bit palette indices) and <stem>.dac
(768 bytes of 6-bit VGA DAC values) and writes <stem>.png.
"""
from __future__ import annotations

import argparse
from pathlib import Path

import numpy as np
from PIL import Image


def to_png(stem: Path) -> int:
    idx_path = stem.with_suffix(".idx")
    dac_path = stem.with_suffix(".dac")
    out_path = stem.with_suffix(".png")
    idx = idx_path.read_bytes()
    dac = dac_path.read_bytes()
    if len(idx) != 320 * 200 or len(dac) != 256 * 3:
        raise ValueError("expected 64000 idx bytes and 768 dac bytes, got %d/%d"
                         % (len(idx), len(dac)))
    # VGA DAC is 6-bit; DOSBox expands to 8-bit as (v << 2) | (v >> 4).
    lut = np.asarray([[(dac[3 * i + c] << 2) | (dac[3 * i + c] >> 4)
                       for c in range(3)] for i in range(256)], dtype=np.uint8)
    pixels = lut[np.frombuffer(idx, dtype=np.uint8).reshape(200, 320)]
    Image.fromarray(pixels, "RGB").save(out_path)
    print("wrote %s" % out_path)
    return 0


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("stem", type=Path)
    a = p.parse_args()
    return to_png(a.stem)


if __name__ == "__main__":
    raise SystemExit(main())
