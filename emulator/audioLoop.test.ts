/**
 * Audio optimisation loop harness tests (Task FN). Three layers:
 *
 *  (a) PLANT + CORPUS: the labelled plant model reproduces its
 *      stated transfer on known signals; the committed corpus data
 *      is exactly the seeded generator's output (SHA-256 pinned).
 *  (b) METRICS: the per-mode measurement functions return the
 *      analytically known answers on synthetic captures. This
 *      verifies the measurement code, not firmware behaviour.
 *  (c) ZERO-DELTA SELF-CHECK (the loop's acceptance gate,
 *      docs/audio-optimisation-loop.md §5 item 5): a no-op
 *      candidate (the stock segment itself) run through the full
 *      harness must produce an ALL-ZERO delta table against the
 *      pinned stock baseline — bit-for-bit, no tolerances.
 *
 * Everything in (c) is ASSUMPTION-TRACK data (see
 * dsp-emu/docs/assumption-track.md): relative benchmarking only,
 * never audit evidence, never a D-claim.
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { XtensaCore } from "./xtensa";
import { PLANT_FAMILY, applyPath, fbMicSignal, runClosedLoop } from "../dsp-emu/audio-loop/plant";
import { corpusId, corpusManifest, generateCorpus, probeByName, sha256OfSamples } from "../dsp-emu/audio-loop/corpus";
import type { CorpusManifestEntry } from "../dsp-emu/audio-loop/corpus";
import {
  ancAttenuationDb, deltaTable, detectDips, encMetrics, envelopeDb,
  estimateDelay, settlingSamples, transparencyError, zeroDeltaReport,
} from "../dsp-emu/audio-loop/metrics";
import { capturePeriod, encodeSample, feedPeriod, portAddress } from "../dsp-emu/audio-loop/drive";
import { runCandidate, stripIdentity } from "../dsp-emu/audio-loop/harness";
import type { RunRecord } from "../dsp-emu/audio-loop/harness";

const ROOT = process.cwd();
const SEG = resolve(ROOT, "..", "firmware", "dsp0_s865_V310.1.865.10.CC.bin");
const haveSeg = existsSync(SEG);
const DATA = resolve(ROOT, "dsp-emu/audio-loop/corpus-data");

describe("audio loop — plant model", () => {
  it("leakage path applies its stated delay and gain exactly", () => {
    const plant = { name: "T", leak: { taps: [1], delay: 5, gain: 0.5 }, secondary: { taps: [1], delay: 3, gain: 0.25 } };
    const ambient = new Float64Array(32);
    ambient[0] = 1;
    const fb = fbMicSignal(plant, ambient, new Float64Array(32));
    expect(fb[5]).toBe(0.5);
    expect(fb.reduce((a, v, i) => a + (i !== 5 ? Math.abs(v) : 0), 0)).toBe(0);
  });

  it("secondary path carries the driver output back to the mic", () => {
    const plant = { name: "T", leak: { taps: [1], delay: 5, gain: 0.5 }, secondary: { taps: [1], delay: 3, gain: 0.25 } };
    const driver = new Float64Array(32);
    driver[0] = 1;
    const fb = fbMicSignal(plant, new Float64Array(32), driver);
    expect(fb[3]).toBe(0.25);
    // FIR shape: two-tap path spreads an impulse across both taps.
    const shaped = applyPath({ taps: [0.8, 0.2], delay: 2, gain: 1 }, driver);
    expect(shaped[2]).toBeCloseTo(0.8, 12);
    expect(shaped[3]).toBeCloseTo(0.2, 12);
  });

  it("closed-loop evaluator flags a runaway loop and passes a tame one", () => {
    const ambient = new Float64Array(4800);
    ambient[0] = 1;
    const runaway = runClosedLoop(PLANT_FAMILY[0], ambient, undefined, (fb) => fb.map((v) => v * 3));
    expect(runaway.stable).toBe(false);
    expect(runaway.divergedAtPeriod).not.toBeNull();
    const tame = runClosedLoop(PLANT_FAMILY[0], ambient, undefined, (fb) => fb.map((v) => v * 0.5));
    expect(tame.stable).toBe(true);
    expect(tame.peakAbs).toBeLessThan(1);
  });

  it("family members stay within their labelled bounds", () => {
    expect(PLANT_FAMILY.length).toBe(6);
    for (const p of PLANT_FAMILY) {
      for (const path of [p.leak, p.secondary]) {
        expect(path.gain).toBeGreaterThan(0);
        expect(path.gain).toBeLessThanOrEqual(1);
        expect(path.delay).toBeGreaterThanOrEqual(0);
        expect(path.taps.length).toBeGreaterThanOrEqual(1);
      }
    }
  });
});

describe("audio loop — probe corpus", () => {
  it("committed data is exactly the generator's output (SHA-256 per probe)", () => {
    const committed = JSON.parse(readFileSync(resolve(DATA, "manifest.json"), "utf8")) as CorpusManifestEntry[];
    expect(corpusManifest()).toEqual(committed);
    for (const e of committed) {
      const bytes = readFileSync(resolve(DATA, `${e.name}.f32`));
      const samples = new Float32Array(bytes.buffer, bytes.byteOffset, bytes.byteLength / 4);
      expect(samples.length).toBe(e.samples);
      expect(sha256OfSamples(samples)).toBe(e.sha256);
      expect(generateCorpus().find((p) => p.name === e.name)?.samples).toEqual(samples);
    }
    expect(corpusId()).toHaveLength(64);
  });

  it("probe shapes match their roles", () => {
    const silence = probeByName("silence").samples;
    expect(silence.every((v) => v === 0)).toBe(true);
    const peakOf = (x: Float32Array) => x.reduce((a, v) => Math.max(a, Math.abs(v)), 0);
    const onset = probeByName("onset").samples;
    expect(onset.slice(0, 4800).every((v) => v === 0)).toBe(true);
    expect(peakOf(onset.slice(4800))).toBeGreaterThan(0.2);
    const step = probeByName("level-step").samples;
    const rmsOf = (x: Float32Array) => Math.sqrt(x.reduce((a, v) => a + v * v, 0) / x.length);
    const loDb = 20 * Math.log10(rmsOf(step.slice(0, 24000)));
    const hiDb = 20 * Math.log10(rmsOf(step.slice(24000)));
    expect(loDb).toBeCloseTo(-40, 0);
    expect(hiDb).toBeGreaterThan(-11);
    expect(hiDb).toBeLessThan(-9.5);
    expect(peakOf(step)).toBeLessThanOrEqual(0.99);
  });
});

describe("audio loop — metrics (synthetic captures, known answers)", () => {
  it("ANC attenuation of a 0.25x residual is 12.04 dB overall and in band", () => {
    const ref = probeByName("tone-1k").samples;
    const residual = Float64Array.from(ref, (v) => v * 0.25);
    const att = ancAttenuationDb(residual, ref);
    expect(att.overallDb).toBeCloseTo(12.0412, 3);
    const band1k = att.perBandDb[15]; // 1000 Hz centre (index of 1000 in BAND_CENTRES)
    expect(band1k).toBeCloseTo(12.0412, 0);
  });

  it("transparency recovers an exact delay and gain error", () => {
    const ambient = probeByName("tone-1k").samples;
    const ear = new Float64Array(ambient.length);
    for (let i = 37; i < ambient.length; i++) ear[i] = ambient[i - 37] * 0.5;
    const t = transparencyError(ear, ambient);
    expect(t.delaySamples).toBe(37);
    expect(t.perBandGainErrorDb[15]).toBeCloseTo(-6.0206, 0);
    expect(estimateDelay(ambient, ambient, 128)).toBe(0);
  });

  it("settling time lands on the first window that stays within tolerance", () => {
    const env = [...Array(10).fill(-40), -30, -20, -12, ...Array(10).fill(-10.5)];
    expect(settlingSamples(env, 10, 480, 1)).toBe(3 * 480);
    // Oscillating tail: no settled suffix of 3+ windows exists.
    const never = [...Array(10).fill(-40), -20, -5, -20, -5, -20, -5, -20, -5, -20, -5];
    expect(settlingSamples(never, 10, 480, 1)).toBeNull();
  });

  it("dip detector finds the planted dip and stays quiet on a flat envelope", () => {
    const env = [...Array(40).fill(-20), ...Array(10).fill(-32), ...Array(50).fill(-20)];
    const events = detectDips(env, 480);
    expect(events).toHaveLength(1);
    expect(events[0].startSample).toBe(40 * 480);
    expect(events[0].depthDb).toBeCloseTo(12, 6);
    expect(events[0].durationSamples).toBe(10 * 480);
    expect(detectDips(Array(100).fill(-20), 480)).toHaveLength(0);
    // envelopeDb is the windowing the detector consumes.
    expect(envelopeDb(new Float32Array(960).fill(0.1), 480)).toHaveLength(2);
  });

  it("ENC metrics separate suppression from speech preservation", () => {
    const mask = [true, true, false, false];
    const r = encMetrics([-21, -21, -35, -35], [-20, -20, -20, -20], mask);
    expect(r.speechPreservationDb).toBeCloseTo(-1, 9);
    expect(r.suppressionDb).toBeCloseTo(15, 9);
  });

  it("delta machinery: identical records are zero; any change is named", () => {
    const a = { x: 1, s: "PASS", arr: [1, 2], nested: { y: 3 } };
    expect(zeroDeltaReport(deltaTable(a, a)).zero).toBe(true);
    const b = { x: 1, s: "FAIL", arr: [1, 5], nested: { y: 3 } };
    const rep = zeroDeltaReport(deltaTable(a, b));
    expect(rep.zero).toBe(false);
    expect(rep.nonzero).toEqual([
      { path: "s", delta: "CHANGED" },
      { path: "arr.1", delta: 3 },
    ]);
  });
});

describe("audio loop — feeder/capture alignment", () => {
  it("samples written by the feeder read back sample-exact at the getter address", () => {
    const core = new XtensaCore();
    const CTX = 0x10000;
    core.memory.write(CTX + 76, 4, 0x20000);
    core.memory.write(CTX + 80, 4, 0x21000);
    core.memory.write(CTX + 84, 4, 0x22000);
    core.memory.write(CTX + 126, 2, 0);
    const tone = probeByName("tone-1k").samples.slice(0, 64);
    feedPeriod(core, CTX, 0, tone);
    const back = capturePeriod(core, CTX, 0, 64);
    for (let i = 0; i < 64; i++) expect(encodeSample(back[i])).toBe(encodeSample(tone[i]));
    // A nonzero shared offset moves feeder and capture together.
    core.memory.write(CTX + 126, 2, 16);
    expect(portAddress(core, CTX, 0)).toBe(0x20010);
    feedPeriod(core, CTX, 0, tone);
    const back2 = capturePeriod(core, CTX, 0, 64);
    for (let i = 0; i < 64; i++) expect(encodeSample(back2[i])).toBe(encodeSample(tone[i]));
  });
});

describe.skipIf(!haveSeg)("audio loop — zero-delta self-check (ASSUMPTION-TRACK data)", () => {
  it("a no-op candidate produces an all-zero delta table against the pinned baseline", () => {
    const baseline = JSON.parse(readFileSync(resolve(ROOT, "dsp-emu/audio-loop/baseline-stock.json"), "utf8")) as RunRecord;
    const segment = new Uint8Array(readFileSync(SEG));
    const candidate = runCandidate("noop-stock", segment);
    // The baseline itself is the pinned stock state the loop
    // compares against; check its shape before diffing.
    expect(baseline.track).toBe("ASSUMPTION");
    expect(baseline.drives.streamInit.status).toBe("returned");
    expect(baseline.drives.streamInit.instructions).toBe(278_932);
    expect(baseline.drives.processEntry.faultAddr).toBe(1);
    expect(baseline.modes.anc.status).toBe("BLOCKED");
    expect(baseline.stability.verdict).toBe("NOT_EVALUABLE");
    const report = zeroDeltaReport(deltaTable(stripIdentity(baseline), stripIdentity(candidate)));
    expect(report.nonzero).toEqual([]);
    expect(report.zero).toBe(true);
  }, 600_000);
});
