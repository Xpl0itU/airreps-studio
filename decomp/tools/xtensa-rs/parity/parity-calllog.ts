/**
 * parity-calllog.ts — dump the call log after a bare boot, one
 * line per record, for diffing against `xtensa-rs
 * debug-calllog`.
 */
import { readFileSync } from "node:fs";
import { XtensaCore } from "../../../../emulator/xtensa.ts";
import { DEFAULT_XTENSA_ASSUMPTIONS } from "../../../../emulator/xtensaAssumptions.ts";

function main(): void {
  const [segPath] = process.argv.slice(2);
  const segment = new Uint8Array(readFileSync(segPath));
  const core = new XtensaCore(416_000_000, undefined, { ...DEFAULT_XTENSA_ASSUMPTIONS });
  core.loadSegment(segment);
  core.boot(3_000_000);
  const out: string[] = [];
  for (const r of core.callLog) {
    out.push(
      `${r.target.toString(16)} ${r.from.toString(16)} [${r.args.join(",")}] ${r.returnValue === undefined || r.returnValue === null ? "-" : r.returnValue} ${r.stubbed ? 1 : 0}`,
    );
  }
  process.stdout.write(out.join("\n") + "\n");
}

main();
