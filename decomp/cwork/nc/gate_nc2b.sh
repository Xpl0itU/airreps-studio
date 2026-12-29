#!/bin/bash
cd ~/workspace/airreps/nc2b-wt
export AE2RUN_BIN=$PWD/decomp/cwork/nc/ae2run-nc2b
export AE2RUN_HOST_OFF=1
PY=~/workspace/airreps/decomp-tools/venv/bin/python
for i in 1 2 3 4 5 6; do
  if [ ! -f decomp/cwork/nc/table-nc2b-c$i.json ]; then
    $PY decomp/cwork/nc/gate_pairs.py decomp/cwork/nc/sel-nc2b-c$i.json decomp/cwork/nc/table-nc2b-c$i.json >> decomp/cwork/nc/gate-nc2b.log 2>&1
    echo "CHUNK $i DONE rc=$?" >> decomp/cwork/nc/gate-nc2b.log
  fi
done
echo ALLDONE >> decomp/cwork/nc/gate-nc2b.log
