#!/bin/bash
PY=~/workspace/airreps/decomp-tools/venv/bin/python
DAEMON=/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run
RAW=~/workspace/airreps/os-wt/decomp/cwork/os/C/raw
for wt in os-old-wt os-wt; do
  lbl=$([ "$wt" = os-old-wt ] && echo old || echo new)
  echo "=== formed_parity $lbl $(date +%T) ==="
  (cd ~/workspace/airreps/$wt && timeout 1200 env AE2RUN_BIN=$DAEMON $PY decomp/tools/gm/formed_parity.py > $RAW/formed-parity-$lbl.log 2>&1; echo "rc=$? formed_parity $lbl")
  cp ~/workspace/airreps/$wt/decomp/tools/gm/formed-parity-progress.json $RAW/formed-parity-progress-$lbl-run.json 2>/dev/null || echo "no progress file $lbl"
  cp ~/workspace/airreps/$wt/decomp/tools/gm/formed-parity.json $RAW/formed-parity-$lbl-run.json 2>/dev/null || echo "no parity json $lbl (timed out before final write)"
done
echo PARITY_ALLDONE
