/**
 * parity-sections.ts — per-section digest table for localising a
 * parity divergence; mirrors core_digest_sections in
 * src/digest.rs section for section.
 */
import { readFileSync } from "node:fs";
import type { XtensaCore } from "../../../../emulator/xtensa.ts";
import { DEFAULT_XTENSA_ASSUMPTIONS } from "../../../../emulator/xtensaAssumptions.ts";
import { runRecipe } from "./parity-drives.ts";

const FNV_OFFSET = 0xcbf29ce484222325n;
const FNV_PRIME = 0x100000001b3n;
const MASK64 = (1n << 64n) - 1n;

class Hasher {
  private h = FNV_OFFSET;
  byte(b: number): void {
    this.h ^= BigInt(b & 0xff);
    this.h = (this.h * FNV_PRIME) & MASK64;
  }
  bytes(bs: Uint8Array): void {
    for (const b of bs) this.byte(b);
  }
  u32(v: number): void {
    const x = v >>> 0;
    this.byte(x & 0xff);
    this.byte((x >>> 8) & 0xff);
    this.byte((x >>> 16) & 0xff);
    this.byte((x >>> 24) & 0xff);
  }
  u64(v: number | bigint): void {
    let x = BigInt(v) & MASK64;
    for (let i = 0; i < 8; i++) {
      this.byte(Number(x & 0xffn));
      x >>= 8n;
    }
  }
  tagU32(v: number | undefined): void {
    if (v === undefined) this.byte(0);
    else {
      this.byte(1);
      this.u32(v);
    }
  }
  optStr(v: string | null): void {
    if (v === null) this.byte(0);
    else {
      this.byte(1);
      this.u32(v.length);
      this.bytes(new TextEncoder().encode(v));
    }
  }
  hex(): string {
    return this.h.toString(16).padStart(16, "0");
  }
}

function sortedEntries(m: Map<number, number>): [number, number][] {
  return [...m.entries()].sort((a, b) => a[0] - b[0]);
}

export function sections(label: string, core: XtensaCore): void {
  const anyCore = core as unknown as Record<string, unknown>;
  {
    const h = new Hasher();
    for (const v of core.arPhys) h.u32(v);
    for (const v of core.fr) h.u32(v);
    for (const v of core.br) h.byte(v);
    for (const v of core.sr) h.u32(v);
    for (const v of core.ur) h.u32(v);
    console.log(`${label} regs ${h.hex()}`);
  }
  {
    const h = new Hasher();
    h.u32(core.pc);
    h.u64(core.cycles);
    h.u64(core.instructions);
    h.byte(core.loopArmed ? 1 : 0);
    h.tagU32(core.loopFallNext ?? undefined);
    h.optStr(core.halted);
    h.tagU32(core.lastReturnValue ?? undefined);
    h.u32(core.returnTrap);
    h.u64(core.windowOverflows);
    h.u64(core.windowUnderflows);
    h.tagU32(core.waitiLevel ?? undefined);
    for (const e of core.itlb) h.tagU32(e ?? undefined);
    for (const e of core.dtlb) h.tagU32(e ?? undefined);
    const c = core.assumptionExecCounts;
    if (c) {
      for (const v of [c.densR8, c.densR9, c.maddnS, c.divnS, c.macTieLdinc, c.feVendor, c.traceHook]) h.u64(v);
    } else {
      for (let i = 0; i < 7; i++) h.u64(0);
    }
    console.log(`${label} scalars ${h.hex()}`);
  }
  {
    const h = new Hasher();
    h.u32(core.callLog.length);
    for (const rec of core.callLog) {
      h.u32(rec.target);
      h.u32(rec.from);
      h.u32(rec.args.length);
      for (const a of rec.args) h.u32(a);
      h.tagU32(rec.returnValue ?? undefined);
      h.byte(rec.stubbed ? 1 : 0);
    }
    console.log(`${label} callLog ${h.hex()}`);
  }
  {
    const h = new Hasher();
    h.u32(core.tlbWriteLog.length);
    for (const w of core.tlbWriteLog) {
      h.byte(w.side === "i" ? 1 : 0);
      h.u32(w.region);
      h.u32(w.pte);
      h.u32(w.pc);
    }
    h.u32(core.externalRegLog.length);
    for (const e of core.externalRegLog) {
      h.byte(e.write ? 1 : 0);
      h.u32(e.addr);
      h.u32(e.value);
      h.u32(e.pc);
    }
    const extRegs = sortedEntries(core.externalRegs);
    h.u32(extRegs.length);
    for (const [a, v] of extRegs) {
      h.u32(a);
      h.u32(v);
    }
    h.u32(core.mmioLog.length);
    for (const e of core.mmioLog) {
      h.byte(e.write ? 1 : 0);
      h.u32(e.addr);
      h.u32(e.value);
    }
    h.u32(core.mmioFirstTouchOrder.length);
    for (const addr of core.mmioFirstTouchOrder) {
      const e = core.mmioFirstTouch.get(addr)!;
      h.u32(e.addr);
      h.u64(e.count);
      h.byte(e.write ? 1 : 0);
      h.u64(e.firstInstruction);
    }
    console.log(`${label} logs ${h.hex()}`);
  }
  {
    const h = new Hasher();
    for (const key of ["timerMmioStore", "audioMmioStore", "cMmioStore"]) {
      const entries = sortedEntries(anyCore[key] as Map<number, number>);
      h.u32(entries.length);
      for (const [a, v] of entries) {
        h.u32(a);
        h.u32(v);
      }
    }
    console.log(`${label} stores ${h.hex()}`);
  }
  {
    const h = new Hasher();
    const pages = core.memory.pages;
    const indices = [...pages.keys()].sort((a, b) => a - b);
    h.u32(indices.length);
    for (const idx of indices) {
      h.u32(idx);
      h.bytes(pages.get(idx)!);
    }
    console.log(`${label} pages ${h.hex()}`);
  }
}

function main(): void {
  const [segPath] = process.argv.slice(2);
  const segment = new Uint8Array(readFileSync(segPath));
  const r = runRecipe(segment, { ...DEFAULT_XTENSA_ASSUMPTIONS });
  sections("A", r.coreA);
  sections("B", r.coreB);
  console.log(`A full ${r.digestA}`);
  console.log(`B full ${r.digestB}`);
}

if (process.argv[1]?.endsWith("parity-sections.mjs")) main();
