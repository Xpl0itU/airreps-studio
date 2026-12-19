/**
 * Per-mode measurements for the audio optimisation loop
 * (docs/audio-optimisation-loop.md §3), computed from captured
 * blocks. These are MEASUREMENT functions: pure, deterministic,
 * identical processing on both sides of every comparison, so all
 * reported quantities are differences in which any constant offset
 * cancels. They are verified against synthetic signals with
 * analytically known answers (emulator/audioLoop.test.ts) — that
 * verifies the measurement code, not any firmware behaviour.
 *
 * The delta machinery at the bottom implements the loop's report
 * shape (§4): a per-field delta table of candidate vs the pinned
 * baseline, where numeric leaves subtract and status leaves must
 * match exactly. A no-op candidate must yield an all-zero table.
 */
import { HARNESS_FS } from "./plant";

/* ------------------------------------------------------------------ FFT */

/** Iterative radix-2 FFT magnitude-squared spectrum, Hann-windowed,
 * zero-padded to 65536 bins. Deterministic float64 arithmetic. */
export function powerSpectrum(x: ArrayLike<number>): Float64Array {
  const N = 65536;
  const re = new Float64Array(N);
  const im = new Float64Array(N);
  const n = Math.min(x.length, N);
  for (let i = 0; i < n; i++) {
    const w = 0.5 - 0.5 * Math.cos((2 * Math.PI * i) / Math.max(1, n - 1));
    re[i] = x[i] * w;
  }
  // bit reversal
  for (let i = 1, j = 0; i < N; i++) {
    let bit = N >> 1;
    for (; j & bit; bit >>= 1) j ^= bit;
    j ^= bit;
    if (i < j) {
      [re[i], re[j]] = [re[j], re[i]];
      [im[i], im[j]] = [im[j], im[i]];
    }
  }
  for (let len = 2; len <= N; len <<= 1) {
    const ang = (-2 * Math.PI) / len;
    const wr = Math.cos(ang), wi = Math.sin(ang);
    for (let i = 0; i < N; i += len) {
      let cwr = 1, cwi = 0;
      for (let k = 0; k < len / 2; k++) {
        const ur = re[i + k], ui = im[i + k];
        const vr = re[i + k + len / 2] * cwr - im[i + k + len / 2] * cwi;
        const vi = re[i + k + len / 2] * cwi + im[i + k + len / 2] * cwr;
        re[i + k] = ur + vr; im[i + k] = ui + vi;
        re[i + k + len / 2] = ur - vr; im[i + k + len / 2] = ui - vi;
        const nwr = cwr * wr - cwi * wi;
        cwi = cwr * wi + cwi * wr;
        cwr = nwr;
      }
    }
  }
  const out = new Float64Array(N / 2);
  for (let k = 0; k < N / 2; k++) out[k] = re[k] * re[k] + im[k] * im[k];
  return out;
}

/* ------------------------------------------------------- levels and bands */

export function rmsDb(x: ArrayLike<number>): number {
  let s = 0;
  for (let i = 0; i < x.length; i++) s += x[i] * x[i];
  return 10 * Math.log10(s / Math.max(1, x.length));
}

/** Nominal third-octave centre frequencies, 31.5 Hz – 16 kHz. */
export const BAND_CENTRES = [
  31.5, 40, 50, 63, 80, 100, 125, 160, 200, 250, 315, 400, 500, 630, 800,
  1000, 1250, 1600, 2000, 2500, 3150, 4000, 5000, 6300, 8000, 10000, 12500, 16000,
];

/** Per-band levels in dB (common arbitrary offset; differences are exact). */
export function bandLevelsDb(x: ArrayLike<number>, fs = HARNESS_FS): number[] {
  const spec = powerSpectrum(x);
  const binHz = fs / 65536;
  return BAND_CENTRES.map((c) => {
    const lo = c * Math.pow(2, -1 / 6);
    const hi = c * Math.pow(2, 1 / 6);
    let s = 0;
    const k0 = Math.max(1, Math.floor(lo / binHz));
    const k1 = Math.min(spec.length - 1, Math.ceil(hi / binHz));
    for (let k = k0; k <= k1; k++) s += spec[k];
    return 10 * Math.log10(Math.max(s, 1e-300));
  });
}

/* ------------------------------------------------------------ mode metrics */

/** ANC: per-band attenuation (reference − residual) and overall. */
export function ancAttenuationDb(residual: ArrayLike<number>, reference: ArrayLike<number>): {
  perBandDb: number[];
  overallDb: number;
} {
  const r = bandLevelsDb(residual);
  const f = bandLevelsDb(reference);
  return {
    perBandDb: BAND_CENTRES.map((_, i) => f[i] - r[i]),
    overallDb: rmsDb(reference) - rmsDb(residual),
  };
}

/** Transparency: per-band gain error vs the ambient signal, plus delay. */
export function transparencyError(earCanal: ArrayLike<number>, ambient: ArrayLike<number>): {
  perBandGainErrorDb: number[];
  delaySamples: number;
} {
  const e = bandLevelsDb(earCanal);
  const a = bandLevelsDb(ambient);
  return {
    perBandGainErrorDb: BAND_CENTRES.map((_, i) => e[i] - a[i]),
    delaySamples: estimateDelay(ambient, earCanal, 4096),
  };
}

/** Lag of `x` relative to `ref` (positive = x is later), by
 * cross-correlation over ±maxLag. Deterministic argmax, first max wins. */
