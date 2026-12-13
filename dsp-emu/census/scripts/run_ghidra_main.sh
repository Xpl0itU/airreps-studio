#!/bin/bash
set -e
export JAVA_HOME=~/workspace/airreps/decomp-tools/jdk-21.0.13.1+2-jre
export TMPDIR=~/workspace/airreps/decomp-tools/tmp
mkdir -p "$TMPDIR" raw/ghidra
GH=~/workspace/airreps/decomp-tools/ghidra_11.4.2_PUBLIC/support/analyzeHeadless
"$GH" "$PWD/ghidra_proj_main" DspMain -process '*' -noanalysis \
  -scriptPath "$PWD/scripts" \
  -postScript CensusFull.java "$PWD/raw/ghidra_seeds/main_s865.txt" \
    "$PWD/raw/ghidra/main_s865.insns.tsv" "$PWD/raw/ghidra/main_s865.coverage.tsv" \
    0x0 0x5a80c "$PWD/raw/ghidra/main_s865.summary.txt"
