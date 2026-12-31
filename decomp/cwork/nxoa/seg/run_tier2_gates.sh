#!/bin/bash
cd ~/workspace/airreps/nxoa-wt
export AE2RUN_BIN=/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run
PY=~/workspace/airreps/decomp-tools/venv/bin/python
SEG=decomp/cwork/nxoa/seg
$PY decomp/cwork/tools/oa_gate_driver.py 0x082a13e4 90 src/rust/lookup_with_fallbacks__082a13e4.rs gcc13@-Os lookup_with_fallbacks__082a13e4 0x8367000 > $SEG/gate-082a13e4.raw.log 2>&1
echo "gate exit $?"
tail -1 $SEG/gate-082a13e4.raw.log > $SEG/gate-082a13e4.json
$PY decomp/cwork/tools/oa_fn_diff.py 0x082a13e4 0x8367000 --harvest decomp/cwork/lz/harvest-boot.json --out $SEG/fndiff-082a13e4.json > $SEG/fndiff-082a13e4.log 2>&1
echo "fndiff exit $?"
echo GATES-DONE
