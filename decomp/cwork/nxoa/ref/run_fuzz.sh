#!/bin/bash
# NXOA-REF leg 4 substitution driver: no mutation/fuzz driver for relocated
# candidates exists in decomp/cwork/tools/ (searched: oa_*, *fuzz*, *mut*;
# only oa_fn_diff/oa_gate_driver/oa_reloc). Substitution per brief:
# oa_fn_diff.py with --max-b 100000 (fn_diff_test.boundary_cases truncates
# corpus (b) at max_b with no lower cap; 100000 takes every generated
# boundary case) plus standing corpora a,b,c, AE2RUN_BIN pinned to the
# NXOA daemon (md5 44506103fee29d3fa5b60304ab0f8e9c).
set -u
cd ~/workspace/airreps/nxoa-wt
export AE2RUN_BIN=/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run
PY=~/workspace/airreps/decomp-tools/venv/bin/python
OUT=decomp/cwork/nxoa/ref
run() { # addr cave
  tag=${1#0x}
  if [ -s "$OUT/fuzz-$tag.json" ]; then echo "$1 already done"; return; fi
  echo "== $1 cave $2 start $(date +%T)"
  timeout 1800 $PY decomp/cwork/tools/oa_fn_diff.py "$1" "$2" --max-b 100000 \
    --out "$OUT/fuzz-$tag.json" > "$OUT/fuzz-$tag.log" 2>&1
  echo "== $1 exit $? $(date +%T)"
}
run 0x082aeb40 0x8310430
run 0x0821283c 0x8327930
run 0x08298d18 0x8323f4a
run 0x082d49f8 0x8340ab2
run 0x0821d744 0x8366ee8
run 0x08202fd0 0x8326554
run 0x0821e0c0 0x8327972
run 0x082a13e4 0x8367000
echo ALL_DONE
