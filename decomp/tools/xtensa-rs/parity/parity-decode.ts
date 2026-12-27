/**
 * parity-decode.ts — TS side of the Task IA decoder differential.
 * Linear-sweep decode of the stock segment's XIP view, one line
 * per instruction, in exactly the format of `xtensa-rs decode`;
 * the comparison is a plain diff of the two outputs.
 *
 * Usage (bundled with esbuild):
 *   node parity-decode.mjs <segment-file> <off|default>
 */
import { readFileSync } from "node:fs";
import { XtensaCore, type Ins } from "../../../../emulator/xtensa.ts";
import {
  DEFAULT_XTENSA_ASSUMPTIONS,
  type XtensaAssumptions,
} from "../../../../emulator/xtensaAssumptions.ts";

function hex8(v: number): string {
  return (v >>> 0).toString(16).padStart(8, "0");
}

function macName(ins: Ins): string {
  const suffix = (ins.raw >> 8) & 3;
  const ld = ins.mac!.ld === 4 ? ".ldinc" : ins.mac!.ld === -4 ? ".lddec" : "";
  return `${ins.mac!.kind}.${ins.sr}.${suffix}${ld}`;
}

function main(): void {
  const [segPath, spec] = process.argv.slice(2);
  const segment = new Uint8Array(readFileSync(segPath));
  const assumptions: XtensaAssumptions | undefined =
    spec === "off" ? undefined : { ...DEFAULT_XTENSA_ASSUMPTIONS };
  const core = new XtensaCore(416_000_000, undefined, assumptions);
  core.loadSegment(segment);
  const base = 0x08014000;
  const end = base + segment.length;
  let addr = base;
  const out: string[] = [];
  while (addr < end) {
    try {
      const ins = core.decodeAt(addr);
      const name = ins.mac ? macName(ins) : ins.mnemonic;
      out.push(
        `${hex8(ins.addr)} ${ins.size} ${hex8(ins.raw)} ${name} ${ins.r} ${ins.s} ${ins.t} ${ins.imm} ${hex8(ins.target)} ${hex8(ins.literalAddress)} ${ins.sr}`,
      );
      addr += ins.size;
    } catch (e) {
      const f = e as { kind: string; addr?: number };
      out.push(`FAULT ${hex8(addr)} ${f.kind} ${f.addr === undefined ? "none" : f.addr}`);
      break;
    }
  }
  process.stdout.write(out.join("\n") + "\n");
}

main();
