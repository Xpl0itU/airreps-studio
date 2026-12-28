#!/bin/bash
cd ~/workspace/airreps/fork-rewrite/decomp
export TMPDIR=$PWD/cwork/gj-tmp
for i in 0 1 2 3 4 5; do
  addrs=$(python3 -c "import json;print(','.join(json.load(open('cwork/gj-formed-batch2-$i.json'))))")
  ~/workspace/airreps/decomp-tools/venv/bin/python cwork/tools/gj_formed_run.py --addrs "$addrs" --out adjudication-gj-formed-raw-c$i.json >> cwork/gj-formed-batch2-$i.log 2>&1
  echo "batch2 $i done rc=$?"
done
