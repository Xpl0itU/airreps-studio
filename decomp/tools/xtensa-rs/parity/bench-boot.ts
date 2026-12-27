/**
 * bench-boot.ts — TS boot benchmark, the mirror of
 * `xtensa-rs bench-boot`: N fresh assumption-track cores, the
 * boot() call timed (construction + segment load outside the
 * timed region), so the TS and Rust figures are the same
 * measurement. HZ measured the TS boot path at 2.79 Minsn/s
 * (5 boots, 2,707,120 insns in 0.97 s); this reproduces that
 * measurement on the current box before the port is compared.
 *
 * Usage (bundled with esbuild):
 *   node bench-boot.mjs <segment-file> <reps>
 */
import { readFileSync } from "node:fs";
import { XtensaCore } from "../../../../emulator/xtensa.ts";
import { DEFAULT_XTENSA_ASSUMPTIONS } from "../../../../emulator/xtensaAssumptions.ts";

function main(): void {
  const [segPath, repsArg] = process.argv.slice(2);
  const reps = Number(repsArg);
  const segment = new Uint8Array(readFileSync(segPath));
  let totalIns = 0;
  let elapsed = 0;
  for (let i = 0; i < reps; i++) {
    const core = new XtensaCore(416_000_000, undefined, { ...DEFAULT_XTENSA_ASSUMPTIONS });
    core.loadSegment(segment);
    const t0 = performance.now();
    const r = core.boot(3_000_000);
    elapsed += (performance.now() - t0) / 1000;
    totalIns += r.instructions;
  }
  console.log(
    JSON.stringify({
      reps,
      instructions: totalIns,
      bootSeconds: Number(elapsed.toFixed(4)),
      minsnPerSec: Number((totalIns / elapsed / 1e6).toFixed(3)),
    }),
  );
}

main();
