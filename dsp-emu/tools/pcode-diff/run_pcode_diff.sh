#!/bin/bash
# Driver for the Ghidra P-code differential harness (PcodeDiffHarness.java).
# Usage: run_pcode_diff.sh <spec-file> <out.json>
# Opens the existing census Ghidra project (program DspMain, base 0) only
# to obtain the Xtensa language; emulation state is built from the flat
# image named in the spec, and the program database is never modified.
set -e
SPEC="$(readlink -f "$1")"
OUT="$(readlink -f "$2")"
export JAVA_HOME=~/workspace/airreps/decomp-tools/jdk-21.0.13.1+2-jre
export TMPDIR=~/workspace/airreps/decomp-tools/tmp
mkdir -p "$TMPDIR"
GH=~/workspace/airreps/decomp-tools/ghidra_11.4.2_PUBLIC/support/analyzeHeadless
CENSUS=~/workspace/airreps/work/dsp-emu/census
SCRIPTS=~/workspace/airreps/work/dsp-emu/tools/ghidra_scripts
"$GH" "$CENSUS/ghidra_proj_main" DspMain -process '*' -noanalysis \
  -scriptPath "$SCRIPTS" \
  -postScript PcodeDiffHarness.java "$SPEC" "$OUT"
