#!/bin/bash
# run formed batches $1..$2 sequentially, fresh process per batch
cd ~/workspace/airreps/fork-rewrite/decomp
export TMPDIR=$PWD/cwork/gj-tmp
for i in $(seq $1 $2); do
  addrs=$(python3 -c "import json;print(','.join(json.load(open('cwork/gj-formed-batch-$i.json'))))")
  ~/workspace/airreps/decomp-tools/venv/bin/python cwork/tools/gj_formed_run.py --addrs "$addrs" --out adjudication-gj-formed-raw-b$i.json >> cwork/gj-formed-batch$i.log 2>&1
  echo "batch $i done rc=$?"
done
