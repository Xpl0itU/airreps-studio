/**
 * parity-state.ts — digest debugging aid: prints the component
 * sizes of both cores after the default-assumptions recipe, to
 * localise a digest divergence to one state component. The Rust
 * binary's `debug-state` mode prints the same lines.
 */
import { readFileSync } from "node:fs";
import type { XtensaCore } from "../../../../emulator/xtensa.ts";
import { DEFAULT_XTENSA_ASSUMPTIONS } from "../../../../emulator/xtensaAssumptions.ts";
import { runRecipe } from "./parity-drives.ts";

function describe(label: string, core: XtensaCore): void {
  const anyCore = core as unknown as Record<string, Map<number, number>>;
  console.log(
    [
      label,
      `pages=${core.memory.pages.size}`,
      `callLog=${core.callLog.length}`,
      `tlbLog=${core.tlbWriteLog.length}`,
      `extRegLog=${core.externalRegLog.length}`,
      `extRegs=${core.externalRegs.size}`,
      `mmioLog=${core.mmioLog.length}`,
      `firstTouch=${core.mmioFirstTouchOrder.length}`,
      `timerStore=${anyCore.timerMmioStore.size}`,
      `audioStore=${anyCore.audioMmioStore.size}`,
      `cStore=${anyCore.cMmioStore.size}`,
      `winOvf=${core.windowOverflows}`,
      `winUnd=${core.windowUnderflows}`,
      `halted=${core.halted}`,
      `waiti=${core.waitiLevel}`,
    ].join(" "),
  );
}

function main(): void {
  const [segPath] = process.argv.slice(2);
  const segment = new Uint8Array(readFileSync(segPath));
  const r = runRecipe(segment, { ...DEFAULT_XTENSA_ASSUMPTIONS });
  describe("A", r.coreA);
  describe("B", r.coreB);
}

main();
