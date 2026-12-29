#!/bin/bash
cd ~/workspace/airreps/nc2b-wt
export AE2RUN_BIN=$PWD/decomp/cwork/nc/ae2run-nc2b
export AE2RUN_HOST_OFF=1
PY=~/workspace/airreps/decomp-tools/venv/bin/python
while read -r a; do
  short=${a#0x}
  if [ ! -f decomp/cwork/nc/lz/lz-$short.json ]; then
    echo "=== $a $(date +%H:%M:%S) ===" >> decomp/cwork/nc/lz-run.log
    $PY decomp/cwork/tools/fn_diff_test.py $a --out decomp/cwork/nc/lz/lz-$short.json >> decomp/cwork/nc/lz-run.log 2>&1
    echo "rc=$? $a" >> decomp/cwork/nc/lz-run.log
  fi
done < decomp/cwork/nc/lz-keeps.txt
echo LZ-ALL-DONE >> decomp/cwork/nc/lz-run.log
