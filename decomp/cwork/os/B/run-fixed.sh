#!/bin/bash
# Set (3): fixed twins in their OC batch worktrees, mirror overlaid from os-wt.
PY=~/workspace/airreps/decomp-tools/venv/bin/python
OCDAEMON=/home/hatch/workspace/airreps/oc-wt/decomp/tools/ae2run/target-v2/release/ae2run
OUT=~/workspace/airreps/os-wt/decomp/cwork/os/B
MIRROR=~/workspace/airreps/os-wt/decomp/cwork/tools/ae2_probe.py
run_one () { # wt addr tag
  local wt=$1 addr=$2 tag=$3
  cd "$wt" || return 1
  cp "$MIRROR" decomp/cwork/tools/ae2_probe.py
  for mode in rs py; do
    f="$OUT/${addr}-fixed-${mode}.json"
    if [ -s "$f" ]; then echo "SKIP $addr fixed $mode"; continue; fi
    echo "=== $addr fixed($tag) $mode $(date +%T) ==="
    if [ "$mode" = rs ]; then
      AE2RUN_BIN=$OCDAEMON $PY decomp/cwork/tools/fn_diff_test.py $addr --corpora a,b --out "$f" > "$OUT/${addr}-fixed-${mode}.log" 2>&1
    else
      AE2RUN_CHAIN=0 AE2RUN_GROUND_TRUTH=1 $PY decomp/cwork/tools/fn_diff_test.py $addr --corpora a,b --out "$f" > "$OUT/${addr}-fixed-${mode}.log" 2>&1
    fi
    echo "rc=$? $addr fixed $mode"; tail -2 "$OUT/${addr}-fixed-${mode}.log"
  done
  git checkout -- decomp/cwork/tools/ae2_probe.py
  echo "restored ae2_probe.py in $wt: $(git status --short decomp/cwork/tools/ae2_probe.py | wc -l) modified lines"
}
run_one ~/workspace/airreps/oc-p1a-wt 0x081dbf6c p1a
run_one ~/workspace/airreps/oc-p1c-wt 0x082bb9d0 p1c
run_one ~/workspace/airreps/oc-p1c-wt 0x0829d42c p1c
run_one ~/workspace/airreps/oc-p1b-wt 0x082827a8 p1b-pulled
echo ALLDONE-FIXED
