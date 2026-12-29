#!/bin/bash
# nv2_dis.sh <port.rs> <entry-symbol> — compile a port with
# the chain's rustc recipe and objdump its entry section.
set -e
RS=$1; SYM=$2
TC=~/workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin
OUT=/tmp/nv2dis
mkdir -p $OUT
BASE=$(basename "$RS" .rs)
$HOME/.cargo/bin/rustc --edition 2021 --crate-type lib --emit obj \
  --target thumbv7em-none-eabi -C opt-level=s -C codegen-units=1 \
  -C panic=abort -C overflow-checks=off -C debuginfo=0 \
  -C target-cpu=cortex-m4 "$RS" -o $OUT/$BASE.o
$TC/arm-none-eabi-objdump -d --section=.text.$SYM $OUT/$BASE.o | sed -n '/>:/,$p'
