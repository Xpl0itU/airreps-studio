/**
 * Decoder validation for the Route E Xtensa interpreter
 * (emulator/xtensa.ts) against the census reference decodes.
 *
 * 1. Compares decodeAt() mnemonic + size against Ghidra's merged census
 *    dump for the S865 DSP0 main image (85,183 decoded instructions).
 * 2. Replays every main_s865 death site from tables/death_sites.tsv and
 *    verifies the decoder classifies the bytes without throwing (the
 *    fail-loud contract: unidentified density encodings decode as
 *    `dens?`, length 2, and fault only on execution).
 *
 * Run (from the repo root):
 *   ./node_modules/.bin/esbuild dsp-emu/tools/xtensa_decode_check.ts \
 *     --bundle --platform=node --format=esm --outfile=/tmp/xdc.mjs \
 *     --log-level=error && node /tmp/xdc.mjs
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { XtensaCore } from "../../emulator/xtensa";

const root = process.cwd();
const segPath = resolve(root, "..", "firmware", "dsp0_s865_V310.1.865.10.CC.bin");
const core = new XtensaCore();
core.loadSegment(new Uint8Array(readFileSync(segPath)));

// ---- 1. Ghidra census agreement ----------------------------------------
const tsv = readFileSync(resolve(root, "dsp-emu/census/raw/ghidra/main_s865.insns.tsv"), "utf8").split("\n");
let total = 0, mnemonicOk = 0, sizeOk = 0;
const mismatch = new Map<string, number>();
for (const line of tsv.slice(1)) {
  if (!line.trim()) continue;
  const [addrHex, sizeStr, mnemonic] = line.split("\t");
  const addr = parseInt(addrHex, 16);
  const size = parseInt(sizeStr, 10);
  let ins;
  try {
    ins = core.decodeAt(addr);
  } catch {
    mismatch.set(`THROW vs ${mnemonic}`, (mismatch.get(`THROW vs ${mnemonic}`) ?? 0) + 1);
    total++;
    continue;
  }
  total++;
  if (ins.mnemonic === mnemonic) mnemonicOk++;
  else mismatch.set(`${ins.mnemonic} vs ${mnemonic}`, (mismatch.get(`${ins.mnemonic} vs ${mnemonic}`) ?? 0) + 1);
  if (ins.size === size) sizeOk++;
}
console.log(`ghidra main_s865: ${total} instructions`);
console.log(`  mnemonic agreement: ${mnemonicOk}/${total} (${(100 * mnemonicOk / total).toFixed(2)}%)`);
console.log(`  size agreement:     ${sizeOk}/${total} (${(100 * sizeOk / total).toFixed(2)}%)`);
const top = [...mismatch.entries()].sort((a, b) => b[1] - a[1]).slice(0, 15);
for (const [k, v] of top) console.log(`    mismatch ${k}: ${v}`);

// ---- 2. Death sites ------------------------------------------------------
const deaths = readFileSync(resolve(root, "dsp-emu/census/tables/death_sites.tsv"), "utf8").split("\n");
let dTotal = 0, dOk = 0, dDens = 0;
const dKinds = new Map<string, number>();
for (const line of deaths.slice(1)) {
  if (!line.trim()) continue;
  const [image, addrHex] = line.split("\t");
  if (image !== "main_s865") continue;
  const addr = parseInt(addrHex, 16);
  dTotal++;
  try {
    const ins = core.decodeAt(addr);
    dOk++;
    if (ins.mnemonic === "dens?") dDens++;
    dKinds.set(ins.mnemonic, (dKinds.get(ins.mnemonic) ?? 0) + 1);
  } catch {
    dKinds.set("THROW", (dKinds.get("THROW") ?? 0) + 1);
  }
}
console.log(`death sites main_s865: ${dTotal}, decoded without throw: ${dOk}, dens?: ${dDens}`);
const dTop = [...dKinds.entries()].sort((a, b) => b[1] - a[1]).slice(0, 12);
for (const [k, v] of dTop) console.log(`    ${k}: ${v}`);
