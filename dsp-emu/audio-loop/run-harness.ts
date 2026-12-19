/**
 * Harness runner script.
 *
 * Run one candidate (a DSP0 segment image) and write its run record:
 *   npx esbuild dsp-emu/audio-loop/run-harness.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/run-harness.mjs
 *   node /tmp/run-harness.mjs run <candidate-id> <segment.bin> <out.json>
 *
 * Compare two run records into a delta table + zero-delta verdict:
 *   node /tmp/run-harness.mjs delta <baseline.json> <candidate.json> <out.json>
 *
 * Every record produced is ASSUMPTION-TRACK data (see harness.ts).
 */
import { readFileSync, writeFileSync } from "node:fs";
import { runCandidate, stripIdentity } from "./harness";
import type { RunRecord } from "./harness";
import { deltaTable, zeroDeltaReport } from "./metrics";

const [cmd, ...args] = process.argv.slice(2);

if (cmd === "run") {
  const [candidateId, segmentPath, outPath] = args;
  const segment = new Uint8Array(readFileSync(segmentPath));
  const record = runCandidate(candidateId, segment);
  writeFileSync(outPath, JSON.stringify(record, null, 2) + "\n");
  console.log(`run record for ${candidateId} written to ${outPath}`);
} else if (cmd === "delta") {
  const [baselinePath, candidatePath, outPath] = args;
  const baseline = JSON.parse(readFileSync(baselinePath, "utf8")) as RunRecord;
  const candidate = JSON.parse(readFileSync(candidatePath, "utf8")) as RunRecord;
  const delta = deltaTable(stripIdentity(baseline), stripIdentity(candidate));
  const report = zeroDeltaReport(delta);
  writeFileSync(outPath, JSON.stringify({ baseline: baseline.candidateId, candidate: candidate.candidateId, zero: report.zero, nonzero: report.nonzero, delta }, null, 2) + "\n");
  console.log(`delta ${baseline.candidateId} -> ${candidate.candidateId}: zero=${report.zero} (${report.nonzero.length} nonzero leaves)`);
} else {
  console.error("usage: run <candidate-id> <segment.bin> <out.json> | delta <baseline.json> <candidate.json> <out.json>");
  process.exit(2);
}
