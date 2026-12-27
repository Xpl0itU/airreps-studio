/**
 * drive-rs.ts — the xtensa-rs execution backend for the audio
 * loop harness (Task IA). Selected explicitly with XTENSA_RS=1;
 * the TS core (drive.ts) stays the default and the semantics of
 * record.
 *
 * Fail-closed, per the fast-path discipline: the binary is
 * resolved through decomp/tools/xtensa-rs/xtensa_rs_host.py,
 * which admits a binary only after it reproduces the TS-pinned
 * record (admission-pinned.json) on the stock segment and
 * passes a fail probe, on this host. Any failure — resolution,
 * admission, spawn, malformed output — throws. There is NO
 * fallback to the TS core from here: a run that asked for the
 * Rust backend either runs on the admitted Rust binary or does
 * not run.
 */
import { execFileSync } from "node:child_process";
import { existsSync, mkdtempSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { fileURLToPath } from "node:url";
import type { DriveOutcome, FirmwareDrives } from "./drive";

// The crate dir is located from the working directory (the
// harness always runs from the repo root) or, when unbundled,
// relative to this module — esbuild bundles relocate
// import.meta.url, so neither alone suffices.
const CRATE_DIR = [
  resolve(process.cwd(), "decomp/tools/xtensa-rs"),
  resolve(fileURLToPath(new URL(".", import.meta.url)), "../../../decomp/tools/xtensa-rs"),
].find((d) => existsSync(join(d, "xtensa_rs_host.py")));
if (!CRATE_DIR) throw new Error("xtensa-rs: crate dir not found (decomp/tools/xtensa-rs)");

interface RsOutcome {
  status: DriveOutcome["status"];
  returnValue: number | null;
  instructions: number;
  cycles: number;
  faultPc: number | null;
  faultAddr: number | null;
  faultMnemonic: string | null;
}

function outcome(o: RsOutcome): DriveOutcome {
  // drive.ts's DriveOutcome carries the fault keys
  // unconditionally (null when the drive did not fault);
  // mirror that shape exactly so an RS record is
  // leaf-identical to a TS record.
  return {
    status: o.status,
    returnValue: o.returnValue,
    instructions: o.instructions,
    cycles: o.cycles,
    faultPc: o.faultPc,
    faultAddr: o.faultAddr,
    faultMnemonic: o.faultMnemonic,
  };
}

export function runFirmwareDrivesRs(segment: Uint8Array): FirmwareDrives {
  const binary = execFileSync(
    "python3",
    [join(CRATE_DIR, "xtensa_rs_host.py"), "resolve"],
    { encoding: "utf8", stdio: ["ignore", "pipe", "inherit"] },
  ).trim();
  if (!binary) throw new Error("xtensa-rs: resolver returned no binary path");
  const dir = mkdtempSync(join(tmpdir(), "xtensa-rs-"));
  try {
    const segPath = join(dir, "segment.bin");
    writeFileSync(segPath, segment);
    const out = execFileSync(
      binary,
      ["drives", "--segment", segPath, "--assumptions", "default"],
      { encoding: "utf8", maxBuffer: 1 << 24 },
    );
    const r = JSON.parse(out) as {
      assumptions: FirmwareDrives["assumptions"];
      assumptionExecCounts: FirmwareDrives["assumptionExecCounts"];
      boot: RsOutcome;
      ancInit: RsOutcome;
      streamInit: RsOutcome & { workBufferGuard: number };
      peqHandler: RsOutcome;
      ancGainHandler: RsOutcome;
      processEntry: RsOutcome;
    };
    return {
      assumptions: r.assumptions,
      assumptionExecCounts: r.assumptionExecCounts,
      boot: outcome(r.boot),
      ancInit: outcome(r.ancInit),
      streamInit: { ...outcome(r.streamInit), workBufferGuard: r.streamInit.workBufferGuard },
      peqHandler: outcome(r.peqHandler),
      ancGainHandler: outcome(r.ancGainHandler),
      processEntry: outcome(r.processEntry),
    };
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
}
