/**
 * parity-stages.ts — digest bisection aid: run the handler path
 * stage by stage on a fresh core, printing the section digests
 * after each stage. The Rust binary's `debug-stages` mode prints
 * the identical table.
 */
import { readFileSync } from "node:fs";
import { XtensaCore } from "../../../../emulator/xtensa.ts";
import { DEFAULT_XTENSA_ASSUMPTIONS } from "../../../../emulator/xtensaAssumptions.ts";
import { sections } from "./parity-sections.ts";

function main(): void {
  const [segPath] = process.argv.slice(2);
  const segment = new Uint8Array(readFileSync(segPath));
  const core = new XtensaCore(416_000_000, undefined, { ...DEFAULT_XTENSA_ASSUMPTIONS });
  core.loadSegment(segment);
  core.boot(3_000_000);
  sections("boot", core);
  core.callLive(0x08065130, [], { maxInstructions: 2_000_000 });
  sections("ancInit", core);
  const M = core.memory;
  const DESC = 0x04562000;
  M.write(DESC, 64, 0);
  for (let o = 4; o < 64; o += 4) M.write(DESC + o, 4, 0);
  M.write(DESC, 4, 0x04573000);
  M.write(DESC + 4, 2, 0xe401);
  M.write(DESC + 6, 1, 3);
  M.write(DESC + 7, 1, 0);
  M.write(DESC + 12, 1, 1);
  M.write(DESC + 13, 1, 2);
  core.callLive(0x08044068, [DESC], { maxInstructions: 5_000_000 });
  sections("peq", core);
  const GAINBLK = 0x04573000;
  M.write(GAINBLK, 12, 0);
  M.write(GAINBLK + 4, 4, 0);
  M.write(GAINBLK + 8, 4, 0);
  core.callLive(0x0805d18c, [(0x0d33 << 16) | 0x063f, GAINBLK], { maxInstructions: 2_000_000 });
  sections("gain", core);
  const CTX = 0x04562800;
  for (let o = 0; o < 256; o += 4) M.write(CTX + o, 4, 0);
  M.write(CTX + 76, 4, 0x04570000);
  M.write(CTX + 80, 4, 0x04571000);
  M.write(CTX + 84, 4, 0x04572000);
  M.write(CTX + 126, 2, 0);
  core.callLive(0x08067608, [CTX], { maxInstructions: 5_000_000 });
  sections("process", core);
}

main();
