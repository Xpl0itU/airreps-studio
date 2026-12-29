#!/bin/bash
# MT-D batch runner: per record, gate s then z. Parallel across records.
cd ~/workspace/airreps/mt2-wt/decomp
PY=~/workspace/airreps/decomp-tools/venv/bin/python
run_one() {
  local addr=$1 size=$2 src=$3 entry=$4
  $PY cwork/mt/mtd_gate.py "$addr" "$size" "$src" "$entry" gcc13@-Os s > cwork/mt/gates-mtd/${addr}-s.log 2>&1
  $PY cwork/mt/mtd_gate.py "$addr" "$size" "$src" "$entry" gcc13@-Oz z > cwork/mt/gates-mtd/${addr}-z.log 2>&1
  echo "done $addr"
}
export -f run_one; export PY
python3 -c "
import json
for r in json.load(open('cwork/mt/mtd-population.json')):
    print(r['addr'], r['census'], r['source'], r['entry'])
" | xargs -P 3 -L 1 bash -c 'run_one "$@"' _
echo ALL_DONE
