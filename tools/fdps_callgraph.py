#!/usr/bin/env python3
"""Build FDPS call graph from the verbatim decompilation and rank port candidates.

Sources of truth (no guessing):
  - analysis/decomp/<EA>.c  : Hex-Rays pseudocode, calls extracted verbatim
  - analysis/decomp/index.json : function inventory
  - reconstruct/*.c          : which functions are already ported (have a definition)
  - reconstruct/stubs.c      : explicit abort stubs

Usage:
  python3 tools/fdps_callgraph.py            # ranked port queue
  python3 tools/fdps_callgraph.py --detail sub_30F80
"""
import argparse
import json
import os
import re
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEC = os.path.join(ROOT, 'analysis', 'decomp')
REC = os.path.join(ROOT, 'reconstruct')

CALL_RE = re.compile(r'\b(sub_[0-9A-Fa-f]+|funcs_[0-9A-Fa-f]+)\s*\(')
# A definition is a return-type + name(...) whose body starts with { (possibly
# after a multi-line signature). Declarations end with ; and are NOT definitions.
DEF_RE = re.compile(
    r'(?m)^\s*(?!(?:return|if|while|else|switch|case|for|do|extern)\b)'
    r'(?:[A-Za-z_]\w*\s+)+[\*\s]*'
    r'(sub_[0-9A-Fa-f]+|funcs_[0-9A-Fa-f]+)\s*\([^;{}]*\)\s*\{')


def load_index():
    idx = json.load(open(os.path.join(DEC, 'index.json')))
    name_by_file, ea_by_name, meta = {}, {}, {}
    for f in idx['functions']:
        pc = f.get('pseudocode')
        if not pc:
            continue
        name_by_file[pc] = f['name']
        ea_by_name[f['name']] = f['ea']
        meta[f['name']] = f
    return name_by_file, ea_by_name, meta


def build_graph(name_by_file):
    callers = defaultdict(set)   # callee -> callers
    callees = defaultdict(set)   # caller -> callees
    for fn in sorted(os.listdir(DEC)):
        if not fn.endswith('.c'):
            continue
        caller = name_by_file.get(fn)
        if not caller:
            continue
        text = open(os.path.join(DEC, fn), errors='replace').read()
        for m in CALL_RE.finditer(text):
            callee = m.group(1)
            if callee == caller:
                continue
            callees[caller].add(callee)
            callers[callee].add(caller)
    return callers, callees


def recon_status():
    reconstructed, stub_names = set(), set()
    for fn in sorted(os.listdir(REC)):
        if not fn.endswith('.c'):
            continue
        text = open(os.path.join(REC, fn), errors='replace').read()
        if fn == 'stubs.c':
            # Only macro invocations STUB*(name,...) and real wrapper defs count;
            # skip comments and the macro definitions themselves.
            for line in text.splitlines():
                s = line.strip()
                if s.startswith('/*') or s.startswith('*') or s.startswith('//') or s.startswith('#define'):
                    continue
                for m in re.finditer(r'\b(sub_[0-9A-Fa-f]+|funcs_[0-9A-Fa-f]+)\b', s):
                    stub_names.add(m.group(1))
        else:
            # Strip block/line comments before matching definitions
            clean = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
            clean = re.sub(r'//[^\n]*', '', clean)
            for m in DEF_RE.finditer(clean):
                reconstructed.add(m.group(1))
    return reconstructed, stub_names


CRT_HINTS = ('malloc', 'free', 'memcpy', 'memset', 'memmove', 'memcmp', 'strlen',
             'strcmp', 'strcpy', 'sprintf', 'printf', 'fprintf', 'fopen', 'fclose',
             'fread', 'fwrite', 'fseek', 'qsort', 'atoi', 'atol', 'strupr', 'exit')


def classify_lib(name_by_file, ea_by_name, meta, all_funcs):
    """Flag functions that are CRT/compiler runtime, not game logic.
    Heuristics (evidenced from the decomp body): compiler-helper address range,
    MK_FP far-pointer arithmetic with many args, or bodies made only of CRT calls.
    """
    lib = set()
    # JUMPOUT thunks + platform/soft-float stragglers (evidenced from decomp):
    #   sub_3C8DE: JUMPOUT thunk
    #   sub_5172C: __usercall driver calling only 0x50xxx soft-float helpers
    #   sub_3CEED: Watcom filelength() platform extension, not portable libc
    lib.update({'sub_3C8DE', 'sub_5172C', 'sub_3CEED'})
    for f in all_funcs:
        ea = ea_by_name.get(f, 0)
        pc = meta[f].get('pseudocode')
        if not pc:
            continue
        text = open(os.path.join(DEC, pc), errors='replace').read()
        body = text.split('{', 1)[-1] if '{' in text else ''
        # Watcom soft-float runtime: whole 0x50000-0x50FFF segment (26 funcs)
        # are __usercall/__fastcall extended-real conversions/compare helpers.
        if 0x50000 <= ea < 0x51000:
            lib.add(f)
            continue
        # Compiler runtime cluster at 0x4E000+ (e.g. sub_4E9AC far-pointer string helpers)
        if 0x4E000 <= ea < 0x4F000 and 'MK_FP' in text:
            lib.add(f)
            continue
        # Body calls only CRT names, no game globals and no sub_ calls
        subs = set(CALL_RE.findall(body))
        if not subs and not re.search(r'\b(byte|dword|word)_\w+', body):
            if any(h in body for h in CRT_HINTS):
                lib.add(f)
    return lib


