#!/bin/bash
cd ~/workspace/airreps/nx-f2-wt/decomp || exit 1
export AE2RUN_BIN=/home/hatch/workspace/airreps/nx-wt/decomp/tools/ae2run/target-v2/release/ae2run
PY=~/workspace/airreps/decomp-tools/venv/bin/python
# regenerate the 0x0822f010 findings (index 56) after the
# filename fix; separate CSV tag, same deterministic stream
$PY cwork/nx/f2/fuzz_driver.py --pop cwork/nx/f2/population.json \
  --budget 100 --start 56 --end 57 --outdir cwork/nx/f2 --tag repro56
for start in 85 105 125 145 165 185 205 225 245 265 285 305 325; do
  end=$((start + 20))
  echo "=== chunk $start-$end $(date -Is) ==="
  $PY cwork/nx/f2/fuzz_driver.py --pop cwork/nx/f2/population.json \
    --budget 100 --start $start --end $end \
    --outdir cwork/nx/f2 --tag main
done
$PY cwork/nx/f2/fuzz_driver.py --pop cwork/nx/f2/population.json \
  --budget 100 --start 345 --end 342 --outdir cwork/nx/f2 --tag main
echo ALLDONE
