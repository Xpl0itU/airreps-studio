#!/bin/bash
# Sets (1)+(2) in os-wt: RS mode (composed daemon) and PY mode (mirror)
PY=~/workspace/airreps/decomp-tools/venv/bin/python
DAEMON=/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run
OUT=~/workspace/airreps/os-wt/decomp/cwork/os/B
cd ~/workspace/airreps/os-wt || exit 1
for addr in "$@"; do
  for mode in rs py; do
    f="$OUT/${addr}-${mode}.json"
    [ -s "$f" ] && { echo "SKIP $addr $mode (exists)"; continue; }
    echo "=== $addr $mode $(date +%T) ==="
    if [ "$mode" = rs ]; then
      AE2RUN_BIN=$DAEMON $PY decomp/cwork/tools/fn_diff_test.py $addr --corpora a,b --out "$f" > "$OUT/${addr}-${mode}.log" 2>&1
    else
      AE2RUN_CHAIN=0 AE2RUN_GROUND_TRUTH=1 $PY decomp/cwork/tools/fn_diff_test.py $addr --corpora a,b --out "$f" > "$OUT/${addr}-${mode}.log" 2>&1
    fi
    echo "rc=$? $addr $mode"; tail -2 "$OUT/${addr}-${mode}.log"
  done
done
echo ALLDONE
