/**
 * The audio optimisation loop's run record and candidate runner
 * (docs/audio-optimisation-loop.md §§3–4). One candidate = one
 * record: the firmware drives on the assumption track, the
 * per-mode metric states, the cost axis and the stability verdict.
 *
 * Loud degradation, by design: a mode whose measurement needs a
 * captured DAC block is reported BLOCKED with the wall named —
 * never silently skipped, never zero-filled. The wall is A5: the
 * ANC kernel's first loop store takes its base from a register
 * holding the constant 1 under every evidence-supported reading
 * (Task AV's store-addressing puzzle), so no firmware audio
 * period completes on either track today and no DAC block exists
 * to measure. The metric FUNCTIONS for every mode are built and
 * verified (metrics.ts); what is walled is the firmware capture.
 */
import { createHash } from "node:crypto";
import { ASSUMPTION_TRACK_LABEL, runFirmwareDrives } from "./drive";
import type { DriveOutcome, FirmwareDrives } from "./drive";
import { runFirmwareDrivesRs } from "./drive-rs";
import { corpusId } from "./corpus";
import { PLANT_FAMILY } from "./plant";

export const A5_WALL =
  "A5 (FE82/FE86 vendor unary-op family; dsp-emu/docs/assumption-track.md): " +
  "the ANC process kernel stops at its first loop store (s32i.n at XIP 0x08067656, " +
  "fault address 1) — the store's base register holds the constant 1 the pre-loop " +
  "movi put there, and no evidence supports an address computation an assumption " +
  "could supply (Task AV). No firmware audio period completes, so no DAC block " +
  "exists to measure. Settling observation: hardware differential or vendor TIE " +
  "reference at a site where the op's result is consumed.";

export const ENC_WALL =
  A5_WALL +
  " Additionally, the uplink/call stream is a separate stream this harness does " +
  "not drive; only the hw_vivid_passthru stream (id 0x89) is characterised.";

export interface ModeState {
  status: "BLOCKED" | "MEASURED";
  wall: string | null;
  metrics: Record<string, unknown>;
}

export interface RunRecord {
  candidateId: string;
  segmentSha256: string;
  track: "ASSUMPTION";
  label: string;
  assumptions: FirmwareDrives["assumptions"];
  assumptionExecCounts: Record<string, number>;
  corpusId: string;
  plantFamily: string[];
  drives: Omit<FirmwareDrives, "assumptions" | "assumptionExecCounts">;
  modes: {
    anc: ModeState;
    transparency: ModeState;
    adaptive: ModeState;
    conversationAwareness: ModeState;
    encCallVoice: ModeState;
  };
  cost: {
    status: "MEASURED";
    boot: Pick<DriveOutcome, "instructions" | "cycles">;
    streamInit: Pick<DriveOutcome, "instructions" | "cycles" | "status">;
    peqHandler: Pick<DriveOutcome, "instructions" | "cycles" | "status">;
    ancGainHandler: Pick<DriveOutcome, "instructions" | "cycles" | "status">;
    /** Partial by construction: the process entry runs only up to
     * the A5 wall, so this is a cost-to-wall, NOT a completed
     * period cost. Labelled wherever reported. */
    processEntryToWall: Pick<DriveOutcome, "instructions" | "cycles" | "status"> & { note: string };
  };
  stability: {
    verdict: "NOT_EVALUABLE" | "PASS" | "FAIL";
    reason: string;
  };
}

function blocked(wall: string, metricNames: string[]): ModeState {
  const metrics: Record<string, unknown> = {};
  for (const m of metricNames) metrics[m] = null;
  return { status: "BLOCKED", wall, metrics };
}

export function runCandidate(candidateId: string, segment: Uint8Array): RunRecord {
  // Execution backend: the TS core by default (the semantics of
  // record). XTENSA_RS=1 selects the xtensa-rs Rust backend
  // (Task IA) — admitted per binary+host by the resolver in
  // drive-rs.ts; any failure there throws, never a silent
  // fallback to this TS path.
  const drives =
    process.env.XTENSA_RS === "1" ? runFirmwareDrivesRs(segment) : runFirmwareDrives(segment);
  const { assumptions, assumptionExecCounts, ...driveOutcomes } = drives;
  return {
    candidateId,
    segmentSha256: createHash("sha256").update(segment).digest("hex"),
    track: "ASSUMPTION",
    label: ASSUMPTION_TRACK_LABEL,
    assumptions,
    assumptionExecCounts,
    corpusId: corpusId(),
    plantFamily: PLANT_FAMILY.map((p) => p.name),
    drives: driveOutcomes,
    modes: {
      anc: blocked(A5_WALL, ["perBandAttenuationDb", "overallDb", "artefactCheck"]),
      transparency: blocked(A5_WALL, ["perBandGainErrorDb", "delaySamples"]),
      adaptive: blocked(A5_WALL, ["settlingSamples", "trackingDb", "oscillation"]),
      conversationAwareness: blocked(A5_WALL, ["detectionLatencySamples", "dipDepthDb", "dipDurationSamples", "falseTriggerCount"]),
      encCallVoice: blocked(ENC_WALL, ["suppressionDb", "speechPreservationDb"]),
    },
    cost: {
      status: "MEASURED",
      boot: { instructions: drives.boot.instructions, cycles: drives.boot.cycles },
      streamInit: { instructions: drives.streamInit.instructions, cycles: drives.streamInit.cycles, status: drives.streamInit.status },
      peqHandler: { instructions: drives.peqHandler.instructions, cycles: drives.peqHandler.cycles, status: drives.peqHandler.status },
      ancGainHandler: { instructions: drives.ancGainHandler.instructions, cycles: drives.ancGainHandler.cycles, status: drives.ancGainHandler.status },
      processEntryToWall: {
        instructions: drives.processEntry.instructions,
        cycles: drives.processEntry.cycles,
        status: drives.processEntry.status,
        note: "PARTIAL — cost up to the A5 wall, not a completed audio period",
      },
    },
    stability: {
      verdict: "NOT_EVALUABLE",
      reason:
        "The feedback loop cannot be closed through the firmware kernel while the " +
        "process entry stops at the A5 wall; a stability PASS would be fabricated. " +
        "The plant family and the closed-loop evaluator are built and verified " +
        "(plant.ts) and plug in unchanged once a period can run.",
    },
  };
}

/**
 * Identity metadata is not a measurement: the zero-delta gate
 * compares everything except the candidate's name.
 */
export function stripIdentity(record: RunRecord): Omit<RunRecord, "candidateId"> {
  const { candidateId: _ignored, ...rest } = record;
  return rest;
}
