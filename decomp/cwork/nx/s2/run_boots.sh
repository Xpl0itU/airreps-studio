#!/bin/bash
# NX-S2 leg 1: repeated emulator boots of the v6 candidate, N=20.
set -u
cd ~/workspace/airreps/nx-s2-wt
S2=decomp/cwork/nx/s2
for i in $(seq -w 1 20); do
  npx -y tsx emulator/cli.ts --pkg public/firmware/custom/V310.1.865.10_custom_fota.bin --raw $S2/v6-unpacked.raw --json > "$S2/boot-v6-$i.json" 2> "$S2/boot-v6-$i.err"
  echo "v6-$i exit=$?"
done
echo DONE