export function estimateDelay(ref: ArrayLike<number>, x: ArrayLike<number>, maxLag: number): number {
  let bestLag = 0;
  let best = -Infinity;
  const n = Math.min(ref.length, x.length);
  for (let lag = -maxLag; lag <= maxLag; lag++) {
    let s = 0;
    for (let i = 0; i < n; i++) {
      const j = i + lag;
      if (j >= 0 && j < x.length) s += ref[i] * x[j];
    }
    if (s > best) { best = s; bestLag = lag; }
  }
  return bestLag;
}

/** Per-window RMS envelope in dB. */
export function envelopeDb(x: ArrayLike<number>, winSamples: number): number[] {
  const out: number[] = [];
  for (let off = 0; off + winSamples <= x.length; off += winSamples) {
    let s = 0;
    for (let i = 0; i < winSamples; i++) s += x[off + i] * x[off + i];
    out.push(10 * Math.log10(Math.max(s / winSamples, 1e-300)));
  }
  return out;
}

/** Adaptive: samples from the step until the envelope stays within
 * tolDb of the final level for good. "Settled" requires a settled
 * suffix of at least 3 windows (a lone final window proves
 * nothing); null when no such suffix exists. */
export function settlingSamples(envDb: number[], stepWindow: number, winSamples: number, tolDb = 1): number | null {
  const final = envDb[envDb.length - 1];
  let lastOutside = stepWindow - 1;
  for (let i = stepWindow; i < envDb.length; i++) {
    if (Math.abs(envDb[i] - final) > tolDb) lastOutside = i;
  }
  const settledStart = lastOutside + 1;
  if (envDb.length - settledStart < 3) return null;
  return (settledStart - stepWindow) * winSamples;
}

export interface DipEvent { startSample: number; depthDb: number; durationSamples: number }

/**
 * Conversation-awareness harness detector (a LABELLED harness
 * model — the firmware's detector is firmware logic, this is the
 * measurement applied to captured output): a dip event is a
 * contiguous run of envelope windows at least `thresholdDb` below
 * the envelope's 90th-percentile baseline, lasting at least
 * `minWindows` windows.
 */
export function detectDips(envDb: number[], winSamples: number, thresholdDb = 6, minWindows = 2): DipEvent[] {
  const sorted = [...envDb].sort((a, b) => a - b);
  const baseline = sorted[Math.min(sorted.length - 1, Math.floor(sorted.length * 0.9))];
  const events: DipEvent[] = [];
  let runStart = -1;
  let runMin = Infinity;
  const flush = (endExclusive: number) => {
    if (runStart >= 0 && endExclusive - runStart >= minWindows) {
      events.push({
        startSample: runStart * winSamples,
        depthDb: baseline - runMin,
        durationSamples: (endExclusive - runStart) * winSamples,
      });
    }
    runStart = -1;
    runMin = Infinity;
  };
  for (let i = 0; i < envDb.length; i++) {
    if (envDb[i] <= baseline - thresholdDb) {
      if (runStart < 0) runStart = i;
      runMin = Math.min(runMin, envDb[i]);
    } else {
      flush(i);
    }
  }
  flush(envDb.length);
  return events;
}

/**
 * ENC / call voice: noise suppression over speech-absent windows
 * and speech-level preservation over speech-present windows, given
 * a per-window speech mask aligned to the envelope windows.
 */
export function encMetrics(
  outEnvDb: number[],
  inEnvDb: number[],
  speechMask: boolean[],
): { suppressionDb: number | null; speechPreservationDb: number | null } {
  let supSum = 0, supN = 0, presSum = 0, presN = 0;
  for (let i = 0; i < Math.min(outEnvDb.length, inEnvDb.length, speechMask.length); i++) {
    if (speechMask[i]) { presSum += outEnvDb[i] - inEnvDb[i]; presN++; }
    else { supSum += inEnvDb[i] - outEnvDb[i]; supN++; }
  }
  return {
    suppressionDb: supN ? supSum / supN : null,
    speechPreservationDb: presN ? presSum / presN : null,
  };
}

/* ------------------------------------------------------------ delta tables */

export type DeltaLeaf = number | "CHANGED";
export type DeltaTable = Record<string, DeltaLeaf>;

function isPlainObject(v: unknown): v is Record<string, unknown> {
  return typeof v === "object" && v !== null && !Array.isArray(v);
}

/**
 * The loop's delta table (§4 of the spec): candidate vs baseline.
 * Numeric leaves subtract; every other leaf (statuses, wall names,
 * labels) must match exactly or is reported "CHANGED". Paths are
 * dot-joined; array indices are path elements.
 */
export function deltaTable(baseline: unknown, candidate: unknown, path = ""): DeltaTable {
  const out: DeltaTable = {};
  if (typeof baseline === "number" && typeof candidate === "number") {
    out[path] = candidate - baseline;
    return out;
  }
  if (Array.isArray(baseline) && Array.isArray(candidate) && baseline.length === candidate.length) {
    for (let i = 0; i < baseline.length; i++) Object.assign(out, deltaTable(baseline[i], candidate[i], `${path}.${i}`));
    return out;
  }
  if (isPlainObject(baseline) && isPlainObject(candidate)) {
    const keys = new Set([...Object.keys(baseline), ...Object.keys(candidate)]);
    for (const k of keys) Object.assign(out, deltaTable(baseline[k], candidate[k], path ? `${path}.${k}` : k));
    return out;
  }
  out[path] = baseline === candidate ? 0 : "CHANGED";
  return out;
}

/** The zero-delta verdict: every leaf exactly 0. No tolerances. */
export function zeroDeltaReport(delta: DeltaTable): { zero: boolean; nonzero: Array<{ path: string; delta: DeltaLeaf }> } {
  const nonzero = Object.entries(delta)
    .filter(([, v]) => v !== 0)
    .map(([path, delta]) => ({ path, delta }));
  return { zero: nonzero.length === 0, nonzero };
}
