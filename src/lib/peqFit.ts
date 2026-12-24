/**
 * Finds up to ten peaking bands that follow a given curve: the earbuds' own sound plus the
 * owner's change, a file with more filters than the earbuds take, or a list of points.
 * Damped least squares (Levenberg-Marquardt) over frequency, gain and Q of every band plus one
 * overall level. A run takes a few milliseconds, but still belongs on release, not on a drag.
 */
import { createDefaultBands, designBiquad, type EqBand } from "./peq";

const HZ = 48000;
const POINTS = 64;
/** Where the curves are compared: evenly spaced for the ear, 30 Hz to 16 kHz. */
export const FIT_FREQS: readonly number[] = Array.from(
  { length: POINTS },
  (_, i) => 30 * (16000 / 30) ** (i / (POINTS - 1)),
);

export const MAX_FIT_BANDS = 10;

export interface FitResult {
  bands: EqBand[];
  /** Overall level the bands leave out: curve = bands + offset. */
  offsetDb: number;
  /** Furthest the result is from the curve at any of the points. */
  maxErrorDb: number;
  rmsErrorDb: number;
}

const clamp = (v: number, lo: number, hi: number) => Math.max(lo, Math.min(hi, v));

const TRIG = FIT_FREQS.map((f) => {
  const w = (2 * Math.PI * f) / HZ;
  return [Math.cos(w), Math.sin(w), Math.cos(2 * w), Math.sin(2 * w)] as const;
});

function bandCurve(band: EqBand): number[] {
  const q = designBiquad(band, HZ);
  return TRIG.map(([c1, s1, c2, s2]) => {
    const num = (q.b0 + q.b1 * c1 + q.b2 * c2) ** 2 + (q.b1 * s1 + q.b2 * s2) ** 2;
    const den = (1 + q.a1 * c1 + q.a2 * c2) ** 2 + (q.a1 * s1 + q.a2 * s2) ** 2;
    return 10 * Math.log10(num / den);
  });
}

/** Three numbers per band, so that a step in each means about the same to the ear. */
const toParams = (b: EqBand) => [Math.log(b.freq), b.gain, Math.log(b.q)];

function toBand(params: readonly number[], at: number, maxGainDb: number): EqBand {
  return {
    freq: clamp(Math.exp(params[at]), 20, 20000),
    gain: clamp(params[at + 1], -maxGainDb, maxGainDb),
    q: clamp(Math.exp(params[at + 2]), 0.3, 10),
    type: "peaking",
    enabled: true,
  };
}

/** Solves A·x = g for a symmetric A whose diagonal is raised by `damping`. */
function solveDamped(A: number[][], g: number[], damping: number): number[] {
  const n = g.length;
  const m = A.map((row, i) => [...row.map((v, j) => (i === j ? v * (1 + damping) + 1e-6 : v)), g[i]]);
  for (let i = 0; i < n; i++) {
    let pivot = i;
    for (let r = i + 1; r < n; r++) if (Math.abs(m[r][i]) > Math.abs(m[pivot][i])) pivot = r;
    [m[i], m[pivot]] = [m[pivot], m[i]];
    for (let r = i + 1; r < n; r++) {
      const f = m[r][i] / m[i][i];
      if (f) for (let c = i; c <= n; c++) m[r][c] -= f * m[i][c];
    }
  }
  const x = new Array<number>(n).fill(0);
  for (let i = n - 1; i >= 0; i--) {
    let sum = m[i][n];
    for (let c = i + 1; c < n; c++) sum -= m[i][c] * x[c];
    x[i] = sum / m[i][i];
  }
  return x;
}

const sumSquares = (v: readonly number[]) => v.reduce((s, x) => s + x * x, 0);

