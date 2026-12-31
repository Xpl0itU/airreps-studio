#!/bin/bash
# Byte filters for shard A slice. One ny_bytes process per recipe.
cd ~/workspace/airreps/ny-p2a-wt
PY=~/workspace/airreps/decomp-tools/venv/bin/python3
SEL=decomp/cwork/ny/p2a-sel.json
IN=decomp/cwork/ny/p2a-input.jsonl
python3 -c "
import json
for r in json.load(open('$SEL')):
    print(json.dumps(r))
" > $IN
run() { # name lang env...
  local name=$1 lang=$2; shift 2
  local out=decomp/cwork/ny/p2a-bytes-$name.jsonl
  if [ -s "$out" ] && [ "$(wc -l < $out)" -ge 167 ]; then echo "skip $name"; return; fi
  echo "=== $name $(date +%T)"
  env "$@" $PY decomp/cwork/tools/ny_bytes.py $lang < $IN > $out.tmp 2> decomp/cwork/ny/p2a-bytes-$name.err
  mv $out.tmp $out
  echo "done $name: $(wc -l < $out) rows, identical=$(grep -c '"identical": true' $out || true) errors=$(grep -c '"status": "error"' $out || true)"
}
run rs-o3 rs NY_RS_OPT=3
run rs-json rs RUSTC_BOOTSTRAP=1 NY_RS_TARGET_DIR=/home/hatch/workspace/airreps/ny-json-scratch
run c-o2 c NY_C_OPT=-O2
run c-o3 c NY_C_OPT=-O3
echo ALL-BYTES-DONE
