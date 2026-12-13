#!/bin/bash
export JAVA_HOME=~/workspace/airreps/decomp-tools/jdk-21.0.13.1+2-jre
export TMPDIR=~/workspace/airreps/decomp-tools/tmp
mkdir -p "$TMPDIR" raw/ghidra "$PWD/ghidra_proj_dso"
GH=~/workspace/airreps/decomp-tools/ghidra_11.4.2_PUBLIC/support/analyzeHeadless
FW=~/workspace/airreps/firmware
declare -A FILES=(
 [00]=dsp0_elf_00_at_0x5a80c.so [01]=dsp0_elf_01_at_0x68c30.so
 [02]=dsp0_elf_02_at_0x72640.so [03]=dsp0_elf_03_at_0x751cc.so
 [04]=dsp0_elf_04_at_0x769cc.so [05]=dsp0_elf_05_at_0x79778.so
 [06]=dsp0_elf_06_at_0x7c66c.so [07]=dsp0_elf_07_at_0x84d8c.so
 [08]=dsp0_elf_08_at_0x90cd4.so [09]=dsp0_elf_09_at_0x924e8.so
 [10]=dsp0_elf_10_at_0x94978.so )
for i in 00 01 02 03 04 05 06 07 08 09 10; do
  read LO HI < <(python3 -c "
import json; s=json.load(open('tables/seeds/dso$i.json'))
lo=s['ghidra_base']+s['text_vaddr'][0]; hi=s['ghidra_base']+s['text_vaddr'][1]
print(hex(lo), hex(hi))")
  echo "=== dso$i region $LO..$HI"
  "$GH" "$PWD/ghidra_proj_dso" DsoCensus -import "$FW/${FILES[$i]}" \
    -processor Xtensa:LE:32:default -noanalysis \
    -scriptPath "$PWD/scripts" \
    -postScript CensusFull.java "$PWD/raw/ghidra_seeds/dso$i.txt" \
      "$PWD/raw/ghidra/dso$i.insns.tsv" "$PWD/raw/ghidra/dso$i.coverage.tsv" \
      "$LO" "$HI" "$PWD/raw/ghidra/dso$i.summary.txt" \
    > "raw/ghidra/dso$i.run.log" 2>&1
  grep -h 'CENSUS DONE' "raw/ghidra/dso$i.run.log" || tail -3 "raw/ghidra/dso$i.run.log"
done
