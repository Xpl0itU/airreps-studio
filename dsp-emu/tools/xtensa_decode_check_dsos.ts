import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { XtensaCore, XtensaSparseMemory, loadXtensaElf } from "../../emulator/xtensa";

const root = process.cwd();
for (const n of ["00", "05", "06", "07", "10"]) {
  const elfPath = resolve(root, "..", "firmware", `dsp0_elf_${n}_at_0x${{ "00": "5a80c", "05": "79778", "06": "7c66c", "07": "84d8c", "10": "94978" }[n]}.so`);
  let elf: Uint8Array;
  try { elf = new Uint8Array(readFileSync(elfPath)); } catch { console.log(`dso${n}: ELF missing, skipped`); continue; }
  const mem = new XtensaSparseMemory();
  mem.mapZero(0x04000000, 0x800000);
  loadXtensaElf(mem, elf, 0x10000);
  const core = new XtensaCore(416_000_000, mem);
  const tsv = readFileSync(resolve(root, `dsp-emu/census/raw/ghidra/dso${n}.insns.tsv`), "utf8").split("\n");
  let total = 0, ok = 0, sizeOk = 0;
  const mm = new Map<string, number>();
  for (const line of tsv.slice(1)) {
    if (!line.trim()) continue;
    const [a, s, m] = line.split("\t");
    const addr = parseInt(a, 16);
    let ins;
    try { ins = core.decodeAt(addr); } catch { mm.set(`THROW vs ${m}`, (mm.get(`THROW vs ${m}`) ?? 0) + 1); total++; continue; }
    total++;
    if (ins.mnemonic === m) ok++; else mm.set(`${ins.mnemonic} vs ${m}`, (mm.get(`${ins.mnemonic} vs ${m}`) ?? 0) + 1);
    if (ins.size === parseInt(s, 10)) sizeOk++;
  }
  console.log(`dso${n}: ${total} insns, mnemonic ${ok} (${(100 * ok / total).toFixed(2)}%), size ${sizeOk}`);
  for (const [k, v] of [...mm.entries()].sort((x, y) => y[1] - x[1]).slice(0, 6)) console.log(`    ${k}: ${v}`);
}
