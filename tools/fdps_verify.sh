#!/bin/sh
# One-command regression: corpus -> build -> unit tests -> golden framework.
set -e
cd "$(dirname "$0")/.."

# Prefer the project venv (install numpy there); fall back to system python3.
if [ -x .venv/bin/python ]; then
    PY=.venv/bin/python
else
    PY=python3
fi

$PY tools/fdps_golden.py selftest > /dev/null
$PY tools/fdps_golden.py record-check > /dev/null
make -C reconstruct clean > /dev/null
make -C reconstruct > /dev/null
make -C reconstruct check > /dev/null
make -C reconstruct rle-verify > /dev/null
make -C reconstruct container-verify > /dev/null
make -C reconstruct title-golden > /dev/null
make -C reconstruct harness-golden > /dev/null
$PY - <<'PY'
import json
from pathlib import Path
d = json.load(open('analysis/decomp/index.json'))
print('corpus: %d functions, %d decompiled, %d failed' % (d['count'], d['decompiled'], d['failed']))
m = json.load(open('analysis/golden/scenarios.json'))
rec = [s['name'] for s in m['scenarios'] if (Path('analysis/golden') / (s['name'] + '.png')).is_file()]
print('golden: %d/%d scenes recorded: %s' % (len(rec), len(m['scenarios']), ', '.join(rec)))
PY
echo 'FDPS verification OK: 690 CEL/SAF/FON byte-exact; title golden 0/64000 pixel diff; other scenes still pending'
