#!/bin/bash
# NX-F2 finisher: repeatedly compute population indices with
# no row in results-main.csv or results-mopup.csv, and run
# them in chunks of 20 until none remain.
cd ~/workspace/airreps/nx-f2-wt/decomp || exit 1
export AE2RUN_BIN=/home/hatch/workspace/airreps/nx-wt/decomp/tools/ae2run/target-v2/release/ae2run
PY=~/workspace/airreps/decomp-tools/venv/bin/python
for round in 1 2 3 4 5 6; do
  $PY - <<'PYEOF'
import json, csv, os
base = 'cwork/nx/f2/'
pop = json.load(open(base + 'population.json'))
have = set()
for name in ('results-main.csv', 'results-mopup.csv'):
    p = base + name
    if os.path.exists(p):
        for r in csv.DictReader(open(p)):
            have.add(r['address'])
missing = [a for a in pop if a not in have]
json.dump(missing, open(base + 'missing-pop.json', 'w'))
print(f"round: {len(missing)} missing", flush=True)
PYEOF
  n=$($PY -c "import json; print(len(json.load(open('cwork/nx/f2/missing-pop.json'))))")
  echo "round $round: $n missing $(date -Is)"
  [ "$n" = "0" ] && break
  for start in $(seq 0 20 $((n - 1))); do
    end=$((start + 20))
    $PY cwork/nx/f2/fuzz_driver.py --pop cwork/nx/f2/missing-pop.json \
      --budget 100 --start $start --end $end \
      --outdir cwork/nx/f2 --tag mopup
  done
done
echo FINISHDONE
