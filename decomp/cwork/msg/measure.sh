#!/bin/bash
# measure.sh <src.rs> <tag> : chain-recipe compile, print .text size
SRC=$1; TAG=$2
D=~/workspace/airreps/msg-wt/decomp/cwork/msg/obj
TC=~/workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin
~/.cargo/bin/rustc --edition 2021 --crate-type lib --emit obj --target thumbv7em-none-eabi \
  -C opt-level=s -C codegen-units=1 -C panic=abort -C overflow-checks=off \
  -C debuginfo=0 -C target-cpu=cortex-m4 "$SRC" -o "$D/$TAG.o" 2>"$D/$TAG.err" || { echo "COMPILE FAIL"; cat "$D/$TAG.err"; exit 1; }
for s in $($TC/arm-none-eabi-objdump -h "$D/$TAG.o" | awk '{print $2}' | grep -E '^\.ARM\.(exidx|extab)' || true); do
  $TC/arm-none-eabi-objcopy --remove-section=$s "$D/$TAG.o"
done
$TC/arm-none-eabi-objdump -h "$D/$TAG.o" | grep -E '\.text\.' | awk '{print "SIZE", strtonum("0x"$3)}'
$TC/arm-none-eabi-objdump -h "$D/$TAG.o" | grep -vE '\.text\.|Idx' | grep -E 'ALLOC' && echo "EXTRA ALLOC SECTIONS" || true