def readiness(c, callees, reconstructed, lib):
    """A function is READY if all of its callees are already reconstructed or CRT."""
    deps = [x for x in callees.get(c, ()) if x not in lib]
    blocked = [d for d in deps if d not in reconstructed]
    return (len(blocked) == 0), blocked


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--detail', metavar='FUNC')
    ap.add_argument('--top', type=int, default=30)
    ap.add_argument('--ready', action='store_true', help='list bottom-up READY functions')
    args = ap.parse_args()

    name_by_file, ea_by_name, meta = load_index()
    callers, callees = build_graph(name_by_file)
    reconstructed, stub_names = recon_status()
    all_funcs = set(ea_by_name)
    lib = classify_lib(name_by_file, ea_by_name, meta, all_funcs)

    if args.detail:
        f = args.detail
        print(f"== {f} @ 0x{ea_by_name.get(f, 0):X} ==")
        print("status:", "RECONSTRUCTED" if f in reconstructed else ("STUB" if f in stub_names else "TODO"))
        cs = sorted(callees.get(f, ()), key=lambda x: -len(callers.get(x, ())))
        print(f"\ncalls ({len(cs)}):")
        for c in cs:
            st = "R" if c in reconstructed else ("S" if c in stub_names else "-")
            print(f"  [{st}] {c:<14} fanin={len(callers.get(c, ())):3} 0x{ea_by_name.get(c, 0):X}")
        cc = sorted(callers.get(f, ()), key=lambda x: (x in reconstructed, x in stub_names))
        print(f"\ncalled by ({len(cc)}):")
        for c in cc:
            st = "R" if c in reconstructed else ("S" if c in stub_names else "-")
            print(f"  [{st}] {c:<14} 0x{ea_by_name.get(c, 0):X}")
        return

    all_funcs = set(ea_by_name)
    game_funcs = all_funcs - lib
    todo = sorted(game_funcs - reconstructed - stub_names)
    stubs = sorted(stub_names - lib)

    print(f"inventory: {len(all_funcs)} (game logic: {len(game_funcs)}, CRT/runtime: {len(lib)}) | "
          f"reconstructed: {len(reconstructed)} | explicit stubs: {len(stub_names)} | "
          f"game TODO: {len(todo)}")
    print(f"call edges: {sum(len(v) for v in callees.values())}")

    if args.ready:
        print("\n=== C. 自底向上：现在即可还原（所有被调函数已就绪）===")
        ready = []
        for c in todo + stubs:
            ok, blocked = readiness(c, callees, reconstructed, lib)
            if ok and callers.get(c):
                ready.append((len(callers[c]), c))
        for fanin, c in sorted(ready, reverse=True)[:args.top]:
            st = "STUB" if c in stub_names else "TODO"
            print(f"  {c:<14} 0x{ea_by_name.get(c,0):06X}  fanin={fanin:3}  "
                  f"calls_out={len(callees.get(c,())):2}  [{st}]")
        return

    # Breakpoints: functions called by already-porte d code that are still stubs/TODO
    print("\n=== A. 当前链路断点（被已还原函数调用、但仍是 STUB/TODO）===")
    bp = defaultdict(set)
    for parent in reconstructed:
        for c in callees.get(parent, ()):
            if c in stub_names or c in todo:
                bp[c].add(parent)
    for c, ps in sorted(bp.items(), key=lambda kv: (-len(kv[1]), kv[0])):
        st = "STUB" if c in stub_names else "TODO"
        plist = ",".join(sorted(ps)[:6])
        print(f"  {c:<14} 0x{ea_by_name.get(c,0):06X}  callers_from_recon={len(ps):2}  "
              f"total_fanin={len(callers.get(c,())):3}  [{st}]  <- {plist}")

    # High fan-in among all unported functions
    print(f"\n=== B. 全调用图高扇入未还原函数 TOP {args.top} ===")
    ranked = sorted(stub_names | set(todo),
                    key=lambda x: (-len(callers.get(x, ())), x))
    for c in ranked[:args.top]:
        st = "STUB" if c in stub_names else "TODO"
        recon_callers = len([p for p in callers.get(c, ()) if p in reconstructed])
        print(f"  {c:<14} 0x{ea_by_name.get(c,0):06X}  fanin={len(callers.get(c,())):3}  "
              f"from_recon={recon_callers:2}  calls_out={len(callees.get(c,())):2}  [{st}]")


if __name__ == '__main__':
    main()
