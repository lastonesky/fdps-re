"""Export the complete FDPS static-analysis corpus from the IDA database.

Run inside an IDA Python session (or via the IDA MCP `execute_python` tool):

    exec(compile(open('<REPO>/tools/fdps_ida_export.py').read(),
                 'fdps_ida_export.py', 'exec'), globals())

The `run(db)` entry point is called automatically by the IDA MCP bridge.
Outputs go to <REPO>/analysis/decomp/: one .asm.txt and one .c per function,
plus index.json. Set FDPS_REPO to override the repository location.
"""

import json
import os
from pathlib import Path

REPO = Path(os.environ.get("FDPS_REPO", str(Path(__file__).resolve().parent.parent)))
OUT = REPO / "analysis" / "decomp"


def _safe_name(name):
    return "".join(c if c.isalnum() or c in "_-" else "_" for c in name)


def run(db):
    OUT.mkdir(parents=True, exist_ok=True)
    funcs = list(db.functions.get_all())
    index = []
    ok = failed = 0

    for i, func in enumerate(funcs):
        ea = func.start_ea
        try:
            name = db.functions.get_name(func)
        except Exception:
            name = "sub_%X" % ea
        try:
            sig = db.functions.get_signature(func)
        except Exception:
            sig = ""
        stem = "%06X" % ea

        try:
            asm = db.functions.get_disassembly(func)
        except Exception as e:
            asm = ["; disassembly failed: %r" % (e,)]
        (OUT / (stem + ".asm.txt")).write_text(
            "; %s  @0x%X-0x%X\n%s\n"
            % (name, ea, func.end_ea, "\n".join(asm)),
            encoding="utf-8",
        )

        rec = {
            "ea": ea,
            "end": func.end_ea,
            "name": name,
            "signature": sig,
            "asm": stem + ".asm.txt",
        }
        try:
            pseudo = db.functions.get_pseudocode(func).to_text()
            (OUT / (stem + ".c")).write_text(
                "// %s  @0x%X-0x%X\n// Hex-Rays decompilation, verbatim.\n%s\n"
                % (name, ea, func.end_ea, "\n".join(pseudo)),
                encoding="utf-8",
            )
            rec["pseudocode"] = stem + ".c"
            rec["decompiled"] = True
            ok += 1
        except Exception as e:
            reason = "Hex-Rays failed: %r" % (e,)
            (OUT / (stem + ".c")).write_text(
                "// %s  @0x%X-0x%X\n// %s\n" % (name, ea, func.end_ea, reason),
                encoding="utf-8",
            )
            rec["pseudocode"] = stem + ".c"
            rec["decompiled"] = False
            rec["error"] = reason
            failed += 1

        index.append(rec)
        if (i + 1) % 100 == 0:
            print("exported %d/%d functions" % (i + 1, len(funcs)))

    (OUT / "index.json").write_text(
        json.dumps(
            {
                "source": "FDPS.EXE.i64",
                "count": len(index),
                "decompiled": ok,
                "failed": failed,
                "functions": index,
            },
            ensure_ascii=False,
            indent=2,
        ),
        encoding="utf-8",
    )
    result = {"count": len(index), "decompiled": ok, "failed": failed, "out": str(OUT)}
    print(result)
    return result
