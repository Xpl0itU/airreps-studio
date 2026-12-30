#!/bin/bash
# NX-F2 main run: 342 records x 200 mutated cases, chunked
# by 20 records per process to bound memory.
cd ~/workspace/airreps/nx-f2-wt/decomp || exit 1
export AE2RUN_BIN=/home/hatch/workspace/airreps/nx-wt/decomp/tools/ae2run/target-v2/release/ae2run
PY=~/workspace/airreps/decomp-tools/venv/bin/python
for start in $(seq 0 20 341); do
  end=$((start + 20))
  echo "=== chunk $start-$end $(date -Is) ==="
  $PY cwork/nx/f2/fuzz_driver.py --pop cwork/nx/f2/population.json \
    --budget 200 --start $start --end $end \
    --outdir cwork/nx/f2 --tag main
  echo "=== chunk $start done rc=$? ==="
done
echo ALLDONE
