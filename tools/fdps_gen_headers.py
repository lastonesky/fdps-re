#!/usr/bin/env python3
"""fdps_gen_headers.py - 从 IDA 函数清单生成外传引擎骨架头文件。

生成 analysis/generated/fdps_funcs.h 与 fdps_map.h：
  - 已命名关键函数（主循环、VFS、资源绘制、调色板、存档等）
  - 全部 1353 个函数按地址的宏定义
  - 关键全局地址宏
  - LE 段基址

用法：
  python3 tools/fdps_gen_headers.py
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path

NAMED = {
    0x291F0: "fdps_main",
    0x29630: "fdps_resource_init",
    0x2A280: "fdps_title_screen",
    0x2A920: "fdps_game_over",
    0x2A110: "fdps_load_resource",
    0x2B870: "fdps_main_tick",
    0x30F80: "fdps_scene_dispatch",
    0x39940: "fdps_vfs_open",
    0x39820: "fdps_vfs_find",
    0x39700: "fdps_vfs_lookup",
    0x1FF30: "fdps_draw_dialogue",
    0x20580: "fdps_draw_portrait",
    0x20A40: "fdps_show_actor",
    0x177C0: "fdps_load_face_frame",
    0x2D930: "fdps_draw_sprite_rle",
    0x22F10: "fdps_set_palette",
    0x56627: "fdps_sav_deobfuscate",
    0x56608: "fdps_sav_checksum",
}

GLOBALS = {
    0x64030: "g_name_txt_entry_a",
    0x64034: "g_name_txt_entry_b",
    0x64108: "g_player_records",
    0x643D0: "g_fdetxt00_buf",
    0x643D4: "g_font_buf",
    0x643CC: "g_fde_pal",
    0x69CD8: "g_battle_records",
    0x69DA0: "g_game_state",
    0x69CF4: "g_scene_id",
    0x69D64: "g_vblank_counter",
    0x60120: "g_face_sprite",
    0x60438: "g_stack_top",
}

SEGMENTS = [(0x10000, 0x10000, "code"), (0x60000, 0x60000, "data"), (0x70000, 0x70000, "tail")]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--functions", default="/home/ted/Games/FDPS/fdps-re/analysis/ida_functions_full.json")
    ap.add_argument("--outdir", default="/home/ted/Games/FDPS/fdps-re/analysis/generated")
    a = ap.parse_args()

    funcs = json.loads(Path(a.functions).read_text(encoding="utf-8"))["functions"]
    out = Path(a.outdir)
    out.mkdir(parents=True, exist_ok=True)

    lines = ["#ifndef FDPS_FUNCS_H", "#define FDPS_FUNCS_H", "",
             "/* Auto-generated from IDA. Addresses are linear VM addresses. */", ""]
    for addr, name in sorted(NAMED.items()):
        lines.append(f"#define {name:<28} 0x{addr:05X}")
    lines += ["", "/* All IDA functions */", ""]
    for f in funcs:
        addr = f["addr"]
        if addr in NAMED:
            continue
        name = f["name"]
        if name.startswith("sub_") or name.startswith("loc_"):
            lines.append(f"#define F_{addr:05X} 0x{addr:05X}  /* {name} */")
    lines += ["", "#endif", ""]
    (out / "fdps_funcs.h").write_text("\n".join(lines), encoding="utf-8")

    lines = ["#ifndef FDPS_MAP_H", "#define FDPS_MAP_H", "",
             "/* LE object linear bases */", ""]
    for base, off, name in SEGMENTS:
        lines.append(f"#define FDPS_SEG_{name.upper():<6} 0x{base:05X}")
    lines += ["", "/* Key globals */", ""]
    for addr, name in sorted(GLOBALS.items()):
        lines.append(f"#define {name:<28} 0x{addr:05X}")
    lines += ["", "#endif", ""]
    (out / "fdps_map.h").write_text("\n".join(lines), encoding="utf-8")

    print(f"wrote {out/'fdps_funcs.h'} ({len(funcs)} functions) and {out/'fdps_map.h'}")


if __name__ == "__main__":
    main()
