#!/bin/bash
# MS2 gate batch: baseline + variant per changed record.
cd ~/workspace/airreps/msb-wt/decomp
PY=~/workspace/airreps/decomp-tools/venv/bin/python
run() { # addr size src entry tag
  local dest=cwork/ms2/gates/$1-$5.json
  if [ -f "$dest" ]; then echo "SKIP $1 $5"; return; fi
  echo "RUN $1 $5 $(date +%T)"
  $PY cwork/ms2/ms2_gate.py "$1" "$2" "$3" "$4" "$5" > cwork/ms2/gates/$1-$5.log 2>&1 \
    && echo "OK $1 $5" || echo "FAIL $1 $5"
}
# addr size srcbase entry variantfile
while IFS='|' read -r addr size src entry var; do
  [ -z "$addr" ] && continue
  run "$addr" "$size" "$src" "$entry" base
  run "$addr" "$size" "cwork/ms2/variants/$(basename $src)" "$entry" ms2
done <<'ROWS'
0x08214188|68|src/rust/dual_lookup_hit_code__08214188.rs|dual_lookup_hit_code__08214188|x
0x08245a30|106|src/rust/fn_08245a30.rs|fn_08245a30|x
0x083652c8|178|src/rust/fn_083652c8.rs|fn_083652c8|x
0x08271cdc|68|src/rust/build_and_send_record__08271cdc.rs|build_and_send_record__08271cdc|x
0x08306348|56|src/rust/fn_08306348.rs|fn_08306348|x
0x0826c8e8|100|src/rust/fn_0826c8e8.rs|fn_0826c8e8|x
0x08355554|100|src/rust/fn_08355554.rs|fn_08355554|x
0x08275d20|80|src/rust/fn_08275d20.rs|fn_08275d20|x
0x082cd3b8|264|src/rust/fn_082cd3b8.rs|fn_082cd3b8|x
0x082abfb8|44|src/rust/build_message__082abfb8.rs|build_message__082abfb8|x
0x08296b54|74|src/rust/lookup_and_fill_record__08296b54.rs|lookup_and_fill_record__08296b54|x
ROWS
echo BATCH-DONE
