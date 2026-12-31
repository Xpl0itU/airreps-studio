#!/bin/bash
PY=~/workspace/airreps/decomp-tools/venv/bin/python
DAEMON=/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run
RAW=~/workspace/airreps/os-wt/decomp/cwork/os/C/raw
for wt in os-old-wt os-wt; do
  lbl=$([ "$wt" = os-old-wt ] && echo old || echo new)
  echo "=== failprobe $lbl $(date +%T) ==="
  (cd ~/workspace/airreps/$wt && AE2RUN_BIN=$DAEMON $PY decomp/tools/gm/formed_failprobe.py > $RAW/failprobe-$lbl.log 2>&1; echo "rc=$? failprobe $lbl")
done
echo FAILPROBE_ALLDONE
