#!/bin/bash
PY=~/workspace/airreps/decomp-tools/venv/bin/python
DAEMON=/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run
RAW=~/workspace/airreps/os-wt/decomp/cwork/os/C/raw
for wt in os-old-wt os-wt; do
  lbl=$([ "$wt" = os-old-wt ] && echo old || echo new)
  echo "=== cover_groundtruth $lbl $(date +%T) ==="
  (cd ~/workspace/airreps/$wt && timeout 1500 $PY decomp/tools/gm/cover_groundtruth.py > $RAW/cover-groundtruth-$lbl.log 2>&1; echo "rc=$? cover_groundtruth $lbl")
  cp ~/workspace/airreps/$wt/decomp/tools/gm/cover-groundtruth.json $RAW/cover-groundtruth-$lbl.json 2>/dev/null || echo "no GT json $lbl"
  if [ -f ~/workspace/airreps/$wt/decomp/tools/gm/cover-groundtruth.json ]; then
    echo "=== cover_parity $lbl $(date +%T) ==="
    (cd ~/workspace/airreps/$wt && timeout 900 env AE2RUN_BIN=$DAEMON $PY decomp/tools/gm/cover_parity.py > $RAW/cover-parity-$lbl.log 2>&1; echo "rc=$? cover_parity $lbl")
    cp ~/workspace/airreps/$wt/decomp/tools/gm/cover-parity.json $RAW/cover-parity-$lbl-run.json 2>/dev/null || echo "no cover-parity json $lbl"
  fi
done
echo COVER_ALLDONE
