#!/bin/bash
# NX-S1 leg 1: repeated emulator boots. v5 x20, stock x5, v4 x3 (leg 4 reuse).
set -u
cd ~/workspace/airreps/nx-s1-wt
S1=decomp/cwork/nx/s1
run() { # name pkg raw n
  for i in $(seq -w 1 $4); do
    npx -y tsx emulator/cli.ts --pkg "$2" --raw "$3" --json > "$S1/boot-$1-$i.json" 2> "$S1/boot-$1-$i.err"
    echo "$1-$i exit=$?"
  done
}
run v5 public/firmware/custom/V310.1.865.10_custom_fota.bin $S1/v5-unpacked.raw 20
run stock ~/workspace/airreps/firmware/V310.1.865.10_fota.bin $S1/stock-unpacked.raw 5
run v4 $S1/v4-package.bin $S1/v4-unpacked.raw 3
echo DONE
