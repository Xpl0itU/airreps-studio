#!/bin/bash
# Task FV downstream chain: wait for fv_drive, then merge ->
# verify_band -> steer coverage-partials. Checkpointed tools
# throughout; safe to re-run.
set -u
cd ~/workspace/airreps/fork-rewrite/decomp
export PATH="/usr/lib/llvm-23/bin:/usr/bin:/bin:/usr/local/bin:$PATH"
export TMPDIR=$PWD/cwork/fv/tmp
mkdir -p "$TMPDIR"
PY=~/workspace/airreps/decomp-tools/venv/bin/python

while pgrep -f "fv_drive.py" > /dev/null; do sleep 60; done
echo "drive done: $(ls cwork/fv/probe-res | wc -l) records"

$PY cwork/tools/fv_probe.py --merge \
    --res-dir cwork/fv/probe-res \
    --out cwork/fv/results-fv-probe.json

$PY cwork/tools/verify_band.py \
    --merged cwork/fv/results-fv-probe.json \
    --out cwork/adjudication-fv-raw.json
echo "verify done"

$PY - <<'EOF'
import json
v = json.load(open("cwork/adjudication-fv-raw.json"))["adjudications"]
partials = [a for a, e in sorted(v.items())
            if e["extended_verdict"] == "PASS"
            and not e["adjudication"].startswith("confirmed")]
json.dump(partials, open("cwork/fv/partials.json", "w"))
print(f"{len(partials)} coverage-partials to steer")
EOF

$PY cwork/tools/fv_steer_run.py --addrs cwork/fv/partials.json \
    --out cwork/adjudication-fv-steer.json
echo "FV CHAIN COMPLETE"
