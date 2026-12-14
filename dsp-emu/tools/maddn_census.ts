/**
 * Task CC — census of the FP RRR row (op0=0, op1=0xA), centred on
 * maddn.s (op2=6) and divn.s (op2=7), over the S865 and S605 DSP0
 * main images. Method (the merged-census streams, BG discipline):
 *
 *  - An instruction counts only where the merged DSP census
 *    (dsp-emu/census/tables/coverage_main_<model>.tsv) classifies
 *    its bytes as instruction bytes: class 1 (Ghidra stream; S865)
 *    or class 3 (Capstone candidate stream; the primary stream on
 *    S605, Capstone-only on S865). Class-1/3 runs are re-decoded
 *    from their starts with this core's decoder — run starts are
 *    true instruction boundaries, so runs must consume exactly;
 *    inexact runs are counted and skipped.
 *  - maddn/divn sites in candidate territory are admitted only
 *    inside a Ghidra function extent (S865) whose own decode from
 *    the extent start reaches a return with no `ill` instruction
 *    and no byte outside classes 1|3 (Ghidra cannot decode
 *    maddn/divn — no Sleigh constructor — so genuine users fall
 *    out of its stream; the configuration getter at XIP
 *    0x0805D92C is the proven example, and its Ghidra extent even
 *    under-runs the true body by 5 bytes for the same reason).
 *  - A raw byte-pattern scan (any alignment) is reported only to
 *    show the data-table background the pattern counts sit in.
 *
 * For every admitted site: containing function, operand registers,
 * last in-function writer of each operand, and the destination's
 * fate (first consumer / overwrite / return / end of stream).
 *
 * Run (from the repo root):
 *   ./node_modules/.bin/esbuild dsp-emu/tools/maddn_census.ts \
 *     --bundle --platform=node --format=esm \
 *     --outfile=/tmp/maddn_census.mjs --log-level=error \
 *     && node /tmp/maddn_census.mjs
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { XtensaCore, type XtensaInstruction } from "../../emulator/xtensa";

const root = process.cwd();
const XIP = 0x08014000;

const FP_UNARY: Record<number, string> = {
  0: "mov.s", 1: "abs.s", 2: "fp-unary-t2?", 3: "const.s", 4: "rfr", 5: "wfr", 6: "neg.s",
  7: "div0.s", 8: "recip0.s", 9: "sqrt0.s", 10: "rsqrt0.s", 11: "nexp01.s",
  12: "mksadj.s", 13: "mkdadj.s", 14: "addexp.s", 15: "addexpm.s",
};
const FP_RRR: Record<number, string> = {
  0: "add.s", 1: "sub.s", 2: "mul.s", 3: "(op2=3 unassigned)", 4: "madd.s",
  5: "msub.s", 6: "maddn.s", 7: "divn.s", 8: "round.s", 9: "trunc.s",
  10: "floor.s", 11: "ceil.s", 12: "float.s", 13: "ufloat.s", 14: "utrunc.s",
};

function fpName(ins: XtensaInstruction): string | null {
  const w = ins.raw & 0xffffff;
  if ((w & 0xf) !== 0 || ((w >> 16) & 0xf) !== 0xa) return null;
  const op2 = (w >> 20) & 0xf;
  if (op2 === 15) return FP_UNARY[ins.t] ?? "fp-unary?";
  return FP_RRR[op2] ?? "fp?";
}

function fpAccess(ins: XtensaInstruction): { reads: number[]; writes: number[] } | null {
  const w = ins.raw & 0xffffff;
  const op0 = w & 0xf, op1 = (w >> 16) & 0xf, op2 = (w >> 20) & 0xf;
  if (op0 === 0 && op1 === 0xa) {
    if (op2 === 15) {
      if (ins.t === 4) return { reads: [ins.s], writes: [] };
      if (ins.t === 5 || ins.t === 3) return { reads: [], writes: [ins.r] };
      if (ins.t >= 8 && ins.t <= 11) return { reads: [ins.s], writes: [] };
      return { reads: [ins.s], writes: [ins.r] };
    }
    if (op2 >= 8) return { reads: [ins.s], writes: [] };
    if (op2 >= 4) return { reads: [ins.r, ins.s, ins.t], writes: [ins.r] };
    return { reads: [ins.s, ins.t], writes: [ins.r] };
  }
  switch (ins.mnemonic) {
    case "lsi": case "lsip": case "lsx": case "lsxp": return { reads: [], writes: [ins.t] };
    case "ssi": case "ssip": case "ssx": case "ssxp": return { reads: [ins.t], writes: [] };
    case "moveqz.s": case "movnez.s": case "movltz.s": case "movgez.s":
    case "movf.s": case "movt.s": return { reads: [ins.s], writes: [ins.r] };
    default: return null;
  }
}

const RETS = new Set(["ret", "retw", "retw.n", "ret.n", "rfe", "rfi", "rfwo", "rfwu", "rfue"]);

function fmtIns(ins: XtensaInstruction): string {
  const name = fpName(ins) ?? ins.mnemonic;
  const w = ins.raw & 0xffffff;
  if ((w & 0xf) === 0 && ((w >> 16) & 0xf) === 0xa) {
    const op2 = (w >> 20) & 0xf;
    if (op2 === 15) return `${name} f${ins.r}, f${ins.s}`;
    if (op2 >= 8) return `${name} a${ins.r}, f${ins.s}, ${ins.t}`;
    return `${name} f${ins.r}, f${ins.s}, f${ins.t}`;
  }
  switch (ins.mnemonic) {
    case "lsi": case "ssi": return `${ins.mnemonic} f${ins.t}, a${ins.s}, ${ins.imm}`;
    case "l32r": return `l32r a${ins.t}, [0x${ins.literalAddress.toString(16)}]`;
    case "call0": case "call4": case "call8": case "call12": return `${ins.mnemonic} 0x${ins.target.toString(16)}`;
    case "wfr": return `wfr f${ins.r}, a${ins.s}`;
    case "rfr": return `rfr a${ins.r}, f${ins.s}`;
    default: return ins.mnemonic;
  }
}

function loadClasses(model: string): Map<number, number> {
  const cls = new Map<number, number>();
  for (const line of readFileSync(resolve(root, `dsp-emu/census/tables/coverage_main_${model}.tsv`), "utf8").split("\n")) {
    const p = line.split("\t");
    if (p[0] === "start" || !p[0]) continue;
    const start = parseInt(p[0], 16), len = parseInt(p[1], 10), c = parseInt(p[2], 10);
    for (let o = 0; o < len; o++) cls.set(start + o, c);
  }
  return cls;
}

function decodeClassRuns(core: XtensaCore, model: string, clsWanted: number) {
  const insns: XtensaInstruction[] = [];
  let bad = 0;
  for (const line of readFileSync(resolve(root, `dsp-emu/census/tables/coverage_main_${model}.tsv`), "utf8").split("\n")) {
    const p = line.split("\t");
    if (p[0] === "start" || !p[0] || parseInt(p[2], 10) !== clsWanted) continue;
    let pc = XIP + parseInt(p[0], 16);
    const end = pc + parseInt(p[1], 10);
    const local: XtensaInstruction[] = [];
    let ok = true;
    while (pc < end) {
      let d: XtensaInstruction;
      try { d = core.decodeAt(pc); } catch { ok = false; break; }
      if (d.size === 0) { ok = false; break; }
      local.push(d);
      pc += d.size;
    }
    if (pc !== end) { bad++; continue; }
    insns.push(...local);
  }
  insns.sort((a, b) => a.addr - b.addr);
  return { insns, bad };
}

function rowCounts(insns: XtensaInstruction[]): Map<string, number> {
  const m = new Map<string, number>();
  for (const ins of insns) {
    const n = fpName(ins);
    if (n) m.set(n, (m.get(n) ?? 0) + 1);
  }
  return m;
}

function siteReport(seq: XtensaInstruction[], ins: XtensaInstruction, header: string) {
  const idx = seq.findIndex((d) => d.addr === ins.addr);
  const prod = new Map<number, string>();
  if (idx >= 0) for (let i = idx - 1; i >= 0; i--) {
    const a = fpAccess(seq[i]);
    if (!a) continue;
    for (const reg of [ins.r, ins.s, ins.t])
      if (!prod.has(reg) && a.writes.includes(reg))
        prod.set(reg, `f${reg} <- ${fmtIns(seq[i])} @0x${seq[i].addr.toString(16)}`);
    if (prod.size >= 3) break;
  }
  let fate = `no read of f${ins.r} in the function's remaining stream`;
  if (idx >= 0) for (let i = idx + 1; i < seq.length; i++) {
    const a = fpAccess(seq[i]);
    const d = seq[i];
    if (a && a.reads.includes(ins.r)) { fate = `consumed by ${fmtIns(d)} @0x${d.addr.toString(16)}`; break; }
    if (a && a.writes.includes(ins.r)) { fate = `f${ins.r} overwritten by ${fmtIns(d)} @0x${d.addr.toString(16)} before any read`; break; }
    if (RETS.has(d.mnemonic)) { fate = `returns with no read of f${ins.r}`; break; }
  }
  console.log(`\n  ${header}`);
  console.log(`    producers: ${[ins.r, ins.s, ins.t].map((reg) => prod.get(reg) ?? `f${reg} <- (live-in / never written in function)`).join("; ")}`);
  console.log(`    fate: ${fate}`);
}

function rawScan(bytes: Uint8Array, op2: number): Map<number, number> {
  const m = new Map<number, number>();
  for (let off = 0; off + 3 <= bytes.length; off++) {
    const w = bytes[off] | (bytes[off + 1] << 8) | (bytes[off + 2] << 16);
    if ((w & 0xf) === 0 && ((w >> 16) & 0xf) === 0xa && ((w >> 20) & 0xf) === op2)
      m.set(w, (m.get(w) ?? 0) + 1);
  }
  return m;
}

// ---------------- S865 ----------------
{
  const seg = "dsp0_s865_V310.1.865.10.CC.bin";
  const bytes = new Uint8Array(readFileSync(resolve(root, "..", "firmware", seg)));
  const core = new XtensaCore();
  core.loadSegment(bytes);
  const cls = loadClasses("s865");
  const c1 = decodeClassRuns(core, "s865", 1);
  console.log(`\n===== S865 class-1 (Ghidra) stream: ${c1.insns.length} instructions, ${c1.bad} inexact runs =====`);
  console.log("FP row:", [...rowCounts(c1.insns).entries()].sort((a, b) => b[1] - a[1]).map(([k, v]) => `${k}:${v}`).join("  "));
  const c3 = decodeClassRuns(core, "s865", 3);
  const divnWords = new Map<number, number>();
  for (const ins of c3.insns) if (fpName(ins) === "divn.s") divnWords.set(ins.raw & 0xffffff, (divnWords.get(ins.raw & 0xffffff) ?? 0) + 1);
  console.log(`class-3 candidate stream: ${c3.insns.length} instructions; divn-pattern decodes ${[...divnWords.values()].reduce((a, b) => a + b, 0)} dominated by repeated words: ${[...divnWords.entries()].sort((a, b) => b[1] - a[1]).slice(0, 4).map(([w, n]) => `0x${w.toString(16)}x${n}`).join(" ")}`);

  // extent-verified sites
  const exts: { start: number; end: number }[] = [];
  for (const line of readFileSync(resolve(root, "dsp-emu/ghidra_out/main_funcs.txt"), "utf8").split("\n")) {
    const p = line.split(/\s+/);
    if (p[0] !== "FUNC") continue;
    const start = XIP + parseInt(p[1], 16);
    exts.push({ start, end: start + parseInt(p[2].split("=")[1], 10) });
  }
  const admitted = new Map<number, { seq: XtensaInstruction[]; ext: { start: number; end: number } }>();
  for (const ext of exts) {
    let hasPattern = false;
    for (let a = ext.start; a + 3 <= ext.end; a++) {
      const off = a - XIP;
      const w = bytes[off] | (bytes[off + 1] << 8) | (bytes[off + 2] << 16);
      if ((w & 0xf) === 0 && ((w >> 16) & 0xf) === 0xa && [6, 7].includes((w >> 20) & 0xf)) { hasPattern = true; break; }
    }
    if (!hasPattern) continue;
    const seq: XtensaInstruction[] = [];
    let pc = ext.start, ok = true, sawRet = false;
    for (let guard = 0; guard < 400 && pc < ext.end + 8; guard++) {
      let d: XtensaInstruction;
      try { d = core.decodeAt(pc); } catch { ok = false; break; }
      if (d.size === 0 || d.mnemonic === "ill") { ok = false; break; }
      for (let o = 0; o < d.size; o++) {
        const c = cls.get(pc + o - XIP);
        if (c !== 1 && c !== 3) { ok = false; break; }
      }
      if (!ok) break;
      seq.push(d);
      pc += d.size;
      if (RETS.has(d.mnemonic)) { sawRet = true; break; }
    }
    if (!ok || !sawRet) continue;
    for (const ins of seq) {
      const n = fpName(ins);
      if (n === "maddn.s" || n === "divn.s") admitted.set(ins.addr, { seq, ext });
    }
  }
  console.log(`\nS865 extent-verified maddn/divn sites: ${admitted.size}`);
  for (const [addr, { seq, ext }] of [...admitted.entries()].sort((a, b) => a[0] - b[0])) {
    const ins = seq.find((d) => d.addr === addr)!;
    siteReport(seq, ins, `${fpName(ins)} 0x${addr.toString(16)} word 0x${(ins.raw & 0xffffff).toString(16).padStart(6, "0")} (f${ins.r}, f${ins.s}, f${ins.t}) func 0x${ext.start.toString(16)}..0x${ext.end.toString(16)}`);
  }
  const rawD = rawScan(bytes, 7);
  console.log(`\nS865 raw divn-pattern words (any alignment): ${[...rawD.values()].reduce((a, b) => a + b, 0)} (top: ${[...rawD.entries()].sort((a, b) => b[1] - a[1]).slice(0, 3).map(([w, n]) => `0x${w.toString(16)}x${n}`).join(" ")}) — data-table background`);
}

// ---------------- S605 ----------------
{
  const seg = "dsp0_s605_V310.1.605.27.CC.bin";
  const bytes = new Uint8Array(readFileSync(resolve(root, "..", "firmware", seg)));
  const core = new XtensaCore();
  core.loadSegment(bytes);
  const c3 = decodeClassRuns(core, "s605", 3);
  console.log(`\n===== S605 class-3 (Capstone recursive-descent) stream: ${c3.insns.length} instructions, ${c3.bad} inexact runs =====`);
  console.log("FP row:", [...rowCounts(c3.insns).entries()].sort((a, b) => b[1] - a[1]).map(([k, v]) => `${k}:${v}`).join("  "));
  const entryIdx = c3.insns.map((d, i) => (d.mnemonic === "entry" ? i : -1)).filter((i) => i >= 0);
  for (const ins of c3.insns) {
    const n = fpName(ins);
    if (n !== "maddn.s" && n !== "divn.s") continue;
    const idx = c3.insns.findIndex((d) => d.addr === ins.addr);
    let lo = 0, hi = c3.insns.length;
    for (const ei of entryIdx) { if (ei <= idx) lo = ei; else { hi = ei; break; } }
    siteReport(c3.insns.slice(lo, hi), ins, `${n} 0x${ins.addr.toString(16)} word 0x${(ins.raw & 0xffffff).toString(16).padStart(6, "0")} (f${ins.r}, f${ins.s}, f${ins.t}) func~0x${c3.insns[lo].addr.toString(16)}`);
  }
}
