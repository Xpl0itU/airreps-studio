#!/bin/bash
# compile.sh <src.rs> <tag> : chain-recipe compile + size + disasm
set -e
SRC=$1; TAG=$2
D=~/workspace/airreps/msb-wt/decomp/cwork/ms2/obj
TC=~/workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin
~/.cargo/bin/rustc --edition 2021 --crate-type lib --emit obj --target thumbv7em-none-eabi \
  -C opt-level=s -C codegen-units=1 -C panic=abort -C overflow-checks=off \
  -C debuginfo=0 -C target-cpu=cortex-m4 "$SRC" -o "$D/$TAG.o"
for s in $($TC/arm-none-eabi-objdump -h "$D/$TAG.o" | awk '{print $2}' | grep -E '^\.ARM\.(exidx|extab)' || true); do
  $TC/arm-none-eabi-objcopy --remove-section=$s "$D/$TAG.o"
done
$TC/arm-none-eabi-objdump -h "$D/$TAG.o" | grep -E '\.text\.|Idx' 
$TC/arm-none-eabi-objdump -d "$D/$TAG.o" > "$D/$TAG.dis"