function fitFrom(target: readonly number[], start: EqBand[], maxGainDb: number, iterations: number): FitResult {
  const count = start.length;
  let params = start.flatMap(toParams);
  const mean = (v: readonly number[]) => v.reduce((s, x) => s + x, 0) / v.length;
  let curves = start.map((_, i) => bandCurve(toBand(params, i * 3, maxGainDb)));
  const total = (cs: readonly number[][], offset: number) => target.map((_, k) => cs.reduce((s, c) => s + c[k], offset));
  // Without this first guess the bands themselves would have to carry a level difference.
  let offset = mean(target.map((t, k) => t - total(curves, 0)[k]));
  let rest = total(curves, offset).map((v, k) => v - target[k]);
  let cost = sumSquares(rest);
  let damping = 1;

  for (let round = 0; round < iterations && cost > 1e-4; round++) {
    // How each number moves the curve. A band only changes its own curve.
    const slopes = params.map((_, j) => {
      const band = Math.floor(j / 3);
      const step = j % 3 === 1 ? 0.01 : 0.002;
      const moved = params.slice(band * 3, band * 3 + 3);
      moved[j % 3] += step;
      return bandCurve(toBand(moved, 0, maxGainDb)).map((v, k) => (v - curves[band][k]) / step);
    });
    slopes.push(target.map(() => 1));
    const A = slopes.map((a) => slopes.map((b) => a.reduce((s, v, k) => s + v * b[k], 0)));
    const g = slopes.map((a) => -a.reduce((s, v, k) => s + v * rest[k], 0));

    let better = false;
    for (let attempt = 0; attempt < 6 && !better; attempt++) {
      const step = solveDamped(A, g, damping);
      const nextParams = params.map((v, j) => v + step[j]);
      const nextOffset = offset + step[count * 3];
      const nextCurves = start.map((_, i) => bandCurve(toBand(nextParams, i * 3, maxGainDb)));
      const nextRest = total(nextCurves, nextOffset).map((v, k) => v - target[k]);
      const nextCost = sumSquares(nextRest);
      if (nextCost < cost) {
        better = true;
        [params, offset, curves, rest, cost] = [nextParams, nextOffset, nextCurves, nextRest, nextCost];
        damping = Math.max(1e-6, damping / 4);
      } else {
        damping *= 5;
      }
    }
    if (!better) break;
  }
  return {
    bands: start.map((_, i) => toBand(params, i * 3, maxGainDb)),
    offsetDb: offset,
    maxErrorDb: Math.max(...rest.map(Math.abs)),
    rmsErrorDb: Math.sqrt(cost / target.length),
  };
}

export interface FitLimits {
  maxGainDb?: number;
  maxBands?: number;
  iterations?: number;
}

/** Good enough that nobody can tell the difference, so a second attempt is not worth the wait. */
const INAUDIBLE_RMS_DB = 0.15;
/** Which of the ten default bands join first when a hint leaves room: far apart from each other. */
const SPREAD_ORDER = [1, 4, 6, 8, 2, 5, 7, 3, 0, 9];

/**
 * Bands for a curve in dB at `FIT_FREQS`. `hint`: bands the curve is known to be close to, such
 * as the filters it was added up from.
 */
export function fitBands(
  target: readonly number[],
  hint: readonly EqBand[] = [],
  { maxGainDb = 12, maxBands = MAX_FIT_BANDS, iterations = 80 }: FitLimits = {},
): FitResult {
  const mean = target.reduce((s, v) => s + v, 0) / target.length;
  const at = (freq: number) =>
    target[FIT_FREQS.reduce((best, f, i) => (Math.abs(Math.log(f / freq)) < Math.abs(Math.log(FIT_FREQS[best] / freq)) ? i : best), 0)];
  const usual = createDefaultBands().map((b) => ({
    ...b,
    gain: clamp((at(b.freq) - mean) * 0.7, -maxGainDb, maxGainDb),
  }));
  const spread = SPREAD_ORDER.slice(0, maxBands).map((i) => usual[i]);
  if (hint.length === 0) return fitFrom(target, spread, maxGainDb, iterations);

  const known = [...hint].sort((a, b) => Math.abs(b.gain) - Math.abs(a.gain)).slice(0, maxBands);
  const first = fitFrom(target, [...known, ...spread.slice(0, maxBands - known.length)], maxGainDb, iterations);
  if (first.rmsErrorDb < INAUDIBLE_RMS_DB) return first;
  const second = fitFrom(target, spread, maxGainDb, iterations);
  return second.rmsErrorDb < first.rmsErrorDb ? second : first;
}
